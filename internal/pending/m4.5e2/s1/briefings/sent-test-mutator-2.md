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

Your role is test-mutator, instance 2. You continue from build/m4.5e2/test-mutator-state.md (instance 1's, ended at a
task boundary): read it first, then its reports build/m4.5e2/test-mutator-report-1.md to -5.md (Step 0's R1 to R3,
the compiler cells, Part A's and Part B's tests and every registered row). Yours: tests/** (exactly the Flips of the
plan's section 11), tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py,
scripts/rejections.py and scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the
example files under doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/. You hold
scripts/run_tests.py's runner in lane ~/cerastes-e1e2/work (6 jobs outside the window). Keep
build/m4.5e2/test-mutator-state.md current (append an "instance 2" section). Your reports are numbered on:
build/m4.5e2/test-mutator-report-6.md and up.

Read: the plan's sections 3 (item 6), 4, 10, 11 and the test-mutator column of section 8 for Parts A and B; record
0065 items 1 to 6 as filed and amended (internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md; questions 468
to 476 are settled); tests/README.md; edg-backend's end-to-end probe, build/m4.5e2/edg-backend-report-6.md.

Task 6: correct Part A's new files after the end-to-end probe (they are new files: their programs, and under
question 160 their expectations, may be corrected; list every correction in report 6). Register every changed row
before any run. Native-compile changed positives as before. No new test runs until I say the joined build is ready.
(a) `row_step` in ptr_arith_add_param.c (`(*(m + i))[0]`): a dereference of a row pointer stays rejected, as `*m` of
    a row parameter is (record 0064 item 13; record 0065 item 3: M8). Make `row_step` use `m + i` only as a value
    the record accepts (for example passed to a callee whose parameter takes rows, if `&m[1]` is accepted there today:
    measure it with the frozen binary first, and if not, drop `row_step` and its twin and say so), and pin
    `(*(m + i))[0]` as a rejection row in ptr_arith_reject_shapes.c (tag from the probe: unsupported_expression).
(b) `addr_of_deref` (`&*(p + i)`): C folds it to `p + i`; C++ keeps `&*e`, which today's encoder rejects in C++ as it
    rejects `&*p` (the address of anything but a local or a member). Keep it a C-only positive (and its twin C only),
    and pin the C++ form as a rejection row (c++20 only, the probe's text and tag). M8.
(c) `span` in ptr_arith_diff.c (`&a[3] - &a[1]` over a LOCAL array): C's front end folds it to an integer constant,
    which keeps today's rejection (question 474, M8). Rewrite `span` so the difference is not folded (pointer
    variables), and add the folded local form to ptr_arith_reject_folded.c as a C-only row (in C++ it is not folded
    and verifies: add it to a positive in C++ only if you want; say which).
(d) `use_pure` in ptr_arith_reject_shapes.c: a `pure` function cannot be called from code (front-end error
    `spec_call_in_code`), which stopped the whole file at the front end. Remove it from that file; its guard is
    reachable only in annotations, where `p + 1` is refused by Part C's text anyway: put `CERASTES_CHECK(pick(p + 1,
    0))` in ptr_arith_reject_annotation.c or an existing annotation pin of yours with the row it draws (Part C's
    refusal, unsupported_expression).
(e) ptr_arith_reject_pointee.c: `void *` and function-pointer PARAMETERS are rejected at their declarations, so the
    rows never reached arithmetic. Rewrite with casts in the expression over `int *` parameters (`(void *)p + 1`,
    `(void *)p - (void *)q`, `(void *)p < (void *)q`, `vp++` on a local `void *vp = (void *)p;` if a `void *` local is
    accepted today, else drop it), C only; drop the function-pointer rows if no function pointer can reach
    arithmetic (say so). Same for ptr_step_reject_pointee.c (Part B).
(f) ptr_arith_diff_two_objects.c L20 (`p - q` of two unrelated owned parameters): it fails at `pointer-comparison` and
    then at `overflow` on the same line (Silicon assumes the failed one-object row and goes on; nothing bounds two
    unrelated blocks' offsets). Add the `overflow` row at L20 (question 160: its designed reason, a neighbouring
    category) and say so.
Task 7 (later, when I say the joined build is ready and builds are held): run Part A's new files once, timed, in
lane work; report every time over 60 s, stop at any over 120 s; apply Flips A then.
