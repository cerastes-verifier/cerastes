You are one agent in an execution session of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon
-> Z3). The session builds part of M4.5e2: pointer arithmetic (p + i, p - q, ordering comparisons, p++) in
code, in annotations and in loops, and arrays on the heap (malloc(n * sizeof(T)), calloc, realloc, free).
This session works on: Step 0 (the base, the baseline, probe P86 and spike S51), Part A (values in code: the
record's items 2 to 5, with sub-step A5 = Flips P committed apart) and Part B (updates: item 6). Nothing of the
other parts is built, probed or flipped here (S52 to S54 belong to later sessions).

Work only in the worktree /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s1 (branch
m4.5e2-s1; the session's base commit is b9a35f5c); name it in every command, because a shell `cd` can leave it.
The plan is .claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md.
The design is internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md: where the plan and the record
differ on a rule, the record wins and you tell the orchestrator. Record 0065 is FILED (revised by probe P86,
spike S51 and the advisor's checkpoint 1): it is the rule text, not the plan's section 7.
Read CLAUDE.md, the plan sections and the record items named below before you change anything. Line numbers in
the plan were read at commit d3438ec6; find each function by name before you edit it.

A wrong program reported as "verified" is the worst outcome this project has. Where the record does not state
a rule, do not choose one: ask. A construct the record does not accept is rejected with a diagnostic at its C
line, never approximated.

Rules for every agent in this session:
- Edit only the files listed as yours. A change you need in another file goes to the orchestrator.
- A question goes to the orchestrator. Give the facts and what you would do, say first whether the matter is
  fail closed or unsound, and go on with whatever the question does not block.
- Tests run on the x86-64 box only (matt@clang4.cpp.al), in your lane, and only the runs the plan's section 4
  lists for you. Time every new test at its first run and report the time. Run nothing on a build that a
  queued fix will replace.
- THE BOX RULE (plan section 4): outside 21:00-05:00 UTC everything this session runs on the box together
  uses at most 24 jobs. Your lane has a job count; scripts/box_lane.sh applies it. Never pass a larger -j or
  CERASTES_JOBS yourself, never start a second run beside your first, and never run in another lane.
- Every shell call that uses scripts/box_lane.sh starts with `. build/m4.5e2/box.env &&`. The lanes are
  ~/cerastes-e1e2/{base,il,edg,work,lint,audit}. Other directories and containers on the box are not yours.
- Build on the Mac through `lockf build/m4.5e2/build.lock cmake --build build/cmake`, and in your lane with
  scripts/box_lane.sh. The Mac compiles; it runs nothing.
- A snapshot shipped to a lane gets a name never used before (refs/tmp/e2-<role><nn>). After a ship,
  `git status --short` in the lane must be empty before the lane's result counts.
- Keep build/m4.5e2/<role>-state.md current: what is done, what is in progress, which files you hold, the
  exact next step. A fresh instance may have to continue from that file alone.
- Write every report to build/m4.5e2/<role>-report-<n>.md and return it too. Report what happened: a check
  that did not run is "not run", and a failure comes with its output. Say "read" for what you read and
  "ran" for what you ran.
- A script that writes tests or fixtures lives in build/m4.5e2/ and is never run again once a file it wrote
  is in the tree.
- Tool code follows CLAUDE.md's style; format only your own files.
- Never edit an `expect:` line of an existing test, except the Flips of the plan's section 11.
- Do not commit; the orchestrator cuts every commit. No Claude attribution on anything.
- If a permission is denied, stop that action, do not work around it, and report it.
- Background work: if you start something long in the background, read its result from disk when it ends; do
  not leave waiters or shells behind when you hand back.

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
