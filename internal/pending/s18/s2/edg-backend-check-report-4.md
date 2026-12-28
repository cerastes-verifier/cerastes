# edg-backend-check, report 4 (final; 04:29Z, 12-28): all nine parts green at 67c4f6525e92e4f8fdf6485df4b19452f75fdb7f

## Parts (every one: exit 0, last line "check.sh: part <name> green (not the full check)", 0 FAIL lines)
| part | machine, jobs | start (UTC) | end | passed/failed/skipped | VIR | log |
|---|---|---|---|---|---|---|
| static | clang4 base, 32 | 03:35:50 | 03:56:01 | self-tests 6463 in 661 units OK; docs, oracle, contracts 103/0 | - | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/edg-backend-check/box/s18-static.log |
| long | clang4 base, 24 | 01:56:58 | 02:41:23 | 156/0/0 | - | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/edg-backend-check/box/s18-long.log |
| tests-1-of-7 | workstation, 12 | 01:18:03 | 02:28:13 | 6372/0/0 | 811 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/edg-backend-check/local-logs/tests-1-of-7.log |
| tests-2-of-7 | workstation, 16 | 02:29:21 | 03:34:25 | 6516/0/1 | 885 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/edg-backend-check/local-logs/tests-2-of-7.log |
| tests-3-of-7 | workstation, 16 | 03:34:59 | 04:27:59 | 6361/0/3 | 841 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/edg-backend-check/local-logs/tests-3-of-7.log |
| tests-4-of-7 | clang4 b2, 32 | 03:01:56 | 03:24:47 | 5856/0/3 | 818 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/edg-backend-check/box2/s18-tests-4-of-7.log |
| tests-5-of-7 | clang4 base, 28 | 02:46:22 | 03:15:21 | 6495/0/2 | 861 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/edg-backend-check/box/s18-tests-5-of-7.log |
| tests-6-of-7 | clang4 b2, 32 | 02:35:05 | 02:58:14 | 6580/0/3 | 823 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/edg-backend-check/box2/s18-tests-6-of-7.log |
| tests-7-of-7 | clang4 b2, 32 | 02:03:23 | 02:30:18 | 6238/0/0 | 899 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/edg-backend-check/box2/s18-tests-7-of-7.log |

**static was moved, not repeated after a failure.**  The local run (01:18:04 to 03:37:27Z, 1 job) was stopped on the orchestrator's
word with 509 self-test units passed, none failed (log /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/edg-backend-check/local-logs/static-moved.log).

## Sums
- Test files: the seven slices and long name 15562 of 15562 files (check_parts.py lines).
- Harness results: 44574 passed, 0 failed, 12 skipped.
- VIR lowering cases: 5938 passed over the seven slices = floor 5938.  Rejection cases: 1895 stated, floor 1895, 0 problems.
- No run lost to the Silicon time limit; no oom_kill in either container.

## Skipped
12 tests, each "runs on macos only (decision 0031)":
- tests/memory/negative/: matrix_row_truth_const_assert_c_macos.c, matrix_row_truth_const_assert_macos.cpp, register_asm_label_macos.c,
  reject_malloc_discarded.c
- tests/scalar/negative/: reject_assert_shape_no_not.c, reject_assert_shape_second_arg.c, reject_assert_shape_third.c,
  reject_enum_system.c, reject_enum_system_use.c, reject_global_system_const.c, reject_noreturn_not_first.c, reject_quick_exit_user_declared.c
In static: the header check skips tests/differential/verifast (VeriFast originals, no expect headers); self-tests skip 8 (test_run_tests 2,
test_viper_tokens 1, test_vlibc_contracts 5; the log gives no names) and walker oracle has 1 expected failure.

## Machines at 04:29Z
- clang4: boot a1d25e47-... unchanged; load 15/19/20; 206 GB available; / 467G used, 363G free; zombies 0.  Containers s18-check and
  s18-check2 idle (init and sleep only).  ~/cerastes-s18: base 8.7G, b2 7.7G.
- workstation: load 23/51/59 (falling); 49 GB available; java 0, z3 0; / 177G used, 693G free; zombies 1 (sd_espeak, not ours; 4 before).
  No unit of ours.  check-wt 7.1G, check-st 6.9G.  The static run's temp dir was removed; the five /tmp/cerastes-selftests-* left are older
  than this check.
- old computer: not touched since its reset; ~/cerastes-lanes/s18 left there.

## Cleanup owed (nothing cleaned yet)
clang4: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/edg-backend-check/box2.sh clean, then /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/edg-backend-check/box.sh clean (container s18-check and all of ~/cerastes-s18).  Here: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/edg-backend-check/local.sh clean;
cerastes-s18.slice still carries the runtime MemoryMax=36G.  Old computer: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/edg-backend-check/oldpc.sh clean, when that machine may be used.
Counsel calls: none.  No waiter or process of mine is running.
