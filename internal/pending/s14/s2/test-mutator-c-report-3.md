# test-mutator-c report 3 (S14 session 2): Commit E's tests on frozen e2

[R] = from output of this session. `c/` = build/s14/s2/test-mutator-c/, `E/` = build/s14/s2/test-mutator-b/E/.

## Outcome
Commit E is green on e2 in both modes: its 52 test files, and the 46 older must-fail tests whose Viper it changes (the 47th of il-analyst-l-b's list is the pin, which `E/tests/DELETE.txt` removes). The 46 give byte-identical verifier output on the base binary and on e2. Nothing is in `$W/tests`.

## What to move (when Commit 3 is cut)
- `E/tests/memory/*.c` and `E/tests/memory/negative/*.c` (52 files: test-mutator-b's 39 and 13 new) into `$W/tests/memory{,/negative}/`; delete `tests/memory/negative/own_walk_limit_block_site_contract.c`. Then `--check-headers` ([R] on the installed tree `c/wte2`: 14049 of 14049 ok).
- The two edited older tests (`own_walk_block_site_contract_unfold.c`, `_list.c`) are among the 39 and overwrite the committed files.

## The 13 new must-fail tests (from Audit E's programs; unused helpers and includes cut)
| file (`own_block_site_` + ...) | Audit E program | expect |
|---|---|---|
| rest_dropped | p/d2_rest_dropped | leak L20 |
| tree_right_dropped | p/d8_tree_right_replaced | leak L21 |
| third_node, _swapped | p4/y1_deep_{h_r,r_h} | permission L22 |
| third_node_tree, _tree_swapped | p4/y4_tree_deep_{h_r,r_h} | permission L23 |
| holder_first, holder_last | p/b2_holder_{first,last} | permission L22 |
| holder_first_result, holder_last_result | p/b2_holder_{first,last}_result | permission L22 |
| holder_after_push | p/b2_push_both | permission L25 |
| result_alias, _swapped | p/b5_result_alias{,_swapped} | permission L19 |

- Each has a `twin:` to a verified test of the set. No twin was written for them alone.
- **Lines set after the first run (8 files):** where the function has a `return`, the row is reported at the `return`; I had written the closing brace. Category as predicted in all 13; the headers say so.
- `p/b5_result_next*` is not in (it fails `lifetime` at the `return`, not at a site's row).

## Runs on e2 (`c/wte2`, rev bf7f057937, frozen/e2)
- [R] `c/run9.log`, 98 files (52 + 46), `-j 6`: 256 passed, 16 failed (the 8 files above, wrong line), 0 skipped; native-ok clang 36, GCC 36.
- [R] `c/run10.log`, the 8 corrected: 16 passed, 0 failed.
- [R] Output of each of the 46, one mode, base (frozen/base from base-wt) against e2: **46 same, 0 differ**, messages and notes included; 46 exit 1 (`c/pairs/`, `c/pairs.sh`). Category and line are also what run9 checks, both modes.
- [R] Over 60 s: four tree tests (`own_block_site_third_node_tree{,_swapped}.c`, `own_block_site_two_nodes_tree.c`, `own_walk_block_site_contract_tree.c`), longest 75 s; limit 300 s.
- [R] Also run, since the to-do lists it: the Viper of Commit 4's 14 sources on f3 and on e2 (28 files each) is identical, so none needs a rerun on E (`c/regen4-*`).

## Counsel, processes
No counsel calls. No process of mine is left. One more worktree to remove at the close: `c/wte2` (with `wt` and `wt3`).
