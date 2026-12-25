# test-mutator-c, report 2 (S14 session 1): slow trees, the write-after-move pin, Commit 1's tests through the runner

**Outcome: 402 runs passed, 0 failed (123 files, both modes, long tier included); `--check-headers` 13642 of 13642 ok; no source line outside `tests/` changed after report 1.** [R] = run or read by me this session.

## The run [R]
`MEM_ONE=20G memrun python3 test-mutator-c/run1/timed.py -v -j 4 <run1/list.txt>` (run_tests.py's own `main`, wrapped only to print each test's wall time) on `W/build` of 21:57 (unchanged before and after), 22:17 to 22:43 New York: `402 passed, 0 failed, 0 skipped, native-ok runs: clang 82, GCC 82`, rc=0. Log `run1/run.log`, times `run1/time.log`.
Holds: all `tests/memory{,/negative}/own_walk_*`, `tests/long/memory{,/negative}/own_walk_*`, `own_list_loop_walk_keeps.c`, `own_list_loop_dispose_drop_node.c`, `pred_place_loop_owning_framed_leak.c` (the T-K programs), the 12 `viper-smoke/memory/s14_*`.

## Slow trees
Smaller first, then the rest to `tests/long/memory/`. Single runs in c23, 4 at a time (`slow/out*/summary.txt`), and the runner's time for BOTH modes:
| file | c23 s | both modes s | where | `timeout:` |
|---|---|---|---|---|
| `own_walk_tree_left_value` | 85 | 129 | memory | |
| neg `..._tree_left_value_unguarded` (NEW twin, `null-dereference` L22) | 82 | 166 | memory | |
| neg `own_walk_tree_two_down` (the two-node twin of the same positive) | 368 | 701 | long | 780 |
| `own_walk_items_fill_first` (NEW) / neg `..._items_payload_unset` (NEW, `leak`) | 21 / 24 | 64 / 69 | memory | |
| `own_walk_child_payload_set` / neg `..._child_payload_unset` | 265 / 405 | 433 / 628 | long | 540 / 840 |
| `own_walk_in_walk_sublist` (NEW) / neg `..._in_walk_sublist_two` (NEW, `leak`) | 30 / 43 | 63 / 80 | memory | |
| `own_walk_in_walk_other_subtree` / neg `..._in_walk_two_below` | 138 / 474 | 170 / 940 | long | 360 / 960 |
| `own_walk_return_in_sublist_walk` (NEW) / neg `..._sublist_walk_return_two` (NEW, `leak`) | 65 / 68 | 69 / 74 | memory | |
| `own_walk_return_in_inner_walk` / neg `..._inner_walk_return_two` | 112 / 303 | 266 / 573 | long | 360 / 660 |
| neg `own_walk_tree_search_two_down` | 46 | 116 | memory | |
- **Item 5's nested blocks and `t->left->value` stay tested in `tests/memory`:** `tree_left_value` (the read), and `items_payload_unset`, whose failing row is the nested block itself ("needs `t->items->rec->x` to have a value"): the walk is over a list and the block is over the node's own `items` list, a second predicate. The two-link TREE form of that row is long tier only.
- The smaller walk-in-walk pairs use a list of lists (two predicates), so "an inner walk of the SAME predicate" in tests/memory rests on `own_walk_inner_not_run`.
- The originals were not made smaller by cutting members: without `int value` the in-walk tree pair was still 105 / 485 s.
- A timeout is at least twice the c23 time under 4 runs, a whole minute, at least 360 (the range starts at 301).

## The write-after-move pin [R]
`negative/own_walk_limit_write_after_move.c` (`termination` at the `while`, L20; twin `own_walk_write_each.c`): as written before its first run.

## run_contracts [R] (`--sweep`, the walk positives with a `main`: `own_walk_append.c`, `own_walk_last.c`; no other new verified program has one)
- level 1: 2 same at -O0 and -O2, 0 stopped or different.
- level 2: **2 refused, does not build with the opt-in: "a value parameter used in a postcondition must be const"** (the walks' `ensures` name the parameters). Counted by the tool as 0 stopped or different. It is P2900's rule, not the walk's [I]; nothing changed. Say if the two positives should take `const` parameters.

## Not run
c++20 alone timings; the lane (`lane/run.sh`); the Part C and KEEPS sets (not in `$W`); the old computer.

## Counsel calls: none. Processes: none of mine left [R].
