# lint-owner-m state (Part M) [updated 2026-12-14 ~20:25 UTC]
DONE: lint_viper.py (INSTANCE_MEASURE_*, instance_measure_rows_problem, out-set, KIND admission, non-check-line rule; Audit M issue 2: CELL_PLACEHOLDER_RE refuses `__C<k>`/`__D<k>` words in ghost_cell_reads);
 test_lint_viper.py (InstanceMeasureRowTests 10 tests/35 mutants; cell-placeholder test in LemmaTests area; node_folders test updated); testdata/part_m (+README); F2: 22 maps in testdata/predicates.
 Proofs done: lint over m1/vpr 10541 clean, m1/selftest 4441 clean (both before the placeholder edit; rerun in diff2); test_lint_mutate 59 OK; test_viper_tokens (corpus m1+part_m+part_l) 118 OK; mutation battery mutate_m.py (all killed except equivalents).
RUNNING: nothing. DONE: all proofs; report 1 written.
NOTE: lintcmp.py cannot compare lints that differ in run_tests (sys.modules caches the first `run_tests`): the new lint saw the base's MAP_ERROR_IDS (786 bogus lines both sides). diff2.sh compares two separate runs instead.
TODO: compare d-new/d-base; full test_lint_viper.py (12 min, 2270ish tests) after diff2; report 1 (build/m4.5f3/s4/lint-owner-m-report-1.md).
## Round 2 [~21:50 UTC]: report 1 accepted. Done: UNIT_PLACEHOLDER_RE in ghost_getter_units (+ test in LemmaWideningTests, 4 mutants killed); lintcmp.py sys.modules fix (+ test_lintcmp twin, mutants checked); final.sh running (lint over m1 vpr/selftest/testdata, lintcmp m1, test_lintcmp, test_lint_mutate, full test_lint_viper; results f-*.out, f-done). Next: report 2 (build/m4.5f3/s4/lint-owner-m-report-2.md), hand back.
Round 2 DONE; report 2 written.
