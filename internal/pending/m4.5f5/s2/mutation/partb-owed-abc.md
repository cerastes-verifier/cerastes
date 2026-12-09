# owed-abc

563 valid mutants of 36 tests in 78 (class, row shape) groups (shape: the whole folded row); 52 groups are unkilled (no test of the set kills any mutant of the group): **10 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 42 are old (their shape occurs in `build/m4.5f5/s2/base/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

| class | row | survived | tests | example (test, Viper line, C line) | example row |
|---|---|---|---|---|---|
| assert-dropped | assert | 9 | 5 | tests/memory/negative/own_tree_result_nonnull_returns_null.c V66 (tests/memory/negative/own_tree_result_nonnull_returns_null.c:21) | `assert (res != null) ==> (!((perm(loc(member(res, 1), 0).v_ptr_struct_0_tree) != write) // (perm(loc(member(res, 1), 0).d_ptr_struct_0_tree) != write)))` |
| assert-dropped | assert | 9 | 5 | tests/memory/negative/own_tree_result_nonnull_leaf_value_unset.c V82 (tests/memory/negative/own_tree_result_nonnull_leaf_value_unset.c:25) | `assert (res != null) ==> loc(member(res, 1), 0).d_ptr_struct_0_tree` |
| assert-dropped | assert | 8 | 5 | tests/memory/negative/own_tree_result_nonnull_leaf_value_unset.c V91 (tests/memory/negative/own_tree_result_nonnull_leaf_value_unset.c:25) | `assert (res != null) ==> ((loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> (perm(lvloc(block_of(loc(member(res, 0), 0).v_ptr_struct_0_tree)).lv) == write))` |
| assert-dropped | assert | 8 | 5 | tests/memory/negative/own_tree_result_nonnull_leaf_value_unset.c V90 (tests/memory/negative/own_tree_result_nonnull_leaf_value_unset.c:25) | `assert (res != null) ==> (perm(PL_tree__0(loc(member(res, 0), 0).v_ptr_struct_0_tree)) >= write)` |
| assert-dropped | assert | 6 | 5 | tests/memory/negative/own_list_rec_append_value_unset.c V80 (tests/memory/negative/own_list_rec_append_value_unset.c:24) | `assert (res != null) ==> (offset_of(res) == 0)` |
| assert-dropped | assert | 5 | 5 | tests/memory/negative/own_tree_result_nonnull_leaf_value_unset.c V74 (tests/memory/negative/own_tree_result_nonnull_leaf_value_unset.c:25) | `assert (res != null) ==> (!((perm(loc(block_of(res), (-1)).tok) != write) // (!loc(block_of(res), (-1)).tok)))` |
| assert-dropped | assert | 5 | 5 | tests/memory/negative/own_tree_result_nonnull_leaf_value_unset.c V84 (tests/memory/negative/own_tree_result_nonnull_leaf_value_unset.c:25) | `assert (res != null) ==> (!((perm(loc(member(res, 2), 0).v_int) != write) // (perm(loc(member(res, 2), 0).d_int) != write)))` |
| assert-dropped | assert | 4 | 3 | tests/memory/negative/own_tree_rec_insert_post_null.c V88 (tests/memory/negative/own_tree_rec_insert_post_null.c:21) | `assert (res != null) ==> ((loc(member(res, 0), 0).v_ptr_struct_0_tree == null) // (loc(member(res, 0), 0).v_ptr_struct_0_tree != loc(member(res, 1), 0).v_ptr_struct_0_tree))` |
| conjunct-dropped | assert | 3 | 1 | tests/memory/negative/own_tree_rec_dispose_unheld.c V202 (tests/memory/negative/own_tree_rec_dispose_unheld.c:29) | `assert (true && (((v_q__1 != null) ? 1 : 0) != 0)) && (((v_q__1 != v_q__1) ? 1 : 0) != 0)` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/own_tree_rec_dispose_unheld.c V202 (tests/memory/negative/own_tree_rec_dispose_unheld.c:29) | `assert (true && (((v_q__1 != null) ? 1 : 0) != 0)) && (((v_q__1 != v_q__1) ? 1 : 0) != 0)` |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| conjunct-dropped | assert | 69 | `assert ((v_t_x2d_x3eleft__1 == null) // (((v_t_x2d_x3eleft__1 == loc(block_of(v_t_x2d_x3eleft__1), offset_of(v_t_x2d_x3e` |
| bound-widened | assert | 12 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| guard-true | assert | 11 | `assert (v_n__0 != null) ==> loc(member(v_n__0, 0), 0).d_ptr_struct_0_node` |
| conjunct-dropped | assert | 9 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| guard-true | assert | 9 | `assert (v_n__0 != null) ==> (!((perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(v_n__0` |
| assert-dropped | assert | 8 | `assert (v_n__0 != null) ==> ((loc(member(v_n__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member` |
| assert-dropped | assert | 8 | `assert (v_n__0 != null) ==> (perm(lvloc(block_of(v_n__0)).lv) > none)` |
| bound-widened | assert | 8 | `assert ((v_n__0 == null) // (((v_n__0 == loc(block_of(v_n__0), offset_of(v_n__0))) && (0 <= offset_of(v_n__0))) && (offs` |
| bound-widened | assert | 8 | `assert ((null == null) // (((null == loc(block_of(null), offset_of(null))) && (0 <= offset_of(null))) && (offset_of(null` |
| bound-widened | assert | 8 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| conjunct-dropped | assert | 8 | `assert ((v_n__0 == null) // (((v_n__0 == loc(block_of(v_n__0), offset_of(v_n__0))) && (0 <= offset_of(v_n__0))) && (offs` |
| conjunct-dropped | assert | 8 | `assert ((null == null) // (((null == loc(block_of(null), offset_of(null))) && (0 <= offset_of(null))) && (offset_of(null` |
| assert-dropped | assert | 7 | `assert (v_t__0 != null) ==> (!((perm(loc(member(v_t__0, 0), 0).v_ptr_struct_0_tree) != write) // (perm(loc(member(v_t__0` |
| assert-dropped | assert | 7 | `assert perm(PL_tree__0(res)) >= write` |
| assert-dropped | assert | 6 | `assert ((v_t_x2d_x3eleft__1 == null) // (((v_t_x2d_x3eleft__1 == loc(block_of(v_t_x2d_x3eleft__1), offset_of(v_t_x2d_x3e` |
| conjunct-dropped | assert | 6 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| assert-dropped | assert | 5 | `assert (v_t__0 != null) ==> (perm(lvloc(block_of(v_t__0)).lv) == write)` |
| assert-dropped | assert | 5 | `assert (v_n__0 != null) ==> loc(member(v_n__0, 0), 0).d_ptr_struct_0_node` |
| assert-dropped | assert | 5 | `assert (p_t__0 != null) ==> loc(member(p_t__0, 2), 0).d_int` |
| assert-dropped | assert | 5 | `assert (res != null) ==> (perm(lvloc(block_of(res)).lv) == write)` |
| bound-widened | assert | 5 | `assert (v_tree_clear_x28_x2e_x2e_x2e_x29__3 != null) ==> (!((!(perm(lvloc(block_of(v_tree_clear_x28_x2e_x2e_x2e_x29__3))` |
| guard-true | assert | 5 | `assert (v_n__1 != null) ==> ((loc(member(v_n__1, 1), 0).v_ptr_struct_0_tree != null) ==> (perm(lvloc(block_of(loc(member` |
| guard-true | assert | 5 | `assert (v_t__0 != null) ==> (perm(PL_tree__0(loc(member(v_t__0, 1), 0).v_ptr_struct_0_tree)) >= write)` |
| guard-true | assert | 5 | `assert (v_t_x2d_x3eleft__1 != null) ==> (perm(lvloc(block_of(v_t_x2d_x3eleft__1)).lv) == write)` |
| assert-dropped | assert | 4 | `assert (p_t__0 != null) ==> (!((perm(loc(member(p_t__0, 2), 0).v_int) != write) // (perm(loc(member(p_t__0, 2), 0).d_int` |
| assert-dropped | assert | 4 | `assert (v_n__0 != null) ==> (offset_of(v_n__0) == 0)` |
| assert-dropped | assert | 4 | `assert false` |
| guard-true | assert | 4 | `assert (v_n__0 != null) ==> (!((perm(loc(member(v_n__0, 1), 0).v_int) != write) // (perm(loc(member(v_n__0, 1), 0).d_int` |
| assert-dropped | assert | 3 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| assert-dropped | assert | 3 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| assert-dropped | assert | 3 | `assert (v_t_x2d_x3eleft__2 != null) ==> (perm(PL_tree__0(loc(member(v_t_x2d_x3eleft__2, 1), 0).v_ptr_struct_0_tree)) >= ` |
| assert-dropped | assert | 3 | `assert perm(PL_tree__0(v_n__1)) >= write` |
| guard-true | assert | 3 | `assert (v_n__0 != null) ==> (offset_of(v_n__0) == 0)` |
| assert-dropped | assert | 2 | `assert (v_l__1 != null) ==> ((loc(member(v_l__1, 0), 0).v_ptr_struct_0_tree == null) // (loc(member(v_l__1, 0), 0).v_ptr` |
| guard-true | assert | 2 | `assert (v_t_x2d_x3eleft__2 != null) ==> (!((perm(loc(block_of(v_t_x2d_x3eleft__2), (-1)).tok) != write) // (!loc(block_o` |
| guard-true | assert | 2 | `assert (null != null) ==> ((loc(member(null, 0), 0).v_ptr_struct_0_tree != null) ==> (perm(lvloc(block_of(loc(member(nul` |
| assert-dropped | assert | 1 | `assert !((perm(t__1.v_int) != write) // (perm(t__1.d_int) != write))` |
| assert-dropped | assert | 1 | `assert ((null == null) // (((null == loc(block_of(null), offset_of(null))) && (0 <= offset_of(null))) && (offset_of(null` |
| assert-dropped | assert | 1 | `assert (v_u__1 == null) // (v_u__1 != v_t__0)` |
| assert-dropped | assert | 1 | `assert (null != null) ==> (!((perm(loc(block_of(null), (-1)).tok) != write) // (!loc(block_of(null), (-1)).tok)))` |
| assert-dropped | assert | 1 | `assert (null != null) ==> ((loc(member(null, 0), 0).v_ptr_struct_0_tree == null) // (loc(member(null, 0), 0).v_ptr_struc` |
| assert-dropped | assert | 1 | `assert (null != null) ==> loc(member(null, 1), 0).d_ptr_struct_0_tree` |
