# mutate-owed

425 valid mutants of 42 tests in 150 (class, row shape) groups (shape: the whole folded row); 101 groups are unkilled (no test of the set kills any mutant of the group): **4 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 97 are old (their shape occurs in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s3/test-mutator-c/basevpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

| class | row | survived | tests | example (test, Viper line, C line) | example row |
|---|---|---|---|---|---|
| bound-widened | assert | 2 | 1 | tests/memory/negative/fnptr_ct_forall_impl_needs_positive.c V178 (tests/memory/negative/fnptr_ct_forall_impl_needs_positive.c:41) | `assert forall q0: Int :: { loc(block_of(t__0), q0) } (((-2147483648) <= (q0 - offset_of(t__0))) && ((q0 - offset_of(t__0)) <= 2147483647)) ==> ((((!((((((0 <= (q0 - offset_of(t__0))) ? 1 : 0) != 0) &&` |
| assert-dropped | assert | 1 | 1 | doc/modules/ROOT/examples/annotations/function_type_error.c V62 (doc/modules/ROOT/examples/annotations/function_type_error.c:20) | `assert (((((!res) ? 1 : 0) != 0) // (((p_x__0 > 0) ? 1 : 0) != 0)) ? 1 : 0) != 0` |
| bound-widened | assert | 1 | 1 | tests/memory/negative/fnptr_ct_values_needs_more.c V73 (tests/memory/negative/fnptr_ct_values_needs_more.c:23) | `assert (((((!v_b__2) ? 1 : 0) != 0) // (((v_x__1 < 50) ? 1 : 0) != 0)) ? 1 : 0) != 0` |
| guard-true | assert | 1 | 1 | tests/memory/negative/fnptr_ct_forall_impl_needs_positive.c V178 (tests/memory/negative/fnptr_ct_forall_impl_needs_positive.c:41) | `assert forall q0: Int :: { loc(block_of(t__0), q0) } (((-2147483648) <= (q0 - offset_of(t__0))) && ((q0 - offset_of(t__0)) <= 2147483647)) ==> ((((!((((((0 <= (q0 - offset_of(t__0))) ? 1 : 0) != 0) &&` |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| bound-widened | assert | 22 | `assert (((((0 <= res) ? 1 : 0) != 0) && (((res <= 10) ? 1 : 0) != 0)) ? 1 : 0) != 0` |
| assert-dropped | assert | 14 | `assert v_p__1 != null` |
| bound-widened | assert | 10 | `assert (0 <= res) && (res <= 10)` |
| assert-dropped | assert | 8 | `assert v_p__1.d_int` |
| conjunct-dropped | assert | 8 | `assert (((t__2 != null) && ((t__2 == null) // (((t__2 == loc(block_of(t__2), offset_of(t__2))) && (0 <= offset_of(t__2))` |
| assert-dropped | assert | 6 | `assert perm(lvloc(block_of(p_p__0)).lv) >= amt_0` |
| assert-dropped | assert | 5 | `assert loc(GB_counter__0(), 0) != null` |
| assert-dropped | assert | 5 | `assert loc(GB_counter__0(), 0).d_int` |
| assert-dropped | assert | 5 | `assert loc(member(v_a__0, 0), 0).d_int` |
| assert-dropped | assert | 5 | `assert perm(loc(member(v_a__0, 0), 0).v_int) > none` |
| assert-dropped | assert | 5 | `assert perm(lvloc(block_of(v_p__0)).lv) > none` |
| assert-dropped | assert | 4 | `assert !((v_p__0.v_int < (-2147483648)) // (2147483647 < v_p__0.v_int))` |
| assert-dropped | assert | 4 | `assert (((t__2 != null) && ((t__2 == null) // (((t__2 == loc(block_of(t__2), offset_of(t__2))) && (0 <= offset_of(t__2))` |
| assert-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + t__3))) ==> acc(lo` |
| assert-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + t__3))) ==> acc(lo` |
| assert-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + t__3))) ==> loc(bl` |
| bound-widened | assert | 4 | `assert !((v_p__0.v_int < (-2147483648)) // (2147483647 < v_p__0.v_int))` |
| bound-widened | assert | 4 | `assert (((t__2 != null) && ((t__2 == null) // (((t__2 == loc(block_of(t__2), offset_of(t__2))) && (0 <= offset_of(t__2))` |
| bound-widened | assert | 4 | `assert forall q0: Int :: { loc(block_of(t__2), q0) } (((-2147483648) <= (q0 - offset_of(t__2))) && ((q0 - offset_of(t__2` |
| exhale-dropped | exhale | 4 | `exhale acc(lvloc(block_of(v_a__1)).lv)` |
| exhale-dropped | exhale | 4 | `exhale forall k: Int :: { loc(block_of(v_a__1), k) } ((0 <= k) && (k < 2)) ==> acc(loc(block_of(v_a__1), k).d_int)` |
| exhale-dropped | exhale | 4 | `exhale forall k: Int :: { loc(block_of(v_a__1), k) } ((0 <= k) && (k < 2)) ==> acc(loc(block_of(v_a__1), k).v_int)` |
| assert-dropped | assert | 3 | `assert !((t__3 > 0) && ((perm(loc(block_of(t__2), offset_of(t__2)).v_int) == none) // (perm(loc(block_of(t__2), offset_o` |
| assert-dropped | assert | 3 | `assert !((loc(GB_counter__0(), 0).v_int < (-2147483648)) // (2147483647 < loc(GB_counter__0(), 0).v_int))` |
| assert-dropped | assert | 3 | `assert 1 != (-2147483648)` |
| assert-dropped | assert | 3 | `assert t__4 < write` |
| assert-dropped | assert | 3 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + t__3))) ==> (loc(b` |
| assert-dropped | assert | 3 | `assert none < t__4` |
| assert-dropped | assert | 3 | `assert perm(v_p__0.d_int) == write` |
| assert-dropped | assert | 3 | `assert perm(v_p__0.v_int) == write` |
| assert-dropped | assert | 3 | `assert perm(loc(GB_counter__0(), 0).d_int) == write` |
| assert-dropped | assert | 3 | `assert perm(loc(GB_counter__0(), 0).v_int) == write` |
| assert-dropped | assert | 3 | `assert perm(lvloc(block_of(v_p__0)).lv) == write` |
| bound-widened | assert | 3 | `assert !((loc(GB_counter__0(), 0).v_int < (-2147483648)) // (2147483647 < loc(GB_counter__0(), 0).v_int))` |
| assert-dropped | assert | 2 | `assert !(((offset_of(v_a__1) + 0) < 0) // (len(block_of(v_a__1)) < (offset_of(v_a__1) + 0)))` |
| assert-dropped | assert | 2 | `assert ((2 > 0) ? 1 : 0) != 0` |
| assert-dropped | assert | 2 | `assert ((res >= 0) ? 1 : 0) != 0` |
| assert-dropped | assert | 2 | `assert (v_p__0 == null) // (((v_p__0 == loc(block_of(v_p__0), offset_of(v_p__0))) && (0 <= offset_of(v_p__0))) && (offse` |
| assert-dropped | assert | 2 | `assert (perm(lvloc(block_of(v_p__0)).lv) / 2) < write` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(v_a__1), k) } ((0 <= k) && (k < 2)) ==> acc(loc(block_of(v_a__1), k).d_int)` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(v_a__1), k) } ((0 <= k) && (k < 2)) ==> acc(loc(block_of(v_a__1), k).v_int)` |
| assert-dropped | assert | 2 | `assert none < (perm(lvloc(block_of(v_p__0)).lv) / 2)` |
| assert-dropped | assert | 2 | `assert offset_of(v_p__0) < len(block_of(v_p__0))` |
| assert-dropped | assert | 2 | `assert perm(loc(GB_count_up__n__0(), 0).v_int) > none` |
| assert-dropped | assert | 2 | `assert perm(lvloc(block_of(v_p__0)).lv) >= (perm(lvloc(block_of(v_p__0)).lv) / 2)` |
| assert-dropped | assert | 2 | `assert perm(lvloc(block_of(loc(GB_counter__0(), 0))).lv) >= amt_0` |
| bound-widened | assert | 2 | `assert (((((p_pp__0 != null) && ((p_pp__0 == null) // (((p_pp__0 == loc(block_of(p_pp__0), offset_of(p_pp__0))) && (0 <=` |
| bound-widened | assert | 2 | `assert (v_p__0 == null) // (((v_p__0 == loc(block_of(v_p__0), offset_of(v_p__0))) && (0 <= offset_of(v_p__0))) && (offse` |
| bound-widened | assert | 2 | `assert offset_of(v_p__0) < len(block_of(v_p__0))` |
| conjunct-dropped | assert | 2 | `assert (v_q__1.v_int >= 0) && (v_q__1.v_int < 1000)` |
| conjunct-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p_a__0), k) } ((offset_of(p_a__0) <= k) && (k < (offset_of(p_a__0) + p_n__1))) ==` |
| guard-true | assert | 2 | `assert forall q0: Int :: { loc(block_of(t__2), q0) } (((-2147483648) <= (q0 - offset_of(t__2))) && ((q0 - offset_of(t__2` |
| assert-dropped | assert | 1 | `assert !((((v_p__1 != null) && (loc(GB_probe__s__0(), 0) != null)) && (block_of(v_p__1) != block_of(loc(GB_probe__s__0()` |
| assert-dropped | assert | 1 | `assert !((perm(v_p__0.v_int) != write) // (perm(v_p__0.d_int) != write))` |
| assert-dropped | assert | 1 | `assert !((perm(loc(block_of(v_p__0), (-1)).tok) != write) // (!loc(block_of(v_p__0), (-1)).tok))` |
| assert-dropped | assert | 1 | `assert (!(((res == null) ? 1 : 0) != 0)) ==> (!((perm(res.v_int) != write) // (perm(res.d_int) != write)))` |
| assert-dropped | assert | 1 | `assert (!(((res == null) ? 1 : 0) != 0)) ==> (offset_of(res) == 0)` |
| assert-dropped | assert | 1 | `assert (!(((res == null) ? 1 : 0) != 0)) ==> (perm(lvloc(block_of(res)).lv) == write)` |
| assert-dropped | assert | 1 | `assert (!(((res == null) ? 1 : 0) != 0)) ==> (res != null)` |
| assert-dropped | assert | 1 | `assert (!(((res == null) ? 1 : 0) != 0)) ==> res.d_int` |
| assert-dropped | assert | 1 | `assert ((1 != 0) ? 1 : 0) != 0` |
| assert-dropped | assert | 1 | `assert ((1 >= 0) ? 1 : 0) != 0` |
| assert-dropped | assert | 1 | `assert ((res > p_x__0) ? 1 : 0) != 0` |
| assert-dropped | assert | 1 | `assert (v_p__1 != null) ==> ((perm(lvloc(block_of(v_p__1)).lv) > none) // (lvloc(block_of(v_p__1)) == lvloc(GB_probe__s_` |
| assert-dropped | assert | 1 | `assert (v_q__1 != null) ==> (perm(lvloc(block_of(v_q__1)).lv) > none)` |
| assert-dropped | assert | 1 | `assert (v_q__1.v_int >= 0) && (v_q__1.v_int < 1000)` |
| assert-dropped | assert | 1 | `assert (loc(GB_hits__0(), 0) == null) // (((loc(GB_hits__0(), 0) == loc(block_of(loc(GB_hits__0(), 0)), offset_of(loc(GB` |
| assert-dropped | assert | 1 | `assert (perm(lvloc(block_of(loc(GB_hits__0(), 0))).lv) / 2) < write` |
| assert-dropped | assert | 1 | `assert forall k: Int :: { loc(block_of(p_a__0), k) } ((offset_of(p_a__0) <= k) && (k < (offset_of(p_a__0) + p_n__1))) ==` |
| assert-dropped | assert | 1 | `assert forperm t: Ref [t.tok] :: (!(((res == null) ? 1 : 0) != 0)) && ((offset_of(res) == 0) && (t == loc(block_of(res),` |
| assert-dropped | assert | 1 | `assert loc(member(v_a__0, 0), 0).d_short` |
| assert-dropped | assert | 1 | `assert loc(member(loc(GB_take_buf__s__0(), 0), 1), 0).d_int` |
| assert-dropped | assert | 1 | `assert loc(member(loc(member(loc(GB_take_pair__s__0(), 0), 0), 0), 0), 0).d_int` |
| assert-dropped | assert | 1 | `assert none < (perm(lvloc(block_of(loc(GB_hits__0(), 0))).lv) / 2)` |
| assert-dropped | assert | 1 | `assert offset_of(v_p__0) == 0` |
| assert-dropped | assert | 1 | `assert offset_of(loc(GB_hits__0(), 0)) < len(block_of(loc(GB_hits__0(), 0)))` |
| assert-dropped | assert | 1 | `assert perm(p_p__0.d_int) >= amt_0` |
| assert-dropped | assert | 1 | `assert perm(p_p__0.v_int) >= amt_0` |
| assert-dropped | assert | 1 | `assert perm(loc(member(v_a__0, 0), 0).v_short) > none` |
| assert-dropped | assert | 1 | `assert perm(loc(member(loc(GB_take_buf__s__0(), 0), 1), 0).v_int) > none` |
| assert-dropped | assert | 1 | `assert perm(loc(member(loc(member(loc(GB_take_pair__s__0(), 0), 0), 0), 0), 0).v_int) > none` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(loc(GB_hits__0(), 0))).lv) > none` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(loc(GB_hits__0(), 0))).lv) >= (perm(lvloc(block_of(loc(GB_hits__0(), 0))).lv) / 2)` |
| assert-dropped | assert | 1 | `assert true` |
| bound-widened | assert | 1 | `assert (v_q__1.v_int >= 0) && (v_q__1.v_int < 1000)` |
| bound-widened | assert | 1 | `assert (loc(GB_hits__0(), 0) == null) // (((loc(GB_hits__0(), 0) == loc(block_of(loc(GB_hits__0(), 0)), offset_of(loc(GB` |
| bound-widened | assert | 1 | `assert offset_of(loc(GB_hits__0(), 0)) < len(block_of(loc(GB_hits__0(), 0)))` |
| conjunct-dropped | assert | 1 | `assert forperm t: Ref [t.tok] :: (!(((res == null) ? 1 : 0) != 0)) && ((offset_of(res) == 0) && (t == loc(block_of(res),` |
| guard-true | assert | 1 | `assert (!(((res == null) ? 1 : 0) != 0)) ==> (!((perm(loc(block_of(res), (-1)).tok) != write) // (!loc(block_of(res), (-` |
| guard-true | assert | 1 | `assert (!(((res == null) ? 1 : 0) != 0)) ==> (!((perm(res.v_int) != write) // (perm(res.d_int) != write)))` |
| guard-true | assert | 1 | `assert (!(((res == null) ? 1 : 0) != 0)) ==> (offset_of(res) == 0)` |
| guard-true | assert | 1 | `assert (!(((res == null) ? 1 : 0) != 0)) ==> (perm(lvloc(block_of(res)).lv) == write)` |
| guard-true | assert | 1 | `assert (!(((res == null) ? 1 : 0) != 0)) ==> (res != null)` |
| guard-true | assert | 1 | `assert (!(((res == null) ? 1 : 0) != 0)) ==> res.d_int` |
| guard-true | assert | 1 | `assert (((((p_pp__0 != null) && ((p_pp__0 == null) // (((p_pp__0 == loc(block_of(p_pp__0), offset_of(p_pp__0))) && (0 <=` |
| guard-true | assert | 1 | `assert (v_p__1 != null) ==> ((perm(lvloc(block_of(v_p__1)).lv) > none) // (lvloc(block_of(v_p__1)) == lvloc(GB_probe__s_` |
| guard-true | assert | 1 | `assert (v_q__1 != null) ==> (perm(lvloc(block_of(v_q__1)).lv) > none)` |
