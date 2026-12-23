# edg-backend-base (M4.6 session 11): the baseline at the branch tip, then the proofs of the commit

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s11`). Role `edg-backend-base`: report
`$S/edg-backend-base-report-<k>.md`, state `$S/edg-backend-base-state.md`, scratch `$S/edg-backend-base/`. **Machine
share: 3 verifier runs; builds `-j 6`** (two other sessions use this workstation: check `uptime` and `free -g`, stay within the share). You edit nothing under `$W/src`, `$W/tests`, `$W/scripts`, `$W/internal`,
`$W/doc`.

**Why.** This session's one item (question 679: the source scan refuses the shapes it, or the front end, reads
otherwise than gcc and clang; decision 0074 item 18) is proved against the branch tip `c220ed2e`. Other agents start
editing `src/` and `tests/` in the session worktree soon, so the baseline is built from a side worktree of the tip.
Session 10's recipe worked: `internal/pending/m4.6/s10/reports/edg-backend-base-report-1.md` (read it first; replace
`s10` by `s11` and its tip by `c220ed2e`).

1. **The side worktree** `$S/base-wt`: `git -C $W worktree add --detach $S/base-wt c220ed2e`; symlink its
   `third_party/*` and `build/edg`, `build/tools` to `$W`'s; its own `build/cmake` from `$W/build/cmake/CMakeCache.txt`'s
   `CERASTES_*` settings with its own output paths. Build `cerastes cerastes-fe cerastes-vir-selftest` (a separate
   build directory: not under `$W`'s build lock). Freeze into `$S/frozen/base/` with SHA256SUMS and a README (write the
   README last: it is the "ready" signal; other agents wait on it). `base-wt/build/env.sh` and the `base-wt/build/*`
   symlinks as session 9 made them. Keep `base-wt` until the orchestrator removes it.
2. **Base outputs** into `$S/base/`, every script run from `base-wt` (the tip's scripts, so the lint here is the base
   lint):
   - the VIR self-test (`st/`, 0 problems expected; session 10's close: 4,802 lowering and 1,418 rejection cases:
     report today's counts); no lint of it (this session's diff can emit no other Viper; the full check lints);
   - the regeneration of every test (`vpr/`, `scripts/regen_vpr.py --cerastes $S/frozen/base/cerastes -j 3`); no
     corpus lint;
   - `scripts/rejections.py` (`rejections.txt`) and the raw outputs for `internal/pending/m4.5f5/s4/tools/rejtexts.py`
     (`rej-out/`).
   - the driver's own self-test, if the binary has one (`cerastes --selftest` or as `src/driver/selftest.cpp` says):
     its output into `base/driver-selftest.log` (this item adds cases there).
   Write `$S/base/DONE` when all are in, with their counts and times. Write report 1 and hand back; the orchestrator
   resumes you for the proofs of the commit (pre-registered outcomes are given then).

**Order:** the binaries and `frozen/base/README` first (others wait on them), then `rejections.py` and the raw outputs,
then the regeneration. Hand back when `base/DONE` is written.
