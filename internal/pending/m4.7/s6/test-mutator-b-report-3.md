# test-mutator-b, report 3: Step 4, Part L's drafts (not run), and the default-argument pin

`$S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6`. Nothing is installed in `$W/tests`. [R] = read or run this session, [I] = inferred.

## Outcome
- `negative/pred_arg_reject_default_argument.cpp` is saved in `$S/test-mutator/A/tests/`: `@ L20`, with a sentence on where the message stands (question 160). The frozen `a2` binary prints its one error at line 20 [R].
- **Part L: 29 drafts in `$S/test-mutator/L/tests/`, 3 files in `L/DELETE.txt`. No verifier run of them yet** (no Silicon). Headers 13018 of 13018 ok in a copy of `l1-wt` with them; the 11 positives compile with gcc and clang `-Wall -Wextra -Werror` [R].
- I did let the encoder alone read them on `frozen/l1` (the `silicon_timeout` hook) [R]: all 28 programs that should encode do, and the pin file gives its five `unsupported_annotation` at the predicted lines (L30, L35, L40, L46, L51). That first reading found two faults of mine, mended before the drafts stood: recursions without `CERASTES_DECREASES`, and a tree as a predicate (M8, record 0070 item 1), so "a list and a tree" is not testable and is gone.

## Files (`L/tests/memory/`, twins in `negative/`)
| positive (verified) | twins: category @ line | pins |
|---|---|---|
| `pred_pair_append_places` | `_one_unit` permission @ L95; `_shared` permission @ L112; `_extra_unit` leak @ L85 | two places, recursion, both empty in one block |
| `pred_pair_append_params` | `_same_list` permission @ L90 | two plain parameters, both next pointers null |
| `pred_pair_push_all` | `_same_list` permission @ L89 | a place and a parameter |
| `pred_pair_swap` | `_value` precondition @ L82; `_same_place` permission @ L88 | getters over both places with `old` |
| `pred_pair_return` | `_one_unit` permission @ L64 | the pair at a return |
| `pred_pair_two_predicates` | `_same_pointer` permission @ L144; `_held_one` permission @ L136; `_leak_null` leak @ L112; `_extra_unit` leak @ L105 | S64's list |
| `pred_pair_strict_beside` | `_same_pointer` permission @ L90 | a predicate that does not hold for null |
| `pred_pair_destroy_both` | `_one_unit` permission @ L68 | the accepted way to give up two lists |
| `pred_place_two_instances` | `_lost` leak @ L37, L44, L51 (the retired file's program) | the retired pin's three forms |
| `pred_rec_pair_two_nulls` (moved from `negative/`) | `_one_unit` permission @ L76 | 805 |
| `pred_seq_pair_call_two_nulls` (moved) | `_one_unit` permission @ L66 | 805 |
| - | `negative/pred_pair_reject_places` rejected unsupported_annotation x5 | three instances, two predicates, one place twice, unequal places, two lone atoms |

**The two flips' edits** (each header says it): `&& a != b` removed from `nodes_pair`'s `requires` in both; in the rec one `e`'s instance is also unfolded (and `e` marked `[[maybe_unused]]` for the native compile).

`L/DELETE.txt`: `negative/pred_place_reject_second_instance.c`, `negative/pred_rec_pair_two_nulls.c`, `negative/pred_seq_pair_call_two_nulls.c`. No `twin:` line elsewhere names them [R: grep].

## Least sure [I]
- Failing proofs over heap predicates can take minutes here (report 1): the twins over `pred_pair_two_predicates` and `..._append_places` are the ones I would time first.
- `_extra_unit` twins: two leak rows can fail (S64); I expect one printed.
- The category of `_same_list` and `_shared`: the counted row's (`permission`), if no getter's precondition is checked first.

Generators: `$S/test-mutator-b/{gen_l.py (as it stands), fix_l.py (applied), L.v1 (the drafts before the encoder's reading)}`. No process of mine is running.

Next on resume: run Part L's set once on `frozen/l1` (when you say), then Step 2 (the mutation lane).
