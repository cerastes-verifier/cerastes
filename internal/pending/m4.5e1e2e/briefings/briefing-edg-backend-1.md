[Read build/m4.5e1e2e/briefings/common.txt first: it is the first part of this briefing.]

Your role is edg-backend, the first instance of this session. Yours: src/backend/**, src/driver/**, the build
system, scripts/box_lane.sh, scripts/check.sh (its VIR_CASES_MIN), the five box lanes and the baseline, the
joined build of each step with scripts/regen_vpr.py and scripts/vprdiff.py, internal/encoding.md and the
developer guide's paragraph. Never yours: tests/, scripts/lint_viper.py, src/vir, src/viper. Your lane is
~/cerastes-e1e2/edg. State file: build/m4.5e1e2e/edg-backend-state.md.

Read: the plan's sections 2, 3 and 5 (item 2); internal/handoff.md section 1 ("The box") and section 6 ("The
box from M4.5e1d on"); internal/pending/m4.5e1e2d/README.md.

TASK 1, Step 0 (plan section 5, item 2, on this session's names). build/m4.5e1e2e/box.env exists (the
orchestrator wrote it); scripts/box_lane.sh already refuses to run without its two variables, so it is not
changed.
1. `df -h` on the box first. Ship the base (the worktree's HEAD, cd6ffb4c) to each lane: base, il, edg, work,
   audit, each under a snapshot name never used before (refs/tmp/e1e2e-base-<lane>). In each lane make
   `git status --short` empty by removing only UNTRACKED TREE FILES that the ship left behind (list them in
   your report before you remove them; the ignored build/ directories and everything under build/ stay), then
   rebuild (scripts/bootstrap.sh --build-only, through box_lane.sh build). Time one ship-build-run round trip.
2. The baseline, in lane `base`, before any change to src/: scripts/regen_vpr.py into build/e1e2e-base/regen
   and the VIR self-test's output into build/e1e2e-base/vir (cerastes-vir-selftest writes every case without
   Silicon). Report the counts (programs regenerated, .vpr and .map files, self-test cases). The last session's
   full check had 7,439 lint-clean files and 3,351 self-test cases: say how your counts compare, and if they
   differ, why.
3. Frozen binaries in lane `work`: build/e1e2e-frozen/ (cerastes, cerastes-fe, cerastes-vir-selftest and the
   fe wrapper the tests need), built from the base.
4. Tell the orchestrator the moment the `work` lane is built and its frozen binaries exist: the test-mutator
   is waiting for exactly that.

Report 1 (build/m4.5e1e2e/edg-backend-report-1.md, with the Write tool): the lanes and what each holds, the
untracked files you removed, the round-trip time, the baseline's counts and paths, the frozen directory, the
box's disk and load, and anything that did not run.

After report 1 you will get the encoder's task for three dimensions. Do not start it before you are told: the
record's text for depth 3 is written first.
