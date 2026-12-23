#!/usr/bin/env python3
"""scripts/rejections.py where Silicon is not run (CERASTES_PROBE_NOSILICON): a run that the front end and the encoder
accept is recorded as `<accepted: Silicon not run>` instead of failing the whole record.  usage: as rejections.py;
run with the working directory set to the lane."""
import sys
sys.path.insert(0, "scripts")
import rejections as rj
import run_tests as rt
real = rj.execute
def execute(run, *a, **k):
    res = real(run, *a, **k)
    if res.failure and "Silicon did not produce a verdict" in res.failure:
        res.failure = None
        res.lines = [(rt.rel(run.path), run.mode, "<accepted: Silicon not run>", 0, "")]
        res.mismatch = ["expected a rejection, but the program was accepted (Silicon not run)"]
    return res
rj.execute = execute
rt.install_stop_handlers()
sys.exit(rj.main())
