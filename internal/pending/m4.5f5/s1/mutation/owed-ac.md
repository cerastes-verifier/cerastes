# owed-ac

617 valid mutants of 42 tests in 110 (class, row shape) groups (shape: the whole folded row); 92 groups are unkilled (no test of the set kills any mutant of the group): **11 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 81 are old (their shape occurs in `build/m4.5f5/s1/base/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

| class | row | survived | tests | example (test, Viper line, C line) | example row |
|---|---|---|---|---|---|
| bound-widened | assert | 18 | 9 | tests/memory/negative/own_tree_two_children_same_leaf.c V241 (tests/memory/negative/own_tree_two_children_same_leaf.c:39) | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= len(block_of(res))))) && (((res != null) && (offset_of(res) < len(block_of(res)))` |
| conjunct-dropped | assert | 12 | 8 | tests/memory/negative/own_tree_two_children_same_leaf.c V241 (tests/memory/negative/own_tree_two_children_same_leaf.c:39) | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= len(block_of(res))))) && (((res != null) && (offset_of(res) < len(block_of(res)))` |
| assert-dropped | assert | 7 | 4 | tests/memory/negative/own_tree_leaf_left_unset.c V120 (tests/memory/negative/own_tree_leaf_left_unset.c:26) | `assert (loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> ((loc(member(loc(member(res, 0), 0).v_ptr_struct_0_tree, 0), 0).v_ptr_struct_0_tree == null) // (loc(member(loc(member(res, 0), 0).v_ptr` |
| guard-true | assert | 6 | 3 | tests/memory/negative/own_tree_leaf_right_set.c V281 (tests/memory/negative/own_tree_leaf_right_set.c:39) | `assert (loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> ((loc(member(loc(member(res, 0), 0).v_ptr_struct_0_tree, 0), 0).v_ptr_struct_0_tree == null) // (loc(member(loc(member(res, 0), 0).v_ptr` |
| assert-dropped | assert | 5 | 3 | tests/memory/negative/own_tree_use_after_release.c V468 (tests/memory/negative/own_tree_use_after_release.c:45) | `assert (loc(member(v_t__0, 0), 0).v_ptr_struct_0_tree != null) ==> ((loc(member(loc(member(v_t__0, 0), 0).v_ptr_struct_0_tree, 0), 0).v_ptr_struct_0_tree == null) // (loc(member(loc(member(v_t__0, 0),` |
| guard-true | assert | 5 | 3 | tests/memory/negative/own_tree_use_after_release.c V499 (tests/memory/negative/own_tree_use_after_release.c:45) | `assert (loc(member(v_t__0, 1), 0).v_ptr_struct_0_tree != null) ==> ((loc(member(loc(member(v_t__0, 1), 0).v_ptr_struct_0_tree, 0), 0).v_ptr_struct_0_tree == null) // (loc(member(loc(member(v_t__0, 1),` |
| assert-dropped | assert | 3 | 3 | tests/memory/negative/own_tree_leaf_right_set.c V237 (tests/memory/negative/own_tree_leaf_right_set.c:39) | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= len(block_of(res))))) && (((res != null) && (offset_of(res) < len(block_of(res)))` |
| assert-dropped | assert | 3 | 3 | tests/memory/negative/own_tree_leaf_right_set.c V319 (tests/memory/negative/own_tree_leaf_right_set.c:39) | `assert (loc(member(res, 0), 0).v_ptr_struct_0_tree == null) // (loc(member(res, 0), 0).v_ptr_struct_0_tree != loc(member(res, 1), 0).v_ptr_struct_0_tree)` |
| guard-true | assert | 3 | 3 | tests/memory/negative/own_tree_fold_deep_missing.c V224 (tests/memory/negative/own_tree_fold_deep_missing.c:30) | `assert (p_t__0 != null) ==> ((loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree == null) // (loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree != loc(member(p_t__0, 1), 0).v_ptr_struct_0_tree))` |
| conjunct-dropped | assert | 1 | 1 | tests/memory/negative/own_tree_two_children_same_leaf.c V327 (tests/memory/negative/own_tree_two_children_same_leaf.c:39) | `assert (((true && true) && true) && (loc(member(res, 0), 0).v_ptr_struct_0_tree != null)) && (loc(member(res, 1), 0).v_ptr_struct_0_tree != null)` |
| conjunct-dropped | assert | 1 | 1 | tests/memory/negative/own_tree_site_touch_post_wrong.c V420 (tests/memory/negative/own_tree_site_touch_post_wrong.c:28) | `assert ((true && true) && true) && (loc(member(p_t__0, 2), 0).v_int == 3)` |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| assert-dropped | assert | 15 | `assert (loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> (perm(PL_tree__0(loc(member(loc(member(res, 0), 0).v_ptr` |
| bound-widened | assert | 14 | `assert ((v_a__0 == null) // (((v_a__0 == loc(block_of(v_a__0), offset_of(v_a__0))) && (0 <= offset_of(v_a__0))) && (offs` |
| conjunct-dropped | assert | 14 | `assert ((v_a__0 == null) // (((v_a__0 == loc(block_of(v_a__0), offset_of(v_a__0))) && (0 <= offset_of(v_a__0))) && (offs` |
| guard-true | assert | 14 | `assert (loc(member(res, 2), 0).v_ptr_struct_0_tree != null) ==> (perm(PL_tree__0(loc(member(loc(member(res, 2), 0).v_ptr` |
| guard-true | assert | 13 | `assert (loc(member(v_s__0, 0), 0).v_ptr_struct_0_tree != null) ==> (!((perm(loc(member(loc(member(v_s__0, 0), 0).v_ptr_s` |
| guard-true | assert | 13 | `assert (loc(member(p_t__0, 1), 0).v_ptr_struct_0_tree != null) ==> ((loc(member(loc(member(p_t__0, 1), 0).v_ptr_struct_0` |
| guard-true | assert | 13 | `assert (loc(member(res, 1), 0).v_ptr_struct_0_tree != null) ==> ((loc(member(loc(member(res, 1), 0).v_ptr_struct_0_tree,` |
| assert-dropped | assert | 12 | `assert (loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> (!((perm(loc(member(loc(member(res, 0), 0).v_ptr_struct_` |
| assert-dropped | assert | 12 | `assert (loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> ((loc(member(loc(member(res, 0), 0).v_ptr_struct_0_tree,` |
| assert-dropped | assert | 12 | `assert (loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> loc(member(loc(member(res, 0), 0).v_ptr_struct_0_tree, 0` |
| guard-true | assert | 12 | `assert (loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> (!((perm(loc(member(loc(member(res, 0), 0).v_ptr_struct_` |
| guard-true | assert | 12 | `assert (loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> loc(member(loc(member(res, 0), 0).v_ptr_struct_0_tree, 0` |
| assert-dropped | assert | 11 | `assert (loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree != null) ==> loc(member(loc(member(p_t__0, 0), 0).v_ptr_struct_0_t` |
| guard-true | assert | 11 | `assert (loc(member(v_s__0, 0), 0).v_ptr_struct_0_tree != null) ==> (perm(PL_tree__0(loc(member(loc(member(v_s__0, 0), 0)` |
| assert-dropped | assert | 10 | `assert (loc(member(v_t__0, 1), 0).v_ptr_struct_0_tree != null) ==> (!((perm(loc(member(loc(member(v_t__0, 1), 0).v_ptr_s` |
| assert-dropped | assert | 10 | `assert (loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree != null) ==> ((loc(member(loc(member(p_t__0, 0), 0).v_ptr_struct_0` |
| assert-dropped | assert | 10 | `assert (loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree != null) ==> (perm(PL_tree__0(loc(member(loc(member(p_t__0, 0), 0)` |
| guard-true | assert | 9 | `assert (loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> (!((perm(loc(block_of(loc(member(res, 0), 0).v_ptr_struc` |
| guard-true | assert | 9 | `assert (loc(member(res, 1), 0).v_ptr_struct_0_tree != null) ==> (offset_of(loc(member(res, 1), 0).v_ptr_struct_0_tree) =` |
| assert-dropped | assert | 8 | `assert (loc(member(res, 1), 0).v_ptr_struct_0_tree != null) ==> (!((perm(loc(member(loc(member(res, 1), 0).v_ptr_struct_` |
| guard-true | assert | 8 | `assert (loc(member(v_t__0, 0), 0).v_ptr_struct_0_tree != null) ==> loc(member(loc(member(v_t__0, 0), 0).v_ptr_struct_0_t` |
| assert-dropped | assert | 7 | `assert (loc(member(res, 1), 0).v_ptr_struct_0_tree != null) ==> (block_of(loc(member(res, 1), 0).v_ptr_struct_0_tree) !=` |
| assert-dropped | assert | 7 | `assert (loc(member(res, 1), 0).v_ptr_struct_0_tree != null) ==> loc(member(loc(member(res, 1), 0).v_ptr_struct_0_tree, 2` |
| assert-dropped | assert | 7 | `assert perm(PL_tree__0(loc(member(res, 1), 0).v_ptr_struct_0_tree)) >= write` |
| conjunct-dropped | assert | 7 | `assert forperm t: Ref [t.tok] :: (offset_of(p_t__0) == 0) && (t == loc(block_of(p_t__0), (-1)))` |
| assert-dropped | assert | 6 | `assert !((perm(loc(member(res, 0), 0).v_ptr_struct_0_tree) != write) // (perm(loc(member(res, 0), 0).d_ptr_struct_0_tree` |
| assert-dropped | assert | 6 | `assert (loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> (!((perm(loc(block_of(loc(member(res, 0), 0).v_ptr_struc` |
| assert-dropped | assert | 6 | `assert (loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> (offset_of(loc(member(res, 0), 0).v_ptr_struct_0_tree) =` |
| assert-dropped | assert | 6 | `assert (loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> (perm(lvloc(block_of(loc(member(res, 0), 0).v_ptr_struct` |
| assert-dropped | assert | 6 | `assert loc(member(res, 0), 0).d_ptr_struct_0_tree` |
| assert-dropped | assert | 6 | `assert perm(PL_tree__0(loc(member(v_s__0, 0), 0).v_ptr_struct_0_tree)) >= write` |
| bound-widened | assert | 6 | `assert ((v_s__0 == null) // (((v_s__0 == loc(block_of(v_s__0), offset_of(v_s__0))) && (0 <= offset_of(v_s__0))) && (offs` |
| guard-true | assert | 6 | `assert (v_p__3 != null) ==> (perm(PL_tree__0(loc(member(v_p__3, 0), 0).v_ptr_struct_0_tree)) >= write)` |
| guard-true | assert | 6 | `assert (v_a__0 != null) ==> loc(member(v_a__0, 0), 0).d_ptr_struct_0_tree` |
| guard-true | assert | 6 | `assert (loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree != null) ==> (!((perm(loc(block_of(loc(member(p_t__0, 0), 0).v_ptr` |
| guard-true | assert | 6 | `assert (loc(member(p_t__0, 1), 0).v_ptr_struct_0_tree != null) ==> (!((perm(loc(member(loc(member(p_t__0, 1), 0).v_ptr_s` |
| guard-true | assert | 6 | `assert (loc(member(v_t__0, 1), 0).v_ptr_struct_0_tree != null) ==> loc(member(loc(member(v_t__0, 1), 0).v_ptr_struct_0_t` |
| guard-true | assert | 6 | `assert (loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> loc(member(loc(member(res, 0), 0).v_ptr_struct_0_tree, 2` |
| assert-dropped | assert | 5 | `assert !((perm(loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree) != write) // (perm(loc(member(p_t__0, 0), 0).d_ptr_struct_` |
| assert-dropped | assert | 5 | `assert (loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree != null) ==> (!((perm(loc(block_of(loc(member(p_t__0, 0), 0).v_ptr` |
| assert-dropped | assert | 5 | `assert (loc(member(p_t__0, 1), 0).v_ptr_struct_0_tree != null) ==> (!((perm(loc(member(loc(member(p_t__0, 1), 0).v_ptr_s` |
| assert-dropped | assert | 5 | `assert (loc(member(p_t__0, 1), 0).v_ptr_struct_0_tree != null) ==> (offset_of(loc(member(p_t__0, 1), 0).v_ptr_struct_0_t` |
| assert-dropped | assert | 5 | `assert loc(member(v_s__0, 0), 0).d_ptr_struct_0_node` |
| conjunct-dropped | assert | 5 | `assert ((v_s__0 == null) // (((v_s__0 == loc(block_of(v_s__0), offset_of(v_s__0))) && (0 <= offset_of(v_s__0))) && (offs` |
| guard-true | assert | 5 | `assert (loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree != null) ==> (offset_of(loc(member(p_t__0, 0), 0).v_ptr_struct_0_t` |
| assert-dropped | assert | 4 | `assert (p_t__0 != null) ==> (!((perm(loc(member(p_t__0, 1), 0).v_ptr_struct_0_tree) != write) // (perm(loc(member(p_t__0` |
| assert-dropped | assert | 4 | `assert (loc(member(v_t__0, 0), 0).v_ptr_struct_0_tree != null) ==> (block_of(loc(member(v_t__0, 0), 0).v_ptr_struct_0_tr` |
| assert-dropped | assert | 4 | `assert (loc(member(v_t__0, 0), 0).v_ptr_struct_0_tree != null) ==> (perm(lvloc(block_of(loc(member(v_t__0, 0), 0).v_ptr_` |
| assert-dropped | assert | 4 | `assert (loc(member(v_t__0, 0), 0).v_ptr_struct_0_tree != null) ==> loc(member(loc(member(v_t__0, 0), 0).v_ptr_struct_0_t` |
| assert-dropped | assert | 4 | `assert loc(member(v_t__0, 2), 0).d_int` |
| assert-dropped | assert | 4 | `assert res != null` |
| guard-true | assert | 4 | `assert (v_b__2 != null) ==> (!((perm(loc(member(v_b__2, 0), 0).v_ptr_struct_0_tree) != write) // (perm(loc(member(v_b__2` |
| guard-true | assert | 4 | `assert (p_t__0 != null) ==> ((loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree != null) ==> (perm(lvloc(block_of(loc(member` |
| assert-dropped | assert | 3 | `assert !((perm(loc(block_of(res), (-1)).tok) != write) // (!loc(block_of(res), (-1)).tok))` |
| assert-dropped | assert | 3 | `assert !((perm(loc(member(v_a__0, 2), 0).v_int) != write) // (perm(loc(member(v_a__0, 2), 0).d_int) != write))` |
| assert-dropped | assert | 3 | `assert !((perm(loc(member(res, 2), 0).v_int) != write) // (perm(loc(member(res, 2), 0).d_int) != write))` |
| assert-dropped | assert | 3 | `assert (v_p__3 != null) ==> (!((perm(loc(block_of(v_p__3), (-1)).tok) != write) // (!loc(block_of(v_p__3), (-1)).tok)))` |
| assert-dropped | assert | 3 | `assert (v_p__3 != null) ==> (offset_of(v_p__3) == 0)` |
| assert-dropped | assert | 3 | `assert (v_a__0 != null) ==> (perm(PL_tree__0(loc(member(v_a__0, 0), 0).v_ptr_struct_0_tree)) >= write)` |
| assert-dropped | assert | 3 | `assert loc(member(res, 2), 0).d_int` |
| assert-dropped | assert | 3 | `assert offset_of(v_t__0) == 0` |
| assert-dropped | assert | 3 | `assert offset_of(res) == 0` |
| assert-dropped | assert | 3 | `assert perm(lvloc(block_of(v_a__0)).lv) == write` |
| assert-dropped | assert | 3 | `assert perm(lvloc(block_of(res)).lv) == write` |
| assert-dropped | assert | 2 | `assert !((perm(loc(block_of(v_t__0), (-1)).tok) != write) // (!loc(block_of(v_t__0), (-1)).tok))` |
| assert-dropped | assert | 2 | `assert (p_t__0 != null) ==> ((loc(member(p_t__0, 1), 0).v_ptr_struct_0_tree != null) ==> (perm(lvloc(block_of(loc(member` |
| assert-dropped | assert | 2 | `assert (v_a__0 != null) ==> loc(member(v_a__0, 0), 0).d_ptr_struct_0_tree` |
| assert-dropped | assert | 2 | `assert (p_t__0 != null) ==> loc(member(p_t__0, 2), 0).d_int` |
| assert-dropped | assert | 2 | `assert v_t__0 != null` |
| bound-widened | assert | 2 | `assert (v_c__1 != null) ==> (!((!(perm(lvloc(block_of(v_c__1)).lv) > none)) // (!(((v_c__1 == null) // (((v_c__1 == loc(` |
| bound-widened | invariant | 2 | `invariant (((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= v_k__1) ? 1 : 0) != 0)) ? 1 : 0) != 0` |
| guard-true | assert | 2 | `assert (v_a__0 != null) ==> loc(member(v_a__0, 2), 0).d_int` |
| assert-dropped | assert | 1 | `assert ((v_t__0 == null) // (((v_t__0 == loc(block_of(v_t__0), offset_of(v_t__0))) && (0 <= offset_of(v_t__0))) && (offs` |
| assert-dropped | assert | 1 | `assert (v_a__0 != null) ==> (!((perm(loc(member(v_a__0, 2), 0).v_int) != write) // (perm(loc(member(v_a__0, 2), 0).d_int` |
| assert-dropped | assert | 1 | `assert (p_t__0 != null) ==> (perm(lvloc(block_of(p_t__0)).lv) == write)` |
| assert-dropped | assert | 1 | `assert forperm t: Ref [t.tok] :: (offset_of(p_t__0) == 0) && (t == loc(block_of(p_t__0), (-1)))` |
| clause-dropped | invariant | 1 | `invariant (((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= v_k__1) ? 1 : 0) != 0)) ? 1 : 0) != 0` |
| conjunct-dropped | assert | 1 | `assert (true && true) && (loc(member(v_s__0, 0), 0).v_ptr_struct_0_tree == null)` |
| guard-true | assert | 1 | `assert (v_p__3 != null) ==> (!((perm(loc(block_of(v_p__3), (-1)).tok) != write) // (!loc(block_of(v_p__3), (-1)).tok)))` |
| guard-true | assert | 1 | `assert (v_l__1 != null) ==> (!((perm(loc(member(v_l__1, 2), 0).v_int) != write) // (perm(loc(member(v_l__1, 2), 0).d_int` |
| guard-true | assert | 1 | `assert (v_a__0 != null) ==> (offset_of(v_a__0) == 0)` |
