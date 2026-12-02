# edg-backend report 1: Step 0 (box.env, box_lane.sh, lanes, baseline, frozen binaries)

2026-12-01, 16:30 to 16:50 UTC. Base 8ae0d0f2 (tree of local main). Nothing committed. Everything below was run unless marked "not run".

## Verdict
Step 0 is complete: box.env and box_lane.sh with the job counts and `quota`; the six lanes exist; the base is shipped and built in base, edg, work, audit (and
lint's binaries are the base's); the baseline is in `base`; the frozen binaries are in `work`. Nothing failed. One race to know about (the lint lane, below).

## 1. build/m4.5e1e2f/box.env and scripts/box_lane.sh (I hold both; uncommitted in the worktree)
- box.env: CERASTES_BOX_DIR=cerastes-e1e2, CERASTES_BOX_PREFIX=cerastes-e1e2-, CERASTES_BOX_ENV (its own absolute path), CERASTES_BOX_CAP=24,
  CERASTES_BOX_SUM_LANES="il edg work lint audit", `export CERASTES_BOX_QUOTA=capped`, capped counts CERASTES_BOX_JOBS_<LANE> and the window's
  CERASTES_BOX_WINDOW_JOBS_<LANE> (32 each).
- Job counts, capped table in force (16:40 UTC): base 4 (Step 0 only; not in the sum: it is audit's 4 lent, the orchestrator's rule), il 4, edg 4, work 6,
  lint 6, audit 4 (il+edg+work+lint+audit = 24). Window table: 32 each.
- box_lane.sh now: every `run`/`build`/`setup` runs the lane command with `docker exec -e CERASTES_JOBS=<n> -e CERASTES_BUILD_JOBS=<n>` and `build --fast` gives ninja
  `-j<n>`; scripts/bootstrap.sh honours CERASTES_BUILD_JOBS as the -j of its two ninja builds (unset: unchanged). Under `capped` every command re-checks that the
  capped counts of CERASTES_BOX_SUM_LANES add up to <= CERASTES_BOX_CAP (a hole found and fixed by the self-test: a `die` inside a nested `$(...)` of a command
  substitution does not stop the outer one without `|| exit $?`); under `window` a command outside 21:00-05:00 UTC is refused. `run` refuses a command line that
  carries -j N, -jN, --jobs N, --jobs=N, CERASTES_JOBS=N or CERASTES_BUILD_JOBS=N above the lane's count, and a bare -j. `quota` shows the table; `quota capped|window`
  rewrites the `export CERASTES_BOX_QUOTA=` line of box.env (and appends to build/m4.5e1e2f/box-quota.log); `quota window` is refused outside the window and `quota capped`
  over the cap. Every later shell call that is sourced from box.env sees the new table.
- Self-test: `bash scripts/box_lane.sh --self-test` prints `ok` (the old cases with the new command lines, plus quota_self_test: per-lane counts, setup, build --fast, nine
  refused -j spellings and four accepted, the sum 25 refused by a command and by `quota capped`, a lane with no count, base outside the sum, the window at 12/21/04/05, a bogus
  quota, `quota`, `quota window` dry and real, `quota capped` real with its log). `shellcheck scripts/box_lane.sh scripts/bootstrap.sh`: clean. The line
  `bash scripts/box_lane.sh --self-test` is not yet in scripts/check.sh (the plan says edg-backend adds the lines for the two new lint self-tests; that waits for them; box_lane's own
  self-test was not in check.sh before either; tell me if you want it added).

## 2. Lanes (box: `df -h /` 874G, 680G used, 150G free, 82% at 16:45 UTC; was 166G free at the start; the lint lane's copy is 15G; load 3.5)
| Lane | HEAD | status | Built | Notes |
|---|---|---|---|---|
| base | 8ae0d0f275 | clean | yes (48 s) | the baseline |
| il | 15ef3b0bc4 | clean | (il-analyst's snapshot; I shipped the base and built it first: 5 s) | the il-analyst has since shipped its own snapshot there |
| edg | 5b10ba899c (refs/tmp/e1e2f-edg01, see report 2) | clean | yes | was at the base, rebuilt 6 s, then edg01 |
| work | 8ae0d0f27 | clean | yes (47 s) | frozen binaries; the test-mutator's lane |
| lint | 132ac470d (the lint-owner's snapshot e1e2f-lint02) | clean | binaries are the base's | see the race below; container created by me |
| audit | 8ae0d0f275 | clean | yes (6 s) | |
sha256 of build/cerastes, cerastes-fe, cerastes-vir-selftest (first 8 hex): base, edg-before-edg01, work, lint, audit all 09f6eb5f / 6afd1549 / f801dc75 (il differs: its own snapshot). The earlier sessions' build/e1e2e-*
directories were not touched. Untracked files removed: none.
- **The lint lane and a race.** ~/cerastes-e1e2/lint was made by a `cp -a work lint` while my own `box_lane.sh setup lint` was copying the same way at the same time
  (the lint-owner evidently ran setup too): my run printed "cannot create directory ... File exists" and stopped before creating the container. Both copies are of the same
  source (work at the base plus build/e1e2f-frozen), both finished, and `git status --short` in lint is empty, but a file written by both at once is the one risk: I did not
  re-copy. I then ran `setup lint` again, which only made the container `cerastes-e1e2-lint` (CERASTES_JOBS=6 baked, overridden per command anyway). I did NOT ship the base to lint (the lint-owner's
  snapshot lint02 is there) and did not build there.

## 3. Round trip and baseline (lane base, 4 jobs, `scripts/box_lane.sh run base ...`)
- One ship-build-run round trip (lane base): ship bundle 0 s + copy 5 s + fetch 3 s, build 48 s, then `regen_vpr.py ... -j 4` 97 s, i.e. about 2.5 minutes. Lane work: ship 8 s, build 47 s, smoke test of
  the frozen driver (`add_through_pointer.c`, verified) 7 s. Box load 1.6 to 4.9.
- Baseline: `~/cerastes-e1e2/base/build/e1e2f-base/regen` : **7631 programs expected, 7631 written, 0 missing** (84 s at -j 4; 7631 `.vpr` + 7631 `.map`; run id 20261201T164035Z-353f932b).
  `~/cerastes-e1e2/base/build/e1e2f-base/vir` : **3631 lowering cases written (3631 `.vpr` + 3631 `.map`), 586 rejection cases checked, 0 problems** (14 s). VIR_CASES_MIN is 3631: equal.
  Not run: the lint over the baseline (the lint-owner's reference run).
- Frozen binaries: `~/cerastes-e1e2/work/build/e1e2f-frozen/{cerastes,cerastes-fe,cerastes-vir-selftest,cerastes-fe.sh}` (container /work/cerastes/build/e1e2f-frozen/): `cp -p` of the work lane's
  build after the base build, and a fe wrapper made like the earlier sessions' (only the directory name differs from build/e1e2e-frozen/cerastes-fe.sh). Ready at 16:41 UTC (message sent then).
- State file: build/m4.5e1e2f/edg-backend-state.md.
