#!/usr/bin/env python3
"""runall.py <env.sh> <jobs> <out.jsonl> <files...|@list>: run Silicon on each file, as run_tests.py does; one JSON line per file."""
import concurrent.futures as cf, json, os, re, signal, subprocess, sys, time
env = dict(os.environ)
for l in open(sys.argv[1]):
    m = re.match(r'export (\w+)="(.*)"', l)
    if m: env[m.group(1)] = m.group(2)
jobs, out = int(sys.argv[2]), sys.argv[3]
files = sys.argv[4:]
if files and files[0].startswith("@"): files = open(files[0][1:]).read().split()
def run(f):
    cmd = [env["CERASTES_JAVA"], "-Xss128m", "-Xmx6g", "-jar", env["SILICON_JAR"], "--z3Exe", env["Z3_EXE"], "--numberOfErrorsToReport", "0",
           "--numberOfParallelVerifiers", "4", "--exhaleMode=2", f]
    t = time.time()
    p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, start_new_session=True)
    try:
        o, _ = p.communicate(timeout=300); st = "done"
    except subprocess.TimeoutExpired:
        os.killpg(p.pid, signal.SIGKILL); o = ""; st = "timeout"
    errs = sorted({(int(m.group(2)), m.group(1)) for m in re.finditer(r"\[\d+\] (.*?) \([^()]*@(\d+)\.\d+(?:--\d+\.\d+)?\)", o)})
    v = "timeout" if st == "timeout" else "verified" if "finished verification successfully" in o or "No errors found" in o else "errors" if errs else "?"
    return {"f": f, "v": v, "e": [[l, m[:160]] for l, m in errs], "s": round(time.time() - t, 1), "raw": "" if v != "?" else o[-600:]}
with open(out, "a") as w, cf.ThreadPoolExecutor(jobs) as ex:
    for r in ex.map(run, files):
        w.write(json.dumps(r) + "\n"); w.flush()
