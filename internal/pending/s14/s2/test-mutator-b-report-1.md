# test-mutator-b report 1 (S14 session 2): the examples of the pages (Part D)

## Outcome
The 12 examples are written under `doc/modules/ROOT/examples/` (all new, untracked), each with its tags and `expect:` lines; each passes `run_tests.py` in c23 and c++20 at its final content [R: `test-mutator-b/rt.log`, `rt2.log`, `rt3.log`; the 4 failures of rt.log were an unused variable in `lists_keeps.c`, fixed, passed in rt2/rt3], and their 24 Viper files pass `lint_viper.py` [R: `test-mutator-b/vpr.sh`]. No existing file changed. Binary: copy of `build/cerastes` taken 14:43Z. `--check-headers` 13958 ok.
`check_doc_examples.py` has 3 problems [R], all yours: the two `fold_keeps_*` are orphans until `error-messages.adoc` includes them; `memory.adoc:3194` (`k++` in prose must be in `pass:[...]`).

## Console text (run from the file's directory, `cerastes verify <file>`; c23 and c++20 print the same) and time in s (up to 4 of mine at once, other agents on the machine)

memory/owning_walk.c (tag source), 10:
    owning_walk.c: verified (5 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
memory/owning_walk_lent_error.c (tag insert), 6:
    owning_walk_lent_error.c:37: error: permission: calls `list_push` without owning the whole allocation `head` points to: `list_push` needs the list `head` owns, and cerastes folds the open nodes back on demand
memory/owning_walk_lent_fixed.c (tag insert), 8:
    owning_walk_lent_fixed.c: verified (2 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
annotations/keeps_count.c (tag loop), 6:
    keeps_count.c: verified (2 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
tutorial/lists_keeps.c (tag count), 10:
    lists_keeps.c: verified (6 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
tutorial/lists_keeps_no_clause_error.c (tag count), 10:
    lists_keeps_no_clause_error.c:65: error: leak: an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration
    lists_keeps_no_clause_error.c:66: error: permission: promises `nodes(list)` on return, but this function does not hold it
    lists_keeps_no_clause_error.c:55: note: this is the postcondition
tutorial/lists_keeps_wrong_fact_error.c (tag count), 9:
    lists_keeps_wrong_fact_error.c:61: error: invariant-entry: the fact of this loop's `CERASTES_KEEPS` may not hold when the loop begins
    lists_keeps_wrong_fact_error.c:67: error: postcondition: the postcondition of `list_length` may not hold
    lists_keeps_wrong_fact_error.c:55: note: this is the postcondition
tutorial/lists_owning_walk.c (tags contains;append), 16:
    lists_owning_walk.c: verified (8 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
tutorial/lists_owning_walk_lent_error.c (tag add), 17:
    lists_owning_walk_lent_error.c:42: error: permission: calls `stack_push` without owning the whole allocation `s->head` points to: `stack_push` needs the list `s->head` owns, and cerastes folds the open nodes back on demand
tutorial/trees_walk.c (tag contains), 21 to 40 with load:
    trees_walk.c: verified (3 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
error-messages/fold_keeps_error.c (tag source), 12:
    fold_keeps_error.c:37: error: fold: an iteration may leave a node behind for which `nodes_count(n->next) < 2147483647` may not hold: the condition of `CERASTES_KEEPS` must imply it
error-messages/fold_keeps_fixed.c (tag source), 11:
    fold_keeps_fixed.c: verified (2 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)

The two errors `annotations.adoc` names (tests of the predecessor):
    pred_walk_break_open.c:50: error: permission: promises `nodes(head)` on return, but this function does not hold it
    pred_walk_break_open.c:33: note: this is the postcondition
    pred_walk_break_open.c:50: error: postcondition: the postcondition of `nodes_find` may not hold
    pred_walk_break_open.c:33: note: this is the postcondition
    pred_walk_drop_rest.c:74: error: leak: `nodes_drop_rest` may return while it still owns the list `n` that this loop walks, which it has not put back

## Where the run and a page's sentence differ (the run wins)
1. `tutorial/lists.adoc` (keeps section) "as `list_free` above": `list_free` is the recursion; the loop above is `list_dispose`.
2. Same section: the no-clause example reports `permission` at the `return` besides the `leak`. The wrong-fact example reports `postcondition` besides `invariant-entry`. I wrote the wrong fact as `i + nodes_count(n) - 1`: your brief's `i + 1 + nodes_count(n)` also reports `overflow` at the clause (three errors). If the page should show one error only, the error file needs a weaker `ensures` (then it differs from the loop it is derived from).
3. `tutorial/trees.adoc`: "(2 functions" is 3 (contains, dispose, main). `free(root)` alone in `main` after a call that borrowed the tree is a `leak`, correctly (the callee may have linked subtrees; the same with recursion and lists), so `main` uses `tree_dispose`. Loop vs recursion, `tree_contains` alone: 27 s vs 9 s (one c23 probe each), so "the loop takes longer" holds.
4. `annotations.adoc` "`permission` where the function must hand it on": the run shows `permission` and `postcondition`, both at the `return`.
5. `memory.adoc` / `lists.adoc` append: a second list in the contract refuses a plain `cerastes_owns_block(head)` (record 0069 item 4, M8), and an invariant refuses a plain block site; so the examples are `(head == NULL || cerastes_owns_block(head))`, `if (head == NULL) return tail;` and the invariant `(n == NULL || cerastes_owns_block(n)) && n != NULL`. Both append functions return the head (`struct node *`), not `void`. In `lists_owning_walk.c` the parameter is `list` and the cursor `n`, so the page's `n->next = tail` is right.
6. The lent error's text does not say that the list is lent, and its tail "cerastes folds the open nodes back on demand" reads oddly there. A wording point only.

## Existing examples saying a loop cannot keep a list
None found [R: grep over `doc/modules/ROOT/examples` and `pages` for keep/segment/later version]. The page lines that said so are already rewritten in your drafts.

## Not run
`viper_mutate.py` lane over the new must-fail tests (your predecessor's state leaves it to "the next instance"; my briefing does not give it: say if you want it); `build_docs.sh`; `run_contracts.py`; `test_run_tests.py` whole; `check.sh`. No change to `tests/`, `scripts/`.

## Counsel, processes
No counsel calls. No process of mine is left (the running `frozen/f1/cerastes` verifications under `$W` are another agent's).
