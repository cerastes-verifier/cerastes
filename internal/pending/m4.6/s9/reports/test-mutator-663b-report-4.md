# test-mutator-663b, report 4 (2026-12-21): the VIR self-test cases of frozen/p4 through run_tests.py

**Outcome.** All 47 new `pe_ok_*` lowering cases of `src/viper/selftest_cases73.inc` pass on frozen/p4: **47 passed, 0 failed** (`-j 4`, 1m55s) [R: build/m4.6/s9/test-mutator-663b/run5.log]. The 7 cases that failed on p2 (report 1) now verify.

- Self-test of p4 into `build/m4.6/s9/test-mutator-663b/st4`: "4748 lowering cases written ..., 1399 rejection cases checked, 0 problems" [R].
- The cases: 47 `pe_ok_*.vpr` in `st4` = the 47 `lc("pe_ok_...` entries of `selftest_cases73.inc` (grep count 47); all 47 say `// expect: verified`; run as `wrap_run_tests.py frozen/p4 -j 4 st4/pe_ok_*.vpr`, so every error Silicon reports would be compared with the expectation (none was reported).
- Against `base/st` the only new files are those 47 cases (+ their maps); every other `.vpr` of the two directories is byte-identical (0 differences). The `pe_rej_*` cases write no Viper; the self-test binary checks them (1399 rejection cases, 0 problems).
- Nothing changed in the tree; no process of mine is running.
