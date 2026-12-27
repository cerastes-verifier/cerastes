#!/usr/bin/env python3
"""composed.py NEW_TREE BASE_TREE OUT_DIR: the two inverses of record 0081 together (Merge M, plan section 3 T-U): first
tools/unleast.py (only for a file that holds a least statement: the statements go, `perm(F.f)` comes back), then
tools/unorderd.py (the marked rows go back behind the amounts).  In that order, because unorderd reads the lines of a
call as the base writes them, without statements.  Each inverse only removes least statements or moves marked rows, so a
file whose composed inverse gives the base's text and map byte for byte differs by these two changes alone.  Writes
OUT_DIR/{v-least,v-orderd,v-both}.txt (the restored files by what changed them), only-new.txt and only-base.txt."""

from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1/tools")

import invcommon  # noqa: E402
import unleast  # noqa: E402
import unorderd  # noqa: E402


def composed(lines: list[str]) -> tuple[list[str], list[int]]:
    if any(unleast.TAG in line for line in lines):
        mid, o1 = unleast.inverse(lines)
    else:
        mid, o1 = lines, list(range(1, len(lines) + 1))
    out, o2 = unorderd.inverse(mid)
    return out, [o1[o - 1] if o else 0 for o in o2]


def kinds(path: Path) -> tuple[bool, bool]:
    """(a least statement removed, rows moved) for a restored file."""
    lines = invcommon.norm(path.read_text()).split("\n")
    least = any(unleast.TAG in line for line in lines)
    mid = unleast.inverse(lines)[0] if least else lines
    return least, unorderd.inverse(mid)[0] != mid


def main() -> int:
    new, base, out = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3])
    out.mkdir(parents=True, exist_ok=True)
    listing = out / "restored.txt"
    rc = invcommon.compare_trees(composed, new, base, listing)
    lists: dict[str, list[str]] = {"v-least": [], "v-orderd": [], "v-both": [], "v-neither": []}
    for rel in listing.read_text().split():
        least, moved = kinds(new / rel)
        lists["v-both" if least and moved else "v-least" if least else "v-orderd" if moved else "v-neither"].append(rel)
    a, b = invcommon.walk(new), invcommon.walk(base)
    lists["only-new"] = sorted(x for x in a - b if x.endswith(".vpr"))
    lists["only-base"] = sorted(x for x in b - a if x.endswith(".vpr"))
    for name, files in lists.items():
        (out / f"{name}.txt").write_text("".join(f"{f}\n" for f in files))
        print(f"{name}: {len(files)}")
    return rc


if __name__ == "__main__":
    sys.exit(main())
