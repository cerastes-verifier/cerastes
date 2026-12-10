# test-mutator report 3 (M4.5f5 session 4)

Outcome: `tests/memory/negative/own_nodes_folders_wrap_inner_reused.c` reshaped as approved (option (b)) and re-run once: PASS in both modes
(`run_tests.py -j 2 -v`, 15 s wall, 2 passed 0 failed) [R]. `--check-headers`: 8581 ok [R]. No process running.

Change (the only one): `folder_dispose(a);` moved from before `folder_add(b, 10);` to after `folder_dispose(b);` (the file's line count is unchanged); `expect:` L95 -> L97
under question 160 / rule 11, the reason in the header's `Pre-registered` line: the first shape gave the expected `permission` at the reuse plus a second, consequential
`permission` at the next call (`folder_add(b, 10)`), same cause; no `termination` in either shape. The `Pins:` line now says `main` disposes `b`, which owns `a` through its item, and then `a` as well.

Exact output (`build/m4.5f5/s4/frozen/cerastes verify own_nodes_folders_wrap_inner_reused.c`, from its directory):
```
own_nodes_folders_wrap_inner_reused.c:97: error: permission: calls `folder_dispose` without owning the whole allocation `a` points to: `folder_dispose` needs the nodes `a` owns, and cerastes folds one node back on demand
```
Idle until "MUTATE".
