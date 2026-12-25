#!/usr/bin/env python3
"""smtstat.py <log.smt2>...: size facts of a Silicon prover log (lines, bytes, push, check-sat, longest line)."""
import sys, re
for p in sys.argv[1:]:
    n = b = push = cs = longest = permlong = 0
    for l in open(p, errors="replace"):
        n += 1; b += len(l); push += l.startswith("(push)"); cs += l.startswith("(check-sat")
        if len(l) > longest: longest = len(l)
    print(p.split("/")[-2], "lines", n, "MB %.2f" % (b / 1e6), "push", push, "check-sat", cs, "longest_line", longest)
