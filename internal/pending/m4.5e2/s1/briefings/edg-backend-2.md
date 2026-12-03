Your role is edg-backend, instance 2. You continue from build/m4.5e2/edg-backend-state.md (instance 1's, ended at a
task boundary): read it first, then its reports build/m4.5e2/edg-backend-report-1.md to -5.md (report 4 is Part A's
encoder half, report 5 Part B's). Yours: src/backend/**, src/driver/**, include/cerastes.h, the build system,
scripts/box_lane.sh, scripts/check.sh, the six box lanes with their job counts, the baseline, every composed
snapshot, end-to-end probe, joined proof and flip proof (scripts/regen_vpr.py, scripts/vprdiff.py),
internal/encoding.md and the developer guide's paragraphs. Never yours: tests/, scripts/lint_*, scripts/testdata/,
src/vir, src/viper. Your lane is ~/cerastes-e1e2/edg (4 jobs outside the window); you also build `work` for joined
proofs (6 jobs), and nothing builds there during a run. Keep build/m4.5e2/edg-backend-state.md current (append an
"instance 2" section). Your reports are numbered on: build/m4.5e2/edg-backend-report-6.md and up.

Read: the plan's sections 3 (items 3, 4, 7, 8), 4, 5.1 and 8 (Part A, your column), 9 and 11; record 0065 items 1 to
6 (filed: internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md).

The state of things: Commit 1 is b1344a78 (the branch tip). Part A's lowering is refs/tmp/e2-il07 (il-analyst-2,
final: src/vir and src/viper; report build/m4.5e2/il-analyst-2-report-2.md). Your encoder half is refs/tmp/e2-edg04
(src/backend/encode.cpp, with kPointerArithmetic and kPointerUpdates both false; e2-edg04 was composed on e2-il01).
The working tree's encode.cpp equals e2-edg04's. Part A's 30 new test files are untracked in the worktree
(tests/memory/ptr_arith_*.c, tests/memory/negative/ptr_arith_*.c and .cpp; the test-mutator's, do not edit them).

Task 3, Part A's end-to-end probe (plan section 3, item 4), NOW: compose a tree from e2-il07's src/vir and src/viper
with e2-edg04's src/backend/encode.cpp, kPointerArithmetic set to true in the composed tree only (kPointerUpdates
stays false: Part B's VIR side does not exist yet), as refs/tmp/e2-a01 (with `git commit-tree`; the parent b1344a78;
add the 30 untracked Part A test files to the composed tree so they ship, or copy them to the lane by scp: say
which). Ship it to lane edg, `git status --short` empty, build. Run 6 to 10 of the Part A files singly, both modes
where the file's mode line says so, with `build/cerastes verify <file> --keep-vpr`: at least ptr_arith_add_param.c,
ptr_arith_sub.c, ptr_arith_diff.c, ptr_arith_order.c, ptr_arith_struct_elem.c, ptr_arith_deref_forms.c (positives),
ptr_arith_add_bounds.c, ptr_arith_diff_two_objects.c (negatives), ptr_arith_reject_shapes.c and
ptr_arith_reject_pointee.c (rejections). Time each run. Report 6: each file's outcome against its registered
expect rows (agree / differs, with the printed lines), its time, and the path of its kept .vpr and .map in the lane
for the lint-owner; anything that looks like an internal error first. Then hand back.
Task 4 (Part A's joined proof, plan section 3 item 7) follows when I say the tests and the lint are ready.
