# edg-backend-check, report 2 (02:36Z, 12-28; all on 67c4f6525e)

## Ended: two parts green, no FAIL, nothing lost to the time limit
| part | machine, jobs | start | end | results | status | last line |
|---|---|---|---|---|---|---|
| tests-1-of-7 | workstation, 12 | 01:18:03Z | 02:28:13Z | 6372 passed, 0 failed, 0 skipped; VIR 811 passed; lint 2648 + 811 clean | exit 0 | `check.sh: part tests-1-of-7 green (not the full check)` |
| tests-7-of-7 | clang4 b2, 32 | 02:03:23Z | 02:30:18Z | 6238 passed, 0 failed, 0 skipped; VIR 899 passed; lint 2539 + 899 clean | exit 0 | `check.sh: part tests-7-of-7 green (not the full check)` |

## Running
| part | machine, jobs | start | state at 02:35Z |
|---|---|---|---|
| static | workstation (check-st), 1 | 01:18:04Z | harness self-test, 305 units done at 02:30, none failed |
| tests-2-of-7 | workstation (check-wt), 16 | 02:29Z | tests, 1023 PASS lines at 02:34 |
| long | clang4 base (s18-check), 24 | 01:56:51Z | 60 PASS lines, 0 FAIL; one verify still shown running: memory/negative/own_walk_in_walk_two_below.c c++20 (its limit 3600 s, 18 min in) |
| tests-6-of-7 | clang4 b2 (s18-check2), 32 | 02:35Z | started |

Queue left: 3, 4 (here), 5 (clang4).  oom_kill 0 on both containers.  clang4 load at 02:35Z: 4 (others' jobs gone), 237 GB available.
One false waiter event at 01:58Z (my `docker top -eo args` without `pid`): fixed, the check was running.
Counsel calls: none.
