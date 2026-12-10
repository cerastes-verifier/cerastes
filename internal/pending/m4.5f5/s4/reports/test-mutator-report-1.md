# test-mutator report 1 (M4.5f5 session 4): Tasks 1 and 2 pre-registered

Outcome: all files written; nothing run through Silicon; no process started. Native compiles of the 10 test files and 14 doc
examples (clang 21 / gcc, C23 and C++20, `-Wall -Wextra -Werror -U__CERASTES__ -Iinclude`) are clean [R: ran them];
`run_tests.py --check-headers` = 8581 headers ok [R]; `check_doc_examples.py` = only the 14 orphan lines (no page includes the new
examples yet; tags and headers pass) [R].

## Task 1: consumers
- (T) `tests/memory/own_tree_bst.c` written: port.md (T) verbatim (byte-identical body to `own_tree_rec_bst_main.c`, Part B's copy,
  [R] diff), header in the style of own_nodes_folders.c.
- (F) `own_nodes_folders.c` and (E) `own_payload_records.c`: bodies diffed against port.md (F) and (E): **no difference** (byte-identical
  after the header) [R].
- Stale headers: `own_payload_loop_entry_record_freed.c:4` and `own_payload_loop_back_edge_record_freed.c:4` already say "the text names
  the record `e->rec` (Audit P issue 4, fixed on p2 ...)" at HEAD; "names the node" occurs nowhere in tests/ [R: grep]. Nothing edited.

### Existing twins by kind (file, expected error; all `negative/`, line numbers are their `expect:` lines) [R]
(T) dropped subtree: own_tree_rec_dispose_forgets_right leak L23; own_tree_loop_descend_leaks_right leak L24; own_tree_rec_bst_main_leaks leak L44
(twin of the consumer's main, Part B's copy). No descent: own_tree_rec_dispose_self termination L21; own_tree_rec_contains_self L27;
own_tree_rec_null_self L20; own_tree_rec_dispose_written_self L22; own_tree_rec_assign_param L31; own_tree_rec_loop_call L24.
Use after dispose / second use: own_tree_rec_dispose_twice permission+termination L33; own_tree_rec_dispose_unheld permission L29;
own_tree_use_after_release permission L45 (a leaf program); own_tree_holder_dispose_twice lifetime L35; none over (T)'s own `main`.
Shared child: own_tree_result_shared_child permission L27; own_tree_join_shared_child L29; own_tree_sibling_row_return L24; _call L30;
own_tree_two_children_same_leaf L39. Postcondition: own_tree_rec_insert_post_null L21.
(F) dropped: own_nodes_folder_dispose_leaks_items leak L41; own_nodes_items_dispose_leaks_rest L32; own_nodes_folder_add_drops_list L34;
own_nodes_folders_main_leaks L97 (the consumer's own twin). No descent: own_nodes_items_dispose_self termination L30; own_nodes_folder_dispose_self
L40; own_nodes_folder_dispose_fresh L42; own_nodes_limit_loop_calls_cycle L31. Second use: own_nodes_items_dispose_twice permission+termination L33;
own_nodes_items_dispose_unheld permission L47. Shared: own_nodes_folder_wrap_shared_sub permission L47; own_nodes_item_two_subs_same L35;
own_nodes_pair_same_folder L42. Also own_nodes_folder_wrap_no_fold permission L39.
(E) record leaked: own_payload_pop_leaks_record leak L27; own_payload_dispose_record_leaks L28; own_payload_push_rec_leaked L38;
own_nodes_payload_item_rec_leaks L47. Shared: own_payload_shared_record permission L62; own_payload_two_shared L39; own_payload_fold_shared L48.
Double free: own_payload_dispose_record_twice invalid-free L28; own_payload_pop_frees_record_twice L27. Shelf: own_payload_records_shelf_leaks leak L90
(the consumer's own twin); own_nodes_shelf_entries_leak L64; own_nodes_shelf_main_drops_entries L78. Unwritten: own_payload_push_score_unset
uninitialized L36. No-descent kind does not exist for (E) (loops, no recursion; own_nodes_shelf_rec_spin termination L70 is the recursive shelf).

### New twins (9; each a copy of its consumer with one change; `twin:` the consumer; both modes; no `native-ok` on twins, as the others) [pre-registered]
| file | the one change | expected | what is unsure |
|---|---|---|---|
| own_tree_bst_contains_after_dispose.c | `found = tree_contains(root, 8);` after `tree_dispose(root);` | permission @ L77 (that call) | that no second error follows (as own_tree_use_after_release) |
| own_tree_bst_shared_children.c | function `tree_twins` added: `n->left = a; n->right = a;` | permission @ L79 (its `return n;`) | line = return, as own_tree_result_shared_child |
| own_tree_bst_dispose_no_free.c | `free(t);` removed | leak @ L65 (tree_dispose's closing brace) | one leak for the node's block |
| own_nodes_folders_add_after_dispose.c | `folder_add(b, 20);` after `folder_dispose(b);` | permission @ L97 | no second error |
| own_nodes_folders_wrap_inner_reused.c | `folder_dispose(a);` after `folder_wrap(a, 2)` | permission @ L95 | the callee is in a recursion cycle: own_nodes_items_dispose_twice reports permission AND termination at such a call; if so the expect gets the second line (rule 11, reason in header) |
| own_nodes_folders_items_dispose_no_free.c | `free(i);` removed | leak @ L79 (items_dispose's closing brace) | one leak |
| own_payload_records_entries_reused_after_shelved.c | `entries_dispose(e);` after `s = shelf_push(s, e);` | permission @ L103 | no second error |
| own_payload_records_shared_rec.c | function `entry_push_twice` added: two entries, one record, `CERASTES_FOLD` of the second | permission @ L70 (the return) | the line (return vs the fold) and that the written fold reports nothing |
| own_payload_records_entries_dispose_no_free_entry.c | `free(e);` removed in the loop | leak @ L65 (loop body's closing brace) | one leak for the entry's block at the back edge |
Kinds not given a new twin because an existing twin already fails the same function body in the same row: record leaked, dropped subtree,
no-descent, (E)'s shelf leak, unwritten cell. "Weakened precondition / strengthened postcondition" kinds: exist as own_tree_rec_insert_post_null,
own_tree_result_nonnull_returns_null (postcondition L21 each); none added over the consumers.

## Task 2: doc examples (14, all written; each header names its base; error lines computed from the final file)
Every base is an existing, already-run test except two compositions, so the verdicts are known except where noted:
- tutorial/trees_bst.c (own_tree_bst.c, new: unrun), trees_folders.c (own_nodes_folders.c), trees_records.c (own_payload_records.c); sub-tags nested in `source`.
- tutorial/trees_dispose_leak_error.c: leak @ L23 (own_tree_rec_dispose_forgets_right); trees_dispose_no_descend_error.c: termination @ L21
  (own_tree_rec_dispose_self); trees_shared_error.c: permission @ L27 (own_tree_result_shared_child); trees_records_leak_error.c: leak @ L28
  (own_payload_dispose_record_leaks).
- **Deviation:** trees_dispose_no_descend_error.c is a `tree_spin` (writes the node, calls itself on `t`), not a `tree_dispose` with `tree_dispose(t);`: a
  disposer calling itself on `t` and then `free(t)` may report a second error (permission at the free) and has no run; the base's verdict is known
  (one termination). If you want the disposer form, say so: I would add it as a twin first and run it.
- memory/owning_tree.c: **a composition** (set_new, set_add, tree_insert, tree_dispose, set_dispose, main) of functions each verified in
  own_tree_holder_{store_insert,dispose_root,local}.c; the whole is unrun (UNSURE: `set_add(s, 5)` on the fresh set `set_new` returns; the first call
  folds the empty tree at the call). memory/owning_payload_unwritten_error.c: uninitialized @ L36 (own_payload_push_score_unset).
- annotations/decreases_tree.c: own_tree_rec_both_trees.c whole (tree_both's `requires` holds two trees, written `CERASTES_DECREASES` over `t`; verified).
- error-messages/termination_tree_error.c: termination @ L27 (own_tree_rec_contains_self; `tree_contains(t, v)`), termination_tree_fixed.c (own_tree_rec_contains.c, verified);
  leak_nodes_error.c: leak @ L41 (own_nodes_folder_dispose_leaks_items); permission_payload_shared_error.c: permission @ L62 (own_payload_shared_record: `b->rec = r` then
  `entries_dispose(b)` the second hand-over).
- Not made: `leak_nodes_fixed.c` / `permission_payload_shared_fixed.c` (not listed; each would be an orphan until a page includes it; say if the pages want them).
- `check_doc_examples.py` reports 14 orphans: the orchestrator's pages include them.

## Questions to the orchestrator
1. The disposer form for trees_dispose_no_descend_error.c (above): keep tree_spin, or pre-register a `tree_dispose(t)` twin and run it in Task 3?
2. owning_tree.c is a composition (unrun): acceptable as an example, to be run in Task 3 with a first-run correction under rule 11 if it fails?
