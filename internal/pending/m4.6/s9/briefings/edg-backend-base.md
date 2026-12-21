# edg-backend-base (M4.6 session 9): the baseline at the branch tip, then the proofs of each commit

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s9`). Role `edg-backend-base`: report
`$S/edg-backend-base-report-<k>.md`, state `$S/edg-backend-base-state.md`, scratch `$S/edg-backend-base/`. **Machine
share: 3 verifier runs; builds `-j 6`.** You edit nothing under `$W/src`, `$W/tests`, `$W/scripts`, `$W/internal`,
`$W/doc`.

**Why.** Every proof of this session (two items: question 663's rule in `src/vir/check.cpp`, question 668's fix in the
lowering) compares against the branch tip `e27bfed6`. Other agents start editing `src/` and `tests/` in the session
worktree soon, so the baseline is built from a side worktree of the tip. Session 8's recipe, which worked as written:
`internal/pending/m4.6/s8/briefings/edg-backend-base.md` and its report
`internal/pending/m4.6/s8/reports/edg-backend-base-report-1.md` (read both first; replace `s8` by `s9` and `07708f61`
by `e27bfed6`).

1. **The side worktree** `$S/base-wt`: `git -C $W worktree add --detach $S/base-wt e27bfed6`; symlink its
   `third_party/*` and `build/edg`, `build/tools` to `$W`'s; its own `build/cmake` from `$W/build/cmake/CMakeCache.txt`'s
   `CERASTES_*` settings with its own output paths. Build `cerastes cerastes-fe cerastes-vir-selftest` (a separate
   build directory: not under `$W`'s build lock). Freeze into `$S/frozen/base/` with SHA256SUMS and a README (write the
   README last: it is the "ready" signal; other agents wait on it). `base-wt/build/env.sh` and the `base-wt/build/*`
   symlinks as session 8 made them. Keep `base-wt` until the orchestrator removes it.
2. **Base outputs** into `$S/base/`, every script run from `base-wt` (the tip's scripts, so the lint here is the base
   lint, the oracle of every lint proof and audit this session):
   - the VIR self-test (`st/`, 0 problems expected; 4701 lowering cases and 1323 rejection cases at session 8's start:
     report today's counts) and its lint (`CERASTES_JOBS=1 python3 scripts/lint_viper.py st/*.vpr`, 0 refused);
   - the regeneration of every test (`vpr/`, `scripts/regen_vpr.py --cerastes $S/frozen/base/cerastes -j 3`) and the
     corpus lint over it (0 refused expected);
   - `scripts/rejections.py` (`rejections.txt`) and the raw outputs for `internal/pending/m4.5f5/s4/tools/rejtexts.py`
     (`rej-out/`).
   Write `$S/base/DONE` when all three are in, with their counts and times. Write report 1 and hand back; the
   orchestrator resumes you for the proofs of each commit (pre-registered outcomes are given then).
