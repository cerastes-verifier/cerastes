# S13: what the planning ran (2026-12-24)

Allowed by the owner (question 1201). Nothing of the repository or of M4.7's worktree was written; the Viper was read from M4.7's
frozen baseline of `6064d2ed` (`build/m4.7/s7/base/vpr`, which goes with that session). Pinned Silicon, `--exhaleMode=2`, four provers a
run, C23. `tools/deepen5.py` rewrites emitted Viper as the plan's item 17 says (depth per method: node variables with an inserted `unfold`,
definitions less frees, plus unfolded link chains; `SNAP=1` puts the deeper node in a local); `tools/loaded.py` and hand edits insert item 18's
`unfold`s. The scripts name the planning's scratch directory: models, not tools to run as they are.

**A mistake of the planning, for whoever counts limits:** for about two minutes this workstation ran 6 of its runs at once, where the owner
had allowed 4.

## 0. What the cold read changed

The first rule put each nested block right before its own link's held row and repeated no separation row. The reader (Opus, read only) found two wrong programs for which that ends in Silicon's own failure (exit 3) and not in a
row; both were then run:

| Program | Today | The first rule | The rule of the plan |
|---|---|---|---|
| `levels_shared.c` (one closed node under two parents of different levels) | `permission`, the held row | `fold.failed` (internal) | the held row, `permission` (C1) |
| `site_deep.c` (`both(s, n)`, `n` the second node of `s`) | `permission`, the held row | insufficient permission in the next guard | the separation row of the second level, `permission` (C2) |

It also found that opening `n` in the condition of a `switch` could turn an ordinary loop into a predicate loop: `loop_switch.c` verifies today (6.5 s), and the same loop with an `if` (`loop_if.c`) is refused
(`unsupported_statement`). Hence item 18's rule for a `switch` in a loop. The times of section 2 are the first rule's; with the plan's rule: the rotation 16.7 s, the double rotation 80.1 s
(44.7 s with written folds, run beside it), `own_tree_fold_written_deep.c` 44.9 s (41.9 s today), `own_tree_bst.c` 22.4 s (20.9 s). For nodes with one link the two rules write the same order.

## 1. The corpus

- 563 C23 programs hold a fold on demand. **Depth 2 everywhere** (no rule per function): 291 of them run, then stopped for the better rule: no
  positive broken, every other must-fail program at its category and line, the flips below. It showed one flaw: where a link was never
  given a value the nested rows add up to three errors at the same line (`own_list_create_next_unset.c`, `own_nodes_folder_new_items_unset.c`,
  `own_tree_result_nonnull_right_unset.c`): hence the flag cell in item 17's guard.
- **The rule per function** changes 85 of the 563; the other 478 stay byte for byte. All 85 were run (57 of them again after section 0's change, with the same result): 34 verify as before, 43 fail
  at exactly their category and line (two of them now at a nested row of the same line), 8 flip to `verified` (the plan's §1).
- **Time**, both versions on one machine under one load: 21 pairs,
  825 s against 799 s (1.03 times); the largest ratio 1.3 (31.6 and 41.0 s). Tree programs alone here: `own_tree_fold_written_deep.c` 36.0 and 38.3 s,
  `own_tree_bst.c` 17.3 and 18.2, `own_tree_join.c` 5.7 and 6.2, `own_tree_callarg_assign_local.c` 14.1 and 14.6.

## 2. Programs a user would write (`programs/`)

| Program | Result | Seconds |
|---|---|---|
| `rotate.c` (a right rotation), no fold written | verified | 14.8 |
| `rotate2.c` (the double rotation), no fold written | verified | 70.4 (`rotate2_written.c`, today's Viper with written folds: 45.1) |
| `swap.c` (the first two nodes), `third.c` (three nodes open) | verified | 10.8; 14.6 |
| `loaded_read.c`, `loaded_write.c`, `loaded_three.c` (three links in one condition), `loaded_tree.c`, `free_link.c` | verified | 8.8; 9.0; 11.4; 68.9; 14.5 |
| `loop_peek.c` (a consuming loop reads `n->next->value`) | verified | 10.7 (today: `permission` at the read) |
| `two_new.c` (two nodes from a constructor, linked, returned: item 17's opener (iii); the second is never dereferenced) | verified at depth 2 (today: `permission` at the `return`) | 5.9 |
| `two_new_lost.c` (a third node dropped) | `leak` | 6.1 |
| `rotate_wrong.c` (the old root dropped) | `leak` | 30.2 |
| `rotate2_shared.c` (one node under both links) | the sibling row, `permission` | 104.8 (depth 3 forced, under load) |
| `swap_cycle.c` (two nodes that point to each other) | the held row, `permission` | 18.0 |
| `loaded_read_null.c` | the null row of the read | 9.0 |
| `loaded_drop.c`, `loop_peek_skip.c` | `leak` | 10.6; 9.2 |

The `switch` condition (`own_list_limit_switch.c` with today's inserted `unfold` before the statement): verified, 5.6 s.

`SNAP=1` against `SNAP=0`: the double rotation 65.4 and 70.4 s, the rotation 19.5 and 14.8, the swap 10.5 and 10.8, three nodes 13.6 and 14.6: no
gain, so the plan keeps the expression (question 1206).
