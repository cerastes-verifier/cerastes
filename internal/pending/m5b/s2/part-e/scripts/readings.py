#!/usr/bin/env python3
"""The comparison of the two readings (decision 0011 item 4) on every .c/.cpp file under tests/ and doc/, with each
test's modes and verify options, through the lane's probe switch CERASTES_PROBE_READINGS.
usage: readings.py <outfile> <bin-dir> <jobs>"""
import concurrent.futures, os, signal, subprocess, sys
from pathlib import Path
sys.path.insert(0, "scripts")
import run_tests as rt
out = Path(sys.argv[1]); binary = str(Path(sys.argv[2]) / "cerastes"); jobs = int(sys.argv[3])
files = sorted(p for d in ("tests", "doc") for e in ("*.c", "*.cpp") for p in Path(d).rglob(e))
runs = []
for f in files:
    exp = rt.read_header(f.resolve())
    if isinstance(exp, rt.Expectation):
        runs += [(f, m, exp.verify_options) for m in (exp.modes or [None])]
    else:
        runs.append((f, None, []))
env = dict(os.environ, CERASTES_PROBE_READINGS="1", CERASTES_PROBE_NOSILICON="1")
def one(run):
    f, mode, opts = run
    std = rt.VERIFY_STD_OPTIONS.get(mode) or ("--std=c23" if f.suffix == ".c" else "--std=c++20")
    cmd = [binary, "verify", str(f), std, *opts]
    p = subprocess.Popen(cmd, env=env, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, errors="replace",
                         start_new_session=True)
    try:
        so, se = p.communicate(timeout=300)
        rc = p.returncode
    except subprocess.TimeoutExpired:
        os.killpg(p.pid, signal.SIGKILL)
        so, se = p.communicate()
        rc = "TIMEOUT"
    head = so.split("\n", 1)[0]
    if head.startswith("PROBE-READINGS"):
        body = " | ".join(x for x in so.split("\n")[1:] if "error:" in x or "warning:" in x)
        result = head[len("PROBE-READINGS "):] + ("\t" + body if body else "")
    else:
        first = next((x for x in (se + so).split("\n") if "error" in x), "")
        result = f"no-comparison exit {rc}\t{first}"
    return f"{f}\t{mode}\t{result}"
with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
    lines = list(ex.map(one, runs))
out.write_text("".join(line + "\n" for line in lines))
from collections import Counter
print(len(runs), "runs", dict(Counter(l.split("\t")[2] for l in lines)))
