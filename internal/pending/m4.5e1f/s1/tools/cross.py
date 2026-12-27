#!/usr/bin/env python3
"""cross.py: independent cross-checks of the step B comparison: the programs of main's new tests in both trees, byte for byte
(paths normalized); only-new against the tests our commits added; only-base against the tests they removed; the two lists
against V-A and V-D as sets.  Read only."""
import re
import subprocess
import sys
from pathlib import Path

W = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f")
S = W / "build/m4.5e1f/s1"
sys.path.insert(0, str(S / "tools"))
import invcommon  # noqa: E402


def names(flt, a, b):
    return set(subprocess.run(["git", "-C", str(W), "diff", "--no-renames", "--name-only", f"--diff-filter={flt}", a, b, "--", "tests", "doc"],
                              capture_output=True, text=True, check=True).stdout.split())


def test_of(rel):
    return re.sub(r"\.(?:c\+\+\d+|c\d+)\.vpr$", "", rel)


new, base = S / "g1/vpr", S / "mbase/vpr"
a, b = {f for f in invcommon.walk(new) if f.endswith(".vpr")}, {f for f in invcommon.walk(base) if f.endswith(".vpr")}
main_new = names("A", "57ece29be0", "1d95a36f9e")
mine = [f for f in a & b if test_of(f) in main_new]
diff = [f for f in mine
        if any(invcommon.norm((new / (f + e)).read_text()) != invcommon.norm((base / (f + e)).read_text()) for e in ("", ".map"))]
print(f"main's new files under tests and doc: {len(main_new)}; their programs in both trees: {len(mine)} "
      f"({len({test_of(f) for f in mine})} tests); differing: {len(diff)}")
ours_added = names("A", "1d95a36f9e", "87a88f54dc")
ours_removed = names("D", "1d95a36f9e", "87a88f54dc")
for label, files, allowed in (("only-new", a - b, ours_added), ("only-base", b - a, ours_removed)):
    other = sorted(f for f in files if test_of(f) not in allowed)
    print(f"{label}: {len(files)} programs, {len({test_of(f) for f in files})} tests; not from our commits: {len(other)} {other[:5]}")
for mine_list, theirs in (("v-least", "a1/v-a.txt"), ("v-orderd", "d2/v-d.txt")):
    x = set((S / "g1/composed" / f"{mine_list}.txt").read_text().split())
    y = set((S / theirs).read_text().split())
    print(f"{mine_list} == {theirs}: {x == y} ({len(x)}, {len(y)})")
