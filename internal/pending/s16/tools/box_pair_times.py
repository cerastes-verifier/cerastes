#!/usr/bin/env python3
"""Plan section 5's time rule for Part B, run inside our container from the checkout (cwd irrelevant).

usage: box_pair_times.py --root <checkout> --base <bindir> --new <bindir> --programs <list> --out <file>
       --scratch <dir> [--cases <list> --base-st <dir> --new-st <dir>] [-j N] [--list]

Items: every program of --programs in every mode of its header (`cerastes verify` of the base binary, then of the new,
back to back in one worker, on the same source), then every self-test case of --cases (Silicon on --base-st's file,
then --new-st's).  Each outcome is compared with that side's `expect:` lines by run_tests.py's own evaluation.
Accepted: new <= 1.5 x base + 10 s; over it, two more runs a side and the minima are compared; a long test's new time
under half its `timeout:`.  Lines: <item> <mode> <base s> <new s> <base verdict> <new verdict> <rule> <load1>.
An existing line of --out is not run again.  --list prints the items and runs nothing.
Exit status: 0 every verdict ok and every rule met, 1 otherwise, 2 usage."""
import argparse
import concurrent.futures
import os
import sys
import threading
import time
from pathlib import Path


def arguments():
    p = argparse.ArgumentParser()
    p.add_argument("--root", required=True, type=Path)
    p.add_argument("--base", required=True, type=Path)
    p.add_argument("--new", required=True, type=Path)
    p.add_argument("--programs", required=True, type=Path)
    p.add_argument("--cases", type=Path)
    p.add_argument("--base-st", type=Path)
    p.add_argument("--new-st", type=Path)
    p.add_argument("--out", required=True, type=Path)
    p.add_argument("--scratch", required=True, type=Path)
    p.add_argument("-j", "--jobs", type=int, default=8)
    p.add_argument("--list", action="store_true")
    p.add_argument("--min-avail-gb", type=float, default=0, help="wait for this much available memory before each run")
    p.add_argument("--stop-on-bad", action="store_true", help="run no further item after a failed or over-rule one")
    a = p.parse_args()
    if a.cases and not (a.base_st and a.new_st):
        p.error("--cases needs --base-st and --new-st")
    return a


def over(base, new):
    return new > 1.5 * base + 10


def wait_for_memory(gb):
    while gb:
        kb = next(int(l.split()[1]) for l in open("/proc/meminfo") if l.startswith("MemAvailable:"))
        if kb >= gb * 1024 * 1024:
            return
        time.sleep(5)


def main():
    a = arguments()
    root = a.root.resolve()
    sys.path.insert(0, str(root / "scripts"))
    import run_tests as rt

    rt.install_stop_handlers()
    env = {}
    for side, bindir in (("base", a.base), ("new", a.new)):
        e = dict(rt.load_env())
        e["CERASTES_VERIFY"] = str(bindir.resolve() / "cerastes")
        e["CERASTES_FE"] = str(bindir.resolve() / "cerastes-fe")
        env[side] = e
    registry = rt.load_registry(env["new"])
    scratch = a.scratch.resolve()

    def header(name):
        exp = rt.read_header(root / name)
        if not isinstance(exp, rt.Expectation):
            sys.exit(f"bad header: {name}: {exp}")
        return exp

    def program(side, name, mode):
        exp = header(name)
        vpr = scratch / side / (name.replace("/", "__") + "." + mode + ".vpr")
        vpr.parent.mkdir(parents=True, exist_ok=True)
        limit = [] if exp.timeout is None else [f"--timeout={exp.timeout}"]
        wait_for_memory(a.min_avail_gb)
        cmd = [env[side]["CERASTES_VERIFY"], "verify", name, rt.VERIFY_STD_OPTIONS[mode], f"--keep-vpr={vpr}",
               *exp.verify_options, *limit]
        t = time.monotonic()
        try:
            proc = rt.run_in_group(cmd, env[side], rt.verify_run_limit(exp), cwd=root)
            run = rt.ToolRun(proc.returncode, proc.stdout.decode("utf-8", "surrogateescape"),
                             proc.stderr.decode("utf-8", "surrogateescape"))
        except rt.subprocess.TimeoutExpired:
            run = rt.ToolRun(None, error="timed out")
        secs = time.monotonic() - t
        problems = rt.evaluate_verify(run, exp, registry, name)
        return secs, "ok" if not problems else "FAIL: " + "; ".join(problems)[:300]

    def selftest(side, name, mode):
        f = (a.base_st if side == "base" else a.new_st).resolve() / name
        exp = rt.read_header(f)
        if not isinstance(exp, rt.Expectation):
            return 0.0, f"FAIL: bad header: {exp}"
        wait_for_memory(a.min_avail_gb)
        t = time.monotonic()
        outcomes = rt.run_silicon(f, exp, env[side])
        secs = time.monotonic() - t
        problems = [p for o in outcomes for p in o.problems]
        return secs, "ok" if not problems else "FAIL: " + "; ".join(problems)[:300]

    items = []
    names = a.programs.read_text().split()
    names.sort(key=lambda n: (not n.startswith("tests/long/"), n))
    for name in names:
        items += [("program", name, mode) for mode in header(name).modes]
    if a.cases:
        items += [("selftest", name, "vpr") for name in a.cases.read_text().split()]
    if a.list:
        for kind, name, mode in items:
            print(kind, name, mode)
        print(len(items), "items")
        return 0

    out = a.out.resolve()
    done = set()
    if out.exists():
        done = {tuple(line.split()[:2]) for line in out.read_text().splitlines()}
    lock = threading.Lock()
    bad = []

    def one(item):
        kind, name, mode = item
        if bad and a.stop_on_bad:
            return
        run = program if kind == "program" else selftest
        base = run("base", name, mode)
        new = run("new", name, mode)
        b, n = base[0], new[0]
        verdicts = [base[1], new[1]]
        rule = "ok"
        if over(b, n):
            for _ in range(2):
                b2 = run("base", name, mode)
                n2 = run("new", name, mode)
                b, n = min(b, b2[0]), min(n, n2[0])
                verdicts += [b2[1], n2[1]]
            rule = "OVER" if over(b, n) else "ok-on-minima"
        if kind == "program":
            exp = header(name)
            if exp.timeout is not None and n >= exp.timeout / 2:
                rule = "OVER-HALF-TIMEOUT"
        failed = [v for v in verdicts if v != "ok"]
        with lock:
            line = f"{name} {mode} {b:.1f} {n:.1f} [{base[1]}] [{new[1]}] {rule} {os.getloadavg()[0]:.1f}"
            with out.open("a") as h:
                h.write(line + "\n")
            print(line, flush=True)
            if failed or rule.startswith("OVER"):
                bad.append(f"{name} {mode} {rule} {failed[:2]}")

    todo = [i for i in items if (i[1], i[2]) not in done]
    print(f"{len(items)} items, {len(todo)} to run, -j {a.jobs}", flush=True)
    with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as pool:
        list(pool.map(one, todo))
    for line in bad:
        print("BAD " + line)
    print(f"done: {len(todo)} run, {len(bad)} bad")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
