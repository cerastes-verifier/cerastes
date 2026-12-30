#!/usr/bin/env python3
"""unname.py NEW_TREE BASE_TREE [--list FILE] | unname.py IN.vpr OUT.vpr | unname.py --test

The inverse of record 0086 items 1 to 5 (Part A: the amounts a call lends) and of item 10 (c) (Part C: a pointer a loop
writes), for the proof that a program's Viper changed only as the items say.  Given a `.vpr` and its `.map` of the build
with them it gives back the text and the map of the build before.

First, item 10 (c): in an `assert` line of a method, `!((!(L)) || (!(W)))`, with `W` the well-formedness of one pointer
`P` as the printer writes it, `(p == null) || (((p == loc(block_of(p), offset_of(p))) && (0 <= offset_of(p))) &&
(offset_of(p) <= len(block_of(p))))`, becomes `L` where the row is that of a pointer passed at a call or returned.  A
store of a pointer into memory has had the same form since record 0040 and keeps it.  The text tells the two apart by
what takes `P` first after the row: a method call with `P` as a whole argument, or `res... := P`, is a pass or a
return; `X.field := P` is a store.  A copy (`t__<n> := P`, a local `:= P`, before the row or after it) stands for `P`.
A row whose `P` nothing takes, any other `W` (a structure's member lengths, say) and any other line are left, so the
comparison fails where one of them is new; no line is added or removed, so the map is as it was.  Then Part A:

  - an amount of a cell lend, `amt__<n>`, is put back where it is read (item 1), and its assignment and `var` go;
  - a step, `mn__<n>`, of a minimum is put back where it is read (item 2); a step under a guard `G ? v : write` is read
    only under the same guard;
  - a cap, a step `(x < c) ? x : c` with `c` the method's `amt_<j>` (item 3) or `((none < t__<m>) ? t__<m> : write)`
    (item 4) that only the amount and a further cap read, is dropped: it stands for `x`, a name or, in a first cap, a
    liveness amount less shares written out (`perm(L.lv) - (C ? s : none)`, question 2230);
  - a sum row of a call gets back the term between two sites of two different globals (item 5), and no other.

It changes only these shapes, and keeps every other line, so it also works on a file that another rule changed.  It stops
with an error on an `amt__` or `mn__` shape that it does not know: a name assigned twice or not at all, a statement between
an assignment and its read that could change a permission or a value, a name read after its call, a guarded step read
without its guard.  It is a proof tool, not a filter."""

from __future__ import annotations

import re
import sys
from pathlib import Path

CHECKOUT = re.compile(r"/[^\s\"]*?/\.claude/worktrees/[^/\s]+(?:/build/s19/s[12]/[A-Za-z0-9_-]+-(?:wt|test))?/")
NAME = re.compile(r"\b(?:amt__|mn__)\d+\b")
VAR = re.compile(r"^\s*var ((?:amt__|mn__)\d+): Perm$")
ASSIGN = re.compile(r"^(\s*)((?:amt__|mn__)\d+) := (.*)$")
# the lines that may stand between an assignment of a name and a line that reads it: a row, a binding of an amount, a case split
BETWEEN = re.compile(r"^\s*(?:assert |(?:amt__|mn__|t__)\d+ := |var |if \(.*\) \{(?: \})?$|\{$|\}$|\} else \{$|\} elseif |//|"
                     r"inhale .* // cerastes:inhale-ok the least share.*$)")
# a method call, `m(..)` or `x, y := m(..)`: the name decides (a function on a right side is no statement of this kind)
STATEMENT = re.compile(r"^\s*(?:[A-Za-z_][A-Za-z0-9_]*(?:, [A-Za-z_][A-Za-z0-9_]*)* := )?([A-Za-z_][A-Za-z0-9_]*)\(")
METHOD = re.compile(r"^method ([A-Za-z_][A-Za-z0-9_]*)\(")
ADDRESS = re.compile(r"^\s*(t__\d+) := ((?:loc|member)\(.*)$")
CAP_OPERAND = re.compile(r"^(?:amt_\d+|\(\(none < (t__\d+)\) \? \1 : write\))$")
TOP = ("method ", "function ", "predicate ", "domain ", "field ")
COPY = re.compile(r"^\s*(\S+) := (.*)$")
LOCAL = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
SUM_ROW = re.compile(r"^(\s*)assert (.*)$")
GLOBAL = re.compile(r"\bGB_[A-Za-z0-9_]+\(\)")


class Refused(Exception):
    pass


def group(s: str, i: int) -> int:
    """s[i] is `(`: the index after its `)`."""
    depth = 0
    for j in range(i, len(s)):
        if s[j] == "(":
            depth += 1
        elif s[j] == ")":
            depth -= 1
            if depth == 0:
                return j + 1
    raise Refused(f"unbalanced parentheses: {s[:80]!r}")


def unparen(s: str) -> str:
    return s[1:-1] if s.startswith("(") and group(s, 0) == len(s) else s


def top_split(s: str, op: str) -> list[str]:
    """The operands of `op` at parenthesis depth 0."""
    out, depth, start, i = [], 0, 0, 0
    while i < len(s):
        if s[i] in "([{":
            depth += 1
        elif s[i] in ")]}":
            depth -= 1
        elif depth == 0 and s.startswith(op, i):
            out.append(s[start:i])
            i += len(op)
            start = i
            continue
        i += 1
    out.append(s[start:])
    return out


def compound(s: str) -> bool:
    """Whether the printer puts parentheses around `s` as an operand: an operator or `?` outside every bracket."""
    return len(top_split(s, " ")) > 1


def ternary(s: str) -> tuple[str, str, str] | None:
    """`c ? a : b` at depth 0 (no ternary stands bare inside another), else None."""
    q = top_split(s, " ? ")
    if len(q) != 2:
        return None
    r = top_split(q[1], " : ")
    return (q[0], r[0], r[1]) if len(r) == 2 else None


def pointer_wf(w: str) -> bool:
    """`w` is the well-formedness of one pointer, exactly."""
    parts = top_split(w, " || ")
    if len(parts) != 2 or not unparen(parts[0]).endswith(" == null"):
        return False
    p = unparen(parts[0])[:-len(" == null")]
    return w == (f"({p} == null) || ((({p} == loc(block_of({p}), offset_of({p}))) && (0 <= offset_of({p}))) && "
                 f"(offset_of({p}) <= len(block_of({p}))))")


def unwf(line: str, passed) -> str:
    """Item 10 (c): every `!((!(L)) || (!(W)))` of the line, W a pointer P's well-formedness with `passed(P)`, becomes L."""
    k = line.find("!((!(")
    while k >= 0:
        outer = group(line, k + 1)
        first = group(line, k + 2)
        second = first + 4
        if line.startswith(" || (!(", first) and group(line, second) == outer - 1:
            w = unparen(line[second + 2: outer - 2])
            if pointer_wf(w) and passed(unparen(top_split(w, " || ")[0])[:-len(" == null")]):
                line = line[:k] + unparen(line[k + 4: first - 1]) + line[outer:]
                k = line.find("!((!(")  # an outer form may now have the shape
                continue
        k = line.find("!((!(", k + 1)
    return line


def passed_or_returned(lines: list[str], head: int, row: int, p: str, methods: set[str]) -> bool:
    """Whether what takes the pointer `p` first after `row`, in the method at `head`, is a call or the result."""
    names = {p}
    for i in range(head, len(lines)):
        if i == row:
            continue
        text = lines[i]
        if i > head and text.startswith(TOP):
            break
        a = COPY.match(text)
        if a and a.group(2) in names:
            to = a.group(1)
            if LOCAL.fullmatch(to) and not (to == "res" or to.startswith("res_")):
                names.add(to)
            elif i > row:
                return LOCAL.fullmatch(to) is not None  # the result; else a field: a store
            continue
        if i < row:
            continue
        s = STATEMENT.match(text)
        if s and s.group(1) in methods:
            opening = s.end(1)
            if names & set(top_split(text[opening + 1: group(text, opening) - 1], ", ")):
                return True
    return False


def unwf_rows(lines: list[str]) -> list[str]:
    """Item 10 (c) on every row of a pointer passed or returned."""
    if not any("!((!(" in x for x in lines):
        return lines
    methods = {m.group(1) for x in lines if (m := METHOD.match(x))}
    out, head = list(lines), None
    for i, x in enumerate(lines):
        if x.startswith(TOP):
            head = i if x.startswith("method ") else None
        elif head is not None and x.lstrip().startswith("assert ") and "!((!(" in x:
            out[i] = unwf(x, lambda p: passed_or_returned(lines, head, i, p, methods))
    return out


def guard_of(value: str) -> tuple[str | None, str]:
    """A step under an atom's guard, `G ? v : write`, gives (G, v); any other (None, value)."""
    t = ternary(value)
    if t is None or t[2] != "write":
        return None, value
    return t[0], unparen(t[1])


def less_shares(x: str) -> bool:
    """A liveness amount less one or more shares, `((perm(L.lv) - (C ? s : none)) - ...)`."""
    parts = top_split(unparen(x), " - ")
    if x == unparen(x) or len(parts) != 2:
        return False
    t = ternary(unparen(parts[1]))
    if t is None or t[2] != "none":
        return False
    return (parts[0].startswith("perm(lvloc(") and parts[0].endswith(".lv)")) or less_shares(parts[0])


def cap_of(value: str) -> str | None:
    """`(x < c) ? x : c` with a cap's `c` and `x` a name, or a liveness amount less shares written out: x."""
    t = ternary(value)
    if t is None:
        return None
    cond, a, b = t
    c = top_split(unparen(cond), " < ")
    if len(c) != 2 or c[0] != a or c[1] != b or not (NAME.fullmatch(a) or less_shares(a)):
        return None
    return a if CAP_OPERAND.match(b) else None


class Method:
    """The lines of one method, `[first, last)` of the file, and what its names are."""

    def __init__(self, lines: list[str], first: int, last: int, methods: set[str]) -> None:
        self.lines, self.first, self.last, self.methods = lines, first, last, methods
        self.decl: dict[str, int] = {}
        self.assign: dict[str, tuple[int, str]] = {}
        for i in range(first, last):
            v = VAR.match(lines[i])
            a = ASSIGN.match(lines[i])
            if v:
                if v.group(1) in self.decl:
                    raise Refused(f"line {i + 1}: {v.group(1)} is declared twice")
                self.decl[v.group(1)] = i
            elif a:
                if a.group(2) in self.assign:
                    raise Refused(f"line {i + 1}: {a.group(2)} is assigned twice")
                self.assign[a.group(2)] = (i, a.group(3))
        if set(self.decl) != set(self.assign):
            raise Refused(f"declared and assigned names differ: {sorted(set(self.decl) ^ set(self.assign))[:4]}")
        self.uses: dict[str, list[int]] = {n: [] for n in self.assign}
        for i in range(first, last):
            text = lines[i]
            if VAR.match(text):
                continue
            a = ASSIGN.match(text)
            body = a.group(3) if a else text.split("//")[0] if not text.lstrip().startswith("//") else ""
            for n in NAME.findall(body):
                if n not in self.assign:
                    raise Refused(f"line {i + 1}: {n} is read and never assigned")
                if i <= self.assign[n][0]:
                    raise Refused(f"line {i + 1}: {n} is read before its assignment")
                self.uses[n].append(i)
        self.caps = self.find_caps()
        self.check_order()
        # name -> (guard, text, whether it is an operator's text): a value can be hundreds of megabytes, so it is never scanned
        self.memo: dict[str, tuple[str | None, str, bool]] = {}

    def find_caps(self) -> dict[str, str]:
        caps: dict[str, str] = {}
        inner = {n: guard_of(v)[1] for n, (_, v) in self.assign.items()}
        shaped = {n: x for n in self.assign if n.startswith("mn__") and (x := cap_of(inner[n])) is not None}
        # from the last: a cap is read by the amount and by a further cap alone; a chain's step is read by a further step
        for n in sorted(shaped, key=lambda m: -self.assign[m][0]):
            ok = bool(self.uses[n])
            for i in self.uses[n]:
                a = ASSIGN.match(self.lines[i])
                if a and a.group(2) in caps and caps[a.group(2)] == n:
                    continue
                # the amount: a whole `x / k` or `(G ? x : write) / k`, bound to an `amt__` or a `t__`
                if re.match(rf"^\s*(?:amt__|t__)\d+ := (?:{n}|\(.* \? {n} : write\)) / \d+$", self.lines[i]):
                    continue
                ok = False
            if ok:
                caps[n] = shaped[n]
        return caps

    def check_order(self) -> None:
        """Nothing between an assignment and its last read changes a permission or a value, but the call that reads it."""
        for n, (at, _) in self.assign.items():
            if not self.uses[n]:
                raise Refused(f"line {at + 1}: {n} is read nowhere")
            last = self.uses[n][-1]
            for i in range(at + 1, last):
                if not BETWEEN.match(self.lines[i]) or self.is_call(self.lines[i]):
                    raise Refused(f"line {i + 1}: a statement between {n}'s assignment and its read: {self.lines[i].strip()[:80]!r}")

    def is_call(self, text: str) -> bool:
        s = STATEMENT.match(text)
        return s is not None and s.group(1) in self.methods

    def value(self, n: str) -> tuple[str | None, str, bool]:
        """(guard, text, compound) of `n` with every name inside put back."""
        if n not in self.memo:
            at, raw = self.assign[n]
            guard, inner = guard_of(raw)
            if n in self.caps:
                x = self.caps[n]
                g2, v, c = self.value(x) if NAME.fullmatch(x) else (guard, unparen(x), True)
                if g2 != guard:
                    raise Refused(f"line {at + 1}: the cap {n} and its operand {x} stand under different guards")
                self.memo[n] = (guard, v, c)
            else:
                c = self.value(inner)[2] if NAME.fullmatch(inner) else compound(inner)
                self.memo[n] = (guard, self.put(inner, at, guard), c)
        return self.memo[n]

    def put(self, text: str, line: int, under: str | None) -> str:
        """`text` with every name replaced by its value.  `under` is the guard under which the whole text stands."""
        out, pos = [], 0
        for m in NAME.finditer(text):
            guard, v, is_compound = self.value(m.group(0))
            before, after = text[:m.start()], text[m.end():]
            if guard is not None and guard != under:
                if not (before.endswith(f"{guard} ? ") and after.startswith(" : write)")):
                    raise Refused(f"line {line + 1}: the guarded step {m.group(0)} is read without its guard")
            # a whole argument, a whole group or a whole right side takes the value bare; an operand takes it in parentheses
            bare = ((before == "" or before.endswith("(") or before.endswith(", ") or before.endswith(":= ")) and
                    (after == "" or after.startswith(")") or after.startswith(", ")))
            out.append(text[pos:m.start()])
            out.append(v if bare or not is_compound else f"({v})")
            pos = m.end()
        out.append(text[pos:])
        return "".join(out)


def site_global(cell: str, bound: dict[str, str]) -> str | None:
    """The one global whose own storage `lvloc(...)` names (no value read on the way), else None."""
    cell = re.sub(r"\bt__\d+\b", lambda m: bound.get(m.group(0), m.group(0)), cell)
    names = set(GLOBAL.findall(cell))
    return names.pop() if len(names) == 1 and "." not in cell else None


def parse_sum(rest: str) -> tuple[str | None, str, str, str] | None:
    """`[G ==> ]perm(L.lv) >= X` gives (G as written, G bare, L, X)."""
    parts = top_split(rest, " ==> ")
    guard, row = (parts[0], parts[1]) if len(parts) == 2 else (None, rest)
    if guard is not None:
        row = unparen(row)
    side = top_split(row, " >= ")
    if len(side) != 2 or not side[0].startswith("perm(") or not side[0].endswith(".lv)"):
        return None
    return guard, unparen(guard) if guard else "", side[0][5:-4], side[1]


def summands(x: str) -> list[str]:
    """The operands of the printer's left-associated sum `((a + b) + c)` as they stand."""
    parts = top_split(x, " + ")
    if len(parts) == 2:
        left = parts[0]
        inner = unparen(left)
        return (summands(inner) if inner != left and len(top_split(inner, " + ")) == 2 else [left]) + [parts[1]]
    return [x]


def add_terms(m: Method, out: dict[int, str]) -> None:
    """Item 5: between two sum rows of one call whose cells are two different globals, the term that is not there."""
    rows: list[tuple[int, str, str | None, str, list[str]]] = []
    bound: dict[str, str] = {}
    for i in range(m.first, m.last):
        text = m.lines[i]
        r = SUM_ROW.match(text)
        if r:
            got = parse_sum(r.group(2))
            if got is not None:
                gw, _, cell, total = got
                parts = summands(unparen(total) if len(top_split(unparen(total), " + ")) == 2 else total)
                if re.fullmatch(r"(?:amt__|t__)\d+", parts[0]):
                    rows.append((i, cell, gw, r.group(1), parts))
        elif m.is_call(text):
            fix_call(rows, text, bound, out)
            rows = []
        elif a := ADDRESS.match(text):
            bound[a.group(1)] = a.group(2)


def fix_call(rows: list[tuple[int, str, str | None, str, list[str]]], call: str, bound: dict[str, str],
             out: dict[int, str]) -> None:
    args = call[call.index("(") + 1:]
    # the sites of this call: the sum rows whose own amount the call passes, in their order
    sites = [r for r in rows if re.search(rf"(?<![A-Za-z0-9_]){r[4][0]}(?![A-Za-z0-9_])", args)]
    if len(sites) < 2:
        return
    for k, (i, cell, gw, indent, parts) in enumerate(sites):
        own = site_global(cell, bound)
        if own is None:
            continue
        have = {}
        for t in parts[1:]:
            u = ternary(unparen(t))
            if u is None or u[2] != "none":
                return
            have[u[1]] = t
        want: list[str] = []
        added = False
        for j, (_, cell_j, gw_j, _, parts_j) in enumerate(sites):
            if j == k:
                continue
            a = parts_j[0]
            if a in have:
                want.append(have[a])
                continue
            other = site_global(cell_j, bound)
            if other is None or other == own:
                return  # a term that is missing for no reason of item 5: left missing, the comparison fails
            same = f"({cell} == {cell_j})"
            cond = same if gw_j is None else f"({gw_j} && {same})"
            want.append(f"({cond} ? {a} : none)")
            added = True
        if not added:
            continue
        total = parts[0]
        for t in want:
            total = f"({total} + {t})"
        row = f"perm({cell}.lv) >= {total}"
        out[i] = f"{indent}assert {row}" if gw is None else f"{indent}assert {gw} ==> ({row})"


def inverse(lines: list[str]) -> tuple[list[str], list[int]]:
    """The base's lines and, for each, its line in the input (0-based)."""
    drop: set[int] = set()
    change: dict[int, str] = {}
    starts = [i for i, x in enumerate(lines) if x.startswith(TOP)]
    methods = {m.group(1) for x in lines if (m := METHOD.match(x))}
    for k, first in enumerate(starts):
        if not lines[first].startswith("method "):
            continue
        last = starts[k + 1] if k + 1 < len(starts) else len(lines)
        m = Method(lines, first, last, methods)
        terms: dict[int, str] = {}
        add_terms(m, terms)
        for n in m.assign:
            m.value(n)
            drop.add(m.assign[n][0])
            drop.add(m.decl[n])
        for i in range(first, last):
            if i in drop:
                continue
            text = terms.get(i, lines[i])
            if not NAME.search(text):
                if i in terms:
                    change[i] = text
                continue
            body = text.strip()
            code = "" if body.startswith("//") else text
            change[i] = m.put(code, i, None) if code else text
    out, origin = [], []
    for i, x in enumerate(lines):
        if i not in drop:
            out.append(change.get(i, x))
            origin.append(i)
    return out, origin


def restore_map(rows: list[str], origin: list[int], total: int) -> list[str]:
    """The map's rows of removed lines go; the others name the output's lines."""
    new_of = {o + 1: n + 1 for n, o in enumerate(origin)}
    out = []
    for row in rows:
        if not row:
            out.append(row)
            continue
        head, tab, rest = row.partition("\t")
        if not head.isdigit() or int(head) > total:
            raise Refused(f"a map row that does not start with a line of the file: {row[:120]!r}")
        if int(head) in new_of:
            out.append(f"{new_of[int(head)]}{tab}{rest}")
    return out


def apply(vpr: str, mp: str | None) -> tuple[str, str | None]:
    lines = unwf_rows(vpr.split("\n"))
    out, origin = inverse(lines)
    # a self-test file's head names lines of the file
    new_of = {o + 1: n + 1 for n, o in enumerate(origin)}
    for i, x in enumerate(out):
        if not x.startswith("//"):
            break
        if x.startswith("// expect:"):
            out[i] = re.sub(r"@ L(\d+)", lambda m: f"@ L{new_of.get(int(m.group(1)), int(m.group(1)))}", x)
    om = None if mp is None else "\n".join(restore_map(mp.split("\n"), origin, len(lines)))
    return "\n".join(out), om


def norm(text: str) -> str:
    return CHECKOUT.sub("@TREE@/", text)


def read(path: Path) -> str | None:
    return norm(path.read_text()) if path.is_file() else None


def compare(new: tuple[str, str | None], base: tuple[str, str | None]) -> str:
    if new == base:
        return "identical"
    try:
        out, om = apply(new[0], new[1])
    except Refused as e:
        return f"refused: {e}"
    if out != base[0]:
        a, b = out.split("\n"), base[0].split("\n")
        first = next((i for i, (x, y) in enumerate(zip(a, b), 1) if x != y), min(len(a), len(b)) + 1)
        return f"refused: the inverse's text differs from the base's from line {first}"
    if om != base[1]:
        return "refused: the inverse's map differs from the base's"
    return "restored"


def compare_trees(new: Path, base: Path, listing: Path | None) -> int:
    def walk(root: Path) -> set[str]:
        return {p.relative_to(root).as_posix() for p in root.rglob("*.vpr")}

    a, b = walk(new), walk(base)
    counts: dict[str, list[str]] = {"identical": [], "restored": [], "failed": []}
    for rel in sorted(a & b):
        got = compare((read(new / rel), read(new / (rel + ".map"))), (read(base / rel), read(base / (rel + ".map"))))
        if got in counts:
            counts[got].append(rel)
        else:
            counts["failed"].append(f"{rel}: {got}")
    print(f"{len(a & b)} programs in both trees: identical {len(counts['identical'])}, restored by the inverse "
          f"{len(counts['restored'])}, failed {len(counts['failed'])}; only in new {len(a - b)}, only in base {len(b - a)}")
    for x in counts["failed"][:40]:
        print(f"  FAIL {x}")
    if listing is not None:
        listing.write_text("".join(f"{r}\n" for r in counts["restored"]))
    return 1 if counts["failed"] else 0


# --- the self-test -------------------------------------------------------------------------------------------------

_P = "perm(lvloc(block_of(v_p__0)).lv)"
_V = "perm(loc(member(v_p__0, 0), 0).v_int)"
_D = "perm(loc(member(v_p__0, 0), 0).d_int)"
_GA = "lvloc(block_of(loc(GB_ga__0(), 0)))"
_GB = "lvloc(block_of(loc(GB_gb__1(), 0)))"
_SL = "lvloc(block_of(v_s__0))"
_MIN = f"({_V} < {_D}) ? {_V} : {_D}"
_G = "(!(v_p__0 == null))"
_OUT = "((none < t__0) ? t__0 : write)"


def _sample(new: bool) -> str:
    """A method with a call of two cell sites of two globals, one capped amount of a range, and a guarded two-step one."""
    base_cell = f"(({_MIN}) < {_P}) ? ({_MIN}) : {_P}"
    lines = ["method f__0() returns (res: Int)", "{"]
    if new:
        lines += ["  var amt__1: Perm", "  var mn__1: Perm", "  var mn__2: Perm", "  var mn__3: Perm", "  var mn__4: Perm", "  var mn__5: Perm",
                  "  var amt__2: Perm"]
    lines += ["  var t__0: Perm"]
    if new:
        lines += [f"  mn__1 := {_P}", "  mn__2 := (mn__1 < amt_0) ? mn__1 : amt_0",
                  f"  mn__5 := (mn__2 < {_OUT}) ? mn__2 : {_OUT}", "  amt__1 := mn__5 / 2",
                  "  mn__3 := " + f"{_G} ? ({_MIN}) : write",
                  "  mn__4 := " + f"{_G} ? ((mn__3 < {_P}) ? mn__3 : {_P}) : write",
                  f"  amt__2 := ({_G} ? mn__4 : write) / 2"]
        a1, a2 = "amt__1", "amt__2"
    else:
        a1, a2 = f"{_P} / 2", f"({_G} ? ({base_cell}) : write) / 2"
    w1, w2 = (a1, a2) if new else (f"({a1})", f"({a2})")
    lines += [f"  assert none < {w1}", f"  assert {w1} < write", f"  assert none < {w2}", f"  assert {w2} < write"]
    if new:
        lines += [f"  assert perm({_GA}.lv) >= {a1}", f"  assert perm({_GB}.lv) >= {a2}"]
    else:
        lines += [f"  assert perm({_GA}.lv) >= ({w1} + (({_GA} == {_GB}) ? {w2} : none))",
                  f"  assert perm({_GB}.lv) >= ({w2} + (({_GB} == {_GA}) ? {w1} : none))"]
    lines += [f"  f_g__1({a1}, {a2})", "}", "method f_g__1(a: Perm, b: Perm)", ""]
    return "\n".join(lines)


def self_test() -> int:
    new, base = _sample(True), _sample(False)
    w1 = f"({_P} / 2)"
    problems = []

    def expect(name: str, got: str, want: str) -> None:
        if not got.startswith(want):
            problems.append(f"{name}: wanted {want!r}, got {got!r}")
        else:
            print(f"ok  {name}: {got[:110]}")

    def case(name: str, old: str, repl: str, want: str = "refused") -> None:
        assert old in new, (name, old)
        expect(name, compare((new.replace(old, repl, 1), None), (base, None)), want)

    nm = "".join(f"{i}\tassert.failed\tpermission\tt.c\t1\t1\tm\n" for i, x in enumerate(new.split("\n"), 1) if "assert " in x)
    bm = "".join(f"{i}\tassert.failed\tpermission\tt.c\t1\t1\tm\n" for i, x in enumerate(base.split("\n"), 1) if "assert " in x)
    expect("round trip with a map", compare((new, nm), (base, bm)), "restored")
    expect("identical", compare((base, bm), (base, bm)), "identical")
    expect("a map row changed", compare((new, nm.replace("t.c", "u.c", 1)), (base, bm)), "refused")
    case("a statement between", "  assert none < amt__1", "  exhale acc(x.f)\n  assert none < amt__1")
    case("a call between", "  assert none < amt__1", "  f_g__1(write, write)\n  assert none < amt__1")
    case("a call with a result between", "  assert none < amt__1", "  t__9 := f_g__1(write, write)\n  assert none < amt__1")
    case("assigned twice", "  amt__1 := mn__5 / 2", "  amt__1 := mn__5 / 2\n  amt__1 := write")
    case("a cap by another operand", "(mn__1 < amt_0) ? mn__1 : amt_0", "(mn__1 < write) ? mn__1 : write")
    case("a maximum, not a minimum", "(mn__1 < amt_0) ? mn__1 : amt_0", "(mn__1 < amt_0) ? amt_0 : mn__1")
    case("an amount that is the cap", "amt__1 := mn__5 / 2", "amt__1 := amt_0 / 2")
    case("a returned amount with no guard", f"(mn__2 < {_OUT}) ? mn__2 : {_OUT}", "(mn__2 < t__0) ? mn__2 : t__0")
    case("a guarded step without its guard", f"({_G} ? mn__4 : write) / 2", "mn__4 / 2")
    case("a read before its assignment", f"  mn__1 := {_P}\n", "")
    case("a term between two places that are no two globals", f"perm({_GB}.lv) >= amt__2", f"perm({_SL}.lv) >= amt__2")
    other = new.replace(_GB, _GA)
    expect("two sites of one global keep their term",
           compare((other, None), (base.replace(_GB, _GA), None)), "refused")
    case("one more changed line", "  assert none < amt__2", "  assert none <= amt__2")
    share = f"({_P} - ((lvloc(block_of(v_p__0)) == lvloc(GB_k__2())) ? (write / 2) : none))"
    held = (new.replace("  var mn__1: Perm\n", "").replace(f"  mn__1 := {_P}\n", "")
            .replace("(mn__1 < amt_0) ? mn__1 : amt_0", f"({share} < amt_0) ? {share} : amt_0"))
    expect("a cap over an amount less a share",
           compare((held, None), (base.replace(f"{_P} / 2", f"{share} / 2"), None)), "restored")
    other_sub = f"({_P} - write)"
    expect("a cap over another subtraction",
           compare((held.replace(share, other_sub), None), (base.replace(f"{_P} / 2", f"{other_sub} / 2"), None)),
           "refused")
    # item 10 (c), alone and with Part A in one file; a map stays as it is
    wf = ("(v_q__3 == null) || (((v_q__3 == loc(block_of(v_q__3), offset_of(v_q__3))) && (0 <= offset_of(v_q__3))) && "
          "(offset_of(v_q__3) <= len(block_of(v_q__3))))")
    row = "perm(lvloc(block_of(v_q__3)).lv) > none"
    formed = f"!((!({row})) || (!({wf})))"
    was = f"  assert (v_q__3 != null) ==> ({row})"
    now = f"  assert (v_q__3 != null) ==> ({formed})"

    def body(x: str, after: str = "  f_g__1(v_q__3)") -> str:
        return f"method f__0()\n{{\n{x}\n{after}\n}}\nmethod f_g__1(q: Ref)\n"

    def both(name: str, after: str, want: str, before: str = "") -> None:
        expect(name, compare((body(before + now, after), None), (body(before + was, after), None)), want)

    one = "3\tassert.failed\tpermission\tt.c\t1\t1\tm\n"
    expect("item 10 (c) with a map", compare((body(now), one), (body(was), one)), "restored")
    expect("item 10 (c) twice on a line",
           compare((body(f"  assert {formed} && {formed}"), None), (body(f"  assert {row} && {row}"), None)), "restored")
    both("item 10 (c) at a return", "  res := v_q__3", "restored")
    both("item 10 (c) at a result leaf through a copy", "  t__4 := v_q__3\n  res_p := t__4", "restored")
    both("item 10 (c) at a call through a copy bound before the row", "  t__5 := f_g__1(t__1)", "restored",
         "  t__1 := v_q__3\n")
    both("item 10 (c) at a call through a local copy", "  v_r__4 := v_q__3\n  f_g__1(v_r__4)", "restored")
    store = "  t__4 := v_q__3\n  t__3.v_ptr_int := t__4"
    expect("a store keeps its form", compare((body(now, store), None), (body(now, store), None)), "identical")
    both("a store's row is not taken back", store, "refused")
    both("a row whose pointer nothing takes", "  f_g__1(v_p__0)", "refused")
    both("a function on a right side is no call", "  b__1 := is_x(v_q__3)", "refused")
    # one method with a store (the same form in both) and then a pass (new in this build)
    mixed = f"{now}\n  t__3.v_ptr_int := v_q__3\n{{}}"
    expect("a store and a pass in one method",
           compare((body(mixed.format(now.replace("v_q__3", "v_s__5")), "  f_g__1(v_s__5)"), None),
                   (body(mixed.format(was.replace("v_q__3", "v_s__5")), "  f_g__1(v_s__5)"), None)), "restored")
    called = ("\n}\nmethod f_g__1", "\n  f_h__2(v_q__3)\n}\nmethod f_h__2(q: Ref)\nmethod f_g__1")
    expect("item 10 (c) beside Part A",
           compare((new.replace("  assert none < amt__1", f"{now}\n  assert none < amt__1").replace(*called), None),
                   (base.replace(f"  assert none < {w1}", f"{was}\n  assert none < {w1}").replace(*called), None)),
           "restored")
    both_w = now.replace("(0 <= offset_of(v_q__3))", "(1 <= offset_of(v_q__3))")
    expect("item 10 (c) with another formula", compare((body(both_w), None), (body(was), None)), "refused")
    expect("item 10 (c) with a formula over two pointers",
           compare((body(now.replace("len(block_of(v_q__3))", "len(block_of(v_p__0))")), None), (body(was), None)), "refused")
    expect("item 10 (c) over another row",
           compare((body(now.replace("> none", ">= write")), None), (body(was), None)), "refused")
    for p in problems:
        print(f"FAIL {p}")
    print("self-test: " + ("ok" if not problems else f"{len(problems)} failed"))
    return 1 if problems else 0


def main() -> int:
    args = sys.argv[1:]
    if args == ["--test"]:
        return self_test()
    listing = None
    if "--list" in args:
        i = args.index("--list")
        listing = Path(args[i + 1])
        del args[i: i + 2]
    if len(args) != 2:
        print(__doc__, file=sys.stderr)
        return 2
    x, y = Path(args[0]), Path(args[1])
    if x.is_dir() and y.is_dir():
        return compare_trees(x, y, listing)
    if not x.is_file() or y.is_dir():
        print("usage: two directories, or an input file and an output file", file=sys.stderr)
        return 2
    try:
        out, om = apply(x.read_text(), read(Path(str(x) + ".map")))
    except Refused as e:
        print(f"refused: {e}", file=sys.stderr)
        return 1
    y.write_text(out)
    if om is not None:
        Path(str(y) + ".map").write_text(om)
    return 0


if __name__ == "__main__":
    sys.exit(main())
