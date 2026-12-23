# mut-owed-2

417 valid mutants of 88 tests in 140 (class, row shape) groups (shape: the whole folded row); 91 groups are unkilled (no test of the set kills any mutant of the group): **1 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 90 are old (their shape occurs in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s2/base/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

| class | row | survived | tests | example (test, Viper line, C line) | example row |
|---|---|---|---|---|---|
| assert-dropped | assert | 1 | 1 | tests/memory/negative/fnptr_site_check.c V40 (tests/memory/negative/fnptr_site_check.c:22) | `assert (((((v_f__0 == 1) ? 1 : 0) != 0) // (((v_f__0 != 1) ? 1 : 0) != 0)) ? 1 : 0) != 0` |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| assert-dropped | assert | 20 | `assert loc(GB_g__0(), 0) != null` |
| assert-dropped | assert | 18 | `assert loc(GB_g__0(), 0).d_int` |
| assert-dropped | assert | 13 | `assert !((loc(GB_g__0(), 0).v_int < (-2147483648)) // (2147483647 < loc(GB_g__0(), 0).v_int))` |
| assert-dropped | assert | 13 | `assert perm(loc(GB_g__0(), 0).d_int) == write` |
| assert-dropped | assert | 13 | `assert perm(loc(GB_g__0(), 0).v_int) == write` |
| assert-dropped | assert | 7 | `assert (loc(GB_g__0(), 0) == null) // (((loc(GB_g__0(), 0) == loc(block_of(loc(GB_g__0(), 0)), offset_of(loc(GB_g__0(), ` |
| assert-dropped | assert | 7 | `assert (perm(lvloc(block_of(loc(GB_g__0(), 0))).lv) / 2) < write` |
| assert-dropped | assert | 7 | `assert none < (perm(lvloc(block_of(loc(GB_g__0(), 0))).lv) / 2)` |
| assert-dropped | assert | 7 | `assert offset_of(loc(GB_g__0(), 0)) < len(block_of(loc(GB_g__0(), 0)))` |
| assert-dropped | assert | 7 | `assert perm(lvloc(block_of(loc(GB_g__0(), 0))).lv) > none` |
| assert-dropped | assert | 7 | `assert perm(lvloc(block_of(loc(GB_g__0(), 0))).lv) >= (perm(lvloc(block_of(loc(GB_g__0(), 0))).lv) / 2)` |
| assert-dropped | assert | 7 | `assert perm(lvloc(block_of(loc(GB_g__0(), 0))).lv) >= amt_0` |
| bound-widened | assert | 7 | `assert (loc(GB_g__0(), 0) == null) // (((loc(GB_g__0(), 0) == loc(block_of(loc(GB_g__0(), 0)), offset_of(loc(GB_g__0(), ` |
| bound-widened | assert | 7 | `assert offset_of(loc(GB_g__0(), 0)) < len(block_of(loc(GB_g__0(), 0)))` |
| assert-dropped | assert | 5 | `assert perm(loc(GB_g__0(), 0).v_int) > none` |
| assert-dropped | assert | 4 | `assert !(((offset_of(ga_owner__a__0) + 1) < 0) // (len(block_of(ga_owner__a__0)) <= (offset_of(ga_owner__a__0) + 1)))` |
| assert-dropped | assert | 4 | `assert p_p__1 != null` |
| assert-dropped | assert | 4 | `assert p_p__1.d_int` |
| assert-dropped | assert | 3 | `assert !((p_p__1.v_int < (-2147483648)) // (2147483647 < p_p__1.v_int))` |
| assert-dropped | assert | 3 | `assert perm(lvloc(block_of(v_arg0__0)).lv) > none` |
| assert-dropped | assert | 3 | `assert perm(lvloc(block_of(p_p__1)).lv) >= amt_0` |
| bound-widened | assert | 3 | `assert !((p_p__1.v_int < (-2147483648)) // (2147483647 < p_p__1.v_int))` |
| assert-dropped | assert | 2 | `assert (v_arg0__0 == null) // (((v_arg0__0 == loc(block_of(v_arg0__0), offset_of(v_arg0__0))) && (0 <= offset_of(v_arg0_` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(t__0), k) } ((offset_of(t__0) <= k) && (k < (offset_of(t__0) + 2))) ==> acc(loc(b` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(t__0), k) } ((offset_of(t__0) <= k) && (k < (offset_of(t__0) + 2))) ==> acc(loc(b` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(t__0), k) } ((offset_of(t__0) <= k) && (k < (offset_of(t__0) + 2))) ==> loc(block` |
| assert-dropped | assert | 2 | `assert loc(GB_p__0(), 0).d_ptr_int` |
| assert-dropped | assert | 2 | `assert loc(member(loc(block_of(ga_owner__a__0), offset_of(ga_owner__a__0) + 1), 0), 2).d_int` |
| assert-dropped | assert | 2 | `assert offset_of(v_arg0__0) < len(block_of(v_arg0__0))` |
| assert-dropped | assert | 2 | `assert perm(p_p__1.d_int) == write` |
| assert-dropped | assert | 2 | `assert perm(p_p__1.v_int) == write` |
| assert-dropped | assert | 2 | `assert perm(loc(member(loc(block_of(ga_owner__a__0), offset_of(ga_owner__a__0) + 1), 0), 2).v_int) > none` |
| bound-widened | assert | 2 | `assert !(((t__0 + 1) < (-2147483648)) // (2147483647 < (t__0 + 1)))` |
| bound-widened | assert | 2 | `assert (v_arg0__0 == null) // (((v_arg0__0 == loc(block_of(v_arg0__0), offset_of(v_arg0__0))) && (0 <= offset_of(v_arg0_` |
| bound-widened | assert | 2 | `assert offset_of(v_arg0__0) < len(block_of(v_arg0__0))` |
| conjunct-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(ga_counter__a__0), k) } ((offset_of(ga_counter__a__0) <= k) && (k < (offset_of(ga` |
| assert-dropped | assert | 1 | `assert !((2 < 0) // (len(member(loc(block_of(ga_owner__a__0), offset_of(ga_owner__a__0) + 1), 0)) <= 2))` |
| assert-dropped | assert | 1 | `assert !((perm(v_arg0__0.v_int) != write) // (perm(v_arg0__0.d_int) != write))` |
| assert-dropped | assert | 1 | `assert (!(t__0 == null)) ==> (!((perm(t__0.v_int) != write) // (perm(t__0.d_int) != write)))` |
| assert-dropped | assert | 1 | `assert (!(t__0 == null)) ==> (!((perm(loc(block_of(t__0), (-1)).tok) != write) // (!loc(block_of(t__0), (-1)).tok)))` |
| assert-dropped | assert | 1 | `assert (!(t__0 == null)) ==> (offset_of(t__0) == 0)` |
| assert-dropped | assert | 1 | `assert (!(t__0 == null)) ==> (perm(lvloc(block_of(t__0)).lv) == write)` |
| assert-dropped | assert | 1 | `assert (!(loc(GB_keep__p__0(), 0).v_ptr_int == null)) ==> (!((perm(loc(GB_keep__p__0(), 0).v_ptr_int.v_int) != write) //` |
| assert-dropped | assert | 1 | `assert (!(loc(GB_keep__p__0(), 0).v_ptr_int == null)) ==> (!((perm(loc(block_of(loc(GB_keep__p__0(), 0).v_ptr_int), (-1)` |
| assert-dropped | assert | 1 | `assert (!(loc(GB_keep__p__0(), 0).v_ptr_int == null)) ==> (loc(GB_keep__p__0(), 0).v_ptr_int != null)` |
| assert-dropped | assert | 1 | `assert (!(loc(GB_keep__p__0(), 0).v_ptr_int == null)) ==> (lvloc(block_of(loc(GB_keep__p__0(), 0).v_ptr_int)) != lvloc(b` |
| assert-dropped | assert | 1 | `assert (!(loc(GB_keep__p__0(), 0).v_ptr_int == null)) ==> (offset_of(loc(GB_keep__p__0(), 0).v_ptr_int) == 0)` |
| assert-dropped | assert | 1 | `assert (!(loc(GB_keep__p__0(), 0).v_ptr_int == null)) ==> (perm(lvloc(block_of(loc(GB_keep__p__0(), 0).v_ptr_int)).lv) =` |
| assert-dropped | assert | 1 | `assert (!(loc(GB_keep__p__0(), 0).v_ptr_int == null)) ==> loc(GB_keep__p__0(), 0).v_ptr_int.d_int` |
| assert-dropped | assert | 1 | `assert (((((perm(v_arg0__0.v_int) < perm(v_arg0__0.d_int)) ? perm(v_arg0__0.v_int) : perm(v_arg0__0.d_int)) < perm(lvloc` |
| assert-dropped | assert | 1 | `assert (loc(GB_keep__p__0(), 0).v_ptr_int == null) // (((loc(GB_keep__p__0(), 0).v_ptr_int == loc(block_of(loc(GB_keep__` |
| assert-dropped | assert | 1 | `assert (perm(lvloc(block_of(v_arg0__0)).lv) / 2) < write` |
| assert-dropped | assert | 1 | `assert 0 < sq_len(sq_cat(sq_one(3), sq_one(4)))` |
| assert-dropped | assert | 1 | `assert t__1 < write` |
| assert-dropped | assert | 1 | `assert forall k: Int :: { loc(block_of(ga_counter__a__0), k) } ((offset_of(ga_counter__a__0) <= k) && (k < (offset_of(ga` |
| assert-dropped | assert | 1 | `assert forall k: Int :: { loc(block_of(t__0), k) } ((offset_of(t__0) <= k) && (k < (offset_of(t__0) + 2))) ==> (loc(bloc` |
| assert-dropped | assert | 1 | `assert forperm t: Ref [t.tok] :: (!(loc(GB_keep__p__0(), 0).v_ptr_int == null)) && ((offset_of(loc(GB_keep__p__0(), 0).v` |
| assert-dropped | assert | 1 | `assert loc(block_of(ga_owner__a__0), offset_of(ga_owner__a__0) + 0).d_int` |
| assert-dropped | assert | 1 | `assert loc(block_of(ga_owner__buf__0), offset_of(ga_owner__buf__0) + 1).d_schar` |
| assert-dropped | assert | 1 | `assert none < (((((perm(v_arg0__0.v_int) < perm(v_arg0__0.d_int)) ? perm(v_arg0__0.v_int) : perm(v_arg0__0.d_int)) < per` |
| assert-dropped | assert | 1 | `assert none < (perm(lvloc(block_of(v_arg0__0)).lv) / 2)` |
| assert-dropped | assert | 1 | `assert none < t__1` |
| assert-dropped | assert | 1 | `assert offset_of(v_arg0__0) == 0` |
| assert-dropped | assert | 1 | `assert perm(v_arg0__0.d_int) > none` |
| assert-dropped | assert | 1 | `assert perm(v_arg0__0.d_int) >= (((((perm(v_arg0__0.v_int) < perm(v_arg0__0.d_int)) ? perm(v_arg0__0.v_int) : perm(v_arg` |
| assert-dropped | assert | 1 | `assert perm(v_arg0__0.v_int) > none` |
| assert-dropped | assert | 1 | `assert perm(v_arg0__0.v_int) >= (((((perm(v_arg0__0.v_int) < perm(v_arg0__0.d_int)) ? perm(v_arg0__0.v_int) : perm(v_arg` |
| assert-dropped | assert | 1 | `assert perm(loc(GB_keep__p__0(), 0).d_ptr_int) == write` |
| assert-dropped | assert | 1 | `assert perm(loc(GB_keep__p__0(), 0).v_ptr_int) == write` |
| assert-dropped | assert | 1 | `assert perm(loc(block_of(ga_owner__a__0), offset_of(ga_owner__a__0) + 0).v_int) > none` |
| assert-dropped | assert | 1 | `assert perm(loc(block_of(ga_owner__buf__0), offset_of(ga_owner__buf__0) + 1).v_schar) > none` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(v_arg0__0)).lv) == write` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(v_arg0__0)).lv) >= (((((perm(v_arg0__0.v_int) < perm(v_arg0__0.d_int)) ? perm(v_arg0__0.v_int` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(v_arg0__0)).lv) >= (perm(lvloc(block_of(v_arg0__0)).lv) / 2)` |
| assert-dropped | assert | 1 | `assert sq_in(sq_cat(sq_one(3), sq_one(4)), (-2147483648), 2147483647)` |
| bound-widened | assert | 1 | `assert !((v_x__1 < 0) // (255 < v_x__1))` |
| bound-widened | assert | 1 | `assert ((v_r__2 <= 100) ? 1 : 0) != 0` |
| bound-widened | assert | 1 | `assert (loc(GB_keep__p__0(), 0).v_ptr_int == null) // (((loc(GB_keep__p__0(), 0).v_ptr_int == loc(block_of(loc(GB_keep__` |
| bound-widened | assert | 1 | `assert 0 < sq_len(sq_cat(sq_one(3), sq_one(4)))` |
| conjunct-dropped | assert | 1 | `assert forperm t: Ref [t.tok] :: (!(loc(GB_keep__p__0(), 0).v_ptr_int == null)) && ((offset_of(loc(GB_keep__p__0(), 0).v` |
| guard-true | assert | 1 | `assert (!(t__0 == null)) ==> (!((perm(t__0.v_int) != write) // (perm(t__0.d_int) != write)))` |
| guard-true | assert | 1 | `assert (!(t__0 == null)) ==> (!((perm(loc(block_of(t__0), (-1)).tok) != write) // (!loc(block_of(t__0), (-1)).tok)))` |
| guard-true | assert | 1 | `assert (!(t__0 == null)) ==> (offset_of(t__0) == 0)` |
| guard-true | assert | 1 | `assert (!(t__0 == null)) ==> (perm(lvloc(block_of(t__0)).lv) == write)` |
| guard-true | assert | 1 | `assert (!(loc(GB_keep__p__0(), 0).v_ptr_int == null)) ==> (!((perm(loc(GB_keep__p__0(), 0).v_ptr_int.v_int) != write) //` |
| guard-true | assert | 1 | `assert (!(loc(GB_keep__p__0(), 0).v_ptr_int == null)) ==> (!((perm(loc(block_of(loc(GB_keep__p__0(), 0).v_ptr_int), (-1)` |
| guard-true | assert | 1 | `assert (!(loc(GB_keep__p__0(), 0).v_ptr_int == null)) ==> (loc(GB_keep__p__0(), 0).v_ptr_int != null)` |
| guard-true | assert | 1 | `assert (!(loc(GB_keep__p__0(), 0).v_ptr_int == null)) ==> (lvloc(block_of(loc(GB_keep__p__0(), 0).v_ptr_int)) != lvloc(b` |
| guard-true | assert | 1 | `assert (!(loc(GB_keep__p__0(), 0).v_ptr_int == null)) ==> (offset_of(loc(GB_keep__p__0(), 0).v_ptr_int) == 0)` |
| guard-true | assert | 1 | `assert (!(loc(GB_keep__p__0(), 0).v_ptr_int == null)) ==> (perm(lvloc(block_of(loc(GB_keep__p__0(), 0).v_ptr_int)).lv) =` |
