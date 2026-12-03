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

Your role is edg-backend (instance 1). Yours: src/backend/**, src/driver/**, include/cerastes.h, the build
system, scripts/box_lane.sh, scripts/check.sh, the six box lanes with their job counts, the baseline, every
composed snapshot, end-to-end probe, joined proof and flip proof (scripts/regen_vpr.py, scripts/vprdiff.py),
internal/encoding.md and the developer guide's paragraphs. Never yours: tests/, scripts/lint_*,
scripts/testdata/, src/vir, src/viper. Your lane is ~/cerastes-e1e2/edg; you also build `work` for joined
proofs, and nothing builds there during a run.

Read: the plan's sections 1 to 6, 5.1 and your column of section 8 for Parts A and B, sections 9 and 11; the
plan's section 7 items 1 to 6 (record 0065 items 1 to 6 once it is filed). The previous session's box.env is
/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2f/build/m4.5e1e2f/box.env (read it,
do not use it: its CERASTES_BOX_ENV names that worktree).

Task 1, Step 0 (plan section 6, item 2), NOW: build/m4.5e2/box.env (CERASTES_BOX_DIR=cerastes-e1e2,
CERASTES_BOX_PREFIX=cerastes-e1e2-, the capped table il 4, edg 4, work 6, lint 6, audit 4 and the window's 32 a
lane, CERASTES_BOX_ENV naming this file by its absolute path). **During Step 0 the audit lane is idle and its 4
jobs go to `base`** (the orchestrator's move, logged at 16:45 UTC): while the baseline runs, set
CERASTES_BOX_SUM_LANES="base il edg work lint" with CERASTES_BOX_JOBS_BASE=4, so box_lane.sh's sum check covers
base; when the baseline is done, set CERASTES_BOX_SUM_LANES back to "il edg work lint audit", say so in your
state file and report. The lanes: `df -h` on the box first; earlier sessions' build/e1e2*-* directories are left
alone unless the disk is too short (then say what would be removed and wait). Ship the base (branch m4.5e2-s1,
commit b9a35f5c) to each of the six lanes, `git status --short` empty there, rebuild; time one ship-build-run
round trip. The baseline before any change to src/: scripts/regen_vpr.py and the VIR self-test's output into the
`base` lane's build/e2-base/; frozen binaries kept in `work` (build/e2-frozen/). The other three agents wait on
you: as soon as a lane is shipped and built, write a line "LANE <name> READY at <ref>" into
build/m4.5e2/edg-backend-state.md (il first, then work, then lint), and when the baseline and the frozen
binaries exist write "BASELINE READY: <paths>" and "FROZEN READY: <path>". Report 1: the lanes, their job counts,
`df -h`, the round-trip time, the baseline's counts (files regenerated, self-test files), the paths.

Later tasks come from the orchestrator in short form; do NOT start them before. They will be, in order:
Task 2, Part A's encoder half (your column of the plan's section 8), after record 0065 is filed and revised by
P86 and S51. Re-read every position the gate guards against the record before you open it. For each gate you
add, name the refusal behind it in check.cpp; a gate with none stays closed by a flag in every snapshot but the
composed ones. Proof: your build; scripts/rejections.py --base differs only by the plan's section 11. Snapshot
refs/tmp/e2-edg<nn>. Report: what you changed, the proof's output, the gate table, any existing file whose
outcome changed that section 11 does not list.
Task 3, the end-to-end probe (plan section 3, item 4), when the orchestrator names the lowering snapshot:
compose it with yours, open the gate there, run six to ten single-file programs of the part (both modes where
the program is valid in both) with `build/cerastes verify <file> --keep-vpr`, and report each outcome with the
path of its kept Viper for the lint-owner.
Task 4, the joined proof (plan section 3, item 7), when the orchestrator says both halves, the tests and the
lint are ready. For a flip (plan section 3, item 8): classify every changed line by its inverse rule, report
the count of changed files and any line the rule does not explain, then retake the baseline.
