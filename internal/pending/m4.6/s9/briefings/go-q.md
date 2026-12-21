# go-q (14:12Z 12-21): build question 668's fix from its own cut, on HEAD

The cut: `refs/tmp/m4.6-s9-qa` (`63029ae8`), on HEAD `e27bfed6`: question 668's lowering (`src/vir/lower.cpp`), its
self-test cases (`src/viper/selftest_cases74.inc`, registered in `selftest.cpp`), its 100 tests
(`tests/memory/heldgroup_lend_*`, `negative/heldgroup_lend_*`), record 0075 item 9 and 0038 item 9, `memory.adoc`'s
paragraph. Question 663's checker rule is NOT in it (it is in a third fix round).
1. A side worktree `$S/q-wt` at `refs/tmp/m4.6-s9-qa` (base-wt's recipe: `third_party/*`, `build/edg`, `build/tools`
   symlinked to `$W`'s; its own `build/cmake` from `$W`'s `CERASTES_*` settings; not under `$W`'s build lock). Build
   `cerastes cerastes-fe cerastes-vir-selftest`; freeze into `$S/frozen/q/` (SHA256SUMS, README last); `q-wt/build/env.sh`
   pointing at the frozen binaries (as base-wt's).
2. From `q-wt`: the VIR self-test into `$S/proof-q/st` (0 problems; 4701 + 47 = 4748 lowering cases expected); the
   regeneration without Silicon (`regen_vpr.py --cerastes $S/frozen/q/cerastes -j 3`) into `$S/proof-q/vpr`, compared
   with `$S/base/vpr` by `scripts/vprdiff.py`: **pre-registered: zero differences in existing files**; the 100 new
   tests' entries (200) only in new; anything else a STOP.
3. `rejections.py` with q against base: pre-registered identical (668 changes no refusal); `scripts/format.sh --check`
   and `run_tests.py --check-headers` from `q-wt`.
Share: 4 runs. Report 4 to `$S/edg-backend-base-report-4.md`. Keep `q-wt` until I remove it.
