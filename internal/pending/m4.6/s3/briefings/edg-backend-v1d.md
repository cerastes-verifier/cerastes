# edg-backend-v1d, M4.6 session 3: the exact build of V1's commit source (snapshot v1d) and V1's proofs

Read first: `build/m4.6/s3/briefings/common.md`; `build/m4.6/s3/briefings/edg-backend-q2.md` and its reports
`build/m4.6/s3/edg-backend-q2-report-1.md` (the same procedure, for the 597 lift: building a snapshot in an audit
worktree, the freeze, the `cerastes-fe.sh` include-path pitfall it found and fixed); V1's reports
`build/m4.6/s3/edg-backend-v1b-report-1.md`, `edg-backend-v1c-report-1.md`. Role name: `edg-backend-v1d`. Machine
share: builds `-j 8`, then 4 verifier runs (no Silicon).

**Why.** V1 (record 0075 items 12 to 14) with Audit V1's fix round is snapshot `refs/tmp/m4.6-s3-v1d` (`e9ff4cea`: the
597 lift's final source `refs/tmp/m4.6-s3-q3` + V1's `encode.cpp`, `diagnostics.def`, docs, the vlibc scripts, the
library fixtures, V1's tests, the new `trusted_contracts.txt`, the vlibc gitlink `3e4d20f`). The m4.6 worktree's tree
now also holds V2 (item 15) in progress, so V1's commit binary is built from exactly this snapshot in the audit
worktree `build/m4.6/s3/audit-v1` (its audit is finished; it is yours now). Its `third_party/vlibc` is a symlink to the
vlibc clone `/home/mborland/Documents/cerastes/vlibc`, whose working tree is at `3e4d20f` = the gitlink.

1. `git -C build/m4.6/s3/audit-v1 checkout --detach refs/tmp/m4.6-s3-v1d`; configure its `build/cmake` (as
   edg-backend-q2 did for audit-q, `CERASTES_VLIBC_DIR` = `audit-v1/third_party/vlibc`, the clone) and build under the
   flock; freeze to `build/m4.6/s3/frozen/v1d/` (README written last, naming the snapshot; the fe wrapper with
   `audit-v1/include`).
2. On frozen/v1d: the VIR self-test into `build/m4.6/s3/v1d/selftest` (byte-identical to `q3/selftest`, which
   edg-backend-q2 is writing now; if it is not there yet, compare with `q2/selftest` and the three changed cases);
   `regen_vpr.py` over the m4.6 worktree's tests into `build/m4.6/s3/v1d/vpr` (the regeneration must use the
   v1d binary with the clone as vlibc: say how), `vprdiff.py` against `build/m4.6/s3/base/vpr` (11073 identical) and
   against `build/m4.6/s3/q2/vpr` (list every difference; the `tests/vlibc/string_*` files are new); and against the
   V1 regeneration on `frozen/v1-vlibc` if one exists (`build/m4.6/s3/edg-backend-v1b/` or the auditor's
   `build/m4.6/s3/auditor-v1/out/`): every `tests/vlibc` file V1's runs used must be byte-identical, so their verdicts
   carry over; `rejections.py` and `rejtexts.py` against the base (expected: the base plus the new pins; every common
   file identical after the include-path prefix is normalised); the library fixture class
   (`python3 scripts/test_run_tests.py LibraryFixtureTests`, from audit-v1 with its env) and the vlibc scripts' tests
   (`python3 scripts/test_vlibc_contracts.py`, `scripts/check_vlibc_headers.sh`); `scripts/format.sh --check`.
3. Report `build/m4.6/s3/edg-backend-v1d-report-1.md` and hand back. Do not run `run_tests.py`. Never pass `--help` to
   `cerastes-vir-selftest`.
