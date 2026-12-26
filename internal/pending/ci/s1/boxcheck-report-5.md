# boxcheck report 5: the seven own_walk files with the new limits (commit c6b9265ebf). All 14 runs PASS, exit 0.
All [R] unless marked [I].

## Step 1 checks (lane ~/cerastes-ci/base; bundle 994d35924b..s15, fetched and checked out; nothing rebuilt)
- git rev-parse HEAD: c6b9265ebf7f71cae25ecac84248d5402e427702
- git status --short: empty (also empty after the run)
- git diff --name-only 994d35924b HEAD: exactly the seven files (negative/own_walk_{child_payload_unset,in_walk_two_below,inner_walk_return_two,tree_two_down}.c and own_walk_{child_payload_set,in_walk_other_subtree,return_in_inner_walk}.c under tests/long/memory/). Submodules at their gitlinks.

## The run
- Command (ci-check, /work/cerastes, detached; CERASTES_TIME_SCALE, CERASTES_CHECK_PART, CERASTES_CHECK_BASE unset): CERASTES_CI_PROFILE=ubuntu-26.04 python3 -u scripts/run_tests.py --long -j 4 --vpr-dir build/byhand/vpr <the seven files> > build/ci-newlimits.log 2>&1
- Start 2026-12-26T06:38:35Z, end 07:41:04Z (62 min 29 s). Exit status 0.
- Summary line, verbatim: 30 passed, 0 failed, 0 skipped, native-ok runs: clang 6, GCC 6
- Host load (1-minute, one sample a minute): 34.3 at the start, range 3.0 to 44.8.
- oom_kill 11 before and 11 after (no new kill).

## The 14 result lines
PASS  tests/long/memory/negative/own_walk_child_payload_unset.c [c23]
PASS  tests/long/memory/negative/own_walk_child_payload_unset.c [c++20]
PASS  tests/long/memory/negative/own_walk_in_walk_two_below.c [c23]
PASS  tests/long/memory/negative/own_walk_in_walk_two_below.c [c++20]
PASS  tests/long/memory/negative/own_walk_inner_walk_return_two.c [c23]
PASS  tests/long/memory/negative/own_walk_inner_walk_return_two.c [c++20]
PASS  tests/long/memory/negative/own_walk_tree_two_down.c [c23]
PASS  tests/long/memory/negative/own_walk_tree_two_down.c [c++20]
PASS  tests/long/memory/own_walk_child_payload_set.c [c23]
PASS  tests/long/memory/own_walk_child_payload_set.c [c++20]
PASS  tests/long/memory/own_walk_in_walk_other_subtree.c [c23]
PASS  tests/long/memory/own_walk_in_walk_other_subtree.c [c++20]
PASS  tests/long/memory/own_walk_return_in_inner_walk.c [c23]
PASS  tests/long/memory/own_walk_return_in_inner_walk.c [c++20]
FAIL blocks: none.

## Seconds against the new limits
| file (tests/long/memory/) | mode | new limit | sampled seconds | above half of the limit |
|---|---|---|---|---|
| negative/own_walk_child_payload_unset.c | c++20 | 2280 | 1177 | yes |
| negative/own_walk_child_payload_unset.c | c23 | 2280 | 1202 | yes |
| negative/own_walk_inner_walk_return_two.c | c++20 | 2100 | 1131 | yes |
| negative/own_walk_inner_walk_return_two.c | c23 | 2100 | 1109 | yes |
| negative/own_walk_in_walk_two_below.c | c++20 | 3480 | 1740 | no (exactly half, see below) |
| negative/own_walk_in_walk_two_below.c | c23 | 3480 | 1828 | yes |
| negative/own_walk_tree_two_down.c | c++20 | 2520 | 1285 | yes |
| negative/own_walk_tree_two_down.c | c23 | 2520 | 1305 | yes |
| own_walk_child_payload_set.c | c++20 | 1620 | 656 | no |
| own_walk_child_payload_set.c | c23 | 1620 | 839 | yes |
| own_walk_in_walk_other_subtree.c | c++20 | 780 | 338 | no |
| own_walk_in_walk_other_subtree.c | c23 | 780 | 413 | yes |
| own_walk_return_in_inner_walk.c | c++20 | 1080 | 343 | no |
| own_walk_return_in_inner_walk.c | c23 | 1080 | 515 | no |

Sampled seconds: elapsed time of the running cerastes verify at its last 5 s sample, so up to about 5 s short of the real time.
in_walk_two_below c++20 was last seen at 1740 s, exactly half of 3480; as the sample is a lower bound, the run most likely took more than half [I].
Counting that one, 10 of the 14 runs are above half of their new limit and 4 are clearly below it (child_payload_set c++20, in_walk_other_subtree c++20, return_in_inner_walk c23 and c++20). Without it, 9 are above.
The highest fraction is inner_walk_return_two c++20, 1131 of 2100 s (0.54).
Run-to-run variation on this box, same files at -j 4 [R from report 4 and this run]: return_in_inner_walk c++20 about 520 then about 343; child_payload_set c++20 797 then 656, c23 625 then 839; other_subtree c23 about 358 then 413.

Log: build/ci/s1/boxcheck/ci-newlimits.log; samples build/ci/s1/boxcheck/ci-newlimits-samples.log. Lane (now at c6b9265ebf), container, logs and refs/tmp/ci-box left in place; nothing cleaned up.
