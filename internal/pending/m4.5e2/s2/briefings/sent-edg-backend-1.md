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

Your role is edg-backend (instance 1). Yours: src/backend/**, src/driver/**, include/cerastes.h, the build
system, scripts/box_lane.sh, scripts/check.sh, the six box lanes with their job counts, the baseline, every
composed snapshot, end-to-end probe, joined proof and flip proof (scripts/regen_vpr.py, scripts/vprdiff.py),
internal/encoding.md and the developer guide's paragraphs. Never yours: tests/, scripts/lint_*,
scripts/testdata/, src/vir, src/viper. Your lane is ~/cerastes-e1e2/edg; you also build `work` for joined
proofs, and nothing builds there during a run.

Read: the plan's sections 1 to 6, 5.2 and your column of section 8 for Parts X and C, sections 9 and 11;
record 0065 items 1, 7 to 11 and 25; internal/handoff.md section 3's first block ("M4.5e2's later sessions":
"Part C opens the annotations" names the two refusals that stand today); your role's last state file and
reports 1 and 13 to 17 under internal/pending/m4.5e2/s1/ (the lane recipe; session 1's box.env is
internal/pending/m4.5e2/s1/box.env: read it, do not use it, its CERASTES_BOX_ENV names another machine's path
and it ends in the `window` table).

Task 1, Step 0 (plan section 6, item 2), NOW:
- build/m4.5e2/box.env: CERASTES_BOX_DIR=cerastes-e1e2, CERASTES_BOX_PREFIX=cerastes-e1e2-, the capped table
  (il 4, edg 4, work 6, lint 6, audit 4) and the window's (32 a lane), CERASTES_BOX_ENV naming this file by its
  absolute path under /home/mborland/..., and CERASTES_BOX_QUOTA=capped (it is before 21:00 UTC; only the
  orchestrator switches the table). During Step 0 the audit lane is idle and its 4 jobs go to `base`
  (the orchestrator's move): while the baseline runs set CERASTES_BOX_SUM_LANES="base il edg work lint" with
  CERASTES_BOX_JOBS_BASE=4; when the baseline is done set it back to "il edg work lint audit" and say so.
- The lanes: `df -h` and `quota -s` on the box first (172 GB of a 290 GB soft quota at 14:36 UTC). Earlier
  sessions' directories are left alone. Ship the base (branch m4.5e2-s2, commit ac8e9027) to the lanes il, work,
  lint, edg and base, `git status --short` empty there, rebuild; time one ship-build-run round trip. The audit
  lane is shipped before its first use, not now.
- The baseline before any change to src/: scripts/regen_vpr.py and the VIR self-test's output into the `base`
  lane's build/e2s2-base/ (a NEW directory name: nothing of session 1's is reused); frozen binaries in `work`
  (build/e2s2-frozen/).
- The other agents wait on you: as soon as a lane is shipped and built, write a line "LANE <name> READY at
  <ref>" into build/m4.5e2/edg-backend-state.md (il FIRST, then work, then lint, edg, base), and when the
  baseline and the frozen binaries exist write "BASELINE READY: <paths>" and "FROZEN READY: <path>".
- Report 1: the lanes, their job counts, `df -h`, the quota, the round-trip time, the baseline's counts
  (files regenerated, self-test files and cases), the paths.

Task 2, Part C's encoder half, ahead of the lowering, AFTER Task 1 and without waiting to be told (plan
section 2, "Work ahead"; your column of the plan's section 8, Part C; method item 3). First a read-only site
table as session 1's report 2 was (each site of plan section 5.2's "Rejections today" and of 5.6's in-scope
literal list re-located by function name at this tree, with what record items 7 to 10 make of it, and the
refusal in check.cpp behind each gate): write it as report 2 and hand it back BEFORE editing, because spike
S52 (rows a, b and e) may revise items 8 to 10 and the orchestrator amends the record before the code is
briefed. Item 7's value forms (p ± i, &p[e], p - q and the orderings in an annotation) wait on no spike row,
but still wait for the orchestrator's word: no src/ edit of Part C before it.

Later tasks come from the orchestrator in short form; do NOT start them before:
- The flip proof of Part X (plan section 8, Part X, and section 3, item 8), when the orchestrator names the
  lowering snapshot: compose, build in lane work, regenerate, classify EVERY changed .vpr and .map line by the
  exact inverse rule (the row and its map entry removed, the file equals its baseline file), report the count of
  changed files and any line the rule does not explain; then retake the baseline on the proved X snapshot.
- The end-to-end probe and the joined proof of Part C (plan section 3, items 4 and 7).
