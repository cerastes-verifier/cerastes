#!/usr/bin/env python3
"""The raw output of every `rejected` and front-end-diagnostic test run that scripts/rejections.py does not make (tests
outside its directories, among them the documentation examples), in the format of rejtexts.py.
usage: extra_rej.py <outdir> <bin-dir> <jobs>"""
import concurrent.futures, subprocess, sys
from pathlib import Path
sys.path.insert(0, "scripts")
import rejections as rj
import run_tests as rt
out = Path(sys.argv[1]); bindir = Path(sys.argv[2]); jobs = int(sys.argv[3])
out.mkdir(parents=True, exist_ok=False)
covered = {(r.path.resolve(), r.mode) for r in rj.collect()[0]}
runs = []
for f in sorted(rt.discover(rt.default_paths()).tests):
    exp = rt.read_header(f)
    if not isinstance(exp, rt.Expectation) or exp.kind not in ("rejected", "frontend-diag") or exp.platform not in (None, rt.HOST_PLATFORM):
        continue
    runs += [(f, mode, exp) for mode in exp.modes if (f.resolve(), mode) not in covered]
def one(run):
    f, mode, exp = run
    if exp.kind == "rejected":
        cmd = [str(bindir / "cerastes"), "verify", rt.rel(f), rt.VERIFY_STD_OPTIONS[mode], *exp.verify_options]
    else:
        cmd = [*rj.front_end_command(bindir, rt.ROOT), rt.MODE_OPTIONS[mode], *rt.DIAG_OPTIONS, rt.rel(f)]
    p = subprocess.run(cmd, cwd=rt.ROOT, capture_output=True, text=True, timeout=600)
    name = rt.rel(f).replace("/", "__") + "." + mode + ".txt"
    (out / name).write_text(f"# {' '.join(cmd)}\n# exit {p.returncode}\n{p.stdout}\n---stderr---\n{p.stderr}")
    return p.returncode
with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
    codes = list(ex.map(one, runs))
print(len(runs), "runs", {c: codes.count(c) for c in sorted(set(codes))})
