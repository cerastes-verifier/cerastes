#!/usr/bin/env python3
"""unlive.py NEW_TREE BASE_TREE [--list FILE] | unlive.py IN.vpr OUT.vpr | unlive.py --test

The inverse of row S21's lowering changes (record 0087), for the proof that a program's Viper changed only as the record
says: given a `.vpr` and its `.map` of a build with the row's rules it gives back the text and the map of the build before.
After the model of S15's unowned.py.  It is a proof tool, not a filter.

Part 1 (record 0087 item 5):
  (a) the run of group rows directly before a `while` (or before what the lowering writes between them: a kept walk's
      entry and the `label lh_N`) and at the end of its body: for each group the loop's invariants
      carry, its value and flag `assert acc(..)` rows and its liveness row `assert acc(lvloc(B).lv, write / N)`, each the
      invariant's own text; then, for each field with two or more rows in the run, a string literal's among them, one
      `assert` of the conjunction of the field's rows (one liveness field for all blocks), the fields in the order of
      their first row; all with their map rows.  The run stands at both places or at neither.
  (b) the terms `- (<the cell is the group's> ? (write / N) : none)` of a carried group in the entry snapshot of a heap
      place (`kl_h*`, `kv_h*`, `kd_h*`): the line must be exactly the one the loop's invariants give.

It takes both shapes from the loop's own invariants and changes nothing else, so it works on a file that another row's
rule changed too.  It refuses: a run that is partial, altered or at one of its two places only; a heap snapshot that
subtracts anything but exactly the carried groups; a map row of a removed line that is not the loop's `permission` row;
and, not built because no program of the corpus has it, a snapshot beside a group over the element leaves of a `const`
array of structures or of rows (`leaf_in_range`).

The rows of a written atom's own read (record 0087 item 7):
  each `assert` whose map row is the `permission` row "this loop invariant reads .. for `ATOM`, which the loop does not
  hold before that atom" (with or without the words on `owns`, `reads` and `live`) goes, with its map row.  They are
  taken out first, so that Part 1's runs are found with them gone.  It refuses: such a row outside the run of `assert`
  lines before a loop's `while` or the one that closes its body, a loop whose two runs do not hold the same of them, and
  such a message under another reason or category.  A line without the message is never touched.

The header lines `// expect: .. @ L<n>` of a VIR self-test file follow their lines (so the tool also runs over the
self-test's files)."""

from __future__ import annotations

import re
import sys
from pathlib import Path

CHECKOUT = re.compile(r"/[^\s\"]*?/\.claude/worktrees/[^/\s]+(?:/build/m4.8/s[0-9]+/[A-Za-z0-9_-]+-wt)?/")
ID = r"[A-Za-z_][A-Za-z0-9_]*"
METHOD = re.compile(rf"^method ({ID})\(")
WHILE = re.compile(r"^( *)while \(")
# a group's block: a `const` global's or a string literal's
BLOCK = r"(?:GB_[A-Za-z0-9_]+\(\)|block_of\(LIT_[A-Za-z0-9_]+\(\)\))"
LIVE_ROW = re.compile(rf"^acc\(lvloc\((?P<B>{BLOCK})\)\.lv, write / (?P<n>\d+)\)$")
CELL_ROW = re.compile(r"^acc\(loc\((?P<B>.+), 0\)\.(?P<f>[vd])_(?P<sfx>\w+), write / (?P<n>\d+)\)$")
RANGE_ROW = re.compile(
    r"^forall k: Int :: \{ loc\((?P<B>.+), k\) \} \(\((?P<lo>.+) <= k\) && \(k < (?P<hi>.+)\)\) ==> "
    r"acc\(loc\((?P=B), k\)\.(?P<f>[vd])_(?P<sfx>\w+), write / (?P<n>\d+)\)$")
# any other quantified row: over the element leaves of an array of structures, or the cells of rows (two variables)
OTHER_ROW = re.compile(r"^forall k: Int(?:, \w+: Int)* :: \{ .* \} .* ==> acc\(.*\.(?P<f>[vd])_(?P<sfx>\w+), write / (?P<n>\d+)\)$")
# the header lines of a VIR self-test file, which name lines of the file itself
EXPECT = re.compile(r"^(// expect: .* @ L)(\d+)$")
SNAPSHOT = re.compile(r"^( *)(k([lvd])_h\d+(?:__\d+|_m\d+)*) := (.*)$")
MESSAGE = re.compile(r"^the loop needs the share of .+ that `.+` holds, but a callee may have kept part of it "
                     r"\(record 0075 item 9\)$")
ATOM_READ = re.compile(r"^this loop invariant reads .+ for `.*`, which the loop does not hold before that atom"
                       r"(?: \(`owns`, `reads` and `live` are read before every `owns_block`\))?$")


class Refused(Exception):
    pass


class Row:
    """One permission row of a carried group, from a loop's invariant."""

    def __init__(self, kind: str, text: str, m: re.Match[str]) -> None:
        self.kind, self.text = kind, text
        d = m.groupdict()
        self.block = d.get("B")
        self.share = f"(write / {d['n']})"
        self.field, self.sfx = d.get("f"), d.get("sfx")
        self.lo, self.hi = d.get("lo", "0"), d.get("hi", "1")


def entry_end(lines: list[str], at: int, pad: str) -> int:
    """Where the entry's own statements end.  The lowering writes, after them: a kept walk's entry (record 0077: from its
    `w_h_<n> :=` on) where the loop keeps a structure, then the `label lh_<n>` where it has one, then the `while`."""
    for i in range(at - 1, -1, -1):
        if METHOD.match(lines[i]) or WHILE.match(lines[i]):
            break
        if re.match(rf"^{pad}w_h_\d+ := ", lines[i]):
            return i
    return at - 1 if at > 0 and re.match(rf"^{pad}label lh_\d+$", lines[at - 1]) else at


class Loop:
    """A `while` of a method: its lines' positions and the groups its invariants carry."""

    def __init__(self, lines: list[str], at: int, end: int) -> None:
        self.at = at
        self.indent = len(WHILE.match(lines[at]).group(1))
        pad = " " * self.indent
        self.entry_end = entry_end(lines, at, pad)
        brace = next((i for i in range(at + 1, end) if lines[i] == pad + "{"), None)
        if brace is None:
            raise Refused(f"line {at + 1}: a `while` without its opening brace")
        self.close = next((i for i in range(brace + 1, end) if lines[i] == pad + "}"), None)
        if self.close is None:
            raise Refused(f"line {at + 1}: a `while` without its closing brace")
        rows: list[Row] = []
        for line in lines[at + 1:brace]:
            s = line.strip()
            if not s.startswith("invariant "):
                continue
            body = s[len("invariant "):]
            for kind, rx in (("live", LIVE_ROW), ("range", RANGE_ROW), ("cell", CELL_ROW), ("other", OTHER_ROW)):
                m = rx.match(body)
                if m:
                    rows.append(Row(kind, body, m))
                    break
        # a row is a group's when the block's liveness row follows it (the group's liveness stands last) and it names the block
        self.groups: list[tuple[Row, list[Row]]] = []
        pending: list[Row] = []
        for r in rows:
            if r.kind != "live":
                pending.append(r)
                continue
            mine = [p for p in pending if p.share == r.share and names(p.text, r.block)]
            if mine:
                self.groups.append((r, mine))
                pending = [p for p in pending if p not in mine]

    def run(self) -> list[tuple[str, str]]:
        """The rows the loop asserts at its entry and at the end of its body: (text, the map's reason).  After the groups'
        own rows, for each field with two or more of them, a literal's among them, the conjunction of the field's."""
        texts = []
        fields: dict[str, list[tuple[Row, bool]]] = {}
        for live, rows in self.groups:
            literal = live.block.startswith("block_of(LIT_")
            for r in rows + [live]:
                texts.append(r.text)
                fields.setdefault("lv" if r is live else f"{r.field}_{r.sfx}", []).append((r, literal))
        for mine in fields.values():
            if len(mine) > 1 and any(literal for _, literal in mine):
                texts.append(conjoined([r for r, _ in mine]))
        return [(f"assert {t}", "assert.failed[insufficient.permission]") for t in texts]

    def terms(self, kind: str, cell: str) -> list[str]:
        """The subtracted terms of the entry snapshot of the place whose `perm` argument is `cell`, the first group first."""
        head, dot, field = cell.rpartition(".")
        if not dot:
            raise Refused(f"a snapshot of no field: {cell[:100]!r}")
        out = []
        if kind == "l":
            if field != "lv":
                raise Refused(f"a `kl_` snapshot of no liveness cell: {cell[:100]!r}")
            return [f"(({head} == lvloc({live.block})) ? {live.share} : none)" for live, _ in self.groups]
        f, _, sfx = field.partition("_")
        if f != kind:
            raise Refused(f"a `k{kind}_` snapshot of the field {field}")
        for _, rows in self.groups:
            for r in rows:
                if (r.field, r.sfx) != (f, sfx):
                    continue
                if r.kind == "other":
                    raise Refused(f"a snapshot beside a group over element leaves (leaf_in_range), not built: {r.text[:100]!r}")
                upper = r.hi
                inside = (f"(((block_of({head}) == {r.block}) && ({r.lo} <= offset_of({head}))) && "
                          f"(offset_of({head}) < {upper}))")
                out.append(f"({inside} ? {r.share} : none)")
        return out


def conjoined(rows: list[Row]) -> str:
    """The rows' left-nested `&&` as the printer writes it: an operand that is no bare `acc(..)` in parentheses."""
    out, bare = rows[0].text, rows[0].kind in ("live", "cell")
    for r in rows[1:]:
        right = r.text if r.kind in ("live", "cell") else f"({r.text})"
        out, bare = f"{out if bare else f'({out})'} && {right}", False
    return out


def names(text: str, block: str) -> bool:
    """Whether a permission row's text is over `block` or a member block of it."""
    return (f"loc({block}, " in text) or (f"block_of({block}" in text)


def paren_end(s: str, i: int) -> int:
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


def subtracted(base: str, terms: list[str]) -> str:
    """`base - t1`, `(base - t1) - t2`, ..., as the printer writes left-nested subtractions."""
    out = base
    for n, t in enumerate(terms):
        out = f"{out} - {t}" if n == 0 else f"({out}) - {t}"
    return out


# --- Part 1 (record 0087 item 5) -------------------------------------------------------------------------------------


def group_runs(lines: list[str], loop: Loop, drop: dict[int, str]) -> None:
    """(a): marks the loop's run at its two places, or nothing."""
    run = loop.run()
    if not run:
        return
    found = []
    for pos, pad in ((loop.entry_end, " " * loop.indent), (loop.close, " " * (loop.indent + 2))):
        want = [pad + t for t, _ in run]
        start = pos - len(want)
        if start >= 0 and lines[start:pos] == want:
            found.append(start)
        elif lines[pos - 1].strip() in {t for t, _ in run}:
            raise Refused(f"line {pos}: a row of the loop's groups directly before this place, but not the whole run")
    if len(found) == 1:
        raise Refused(f"line {loop.at + 1}: the run of group rows stands at one of the loop's two places only")
    for start in found:
        for k, (_, reason) in enumerate(run):
            drop[start + k] = reason


def heap_snapshots(lines: list[str], loops: list[Loop], a: int, b: int, change: dict[int, str]) -> None:
    """(b): the entry snapshots of the heap places of the method lines[a:b], whose loops are `loops` (text order)."""
    for i in range(a, b):
        m = SNAPSHOT.match(lines[i])
        if not m:
            continue
        pad, var, kind, rhs = m.groups()
        at = rhs.find("perm(")
        if at < 0 or rhs[:at].strip("(") != "":
            continue  # not a permission: another rule's
        end = paren_end(rhs, at + len("perm"))
        plain = rhs[at:end]
        if rhs == plain:
            continue
        loop = next((x for x in loops if x.at > i), None)
        if loop is None:
            raise Refused(f"line {i + 1}: a heap snapshot with a subtraction and no loop after it")
        terms = loop.terms(kind, plain[len("perm("):-1])
        if not terms or rhs != subtracted(plain, terms):
            raise Refused(f"line {i + 1}: `{var}` does not subtract exactly the groups the loop carries")
        change[i] = f"{pad}{var} := {plain}"


# --- the rows of a written atom's own read (record 0087 item 7) ------------------------------------------------------


def atom_read_rows(mp: list[str]) -> dict[int, tuple[str, ...]]:
    """For each line that the map names as such a row, what its map row says after the line number."""
    found: dict[int, tuple[str, ...]] = {}
    for row in mp:
        cols = row.split("\t")
        if len(cols) < 7 or not cols[0].isdigit() or not ATOM_READ.match(cols[6]):
            continue
        line = int(cols[0])
        if len(cols) != 7 or cols[1] != "assert.failed" or cols[2] != "permission" or line in found:
            raise Refused(f"a row of a written atom's own read that is not one `permission` assert: {row[:160]!r}")
        found[line] = tuple(cols[1:])
    return found


def closing_asserts(lines: list[str], pos: int, pad: str) -> list[int]:
    """The `assert` lines of the block at `pad` that stand in one run directly before `pos`."""
    out = []
    i = pos - 1
    while i >= 0 and lines[i].startswith(pad + "assert "):
        out.append(i)
        i -= 1
    return out


def atom_read_drops(lines: list[str], rows: dict[int, tuple[str, ...]]) -> set[int]:
    """The positions of those rows, after each was found at a loop's entry and, the same, at the end of its body."""
    if not rows:
        return set()
    marked = {n - 1: said for n, said in rows.items()}
    for i in marked:
        if not 0 <= i < len(lines) or not lines[i].lstrip().startswith("assert "):
            raise Refused(f"line {i + 1}: the map names no `assert` as the row of a written atom's own read")
    out: set[int] = set()
    starts = [i for i, x in enumerate(lines) if METHOD.match(x)]
    for n, a in enumerate(starts):
        b = starts[n + 1] if n + 1 < len(starts) else len(lines)
        for loop in (Loop(lines, i, b) for i in range(a, b) if WHILE.match(lines[i])):
            entry = closing_asserts(lines, loop.entry_end, " " * loop.indent)
            end = closing_asserts(lines, loop.close, " " * (loop.indent + 2))
            said = [sorted((lines[i].strip(), *marked[i]) for i in run if i in marked) for run in (entry, end)]
            if said[0] != said[1]:
                raise Refused(f"line {loop.at + 1}: the rows of a written atom's own reads differ between the loop's "
                              "entry and the end of its body")
            out |= {i for i in entry + end if i in marked}
    if set(marked) - out:
        raise Refused(f"line {min(set(marked) - out) + 1}: a row of a written atom's own read at neither of a loop's "
                      "two places")
    return out


# --- Part 2 (record 0087 items 1-4) goes here: the `lob_`/`lpb_` ghosts and places, and the changed `wef_` start.
# Each takes (lines, loops, a, b, drop, change) and is called from inverse(), after Part 1.


def inverse(lines: list[str], reads: dict[int, tuple[str, ...]]) -> tuple[list[str], list[int], dict[int, str]]:
    """The text of the build before, for each of its lines the input line (1-based) it comes from, and for each removed
    input line (1-based) the map reason it must have.  `reads` are the rows of `atom_read_rows`: they go first."""
    gone = atom_read_drops(lines, reads)
    kept = [i for i in range(len(lines)) if i not in gone]
    out, origin, removed = inverse_part1([lines[i] for i in kept])
    origin = [kept[o - 1] + 1 for o in origin]
    removed = {kept[o - 1] + 1: r for o, r in removed.items()}
    removed.update((i + 1, "assert.failed") for i in gone)
    new_of = {o: i for i, o in enumerate(origin, 1)}
    for i, line in enumerate(out):
        m = EXPECT.match(line)
        if m:
            if int(m.group(2)) not in new_of:
                raise Refused(f"a header line that names a removed line: {line[:120]!r}")
            out[i] = f"{m.group(1)}{new_of[int(m.group(2))]}"
    return out, origin, removed


def inverse_part1(lines: list[str]) -> tuple[list[str], list[int], dict[int, str]]:
    """Part 1 alone, with the header lines still as they were."""
    drop: dict[int, str] = {}
    change: dict[int, str] = {}
    starts = [i for i, x in enumerate(lines) if METHOD.match(x)]
    for n, a in enumerate(starts):
        b = starts[n + 1] if n + 1 < len(starts) else len(lines)
        loops = [Loop(lines, i, b) for i in range(a, b) if WHILE.match(lines[i])]
        for loop in loops:
            group_runs(lines, loop, drop)
        heap_snapshots(lines, loops, a, b, change)
    out, origin = [], []
    for i, line in enumerate(lines):
        if i not in drop:
            out.append(change.get(i, line))
            origin.append(i + 1)
    return out, origin, {i + 1: r for i, r in drop.items()}


def restore_map(rows: list[str], origin: list[int], removed: dict[int, str], total: int) -> list[str]:
    """The map rows of removed lines go, after they were found to be the loop's `permission` rows; the others name the
    output's lines."""
    new_of = {o: i for i, o in enumerate(origin, 1)}
    seen: set[int] = set()
    out = []
    for row in rows:
        if row == "":
            out.append(row)
            continue
        cols = row.split("\t")
        if len(cols) < 2 or not cols[0].isdigit() or not 1 <= int(cols[0]) <= total:
            raise Refused(f"a map row that does not start with a line of the file: {row[:120]!r}")
        line = int(cols[0])
        if line in new_of:
            out.append("\t".join([str(new_of[line])] + cols[1:]))
            continue
        # a removed line's map row says which of the two it was: a group's row, or a written atom's own read
        said = ATOM_READ if len(cols) > 6 and ATOM_READ.match(cols[6]) else MESSAGE
        if line in seen or len(cols) != 7 or cols[1] != removed[line] or cols[2] != "permission" \
                or not said.match(cols[6]):
            raise Refused(f"the map row of the removed line {line} is not the loop's `permission` row: {row[:160]!r}")
        seen.add(line)
    missing = set(removed) - seen
    if missing:
        raise Refused(f"removed lines without a map row: {sorted(missing)[:6]}")
    return out


def apply(vpr: str, mp: str | None) -> tuple[str, str | None]:
    lines = vpr.split("\n")
    out, origin, removed = inverse(lines, {} if mp is None else atom_read_rows(mp.split("\n")))
    om = None if mp is None else "\n".join(restore_map(mp.split("\n"), origin, removed, len(lines)))
    return "\n".join(out), om


def read(path: Path) -> str | None:
    return CHECKOUT.sub("W/", path.read_text()) if path.exists() else None


def compare(new: tuple[str, str | None], base: tuple[str, str | None]) -> str:
    """`identical`, `restored`, or the reason why the pair is refused."""
    if new == base:
        return "identical"
    try:
        out, om = apply(*new)
    except Refused as e:
        return f"refused: {e}"
    if out != base[0]:
        x, y = out.split("\n"), base[0].split("\n")
        first = next((i + 1 for i, (p, q) in enumerate(zip(x, y)) if p != q), min(len(x), len(y)) + 1)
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


# --- the self-test ---------------------------------------------------------------------------------------------------

_LB = "block_of(LIT_1())"
_LIT_RANGE = f"((offset_of(LIT_1()) <= k) && (k < (offset_of(LIT_1()) + 5))) ==> "
_LIT_V = f"forall k: Int :: {{ loc({_LB}, k) }} {_LIT_RANGE}acc(loc({_LB}, k).v_schar, write / 2)"
_LIT_D = f"forall k: Int :: {{ loc({_LB}, k) }} {_LIT_RANGE}acc(loc({_LB}, k).d_schar, write / 2)"
_GV = "acc(loc(member(loc(GB_A__0(), 0), 0), 0).v_schar, write / 2)"
_GD = "acc(loc(member(loc(GB_A__0(), 0), 0), 0).d_schar, write / 2)"
_RUN = [f"assert {_GV}", f"assert {_GD}", "assert acc(lvloc(GB_A__0()).lv, write / 2)",
        f"assert {_LIT_V}", f"assert {_LIT_D}", f"assert acc(lvloc({_LB}).lv, write / 2)"]
_GIN = ("(((block_of(v_h__3) == member(loc(GB_A__0(), 0), 0)) && (0 <= offset_of(v_h__3))) && "
        "(offset_of(v_h__3) < 1))")
_LIN = (f"(((block_of(v_h__3) == {_LB}) && (offset_of(LIT_1()) <= offset_of(v_h__3))) && "
        "(offset_of(v_h__3) < (offset_of(LIT_1()) + 5)))")
_HALF = "(write / 2)"
# the run as the build writes it: the groups' rows, then one row a field joining the `const` object's and the literal's
_PLAIN = len(_RUN)
_WHOLE = _RUN + [f"assert {_GV} && ({_LIT_V})", f"assert {_GD} && ({_LIT_D})",
                 f"assert acc(lvloc(GB_A__0()).lv, write / 2) && acc(lvloc({_LB}).lv, write / 2)"]


def _snap(new: bool, var: str, cell: str) -> str:
    base = f"perm({cell})"
    if not new:
        return f"  {var} := {base}"
    if var.startswith("kl"):
        head = cell[:-len(".lv")]
        terms = [f"(({head} == lvloc(GB_A__0())) ? {_HALF} : none)", f"(({head} == lvloc({_LB})) ? {_HALF} : none)"]
    else:
        terms = [f"({_GIN} ? {_HALF} : none)", f"({_LIN} ? {_HALF} : none)"]
    return f"  {var} := {subtracted(base, terms)}"


def _sample(new: bool) -> str:
    """Two methods: one with a loop that has a heap place and an inner loop, both holding a `const` leaf's and a literal's
    group, in the build before and in the build with Part 1."""
    inv = [f"invariant {_GV}", f"invariant {_GD}", "invariant loc(member(loc(GB_A__0(), 0), 0), 0).d_schar",
           "invariant acc(lvloc(GB_A__0()).lv, write / 2)", f"invariant {_LIT_V}", f"invariant {_LIT_D}",
           f"invariant acc(lvloc({_LB}).lv, write / 2)"]

    def run(pad: str) -> list[str]:
        return [pad + x for x in _WHOLE] if new else []

    lines = ["method f__0() returns (res: Int)", "{", "  var v_h__3: Ref",
             _snap(new, "kl_h3__0", "lvloc(block_of(v_h__3)).lv"), _snap(new, "kv_h3__0", "v_h__3.v_schar"),
             _snap(new, "kd_h3__0", "v_h__3.d_schar")]
    lines += ["  kt_h3__0 := perm(tok(v_h__3).tok)"] + run("  ") + ["  label lh_0", "  while (b)"]
    lines += ["    " + x for x in inv]
    walk = ["    w_h_0 := p", "    w_r_0 := true", "    assert w_r_0", "    package (a) --* (b) {", "    }", "    label lh_1"]
    lines += ["  {", "    x := 1"] + run("    ") + walk + ["    while (c)"] + ["      " + x for x in inv]
    lines += ["    {", "      x := 2"] + run("      ") + ["    }"] + run("    ") + ["  }"]
    lines += ["  assert acc(y.v_int, write / 2)", "}", "method g__1()", "{", "  kl_h1__0 := perm(lvloc(z).lv)", "}", ""]
    return "\n".join(lines)


def _map(vpr: str, message: str = "", live_reason: str = "assert.failed[insufficient.permission]") -> str:
    """A map with a row for every `assert` line, as the driver's: the group rows' with the loop's message."""
    out = []
    for i, line in enumerate(vpr.split("\n"), 1):
        s = line.strip()
        if not s.startswith("assert "):
            continue
        if s in _WHOLE:
            reason = live_reason if s.startswith("assert acc(lvloc(") else "assert.failed[insufficient.permission]"
            text = message or ("the loop needs the share of the `const` object `A` that `f` holds, but a callee may "
                               "have kept part of it (record 0075 item 9)")
        else:
            reason, text = "assert.failed", "another row"
        out.append(f"{i}\t{reason}\tpermission\tt.c\t1\t1\t{text}\n")
    return "".join(out)


def self_test() -> int:
    new, base = _sample(True), _sample(False)
    nm, bm = _map(new), _map(base)
    problems = []
    count = 0

    def expect(name: str, got: str, want: str) -> None:
        nonlocal count
        count += 1
        if not got.startswith(want):
            problems.append(f"{name}: wanted {want!r}, got {got!r}")
        else:
            print(f"ok  {name}: {got[:150]}")

    def one(text: str, at: int) -> str:
        x = text.split("\n")
        del x[at]
        return "\n".join(x)

    expect("round trip", compare((new, nm), (base, bm)), "restored")
    expect("identical", compare((base, bm), (base, bm)), "identical")
    expect("no-op on the base text", "same" if apply(base, bm) == (base, bm) else "changed", "same")
    lines = new.split("\n")
    rows = [i for i, x in enumerate(lines) if x.strip() in _WHOLE]
    for i in rows:
        expect(f"a row missing from a run (line {i + 1})", compare((one(new, i), None), (base, None)), "refused")
    first = rows[:len(_WHOLE)]
    for i in first:
        share = "\n".join(lines[:i] + [lines[i].replace("write / 2", "write / 3")] + lines[i + 1:])
        expect(f"a wrong share (line {i + 1})", compare((share, None), (base, None)), "refused")
    moved = lines[:first[0]] + lines[first[-1] + 1:]
    moved[moved.index("  var v_h__3: Ref") + 1:1 + moved.index("  var v_h__3: Ref")] = ["  " + x for x in _WHOLE]
    expect("a run elsewhere", compare(("\n".join(moved), None), (base, None)), "refused: line")
    both = new
    for pad in ("  ", "    ", "      "):
        both = both.replace(f"{pad}{_RUN[2]}\n{pad}{_RUN[3]}", f"{pad}{_RUN[3]}\n{pad}{_RUN[2]}")
    expect("two rows exchanged everywhere", compare((both, None), (base, None)), "refused")
    other_block = new.replace("lvloc(block_of(v_h__3)) == lvloc(GB_A__0())", "lvloc(block_of(v_h__3)) == lvloc(GB_B__1())")
    expect("a liveness term with another block", compare((other_block, nm), (base, bm)), "refused")
    other_block = new.replace("block_of(v_h__3) == member(loc(GB_A__0(), 0), 0)",
                              "block_of(v_h__3) == member(loc(GB_A__0(), 0), 1)")
    expect("a cell term with another block", compare((other_block, nm), (base, bm)), "refused")
    bound = new.replace("(offset_of(v_h__3) < (offset_of(LIT_1()) + 5))", "(offset_of(v_h__3) < (offset_of(LIT_1()) + 6))")
    expect("a cell term with another bound", compare((bound, nm), (base, bm)), "refused")
    missing = new.replace(_snap(True, "kv_h3__0", "v_h__3.v_schar"),
                          f"  kv_h3__0 := perm(v_h__3.v_schar) - ({_LIN} ? {_HALF} : none)")
    expect("a term missing", compare((missing, nm), (base, bm)), "refused")
    share = new.replace(f"lvloc({_LB})) ? {_HALF}", f"lvloc({_LB})) ? (write / 3)")
    expect("a term with a wrong share", compare((share, nm), (base, bm)), "refused")
    compared = new
    for row, block in ((_RUN[2], "GB_A__0()"), (_RUN[5], _LB)):
        compared = compared.replace(row, f"assert perm(lvloc({block}).lv) >= {_HALF}")
    expect("the liveness row as a comparison", compare((compared, None), (base, None)), "refused")
    expect("a liveness row's map reason", compare((new, _map(new, "", "assert.failed")), (base, bm)), "refused")
    expect("a removed row's map message", compare((new, _map(new, "another message")), (base, bm)), "refused")
    expect("a removed row without a map row", compare((new, "".join(nm.splitlines(True)[1:])), (base, bm)), "refused")
    expect("a kept map row changed", compare((new, nm.replace("another row", "one more")), (base, bm)), "refused")
    # a file that another rule changed too: its change stays, ours goes
    extra = "  assert acc(y.v_int, write / 2)"
    nx, bx = (t.replace(extra, extra + "\n  assert other_rule(y)") for t in (new, base))
    expect("beside another rule's change", "same" if apply(nx, _map(nx)) == (bx, _map(bx)) else "differs", "same")
    def headed(text: str, mp: str, needle: str) -> tuple[str, str]:
        """The pair with a header line naming the line `needle`, as a self-test file's."""
        n = next(i for i, x in enumerate(text.split("\n"), 1) if x == needle) + 1
        rows = [f"{int(r.split(chr(9), 1)[0]) + 1}\t{r.split(chr(9), 1)[1]}\n" for r in mp.splitlines()]
        return f"// expect: error assert:assertion.false @ L{n}\n{text}", "".join(rows)

    expect("a header line follows its line", compare(headed(new, nm, extra), headed(base, bm, extra)), "restored")
    expect("a header line naming a removed row", compare(headed(new, nm, "  " + _WHOLE[0]), (base, bm)),
           "refused: a header line")
    # the joined rows: absent, out of order, joined otherwise, or where only one block has the field
    unjoined = new
    for row in _WHOLE[_PLAIN:]:
        unjoined = "\n".join(x for x in unjoined.split("\n") if x.strip() != row)
    expect("no joined rows", compare((unjoined, None), (base, None)), "refused")
    turned = new.replace(_WHOLE[_PLAIN], f"assert ({_LIT_V}) && {_GV}")
    expect("a joined row in another order", compare((turned, None), (base, None)), "refused")
    nested = new.replace(_WHOLE[_PLAIN + 2], _WHOLE[_PLAIN + 2].replace("assert ", "assert (") + ")")
    expect("a joined row written otherwise", compare((nested, None), (base, None)), "refused")
    other = new.replace(_WHOLE[_PLAIN], f"assert {_GV} && ({_LIT_D})")
    expect("a joined row over two fields", compare((other, None), (base, None)), "refused")
    before = new
    for pad in ("  ", "    ", "      "):
        before = before.replace(f"{pad}{_WHOLE[_PLAIN - 1]}\n{pad}{_WHOLE[_PLAIN]}",
                                f"{pad}{_WHOLE[_PLAIN]}\n{pad}{_WHOLE[_PLAIN - 1]}")
    expect("a joined row before the last plain row", compare((before, None), (base, None)), "refused")
    loop = Loop.__new__(Loop)
    consts = [Row("live", t, LIVE_ROW.match(t)) for t in
              ("acc(lvloc(GB_A__0()).lv, write / 2)", "acc(lvloc(GB_B__1()).lv, write / 2)")]
    loop.groups = [(r, []) for r in consts]
    expect("`const` objects only: no joined row", str(len(loop.run())), "2")
    # the rows of a written atom's own read (record 0087 item 7), in a loop with no group and beside Part 1's runs
    read = "this loop invariant reads `p->q` for `owns(*p->q)`, which the loop does not hold before that atom"
    suffix = " (`owns`, `reads` and `live` are read before every `owns_block`)"
    row, user = "assert a ==> h", "assert a ==> g"

    def marked(text: str, mp: str, message: str = read, reason: str = "assert.failed") -> str:
        """The map with the item-7 message on every `row` line, the other rows as `mp` has them."""
        at = {i for i, x in enumerate(text.split("\n"), 1) if x.strip() == row}
        keep = [r for r in mp.splitlines(True) if int(r.split("\t")[0]) not in at]
        keep += [f"{i}\t{reason}\tpermission\tt.c\t2\t3\t{message}\n" for i in at]
        return "".join(sorted(keep, key=lambda r: int(r.split("\t")[0])))

    plain = ["method f__0()", "{", "  assert x", f"  {user}", "  label lh_0", "  while (b)", "    invariant a",
             "  {", "    x := 1", f"    {user}", "  }", "}", ""]
    with_rows = plain[:3] + [f"  {row}"] + plain[3:10] + [f"    {row}"] + plain[10:]
    rb, rn = "\n".join(plain), "\n".join(with_rows)
    rbm, rnm = _map(rb), marked(rn, _map(rn))
    expect("an atom's read rows", compare((rn, rnm), (rb, rbm)), "restored")
    expect("an atom's read rows with the words on `owns`", compare((rn, marked(rn, _map(rn), read + suffix)), (rb, rbm)),
           "restored")
    expect("another message: nothing taken", compare((rn, marked(rn, _map(rn), "another row")), (rb, rbm)),
           "refused: the inverse's text differs")
    expect("other words after the message", compare((rn, marked(rn, _map(rn), read + " (x)")), (rb, rbm)),
           "refused: the inverse's text differs")
    expect("an atom's read row under another reason", compare((rn, marked(rn, _map(rn), read, "fold.failed")), (rb, rbm)),
           "refused: a row of a written atom's own read")
    expect("an atom's read row under another category",
           compare((rn, rnm.replace("permission\tt.c\t2", "leak\tt.c\t2")), (rb, rbm)),
           "refused: a row of a written atom's own read")
    at_end = with_rows.index(f"    {row}")
    for name, lines_ in (("at the entry alone", with_rows[:at_end] + with_rows[at_end + 1:]),
                         ("at the end alone", with_rows[:3] + with_rows[4:])):
        text = "\n".join(lines_)
        expect(f"an atom's read row {name}", compare((text, marked(text, _map(text))), (rb, rbm)), "refused: line")
    other = "\n".join(with_rows[:at_end] + ["    assert a ==> i"] + with_rows[at_end + 1:])
    said = "".join(r for r in marked(other, _map(other)).splitlines(True) if int(r.split("\t")[0]) != at_end + 1) \
        + f"{at_end + 1}\tassert.failed\tpermission\tt.c\t2\t3\t{read}\n"
    expect("another condition at the end", compare((other, said), (rb, rbm)), "refused: line")
    stray = "\n".join(with_rows[:-2] + [f"  {row}", "}", ""])
    expect("an atom's read row at no loop", compare((stray, marked(stray, _map(stray))), (rb, rbm)), "refused: line")
    # between Part 1's run and the `while`, and behind its run at the end of a body: they go first
    runs = [i for i, x in enumerate(new.split("\n")) if x.strip() == _WHOLE[-1]]  # outer entry, inner entry and end, outer end
    for name, at_ in (("the outer loop", (runs[0], runs[-1])), ("the inner loop, before its walk's entry", runs[1:3])):
        lines_ = new.split("\n")
        for i in sorted(at_, reverse=True):
            lines_.insert(i + 1, lines_[i][:lines_[i].index("assert")] + row)
        beside = "\n".join(lines_)
        expect(f"an atom's read rows behind the groups' run of {name}",
               compare((beside, marked(beside, _map(beside))), (base, bm)), "restored")
    for p in problems:
        print(f"FAIL {p}")
    print(f"self-test: {count} cases, " + ("ok" if not problems else f"{len(problems)} failed"))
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
    mp = Path(str(x) + ".map")
    try:
        out, om = apply(x.read_text(), mp.read_text() if mp.exists() else None)
    except Refused as e:
        print(f"refused: {e}", file=sys.stderr)
        return 1
    y.write_text(out)
    if om is not None:
        Path(str(y) + ".map").write_text(om)
    return 0


if __name__ == "__main__":
    sys.exit(main())
