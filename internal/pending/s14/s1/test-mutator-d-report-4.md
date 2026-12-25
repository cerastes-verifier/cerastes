# test-mutator-d report 4 (S14 session 1): the walk mutation lane of Commit 1

[R] = from output of this session. Lane: frozen k2 (Commit 1's source), copies of the tests as of 04:03Z (lane/t), 4 jobs, 04:04 to 05:05Z. Results: lane/walk-mutants.jsonl, analysis.txt, rowdrop.txt.

## First: does a dropped or moved give-back, a dropped step or a dropped link row survive where it should be seen? [R]
No must-verify test survives a dropped give-back (61 of 61 killed) or a dropped back-edge step (47 of 47). Every must-fail test that fails on a link row (9) kills that link row's mutant (9 of 9). The exceptions:
1. **A gap, now closed by a draft:** 3 positives keep a dropped step in a return landing (return_behind_inner, return_in_sublist_walk, return_inner_loop), and 2 negatives do too. All 5 are equivalent mutants: the `return` stands before the advance, so the step's guard is false. So NO test needed a landing step. Draft pair drafts/own_walk_return_inner_loop_advanced{,_post}.c (return behind `n = n->next`): verified / `postcondition` @ L27 in c23 and c++20 on k2; on the positive all 6 walk mutants are killed (give-back dropped 2, moved 2, step 2).
2. **Moved give-back, 15 of 56 survive in positives** (41 in all): each block moves one Viper statement, past something that needs nothing of the list (an overflow or pointer assert, `res :=`, `}`, the other list's give-back). The dropped mutant of the same block is killed in all 15.
3. **Four negatives report the same category and line with their whole failing unit dropped:** payload_unset and items_payload_unset (step dropped: the token row `forperm t: Ref [t.tok]` reports), return_freed and later_return_cycle (give-back dropped: the rows of the `return` report). Dropping ONLY the payload row loses the error, so those two rows are pinned.

## Counts [R]
100 cases (106 listed, 6 `rejected`), 448 mutants: 324 killed, 124 survivors, 0 invalid.
| class | mutants | killed | survivors | what the survivors are |
|---|---|---|---|---|
| give-back dropped | 136 | 130 | 6 (all negatives) | 2 of item 3; limit_block_site_contract, limit_cut_spare_empty (the error is the lent list itself); return_cursor (behind `assert false`); two_lists_freed (the other list's) |
| give-back moved | 124 | 83 | 41 (15 pos, 26 neg) | item 2 |
| step dropped | 116 | 98 | 18 | 5 equivalent (item 1); 13 negatives whose error stays |
| link row dropped | 66 | 9 | 57 (negatives) | steps the test does not fail at (positives get none) |
| w_c dropped | 6 | 4 | 2 (negatives) | the link row fails first |

## Rows of record items 5 to 7 (failing row of each must-fail test, then that row alone dropped) [R]
| row | killed by | note |
|---|---|---|
| 5.2 link | two_before_break, two_before_return, two_per_iteration, same_cursor_two, nested_twice_two, in_walk_sublist_two, sublist_walk_return_two, return_behind_inner_two, tree_search_two_down | 9 of 9 lose `leak` |
| 5.3 nested block / 5.4 payload | items_payload_unset / payload_unset | lost |
| 5.1 block rows of the step's fold | none | no walk program can free or move the passed node (refused); lint and self-test only [I] |
| 5.4 liveness | fixture s14_walk_step_liveness_fail | |
| 6 K1 row | limit_inner_advance, return_cursor | lost |
| 6 own shape, backstops, wrapper | fixtures own_back_edge, outer_own_shape, end_row, loop_back_edge, wrapper_row | no program reaches them |
| 7 fold-on-demand rows | cycle_after, cycle_then_loop, later_return_cycle, unset_after | lost (cycle_after: the fold fails) |
| 7 "block freed" row (`tok`) | none alone | 8 tests (block_freed, break_freed, continue_freed, do_once_freed, freed_before_give_back, return_freed, switch_freed, two_lists_freed): with it gone the next row (member permissions) reports the same category and line, so it decides the message only |
| 7 held, liveness | fixtures s14_walk_giveback_held_fail, _liveness_fail | |

## Not done
- The 7 long-tier walk tests (slow trees; the tool stops Silicon at 300 s); Commit 2's C set (not in the tree when the copies were made); native-ok of the draft positive.
- The tool counts item 1's equivalent mutants: `live_steps` goes by line order, and a landing stands behind all loop text. A repair in viper_mutate.py with its self-test is mine if wanted.
- Counsel calls: none.
