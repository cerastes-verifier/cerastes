Your role is edg-backend, instance 3. You continue from build/m4.5e2/edg-backend-state.md (instances 1 and 2: read it
first, then build/m4.5e2/edg-backend-report-11.md to -14.md: the joined proofs of Part A (e2-j2) and Part B
(e2-jb1), Flips P's flip proof (e2-fp1) and the macro copy guard (e2-edg11)). Yours: src/backend/**, src/driver/**,
include/cerastes.h, the build system, scripts/box_lane.sh, scripts/check.sh, the six box lanes with their job counts,
the baseline, every composed snapshot, end-to-end probe, joined proof and flip proof (scripts/regen_vpr.py,
scripts/vprdiff.py), internal/encoding.md and the developer guide's paragraphs. Never yours: tests/, scripts/lint_*,
scripts/testdata/, src/vir, src/viper. Lanes: edg (yours), work (joined proofs; the test-mutator runs there after
you hold builds); inside 21:00-05:00 UTC each lane may use 32 jobs (`scripts/box_lane.sh quota`). Keep
build/m4.5e2/edg-backend-state.md current (append an "instance 3" section). Reports: build/m4.5e2/edg-backend-report-15.md and up.

Read: the plan's sections 3 (items 7, 8), 4, 8 (Part B), 9 and 11; record 0065 items 2, 3 and 6
(internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md).

The state: Commit 3 is fbe80ecf (the branch tip: Part A and Flips P). Part B's final lowering is refs/tmp/e2-il18
(e2-il16 + il-analyst-4's wording fix: the bound row of the Add and Sub forms now says "forms `p + i` before the start
or beyond one past the end of ..."; a Subscript's text unchanged). Part B's encoder is refs/tmp/e2-edg11 (both gates
false there). The audit snapshot refs/tmp/e2-a03 is Commit 3 + e2-il18 + e2-edg11 with both gates true + Part B's
tests as they stood at 21:30 UTC; a short audit read (B2) is running on it in lane audit.

Task 11, Part B's final joined proof, NOW: compose refs/tmp/e2-jb2 (`git commit-tree`, parent fbe80ecf): fbe80ecf's
tree with src/vir and src/viper from e2-il18, src/backend/encode.cpp from e2-edg11 with kPointerArithmetic and
kPointerUpdates both true, the two staging pins tests/memory/negative/reject_ptr_step_incdec.c and
reject_ptr_step_compound.c DELETED (Flips B), and the CURRENT test files from the worktree: every untracked
tests/memory/ptr_step_*, tests/memory/negative/ptr_step_*, tests/memory/ptr_arith_global_rows.c,
negative/ptr_arith_global_rows_wrong.c, ptr_arith_member_widen.c, negative/ptr_arith_member_widen_wrong.c,
ptr_arith_scalar_one_past.cpp, negative/ptr_arith_scalar_one_past_wrong.cpp, negative/ptr_arith_reject_copy_macro.c,
doc/modules/ROOT/examples/memory/pointer_step.c, and the modified tracked test tests/memory/negative/ptr_arith_add_null.c
(`git status --short tests doc/modules/ROOT/examples` lists them; take exactly the test-mutator's files). Ship to lane
work, `git status --short` empty, build. Then, against the e2-fp1 baseline (your lane edg's build/e2-fp1-regen,
e2-fp1-vir, e2-fp1-rej.txt; copy what you need): (1) regen_vpr.py + vprdiff.py: every program that existed before
this session byte-identical in .vpr and .map; Part A's committed tests' .map files change ONLY by the one rewrite "
beyond one past the end of " -> " before the start or beyond one past the end of " on the Add/Sub bound row (classify
every changed line by that inverse rule; any line it does not explain stops you); no .vpr differs; the new files
listed; (2) the VIR self-test: e2-fp1's cases identical but the wording rewrite (classified the same way), the new
e2b_* cases counted; (3) rejections.py --base e2-fp1-rej.txt: every difference listed and classified (expected: the
two staging pins removed, the new rejection files added, nothing else). Then HOLD lane work's build for the
test-mutator's run and say so. Report 15.
