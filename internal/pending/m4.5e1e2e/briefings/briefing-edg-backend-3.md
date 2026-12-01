[Read build/m4.5e1e2e/briefings/common.txt first: it is the first part of this briefing.]

Your role is edg-backend, the THIRD instance of this session (the second is finishing a joined proof and is
at its context limit). Yours: src/backend/**, src/driver/**, the build system, scripts/box_lane.sh,
scripts/check.sh (its VIR_CASES_MIN), the box lanes and the baseline, THE JOINED BUILD of each step with
scripts/regen_vpr.py and scripts/vprdiff.py, internal/encoding.md and the developer guide's paragraph. Never
yours: tests/, scripts/lint_viper.py, src/vir, src/viper. You continue from build/m4.5e1e2e/
edg-backend-state.md (READ IT FIRST) and the reports build/m4.5e1e2e/edg-backend-report-9.md, -10.md and (when
it exists) -11.md (the joined proofs j2 and j3; the encoder's gate split by position, snapshot
refs/tmp/e1e2e-edg4; the end-to-end probe e2e3). FOR TASK 11 YOUR LANE IS `il` (the il-analyst has left it
idle at its snapshot il124, clean); lane `edg` holds the joined build j3 and a test-mutator is about to run
tests in it: do not ship to it or build in it until Task 12 says so; never touch lanes `work` and `audit`.

WHERE THINGS STAND. This session commits three dimensions for automatic locals of both depth-3 shapes and
for a parameter that takes matrices (`int a[][R][C]`), this morning. The worktree's src/backend/encode.cpp
is edg4 (check: `git diff --stat refs/tmp/e1e2e-edg4 -- src/backend` is empty; if it is not, stop and say
so). Three audit rounds found no wrong program that verifies. One message defect is yours.

TASK 11: A MESSAGE DEFECT IN THE ENCODER (audit round A3, finding 4; build/m4.5e1e2e/auditor-report-A3.md;
the il-analyst's diagnosis by reading is build/m4.5e1e2e/il-analyst-report-8.md, section 3). An access IN
CODE through a matrix-row parameter loses one `[0]` from its place text when the second or third index is
the literal 0: `a[i][0][0] = 4;` prints "writes `a[i][0]`, whose third index may be outside `a[i][0]`";
`a[0][0][l] = 4;` prints "writes `a[0][l]`, whose third index may be outside `a[0][0]`"; `a[0][j][0] = 4;`
prints "writes `a[0][j]`, whose second index may be outside `a[0]`"; also "forms `&a[n][0]`" and "this loop
invariant reads `a[n][0]`". Categories and lines are right; a depth-2 row parameter (`b[i][0]`) and a local
cube (`c[i][0][0]`) print right; contract reads print right. The diagnosis: src/backend/encode.cpp, the
element-address builder (near lines 2176 to 2190 in edg4): for a base that is neither a named local nor a
named array and whose text contains `][`, a literal-0 index copies the base's text and drops the new index,
and otherwise a trailing `[0]` on the base's text is replaced by the new index; the block was written for
two dimensions, where a trailing `[0]` is the front end's folded decay of a row; at three dimensions
through a row parameter that `[0]` is a real index.
 1. Confirm the diagnosis with a gate-open build you already have in the tree (edg4 has the row parameter
    open): the auditor's probe y1/y03_messages.c is in build/m4.5e1e2e/audit-A3/audit-A3/y1/.
 2. Fix it so that the block applies only where the trailing `[0]` IS the front end's folded decay, and
    every real index is printed: the six texts above print `a[i][0][0]`, `a[0][0][l]`, `a[0][j][0]`,
    `&a[n][0][0]` (or whatever the access really is), and the depth-2 and local forms print exactly as
    before.
 3. Proof, in lane `il` (ship a tree = refs/tmp/e1e2e-j3 with src/backend from your fix and src/vir,
    src/viper from refs/tmp/e1e2e-il124; snapshot your encoder as refs/tmp/e1e2e-edg5, src/backend only):
    your Mac compile; scripts/format.sh --check; regen_vpr.py and vprdiff.py against the baseline (the lane
    has a copy from the last proof there, or copy it host-side from lane `base`): EVERY EXISTING PROGRAM'S
    .vpr AND .map IDENTICAL; against j3's regeneration (lane `edg`, build/e1e2e-j3/regen, when
    edg-backend-report-11.md says it exists): name every program whose .vpr or .map differs: only
    three-dimension programs through a row parameter may, and only in message text; if a `.vpr` (not only a
    `.map`) differs, say exactly what; `rejections.py --base build/m4.5e1e2e/s0/rejected-base.txt` as j3's
    record; the probe y03 in both modes with every message quoted; the two controls.
 If the fix is not small or the proof shows any existing program changed, STOP, restore edg4, and report:
 the defect is then listed.
 Report 12 (Write tool, build/m4.5e1e2e/edg-backend-report-12.md), then hand back.

TASK 12 follows on the orchestrator's message: the FINAL joined proof of the session (the encoder, the
lowering il124, the test-mutator's final scripts and tests) with VIR_CASES_MIN set in scripts/check.sh, and
after it the preflight's box steps. Also then: the paragraph for three dimensions in internal/encoding.md
(your predecessor drafted one in build/m4.5e1e2e/edg-backend-report-2.md; it must be brought up to what was
built: record 0064 item 13, "As built in the continuation's fourth session").
