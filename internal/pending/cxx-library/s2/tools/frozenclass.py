#!/usr/bin/env python3
"""One class of test_run_tests with CERASTES_VERIFY pointed at a frozen copy of the driver (a relink of build/cerastes
under a run gives PermissionError): frozenclass.py <driver> <Class>..."""
import os, sys, unittest
sys.path.insert(0, '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/scripts')
os.environ['CERASTES_REQUIRE_E2E'] = '1'
import run_tests as rt
driver, classes = sys.argv[1], sys.argv[2:]
load = rt.load_env
def env():
    e = load()
    e['CERASTES_VERIFY'] = driver
    return e
rt.load_env = env
import test_run_tests
unittest.main(module=test_run_tests, argv=['frozenclass', *classes])
