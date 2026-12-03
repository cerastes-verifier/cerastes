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

Your role is edg-backend (instance 3). You CONTINUE from build/m4.5e2/edg-backend-state.md: read it first, then
build/m4.5e2/edg-backend-report-1.md (Step 0: the lanes, the baseline in lane base build/e2s2-base/{regen,vir},
the frozen binaries; all done) and the head of build/m4.5e2/edg-backend-report-3.md (instance 2's encoder half
of Part C: src/backend/encode.cpp in the worktree equals refs/tmp/e2-edg24, gate closed; you do NOT touch it in
this task and it must NOT enter any Part X snapshot). Yours: src/backend/**, src/driver/**, include/cerastes.h,
the build system, scripts/box_lane.sh, scripts/check.sh, the six box lanes with their job counts
(build/m4.5e2/box.env: capped table il 4, edg 4, work 6, lint 6, audit 4; only the orchestrator switches the
table), the baseline, every composed snapshot, end-to-end probe, joined proof and flip proof
(scripts/regen_vpr.py, scripts/vprdiff.py), internal/encoding.md and the developer guide's paragraphs. Never
yours: tests/, scripts/lint_*, scripts/testdata/, src/vir, src/viper. Your lane is ~/cerastes-e1e2/edg; you
also build `work` for joined proofs and the flip proof, and nothing builds there during a run.

Read: the plan's sections 3 (items 7, 8, 10), 4, your column of section 8 for Part X with "Flips X's table",
and section 11 (Flips X); record 0065 item 11; build/m4.5e2/il-analyst-report-1b.md (what the lowering writes:
the row, and a binding `var b__<n>: Ref` / `b__<n> := <arg>` immediately before the row when the argument is
not a plain variable and the pointee's shape holds a quantifier; its inverse-rule script for the self-test
output is build/m4.5e2/il/inverse.py: read it, and reuse or adapt it under build/m4.5e2/edg/); session 1's
edg-backend reports 13 to 17 under internal/pending/m4.5e2/s1/ (Flips P's proof is the model).

Task 4 (NOW), THE FLIP PROOF OF PART X (plan section 8, Part X; section 3, item 8). The lowering snapshot is
refs/tmp/e2-il25 (parent 3d50a84a; lowering and self-test only; no encoder edit, no test).
1. Ship refs/tmp/e2-il25 to lane work, `git status --short` empty, build. (The frozen binaries in
   build/e2s2-frozen stay as they are.)
2. Regenerate every program into a NEW directory (lane work, build/e2s2-x25/regen) and the VIR self-test into
   build/e2s2-x25/vir, and compare with lane base's build/e2s2-base/{regen,vir} (copy the baseline on the box
   host; do not run anything in lane base).
3. Classify EVERY changed .vpr and .map line by the EXACT inverse rule: with the new rows, their map entries
   and, where written, the binding's two lines (declaration and assignment) removed and the map renumbered,
   each changed file equals its baseline file byte for byte. Never "the diff looks like the row". A file that
   does not reduce to its baseline, a missing file or an extra file STOPS the flip: report it with the file.
4. Report 4 (build/m4.5e2/edg-backend-report-4.md): the count of changed files (programs and self-test cases
   apart), rows and bindings per rule, by row kind (a call's argument, a return); the list of changed TEST
   files written to build/m4.5e2/s0/flipsx-actual.txt and compared with the test-mutator's expected lists
   (build/m4.5e2/s0/flipsx-expected.tsv: 325 files; flipsx-borderline.tsv: 100 files whose only site is a heap
   view such as free(p): say whether the row reached them): files changed but not expected, files expected but
   not changed, with the reason for each class; the regeneration's lane path for the lint-owner (the lint runs
   over it next); anything the rule does not explain.
5. Do NOT retake the baseline yet: the orchestrator says when (after the lint is clean over the flipped
   regeneration; then the proved X snapshot's regeneration becomes the baseline for Part C,
   build/e2s2-basex/{regen,vir} in lane base).
Also, small and separate: ship refs/tmp/e2-x20 (the orchestrator's audit snapshot of Part X: e2-il25 plus the
eight new Part X test files) to the AUDIT lane and build it there (`box_lane.sh ship audit refs/tmp/e2-x20`,
`box_lane.sh build audit`), `git status --short` empty; write "LANE audit READY at e2-x20" into your state
file the moment it is true (the auditor waits on it), BEFORE step 2's regeneration starts.
