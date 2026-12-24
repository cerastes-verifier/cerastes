# test-mutator-b report 1 (S13 session 1): Part F on f1 (65a6b349f9)

**Outcome.** Every one of the 147 files of `part-f-run.txt` gave its header in C23 and C++20 (after one rerun for a memory kill of the run's slice). No `expect:` line was corrected, existing or new. Two page quotes need an update. The error texts of the negatives are NOT reviewed (owed on f2). Four audit tests are added to the drafts, not run.

## 1-2. Results [R: `test-mutator-b/oldpc-f1.log`, `oldpc-f1-oom2.log`]
- Old computer, 10 jobs: 548 passed, 2 failed, 1489 s, same boot ID before and after.
- The 2 failures: `own_tree_bst_contains_after_dispose.c [c23]` and `own_tree_bst_shared_children.c [c23]`, exit 3 "Silicon was killed by a signal". The kernel OOM-killed two JVMs at 11:03:58 (`journalctl`): the 24 GB cap of the whole slice with 10 runs; each had about 3 GB resident. Rerun of both files with 2 jobs: 4 passed, 0 failed.
- The harness matches the registered errors exactly, so every negative gives the registered one error at its line in both modes.
- [I] For later runs of this size: 10 jobs under a 24 GB cap can kill runs; 8 jobs is safer.

## Texts: reviewed for the two error doc examples only [R: `test-mutator-b/pages/out.log`]
- `lists_owning_second_unset_error.c:66: error: uninitialized: returns `s->head->next->value` without a value, but its contract promises the whole allocation with its contents` (rc 1). True; line and path right.
- `permission_payload_shared_error.c:62: error: permission: calls `entries_dispose` without owning the whole allocation `b->rec` points to: `entries_dispose` needs the list `b` owns, and cerastes folds the open nodes back on demand` (rc 1). At the base: "... cerastes folds one node back on demand". Same line, true verdict. [I] The new words come from the depth of `main` (more than one node can be open), though the list of `b` has one node: true but less exact.
- Negatives in tests/: not read. `run_tests.py -v` prints no output for a passing test, and you stopped new runs on f1 before my text run. Ready for f2: `tools/oldpc.sh --direct <f2> $S/test-mutator-b/neg 5 <log>` (82 f1 negatives; add the 4 new ones) and the same on 76b9c7b7ae with `negbase/` (51).

## 3. Times (old computer) [R]
**Changed positives, base and f1 each one run at a time** (`time-base.log`, `time-f1.log`, `time-rest-*.log`; all exit 0). I timed all 38, not only those over 20 s, because `run_tests.py` gives no time per test. Largest absolute time: 26.5 s. One is over 1.3 times:
- `tests/memory/own_tree_two_children.c`: C23 5.7 -> 7.7 s (1.35), then 7.6 s (1.33); C++20 5.8 -> 7.8 s (1.34), then 5.9 -> 7.5 s (1.27). About +2 s. It is inside the rule's selection (21.5 s at 5 jobs, so over 20 s in step 1), so it breaks the 1.3 limit narrowly. [I] The cost is the nested fold itself. **Your call.**
- All others are at most 1.18.

`file: C23 base->f1 (ratio)  C++20 base->f1 (ratio)`; the `2:` prefix is the second batch.
```
own_tree_two_children.c: 5.7->7.7 (1.35)  5.8->7.8 (1.34)
2:own_tree_two_children.c: 5.7->7.6 (1.33)  5.9->7.5 (1.27)
2:own_tree_one_child.c: 5.0->5.6 (1.12)  4.9->5.8 (1.18)
own_tree_rec_insert.c: 10.5->11.7 (1.11)  10.2->11.9 (1.17)
owning_tree.c: 12.1->13.0 (1.07)  11.4->13.3 (1.17)
own_tree_holder_store_insert.c: 10.5->12.0 (1.14)  10.8->12.0 (1.11)
2:own_nodes_folder_add.c: 4.4->4.9 (1.11)  4.4->5.0 (1.14)
2:own_list_loop_two_instances_written.c: 4.7->5.1 (1.09)  4.7->5.3 (1.13)
2:own_tree_call_two_leaves.c: 6.4->7.2 (1.12)  6.4->7.2 (1.12)
own_tree_fold_written_deep.c: 23.8->26.1 (1.10)  23.6->26.5 (1.12)
own_tree_callarg_assign_local.c: 11.2->12.5 (1.12)  11.1->12.1 (1.09)
own_tree_callarg_init_local.c: 11.2->12.1 (1.08)  11.3->12.6 (1.12)
own_tree_adopt_left.c: 8.2->9.1 (1.11)  8.2->9.1 (1.11)
own_tree_callarg_assign_local_loop.c: 12.1->12.9 (1.07)  11.9->13.2 (1.11)
2:fold_list.c: 4.0->4.2 (1.05)  4.0->4.4 (1.10)
2:own_tree_join.c: 5.0->5.4 (1.08)  5.0->5.5 (1.10)
trees_bst.c: 12.2->13.0 (1.07)  12.2->13.3 (1.09)
own_tree_unfold_written.c: 8.3->8.9 (1.07)  8.3->9.0 (1.08)
own_tree_rec_bst_main.c: 12.2->13.2 (1.08)  12.1->13.1 (1.08)
2:own_list_fold_two_deep.c: 4.9->5.2 (1.06)  5.0->5.4 (1.08)
2:own_list_unfold_alias.c: 3.8->4.1 (1.08)  4.0->4.2 (1.05)
own_tree_bst.c: 12.1->13.0 (1.07)  12.4->13.2 (1.06)
2:own_list_fold_two_deep_call.c: 5.5->5.9 (1.07)  5.7->5.9 (1.04)
2:lists_owning_second.c: 7.2->7.4 (1.03)  7.2->7.7 (1.07)
2:own_list_loop_alias_site_consumed.c: 4.4->4.7 (1.07)  4.5->4.8 (1.07)
2:own_nodes_folder_wrap.c: 4.4->4.5 (1.02)  4.5->4.8 (1.07)
2:own_list_loop_alias_site_next.c: 4.6->4.9 (1.07)  4.8->5.1 (1.06)
2:own_list_rec_append.c: 4.9->5.1 (1.04)  4.8->5.1 (1.06)
2:own_list_loop_detach_all.c: 4.9->5.2 (1.06)  4.9->5.1 (1.04)
2:own_list_loop_entry_two_deep.c: 5.9->6.2 (1.05)  6.1->6.3 (1.03)
2:own_list_unfold_assigned_in_cond_mended.c: 4.6->4.6 (1.00)  4.5->4.7 (1.04)
own_nodes_folders.c: 6.8->7.1 (1.04)  7.0->7.3 (1.04)
2:trees_folders.c: 7.1->7.2 (1.01)  7.0->7.3 (1.04)
2:owning_list.c: 4.6->4.7 (1.02)  4.7->4.9 (1.04)
2:own_list_loop_node_handover.c: 4.8->5.0 (1.04)  4.8->5.0 (1.04)
2:own_list_call_two_null_folds.c: 5.0->5.2 (1.04)  5.1->5.3 (1.04)
2:own_list_node_reader.c: 5.2->5.2 (1.00)  5.2->5.4 (1.04)
2:own_list_site_handover_after_loop.c: 6.2->6.4 (1.03)  6.3->6.5 (1.03)
own_list_loop_backedge_two_deep.c: 7.5->7.5 (1.00)  7.4->7.5 (1.01)
```
**New and flipped positives, f1, 5 runs at a time** (`time-screen-f1.log`; loaded, so these are upper figures). `tests/long/memory/own_deep_rotate_left_right.c` alone: 48.3 s C23, 49.0 s C++20 (under load about 128 s), so it fits its `timeout: 360`; [I] it would also pass outside `tests/long/`.

| file | C23 s | C++20 s |
|---|---|---|
| tests/long/memory/own_deep_rotate_left_right.c | 129.6 | 125.7 |
| tests/memory/own_deep_call_gives_back.c | 22.8 | 23.8 |
| tests/memory/own_deep_call_site_beside.c | 31.5 | 28.5 |
| tests/memory/own_deep_cap_eight.c | 39.0 | 37.6 |
| tests/memory/own_deep_chain_in_main.c | 7.7 | 9.5 |
| tests/memory/own_deep_folder_two_items.c | 12.8 | 13.9 |
| tests/memory/own_deep_join.c | 17.8 | 18.1 |
| tests/memory/own_deep_link_calloc.c | 12.1 | 11.6 |
| tests/memory/own_deep_loop_return.c | 14.3 | 16.2 |
| tests/memory/own_deep_payload_beside_site.c | 31.3 | 32.1 |
| tests/memory/own_deep_payload_second.c | 22.4 | 22.1 |
| tests/memory/own_deep_push_given_node.c | 10.2 | 12.7 |
| tests/memory/own_deep_rotate_left.c | 25.2 | 25.3 |
| tests/memory/own_deep_rotate_right.c | 21.6 | 20.9 |
| tests/memory/own_deep_swap_first_two.c | 10.2 | 10.0 |
| tests/memory/own_deep_three_nodes.c | 16.6 | 15.2 |
| tests/memory/own_deep_tree_swap_below.c | 19.9 | 20.3 |
| tests/memory/own_deep_two_new.c | 6.1 | 7.6 |
| tests/memory/own_list_create_chain_open.c | 9.6 | 9.9 |
| tests/memory/own_list_fold_two_deep_call_missing.c | 13.1 | 14.8 |
| tests/memory/own_list_fold_two_deep_missing.c | 15.1 | 15.0 |
| tests/memory/own_list_loop_backedge_two_deep_missing.c | 20.2 | 20.3 |
| tests/memory/own_list_loop_entry_two_deep_missing.c | 19.1 | 18.8 |
| tests/memory/own_nodes_folder_wrap_no_fold.c | 15.8 | 13.9 |
| tests/memory/own_tree_fold_deep_missing.c | 60.0 | 59.5 |

**Negatives: no time per test measured** (`own_deep_limit_cap_nine.c` included; the predecessor saw 21 s on the loaded base). All finished under the driver's 300 s at 10 jobs. To be timed in the f2 text run.

## 4. Headers and counts [R]
- `--check-headers` on f1: 13103 of 13103 ok, 0 orphan goldens (`headers-f1.log`). `check_doc_examples.py` on f1: OK, 0 problems.
- Over the drafts with the four new tests (`treecheck.sh F`): 13107 of 13107 ok.
- No count in `scripts/test_run_tests.py` or the scripts names a total of `tests/`, and none names a deleted test [I: searched, the self-tests not run].

## 5. Page quotes (files of the orchestrator, under `doc/modules/ROOT/pages/`) [R]
1. `tutorial/lists.adoc:295` `@@UNSET@@` -> the first line quoted under "Texts".
2. `error-messages.adoc:863` -> the second line quoted under "Texts" ("folds the open nodes back on demand").
3. Already right: `lists_owning_second.c: verified (7 functions; ...)` (lists.adoc:281), `trees_folders.c: verified (6 functions; ...)` (trees.adoc:166), `trees_bst.c: verified (4 functions; ...)` (trees.adoc:80). `owning_list.c` (3), `owning_tree.c` (6) and `fold_list.c` (1) verify; no page quotes their output.

## Audit F's four tests (drafts `test-mutator/F/tests/memory/negative/`, in `gen_F.py`; NOT run by any verifier)
gcc and clang, both modes, `-Wall -Wextra -Werror`: clean (16 compiles).

| file | expected | twin of |
|---|---|---|
| `own_deep_payload_root_also_site_return.c` | permission L48 | `own_deep_payload_beside_site.c` |
| `own_deep_payload_root_also_site_call.c` | permission L48 | `own_deep_payload_beside_site.c` |
| `own_deep_payload_root_int_also_site.c` | permission L37 | `own_deep_payload_beside_site.c` |
| `own_deep_limit_null_test_after_call.c` | lifetime L31 | `own_deep_call_gives_back.c` |

- **Changed from the audit's programs:** b01 and b05 stored `m->next = NULL`, which drops the rest of the list: a second, true defect, hidden after the failed row because Silicon then assumes `block_of(x) != block_of(x)`. The tests open `m` by reading its payload instead (b03's form). So none of them has a leak of its own.
- `own_deep_limit_root_payload_site.c`: its `Pins:` line now says it is the form with no second node open, which has no payload row at the root. One line, expect line unmoved. It differs from f1's copy, so the cut must take the draft.
- [I] Lint and row question for the fix: the positive `own_deep_payload_beside_site.c` passes the new root row (`give_fresh`, `take_fresh`), and the three payload negatives fail it.
