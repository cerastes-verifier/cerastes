# test-mutator report 2 (M4.5f5 session 4): Task 3 on the frozen binary

Outcome: 24 of the 25 files run PASS in both modes; ONE FAILS: `tests/memory/negative/own_nodes_folders_wrap_inner_reused.c` (two errors, one cause; not changed, reported as asked). Run: `python3 scripts/run_tests.py -j 6 -v` on the 10 new tests, the 14 new doc examples and (an extra, existing) `own_payload_records_shelf_leaks.c`: **80 passed, 2 failed (the one file, two modes), native-ok runs clang 14, GCC 14**; 23:24:24 to about 23:28:30 UTC (~4 min wall) [R: build/m4.5f5/s4/tm/run1.log]. Binary: `build/cerastes` is byte-identical to `build/m4.5f5/s4/frozen/cerastes` [R: cmp]. No `expect:` line changed; no new file edited; no process left running [R: ps].

## The failure (report before change, as you asked)
`own_nodes_folders_wrap_inner_reused.c` expects `permission @ L95` (`folder_dispose(a);` after `folder_wrap(a, 2)`). Output (both modes):
```
own_nodes_folders_wrap_inner_reused.c:95: error: permission: calls `folder_dispose` without owning the whole allocation `a` points to: `folder_dispose` needs the nodes `a` owns, and cerastes folds one node back on demand
own_nodes_folders_wrap_inner_reused.c:96: error: permission: calls `folder_add`, which needs to own the whole allocation `b` points to, without owning it
```
The expected error is there, with the right text, no `termination` (so the UNSURE about the recursion cycle is settled: none). The unexpected L96 error is the next statement, `folder_add(b, 10)`: after the failed call the state no longer holds `b`'s block (Silicon continues past the failed fold-on-demand row, and the failed call's exhale took `b`'s nested instance of `a`) [I]. One cause, two errors on two lines; the file's header says one error.
Two ways, your choice:
 (a) rule 11: add `// expect: error permission @ L96` with the reason in the header (an honest pin of what happens, but a twin that names two errors);
 (b) reshape (not an expect correction): drop L95 and add `folder_dispose(a);` after `folder_dispose(b);` (use of `a` after the whole folder was disposed), which I probed in a scratch copy with the frozen binary [R: `/tmp/claude-1000/s/582702480661/scratchpad/probe/p1.c`, 6.8 s]: exactly one error, `p1.c:97: error: permission: calls `folder_dispose` without owning the whole allocation `a` points to: ...nodes `a` owns, and cerastes folds one node back on demand`; the file's expect would become L97 and the header text "disposes `a` after `b`, which owned it". I recommend (b) (one error at one line for one cause). Say which and I apply it and re-run that file.

## Per file: verdict (run_tests, both modes) and seconds
Seconds are one `build/m4.5f5/s4/frozen/cerastes verify <file>` each (default mode), measured while 6 ran in parallel, so inflated about 2x over a solo run (the probe above: 6.8 s solo for a 100-line folder file); all files are far under the 300 s limit.
| file | run_tests | secs (6 parallel) |
|---|---|---|
| tests/memory/own_tree_bst.c | PASS c23, c++20, native-ok x4 | 47.9 |
| negative/own_tree_bst_contains_after_dispose.c | PASS | 40.8 |
| negative/own_tree_bst_shared_children.c | PASS | 42.4 |
| negative/own_tree_bst_dispose_no_free.c | PASS | 40.6 |
| negative/own_nodes_folders_add_after_dispose.c | PASS | 27.5 |
| negative/own_nodes_folders_wrap_inner_reused.c | **FAIL** (above) | 27.2 |
| negative/own_nodes_folders_items_dispose_no_free.c | PASS | 25.0 |
| negative/own_payload_records_entries_reused_after_shelved.c | PASS | 31.2 |
| negative/own_payload_records_shared_rec.c | PASS | 30.1 |
| negative/own_payload_records_entries_dispose_no_free_entry.c | PASS | 31.2 |
| doc tutorial/trees_bst.c, trees_folders.c, trees_records.c | PASS (+ native-ok x4 each) | 32.7, 16.5, 19.9 |
| doc tutorial/trees_dispose_leak_error.c, trees_dispose_no_descend_error.c, trees_shared_error.c, trees_records_leak_error.c | PASS | 12.4, 19.9, 9.9, 16.1 |
| doc memory/owning_tree.c (the unrun composition), owning_payload_unwritten_error.c | PASS (+ native-ok x4 for the first) | 36.0, 15.6 |
| doc annotations/decreases_tree.c | PASS (+ native-ok x4) | 32.6 |
| doc error-messages/termination_tree_error.c, termination_tree_fixed.c, leak_nodes_error.c, permission_payload_shared_error.c | PASS | 29.5, 26.6, 18.7, 44.6 |
Every UNSURE in the headers resolved as pre-registered (the single error at the predicted line), except the one above. `owning_tree.c` verifies as composed; no first-run correction was needed anywhere.

## Exact output (`build/m4.5f5/s4/frozen/cerastes verify <file>` from the file's directory; exit 1 for each error file, 0 for verified)

```
# doc/modules/ROOT/examples/annotations/decreases_tree.c rc=0 secs=32.55
decreases_tree.c: verified (2 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
```

```
# doc/modules/ROOT/examples/error-messages/leak_nodes_error.c rc=1 secs=18.72
leak_nodes_error.c:41: error: leak: `folder_dispose` may return while it still owns nodes of `struct item`, which its `ensures` does not hand back
```

```
# doc/modules/ROOT/examples/error-messages/permission_payload_shared_error.c rc=1 secs=44.60
permission_payload_shared_error.c:62: error: permission: calls `entries_dispose` without owning the whole allocation `b->rec` points to: `entries_dispose` needs the list `b` owns, and cerastes folds one node back on demand
```

```
# doc/modules/ROOT/examples/error-messages/termination_tree_error.c rc=1 secs=29.49
termination_tree_error.c:27: error: termination: the recursion through this call to `tree_contains` may not terminate: the tree `t` owns may not get smaller
termination_tree_error.c:16: note: this is the measure of `tree_contains`
```

```
# doc/modules/ROOT/examples/error-messages/termination_tree_fixed.c rc=0 secs=26.55
termination_tree_fixed.c: verified (1 function; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
```

```
# doc/modules/ROOT/examples/memory/owning_payload_unwritten_error.c rc=1 secs=15.57
owning_payload_unwritten_error.c:36: error: uninitialized: returns `r->rec->score` without a value, but its contract promises the whole allocation with its contents
```

```
# doc/modules/ROOT/examples/memory/owning_tree.c rc=0 secs=36.02
owning_tree.c: verified (6 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
```

```
# doc/modules/ROOT/examples/tutorial/trees_bst.c rc=0 secs=32.71
trees_bst.c: verified (4 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
```

```
# doc/modules/ROOT/examples/tutorial/trees_dispose_leak_error.c rc=1 secs=12.38
trees_dispose_leak_error.c:23: error: leak: `tree_dispose` may return while it still owns a tree of `struct tree`, which its `ensures` does not hand back
```

```
# doc/modules/ROOT/examples/tutorial/trees_dispose_no_descend_error.c rc=1 secs=19.93
trees_dispose_no_descend_error.c:21: error: termination: the recursion through this call to `tree_spin` may not terminate: the tree `t` owns may not get smaller
trees_dispose_no_descend_error.c:16: note: this is the measure of `tree_spin`
```

```
# doc/modules/ROOT/examples/tutorial/trees_folders.c rc=0 secs=16.45
trees_folders.c: verified (6 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
```

```
# doc/modules/ROOT/examples/tutorial/trees_records.c rc=0 secs=19.93
trees_records.c: verified (6 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
```

```
# doc/modules/ROOT/examples/tutorial/trees_records_leak_error.c rc=1 secs=16.10
trees_records_leak_error.c:28: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration
```

```
# doc/modules/ROOT/examples/tutorial/trees_shared_error.c rc=1 secs=9.947
trees_shared_error.c:27: error: permission: `tree_two` returns while `r->left` and `r->right` point to the same node
```

```
# tests/memory/negative/own_nodes_folders_add_after_dispose.c rc=1 secs=27.50
own_nodes_folders_add_after_dispose.c:97: error: permission: calls `folder_add`, which needs to own the whole allocation `b` points to, without owning it
```

```
# tests/memory/negative/own_nodes_folders_items_dispose_no_free.c rc=1 secs=25.02
own_nodes_folders_items_dispose_no_free.c:79: error: leak: `items_dispose` may return while it still owns an allocation that its `ensures` does not hand back
```

```
# tests/memory/negative/own_nodes_folders_wrap_inner_reused.c rc=1 secs=27.20
own_nodes_folders_wrap_inner_reused.c:95: error: permission: calls `folder_dispose` without owning the whole allocation `a` points to: `folder_dispose` needs the nodes `a` owns, and cerastes folds one node back on demand
own_nodes_folders_wrap_inner_reused.c:96: error: permission: calls `folder_add`, which needs to own the whole allocation `b` points to, without owning it
```

```
# tests/memory/negative/own_payload_records_entries_dispose_no_free_entry.c rc=1 secs=31.19
own_payload_records_entries_dispose_no_free_entry.c:65: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration
```

```
# tests/memory/negative/own_payload_records_entries_reused_after_shelved.c rc=1 secs=31.19
own_payload_records_entries_reused_after_shelved.c:103: error: permission: calls `entries_dispose` without owning the whole allocation `e` points to: `entries_dispose` needs the list `e` owns, and cerastes folds one node back on demand
```

```
# tests/memory/negative/own_payload_records_shared_rec.c rc=1 secs=30.08
own_payload_records_shared_rec.c:70: error: permission: returns without owning the whole allocation `r->rec` points to, which its contract promises
```

```
# tests/memory/negative/own_tree_bst_contains_after_dispose.c rc=1 secs=40.76
own_tree_bst_contains_after_dispose.c:77: error: permission: calls `tree_contains` without owning the whole allocation `root` points to: `tree_contains` needs the tree `root` owns, and cerastes folds one node back on demand
```

```
# tests/memory/negative/own_tree_bst_dispose_no_free.c rc=1 secs=40.60
own_tree_bst_dispose_no_free.c:65: error: leak: `tree_dispose` may return while it still owns an allocation that its `ensures` does not hand back
```

```
# tests/memory/negative/own_tree_bst_shared_children.c rc=1 secs=42.41
own_tree_bst_shared_children.c:79: error: permission: `tree_twins` returns while `r->left` and `r->right` point to the same node
```

```
# tests/memory/own_tree_bst.c rc=0 secs=47.92
own_tree_bst.c: verified (4 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
```

## Comment-only edit
tests/memory/own_payload_loop_invariant_block_site.c line 4: "a question to the owner at the close: keep it accepted or refuse it M8 like `owns`/`reads`, Re-read P issue 3" became "the owner answered on 2026-12-09, session 4: keep it accepted, not refused M8 like `owns`/`reads`; Re-read P issue 3". Comment only; no expect: or mode: line touched; --check-headers 8581 ok. The file was not re-run (comment-only).
