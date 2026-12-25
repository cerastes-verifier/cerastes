# test-mutator-c report 1 (S14 session 2): points 1 and 2 on frozen f2

## Outcome
Commit 3's and Commit 4's tests are green, both modes, after one repair of three positives. The only failures of the first run were 12 `native-ok` results (unused-warning under `-Werror`) on 3 positives; every verification verdict was as its header says [R: c/run1.log, c/run2.log].

## 1. run_tests.py
- [R] Checkout `test-mutator-c/wt` (`testwt.sh`, rev 857d0e59a9, binaries frozen/f2, sha256 as its SHA256SUMS), `$W`'s tests, doc examples, `run_tests.py`, `run_contracts.py` copied in; `$W`'s tests/doc/scripts/include/src were identical to f2-wt's before the copy (`diff -rq`).
- [R] First run, 109 files (list below, every one ran), `-j 6` under memrun: **337 passed, 12 failed, 0 skipped**; native-ok clang 67, GCC 67.
- [R] The 12: `memory/pred_walk_contents.c` (unused variable `v`), `memory/pred_walk_contents_written_length.c` (`w`), `memory/pred_walk_callback_beside.c` (unused parameter `h`), each x c23/c++20 x clang/GCC. Output, one of the three kinds: `tests/memory/pred_walk_contents.c:40:9: error: unused variable 'v' [-Werror,-Wunused-variable]`.
- **Repair (my files; no expect line, no line number moves):** `(void)v;`, `(void)w;`, `(void)h;` appended on an existing line of each of the three positives (lines 40, 44, 59). [R] Rerun of the three: **22 passed, 0 failed**, native-ok clang 6, GCC 6. Commit 3 must take these three files as they are now in `$W`.
- [R] `--check-headers`: 13985 of 13985 ok, 0 orphan goldens, 1 skipped.
- [R] Over 60 s: one run, `doc/modules/ROOT/examples/tutorial/trees_walk.c` c23, **62 s** (c++20 42 s), at a machine load of 30 to 80 (other sessions' work); the harness's limit is 300 s. Next slowest `negative/pred_walk_push_all_post.c` 34 s. Times are of each `cerastes verify` run (`c/times.log`, a timing wrapper in the checkout's env.sh); the five `.vpr` fixtures run Silicon directly and are not timed.

## 2. run_contracts.py --sweep (no Silicon)
The sweep takes the 9 new `verified` programs with a `main`: memory/{pred_walk_count, pred_walk_push_all, own_walk_cond_flag, own_walk_callback, verifast/push_all}.c, doc memory/owning_walk.c, tutorial/{lists_keeps, lists_owning_walk, trees_walk}.c.
- [R] Level 1: **9 same** at -O0 and -O2, 0 stopped or different (`c/sweep-1.txt`).
- [R] Level 2, as written: **all 9 refused** (`a value parameter used in a postcondition must be const`), 0 stopped: **no postcondition of these programs ran** (`c/sweep-2.txt`).
- [R] Extra, to run them: scratch copies (`c/const/`, `c/constify2.py`) with `const` on the parameters a function does not assign. **5 same, 4 refused, 0 stopped** (`c/sweep-2-const.txt`): trees_walk and own_walk_callback still need `const` (my rewrite left a parameter it took as assigned) [I]; pred_walk_push_all and verifast/push_all: `(long long)cerastes_old_value(...)` is `invalid cast` in run mode, the limit `ordinary-compilers.adoc` lists ("`cerastes_old(e)` ... under a cast"). So push_all's postconditions do not run at level 2; nothing to change unless you want the port written otherwise.

## Counsel, processes
No counsel calls. No process of mine is left. `testwt.sh` registered a git worktree `build/s14/s2/test-mutator-c/wt` (kept for point 3's reruns; remove at the close).

## The 109 files
```
doc/modules/ROOT/examples/annotations/keeps_count.c
doc/modules/ROOT/examples/error-messages/fold_keeps_error.c
doc/modules/ROOT/examples/error-messages/fold_keeps_fixed.c
doc/modules/ROOT/examples/memory/owning_walk.c
doc/modules/ROOT/examples/memory/owning_walk_lent_error.c
doc/modules/ROOT/examples/memory/owning_walk_lent_fixed.c
doc/modules/ROOT/examples/tutorial/lists_keeps.c
doc/modules/ROOT/examples/tutorial/lists_keeps_no_clause_error.c
doc/modules/ROOT/examples/tutorial/lists_keeps_wrong_fact_error.c
doc/modules/ROOT/examples/tutorial/lists_owning_walk.c
doc/modules/ROOT/examples/tutorial/lists_owning_walk_lent_error.c
doc/modules/ROOT/examples/tutorial/trees_walk.c
tests/memory/negative/own_walk_callback_null.c
tests/memory/negative/own_walk_cond_flag_null.c
tests/memory/negative/pred_walk_break_no_advance.c
tests/memory/negative/pred_walk_break_open.c
tests/memory/negative/pred_walk_callback_beside_replaced.c
tests/memory/negative/pred_walk_callback_fact.c
tests/memory/negative/pred_walk_clause_division_zero.c
tests/memory/negative/pred_walk_clause_ghost_outside_guard.c
tests/memory/negative/pred_walk_clause_negated_guards_post.c
tests/memory/negative/pred_walk_clause_param_post.c
tests/memory/negative/pred_walk_contents_order.c
tests/memory/negative/pred_walk_contents_written.c
tests/memory/negative/pred_walk_count_clause_overflow.c
tests/memory/negative/pred_walk_count_clause_uninit.c
tests/memory/negative/pred_walk_count_entry_fact.c
tests/memory/negative/pred_walk_count_no_when.c
tests/memory/negative/pred_walk_count_node_consumed.c
tests/memory/negative/pred_walk_count_post.c
tests/memory/negative/pred_walk_count_step_fact.c
tests/memory/negative/pred_walk_count_two_nodes.c
tests/memory/negative/pred_walk_count_when_never.c
tests/memory/negative/pred_walk_count_when_weak.c
tests/memory/negative/pred_walk_drop_empty.c
tests/memory/negative/pred_walk_drop_rest.c
tests/memory/negative/pred_walk_getter_bool_fact.cpp
tests/memory/negative/pred_walk_getter_name_not.c
tests/memory/negative/pred_walk_getter_pointer_when.c
tests/memory/negative/pred_walk_ghost_stays_put_fact.c
tests/memory/negative/pred_walk_ghost_stays_put_jump.c
tests/memory/negative/pred_walk_ghost_stays_put_null.c
tests/memory/negative/pred_walk_if_return_dropped.c
tests/memory/negative/pred_walk_keeps_nothing_post.c
tests/memory/negative/pred_walk_limit_cond_deref.c
tests/memory/negative/pred_walk_limit_head_read_lent.c
tests/memory/negative/pred_walk_limit_same_list.c
tests/memory/negative/pred_walk_limit_same_shape.c
tests/memory/negative/pred_walk_limit_second_from_cursor.c
tests/memory/negative/pred_walk_nested_break_open.c
tests/memory/negative/pred_walk_nested_drop.c
tests/memory/negative/pred_walk_nested_rest_post.c
tests/memory/negative/pred_walk_push_all_post.c
tests/memory/negative/pred_walk_push_all_when_given_back.c
tests/memory/negative/pred_walk_reject_assign.c
tests/memory/negative/pred_walk_reject_call.c
tests/memory/negative/pred_walk_reject_cond_assign.c
tests/memory/negative/pred_walk_reject_fold.c
tests/memory/negative/pred_walk_reject_free.c
tests/memory/negative/pred_walk_reject_goto.c
tests/memory/negative/pred_walk_reject_inner_assign.c
tests/memory/negative/pred_walk_reject_inner_loop.c
tests/memory/negative/pred_walk_reject_keeps_divide.c
tests/memory/negative/pred_walk_reject_keeps_drop.c
tests/memory/negative/pred_walk_reject_keeps_index.c
tests/memory/negative/pred_walk_reject_keeps_remainder.c
tests/memory/negative/pred_walk_reject_keeps_shift.c
tests/memory/negative/pred_walk_reject_keeps_take.c
tests/memory/negative/pred_walk_reject_no_assignment.c
tests/memory/negative/pred_walk_reject_old.c
tests/memory/negative/pred_walk_reject_store_link.c
tests/memory/negative/pred_walk_return_post.c
tests/memory/negative/pred_walk_write_each_overflow.c
tests/memory/negative/push_all_get_count_wrong_result.c
tests/memory/negative/push_all_no_bound.c
tests/memory/negative/push_all_no_keeps.c
tests/memory/negative/push_all_wrong_count.c
tests/memory/own_walk_callback.c
tests/memory/own_walk_cond_flag.c
tests/memory/pred_walk_break.c
tests/memory/pred_walk_break_open_fold_after.c
tests/memory/pred_walk_callback.c
tests/memory/pred_walk_callback_beside.c
tests/memory/pred_walk_clause_negated_guards.c
tests/memory/pred_walk_clause_param.c
tests/memory/pred_walk_clause_parts.c
tests/memory/pred_walk_contents.c
tests/memory/pred_walk_contents_written_length.c
tests/memory/pred_walk_count.c
tests/memory/pred_walk_getter_bool.cpp
tests/memory/pred_walk_getter_name.c
tests/memory/pred_walk_getter_pointer.c
tests/memory/pred_walk_ghost_stays_put.c
tests/memory/pred_walk_if_return.c
tests/memory/pred_walk_keeps_nothing.c
tests/memory/pred_walk_nested.c
tests/memory/pred_walk_nested_rest.c
tests/memory/pred_walk_nested_same.c
tests/memory/pred_walk_push_all.c
tests/memory/pred_walk_reopened_empty.c
tests/memory/pred_walk_return.c
tests/memory/pred_walk_two.c
tests/memory/pred_walk_write_each.c
tests/memory/verifast/push_all.c
tests/viper-smoke/memory/s14f_walk.vpr
tests/viper-smoke/memory/s14f_walk_end_row_fail.vpr
tests/viper-smoke/memory/s14f_walk_giveback_liveness_fail.vpr
tests/viper-smoke/memory/s14f_walk_own_back_edge_fail.vpr
tests/viper-smoke/memory/s14f_walk_wrapper_row_fail.vpr
```
