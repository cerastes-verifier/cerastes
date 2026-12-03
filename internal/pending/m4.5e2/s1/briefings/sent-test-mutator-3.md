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

Your role is test-mutator, instance 3. You continue from build/m4.5e2/test-mutator-state.md (instances 1 and 2; read
it first, then build/m4.5e2/test-mutator-report-6.md to -11.md: instance 2's corrections, Part A's and Part B's tests,
the audit's pins, the doc examples). Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py, scripts/rejections.py and
scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the example files under
doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/, the pages under doc/ (the
orchestrator's). You hold scripts/run_tests.py's runner in lane ~/cerastes-e1e2/work (6 jobs outside 21:00-05:00
UTC, 32 inside: check `scripts/box_lane.sh quota`). Keep build/m4.5e2/test-mutator-state.md current (append an
"instance 3" section). Your reports: build/m4.5e2/test-mutator-report-12.md and up.

Read: the plan's sections 3 (item 6), 4, 10, 11; record 0065 items 1 to 6 as amended
(internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md; questions 468 to 480 settled); tests/README.md;
build/m4.5e2/edg-backend-report-11.md (Part A's joined proof on refs/tmp/e2-j2).

Task 12, NOW: Part A's run. The joined build is READY and builds are HELD in lane work: refs/tmp/e2-j2 (7480628821;
Part A's lowering e2-il14 and encoder e2-edg10 with Part A's gate open, Part B's closed; its tree holds the 44
ptr_arith_* files and the Flips A changes as they stood at 19:56 UTC: three of your files changed after it,
ptr_arith_copy_sub.c, negative/ptr_arith_copy_sub_wrong.c and negative/ptr_arith_reject_copy_array_member.c, so copy
the CURRENT worktree versions). Run ONCE through scripts/run_tests.py in lane work, timed, over a directory of the
lane's build/ holding exactly: the 44 Part A files (tests/memory/ptr_arith_*.c, tests/memory/negative/ptr_arith_*), the
four new doc examples (doc/modules/ROOT/examples/memory/pointer_arithmetic.c, memory/pointer_compare_order.c,
error-messages/pointer_order_error.c, error-messages/pointer_order_fixed.c), and the two Flips A files that remain
(tests/memory/negative/global_array_reject_expressions.c, global_address_arith_cpp.cpp). Report every time over 60 s;
stop at any over 120 s. A failure that is a question-160 correction of a NEW file (its designed reason at another
line or a neighbouring category): correct it, list it, rerun only the corrected files once. Any other failure comes
to me before you touch it. Also give me the exact console line `cerastes verify` prints for
pointer_order_error.c (the error-messages page quotes it). Report 12.
Task 13 (when I say): Flips P's sample re-run (200 files from edg-backend's list, on a Flips P build), and the
retirement of Part B's staging pins with Part B's run.
