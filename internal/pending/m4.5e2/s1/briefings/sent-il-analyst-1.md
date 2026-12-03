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

Your role is il-analyst, instance 1. Yours: src/vir/** and src/viper/** (you make no change there in this
instance: your task is the probe and the spike), and P86 and S51 under build/m4.5e2/p86/ and build/m4.5e2/s51/,
with their paragraphs in a new chapter `## M4.5e2` at the end of internal/il-inventory.md and their kept
fixtures under tests/viper-smoke/memory/s51_*.vpr (at most 40). Never yours: src/backend, tests/ (but the spike
fixtures under tests/viper-smoke/memory/), scripts/. Your lane is ~/cerastes-e1e2/il (4 jobs outside the
window).

Read: the plan's sections 3, 4, 5.1 (the facts and the traps) and 7 (items 1 to 6, 13, 16, 22 and the tables
of P86 and S51), and the il-analyst column of section 8 for Part A; records 0028 items 2 and 3, 0059 item 4,
0060 items 4 and 11, 0047 items 1, 2 and 6 (for P86 (g)), 0060 item 13 (for P86 (i)); internal/il-inventory.md's
P51, P52, P63, P79, P80, P82 paragraphs where the plan cites them.

Your lane is being shipped and built by edg-backend now: wait for the line "LANE il READY at <ref>" in
build/m4.5e2/edg-backend-state.md before your first box run (write your probe programs meanwhile). The Mac
build at build/ in the worktree is bootstrapped and current at b9a35f5c; use it only to compile, never to run.

Task 1: run the rows of the plan's tables P86 (front end only, both modes) and S51 (Silicon). Order, so that a
row that lands outside its first branch shows early: P86 (a) to (f), then S51 (a) and (b), then P86 (j), then
P86 (g), (h), (i), then S51 (c) and (d). Start each spike file from the kept Viper of an existing test
(`build/cerastes verify <test> --keep-vpr` in your lane), edited to the row under test; the e2_*.vpr fixtures of
M4.5a predate the emitted prelude and are not the starting point. Every claim cites the file and an excerpt you
produced; say which branch of its table each row took; time a deciding run alone (S51 (b)'s three programs,
S51 (c)'s 30 s): the file alone in your lane, with `uptime` beside each figure; until 21:00 UTC the other lanes
are busy, so give each deciding time with its load and say whether its margin is wide enough that the load
cannot change the branch (if it could, say so: it is re-timed inside the window). Anything outside a table goes
to the orchestrator and you do not build on it.

Report in two parts so the orchestrator can revise record 0065 early:
- Report 1 (build/m4.5e2/il-analyst-report-1.md), as soon as P86 (a) to (f) and S51 (a) and (b) are done: each
  row, its branch, its evidence (file and excerpt), the IL node kinds and operand orders the encoder will meet.
- Report 2, when the rest is done: P86 (g) to (j), S51 (c) and (d), the same way, and the inventory chapter's
  paragraphs written. For S51 (c) say exactly what `*q` needed (the facts in the Viper that made the walking loop
  verify, or the failing row if none did) and the times: these become an owner question (460) in full.
Keep build/m4.5e2/il-analyst-state.md current. After report 2 you are replaced by a fresh instance for Part A's
lowering (the plan: the il-analyst is replaced after the spikes).
