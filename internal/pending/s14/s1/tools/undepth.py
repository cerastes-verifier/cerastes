#!/usr/bin/env python3
"""undepth.py <deeper> <new>: question 1420's proof (S14): in a function with a kept walk a fold on demand may close fewer nodes.  <deeper> is k1's Viper (the walk's lines proved by unwand.py
against the base), <new> the same programs' Viper with the lower depth; two regeneration directories, or two .vpr files.

For every .vpr (and .vpr.map) that both sides hold and that differs: in every METHOD THAT HAS A KEPT WALK (`w_p_N := v`), the folds of <deeper> (every fold on demand, `if (perm(Q(A)) < write)
{ ... fold acc(Q(A), write) }`, a jump's and a give-back's included, and every step, `if (X != w_p_N) {`) are cut down to the depth that <new> has for that predicate in that method, and the
result must be <new>, byte for byte, the map too (worktree paths normalized).  Cutting a fold down to depth d takes out exactly record 0073 item 17's nested blocks below level d (each known by its
whole head over its link) and, at the level that is now the last, puts each link's held and liveness rows back behind the fold of its empty instance; the map's rows of what stays keep their text
but for the three that name a depth: the held rows' advice (at the new last level: "cerastes folds one node back" or "<d> nodes back here", where the deeper fold's last level had advice; a kept
walk's step and give-back have none) and, at depth 1, "the open nodes back on demand" and "folding it back needs".

Nothing else may differ.  Also reported: folds of one predicate with two depths in one method (a block dropped at one place only), a depth that rises, a change in a method with no walk.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from unnest import REWORD, HELD_ADVICE, empty_fold_link, nested_head  # noqa: E402
from unwand import Node, norm, parse, read_map  # noqa: E402

ROOT = re.compile(r"if \(perm\((PL_\w+)\((.+)\)\) < write\) \{")
STEP = re.compile(r"if \([A-Za-z_]\w* != (w_p_\d+)\) \{")
FOLD = re.compile(r"fold acc\((PL_\w+)\((.+)\), write\)")
WALK = re.compile(r"\s*w_p_\d+ := ")
FLAG = re.compile(r"\s*(var w_r_\d+: Bool|w_r_\d+ := (true|false))\s*$")
GUARD = re.compile(r"(\s*)if \(w_r_(\d+) && \(perm\((.*)\) > none\)\) \{")


class Bad(Exception):
    pass


def nested(node: Node, a: str) -> str | None:
    """The link value V when `node` is item 17's nested block over a link of `a`."""
    if node.kids is None or not node.kids or node.kids[-1].kids is not None:
        return None
    m = FOLD.fullmatch(node.kids[-1].text)
    if not m or not m.group(2).startswith(f"loc(member({a}, ") or node.text != nested_head(a, m.group(2), m.group(1)):
        return None
    return m.group(2)


def depth(kids: list[Node], a: str) -> int:
    levels = [1]
    for k in kids:
        v = nested(k, a)
        if v is not None:
            levels.append(1 + depth(k.kids, v))
    return max(levels)


class Fold:
    """One fold of a method: a fold on demand (a: the pointer it closes) or a step's block (a: w_p_N)."""

    def __init__(self, node: Node, a: str, pred: str):
        self.node, self.a, self.pred = node, a, pred
        self.depth = depth(node.kids, a)


def step_pred(nodes: list[Node], wp: str) -> str | None:
    for n in nodes:
        m = FOLD.fullmatch(n.text) if n.kids is None else None
        if m and m.group(2) == wp:
            return m.group(1)
        if n.kids is not None:
            found = step_pred(n.kids, wp)
            if found:
                return found
    return None


def methods(lines: list[str]) -> list[tuple[str, list[Node], bool]]:
    """(name, body, has a kept walk) of every method with a body, in order."""
    out: list[tuple[str, list[Node], bool]] = []
    name = None
    for node in parse(lines):
        s = node.text
        if node.kids is None:
            m = re.match(r"method (\w+)", s)
            if m:
                name = m.group(1)
        elif s == "{" and name:
            walk = any(WALK.match(lines[i]) for i in node.lines())
            out.append((name, node.kids, walk))
            name = None
    return out


def folds_of(body: list[Node]) -> list[Fold]:
    out: list[Fold] = []

    def scan(nodes: list[Node]) -> None:
        steps: dict[str, str] = {}
        for n in nodes:
            if n.kids is None:
                continue
            m = ROOT.fullmatch(n.text)
            if m and n.kids and n.kids[-1].kids is None and n.kids[-1].text == f"fold acc({m.group(1)}({m.group(2)}), write)":
                if m.group(2) != "null":  # a hand-over of the literal NULL has depth 1
                    out.append(Fold(n, m.group(2), m.group(1)))
                continue
            s = STEP.fullmatch(n.text)
            if s:
                pred = step_pred(n.kids, s.group(1)) or steps.get(s.group(1))
                if pred:
                    steps[s.group(1)] = pred
                    out.append(Fold(n, s.group(1), pred))
                    continue
            scan(n.kids)

    scan(body)
    return out


def depths(rel: str, side: str, name: str, folds: list[Fold]) -> dict[str, int]:
    """Per predicate the one depth of the method's folds."""
    out: dict[str, set[int]] = {}
    for f in folds:
        out.setdefault(f.pred, set()).add(f.depth)
    for pred, ds in out.items():
        if len(ds) != 1:
            where = ", ".join(f"line {f.node.idx + 1}: {f.depth}" for f in folds if f.pred == pred)
            raise Bad(f"{side}: {name}: the folds of {pred} have the depths {sorted(ds)} ({where[:300]})")
    return {p: next(iter(ds)) for p, ds in out.items()}


class Cut:
    """The deeper file's lines with some folds cut down: `items` of a fold's body are (line index of the deeper file)."""

    def __init__(self, lines: list[str], rows: dict[int, list[list[str]]]):
        self.lines, self.rows = lines, rows
        self.drop: set[int] = set()
        self.order: dict[int, list[int]] = {}  # the index of a fold's head -> the lines of its body, in the new order
        self.edit: dict[int, list[tuple[str, str]]] = {}  # line -> replacements in its map texts
        self.append: dict[int, str] = {}  # line -> what is appended to its map texts

    def last_level_advice(self, kids: list[Node], a: str) -> bool:
        deeper = [k for k in kids if nested(k, a) is not None]
        if deeper:
            return any(self.last_level_advice(k.kids, nested(k, a)) for k in deeper)
        return any(HELD_ADVICE.search(r[5]) for k in kids if k.kids is None for r in self.rows.get(k.idx + 1, []))

    def body(self, kids: list[Node], a: str, levels: int, advice: str | None) -> list[int]:
        """The line indexes of the body `kids` (over `a`) cut to `levels` levels."""
        blocks = [(k, nested(k, a)) for k in kids if nested(k, a) is not None]
        if levels > 1:
            out: list[int] = []
            for k in kids:
                v = nested(k, a)
                if v is None:
                    out += k.lines()
                else:
                    out += [k.idx, *self.body(k.kids, v, levels - 1, advice), k.close]
            return out
        held: dict[str, tuple[Node, Node]] = {}
        for i in range(len(kids) - 1):
            m = re.fullmatch(r"assert \(" + re.escape(a) + r" != null\) ==> \(perm\(PL_\w+\((.+)\)\) >= write\)", kids[i].text)
            if m and kids[i + 1].text == f"assert ({a} != null) ==> (({m.group(1)} != null) ==> (perm(lvloc(block_of({m.group(1)})).lv) == write))":
                held[m.group(1)] = (kids[i], kids[i + 1])
        links = [v for _, v in blocks] if blocks else []
        if blocks:
            missing = [v for v in links if v not in held]
            if missing:
                raise Bad(f"line {blocks[0][0].idx + 1}: no held and liveness rows for the link {missing[0][:80]}")
        if advice:
            for v, (row, _) in held.items():
                self.append[row.idx] = advice
        if not blocks:
            return [i for k in kids for i in k.lines()]
        empties = {empty_fold_link(k, a): k for k in kids if empty_fold_link(k, a) is not None}
        moved = {n.idx for v in links if v in empties for n in held[v]}
        out = []
        for k in kids:
            if nested(k, a) is not None or k.idx in moved:
                continue
            out += k.lines()
            v = empty_fold_link(k, a)
            if v in links:
                out += [held[v][0].idx, held[v][1].idx]
        return out

    def cut(self, f: Fold, to: int) -> None:
        advice = None
        if self.last_level_advice(f.node.kids, f.a):
            advice = (": cerastes folds one node back" if to == 1 else f": cerastes folds {to} nodes back here") + ", write `CERASTES_FOLD` for the nodes beyond"
        inner = f.node.lines()[1:-1]
        new = self.body(f.node.kids, f.a, to, advice)
        self.order[f.node.idx] = new
        self.drop.update(inner)
        if to == 1:
            for i in new:
                self.edit[i] = REWORD

    def result(self) -> tuple[list[str], dict[int, list[list[str]]]]:
        out: list[int] = []
        for i in range(len(self.lines)):
            if i in self.drop:
                continue
            out.append(i)
            out += self.order.get(i, [])
        rows: dict[int, list[list[str]]] = {}
        for n, i in enumerate(out):
            if i + 1 not in self.rows:
                continue
            new = [list(r) for r in self.rows[i + 1]]
            for r in new:
                for x, y in self.edit.get(i, []):
                    r[5] = r[5].replace(x, y)
                if i in self.append:
                    r[5] = HELD_ADVICE.sub("", r[5]) + self.append[i]
            rows[n + 1] = new
        return [self.lines[i] for i in out], rows


def flags(lines: list[str]) -> list[str]:
    """Question 1417's form, read on a file that has it: per walk `var w_r_N: Bool` right behind `var w_c_N: Ref`, `w_r_N := false` right behind every `w_c_N := null`, `w_r_N := true` right behind
    `w_h_N := v` before the entry's `package`, and every give-back guarded by `w_r_N`.  Anything else about w_r is reported."""
    out: list[str] = []
    want: dict[int, str] = {}
    for i, line in enumerate(lines):
        s = line.strip()
        m = re.fullmatch(r"var w_c_(\d+): Ref", s)
        if m:
            want[i + 1] = f"var w_r_{m.group(1)}: Bool"
        m = re.fullmatch(r"w_c_(\d+) := null", s)
        if m:
            want[i + 1] = f"w_r_{m.group(1)} := false"
        m = re.fullmatch(r"w_h_(\d+) := (?!null$)\w+", s)
        if m:
            want[i + 1] = f"w_r_{m.group(1)} := true"
        if re.fullmatch(r"if \(perm\(acc\(PW_.*--\*.*\) > none\) \{", s):
            out.append(f"line {i + 1}: a give-back whose guard does not ask `w_r`")
        m = GUARD.fullmatch(line)
        if m and not (f"(w_c_{m.group(2)}), write) --* " in m.group(3) and m.group(3).endswith(f"(w_h_{m.group(2)}), write)")):
            out.append(f"line {i + 1}: a give-back guarded by another walk's `w_r`")
    for i, text in sorted(want.items()):
        if i >= len(lines) or lines[i].strip() != text:
            out.append(f"line {i + 1}: `{text}` is not here")
    out += [f"line {i + 1}: `{lines[i].strip()}` in a place question 1417 does not name" for i in range(len(lines)) if FLAG.match(lines[i]) and want.get(i) != lines[i].strip()]
    return out


def without_flags(lines: list[str], rows: dict[int, list[list[str]]]) -> tuple[list[str], dict[int, list[list[str]]]]:
    """A side with `w_r` taken out and the guards written without it, so that a deeper side without it (k1) compares."""
    keep = [i for i in range(len(lines)) if not FLAG.match(lines[i])]
    return [GUARD.sub(r"\1if (perm(\3) > none) {", lines[i]) for i in keep], {n + 1: rows[i + 1] for n, i in enumerate(keep) if i + 1 in rows}


def check(deeper: Path, new: Path) -> list[str]:
    """What was cut, per method; raises Bad on any other difference."""
    old_lines = [norm(l) for l in deeper.read_text().split("\n")]
    new_lines = [norm(l) for l in new.read_text().split("\n")]
    dm, nm = Path(str(deeper) + ".map"), Path(str(new) + ".map")
    if dm.exists() != nm.exists():
        raise Bad("one side has a map and the other has not")
    old_rows = read_map(dm) if dm.exists() else {}
    new_rows = read_map(nm) if nm.exists() else {}
    old_flag, new_flag = any(FLAG.match(l) for l in old_lines), any(FLAG.match(l) for l in new_lines)
    if old_flag and not new_flag:
        raise Bad("the deeper side has `w_r` and the new side has not")
    note: list[str] = []
    if new_flag:
        for side, ls in (("deeper", old_lines), ("new", new_lines)):
            problems = flags(ls) if any(FLAG.match(l) for l in ls) else []
            if problems:
                raise Bad(f"{side}: {problems[0]}")
        if not old_flag:
            new_lines, new_rows = without_flags(new_lines, new_rows)
            note.append("`w_r` (question 1417) read in its places and taken out of the new side")
    theirs = {name: (body, walk) for name, body, walk in methods(new_lines)}
    cut = Cut(old_lines, old_rows)
    what: list[str] = []
    for name, body, walk in methods(old_lines):
        if not walk or name not in theirs:
            continue
        before, after = folds_of(body), folds_of(theirs[name][0])
        d0, d1 = depths(str(deeper.name), "deeper", name, before), depths(str(new.name), "new", name, after)
        for pred, d in sorted(d0.items()):
            to = d1.get(pred, d)
            if to > d:
                raise Bad(f"{name}: the depth of the folds of {pred} rises from {d} to {to}")
            if to == d:
                continue
            chosen = [f for f in before if f.pred == pred]
            for f in chosen:
                cut.cut(f, to)
            what.append(f"{name}: {pred} d={d}->{to}, {len(chosen)} folds")
    out, rows = cut.result()
    if out != new_lines:
        k = next((k for k, (x, y) in enumerate(zip(out, new_lines)) if x != y), min(len(out), len(new_lines)))
        raise Bad(f"the Viper differs beyond the cut folds at line {k + 1} of the new file ({len(out)} lines after the cut, {len(new_lines)} there): cut `{out[k].strip()[:160] if k < len(out) else '<end>'}` new "
                  f"`{new_lines[k].strip()[:160] if k < len(new_lines) else '<end>'}`")
    if rows != new_rows:
        keys = sorted(set(rows) | set(new_rows))
        k = next(k for k in keys if rows.get(k) != new_rows.get(k))
        raise Bad(f"the map differs at line {k} of the new file: cut {rows.get(k)} new {new_rows.get(k)}")
    if not what and not note:
        raise Bad("differs, and no fold of a method with a walk is shallower")
    return what + note


def main(argv: list[str]) -> int:
    if len(argv) != 3:
        print(__doc__.split("\n")[0], file=sys.stderr)
        return 2
    deeper, new = Path(argv[1]), Path(argv[2])
    if deeper.is_file() != new.is_file():
        print("two files or two directories", file=sys.stderr)
        return 2
    only_old: list[str] = []
    only_new: list[str] = []
    if deeper.is_file():
        pairs = [(new.name, deeper, new)]
    else:
        ot = {str(p.relative_to(deeper)) for p in deeper.rglob("*.vpr")}
        nt = {str(p.relative_to(new)) for p in new.rglob("*.vpr")}
        if not ot or not nt:
            print("no .vpr file in one of the trees", file=sys.stderr)
            return 2
        only_old, only_new = sorted(ot - nt), sorted(nt - ot)
        pairs = [(r, deeper / r, new / r) for r in sorted(ot & nt)]
    changed, failed = [], 0
    for rel, a, b in pairs:
        am, bm = Path(str(a) + ".map"), Path(str(b) + ".map")
        if a.read_bytes() == b.read_bytes() and am.exists() == bm.exists() and (not am.exists() or norm(am.read_text()) == norm(bm.read_text())):
            continue
        changed.append(rel)
        try:
            what = check(a, b)
            print(f"{rel}: explained")
            for w in what:
                print("    " + w)
        except (Bad, ValueError) as e:
            failed += 1
            print(f"{rel}: NOT explained\n    PROBLEM {e}")
    print(f"compared {len(pairs)} .vpr files; changed: {len(changed)}; NOT explained: {failed}")
    for label, only in (("only in deeper", only_old), ("only in new", only_new)):
        print(f"{label}: {len(only)}")
        for x in only[:50]:
            print("  ", x)
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
