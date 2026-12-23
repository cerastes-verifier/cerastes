# edg-backend-base (M4.6 session 10): the baseline at the branch tip, then the proofs of the commit

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s10`). Role `edg-backend-base`: report
`$S/edg-backend-base-report-<k>.md`, state `$S/edg-backend-base-state.md`, scratch `$S/edg-backend-base/`. **Machine
share: 3 verifier runs; builds `-j 6`.** You edit nothing under `$W/src`, `$W/tests`, `$W/scripts`, `$W/internal`,
`$W/doc`.

**Why.** This session's one item (question 667: a new last-gate refusal, `config_macro_read`, in `src/backend`) is
proved against the branch tip `6e27aaf7`. Other agents start editing `src/` and `tests/` in the session worktree soon,
so the baseline is built from a side worktree of the tip. Session 9's recipe worked as written: its briefing
`internal/pending/m4.6/s9/briefings/edg-backend-base.md` and its report
`internal/pending/m4.6/s9/reports/edg-backend-base-report-1.md` (read both first; replace `s9` by `s10` and `e27bfed6`
by `6e27aaf7`).

1. **The side worktree** `$S/base-wt`: `git -C $W worktree add --detach $S/base-wt 6e27aaf7`; symlink its
   `third_party/*` and `build/edg`, `build/tools` to `$W`'s; its own `build/cmake` from `$W/build/cmake/CMakeCache.txt`'s
   `CERASTES_*` settings with its own output paths. Build `cerastes cerastes-fe cerastes-vir-selftest` (a separate
   build directory: not under `$W`'s build lock). Freeze into `$S/frozen/base/` with SHA256SUMS and a README (write the
   README last: it is the "ready" signal; other agents wait on it). `base-wt/build/env.sh` and the `base-wt/build/*`
   symlinks as session 9 made them. Keep `base-wt` until the orchestrator removes it.
2. **Base outputs** into `$S/base/`, every script run from `base-wt` (the tip's scripts, so the lint here is the base
   lint):
   - the VIR self-test (`st/`, 0 problems expected; session 9's close: 4,802 lowering and 1,418 rejection cases:
     report today's counts) and its lint (`CERASTES_JOBS=1 python3 scripts/lint_viper.py st/*.vpr`, 0 refused);
   - the regeneration of every test (`vpr/`, `scripts/regen_vpr.py --cerastes $S/frozen/base/cerastes -j 3`) and the
     corpus lint over it (0 refused expected);
   - `scripts/rejections.py` (`rejections.txt`) and the raw outputs for `internal/pending/m4.5f5/s4/tools/rejtexts.py`
     (`rej-out/`).
   - the driver's own self-test, if the binary has one (`cerastes --selftest` or as `src/driver/selftest.cpp` says):
     its output into `base/driver-selftest.log` (this item adds cases there).
   Write `$S/base/DONE` when all are in, with their counts and times. Write report 1 and hand back; the orchestrator
   resumes you for the proofs of the commit (pre-registered outcomes are given then).
