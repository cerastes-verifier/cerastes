[the common block: build/m4.5e2/briefings/common.md, sent verbatim above this]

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
