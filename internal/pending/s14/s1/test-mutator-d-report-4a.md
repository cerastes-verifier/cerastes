# test-mutator-d report 4a (S14 session 1): KEEPS in the tree, the stale comment

All green. [R]
- `run_tests.py -v -j 4` on $W/build (binary of 23:34 local), the 40 `tests/memory/negative/pred_keeps_reject_*.c`: 80 passed, 0 failed, 0 skipped (front end only).
- `python3 scripts/test_run_contracts.py`: 71 tests, OK.
- `tests/memory/negative/own_walk_for_step_null.c` line 5: "the category and count are guesses" is now "it has since run as written". No other C or KEEPS file says so; their "before any run" / "before its first run" lines are dated registrations and stay. `run_tests.py --check-headers`: 13699 of 13699 ok, 0 orphan goldens, 1 directory skipped.
- Mutation lane (still running, frozen k2) at 04:36Z, 32 min in: 224 of 448 walk mutants done (51 of 100 cases), 136 killed, 88 survivors, 0 invalid. By its own rate about 32 min more; 6 of the remaining cases are tree walks, which are slow, so take 35 to 45.
- Counsel calls: none.
