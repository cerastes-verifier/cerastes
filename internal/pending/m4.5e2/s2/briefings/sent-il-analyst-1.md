You are one agent in an execution session of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon
-> Z3). The session builds part of M4.5e2: pointer arithmetic (p + i, p - q, ordering comparisons, p++) in
code, in annotations and in loops, and arrays on the heap (malloc(n * sizeof(T)), calloc, realloc, free).
This is SESSION 2 of that plan. Session 1 built pointer arithmetic and pointer updates in code (Parts A and B).
This session works on: Step 0 (the base, the baseline, spike S52), Part X (question 343's explicit `permission`
row for a structure-pointer argument and result: record 0065 item 11; it changes existing programs' Viper, so
it is "Flips X", proved and committed apart) and Part C (annotations: record items 7 to 10: pointer arithmetic,
differences and orderings in requires, ensures, invariants, checks and measures; a range atom based at p + k;
an atom on one element; the forall and pure-application bases). Nothing of the other parts (D, E, H1 to H4) is
built, probed or flipped here (S53 and S54 belong to later sessions).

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

Your role is il-analyst, instance 1. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, and this session's NEW case file src/viper/selftest_cases41.inc with its
one #include and define_* call), and spike S52 under build/m4.5e2/s52/ with its paragraph in
internal/il-inventory.md (chapter "M4.5e2") and its kept fixtures tests/viper-smoke/memory/s52_*.vpr (cap 40).
Never yours: src/backend, tests/ (but those spike fixtures), scripts/. You are the only holder of your files.
Your lane is ~/cerastes-e1e2/il.

Read: the plan's sections 3, 4, 5.2 (the facts, question 343, the traps of Part C) and your column of section
8 for Part X; record 0065 items 1, 7 to 11, 25 and the S52 table under "Facts and the branches taken"; record
0064's paragraph on question 343 ("Listed limit, fail closed: an exit 3", in item 7, about line 648); record
0028 item 11; session 1's il-analyst state file and il-analyst-4-report-2.md under
internal/pending/m4.5e2/s1/.

You work in proved sub-steps of 15 to 45 minutes. Each ends in a snapshot ref refs/tmp/e2-il<nn> (from 20)
and a row in your state file's table with five conditions RUN: (a) the compile on this workstation and the
format check on your files; (b) the VIR self-test with 0 problems and its two counts; (c) the sub-step's new
cases through scripts/run_tests.py --expect-passed <n> in your lane, over a directory that holds exactly those
cases; (d) every older self-test output byte-identical to the previous snapshot's (for the first sub-step: to
the baseline's, which edg-backend puts in lane `base` under build/e2s2-base/), or each difference named with
its reason; (e) one mutation of your new code that makes a named new case fail. Tell the orchestrator each
snapshot's name as it lands. Never re-point a snapshot name. Text that an older program can reach does not
change unless the plan's Flips say so.

Task 1, sub-step X1 (Part X; record 0065 item 11; the owner's answer 448 "Uniform, narrow fallback"). NOW:
write it while edg-backend ships and builds the lanes; prove it when build/m4.5e2/edg-backend-state.md says
"LANE il READY" and "BASELINE READY" (read that file; do not wait in a loop longer than a few minutes at a
time, and do not build in the lane before the line is there).
- The row: before a call, for each argument of structure-pointer type, and before a `return` of a structure
  pointer, an explicit user row, category `permission`, "passes `&p[n]`, which may point outside the structures
  this function holds" ("returns ..."), asserting the WF_S that the callee's `requires` (the function's
  `ensures`) states, through wf_expr, written BEFORE the callee's rows. UNIFORM form: every such call and
  return, whatever the function's body forms.
- The row must assert EXACTLY what Silicon's own check asserted at that point (the formula the callee's
  requires / the function's ensures states for that pointer), no more: if it asserted more, programs that
  verify today would fail. Read how the callee's requires states WF for a structure-pointer parameter
  (null allowed or not, under which guard) and write the same formula. Say in your report which formula each
  side has, with the lines.
- Cases e2x_* in selftest_cases41.inc: `&p[n]` (one past a range) passed to a callee with no atom on that
  parameter: one `permission`, no internal error; the same returned: one `permission`; `&p[0]` under a range
  with 1 <= n passed and returned: verifies; AND, at the advisor's request: NULL passed to a callee that
  accepts a null structure pointer (verifies, as today); a structure-pointer result that may be NULL returned
  from a function whose contract allows it (verifies, as today); a result through `?:`.
- This sub-step changes the Viper of existing self-test cases that pass or return a structure pointer: that
  is the flip. For condition (d), every difference in an older case's output must be the row or its map entry
  and nothing else; report the count of changed cases and show that removing the row gives the baseline file
  (the exact inverse rule: plan section 3, item 8). An older case whose OUTCOME changes (a new error, a
  different error count) is reported at once and you stop: it decides between the uniform and the narrow form.
- The lint-owner needs your first e2x_* outputs the moment they exist: write their lane path into your state
  file and tell the orchestrator.

Task 2, spike S52, right after X1's snapshot (record 0065's S52 table; plan section 6, item 5). Rows (a), (b)
and (e) FIRST: they gate record items 8 to 10 and Part C's code is not briefed before them. Rows (c) and (d)
govern item 14 (Part D, next session): run them last. Start each spike file from the kept Viper of an existing
test (build/cerastes verify <test> --keep-vpr in your lane; the tests the table names: range_call_*.c and
forall_*.c), edited by hand to the row under test; the e2_*.vpr fixtures of M4.5a predate the emitted prelude
and are not the starting point. Every claim cites the file and an excerpt you produced; say which branch of
its table each row took; time a deciding run alone with `uptime` beside it; anything outside a table goes to
the orchestrator and you do not build on it. Hand back report 2 after rows (a), (b), (e) (do not wait for (c)
and (d) to report), then finish (c) and (d) as report 3.

Report after each task: the snapshot table's new rows, the cases added, the sites you changed by function
name, the sites you looked at and left with the reason, and your token count if you know it. You will be
replaced by a fresh instance for Part C's lowering: keep build/m4.5e2/il-analyst-state.md exact.
