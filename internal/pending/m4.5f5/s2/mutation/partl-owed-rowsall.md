# owed-rowsall

1304 valid mutants of 12 tests in 145 (class, row shape) groups (shape: the whole folded row); 118 groups are unkilled (no test of the set kills any mutant of the group): **9 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 109 are old (their shape occurs in `build/m4.5f5/s2/bB/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

| class | row | survived | tests | example (test, Viper line, C line) | example row |
|---|---|---|---|---|---|
| assert-dropped | assert | 3 | 3 | tests/memory/negative/own_list_loop_ordinary_frees_head.c V125 (tests/memory/negative/own_list_loop_ordinary_frees_head.c:33) | `assert ((v_s__0 != null) && ((none < kv_h0_m0__0) && (kv_h0_m0__0 < write))) ==> (loc(member(v_s__0, 0), 0).v_ptr_struct_0_node == vs_h0_m0__0)` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/own_list_loop_ordinary_copy_read_freed_loads_head.c V319 (tests/memory/negative/own_list_loop_ordinary_copy_read_freed_loads_head.c:46) | `assert (((v_n__2 != null) && (loc(member(v_n__2, 0), 0) != loc(member(v_s__0, 0), 0))) && (((kv_h2_m0__0 > none) && (kd_h2_m0__0 > none)) && loc(member(v_n__2, 0), 0).d_ptr_struct_0_node)) ==> (((loc(` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/own_list_loop_ordinary_copy_read_freed_loads_head.c V317 (tests/memory/negative/own_list_loop_ordinary_copy_read_freed_loads_head.c:46) | `assert (((v_n__2 != null) && (loc(member(v_n__2, 0), 0) != loc(member(v_s__0, 0), 0))) && ((kd_h2_m0__0 > none) && ds_h2_m0__0)) ==> loc(member(v_n__2, 0), 0).d_ptr_struct_0_node` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/own_list_loop_ordinary_copy_read_freed_loads_head.c V318 (tests/memory/negative/own_list_loop_ordinary_copy_read_freed_loads_head.c:46) | `assert (((v_n__2 != null) && (loc(member(v_n__2, 0), 0) != loc(member(v_s__0, 0), 0))) && (kv_h2_m0__0 > none)) ==> (loc(member(v_n__2, 0), 0).v_ptr_struct_0_node == vs_h2_m0__0)` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/own_tree_loop_ordinary_frees_root.c V128 (tests/memory/negative/own_tree_loop_ordinary_frees_root.c:35) | `assert ((v_f__0 != null) && (((kv_h0_m0__0 > none) && (kd_h0_m0__0 > none)) && loc(member(v_f__0, 0), 0).d_ptr_struct_0_tree)) ==> (((loc(member(v_f__0, 0), 0).v_ptr_struct_0_tree == null) // (((loc(m` |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/own_list_loop_ordinary_nested_loads_head.c V133 (tests/memory/negative/own_list_loop_ordinary_nested_loads_head.c:29) | `invariant ((((((((((((((((((0 <= v_j__4) ? 1 : 0) != 0) && (((v_j__4 <= 2) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_i__2) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_i__2 < v_k__1) ? 1 : 0) != 0)) ? 1 :` |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/own_list_loop_ordinary_nested_loads_head.c V132 (tests/memory/negative/own_list_loop_ordinary_nested_loads_head.c:28) | `invariant (((((((((((((((((0 <= v_j__4) ? 1 : 0) != 0) && (((v_j__4 <= 2) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_i__2) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_i__2 < v_k__1) ? 1 : 0) != 0)) ? 1 : ` |
| guard-true | assert | 1 | 1 | tests/memory/negative/own_tree_loop_ordinary_frees_root.c V128 (tests/memory/negative/own_tree_loop_ordinary_frees_root.c:35) | `assert ((v_f__0 != null) && (((kv_h0_m0__0 > none) && (kd_h0_m0__0 > none)) && loc(member(v_f__0, 0), 0).d_ptr_struct_0_tree)) ==> (((loc(member(v_f__0, 0), 0).v_ptr_struct_0_tree == null) // (((loc(m` |
| guard-true | invariant | 1 | 1 | tests/memory/negative/own_list_loop_ordinary_nested_loads_head.c V133 (tests/memory/negative/own_list_loop_ordinary_nested_loads_head.c:29) | `invariant ((((((((((((((((((0 <= v_j__4) ? 1 : 0) != 0) && (((v_j__4 <= 2) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_i__2) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_i__2 < v_k__1) ? 1 : 0) != 0)) ? 1 :` |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| assert-dropped | assert | 42 | `assert v_s__0 != null` |
| assert-dropped | assert | 30 | `assert loc(member(v_s__0, 0), 0).d_ptr_struct_0_node` |
| assert-dropped | assert | 28 | `assert false` |
| assert-dropped | assert | 24 | `assert (v_n__0 != null) ==> (!((perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(v_n__0` |
| assert-dropped | assert | 24 | `assert (v_n__0 != null) ==> ((loc(member(v_n__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member` |
| assert-dropped | assert | 24 | `assert (v_n__0 != null) ==> (perm(PL_node__0(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node)) >= write)` |
| assert-dropped | assert | 24 | `assert (v_n__0 != null) ==> loc(member(v_n__0, 0), 0).d_ptr_struct_0_node` |
| assert-dropped | assert | 24 | `assert forperm x: Ref [PL_node__0(x)] :: x == null` |
| guard-true | assert | 24 | `assert (v_n__0 != null) ==> (!((perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(v_n__0` |
| guard-true | assert | 24 | `assert (v_n__0 != null) ==> ((loc(member(v_n__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member` |
| guard-true | assert | 24 | `assert (v_n__0 != null) ==> (perm(PL_node__0(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node)) >= write)` |
| guard-true | assert | 24 | `assert (v_n__0 != null) ==> loc(member(v_n__0, 0), 0).d_ptr_struct_0_node` |
| assert-dropped | assert | 23 | `assert perm(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node) > none` |
| assert-dropped | assert | 21 | `assert (v_n__0 != null) ==> (!((perm(loc(block_of(v_n__0), (-1)).tok) != write) // (!loc(block_of(v_n__0), (-1)).tok)))` |
| assert-dropped | assert | 21 | `assert (v_n__0 != null) ==> (!((perm(loc(member(v_n__0, 1), 0).v_int) != write) // (perm(loc(member(v_n__0, 1), 0).d_int` |
| assert-dropped | assert | 21 | `assert (v_n__0 != null) ==> (offset_of(v_n__0) == 0)` |
| assert-dropped | assert | 21 | `assert (v_n__0 != null) ==> (perm(lvloc(block_of(v_n__0)).lv) == write)` |
| assert-dropped | assert | 21 | `assert (v_n__0 != null) ==> loc(member(v_n__0, 1), 0).d_int` |
| assert-dropped | assert | 21 | `assert perm(PL_node__0(v_n__0)) >= write` |
| guard-true | assert | 21 | `assert (v_n__0 != null) ==> (!((perm(loc(block_of(v_n__0), (-1)).tok) != write) // (!loc(block_of(v_n__0), (-1)).tok)))` |
| guard-true | assert | 21 | `assert (v_n__0 != null) ==> (!((perm(loc(member(v_n__0, 1), 0).v_int) != write) // (perm(loc(member(v_n__0, 1), 0).d_int` |
| guard-true | assert | 21 | `assert (v_n__0 != null) ==> (offset_of(v_n__0) == 0)` |
| guard-true | assert | 21 | `assert (v_n__0 != null) ==> loc(member(v_n__0, 1), 0).d_int` |
| guard-true | assert | 20 | `assert (!(t__0 == null)) ==> (!((perm(loc(member(t__0, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(t__0, 0` |
| assert-dropped | assert | 18 | `assert (!(t__0 == null)) ==> (perm(lvloc(block_of(t__0)).lv) == write)` |
| guard-true | assert | 18 | `assert (!(t__0 == null)) ==> (!((perm(loc(block_of(t__0), (-1)).tok) != write) // (!loc(block_of(t__0), (-1)).tok)))` |
| guard-true | assert | 18 | `assert (!(t__0 == null)) ==> (offset_of(t__0) == 0)` |
| guard-true | assert | 18 | `assert (!(t__0 == null)) ==> (perm(lvloc(block_of(t__0)).lv) == write)` |
| assert-dropped | assert | 15 | `assert !(((v_i__2 + 1) < (-2147483648)) // (2147483647 < (v_i__2 + 1)))` |
| assert-dropped | assert | 13 | `assert ((t__0 == null) // (((t__0 == loc(block_of(t__0), offset_of(t__0))) && (0 <= offset_of(t__0))) && (offset_of(t__0` |
| guard-true | assert | 12 | `assert (!(t__0 == null)) ==> (!((perm(loc(member(t__0, 1), 0).v_int) != write) // (perm(loc(member(t__0, 1), 0).d_int) !` |
| assert-dropped | assert | 10 | `assert !((perm(t__0.v_ptr_struct_0_node) != write) // (perm(t__0.d_ptr_struct_0_node) != write))` |
| assert-dropped | assert | 8 | `assert ((v_s__0 == null) // (((v_s__0 == loc(block_of(v_s__0), offset_of(v_s__0))) && (0 <= offset_of(v_s__0))) && (offs` |
| assert-dropped | assert | 8 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(member(loc(member(p_s__0, 0), 0).v_ptr_s` |
| assert-dropped | assert | 8 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_0` |
| assert-dropped | assert | 8 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(PL_node__0(loc(member(loc(member(p_s__0, 0), 0)` |
| assert-dropped | assert | 8 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_0_n` |
| assert-dropped | assert | 7 | `assert !((perm(loc(block_of(p_s__0), (-1)).tok) != write) // (!loc(block_of(p_s__0), (-1)).tok))` |
| assert-dropped | assert | 7 | `assert !((perm(loc(member(p_s__0, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(p_s__0, 0), 0).d_ptr_struct_` |
| assert-dropped | assert | 7 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(member(loc(member(p_s__0, 0), 0).v_ptr_s` |
| assert-dropped | assert | 7 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (block_of(loc(member(p_s__0, 0), 0).v_ptr_struct_0_no` |
| assert-dropped | assert | 7 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (offset_of(loc(member(p_s__0, 0), 0).v_ptr_struct_0_n` |
| assert-dropped | assert | 7 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member(p_s__0, 0), 0).v_ptr_` |
| assert-dropped | assert | 7 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_0_n` |
| assert-dropped | assert | 7 | `assert offset_of(p_s__0) == 0` |
| assert-dropped | assert | 7 | `assert perm(PL_node__0(loc(member(p_s__0, 0), 0).v_ptr_struct_0_node)) >= write` |
| assert-dropped | assert | 7 | `assert perm(lvloc(block_of(p_s__0)).lv) == write` |
| clause-dropped | invariant | 7 | `invariant ((((((0 <= v_i__0) ? 1 : 0) != 0) && (((v_i__0 <= 3) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (!(((3 - v_i__0) < (-2` |
| clause-dropped | invariant | 7 | `invariant (((((0 <= v_i__0) ? 1 : 0) != 0) && (((v_i__0 <= 3) ? 1 : 0) != 0)) ? 1 : 0) != 0` |
| guard-true | assert | 7 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(block_of(loc(member(p_s__0, 0), 0).v_ptr` |
| guard-true | assert | 7 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (offset_of(loc(member(p_s__0, 0), 0).v_ptr_struct_0_n` |
| guard-true | invariant | 7 | `invariant ((((((0 <= v_i__0) ? 1 : 0) != 0) && (((v_i__0 <= 3) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (!(((3 - v_i__0) < (-2` |
| assert-dropped | assert | 6 | `assert ((v_s__0 != null) && ((kd_h0_m0__0 > none) && ds_h0_m0__0)) ==> loc(member(v_s__0, 0), 0).d_ptr_struct_0_node` |
| guard-true | assert | 6 | `assert ((v_s__0 != null) && ((kd_h0_m0__0 > none) && ds_h0_m0__0)) ==> loc(member(v_s__0, 0), 0).d_ptr_struct_0_node` |
| assert-dropped | assert | 5 | `assert ((v_s__0 != null) && (((kv_h0_m0__0 > none) && (kd_h0_m0__0 > none)) && loc(member(v_s__0, 0), 0).d_ptr_struct_0_` |
| assert-dropped | assert | 5 | `assert ((t__0 == null) // (((t__0 == loc(block_of(t__0), offset_of(t__0))) && (0 <= offset_of(t__0))) && (offset_of(t__0` |
| guard-true | assert | 5 | `assert ((v_s__0 != null) && (((kv_h0_m0__0 > none) && (kd_h0_m0__0 > none)) && loc(member(v_s__0, 0), 0).d_ptr_struct_0_` |
| assert-dropped | assert | 4 | `assert ((true && true) && (((0 <= res) ? 1 : 0) != 0)) && (((res <= p_k__1) ? 1 : 0) != 0)` |
| assert-dropped | assert | 4 | `assert (lb_3__0 != null) ==> (!(perm(lvloc(block_of(lb_3__0)).lv) < kl_lb_3__0__0))` |
| assert-dropped | assert | 4 | `assert forperm t: Ref [t.tok] :: (offset_of(p_s__0) == 0) && (t == loc(block_of(p_s__0), (-1)))` |
| guard-true | assert | 4 | `assert (lb_3__0 != null) ==> (!(perm(lvloc(block_of(lb_3__0)).lv) < kl_lb_3__0__0))` |
| assert-dropped | assert | 3 | `assert ((v_s__0 != null) && (kv_h0_m0__1 > none)) ==> (loc(member(v_s__0, 0), 0).v_ptr_struct_0_node == vs_h0_m0__1)` |
| assert-dropped | assert | 3 | `assert (v_t_x2d_x3eleft__1 != null) ==> ((loc(member(v_t_x2d_x3eleft__1, 0), 0).v_ptr_struct_0_tree == null) // (loc(mem` |
| clause-dropped | invariant | 3 | `invariant ((((((0 <= v_i__2) ? 1 : 0) != 0) && (((v_i__2 <= v_k__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (!(((v_k__1 - v_i` |
| clause-dropped | invariant | 3 | `invariant (((((0 <= v_i__2) ? 1 : 0) != 0) && (((v_i__2 <= v_k__1) ? 1 : 0) != 0)) ? 1 : 0) != 0` |
| guard-true | assert | 3 | `assert ((v_s__0 != null) && (kv_h0_m0__1 > none)) ==> (loc(member(v_s__0, 0), 0).v_ptr_struct_0_node == vs_h0_m0__1)` |
| guard-true | assert | 3 | `assert (v_t_x2d_x3eleft__1 != null) ==> ((loc(member(v_t_x2d_x3eleft__1, 0), 0).v_ptr_struct_0_tree == null) // (loc(mem` |
| guard-true | invariant | 3 | `invariant ((((((0 <= v_i__2) ? 1 : 0) != 0) && (((v_i__2 <= v_k__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (!(((v_k__1 - v_i` |
| assert-dropped | assert | 2 | `assert !((perm(t__2.v_int) != write) // (perm(t__2.d_int) != write))` |
| assert-dropped | assert | 2 | `assert (res != null) ==> (!((perm(loc(member(res, 0), 0).v_ptr_struct_0_tree) != write) // (perm(loc(member(res, 0), 0).` |
| assert-dropped | assert | 2 | `assert (res != null) ==> ((loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> (perm(lvloc(block_of(loc(member(res, ` |
| assert-dropped | assert | 2 | `assert (res != null) ==> (perm(PL_tree__0(loc(member(res, 0), 0).v_ptr_struct_0_tree)) >= write)` |
| assert-dropped | assert | 2 | `assert (res != null) ==> loc(member(res, 0), 0).d_ptr_struct_0_tree` |
| clause-dropped | invariant | 2 | `invariant ((((((((((((0 <= v_i__2) ? 1 : 0) != 0) && (((v_i__2 <= v_k__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_to` |
| clause-dropped | invariant | 2 | `invariant ((((((0 <= v_i__0) ? 1 : 0) != 0) && (((v_i__0 <= 3) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> d_v_i__0` |
| guard-true | assert | 2 | `assert (res != null) ==> (!((perm(loc(member(res, 0), 0).v_ptr_struct_0_tree) != write) // (perm(loc(member(res, 0), 0).` |
| guard-true | assert | 2 | `assert (res != null) ==> ((loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> (perm(lvloc(block_of(loc(member(res, ` |
| guard-true | assert | 2 | `assert (res != null) ==> (perm(PL_tree__0(loc(member(res, 0), 0).v_ptr_struct_0_tree)) >= write)` |
| guard-true | assert | 2 | `assert (res != null) ==> loc(member(res, 0), 0).d_ptr_struct_0_tree` |
| guard-true | invariant | 2 | `invariant ((((((((((((0 <= v_i__2) ? 1 : 0) != 0) && (((v_i__2 <= v_k__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_to` |
| guard-true | invariant | 2 | `invariant ((((((0 <= v_i__0) ? 1 : 0) != 0) && (((v_i__0 <= 3) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> d_v_i__0` |
| assert-dropped | assert | 1 | `assert !((perm(loc(member(v_n__0, 1), 0).v_int) != write) // (perm(loc(member(v_n__0, 1), 0).d_int) != write))` |
| assert-dropped | assert | 1 | `assert ((v_n__2 != null) && (((kv_h2_m1__0 > none) && (kd_h2_m1__0 > none)) && loc(member(v_n__2, 1), 0).d_int)) ==> (((` |
| assert-dropped | assert | 1 | `assert ((v_n__2 != null) && ((kd_h2_m1__0 > none) && ds_h2_m1__0)) ==> loc(member(v_n__2, 1), 0).d_int` |
| assert-dropped | assert | 1 | `assert ((v_n__2 != null) && (kv_h2_m1__0 > none)) ==> (loc(member(v_n__2, 1), 0).v_int == vs_h2_m1__0)` |
| assert-dropped | assert | 1 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| assert-dropped | assert | 1 | `assert (v_t__2 != null) ==> (!((!(perm(lvloc(block_of(v_t__2)).lv) > none)) // (!(((v_t__2 == null) // (((v_t__2 == loc(` |
| assert-dropped | assert | 1 | `assert (loc(member(p_f__0, 0), 0).v_ptr_struct_0_tree != null) ==> ((loc(member(loc(member(p_f__0, 0), 0).v_ptr_struct_0` |
| assert-dropped | assert | 1 | `assert (res != null) ==> (!((perm(loc(block_of(res), (-1)).tok) != write) // (!loc(block_of(res), (-1)).tok)))` |
| assert-dropped | assert | 1 | `assert (res != null) ==> (!((perm(loc(member(res, 2), 0).v_int) != write) // (perm(loc(member(res, 2), 0).d_int) != writ` |
| assert-dropped | assert | 1 | `assert (res != null) ==> ((loc(member(res, 0), 0).v_ptr_struct_0_tree == null) // (loc(member(res, 0), 0).v_ptr_struct_0` |
| assert-dropped | assert | 1 | `assert (res != null) ==> (offset_of(res) == 0)` |
| assert-dropped | assert | 1 | `assert (res != null) ==> (perm(lvloc(block_of(res)).lv) == write)` |
| assert-dropped | assert | 1 | `assert (res != null) ==> loc(member(res, 2), 0).d_int` |
| assert-dropped | assert | 1 | `assert d_v_i__0` |
| assert-dropped | assert | 1 | `assert forperm x: Ref [PL_tree__0(x)] :: (x == null) // (x == res)` |
| assert-dropped | assert | 1 | `assert loc(member(v_n__0, 1), 0).d_int` |
| assert-dropped | assert | 1 | `assert perm(PL_tree__0(res)) >= write` |
| assert-dropped | assert | 1 | `assert true && (((res != null) ? 1 : 0) != 0)` |
| clause-dropped | invariant | 1 | `invariant (((0 <= v_i__0) ? 1 : 0) != 0) ==> d_v_i__0` |
| clause-dropped | invariant | 1 | `invariant d_v_i__0` |
| guard-true | assert | 1 | `assert (v_t__2 != null) ==> (!((!(perm(lvloc(block_of(v_t__2)).lv) > none)) // (!(((v_t__2 == null) // (((v_t__2 == loc(` |
| guard-true | assert | 1 | `assert (res != null) ==> (!((perm(loc(block_of(res), (-1)).tok) != write) // (!loc(block_of(res), (-1)).tok)))` |
| guard-true | assert | 1 | `assert (res != null) ==> (!((perm(loc(member(res, 2), 0).v_int) != write) // (perm(loc(member(res, 2), 0).d_int) != writ` |
| guard-true | assert | 1 | `assert (res != null) ==> ((loc(member(res, 0), 0).v_ptr_struct_0_tree == null) // (loc(member(res, 0), 0).v_ptr_struct_0` |
| guard-true | assert | 1 | `assert (res != null) ==> (offset_of(res) == 0)` |
| guard-true | assert | 1 | `assert (res != null) ==> (perm(lvloc(block_of(res)).lv) == write)` |
| guard-true | assert | 1 | `assert (res != null) ==> loc(member(res, 2), 0).d_int` |
| guard-true | invariant | 1 | `invariant (((0 <= v_i__0) ? 1 : 0) != 0) ==> d_v_i__0` |
