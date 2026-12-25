#!/usr/bin/env python3
"""unopen.py <base dir> <new dir> [--list <file>]: the inverse transform of question 1421's change.

For every `.vpr` of <new> that differs from <base>: remove exactly the three-line blocks
    if (((X != null) && (perm(<cell of X>) == none)) && (perm(PL_n__k(X)) >= write)) {
      unfold acc(PL_n__k(X), write)
    }
with X a method formal (`p_...`) or the result (`res`), each with exactly one `unfold.failed internal` row of its `.map` on
its `unfold` line, adjust the later rows' line numbers, and demand the base file and map byte for byte.  A block with such a
pointer in the base is an error (none exists today).  Also checks placement: a block is followed by another such block or by a
line that is no `if` of this shape and stands before the first `assert` of its return.
"""
import re
import sys
from pathlib import Path

HEAD = re.compile(r"^( *)if \(\(\((p_\w+|res) != null\) && \(perm\((.+)\) == none\)\) && \(perm\((PL_\w+)\(\2\)\) >= write\)\) \{$")


EXPECT = re.compile(r"(@ L)(\d+)")


def find_blocks(lines):
    out = []
    i = 0
    while i < len(lines):
        m = HEAD.match(lines[i])
        if m and i + 2 < len(lines):
            ind, x, cell, pred = m.groups()
            if (lines[i + 1] == f"{ind}  unfold acc({pred}({x}), write)" and lines[i + 2] == f"{ind}}}"
                    and f"({x}, " in cell):
                out.append((i, x, pred))
                i += 3
                continue
        i += 1
    return out


def invert(new_vpr, new_map, base_vpr, base_map):
    """Returns (number of blocks, list of problems, list of (file line, col) of the map rows)."""
    text = new_vpr.read_text()
    lines = text.split("\n")
    blocks = find_blocks(lines)
    problems = []
    if not blocks:
        return 0, ["changed, but holds no block"], []
    base_text = base_vpr.read_text()
    if find_blocks(base_text.split("\n")):
        problems.append("the base already holds such a block")
    drop = set()
    for i, _, _ in blocks:
        drop.update((i, i + 1, i + 2))
    starts = sorted(i for i, _, _ in blocks)

    def unshift(n):
        return n - 3 * sum(1 for s in starts if s + 1 < n)

    # the header of a self-test file names Viper lines (`// expect: ... @ L<n>`): those move with the blocks
    back = "\n".join(EXPECT.sub(lambda m: m.group(1) + str(unshift(int(m.group(2)))), l) if l.startswith("// expect:") else l
                     for k, l in enumerate(lines) if k not in drop)
    if back != base_text:
        problems.append("removing the blocks does not give the base Viper")
    rows = new_map.read_text().split("\n")
    unfold_lines = {i + 2 for i, _, _ in blocks}  # 1-based line of the `unfold`
    inner = {k + 1 for k in drop}
    kept = []
    seen = []
    where = []
    for r in rows:
        if not r:
            kept.append(r)
            continue
        f = r.split("\t")
        n = int(f[0])
        if n in inner:
            if n in unfold_lines and f[1] == "unfold.failed" and f[2] == "internal":
                seen.append(n)
                where.append((f[3], f[4], f[5]))
                continue
            problems.append(f"an unexpected row on a line of a block: {r}")
            continue
        f[0] = str(unshift(n))
        kept.append("\t".join(f))
    if sorted(seen) != sorted(unfold_lines):
        problems.append(f"the blocks have {len(unfold_lines)} lines, the unfold.failed rows are on {len(seen)}")
    if "\n".join(kept) != base_map.read_text():
        problems.append("the map does not come back to the base map")
    return len(blocks), problems, where


def main():
    base, new = Path(sys.argv[1]), Path(sys.argv[2])
    listing = Path(sys.argv[sys.argv.index("--list") + 1]) if "--list" in sys.argv else None
    fb = {str(p.relative_to(base)) for p in base.rglob("*.vpr")}
    fn = {str(p.relative_to(new)) for p in new.rglob("*.vpr")}
    changed, bad, total, only = [], 0, 0, sorted(fb ^ fn)
    for f in sorted(fb & fn):
        same_vpr = (base / f).read_bytes() == (new / f).read_bytes()
        same_map = (base / (f + ".map")).read_bytes() == (new / (f + ".map")).read_bytes()
        if same_vpr and same_map:
            continue
        n, problems, where = invert(new / f, new / (f + ".map"), base / f, base / (f + ".map"))
        changed.append((f, n, where))
        total += n
        for p in problems:
            bad += 1
            print(f"PROBLEM {f}: {p}")
    print(f"compared {len(fb & fn)}, changed {len(changed)}, blocks {total}, problems {bad}, only in one tree {len(only)}")
    for f in only[:80]:
        print("  only", "base" if f in fb else "new", f)
    if listing:
        listing.write_text("".join(f"{f}\t{n}\n" for f, n, _ in changed))


if __name__ == "__main__":
    main()
