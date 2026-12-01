# edg-backend report 13 (third instance): Task 12, the final joined proof on j6, the preflight, the tm-h7 addendum

**GREEN.** Parts A and B and the addendum all pass, with one cut that the orchestrator ordered:
- **Step 12:** I did NOT complete check.sh's own invocation over all 3,631 self-test cases. I started it exactly as check.sh does (`run_tests.py --pr-base= --expect-passed 3631 build/vir-selftest`). The orchestrator told me to cut it after about 23 minutes (1,375 s) of wall time, and I killed it. Up to that moment the harness log held 2,008 PASS lines and 0 FAIL lines, with no other kind of line. That is partial evidence, not a pass.
- **Step 12':** I ran the session's cases only. The `e1e2f_*` files of the self-test output were copied (280 cases, 560 files) into build/e1e2e-j6/f-cases and run through `run_tests.py --expect-passed 280`: **280 passed, 0 failed, 0 skipped**, 139 s wall.
- **Load:** box load average was 201.6 at the start of 12' and 226.9 at its end (about 240 to 255 at 08:55 UTC while the full run was going). The times are upper bounds.
- **Final lane state:** lane `edg` is at refs/tmp/e1e2e-tm-h7 (05fd93fd80), built (`build edg --fast`: "no work to do"), `git status --short` empty, nothing running. I restarted container cerastes-e1e2-edg after the kill and checked with `ps` that no silicon, z3 or python process was left.

## Table (lane edg; j6 = 8017165cf3 until step 14, then tm-h7)

| Step | Command | Result | Time |
|---|---|---|---|
| 1 | `git diff --stat j6 edg5 -- src/backend`; `git diff --stat j6 il124 -- src/vir src/viper` | both empty | |
| 2 | `box_lane.sh ship edg refs/tmp/e1e2e-j6`; `git status --short`; `box_lane.sh build edg` (bootstrap --build-only) | status empty; build OK | build 46 s |
| 3 | `regen_vpr.py --out build/e1e2e-j6/regen -j 32`; `vprdiff.py build/e1e2e-j1/base/regen` vs regen | 7631 expected, 7631 written, 0 missing; **7439 identical, 0 differences**, 0 unexpected; 192 new programs | regen 33 s |
| 4 | `build/cerastes-vir-selftest build/e1e2e-j6/vir`; file lists and `cmp` against `build/e1e2e-j1/base/vir` | **3631 lowering / 586 rejection / 0 problems**; base 6702 files, new 7262 files; base-only none, base-differ none (all 6702 byte-identical; 560 new files = 280 new cases x 2) | 12 s |
| 5 | `rejections.py --base build/e1e2e-j1/rejected-base.txt` (byte-identical to build/m4.5e1e2e/s0/rejected-base.txt, 4039 lines) | 2720 runs, 4114 lines, **0 MISMATCH**. Differences from the base are exactly the expected ones: 5 `array_rows_param_depth3_reject_*` pins, `matrix_depth3_member_whole_values_reject`, the 4 cube pins (`matrix_depth3_reject_address`, `_reject_null_test`, `_return_local_address`, `_sequencing_same_cell`), the question 395 files (`matrix_row_truth_const.cpp` and `_c.c` changed; `matrix_row_truth_const_assert_c_linux.c` and `_assert_linux.cpp` added; the two `_macos` files are "runs on macos only: not run here"), and `matrix_reject_slice4_staging.c` removed (both modes). Nothing else. | 14 s |
| 6 | `scripts/format.sh --check` | 95 files conform | 6 s |
| 7 | `python3 -m py_compile scripts/*.py` | rc 0 | 1 s |
| 8 | `run_tests.py --check-headers` | 6818 of 6818 headers ok, 0 orphan golden files, 1 skipped | 11 s |
| 9 | `mutate.py --validate` | 374 tests, 12864 mutants generated, 860 reviewed equivalents, rc 0 | 5 s |
| 10 | `CERASTES_REQUIRE_E2E=1` `test_run_tests.py` | Ran 1287 tests, OK (skipped=1) | 1005 s (box load high) |
| 10 | `test_walker_oracle.py` | Ran 79, OK (expected failures=1) | 19 s |
| 10 | `test_lint_viper.py` (on j6) | Ran 1446, OK | 124 s |
| 10 | `test_mutate.py` | Ran 299, OK | 16 s |
| 10 | `test_vlibc_contracts.py` | Ran 141, OK (skipped=4) | 0 s |
| 10 | `test_object_identity.py` | Ran 45, OK | 7 s |
| 11 | `lint_viper.py build/e1e2e-j6/regen` | 7631 files clean | 247 s |
| 11 | `lint_viper.py build/e1e2e-j6/vir/*.vpr` | 3631 files clean | 84 s |
| 12 | check.sh's `rm -rf`/`mkdir build/vir-selftest`, self-test, count parse and compare with `VIR_CASES_MIN=3631` (3631 >= 3631, OK), then `run_tests.py --pr-base= --expect-passed 3631 build/vir-selftest` | self-test 14 s, count OK. Harness **killed at the orchestrator's order after 1375 s** (rc 143): 2,008 PASS, 0 FAIL, not complete. The lint of `build/vir-selftest/*.vpr` after it was therefore not run in this form (step 11's lint of the same Viper is the substitute). | killed |
| 12' | `run_tests.py --pr-base= --expect-passed 280 build/e1e2e-j6/f-cases` (the 280 `e1e2f_*` cases) | **280 passed, 0 failed, 0 skipped** | 139 s |
| 13 | the steps check.sh runs between the self-test and the end, other than the full test run: `edg_tree.py check`; `vlibc_tree.py check`; `bash -n` and `shellcheck scripts/*.sh`; `vlibc_contracts.py check`; `check_edg_config.sh`; `check_edg_options.sh`; `check_vlibc_headers.sh`; `walker_oracle.py` | all rc 0: edg tree (fork f0ed5525, clean); vlibc tree (6e41fbee, clean); shellcheck clean; vlibc contracts check clean; edg configuration ok; 386 edg options match; vlibc headers: 4 compilations, no diagnostics; walker_oracle: 136 goldens, 1924 facts checked, 0 failed | each at most 19 s |
| 14 | `git diff --stat j6 tm-h7` | exactly `scripts/lint_viper.py | 1 +` and `scripts/test_lint_viper.py | 38 +`: 39 insertions | |
| 15 | ship refs/tmp/e1e2e-tm-h7 to lane edg; `build edg --fast`; `git status --short`; `git diff --stat j6 HEAD -- src` | "ninja: no work to do"; status empty; src diff empty; the lane's whole diff against j6 is the same two files | build 1 s |
| 16 | `py_compile scripts/lint_viper.py scripts/test_lint_viper.py` | rc 0 | 1 s |
| 16 | `test_lint_viper.py` (on tm-h7) | **Ran 1448 tests, OK** | 132 s |
| 16 | `lint_viper.py build/e1e2e-j6/regen` | 7631 files clean | 254 s |
| 16 | `lint_viper.py build/e1e2e-j6/vir/*.vpr` | 3631 files clean | 88 s |
| 16 | `scripts/format.sh --check` (extra) | 95 files conform | 6 s |

## Failures
None. The only incomplete item is step 12 (see the top): cut by order, with 2,008 passes and 0 failures before the cut.

## What did not run
- The remaining 1,623 or so self-test cases of the full-harness invocation (step 12). All of them are older cases whose Viper is byte-identical to the baseline (step 4), and the full check runs all 3,631.
- check.sh's `lint_viper.py build/vir-selftest/*.vpr` as written. The same Viper was linted from build/e1e2e-j6/vir (3631 files clean, steps 11 and 16).
- The full test run (`run_tests.py` over tests/), `build_docs.sh` and `check_doc_examples.py`. These are not mine: the full check and the orchestrator run them.
- `edg_tree.py describe --verify-build` and `vlibc_tree.py describe` (the last lines of check.sh) were not run. `check` was run for both.
- test_run_tests skipped 1 test and test_vlibc_contracts skipped 4. They are reported as skipped by the tools, with CERASTES_REQUIRE_E2E=1 set.

## Files and state
- The scripts I wrote are in build/m4.5e1e2e/ (j6runA2.sh, j6runB1.sh, j6runS.sh, j6runT.sh, j6runF.sh, j6runL.sh). Logs are in the lane under build/e1e2e-j6/ (A-, B-, S-, F-, L- prefixes) and copied for A, B1, S, F and L to build/m4.5e1e2e/j6/.
- Worktree files I changed in this half: scripts/check.sh (VIR_CASES_MIN=3631), internal/encoding.md and doc/modules/ROOT/pages/dev/soundness.adoc (report 12's addendum, already told). The refs j6 and tm-h7 came from the orchestrator.
- The lane's build/e1e2e-j6/f-cases (280 cases) and build/vir-selftest (3631 cases) remain in the lane's untracked build/ area. Lane `edg` is at tm-h7, clean, nothing running.
