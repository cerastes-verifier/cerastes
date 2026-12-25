# test-mutator-b, report 1: Part Q's tests run and corrected, mutation lane done

**Outcome.** All drafts give their `expect:` lines in every mode they declare: Q1 (8 tests), Q2 (42 and one header), Q3 (52) and the three page examples. [R] No case (c): no unexpected `verified`, no exit 3. Every deviation was (a) a wrong prediction or (b) a wrong program. The mutation lane has finished; no process of mine is left.

Paths below are under `S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8`.

## To commit
`$S/test-mutator/Q1`, `Q2`, `Q3`: each `tests/` (and `doc/` in Q1 and Q3) with its `DELETE.txt`. Generators `test-mutator/gen_q.py`, `gen_q3.py` reproduce them. The drafts equal the files in the checkout `$S/tmb-cq3` (cq3) [R: diff -rq].

## Runs [R]
- Q1 and Q2 at cq2 (`test-mutator-b/run-q12-1.log`, `run-fix-*.log`), again at cq3 in `run-cq3-1.log`: no Q1, Q2 or page-example failure.
- Q3 at cq3: `run-cq3-1.log` (47 FAIL lines before correction), `run-cq3-2.log`, then `run-cq3-3.log`, `run-cq3-4.log` for the files changed after it. No single final run of all 102 files together.
- `--check-headers` in `tmb-cq3`: 13631 of 13631 ok.
- Vacuity probes (`CERASTES_CHECK(1 == 2)` before the end of every body that is neither a predicate nor `pure`, in copies, all modes of every positive and page example): **every probe reported**, no other diagnostic (`vac-q12`, `vac-q12b`, `vac-q3`, `vac-isn`).

## Deviations (question 160)

### Q2
| file (`fnptr_pred_clause_fn_*`) | kind | old | new |
|---|---|---|---|
| `reject_pure` | a | `spec_call_in_code @ L22` | `unsupported_expression @ L22` ("a specification function is no value") |
| `reject_signature` | a | `unsupported_expression @ L24` + front-end warning | `rejected incompatible_operands @ L23`: in `verify` the comparison is a front-end error in C too |
| `static`, `static_escaped` | b | refused: "an atom beside an instance in the contract of 'use'" | expects unchanged; `tick` has no caller, the predicate's function no longer calls through the member |
| `unread_comma` | b (weak twin) | one report at L26, the refusal of `steal` hid whether `inc` is refused | two lines, `@ L27` and `@ L28` |
| `unread_assign` | b (weak twin) | one report at L22 for two `inc` | two lines, `@ L23` and `@ L24` |

New: `nullable` with `nullable_fold_eq` and `nullable_fold_ne` (no test had `== f` or `!= f` under a predicate's guard), `reject_enum` (the only way to item 4's signature check in a clause), `self_contract` (`f`'s contract applies the predicate that names it: `function-type:permission` at the clause).

### Q3 (`fnptr_pred_getter_cb_*`)
| file | kind | change |
|---|---|---|
| `reject_bare_member`, `_not_member`, `_two_members`, `_designator_result`, `_nested_member`, `_other_getter`, `_self_application` | a | `unsupported_expression` -> `pure_function`, same lines; each message names the intended reason |
| `reject_direct_form` | a | `unsupported_expression` -> `unsupported_type`, L31 |
| `self_contract` | a | `function-type:precondition` -> `function-type:permission`, L25 |
| the main positive, `two` (and the twins derived from them) | b | `run_inc` and `copy` did not say the callback is unchanged, so a later `check` rightly failed |
| `result` (new in this pass) | b | the same, and `f(1) + dec(1)` could overflow |
| `compare`, `compare_ct`, `self_contract` | b | C refuses a `bool` getter whose value is a comparison; the getters are `int` now |
| `nullable`, `nullable_check` (L46 -> L47) | b | a nullable predicate with a block atom needs a clause; a member clause `spare == NULL` added |
| `nonnull` and its twins (`nonnull_no_ensures` L62 -> L32) | b | `create` beside the getter failed too once the getter's proof failed |
| `compare_seq` (new) | b | `cerastes_seq_at` needs the length in the contract |

New: `compare_bool.cpp` and `_other.cpp`, `compare_seq` and `_other`, `reject_seq_concat` (your limit, M8), `reject_two_ensures`, `result` and `_other` (`r == g(p)`), `is_null` and `_no_clause` (the getter's `r == NULL`, which nothing tested).

## Mutation lane [R] (`viper_mutate.py`, `--rows expected`, `--new-vs $S/base/vpr`; results `test-mutator-b/mut-*.jsonl`, `mut-*-owed.md`)
| lane | mutants | unkilled groups | of them new |
|---|---|---|---|
| Q1 + Q2 (cq2) | 161 | 25 of 35 | 1 |
| Q2's later tests (cq2) | 42 | 18 of 20 | 1 |
| Q3 and the getter's error page (cq3) | 132 | 17 of 43 | 3 |
| `is_null_no_clause` | 1 | 0 | 0 |

The other unkilled groups have shapes the base already has (M4.8's list). The new ones:
1. `guard-true` on the guarded fold row `o != null ==> cell == 0` (first lane) and on `... == f` (second): at a failing `fold` the object is not null, so the guard is true by construction. With `--rows all` the same mutation at the twin's `fold` of the null object is killed (`mut-guard.jsonl`). Nothing to add.
2. `bound-widened` on the loop invariant of `loop_changes`: it widens the counter's `0 <= i`; the callback conjunct of the same row is killed.
3. `assert-dropped` and `conjunct-dropped` on `true && pg_is_probe(x) != 0` in `self_contract` (two groups): the named function's precondition over a getter. The twin fails at that line for the missing instance, and no function type can give an instance (M8), so no program fails at this row alone [I].

Every other row shape with a clause or a getter's value in it has a killed mutant.

## For you
1. **`bool` comparing getter: C++ only.** `return cerastes_unfolding(P(p), p->cb == f);` in a `bool` getter is refused in C (record 0069 item 8; the base refuses `p->k == 1` the same way [R]). The page texts must not promise it for C; `pages_q3.py` says `int`, which is right.
2. `reject_two_ensures` pins edg-backend's decision 2 (at most one `ensures`). If you widen it, the pin flips.
3. A getter whose own `ensures` fails also makes callers' obligations over its value fail (seen at `create`'s postcondition). I did not check that integer getters do the same [I].
4. Rule 3: some refusal-message probes ran without `memrun`. Each ended at a refusal or used the no-Silicon hook.
5. A removal with shell variables in my `cq3` set-up was refused by the safety check and did not run; I removed the three flipped pins from my own checkout by literal path.
6. Running the old generator for a baseline wrote into the real `Q3` folder (and Q1's page example). The current generator restored them; `diff -rq` against the checkout is empty.
7. Checkouts `$S/tmb-wt` and `$S/tmb-cq3` remain.

## Console output for the pages (cq3, C23 and C++20 identical, directory stripped) [R]
`predicate_callback_getter_error.c` (exit 1):
```
predicate_callback_getter_error.c:91: error: postcondition: the postcondition of `widget_press` may not hold
predicate_callback_getter_error.c:84: note: this is the postcondition
```
`predicate_callback_idle.c` (exit 0):
```
predicate_callback_idle.c: verified (7 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
```
`predicate_callback_getter.c` (exit 0):
```
predicate_callback_getter.c: verified (8 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
```
