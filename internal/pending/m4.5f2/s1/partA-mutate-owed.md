# mutate-owed

334 valid mutants of 36 tests in 79 (class, row shape) groups (shape: the whole folded row); 59 groups are unkilled (no test of the set kills any mutant of the group): **26 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 33 are old (their shape occurs in `build/m4.5f2/s1/base/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

| class | row | survived | tests | example (test, Viper line, C line) | example row |
|---|---|---|---|---|---|
| guard-true | assert | 7 | 5 | tests/memory/negative/pred_rec_call_liveness_not_whole_nodes.c V318 (tests/memory/negative/pred_rec_call_liveness_not_whole_nodes.c:88) | `assert (v_n__1 != null) ==> (perm(lvloc(block_of(v_n__1)).lv) == write)` |
| assert-dropped | assert | 4 | 4 | tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c V236 (tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c:66) | `assert (v_b__2 != null) ==> (!((perm(loc(block_of(v_b__2), (-1)).tok) != write) // (!loc(block_of(v_b__2), (-1)).tok)))` |
| assert-dropped | assert | 4 | 4 | tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c V240 (tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c:66) | `assert (v_b__2 != null) ==> (!((perm(loc(member(v_b__2, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(v_b__2, 0), 0).d_ptr_struct_0_node) != write)))` |
| assert-dropped | assert | 4 | 4 | tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c V243 (tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c:66) | `assert (v_b__2 != null) ==> (!((perm(loc(member(v_b__2, 1), 0).v_int) != write) // (perm(loc(member(v_b__2, 1), 0).d_int) != write)))` |
| assert-dropped | assert | 4 | 4 | tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c V237 (tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c:66) | `assert (v_b__2 != null) ==> (offset_of(v_b__2) == 0)` |
| conjunct-dropped | assert | 4 | 2 | tests/memory/negative/pred_rec_pair_same_pointer.c V233 (tests/memory/negative/pred_rec_pair_same_pointer.c:66) | `assert (true && true) && (((v_b__2 != v_b__2) ? 1 : 0) != 0)` |
| guard-true | assert | 4 | 4 | tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c V236 (tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c:66) | `assert (v_b__2 != null) ==> (!((perm(loc(block_of(v_b__2), (-1)).tok) != write) // (!loc(block_of(v_b__2), (-1)).tok)))` |
| guard-true | assert | 4 | 4 | tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c V240 (tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c:66) | `assert (v_b__2 != null) ==> (!((perm(loc(member(v_b__2, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(v_b__2, 0), 0).d_ptr_struct_0_node) != write)))` |
| guard-true | assert | 4 | 4 | tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c V243 (tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c:66) | `assert (v_b__2 != null) ==> (!((perm(loc(member(v_b__2, 1), 0).v_int) != write) // (perm(loc(member(v_b__2, 1), 0).d_int) != write)))` |
| guard-true | assert | 4 | 4 | tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c V247 (tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c:66) | `assert (v_b__2 != null) ==> ((loc(member(v_b__2, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member(v_b__2, 0), 0).v_ptr_struct_0_node)).lv) == write))` |
| guard-true | assert | 4 | 4 | tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c V237 (tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c:66) | `assert (v_b__2 != null) ==> (offset_of(v_b__2) == 0)` |
| guard-true | assert | 4 | 4 | tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c V246 (tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c:66) | `assert (v_b__2 != null) ==> (perm(P_nodes__1(loc(member(v_b__2, 0), 0).v_ptr_struct_0_node)) >= write)` |
| guard-true | assert | 4 | 4 | tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c V241 (tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c:66) | `assert (v_b__2 != null) ==> loc(member(v_b__2, 0), 0).d_ptr_struct_0_node` |
| guard-true | assert | 4 | 4 | tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c V244 (tests/memory/negative/pred_rec_fold_nested_liveness_nodes.c:66) | `assert (v_b__2 != null) ==> loc(member(v_b__2, 1), 0).d_int` |
| guard-true | assert | 3 | 3 | tests/memory/negative/pred_rec_pair_companion_alias.c V188 (tests/memory/negative/pred_rec_pair_companion_alias.c:57) | `assert (res != null) ==> (perm(lvloc(block_of(res)).lv) == write)` |
| assert-dropped | assert | 2 | 2 | tests/memory/negative/pred_rec_pop_null_branch_no_fold.c V251 (tests/memory/negative/pred_rec_pop_null_branch_no_fold.c:72) | `assert (loc(member(v_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node)).lv) == write)` |
| assert-dropped | assert | 2 | 2 | tests/memory/negative/pred_rec_pair_same_pointer.c V233 (tests/memory/negative/pred_rec_pair_same_pointer.c:66) | `assert (true && true) && (((v_b__2 != v_b__2) ? 1 : 0) != 0)` |
| bound-widened | assert | 2 | 1 | tests/memory/negative/pred_rec_call_null_stack.c V453 (tests/memory/negative/pred_rec_call_null_stack.c:112) | `assert ((null == null) // (((null == loc(block_of(null), offset_of(null))) && (0 <= offset_of(null))) && (offset_of(null) <= len(block_of(null))))) && (((null != null) && (offset_of(null) < len(block_` |
| conjunct-dropped | assert | 2 | 1 | tests/memory/negative/pred_rec_call_null_stack.c V453 (tests/memory/negative/pred_rec_call_null_stack.c:112) | `assert ((null == null) // (((null == loc(block_of(null), offset_of(null))) && (0 <= offset_of(null))) && (offset_of(null) <= len(block_of(null))))) && (((null != null) && (offset_of(null) < len(block_` |
| conjunct-dropped | assert | 2 | 1 | tests/memory/negative/pred_rec_return_liveness_not_whole_nodes.c V149 (tests/memory/negative/pred_rec_return_liveness_not_whole_nodes.c:46) | `assert true && (((res != null) ? 1 : 0) != 0)` |
| guard-true | assert | 2 | 2 | tests/memory/negative/pred_rec_pop_null_branch_no_fold.c V251 (tests/memory/negative/pred_rec_pop_null_branch_no_fold.c:72) | `assert (loc(member(v_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node)).lv) == write)` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/pred_rec_fold_null_not_nullable.c V234 (tests/memory/negative/pred_rec_fold_null_not_nullable.c:69) | `assert !((perm(loc(member(null, 0), 0).v_int) != write) // (perm(loc(member(null, 0), 0).d_int) != write))` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/pred_rec_call_null_stack.c V453 (tests/memory/negative/pred_rec_call_null_stack.c:112) | `assert ((null == null) // (((null == loc(block_of(null), offset_of(null))) && (0 <= offset_of(null))) && (offset_of(null) <= len(block_of(null))))) && (((null != null) && (offset_of(null) < len(block_` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/pred_rec_fold_null_not_nullable.c V235 (tests/memory/negative/pred_rec_fold_null_not_nullable.c:69) | `assert loc(member(null, 0), 0).d_int` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/pred_rec_call_null_stack.c V454 (tests/memory/negative/pred_rec_call_null_stack.c:112) | `assert perm(P_stack__1(null)) >= write` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/pred_rec_return_liveness_not_whole_nodes.c V149 (tests/memory/negative/pred_rec_return_liveness_not_whole_nodes.c:46) | `assert true && (((res != null) ? 1 : 0) != 0)` |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| conjunct-dropped | assert | 14 | `assert ((v_n__1 == null) // (((v_n__1 == loc(block_of(v_n__1), offset_of(v_n__1))) && (0 <= offset_of(v_n__1))) && (offs` |
| assert-dropped | assert | 13 | `assert (v_n__1 != null) ==> (perm(lvloc(block_of(v_n__1)).lv) > none)` |
| assert-dropped | assert | 12 | `assert v_b__1 != null` |
| bound-widened | assert | 8 | `assert ((v_s__0 == null) // (((v_s__0 == loc(block_of(v_s__0), offset_of(v_s__0))) && (0 <= offset_of(v_s__0))) && (offs` |
| conjunct-dropped | assert | 8 | `assert ((v_s__0 == null) // (((v_s__0 == loc(block_of(v_s__0), offset_of(v_s__0))) && (0 <= offset_of(v_s__0))) && (offs` |
| assert-dropped | assert | 7 | `assert ((v_n__1 == null) // (((v_n__1 == loc(block_of(v_n__1), offset_of(v_n__1))) && (0 <= offset_of(v_n__1))) && (offs` |
| assert-dropped | assert | 6 | `assert !((perm(loc(block_of(v_b__1), (-1)).tok) != write) // (!loc(block_of(v_b__1), (-1)).tok))` |
| assert-dropped | assert | 6 | `assert !((perm(loc(member(v_b__1, 0), 0).v_ptr_struct_0_cell) != write) // (perm(loc(member(v_b__1, 0), 0).d_ptr_struct_` |
| assert-dropped | assert | 6 | `assert offset_of(v_b__1) == 0` |
| bound-widened | assert | 6 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| conjunct-dropped | assert | 6 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| assert-dropped | assert | 4 | `assert ((v_s__0 == null) // (((v_s__0 == loc(block_of(v_s__0), offset_of(v_s__0))) && (0 <= offset_of(v_s__0))) && (offs` |
| assert-dropped | assert | 4 | `assert loc(member(v_b__1, 0), 0).v_ptr_struct_0_cell != null` |
| bound-widened | assert | 4 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| conjunct-dropped | assert | 4 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| assert-dropped | assert | 3 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| assert-dropped | assert | 3 | `assert forperm x: Ref [P_box__1(x)] :: x == p_b__0` |
| assert-dropped | assert | 2 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| assert-dropped | assert | 2 | `assert null != null` |
| assert-dropped | assert | 2 | `assert res != null` |
| assert-dropped | assert | 1 | `assert !((perm(loc(block_of(null), (-1)).tok) != write) // (!loc(block_of(null), (-1)).tok))` |
| assert-dropped | assert | 1 | `assert (!(v_n__0 == null)) ==> (!((perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(v_n` |
| assert-dropped | assert | 1 | `assert (!(v_n__0 == null)) ==> (!((perm(loc(member(v_n__0, 1), 0).v_int) != write) // (perm(loc(member(v_n__0, 1), 0).d_` |
| assert-dropped | assert | 1 | `assert (!(v_n__0 == null)) ==> (offset_of(v_n__0) == 0)` |
| assert-dropped | assert | 1 | `assert (!(v_n__0 == null)) ==> (perm(lvloc(block_of(v_n__0)).lv) == write)` |
| assert-dropped | assert | 1 | `assert false` |
| assert-dropped | assert | 1 | `assert offset_of(null) == 0` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(null)).lv) == write` |
| guard-true | assert | 1 | `assert (!(v_n__0 == null)) ==> (!((perm(loc(block_of(v_n__0), (-1)).tok) != write) // (!loc(block_of(v_n__0), (-1)).tok)` |
| guard-true | assert | 1 | `assert (!(v_n__0 == null)) ==> (!((perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(v_n` |
| guard-true | assert | 1 | `assert (!(v_n__0 == null)) ==> (!((perm(loc(member(v_n__0, 1), 0).v_int) != write) // (perm(loc(member(v_n__0, 1), 0).d_` |
| guard-true | assert | 1 | `assert (!(v_n__0 == null)) ==> (offset_of(v_n__0) == 0)` |
| guard-true | assert | 1 | `assert (!(v_n__0 == null)) ==> (perm(lvloc(block_of(v_n__0)).lv) == write)` |
