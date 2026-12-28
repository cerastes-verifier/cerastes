#!/usr/bin/env python3
"""silicon.py <file.vpr> ...: run Silicon on each file with the harness's own command line (run_tests.silicon_command)."""
import sys, os, re, time, subprocess
from pathlib import Path
sys.path.insert(0, "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/scripts")
import run_tests as rt
env = dict(os.environ)
for l in open("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/env.sh"):
    m = re.match(r'export (\w+)="(.*)"', l.strip())
    if m:
        env[m.group(1)] = m.group(2)
for f in sys.argv[1:]:
    p = Path(f)
    t0 = time.time()
    r = rt.run_in_group(rt.silicon_command(p, env), env, 300, text=True)
    res = rt.parse_silicon_output(r.stdout + r.stderr, r.returncode)
    print(p.name, "verified" if res.verified else "errors", f"{time.time()-t0:.1f}s", res.problem or "")
    for e in res.errors:
        print("   ", e)
