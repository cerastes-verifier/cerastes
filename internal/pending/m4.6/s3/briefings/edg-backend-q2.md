# edg-backend-q2, M4.6 session 3: the exact build of the 597 lift's final source (snapshot q2) and its proofs

Read first: `build/m4.6/s3/briefings/common.md`; the proof report of the first build,
`build/m4.6/s3/edg-backend-report-3.md` (its commands: probes, `regen_vpr.py`, `vprdiff.py`, `rejections.py`,
`rejtexts.py`); `build/m4.6/s3/frozen/q/README`. Role name: `edg-backend-q2`. Machine share: builds `-j 8`, then 4
verifier runs (no Silicon).

**Why.** The 597 lift (record 0075 item 14) passed Audit Q; its fixes S2, S3, S6 are in snapshot
`refs/tmp/m4.6-s3-q2` (`492f9feb`). The m4.6 worktree's `build/cmake` now also holds V1's encoder (not part of this
commit), so the commit's binary is built from exactly the snapshot's source in the audit worktree
`build/m4.6/s3/audit-q` (the audit is finished; it is yours now).

1. `git -C build/m4.6/s3/audit-q checkout --detach refs/tmp/m4.6-s3-q2`. Its `third_party/*`, `build/edg`,
   `build/tools` are symlinks to the m4.6 worktree's (the pinned vlibc `1636715`; do not change them). Configure its
   `build/cmake` with the cache values of the m4.6 worktree's `build/cmake/CMakeCache.txt` (paths re-pointed at
   `audit-q`; `CERASTES_VLIBC_DIR` = `audit-q/third_party/vlibc`), the way the vlibc-owner configured
   `.claude/worktrees/m4.6-vlibc` (`build/m4.6/s3/vlibc-owner-state.md` step 3), and build under `flock
   build/m4.6/build.lock` (`-j 8`). Replace the frozen q binaries in `audit-q/build/` with the new ones only after
   the build (copy, keeping `build/env.sh` and `build/cerastes-fe.sh` working).
2. Freeze to `build/m4.6/s3/frozen/q2/` (three binaries, a fixed `cerastes-fe.sh`, README with sha256 written last,
   saying it is built from `refs/tmp/m4.6-s3-q2`).
3. On frozen/q2: the VIR self-test into `build/m4.6/s3/q2/selftest` (expected 4487 lowering + 1205 rejection cases, 0
   problems; every file of `build/m4.6/s3/q/selftest` byte-identical, the 4 new `negq_*` files listed);
   `regen_vpr.py` over the m4.6 worktree's tests (the regeneration reads the tests from the tree you point it at: use
   the m4.6 worktree's `tests/` so the test-mutator's latest fixes are included, and say how) into
   `build/m4.6/s3/q2/vpr`, `vprdiff.py` against `build/m4.6/s3/base/vpr` (11073 identical) and against
   `build/m4.6/s3/q/vpr` (list every difference: expected only test files edited since); `scripts/format.sh --check`
   in `audit-q`; your probe set `build/m4.6/s3/edg-backend/runprobes.sh` against `out-q/` (identical).
4. `rejections.py` and `rejtexts.py` on frozen/q2 against the base **only when the orchestrator says** (the
   test-mutator is fixing `forall_not_reject_trusted.c`, which stopped `rejections.py` last time).
Write `build/m4.6/s3/edg-backend-q2-report-1.md` and hand back after 3 (then 4 when told). Do not run `run_tests.py`.
