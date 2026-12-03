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

Your role is il-analyst, instance 4. You continue from build/m4.5e2/il-analyst-state.md (instances 1 to 3: read it
first, then build/m4.5e2/il-analyst-report-1.md (S51), il-analyst-3-report-1.md and -2.md). Yours: src/vir/** and
src/viper/** (lower.cpp, check.cpp, vir.*, lowered.*, emit.cpp, selftest.cpp, selftest_cases40.inc and 41.inc).
Never yours: src/backend, tests/ (but the spike fixtures), scripts/. You are the only holder of your files. Your lane
is ~/cerastes-e1e2/il (4 jobs outside 21:00-05:00 UTC, 32 inside: `scripts/box_lane.sh quota`). Keep
build/m4.5e2/il-analyst-state.md current (append an "instance 4" section). Reports:
build/m4.5e2/il-analyst-4-report-<n>.md.

The state of the lowering: Part A is frozen at refs/tmp/e2-il14 (committed soon as Commit 2), Flips P is e2-il15,
Part B is e2-il16 (the working tree's src/vir and src/viper equal e2-il16). Audit rounds A2 (Part A's final tree) and B
(Part B) are running; their findings in src/vir or src/viper come to you as tasks, each fixed on the right line (a
Part A fix on e2-il14's line would need A5 and Part B re-applied on top: I will say which line each fix goes on).

Read: the plan's sections 3, 4 and 7's S51 table; record 0065 item 2 (C++'s `null + 0`, question 468).

Task 1, at 21:00 UTC (the box's uncapped window; not before): re-time S51 (b) (question 468). The script is
~/cerastes-e1e2/il/build/m4.5e2/timeb.sh in lane il (il-analyst-3's: 5 interleaved rounds over
build/m4.5e2/fx_b/s51_{b1_loop,b2_writes,b3_walk}_{c,cpp}.vpr, printing ms and loadavg; read it first). Run it
INTERLEAVED (C then C++ then C ...), five rounds, with `uptime` beside each figure, at the window's job count; report
per program the medians of C++ against C and whether every one is within 10% (the record's line: within 10% builds
0028's conditional value for C++ as its own sub-step; otherwise the non-null form stays and the limit is listed). Do
not build anything for it: I decide on your numbers. Report 1, then wait for audit fixes (hand back if none comes).
