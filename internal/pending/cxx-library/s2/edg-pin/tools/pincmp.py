#!/usr/bin/env python3
"""pincmp.py <tree root> <out dir> <jobs>: every front-end, golden and verify run of tests/il, tests/edg-smoke,
tests/annotations and tests/vlibc by the harness's own command, the prover never run (every verify run gets
--cerastes_verify_selftest=silicon_timeout), in the default pass and in the second (libc++) pass.  One file per run in
<out>: exit status, stdout, stderr, the .vpr and its map, the tree's path written T.  <out>.expect.tsv: the runs whose
meaning needs no prover, with the harness's own problems against the test's expect lines."""
import concurrent.futures, sys
from pathlib import Path
sys.dont_write_bytecode = True
T = Path(sys.argv[1]).resolve()
out = Path(sys.argv[2]).resolve()
jobs_n = int(sys.argv[3])
sys.path.insert(0, str(T / "scripts"))
import run_tests as rt  # noqa: E402

env = rt.load_env()
registry = rt.load_registry(env)
HOOK = "--cerastes_verify_selftest=silicon_timeout"
sel = rt.discover([rt.ROOT / "tests" / d for d in ("il", "edg-smoke", "annotations", "vlibc")])
jobs, skipped = [], []
for f in sorted(sel.tests):
    exp = rt.read_header(f)
    if not isinstance(exp, rt.Expectation):
        skipped.append((rt.rel(f), "header")); continue
    if f.suffix == ".vpr":
        skipped.append((rt.rel(f), "vpr")); continue
    if exp.platform not in (None, rt.HOST_PLATFORM):
        skipped.append((rt.rel(f), "platform")); continue
    if rt.unavailable_library(exp, env):
        skipped.append((rt.rel(f), "library")); continue
    passes = [None] + (["libc++"] if rt.in_second_pass(f, exp) else [])
    for p in passes:
        if exp.kind == "frontend-refused":
            if p is None:
                jobs.append((f, exp, "-", p))
            continue
        for mode in exp.modes:
            if p is not None and mode != "c++20":
                continue
            jobs.append((f, exp, mode, p))


def norm(s):
    return s.replace(str(T), "T")


def one(job):
    f, exp, mode, p = job
    key = f"{rt.rel(f)}.{mode}.{p or 'default'}"
    limit = 900
    extra = ""
    vpr = None
    if exp.kind == "golden":
        run = rt.run_tool(rt.walk_command(f, mode, p), env, limit)
    elif exp.kind == "frontend-diag":
        run = rt.run_tool(rt.diag_command(f, mode, p), env, limit)
    elif exp.kind == "frontend-refused":
        run = rt.run_tool(rt.refused_command(f, exp), env, limit)
    elif exp.kind == "frontend-ok":
        run = rt.run_tool([str(rt.ROOT / "scripts" / "cpfe.sh"), rt.MODE_OPTIONS[mode], *rt.stdlib_args(mode, p),
                           "--no_code_gen", str(f)], env, limit)
    elif exp.kind in rt.VERIFY_KINDS:
        vpr = rt.ROOT / "build" / "pincmp-vpr" / (key + ".vpr")
        vpr.parent.mkdir(parents=True, exist_ok=True)
        for g in (vpr, vpr.with_name(vpr.name + ".map")):
            g.unlink(missing_ok=True)
        cmd = rt.verify_command(env, f, mode, vpr, [*exp.verify_options, *rt.stdlib_args(mode, p), HOOK], exp.timeout)
        run = rt.run_tool(cmd, env, limit)
        for g in (vpr, vpr.with_name(vpr.name + ".map")):
            if g.is_file():
                extra += f"\n--{g.suffix}--\n" + g.read_text(errors="surrogateescape")
    else:
        return key, exp.kind, None, ["pincmp: kind not handled"]
    text = f"rc {run.returncode} {run.error or ''}\n--stdout--\n{run.stdout}\n--stderr--\n{run.stderr}{extra}"
    dest = out / key
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_text(norm(text), errors="surrogateescape")
    problems = None
    if exp.kind == "golden":
        g = rt.golden_read_path(f, mode, exp.all_modes or exp.modes, p or rt.default_family(env))
        problems = rt.evaluate_golden(run, rt.read_exact(g) if g.is_file() else None, rt.rel(g))
    elif exp.kind == "frontend-diag":
        problems = rt.evaluate_diags(run, exp, registry, rt.rel(f))
    elif exp.kind == "frontend-refused":
        problems = rt.evaluate_refused(run, exp)
    elif exp.kind == "frontend-ok":
        problems = [] if run.returncode == 0 and not (run.stdout + run.stderr).strip() else ["not clean"]
    elif exp.kind == "rejected":
        problems = rt.evaluate_verify(run, exp, registry, rt.rel(f))
    return key, exp.kind, run.returncode, problems


rt.install_stop_handlers()
out.mkdir(parents=True, exist_ok=True)
print(len(jobs), "runs;", len(skipped), "files skipped", flush=True)
with concurrent.futures.ThreadPoolExecutor(max_workers=jobs_n) as pool:
    results = list(pool.map(one, jobs))
with open(f"{out}.expect.tsv", "w") as o:
    for key, kind, rc, problems in results:
        if problems:
            o.write(f"{key}\t{kind}\t{rc}\t" + norm(" | ".join(problems)).replace("\n", " ") + "\n")
with open(f"{out}.index.tsv", "w") as o:
    for key, kind, rc, problems in results:
        o.write(f"{key}\t{kind}\t{rc}\t{'-' if problems is None else len(problems)}\n")
import collections
print(collections.Counter((k, rc) for _, k, rc, _ in results))
print("checked against expect lines:", sum(p is not None for *_, p in results), "with problems:", sum(bool(p) for *_, p in results))
