#!/usr/bin/env python3
"""run_tests.py with a per-tool-run wall time: every run_tool call is logged to $TIMES_OUT as `seconds<TAB>command`."""
import os, sys, time, threading
sys.path.insert(0, os.path.join(os.getcwd(), "scripts"))
import run_tests as rt
lock = threading.Lock()
orig = rt.run_tool
out = os.environ["TIMES_OUT"]
def timed(cmd, env, timeout):
    t = time.time()
    r = orig(cmd, env, timeout)
    d = time.time() - t
    with lock:
        with open(out, "a") as f:
            f.write("%.1f\t%s\n" % (d, " ".join(str(c) for c in cmd[:6])))
    return r
rt.run_tool = timed
sys.exit(rt.main(sys.argv[1:]))
