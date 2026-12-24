# edg-backend report 4 (S12 session 1): base2 = main a2c6abbe, 18:40Z. No finding. (S = W/build/s12/s1)
- Built in `S/base2-wt`: own `third_party/edg` at `76cfd06573` and own `build/edg`; silicon, silver, vlibc (pins unchanged) linked to W's;
  `bootstrap.sh --build-only` rc 0; `S/frozen/base2/` (SHA256SUMS, README). W's `build/` binaries and `third_party/` not rebuilt or moved [R].
- `S/base2/`: self-test 4890 + 1418 cases, 0 problems, lint 4890 clean; regen 13122/13122; rejections 5087 runs, 7252 lines.
- Against `S/base/` [R]: self-test identical (9780 files). Viper: 22 `.vpr` + 22 maps differ, exactly the 11 tests of 747's list; none removed;
  36 new `.vpr` for 19 of M5b's 32 added test files (the other 13 are rejection tests).
- Rejections [R]: 0 lines removed or changed, 31 added; 5063 old raw outputs identical, 24 added; all additions are those 13 tests.
- V-1 again [R]: `S/v2-list.txt` (113), `S/v2-selftest.txt` (37), identical to `v-list.txt` and `v-selftest.txt`.
- **Corpus lint still running** (pid 47160, ours, about 21 min from 18:38Z): `S/base2/vpr-lint.log`; `steps.txt` gets `vpr-lint rc=..`, then
  `baseline-finished`. If my hand-back ended it (no such line, no process): from `S/base2-wt`,
  `CERASTES_JOBS=1 python3 scripts/lint_viper.py S/base2/vpr`.
- For Merge M: a new side tree needs its own `third_party/edg` and `build/edg`; `S/base-wt` still links to W's, which the merge moves.
