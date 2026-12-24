# test-mutator report 1 (S13 session 1): the drafts of Parts F and V

**Outcome.** Drafts in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/test-mutator/F/` and `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/test-mutator/V/` (each: `tests/`, `doc/` for F, `DELETE.txt`); `$W/tests` untouched. Generators `gen_F.py`, `gen_V.py` (edit these, then `rm -rf F/tests` / `V/tests` and run again; `treecheck.sh F V`, `native.sh <dir>`, `table.py F|V`).
F: 17 new positives and 30 new negatives in tests/memory, 1 long positive and its long twin, 7 flips, 4 doc files written and 1 deleted. V: 2 flips, 16 new positives, 31 new negatives. (Rows in the tables.)

## What was checked [R]
- `run_tests.py --check-headers` over a copy of the tree with F and V installed: 13150 of 13150 headers ok, no positive without a twin (`treecheck.sh F V`).
- gcc 15 / clang 21, both modes, `-Wall -Wextra -Werror`: every positive clean; the only draft that warns is the negative `own_via_unset_link_beside_lists.c` (the unset read itself).
- Frozen base (76b9c7b7ae), C23 only, through memrun: every F and V draft once (column "today"). Every F positive fails today only with the one-node `permission` rows; 17 of them were also run with today's mend (written folds, `mended/`): all 17 verify, so nothing else is wrong in them. Not run: V positives with a mend, the flips with a mend (the planning ran the programs), C++20, any doc example, anything under the new rule (no build).
- Base times are from a loaded machine (load 70 to 135): no time in the tables is a measurement.

## Probes for question 1208: a payload of the FIRST node handed over by a block site (older than S13) [R]
Programs `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/test-mutator/probes/probe_call.c` (`take(s, r)`, `r = s->entries->rec`) and `probe_return.c` (`return r` under `ensures(out, owns(s) && owns(out))`); `memrun timeout 300 <base>/cerastes verify <file> --std=c23`:
```
probes/probe_call.c:35: error: lifetime: uses `r` after the object it points to may have ended
rc=1 secs=46
cerastes: error: probes/probe_return.c:19: internal check: Silicon's own check of the postcondition of `give` (cerastes bug: Postcondition of f_give__1 might not hold. There might be insufficient permission to access loc(block_of(res), -1).tok (program.vpr@43.11--43.2348))
rc=3 secs=43
```
So: the call reports `lifetime` (a false text, exit 1); the return is **exit 3** (Silicon's own postcondition check). The call form is pinned as the record's listed limit (`F/.../own_deep_limit_root_payload_site.c`, `lifetime`, matches the base). The return form cannot be a test. **Decision needed:** the row at the root (advisor finding 1) or a line in `m8.md`; with the row, that pin's category changes to `permission` and a return twin can be added.

## Questions / findings for the orchestrator
1. **(i), the unset link beside two lists: "one error" is likely wrong.** Today the chain read `n->next->value` of a never-written link reports THREE errors at the line: `null-dereference`, `permission`, `uninitialized` (`V-logs/own_via_unset_link_beside_lists.c23.log`) [R]. Item 18 adds an `unfold` and no row, so I expect the same three after it [I]. The draft registers one `uninitialized` as you asked; it should be corrected at its first run (question 160), or the record should say otherwise. Silicon runs with `--numberOfErrorsToReport 0`, so every failing row of the read is printed.
2. `node_free(t->left)` (a link passed to a block-site parameter) is refused today with `unsupported_expression` "use of a variable that is not declared here" (exit 2): pinned as `rejected`, but the text is wrong for a user (an m8 line?) [R].
3. `stack_push(s, s->head->value)` is today a rejection (0076 item 20), not `permission`: pinned as `rejected` [R].
4. A chain through `(void *)` casts is refused on the cast itself; the cast pin uses `(const struct node *)` (today `permission`) [R]. Whether EDG keeps that cast node for item 18's reader shows only on the Part V build.
5. Existing refusals already pinned, no new test: `own_tree_reject_callarg_deep.c` (`tree_dispose(t->left->left)`), `own_tree_reject_store_target_deep.c` (`t->left->left = f(...)`); also `own_list_limit_contract_reads_first`/`invariant_reads_first`/`own_list_requires_reads_below_head` (contract reads), `own_list_unfold_assigned_in_cond`, `own_list_limit_comma/conditional` (variable forms).
6. "A written fold stays one node deep" (1204) is pinned by the new `own_deep_tree_written_order.c` and, unchanged, by `own_list_fold_two_deep_wrong_order.c`.
7. The double rotation goes to `tests/long/memory/` with `timeout: 360` (plan's "about 80 s": it is under the 300 s the tier is for; the plan says long). Its twin (`m->right = l`) is long too.
8. Cap: `own_deep_cap_eight.c` / `own_deep_limit_cap_nine.c` (heap nodes built in `main`; with written folds the eight-node one takes 64 s here under load). No tree cap pin (4 deep): add one only if wanted.

## Changed `twin:` lines
No existing negative's `twin:` line changes. The 9 flipped files lose their own `twin:` line (they are positives now). Positives that lose their only twin get a new one: `own_list_fold_two_deep_call.c` <- `own_deep_call_second_freed.c`; `own_list_loop_entry_two_deep.c` <- `own_deep_entry_link_dangling.c`; `own_tree_fold_written_deep.c` <- `own_deep_tree_written_order.c`. (`fold_two_deep`, `backedge_two_deep`, `folder_wrap`, `push`, `limits_mended` keep older twins.)

## Pages: what changes (invariant 8; the orchestrator's files)
- `tutorial/lists.adoc` l.234 and l.271-296: "closes one node back, not two"; `lists_owning_second.c` loses its `CERASTES_FOLD` line (tag `second`; the console line "verified (7 functions; ...)" stands). The error example becomes `lists_owning_second_unset_error.c` (tag `second`, `stack_insert_second`, void; `uninitialized` at the closing brace, **line 66**); the message text of the console line comes from the build.
- `tutorial/trees.adoc` l.147-151: the `folder_wrap` sentence and its fold; `trees_folders.c` loses l.71; "verified (6 functions; ...)" stands.
- `memory.adoc` l.2906-2930: `owning_list.c` loses l.49; the prose naming `CERASTES_FOLD(cerastes_owns_block(a))` ("but not the node below it") and the bullet "It closes one node back".
- `annotations.adoc` l.1157-1180: prose about depth; `fold_list.c` unchanged.
- `error-messages.adoc` l.774-800 and the quoted output at l.857 (`permission_payload_shared_error.c`): the "one node back" wording (from the build).

## Part F drafts
(N/ = tests/memory/negative/, M/ = tests/memory/, LONG/ = tests/long/memory/, EX/ = doc examples; a twin column names the positive.)
| file | expected | today (frozen base, C23) | twin of | pins |
|---|---|---|---|---|
| EX/memory/owning_list.c | verified | not run |  | (doc example) |
| EX/tutorial/lists_owning_second.c | verified | not run |  | (doc example) |
| EX/tutorial/lists_owning_second_unset_error.c | uninitialized L66 | not run |  | (doc example) |
| EX/tutorial/trees_folders.c | verified | not run |  | (doc example) |
| LONG/negative/own_deep_rotate_left_right_shared.c | permission L32 | permission L26, permission L32 | own_deep_rotate_left_right | the double rotation that puts one node under both links of the new root: the sibling row |
| LONG/own_deep_rotate_left_right.c | verified | permission L26, permission L32 |  | 0073 item 17: the double rotation of a tree with no written fold: three nodes open at the return (about 80 s alone) |
| N/own_deep_backedge_second_released.c | permission L42 | permission L42 | own_list_loop_backedge_two_deep_missing | 0073 item 17 at a back edge: on one path the second node `k` is handed to `list_release`, `n->next` dangles: the back edge's nested fold of `k` bel... |
| N/own_deep_call_second_also_site.c | permission L36 | permission L36 | own_deep_call_site_beside | 0073 item 17 (C2) at a call: `both(s, m)` with `m` the second node of the list of `s`: `both` would get it twice; the separation row of the second ... |
| N/own_deep_call_second_freed.c | permission L43 | permission L43 | own_list_fold_two_deep_call | 0073 item 17 at a call: the second node `m` is freed before `stack_push` takes the list: the call's nested fold of `m` below `n` cannot take `m`'s ... |
| N/own_deep_call_second_unset.c | uninitialized L42 | permission L42 | own_list_fold_two_deep_call_missing | 0073 item 17: a new second node whose value is never set: at the call the nested fold of `m` below `n` reports the value row of the nested level; a... |
| N/own_deep_chain_in_main_first_unset.c | uninitialized L44 | permission L44 | own_deep_chain_in_main | the node at the far end of the chain (two nodes below the one handed over) has no value: the value row of the third level |
| N/own_deep_create_second_unset.c | uninitialized L37 | permission L37 | own_list_create_chain_open | 0073 item 17 at a constructor's return: the second of the two new nodes has no value: the nested fold of `m` below `n` reports the value row of the... |
| N/own_deep_entry_link_dangling.c | permission L26 | permission L26 | own_list_loop_entry_two_deep | 0073 item 17 at a loop's entry: the third node is freed, so the SECOND node's link dangles: the entry's nested fold below `m` cannot take `k`'s blo... |
| N/own_deep_entry_second_unset.c | uninitialized L23 | permission L23 | own_list_loop_entry_two_deep_missing | 0073 item 17 at a loop's entry: a new second node with no value is open when the loop begins: the entry's nested fold reports the value row at the ... |
| N/own_deep_folder_two_items_shared.c | permission L46 | permission L46 | own_deep_folder_two_items | the second item (two nodes below the folder) owns the same folder as the first: the first owner consumed it, so the second owner's nested fold cann... |
| N/own_deep_folder_wrap_size_unset.c | uninitialized L38 | permission L38 | own_nodes_folder_wrap_no_fold | 0073 item 17 between structures that own each other: `folder_wrap` leaves `i->size` unset: the nested fold of the item below the folder reports the... |
| N/own_deep_join_shared_deep_left.c | permission L33 | permission L33 | own_deep_join | 0073 item 17 (C1), the other member order: `x` under `t->right` and, a level lower, under `t->left->left` |
| N/own_deep_join_shared_deep_right.c | permission L33 | permission L33 | own_deep_join | 0073 item 17 (C1): one closed node `x` under `t->left` and, a level lower, under `t->right->left`: the nested fold of the right link consumes what ... |
| N/own_deep_limit_cap_nine.c | permission L81 | permission L81 | own_deep_cap_eight | 0073 item 17, LISTED LIMIT: nine open nodes: the depth is capped at eight, so the last node is not folded: the held row of the eighth level (a writ... |
| N/own_deep_limit_open_after_call.c | permission L31 | permission L30 | own_deep_call_gives_back | 0073 item 17, LISTED LIMIT: after the call that takes the list of `n` and gives it back, the open `m` is inside `n`'s list again, so `m->value` is ... |
| N/own_deep_limit_root_payload_site.c | lifetime L40 | lifetime L40 | own_deep_payload_beside_site | 0073 item 17, LISTED LIMIT (older than S13, question 1208): `take(s, r)` with `r` the record of the list's FIRST node: the fold of that node takes ... |
| N/own_deep_link_calloc_twice.c | leak L32 | leak L32, permission L32 | own_deep_link_calloc | a second `calloc` into the same link drops the first block: the nested fold takes only what the links point to, so the first block is a leak |
| N/own_deep_loop_return_second_released.c | permission L39 | permission L39, permission L44 | own_deep_loop_return | the second node is handed to `list_release` before the `return` inside the loop: the nested fold below `n` cannot take its block at that return |
| N/own_deep_payload_record_also_site_call.c | permission L44 | permission L44 | own_deep_payload_beside_site | 0073 item 17 (C2, payloads) at a call: `take(s, r)` with `r` the record of the list's SECOND node: the nested fold would fold the record away: the ... |
| N/own_deep_payload_record_also_site_return.c | permission L44 | permission L44 | own_deep_payload_beside_site | 0073 item 17 (C2, payloads) at a `return`: the record of the second node is handed back beside the shelf that still holds it |
| N/own_deep_payload_second_freed.c | permission L27 | permission L27 | own_deep_payload_second | the record is freed and `m->data` keeps pointing to it: the nested fold of `m` reports the payload's block row |
| N/own_deep_push_given_node_kept.c | permission L29 | permission L29 | own_deep_push_given_node | 0073 item 17 (C2) at a `return`: the second node of the list `s->head` owns is also handed back by the block site over `n`: the separation row of t... |
| N/own_deep_return_second_freed.c | permission L31 | permission L31 | own_list_fold_two_deep_missing | 0073 item 17: the second node `m` is freed, `n->next` dangles: at the return the nested fold of `m` below `n` cannot take `m`'s block (the block ro... |
| N/own_deep_rotate_left_cycle.c | permission L28 | permission L25, permission L28 | own_deep_rotate_left | the left rotation that leaves `t->right` pointing at `r` while `r->left` points at `t`: a cycle of two, which no finite depth closes: the held row ... |
| N/own_deep_rotate_right_lost_root.c | leak L25 | leak L25 | own_deep_rotate_right | the rotation without `l->right = t`: the old root is still open and not below the result: it is not folded away, it is a leak |
| N/own_deep_swap_cycle.c | permission L36 | permission L32, permission L36 | own_deep_swap_first_two | the swap without `n->next = m->next` (the rest is null, so nothing is dropped): the two nodes point to each other: a cycle of two, `permission` at ... |
| N/own_deep_three_nodes_third_lost.c | leak L37 | permission L32, permission L36 | own_deep_three_nodes | the second node's `next` is set to null: the open third node is below nothing, so no nested fold reaches it: a leak |
| N/own_deep_tree_third_freed.c | permission L31 | permission L25, permission L31 | own_tree_fold_deep_missing | 0073 item 17 over a tree: the third node `ll` is freed and `l->left` dangles: the return's nested fold of `ll` (below `l` below `t`) cannot take it... |
| N/own_deep_tree_two_links_below.c | permission L28 | permission L25, permission L28 | own_deep_tree_swap_below | both members of the second node point to one subtree (`l->right` was null): the sibling row of the nested level |
| N/own_deep_tree_written_order.c | permission L28 | permission L25, permission L28 | own_tree_fold_written_deep | 0073 item 17 and answer 1204: a WRITTEN fold closes exactly the node it names: `CERASTES_FOLD(cerastes_owns_block(l))` while `ll` is open is `permi... |
| N/own_deep_two_new_lost.c | leak L35 | permission L34 | own_deep_two_new | a third node from the constructor that nothing links: `leak` (the nested fold takes only the nodes below the one handed over) |
| M/own_deep_call_gives_back.c | verified | permission L30 |  | 0073 item 17: `touch` takes the list of `n`, which the call's nested fold closes over the open `m`, and gives it back; `n->next` is loaded again to... |
| M/own_deep_call_site_beside.c | verified | permission L52 |  | 0073 item 17 (C2): a call hands over a stack with two open nodes and a block of its own: the separation rows of every level pass |
| M/own_deep_cap_eight.c | verified | permission L75 |  | 0073 item 17, the cap: eight open nodes of a one-link list are handed over at once (the deepest a one-link list allows) |
| M/own_deep_chain_in_main.c | verified | permission L45 |  | 0073 item 17 at a call: a chain of three new nodes built in `main` with no written fold: the depth is three |
| M/own_deep_folder_two_items.c | verified | permission L46 |  | 0073 item 17 between structures that own each other, three deep: a folder over two new items, the second under the first, and the first owning the ... |
| M/own_deep_join.c | verified | permission L33 |  | 0073 item 17: two new nodes, one under the other, joining two subtrees at two levels; the pair of instances in `requires` are two different trees |
| M/own_deep_link_calloc.c | verified | permission L31 |  | 0073 item 17, the opener by a store of a call's result into a link: the new node has no variable, the fold on demand closes it below `n` |
| M/own_deep_loop_return.c | verified | permission L27, permission L32 |  | 0073 item 17 at a `return` inside a loop (and at its back edge): two nodes are open when the function returns from the body |
| M/own_deep_payload_beside_site.c | verified | permission L49, permission L72 |  | 0073 item 17 (C2, payloads): a fresh record handed over by a block site beside a shelf with two open entries, at a call and at a `return`: the payl... |
| M/own_deep_payload_second.c | verified | permission L28 |  | 0073 item 17 over a payload: the second node's record is freed and its member cleared; the nested fold of the second node takes the null payload |
| M/own_deep_push_given_node.c | verified | permission L29 |  | 0073 item 17, the opener by a block site in `requires`: the parameter `n` is never dereferenced; the fold on demand closes it below the new head |
| M/own_deep_rotate_left.c | verified | permission L25 |  | 0073 item 17: the left rotation, the mirror of own_deep_rotate_right.c: the nested link is the second member |
| M/own_deep_rotate_right.c | verified | permission L25 |  | 0073 item 17: the right rotation of a binary tree with no written fold: two nodes open at the return, the old root now below the new one |
| M/own_deep_swap_first_two.c | verified | permission L33 |  | 0073 item 17: the first two nodes of a stack swapped with no written fold: the node that was second is now above the one that was first |
| M/own_deep_three_nodes.c | verified | permission L32, permission L35 |  | 0073 item 17: three nodes open at the return (the depth is three): the third one is written |
| M/own_deep_tree_swap_below.c | verified | permission L26 |  | 0073 item 17 over a tree: the two children of the second node are swapped; the nested fold of `l` finds two different subtrees |
| M/own_deep_two_new.c | verified | permission L32 |  | 0073 item 17, the opener by a call's result: two nodes from a constructor, linked and returned; `b` is never dereferenced, so it is counted only as... |
| M/own_list_create_chain_open.c | verified | permission L38 |  | 0073 item 17 at the return of a constructor: two new nodes are open, the second linked under the first, and the fold on demand closes both |
| M/own_list_fold_two_deep_call_missing.c | verified | permission L40 |  | 0073 item 17 at a call: `n` and `m` are both open at `stack_push(s, v)` and the fold on demand closes both; no written fold |
| M/own_list_fold_two_deep_missing.c | verified | permission L28 |  | 0073 item 17: a reader two nodes deep with no written fold: the return's fold on demand closes `n` and, below it, `m`; kept under its old name (the... |
| M/own_list_loop_backedge_two_deep_missing.c | verified | permission L35 |  | 0073 item 17 at a back edge: the body opens the new `n` and the node after it and the back edge's fold on demand closes both; no written fold |
| M/own_list_loop_entry_two_deep_missing.c | verified | permission L26 |  | 0073 item 17 at a loop's entry: `m` is still open when the loop begins and the entry's fold on demand closes it below `n`; no written fold |
| M/own_nodes_folder_wrap_no_fold.c | verified | permission L39 |  | 0073 item 17 between structures that own each other: `folder_wrap` returns with the folder and the item open and the fold on demand closes the item... |
| M/own_tree_fold_deep_missing.c | verified | permission L30 |  | 0073 item 17 over a tree: a reader three nodes deep with the written fold of `ll` only: the return's fold on demand closes `l` and `t` |

## Part V drafts
| file | expected | today (frozen base, C23) | twin of | pins |
|---|---|---|---|---|
| N/own_via_check_wrong.c | check L23 | permission L22 | own_via_check | 0073 item 18: the check through the chain is false for some value |
| N/own_via_compound_overflow.c | overflow L19 | permission L19 | own_via_compound | 0073 item 18: the bound of the write through the link removed: the `+=` overflows at the boundary |
| N/own_via_cut_dropped.c | leak L34 | permission L29 | own_via_cut | the moved-out list is not disposed of: `leak` |
| N/own_via_free_link_kept.c | permission L22 | permission L19 | own_via_free_leaf | 0073 item 18: the freed link is not cleared: the return's hand-over meets a dangling link |
| N/own_via_free_link_not_leaf.c | leak L23 | permission L19 | own_via_free_leaf | 0073 item 18: the second test is gone, so `free(t->left)` drops its right subtree: `leak` |
| N/own_via_if_or_null.c | null-dereference L18 | null-dereference L18 | own_via_if_and | 0073 item 18: `||` instead of `&&`: the read runs where the link is null |
| N/own_via_limit_address_of_chain.c | null-dereference L22, permission L23 | null-dereference L22, permission L23 | own_via_read | LISTED LIMIT (0073 'Not built'): `&n->next->value` gets no `unfold`: the pointer is formed into a closed node and the read through it fails (as own... |
| N/own_via_limit_cast_chain.c | permission L22 | permission L22 | own_via_read | LISTED LIMIT (0073 'Not built'): a chain through a cast is not opened |
| N/own_via_limit_comma_chain.c | permission L22 | permission L22 | own_via_read | LISTED LIMIT (0073 'Not built'): a chain through a comma expression is not opened |
| N/own_via_limit_conditional_chain.c | permission L22 | permission L22 | own_via_read | LISTED LIMIT (0073 'Not built'): a chain through a conditional expression is not opened |
| N/own_via_limit_global_chain.c | permission L54 | permission L54 | own_via_read | LISTED LIMIT (0073 'Not built'): a chain that starts at a global is not opened |
| N/own_via_limit_holder_in_holder.c | permission L51 | permission L51 | own_via_read | LISTED LIMIT (0073 'Not built'): a chain through a holder in a holder, `a->s->head->value`, is not opened |
| N/own_via_limit_loop_cond_holder_chain.c | permission L25 | permission L25 | own_via_read | LISTED LIMIT (0073 item 18): a chain that starts at a holder in a loop's condition is not opened |
| N/own_via_limit_loop_holder_chain.c | permission L27 | permission L27 | own_via_read | LISTED LIMIT (0073 item 18): a chain that starts at a holder is not opened inside a loop |
| N/own_via_limit_switch_loop_not_held.c | permission L51 | permission L51 | own_via_switch_loop_open | LISTED LIMIT (question 1207): a `switch` in a loop over a node that the invariant does not hold and that is closed when the loop begins is not opened |
| N/own_via_loop_peek_skip.c | leak L29 | permission L22 | own_via_loop_peek | the loop drops the rest of the list: `n = NULL` in place of `n = next` |
| N/own_via_new_second_unset.c | uninitialized L27 | uninitialized L27, permission L29 | own_via_new_second | the new node's value is never set: the read through the link is `uninitialized` |
| N/own_via_read_freed.c | permission L21 | permission L21, permission L25 | own_via_after_free | the chain goes through a link to a freed node: no node is opened and the read reports `permission` |
| N/own_via_read_null_head.c | null-dereference L22 | null-dereference L22, permission L22 | own_list_limit_load_deref | 0073 item 18: the chain's first link may be null (`requires` no longer says `s->head != NULL`): the read's own null row, not `permission` |
| N/own_via_read_null_link.c | null-dereference L18 | null-dereference L18, permission L18 | own_via_read | 0073 item 18: the link of the chain may be null (the test of `n->next` removed) |
| N/own_via_reject_argument_beside_list.c | rejected cerastes-unsupported_expression L35 | rejected cerastes-unsupported_expression L35 | own_via_read | 0073 'Not built' (0076 item 20): a chain read in an argument beside a list (`stack_push(s, s->head->value)`) |
| N/own_via_reject_link_to_block_site.c | rejected cerastes-unsupported_expression L25 | rejected cerastes-unsupported_expression L25 | own_via_read | 0073 'Not built': a link passed to a function that takes the node by its block site as a non-null pointer (`node_free(t->left)`) |
| N/own_via_reject_loop_cond_chain.c | rejected cerastes-unsupported_statement L21 | rejected cerastes-unsupported_statement L21 | own_via_read | 0073 'Not built': a chain from a node variable in a loop's condition is refused at the loop, as a dereference of the variable is |
| N/own_via_switch_loop_open_leak.c | leak L40 | leak L40 | own_via_switch_loop_open | the node is never freed |
| N/own_via_switch_loop_skip.c | leak L33 | permission L22 | own_via_switch_loop | the loop drops the rest of the list after the `switch` |
| N/own_via_switch_null_link.c | null-dereference L18 | permission L18 | own_via_switch_link | 0073 item 18: the null test before the `switch` removed |
| N/own_via_switch_null_node.c | null-dereference L18 | null-dereference L18, permission L18 | own_list_limit_switch | 0073 item 18: the node of the `switch`'s condition may be null: the read's null row, not `permission` |
| N/own_via_three_links_null.c | null-dereference L23 | permission L22 | own_via_three_links | 0073 item 18: the test of the third link removed |
| N/own_via_tree_wrong_link.c | null-dereference L20 | permission L19 | own_via_tree | 0073 item 18: the test reads the other link of the same node (`t->left->left`), so `t->left->right` may be null |
| N/own_via_unset_link_beside_lists.c | uninitialized L23 | null-dereference L23, permission L23, uninitialized L23 | own_via_unset_link_guarded | 0073 item 18: the link of a fresh node is never written and the read goes through it, beside two held lists that the unset pointer may alias: one e... |
| N/own_via_write_drop_rest.c | leak L22 | permission L19 | own_via_write | 0073 item 18 and item 17: a write of a null link through a chain drops the nodes below: `leak` |
| M/own_list_limit_load_deref.c | verified | permission L22 |  | 0073 item 18: `s->head->value`, a read through a chain that starts at a holder, is opened; kept under its old name (the local form is own_list_limi... |
| M/own_list_limit_switch.c | verified | permission L31 |  | 0073 item 18: a `switch`'s condition opens its node variable as an `if`'s does (question 1203); kept under its old name |
| M/own_via_after_free.c | verified | permission L23 |  | 0073 item 18: the second node is freed through a local and its link cleared (the control of the chain through a freed node) |
| M/own_via_check.c | verified | permission L22 |  | 0073 item 18: a `check` reads through a chain (the node is opened before it, as before every ghost statement and expression statement) |
| M/own_via_compound.c | verified | permission L18 |  | 0073 item 18: a compound assignment, `++` in both positions, through a link |
| M/own_via_cut.c | verified | permission L29 |  | 0073 item 18: a link below a link is moved out and its list disposed of |
| M/own_via_free_leaf.c | verified | permission L19 |  | 0073 item 18: `free(t->left)` of a leaf: the link is passed to `free`, which takes a node, so the node is opened first |
| M/own_via_if_and.c | verified | permission L18 |  | 0073 item 18: an `if` whose condition reads through a link under `&&` |
| M/own_via_loop_peek.c | verified | permission L22 |  | 0073 item 18 in a loop: a consuming loop reads `n->next->value`; the chain starts at a node variable, so it is opened where `n` is |
| M/own_via_new_second.c | verified | permission L28 |  | 0073 item 18: a new node linked and read back through the link |
| M/own_via_read.c | verified | permission L22, permission L30 |  | 0073 item 18: a read through one link, from a holder (`s->head->value`) and from a node variable (`n->next->value`): the nodes on the way are opened |
| M/own_via_switch_link.c | verified | permission L21 |  | 0073 item 18 and question 1203: a `switch` on a node's member through a link |
| M/own_via_switch_loop.c | verified | permission L22 |  | 0073 item 18 and question 1207: a `switch` first in the body of a consuming loop: the invariant holds `n`'s list, so the node is opened before the ... |
| M/own_via_switch_loop_open.c | verified | verified |  | 0073 item 18 and question 1207: a `switch` in a loop over a node that is open before the loop and that the invariant does not hold: nothing is open... |
| M/own_via_three_links.c | verified | permission L22 |  | 0073 item 18: three links in one condition and one return, each prefix opened once |
| M/own_via_tree.c | verified | permission L19 |  | 0073 item 18: a tree, two links: `t->left->right->value` |
| M/own_via_unset_link_guarded.c | verified | permission L47 |  | 0073 item 18: a chain read behind a flag while the link is unset when the flag is false, with another held list handed over afterwards: the guarded... |
| M/own_via_write.c | verified | permission L19 |  | 0073 item 18: a write through one link; the hand-over at the end closes both nodes |
