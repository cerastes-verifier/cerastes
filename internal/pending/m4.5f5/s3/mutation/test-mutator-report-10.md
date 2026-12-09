# test-mutator report 10: the pin; the mutation lane over Part C's new must-fail tests

Outcome: (1) the new pin passes. (2) The lane ran to the end: 1016 mutants of 39 tests, 121 killed, 888 survivors, 7 invalid; every test's target row is killed except two tests whose rows overlap or are redundant with Viper's own fold (below); the new-and-unkilled groups owed by record 0067 item 10 are 3, one row shape, which I read as redundant. THE RUNNER IS RELEASED: no run_tests.py, viper_mutate.py or java of mine is running [R].

## (1) The pin
tests/memory/negative/own_nodes_reject_marked_uncovered.c (re-read C note 2; the auditor's e20_mutual_uncovered.c): a `ref_to_uninit` owning member whose pointee lies on a mutual cycle, declared before the cycle's structures and covered by no site: `rejected cerastes-unsupported_annotation @ L14` (the member `head`), `Pins:` record 0073 item 1 / 0071's marked owning member, M8; twin own_nodes_cycle_pair.c. Run once with `-j 2`: both modes PASS. `--check-headers` clean (8467) [R].

## (2) The lane
Viper regenerated privately: `scripts/regen_vpr.py --out build/m4.5f5/s3/lane-c -j 6 --cerastes build/cerastes --only <39 tests>` (78 files, 1 s). Tests: every `expect: error` test of tests/memory/negative/ matching `own_nodes_*` (26, among them the 6 `rejected` pins are excluded by the filter), `own_tree_holder_*` (10: the 7 of this session plus 3 of session 2's that the glob caught: own_tree_holder_list_and_tree_drop_root.c, _release_leak.c, _release_nonempty.c; they are in the totals and marked), own_list_loop_outer_place_inner_copy_post.c and own_nodes_limit_loop_calls_cycle.c. Command: `python3 scripts/viper_mutate.py --vpr-dir build/m4.5f5/s3/lane-c --jobs 6 --out build/m4.5f5/s3/tm-run/lane-c.jsonl --summary --new-vs build/m4.5f5/s3/base/vpr --owed build/m4.5f5/s3/tm-run/lane-c-owed.md <the 39>`, default `--rows expected`, all classes. **Wall time 34 min (15:16:30 to about 15:50 UTC)**, -j 6 (mean CPU 11.9 s per mutant). Files: lane-c.jsonl (one line per mutant), lane-c.log (summary), lane-c-owed.md.

By class (the tool's table): assert-dropped 554 mutants / 517 survivors / 37 killed; conjunct-dropped 62 / 53 / 2 / 7 invalid; bound-widened 39 / 35 / 4; guard-true 355 / 283 / 72; measure-dropped 6 / 0 / 6 (all six `decreases PL(p)` clauses of the recursion cycles are killed: folder_dispose_self, items_dispose_self, items_dispose_twice, folder_dispose_fresh, shelf_rec_spin, limit_loop_calls_cycle) [R]. The 7 invalid are all `conjunct-dropped` of the block-token row `assert forperm t: Ref [t.tok] :: (offset_of(p) == 0) && ...` (Silicon gives no clean verdict on the mutant), one in each of seven tests.

The default mutates the rows that map to a C line the test expects an error at: for a return or closing brace that is every row of the fold on demand and the leak rows, almost all of which HOLD in that test, so most mutants survive by construction (a dropped passing row changes nothing). Record 0067 item 10's accounting is per (class, row shape) over the whole set: 114 groups, 42 killed by some test, 72 unkilled, of which 69 are old (their folded shape occurs in the base regeneration: M4.8's list) and **3 are NEW**.

### The 3 new unkilled groups (assert-dropped, conjunct-dropped, bound-widened), one row
tests/memory/negative/own_nodes_item_two_subs_same.c, Viper line 108 (C line 35, the `return i;` of `item2_new`): the result's block-layout row `assert ((res == null) || (... offset_of(res) <= len(block_of(res)))) && (((res != null) && (offset_of(res) < len(block_of(res)))) ==> (len(member(res, 0)) == 1 && len(member(res, 1)) == 1 && len(member(res, 2)) == 1 && len(member(res, 3)) == 1))`. Reading [I]: the same row as the tree's (own_tree_result_nonnull.c has it with three `len(member(res, k)) == 1` conjuncts; `struct item2` has FOUR members), so the shape is new only by the member count; it holds by construction (a typed allocation's members have length one) and no C program can fail it; the 69 old groups include its three-member form. Redundant, not a gap; say so in the status.

### Tests whose target row is not killed alone
- own_nodes_folder_wrap_shared_sub.c: 0 of 24 killed. The failing row is the held row of the second written fold (`perm(PL_folder(i2.sub)) >= write`); dropped, Viper's own `fold` fails at the same C line with the same mapped category (`permission` at the written fold), so the report is unchanged. Redundancy with Viper's own fold (record 0073 item 16's "Viper's own fold stands behind"), here indistinguishable by the lane; the on-demand held row at a return IS killed (own_nodes_folder_wrap_no_fold.c, V145). The group `assert (v_g != null) ==> perm(PL_x(...)) >= write` (the held row over a variable, 21 survivors) is unkilled lane-wide and old.
- own_nodes_folders_main_leaks.c: 0 of 4 killed. The one `leak` at main's end is reported by three rows together (the token row and the PL_folder and PL_item rows); dropping one leaves the others reporting the same mapped error. Those row shapes are killed by the *_forgets twins.

### Per test (mutants / killed / survivors / invalid; the lane's tests only)
| test | mutants | killed | survivors | invalid | the row the twin is about / reading |
|---|---|---|---|---|---|
| own_list_loop_outer_place_inner_copy_post.c | 33 | 5 | 28 | 0 | postcondition row killed (3 classes); others are rows of the loop frame that hold |
| own_nodes_cycle_five_d4_forgets.c | 6 | 1 | 5 | 0 | leak row (forperm PL_r5 == null) killed |
| own_nodes_cycle_pair_b_forgets_a.c | 3 | 1 | 2 | 0 | leak row killed |
| own_nodes_cycle_three_c_forgets_a.c | 4 | 1 | 3 | 0 | leak row killed |
| own_nodes_folder_add_drops_list.c | 42 | 1 | 40 | 1 | leak row (PL_item == null || == exm) killed |
| own_nodes_folder_add_size_unset.c | 42 | 1 | 40 | 1 | flag row of `size` (uninitialized) killed |
| own_nodes_folder_dispose_fresh.c | 27 | 2 | 25 | 0 | measure `decreases PL_item(p)` killed; held row (bound-widened) killed |
| own_nodes_folder_dispose_leaks_items.c | 3 | 1 | 2 | 0 | leak row killed |
| own_nodes_folder_dispose_self.c | 27 | 1 | 26 | 0 | measure `decreases PL_folder(p)` killed |
| own_nodes_folder_new_items_unset.c | 29 | 2 | 27 | 0 | flag row (uninitialized) and the PL_item held row killed |
| own_nodes_folder_wrap_no_fold.c | 29 | 1 | 28 | 0 | held row of `res.items` (PL_item) killed |
| own_nodes_folder_wrap_shared_sub.c | 24 | 0 | 24 | 0 | NONE killed: the held row of the second written fold (`perm(PL_folder(i2.sub)) >= write`, V218) is dropped and Viper's own `fold` fails at the same C line with the same mapped category (`permission` at the written fold), so the verdict is unchanged: redundancy with Viper's own fold, not a hole (the on-demand held row at a return IS killed: own_nodes_folder_wrap_no_fold.c). Group `assert (v_g != null) ==> perm(PL_x(...)) >= write` is unkilled lane-wide; its shape is old (base). |
| own_nodes_folders_main_leaks.c | 4 | 0 | 4 | 0 | NONE killed: the one `leak` at main's end is reported by three rows at once (the block token row, the PL_folder row, the PL_item row); dropping any one leaves the others reporting the same mapped error. The PL leak-row shapes are killed by the *_forgets twins (cycle_pair, three, five, folder_dispose_leaks_items ...). |
| own_nodes_forward_item_first_sub_leaks.c | 3 | 1 | 2 | 0 | leak row (PL_folder == null) killed |
| own_nodes_item_site_drops_sub.c | 66 | 13 | 52 | 1 | 13 killed: the closure's rows over the `sub` leaf and the leak rows |
| own_nodes_item_site_store_unheld.c | 7 | 2 | 5 | 0 | store row (`assert false`) and the lifetime row killed |
| own_nodes_item_two_subs_same.c | 47 | 1 | 46 | 0 | sibling row `i.sub == null || i.sub != i.alt` killed (V142); the 3 NEW survivors are the result's block-layout row (see below) |
| own_nodes_items_dispose_leaks_rest.c | 3 | 1 | 2 | 0 | leak row killed |
| own_nodes_items_dispose_self.c | 35 | 2 | 33 | 0 | measure killed |
| own_nodes_items_dispose_twice.c | 35 | 13 | 22 | 0 | measure killed, 12 held/token rows of the fold on demand killed |
| own_nodes_items_dispose_unheld.c | 44 | 1 | 43 | 0 | the token row of the fold on demand over `q` killed (as `new internal`) |
| own_nodes_limit_loop_calls_cycle.c | 32 | 5 | 27 | 0 | measure killed, the fold's rows over `i.sub` killed |
| own_nodes_pair_same_folder.c | 53 | 1 | 52 | 0 | pair row `a == null || a != a` killed |
| own_nodes_shelf_entries_leak.c | 26 | 2 | 24 | 0 | leak row (PL_entry == null) killed |
| own_nodes_shelf_holder_clear_forgets.c | 36 | 13 | 22 | 1 | 13 killed (the closure over `w.shelves`, the leak rows) |
| own_nodes_shelf_holder_overwrites.c | 36 | 1 | 34 | 1 | leak row (PL_shelf == null || == exm) killed |
| own_nodes_shelf_main_drops_entries.c | 4 | 1 | 3 | 0 | leak row killed |
| own_nodes_shelf_rec_drops_entries.c | 3 | 1 | 2 | 0 | leak row killed |
| own_nodes_shelf_rec_spin.c | 31 | 2 | 29 | 0 | measure killed (mutant verifies), held row killed |
| own_nodes_shelf_store_unset.c | 37 | 3 | 34 | 0 | flag row, PL_entry held row and leak row killed |
| own_tree_holder_dispose_twice.c | 41 | 15 | 26 | 0 | lifetime row and 14 rows of the second call's fold on demand killed |
| own_tree_holder_list_and_tree_drop_root.c | 66 | 18 | 47 | 1 | (session 2's test, caught by the own_tree_holder_* glob) 18 killed |
| own_tree_holder_local_leaks.c | 3 | 1 | 2 | 0 | leak row killed |
| own_tree_holder_loop_not_disposed.c | 2 | 1 | 1 | 0 | leak row (back edge) killed |
| own_tree_holder_not_site.c | 41 | 1 | 40 | 0 | cell-permission row of `s->root` killed |
| own_tree_holder_release_leak.c | 2 | 1 | 1 | 0 | (session 2's) leak row killed |
| own_tree_holder_release_nonempty.c | 47 | 2 | 45 | 0 | (session 2's) the precondition row killed |
| own_tree_holder_result_dropped.c | 2 | 1 | 1 | 0 | leak row killed |
| own_tree_holder_store_leaks_old.c | 41 | 1 | 39 | 1 | leak row (PL_tree == null || == exm) killed |

Reading of the survivors in general [I]: (a) rows that hold in the test (a dropped passing row changes nothing): the bulk; (b) rows of one failing atom that overlap (main_leaks); (c) the written-fold held row behind Viper's own fold (shared_sub); (d) the per-link liveness row (`... != null ==> (perm(lvloc(...)) ...)`), which record 0073 item 16 says has no C twin (several unkilled old groups); (e) the 3 new ones above. No survivor that looks like a real gap in a row Part C added: sibling row, pair row, store row, held row (on demand), the PL leak rows, the flag rows and the six measures are each killed by their twin.

Processes: none left; lane-c is a private directory; nothing else touched.
