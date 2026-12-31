#!/usr/bin/env python3
"""scripts/run_tests.py with CERASTES_VERIFY pointed at a frozen copy of the driver: frozenrun.py <driver> <args>..."""
import sys
sys.path.insert(0, '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/scripts')
import run_tests as rt
driver = sys.argv[1]
load = rt.load_env
def env():
    e = load()
    e['CERASTES_VERIFY'] = driver
    return e
rt.load_env = env
sys.exit(rt.main(sys.argv[2:]))
