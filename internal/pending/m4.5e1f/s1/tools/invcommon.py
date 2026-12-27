"""invcommon.py: what unleast.py and unorderd.py share: the position map and self-test header restored through an origin list,
the path normalization of a proof run, and the two-tree comparison.

An inverse is a function `inverse(lines: list[str]) -> (out: list[str], origin: list[int])` where origin[i] is the 1-based
line of the input that output line i comes from, and it raises Refused for any text it does not account for."""

from __future__ import annotations

import re
import sys
from pathlib import Path

W = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f"
# the checkout a proof run or a baseline ran in (the maps and vlibc headers name files by absolute path)
CHECKOUT = re.compile(re.escape(W) + r"/(?:build/m4\.5e1f/s1/[A-Za-z0-9_.-]+-wt/)?")
SELFTEST_EXPECT = re.compile(r"^// expect: error (\S+) @ L(\d+)$")


class Refused(Exception):
    pass


def norm(text: str) -> str:
    return CHECKOUT.sub("W/", text)


def read(path: Path) -> list[str]:
    return path.read_text().split("\n")


def restore_map(map_lines: list[str], origin: list[int]) -> list[str]:
    """The map with its Viper line column renumbered to the output's lines and ordered by it (rows of one line keep their
    order).  `origin` is as the inverse gives it."""
    new_of: dict[int, int] = {}
    for i, o in enumerate(origin, 1):
        if o:
            if o in new_of:
                raise Refused(f"the inverse gave input line {o} twice")
            new_of[o] = i
    body = map_lines[:-1] if map_lines and map_lines[-1] == "" else map_lines
    rows = []
    previous = 0
    for row in body:
        first, tab, rest = row.partition("\t")
        if not tab or not first.isdigit():
            raise Refused(f"a map row that does not start with a line number: {row[:120]!r}")
        n = int(first)
        if n < previous:
            raise Refused(f"the map is not ordered by line at {n}")
        previous = n
        if n not in new_of:
            raise Refused(f"the map names line {n}, which the inverse removes or the file lacks")
        rows.append((new_of[n], rest))
    rows.sort(key=lambda r: r[0])
    out = [f"{n}\t{rest}" for n, rest in rows]
    if map_lines and map_lines[-1] == "":
        out.append("")
    return out


def restore_header(out: list[str], origin: list[int]) -> list[str]:
    """A self-test file's header `// expect: error <category> @ L<n>` names Viper lines: renumbered to the output's, and in
    the harness's order (line, category)."""
    new_of = {o: i for i, o in enumerate(origin, 1) if o}
    idx: list[int] = []
    items: list[tuple[int, str]] = []
    for i, line in enumerate(out):
        if not line.startswith("//"):
            break
        m = SELFTEST_EXPECT.match(line)
        if m:
            n = int(m.group(2))
            if n not in new_of:
                raise Refused(f"the header expects an error at line {n}, which the inverse removes or the file lacks")
            idx.append(i)
            items.append((new_of[n], m.group(1)))
    if idx and idx != list(range(idx[0], idx[0] + len(idx))):
        raise Refused("the header's expect lines are not contiguous")
    for i, (n, cat) in zip(idx, sorted(items)):
        out[i] = f"// expect: error {cat} @ L{n}"
    return out


def apply(inverse, vpr: list[str], mp: list[str] | None) -> tuple[list[str], list[str] | None]:
    out, origin = inverse(vpr)
    out = restore_header(out, origin)
    return out, None if mp is None else restore_map(mp, origin)


def walk(root: Path) -> set[str]:
    return {p.relative_to(root).as_posix() for p in root.rglob("*")
            if p.is_file() and p.name not in ("MANIFEST", ".regen.lock")}


def compare_trees(inverse, new: Path, base: Path, listing: Path | None) -> int:
    """Every .vpr (with its .map) of `new` against `base`: identical, or the inverse gives the base text and map.  Files of
    only one tree are listed.  Status 0 when nothing differs after the inverse and nothing was refused."""
    a, b = walk(new), walk(base)
    other = sorted(f for f in a | b if not f.endswith((".vpr", ".vpr.map")))
    if other:
        print(f"refused: files that are neither .vpr nor .vpr.map: {other[:5]}")
        return 1
    identical, restored, failed = 0, [], []
    for rel in sorted(x for x in a & b if x.endswith(".vpr")):
        m = rel + ".map"
        if (m in a) != (m in b):
            failed.append((rel, "a map in one tree only"))
            continue
        nv, bv = norm((new / rel).read_text()), norm((base / rel).read_text())
        nm = norm((new / m).read_text()) if m in a else None
        bm = norm((base / m).read_text()) if m in b else None
        if nv == bv and nm == bm:
            identical += 1
            continue
        try:
            out, om = apply(inverse, nv.split("\n"), None if nm is None else nm.split("\n"))
        except Refused as e:
            failed.append((rel, f"refused: {e}"))
            continue
        if "\n".join(out) != bv:
            first = next((i + 1 for i, (x, y) in enumerate(zip(out, bv.split("\n"))) if x != y), min(len(out), len(bv.split("\n"))) + 1)
            failed.append((rel, f"the inverse's text differs from the base's from line {first}"))
        elif (None if om is None else "\n".join(om)) != bm:
            failed.append((rel, "the inverse's map differs from the base's"))
        else:
            restored.append(rel)
    orphans = sorted(x for x in a & b if x.endswith(".vpr.map") and x[: -len(".map")] not in (a & b))
    failed += [(x, "a map without its .vpr") for x in orphans]
    print(f"{sum(x.endswith('.vpr') for x in a & b)} programs in both trees: identical {identical}, restored by the inverse "
          f"{len(restored)}, failed {len(failed)}")
    for name, why in failed[:40]:
        print(f"  FAIL {name}: {why}")
    if len(failed) > 40:
        print(f"  ... {len(failed) - 40} more")
    for side, only in (("new", a - b), ("base", b - a)):
        vs = sorted(x for x in only if x.endswith(".vpr"))
        print(f"only in {side}: {len(vs)} programs")
        for x in vs[:30]:
            print(f"  {x}")
    if listing is not None:
        listing.write_text("".join(f"{r}\n" for r in restored))
        print(f"restored list: {listing}")
    return 1 if failed else 0


def main(inverse, doc: str) -> int:
    """`tool NEW_TREE BASE_TREE [--list FILE]`, or `tool IN.vpr OUT.vpr` (the maps beside them, when IN has one)."""
    args = sys.argv[1:]
    listing = None
    if "--list" in args:
        i = args.index("--list")
        listing = Path(args[i + 1])
        del args[i: i + 2]
    if len(args) != 2:
        print(doc, file=sys.stderr)
        return 2
    x, y = Path(args[0]), Path(args[1])
    if x.is_dir() and y.is_dir():
        return compare_trees(inverse, x, y, listing)
    if not x.is_file() or y.is_dir():
        print(f"usage: two directories, or an input file and an output file", file=sys.stderr)
        return 2
    mp = Path(str(x) + ".map")
    try:
        out, om = apply(inverse, read(x), read(mp) if mp.exists() else None)
    except Refused as e:
        print(f"refused: {e}", file=sys.stderr)
        return 1
    y.write_text("\n".join(out))
    if om is not None:
        Path(str(y) + ".map").write_text("\n".join(om))
    return 0
