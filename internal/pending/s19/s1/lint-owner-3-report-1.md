# lint-owner-3, S19 session 1, report 1

## Outcome
Both rules are built and no real file breaks either, so neither is left out. `scripts/lint_viper.py` is final for the commit.

1. `perm_value_ok`: after the `if div is not None` block, `if _perm_divisor(text) is not None: return False` (`c ? a : b / n`).
2. `_amount_row_ok(code, amounts)`: (a) the leftmost leaf of the right side of a `perm(..) >= ..` row is `amt__N` or `t__N`; (b) every row guard equals the `G` of that amount's own value, `(G ? s : write) / n`.
   The row message now says "with its own amount first, under the guard of that amount".

Tests (`test_lint_viper.py`, `AmountNameTests`, 3 new): `test_a_row_reads_its_own_amount_first` (`e20_ie11`, `st_consume_param`), `test_a_row_stands_under_the_guard_of_its_amount` (`e20_ie11`, `const_obj_local_owning`), `test_a_quotient_is_no_last_arm` (`two_ranges`).
On the lint as it was, the three fail (9 failures over their lines). `lint_mutate.py`, `test_lint_mutate.py` and `testdata/amounts` are unchanged by me.

## Proof (`bash S/lint-owner-3-proof.sh`, log `lint-owner-3-proof.log`, exit file `0 0 0`; lint unchanged during the run)
| run | result |
|---|---|
| 5,780 changed files (`lint-tools/al-changed.txt`) | clean, 219 s |
| `base/vpr` whole | 19,893 clean, 515 s |
| both suites whole (`psuite.py 6`) | 3924 run, 0 failures, 0 errors, 0 skipped, 1024 s |

A scan before the build (`lint-owner-3-scan.py`, `.txt`): 14,422 `perm(..) >=` rows that read an `amt__`; the leftmost leaf is `amt__` in 14,118 and `t__` in 304; all 452 guarded rows have one guard, that of the leftmost amount's own value.

## Still accepted (not in this briefing)
- A range amount `(1 == 1) ? write : (L / 2)`, parenthesized: the base accepts it too.
- Sum terms behind the first: a later term dropped, `==` turned to `!=` (the auditor's table, rows 3 and 4; they need the sum-row model).

## Note
By a slip in one shell line, an extra `psuite.py 4` ran in the background under `timeout 200` with its output discarded, beside my first quick tests. It ended before the proof started; nothing is read from it.

counsel calls: none.
