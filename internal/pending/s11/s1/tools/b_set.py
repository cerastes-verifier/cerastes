#!/usr/bin/env python3
"""Part B's set on one frozen binary, one `cerastes verify` at a time, with the EXACT error list of each run.

usage: b_set.py <frozen dir> <out file> <test> ...

Every test in every mode of its header, in the order given, run as run_tests.py runs it (its command, limit and
evaluation), from the worktree.  Before each run it waits until 6 GB are available.  One line per run:
<test> <mode> <seconds> exit=<n> errors={<category>@L<line> xN, ...} expect=<same|DIFFERS> <ok|FAIL: ...> <load1>
`expect=same` compares the multiset of (category, line) of the output with that of the `expect:` lines; the harness's
own evaluation (reasons, files, verdict) is the last-but-one field.  The first run that is not both stops the script
(exit 1): the caller reports it and changes nothing.  An existing line of <out> is not run again."""
import collections
import os
import sys
import time
from pathlib import Path

W = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(W / "scripts"))
import run_tests as rt  # noqa: E402

MIN_AVAIL_KB = 6 * 1024 * 1024


def available_kb():
    for line in Path("/proc/meminfo").read_text().splitlines():
        if line.startswith("MemAvailable:"):
            return int(line.split()[1])
    return 0


def listed(errors):
    return collections.Counter((e.category, e.line) for e in errors)


def shown(counter):
    return "{" + ", ".join(f"{c}@L{n} x{k}" for (c, n), k in sorted(counter.items(), key=lambda i: (i[0][1], i[0][0]))) + "}"


def main():
    frozen = Path(sys.argv[1]).resolve()
    out = Path(sys.argv[2]).resolve()
    rt.install_stop_handlers()
    env = dict(rt.load_env())
    env["CERASTES_VERIFY"] = str(frozen / "cerastes")
    env["CERASTES_FE"] = str(frozen / "cerastes-fe")
    registry = rt.load_registry(env)
    scratch = out.parent / (out.stem + "-vpr")
    scratch.mkdir(parents=True, exist_ok=True)
    done = set()
    if out.exists():
        done = {tuple(line.split()[:2]) for line in out.read_text().splitlines()}
    runs = []
    for name in sys.argv[3:]:
        exp = rt.read_header(W / name)
        if not isinstance(exp, rt.Expectation):
            sys.exit(f"bad header: {name}: {exp}")
        runs += [(name, exp, mode) for mode in exp.modes if (name, mode) not in done]
    print(f"{len(runs)} runs", flush=True)
    for i, (name, exp, mode) in enumerate(runs, 1):
        while available_kb() < MIN_AVAIL_KB:
            time.sleep(5)
        vpr = scratch / (name.replace("/", "__") + "." + mode + ".vpr")
        limit = [] if exp.timeout is None else [f"--timeout={exp.timeout}"]
        cmd = [env["CERASTES_VERIFY"], "verify", name, rt.VERIFY_STD_OPTIONS[mode], f"--keep-vpr={vpr}",
               *exp.verify_options, *limit]
        start = time.monotonic()
        try:
            proc = rt.run_in_group(cmd, env, rt.verify_run_limit(exp), cwd=W)
            run = rt.ToolRun(proc.returncode, proc.stdout.decode("utf-8", "surrogateescape"),
                             proc.stderr.decode("utf-8", "surrogateescape"))
        except rt.subprocess.TimeoutExpired:
            run = rt.ToolRun(None, error="timed out")
        secs = time.monotonic() - start
        problems = rt.evaluate_verify(run, exp, registry, name)
        reported = listed(rt.parse_verify_output(run.stdout or "", run.stderr or "").errors)
        same = reported == listed(exp.errors)
        verdict = "ok" if not problems else "FAIL: " + "; ".join(problems)[:600].replace("\n", " ")
        line = (f"{name} {mode} {secs:.1f} exit={run.returncode} errors={shown(reported)} "
                f"expect={'same' if same else 'DIFFERS'} {verdict} {os.getloadavg()[0]:.1f}")
        with out.open("a") as h:
            h.write(line + "\n")
        print(f"[{i}/{len(runs)}] {line}", flush=True)
        if problems or not same:
            print(f"STOP expected errors={shown(listed(exp.errors))}", flush=True)
            return 1
    print("done", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
