# lane-c-owed

1009 valid mutants of 39 tests in 114 (class, row shape) groups (shape: the whole folded row); 72 groups are unkilled (no test of the set kills any mutant of the group): **3 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 69 are old (their shape occurs in `build/m4.5f5/s3/base/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

| class | row | survived | tests | example (test, Viper line, C line) | example row |
|---|---|---|---|---|---|
| bound-widened | assert | 2 | 1 | tests/memory/negative/own_nodes_item_two_subs_same.c V108 (tests/memory/negative/own_nodes_item_two_subs_same.c:35) | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= len(block_of(res))))) && (((res != null) && (offset_of(res) < len(block_of(res)))` |
| conjunct-dropped | assert | 2 | 1 | tests/memory/negative/own_nodes_item_two_subs_same.c V108 (tests/memory/negative/own_nodes_item_two_subs_same.c:35) | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= len(block_of(res))))) && (((res != null) && (offset_of(res) < len(block_of(res)))` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/own_nodes_item_two_subs_same.c V108 (tests/memory/negative/own_nodes_item_two_subs_same.c:35) | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= len(block_of(res))))) && (((res != null) && (offset_of(res) < len(block_of(res)))` |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| assert-dropped | assert | 21 | `assert (v_g__1 != null) ==> (!((perm(loc(member(v_g__1, 0), 0).v_ptr_struct_0_item) != write) // (perm(loc(member(v_g__1` |
| assert-dropped | assert | 21 | `assert (v_g__1 != null) ==> ((loc(member(v_g__1, 0), 0).v_ptr_struct_0_item != null) ==> (perm(lvloc(block_of(loc(member` |
| assert-dropped | assert | 21 | `assert (v_g__1 != null) ==> (perm(PL_item__1(loc(member(v_g__1, 0), 0).v_ptr_struct_0_item)) >= write)` |
| assert-dropped | assert | 21 | `assert (v_g__1 != null) ==> loc(member(v_g__1, 0), 0).d_ptr_struct_0_item` |
| assert-dropped | assert | 19 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(member(loc(member(p_s__0, 0), 0).v_ptr_s` |
| assert-dropped | assert | 19 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_0` |
| assert-dropped | assert | 19 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(PL_node__0(loc(member(loc(member(p_s__0, 0), 0)` |
| assert-dropped | assert | 19 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_0_n` |
| assert-dropped | assert | 15 | `assert forperm t: Ref [t.tok] :: false` |
| assert-dropped | assert | 14 | `assert loc(member(p_s__0, 0), 0).d_ptr_struct_0_node` |
| assert-dropped | assert | 13 | `assert (v_g__1 != null) ==> (offset_of(v_g__1) == 0)` |
| assert-dropped | assert | 13 | `assert p_s__0 != null` |
| assert-dropped | assert | 12 | `assert perm(PL_folder__0(v_g__1)) >= write` |
| bound-widened | assert | 12 | `assert ((v_i__0 == null) // (((v_i__0 == loc(block_of(v_i__0), offset_of(v_i__0))) && (0 <= offset_of(v_i__0))) && (offs` |
| conjunct-dropped | assert | 12 | `assert ((v_i__0 == null) // (((v_i__0 == loc(block_of(v_i__0), offset_of(v_i__0))) && (0 <= offset_of(v_i__0))) && (offs` |
| conjunct-dropped | assert | 12 | `assert ((v_g__1 == null) // (((v_g__1 == loc(block_of(v_g__1), offset_of(v_g__1))) && (0 <= offset_of(v_g__1))) && (offs` |
| assert-dropped | assert | 11 | `assert !((perm(loc(member(p_s__0, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(p_s__0, 0), 0).d_ptr_struct_` |
| assert-dropped | assert | 11 | `assert (v_g__1 != null) ==> (!((perm(loc(member(v_g__1, 1), 0).v_int) != write) // (perm(loc(member(v_g__1, 1), 0).d_int` |
| assert-dropped | assert | 11 | `assert (v_g__1 != null) ==> loc(member(v_g__1, 1), 0).d_int` |
| assert-dropped | assert | 11 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(block_of(loc(member(p_s__0, 0), 0).v_ptr` |
| assert-dropped | assert | 11 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (block_of(loc(member(p_s__0, 0), 0).v_ptr_struct_0_no` |
| assert-dropped | assert | 11 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (offset_of(loc(member(p_s__0, 0), 0).v_ptr_struct_0_n` |
| assert-dropped | assert | 11 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member(p_s__0, 0), 0).v_ptr_` |
| assert-dropped | assert | 11 | `assert perm(PL_node__0(loc(member(p_s__0, 0), 0).v_ptr_struct_0_node)) >= write` |
| assert-dropped | assert | 9 | `assert !((perm(loc(block_of(p_s__0), (-1)).tok) != write) // (!loc(block_of(p_s__0), (-1)).tok))` |
| assert-dropped | assert | 9 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(member(loc(member(p_s__0, 0), 0).v_ptr_s` |
| assert-dropped | assert | 9 | `assert offset_of(p_s__0) == 0` |
| assert-dropped | assert | 9 | `assert perm(lvloc(block_of(p_s__0)).lv) == write` |
| conjunct-dropped | assert | 8 | `assert true && (((res != null) ? 1 : 0) != 0)` |
| assert-dropped | assert | 7 | `assert (res != null) ==> (!((perm(loc(member(res, 0), 0).v_ptr_struct_0_item) != write) // (perm(loc(member(res, 0), 0).` |
| assert-dropped | assert | 7 | `assert (res != null) ==> ((loc(member(res, 0), 0).v_ptr_struct_0_item != null) ==> (perm(lvloc(block_of(loc(member(res, ` |
| assert-dropped | assert | 7 | `assert forperm t: Ref [t.tok] :: (offset_of(p_f__0) == 0) && (t == loc(block_of(p_f__0), (-1)))` |
| conjunct-dropped | assert | 7 | `assert forperm t: Ref [t.tok] :: (offset_of(p_f__0) == 0) && (t == loc(block_of(p_f__0), (-1)))` |
| guard-true | assert | 7 | `assert (res != null) ==> (!((perm(loc(member(res, 0), 0).v_ptr_struct_0_item) != write) // (perm(loc(member(res, 0), 0).` |
| guard-true | assert | 7 | `assert (res != null) ==> ((loc(member(res, 0), 0).v_ptr_struct_0_item != null) ==> (perm(lvloc(block_of(loc(member(res, ` |
| guard-true | assert | 7 | `assert (res != null) ==> (perm(PL_item__1(loc(member(res, 0), 0).v_ptr_struct_0_item)) >= write)` |
| guard-true | assert | 7 | `assert (res != null) ==> loc(member(res, 0), 0).d_ptr_struct_0_item` |
| assert-dropped | assert | 6 | `assert ((v_i__0 == null) // (((v_i__0 == loc(block_of(v_i__0), offset_of(v_i__0))) && (0 <= offset_of(v_i__0))) && (offs` |
| assert-dropped | assert | 6 | `assert ((v_g__1 == null) // (((v_g__1 == loc(block_of(v_g__1), offset_of(v_g__1))) && (0 <= offset_of(v_g__1))) && (offs` |
| bound-widened | assert | 6 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| conjunct-dropped | assert | 6 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| assert-dropped | assert | 4 | `assert (res != null) ==> (!((perm(loc(block_of(res), (-1)).tok) != write) // (!loc(block_of(res), (-1)).tok)))` |
| assert-dropped | assert | 4 | `assert (res != null) ==> (offset_of(res) == 0)` |
| assert-dropped | assert | 4 | `assert (res != null) ==> (perm(lvloc(block_of(res)).lv) == write)` |
| assert-dropped | assert | 4 | `assert perm(PL_folder__0(res)) >= write` |
| assert-dropped | assert | 4 | `assert true && (((res != null) ? 1 : 0) != 0)` |
| guard-true | assert | 4 | `assert (res != null) ==> (!((perm(loc(block_of(res), (-1)).tok) != write) // (!loc(block_of(res), (-1)).tok)))` |
| guard-true | assert | 4 | `assert (res != null) ==> (offset_of(res) == 0)` |
| guard-true | assert | 4 | `assert (res != null) ==> (perm(lvloc(block_of(res)).lv) == write)` |
| assert-dropped | assert | 3 | `assert !((perm(loc(member(p_f__0, 1), 0).v_int) != write) // (perm(loc(member(p_f__0, 1), 0).d_int) != write))` |
| assert-dropped | assert | 3 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| assert-dropped | assert | 3 | `assert (loc(member(p_b__0, 1), 0).v_ptr_struct_1_tree != null) ==> ((loc(member(loc(member(p_b__0, 1), 0).v_ptr_struct_1` |
| assert-dropped | assert | 3 | `assert (res != null) ==> (!((perm(loc(member(res, 1), 0).v_int) != write) // (perm(loc(member(res, 1), 0).d_int) != writ` |
| assert-dropped | assert | 3 | `assert (res != null) ==> loc(member(res, 1), 0).d_int` |
| assert-dropped | assert | 3 | `assert loc(member(p_f__0, 1), 0).d_int` |
| guard-true | assert | 3 | `assert (res != null) ==> (!((perm(loc(member(res, 1), 0).v_int) != write) // (perm(loc(member(res, 1), 0).d_int) != writ` |
| guard-true | assert | 3 | `assert (res != null) ==> loc(member(res, 1), 0).d_int` |
| assert-dropped | assert | 2 | `assert (v_s_x2d_x3eroot__2 != null) ==> ((loc(member(v_s_x2d_x3eroot__2, 0), 0).v_ptr_struct_0_tree == null) // (loc(mem` |
| assert-dropped | assert | 2 | `assert (loc(member(p_i__0, 0), 0).v_ptr_struct_0_item == null) // (loc(member(p_i__0, 0), 0).v_ptr_struct_0_item != loc(` |
| bound-widened | assert | 2 | `assert ((v_s__0 == null) // (((v_s__0 == loc(block_of(v_s__0), offset_of(v_s__0))) && (0 <= offset_of(v_s__0))) && (offs` |
| bound-widened | assert | 2 | `assert (v_g__1 != null) ==> (!((!(perm(lvloc(block_of(v_g__1)).lv) > none)) // (!(((v_g__1 == null) // (((v_g__1 == loc(` |
| conjunct-dropped | assert | 2 | `assert ((v_s__0 == null) // (((v_s__0 == loc(block_of(v_s__0), offset_of(v_s__0))) && (0 <= offset_of(v_s__0))) && (offs` |
| conjunct-dropped | assert | 2 | `assert (true && (((v_q__1 != null) ? 1 : 0) != 0)) && (((v_q__1 != v_q__1) ? 1 : 0) != 0)` |
| assert-dropped | assert | 1 | `assert !((perm(t__0.v_ptr_struct_1_folder) != write) // (perm(t__0.d_ptr_struct_1_folder) != write))` |
| assert-dropped | assert | 1 | `assert ((v_s__0 == null) // (((v_s__0 == loc(block_of(v_s__0), offset_of(v_s__0))) && (0 <= offset_of(v_s__0))) && (offs` |
| assert-dropped | assert | 1 | `assert (true && (((v_q__1 != null) ? 1 : 0) != 0)) && (((v_q__1 != v_q__1) ? 1 : 0) != 0)` |
| assert-dropped | assert | 1 | `assert forperm x: Ref [PL_shelf__1(x)] :: (x == null) // (x == res)` |
| guard-true | assert | 1 | `assert (v_g__1 != null) ==> (!((!(perm(lvloc(block_of(v_g__1)).lv) > none)) // (!(((v_g__1 == null) // (((v_g__1 == loc(` |
| guard-true | assert | 1 | `assert (res != null) ==> ((loc(member(res, 1), 0).v_ptr_struct_0_folder == null) // (loc(member(res, 1), 0).v_ptr_struct` |
