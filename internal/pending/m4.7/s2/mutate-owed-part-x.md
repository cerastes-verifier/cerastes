# mutate-owed

999 valid mutants of 107 tests in 233 (class, row shape) groups (shape: the whole folded row); 190 groups are unkilled (no test of the set kills any mutant of the group): **18 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 172 are old (their shape occurs in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s2/base/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

| class | row | survived | tests | example (test, Viper line, C line) | example row |
|---|---|---|---|---|---|
| assert-dropped | assert | 3 | 3 | tests/memory/negative/static_local_ext_consume_loop_twice.c V200 (tests/memory/negative/static_local_ext_consume_loop_twice.c:41) | `assert ((perm(lvloc(block_of(v_p__2)).lv) - ((lvloc(block_of(v_p__2)) == lvloc(GB_counter__n__0())) ? amt_0 : none)) / 3) < write` |
| assert-dropped | assert | 3 | 3 | tests/memory/negative/static_local_ext_consume_loop_twice.c V197 (tests/memory/negative/static_local_ext_consume_loop_twice.c:41) | `assert loc(member(v_p__2, 0), 0) != loc(GB_counter__n__0(), 0)` |
| assert-dropped | assert | 3 | 3 | tests/memory/negative/static_local_ext_consume_loop_twice.c V199 (tests/memory/negative/static_local_ext_consume_loop_twice.c:41) | `assert none < ((perm(lvloc(block_of(v_p__2)).lv) - ((lvloc(block_of(v_p__2)) == lvloc(GB_counter__n__0())) ? amt_0 : none)) / 3)` |
| assert-dropped | assert | 3 | 3 | tests/memory/negative/static_local_ext_consume_loop_twice.c V203 (tests/memory/negative/static_local_ext_consume_loop_twice.c:41) | `assert perm(lvloc(block_of(v_p__2)).lv) >= (((perm(lvloc(block_of(v_p__2)).lv) - ((lvloc(block_of(v_p__2)) == lvloc(GB_counter__n__0())) ? amt_0 : none)) / 3) + ((lvloc(block_of(v_p__2)) == lvloc(bloc` |
| assert-dropped | assert | 3 | 3 | tests/memory/negative/static_local_ext_consume_loop_twice.c V204 (tests/memory/negative/static_local_ext_consume_loop_twice.c:41) | `assert perm(lvloc(block_of(loc(GB_counter__n__0(), 0))).lv) >= ((perm(lvloc(block_of(loc(GB_counter__n__0(), 0))).lv) / 3) + ((lvloc(block_of(loc(GB_counter__n__0(), 0))) == lvloc(block_of(v_p__2))) ?` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/static_local_ext_address_arg_member.c V71 (tests/memory/negative/static_local_ext_address_arg_member.c:29) | `assert (loc(member(loc(GB_api__st__0(), 0), 0), 0) == null) // (((loc(member(loc(GB_api__st__0(), 0), 0), 0) == loc(block_of(loc(member(loc(GB_api__st__0(), 0), 0), 0)), offset_of(loc(member(loc(GB_ap` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/static_local_ext_address_arg_member.c V94 (tests/memory/negative/static_local_ext_address_arg_member.c:29) | `assert (perm(lvloc(block_of(loc(member(loc(GB_api__st__0(), 0), 0), 0))).lv) / 3) < write` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/static_local_ext_address_arg_member.c V93 (tests/memory/negative/static_local_ext_address_arg_member.c:29) | `assert none < (perm(lvloc(block_of(loc(member(loc(GB_api__st__0(), 0), 0), 0))).lv) / 3)` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/static_local_ext_address_arg_member.c V72 (tests/memory/negative/static_local_ext_address_arg_member.c:29) | `assert offset_of(loc(member(loc(GB_api__st__0(), 0), 0), 0)) < len(block_of(loc(member(loc(GB_api__st__0(), 0), 0), 0)))` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/static_local_ext_loaded_other_type_checked.c V166 (tests/memory/negative/static_local_ext_loaded_other_type_checked.c:35) | `assert perm(loc(member(t__8, 0), 0).v_long) > none` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/static_local_ext_address_arg_reads.c V104 (tests/memory/negative/static_local_ext_address_arg_reads.c:29) | `assert perm(lvloc(block_of(loc(GB_api__st__0(), 0))).lv) >= ((((((((((perm(loc(member(loc(GB_api__st__0(), 0), 0), 0).v_int) < perm(loc(member(loc(GB_api__st__0(), 0), 0), 0).d_int)) ? perm(loc(member` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/static_local_ext_address_arg_reads.c V105 (tests/memory/negative/static_local_ext_address_arg_reads.c:29) | `assert perm(lvloc(block_of(loc(GB_api__st__0(), 0))).lv) >= ((perm(lvloc(block_of(loc(GB_api__st__0(), 0))).lv) / 3) + (((((((((perm(loc(member(loc(GB_api__st__0(), 0), 0), 0).v_int) < perm(loc(member` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/static_local_ext_address_arg_member.c V98 (tests/memory/negative/static_local_ext_address_arg_member.c:29) | `assert perm(lvloc(block_of(loc(GB_api__st__0(), 0))).lv) >= ((perm(lvloc(block_of(loc(GB_api__st__0(), 0))).lv) / 3) + ((lvloc(block_of(loc(GB_api__st__0(), 0))) == lvloc(block_of(loc(member(loc(GB_ap` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/static_local_ext_address_arg_member.c V77 (tests/memory/negative/static_local_ext_address_arg_member.c:29) | `assert perm(lvloc(block_of(loc(member(loc(GB_api__st__0(), 0), 0), 0))).lv) > none` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/static_local_ext_address_arg_member.c V97 (tests/memory/negative/static_local_ext_address_arg_member.c:29) | `assert perm(lvloc(block_of(loc(member(loc(GB_api__st__0(), 0), 0), 0))).lv) >= ((perm(lvloc(block_of(loc(member(loc(GB_api__st__0(), 0), 0), 0))).lv) / 3) + ((lvloc(block_of(loc(member(loc(GB_api__st_` |
| bound-widened | assert | 1 | 1 | tests/memory/negative/static_local_ext_address_arg_array.c V70 (tests/memory/negative/static_local_ext_address_arg_array.c:15) | `assert !(((((block_of(t__0) == block_of(t__2)) && (0 < t__1)) && (0 < 4)) && (offset_of(t__0) < (offset_of(t__2) + 4))) && (offset_of(t__2) < (offset_of(t__0) + t__1)))` |
| bound-widened | assert | 1 | 1 | tests/memory/negative/static_local_ext_address_arg_member.c V71 (tests/memory/negative/static_local_ext_address_arg_member.c:29) | `assert (loc(member(loc(GB_api__st__0(), 0), 0), 0) == null) // (((loc(member(loc(GB_api__st__0(), 0), 0), 0) == loc(block_of(loc(member(loc(GB_api__st__0(), 0), 0), 0)), offset_of(loc(member(loc(GB_ap` |
| bound-widened | assert | 1 | 1 | tests/memory/negative/static_local_ext_address_arg_member.c V72 (tests/memory/negative/static_local_ext_address_arg_member.c:29) | `assert offset_of(loc(member(loc(GB_api__st__0(), 0), 0), 0)) < len(block_of(loc(member(loc(GB_api__st__0(), 0), 0), 0)))` |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| assert-dropped | assert | 49 | `assert v_p__0 != null` |
| assert-dropped | assert | 39 | `assert loc(GB_next__cache__0(), 0) != null` |
| assert-dropped | assert | 27 | `assert loc(GB_g__n__0(), 0).d_int` |
| assert-dropped | assert | 22 | `assert loc(member(loc(GB_api__st__0(), 0), 0), 0).d_int` |
| assert-dropped | assert | 17 | `assert offset_of(loc(GB_next__cache__0(), 0)) < len(block_of(loc(GB_next__cache__0(), 0)))` |
| assert-dropped | assert | 17 | `assert perm(lvloc(block_of(loc(GB_next__cache__0(), 0))).lv) > none` |
| bound-widened | assert | 17 | `assert offset_of(loc(GB_next__cache__0(), 0)) < len(block_of(loc(GB_next__cache__0(), 0)))` |
| assert-dropped | assert | 16 | `assert (perm(lvloc(block_of(loc(GB_next__cache__0(), 0))).lv) / 2) < write` |
| assert-dropped | assert | 16 | `assert t__0.d_int` |
| assert-dropped | assert | 16 | `assert none < (perm(lvloc(block_of(loc(GB_next__cache__0(), 0))).lv) / 2)` |
| assert-dropped | assert | 15 | `assert perm(loc(GB_g__n__0(), 0).v_int) > none` |
| bound-widened | assert | 14 | `assert ((loc(GB_api__st__0(), 0) == null) // (((loc(GB_api__st__0(), 0) == loc(block_of(loc(GB_api__st__0(), 0)), offset` |
| conjunct-dropped | assert | 14 | `assert ((loc(GB_api__st__0(), 0) == null) // (((loc(GB_api__st__0(), 0) == loc(block_of(loc(GB_api__st__0(), 0)), offset` |
| assert-dropped | assert | 13 | `assert !((loc(member(loc(GB_api__st__0(), 0), 0), 0).v_int < (-2147483648)) // (2147483647 < loc(member(loc(GB_api__st__` |
| assert-dropped | assert | 13 | `assert perm(v_p__0.v_int) > none` |
| bound-widened | assert | 13 | `assert !((loc(member(loc(GB_api__st__0(), 0), 0), 0).v_int < (-2147483648)) // (2147483647 < loc(member(loc(GB_api__st__` |
| assert-dropped | assert | 12 | `assert !((loc(GB_counter__n__0(), 0).v_int < (-2147483648)) // (2147483647 < loc(GB_counter__n__0(), 0).v_int))` |
| assert-dropped | assert | 12 | `assert perm(loc(GB_counter__n__0(), 0).d_int) == write` |
| assert-dropped | assert | 12 | `assert perm(loc(GB_counter__n__0(), 0).v_int) == write` |
| bound-widened | assert | 12 | `assert ((v_p__2 == null) // (((v_p__2 == loc(block_of(v_p__2), offset_of(v_p__2))) && (0 <= offset_of(v_p__2))) && (offs` |
| conjunct-dropped | assert | 12 | `assert ((v_p__2 == null) // (((v_p__2 == loc(block_of(v_p__2), offset_of(v_p__2))) && (0 <= offset_of(v_p__2))) && (offs` |
| assert-dropped | assert | 11 | `assert (loc(GB_next__cache__0(), 0) == null) // (((loc(GB_next__cache__0(), 0) == loc(block_of(loc(GB_next__cache__0(), ` |
| assert-dropped | assert | 11 | `assert perm(loc(member(loc(GB_api__st__0(), 0), 0), 0).d_int) == write` |
| assert-dropped | assert | 11 | `assert perm(loc(member(loc(GB_api__st__0(), 0), 0), 0).v_int) == write` |
| assert-dropped | assert | 11 | `assert perm(loc(member(loc(GB_api__st__0(), 0), 0), 0).v_int) > none` |
| bound-widened | assert | 11 | `assert (loc(GB_next__cache__0(), 0) == null) // (((loc(GB_next__cache__0(), 0) == loc(block_of(loc(GB_next__cache__0(), ` |
| assert-dropped | assert | 10 | `assert !((perm(t__10.v_ptr_int) != write) // (perm(t__10.d_ptr_int) != write))` |
| assert-dropped | assert | 10 | `assert perm(lvloc(block_of(t__0)).lv) > none` |
| bound-widened | assert | 9 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + 4))) ==> (loc(bloc` |
| bound-widened | assert | 9 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + 4))) ==> acc(loc(b` |
| bound-widened | assert | 9 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + 4))) ==> acc(loc(b` |
| bound-widened | assert | 9 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + 4))) ==> loc(block` |
| assert-dropped | assert | 8 | `assert loc(member(v_p__0, 1), 0).d_int` |
| assert-dropped | assert | 7 | `assert ((loc(GB_api__st__0(), 0) == null) // (((loc(GB_api__st__0(), 0) == loc(block_of(loc(GB_api__st__0(), 0)), offset` |
| assert-dropped | assert | 7 | `assert offset_of(t__0) < len(block_of(t__0))` |
| bound-widened | assert | 7 | `assert offset_of(t__0) < len(block_of(t__0))` |
| assert-dropped | assert | 6 | `assert ((v_p__2 == null) // (((v_p__2 == loc(block_of(v_p__2), offset_of(v_p__2))) && (0 <= offset_of(v_p__2))) && (offs` |
| assert-dropped | assert | 6 | `assert perm(lvloc(block_of(loc(GB_next__cache__0(), 0))).lv) >= (perm(lvloc(block_of(loc(GB_next__cache__0(), 0))).lv) /` |
| assert-dropped | assert | 5 | `assert !((loc(member(t__1, 0), 0).v_int < (-2147483648)) // (2147483647 < loc(member(t__1, 0), 0).v_int))` |
| assert-dropped | assert | 5 | `assert t__3 < write` |
| assert-dropped | assert | 5 | `assert none < t__3` |
| assert-dropped | assert | 5 | `assert perm(loc(member(t__1, 0), 0).d_int) == write` |
| assert-dropped | assert | 5 | `assert perm(loc(member(t__1, 0), 0).v_int) == write` |
| bound-widened | assert | 5 | `assert !((loc(member(t__1, 0), 0).v_int < (-2147483648)) // (2147483647 < loc(member(t__1, 0), 0).v_int))` |
| exhale-dropped | exhale | 5 | `exhale (acc(v_y__1.v_int) && acc(v_y__1.d_int)) && acc(lvloc(block_of(v_y__1)).lv)` |
| assert-dropped | assert | 4 | `assert (v_p__2 != null) ==> ((perm(lvloc(block_of(v_p__2)).lv) > none) // (lvloc(block_of(v_p__2)) == lvloc(GB_counter__` |
| assert-dropped | assert | 4 | `assert v_pp__0.d_ptr_struct_1_other` |
| assert-dropped | assert | 4 | `assert loc(GB_next__cache__0(), 0).d_ptr_int` |
| assert-dropped | assert | 4 | `assert perm(v_pp__0.v_ptr_struct_1_other) > none` |
| assert-dropped | assert | 4 | `assert perm(lvloc(block_of(t__0)).lv) >= (t__3 + ((lvloc(block_of(t__0)) == lvloc(block_of(t__1))) ? t__4 : none))` |
| guard-true | assert | 4 | `assert (v_p__2 != null) ==> ((perm(lvloc(block_of(v_p__2)).lv) > none) // (lvloc(block_of(v_p__2)) == lvloc(GB_counter__` |
| assert-dropped | assert | 3 | `assert !((t__0.v_int < (-2147483648)) // (2147483647 < t__0.v_int))` |
| assert-dropped | assert | 3 | `assert (!(v_t__1 == null)) ==> (!((perm(v_t__1.v_int) != write) // (perm(v_t__1.d_int) != write)))` |
| assert-dropped | assert | 3 | `assert (!(v_t__1 == null)) ==> (!((perm(loc(block_of(v_t__1), (-1)).tok) != write) // (!loc(block_of(v_t__1), (-1)).tok)` |
| assert-dropped | assert | 3 | `assert (!(v_t__1 == null)) ==> (offset_of(v_t__1) == 0)` |
| assert-dropped | assert | 3 | `assert (!(v_t__1 == null)) ==> (perm(lvloc(block_of(v_t__1)).lv) == write)` |
| assert-dropped | assert | 3 | `assert (!(loc(GB_next__cache__0(), 0).v_ptr_int == null)) ==> (!((perm(loc(GB_next__cache__0(), 0).v_ptr_int.v_int) != w` |
| assert-dropped | assert | 3 | `assert (!(loc(GB_next__cache__0(), 0).v_ptr_int == null)) ==> (!((perm(loc(block_of(loc(GB_next__cache__0(), 0).v_ptr_in` |
| assert-dropped | assert | 3 | `assert (!(loc(GB_next__cache__0(), 0).v_ptr_int == null)) ==> (loc(GB_next__cache__0(), 0).v_ptr_int != null)` |
| assert-dropped | assert | 3 | `assert (!(loc(GB_next__cache__0(), 0).v_ptr_int == null)) ==> (lvloc(block_of(loc(GB_next__cache__0(), 0).v_ptr_int)) !=` |
| assert-dropped | assert | 3 | `assert (!(loc(GB_next__cache__0(), 0).v_ptr_int == null)) ==> (offset_of(loc(GB_next__cache__0(), 0).v_ptr_int) == 0)` |
| assert-dropped | assert | 3 | `assert (!(loc(GB_next__cache__0(), 0).v_ptr_int == null)) ==> (perm(lvloc(block_of(loc(GB_next__cache__0(), 0).v_ptr_int` |
| assert-dropped | assert | 3 | `assert (!(loc(GB_next__cache__0(), 0).v_ptr_int == null)) ==> loc(GB_next__cache__0(), 0).v_ptr_int.d_int` |
| assert-dropped | assert | 3 | `assert (t__0 == null) // (((t__0 == loc(block_of(t__0), offset_of(t__0))) && (0 <= offset_of(t__0))) && (offset_of(t__0)` |
| assert-dropped | assert | 3 | `assert (loc(GB_next__cache__0(), 0).v_ptr_int == null) // (((loc(GB_next__cache__0(), 0).v_ptr_int == loc(block_of(loc(G` |
| assert-dropped | assert | 3 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + 4))) ==> (loc(bloc` |
| assert-dropped | assert | 3 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + 4))) ==> acc(loc(b` |
| assert-dropped | assert | 3 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + 4))) ==> acc(loc(b` |
| assert-dropped | assert | 3 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + 4))) ==> loc(block` |
| assert-dropped | assert | 3 | `assert loc(block_of(ga_owner__a__0), offset_of(ga_owner__a__0) + 1).d_int` |
| assert-dropped | assert | 3 | `assert perm(t__0.d_int) == write` |
| assert-dropped | assert | 3 | `assert perm(t__0.v_int) == write` |
| assert-dropped | assert | 3 | `assert perm(loc(GB_next__cache__0(), 0).d_ptr_int) == write` |
| assert-dropped | assert | 3 | `assert perm(loc(GB_next__cache__0(), 0).v_ptr_int) == write` |
| assert-dropped | assert | 3 | `assert perm(loc(member(v_p__0, 1), 0).v_int) > none` |
| assert-dropped | assert | 3 | `assert perm(lvloc(block_of(loc(GB_g__n__0(), 0))).lv) >= amt_0` |
| bound-widened | assert | 3 | `assert !((t__0.v_int < (-2147483648)) // (2147483647 < t__0.v_int))` |
| bound-widened | assert | 3 | `assert (t__0 == null) // (((t__0 == loc(block_of(t__0), offset_of(t__0))) && (0 <= offset_of(t__0))) && (offset_of(t__0)` |
| bound-widened | assert | 3 | `assert (loc(GB_next__cache__0(), 0).v_ptr_int == null) // (((loc(GB_next__cache__0(), 0).v_ptr_int == loc(block_of(loc(G` |
| bound-widened | assert | 3 | `assert forall k: Int :: { loc(block_of(t__0), k) } ((offset_of(t__0) <= k) && (k < (offset_of(t__0) + t__1))) ==> (loc(b` |
| bound-widened | assert | 3 | `assert forall k: Int :: { loc(block_of(t__0), k) } ((offset_of(t__0) <= k) && (k < (offset_of(t__0) + t__1))) ==> acc(lo` |
| bound-widened | assert | 3 | `assert forall k: Int :: { loc(block_of(t__0), k) } ((offset_of(t__0) <= k) && (k < (offset_of(t__0) + t__1))) ==> acc(lo` |
| bound-widened | assert | 3 | `assert forall k: Int :: { loc(block_of(t__0), k) } ((offset_of(t__0) <= k) && (k < (offset_of(t__0) + t__1))) ==> loc(bl` |
| guard-true | assert | 3 | `assert (!(v_t__1 == null)) ==> (!((perm(v_t__1.v_int) != write) // (perm(v_t__1.d_int) != write)))` |
| guard-true | assert | 3 | `assert (!(v_t__1 == null)) ==> (!((perm(loc(block_of(v_t__1), (-1)).tok) != write) // (!loc(block_of(v_t__1), (-1)).tok)` |
| guard-true | assert | 3 | `assert (!(v_t__1 == null)) ==> (offset_of(v_t__1) == 0)` |
| guard-true | assert | 3 | `assert (!(v_t__1 == null)) ==> (perm(lvloc(block_of(v_t__1)).lv) == write)` |
| guard-true | assert | 3 | `assert (!(loc(GB_next__cache__0(), 0).v_ptr_int == null)) ==> (!((perm(loc(GB_next__cache__0(), 0).v_ptr_int.v_int) != w` |
| guard-true | assert | 3 | `assert (!(loc(GB_next__cache__0(), 0).v_ptr_int == null)) ==> (!((perm(loc(block_of(loc(GB_next__cache__0(), 0).v_ptr_in` |
| guard-true | assert | 3 | `assert (!(loc(GB_next__cache__0(), 0).v_ptr_int == null)) ==> (loc(GB_next__cache__0(), 0).v_ptr_int != null)` |
| guard-true | assert | 3 | `assert (!(loc(GB_next__cache__0(), 0).v_ptr_int == null)) ==> (lvloc(block_of(loc(GB_next__cache__0(), 0).v_ptr_int)) !=` |
| guard-true | assert | 3 | `assert (!(loc(GB_next__cache__0(), 0).v_ptr_int == null)) ==> (offset_of(loc(GB_next__cache__0(), 0).v_ptr_int) == 0)` |
| guard-true | assert | 3 | `assert (!(loc(GB_next__cache__0(), 0).v_ptr_int == null)) ==> (perm(lvloc(block_of(loc(GB_next__cache__0(), 0).v_ptr_int` |
| guard-true | assert | 3 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + 4))) ==> (loc(bloc` |
| guard-true | assert | 3 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + 4))) ==> acc(loc(b` |
| guard-true | assert | 3 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + 4))) ==> acc(loc(b` |
| guard-true | assert | 3 | `assert forall k: Int :: { loc(block_of(t__2), k) } ((offset_of(t__2) <= k) && (k < (offset_of(t__2) + 4))) ==> loc(block` |
| assert-dropped | assert | 2 | `assert !(((offset_of(ga_api__arr__0) + 0) < 0) // (len(block_of(ga_api__arr__0)) < (offset_of(ga_api__arr__0) + 0)))` |
| assert-dropped | assert | 2 | `assert !(((offset_of(ga_owner__a__0) + 1) < 0) // (len(block_of(ga_owner__a__0)) <= (offset_of(ga_owner__a__0) + 1)))` |
| assert-dropped | assert | 2 | `assert (v_p__0 != null) ==> ((perm(lvloc(block_of(v_p__0)).lv) > none) // ((lvloc(block_of(v_p__0)) == lvloc(GB_counter_` |
| assert-dropped | assert | 2 | `assert (perm(lvloc(block_of(v_p__0)).lv) / 4) < write` |
| assert-dropped | assert | 2 | `assert none < (perm(lvloc(block_of(v_p__0)).lv) / 4)` |
| assert-dropped | assert | 2 | `assert perm(loc(block_of(ga_owner__a__0), offset_of(ga_owner__a__0) + 1).v_int) > none` |
| assert-dropped | assert | 2 | `assert perm(loc(member(loc(GB_api__st__0(), 0), 0), 0).d_int) > none` |
| assert-dropped | assert | 2 | `assert perm(loc(member(loc(GB_api__st__0(), 0), 0), 0).d_int) >= (((((((((perm(loc(member(loc(GB_api__st__0(), 0), 0), 0` |
| assert-dropped | assert | 2 | `assert perm(loc(member(loc(GB_api__st__0(), 0), 0), 0).v_int) >= (((((((((perm(loc(member(loc(GB_api__st__0(), 0), 0), 0` |
| assert-dropped | assert | 2 | `assert perm(lvloc(block_of(loc(GB_counter__n__0(), 0))).lv) >= (((perm(lvloc(block_of(loc(GB_counter__n__0(), 0))).lv) /` |
| assert-dropped | assert | 2 | `assert perm(lvloc(block_of(loc(GB_counter__n__0(), 0))).lv) >= ((amt_1 + ((lvloc(block_of(loc(GB_counter__n__0(), 0))) =` |
| assert-dropped | assert | 2 | `assert perm(lvloc(block_of(loc(GB_api__st__0(), 0))).lv) >= ((perm(lvloc(block_of(loc(GB_api__st__0(), 0))).lv) / 3) + (` |
| bound-widened | assert | 2 | `assert !(((block_of(t__0) == block_of(t__2)) && (offset_of(t__2) <= offset_of(t__0))) && (offset_of(t__0) < (offset_of(t` |
| bound-widened | assert | 2 | `assert !(((block_of(loc(block_of(ga_api__arr__0), offset_of(ga_api__arr__0) + 2)) == block_of(t__0)) && (offset_of(t__0)` |
| bound-widened | assert | 2 | `assert !((1 < 0) // (len(member(loc(GB_use__s__0(), 0), 0)) <= 1))` |
| bound-widened | assert | 2 | `assert ((t__1 == null) // (((t__1 == loc(block_of(t__1), offset_of(t__1))) && (0 <= offset_of(t__1))) && (offset_of(t__1` |
| bound-widened | assert | 2 | `assert ((loc(GB_where__spare__0(), 0) == null) // (((loc(GB_where__spare__0(), 0) == loc(block_of(loc(GB_where__spare__0` |
| conjunct-dropped | assert | 2 | `assert (((t__0 != null) && ((t__0 == null) // (((t__0 == loc(block_of(t__0), offset_of(t__0))) && (0 <= offset_of(t__0))` |
| conjunct-dropped | assert | 2 | `assert ((t__1 == null) // (((t__1 == loc(block_of(t__1), offset_of(t__1))) && (0 <= offset_of(t__1))) && (offset_of(t__1` |
| conjunct-dropped | assert | 2 | `assert ((loc(GB_where__spare__0(), 0) == null) // (((loc(GB_where__spare__0(), 0) == loc(block_of(loc(GB_where__spare__0` |
| conjunct-dropped | assert | 2 | `assert forperm t: Ref [t.tok] :: (!(loc(GB_next__cache__0(), 0).v_ptr_int == null)) && ((offset_of(loc(GB_next__cache__0` |
| conjunct-dropped | assert | 2 | `assert forperm t: Ref [t.tok] :: (!(loc(member(loc(GB_use__s__0(), 0), 0), 0).v_ptr_int == null)) && ((offset_of(loc(mem` |
| exhale-dropped | exhale | 2 | `exhale ((acc(loc(member(v_c__1, 0), 0).v_ptr_int) && acc(loc(member(v_c__1, 0), 0).d_ptr_int)) && (acc(loc(member(v_c__1` |
| exhale-dropped | exhale | 2 | `exhale (acc(v_q__2.v_ptr_int) && acc(v_q__2.d_ptr_int)) && acc(lvloc(block_of(v_q__2)).lv)` |
| assert-dropped | assert | 1 | `assert !((1 < 0) // (len(member(loc(GB_api__st__0(), 0), 1)) < 1))` |
| assert-dropped | assert | 1 | `assert !((1 < 0) // (len(member(loc(GB_use__s__0(), 0), 0)) <= 1))` |
| assert-dropped | assert | 1 | `assert !((loc(block_of(ga_api__arr__0), offset_of(ga_api__arr__0) + 2).v_int < (-2147483648)) // (2147483647 < loc(block` |
| assert-dropped | assert | 1 | `assert (((((((((perm(loc(member(loc(GB_api__st__0(), 0), 0), 0).v_int) < perm(loc(member(loc(GB_api__st__0(), 0), 0), 0)` |
| assert-dropped | assert | 1 | `assert (((t__0 != null) && ((t__0 == null) // (((t__0 == loc(block_of(t__0), offset_of(t__0))) && (0 <= offset_of(t__0))` |
| assert-dropped | assert | 1 | `assert ((4 > 0) ? 1 : 0) != 0` |
| assert-dropped | assert | 1 | `assert ((t__1 == null) // (((t__1 == loc(block_of(t__1), offset_of(t__1))) && (0 <= offset_of(t__1))) && (offset_of(t__1` |
| assert-dropped | assert | 1 | `assert ((loc(GB_where__spare__0(), 0) == null) // (((loc(GB_where__spare__0(), 0) == loc(block_of(loc(GB_where__spare__0` |
| assert-dropped | assert | 1 | `assert (loc(block_of(ga_api__arr__0), offset_of(ga_api__arr__0) + 2) == null) // (((loc(block_of(ga_api__arr__0), offset` |
| assert-dropped | assert | 1 | `assert (perm(lvloc(block_of(loc(block_of(ga_api__arr__0), offset_of(ga_api__arr__0) + 2))).lv) / 3) < write` |
| assert-dropped | assert | 1 | `assert t__0 != loc(member(t__1, 0), 0)` |
| assert-dropped | assert | 1 | `assert v_a__0.d_bool` |
| assert-dropped | assert | 1 | `assert v_a__1.d_ptr_int` |
| assert-dropped | assert | 1 | `assert v_q__0.d_schar` |
| assert-dropped | assert | 1 | `assert forall k: Int :: { loc(block_of(t__0), k) } ((offset_of(t__0) <= k) && (k < (offset_of(t__0) + t__1))) ==> (loc(b` |
| assert-dropped | assert | 1 | `assert forall k: Int :: { loc(block_of(t__0), k) } ((offset_of(t__0) <= k) && (k < (offset_of(t__0) + t__1))) ==> acc(lo` |
| assert-dropped | assert | 1 | `assert forall k: Int :: { loc(block_of(t__0), k) } ((offset_of(t__0) <= k) && (k < (offset_of(t__0) + t__1))) ==> acc(lo` |
| assert-dropped | assert | 1 | `assert forall k: Int :: { loc(block_of(t__0), k) } ((offset_of(t__0) <= k) && (k < (offset_of(t__0) + t__1))) ==> loc(bl` |
| assert-dropped | assert | 1 | `assert loc(GB_use__d__0(), 0).d_enum_1_enum_x20shade` |
| assert-dropped | assert | 1 | `assert loc(block_of(ga_api__arr__0), offset_of(ga_api__arr__0) + 2) != null` |
| assert-dropped | assert | 1 | `assert loc(member(t__8, 0), 0).d_long` |
| assert-dropped | assert | 1 | `assert loc(member(loc(GB_api__st__0(), 0), 0), 0) != null` |
| assert-dropped | assert | 1 | `assert loc(member(loc(GB_use__s__0(), 0), 0), 0).d_enum_1_enum_x20color` |
| assert-dropped | assert | 1 | `assert loc(member(loc(member(loc(GB_use__s__0(), 0), 0), 0), 0), 0).d_int` |
| assert-dropped | assert | 1 | `assert none < (((((((((perm(loc(member(loc(GB_api__st__0(), 0), 0), 0).v_int) < perm(loc(member(loc(GB_api__st__0(), 0),` |
| assert-dropped | assert | 1 | `assert none < (perm(lvloc(block_of(loc(block_of(ga_api__arr__0), offset_of(ga_api__arr__0) + 2))).lv) / 3)` |
| assert-dropped | assert | 1 | `assert offset_of(loc(block_of(ga_api__arr__0), offset_of(ga_api__arr__0) + 2)) < len(block_of(loc(block_of(ga_api__arr__` |
| assert-dropped | assert | 1 | `assert perm(v_a__0.v_bool) > none` |
| assert-dropped | assert | 1 | `assert perm(v_a__1.v_ptr_int) > none` |
| assert-dropped | assert | 1 | `assert perm(v_q__0.v_schar) > none` |
| assert-dropped | assert | 1 | `assert perm(loc(GB_use__d__0(), 0).v_enum_1_enum_x20shade) > none` |
| assert-dropped | assert | 1 | `assert perm(loc(block_of(ga_api__arr__0), offset_of(ga_api__arr__0) + 2).d_int) == write` |
| assert-dropped | assert | 1 | `assert perm(loc(block_of(ga_api__arr__0), offset_of(ga_api__arr__0) + 2).v_int) == write` |
| assert-dropped | assert | 1 | `assert perm(loc(member(loc(GB_use__s__0(), 0), 0), 0).v_enum_1_enum_x20color) > none` |
| assert-dropped | assert | 1 | `assert perm(loc(member(loc(member(loc(GB_use__s__0(), 0), 0), 0), 0), 0).v_int) > none` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(v_p__0)).lv) >= (((perm(lvloc(block_of(v_p__0)).lv) / 4) + ((lvloc(block_of(v_p__0)) == lvloc` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(p_p__0)).lv) >= ((amt_0 + ((lvloc(block_of(p_p__0)) == lvloc(block_of(loc(GB_counter__n__0(),` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(v_p__0)).lv) >= ((perm(lvloc(block_of(v_p__0)).lv) / 3) + ((lvloc(block_of(v_p__0)) == lvloc(` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(t__0)).lv) >= (t__1 + ((lvloc(block_of(t__0)) == lvloc(block_of(loc(block_of(ga_api__arr__0),` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(loc(GB_counter__n__0(), 0))).lv) >= ((perm(lvloc(block_of(loc(GB_counter__n__0(), 0))).lv) / ` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(loc(block_of(ga_api__arr__0), offset_of(ga_api__arr__0) + 2))).lv) > none` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(loc(block_of(ga_api__arr__0), offset_of(ga_api__arr__0) + 2))).lv) >= ((perm(lvloc(block_of(l` |
| bound-widened | assert | 1 | `assert !((1 < 0) // (len(member(loc(GB_api__st__0(), 0), 1)) < 1))` |
| bound-widened | assert | 1 | `assert !((loc(block_of(ga_api__arr__0), offset_of(ga_api__arr__0) + 2).v_int < (-2147483648)) // (2147483647 < loc(block` |
| bound-widened | assert | 1 | `assert (((t__0 != null) && ((t__0 == null) // (((t__0 == loc(block_of(t__0), offset_of(t__0))) && (0 <= offset_of(t__0))` |
| bound-widened | assert | 1 | `assert (loc(block_of(ga_api__arr__0), offset_of(ga_api__arr__0) + 2) == null) // (((loc(block_of(ga_api__arr__0), offset` |
| bound-widened | assert | 1 | `assert offset_of(loc(block_of(ga_api__arr__0), offset_of(ga_api__arr__0) + 2)) < len(block_of(loc(block_of(ga_api__arr__` |
| guard-true | assert | 1 | `assert forall k: Int :: { loc(block_of(t__0), k) } ((offset_of(t__0) <= k) && (k < (offset_of(t__0) + t__1))) ==> (loc(b` |
| guard-true | assert | 1 | `assert forall k: Int :: { loc(block_of(t__0), k) } ((offset_of(t__0) <= k) && (k < (offset_of(t__0) + t__1))) ==> acc(lo` |
| guard-true | assert | 1 | `assert forall k: Int :: { loc(block_of(t__0), k) } ((offset_of(t__0) <= k) && (k < (offset_of(t__0) + t__1))) ==> acc(lo` |
| guard-true | assert | 1 | `assert forall k: Int :: { loc(block_of(t__0), k) } ((offset_of(t__0) <= k) && (k < (offset_of(t__0) + t__1))) ==> loc(bl` |

## The reasons of the 18 new groups

- **V197, V199, V200, V203, V204 (record 0076 item 8's own rows; agreed by the advisor, `advisor-report-5.md`, follow-up, section 3): the
  callee's precondition refuses.** The declared-only callee requires `none < amt < write` for each passed amount (V199, V200), both cells'
  liveness together (V203, V204) and full permission to both cells (V197; this holds because both cells are of one field, `v_int`). A
  precondition is checked at the call and never assumed, so with a row dropped a failing state still ends in an error at the call: the
  rows give the category and the message, they do not carry the proof. This replaces the wording in `test-mutator-e-report-1.md`.
- The other 13: `test-mutator-e-report-1.md`.
