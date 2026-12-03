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
