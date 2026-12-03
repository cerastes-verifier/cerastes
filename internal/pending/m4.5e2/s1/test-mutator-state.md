# test-mutator state (instance 1), M4.5e2 session 1
Done (17:05 UTC): Task 1. R1 (9 PASS, rows as section 11), R2 (14 probe outcomes), R3 (build/m4.5e2/s0/rejected-base.txt,
4114 lines), Flips P file list (build/m4.5e2/s0/flipsp-map-files.txt, 2065 programs / 3981 maps), 8 staging pins in
tests/memory/negative/ (reject_ptr_step_incdec.c, reject_ptr_step_compound.c, reject_contract_pointer_add.c,
reject_range_at_offset.c, reject_range_at_element_address.c, reject_owns_block_element_contract.c,
reject_owns_block_element_loop.c, reject_owns_block_local_object.c; 16/16 PASS from lane work build/s0/pins2). Report: build/m4.5e2/test-mutator-report-1.md.
Files I hold: those 8 pins (uncommitted), build/m4.5e2/s0/*, lane work's untracked build/s0/.
Next: wait for Task 2 (Part A tests, cap 30; compiler cells `a + 1` truth test, `p < NULL`, `*p++ = *p`; register expect rows
in the report before any run; no run until the orchestrator says builds are held).

Task 2 done (17:45 UTC): compiler cells (build/m4.5e2/s0/cells-table.txt, 28 forms), 29 Part A files tests/memory/ptr_arith_*.c (13) and
tests/memory/negative/ptr_arith_* (16), registered in build/m4.5e2/test-mutator-report-2.md. No new test run. Flips A NOT applied (wait for the orchestrator).
Next: when told the joined build is ready and builds held: run the 29 files once, timed (lane work); apply Flips A.
PINS FIXED (17:55 UTC): Pins: lines of reject_owns_block_element_contract.c, _element_loop.c, _local_object.c rewritten (homes: M4.8, M4.8, item 18 no session); expect rows untouched.

Task 3 done (18:25 UTC): PINS FIXED (see above); Part A widened to 30 files (13 pos, 17 neg), report build/m4.5e2/test-mutator-report-3.md.
Flips A still NOT applied; no new test run. Folded programs in build/m4.5e2/s0/folded/ (no rows). Open offer: C-only pin for `i < p`.
Task 4a done: i<p merged into ptr_arith_reject_int_minus_ptr.c/.cpp as 'rejected' (EDG tags), NOT into pointee.c (EDG error stops the back end). Next: Part B tests (ptr_step_*), report 4.

Task 4 done (18:55 UTC): Part B's 15 files (tests/memory/ptr_step_*.c x8, negative/ptr_step_* x7) written ahead, registered in
build/m4.5e2/test-mutator-report-4.md; native 32/32 clean; i<p merged into ptr_arith_reject_int_minus_ptr.c/.cpp (rejected EDG rows).
Untracked: all ptr_arith_* (30) and ptr_step_* (15). No new test run; Flips A/P not applied; staging pins reject_ptr_step_* retire at Part B (listed in report 4).
Next: wait for the orchestrator's "joined build is ready and builds are held": run the part's new files once, timed, lane work; then apply Flips A.
Task 5 done (19:15 UTC): additions to Parts A/B written (report 5); Part A is 31 files (one over the cap: ptr_arith_reject_folded.c), Part B 15. No test run; Flips not applied.

## instance 2 (2026-12-02)
Task 6 done: Part A's new files corrected after the end-to-end probe (report build/m4.5e2/test-mutator-report-6.md). Part A = 34 files, Part B = 15.
Files I changed (untracked): ptr_arith_add_param.c, negative/ptr_arith_add_param_past.c, ptr_arith_diff.c, negative/ptr_arith_diff_two_objects.c, negative/ptr_arith_reject_pointee.c, negative/ptr_step_reject_pointee.c, negative/ptr_arith_reject_shapes.c, negative/reject_contract_pointer_add.c; new: ptr_arith_addr_of_deref.c, negative/ptr_arith_addr_of_deref_past.c, negative/ptr_arith_reject_addr_of_deref.cpp.
Scratch: build/m4.5e2/s6, s6b (local); lane work build/s6, build/s6b (a rm -rf of the local glob was refused; left in place).
No joined-build run yet; Flips A/P not applied.
Next: Task 7 when the orchestrator says the joined build is ready: run Part A's new files once, timed, lane work (6 jobs), report any time over 60 s, stop at 120 s; apply Flips A.

ROW MEASURED: no  (frozen binary, lane work, 2026-12-02; scratch build/m4.5e2/s6c/r1.c, r2.c). `&m[1]` of a row parameter as a call argument (L38, `ignore(&m[1])`), as the initializer of a pointer-to-row local (L21, int (*r)[3] = &m[1]), as a comparison operand (L30, `&m[1] == &m[2]`): each unsupported_type. The whole parameter passed to a row-taking callee (`ignore(m)`) is accepted. No position takes `&m[1]` as a value; edg-backend report 7 adds `first(m + 1, n - 1)` (unsupported_type) and `m + 1 != NULL` (array_address_null_test as &m[1] is). Frozen `&*p` of a plain pointer: c23 verifies (folds to p); c++20 unsupported_expression "taking the address of anything but a local variable or a member of a struct", at both `return &*p;` and `int *e = &*p;`.
instance 2, Task 6 additions (coordinator, questions 477/478) in progress: (1) global_address_arith_cpp.cpp keep, re-point Pins only at Task 7; ptr_arith_global_past_eq_other.cpp -> C test; (2) c-only headers; (3) two-globals rows' modes; (4) done (above); (5) m + i forms -> one rejection pin file.

Task 6 + additions DONE (report build/m4.5e2/test-mutator-report-6.md). ROW MEASURED: no. Part A = 37 files, Part B = 15. A tracked staging pin was briefly edited and reverted (git checkout); no tracked file is modified. New this round: ptr_arith_reject_pointee_add.c, ptr_arith_reject_row_add.c, ptr_arith_reject_pure_arg.c, ptr_arith_global_past_eq_other.c (replaces .cpp, deleted). c-only headers added. Shapes file now lists #1056-D warning rows.
Next: Task 7 (timed run, Flips A) when told the joined build is ready.

Task 7 DONE (report build/m4.5e2/test-mutator-report-7.md): tag corrections (pointee L21, row_add L28); Flips A applied in the worktree (2 deleted, global_array_reject_expressions.c L37 comment, global_address_arith_cpp.cpp Pins); run of 39 files once: 115 pass / 13 fail, all new-file question-160 corrections, fixed and rerun green (global_add_past_end now local_past_end; the g + 5 constant lost, flagged). No file over 60 s (max 19.9). 39/39 headers ok. Lane work copies: build/e2-t7, e2-t7b, e2-t7c.
Open: add_null's lifetime row (flagged), VERIFY_WARNING_TAGS question for #170-D, Flips P, Part B files, retire reject_ptr_step_*.

Task 8 DONE (report build/m4.5e2/test-mutator-report-8.md), nothing run on a joined build: 7 new files (copy_sub, copy_sub_wrong, seq_sub, seq_sub_bad, reject_copy_array_member, call_interior_wrong, operand_types_wrong), global_add_past_end rewritten (g + 5 forms, warning rows), ptr_arith_global.c +call_constant, ptr_step_owning.c leak, VERIFY_WARNING_TAGS + self-test + README. Part A = 44 files. Open: 7 ptr_step_* positives lack error twins (cross_file_problems). Compiler cell: build/m4.5e2/t8/cells.tsv (no warning in any cell).
Next: a joined build is ready -> run the new/changed files once, timed (lane work or its successor).

Task 9 DONE (report build/m4.5e2/test-mutator-report-9.md): Part B twins added (cell, element, global, loop, member, param, store `_wrong` files; value_wrong shrunk to local), cross_file_problems empty, headers 3402/3402 ok; ptr_step_reject_pointee.c +row_dec,row_sub; ptr_step_bounds.c loop_past rewritten (write after the loop, permission @ L147). Part B = 22 files, Part A = 44. Nothing run.
Next: WAIT for "joined build ready" (Part B's run, timed; Flips B/P by name).

Task 10 DONE (report build/m4.5e2/test-mutator-report-10.md): copy_add row in reject_copy_array_member.c (L19, L28); ptr_arith_copy_sub.c +copy_subscript_array_member, wrong twin L55; ptr_step_owning_loop.c (leak @ L21) and ptr_step_owning_member.c (leak @ closing brace L18, by frozen probe). Part B = 24, Part A = 44. Nothing run on a joined build.
Next: WAIT for "joined build ready".

Task 11 DONE (report build/m4.5e2/test-mutator-report-11.md): four doc examples (memory/pointer_arithmetic.c, memory/pointer_compare_order.c, error-messages/pointer_order_error.c L11, pointer_order_fixed.c), native 16/16, headers ok. Nothing run on a joined build.
Next: WAIT for "joined build ready" (Part A new files incl. these four, Part B's run, timed).

## instance 3 (2026-12-02)
Task 12 DONE (report build/m4.5e2/test-mutator-report-12.md): Part A's run on e2-j2 (50 files): 166 pass, 2 files failed = question-160 corrections (`take(int *p){(void)p;}` lifetime row) in ptr_arith_global.c and negative/ptr_arith_global_add_past_end.c, corrected to `take(int *)` + `(void)0;`, rerun green (12/12); no file over 60 s (max 19.8); headers 50/50. Console line of pointer_order_error.c in the report.
Files changed (untracked): ptr_arith_global.c, negative/ptr_arith_global_add_past_end.c. Lane work copies: build/e2-t12, t12b, t12c.
Next: Task 13 (Flips P sample re-run, Part B run, retire reject_ptr_step_* pins) when told.
Task 13 IN PROGRESS (20:27 UTC): (1) ptr_step_owning_member.c: `#include <stddef.h>` on old blank L7 (no shift). (2) Part B run (lane edg, e2-jb1): 79/83 pass; owning_loop (+null-dereference @ L21 row, header +1 line, blank line removed) and owning_member (permission @ L17 replaces leak @ L18, marker moved) corrected, rerun 4/4 pass. (3) Flips B: reject_ptr_step_incdec.c and reject_ptr_step_compound.c deleted (tracked deletions). (4) sample of 200 (build/m4.5e2/t13/sample-200.txt: 175 tests non-long + 25 docs) running in lane edg, output ~/cerastes-e1e2/edg/build/e2-t13/out-sample.txt. Then write report 13.
Task 13 DONE, Task 14 rows registered (report build/m4.5e2/test-mutator-report-13.md): Part B 79/83 -> two question-160 corrections (owning_loop + null-dereference row; owning_member leak->permission @ L17, FLAGGED), rerun 4/4; Flips B deleted; sample 200 files 784/784 PASS. Task 14: 7 new files (ptr_arith_global_rows, member_widen, scalar_one_past + _wrong twins, negative/ptr_arith_reject_copy_macro.c) unrun.
Next: run Task 14's rows on the recomposed joined build when told.
Task 15 written (doc example pointer_step.c, report 15); unrun.
Task 16 written (report 16): 12 new files + 2 rewritten (owning_loop invariant, add_null cerastes_live); (3) held; unrun.
Task 17 DONE (report 17): 144/148, seq_call corrected+rerun green, ptr_arith_add_null.c NOT corrected (live(p) gives out-of-bounds, not null-dereference; options a/b/c to coordinator). finding 3 pins held.
Task 18 DONE: add_null option (c) passes 2/2; report 18.
Task 18 (coordinator) DONE: 12 files, 6 pairs; all pass; cg3_wrong row L43->L42 corrected; kept vpr in lane work build/e2-t19-vpr and build/m4.5e2/t19-vpr; report 19.
## instance 4 (2026-12-02)
Preflight started 23:47 UTC: step 1 ship+build lane work.
Preflight: lane work shipped+built clean f9774f1b; script build/m4.5e2/preflight/preflight.sh copied to lane build/m4.5e2-preflight.sh; running (23:48 UTC), log lane build/m4.5e2-preflight.log -> copy to build/m4.5e2/preflight/. Next: read the log, write report 20.
Preflight DONE 00:07 UTC (report build/m4.5e2/test-mutator-report-20.md): all 26 steps exit 0, lane clean f9774f1b, total 1133 s. No files held.
Task 2 (advisor items) started 00:15 UTC: script build/m4.5e2/preflight/task2.sh in lane work build/e2-c4-task2.sh; log lane build/e2-c4-task2.log. Next: read log, write report 21.
Task 2 DONE 00:25 UTC (report build/m4.5e2/test-mutator-report-21.md): all three items pass; lane clean f9774f1b; no files held.
