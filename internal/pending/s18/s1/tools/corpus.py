#!/usr/bin/env python3
"""corpus.py <list of test files> <out dir> [-j N]: every verify run of the listed tests with the tree's binary through the no-prover hook.
A `verified` or `error` run must reach Silicon (accepted); a `rejected` run must print what the baseline printed (S/base/rej-out), paths normalized.
Other kinds are listed as not run."""
import sys, os, re, subprocess, concurrent.futures
from pathlib import Path
W = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18")
S = W / "build/s18/s1"
os.chdir(W)
sys.path.insert(0, "scripts")
import run_tests as rt
HOOK = "--cerastes_verify_selftest=silicon_timeout"
files = [Path(l.strip()) for l in open(sys.argv[1]) if l.strip()]
out = Path(sys.argv[2]); out.mkdir(parents=True, exist_ok=True)
jobs = int(sys.argv[sys.argv.index("-j") + 1]) if "-j" in sys.argv else 2
BIN = os.environ.get("PROBE_BIN", str(W / "build/cerastes"))
MEMRUN = str(S / "tools/memrun")

def norm(t):
    t = t.replace(str(S / "base-wt") + "/", str(W) + "/")
    t = t.replace(str(S / "frozen/base"), str(W / "build"))
    return re.sub(r"/tmp/[A-Za-z0-9_.-]+", "/tmp/X", t)

runs, skipped = [], []
for f in files:
    f = f if f.is_absolute() else W / f
    exp = rt.read_header(f)
    if not isinstance(exp, rt.Expectation) or exp.kind not in ("verified", "error", "rejected"):
        skipped.append((rt.rel(f), getattr(exp, "kind", "bad header")))
        continue
    for mode in exp.modes:
        runs.append((f, mode, exp))

def one(r):
    f, mode, exp = r
    shown = rt.rel(f)
    cmd = [MEMRUN, "timeout", "300", BIN, "verify", shown, rt.VERIFY_STD_OPTIONS[mode], *exp.verify_options]
    if exp.kind != "rejected":
        cmd.append(HOOK)
    p = subprocess.run(cmd, cwd=W, capture_output=True, text=True, errors="replace")
    name = shown.replace("/", "__") + "." + mode + ".txt"
    (out / name).write_text(f"# {' '.join(cmd)}\n# exit {p.returncode}\n{p.stdout}\n---stderr---\n{p.stderr}")
    if exp.kind != "rejected":
        ok = p.returncode == 3 and "Silicon did not finish within 0 seconds" in p.stderr
        return (shown, mode, exp.kind, ok, "" if ok else f"exit {p.returncode}: " + " | ".join(l for l in p.stderr.splitlines() if "error" in l)[:600])
    base = S / "base/rej-out" / name
    if not base.is_file():
        return (shown, mode, exp.kind, False, "no baseline text")
    was = base.read_text(errors="replace")
    mine = f"# exit {p.returncode}\n{p.stdout}\n---stderr---\n{p.stderr}"
    was = was.split("\n", 1)[1]
    ok = norm(was) == norm(mine)
    return (shown, mode, exp.kind, ok, "" if ok else "text differs: " + " | ".join(l for l in p.stderr.splitlines() if "error" in l)[:600])

with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
    results = list(ex.map(one, runs))
import collections
count = collections.Counter((r[2], "ok" if r[3] else "FAIL") for r in results)
print(len(files), "files", len(runs), "runs", dict(count))
for r in results:
    if not r[3]:
        print("FAIL", r[0], r[1], r[2], r[4])
for s in skipped:
    print("not run (kind", s[1] + ")", s[0])
