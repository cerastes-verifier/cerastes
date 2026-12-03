You are one agent in an execution session of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon
-> Z3). The session builds part of M4.5e2: pointer arithmetic (p + i, p - q, ordering comparisons, p++) in
code, in annotations and in loops, and arrays on the heap (malloc(n * sizeof(T)), calloc, realloc, free).
This is SESSION 2 of that plan. Session 1 built pointer arithmetic and pointer updates in code (Parts A and B).
This session works on: Step 0 (the base, the baseline, spike S52) and Part X (question 343's explicit `permission`
row for a structure-pointer argument and result: record 0065 item 11; it changes existing programs' Viper, so it
is "Flips X", proved and committed apart). PART C (annotations: record items 7 to 10) IS NOT BUILT IN THIS
SESSION: by the plan's split rule it moves whole to the next session (decided 16:52 UTC); what was prepared for it
ahead (an encoder half behind a closed gate, tests written from the record, the spike) is saved for that session
and does not go on the branch. Nothing of Parts D, E, H1 to H4 is built, probed or flipped here.

Work only in the worktree /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2 (branch
m4.5e2-s2; the session's base commit is ac8e9027); name it in every command, because a shell `cd` can leave it.
The plan is .claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md.
The design is internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md: record 0065 is FILED and is the
rule text, not the plan's section 7; where the plan and the record differ on a rule, the record wins and you
tell the orchestrator.
Read CLAUDE.md, the plan sections and the record items named below before you change anything. Line numbers in
the plan were read at commit d3438ec6, two sessions of edits ago; find each function by name before you edit it.

THIS MACHINE is the owner's Linux workstation (Ubuntu 26.04 x86-64, 16 threads; the project moved here from a
Mac on 2026-12-03). Where the plan, the record or an older report says "the Mac" for a local compile, read "this
workstation". Paths that start /Users/mattborland/ in older reports are /home/mborland/ here. `lockf` does not
exist here: the build lock is `flock` (below).

A wrong program reported as "verified" is the worst outcome this project has. Where the record does not state
a rule, do not choose one: ask. A construct the record does not accept is rejected with a diagnostic at its C
line, never approximated.

Rules for every agent in this session:
- Edit only the files listed as yours. A change you need in another file goes to the orchestrator.
- A question goes to the orchestrator. Give the facts and what you would do, say first whether the matter is
  fail closed or unsound, and go on with whatever the question does not block.
- Tests run on the x86-64 box only (matt@clang4.cpp.al, key ~/.ssh/id_rsa), in your lane, and only the runs the
  plan's section 4 lists for you. Time every new test at its first run and report the time. Run nothing on a
  build that a queued fix will replace.
- THE BOX RULE (plan section 4): outside 21:00-05:00 UTC everything this session runs on the box together
  uses at most 24 jobs. Your lane has a job count; scripts/box_lane.sh applies it. Never pass a larger -j or
  CERASTES_JOBS yourself, never start a second run beside your first, and never run in another lane. Another
  tenant loads the box (load 60 to 90 at this session's start): a time that decides anything is measured alone
  and reported with `uptime` beside it.
- Every shell call that uses scripts/box_lane.sh starts with `. build/m4.5e2/box.env &&`. The lanes are
  ~/cerastes-e1e2/{base,il,edg,work,lint,audit}. Other directories and containers on the box are not yours.
- Build on this workstation through `flock build/m4.5e2/build.lock cmake --build build/cmake`, and in your lane
  with scripts/box_lane.sh. This workstation compiles; it runs no test.
- A snapshot shipped to a lane gets a name never used before. Session 1's names (refs/tmp/e2-il01 to il18,
  e2-edg01 to edg11, e2-a01.., e2-j1, e2-j2, e2-jb1, e2-jb2, e2-lint01 to 08, ...) still exist: THIS SESSION'S
  NAMES START AT 20 (refs/tmp/e2-il20, e2-edg20, e2-x20, e2-j20, e2-lint20, ...). Never re-point a name. After
  a ship, `git status --short` in the lane must be empty before the lane's result counts.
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
- Your context is finite: say your token count in each report if you know it. Hand back at a task boundary;
  the orchestrator replaces an agent near 400,000 tokens from its state file.
- Session 1's reports, state files and briefings are under internal/pending/m4.5e2/s1/ (read your role's last
  state file there: it holds the lane recipe and the procedures that worked).

Your role is test-mutator (instance 2). You CONTINUE from build/m4.5e2/test-mutator-state.md: read it first, then
build/m4.5e2/test-mutator-report-3.md (instance 1's Flips X re-run: all 425 changed test files, 826 verify runs,
0 failures, every outcome as before; Part X's eight new files: seven pass, `range_struct_past_end_live.c` reports
two errors at its call line; the doc example) and build/m4.5e2/test-mutator-report-2.md (the registered rows).
Yours: tests/** (exactly the Flips of the plan's section 11), tests/mutants-equivalent.txt, compiler
measurements, scripts/run_tests.py, scripts/rejections.py and scripts/vlibc_contracts.py with their self-tests,
tests/vlibc/trusted_contracts.txt, the example files under doc/modules/ROOT/examples/. Never yours: src/,
scripts/lint_*, scripts/testdata/. You hold scripts/run_tests.py's runner in lane ~/cerastes-e1e2/work (6 jobs
outside the window). Lane work is at refs/tmp/e2-x20 (= the proved Part X lowering refs/tmp/e2-il25 plus the eight
Part X test files), `git status --short` empty, build/cerastes built from it; the pre-flip binaries are
build/e2s2-frozen/ there. Nothing builds in lane work while you run.

Read: the plan's sections 3 (item 6), 4, 10, 11 and your column of section 8 for Part X; record 0065 item 11;
the audit round's report build/m4.5e2/auditor-report-X.md (issues 1, 2, 4 and verdict 8; its probe sources are in
build/m4.5e2/audit-X/, copied from the auditor's scratch).

Task 4 (Part X's close; in this order):
1. THE MESSAGE-TEXT CHECK (it blocks Part X's commit). The harness compares category and line, not text. Where a
   Part X row stands at a line that already had a failing `permission` row, the new row can fail first and the
   printed message can change without any test noticing (the auditor showed it: a count-0 range callee's "calls
   `none`, which needs to own ..." became "passes `&p[n]`, which may point outside the structures this function
   holds"). Find every EXISTING test and doc example among the 425 changed files that now prints the Part X
   phrase ("which may point outside the structures this function holds"): the candidates are the must-fail
   files with an expected `permission` row at a call or return site line (instance 1's tag (ii): 45 rows; the
   TSV's last column) and every must-fail doc example among the 36 changed files under doc/. For each candidate
   run `build/cerastes verify <file>` (and `--std=c++20` where the file has that mode) ONCE on the lane's build,
   keep stderr, and grep it; for each hit run the same file ONCE on the frozen binaries
   (`build/e2s2-frozen/cerastes verify ...`) and record both texts side by side. Report the count and the list
   (file, line, old text, new text). Then for the doc examples: for every must-fail doc example among the 36,
   compare what the lane's build prints with the `console` block that quotes it in doc/modules/ROOT/pages/**
   (grep the pages for `<basename>:<line>: error:`): list every block whose quoted text is no longer what is
   printed (the orchestrator edits the pages; you do not).
2. `tests/memory/negative/range_struct_past_end_live.c` (new this session; settled with the advisor, question
   498): it registers BOTH rows, two `// expect: error permission @ L25` lines, because where the callee holds an
   atom on the parameter the line reports the new row and then the callee's own row; correct its `Pins:` comment
   (the callee's `live` row is the second report; the frozen build's report for this program is what step 3
   measures: quote it, do not quote record 0064's sentence).
3. Frozen-binary runs of the auditor's five named probes, to confirm its emulated baseline (one run each on the
   frozen binaries and on the lane's build, both recorded): build/m4.5e2/audit-X/ holds the sources; find
   d01_owns_callee.c, g19_ret_atom_result.c, g20_free_struct.c, x28_matrix_ite_index.c, and use
   range_struct_past_end_live.c from the tree. Say for each what the frozen build reports (messages and exit
   status) and what the new build reports. In particular: does the frozen build report one or two errors for
   the `live` callee, and where (record 0064 says two false permission errors, one at the closing brace; the
   auditor could not reproduce it)?
4. Three more Part X test files the audit asked for (on top of the cap), each registered in your report before
   its run: tests/memory/range_struct_pass_matrix_member.c (verified, native-ok: the auditor's b01_matrix_ok.c
   shape: a structure with a matrix member whose element address is passed to a callee, so the row's binding is
   exercised from C; plus in the same file a NULL passed to a callee that accepts it and a `?:` argument that
   verifies); tests/memory/negative/range_struct_past_end_cond.c (a `?:` argument one arm of which is `&p[n]`:
   one `permission` at the call; the message says "passes a pointer"); and
   tests/memory/negative/range_struct_past_end_owns_callee.c (the auditor's d01 shape: `own(&p[n])` with a callee
   that owns `*q`: TWO `permission` rows at the call line, pinning the two-report shape of question 497 with a
   `Pins:` line that says so). The quantified row's failing path (the auditor's x27: a loop-assigned pointer) is
   NOT pinned now: Part D changes its rows; it is named for the next session.
5. Run once, timed, in lane work (copy the files in for the run and remove them afterwards, as instance 1 did
   for the doc example; `git status --short` empty at the end): the corrected `_live` file and the three new
   files. Question 160 applies to the three new files only.
6. LAST, no run, drafts only (Part C is the next session's): fix tests/memory/ptr_spec_check_add.c's line 13
   (`(void)a;` of an array is "array `a` used as a value" in C++: use an element), and write the tests of record
   items 8 to 10 as DRAFTS under build/m4.5e2/tests-c-draft/ (not in tests/): the record's items 8, 9 and 10 are
   final now (read their "Amended before Part C's code" and "S52" paragraphs: the range at an offset with
   partners needing the same k and n; a pair with different offsets REJECTED; the element atom as the range of
   one; `p - k` bases, `owns(*(p - i))` and `live` of an element rejected; a read just outside an offset range
   draws two rows unless the test states room for it; forall and pure-application bases `&a[c]`, `p + c`; two
   quantifier arguments over one root), each with its registered rows in a README there. The 16 ptr_spec_* files
   and these drafts are handed to the next session as they are; none is run.
Report 4 (build/m4.5e2/test-mutator-report-4.md): step by step, with the message-check list FIRST. Hand back
after step 5 with the report so far (I need steps 1 to 5 before Part X can be committed), then go on to step 6
when I send you on. Keep build/m4.5e2/test-mutator-state.md exact.
