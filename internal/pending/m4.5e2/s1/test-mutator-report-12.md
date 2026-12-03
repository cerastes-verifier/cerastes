# test-mutator report 12 (Task 12: Part A's run on the joined build e2-j2), M4.5e2 session 1, 2026-12-02

Joined build: lane work, refs/tmp/e2-j2 (7480628821), builds held, 6 jobs, 20:08 UTC, through scripts/run_tests.py wrapped by build/m4.5e2/t12/timed_run.py (it only times `run_one`). The lane's `git status --short` was empty before the run. Directory: lane `build/e2-t12/t`, 50 files copied from the CURRENT worktree: the 44 Part A files (16 tests/memory/ptr_arith_*.c, 28 tests/memory/negative/ptr_arith_*), the four doc examples (pointer_arithmetic.c, pointer_compare_order.c, pointer_order_error.c, pointer_order_fixed.c) and the two Flips A files (global_array_reject_expressions.c, global_address_arith_cpp.cpp). Output: build/m4.5e2/t12/out.txt.

## The run (once): 50 files
**166 passed, 4 failed (2 files, both modes), 0 skipped; native-ok runs clang 37, GCC 37; wall 72.8 s. No exit 3, no crash. No file over 60 s; the slowest 19.8 s (ptr_arith_copy_sub.c), 19.6 (copy_sub_wrong), 13.8 (struct_elem), 12.3 (add_array), 12.1 (sub_before_start); every other verifying file 4 to 11.3 s, every rejection file 0.0 to 0.1 s.** All three of this morning's changed files (copy_sub.c, copy_sub_wrong.c, reject_copy_array_member.c) passed as they stand, with every row of the three Flips A / doc files and the `frontend-warning` rows.

## The 2 failures: both a question-160 correction of a NEW file (my Task 8 additions), none an existing test
Both files declare `void take(int *p) { (void)p; }`, a parameter with no contract, as the callee of `take(g + 2)` / `take(g + 5)`. `(void)p` is a load of `p` with no liveness, so it fails the **lifetime** row, at `(void)p` itself, a line other than the designed one (a helper function, not the form under test). Exactly the row order seen before for ptr_arith_add_null.c.
1. tests/memory/ptr_arith_global.c [both]: expected verified, got `lifetime @ L38`. The designed rows (g + i, *(g + 2), the address constants) all verified.
2. tests/memory/negative/ptr_arith_global_add_past_end.c [both]: unexpected `lifetime @ L36`; its six designed rows (L20, L25, L30, L41, L47, and the three #170-D `frontend-warning` rows) were all produced, in their lines.
Correction (program only, line numbers kept, no expect row touched): `take` became `void take(int *) { (void)0; }` (unnamed parameter, so no use of `p` and no `-Wunused-parameter`). A first attempt, a named parameter with `(void)0;`, passed the verifier but native-ok refused it (`-Wall -Wextra -Werror`, unused parameter, clang and GCC): a second correction, the unnamed form, same files. Rerun (lane `build/e2-t12c`, the two files only, once): **12 passed, 0 failed** (native-ok clang 2, GCC 2; 16.4 s and 15.1 s). The failed attempt's output is build/m4.5e2/t12b/out.txt.
`--check-headers` over the final 50 files (lane, after copying the two corrected files): **50 of 50 headers ok, 0 orphan golden files, 0 skipped**.
Lane scratch: `~/cerastes-e1e2/work/build/e2-t12`, `e2-t12b`, `e2-t12c` (untracked build/ content; the lane's `git status --short` was empty after).
The worktree files changed in this task (untracked, Part A): tests/memory/ptr_arith_global.c and tests/memory/negative/ptr_arith_global_add_past_end.c, the `take` function only.

## The console line of pointer_order_error.c (`build/cerastes verify`, run in lane work, exit status not captured; the path is as given on the command line)
```
build/e2-t12/t/pointer_order_error.c:11: error: pointer-comparison: compares `p` and `q` for order, which may not point into one object
```
With the file name on the command line as the page shows it, that is `pointer_order_error.c:11: error: pointer-comparison: compares `p` and `q` for order, which may not point into one object`. Source line 11 is `return p < q;`.

## State
Nothing held in lane work beyond the held build. Next: Task 13 (Flips P's sample, Part B's run, retirement of the reject_ptr_step_* staging pins) when told.
