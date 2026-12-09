# il-analyst report 2: S59 first group, (r), (t), (c) all run (19:16 to 19:32 UTC)

OUTCOME: every row of the table holds, with one correction to my own report 1: the unheld-argument finding was a mis-designed twin.
- s59_r_unheld2_fail.vpr (the original plus `requires p_q != null && p_q != p_t`): ONE error, the tok row of the call's fold on demand
  ("Assertion v_q != null ==> !(perm(loc(block_of(v_q), -1).tok) != write || ...) might not hold", @198), no termination error, no other.
  [R] check.py: PASS expected [('assert:assertion.false', 198)] actual [same]. So "the unheld argument reports the permission row alone" HOLDS.
  The original s59_r_unheld_fail.vpr (3 errors) is kept as it was: p_q could equal p_t or be null, so the call recursed on nothing smaller.
- s59_r_twice_fail.vpr stays its own finding (as instructed, no conclusion drawn): 2 errors at the one call, the tok row @241 and
  `termination:tuple.false` @269 (the second call on `l` after a first call consumed PL(l) and the fold on demand made a new instance).
- (t) all pass; (c): every marker fails, the two controls verify; every file < 20 s (largest 19.9 s s59_r_recursion).

Files (all in build/m4.5f5/s1/s59/; generators lib.py, gen_r.py, gen_t.py, gen_c.py; run1.sh, check.py; headers in the test-mutator's format).
Silicon run: pinned jar+z3, --exhaleMode=2, 3 at a time. "Expected" is each header's line. All [R] via check.py (scripts/run_tests.py's parser).
| Fixture | Expected | Actual | Time |
|---|---|---|---|
| s59_r_recursion.vpr | verified | verified, no `import` | 11-20 s |
| s59_r_self_call_fail.vpr | termination:tuple.false @232 | same, one error | 9-13 s |
| s59_r_fresh_call_fail.vpr | termination:tuple.false @258 | same, one error | 8-11 s |
| s59_r_unheld2_fail.vpr | assert:assertion.false @198 | same, one error | 8 s |
| s59_r_unheld_fail.vpr / s59_r_twice_fail.vpr | (table: one permission row) | FAIL, see above and report 1; do not file with these headers | 8 s |
| s59_t_leaf.vpr (leaf folded: two empty instances; node over one child; node over two distinct children; sibling row holds from the two units) | verified | verified | 10 s |
| s59_t_sibling_fail.vpr (left == right != null: one folded leaf stored in both links) | assert:assertion.false @224 (sibling row) | same, one error | ~10 s |
| s59_t_sibling_row_dropped_fail.vpr (same, row omitted) | fold | `fold:insufficient.permission` @224 (the `fold` line), one error | ~10 s |
| s59_t_site.vpr (block site over a tree node at a call and at a return: leaf, and node with two distinct non-null children) | verified | verified | 16 s |
| s59_t_site_alias_call_fail.vpr (a == b != null at the site's call) | pair row @399 | same, one error | ~10 s |
| s59_t_site_alias_ret_fail.vpr (same at a return) | pair row @286 | same, one error | ~10 s |
| s59_t_two_empty.vpr (two trees that may both be empty: at a call with NULL, NULL; two distinct leaves; a leaf and an empty tree both ways round; at a return (two's ensures reached with both null); in one loop invariant (a = b = NULL), then both disposed) | verified | verified | ~12 s |
| s59_t_pair_call_fail.vpr (`two(t, t)`) | pair row @350 | same, one error | 10 s |
| s59_t_pair_call_norow_fail.vpr (contrast: pair row left out) | Viper's own error | `precondition:insufficient.permission` @349 "The precondition of method f_two__8 might not hold. There might be insufficient permission to access PL_tree__0(v_b)" | ~8 s |
| s59_t_pair_ret_fail.vpr (`return t` under ensures unit(t), unit(res)) | pair row @137 | same, one error | ~8 s |
| s59_t_pair_loop_fail.vpr (a = t; b = t before a loop holding both; body disposes b and sets b = NULL) | pair row @264 (entry) | same, one error (the back edge verifies) | 11 s |
| s59_t_two_empty_nonullfold_fail.vpr (contrast: the second instance's null fold left out) | an error at the call | `precondition:insufficient.permission` @432 "...insufficient permission to access PL_tree__0(v_b)" | 8 s |
| s59_c_r_feasible_fail.vpr | every marker fails | PASS: 35 markers fail (insert/contains/dispose after the requires; after tree_insert's call (result); after tree_contains's call (unit back); after dispose's call; the descend loop at the body start and after the loop; each link null / not). Control `insres_null` (ensures r != NULL): verifies | ~10 s |
| s59_c_t_feasible_fail.vpr | every marker fails | PASS: 32 markers fail (site_use's requires; make_leaf's result; leaf_site's result; site_use's give-back; two's requires (a, b each null and not); two's give-back; two_loop's body start and after the loop). Control `leafres_null` (res != NULL): verifies | ~10 s |

Notes the record should carry:
1. A failed `assert false` ends its path (Silicon assumes false afterwards); markers of a partition (the four link cases) leave nothing after them. The
   (c) markers therefore run in a branch on a fresh Bool (`if (fz__N) { ... }`): the construction the test-mutator should keep. My first (c) run showed
   "unreachable" after-call/after-loop markers: that was my own markers' partition, not Silicon.
2. Silicon goes on after a failed `assert` that is NOT `assert false` (the unheld twin showed three errors before the fix): rows that fail leave later checks running.
3. `fold:insufficient.permission` is the tag of Viper's own failure in the dropped-sibling contrast; `precondition:insufficient.permission` for the dropped pair row and the dropped null fold.
4. Items 6 and 8 as written verify as designed: the second instance's null fold is needed (contrast) and sufficient (two empty trees at a call, a return, a loop entry and back edge); the sibling row is needed (contrast) and holds in tree_insert at `return t` and in make_node2.

Exact Viper for the record (line numbers in the named file):
- Tree predicate: s59_r_recursion.vpr:34 (`predicate PL_tree__0(p: Ref) { (p != null) ==> (block atom ... && d of members 0,1,2 && acc(PL_tree__0(left), write) && (left != null ==> acc(lvloc(block_of(left)).lv, write)) && acc(PL_tree__0(right), write) && (right != null ==> acc(lvloc(block_of(right)).lv, write))) }`).
- Method measure: s59_r_recursion.vpr:67 `decreases PL_tree__0(p_t)` (after the ensures); loop: :770 `decreases PL_tree__0(v_t)`.
- One fold on demand over a tree node: s59_r_recursion.vpr:122 to 150 (block rows, then per link `if ((a != null) && (perm(cell_m) > none) && (cell_m == null)) { fold acc(PL_tree__0(null), write) }`, the held row `assert (a != null) ==> (perm(PL_tree__0(cell_m)) >= write)`, the liveness row, then the sibling row `assert (a != null) ==> ((cell_0 == null) || (cell_0 != cell_1))`, then `fold acc(PL_tree__0(a), write)`), followed by `assert perm(PL_tree__0(a)) >= write` and `assert (a != null) ==> (perm(lvloc(block_of(a)).lv) == write)`.
- The guarded pair row with the second instance's null fold: s59_t_two_empty.vpr:314-318 and :348-349:
  `if (p_b == null) { fold acc(PL_tree__0(null), write) }` then `b`'s fold on demand, then `assert (p_a == null) || (p_a != p_b)`.
- A site over a tree node at a call/return: `site_rows`, then two separation rows `(left != null) ==> (block_of(left) != block_of(a))`, left's fold on demand, right's null fold + fold on demand, the pair row (s59_t_site.vpr, method f_site_use__4 and f_leaf_site__5); leak row with two exemptions `(x == null) || (x == exm_L0) || (x == exm_L1)` (my choice for two leaf units; item 12 gives one).

Differences from the baseline's emitted list Viper (build/m4.5f5/s1/base/vpr/tests/memory/own_list_stack.c.c++20.vpr): my fold on demand matches its shape (no unguarded wf row; the null-fold guard `a != null && perm(cell) > none && cell == null`); I keep comments and extra parentheses; no `__wf` methods; hand-written trusted malloc/abort/free; the loop invariant is `wfs` as a separate clause; the pair row, the site rows' multi-unit shape and the second instance's null fold have no baseline counterpart (the base has no tree).

Not covered: the (m), (n), (p), (l) fixtures (second group, another instance); explicit `import` was not needed (no fixture has one); `__wf` methods not written.
Processes: none left running (checked). Nothing committed. State file: build/m4.5f5/s1/il-analyst-state.md.
