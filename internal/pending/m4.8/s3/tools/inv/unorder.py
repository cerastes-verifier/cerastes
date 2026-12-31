#!/usr/bin/env python3
"""unorder.py NEW_TREE BASE_TREE [--list FILE] | unorder.py IN.vpr OUT.vpr | unorder.py --test

The inverse of record 0088 item 1's lowering, for the proof that a program's Viper changed only as the item says.
Given a `.vpr` and its `.map` of the build with item 1 it gives back the text and the map of the build before:

  - the prelude line `  function rank(r: Ref): Int` goes; every map row and every `// expect:` header line number that
    names a later line drops by one;
  - `((A != null) && (B != null)) && (lvloc(block_of(A)) == lvloc(block_of(B)))` becomes the same with
    `(block_of(A) == block_of(B))`;
  - innermost first, C's order `(block_of(A) == block_of(B)) ? (offset_of(A) OP offset_of(B)) : (... (rank(A) OP
    rank(B)))` becomes `offset_of(A) OP offset_of(B)`.

A complete-object test is taken back only together with C's order of the SAME two operands (`pair_check`): in a
statement, `(test) && (C's order)`; in code, the row is the whole of an `assert` and the value follows it in the same
method, one value to a row.  A test beside the plain offset comparison would be two members compared by their offsets in
two blocks, which is unsound, so the file fails; so does C's order without its test.

It changes only these exact shapes and stops on a shape that it does not know: a `rank(` it cannot take back, a `rank`
declaration with no ordering, an ordering without the declaration, two declarations.  It touches nothing else, so it
works on a file that another rule changed too (the other changes stay and must then be equal in the base).  It is a
proof tool, not a filter."""

from __future__ import annotations

import re
import sys
from pathlib import Path

DECL = "  function rank(r: Ref): Int"
CHECKOUT = re.compile(r"/[^\s\"]*?/\.claude/worktrees/[^/\s]+(?:/build/m4.8/s[0-9]+/[A-Za-z0-9_-]+-wt)?/")
RANK_USE = re.compile(r"(?<![A-Za-z0-9_$'])rank\(")
RANK_OP = re.compile(r"\) (<=|<|>=|>) rank\(")
MEMBER = re.compile(r"(method|function|predicate) ")
EXPECT_LINE = re.compile(r"@ L(\d+)")


class Refused(Exception):
    pass


def operand(s: str, i: int) -> str:
    """The balanced text that starts at s[i] and ends before the first unmatched `)`."""
    depth = 0
    for j in range(i, len(s)):
        if s[j] == "(":
            depth += 1
        elif s[j] == ")":
            if depth == 0:
                return s[i:j]
            depth -= 1
    raise Refused(f"unbalanced parentheses: {s[i:i + 80]!r}")


def c_order(a: str, b: str, op: str) -> str:
    strict = "<" if op[0] == "<" else ">"
    return (f"(block_of({a}) == block_of({b})) ? (offset_of({a}) {op} offset_of({b})) : "
            f"(((parent_of(block_of({a})) == parent_of(block_of({b}))) && (!((index_of(block_of({a})) < "
            f"index_of(block_of({b}))) ? ((offset_of({a}) == len(block_of({a}))) && (offset_of({b}) == 0)) : "
            f"((offset_of({b}) == len(block_of({b}))) && (offset_of({a}) == 0))))) ? "
            f"(index_of(block_of({a})) {strict} index_of(block_of({b}))) : (rank({a}) {op} rank({b})))")


def complete_test(a: str, b: str) -> str:
    return f"(({a} != null) && ({b} != null)) && (lvloc(block_of({a})) == lvloc(block_of({b})))"


def orderings(line: str) -> set[tuple[str, str, str]]:
    """The (a, b, op) of every `(rank(a) op rank(b))` of the line; another use of `rank` is left to `inverse_line`."""
    found = set()
    start = 0
    while (k := line.find("(rank(", start)) >= 0:
        start = k + 1
        a = operand(line, k + len("(rank("))
        m = RANK_OP.match(line, k + len("(rank(") + len(a))
        if m:
            found.add((a, operand(line, m.end()), m.group(1)))
    return found


def complete_tests(line: str) -> set[tuple[str, str]]:
    """The (a, b) of every complete-object test of the line."""
    found = set()
    start = 0
    while (k := line.find("(lvloc(block_of(", start)) >= 0:
        start = k + 1
        a = operand(line, k + len("(lvloc(block_of("))
        mid = f"(lvloc(block_of({a})) == lvloc(block_of("
        if line.startswith(mid, k):
            b = operand(line, k + len(mid))
            if complete_test(a, b) in line:
                found.add((a, b))
    return found


def pair_check(lines: list[str]) -> None:
    """Refuses the file unless every complete-object test stands with C's order of the same two operands, and every C's
    order with its test."""
    rows: dict[tuple[str, str], int] = {}

    def close() -> None:
        for (a, b), n in rows.items():
            if n:
                raise Refused(f"a complete-object row with no C's order of its operands after it in its method: "
                              f"`{a[:60]}`, `{b[:60]}`")
        rows.clear()

    for line in lines:
        if MEMBER.match(line):
            close()
        statements: dict[tuple[str, str, str], int] = {}
        for a, b in sorted(complete_tests(line)):
            test = complete_test(a, b)
            paired = 0
            for op in ("<=", "<", ">=", ">"):
                n = line.count(f"({test}) && ({c_order(a, b, op)})")
                statements[(a, b, op)] = n
                paired += n
            if line.strip() == f"assert {test}":
                rows[(a, b)] = rows.get((a, b), 0) + 1
            elif paired != line.count(test):
                raise Refused(f"a complete-object test that does not stand with C's order of its operands: "
                              f"`{a[:60]}`, `{b[:60]}`")
        for a, b, op in sorted(orderings(line)):
            n = line.count(c_order(a, b, op)) - statements.get((a, b, op), 0)
            if n > rows.get((a, b), 0):
                raise Refused(f"C's order of `{a[:60]}` {op} `{b[:60]}` without its complete-object test")
            if n:
                rows[(a, b)] -= n
    close()


def inverse_line(line: str) -> tuple[str, int]:
    """The line of the build before, and the number of orderings taken back."""
    done = 0
    while True:
        k = line.rfind("(rank(")
        if k < 0:
            break
        a = operand(line, k + len("(rank("))
        rest = k + len("(rank(") + len(a)
        m = re.compile(r"\) (<=|<|>=|>) rank\(").match(line, rest)
        if not m:
            raise Refused(f"a `rank` that is not one side of an ordering: {line[k:k + 120]!r}")
        op = m.group(1)
        b = operand(line, m.end())
        whole = c_order(a, b, op)
        if whole not in line:
            raise Refused(f"not C's order of `{a[:60]}` {op} `{b[:60]}`")
        done += line.count(whole)
        line = line.replace(whole, f"offset_of({a}) {op} offset_of({b})")
    start = 0
    while True:
        k = line.find("(lvloc(block_of(", start)
        if k < 0:
            break
        a = operand(line, k + len("(lvloc(block_of("))
        mid = f"(lvloc(block_of({a})) == lvloc(block_of("
        start = k + 1
        if not line.startswith(mid, k):
            continue
        b = operand(line, k + len(mid))
        want = complete_test(a, b)
        if want in line:
            # `pair_check` has found C's order beside every one: the row of a code ordering, or a statement
            done += line.count(want)
            line = line.replace(want, f"(({a} != null) && ({b} != null)) && (block_of({a}) == block_of({b}))")
            start = 0
    if RANK_USE.search(line):
        raise Refused(f"a `rank` that the inverse does not know: {line.strip()[:120]!r}")
    return line, done


def apply(vpr: str, mp: str | None) -> tuple[str, str | None]:
    lines = vpr.split("\n")
    declared = [i for i, x in enumerate(lines) if x == DECL]
    if len(declared) > 1:
        raise Refused("two declarations of `rank`")
    total = len(lines)
    if declared:
        gone = declared[0] + 1
        del lines[declared[0]]
        lines = [EXPECT_LINE.sub(lambda m: f"@ L{int(m.group(1)) - 1}" if int(m.group(1)) > gone else m.group(0), x)
                 if x.startswith("// expect:") else x for x in lines]
    else:
        gone = 0
    out, done = [], 0
    for x in lines:
        y, n = inverse_line(x)
        out.append(y)
        done += n
    # after the shapes `inverse_line` does not know, so that each refusal names its own fault
    pair_check(lines)
    if declared and not done:
        raise Refused("`rank` is declared and no ordering is taken back")
    if done and not declared:
        raise Refused("an ordering of the new kind without the declaration of `rank`")
    om = None
    if mp is not None:
        rows = []
        for row in mp.split("\n"):
            if row == "":
                rows.append(row)
                continue
            first, tab, rest = row.partition("\t")
            if not tab or not first.isdigit() or not 1 <= int(first) <= total:
                raise Refused(f"a map row that does not start with a line of the file: {row[:120]!r}")
            n = int(first)
            if gone and n == gone:
                raise Refused("a map row names the declaration of `rank`")
            rows.append(f"{n - 1 if gone and n > gone else n}\t{rest}")
        om = "\n".join(rows)
    return "\n".join(out), om


def norm(text: str) -> str:
    return CHECKOUT.sub("W/", text)


def read(path: Path) -> str | None:
    return norm(path.read_text()) if path.exists() else None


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


# --- the self-test -------------------------------------------------------------------------------------------------

def _same(a: str, b: str) -> str:
    return f"(({a} != null) && ({b} != null)) && (block_of({a}) == block_of({b}))"


def _sample(new: bool, other: str = "") -> str:
    """A method with a code ordering (row and value), a today's-meaning statement and two statements of C's order, one of
    them over an operand that holds a statement of its own; `other` stands on the value's and the statements' lines
    (another rule's text; a row is the whole of its `assert`)."""
    p, q = "v_p__0", "loc(member(v_s__1, 0), 1)"
    row = complete_test(p, q) if new else _same(p, q)
    value = c_order(p, q, "<") if new else f"offset_of({p}) < offset_of({q})"
    today = f"({_same(p, q)}) && (offset_of({p}) <= offset_of({q}))"
    lines = ['// expect: error assert:assertion.false @ L12', "domain Block {", "  function lvloc(b: Block): Ref"]
    if new:
        lines.append(DECL)
    lines += ["}", "method f__0()", "{", f"  assert {row}", f"  r := ({value}){other}",
              f"  assert {today}{other}"]
    for op in (">=", ">"):
        inner = (f"({complete_test(p, q)}) && ({c_order(p, q, '<=')})" if new
                 else f"({_same(p, q)}) && (offset_of({p}) <= offset_of({q}))")
        t = f"(({inner}) ? {p} : {q})"
        order = c_order(t, q, op) if new else f"offset_of({t}) {op} offset_of({q})"
        lines.append(f"  assert ({complete_test(t, q) if new else _same(t, q)}) && ({order}){other}")
    lines += ["  assert false", "}", ""]
    text = "\n".join(lines)
    return text if new else text.replace("@ L12", "@ L11")


def _uses(new: bool, code: bool, uses: int, plain: int) -> str:
    """`uses` orderings of one pair of operands, as statements or as code, `rank` declared in the new kind; the last
    `plain` of these compare offsets in the place of C's order."""
    p, q = "v_p__0", "loc(member(v_s__1, 0), 1)"
    lines = ["domain Block {", "  function lvloc(b: Block): Ref"] + ([DECL] if new else []) + ["}", "method f__0()", "{"]
    for i in range(uses):
        test = complete_test(p, q) if new else _same(p, q)
        value = c_order(p, q, "<") if new and i < uses - plain else f"offset_of({p}) < offset_of({q})"
        lines += [f"  assert {test}", f"  r := ({value})"] if code else [f"  assert ({test}) && ({value})"]
    return "\n".join(lines + ["}", ""])


def _map(vpr: str) -> str:
    return "".join(f"{i}\tassert.failed\tcheck\tt.c\t1\t1\tm\n" for i, x in enumerate(vpr.split("\n"), 1)
                   if x.startswith("  assert"))


def self_test() -> int:
    new, base = _sample(True), _sample(False)
    nm, bm = _map(new), _map(base)
    problems = []

    def expect(name: str, got: str, want: str) -> None:
        if not got.startswith(want):
            problems.append(f"{name}: wanted {want!r}, got {got!r}")
        else:
            print(f"ok  {name}: {got[:100]}")

    expect("round trip", compare((new, nm), (base, bm)), "restored")
    expect("identical", compare((base, bm), (base, bm)), "identical")
    extra = " && old[lh_1](w_a) == w_b"
    x, y = _sample(True, extra), _sample(False, extra)
    expect("another rule's text in both", compare((x, _map(x)), (y, _map(y))), "restored")
    expect("another rule's text in one", compare((x, _map(x)), (base, bm)), "refused")
    weak = new.replace("(index_of(block_of(v_p__0)) < index_of(block_of(loc(member(v_s__1, 0), 1)))) : (rank",
                       "(index_of(block_of(v_p__0)) <= index_of(block_of(loc(member(v_s__1, 0), 1)))) : (rank")
    expect("a sibling operator not strict", compare((weak, nm), (base, bm)), "refused")
    expect("an edge test dropped", compare((new.replace("(offset_of(v_p__0) == len(block_of(v_p__0)))", "true"), nm),
                                           (base, bm)), "refused")
    bare = base.replace("assert false", "assert rank(v_p__0) > 0")
    expect("a bare rank", compare((bare, None), (base, None)), "refused")
    expect("no declaration", compare((new.replace(DECL + "\n", ""), None), (base, None)), "refused")
    expect("two declarations", compare((new.replace(DECL, DECL + "\n" + DECL), None), (base, None)), "refused")
    expect("a declaration and no ordering",
           compare((base.replace("}\nmethod", DECL + "\n}\nmethod"), None), (base, None)), "refused")
    for code, kind in ((False, "statement"), (True, "code ordering")):
        for uses in (1, 2):
            expect(f"{uses} {kind}(s) as lowered", compare((_uses(True, code, uses, 0), None),
                                                          (_uses(False, code, uses, 0), None)), "restored")
            expect(f"{uses} {kind}(s), one compared by plain offsets",
                   compare((_uses(True, code, uses, 1), None), (_uses(False, code, uses, 0), None)),
                   "refused: a complete-object")
    row, old_row = (f"  assert {f('v_p__0', 'loc(member(v_s__1, 0), 1)')}\n" for f in (complete_test, _same))
    expect("C's order with no complete-object test", compare((new.replace(row, old_row), None), (base, None)),
           "refused: C's order of")
    expect("an ordering on one complete object with no rank",
           compare((base.replace(_same("v_p__0", "loc(member(v_s__1, 0), 1)"),
                                 complete_test("v_p__0", "loc(member(v_s__1, 0), 1)")), None), (base, None)), "refused")
    expect("one more changed line", compare((new.replace("assert false", "assert true"), nm), (base, bm)), "refused")
    expect("a map row changed", compare((new, nm.replace("t.c", "u.c")), (base, bm)), "refused")
    expect("a map row on the declaration", compare((new, nm + "4\tx\n"), (base, bm)), "refused")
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
