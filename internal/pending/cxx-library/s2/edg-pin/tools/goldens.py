#!/usr/bin/env python3
"""goldens.py <tree root> <jobs>: every golden test under tests/ (both passes), the names of those whose output is not
their golden file."""
import concurrent.futures, sys
from pathlib import Path
sys.dont_write_bytecode = True
T = Path(sys.argv[1]).resolve()
sys.path.insert(0, str(T / "scripts"))
import run_tests as rt  # noqa: E402

env = rt.load_env()
jobs = []
for f in sorted(rt.discover(rt.default_paths()).tests):
    exp = rt.read_header(f)
    if not isinstance(exp, rt.Expectation) or exp.kind != "golden" or exp.platform not in (None, rt.HOST_PLATFORM):
        continue
    for p in [None] + (["libc++"] if rt.in_second_pass(f, exp) else []):
        jobs += [(f, exp, m, p) for m in exp.modes if p is None or m == "c++20"]


def one(job):
    f, exp, mode, p = job
    run = rt.run_tool(rt.walk_command(f, mode, p), env, 900)
    g = rt.golden_read_path(f, mode, exp.all_modes or exp.modes, p or rt.default_family(env))
    bad = rt.evaluate_golden(run, rt.read_exact(g) if g.is_file() else None, rt.rel(g))
    return f"{rt.rel(f)} [{mode}, {p or 'default'}]" if bad else None


rt.install_stop_handlers()
with concurrent.futures.ThreadPoolExecutor(max_workers=int(sys.argv[2])) as pool:
    bad = [r for r in pool.map(one, jobs) if r]
print(len(jobs), "golden runs;", len(bad), "differ")
print("\n".join(bad))
