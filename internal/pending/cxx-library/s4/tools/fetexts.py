"""fetexts.py <a>=<wrapper> <b>=<wrapper> [-j N]: the front-end runs that scripts/rejections.py makes (rejtexts.py leaves them out without a
wrapper), under two builds, from the tests' tree as current directory; prints how many ran and which texts differ."""
import sys, re, subprocess, concurrent.futures
sys.path.insert(0, "scripts")
import rejections as rj, run_tests as rt
a, b = [x.split("=", 1) for x in sys.argv[1:3]]
jobs = int(sys.argv[sys.argv.index("-j") + 1]) if "-j" in sys.argv else 6
runs = [r for r in rj.collect()[0] if r.kind == "frontend"]
def text(w, r):
    p = subprocess.run([w, rt.MODE_OPTIONS[r.mode], *rt.DIAG_OPTIONS, rt.rel(r.path)], cwd=rt.ROOT, capture_output=True, text=True, timeout=600)
    t = re.sub(r"\s+", "", p.stdout + p.stderr) # (the front end wraps lines by the length of a path)
    return p.returncode, re.sub(r"/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/(build/cxx-library/s4/[a-z0-9]+-wt/)?include/", "I/", t)
with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
    fa = [ex.submit(text, a[1], r) for r in runs]; fb = [ex.submit(text, b[1], r) for r in runs]
    ra, rb = [f.result() for f in fa], [f.result() for f in fb]
codes = sorted({(x[0], y[0]) for x, y in zip(ra, rb)})
d = [rt.rel(r.path) + " " + r.mode for r, x, y in zip(runs, ra, rb) if x != y]
print(f"front-end runs {len(runs)}, exit statuses {codes}, texts differ {len(d)}, empty texts {sum(not x[1].strip() for x in ra)}")
print(f"distinct texts {len({x[1] for x in ra})}")
if len({x[1] for x in ra}) < len(runs) // 2: sys.exit("the texts are not each test's own: this compares nothing")
for n in d[:40]: print("  differs", n)
