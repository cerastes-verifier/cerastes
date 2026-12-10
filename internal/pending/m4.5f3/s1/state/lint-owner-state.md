# lint-owner state (M4.5f3 session 1), instance 3
(2026-12-10 ~20:25 UTC)
## Done
- Corpus lint (before AL fixes): a/vpr 10104 files: only 6 MANIFEST "listed but not there" problems (seq_of_out_of_range, seq_of_unsigned_negative, seq_of_variable_element x c++20/c23: the orchestrator is correcting those); a/selftest/*.vpr 4361 files clean. Token corpus test OK (78 s).
- AL fixes S1 (seq_membership_problem, per line), S2 (lint_wf_sequence_ranges refuses any non-hva_ __wf requires that mentions a Seq formal or sq_ identifier unless the own range line), S3 (fixture test required, comment, weak assertions, let-binder case) done in scripts/lint_viper.py and scripts/test_lint_viper.py (SequenceTests now 40 tests, pass). srcmut2.py: 47 mutants, 46 killed, 1 SKIP (obsolete), 0 survived (build/m4.5f3/s1/lint-owner/srcmut2.out).
## All done: report written (lint-owner-report-3.md); no processes running.
- scripts/lint_viper.py build/m4.5f3/s1/a/vpr -> lint-owner/a_vpr2.out
- scripts/test_lint_viper.py (whole) -> lint-owner/final_lint2.out
## Next
1. read both; lint a/selftest/*.vpr (a_selftest3.out); test_viper_tokens.py (+ corpus env), test_lint_mutate.py once each.
2. write build/m4.5f3/s1/lint-owner-report-3.md and hand back.
Backups of the pre-AL-fix files: lint-owner/lint_viper.before_s123.py, test_lint_viper.before_s123.py.

## Round 4 (A2r should-fix 1), 21:10 UTC
Done: lint_wf_sequence_ranges skips only a clause applying a declared hva_ ghost (hva_applied); new lint_hva_formal_names (function/method/predicate formals, method results); HVA_WORD_RE removed; twins in SequenceTests (42 tests, pass); srcmut2.py 57 mutants: 56 KILLED, 1 SKIP (obsolete), 0 SURVIVED (srcmut3.out).
All done: report written (lint-owner-report-4.md), no process running.
Next: lint a2/selftest/*.vpr (a2_selftest.out), test_viper_tokens.py, test_lint_mutate.py, report lint-owner-report-4.md.
