#!/usr/bin/env python3
"""The Silicon class of scripts/test_viper_mutate.py with the jobs of every `mutate_case` capped at 2 (the class hard-codes 4; this session's share is 2 runs).
The test file is not edited."""
import os, sys, unittest
sys.path.insert(0, "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/scripts")
os.environ["CERASTES_REQUIRE_E2E"] = "1"
import viper_mutate as vm
import test_viper_mutate as t

real = vm.mutate_case
seen = []

def capped(case, env, work, classes, rows_mode, per_class, seed, jobs, *a, **k):
    seen.append((jobs, min(jobs, 2)))
    return real(case, env, work, classes, rows_mode, per_class, seed, min(jobs, 2), *a, **k)

vm.mutate_case = capped
r = unittest.TextTestRunner(verbosity=2).run(unittest.defaultTestLoader.loadTestsFromTestCase(t.SiliconTests))
print("mutate_case calls (asked, ran):", seen)
sys.exit(0 if r.wasSuccessful() and not r.skipped else 1)
