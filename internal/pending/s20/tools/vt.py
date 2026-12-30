#!/usr/bin/env python3
"""vt.py CHECKOUT JOBS LIST OUTDIR [SCALE]: `cerastes verify` of each test of LIST (paths under CHECKOUT, one a line) in the
modes of its header, judged against its `expect:` lines by the checkout's own run_tests.py, with the seconds of each run.

The tool is the one CHECKOUT/build/env.sh names (a frozen build's).  SCALE (default 2) multiplies the driver's 300 s.
OUTDIR/table.tsv: file, mode, PASS | FAIL | NM (a time or memory limit: no outcome), exit status, seconds, the diagnostics'
lines, the harness's problems; OUTDIR/<n>.<mode>.out the raw output."""

from __future__ import annotations

import concurrent.futures
import re
import sys
import time
from pathlib import Path


def main() -> int:
    checkout, jobs, listing, out = Path(sys.argv[1]).resolve(), int(sys.argv[2]), Path(sys.argv[3]), Path(sys.argv[4])
    scale = int(sys.argv[5]) if len(sys.argv) > 5 else 2
    sys.path.insert(0, str(checkout / "scripts"))
    import run_tests as rt  # the checkout's own: its ROOT is the checkout

    env = rt.load_env()
    registry = rt.load_registry(env)
    out = out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    work: list[tuple[int, Path, object, str]] = []
    for i, line in enumerate(x for x in listing.read_text().split("\n") if x and not x.startswith("#")):
        path = checkout / line
        exp = rt.parse_header(path.read_text(), path.suffix)
        if exp.kind not in rt.VERIFY_KINDS:
            print(f"skipped (kind {exp.kind}): {line}")
            continue
        work += [(i, path, exp, mode) for mode in exp.modes]

    def one(item: tuple[int, Path, object, str]) -> str:
        i, path, exp, mode = item
        rel = path.relative_to(checkout).as_posix()
        vpr = out / "vpr" / f"{i}.{mode}.vpr"
        vpr.parent.mkdir(parents=True, exist_ok=True)
        cmd = rt.verify_command(env, path, mode, vpr, [*exp.verify_options, *rt.stdlib_args(mode, None)], exp.timeout,
                                scale)
        started = time.monotonic()
        run = rt.run_tool(cmd, env, rt.verify_run_limit(exp, scale))
        secs = time.monotonic() - started
        text = run.stdout + run.stderr
        (out / f"{i:04}.{mode}.out").write_text(f"{' '.join(map(str, cmd))}\nrc={run.returncode} {run.error}\n{text}")
        problems = rt.evaluate_verify(run, exp, registry, rel)
        limited = (run.returncode is None or run.returncode in (137, -9, 134, -6)
                   or "did not finish within" in text or "OutOfMemoryError" in text)
        verdict = "NM" if limited else "FAIL" if problems else "PASS"
        found = " ".join(f"{c}@{ln}" for ln, c in re.findall(r":(\d+):\d+: error: (?:\[([^\]]+)\])?", text))
        if not found:
            found = " | ".join(x for x in text.split("\n") if "error" in x)[:300]
        row = "\t".join([rel, mode, verdict, str(run.returncode), f"{secs:.0f}", found[:300],
                         " | ".join(problems)[:400].replace("\n", " ").replace("\t", " ")])
        print(row, flush=True)
        return row

    print(f"{len(work)} runs, {jobs} jobs, scale {scale}", flush=True)
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        rows = list(pool.map(one, work))
    (out / "table.tsv").write_text("".join(f"{r}\n" for r in rows))
    n = {k: sum(1 for r in rows if r.split("\t")[2] == k) for k in ("PASS", "FAIL", "NM")}
    print(f"PASS {n['PASS']}, FAIL {n['FAIL']}, not measured {n['NM']}")
    (out / "done").write_text("DONE\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
