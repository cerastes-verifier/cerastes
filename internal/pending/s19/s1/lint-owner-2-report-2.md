# lint-owner-2, S19 session 1, report 2

## Outcome
The row rule is built: the loss against the base on a `static` or held lend's rows is closed. The lint file is final for Audit AL's second round (W/scripts/lint_viper.py, copy in S/lint-tools/al-final.py). The terms of a sum row stay unbuilt (report 1's paragraph, for the notes).

Rule (`_amount_row_ok`, in `lint_call_amounts`): every `assert` that reads an `amt__<n>` is `none < A`, `A < write`, or `perm(..) >= S`, the last under its guard `G ==>` (G reads no amount). `S` is the amount or one group, with no `-`, `*`, `/` next to an amount. So it refuses more than the direction alone: `write >= A`, `A * 2`, `write - A`, `.. && false`, the row moved into an antecedent. All 32,952 such rows of the changed files fit (18,580 bound rows, 14,372 `perm(..) >=` rows; 440 implications among them).

One refused test: `test_a_row_holds_at_least_the_amount_it_reads` (`st_consume_param`, `e20_ie11`).

| run (S/lint-tools/al2.log; lint unchanged during it) | result |
|---|---|
| 4,787 + 993 changed files | 5780 clean, 354 s |
| both lint suites whole | 3921 run, 0 failures, 0 skipped, 1037 s |

Not rerun, as asked: `base/vpr`, the whole `c4-regen`, testdata + viper-smoke (no file there outside `testdata/amounts` names an `amt__`, so the rule cannot reach one).
