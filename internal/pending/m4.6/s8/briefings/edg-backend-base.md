# edg-backend-base (M4.6 session 8): the baseline at the branch tip, then the proofs of each commit

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s8`). Role `edg-backend-base`: report
`$S/edg-backend-base-report-<k>.md`, state `$S/edg-backend-base-state.md`, scratch `$S/edg-backend-base/`. **Machine
share: 3 verifier runs; builds `-j 6`.** You edit nothing under `$W/src`, `$W/tests`, `$W/scripts`, `$W/internal`,
`$W/doc`.

**Why.** Every proof of this session compares against the branch tip `07708f61`. Other agents start editing `src/`,
`tests/` and `scripts/` in the session worktree soon, so the baseline is built from a side worktree of the tip
(session 7's recipe: `internal/pending/m4.6/s7/m/briefings/edg-backend-base.md`; session 6's with more detail:
`internal/pending/m4.6/s6/briefings/edg-backend-base.md`; read both before you start). A background `run_tests.py`
of the orchestrator's (8 Silicon workers, over `$S/selftest-tip`) is running until about 02:15Z: until it ends, run
nothing that starts Silicon; the build and the no-Silicon steps are fine.

1. **The side worktree** `$S/base-wt`: `git -C $W worktree add --detach $S/base-wt 07708f61`; symlink its
   `third_party/*` and `build/edg`, `build/tools` (and whatever else `build/env.sh` names that is not built by CMake)
   to `$W`'s; configure its own `build/cmake` from `$W/build/cmake/CMakeCache.txt`'s `CERASTES_*` settings with its own
   output paths (`git status` there errors on the symlinked submodules: take diffs against `git show 07708f61:<path>`).
   Build `cerastes cerastes-fe cerastes-vir-selftest` (not under `$W`'s build lock: a separate build directory).
   Freeze into `$S/frozen/base/` with sha256 and a README (write the README last: it is the "ready" signal). The
   binaries compile the worktree's `include/` path in: keep `base-wt` until the orchestrator removes it.
2. **Base outputs** into `$S/base/`, every script run from `base-wt` (the tip's scripts, so the lint here is the base
   lint, the oracle of every lint proof and audit this session):
   - the VIR self-test (`st/`, 0 problems expected; 4701 lowering cases and 1323 rejection cases at the tip) and its
     lint (`CERASTES_JOBS=1 python3 scripts/lint_viper.py st/*.vpr`, 0 refused expected);
   - the regeneration of every test (`vpr/`, `scripts/regen_vpr.py --cerastes $S/frozen/base/cerastes -j 3`) and the
     corpus lint over it (0 refused expected);
   - `scripts/rejections.py` (`rejections.txt`) and the raw outputs for `internal/pending/m4.5f5/s4/tools/rejtexts.py`
     (`rej-out/`).
   Write `$S/base/DONE` when all three are in, with their counts and times. Report 1 and hand back; the orchestrator
   resumes you for the proofs of each commit (pre-registered outcomes are given then).
