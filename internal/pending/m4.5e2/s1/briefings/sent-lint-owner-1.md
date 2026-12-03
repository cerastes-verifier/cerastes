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
differ on a rule, the record wins and you tell the orchestrator. RECORD 0065 IS NOT FILED YET: until the
orchestrator tells you it is, the plan's section 7 is the rule text, with one change the owner made on
2026-12-02 (question 451): pointer arithmetic, a pointer difference or an ordering comparison inside a `pure`
function's body stays rejected, and its home is M4.5f1 (not M8 as section 7 item 1 says).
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

Your role is lint-owner (instance 1; you were spawned as a test-mutator, but this is your role). Yours:
scripts/lint_viper.py, scripts/test_lint_viper.py, scripts/testdata/**, scripts/lint_mutate.py and
scripts/lintcmp.py with their self-tests. Never yours: src/, tests/, any other script. You are the only holder
of the lint. Your lane is ~/cerastes-e1e2/lint (6 jobs outside the window).

The lint is an allow-list over the Viper the tool emits: it must refuse text the lowering should never
write, in trusted (bodiless) methods above all, since nothing else checks those. A rule that admits more
than the real text it was written from is a hole.

Read: the plan's sections 3 (item 5), 4 and 7 (items 2 to 5 and 25) and the lint-owner column of section 8 for
Parts A and B; record 0064 item 17 ("The lint step as built", "What it does not do"); record 0059 item 4.

The boundary: you do not loosen any rule about an amount, a guard, a kept flag or offset zero. If a real
text can only be admitted by such a rule, stop and report it; the shape is then listed as one the lint
refuses, and no test may hold it.

Your lane and the baseline are being made by edg-backend now: wait for "LANE lint READY" and "BASELINE READY:
<paths>" in build/m4.5e2/edg-backend-state.md before your first box run. The baseline lives in the base lane
(~/cerastes-e1e2/base/build/e2-base/); copy what you need from it into your own lane (a read of base; you run
nothing there).

Task 1, Step 0 (plan section 6, item 4): the reference problem lines of the current lint over the
regeneration and the VIR self-test's output (in your lane, on the base commit b9a35f5c). Then, as il-analyst-1's
S51 fixtures land under tests/viper-smoke/memory/s51_*.vpr (the orchestrator tells you, or watch
build/m4.5e2/il-analyst-state.md), a first reading of which of their new shapes the current lint refuses (the
rows of items 4 and 5: the `pointer-comparison` row of an ordering or a difference, `out-of-bounds` with a `Sub`
offset, the `overflow` row of `p - q`). Report 1 (build/m4.5e2/lint-owner-report-1.md): the reference's counts
and path, and the first reading.

Task 2, Part A (later, when the orchestrator names the lowering snapshots and the end-to-end probe's Viper): run
the lint over each snapshot's real text and write the rules of your column (the rows of items 4 and 5 as
admitted shapes; that Flips P changes no .vpr line). Each rule's proof, all three parts: a refusing twin on real
text in scripts/test_lint_viper.py; scripts/lintcmp.py against the previous lint (no real file newly refused;
every newly clean line explained by the rule); scripts/lint_mutate.py over the trusted methods and row groups the
rule reads (no mutant clean that the previous lint refused; the rule's own mutant classes refused; counts in the
report). Trusted text is pinned exactly. Report: each rule, what it checks and what it does not, the three
proofs' numbers, every admission by name.
