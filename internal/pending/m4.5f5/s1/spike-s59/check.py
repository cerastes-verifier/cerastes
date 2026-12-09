#!/usr/bin/env python3
"""compare each fixture's header with Silicon's output (uses scripts/run_tests.py's parser)"""
import sys, re, os
W = "/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5"
sys.path.insert(0, W + "/scripts")
import run_tests as rt
rows = []
for f in sys.argv[1:]:
    base = f[:-4]
    exp = []
    verified = False
    for line in open(f):
        if not line.startswith("//"):
            break
        m = re.match(r"// expect: error (\S+) @ L(\d+)", line)
        if m:
            exp.append((m.group(1), int(m.group(2))))
        if line.startswith("// expect: verified"):
            verified = True
    out = open(base + ".out").read()
    r = rt.parse_silicon_output(out, 0 if "successfully" in out else 1)
    act = sorted((f"{e.category}:{e.reason}", e.line) for e in r.errors)
    exp = sorted(exp)
    ok = (act == exp) and (r.verified if verified else True) and not r.problem if hasattr(r, "problem") else act == exp
    t = ""
    print(("PASS " if act == exp else "FAIL ") + os.path.basename(f), "expected", exp if exp else "verified", "actual", act if act else ("verified" if "successfully" in out else out[:200]))
