#!/usr/bin/env python3
"""unfreeze.py [--no-rows] <base> <new>: record 0078 item 2's inverse (S15, plan §3 "Proofs").  <base> and <new> are two regeneration directories (or two .vpr files).

For every .vpr (and .vpr.map) that both sides hold and that differs, take out of <new> exactly the freeze of a `const` local and turn that local's rows behind it back to `write`, then compare what is left, and its map
(renumbered), with <base> byte for byte (worktree paths normalized).  It touches nothing else: every line that is none of the shapes below stays, so that the comparison fails.  Method by method, in text order:

  freeze    (also before each `goto l_brk__n` of a `switch`, see "switch edges") a maximal run, for one local X, of
              `exhale acc(C.v_T, write / 2) && acc(C.d_T, write / 2)`                                (a scalar leaf)
              `fz_arr_T(r, N)`                                                                      (an array leaf: record 0078 item 2; tagged `internal`)
            where N is the count of the allocation of the array at r (`v := alloc_arr_..(N)`, or `ensures len(member(.., i)) == N` of the allocation of the
            structure), directly behind the rows that X's cells are held at `write`, the same cells and the same counts, each tagged `internal` in the map:
              `assert !((perm(C.v_T) != write) || (perm(C.d_T) != write))`  or  `assert forall k: Int :: { .. } ((0 <= k) && (k < N)) ==> acc(loc(block_of(r), k).v_T)` (and d_T)
            `--no-rows` (the planning's spike, which has none) accepts a freeze without them (and only the first one of a local).  Both groups are removed, and the
            `fz__<n> := loc(member(..X..), 0)` lines directly before the rows (a structure's array members) with their `var fz__<n>: Ref` declarations.
            A quantified `exhale` is no freeze.
  method    `method fz_arr_T` is removed only where its text is exactly `fz_method(T)` (with the empty body), the line before it is empty (no trusted tag),
            its map rows are all `internal`, the file calls it, and every call of it was removed as a freeze.
  amounts   `aw_v<a>__<n> := (CAP) ? (write / 2) : perm(R.v_T)` (and aw_d with d_T) is turned back to `aw_.. := perm(R.f)` (record 0078 item 2: a loop's written `reads(*c)` takes at most the const share),
            behind the freeze of a local whose scalar leaf has a cell of the field f.  CAP is `(write / 2) < perm(R.f)`, the same R and f, or that behind `!(N) && `, where every conjunct of N is
            `R != X` or `G ==> (R != X)` and one X is rooted at such a local.
  switch edges   a local's LAST freeze in the method's text is its own; every earlier one must stand directly before a `goto l_brk__n` (other locals' freezes may stand between), one `n` for all, whose
            label stands behind the local's own freeze, and then every `goto l_brk__n` before the local's own freeze must carry one; else the earlier ones stay.
  exits     of a frozen X, after its own freeze in the method's text: `assert !(..)` whose every permission atom is `perm(C.f) != (write / 2)` (C of X) with the liveness atom of X, or with none where
            every C is a structure's member place `loc(member(..` (a structure's leaf rows); `exhale (acc(C.v_T, write / 2) && ..) && acc(lvloc(block_of(X)).lv)`, or the member cells alone (a structure
            with array members); `assert|exhale|invariant forall .. ==> acc(C.f, write / 2)`.  The amount is taken out.  The exact row of an array exit,
            `assert perm(loc(block_of(E), 0).v_T) == (write / 2)`, tagged `internal`, directly behind the array's two marked rows at the half, is removed.
C is rooted at X: the one variable of the expression (through a `t__N := e` or `fz__N := e` assigned once); a row over two variables is none of the shapes.

Each removed freeze is printed with the source line of its declaration (from the map of its `internal` row); a line without `const`/`constexpr` near it is a PROBLEM (the text cannot show that a local is a `const` object:
read it).  Rows of a frozen local still at `write` behind its freeze are printed as notes (a jump before the freeze states `write`): they are base rows, so they cannot hide a change.  Exits 1 on anything not explained.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOTS = re.compile(r"/home/[\w.-]+/(?:[\w.-]+/)*?\.claude/worktrees/s15/(?:build/s15/s1/[\w.-]+-wt/)?")
IDENT = re.compile(r"(?<![.\w])[A-Za-z_]\w*(?![\w(])")
NOT_ROOT = {"k", "j", "l", "write", "none", "wildcard", "null", "true", "false", "Int", "Ref", "Perm", "Bool", "Block", "forall"}
FORALL = re.compile(r"(assert|exhale|invariant) forall (?:[a-z]: Int(?:, [a-z]: Int)*) :: \{ [^{}]* \} (.*) ==> acc\((.*)\.([vd]_\w+)(, write / 2)?\)")


def norm(s: str) -> str:
    return ROOTS.sub("W/", s)


def atoms(s: str, op: str) -> list[str]:
    """The operands of a tree of `op` in Viper's fully parenthesized text, the outer parentheses of each gone."""
    depth = 0
    for i, c in enumerate(s):
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        elif depth == 0 and s.startswith(op, i):
            return atoms(s[:i], op) + atoms(s[i + len(op):], op)
    if s.startswith("(") and s.endswith(")"):
        depth = 0
        for i, c in enumerate(s):
            depth += c == "("
            depth -= c == ")"
            if depth == 0:
                break
        if i == len(s) - 1:
            return atoms(s[1:-1], op)
    return [s]


class Method:
    def __init__(self, name: str):
        self.name = name
        self.temps: dict[str, str | None] = {}
        self.counts: dict[str, str] = {}  # a local array's variable -> the count of its allocation
        self.structs: dict[str, str] = {}  # a local structure's variable -> its allocation method
        self.lens: dict[str, dict[str, str]] = {}  # allocation method -> `member(r, i)` path -> count

    def root(self, expr: str) -> str | None:
        """The one variable a cell expression is rooted at, through temporaries assigned once; None when there is none or more than one."""
        names = {n for n in IDENT.findall(expr) if n not in NOT_ROOT}
        out: set[str] = set()
        for n in names:
            seen = set()
            while n.startswith(("t__", "fz__")) and n not in seen:
                seen.add(n)
                rhs = self.temps.get(n)
                if rhs is None:
                    return None
                inner = {m for m in IDENT.findall(rhs) if m not in NOT_ROOT}
                if len(inner) != 1:
                    return None
                n = inner.pop()
            out.add(n)
        return out.pop() if len(out) == 1 else None


def fz_method(t: str) -> list[str]:
    """The exact lines of `fz_arr_<t>`, the freeze of an array of `t` (record 0078 item 2)."""
    over = "forall k: Int :: { loc(block_of(r), k) } ((0 <= k) && (k < n)) ==> "
    cell = "loc(block_of(r), k)."
    fields = (f"v_{t}", f"d_{t}")
    return ([f"method fz_arr_{t}(r: Ref, n: Int)"]
            + [f"  requires {over}acc({cell}{f})" for f in fields]
            + [f"  ensures {over}acc({cell}{f}, write / 2)" for f in fields]
            + [f"  ensures {over}({cell}{f} == old({cell}{f}))" for f in fields]
            + ["  decreases", "{", "}"])


def scalar_exhale(m: Method, s: str) -> tuple[str, list[str]] | None:
    """(X, cells) of `exhale acc(C.v_T, write / 2) && acc(C.d_T, write / 2)`."""
    if not s.startswith("exhale acc("):
        return None
    parts = atoms(s[len("exhale "):], " && ")
    if len(parts) != 2:
        return None
    got = [re.fullmatch(r"acc\((.*)\.([vd]_\w+), write / 2\)", p) for p in parts]
    if not all(got) or got[0].group(1) != got[1].group(1) or got[0].group(2)[0] != "v" or got[1].group(2) != "d" + got[0].group(2)[1:]:
        return None
    x = m.root(got[0].group(1))
    return (x, [f"{got[0].group(1)}.{got[0].group(2)}", f"{got[1].group(1)}.{got[1].group(2)}"]) if x else None


def array_cells(block: str, t: str, count: str) -> list[str]:
    """The names of an array leaf's two cells, with the count: a row and a call that freeze the same cells give the same names."""
    return [f"loc(block_of({block}), k).{f}_{t}[{count}]" for f in ("v", "d")]


def allocated(m: Method, block: str) -> str | None:
    """The count of the array whose first slot is `block`, by its allocation: a local array's variable, or `fz__n` bound to a structure's array member."""
    if block in m.counts:
        return m.counts[block]
    mm = re.fullmatch(r"loc\((member\(.*, \d+\)), 0\)", m.temps.get(block) or "")
    if not mm:
        return None
    x = m.root(mm.group(1))
    if x is None or x not in m.structs:
        return None
    return m.lens.get(m.structs[x], {}).get(re.sub(rf"\b{x}\b", "r", mm.group(1)))


def freeze_call(m: Method, s: str) -> tuple[str, list[str]] | None:
    """(X, cells) of `fz_arr_T(r, N)` where N is the count the array at r was allocated with."""
    mm = re.fullmatch(r"fz_arr_(\w+)\((\w+), (\d+)\)", s)
    if not mm or allocated(m, mm.group(2)) != mm.group(3):
        return None
    x = m.root(f"loc(block_of({mm.group(2)}), k)")
    return (x, array_cells(mm.group(2), mm.group(1), mm.group(3))) if x else None


def freeze_row(m: Method, s: str) -> tuple[str, list[str]] | None:
    """(X, cells) of a row that X's cells are held at `write`."""
    mm = FORALL.fullmatch(s)
    if mm and mm.group(1) == "assert" and not mm.group(5):
        x = m.root(mm.group(3))
        n = re.fullmatch(r"\(\(0 <= k\) && \(k < (\d+)\)\)", mm.group(2))
        return (x, [f"{mm.group(3)}.{mm.group(4)}[{n.group(1)}]"]) if x and n else None
    if not (s.startswith("assert !(") and s.endswith(")")):
        return None
    parts = atoms(s[len("assert !("):-1], " || ")
    got = [re.fullmatch(r"perm\((.*)\.([vd]_\w+)\) != write", p) for p in parts]
    if len(got) != 2 or not all(got) or got[0].group(1) != got[1].group(1) or got[0].group(2)[0] != "v" or got[1].group(2) != "d" + got[0].group(2)[1:]:
        return None
    x = m.root(got[0].group(1))
    return (x, [f"{g.group(1)}.{g.group(2)}" for g in got]) if x else None


def implies_at(e: str) -> int:
    """Where the outermost `==>` of a fully parenthesized implication stands, or -1."""
    depth = 0
    for i, c in enumerate(e):
        depth += c == "("
        depth -= c == ")"
        if depth == 0 and e.startswith(" ==> ", i):
            return i
    return -1


def unparen(e: str) -> str:
    return atoms(e, "\0")[0]


def capped_amount(m: Method, s: str, cells: set[str]) -> str | None:
    """The line without the cap, when `s` is a loop's written `reads` amount capped at the const share behind the freeze of the cells `cells`."""
    mm = re.fullmatch(r"(aw_([vd])\d+__\d+) := (.+) \? \(write / 2\) : perm\((.*)\.([vd]_\w+)\)", s)
    if not mm or mm.group(2) != mm.group(5)[0]:
        return None
    name, cap, recv, field = mm.group(1), mm.group(3), mm.group(4), mm.group(5)
    # the frozen locals with a cell of this field: a flag's cell goes with its value's
    value = "v" + field[1:]
    frozen = {m.root(c[: -len(value) - 1]) for c in cells if c.endswith("." + value)} - {None}
    if not frozen or not (cap.startswith("(") and cap.endswith(")")):
        return None
    parts = atoms(cap, " && ")
    if not parts or parts[-1] != f"(write / 2) < perm({recv}.{field})" or len(parts) > 2:
        return None
    if len(parts) == 2:
        if not (parts[0].startswith("!(") and parts[0].endswith(")")):
            return None
        compared = False
        for g in atoms(parts[0][2:-1], " && "):
            at = implies_at(g)
            ne = atoms(unparen(g[at + 5:]) if at >= 0 else g, " != ")
            if len(ne) != 2 or ne[0] != recv:
                return None
            compared = compared or m.root(ne[1]) in frozen
        if not compared:
            return None
    return f"{name} := perm({recv}.{field})"


def member_place(atom: str) -> bool:
    """Whether a permission atom is over a structure's leaf, a cell `loc(member(..), ..)`."""
    return re.match(r"(?:perm|acc)\(loc\(member\(", atom) is not None


def exact_row(m: Method, lines: list[str], i: int, frozen: set[str]) -> str | None:
    """X when lines[i] is the exact row of a frozen array's exit, behind the array's two marked rows at the half."""
    mm = re.fullmatch(r"assert perm\(loc\(block_of\((.*)\), 0\)\.(v_\w+)\) == \(write / 2\)", lines[i].strip())
    if not mm or i < 2:
        return None
    for back, field in ((2, mm.group(2)), (1, "d" + mm.group(2)[1:])):
        r = FORALL.fullmatch(lines[i - back].strip())
        if not r or r.group(1) != "assert" or not r.group(5) or r.group(3) != f"loc(block_of({mm.group(1)}), k)" or r.group(4) != field:
            return None
    x = m.root(mm.group(1))
    return x if x in frozen else None


def exit_rewrite(m: Method, s: str, frozen: set[str]) -> tuple[str, str] | None:
    """(X, the line at `write`) when `s` is a row of a frozen X that states the const share."""
    mm = FORALL.fullmatch(s)
    if mm:
        x = m.root(mm.group(3))
        if x in frozen and mm.group(5):
            return x, s[: s.rindex(", write / 2)")] + ")"
        return None
    if s.startswith("assert !(") and s.endswith(")"):
        parts = atoms(s[len("assert !("):-1], " || ")
        x = None
        live = False
        cells = 0
        for p in parts:
            lv = re.fullmatch(r"perm\(lvloc\(block_of\((\w+)\)\)\.lv\) != write", p)
            if lv:
                live, x = True, x or lv.group(1)
                if x != lv.group(1):
                    return None
                continue
            c = re.fullmatch(r"perm\((.*)\.[vd]_\w+\) != \(write / 2\)", p)
            if not c:
                return None
            r = m.root(c.group(1))
            if r is None or (x is not None and r != x):
                return None
            x, cells = r, cells + 1
        if cells and x in frozen and (live or all(member_place(p) for p in parts)):
            return x, s.replace("!= (write / 2))", "!= write)")
        return None
    if s.startswith("exhale "):
        parts = atoms(s[len("exhale "):], " && ")
        x = None
        live = False
        cells = 0
        for p in parts:
            lv = re.fullmatch(r"acc\(lvloc\(block_of\((\w+)\)\)\.lv\)", p)
            if lv:
                if x is not None and x != lv.group(1):
                    return None
                live, x = True, lv.group(1)
                continue
            c = re.fullmatch(r"acc\((.*)\.[vd]_\w+, write / 2\)", p)
            if not c:
                return None
            r = m.root(c.group(1))
            if r is None or (x is not None and r != x):
                return None
            x, cells = r, cells + 1
        if cells and x in frozen and (live or all(member_place(p) for p in parts)):
            # every `write / 2` of the row is on an atom checked above
            return x, s.replace(", write / 2)", ")")
    return None


def stale_row(m: Method, s: str, frozen: set[str]) -> str | None:
    """X when `s` is a row that states the whole permission of a frozen X at `write`."""
    mm = FORALL.fullmatch(s)
    if mm:
        x = m.root(mm.group(3))
        return x if x in frozen and not mm.group(5) else None
    if not (s.startswith("assert !(") and s.endswith(")")):
        return None
    got: set[str | None] = set()
    cells = 0
    for p in atoms(s[len("assert !("):-1], " || "):
        lv = re.fullmatch(r"perm\(lvloc\(block_of\((\w+)\)\)\.lv\) != write", p)
        c = re.fullmatch(r"perm\((.*)\.[vd]_\w+\) != write", p)
        if lv:
            got.add(lv.group(1))
        elif c:
            got.add(m.root(c.group(1)))
            cells += 1
        else:
            return None
    x = got.pop() if len(got) == 1 else None
    return x if cells and x in frozen else None


class Result:
    def __init__(self):
        self.drop: set[int] = set()
        self.lines: list[str] = []
        self.freezes: list[tuple[str, str, int, list[int]]] = []  # method, local, line of the first exhale, lines of the rows
        self.rewritten = 0
        self.stale: list[str] = []


def freeze_at(m: Method, lines: list[str], i: int, taken: set[int], tags: dict[int, list[str]] | None, no_rows: bool) -> dict | None:
    """The freeze whose first `exhale` or `fz_arr_` call is lines[i]: its local, those lines, its rows and the `fz__` lines before them; None when lines[i] starts none."""

    def gives(k: int) -> tuple[str, list[str]] | None:
        s = lines[k].strip()
        c = freeze_call(m, s)
        if c and tags is not None and tags.get(k + 1) != ["internal"]:
            return None
        return c or scalar_exhale(m, s)

    e = gives(i)
    if not e:
        return None
    x, cells = e[0], list(e[1])
    exhales = [i]
    j = i + 1
    while j < len(lines):
        f = gives(j)
        if not f or f[0] != x:
            break
        cells += f[1]
        exhales.append(j)
        j += 1
    rows: list[int] = []
    have: list[str] = []
    k = i - 1
    while k >= 0 and sorted(have) != sorted(cells):
        r = freeze_row(m, lines[k].strip())
        if not r or r[0] != x or k in taken or (tags is not None and tags.get(k + 1) != ["internal"]):
            break
        rows.insert(0, k)
        have = r[1] + have
        k -= 1
    # each cell once, value and flag together
    once = len(cells) == len(set(cells)) and {c.replace(".v_", ".d_") for c in cells} == {c for c in cells if ".d_" in c}
    if not (once and ((rows and sorted(have) == sorted(cells)) or (no_rows and not rows))):
        return None
    temps: list[tuple[int, str]] = []
    while rows and k >= 0:
        t = re.fullmatch(r"(fz__\d+) := (loc\(member\(.*\), 0\))", lines[k].strip())
        if not t or m.root(t.group(2)) != x or not any(re.search(rf"\b{t.group(1)}\b", lines[r]) for r in rows):
            break
        temps.insert(0, (k, t.group(1)))
        k -= 1
    return {"x": x, "cells": [c for c in cells if not c.endswith("]")], "exhales": exhales, "rows": rows, "temps": temps, "end": exhales[-1] + 1}


def own_and_edges(lines: list[str], end: int, found: list[dict]) -> tuple[list[dict], list[str]]:
    """The freezes of one method that are removed: of each local its last one, and the earlier ones when all stand before the edges of one `switch`."""
    starts = {min([*[t[0] for t in f["temps"]], *f["rows"], *f["exhales"]]): f for f in found}

    def goto_after(f: dict) -> str | None:
        k = f["end"]
        while k in starts:
            k = starts[k]["end"]
        g = re.fullmatch(r"goto (l_brk__\d+)", lines[k].strip()) if k < len(lines) else None
        return g.group(1) if g else None

    kept: list[dict] = []
    notes: list[str] = []
    by: dict[str, list[dict]] = {}
    for f in found:
        by.setdefault(f["x"], []).append(f)
    for x, all_ in by.items():
        own = all_[-1]
        kept.append(own)
        edges = all_[:-1]
        if not edges:
            continue
        labels = {goto_after(f) for f in edges}
        if len(labels) != 1 or None in labels:
            notes.append(f"a second freeze of {x} that stands before no `goto l_brk__n` of one switch")
            continue
        label = labels.pop()
        first = min(min([*[t[0] for t in f["temps"]], *f["rows"], *f["exhales"]]) for f in all_)
        behind = any(lines[k].strip() == f"label {label}" for k in range(own["end"], end))

        def carries(k: int) -> bool:
            # the freeze of x stands directly before line k, other freezes of the run between
            while True:
                prev = [f for f in found if f["end"] == k]
                if not prev:
                    return False
                if prev[0]["x"] == x:
                    return True
                k = min([*[t[0] for t in prev[0]["temps"]], *prev[0]["rows"], *prev[0]["exhales"]])

        start_of_method = next((k for k in range(first, -1, -1) if re.match(r"(?:method|predicate|function) ", lines[k])), 0)
        own_start = min([*[t[0] for t in own["temps"]], *own["rows"], *own["exhales"]])
        bare = [k for k in range(start_of_method, own_start) if lines[k].strip() == f"goto {label}" and not carries(k)]
        if not behind or bare:
            notes.append(f"the switch edges of {x}: " + ("no `label " + label + "` behind its own freeze" if not behind else f"`goto {label}` at line {bare[0] + 1} carries no freeze of it"))
            continue
        kept += edges
    return kept, notes


def invert_lines(lines: list[str], tags: dict[int, list[str]] | None, no_rows: bool) -> Result:
    res = Result()
    res.lines = list(lines)
    n = len(lines)
    # the methods, and their temporaries assigned once
    heads = [(i, h.group(1)) for i, raw in enumerate(lines) for h in [re.match(r"(?:method|predicate|function) (\w+)", raw)] if h]
    lens: dict[str, dict[str, str]] = {}
    for hi, (start, name) in enumerate(heads):
        for raw in lines[start:heads[hi + 1][0] if hi + 1 < len(heads) else n]:
            e = re.fullmatch(r"\s*ensures len\((member\(.*, \d+\))\) == (\d+)", raw)
            if e:
                lens.setdefault(name, {})[e.group(1)] = e.group(2)
    for hi, (start, name) in enumerate(heads):
        end = heads[hi + 1][0] if hi + 1 < len(heads) else n
        m = Method(name)
        m.lens = lens
        for raw in lines[start:end]:
            a = re.fullmatch(r"\s*(v_\w+) := alloc_arr_\w+\((\d+)\)", raw)
            if a:
                m.counts[a.group(1)] = a.group(2)
            a = re.fullmatch(r"\s*(v_\w+) := (alloc_struct_\w+)\(\)", raw)
            if a:
                m.structs[a.group(1)] = a.group(2)
        for raw in lines[start:end]:
            a = re.fullmatch(r"\s*((?:t|fz)__\d+) := (.+)", raw)
            if a:
                m.temps[a.group(1)] = None if a.group(1) in m.temps else a.group(2)
        found: list[dict] = []
        taken: set[int] = set()
        i = start + 1
        while i < end:
            f = freeze_at(m, lines, i, taken, tags, no_rows)
            if f and not (no_rows and any(g["x"] == f["x"] for g in found)):
                found.append(f)
                taken.update(f["rows"], f["exhales"])
                i = f["end"]
            else:
                i += 1
        removed, notes = own_and_edges(lines, end, found)
        res.stale += [f"{name}: {t}" for t in notes]
        own_end: dict[str, int] = {}
        temp_names: set[str] = set()
        for f in removed:
            own_end[f["x"]] = max(own_end.get(f["x"], 0), f["end"])
            res.drop.update(f["rows"], f["exhales"], [t[0] for t in f["temps"]])
            temp_names.update(t[1] for t in f["temps"])
        for f in sorted(removed, key=lambda f: f["exhales"][0]):
            res.freezes.append((name, f["x"], f["exhales"][0] + 1, [k + 1 for k in f["rows"]]))
        for k in range(start + 1, end):
            if k in res.drop:
                continue
            raw = lines[k]
            s = raw.strip()
            frozen = {x for x, e in own_end.items() if e <= k}
            x = exact_row(m, lines, k, frozen)
            if x and (tags is None or tags.get(k + 1) == ["internal"]):
                res.drop.add(k)
                res.rewritten += 1
                continue
            cells = {c for f in removed if f["x"] in frozen for c in f["cells"]}
            g = capped_amount(m, s, cells) if cells else None
            r2 = exit_rewrite(m, s, frozen)
            if g:
                res.lines[k] = raw[: len(raw) - len(raw.lstrip())] + g
                res.rewritten += 1
            elif r2:
                res.lines[k] = raw[: len(raw) - len(raw.lstrip())] + r2[1]
                res.rewritten += 1
            else:
                x = stale_row(m, s, frozen)
                if x:
                    res.stale.append(f"{name}: line {k + 1}: a row of {x} still at `write` behind its freeze: {s[:120]}")
        # the declarations of the removed `fz__` temporaries, where nothing left names them
        for t in temp_names:
            uses = [k for k in range(start, end) if k not in res.drop and re.search(rf"\b{t}\b", lines[k])]
            if len(uses) == 1 and lines[uses[0]].strip() == f"var {t}: Ref":
                res.drop.add(uses[0])
    # the methods of the freeze, each only as a whole and only when nothing but freezes called it
    for start, name in heads:
        t = name.removeprefix("fz_arr_")
        if t == name:
            continue
        body = fz_method(t)
        size = len(body)
        calls = [k for k, raw in enumerate(lines) if re.match(rf"\s*fz_arr_{t}\(", raw)]
        if (lines[start:start + size] == body and start > 0 and lines[start - 1] == "" and start + size < n and lines[start + size] == ""
                and calls and all(k in res.drop for k in calls)
                and (tags is None or all(set(tags.get(k + 1, [])) <= {"internal"} for k in range(start, start + size)))):
            res.drop.update(range(start, start + size + 1))
    return res


def read_map(path: Path) -> tuple[list[str], dict[int, list[list[str]]]]:
    head: list[str] = []
    rows: dict[int, list[list[str]]] = {}
    for line in path.read_text().split("\n"):
        f = line.split("\t")
        if len(f) >= 6 and f[0].isdigit():
            rows.setdefault(int(f[0]), []).append(f[1:])
        elif line and not line.startswith("# run-id"):
            head.append(norm(line))
    return head, rows


def declaration_line(row: list[str]) -> tuple[str, bool]:
    """(`file:line text`, whether the line or the one before says const/constexpr) of a map row (errid, tag, file, line, column, message, ...)."""
    try:
        src = Path(row[2]).read_text().split("\n")
        at = int(row[3])
        text = src[at - 1].strip()
        near = " ".join(src[max(at - 2, 0):at])
        return f"{Path(row[2]).name}:{at}: {text[:90]}", bool(re.search(r"\b(const|constexpr|CERASTES_CONST\w*)\b", near))
    except (OSError, IndexError, ValueError):
        return f"{row[2]}:{row[3]} (unreadable)", False


def invert(base: Path, new: Path, no_rows: bool) -> tuple[list[str], list[str]]:
    """(what was removed, the problems) of one pair of files."""
    old = norm(base.read_text()).split("\n")
    cur_raw = new.read_text().split("\n")
    bm, nm = Path(str(base) + ".map"), Path(str(new) + ".map")
    if bm.exists() != nm.exists():
        return [], ["one side has a map and the other has not"]
    new_rows: dict[int, list[list[str]]] = {}
    new_head: list[str] = []
    old_rows: dict[int, list[list[str]]] = {}
    old_head: list[str] = []
    tags: dict[int, list[str]] | None = None
    if nm.exists():
        new_head, new_rows = read_map(nm)
        old_head, old_rows = read_map(bm)
        tags = {k: [r[1] for r in v] for k, v in new_rows.items()}
    res = invert_lines(cur_raw, tags, no_rows)
    problems: list[str] = []
    what: list[str] = []
    kept = [i for i in range(len(cur_raw)) if i not in res.drop]
    out = [norm(res.lines[i]) for i in kept]
    for method, x, at, rows in res.freezes:
        note = f"{method}: froze {x} (exhale at new L{at})"
        if tags is not None and rows:
            text, is_const = declaration_line(new_rows[rows[0]][0])
            note += f" {text}"
            if not is_const:
                problems.append(f"{method}: the frozen {x} is not declared `const` or `constexpr` on its line: {text}")
        what.append(note)
    if out != old:
        k = next((k for k, (a, b) in enumerate(zip(out, old)) if a != b), min(len(out), len(old)))
        problems.append(f"the Viper differs beyond the freeze at base line {k + 1} (new line {kept[k] + 1 if k < len(kept) else '-'}; {len(out)} lines after the inverse, {len(old)} in the base): "
                        f"new `{out[k].strip()[:160] if k < len(out) else '<end>'}` base `{old[k].strip()[:160] if k < len(old) else '<end>'}`")
    if nm.exists():
        renumbered = {n + 1: [[norm(c) for c in r] for r in new_rows[i + 1]] for n, i in enumerate(kept) if i + 1 in new_rows}
        wanted = {k: [[norm(c) for c in r] for r in v] for k, v in old_rows.items()}
        if renumbered != wanted or new_head != old_head:
            keys = sorted(set(renumbered) | set(wanted))
            k = next((k for k in keys if renumbered.get(k) != wanted.get(k)), 0)
            problems.append(f"the map differs at base line {k}: new {renumbered.get(k)} base {wanted.get(k)}")
    if not res.freezes:
        problems.append("differs, and nothing in it is a freeze")
    what.append(f"{res.rewritten} row(s) behind a freeze back to `write`")
    what += res.stale
    return what, problems


def same(b: Path, n: Path) -> bool:
    if norm(b.read_text()) != norm(n.read_text()):
        return False
    bm, nm = Path(str(b) + ".map"), Path(str(n) + ".map")
    if bm.exists() != nm.exists():
        return False
    if not bm.exists():
        return True
    bh, br = read_map(bm)
    nh, nr = read_map(nm)
    norm_rows = lambda d: {k: [[norm(c) for c in r] for r in v] for k, v in d.items()}
    return bh == nh and norm_rows(br) == norm_rows(nr)


def main(argv: list[str]) -> int:
    no_rows = "--no-rows" in argv
    args = [a for a in argv[1:] if a != "--no-rows"]
    if len(args) != 2:
        print(__doc__.split("\n")[0], file=sys.stderr)
        return 2
    base, new = Path(args[0]), Path(args[1])
    if base.is_file() != new.is_file():
        print("two files or two directories", file=sys.stderr)
        return 2
    only_base: list[str] = []
    only_new: list[str] = []
    if base.is_file():
        pairs = [(new.name, base, new)]
    else:
        bt = {str(p.relative_to(base)) for p in base.rglob("*.vpr")}
        nt = {str(p.relative_to(new)) for p in new.rglob("*.vpr")}
        if not bt or not nt:
            print("no .vpr file in one of the trees", file=sys.stderr)
            return 2
        only_base, only_new = sorted(bt - nt), sorted(nt - bt)
        pairs = [(r, base / r, new / r) for r in sorted(bt & nt)]
    changed: list[str] = []
    failed = 0
    for rel, b, n in pairs:
        if same(b, n):
            continue
        what, problems = invert(b, n, no_rows)
        changed.append(rel)
        print(f"{rel}: " + ("explained" if not problems else "NOT explained"))
        for w in what:
            print("    " + w)
        for p in problems[:12]:
            print("    PROBLEM " + p)
        failed += bool(problems)
    programs = sorted({re.sub(r"\.(c23|c17|c11|c\+\+20)\.vpr$", "", r) for r in changed})
    print(f"compared {len(pairs)} .vpr files; changed: {len(changed)} files of {len(programs)} programs; NOT explained: {failed}")
    for p in programs:
        print("  ", p)
    for label, only in (("only in base", only_base), ("only in new", only_new)):
        print(f"{label}: {len(only)}")
        for x in only[:50]:
            print("  ", x)
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
