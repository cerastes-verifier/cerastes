#!/usr/bin/env python3
"""c4_cmds.py LIST [BIN]: one command per test file of LIST (label: the file), run_tests on the lane with env_BIN.sh."""
import sys

name = sys.argv[2] if len(sys.argv) > 2 else "a1"
for k, f in enumerate(open(sys.argv[1]).read().split(), 1):
    v = f"/work/cerastes/build/c4-vpr/{name}-{k}-$$"
    print(f"{f}\tCERASTES_TIME_SCALE=1 python3 rt_lane.py env_{name}.sh {f} -j 1 -v --vpr-dir {v}/vpr; rc=$?; rm -rf {v}; exit $rc")
