# test-mutator-m report 2 (Part M tests, runs on frozen build m1; cerastes sha256 0d042f38564c) -- 2026-12-14
Outcome: all green, no expectation corrected.
1. run_tests.py -j 2 on the three new tests: 4 passed, 0 failed (decreases_tree_swapped.c [c23] and [c++20], termination_instance_method.vpr, termination_instance_loop.vpr), 26 s. [R: output]
2. CERASTES_REQUIRE_E2E=1 python3 scripts/test_run_tests.py (whole): Ran 1341 tests in 666.9 s, OK (skipped=1) (the skip is not mine; I did not look for which). [R]
3. run_tests.py --check-headers: 9195 of 9195 headers ok, 0 orphan golden files, 1 skipped (tests/differential/verifast). [R]
No q160 correction (the method pin's design change was before its first run, reported in report 1). No process of mine left running (the waiters I started are stopped).
