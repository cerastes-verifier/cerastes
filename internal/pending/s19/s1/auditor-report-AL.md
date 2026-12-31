# Audit AL, report 1: the lint of record 0086 items 1 to 5

(S = W/build/s19/s1, A = S/audit-al. Snapshot `refs/tmp/s19-s1-l1` = 70da7a9009, read in S/l1-wt; base 6a648313a2, S/base-wt.)

## Verdict: pass after changes
Three blocking findings, all for the lint's own commit and none for Part A's. In each a wrong text passes; in 1, 2 and part of 3 the base
refused the same text. **No wrong program is involved:** I ran no verifier, and the `inhale` itself is as safe as before. `_least_statement`,
which holds its exact text, is not in the diff, and every change I made to a statement, its names or its number was refused.
What passes is a wrong AMOUNT after the statement. The rows and Silicon's exhale still check that (0086, "What Part A rests on").

## Blocking (lint commit)
**1. A condition may name a permission local.** `_guarded_amount_ok` 3825 refuses only formals and names whose minimum has a liveness leaf; the
count test at 3733 only looks for heap reads; `_least_unguarded` 36330 and `_least_next_step` 36337 drop the condition unread. Accepted on
`range_least_element_array` (c4-regen, line 249 or 247):
- `t__5 := ((mn__11 == write) ? mn__11 : write) / 2`: `write / 2` wherever the least is below `write`; also with `mn__5 == none`, `mn__10 < write`, `t__5 == none`
- `mn__10 := (mn__9 > 0) ? mn__9 : perm(L)`: rises to the liveness exactly where the least is none

The base refuses all seven analogues I wrote out (`perm(..)` or `lm__0` in the guard or the count). On 26 real files: 36 of 40 bindings and 36 of 40 steps
under such a guard accepted. Fix: a guard or count condition names no `Perm` local or formal of the method (none of the 1,186 conditions I read does: the changed `.c.c23` and `.cpp.c++20` files of c4-regen).

**2. A literal holder's quotient need not be of the whole dividend.** `_least_rows` 35992 lost the check that `_least_capped_amount` 35927 makes
for this reason. Accepted: `t__7 := (1 == 1) ? mn__6 : write / 2` (`least_holder`; also `heldgroup_lend_control_reads_range_lit_keep`), the undivided
amount. The base refuses it on the same program. Fix: the same one-group test there.

**3. Item 11's rules hold only for a name that a call takes as a whole argument, and no rule reads the rows of a named amount.** Accepted (`e20_ie11` unless named):
- `amt__1 := write` with its steps gone; `amt__1` never assigned; assigned only in `if (1 == 0) { amt__1 := .. }`
- the call takes `mn__2`, `t__1`, `amt__1 * 2` or `amt__1 + amt__1` while the rows check `amt__1`
- a row of the second call reads the first call's amount (`range_least_element_array` 218 to 222); `assert none < amt__1` dropped
- `static_local_ext_consume_param`: `amt__1 <= write`, `none <= amt__1`, `amt__1 < write * 2`, sum row `<=` for `>=`; the same `<= write` in `heldgroup_lend_ptr_local_copy_ro`.
  **The base refuses the ones I ran there** (its frame rules read the written-out chain); the names took these rows out of the lint's sight
- a count step that nothing reads: `lint_mutate`'s own class `amt-step-skipped` has 2 accepted mutants of 106 on 120 real files (4271 looks only at minima)

For written-out amounts the base accepts a call that takes `write`, `none` or an amount times 2, so those are no regression; item 11's text is.
Fix, true of the whole tree (8,273 `amt__`, 8,414 `mn__`): an `amt__N` is a quotient by 2 or more, has the rows `assert none < x` and `assert x < write`, is a whole argument of
exactly one call and is read by nothing after it; an `mn__N` is assigned once and read by exactly one later assignment.

## Should fix
**4.** `AMOUNT_BARRIER_RE` and `AMOUNT_EXCHANGE_RE` (3397, 3398) are anchored at the line's start. Between the rows and the call these pass: `if (1 == 1) { exhale .. }`,
`if (..) { fold .. }`, `if (..) { goto l_end }`, `t__0 := null; exhale ..`. The emitter writes no such line today. Fix: match the words anywhere.
**5.** `perm_value_ok` 3857 takes `c ? M : write / 2` as a quotient of the whole, for `t__` and `amt__` alike. The base does too. Same one-group test.
**6.** Tests: one refused line for each fix above. The amount classes ran only on four fixtures; add a real file with two range sites in one call.

## Notes
- **Question 4: neither lint reads a sum row.** Dropping a needed term (two pointers) or an amount at one cell passes; base the same for the term. So the lint does not hold item 5.
  I checked the emission instead: all 468 terms gone from the 4,787 changed files are between two different globals, and none is new.
- Accepted by both lints: a guard or count unrelated to the atom (`1 == 0`, `0 > 0`, another variable), the amount of another object. In the new text also a marked row at another amount (0081 item 7 allows it).
- Dropping a cap step passes. It lends more, still at most what is held.
- `var amt__1: Int`, or no `var` line, hides the name from these rules. I did not run Silicon on it.

## Question by question
1. Least statements: refused are a dropped, doubled or scaled least, a sum, a maximum, a least read by a row or a later step, a step of another call, a line in the run, an undivided
   binding, an assignment of the count or offset, a wrong literal share, a raise by the count behind the share. Open: findings 1 and 2.
2. Names: findings 1, 3, 4, 5. `min` for `max`, sums, a second assignment, a read above the assignment and a second call are refused.
3. Lend frames, `lint_instance_lists`, `_string_call_problem`: no line that the old text refused passes through the added names. The loss is in the rows (finding 3).
4. Above. 5. The suites do refuse a wrong line for each acceptance they name; they miss findings 1 to 4.

## What I ran
| run | result |
|---|---|
| own mutants, A/m1.py to m8.py, m11.py (one at a time; `base` lines are the base's lint on the base's text) | over 150, results above |
| A/m10.py: 19 systematic mutants of the least runs of 26 real files | 728; accepted: finding 1, finding 2's form (36 of 40), dropped caps (40), the same minimum without its `amt_0` leaf (12) |
| `lint_mutate.py`, `amt-*`, 120 real files, 3 a class (A/mut-amt.log) | 2 accepted (finding 3) |
| `lint_mutate.py`, base TEXT, new lint against base lint, 48 files (A/mut-reg.log, mut-reg2.log) | 0 regressions |
| `lint_mutate.py`, every contracts class, new text, 48 files (A/mut-new.log) | the accepted classes are general row and clause classes; I did not finish the same run on the base |
| suites AmountName, LeastRun, AmountClass, LeastStatement, LoopLeast, InstanceList, HeldLend, StaticLendEmitted, StringCallWindow | all pass |
| the fixes as a scratch copy (A/tightening.diff, A/tree.py) | 1,072 changed files of c4-regen and c4-st: 0 refused, by the snapshot and by the copy; my mutants of findings 1 to 5, run again, refused, except the sum row's `<=` for `>=` |

## Not checked
- lint-owner's whole-tree run (0 findings on 19,893 files) and the full suites: only the samples and classes above.
- The scratch copy over the whole tree or through the suites. It is a sketch, not a reviewed patch.
- `lint_mutate.py`'s own code beyond its new classes; Part A's `src/`.

Two of my own runs were stopped with `stopours.sh` (one no longer needed, one with a wrong path). One command held a `cd /dev/null`, against the rule; it failed and moved nothing.
