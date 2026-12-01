[Read build/m4.5e1e2e/briefings/common.txt first, then build/m4.5e1e2e/briefings/briefing-test-mutator-1.md
for your role, your files and the lint step's rules, then briefing-test-mutator-2.md for Tasks B and C as they
were set. This file says where you start and what your tasks are.]

You are test-mutator-3: you continue from build/m4.5e1e2e/test-mutator-state.md (READ IT FIRST) and from the
reports build/m4.5e1e2e/test-mutator-report-1.md to -5.md. You hold lane `work` and scripts/run_tests.py
there. Your predecessor was stopped at its context limit; if the state file names a background job of its
own, check on the box that nothing of it still runs in lane `work` before your first run there (ps in the
container; report what you find, kill nothing that is not a python/run_tests/lint process of this session's
test-mutator in that lane).

WHERE THINGS STAND
- Lane `work` is at the joined snapshot refs/tmp/e1e2e-j1 (d9d0ae64): the base + the encoder's half with
  kOpenDepth3 TRUE + the lowering of a local cube (il11) + your predecessors' scripts and tests (ref
  refs/tmp/e1e2e-tm-b2c). Its neutrality proof passed (build/m4.5e1e2e/edg-backend-report-5.md). On it the
  lint is clean over the regeneration (7,491) and the self-test output (3,391), test_lint_viper.py is 1,370
  OK, and the cube's 30 tests ran once: 102 passed, 2 failed (report 5).
- WHEN YOU SHIP TO LANE `work`: the lane's src/ must stay j1's. Make your snapshots with
  `scripts/box_lane.sh snap <name> refs/tmp/e1e2e-j1 -- scripts tests` (base j1, only your paths differ), so
  that the worktree's other uncommitted files (the il-analyst's src/vir, the encoder, the record) never
  reach the lane, and check after each ship that `git diff --stat refs/tmp/e1e2e-j1 HEAD -- src` in the lane
  is empty. Never build the lane: edg-backend does, and only for a joined proof.
- The lint step: items 1 and 2 are done; THE OWNER ACCEPTED ITEM 1 AS BUILT (question 400: "400: accept as
  built"). The cube's lint rules (B2) are done. Audit round A1 is reading the lint diff of items 1 and 2 now;
  its findings may come to you.
- The staging pin tests/memory/negative/matrix_reject_slice4_staging.c: its L25 row and header stay as they
  are until you are told.

YOUR TASKS, IN THIS ORDER
TASK D (small, first). tests/memory/negative/matrix_depth3_shapes_wrong.c fails in both modes for a
   test-side defect (report 5): the registered `out-of-bounds` at L14 is reported as designed, but the
   program never reads `b`, so the front end warns #550 at L12. The fix your predecessor proposed is
   approved: line 15 becomes `return a[0][0][l] + b[0][j][l];` (a program line; no `expect:` line changes,
   no line moves). Before the run, check by reading that the twin still has ONE failing row on every path
   and that the header's Pins and Pre-registered lines are still true. Then run that one file once, both
   modes, in lane `work`. It is listed in the status entry as a program-only correction of a new test.
TASK C (the rest of the lint step), as briefing-test-mutator-2.md sets it, with these additions from the
   owner's answer: item 1's residue is yours where it only refuses more (Rule A's understated length of 1 at
   the quantified-member site; the union looseness in `member_array_counts` and `_MATRIX_PAIRS`), each shown
   by set-diff (the regeneration and the self-test output stay clean; the audit-corpus diff has NEW problem
   lines only) or left listed with the reason; and the fixture your predecessors did not build: the
   legitimate two-receiver case (p: T*, q: T9* in one method, each group cleared by its own type's table) as
   a passing test from real text beside the refused single-receiver twin. Items 3 (questions 373 a to c, 379,
   380) and 4 (question 390 and the record's list of accepted shapes the lint refuses; ten single-file
   probes on build/e1e2e-frozen/ are yours for real text, none used so far) are not begun. The ruling on the
   boundary: a change at a guard, amount or kept-flag site that only REFUSES MORE is allowed and is shown by
   set-diff; a change that makes any line clean there is not yours: stop on it and report. Keep
   build/m4.5e1e2e/lintstep/ as it is (the auditor reads it); put your own lists beside it under a new name.
   The corpus for every set-diff now includes j1's regeneration (7,491 files) and self-test output (3,391).
Report 6 after Task D and Task C together (Write tool, build/m4.5e1e2e/test-mutator-report-6.md): per gap of
record 0064 item 17's first bullet: closed (how), narrowed (what is left), or left listed (why); every line of
the lint's diff that admits anything, with its justification; the proof (test_lint_viper.py's count, the
lint over both outputs, the set-diffs); the probes used. Hand back then.
LATER, on the orchestrator's message: the tests and lint rules of the next slices of three dimensions (shape
(ii): `struct W v[N]` with a matrix member, whose draft pair is in internal/pending/m4.5e1e2d/depth3-drafts/;
a row parameter whose row is a matrix, whose draft pair is there too; invariant reads of a cube cell). Do not
start them before you are told which snapshot holds them.

Your context is the limit: at about 450k tokens bring the state file up to date, say so, and stop.
