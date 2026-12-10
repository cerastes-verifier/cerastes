# test-mutator report 5: S60 fixtures run (2026-12-10)

`python3 scripts/run_tests.py -j 5 tests/viper-smoke/memory/s60_*.vpr` (after `. build/env.sh`): **17 passed, 0 failed, 0 skipped**,
exit 0. Started 18:35:37 UTC, ended 18:36:25 UTC (47 s real). All 11 twins failed with exactly the registered kind, reason and line;
the 6 positives verified. The harness runs Silicon on the .vpr directly (no build/cerastes or cerastes-fe call for these files). Log:
`build/m4.5f3/s1/test-mutator/s60-run.log`. No process left.
