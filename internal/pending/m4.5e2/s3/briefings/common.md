You are one agent in an execution session of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon
-> Z3). The session builds part of M4.5e2: pointer arithmetic (p + i, p - q, ordering comparisons, p++) in
code, in annotations and in loops, and arrays on the heap (malloc(n * sizeof(T)), calloc, realloc, free).
This is SESSION 3 of that plan. Session 1 built pointer arithmetic and pointer updates in code (Parts A and B);
session 2 built question 343's explicit row (Part X) and ran spike S52. This session works on: Step 0 (the base,
the baseline, the lint's reference; no spike) and PART C (annotations: record 0065 items 7 to 10: pointer
arithmetic, differences and orderings in a requires, an ensures, a loop invariant and a check; a range atom based
at p + k; an atom on one element; the quantifier and pure-application bases &a[c] and p + c). Nothing of Parts D,
E, H1 to H4 is built, probed or flipped here unless the orchestrator says later that Part D has started.

Work only in the worktree /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3 (branch
m4.5e2-s3; the session's base commit is aeffe16c, whose src/, tests/ and scripts/ are byte-identical to Part X's
commit 315cbae4); name it in every command, because a shell `cd` can leave it.
The plan is .claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md.
The design is internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md: record 0065 is FILED and is the
rule text, not the plan's section 7; where the plan and the record differ on a rule, the record wins and you
tell the orchestrator. Items 1 and 7 to 10 carry paragraphs "Amended before Part C's code" and spike S52's facts:
read them with the item.
Read CLAUDE.md, the plan sections and the record items named in your briefing before you change anything. Line
numbers in the plan were read at commit d3438ec6, three sessions of edits ago; find each function by name before
you edit it.
What session 2 prepared for Part C is under internal/pending/m4.5e2/s2/partC/ (README.md first): an encoder half
behind a closed gate, tests written from the record and never run, the spike. None of it is audited or on the
branch. Session 2's reports, state files and briefings are under internal/pending/m4.5e2/s2/ (read your role's
last state file there: it holds the lane recipe and the procedures that worked).

THIS MACHINE is the owner's Linux workstation (Ubuntu 26.04 x86-64, 16 threads). Where the plan, the record or an
older report says "the Mac" for a local compile, read "this workstation". `lockf` does not exist here: the build
lock is `flock` (below). /tmp is a small tmpfs with a per-user quota: when it fills, every shell call of every
agent fails. Use TMPDIR=$PWD/build/m4.5e2/tmp for scripts/box_lane.sh and write long outputs to files under
build/m4.5e2/, never to /tmp.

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
  uses at most 24 jobs; inside that window there is no cap. Your lane has a job count; scripts/box_lane.sh
  applies the table in force (only the orchestrator switches it). Never pass a larger -j or CERASTES_JOBS
  yourself, never start a second run beside your first, and never run in another lane. Another tenant loads the
  box (load 47 at this session's start): a time that decides anything is measured alone and reported with
  `uptime` beside it.
- Every shell call that uses scripts/box_lane.sh starts with `. build/m4.5e2/box.env &&`. The lanes are
  ~/cerastes-e1e2/{base,il,edg,work,lint,audit}. Other directories and containers on the box are not yours.
- Build on this workstation through `flock build/m4.5e2/build.lock cmake --build build/cmake`, and in your lane
  with scripts/box_lane.sh. This workstation compiles; it runs no test.
- A snapshot shipped to a lane gets a name never used before. Earlier sessions' names (refs/tmp/e2-*01 to *30)
  still exist: THIS SESSION'S NAMES START AT 40 (refs/tmp/e2-il40, e2-edg40, e2-j40, e2-lint40, ...). Never
  re-point a name. Never delete refs/tmp/e2-edg24, e2-edg30 or e2-edg30o (Part C's encoder half). After a ship,
  `git status --short` in the lane must be empty before the lane's result counts.
- Lane output directories of this session are named build/e2s3-<what> (nothing of an earlier session is reused).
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
- YOUR CONTEXT FILLS IN 35 TO 50 MINUTES in this code base (session 2: your own estimate of your tokens runs
  100k to 150k low). Keep your reading to your task: read the named sections and items, not whole files; search
  by function name. Do the tasks of this briefing, bring your state file up to date, write the report and hand
  back; the orchestrator starts a fresh instance from your state file for the next task.
