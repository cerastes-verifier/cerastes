# boxcheck report 4: the seven own_walk files through the harness with CERASTES_TIME_SCALE=4. All 14 runs PASS.
All [R] unless marked [I].

- Command, as given (in ci-check, /work/cerastes, detached): CERASTES_CI_PROFILE=ubuntu-26.04 CERASTES_TIME_SCALE=4 python3 -u scripts/run_tests.py --long -j 4 --vpr-dir build/byhand/vpr <the seven files> > build/ci-scale4.log 2>&1; exit status in build/ci-scale4.exit. CERASTES_CHECK_PART and CERASTES_CHECK_BASE unset. Commit 994d35924b, nothing edited, build/vpr not touched. The harness took every argument.
- Start 2026-12-26T05:36:03Z, end 06:33:02Z (57 min). Exit status 0.
- Host load (1-minute): 25.8 at the start; 4 to 67 during the run (samples each minute). No other check of ours ran. oom_kill 11 before and after (no new kill).
- Summary line: 30 passed, 0 failed, 0 skipped, native-ok runs: clang 6, GCC 6, time scale 4   (30 = 14 verify runs + 12 native-ok + 4 canaries)

## The 14 runs (wall seconds)
| test (tests/long/memory/) | mode | // timeout | seconds | source | result | lone run in the check (-j 1) |
|---|---|---|---|---|---|---|
| negative/own_walk_in_walk_two_below.c | c23 | 960 | 1727.4 | harness | PASS | limit (960) |
| negative/own_walk_in_walk_two_below.c | c++20 | 960 | 1546.2 | harness | PASS | limit (960) |
| negative/own_walk_tree_two_down.c | c23 | 780 | 1239.2 | harness | PASS | limit (780) |
| negative/own_walk_tree_two_down.c | c++20 | 780 | 1088.5 | harness | PASS | limit (780) |
| negative/own_walk_child_payload_unset.c | c23 | 840 | 1120.7 | harness | PASS | limit (840) |
| negative/own_walk_child_payload_unset.c | c++20 | 840 | 958.1 | harness | PASS | limit (840) |
| negative/own_walk_inner_walk_return_two.c | c23 | 660 | 1027.5 | harness | PASS | limit (660) |
| negative/own_walk_inner_walk_return_two.c | c++20 | 660 | 966.7 | harness | PASS | limit (660) |
| own_walk_child_payload_set.c | c++20 | 540 | 796.6 | harness | PASS | limit (540) |
| own_walk_child_payload_set.c | c23 | 540 | 624.8 | harness | PASS | limit (540) |
| own_walk_return_in_inner_walk.c | c++20 | 360 | about 520 | 5 s sample | PASS | limit (360) |
| own_walk_in_walk_other_subtree.c | c23 | 360 | about 358 | 5 s sample | PASS | 248, PASS |
| own_walk_return_in_inner_walk.c | c23 | 360 | about 323 | 5 s sample | PASS | limit (360) |
| own_walk_in_walk_other_subtree.c | c++20 | 360 | about 220 | 5 s sample | PASS | 317, PASS |

The samples are the elapsed time of the running cerastes verify process at its last 5 s sample (up to about 5 s short).

## Reading
- The harness compared all 14 verdicts with the files' expect: lines and every one matched.
- On this box, with 4 runs at once, these files need up to 1.8 times their // timeout: (1727 of 960 s); 11 of the 14 runs took longer than their limit.
- One run's time varies by a lot between runs on this box (other_subtree c23 248 s alone against about 358 s here; c++20 317 against about 220).
- [I] The failures of the full check's run 3 are the per-test limits being too small for these tests on this machine, not a verdict. Whether the tests got slower than when the limits were set I did not examine.

Full log: build/ci/s1/boxcheck/ci-scale4.log; samples build/ci/s1/boxcheck/ci-scale.log. Nothing cleaned up.
