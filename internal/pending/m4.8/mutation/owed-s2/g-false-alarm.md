# fa.owed

42 valid mutants of 1 tests in 32 (class, row shape) groups (shape: the whole folded row; a bound class's group also holds the changed comparison); 28 groups of the covering classes are unkilled (no test of the set kills any mutant of the group): **14 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 14 are old (their shape occurs in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s1/base/vpr`: M4.8's list).
Strengthening classes (amount-raised, bound-moved, bound-strengthened, guard-true), whose kills cover nothing: 0 of their groups have a survivor, 0 explained and **0 unexplained**.
Not measured: 0 mutants have no verdict; **0 groups have none with one and are unexplained**.

A survivor is a mutant after which Silicon reports exactly the base's errors.

## Unkilled groups of the covering classes

| class | row | survived | tests | example (test, Viper line, C line) | example row | comparison |
|---|---|---|---|---|---|---|
| bound-widened | invariant | 2 | 1 | tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c V737 (tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c:59) | `invariant (((((((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__2 == v_p__0) ? 1 : 0) != 0) // (((v_q__2 == v_r__1) ? 1 : 0) != 0)) ? 1 : 0) != 0)) ? 1` | `0 <= N` |
| bound-widened | invariant | 2 | 1 | tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c V325 (tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c:32) | `invariant ((((((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__2 == v_p__0) ? 1 : 0) != 0) // (((v_q__2 == v_r__1) ? 1 : 0) != 0)) ? 1 : 0) != 0)) ? 1 ` | `0 <= N` |
| conjunct-dropped | assert | 2 | 1 | tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c V264 (tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c:32) | `assert ((((v_p__0 != null) ==> (loc(member(v_q__2, 0), 0) != loc(member(v_p__0, 0), 0))) && (((v_r__1 != null) && ((v_p__0 != null) ==> (loc(member(v_r__1, 0), 0) != loc(member(v_p__0, 0), 0)))) ==> (` |  |
| conjunct-dropped | invariant | 2 | 1 | tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c V325 (tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c:32) | `invariant ((((((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__2 == v_p__0) ? 1 : 0) != 0) // (((v_q__2 == v_r__1) ? 1 : 0) != 0)) ? 1 : 0) != 0)) ? 1 ` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c V264 (tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c:32) | `assert ((((v_p__0 != null) ==> (loc(member(v_q__2, 0), 0) != loc(member(v_p__0, 0), 0))) && (((v_r__1 != null) && ((v_p__0 != null) ==> (loc(member(v_r__1, 0), 0) != loc(member(v_p__0, 0), 0)))) ==> (` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c V266 (tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c:32) | `assert ((((v_p__0 != null) ==> (lvloc(block_of(v_q__2)) != lvloc(block_of(v_p__0)))) && (((v_r__1 != null) && ((v_p__0 != null) ==> (lvloc(block_of(v_r__1)) != lvloc(block_of(v_p__0))))) ==> (lvloc(bl` |  |
| bound-widened | invariant | 1 | 1 | tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c V324 (tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c:32) | `invariant (((((((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__2 == v_p__0) ? 1 : 0) != 0) // (((v_q__2 == v_r__1) ? 1 : 0) != 0)) ? 1 : 0) != 0)) ? 1` | `0 < 0` |
| bound-widened | invariant | 1 | 1 | tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c V736 (tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c:59) | `invariant ((((((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__2 == v_p__0) ? 1 : 0) != 0) // (((v_q__2 == v_r__1) ? 1 : 0) != 0)) ? 1 : 0) != 0)) ? 1 ` | `0 < 0` |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c V737 (tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c:59) | `invariant (((((((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__2 == v_p__0) ? 1 : 0) != 0) // (((v_q__2 == v_r__1) ? 1 : 0) != 0)) ? 1 : 0) != 0)) ? 1` |  |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c V324 (tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c:32) | `invariant (((((((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__2 == v_p__0) ? 1 : 0) != 0) // (((v_q__2 == v_r__1) ? 1 : 0) != 0)) ? 1 : 0) != 0)) ? 1` |  |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c V736 (tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c:59) | `invariant ((((((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__2 == v_p__0) ? 1 : 0) != 0) // (((v_q__2 == v_r__1) ? 1 : 0) != 0)) ? 1 : 0) != 0)) ? 1 ` |  |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c V325 (tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c:32) | `invariant ((((((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__2 == v_p__0) ? 1 : 0) != 0) // (((v_q__2 == v_r__1) ? 1 : 0) != 0)) ? 1 : 0) != 0)) ? 1 ` |  |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c V323 (tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c:32) | `invariant ((((((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__2 == v_p__0) ? 1 : 0) != 0) // (((v_q__2 == v_r__1) ? 1 : 0) != 0)) ? 1 : 0) != 0)) ? 1 ` |  |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c V735 (tests/memory/negative/heap_struct_array_member_moved_read_false_alarm.c:59) | `invariant (((((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__2 == v_p__0) ? 1 : 0) != 0) // (((v_q__2 == v_r__1) ? 1 : 0) != 0)) ? 1 : 0) != 0)) ? 1 :` |  |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| assert-dropped | assert | 2 | `assert false` |
| conjunct-dropped | assert | 2 | `assert ((v_q__2 == null) // (((v_q__2 == loc(block_of(v_q__2), offset_of(v_q__2))) && (0 <= offset_of(v_q__2))) && (offs` |
| assert-dropped | assert | 1 | `assert !((loc(member(v_q__2, 0), 0).v_int < (-2147483648)) // (2147483647 < loc(member(v_q__2, 0), 0).v_int))` |
| assert-dropped | assert | 1 | `assert ((v_q__2 == null) // (((v_q__2 == loc(block_of(v_q__2), offset_of(v_q__2))) && (0 <= offset_of(v_q__2))) && (offs` |
| assert-dropped | assert | 1 | `assert v_q__2 != null` |
| assert-dropped | assert | 1 | `assert forall k: Int :: { loc(member(v_q__2, 1), k) } ((0 <= k) && (k < 2)) ==> acc(loc(member(v_q__2, 1), k).d_int)` |
| assert-dropped | assert | 1 | `assert forall k: Int :: { loc(member(v_q__2, 1), k) } ((0 <= k) && (k < 2)) ==> acc(loc(member(v_q__2, 1), k).v_int)` |
| assert-dropped | assert | 1 | `assert loc(member(v_q__2, 0), 0).d_int` |
| assert-dropped | assert | 1 | `assert offset_of(v_q__2) < len(block_of(v_q__2))` |
| assert-dropped | assert | 1 | `assert perm(loc(member(v_q__2, 0), 0).d_int) == write` |
| assert-dropped | assert | 1 | `assert perm(loc(member(v_q__2, 0), 0).v_int) == write` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(v_q__2)).lv) > none` |
| bound-widened | assert | 1 | `assert ((v_q__2 == null) // (((v_q__2 == loc(block_of(v_q__2), offset_of(v_q__2))) && (0 <= offset_of(v_q__2))) && (offs` |
| bound-widened | assert | 1 | `assert offset_of(v_q__2) < len(block_of(v_q__2))` |
