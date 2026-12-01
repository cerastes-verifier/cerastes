[Read build/m4.5e1e2e/briefings/common.txt first: it is the first part of this briefing.]

Your role is edg-backend, the SECOND instance of this session (the first stopped at its context limit). Yours:
src/backend/**, src/driver/**, the build system, scripts/box_lane.sh, scripts/check.sh (its VIR_CASES_MIN),
the five box lanes and the baseline, THE JOINED BUILD of each step with scripts/regen_vpr.py and
scripts/vprdiff.py, internal/encoding.md and the developer guide's paragraph. Never yours: tests/,
scripts/lint_viper.py, src/vir, src/viper. Your own lane is ~/cerastes-e1e2/edg; you are the only one who
builds lane `work`. You continue from build/m4.5e1e2e/edg-backend-state.md (READ IT FIRST) and your
predecessor's reports build/m4.5e1e2e/edg-backend-report-1.md to -4.md (1: the lanes and the baseline; 2 and
3: the encoder's half of three dimensions, snapshot refs/tmp/e1e2e-edg3, the constant kOpenDepth3 FALSE in
the worktree; 4: the first end-to-end probe).

Read also: the plan's section 3 (rules 1, 2 and 5) and section 7 ("Proofs, per part": the joined proof);
record 0064 item 13's bullet "Three dimensions".

TASK 5: THE FIRST INTERIM JOINED PROOF, j1.
The orchestrator composed the joined snapshot refs/tmp/e1e2e-j1 (d9d0ae64) from the agents' refs: the base
cd6ffb4c + src/backend of edg3 WITH kOpenDepth3 TRUE + src/vir and src/viper of the il-analyst's proved
snapshot refs/tmp/e1e2e-il11 (slice 0 and slice 1 shape (i): an automatic local `T c[N][R][C]`) + scripts/
and tests/ of the test-mutator's refs/tmp/e1e2e-tm-b2c (the lint step's items 1 and 2, the cube's lint
rules, question 395's files, the cube's 30 new tests, the staging pin's L20 row lifted) + record 0064. Its
src/ is identical to the audit snapshot's (refs/tmp/e1e2e-a1), which a soundness-auditor is reading in lane
`audit` now: do not touch lane `audit`.
Do this, in lane `work` (the test-mutator is told to keep out of the lane until you report):
1. Check first: `git diff --stat refs/tmp/e1e2e-j1 refs/tmp/e1e2e-edg3 -- src/backend` is the one line of the
   gate; `git diff --stat refs/tmp/e1e2e-j1 refs/tmp/e1e2e-il11 -- src/vir src/viper` is empty. If not, stop.
2. Ship j1 to `work` (the ref's name is already fresh), `git status --short` empty there, build. The lane
   holds build/e1e2e-frozen/, build/e1e2e-lint0/, build/e1e2e-lintcorpus/, build/e1e2e-cube/,
   build/m4.5e1e2e-s0/: leave them all.
3. Neutrality (the plan's rule 1): scripts/regen_vpr.py into build/e1e2e-j1/regen and scripts/vprdiff.py
   against the baseline (lane `base`, build/e1e2e-base/regen; copy what you need host-side): no existing
   program's .vpr or .map may differ or be missing. New programs are expected: the cube's positives and
   twins that reach Viper. List the new ones by name and count.
4. The VIR self-test of the j1 build into build/e1e2e-j1/vir: the count (expected 3,391 lowering and 555
   rejection cases, 0 problems) and a comparison with the baseline's output (lane `base`,
   build/e1e2e-base/vir): every baseline file byte-identical, except the cases the il-analyst's report 2
   lists by name as removed or re-pointed (build/m4.5e1e2e/il-analyst-report-2.md, "OLDER CASES CHANGED, BY
   NAME"); name every file that differs or is missing.
5. scripts/rejections.py with --base build/m4.5e1e2e/s0/rejected-base.txt: the differences must be exactly
   (a) question 395's six files (the test-mutator's report 3 lists the moved rows), (b)
   tests/memory/negative/matrix_reject_slice4_staging.c (L20 has no row now; L25: report exactly what it
   gives, both modes: that row is NOT flipped yet), (c) the new cube pins (matrix_depth3_reject_*.c,
   matrix_depth3_return_local_address.c, matrix_depth3_sequencing_same_cell.c): for each new pin row say
   whether the tag and line are what its header registers. Any other difference: report it, change nothing.
6. scripts/check.sh's VIR_CASES_MIN: do NOT change it in the worktree yet; say in your report what it must
   become at this snapshot (3391 by the il-analyst's count) so the orchestrator sets it at the commit.
7. Tell the orchestrator the moment the lane is built and steps 3 to 5 are done: the test-mutator then runs
   the cube's tests and the lint there, builds held.
Report 5 (Write tool, build/m4.5e1e2e/edg-backend-report-5.md): each step's commands and outputs in short,
every difference found, the lane's state at the end (HEAD, status), what did not run. Keep your state file
current. Then wait: the next joined proof comes when the il-analyst's next slice is proved.
