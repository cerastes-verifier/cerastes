# Part B mutation lane: PREPARED, NOT STARTED (start only on the orchestrator's word, after Audit B's probes)

Files: build/m4.5f5/s2/mut-b/files.txt (30 negative tests that expect an `error`; the 9 `rejected` pins have no Viper). Run from the worktree with `. build/env.sh`.
Classes the Part B rows live in (record 0073 items 5, 10, 11):
- the `decreases` clause on the method: `clause-dropped` (twins: the termination ones, own_tree_rec_dispose_self/_written_self/_fresh/_twice, own_tree_rec_contains_self, own_tree_rec_mutual_no_descend/_mixed_no_descend, own_list_rec_dispose_self/_written_self);
- the result's held / liveness / fold rows at a return: `assert-dropped`, `guard-true`, `conjunct-dropped` (twins: own_tree_result_nonnull_leaf_value_unset, own_list_result_push_value_unset, own_list_rec_append_value_unset, own_tree_rec_insert_post_null, own_tree_result_nonnull_returns_null, the leak twins);
- the store's value rule and the hand-over rows the item-11 twins use: `assert-dropped` (own_tree_callarg_clear_unowned, _store_loop_unowned, _borrow_dropped, _return_dropped, _init_local_leaks, _assign_local_leaks, _assign_local_loop_leaks, own_tree_loop_descend_leaks_right, own_tree_rec_dispose_unheld/_twice, own_tree_result_node_same).

Step 1 (kept Viper of only those files; Silicon is started and killed at once, 6 slots; private directory, the harness's build/vpr is not touched):
  cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5 && . build/env.sh
  python3 scripts/regen_vpr.py --out build/m4.5f5/s2/mut-b/vpr -j 6 --cerastes build/m4.5f5/s2/b1/bin/cerastes --only $(cat build/m4.5f5/s2/mut-b/files.txt)
Step 2a (count, no Silicon; size the lane before it starts):
  python3 scripts/viper_mutate.py --vpr-dir build/m4.5f5/s2/mut-b/vpr --count-only --summary $(cat build/m4.5f5/s2/mut-b/files.txt)
Step 2b (the lane; session 1's mean was 60 s wall per mutant at -j 6, the full set of 2216 mutants of 37 files would take ~6 h, so sample first as session 1 did):
  python3 scripts/viper_mutate.py --vpr-dir build/m4.5f5/s2/mut-b/vpr --jobs 6 --max-per-class 2 --seed 1 --out build/m4.5f5/s2/mut-b/results-a.jsonl --new-vs build/m4.5f5/s2/base/vpr --owed build/m4.5f5/s2/mut-b/owed-a.md --summary $(cat build/m4.5f5/s2/mut-b/files.txt) > build/m4.5f5/s2/mut-b/summary-a.txt 2>&1
  (new-vs = the baseline regeneration before Part B, build/m4.5f5/s2/base/vpr: a (class, row shape) group whose shape occurs there is old, not owed.)
  Targeted second pass if the first leaves NEW groups in the three families: `--classes clause-dropped` (all mutants, the method's `decreases` row is one per method), then `--classes assert-dropped` on the twin of a family.
Step 3: read summary + owed, add a twin for each NEW unkilled group (or say why the row is redundant), run the new twins once, re-run with `--from-results` where possible.
Rule: one run of viper_mutate at a time (6 slots), none beside another lane of mine; check afterwards that no java/viper_mutate process remains.

## Class `measure-dropped` (added to scripts/viper_mutate.py; report-6)
`--classes measure-dropped` over files.txt: 9 mutants (one per termination twin: own_list_rec_dispose_self/_written_self, own_tree_rec_contains_self, own_tree_rec_dispose_fresh/_self/_twice/_written_self, own_tree_rec_mutual_mixed_no_descend/_no_descend); each should be KILLED (the expected `termination` error is lost: the method without its `decreases` is not checked, so the mutant verifies). The default class list now includes it, so the sampled lane (`--max-per-class 2`) takes 2 of the 9 and the other classes as before; run `--classes measure-dropped` on its own for all 9 (about 1.5 to 2 min at -j 6 by the 10 s per mutant estimate). Counts with the class: 886 mutants (877 + 9) all classes.
