#!/usr/bin/env python3
# feval.py <spec> [lib]: the front end's own value of each row of a spec (see probe.py), found with static_assert(e != k) for k in 0..K.
import subprocess, sys, os, re
S = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3"
spec = sys.argv[1]; lib = sys.argv[2] if len(sys.argv) > 2 else "libstdc++"
drv = os.environ.get("DRV", S + "/frozen/xs1/cerastes"); K = int(os.environ.get("K", "70"))
out = os.path.splitext(spec)[0] + ".d"; os.makedirs(out, exist_ok=True)
pre, rows = open(spec).read().split("\n---\n", 1)
rows = [r.strip() for r in rows.splitlines() if r.strip() and not r.strip().startswith("//")]
items = []
for r in rows:
    items += ["(long long)(" + r[2:].strip() + ")"] if r.startswith("v:") else ["(long long)sizeof(" + r + ")", "(long long)alignof(" + r + ")"]
f = out + "/feval_%s.cpp" % lib.replace("+", "x")
npre = pre.count("\n") + 1
open(f, "w").write(pre + "\n" + "".join("static_assert(%s != %d, \"\");\n" % (e, k) for e in items for k in range(K)))
p = subprocess.run([drv, "verify", "--stdlib=" + lib, "--cerastes_verify_selftest=silicon_timeout", f], capture_output=True, text=True)
t = p.stdout + p.stderr
got = {}
for m in re.finditer(r'"%s", line (\d+): error' % re.escape(f), t):
    n = int(m.group(1)) - npre - 1
    got.setdefault(n // K, []).append(n % K)
for i, e in enumerate(items):
    print("%-60s front end (%s): %s" % (e[11:], lib, got.get(i, "none in 0..%d" % (K - 1))))
