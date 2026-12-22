#!/usr/bin/env python3
"""Plan section 5's time rule: base against new, back to back, one Silicon run at a time.

usage: time_rule.py <out file> <scratch dir>

Items: the programs of S/lists/va-list.txt in every mode of their header (the driver: frozen base on base-wt's test,
frozen a1 on the worktree's; F1's pin is the negative test on the base and the moved positive one on the new side),
then the changed self-test cases (S/lists/va-selftest.txt: S/base/st against S/a1/st) and the new s11a_* cases (a1
only).  Each outcome is compared with that side's `expect:` lines by run_tests.py's own evaluation.
Accepted: new <= 1.5 x base + 10 s; over it, two more runs a side and the minima are compared; a long test's new
time under half its `timeout:`.  Lines: <item> <mode> <base s> <new s> <base verdict> <new verdict> <rule> <load1>"""
import os
import sys
import time
from pathlib import Path

S = Path(__file__).resolve().parent.parent
W = S.parents[2]
sys.path.insert(0, str(W / "scripts"))
import run_tests as rt  # noqa: E402

out = Path(sys.argv[1]).resolve()
scratch = Path(sys.argv[2]).resolve()
scratch.mkdir(parents=True, exist_ok=True)
rt.install_stop_handlers()

SIDES = {}
for side, root, frozen in (("base", S / "base-wt", S / "frozen/base"), ("new", W, S / "frozen/a1")):
    env = dict(rt.load_env())
    env["CERASTES_VERIFY"] = str(frozen / "cerastes")
    env["CERASTES_FE"] = str(frozen / "cerastes-fe")
    if side == "base":
        env["CERASTES_ROOT"] = str(root)
        env["CERASTES_INCLUDE_DIR"] = str(root / "include")
    SIDES[side] = (root, env)
registry = rt.load_registry(SIDES["new"][1])
F1_BASE = "tests/memory/negative/heap_array_loop_struct_member_ptr_unit.c"
F1_NEW = "tests/memory/heap_array_loop_struct_member_ptr_unit.c"


def header(side, name):
    """the header of a va-list program.  Only F1's pin differs between the trees (checked by cmp); a long test's
    header parses only at its own tests/long/ path, so every other one is read from the worktree"""
    return rt.read_header(S / "base-wt" / name if name == F1_BASE and side == "base" else
                          W / (F1_NEW if name == F1_BASE else name))


def program(side, name, mode):
    """(seconds, verdict)"""
    root, env = SIDES[side]
    exp = header(side, name)
    if side == "new" and name == F1_BASE:
        name = F1_NEW
    if not isinstance(exp, rt.Expectation):
        return 0.0, f"bad header: {exp}"
    vpr = scratch / side / (name.replace("/", "__") + "." + mode + ".vpr")
    vpr.parent.mkdir(parents=True, exist_ok=True)
    limit = [] if exp.timeout is None else [f"--timeout={exp.timeout}"]
    cmd = [env["CERASTES_VERIFY"], "verify", name, rt.VERIFY_STD_OPTIONS[mode], f"--keep-vpr={vpr}",
           *exp.verify_options, *limit]
    t = time.monotonic()
    try:
        proc = rt.run_in_group(cmd, env, rt.verify_run_limit(exp), cwd=root)
        run = rt.ToolRun(proc.returncode, proc.stdout.decode("utf-8", "surrogateescape"),
                         proc.stderr.decode("utf-8", "surrogateescape"))
    except rt.subprocess.TimeoutExpired:
        run = rt.ToolRun(None, error="timed out")
    secs = time.monotonic() - t
    problems = rt.evaluate_verify(run, exp, registry, name)
    return secs, "ok" if not problems else "FAIL: " + "; ".join(problems)[:300]


def selftest(side, name, mode):
    f = S / ("base/st" if side == "base" else "a1/st") / name
    exp = rt.read_header(f)
    if not isinstance(exp, rt.Expectation):
        return 0.0, f"bad header: {exp}"
    t = time.monotonic()
    outcomes = rt.run_silicon(f, exp, SIDES[side][1])
    secs = time.monotonic() - t
    problems = [p for o in outcomes for p in o.problems]
    return secs, "ok" if not problems else "FAIL: " + "; ".join(problems)[:300]


def one(kind, name, mode, run):
    base = run("base", name, mode)
    new = run("new", name, mode)
    b, n = base[0], new[0]
    rule = "ok"
    if n > 1.5 * b + 10:
        for _ in range(2):
            b2 = run("base", name, mode)
            n2 = run("new", name, mode)
            b, n = min(b, b2[0]), min(n, n2[0])
        rule = "ok-on-minima" if n <= 1.5 * b + 10 else "OVER"
    if kind == "program":
        exp = header("new", name)
        if exp.timeout is not None and n >= exp.timeout / 2:
            rule = "OVER-HALF-TIMEOUT"
    with out.open("a") as h:
        h.write(f"{name} {mode} {b:.1f} {n:.1f} [{base[1]}] [{new[1]}] {rule} {os.getloadavg()[0]:.1f}\n")


done = set()
if out.exists():
    done = {tuple(l.split()[:2]) for l in out.read_text().splitlines()}
programs = (S / "lists/va-list.txt").read_text().split()
programs.sort(key=lambda p: p.startswith("tests/long/"))
for name in programs:
    for mode in header("base", name).modes:
        if (name, mode) not in done:
            one("program", name, mode, program)
for name in (S / "lists/va-selftest.txt").read_text().split():
    if (name, "vpr") not in done:
        one("selftest", name, "vpr", selftest)
for f in sorted((S / "a1/st").glob("s11a_*.vpr")):
    if (f.name, "vpr") not in done:
        secs, verdict = selftest("new", f.name, "vpr")
        with out.open("a") as h:
            h.write(f"{f.name} vpr - {secs:.1f} [-] [{verdict}] new-case {os.getloadavg()[0]:.1f}\n")
print("done")
