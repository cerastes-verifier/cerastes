# test-mutator-b, report 3: the K drafts on il-analyst-l-b's first build (S14 session 1)

**Outcome: no must-fail draft verifies (0 of 118 negative runs, and the four slow ones fail at their rows when given 1500 s). The encoder is wrong in no case I found. Four must-fail drafts, all tree walks, do not finish within Silicon's 300 s: they cannot go into `tests/memory` as they are.**

Binaries: a copy of `il-analyst-l-b/bin` in `test-mutator-b/kbin` (`cerastes` sha256 dd8b0d49...), dated 00:51Z; a later build of his is not covered. 4 runs at a time here through memrun. [R] throughout.

## Times
- 34 positives (68 runs): 367 s wall. 59 negatives (118 runs): 590 s (98 runs; my own `timeout 590` cut it) + 339 s for the other 20 and the 2 reruns of `nested_twice`. About 22 min in all.
- Corrected drafts rerun: 12 runs, 99 s, all as their headers. The four slow ones once more, c23, `--timeout=1500`: 333, 365, 451, 558 s.
- c23 and c++20 give the same errors in every draft.

## Corrections (question 160), each with a note in the draft's header
| Draft | Was | Is | Why the draft was wrong, by the record |
|---|---|---|---|
| `nested_twice` (and its twin `nested_twice_two`) | positive fails `invariant-preserved` at L24 | **program** changed: the inner walk's invariant carries `total`'s bounds; verifies | an inner loop keeps no value fact that its invariant does not state |
| `cycle_after` | `permission` | `lifetime`, `permission`, `permission` @ L53 | item 8 (copy of a pointer to a passed node); the store has its own row beside the give-back's |
| `cycle_then_loop` | `permission` @ L57 | `lifetime` L53, `permission` L53, L59 | the same, and item 7: the give-back's row at the later loop's brace |
| `head_read_lent` | `lifetime` @ L26 | `lifetime` @ L25 | item 8: the lent head is already read by `h != NULL` |
| `limit_inner_advance` | `leak`, `termination` | the same two and `permission` at the outer brace | items 6, 7: the inner kept walk gives back from where it began, so the outer invariant cannot hold. The two pre-registered lines were right |
| `limit_second_from_cursor` | the `while` line | the invariant's line | an entry row stands at the invariant |
| `nested_no_ensures` | the `return` line | the closing brace | the ordinary end row stands there |

The guesses that held: `handover_lent` `permission`, `break_payload_unset` `uninitialized`, `child_payload_unset` `leak`, `value_forgotten` `check`, `unguarded_count` `overflow`, `same_list` `termination`. The link row is what every two-node twin fails at, with its own text.

## Open: the cost of the tree walks
| Must-fail (only twin of its positive) | positive's time | its time |
|---|---|---|
| `child_payload_unset` (the one twin of the nested-block row) | 231 s (near the limit) | 365 s |
| `inner_walk_return_two` | 119 s | 333 s |
| `in_walk_two_below` | 97 s | 558 s |
| `tree_two_down` | 71 s | 451 s |
The default limit is 300 s; the long runs went 3 at a time, the others 4 at a time.
- A `postcondition` twin of each positive instead is no way out: `left_value_post` 125 s, `other_subtree_post` 161 s, `return_inner_post` 217 s, `child_set_post` over 300 s (`test-mutator-b/light/`).
- `tree_search_two_down` (added to K, 80 s): a second twin of `tree_search` for the link row with two links; it gives `tree_two_down`'s coverage, not a twin for `tree_left_value`.
- **My recommendation:** ask il-analyst-l-b for the cost first (6 to 7 thousand lines of Viper for the two-walk tree functions: the fold-on-demand and nested blocks over two links, per walk). If it stays, move K without the four slow negatives and their four positives (86 of 94 files), and record that item 5's nested blocks and T-P's `t->left->value` walk then have no test in `tests/memory`. `tests/long/` takes them with a `timeout:`, but a positive outside it still needs a twin outside it.

## Moving K
Copy `test-mutator/K/tests/memory/**` over `tests/memory/**`. One existing file is overwritten: `negative/own_list_loop_walk_keeps.c` (its `twin:`, `Pins:` and `Pre-registered` lines; its `expect:` line unchanged, and it matched). No other name collides [R]. 94 headers parse, every positive has an `error` twin (`hdr.py`, `twins.py`). Not run: the harness on the moved tree (`--check-headers`, native-ok), C and KEEPS, `viper_mutate.py`.
Generators: `gen_pos`, `gen_neg`, `gen_pin`, `gen_new`; `test-mutator-b/fix.py` applies the corrections from the logs and must follow a regeneration.

## Counsel calls: none. Processes: none left.

## All drafts
| Draft | expect | outcome | s (c23 / c++20) |
|---|---|---|---|
| `append` | verified | as header | 10 / 10 |
| `append_then_loop` | verified | as header | 19 / 18 |
| `block` | verified | as header | 7 / 7 |
| `break` | verified | as header | 9 / 9 |
| `break_later_loop` | verified | as header | 8 / 8 |
| `child_payload_set` | verified | as header | 232 / 230 |
| `dispose_after` | verified | as header | 9 / 9 |
| `do_once` | verified | as header | 7 / 6 |
| `found_then_insert` | verified | as header | 8 / 8 |
| `head_read_after` | verified | as header | 7 / 7 |
| `holder_count` | verified | as header | 7 / 7 |
| `in_walk_other_subtree` | verified | as header | 99 / 96 |
| `last` | verified | as header | 5 / 5 |
| `nested` | verified | as header | 5 / 5 |
| `nested_alloc` | verified | as header | 5 / 5 |
| `nested_break` | verified | as header | 5 / 5 |
| `nested_continue` | verified | as header | 5 / 5 |
| `nested_twice` | verified | program corrected, then as header | 6 / 6 |
| `payload_set` | verified | as header | 7 / 7 |
| `return` | verified | as header | 5 / 5 |
| `return_after_break` | verified | as header | 5 / 6 |
| `return_before_place` | verified | as header | 5 / 5 |
| `return_head` | verified | as header | 4 / 4 |
| `return_in_inner_walk` | verified | as header | 118 / 119 |
| `return_inner_loop` | verified | as header | 5 / 5 |
| `same_cursor` | verified | as header | 8 / 8 |
| `saved_next` | verified | as header | 4 / 4 |
| `switch` | verified | as header | 4 / 4 |
| `tree_left_value` | verified | as header | 71 / 70 |
| `tree_leftmost` | verified | as header | 7 / 7 |
| `tree_search` | verified | as header | 18 / 17 |
| `two` | verified | as header | 9 / 9 |
| `two_lists` | verified | as header | 8 / 8 |
| `write_each` | verified | as header | 4 / 4 |
| neg `own_list_loop_walk_keeps` | leak @ L26 | as header | 7 / 7 |
| neg `append_early` | leak @ L51 | as header | 11 / 11 |
| neg `block_freed` | permission @ L32 | as header | 8 / 8 |
| neg `break_freed` | permission @ L36 | as header | 7 / 7 |
| neg `break_payload_unset` | uninitialized @ L30 | as header | 18 / 20 |
| neg `child_payload_unset` | leak @ L33 | TIMEOUT at 300 s; as header at 1500 s (c23, 365 s) | 300 / 301 |
| neg `continue_freed` | permission @ L37 | as header | 8 / 8 |
| neg `cycle_after` | lifetime @ L53, permission @ L53, permission @ L53 | corrected, then as header | 8 / 9 |
| neg `cycle_then_loop` | lifetime @ L53, permission @ L53, permission @ L59 | corrected, then as header | 11 / 12 |
| neg `do_once_freed` | permission @ L30 | as header | 6 / 6 |
| neg `freed_before_give_back` | permission @ L51 | as header | 7 / 7 |
| neg `handover_lent` | permission @ L37 | as header | 7 / 7 |
| neg `head_read_lent` | lifetime @ L25 | corrected, then as header | 7 / 8 |
| neg `in_walk_two_below` | leak @ L32 | TIMEOUT at 300 s; as header at 1500 s (c23, 558 s) | 300 / 301 |
| neg `inner_loop_return_post` | postcondition @ L26 | as header | 7 / 7 |
| neg `inner_walk_return_two` | leak @ L29 | TIMEOUT at 300 s; as header at 1500 s (c23, 333 s) | 301 / 301 |
| neg `later_return_cycle` | permission @ L36 | as header | 6 / 6 |
| neg `limit_cond_assign` | rejected cerastes-unsupported_statement @ L20 | as header | 0 / 0 |
| neg `limit_conditional_cursor` | leak @ L21 | as header | 8 / 8 |
| neg `limit_copy` | leak @ L43 | as header | 9 / 9 |
| neg `limit_cursor_after_enclosing` | rejected cerastes-unsupported_statement @ L22 | as header | 0 / 0 |
| neg `limit_cut_by_address` | leak @ L31, permission @ L32 | as header | 6 / 6 |
| neg `limit_cut_spare_empty` | leak @ L36, permission @ L37 | as header | 11 / 12 |
| neg `limit_filter` | leak @ L24 | as header | 6 / 6 |
| neg `limit_found_pointer` | rejected cerastes-unsupported_statement @ L20 | as header | 0 / 0 |
| neg `limit_goto` | leak @ L22 | as header | 5 / 5 |
| neg `limit_handover` | leak @ L28 | as header | 7 / 7 |
| neg `limit_holder_chain_cond` | rejected cerastes-unsupported_statement @ L24 | as header | 0 / 0 |
| neg `limit_inner_advance` | termination @ L20, leak @ L27, permission @ L28 | corrected, then as header | 7 / 6 |
| neg `limit_insert_if_not_found` | permission @ L44 | as header | 9 / 9 |
| neg `limit_link_pointer` | rejected cerastes-unsupported_statement @ L20 | as header | 0 / 0 |
| neg `limit_mutual` | leak @ L32, leak @ L33 | as header | 6 / 6 |
| neg `limit_mutual_selflink` | leak @ L26 | as header | 6 / 6 |
| neg `limit_relink` | leak @ L22 | as header | 5 / 5 |
| neg `limit_return_head_inside` | rejected cerastes-unsupported_statement @ L20 | as header | 0 / 0 |
| neg `limit_same_list` | termination @ L20 | as header | 17 / 17 |
| neg `limit_second_from_cursor` | permission @ L28 | corrected, then as header | 9 / 8 |
| neg `limit_store_alias` | leak @ L25, permission @ L26 | as header | 4 / 4 |
| neg `limit_unguarded_count` | overflow @ L21 | as header | 5 / 5 |
| neg `limit_value_forgotten` | check @ L24 | as header | 7 / 7 |
| neg `nested_no_ensures` | leak @ L37 | corrected, then as header | 6 / 7 |
| neg `nested_not_carried` | leak @ L49 | as header | 5 / 5 |
| neg `nested_twice_two` | leak @ L37 | as header (program corrected before its run) | 8 / 8 |
| neg `no_advance` | termination @ L20 | as header | 6 / 6 |
| neg `outer_spins` | termination @ L19 | as header | 4 / 4 |
| neg `payload_unset` | leak @ L32 | as header | 7 / 7 |
| neg `return_after_break_post` | postcondition @ L26 | as header | 5 / 5 |
| neg `return_cursor` | leak @ L22 | as header | 5 / 5 |
| neg `return_freed` | permission @ L29 | as header | 5 / 5 |
| neg `same_cursor_two` | leak @ L38 | as header | 10 / 10 |
| neg `switch_freed` | permission @ L34 | as header | 7 / 7 |
| neg `tree_subtree_lost` | leak @ L29 | as header | 10 / 10 |
| neg `tree_two_down` | leak @ L29 | TIMEOUT at 300 s; as header at 1500 s (c23, 451 s) | 300 / 301 |
| neg `two_before_break` | leak @ L27 | as header | 7 / 7 |
| neg `two_before_return` | leak @ L25 | as header | 8 / 8 |
| neg `two_lists_freed` | permission @ L37 | as header | 9 / 9 |
| neg `two_per_iteration` | leak @ L49 | as header | 7 / 7 |
| neg `unset_after` | permission @ L56 | as header | 8 / 8 |
| neg `wrong_ensures` | postcondition @ L31 | as header | 7 / 7 |
| neg `tree_search_two_down` (added) | leak @ L32 | as header | 81 / 79 |
