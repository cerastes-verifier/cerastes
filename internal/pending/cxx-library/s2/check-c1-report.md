# check-c1: 5dcfc5ddb0 on clang4 (container cxxlib-s2, tree /work/c1)

Outcome: every test and self-test passed; ONE check failed: `scripts/format.sh --check` (rc 1).
- format: only `src/backend/late_checks.cpp`, 8 hunks, layout only; diff in S/check-c1/format.diff. check.sh would be red on it. Fix: scripts/format.sh in W before the commit.

| step | rc | result | time |
|---|---|---|---|
| bootstrap --build-only | 0 | clean tree; EDG 27b2162025, vlibc 8034236, silicon 6b540aa4 (jar copied from the base tree) | ~1 min |
| cerastes --version | 0 | four rows, libstdc++ (16) the default | - |
| run_tests.py --check-headers | 0 | 15801 of 15801 headers ok, 0 orphan goldens, 1 skipped | 27 s |
| format.sh --check | 1 | see above | 13 s |
| cerastes --selftest | 0 | 1750 checks passed | 22 s |
| shim_fingerprint.py --all -j 24 | 0 | 1115 forms, 6365 runs, 0 not allowed, 0 stale | 59 s |
| stdlib_macros.py -j 24 | 0 | 387 headers, 903 runs, 0 not listed, 0 not read, 0 stale | 13 s |
| run_tests.py, default, -j 32 | 0 | 13172 passed, 0 failed, 8 skipped (macos only); native-ok clang 2876, GCC 2868 | 954 s (19:50-20:06Z) |
| run_tests.py --stdlib=libc++, -j 32 | 0 | 186 passed, 0 failed, 85 skipped (tied tests, macos only); "second pass" runs only | 156 s |
| run_selftests.py --jobs 40, whole | 0 | OK: 17 suites, 6701 tests, 696 units; 9 skipped, 1 expected failure | 781 s (20:08-20:21Z) |

Lost or rerun: the default run was first started at -j 48 and stopped by me after about 2 min (load 195, back off above 150), 0 FAIL until then (tests-default.attempt1-j48.log); rerun whole at -j 32. No time limit hit, nothing else killed (container OOMKilled false).
Not run (not listed in the briefing): check.sh as a whole; its edg_tree/vlibc_tree checks, shellcheck, check_paths, check_doc_examples, vlibc_contracts, mutate --validate, check_parts verify, check_edg_config/options, check_vlibc_headers, viper lint, VIR self-test stage; docs build; run_contracts; tests/long, differential, memory, mutants, run_contracts, viper-smoke.
Logs: S/check-c1/logs/ (summary.txt). Container: /work/c1 (7.7 GB) left in place, git status clean, no process of mine, 0 zombies. Lane files c1*.{sh,bundle}, setup-c1.sh, stop-c1.sh in ~/cerastes-cxxlib-s2 and /work.
Counsel calls: none. No repository file edited, no commit, no push.
