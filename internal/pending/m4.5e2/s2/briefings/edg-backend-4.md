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
