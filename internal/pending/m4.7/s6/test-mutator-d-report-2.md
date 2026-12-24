# test-mutator-d, report 2: Part L's mutation lane, and the pair-row `.vpr` pin

`$S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6`. [R] = read or run this session, [I] = inferred.

## Outcome
- **Lane complete, nothing "not run"**: 176 mutants of Part L's rows in the 20 must-fail tests that have one at an expected line: 72 killed, 104 survive, 0 invalid. About 23 of the 60 minutes, 3 jobs, frozen `l1` [R]. Every unmutated file whose base I ran (20 of 20) gave its header's error count.
- **Every new row is killed by a named test, except the two you named** (conjunct 1 of the counted row; the weak pair row).
- **`scripts/viper_mutate.py` as it stands cannot see the separation kills** (below). I ran its own mutants and its own Silicon runner from a wrapper that counts errors (`$S/test-mutator-d/lane.py`) [R].
- One draft changed since report 1 (a cross row had no killer). Two `.vpr` pins written; both pass the harness.

## Killed, per row
| row | mutant | killed / survive | killed by |
|---|---|---|---|
| counted, at a call | dropped | 12 / 5 in all | `append_places_one_unit`, `_shared`, `append_params_same_list`, `push_all_same_list`, `rec_pair_..._one_unit`, `seq_pair_call_..._one_unit`, `places_apart_second_holds_first`, `_parameter_holds_place` |
| counted, at a return | dropped | (same total) | `pair_return_one_unit`, `places_retie_first`, `_second` |
| counted, at a function's end | dropped | (same total) | `pair_destroy_both_one_unit` |
| counted | two units -> `write` | 17 / 0 | all 17 tests that have the row at their line |
| counted | conjunct 2 (amount) dropped | 9 / 8 | `..._one_unit` (5), `places_apart_*` (2), `places_retie_*` (2) |
| counted | conjunct 1 dropped | 0 / 17 | **no program** (below) |
| leak bound, first pointer | dropped; amount -> two | 1 each | `pred_pair_leak_bound_first` |
| leak bound, second pointer | dropped; amount -> two | 1 each | `pred_pair_leak_bound_second` |
| weak pair row (two predicates) | dropped | 0 / 2 | **no program** (below) |

The other 20 leak-bound survivors are expected: there are two rows per pair and a test's error needs only one, or the row passes there [I].

## Separation rows: killed by the count only
A separation row assumes what it asserted and never fails alone, so each test below has two or more `expect:` lines at one line, and dropping the row removes one error (7 of 41 drop mutants; the other 34 are rows that pass in their test, or own rows at a call) [R].

| row | test (errors, expected -> mutant) |
|---|---|
| at a call, second instance against first place | `places_apart_second_holds_first` (2 -> 1) |
| at a call, first instance against second place | `places_apart_first_holds_second` (2 -> 1) |
| at a call, plain instance against a place | `places_apart_parameter_holds_place` (2 -> 1) |
| at a return, first instance against second place; own row of `*a` | `places_retie_first` (permission 4 -> 3) |
| at a return, second instance against first place; own row of `*b` | `places_retie_second` (permission 3 -> 2) |

- **Not killed: the own row of a place at a call** in a two-instance list. It is item 16's row, not one that item 22 adds; my twins fail the cross rows [R/I].
- **For the tool (not my file):** `viper_mutate.py` compares SETS of (category, file, line) (`Mapped`, `expected_mapped`, `judge`), so two `permission` at one line are one to it, and it reports all 7 kills above as survivors [I, from the code]. Counting distinct messages per line, as `lane.py` does, is the fix.

## Killed by no program (for the list)
1. **Conjunct 1 of the counted row**, `(a != b) || (a == null)`: every nullable user predicate must hold its block atom (`n == NULL` and `n == NULL || n != NULL` are refused as predicates, probes `$S/test-mutator-d/probe/nores*.c` [R]). Two units of a non-null pointer cannot be held, so conjunct 2 fails wherever conjunct 1 does [I]. 17 survivors [R].
2. **The weak pair row** of two different predicates (record 0076 item 22): the held row of the second instance fails first (S64). 2 survivors [R]. The new `.vpr` pin is hand-made Viper, so it pins Silicon's behaviour on the row's text and kills no mutant of the lowering; the emission is held by the self-test's text case and the lint [I].

## Changed since report 1
`pred_pair_places_apart_first_holds_second.c`: with one unit of `nodes(NULL)`, dropping the cross row let the first instance's held row report in its place (two messages before and after), so it survived. The twin now folds no unit: the separation row on one path, the first instance's held row on the other; dropped, one error remains. Prediction (question 160): two `permission @ L105` -> two `@ L104` (I first wrote three; the held row's assumption ends the path, so the counted row is not reached). Passes both modes; its cross row is now killed [R].

## The `.vpr` pins (Audit L, item 3)
- `$S/test-mutator/L/tests/viper-smoke/pair_row_two_predicates_fail.vpr` (`error assert:assertion.false @ L37`: both predicates and one liveness cell over a non-null pointer; the pair row alone fails) and `pair_row_two_predicates.vpr` (`verified`: both null).
- **Both pass the harness** (`run_tests.py`, in `$S/l1t-wt`), and `--check-headers` is ok (13030) [R].
- **No lint covers that directory**: `check.sh` runs `lint_viper.py` on `build/vpr` and `build/vir-selftest` only (lines 146, 176) [R]. I did not run the lint on the two files.
- Probes, not filed: without the pair row the call fails as `precondition:insufficient.permission` (what S64 says the driver would call `internal`); `assert false` after the twin's call fails, so its state is not vacuous [R].

## For the install
Drafts in `$S/test-mutator/L/tests/`: 39 C files and the 2 `.vpr`; `$S/test-mutator/L/DELETE.txt` unchanged. Results: `$S/test-mutator-d/lane.all.jsonl`. No process of mine is running.
