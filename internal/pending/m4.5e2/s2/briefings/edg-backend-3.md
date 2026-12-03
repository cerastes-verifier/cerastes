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
