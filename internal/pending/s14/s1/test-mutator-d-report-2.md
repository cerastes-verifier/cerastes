# test-mutator-d report 2 (S14 session 1): the two items of re-read R1 for Commit 1

Outcome: both done; all green. [R] unless said.

1. New: tests/memory/own_walk_return_behind_inner.c (the auditor's d1, verified, native-ok, c23 and c++20) and tests/memory/negative/own_walk_return_behind_inner_two.c (`// expect: error leak @ L41`, the `return 2;`). The twin passes two nodes in the iteration with k == 3, then returns: the link row fails in the landing. Message (seen at c23 on the first draft of the twin): "... a kept walk passes one node an iteration, and that node must still point to the next".
   - Checked in the kept .vpr: the jump is a bare `goto l_ret__1`; the landing holds the inner give-back, then the outer step, then the outer give-back.
   - Correction on the way: my first draft did not mention `u` after the inner loop, so the inner give-back moved to right after that loop and the outer step stood in the jump's block. It passed, but tested the wrong shape; the condition is now `if (u != NULL || two == 1)`. The expect line was never changed against a run (L41 both times).
   - run_tests.py on $W/build (binary of 21:57 local), both files: 12 passed, 0 failed. Run twice (once on each draft of the twin). lint_viper.py on the 4 kept .vpr: clean (so the lint in the tree takes this form).
2. The comments of 11 fixtures s14_*.vpr (all but s14_wand_reliance_fail, which is hand-written) now say that the text is of an earlier build of the encoder (frozen c1), before `w_r`; s14_link_row_fail.vpr also says its link row is a hand form. Appended to existing comment lines, so no line number moved. The 12 run once more: 12 passed, 0 failed.

`run_tests.py --check-headers`: 13082 of 13082 ok, 0 orphan goldens, 1 directory skipped (as usual). Not run: test_run_tests.py, run_selftests.py (they rebuild build/). Counsel calls: none. Processes: none of mine.
