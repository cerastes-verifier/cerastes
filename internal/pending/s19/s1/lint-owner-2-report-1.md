# lint-owner-2, S19 session 1, report 1

## Outcome
Findings 1 to 5 of Audit AL are built, each with a refused line on a real fixture. No real file is refused: 0 findings on c4-regen, base/vpr and the changed files. No rule needed the old reading kept. Uncommitted; `scripts/testdata/amounts/` needs `git add` (new there: `two_ranges.vpr` + `.map`).
(W = .claude/worktrees/s19, S = W/build/s19/s1, L = S/lint-tools.)

| run | result |
|---|---|
| `S/c4-regen`, final lint, -j 6 (L/al-whole.log) | 19893 files clean, 668 s; lint unchanged during the run |
| `S/base/vpr` | 19893 files clean, 556 s |
| `S/c4-st` | 6230 files; 1 message, "no MANIFEST", as before |
| 4,787 changed files of c4-regen + 993 of c4-st (before the final runs) | 5780 clean |
| both lint suites whole (`L/psuite.py 5`) | 3920 run, 0 failures, 0 skipped (3908 + 12 new) |
| testdata + viper-smoke against the base's findings | 0 new, 12 gone (as in report 2) |
| `run_tests.py --check-headers` | 16622 ok |

## Built (scripts/lint_viper.py)
1. A guard or count condition names no `Perm` local or formal and no `perm(..)`: `_guarded_amount_ok`, the count of `_range_amount_inner`, the least run (`_least_unguarded`, `_least_next_step`) and the guard in `_least_capped_amount`. Also, wider than asked: any other conditional assigned to an `amt__`/`mn__` (`(mn__1 > none) ? write : perm(..)` passed by the generic branch).
2 and 5. `_whole_quotient`: in `c ? a : b / 2` there is no quotient of the whole. Used by `perm_value_ok`, `_least_rows`, `_least_run` and item 11.
3. `lint_call_amounts`, for every `amt__`/`mn__` of a method, taken or not: declared `Perm`, assigned once; `amt__`: quotient by 2 or more, rows `none < x` and `x < write`, whole argument of exactly one call, once, nothing behind it; `mn__`: read by one later assignment. "One" is one LINE: a minimum names its step twice (`mn__2 := (mn__1 < amt_0) ? mn__1 : amt_0`). The documented guarded, literal-holder and `static` forms fit.
4. The two barrier patterns search the whole line; a barrier on an amount's own assignment line is refused too. On a call's own line the older rule (0012 item 13, "not alone on its line") already refuses, so nothing was added there.
Tests: 12 new methods (AmountNameTests, LeastRunTests); `AmountClassTests` now runs on `two_ranges` and `st_consume_param` too. `lint_mutate.py` itself is unchanged by me.

## The auditor's mutants, run again (L/al-rerun, m1..m8, m10, m11; m10 = 26 real files)
Finding 1's, 2's, 3's (but the sum row), 4's and 5's forms are refused. Still accepted:
- **Sum rows** (m8): a term dropped, `(amt__1 + amt__2)` cut to `amt__1`, and **`>=` turned to `<=`**. The last is the one loss against the base: on a `static` or held lend the base refused it through its rule over the written-out chain.
- A guard or count unrelated to the atom (`1 == 0`, `0 > 0`, `v_n__1 > 0`), also on a step (`mn__2 := (1 == 0) ? mn__1 : write`): as the auditor noted, both lints.
- The amount of another object, among them another method's minimum without the `amt_0` leaf (12 in m10): the rows and the exhale check it.
- Written-out amounts (the call takes `write`, `none`, twice the amount): the base's text, unchanged.
- Harmless or elsewhere: `refute false`, `var zz: Int`, an empty `if`, a marked row at another amount (0081 item 7), a second `var amt__1: Perm` line (Viper should refuse it; Silicon not run), the call itself put into `if (1 == 0) { }`.
- Dropped caps (40) are refused now because the step's `var` line stays unassigned; a mutant that removes the `var` line too was not tried and lends at most what is held.

## Sum rows (not built)
It takes a model of the call that the lint does not have: from the callee's precondition with the actual arguments, the list of sites (block key, amount argument); then for each key a row `perm(lvloc(K).lv) >= a_i + ((lvloc(K_j) == lvloc(K)) ? a_j : none) + ..` with `>=` and every j, except two different globals (item 5) and the pairs the case splits cover; held and `static` shares come off on the left side of that. A rule of its own, of the size of the separation rows' rule. A missing term costs exit 3, not a proof (record 0086 item 5: the exhale takes both amounts). Cheaper, and only for the direction: a row that reads an `amt__` with a `perm(..)` on its left is `>=`; say if you want it.

## Not run
- `lint_mutate.py`'s contracts classes over the regenerated tree; a timing against the base lint.
- Box load was 5 to 30 (others' work); my runs held 6 jobs at most.
counsel calls: none.
