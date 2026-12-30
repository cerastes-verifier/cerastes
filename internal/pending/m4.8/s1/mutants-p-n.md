# table

637 valid mutants of 69 tests in 174 (class, row shape) groups (shape: the whole folded row; a bound class's group also holds the changed comparison); 108 groups of the covering classes are unkilled (no test of the set kills any mutant of the group): **16 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 92 are old (their shape occurs in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s1/base/vpr`: M4.8's list).
Strengthening classes (amount-raised, bound-moved, bound-strengthened, guard-true), whose kills cover nothing: 0 of their groups have a survivor, 0 explained and **0 unexplained**.
Not measured: 0 mutants have no verdict; **0 groups have none with one and are unexplained**.

A survivor is a mutant after which Silicon reports exactly the base's errors.

## Unkilled groups of the covering classes

| class | row | survived | tests | example (test, Viper line, C line) | example row | comparison |
|---|---|---|---|---|---|---|
| bound-widened | assert | 3 | 3 | tests/memory/negative/ptr_order_member_array_edge_wrong.c V110 (tests/memory/negative/ptr_order_member_array_edge_wrong.c:22) | `assert (((((loc(member(v_s__0, 0), 3) != null) && (loc(member(v_s__0, 1), 0) != null)) && (lvloc(block_of(loc(member(v_s__0, 0), 3))) == lvloc(block_of(loc(member(v_s__0, 1), 0))))) && ((block_of(loc(` | `offset_of(loc(member(N, 0), 0)) < offset_of(loc(member(N, 0), 0))` |
| assert-dropped | assert | 2 | 1 | tests/memory/negative/ptr_order_member_fnptr_type_wrong.c V269 (tests/memory/negative/ptr_order_member_fnptr_type_wrong.c:30) | `assert perm(loc(member(v_s__1, 0), 0).d_int) >= ((((((perm(loc(member(v_s__1, 0), 0).v_int) < perm(loc(member(v_s__1, 0), 0).d_int)) ? perm(loc(member(v_s__1, 0), 0).v_int) : perm(loc(member(v_s__1, 0` |  |
| assert-dropped | assert | 2 | 1 | tests/memory/negative/ptr_order_member_fnptr_type_wrong.c V268 (tests/memory/negative/ptr_order_member_fnptr_type_wrong.c:30) | `assert perm(loc(member(v_s__1, 0), 0).v_int) >= ((((((perm(loc(member(v_s__1, 0), 0).v_int) < perm(loc(member(v_s__1, 0), 0).d_int)) ? perm(loc(member(v_s__1, 0), 0).v_int) : perm(loc(member(v_s__1, 0` |  |
| assert-dropped | assert | 2 | 1 | tests/memory/negative/ptr_order_member_fnptr_type_wrong.c V270 (tests/memory/negative/ptr_order_member_fnptr_type_wrong.c:30) | `assert perm(lvloc(block_of(loc(member(v_s__1, 0), 0))).lv) >= ((((((perm(loc(member(v_s__1, 0), 0).v_int) < perm(loc(member(v_s__1, 0), 0).d_int)) ? perm(loc(member(v_s__1, 0), 0).v_int) : perm(loc(me` |  |
| bound-widened | assert | 2 | 2 | tests/memory/negative/ptr_order_member_contract_le_wrong.c V178 (tests/memory/negative/ptr_order_member_contract_le_wrong.c:52) | `assert (((((loc(member(v_s__0, 0), 0) != null) && (loc(member(v_s__0, 1), 0) != null)) && (block_of(loc(member(v_s__0, 0), 0)) == block_of(loc(member(v_s__0, 1), 0)))) && (offset_of(loc(member(v_s__0,` | `offset_of(loc(member(N, 0), 0)) <= offset_of(loc(member(N, 0), 0))` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/guarded_second_owns_other_guard_wrong.c V62 (tests/memory/negative/guarded_second_owns_other_guard_wrong.c:19) | `assert (!(((p_c__2 != 0) ? 1 : 0) != 0)) ==> (!((p_q__1.v_int < (-2147483648)) // (2147483647 < p_q__1.v_int)))` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/guarded_second_owns_other_guard_wrong.c V60 (tests/memory/negative/guarded_second_owns_other_guard_wrong.c:19) | `assert (!(((p_c__2 != 0) ? 1 : 0) != 0)) ==> (perm(p_q__1.d_int) == write)` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/guarded_second_owns_other_guard_wrong.c V59 (tests/memory/negative/guarded_second_owns_other_guard_wrong.c:19) | `assert (!(((p_c__2 != 0) ? 1 : 0) != 0)) ==> (perm(p_q__1.v_int) == write)` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/guarded_second_owns_other_guard_wrong.c V63 (tests/memory/negative/guarded_second_owns_other_guard_wrong.c:19) | `assert (!(((p_c__2 != 0) ? 1 : 0) != 0)) ==> (perm(lvloc(block_of(p_q__1)).lv) >= (amt_1 + ((lvloc(block_of(p_q__1)) == lvloc(block_of(p_p__0))) ? amt_0 : none)))` |  |
| bound-widened | assert | 1 | 1 | tests/memory/negative/ptr_order_member_check_or_wrong.c V57 (tests/memory/negative/ptr_order_member_check_or_wrong.c:18) | `assert ((((((((v_q__2 != null) && (v_p__1 != null)) && (lvloc(block_of(v_q__2)) == lvloc(block_of(v_p__1)))) && ((block_of(v_q__2) == block_of(v_p__1)) ? (offset_of(v_q__2) < offset_of(v_p__1)) : (((p` | `offset_of(N) < offset_of(N)` |
| bound-widened | assert | 1 | 1 | tests/memory/negative/ptr_order_member_contract_or_wrong.c V178 (tests/memory/negative/ptr_order_member_contract_or_wrong.c:52) | `assert ((((((((loc(member(v_s__0, 0), 0) != null) && (loc(member(v_s__0, 1), 0) != null)) && (block_of(loc(member(v_s__0, 0), 0)) == block_of(loc(member(v_s__0, 1), 0)))) && (offset_of(loc(member(v_s_` | `offset_of(loc(member(N, 0), 0)) < offset_of(loc(member(N, 0), 0))` |
| bound-widened | assert | 1 | 1 | tests/memory/negative/fnptr_result_after_fill_untied_wrong.c V402 (tests/memory/negative/fnptr_result_after_fill_untied_wrong.c:30) | `assert (((((((p_b__0 != null) && (((p_b__0 == null) // (((p_b__0 == loc(block_of(p_b__0), offset_of(p_b__0))) && (0 <= offset_of(p_b__0))) && (offset_of(p_b__0) <= len(block_of(p_b__0))))) && (((p_b__` | `offset_of(N) < len(block_of(N))` |
| bound-widened | assert | 1 | 1 | tests/memory/negative/ptr_order_member_end_struct_wrong.c V77 (tests/memory/negative/ptr_order_member_end_struct_wrong.c:28) | `assert (((((loc(block_of(v_pa__1), offset_of(v_pa__1) + 1) != null) && (v_pb__2 != null)) && (lvloc(block_of(loc(block_of(v_pa__1), offset_of(v_pa__1) + 1))) == lvloc(block_of(v_pb__2)))) && ((block_o` | `offset_of(loc(block_of(N), offset_of(N) + 0)) < offset_of(N)` |
| bound-widened | assert | 1 | 1 | tests/memory/negative/ptr_order_member_array_edge_scalar_wrong.c V112 (tests/memory/negative/ptr_order_member_array_edge_scalar_wrong.c:22) | `assert (((((loc(block_of(loc(member(v_t__1, 0), 0)), offset_of(loc(member(v_t__1, 0), 0)) + 1) != null) && (loc(member(v_t__1, 1), 0) != null)) && (lvloc(block_of(loc(block_of(loc(member(v_t__1, 0), 0` | `offset_of(loc(block_of(loc(member(N, 0), 0)), offset_of(loc(member(N, 0), 0)) + 0)) < offset_of(loc(member(N, 0), 0))` |
| bound-widened | assert | 1 | 1 | tests/memory/negative/ptr_order_member_nested_two_parents_wrong.c V99 (tests/memory/negative/ptr_order_member_nested_two_parents_wrong.c:27) | `assert (((((loc(member(loc(member(v_s__0, 0), 0), 1), 0) != null) && (loc(member(v_s__0, 1), 0) != null)) && (lvloc(block_of(loc(member(loc(member(v_s__0, 0), 0), 1), 0))) == lvloc(block_of(loc(member` | `offset_of(loc(member(loc(member(N, 0), 0), 0), 0)) < offset_of(loc(member(N, 0), 0))` |
| bound-widened | assert | 1 | 1 | tests/memory/negative/ptr_order_member_nested_cousins_wrong.c V99 (tests/memory/negative/ptr_order_member_nested_cousins_wrong.c:27) | `assert (((((loc(member(loc(member(v_t__1, 0), 0), 0), 0) != null) && (loc(member(loc(member(v_t__1, 1), 0), 0), 0) != null)) && (lvloc(block_of(loc(member(loc(member(v_t__1, 0), 0), 0), 0))) == lvloc(` | `offset_of(loc(member(loc(member(N, 0), 0), 0), 0)) < offset_of(loc(member(loc(member(N, 0), 0), 0), 0))` |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| exhale-dropped | exhale | 42 | `exhale acc(lvloc(block_of(v_a__0)).lv)` |
| exhale-dropped | exhale | 40 | `exhale forall k: Int :: { loc(block_of(v_a__0), k) } ((0 <= k) && (k < 4)) ==> acc(loc(block_of(v_a__0), k).d_int)` |
| exhale-dropped | exhale | 40 | `exhale forall k: Int :: { loc(block_of(v_a__0), k) } ((0 <= k) && (k < 4)) ==> acc(loc(block_of(v_a__0), k).v_int)` |
| assert-dropped | assert | 12 | `assert v_p__0 != null` |
| assert-dropped | assert | 11 | `assert loc(member(v_t__1, 0), 0) != null` |
| assert-dropped | assert | 11 | `assert perm(lvloc(block_of(v_s__0)).lv) == write` |
| assert-dropped | assert | 10 | `assert !((perm(loc(member(v_s__0, 0), 0).v_int) != write) // (perm(loc(member(v_s__0, 0), 0).d_int) != write))` |
| assert-dropped | assert | 10 | `assert (loc(member(v_s__0, 0), 0) == null) // (((loc(member(v_s__0, 0), 0) == loc(block_of(loc(member(v_s__0, 0), 0)), o` |
| assert-dropped | assert | 10 | `assert perm(lvloc(block_of(loc(member(v_s__0, 0), 0))).lv) > none` |
| bound-widened | assert | 10 | `assert (loc(member(v_s__0, 0), 0) == null) // (((loc(member(v_s__0, 0), 0) == loc(block_of(loc(member(v_s__0, 0), 0)), o` |
| exhale-dropped | exhale | 10 | `exhale forall k: Int :: { loc(member(loc(block_of(v_ps__0), k), 0), 0) } ((0 <= k) && (k < 2)) ==> acc(loc(member(loc(bl` |
| exhale-dropped | exhale | 10 | `exhale forall k: Int :: { loc(member(loc(block_of(v_ps__0), k), 0), 0) } ((0 <= k) && (k < 2)) ==> acc(loc(member(loc(bl` |
| assert-dropped | assert | 8 | `assert (perm(lvloc(block_of(loc(member(v_s__0, 0), 0))).lv) / 3) < write` |
| assert-dropped | assert | 8 | `assert forall k: Int :: { loc(block_of(t__4), k) } ((0 <= k) && (k < 3)) ==> acc(loc(block_of(t__4), k).d_int)` |
| assert-dropped | assert | 8 | `assert forall k: Int :: { loc(block_of(t__4), k) } ((0 <= k) && (k < 3)) ==> acc(loc(block_of(t__4), k).v_int)` |
| assert-dropped | assert | 8 | `assert none < (perm(lvloc(block_of(loc(member(v_s__0, 0), 0))).lv) / 3)` |
| assert-dropped | assert | 8 | `assert perm(lvloc(block_of(loc(member(v_s__0, 0), 0))).lv) >= ((perm(lvloc(block_of(loc(member(v_s__0, 0), 0))).lv) / 3)` |
| conjunct-dropped | assert | 8 | `assert (v_p__0 != null) && (offset_of(v_p__0) < len(block_of(v_p__0)))` |
| exhale-dropped | exhale | 8 | `exhale acc(loc(member(v_t__1, 0), 0).v_int) && acc(loc(member(v_t__1, 0), 0).d_int)` |
| exhale-dropped | exhale | 5 | `exhale forall k: Int, j: Int :: { loc(member(loc(block_of(v_m__1), k), 0), j) } (((0 <= k) && (k < 2)) && ((0 <= j) && (` |
| exhale-dropped | exhale | 5 | `exhale forall k: Int, j: Int :: { loc(member(loc(block_of(v_m__1), k), 0), j) } (((0 <= k) && (k < 2)) && ((0 <= j) && (` |
| assert-dropped | assert | 4 | `assert !(((offset_of(v_x__1) - offset_of(v_y__2)) < (-9223372036854775808)) // (9223372036854775807 < (offset_of(v_x__1)` |
| assert-dropped | assert | 4 | `assert !((3 < 0) // (len(member(v_s__0, 0)) < 3))` |
| assert-dropped | assert | 4 | `assert (v_p__0 != null) && (offset_of(v_p__0) < len(block_of(v_p__0)))` |
| assert-dropped | assert | 4 | `assert perm(lvloc(block_of(p_p__0)).lv) >= (amt_0 + ((lvloc(block_of(p_p__0)) == lvloc(block_of(p_q__1))) ? amt_1 : none` |
| bound-widened | assert | 4 | `assert (v_p__0 != null) && (offset_of(v_p__0) < len(block_of(v_p__0)))` |
| conjunct-dropped | assert | 4 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| exhale-dropped | exhale | 4 | `exhale ((((acc(loc(member(loc(member(v_t__0, 0), 0), 0), 0).v_int) && acc(loc(member(loc(member(v_t__0, 0), 0), 0), 0).d` |
| exhale-dropped | exhale | 4 | `exhale forall k: Int :: { loc(block_of(t__3), k) } ((0 <= k) && (k < 1)) ==> acc(loc(block_of(t__3), k).d_schar)` |
| exhale-dropped | exhale | 4 | `exhale forall k: Int :: { loc(block_of(t__3), k) } ((0 <= k) && (k < 1)) ==> acc(loc(block_of(t__3), k).v_schar)` |
| exhale-dropped | exhale | 3 | `exhale (((acc(loc(member(loc(member(v_s__0, 0), 0), 0), 0).v_int) && acc(loc(member(loc(member(v_s__0, 0), 0), 0), 0).d_` |
| exhale-dropped | exhale | 3 | `exhale (acc(v_mine__1.v_fn_1_int_x20_x28int_x29) && acc(v_mine__1.d_fn_1_int_x20_x28int_x29)) && acc(lvloc(block_of(v_mi` |
| exhale-dropped | exhale | 3 | `exhale (acc(loc(member(v_b__2, 0), 0).v_ptr_fn_1_int_x20_x28int_x29) && acc(loc(member(v_b__2, 0), 0).d_ptr_fn_1_int_x20` |
| assert-dropped | assert | 2 | `assert !((loc(member(v_s__1, 0), 0).v_int < (-2147483648)) // (2147483647 < loc(member(v_s__1, 0), 0).v_int))` |
| assert-dropped | assert | 2 | `assert (((((perm(loc(member(v_s__1, 0), 0).v_int) < perm(loc(member(v_s__1, 0), 0).d_int)) ? perm(loc(member(v_s__1, 0),` |
| assert-dropped | assert | 2 | `assert (loc(block_of(v_a__0), offset_of(v_a__0) + 1) == null) // (((loc(block_of(v_a__0), offset_of(v_a__0) + 1) == loc(` |
| assert-dropped | assert | 2 | `assert (perm(lvloc(block_of(loc(block_of(v_a__0), offset_of(v_a__0) + 1))).lv) / 3) < write` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| assert-dropped | assert | 2 | `assert loc(block_of(v_a__0), offset_of(v_a__0) + 1) != null` |
| assert-dropped | assert | 2 | `assert loc(member(v_s__1, 0), 0).d_int` |
| assert-dropped | assert | 2 | `assert none < (((((perm(loc(member(v_s__1, 0), 0).v_int) < perm(loc(member(v_s__1, 0), 0).d_int)) ? perm(loc(member(v_s_` |
| assert-dropped | assert | 2 | `assert none < (perm(lvloc(block_of(loc(block_of(v_a__0), offset_of(v_a__0) + 1))).lv) / 3)` |
| assert-dropped | assert | 2 | `assert offset_of(loc(member(v_s__1, 0), 0)) < len(block_of(loc(member(v_s__1, 0), 0)))` |
| assert-dropped | assert | 2 | `assert perm(loc(GB_where__s__0(), 0).v_fn_2_first_fn) == write` |
| assert-dropped | assert | 2 | `assert perm(loc(member(v_s__1, 0), 0).d_int) > none` |
| assert-dropped | assert | 2 | `assert perm(loc(member(v_s__1, 0), 0).v_int) > none` |
| assert-dropped | assert | 2 | `assert perm(lvloc(block_of(loc(block_of(v_a__0), offset_of(v_a__0) + 1))).lv) > none` |
| assert-dropped | assert | 2 | `assert perm(lvloc(block_of(loc(block_of(v_a__0), offset_of(v_a__0) + 1))).lv) >= ((perm(lvloc(block_of(loc(block_of(v_a_` |
| bound-widened | assert | 2 | `assert (((((v_p__1 != null) && (v_q__2 != null)) && (block_of(v_p__1) == block_of(v_q__2))) && (offset_of(v_p__1) <= off` |
| bound-widened | assert | 2 | `assert (loc(block_of(v_a__0), offset_of(v_a__0) + 1) == null) // (((loc(block_of(v_a__0), offset_of(v_a__0) + 1) == loc(` |
| bound-widened | assert | 2 | `assert offset_of(loc(member(v_s__1, 0), 0)) < len(block_of(loc(member(v_s__1, 0), 0)))` |
| conjunct-dropped | assert | 2 | `assert ((((p_a__0 != null) && ((p_a__0 == null) // (((p_a__0 == loc(block_of(p_a__0), offset_of(p_a__0))) && (0 <= offse` |
| conjunct-dropped | assert | 2 | `assert (((p_p__0 != null) && (((p_p__0 == null) // (((p_p__0 == loc(block_of(p_p__0), offset_of(p_p__0))) && (0 <= offse` |
| conjunct-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + 3))) ==> ((l` |
| exhale-dropped | exhale | 2 | `exhale (acc(v_i__0.v_uchar) && acc(v_i__0.d_uchar)) && acc(lvloc(block_of(v_i__0)).lv)` |
| assert-dropped | assert | 1 | `assert !(((v_i__0.v_uchar + 0) < (-2147483648)) // (2147483647 < (v_i__0.v_uchar + 0)))` |
| assert-dropped | assert | 1 | `assert !(((offset_of(loc(member(v_t__1, 0), 0)) + 1) < 0) // (len(block_of(loc(member(v_t__1, 0), 0))) < (offset_of(loc(` |
| assert-dropped | assert | 1 | `assert !(((perm(v_i__0.v_uchar) != write) // (perm(v_i__0.d_uchar) != write)) // (perm(lvloc(block_of(v_i__0)).lv) != wr` |
| assert-dropped | assert | 1 | `assert !((p_p__0.v_int < (-2147483648)) // (2147483647 < p_p__0.v_int))` |
| assert-dropped | assert | 1 | `assert !((p_pp__0.v_ptr_int.v_int < (-2147483648)) // (2147483647 < p_pp__0.v_ptr_int.v_int))` |
| assert-dropped | assert | 1 | `assert !((perm(loc(member(v_b__2, 0), 0).v_ptr_fn_1_int_x20_x28int_x29) != write) // (perm(loc(member(v_b__2, 0), 0).d_p` |
| assert-dropped | assert | 1 | `assert (!(((p_c__2 != 0) ? 1 : 0) != 0)) ==> (p_q__1 != null)` |
| assert-dropped | assert | 1 | `assert (!(((p_c__2 != 0) ? 1 : 0) != 0)) ==> p_q__1.d_int` |
| assert-dropped | assert | 1 | `assert (((p_p__0 != null) && (((p_p__0 == null) // (((p_p__0 == loc(block_of(p_p__0), offset_of(p_p__0))) && (0 <= offse` |
| assert-dropped | assert | 1 | `assert (p_pp__0.v_ptr_int == null) // (((p_pp__0.v_ptr_int == loc(block_of(p_pp__0.v_ptr_int), offset_of(p_pp__0.v_ptr_i` |
| assert-dropped | assert | 1 | `assert (loc(block_of(v_y__3), offset_of(v_y__3) + 3) != null) ==> (perm(lvloc(block_of(loc(block_of(v_y__3), offset_of(v` |
| assert-dropped | assert | 1 | `assert v_f__0 != 0` |
| assert-dropped | assert | 1 | `assert p_p__0.d_int` |
| assert-dropped | assert | 1 | `assert p_pp__0.d_ptr_int` |
| assert-dropped | assert | 1 | `assert p_pp__0.v_ptr_int != null` |
| assert-dropped | assert | 1 | `assert p_pp__0.v_ptr_int.d_int` |
| assert-dropped | assert | 1 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + 3))) ==> ((l` |
| assert-dropped | assert | 1 | `assert loc(GB_where__s__0(), 0) != null` |
| assert-dropped | assert | 1 | `assert loc(GB_where__s__0(), 0).d_fn_2_first_fn` |
| assert-dropped | assert | 1 | `assert offset_of(p_pp__0.v_ptr_int) < len(block_of(p_pp__0.v_ptr_int))` |
| assert-dropped | assert | 1 | `assert perm(p_p__0.d_int) == write` |
| assert-dropped | assert | 1 | `assert perm(p_pp__0.d_ptr_int) == write` |
| assert-dropped | assert | 1 | `assert perm(p_p__0.v_int) == write` |
| assert-dropped | assert | 1 | `assert perm(p_pp__0.v_ptr_int) == write` |
| assert-dropped | assert | 1 | `assert perm(p_pp__0.v_ptr_int) > none` |
| assert-dropped | assert | 1 | `assert perm(p_pp__0.v_ptr_int.d_int) == write` |
| assert-dropped | assert | 1 | `assert perm(p_pp__0.v_ptr_int.v_int) == write` |
| assert-dropped | assert | 1 | `assert perm(v_i__0.v_uchar) > none` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(p_p__0)).lv) >= amt_0` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(loc(GB_where__s__0(), 0))).lv) >= amt_0` |
| bound-widened | assert | 1 | `assert ((((p_a__0 != null) && ((p_a__0 == null) // (((p_a__0 == loc(block_of(p_a__0), offset_of(p_a__0))) && (0 <= offse` |
| bound-widened | assert | 1 | `assert (((p_p__0 != null) && (((p_p__0 == null) // (((p_p__0 == loc(block_of(p_p__0), offset_of(p_p__0))) && (0 <= offse` |
| bound-widened | assert | 1 | `assert (p_pp__0.v_ptr_int == null) // (((p_pp__0.v_ptr_int == loc(block_of(p_pp__0.v_ptr_int), offset_of(p_pp__0.v_ptr_i` |
| bound-widened | assert | 1 | `assert offset_of(p_pp__0.v_ptr_int) < len(block_of(p_pp__0.v_ptr_int))` |

## Reading of the 16 new groups (test-mutator-H-4, by reading; no further run)

Set: the 9 internal-note tests of Commit 2, Commit 1's must-fail tests (mine.py partp), the two 1L pairs and ptr_order_member_equal_wrong.c,
p1's Viper; covering classes only (assert-, exhale-, clause-, conjunct-dropped, bound-widened; no measure row). ptr_order_member_keeps_wrong.c
ran but is left out of the counts (it left tests/).

| groups | rows | why no twin is owed |
|---|---|---|
| 6 (array_edge, array_edge_scalar, end_struct, nested_two_parents, nested_cousins, check_or) | bound-widened, C's order, the one-block arm `block_of(p) == block_of(q) ? offset < offset : ...` with operands in two member blocks | the arm is dead there (the two blocks differ), so no run of that test can see it. The same arm is killed by ptr_order_member_equal_wrong.c (`<` and `<=`) |
| 2 (contract_le, contract_or) | bound-widened, today's meaning at a call, operands two members | the conjunct `block_of(p) == block_of(q)` is false for two members, so the offsets cannot matter in a row of this shape. Today's meaning's `<` (precondition) and `<=` (invariant) are killed by ptr_order_member_equal_wrong.c |
| 3 (fnptr_type_wrong V268-V270) | assert-dropped, the `reads` rows of the call through the function pointer | rows of the older reads/amount emitter, not of Part P; they hold in this program. The same row family (`perm >= amount`) is killed in pass_through_untied_wrong.c and guarded_second_owns_other_guard_wrong.c (another operand shape) |
| 4 (guarded_second V59, V60, V62, V63) | assert-dropped, guarded return rows | rows of the return at the expected line that hold in this program; Commit 2 changed the driver only, so their emitter is unchanged. No kill of an `==> perm == write` row in THIS set: that the rest of the suite kills one is NOT measured |
| 1 (fnptr_result_after_fill_untied V402) | bound-widened `offset_of < len` | the element bounds row, unchanged by Commit 2 (driver only) |

