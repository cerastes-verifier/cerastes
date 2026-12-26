# boxcheck: pre-run of the part `static` on clang4 (NOT the session's full check)
All [R] unless marked [I].

- Commit cb7bdb8383e16c982f7bbf1713a64234a11bb343 (lane not updated, tree clean before and after). Container ci-check.
- Command (docker exec -d): env -u CERASTES_LONG -u CERASTES_TIME_SCALE -u CERASTES_CHECK_KEEP_GOING -u CERASTES_CHECK_BASE CERASTES_CI_PROFILE=ubuntu-26.04 CERASTES_JOBS=48 CERASTES_CHECK_PART=static scripts/check.sh
- Start 2026-12-25T21:15:28Z, end 21:29:38Z (14 min 10 s). Exit status 0.
- Last line: check.sh: part static green (not the full check)
- Load (1-minute) 37 at start, 48 at 21:22, 127 at 21:28 (others' jobs), 73 at 21:30; 219 to 226 GB available; no reset (same boot id); oom-killed false.
- s15-check held only its sleep infinity before the start: no other cerastes check ran.

## Stages (start time, result)
- edg tree 21:15:28: fork third_party/edg @ c8a18a5c, gitlink, clean
- vlibc tree 21:15:29: third_party/vlibc @ 3e4d20f8, gitlink, clean
- build 21:15:29: ok; one warning: "node v22.22.1 found; doc/.node-version asks for 26 (CI uses it)"
- lint 21:15:33: ok; 167 files conform; 151524 paths; 14052 of 14052 headers ok, 0 orphan golden files, 1 skipped (tests/differential/verifast); check_doc_examples 0 problems; mutate 415 tests, 13250 mutants generated, 838 reviewed equivalents; check_parts 14052 test files, 48 long, partition for N in [1..9, 12]
- edg configuration 21:16:29: ok; 387 options match cmd_line.c; check_vlibc_headers 11 compilations, no diagnostics
- harness self-test 21:16:34 to 21:25:20: OK (below)
- tests 21:25:20, viper lint 21:25:20: headings with no output (no test run in this part)
- vir self-test 21:25:20: 5407 lowering cases, 1689 rejection cases, 0 problems
- token table 21:25:49: files expected 16812, written 16812, missing 0; its 1 test OK
- walker oracle 21:29:17: 136 goldens, 1924 facts checked, 0 failed
- run-time contracts 21:29:29: 102 passed, 0 failed
- docs 21:29:31: 32 html files, 648 code blocks, 0 problems
- closing tree checks: EDG and vlibc clean

## Self-test counts (the runner's own lines)
test_run_tests: 1555 of 1555 tests run, 0 failures, 0 errors, 2 skipped, 0 expected failures, 0 unexpected successes, 184 units, 1220 s
test_walker_oracle: 84 of 84 tests run, 0 failures, 0 errors, 0 skipped, 1 expected failures, 0 unexpected successes, 14 units, 44 s
test_lint_viper: 3076 of 3076 tests run, 0 failures, 0 errors, 0 skipped, 0 expected failures, 0 unexpected successes, 252 units, 2976 s
test_viper_tokens: 126 of 126 tests run, 0 failures, 0 errors, 1 skipped, 0 expected failures, 0 unexpected successes, 11 units, 93 s
test_lint_mutate: 175 of 175 tests run, 0 failures, 0 errors, 0 skipped, 0 expected failures, 0 unexpected successes, 49 units, 3236 s
test_lintcmp: 13 of 13 tests run, 0 failures, 0 errors, 0 skipped, 0 expected failures, 0 unexpected successes, 1 units, 0 s
test_viper_mutate: 115 of 115 tests run, 0 failures, 0 errors, 0 skipped, 0 expected failures, 0 unexpected successes, 17 units, 42 s
test_mutate: 392 of 392 tests run, 0 failures, 0 errors, 0 skipped, 0 expected failures, 0 unexpected successes, 26 units, 30 s
test_vlibc_contracts: 190 of 190 tests run, 0 failures, 0 errors, 5 skipped, 0 expected failures, 0 unexpected successes, 13 units, 1 s
test_object_identity: 45 of 45 tests run, 0 failures, 0 errors, 0 skipped, 0 expected failures, 0 unexpected successes, 12 units, 6 s
test_check_paths: 33 of 33 tests run, 0 failures, 0 errors, 0 skipped, 0 expected failures, 0 unexpected successes, 11 units, 4 s
test_check_parts: 67 of 67 tests run, 0 failures, 0 errors, 0 skipped, 0 expected failures, 0 unexpected successes, 8 units, 342 s
test_run_contracts: 71 of 71 tests run, 0 failures, 0 errors, 0 skipped, 0 expected failures, 0 unexpected successes, 14 units, 16 s
test_ci_rerun: 42 of 42 tests run, 0 failures, 0 errors, 0 skipped, 0 expected failures, 0 unexpected successes, 2 units, 9 s
test_run_selftests: 46 of 46 tests run, 0 failures, 0 errors, 0 skipped, 0 expected failures, 0 unexpected successes, 8 units, 19 s
run_selftests: OK: 15 suites, 6030 tests in 622 units, 526 s at 48 jobs

## Failures
None: no suite failed, 0 failures, 0 errors. Skips: test_run_tests 2, test_viper_tokens 1, test_vlibc_contracts 5 (names not printed). Expected failure: test_walker_oracle 1.

Full log: build/ci/s1/boxcheck/ci-static.log. Nothing rerun, nothing cleaned up; lane and ci-check stay for step 2.
Zombies: 0 before the start; 2 at 21:30 (uid matt), one still there 20 s later, [edg-cir] <defunct> (others' work, not from ci-check, whose only processes are docker-init and sleep).
