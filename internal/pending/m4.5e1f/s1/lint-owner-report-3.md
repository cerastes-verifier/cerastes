# lint-owner report 3 (M4.5e1f s1, third instance): Audit L's three fixes

All in W/scripts, uncommitted; copies of the files before the fixes in S/lint-owner/before-fix3/ (diff them for the change).

## Fixes (lines of lint_viper.py)
1. S1. `_first_range_of_row` (new, above `lint_offset_loops`): L1 reads `parse_index_row` rows too, their first bounds re-read from the text (not from `IndexRow.ranges`, which drops the grouping).
   `element_row_at_offset`: `len(ir.binders) != 2` refuses.
2. S2. `_least_capped_amount` (new) and `_least_rows(.., local, rhs)`: the call that ends the reading has the binding's amount as one whole argument: the binding's local where the right-hand
   side is a quotient, else (literal holder's dividend) the local bound as `((t < (write / D)) ? t : (write / D)) / N` or `(g ? <that> : write) / N`, D, N as written by
   `literal_lend_cap`/`perm_div`. Added beside what was asked, same reading of "the binding's amount": neither local is assigned again before the call (the encoder never does; strictly stricter).
3. Note 1. `_LEAST_COUNT` = a name or `[1-9][0-9]*`.
No legal emitted call without its amount was found: scan (S/lint-owner/scan_calls.py) over S/a1/vpr, S/il-analyst-T/st, S/il-analyst/{ts,tests}, testdata/least: 441 bindings pass the binding's local,
9 holder bindings pass the capped amount, 0 other. Guarded holder form: no emitted example; read from lower.cpp, twin in the tests.

## Tests added (test_lint_viper.py)
ElementRowAtOffsetTests: test_in_the_body_the_offset_is_the_requires_atoms (rows 93, 94, 99, 101 x K in 7, amt_0, (p_i__1 + 1), v_i__1, alone and together), test_two_bound_variables_exactly.
LeastStatementTests: the_call_takes_the_bindings_amount, the_amount_is_not_assigned_again_before_the_call, a_literal_holders_amount_is_bound_from_the_dividend,
the_call_of_a_literal_holder_takes_that_amount, the_count_is_a_name_or_a_positive_literal.
S/lint-owner/weaken.py: +15 weakenings, all killed (weak-new.log, weak-new2.log, weak-new3.log).

## Checks
Times are UTC, 2026-12-27. All lints CERASTES_JOBS=1.

| check | result | log (S/lint-owner/) |
|---|---|---|
| test_lint_viper.py whole (01:34 to 02:07) | 3194 OK | test_lint_viper.log |
| ElementRowAtOffset + LeastStatement + Inhale on the final test file (02:27) | 49 OK | task output only |
| test_viper_tokens.py whole | 126 OK, 1 skipped | tok-fix3.log |
| battery, 12 shapes | 12 controls clean; 103 rows, 2812 mutants, 0 clean | battery-ts-fix3.log |
| battery, the 16 new must-verify c23 files with a statement (a superset of the earlier 9) | 16 controls clean; 6609 mutants, 0 clean | battery-tests-fix3.log |
| battery, the 2 literal-holder shapes | 2 controls clean; 394 mutants, 0 clean | battery-holder-fix3.log |
| lint_mutate loop-assert-bounds-differing, element_array.base, scope contracts | 9 mutants, 9 refused, 0 clean | not saved |
| lint S/a1/vpr | 17326 files clean; started before the last tightening (one-group dividend), the 9 holder files relinted after it: clean | lint-corpus-fix3.log |
| lint S/il-analyst-T/st | 5541 files clean | lint-st-fix3.log |
| test_lint_mutate.py whole | RUNNING since 02:26:36 (detached, pid 1919793, pgid 1919784); ends with `exit <n>` and a date | test_lint_mutate-fix3.log |

weaken.py: entries 0-56; survivors 5 and 37 only (equivalent, as before). 39 and 40 (count of an element row) survived after fix 1, because L1 now refuses the callee-body twins that had killed them;
the new test test_a_row_of_more_than_one_slot_is_not_admitted (call rows, which L1 does not read) kills both (weak-fix4.log).
THAT TEST WAS ADDED AT 02:26, AFTER THE RE-READ'S TREE (r1): scripts/test_lint_viper.py differs from it by this one test; lint_viper.py is byte-identical to r1's.
Counsel calls: 0.
