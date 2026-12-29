#!/usr/bin/env python3
"""readme_row.py <tests/README.md with the conflict>: the one expected conflict of the assembly.  Both sides inserted text into the long `memory/`
row: the row of the merged-onto side (the first) is kept and our insertion is put into it after the same words.  Anything else is left as it is
(exit 1)."""
import difflib
import re
import subprocess
import sys

W = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3"
path = sys.argv[1]
text = open(path, encoding="utf-8").read()


def memory_row(content: str) -> str:
    return next(line for line in content.split("\n") if line.startswith("| `memory/` |"))


blocks = re.findall(r"^<<<<<<< .*?\n(.*?)^=======\n(.*?)^>>>>>>> .*?\n", text, re.M | re.S)
if len(blocks) != 1 or text.count("\n<<<<<<< ") != 1:
    sys.exit("readme_row: not exactly one conflict")
theirs, ours = (memory_row(b) for b in blocks[0])
base = memory_row(subprocess.run(["git", "-C", W, "show", "155d4237e9:tests/README.md"], capture_output=True, text=True, check=True).stdout)
ops = [o for o in difflib.SequenceMatcher(None, base, ours, autojunk=False).get_opcodes() if o[0] != "equal"]
if len(ops) != 1 or ops[0][0] != "insert":
    sys.exit("readme_row: our change of the row is not one insertion")
_, at, _, j1, j2 = ops[0]
anchor = base[at - 60:at]
if theirs.count(anchor) != 1:
    sys.exit("readme_row: the words before our insertion are not in the other row once")
merged = theirs.replace(anchor, anchor + ours[j1:j2])
open(path, "w", encoding="utf-8").write(re.sub(r"^<<<<<<< .*?^>>>>>>> [^\n]*\n", lambda _: merged + "\n", text, flags=re.M | re.S))
print("readme_row: resolved, the row has both insertions")
