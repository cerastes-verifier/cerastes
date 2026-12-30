# lint-owner-7, briefing 1 (S19 session 2): the last fix of the lint, then the closing runs

Read `$S/briefings/common.md` and `$S/audit-ql3/report.md`. Role `lint-owner-7`, state `$S/lint-owner-7-state.md`, report `$S/lint-owner-7-report-1.md`. You own `$W/scripts/lint_viper.py`, `lint_mutate.py`, `test_lint_viper.py`, `test_lint_mutate.py`, `scripts/testdata/`; nothing else. Your predecessor's report: `$S/lint-owner-6-report-1.md`.

1. **Blocking 1:** apply `$S/audit-ql3/trial-fix.diff` to `_rows_run_before` as it is (the auditor tried this text; if you must differ, say where and why). Tests: `w1`, `w4` and `l3` of `$S/audit-ql3/p` as fixtures under `scripts/testdata/quant_audit/` (the emitted text accepted, the edit refused), each half of the fix taken out alone fails one of them.
2. **Should-fix 1:** `change()` in `lint_bound_arguments` looks at the rest of the assignment's own line too, and at an assignment inside a one-line `if`: `two_oneline_if.vpr` refused, with a test. If it costs more than about fifteen lines or refuses a text of the corpus, leave it and say so.
3. Nothing else of the report is built (its notes go to `s9.md`, which is mine).
4. **The closing runs**, once, on the final code, `CERASTES_JOBS=1`, 6 processes at most: both whole suites (`$S/lint-owner-6/psuite.sh`, with your own log folder), and the corpus `$S/w3/vpr $S/w3/st $S/orch/lintc/vpr $S/orch/lintc/vpr5` (16 MANIFEST lines are expected, nothing else). Then `python3 $W/scripts/run_selftests.py` is NOT yours: do not run it.
Time box 90 minutes, the runs included. Report: the diff's size, the tests, the two runs' numbers.
