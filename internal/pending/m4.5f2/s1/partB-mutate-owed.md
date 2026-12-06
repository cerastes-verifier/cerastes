# partB-mutate-owed

367 valid mutants of 32 tests in 105 (class, row shape) groups (shape: the whole folded row); 65 groups are unkilled (no test of the set kills any mutant of the group): **13 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 52 are old (their shape occurs in `build/m4.5f2/s1/base2/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

| class | row | survived | tests | example (test, Viper line, C line) | example row |
|---|---|---|---|---|---|
| bound-widened | ensures | 8 | 4 | tests/memory/negative/pred_rec_get_capped_getter_ensures_unproved.c V39 (tests/memory/negative/pred_rec_get_capped_getter_ensures_unproved.c:22) | `ensures (0 <= result) && (result <= 1)` |
| guard-true | assert | 7 | 7 | tests/memory/negative/pred_rec_get_capped_cons_bound_too_loose.c V132 (tests/memory/negative/pred_rec_get_capped_cons_bound_too_loose.c:47) | `assert (v_n__2 != null) ==> (pg_nodes_count__0(loc(member(v_n__2, 0), 0).v_ptr_struct_0_node) < 2)` |
| bound-widened | assert | 3 | 3 | tests/memory/negative/pred_rec_get_capped_getter_ensures_unproved.c V63 (tests/memory/negative/pred_rec_get_capped_getter_ensures_unproved.c:22) | `assert (!(((p_n__0 == null) ? 1 : 0) != 0)) ==> (!(((1 + hva_pg_nodes_count__0__pg_nodes_count__0_pre(hv_0_m0_pre)) < (-2147483648)) // (2147483647 < (1 + hva_pg_nodes_count__0__pg_nodes_count__0_pre(` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/pred_rec_get_nodes_count_unguarded.c V62 (tests/memory/negative/pred_rec_get_nodes_count_unguarded.c:22) | `assert !(((1 + hva_pg_nodes_count__0__pg_nodes_count__0_pre(hv_0_m0_pre)) < (-2147483648)) // (2147483647 < (1 + hva_pg_nodes_count__0__pg_nodes_count__0_pre(hv_0_m0_pre))))` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/pred_rec_get_capped_cons_bound_too_loose.c V131 (tests/memory/negative/pred_rec_get_capped_cons_bound_too_loose.c:47) | `assert (v_n__2 != null) ==> (0 <= pg_nodes_count__0(loc(member(v_n__2, 0), 0).v_ptr_struct_0_node))` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/pred_rec_get_nodes_cons_no_bound_overflow.c V327 (tests/memory/negative/pred_rec_get_nodes_cons_no_bound_overflow.c:40) | `assert true ==> (p_rest__0 == p_rest__0)` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/pred_rec_get_nodes_cons_no_bound_overflow.c V326 (tests/memory/negative/pred_rec_get_nodes_cons_no_bound_overflow.c:40) | `assert true ==> (res == res)` |
| bound-widened | assert | 1 | 1 | tests/memory/negative/pred_rec_get_nodes_count_unguarded.c V62 (tests/memory/negative/pred_rec_get_nodes_count_unguarded.c:22) | `assert !(((1 + hva_pg_nodes_count__0__pg_nodes_count__0_pre(hv_0_m0_pre)) < (-2147483648)) // (2147483647 < (1 + hva_pg_nodes_count__0__pg_nodes_count__0_pre(hv_0_m0_pre))))` |
| bound-widened | assert | 1 | 1 | tests/memory/negative/pred_rec_get_stack_push_no_bound_overflow.c V494 (tests/memory/negative/pred_rec_get_stack_push_no_bound_overflow.c:62) | `assert ((p_s__0 != null) && (p_s__0 != null)) ==> (!(((hva_f_stack_push__5__pg_stack_count__2_pre(p_s__0) + 1) < (-2147483648)) // (2147483647 < (hva_f_stack_push__5__pg_stack_count__2_pre(p_s__0) + 1` |
| bound-widened | assert | 1 | 1 | tests/memory/negative/pred_rec_get_capped_cons_bound_too_loose.c V131 (tests/memory/negative/pred_rec_get_capped_cons_bound_too_loose.c:47) | `assert (v_n__2 != null) ==> (0 <= pg_nodes_count__0(loc(member(v_n__2, 0), 0).v_ptr_struct_0_node))` |
| bound-widened | assert | 1 | 1 | tests/memory/negative/pred_rec_get_nodes_cons_no_bound_overflow.c V328 (tests/memory/negative/pred_rec_get_nodes_cons_no_bound_overflow.c:40) | `assert true ==> (!(((hva_f_nodes_cons__3__pg_nodes_count__0_pre(p_rest__0) + 1) < (-2147483648)) // (2147483647 < (hva_f_nodes_cons__3__pg_nodes_count__0_pre(p_rest__0) + 1))))` |
| guard-true | assert | 1 | 1 | tests/memory/negative/pred_rec_get_stack_push_no_bound_overflow.c V494 (tests/memory/negative/pred_rec_get_stack_push_no_bound_overflow.c:62) | `assert ((p_s__0 != null) && (p_s__0 != null)) ==> (!(((hva_f_stack_push__5__pg_stack_count__2_pre(p_s__0) + 1) < (-2147483648)) // (2147483647 < (hva_f_stack_push__5__pg_stack_count__2_pre(p_s__0) + 1` |
| guard-true | assert | 1 | 1 | tests/memory/negative/pred_rec_get_capped_cons_bound_too_loose.c V131 (tests/memory/negative/pred_rec_get_capped_cons_bound_too_loose.c:47) | `assert (v_n__2 != null) ==> (0 <= pg_nodes_count__0(loc(member(v_n__2, 0), 0).v_ptr_struct_0_node))` |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| assert-dropped | assert | 12 | `assert perm(P_nodes__1(v_c__2)) > none` |
| assert-dropped | assert | 10 | `assert (v_c__2 != null) ==> (perm(lvloc(block_of(v_c__2)).lv) > none)` |
| assert-dropped | assert | 10 | `assert perm(P_nodes__1(v_c__2)) >= write` |
| assert-dropped | assert | 7 | `assert (v_n__2 != null) ==> (!((perm(loc(block_of(v_n__2), (-1)).tok) != write) // (!loc(block_of(v_n__2), (-1)).tok)))` |
| assert-dropped | assert | 7 | `assert (v_n__2 != null) ==> (!((perm(loc(member(v_n__2, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(v_n__2` |
| assert-dropped | assert | 7 | `assert (v_n__2 != null) ==> (!((perm(loc(member(v_n__2, 1), 0).v_int) != write) // (perm(loc(member(v_n__2, 1), 0).d_int` |
| assert-dropped | assert | 7 | `assert (v_n__2 != null) ==> ((loc(member(v_n__2, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member` |
| assert-dropped | assert | 7 | `assert (v_n__2 != null) ==> (offset_of(v_n__2) == 0)` |
| assert-dropped | assert | 7 | `assert (v_n__2 != null) ==> (perm(P_nodes__1(loc(member(v_n__2, 0), 0).v_ptr_struct_0_node)) >= write)` |
| assert-dropped | assert | 7 | `assert (v_n__2 != null) ==> loc(member(v_n__2, 0), 0).d_ptr_struct_0_node` |
| assert-dropped | assert | 7 | `assert (v_n__2 != null) ==> loc(member(v_n__2, 1), 0).d_int` |
| assert-dropped | assert | 7 | `assert perm(lvloc(block_of(v_s__0)).lv) == write` |
| guard-true | assert | 7 | `assert (v_n__2 != null) ==> (!((perm(loc(block_of(v_n__2), (-1)).tok) != write) // (!loc(block_of(v_n__2), (-1)).tok)))` |
| guard-true | assert | 7 | `assert (v_n__2 != null) ==> (!((perm(loc(member(v_n__2, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(v_n__2` |
| guard-true | assert | 7 | `assert (v_n__2 != null) ==> (!((perm(loc(member(v_n__2, 1), 0).v_int) != write) // (perm(loc(member(v_n__2, 1), 0).d_int` |
| guard-true | assert | 7 | `assert (v_n__2 != null) ==> ((loc(member(v_n__2, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member` |
| guard-true | assert | 7 | `assert (v_n__2 != null) ==> (offset_of(v_n__2) == 0)` |
| guard-true | assert | 7 | `assert (v_n__2 != null) ==> (perm(P_nodes__1(loc(member(v_n__2, 0), 0).v_ptr_struct_0_node)) >= write)` |
| guard-true | assert | 7 | `assert (v_n__2 != null) ==> loc(member(v_n__2, 0), 0).d_ptr_struct_0_node` |
| guard-true | assert | 7 | `assert (v_n__2 != null) ==> loc(member(v_n__2, 1), 0).d_int` |
| conjunct-dropped | assert | 6 | `assert ((v_s__0 == null) // (((v_s__0 == loc(block_of(v_s__0), offset_of(v_s__0))) && (0 <= offset_of(v_s__0))) && (offs` |
| assert-dropped | assert | 4 | `assert perm(P_nodes__1(res)) > none` |
| conjunct-dropped | assert | 4 | `assert ((v_c__2 == null) // (((v_c__2 == loc(block_of(v_c__2), offset_of(v_c__2))) && (0 <= offset_of(v_c__2))) && (offs` |
| conjunct-dropped | assert | 4 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| assert-dropped | assert | 3 | `assert (!(((p_n__0 == null) ? 1 : 0) != 0)) ==> (p_n__0 != null)` |
| assert-dropped | assert | 3 | `assert ((v_s__0 == null) // (((v_s__0 == loc(block_of(v_s__0), offset_of(v_s__0))) && (0 <= offset_of(v_s__0))) && (offs` |
| assert-dropped | assert | 3 | `assert (v_c__2 != null) ==> (perm(lvloc(block_of(v_c__2)).lv) == write)` |
| assert-dropped | assert | 3 | `assert perm(P_nodes__1(res)) >= write` |
| assert-dropped | assert | 2 | `assert ((p_s__0 != null) && (p_s__0 != null)) ==> (p_s__0 == p_s__0)` |
| assert-dropped | assert | 2 | `assert ((v_c__2 == null) // (((v_c__2 == loc(block_of(v_c__2), offset_of(v_c__2))) && (0 <= offset_of(v_c__2))) && (offs` |
| assert-dropped | assert | 2 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| assert-dropped | assert | 2 | `assert (res != null) ==> (perm(lvloc(block_of(res)).lv) == write)` |
| assert-dropped | assert | 2 | `assert loc(member(v_n__0, 0), 0).d_ptr_struct_0_node` |
| bound-widened | assert | 2 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| conjunct-dropped | assert | 2 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| guard-true | assert | 2 | `assert ((p_s__0 != null) && (p_s__0 != null)) ==> (p_s__0 == p_s__0)` |
| assert-dropped | assert | 1 | `assert !((perm(loc(block_of(v_s__0), (-1)).tok) != write) // (!loc(block_of(v_s__0), (-1)).tok))` |
| assert-dropped | assert | 1 | `assert !((perm(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(v_s__0, 0), 0).d_ptr_struct_` |
| assert-dropped | assert | 1 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| assert-dropped | assert | 1 | `assert (loc(member(v_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member(v_s__0, 0), 0).v_ptr_` |
| assert-dropped | assert | 1 | `assert p_a__0 != p_b__1` |
| assert-dropped | assert | 1 | `assert forperm t: Ref [t.tok] :: false` |
| assert-dropped | assert | 1 | `assert forperm x: Ref [P_stack__3(x)] :: (x == p_a__0) // (x == p_b__1)` |
| assert-dropped | assert | 1 | `assert forperm x: Ref [P_nodes__1(x)] :: false` |
| assert-dropped | assert | 1 | `assert loc(member(v_head__1, 1), 0).d_int` |
| assert-dropped | assert | 1 | `assert offset_of(v_s__0) == 0` |
| assert-dropped | assert | 1 | `assert perm(P_nodes__1(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node)) >= write` |
| assert-dropped | assert | 1 | `assert perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) > none` |
| assert-dropped | assert | 1 | `assert perm(loc(member(v_head__1, 1), 0).v_int) > none` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(res)).lv) == write` |
| assert-dropped | assert | 1 | `assert res != null` |
| guard-true | assert | 1 | `assert (loc(member(v_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member(v_s__0, 0), 0).v_ptr_` |
