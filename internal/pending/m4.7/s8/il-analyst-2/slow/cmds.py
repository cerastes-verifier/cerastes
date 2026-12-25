#!/usr/bin/env python3
"""cmds.py <log.smt2>...: SMT commands of a prover log: count, total characters, the five largest; with -p, print the head of the largest."""
import sys
def cmds(p):
    out, depth, buf = [], 0, []
    for l in open(p):
        if l.lstrip().startswith(";"):
            continue
        s = l.strip()
        if depth == 0 and not s.startswith("("):
            continue
        buf.append(s); depth += s.count("(") - s.count(")")
        if depth <= 0:
            out.append(" ".join(buf)); buf, depth = [], 0
    return out
args = [a for a in sys.argv[1:] if a != "-p"]
for p in args:
    c = cmds(p)
    print(p.split("/")[-2], "commands", len(c), "chars", sum(map(len, c)), "largest", sorted(map(len, c), reverse=True)[:3], "check-sat", sum(x.startswith("(check-sat") for x in c))
    if "-p" in sys.argv:
        print(max(c, key=len)[:2500])
