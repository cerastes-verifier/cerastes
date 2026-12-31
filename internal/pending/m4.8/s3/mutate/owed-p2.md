# owed

575 valid mutants of 20 tests in 126 (class, row shape) groups (shape: the whole folded row; a bound class's group also holds the changed comparison); 113 groups of the covering classes are unkilled (no test of the set kills any mutant of the group): **20 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 93 are old (their shape occurs in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s1/base/vpr`: M4.8's list).
Strengthening classes (amount-raised, bound-moved, bound-strengthened, guard-true), whose kills cover nothing: 0 of their groups have a survivor, 0 explained and **0 unexplained**.
Not measured: 0 mutants have no verdict; **0 groups have none with one and are unexplained**.

A survivor is a mutant after which Silicon reports exactly the base's errors.

## Unkilled groups of the covering classes

| class | row | survived | tests | example (test, Viper line, C line) | example row | comparison |
|---|---|---|---|---|---|---|
| assert-dropped | assert | 4 | 2 | tests/memory/negative/call_cond_index_comma_pair.c V311 (tests/memory/negative/call_cond_index_comma_pair.c:46) | `assert !(((offset_of(v_b__2) + ((v_c__0 != 0) ? 1 : 0)) < 0) // (len(block_of(v_b__2)) < (offset_of(v_b__2) + ((v_c__0 != 0) ? 1 : 0))))` |  |
| conjunct-dropped | assert | 4 | 2 | tests/memory/negative/call_cond_index_comma_pair.c V341 (tests/memory/negative/call_cond_index_comma_pair.c:46) | `assert ((loc(block_of(v_a__1), offset_of(v_a__1) + ((v_c__0 != 0) ? 1 : 0)) == null) // (((loc(block_of(v_a__1), offset_of(v_a__1) + ((v_c__0 != 0) ? 1 : 0)) == loc(block_of(loc(block_of(v_a__1), offs` |  |
| assert-dropped | assert | 2 | 1 | tests/memory/negative/call_cond_index_comma_pair.c V338 (tests/memory/negative/call_cond_index_comma_pair.c:46) | `assert !((((offset_of(loc(member(loc(block_of(v_b__2), offset_of(v_b__2) + ((v_c__0 != 0) ? 1 : 0)), 1), 0)) <= offset_of(parent_of(block_of(loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + 0), 1)` |  |
| assert-dropped | assert | 2 | 2 | tests/memory/negative/call_cond_index_comma_pair.c V341 (tests/memory/negative/call_cond_index_comma_pair.c:46) | `assert ((loc(block_of(v_a__1), offset_of(v_a__1) + ((v_c__0 != 0) ? 1 : 0)) == null) // (((loc(block_of(v_a__1), offset_of(v_a__1) + ((v_c__0 != 0) ? 1 : 0)) == loc(block_of(loc(block_of(v_a__1), offs` |  |
| assert-dropped | assert | 2 | 1 | tests/memory/negative/call_cond_index_comma_pair.c V305 (tests/memory/negative/call_cond_index_comma_pair.c:46) | `assert loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + 0), 1), 1) != loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + ((v_c__0 != 0) ? 1 : 0)), 0), 0)` |  |
| bound-widened | assert | 2 | 2 | tests/memory/negative/call_cond_index_comma_pair.c V341 (tests/memory/negative/call_cond_index_comma_pair.c:46) | `assert ((loc(block_of(v_a__1), offset_of(v_a__1) + ((v_c__0 != 0) ? 1 : 0)) == null) // (((loc(block_of(v_a__1), offset_of(v_a__1) + ((v_c__0 != 0) ? 1 : 0)) == loc(block_of(loc(block_of(v_a__1), offs` | `0 <= offset_of(loc(block_of(N), offset_of(N) + ((N != 0) ? 0 : 0)))` |
| exhale-dropped | exhale | 2 | 1 | tests/memory/negative/by_value_cells_16_wrong.c V808 | `exhale ((((((((((((((((acc(loc(member(v_s__0, 0), 0).v_int) && acc(loc(member(v_s__0, 0), 0).d_int)) && (acc(loc(member(v_s__0, 1), 0).v_int) && acc(loc(member(v_s__0, 1), 0).d_int))) && (acc(loc(memb` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/call_cond_index_count_wrong.c V190 (tests/memory/negative/call_cond_index_count_wrong.c:35) | `assert !(((((block_of(loc(block_of(v_a__1), offset_of(v_a__1) + 0)) == block_of(loc(block_of(v_b__2), offset_of(v_b__2) + 0))) && (0 < ((v_c__0 != 0) ? 3 : 1))) && (0 < 1)) && (offset_of(loc(block_of(` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/call_cond_index_comma_pair.c V334 (tests/memory/negative/call_cond_index_comma_pair.c:46) | `assert !((((offset_of(loc(member(loc(block_of(v_b__2), offset_of(v_b__2) + ((v_c__0 != 0) ? 1 : 0)), 1), 0)) <= offset_of(parent_of(block_of(loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + ((v_c_` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/call_cond_index_comma_pair.c V458 (tests/memory/negative/call_cond_index_comma_pair.c:53) | `assert !((((offset_of(loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + 1), 1), 0)) <= offset_of(parent_of(block_of(loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + ((v_c__0 != 0) ? 1 : 0)), 0)` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/call_cond_index_comma_pair.c V460 (tests/memory/negative/call_cond_index_comma_pair.c:53) | `assert !(((0 < 2) && (0 < 2)) && (((offset_of(loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + ((v_c__0 != 0) ? 1 : 0)), 1), 0)) <= offset_of(loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + 1` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/call_cond_index_store_clause_wrong.c V312 (tests/memory/negative/call_cond_index_store_clause_wrong.c:48) | `assert !(((block_of(v_k__2) == block_of(loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + ((v_c__0 != 0) ? 1 : 0)), 1), 0))) && (offset_of(loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + ((v_c` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/call_cond_index_comma_pair.c V335 (tests/memory/negative/call_cond_index_comma_pair.c:46) | `assert !(((block_of(loc(member(loc(block_of(v_b__2), offset_of(v_b__2) + ((v_c__0 != 0) ? 1 : 0)), 0), 0)) == block_of(loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + ((v_c__0 != 0) ? 1 : 0)), 1)` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/call_cond_index_loop_wrong.c V179 (tests/memory/negative/call_cond_index_loop_wrong.c:30) | `assert !(((offset_of(v_v__1) + ((v_c__0 != 0) ? v_i__2 : 0)) < 0) // (len(block_of(v_v__1)) < (offset_of(v_v__1) + ((v_c__0 != 0) ? v_i__2 : 0))))` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/call_cond_index_comma_pair.c V336 (tests/memory/negative/call_cond_index_comma_pair.c:46) | `assert !((0 < 2) && ((((offset_of(loc(member(loc(block_of(v_b__2), offset_of(v_b__2) + ((v_c__0 != 0) ? 1 : 0)), 1), 0)) <= offset_of(parent_of(block_of(loc(member(loc(block_of(v_a__1), offset_of(v_a_` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/call_cond_index_store_clause_wrong.c V310 (tests/memory/negative/call_cond_index_store_clause_wrong.c:48) | `assert v_k__2 != loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + ((v_c__0 != 0) ? 1 : 0)), 0), 0)` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/call_cond_index_store_clause_wrong.c V309 (tests/memory/negative/call_cond_index_store_clause_wrong.c:48) | `assert loc(member(t__3, 0), 0).v_int == v_q__3.v_int` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/call_cond_index_comma_pair.c V333 (tests/memory/negative/call_cond_index_comma_pair.c:46) | `assert loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + ((v_c__0 != 0) ? 1 : 0)), 0), 0) != loc(member(loc(block_of(v_b__2), offset_of(v_b__2) + ((v_c__0 != 0) ? 1 : 0)), 0), 0)` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/call_cond_index_comma_pair.c V457 (tests/memory/negative/call_cond_index_comma_pair.c:53) | `assert loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + ((v_c__0 != 0) ? 1 : 0)), 0), 0) != loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + 1), 0), 0)` |  |
| bound-widened | assert | 1 | 1 | tests/memory/negative/call_cond_index_count_wrong.c V162 (tests/memory/negative/call_cond_index_count_wrong.c:35) | `assert (((((1 <= ((v_c__0 != 0) ? 3 : 1)) ? 1 : 0) != 0) && (((((v_c__0 != 0) ? 3 : 1) <= 2) ? 1 : 0) != 0)) ? 1 : 0) != 0` | `0 <= ((N != 0) ? 0 : 0)` |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| exhale-dropped | exhale | 27 | `exhale acc(lvloc(block_of(v_b__2)).lv)` |
| assert-dropped | assert | 25 | `assert loc(member(v_s__0, 0), 0).d_int` |
| exhale-dropped | exhale | 19 | `exhale forall k: Int :: { loc(member(loc(block_of(v_b__2), k), 0), 0) } ((0 <= k) && (k < 2)) ==> acc(loc(member(loc(blo` |
| exhale-dropped | exhale | 19 | `exhale forall k: Int :: { loc(member(loc(block_of(v_b__2), k), 0), 0) } ((0 <= k) && (k < 2)) ==> acc(loc(member(loc(blo` |
| assert-dropped | assert | 17 | `assert perm(loc(member(v_s__0, 0), 0).v_int) > none` |
| assert-dropped | assert | 16 | `assert !((perm(loc(member(v_s__0, 0), 0).v_int) != write) // (perm(loc(member(v_s__0, 0), 0).d_int) != write))` |
| conjunct-dropped | assert | 16 | `assert ((b__0 == null) // (((b__0 == loc(block_of(b__0), offset_of(b__0))) && (0 <= offset_of(b__0))) && (offset_of(b__0` |
| assert-dropped | assert | 13 | `assert perm(lvloc(block_of(p_k__0)).lv) >= amt_0` |
| assert-dropped | assert | 12 | `assert p_k__0 != null` |
| exhale-dropped | exhale | 12 | `exhale (acc(v_k__2.v_int) && acc(v_k__2.d_int)) && acc(lvloc(block_of(v_k__2)).lv)` |
| exhale-dropped | exhale | 10 | `exhale forall k: Int, j: Int :: { loc(member(loc(block_of(v_a__1), k), 1), j) } (((0 <= k) && (k < 2)) && ((0 <= j) && (` |
| exhale-dropped | exhale | 10 | `exhale forall k: Int, j: Int :: { loc(member(loc(block_of(v_a__1), k), 1), j) } (((0 <= k) && (k < 2)) && ((0 <= j) && (` |
| assert-dropped | assert | 9 | `assert t__7 < write` |
| assert-dropped | assert | 9 | `assert none < t__7` |
| assert-dropped | assert | 9 | `assert perm(lvloc(block_of(b__0)).lv) > none` |
| exhale-dropped | exhale | 9 | `exhale forall k: Int, j: Int, l: Int :: { loc(member(loc(member(loc(block_of(v_b__2), k), 1), j), 0), l) } ((((0 <= k) &` |
| exhale-dropped | exhale | 9 | `exhale forall k: Int, j: Int, l: Int :: { loc(member(loc(member(loc(block_of(v_b__2), k), 1), j), 0), l) } ((((0 <= k) &` |
| assert-dropped | assert | 8 | `assert !((loc(member(p_k__0, 1), 0).v_int < (-2147483648)) // (2147483647 < loc(member(p_k__0, 1), 0).v_int))` |
| assert-dropped | assert | 8 | `assert ((b__0 == null) // (((b__0 == loc(block_of(b__0), offset_of(b__0))) && (0 <= offset_of(b__0))) && (offset_of(b__0` |
| assert-dropped | assert | 8 | `assert perm(loc(member(p_k__0, 1), 0).d_int) == write` |
| assert-dropped | assert | 8 | `assert perm(loc(member(p_k__0, 1), 0).v_int) == write` |
| bound-widened | assert | 8 | `assert ((b__0 == null) // (((b__0 == loc(block_of(b__0), offset_of(b__0))) && (0 <= offset_of(b__0))) && (offset_of(b__0` |
| conjunct-dropped | assert | 8 | `assert (((t__8 != null) && ((t__8 == null) // (((t__8 == loc(block_of(t__8), offset_of(t__8))) && (0 <= offset_of(t__8))` |
| exhale-dropped | exhale | 8 | `exhale forall k: Int :: { loc(block_of(v_b__2), k) } ((0 <= k) && (k < 4)) ==> acc(loc(block_of(v_b__2), k).d_int)` |
| exhale-dropped | exhale | 8 | `exhale forall k: Int :: { loc(block_of(v_b__2), k) } ((0 <= k) && (k < 4)) ==> acc(loc(block_of(v_b__2), k).v_int)` |
| assert-dropped | assert | 7 | `assert offset_of(b__0) < len(block_of(b__0))` |
| bound-widened | assert | 7 | `assert offset_of(b__0) < len(block_of(b__0))` |
| assert-dropped | assert | 6 | `assert !(((offset_of(v_a__1) + 0) < 0) // (len(block_of(v_a__1)) <= (offset_of(v_a__1) + 0)))` |
| assert-dropped | assert | 5 | `assert loc(member(loc(block_of(v_v__1), offset_of(v_v__1) + 0), 0), 0).d_int` |
| assert-dropped | assert | 5 | `assert perm(loc(member(loc(block_of(v_v__1), offset_of(v_v__1) + 0), 0), 0).v_int) > none` |
| assert-dropped | assert | 4 | `assert !(((offset_of(v_a__1) + 1) < 0) // (len(block_of(v_a__1)) < (offset_of(v_a__1) + 1)))` |
| assert-dropped | assert | 4 | `assert (((t__8 != null) && ((t__8 == null) // (((t__8 == loc(block_of(t__8), offset_of(t__8))) && (0 <= offset_of(t__8))` |
| assert-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(t__6), k) } ((offset_of(t__6) <= k) && (k < (offset_of(t__6) + 2))) ==> (len(memb` |
| assert-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(t__8), k) } ((offset_of(t__8) <= k) && (k < (offset_of(t__8) + t__9))) ==> acc(lo` |
| assert-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(t__8), k) } ((offset_of(t__8) <= k) && (k < (offset_of(t__8) + t__9))) ==> acc(lo` |
| assert-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(t__8), k) } ((offset_of(t__8) <= k) && (k < (offset_of(t__8) + t__9))) ==> loc(bl` |
| assert-dropped | assert | 4 | `assert forall k: Int, j: Int :: { loc(member(loc(block_of(t__6), k), 0), j) } (((offset_of(t__6) <= k) && (k < (offset_o` |
| assert-dropped | assert | 4 | `assert forall k: Int, j: Int :: { loc(member(loc(block_of(t__6), k), 0), j) } (((offset_of(t__6) <= k) && (k < (offset_o` |
| assert-dropped | assert | 4 | `assert forall k: Int, j: Int :: { loc(member(loc(block_of(t__6), k), 0), j) } (((offset_of(t__6) <= k) && (k < (offset_o` |
| assert-dropped | assert | 4 | `assert forall k: Int, j: Int :: { loc(member(loc(block_of(t__6), k), 0), j) } (((offset_of(t__6) <= k) && (k < (offset_o` |
| bound-widened | assert | 4 | `assert (((t__8 != null) && ((t__8 == null) // (((t__8 == loc(block_of(t__8), offset_of(t__8))) && (0 <= offset_of(t__8))` |
| bound-widened | assert | 4 | `assert ((t__1 == null) // (((t__1 == loc(block_of(t__1), offset_of(t__1))) && (0 <= offset_of(t__1))) && (offset_of(t__1` |
| conjunct-dropped | assert | 4 | `assert (((p_p__0 != null) && (((p_p__0 == null) // (((p_p__0 == loc(block_of(p_p__0), offset_of(p_p__0))) && (0 <= offse` |
| conjunct-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| conjunct-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| conjunct-dropped | assert | 4 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| conjunct-dropped | assert | 4 | `assert forall k: Int, j: Int :: { loc(member(loc(block_of(p_p__0), k), 1), j) } (((offset_of(p_p__0) <= k) && (k < (offs` |
| assert-dropped | assert | 3 | `assert !(((t__4 + 0) < (-2147483648)) // (2147483647 < (t__4 + 0)))` |
| assert-dropped | assert | 3 | `assert loc(member(b__0, 0), 0).v_int == 0` |
| assert-dropped | assert | 2 | `assert !((((t__4 + 0) + t__8) < (-2147483648)) // (2147483647 < ((t__4 + 0) + t__8)))` |
| assert-dropped | assert | 2 | `assert !(((t__3 + t__7) < (-2147483648)) // (2147483647 < (t__3 + t__7)))` |
| assert-dropped | assert | 2 | `assert (((p_p__0 != null) && (((p_p__0 == null) // (((p_p__0 == loc(block_of(p_p__0), offset_of(p_p__0))) && (0 <= offse` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + 2))) ==> (loc(bloc` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + 2))) ==> acc(loc(b` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + 2))) ==> acc(loc(b` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + 2))) ==> loc(block` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(t__8), k) } ((offset_of(t__8) <= k) && (k < (offset_of(t__8) + t__9))) ==> (loc(b` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| assert-dropped | assert | 2 | `assert forall k: Int, j: Int :: { loc(member(loc(block_of(p_p__0), k), 1), j) } (((offset_of(p_p__0) <= k) && (k < (offs` |
| assert-dropped | assert | 2 | `assert forall k: Int, j: Int :: { loc(member(loc(block_of(p_p__0), k), 1), j) } (((offset_of(p_p__0) <= k) && (k < (offs` |
| assert-dropped | assert | 2 | `assert forall k: Int, j: Int :: { loc(member(loc(block_of(p_p__0), k), 1), j) } (((offset_of(p_p__0) <= k) && (k < (offs` |
| assert-dropped | assert | 2 | `assert forall k: Int, j: Int :: { loc(member(loc(block_of(p_p__0), k), 1), j) } (((offset_of(p_p__0) <= k) && (k < (offs` |
| assert-dropped | assert | 2 | `assert perm(loc(member(p_k__0, 0), 0).v_fn_1_int_x20_x28struct_x20B_x29) == write` |
| assert-dropped | assert | 2 | `assert perm(lvloc(block_of(t__3)).lv) >= (t__5 + ((lvloc(block_of(t__3)) == lvloc(block_of(v_q__3))) ? t__6 : none))` |
| bound-widened | assert | 2 | `assert (((p_p__0 != null) && (((p_p__0 == null) // (((p_p__0 == loc(block_of(p_p__0), offset_of(p_p__0))) && (0 <= offse` |
| assert-dropped | assert | 1 | `assert !(((block_of(v_q__3) == block_of(t__4)) && (offset_of(t__4) <= offset_of(v_q__3))) && (offset_of(v_q__3) < (offse` |
| assert-dropped | assert | 1 | `assert !((1 < 0) // (len(member(loc(block_of(v_a__1), offset_of(v_a__1) + 0), 1)) <= 1))` |
| assert-dropped | assert | 1 | `assert !((v_q__3.v_int < (-2147483648)) // (2147483647 < v_q__3.v_int))` |
| assert-dropped | assert | 1 | `assert !((perm(v_k__2.v_int) != write) // (perm(v_k__2.d_int) != write))` |
| assert-dropped | assert | 1 | `assert !((perm(loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + 0), 1), 1).v_int) != write) // (perm(loc(member(loc(` |
| assert-dropped | assert | 1 | `assert (((((1 <= 1) ? 1 : 0) != 0) && (((1 <= 2) ? 1 : 0) != 0)) ? 1 : 0) != 0` |
| assert-dropped | assert | 1 | `assert (((((loc(member(v_s__0, 0), 0).v_int == 1) ? 1 : 0) != 0) && (((loc(member(v_s__0, 15), 0).v_int == 2) ? 1 : 0) !` |
| assert-dropped | assert | 1 | `assert ((1 > 0) ? 1 : 0) != 0` |
| assert-dropped | assert | 1 | `assert (v_q__3 == null) // (((v_q__3 == loc(block_of(v_q__3), offset_of(v_q__3))) && (0 <= offset_of(v_q__3))) && (offse` |
| assert-dropped | assert | 1 | `assert (loc(block_of(t__0), offset_of(t__0) + 1) != null) ==> (perm(lvloc(block_of(loc(block_of(t__0), offset_of(t__0) +` |
| assert-dropped | assert | 1 | `assert d_v_t__5` |
| assert-dropped | assert | 1 | `assert v_q__3.d_int` |
| assert-dropped | assert | 1 | `assert loc(member(t__3, 0), 0) != v_q__3` |
| assert-dropped | assert | 1 | `assert loc(member(p_k__0, 0), 0).d_fn_1_int_x20_x28struct_x20B_x29` |
| assert-dropped | assert | 1 | `assert loc(member(loc(block_of(v_a__1), offset_of(v_a__1) + 1), 0), 0).v_int == 0` |
| assert-dropped | assert | 1 | `assert perm(v_q__3.d_int) > none` |
| assert-dropped | assert | 1 | `assert perm(v_q__3.d_int) >= t__6` |
| assert-dropped | assert | 1 | `assert perm(v_q__3.v_int) > none` |
| assert-dropped | assert | 1 | `assert perm(v_q__3.v_int) >= t__6` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(v_s__0)).lv) == write` |
| bound-widened | assert | 1 | `assert (((((1 <= 1) ? 1 : 0) != 0) && (((1 <= 2) ? 1 : 0) != 0)) ? 1 : 0) != 0` |
| bound-widened | assert | 1 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| bound-widened | assert | 1 | `assert (v_q__3 == null) // (((v_q__3 == loc(block_of(v_q__3), offset_of(v_q__3))) && (0 <= offset_of(v_q__3))) && (offse` |
