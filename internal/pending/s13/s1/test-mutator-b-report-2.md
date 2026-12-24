# test-mutator-b report 2 (S13 session 1): Part F on f2 (4de1697573)

**Outcome.** Nothing on f2 speaks against Commit 1 from the tests' side. Audit F's four tests, the three payload tests and the root pin pass in both modes; no header of theirs was corrected. The plain-pointer pin is added and gives one `lifetime` at the call. All 35 new Part F negatives, and the plain-pointer one, give exactly the registered error at the registered line. No message names a wrong path or depth; some are odd (below).

## 1. Audit F's tests and the payload tests [R: `oldpc-f2-step1.log`]
8 files, both modes: 24 passed (incl. native-ok), 0 failed, 134 s. `own_deep_payload_beside_site.c` still verifies; the three root-payload negatives give `permission` (no exit 3).

## Added: `negative/own_deep_limit_plain_pointer_beside_list.c`, `lifetime` L33, twin of `own_deep_call_gives_back.c` [R: `f2-plain.log`]
In `test-mutator/F` and `gen_F.py`; it is not in the f2 commit, run with `--direct` in C23 and C++20: one error each. My first draft had `(void)m;` in `peek` and gave a second `lifetime` inside `peek` (a plain pointer parameter may dangle, so reading it is an error): my program's fault; the body is now empty.

## 2. Texts, C23 [R: `f2neg.log`, outputs in `f2neg.log.d/`]
35 of 35: exit 1, one error line, at the registered line and category. Paths and depths checked against the programs for the path-bearing messages I could doubt (back edge, chain in `main`, entry link, shared folder, both joins, both cycles): right.

**Odd, none false about the verdict** (lines of `src/vir/lower.cpp` in f2):
1. On a cycle the advice "write `CERASTES_FOLD` for the nodes beyond" cannot help (`own_deep_rotate_left_cycle.c:28`: `r->left->right` is `r` itself; `own_deep_swap_cycle.c:36`: `s->head->next->next` is `s->head`). L10689-10696. Audit F's N3; the base has the same advice.
2. The mirrored joins get different sentences: `own_deep_join_shared_deep_left.c` "returns without owning the whole allocation `r->right` points to, which its contract promises"; `..._right.c` "`join` returns without holding the tree `r->left` owns" (no advice). Both true; neither says that two links share a node. The same silence in `own_deep_folder_two_items_shared.c` (it names `r->items->sub`, the first owner).
3. The payload separation texts, "calls `take` with the allocation `s->entries->rec` points to, but it may share a block with a block site of its `requires`" (and "promises ... on return, but it may share a block with a block site of the `ensures`"): in these programs the allocation IS the site's block, so "may share a block" is weak, and it does not say which argument carries the record (none textually: it comes through `s`). L11020-11022, L11265, L11372.
4. The known false texts of the listed limits, as pinned: "uses `m` after the object it points to may have ended" (two pins) and the same for `r` (root payload, no second node open), and "reads `m->value` without owning it: the object it points to may have ended, or ..." The objects are alive.
5. After a result binder, paths are written from the contract's name (`r->head->next->value` where the body says `s`, `own_deep_create_second_unset.c`). [I] The older convention.

Not read: the changed older negatives of Part F (their lines and categories were checked on f1; their texts were not).

## Times, f2, C23, 5 runs at a time (loaded: upper figures)
`own_deep_limit_cap_nine.c` 53.4 s. Over 30 s: `own_deep_rotate_left_right_shared.c` 75.6 (long), `own_deep_tree_third_freed.c` 60.5, `own_deep_tree_written_order.c` 38.9. All under 120 s.

| file | s |
|---|---|
| own_deep_backedge_second_released.c | 29.1 |
| own_deep_call_second_also_site.c | 17.1 |
| own_deep_call_second_freed.c | 17.4 |
| own_deep_call_second_unset.c | 17.3 |
| own_deep_chain_in_main_first_unset.c | 15.5 |
| own_deep_create_second_unset.c | 11.9 |
| own_deep_entry_link_dangling.c | 23.6 |
| own_deep_entry_second_unset.c | 17.4 |
| own_deep_folder_two_items_shared.c | 17.0 |
| own_deep_folder_wrap_size_unset.c | 10.3 |
| own_deep_join_shared_deep_left.c | 10.4 |
| own_deep_join_shared_deep_right.c | 13.0 |
| own_deep_limit_cap_nine.c | 53.4 |
| own_deep_limit_null_test_after_call.c | 15.1 |
| own_deep_limit_open_after_call.c | 13.6 |
| own_deep_limit_root_payload_site.c | 13.8 |
| own_deep_link_calloc_twice.c | 17.1 |
| own_deep_loop_return_second_released.c | 13.7 |
| own_deep_payload_record_also_site_call.c | 25.4 |
| own_deep_payload_record_also_site_return.c | 24.7 |
| own_deep_payload_root_also_site_call.c | 15.0 |
| own_deep_payload_root_also_site_return.c | 14.6 |
| own_deep_payload_root_int_also_site.c | 18.6 |
| own_deep_payload_second_freed.c | 22.9 |
| own_deep_push_given_node_kept.c | 13.7 |
| own_deep_return_second_freed.c | 13.4 |
| own_deep_rotate_left_cycle.c | 26.5 |
| own_deep_rotate_left_right_shared.c | 75.6 |
| own_deep_rotate_right_lost_root.c | 21.2 |
| own_deep_swap_cycle.c | 13.6 |
| own_deep_three_nodes_third_lost.c | 17.6 |
| own_deep_tree_third_freed.c | 60.5 |
| own_deep_tree_two_links_below.c | 20.4 |
| own_deep_tree_written_order.c | 38.9 |
| own_deep_two_new_lost.c | 8.8 |
| own_deep_limit_plain_pointer_beside_list.c | 7.5 |

## Headers [R]
`treecheck.sh F V` (drafts with today's changes over the worktree): 13156 of 13156 ok, 0 orphan goldens.

## Part V drafts changed already (for step 3, not run yet)
- `own_via_limit_cast_chain.c` removed; new `tests/memory/own_via_cast.c` (verified; `(const struct node *)` over `s->head`, `(struct node *)` over `n->next`) and its twin `negative/own_via_cast_null_link.c` (`null-dereference` L18). Question 160: a new test's correction, the pin was wrong (Audit U: verified on v1).
- `negative/own_via_unset_link_beside_lists.c`: header now the three errors (`null-dereference`, `permission`, `uninitialized`), which move to L25 because two header lines were added. Question 160.
- Both compile natively (the unset read warns, as before). Step 3 needs `part-v-run.txt` without `own_via_limit_cast_chain.c`; the three changed or new files run with `--direct` on v1.
