# lint-owner-3 report 2: NEW-B and NEW-Q compared as written (re-read finding, auditor-report-6 "Blocking")

[R] = produced this session. Every lint with CERASTES_JOBS=1. Nothing committed; nothing under src/, include/, tests/ touched.

## Outcome
Fixed and proven. NEW-B and NEW-Q were compared by `norm_viper`, which drops grouping parentheses, so `!(X || Y)` and `(!X) || Y` were one text. They are now compared as written: whitespace removed, every parenthesis kept, against the emitter's exact text.

- `_string_call_problem` (`scripts/lint_viper.py`): the asserts between the binding and the call are collected a second time into `exact` (raw text, whitespace out). NEW-B is looked up in `exact` against `!((g < 0) || (18446744073709551615 < (g + 1)))`; NEW-Q (the line right above the own-string binding) is compared whitespace-stripped to `!((offset_of(a) < offset_of(P)) || ((offset_of(P) + SL) < offset_of(a)))`. NEW-T and NEW-N stay on normalized text (below).
- Which other non-`forall` string rows are compared by `norm_viper` (checked, all in `lint_string_atoms`): the bound row `(0 <= SL) && ((SL + 1) <= MAX)` (two comparisons joined by one `&&`: every other grouping is ill-typed or `&&`-associative); the terminator row and NEW-T `loc(...).v_F == 0` (one operator); the callee-side `STR_TERM_RE` reads. None holds a `!`, a `||` or a `==>`, so no regrouping changes the meaning. The `forall` rows (nonzero, value-permission, NEW-N, NEW-RN) are covered by `str_row_norm` (report 1).

## Programs [R]
All five of the re-read's programs are now refused (before: clean): `bl2/p/p01_newB_regroup_iii.vpr` ("NEW-B is missing"), `p02_newQ_regroup_ii.vpr` (NEW-Q not right above the binding), `p03_newB_regroup_ii.vpr` ("NEW-B is missing"), `bl2/p/past_Q_regrouped.vpr`, `bl2/p/past_QB_regrouped.vpr`.

## Twin and mutcheck [R]
- `StringAtomTests.test_a_regrouped_negation_of_new_b_or_new_q_is_refused`: NEW-B in case (iii) (`f_from_array__1`), NEW-B in case (ii) and NEW-Q (`f_tail__2`), each `assert !(X || Y)` rewritten `assert (!X) || Y` (asserted to have the same `norm_viper` text) is refused in the method; the same row with other whitespace around `||` stays clean.
- `lint-owner-3/mutcheck.py`: the two new conditions weakened in a private copy ("NEW-Q compared normalized", "NEW-B compared normalized"): both KILLED by that twin. A third variant (norm applied to the `exact` set only) fails the clean base programs and was not run separately.

## Proof, final code [R]
| command | result |
|---|---|
| `lint_viper.py build/m4.6/s2/b3f/selftest/*.vpr` | 4474 files clean, exit 0 (`lint-owner-3/lint-b3f-selftest.log`) |
| `lint_viper.py build/m4.6/s2/b3f/vpr` | 11073 files clean, exit 0 (`lint-b3f-vpr.log`) |
| `test_lint_viper.py` (whole) | Ran 2340 tests OK (`test-lint-viper.log`) |
| `test_lint_mutate.py` | OK, exit 0 (`test-lint-mutate.log`) |
| `test_viper_tokens.py` (whole) | OK (skipped=1), exit 0 (`test-viper-tokens.log`) |
| token corpus test over `b3f/vpr:b3f/selftest` | OK, exit 0 (`corpus.log`) |

Not done, as told: the should-fix (a string call sharing a full expression with another call) goes to Part V. Not run: check.sh. I ran the two proof scripts concurrently (two python processes, no JVM). No process of mine is left running.
Files changed since report 1: `scripts/lint_viper.py`, `scripts/test_lint_viper.py` (one test).
