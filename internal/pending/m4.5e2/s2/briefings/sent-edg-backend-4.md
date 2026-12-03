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

Your role is edg-backend (instance 4). You CONTINUE from build/m4.5e2/edg-backend-state.md (read it to its end)
and build/m4.5e2/edg-backend-report-4.md (instance 3's flip proof of Part X: passed). Yours: src/backend/**,
src/driver/**, include/cerastes.h, the build system, scripts/box_lane.sh, scripts/check.sh, the six box lanes
with their job counts (build/m4.5e2/box.env: capped table il 4, edg 4, work 6, lint 6, audit 4; only the
orchestrator switches the table), the baseline (lane base build/e2s2-base/{regen,vir}; a copy in lane work),
every composed snapshot's build, the joined proof (scripts/regen_vpr.py, scripts/vprdiff.py),
internal/encoding.md and the developer guide's paragraphs. Never yours: tests/, scripts/lint_*,
scripts/testdata/, src/vir, src/viper.

WHERE THE SESSION STANDS. Part X is proved: the lowering is refs/tmp/e2-il26 (= e2-il25, the snapshot the flip
proof and the re-run of 425 tests ran on, plus a 4-line change of src/viper/selftest.cpp that changes no
output). Part C is NOT built in this session. src/backend/encode.cpp in the worktree holds Part C's encoder half
behind a closed gate (= refs/tmp/e2-edg30, saved as a patch for the next session): DO NOT TOUCH IT, and it is in
NO snapshot of this task. Nothing under src/backend changes in Part X.

Read: the plan's sections 3 (items 7, 8, 10), 4 (the "preflight" row of the budget table), 8 (Part X), 9 (the
close-out), 12 (docs: internal/encoding.md and the developer guide's list); record 0065 item 11 with its "As
built" paragraph (in the worktree); build/m4.5e2/il-analyst-report-1b.md (what the lowering writes).

Task 6 (NOW; none of it needs the box):
 a. scripts/check.sh: VIR_CASES_MIN is 3725; set it to 3738 (the self-test's count on e2-il26: "3738 lowering
    cases written"). Nothing else in that file.
 b. internal/encoding.md: where it describes a call's rows and a return's rows (find the paragraphs by reading
    it; record 0028 item 11's explicit checks), add what Part X writes: before a call's rows, for each argument
    whose callee parameter is a pointer to a structure, an explicit `permission` row asserting the callee's
    well-formedness formula for that parameter at the argument's value (null allowed), over a fresh `Ref` local
    `b__<n>` assigned on the line before when the argument is not a plain variable and the pointee's shape holds a
    quantifier (Silicon refuses an address expression in that quantifier's trigger); before a return's
    postcondition rows the same over the result; record 0065 item 11. If the developer guide
    (doc/modules/ROOT/pages/dev/) lists the explicit rows of a call or a return, add one sentence there too, and
    tell me the file and the lines (the pages in doc/ are the orchestrator's: do NOT edit doc/ yourself; give me
    the sentence).
 Report 6a (in your hand-back or as a first section of report 6): the two diffs.

Task 7 (WHEN THE ORCHESTRATOR NAMES THE FINAL SNAPSHOT, refs/tmp/e2-x21 or later: it will hold e2-il26's
lowering, Part X's test files, the lint's new test class, the doc example and pages, your two edits of Task 6;
NOT encode.cpp's Part C half), THE JOINED PROOF OF PART X AND THE PREFLIGHT'S BUILD-SIDE STEPS, lane work,
builds held for everyone else:
 1. ship the snapshot to lane work, `git status --short` empty, build (bootstrap --build-only, not --fast:
    check.sh changed).
 2. the VIR self-test: 0 problems, 3738 / 641; its output byte-identical to lane work's build/e2s2-x25/vir
    (instance 3's flipped output).
 3. scripts/regen_vpr.py into a NEW directory (build/e2s2-x21/regen) and scripts/vprdiff.py against
    build/e2s2-x25/regen: every existing program identical; the only entries "only in new" are the session's
    new test files and the doc example (list them); nothing missing.
 4. scripts/rejections.py --base build/m4.5e2/s0/rejected-base.txt (the file is in lane work under that path
    or copy it from the worktree): identical (Part X adds no rejection and lifts none).
 5. the preflight's steps that are yours (plan section 4): `scripts/format.sh --check`; `python3 -m py_compile`
    over scripts/*.py; `shellcheck` as check.sh runs it; `python3 scripts/run_tests.py --check-headers`;
    `python3 scripts/mutate.py --validate`; the VIR self-test's lint as check.sh runs it (its output directory
    lint clean); the session's new VIR cases through the harness (`scripts/run_tests.py --expect-passed 13` over
    a directory that holds exactly the 13 e2x_* cases); the steps of check.sh that FOLLOW the self-test (the
    walker oracle, the tree checks: read check.sh and run each as it does); `scripts/lint_viper.py` over the new
    regeneration with its MANIFEST (expected "… files clean"; the count is 7,808 plus the new files' entries).
    NOT yours: the test harness self-tests and the lint's self-tests (the test-mutator runs them), the docs build
    (the orchestrator runs it on this workstation), and NO run of tests/ through run_tests.py.
 Report 7: each step's command and its last lines; anything that is not what is written above stops the
 preflight and is reported with its output.
Use TMPDIR=$PWD/build/m4.5e2/tmp; redirect long outputs to build/m4.5e2/logs/. Say your token count.
