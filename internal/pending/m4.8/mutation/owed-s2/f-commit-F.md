# owed

89 valid mutants of 5 tests in 41 (class, row shape) groups (shape: the whole folded row; a bound class's group also holds the changed comparison); 29 groups of the covering classes are unkilled (no test of the set kills any mutant of the group): **9 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 20 are old (their shape occurs in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s1/base/vpr`: M4.8's list).
Strengthening classes (amount-raised, bound-moved, bound-strengthened, guard-true), whose kills cover nothing: 0 of their groups have a survivor, 0 explained and **0 unexplained**.
Not measured: 0 mutants have no verdict; **0 groups have none with one and are unexplained**.

A survivor is a mutant after which Silicon reports exactly the base's errors.

## Unkilled groups of the covering classes

| class | row | survived | tests | example (test, Viper line, C line) | example row | comparison |
|---|---|---|---|---|---|---|
| bound-widened | invariant | 4 | 1 | tests/memory/negative/heap_struct_array_member_inv_read_wrong.c V164 (tests/memory/negative/heap_struct_array_member_inv_read_wrong.c:27) | `invariant (((((((((((0 <= v_i__2) ? 1 : 0) != 0) && (((v_i__2 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_q__1 == loc(member(v_p__0, 0), 0)) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((loc(block_of(v_q__` | `0 <= N` |
| clause-dropped | invariant | 3 | 1 | tests/memory/negative/heap_struct_array_member_inv_read_wrong.c V162 (tests/memory/negative/heap_struct_array_member_inv_read_wrong.c:27) | `invariant ((((((0 <= v_i__2) ? 1 : 0) != 0) && (((v_i__2 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (!((0 < 0) // (len(member(v_p__0, 0)) < 0)))` |  |
| bound-widened | invariant | 2 | 1 | tests/memory/negative/heap_struct_array_member_inv_read_wrong.c V361 (tests/memory/negative/heap_struct_array_member_inv_read_wrong.c:47) | `invariant (((((((((((0 <= v_i__2) ? 1 : 0) != 0) && (((v_i__2 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_q__1 == loc(member(v_p__0, 0), 0)) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((loc(block_of(v_q__` | `0 <= N` |
| bound-widened | invariant | 2 | 1 | tests/memory/negative/heap_struct_array_member_inv_read_false_alarm.c V124 (tests/memory/negative/heap_struct_array_member_inv_read_false_alarm.c:23) | `invariant ((((((((0 <= v_i__1) ? 1 : 0) != 0) && (((v_i__1 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((loc(member(v_p__0, 0), 0) == loc(member(v_p__0, 1), 0)) && (kv_h0_m1__0 > none)) ? loc(member(v` | `0 <= N` |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/ptr_local_loop_reassigned_array_wrong.c V97 (tests/memory/negative/ptr_local_loop_reassigned_array_wrong.c:20) | `assert ((loc(block_of(v_pk__1), offset_of(v_pk__1) + (v_i__2 + 1)).v_int > 0) ? 1 : 0) != 0` |  |
| bound-widened | invariant | 1 | 1 | tests/memory/negative/heap_struct_array_member_inv_read_false_alarm.c V123 (tests/memory/negative/heap_struct_array_member_inv_read_false_alarm.c:23) | `invariant (((((((0 <= v_i__1) ? 1 : 0) != 0) && (((v_i__1 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (!((0 < 0) // (4 <= 0)))) ==> (((loc(member(v_p__0, 0), 0) == loc(member(v_p__0, 1), 0)) && (kd_h0_m1_` | `0 < 0` |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/heap_struct_array_member_inv_read_wrong.c V361 (tests/memory/negative/heap_struct_array_member_inv_read_wrong.c:47) | `invariant (((((((((((0 <= v_i__2) ? 1 : 0) != 0) && (((v_i__2 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_q__1 == loc(member(v_p__0, 0), 0)) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((loc(block_of(v_q__` |  |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/heap_struct_array_member_inv_read_false_alarm.c V124 (tests/memory/negative/heap_struct_array_member_inv_read_false_alarm.c:23) | `invariant ((((((((0 <= v_i__1) ? 1 : 0) != 0) && (((v_i__1 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((loc(member(v_p__0, 0), 0) == loc(member(v_p__0, 1), 0)) && (kv_h0_m1__0 > none)) ? loc(member(v` |  |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/heap_struct_array_member_inv_read_false_alarm.c V123 (tests/memory/negative/heap_struct_array_member_inv_read_false_alarm.c:23) | `invariant (((((((0 <= v_i__1) ? 1 : 0) != 0) && (((v_i__1 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (!((0 < 0) // (4 <= 0)))) ==> (((loc(member(v_p__0, 0), 0) == loc(member(v_p__0, 1), 0)) && (kd_h0_m1_` |  |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| assert-dropped | assert | 6 | `assert v_pk__1 != null` |
| exhale-dropped | exhale | 4 | `exhale ((acc(loc(member(v_t__1, 0), 0).v_int) && acc(loc(member(v_t__1, 0), 0).d_int)) && (acc(loc(member(v_t__1, 1), 0)` |
| exhale-dropped | exhale | 4 | `exhale acc(lvloc(block_of(v_a__0)).lv)` |
| exhale-dropped | exhale | 4 | `exhale forall k: Int :: { loc(block_of(v_a__0), k) } ((0 <= k) && (k < 3)) ==> acc(loc(block_of(v_a__0), k).d_int)` |
| exhale-dropped | exhale | 4 | `exhale forall k: Int :: { loc(block_of(v_a__0), k) } ((0 <= k) && (k < 3)) ==> acc(loc(block_of(v_a__0), k).v_int)` |
| assert-dropped | assert | 3 | `assert (v_pk__1 != null) ==> (perm(lvloc(block_of(v_pk__1)).lv) > none)` |
| assert-dropped | assert | 3 | `assert v_pk__1.d_int` |
| assert-dropped | assert | 2 | `assert !((p_p__0.v_int < (-2147483648)) // (2147483647 < p_p__0.v_int))` |
| assert-dropped | assert | 2 | `assert loc(block_of(v_pk__1), offset_of(v_pk__1) + 3).d_int` |
| assert-dropped | assert | 2 | `assert perm(p_p__0.d_int) >= (amt_0 + ((p_p__0 == p_q__1) ? amt_1 : none))` |
| assert-dropped | assert | 2 | `assert perm(p_p__0.v_int) >= (amt_0 + ((p_p__0 == p_q__1) ? amt_1 : none))` |
| assert-dropped | assert | 2 | `assert perm(lvloc(block_of(p_p__0)).lv) >= (amt_0 + ((lvloc(block_of(p_p__0)) == lvloc(block_of(p_q__1))) ? amt_1 : none` |
| assert-dropped | assert | 1 | `assert !(((v_i__2 + 1) < (-2147483648)) // (2147483647 < (v_i__2 + 1)))` |
| assert-dropped | assert | 1 | `assert ((loc(block_of(v_pk__1), offset_of(v_pk__1) + 3).v_int == loc(block_of(v_p__0), offset_of(v_p__0) + 0).v_int) ? 1` |
| assert-dropped | assert | 1 | `assert loc(block_of(v_pk__1), offset_of(v_pk__1) + (v_i__2 + 1)).d_int` |
| assert-dropped | assert | 1 | `assert loc(member(v_t__1, 0), 0).d_int` |
| assert-dropped | assert | 1 | `assert perm(v_pk__1.v_int) > none` |
| assert-dropped | assert | 1 | `assert perm(loc(block_of(v_pk__1), offset_of(v_pk__1) + (v_i__2 + 1)).v_int) > none` |
| assert-dropped | assert | 1 | `assert perm(loc(member(v_t__1, 0), 0).v_int) > none` |
| clause-dropped | invariant | 1 | `invariant ((((((0 <= v_i__1) ? 1 : 0) != 0) && (((v_i__1 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (!((0 < 0) // (4 <= 0)` |
