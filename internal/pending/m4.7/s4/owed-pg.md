# owed-pg

518 valid mutants of 38 tests in 142 (class, row shape) groups (shape: the whole folded row); 118 groups are unkilled (no test of the set kills any mutant of the group): **21 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 97 are old (their shape occurs in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/c2/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

| class | row | survived | tests | example (test, Viper line, C line) | example row |
|---|---|---|---|---|---|
| assert-dropped | assert | 4 | 1 | tests/memory/negative/fnptr_grant_file_read_untested.c V142 (tests/memory/negative/fnptr_grant_file_read_untested.c:46) | `assert perm(loc(member(v_f__0, 0), 0).v_ptr_struct_0_size_ops) >= (((((((((((((perm(loc(member(v_f__0, 0), 0).v_ptr_struct_0_size_ops) < perm(loc(member(v_f__0, 0), 0).d_ptr_struct_0_size_ops)) ? perm` |
| guard-true | assert | 4 | 4 | tests/memory/negative/fnptr_pred_callbacks_push_null.c V114 (tests/memory/negative/fnptr_pred_callbacks_push_null.c:47) | `assert (v_n__1 != null) ==> (loc(member(v_n__1, 1), 0).v_fn_1_int_x20_x28int_x29 != 0)` |
| assert-dropped | assert | 2 | 1 | tests/memory/negative/fnptr_grant_file_read_untested.c V174 (tests/memory/negative/fnptr_grant_file_read_untested.c:46) | `assert perm(loc(member(loc(member(p_f__0, 0), 0).v_ptr_struct_0_size_ops, 0), 0).v_fn_1_size_fn) >= amt_1` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/fnptr_grant_file_read_untested.c V141 (tests/memory/negative/fnptr_grant_file_read_untested.c:46) | `assert (((((((((((((perm(loc(member(v_f__0, 0), 0).v_ptr_struct_0_size_ops) < perm(loc(member(v_f__0, 0), 0).d_ptr_struct_0_size_ops)) ? perm(loc(member(v_f__0, 0), 0).v_ptr_struct_0_size_ops) : perm(` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/fnptr_node_payload_untested.c V433 (tests/memory/negative/fnptr_node_payload_untested.c:74) | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_1_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_1_node, 1), 0).v_ptr_struct_0_ops != null) ==> (!((perm(loc(block_of(loc(member(l` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/fnptr_node_payload_untested.c V438 (tests/memory/negative/fnptr_node_payload_untested.c:74) | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_1_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_1_node, 1), 0).v_ptr_struct_0_ops != null) ==> (!((perm(loc(member(loc(member(loc` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/fnptr_node_payload_untested.c V440 (tests/memory/negative/fnptr_node_payload_untested.c:74) | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_1_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_1_node, 1), 0).v_ptr_struct_0_ops != null) ==> (!((perm(loc(member(loc(member(loc` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/fnptr_node_payload_untested.c V434 (tests/memory/negative/fnptr_node_payload_untested.c:74) | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_1_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_1_node, 1), 0).v_ptr_struct_0_ops != null) ==> (offset_of(loc(member(loc(member(p` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/fnptr_node_payload_untested.c V439 (tests/memory/negative/fnptr_node_payload_untested.c:74) | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_1_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_1_node, 1), 0).v_ptr_struct_0_ops != null) ==> loc(member(loc(member(loc(member(p` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/fnptr_node_payload_untested.c V441 (tests/memory/negative/fnptr_node_payload_untested.c:74) | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_1_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_1_node, 1), 0).v_ptr_struct_0_ops != null) ==> loc(member(loc(member(loc(member(p` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/fnptr_grant_file_read_untested.c V140 (tests/memory/negative/fnptr_grant_file_read_untested.c:46) | `assert none < (((((((((((((perm(loc(member(v_f__0, 0), 0).v_ptr_struct_0_size_ops) < perm(loc(member(v_f__0, 0), 0).d_ptr_struct_0_size_ops)) ? perm(loc(member(v_f__0, 0), 0).v_ptr_struct_0_size_ops) ` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/fnptr_grant_file_read_untested.c V136 (tests/memory/negative/fnptr_grant_file_read_untested.c:46) | `assert perm(loc(member(v_f__0, 2), 0).d_long) > none` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/fnptr_grant_file_read_untested.c V147 (tests/memory/negative/fnptr_grant_file_read_untested.c:46) | `assert perm(loc(member(v_f__0, 2), 0).d_long) >= (((((((((((((perm(loc(member(v_f__0, 0), 0).v_ptr_struct_0_size_ops) < perm(loc(member(v_f__0, 0), 0).d_ptr_struct_0_size_ops)) ? perm(loc(member(v_f__` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/fnptr_grant_file_read_untested.c V146 (tests/memory/negative/fnptr_grant_file_read_untested.c:46) | `assert perm(loc(member(v_f__0, 2), 0).v_long) >= (((((((((((((perm(loc(member(v_f__0, 0), 0).v_ptr_struct_0_size_ops) < perm(loc(member(v_f__0, 0), 0).d_ptr_struct_0_size_ops)) ? perm(loc(member(v_f__` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/fnptr_grant_file_read_untested.c V148 (tests/memory/negative/fnptr_grant_file_read_untested.c:46) | `assert perm(lvloc(block_of(v_f__0)).lv) >= (((((((((((((perm(loc(member(v_f__0, 0), 0).v_ptr_struct_0_size_ops) < perm(loc(member(v_f__0, 0), 0).d_ptr_struct_0_size_ops)) ? perm(loc(member(v_f__0, 0),` |
| guard-true | assert | 1 | 1 | tests/memory/negative/fnptr_node_payload_untested.c V433 (tests/memory/negative/fnptr_node_payload_untested.c:74) | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_1_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_1_node, 1), 0).v_ptr_struct_0_ops != null) ==> (!((perm(loc(block_of(loc(member(l` |
| guard-true | assert | 1 | 1 | tests/memory/negative/fnptr_node_payload_untested.c V438 (tests/memory/negative/fnptr_node_payload_untested.c:74) | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_1_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_1_node, 1), 0).v_ptr_struct_0_ops != null) ==> (!((perm(loc(member(loc(member(loc` |
| guard-true | assert | 1 | 1 | tests/memory/negative/fnptr_node_payload_untested.c V440 (tests/memory/negative/fnptr_node_payload_untested.c:74) | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_1_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_1_node, 1), 0).v_ptr_struct_0_ops != null) ==> (!((perm(loc(member(loc(member(loc` |
| guard-true | assert | 1 | 1 | tests/memory/negative/fnptr_node_payload_untested.c V434 (tests/memory/negative/fnptr_node_payload_untested.c:74) | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_1_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_1_node, 1), 0).v_ptr_struct_0_ops != null) ==> (offset_of(loc(member(loc(member(p` |
| guard-true | assert | 1 | 1 | tests/memory/negative/fnptr_node_payload_untested.c V439 (tests/memory/negative/fnptr_node_payload_untested.c:74) | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_1_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_1_node, 1), 0).v_ptr_struct_0_ops != null) ==> loc(member(loc(member(loc(member(p` |
| guard-true | assert | 1 | 1 | tests/memory/negative/fnptr_node_payload_untested.c V441 (tests/memory/negative/fnptr_node_payload_untested.c:74) | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_1_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_1_node, 1), 0).v_ptr_struct_0_ops != null) ==> loc(member(loc(member(loc(member(p` |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| assert-dropped | assert | 32 | `assert v_f__0 != null` |
| assert-dropped | assert | 15 | `assert !((perm(loc(member(p_s__0, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(p_s__0, 0), 0).d_ptr_struct_` |
| conjunct-dropped | assert | 12 | `assert ((loc(member(v_f__0, 0), 0).v_ptr_struct_0_size_ops == null) // (((loc(member(v_f__0, 0), 0).v_ptr_struct_0_size_` |
| assert-dropped | assert | 10 | `assert !((perm(loc(block_of(p_s__0), (-1)).tok) != write) // (!loc(block_of(p_s__0), (-1)).tok))` |
| assert-dropped | assert | 10 | `assert (p_t__0 != null) ==> (!((perm(loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree) != write) // (perm(loc(member(p_t__0` |
| assert-dropped | assert | 10 | `assert (p_t__0 != null) ==> loc(member(p_t__0, 0), 0).d_ptr_struct_0_tree` |
| assert-dropped | assert | 10 | `assert offset_of(p_s__0) == 0` |
| guard-true | assert | 10 | `assert (p_t__0 != null) ==> (!((perm(loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree) != write) // (perm(loc(member(p_t__0` |
| guard-true | assert | 10 | `assert (p_t__0 != null) ==> loc(member(p_t__0, 0), 0).d_ptr_struct_0_tree` |
| assert-dropped | assert | 8 | `assert perm(loc(member(p_f__0, 0), 0).v_ptr_struct_0_size_ops) == write` |
| assert-dropped | assert | 6 | `assert ((loc(member(v_f__0, 0), 0).v_ptr_struct_0_size_ops == null) // (((loc(member(v_f__0, 0), 0).v_ptr_struct_0_size_` |
| assert-dropped | assert | 6 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(member(loc(member(p_s__0, 0), 0).v_ptr_s` |
| assert-dropped | assert | 6 | `assert loc(member(v_d__1, 0), 0).d_int` |
| exhale-dropped | exhale | 6 | `exhale (acc(loc(member(v_o__1, 0), 0).v_fn_1_int_x20_x28int_x29) && acc(loc(member(v_o__1, 0), 0).d_fn_1_int_x20_x28int_` |
| guard-true | assert | 6 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(member(loc(member(p_s__0, 0), 0).v_ptr_s` |
| guard-true | assert | 6 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_0_n` |
| assert-dropped | assert | 5 | `assert (p_t__0 != null) ==> (!((perm(loc(block_of(p_t__0), (-1)).tok) != write) // (!loc(block_of(p_t__0), (-1)).tok)))` |
| assert-dropped | assert | 5 | `assert (p_t__0 != null) ==> ((loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree != null) ==> (perm(lvloc(block_of(loc(member` |
| assert-dropped | assert | 5 | `assert (p_t__0 != null) ==> (offset_of(p_t__0) == 0)` |
| assert-dropped | assert | 5 | `assert (p_t__0 != null) ==> (perm(PL_tree__0(loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree)) >= write)` |
| assert-dropped | assert | 5 | `assert (v_f__0 != null) ==> (perm(lvloc(block_of(v_f__0)).lv) > none)` |
| guard-true | assert | 5 | `assert (p_t__0 != null) ==> (!((perm(loc(block_of(p_t__0), (-1)).tok) != write) // (!loc(block_of(p_t__0), (-1)).tok)))` |
| guard-true | assert | 5 | `assert (p_t__0 != null) ==> ((loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree != null) ==> (perm(lvloc(block_of(loc(member` |
| guard-true | assert | 5 | `assert (p_t__0 != null) ==> (offset_of(p_t__0) == 0)` |
| guard-true | assert | 5 | `assert (p_t__0 != null) ==> (perm(PL_tree__0(loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree)) >= write)` |
| assert-dropped | assert | 4 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_0` |
| assert-dropped | assert | 4 | `assert perm(lvloc(block_of(p_s__0)).lv) == write` |
| bound-widened | assert | 4 | `assert ((v_f__0 == null) // (((v_f__0 == loc(block_of(v_f__0), offset_of(v_f__0))) && (0 <= offset_of(v_f__0))) && (offs` |
| bound-widened | assert | 4 | `assert ((v_d__1 == null) // (((v_d__1 == loc(block_of(v_d__1), offset_of(v_d__1))) && (0 <= offset_of(v_d__1))) && (offs` |
| conjunct-dropped | assert | 4 | `assert ((v_f__0 == null) // (((v_f__0 == loc(block_of(v_f__0), offset_of(v_f__0))) && (0 <= offset_of(v_f__0))) && (offs` |
| conjunct-dropped | assert | 4 | `assert ((v_d__1 == null) // (((v_d__1 == loc(block_of(v_d__1), offset_of(v_d__1))) && (0 <= offset_of(v_d__1))) && (offs` |
| guard-true | assert | 4 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_0` |
| assert-dropped | assert | 3 | `assert !((perm(loc(member(v_h__0, 1), 0).v_int) != write) // (perm(loc(member(v_h__0, 1), 0).d_int) != write))` |
| assert-dropped | assert | 3 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(block_of(loc(member(p_s__0, 0), 0).v_ptr` |
| assert-dropped | assert | 3 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (block_of(loc(member(p_s__0, 0), 0).v_ptr_struct_0_no` |
| assert-dropped | assert | 3 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (offset_of(loc(member(p_s__0, 0), 0).v_ptr_struct_0_n` |
| assert-dropped | assert | 3 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(PL_node__0(loc(member(loc(member(p_s__0, 0), 0)` |
| assert-dropped | assert | 3 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member(p_s__0, 0), 0).v_ptr_` |
| assert-dropped | assert | 3 | `assert perm(PL_node__0(loc(member(p_s__0, 0), 0).v_ptr_struct_0_node)) >= write` |
| guard-true | assert | 3 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(block_of(loc(member(p_s__0, 0), 0).v_ptr` |
| guard-true | assert | 3 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (block_of(loc(member(p_s__0, 0), 0).v_ptr_struct_0_no` |
| guard-true | assert | 3 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (offset_of(loc(member(p_s__0, 0), 0).v_ptr_struct_0_n` |
| guard-true | assert | 3 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(PL_node__0(loc(member(loc(member(p_s__0, 0), 0)` |
| guard-true | assert | 3 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member(p_s__0, 0), 0).v_ptr_` |
| assert-dropped | assert | 2 | `assert !((loc(member(v_d__1, 0), 0).v_int < (-2147483648)) // (2147483647 < loc(member(v_d__1, 0), 0).v_int))` |
| assert-dropped | assert | 2 | `assert !((loc(member(v_f__0, 2), 0).v_long < (-9223372036854775808)) // (9223372036854775807 < loc(member(v_f__0, 2), 0)` |
| assert-dropped | assert | 2 | `assert ((v_f__0 == null) // (((v_f__0 == loc(block_of(v_f__0), offset_of(v_f__0))) && (0 <= offset_of(v_f__0))) && (offs` |
| assert-dropped | assert | 2 | `assert ((v_d__1 == null) // (((v_d__1 == loc(block_of(v_d__1), offset_of(v_d__1))) && (0 <= offset_of(v_d__1))) && (offs` |
| assert-dropped | assert | 2 | `assert loc(member(v_f__0, 2), 0).d_long` |
| assert-dropped | assert | 2 | `assert offset_of(v_f__0) < len(block_of(v_f__0))` |
| assert-dropped | assert | 2 | `assert perm(PL_tree__0(p_t__0)) >= write` |
| assert-dropped | assert | 2 | `assert perm(loc(member(p_o__0, 0), 0).v_fn_1_status_fn) >= amt_0` |
| assert-dropped | assert | 2 | `assert perm(loc(member(v_d__1, 0), 0).d_int) == write` |
| assert-dropped | assert | 2 | `assert perm(loc(member(v_d__1, 0), 0).v_int) == write` |
| assert-dropped | assert | 2 | `assert perm(lvloc(block_of(v_f__0)).lv) > none` |
| assert-dropped | assert | 2 | `assert perm(lvloc(block_of(p_o__0)).lv) >= (amt_0 + ((lvloc(block_of(p_o__0)) == lvloc(block_of(p_d__1))) ? amt_1 : none` |
| bound-widened | assert | 2 | `assert ((v_o__1 == null) // (((v_o__1 == loc(block_of(v_o__1), offset_of(v_o__1))) && (0 <= offset_of(v_o__1))) && (offs` |
| bound-widened | assert | 2 | `assert ((null == null) // (((null == loc(block_of(null), offset_of(null))) && (0 <= offset_of(null))) && (offset_of(null` |
| bound-widened | assert | 2 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| bound-widened | assert | 2 | `assert offset_of(v_f__0) < len(block_of(v_f__0))` |
| conjunct-dropped | assert | 2 | `assert ((v_o__1 == null) // (((v_o__1 == loc(block_of(v_o__1), offset_of(v_o__1))) && (0 <= offset_of(v_o__1))) && (offs` |
| conjunct-dropped | assert | 2 | `assert ((null == null) // (((null == loc(block_of(null), offset_of(null))) && (0 <= offset_of(null))) && (offset_of(null` |
| conjunct-dropped | assert | 2 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| conjunct-dropped | assert | 2 | `assert (true && true) && (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null)` |
| exhale-dropped | exhale | 2 | `exhale ((acc(loc(member(v_o__1, 0), 0).v_ptr_struct_0_ops) && acc(loc(member(v_o__1, 0), 0).d_ptr_struct_0_ops)) && (acc` |
| guard-true | assert | 2 | `assert (v_n__1 != null) ==> (pg_count__0(loc(member(v_n__1, 0), 0).v_ptr_struct_0_node) < 2147483647)` |
| assert-dropped | assert | 1 | `assert ((v_o__1 == null) // (((v_o__1 == loc(block_of(v_o__1), offset_of(v_o__1))) && (0 <= offset_of(v_o__1))) && (offs` |
| assert-dropped | assert | 1 | `assert ((null == null) // (((null == loc(block_of(null), offset_of(null))) && (0 <= offset_of(null))) && (offset_of(null` |
| assert-dropped | assert | 1 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| assert-dropped | assert | 1 | `assert (p_t__0 != null) ==> ((loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree == null) // (loc(member(p_t__0, 0), 0).v_ptr` |
| assert-dropped | assert | 1 | `assert (p_t__0 != null) ==> (perm(lvloc(block_of(p_t__0)).lv) == write)` |
| assert-dropped | assert | 1 | `assert (perm(lvloc(block_of(v_d__1)).lv) / 2) < write` |
| assert-dropped | assert | 1 | `assert (res != null) ==> (perm(lvloc(block_of(res)).lv) == write)` |
| assert-dropped | assert | 1 | `assert (true && true) && (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null)` |
| assert-dropped | assert | 1 | `assert forperm t: Ref [t.tok] :: (offset_of(p_s__0) == 0) && (t == loc(block_of(p_s__0), (-1)))` |
| assert-dropped | assert | 1 | `assert forperm t: Ref [t.tok] :: false` |
| assert-dropped | assert | 1 | `assert forperm x: Ref [PL_node__0(x)] :: (x == null) // (x == exm_L0__0)` |
| assert-dropped | assert | 1 | `assert loc(member(p_f__0, 0), 0).v_ptr_struct_0_size_ops != null` |
| assert-dropped | assert | 1 | `assert loc(member(p_f__0, 0), 0).v_ptr_struct_0_size_ops == old(loc(member(p_f__0, 0), 0).v_ptr_struct_0_size_ops)` |
| assert-dropped | assert | 1 | `assert loc(member(loc(member(p_f__0, 0), 0).v_ptr_struct_0_size_ops, 0), 0).d_fn_1_size_fn` |
| assert-dropped | assert | 1 | `assert none < (perm(lvloc(block_of(v_d__1)).lv) / 2)` |
| assert-dropped | assert | 1 | `assert offset_of(loc(member(p_f__0, 0), 0).v_ptr_struct_0_size_ops) < len(block_of(loc(member(p_f__0, 0), 0).v_ptr_struc` |
| assert-dropped | assert | 1 | `assert perm(P_holder__1(p_h__0)) > none` |
| assert-dropped | assert | 1 | `assert perm(P_nodes__1(res)) > none` |
| assert-dropped | assert | 1 | `assert perm(P_nodes__1(res)) >= write` |
| assert-dropped | assert | 1 | `assert perm(loc(member(p_f__0, 2), 0).d_long) == write` |
| assert-dropped | assert | 1 | `assert perm(loc(member(v_b__0, 1), 0).v_int) > none` |
| assert-dropped | assert | 1 | `assert perm(loc(member(p_f__0, 2), 0).v_long) == write` |
| assert-dropped | assert | 1 | `assert perm(loc(member(v_f__0, 2), 0).v_long) > none` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(p_f__0)).lv) >= (amt_0 + ((lvloc(block_of(p_f__0)) == lvloc(block_of(loc(member(p_f__0, 0), 0` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(v_d__1)).lv) >= (perm(lvloc(block_of(v_d__1)).lv) / 2)` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(loc(member(p_f__0, 0), 0).v_ptr_struct_0_size_ops)).lv) >= (amt_1 + ((lvloc(block_of(loc(memb` |
| bound-widened | assert | 1 | `assert offset_of(loc(member(p_f__0, 0), 0).v_ptr_struct_0_size_ops) < len(block_of(loc(member(p_f__0, 0), 0).v_ptr_struc` |
| conjunct-dropped | assert | 1 | `assert forperm t: Ref [t.tok] :: (offset_of(p_s__0) == 0) && (t == loc(block_of(p_s__0), (-1)))` |
| guard-true | assert | 1 | `assert (p_t__0 != null) ==> ((loc(member(p_t__0, 0), 0).v_ptr_struct_0_tree == null) // (loc(member(p_t__0, 0), 0).v_ptr` |
| guard-true | assert | 1 | `assert (p_t__0 != null) ==> (perm(lvloc(block_of(p_t__0)).lv) == write)` |
| guard-true | assert | 1 | `assert (res != null) ==> (perm(lvloc(block_of(res)).lv) == write)` |
