# edg-backend-fc report 2: the full check is GREEN; box cleaned

## (1) Result
Lane head `git rev-parse HEAD` = a76eb7c4f78b48189653770013306b6dfb36fc7f (= a76eb7c4, confirmed). Exit file read `0` (written 06:19:40 box local = 05:19:40 UTC).
Start 02:40:50 UTC (container/exec), end 05:19:40 UTC (log/exit mtime): about 2 h 39 min. No FAIL, ERROR, TIMEOUT or Traceback line anywhere in the log (grep over all 32573 lines); no test failed. Zero failures with exit 0.

Verbatim summary lines (log `~/cerastes-e1e2/base/build/m46s3-check.log`, kept, 2109990 bytes):
- `EDG tree: fork third_party/edg @ f6ef17b2 (gitlink, clean)` / `vlibc tree: third_party/vlibc @ 3e4d20f8 (gitlink, clean)`
- lint: `format.sh: 130 files conform`; `check_paths.py: 134493 paths checked (115357 in submodules), none that Windows or a case-insensitive file system refuses`; `9909 of 9909 headers ok, 0 orphan golden files, 1 skipped`; `check_doc_examples: OK: 29 pages, 549 source blocks, 550 example includes, 496 examples, 0 problems`; `mutate: 376 tests, 12897 mutants generated, 860 reviewed equivalents, 1438 in the safe-direction bucket if they survive (8 more files named by the list were generated too)`
- `edg configuration: ok`; `edg options: 386 options match .../cmd_line.c`; `check_vlibc_headers.sh: 9 compilations of vlibc's headers and src/string.c as non-system files: no diagnostics`
- harness self-test: `Ran 45 tests ... OK`, `Ran 33 tests ... OK` (plus OK (skipped=1), OK (skipped=1), OK (skipped=5) suites)
- tests (long tier on, one tier line): `27933 passed, 0 failed, 12 skipped, native-ok runs: clang 5420, GCC 5420` (skips include tests/differential/verifast and the macOS-only tests)
- `lint_viper: 11322 files clean (run 20261217T032414Z-b81fa77a)`
- `cerastes-vir-selftest: 4487 lowering cases written to build/vir-selftest, 1205 rejection cases checked, 0 problems`; `4487 passed, 0 failed, 0 skipped`; `lint_viper: 4487 files clean`
- token table: `Ran 1 test in 30.326s` / `OK`
- `walker_oracle: 136 goldens, 1924 facts checked, 0 failed; unverifiable by il_display: ...; 10.8s`
- docs: `check_doc_examples --html: OK: 30 html files, 549 code blocks in a cerastes language, 0 problems`
- final: `check.sh: all green` and `check.sh: long tier: ran (CERASTES_LONG=1)`

## (2) Box cleanup (clang4.cpp.al)
- Zombies before: 0 box-wide, 0 of user matt, none under our container. `df -h ~` before: 874G, 470G used, 360G free (57%).
- `docker rm -f m4.6-s3-check` done. Its processes before removal were only docker-init and `sleep infinity` (the check had finished). No java/Silicon, z3, cerastes, run_tests.py, nohup, check.sh or docker exec process of user matt remained (counts 0 after). Other people's drone-* and containers untouched.
- Deleted: bundle `~/cerastes-e1e2/m4.6-s3.bundle` (box) and local `build/m4.6/s3/m4.6-s3.bundle`; lane ref `refs/tmp/m4.6-s3` (git for-each-ref refs/tmp now empty). Lane scratch deleted: build/vir-selftest (103M), build/vpr (479M), build/vpr.lock, build/m4.5d1, build/m46s3-boot.log, build/m46s3-check.exit. Left: the lane `~/cerastes-e1e2/base` (now detached at a76eb7c4, was f6d265da), its standing build (build/cerastes, cmake, edg, cerastes-fe, doc, etc.), and the check log `~/cerastes-e1e2/base/build/m46s3-check.log`.
- After: zombies 0 (0 of matt); `df -h ~` 874G, 469G used, 361G free (57%); docker ps -a filtered to `m4.6|s3-check`: none; `~/cerastes-e1e2` holds only `base`. No step was denied.
