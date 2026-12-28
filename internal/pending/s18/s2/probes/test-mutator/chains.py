#!/usr/bin/env python3
"""chains.py <vpr dir>: the programs whose Viper holds an inserted unfold over a chain: an if whose one statement is `unfold acc(P(loc(member(...` and whose
guard holds at least one `> none` pair in front of the closed test (the chain step of 0073 item 18). Prints file, method, line, guard argument."""
import sys, re, os
from pathlib import Path
root = Path(sys.argv[1])
res = []
for f in sorted(root.rglob("*.vpr")):
    lines = f.read_text().split("\n")
    meth = None
    for i, l in enumerate(lines):
        m = re.match(r"method (\S+?)\(", l)
        if m:
            meth = m.group(1)
        s = l.lstrip()
        if s.startswith("if (") and i + 2 < len(lines) and lines[i + 1].lstrip().startswith("unfold acc(") and lines[i + 2].strip() == "}" \
                and "> none" in s and s.endswith(">= write)) {"):
            arg = re.match(r"unfold acc\((PL_\w+|[A-Za-z_]\w*)\((.*)\), write\)$", lines[i + 1].strip())
            if arg and arg.group(2).startswith("loc(member("):
                res.append((str(f.relative_to(root)), meth, i + 1, arg.group(2)))
for r in res:
    print("\t".join(map(str, r)))
