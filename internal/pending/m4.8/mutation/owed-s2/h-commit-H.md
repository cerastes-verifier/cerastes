# owed

45 valid mutants of 11 tests in 31 (class, row shape) groups (shape: the whole folded row; a bound class's group also holds the changed comparison); 21 groups of the covering classes are unkilled (no test of the set kills any mutant of the group): **6 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 15 are old (their shape occurs in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s1/base/vpr`: M4.8's list).
Strengthening classes (amount-raised, bound-moved, bound-strengthened, guard-true), whose kills cover nothing: 0 of their groups have a survivor, 0 explained and **0 unexplained**.
Not measured: 4 mutants have no verdict; **0 groups have none with one and are unexplained**.

A survivor is a mutant after which Silicon reports exactly the base's errors.

## Unkilled groups of the covering classes

| class | row | survived | tests | example (test, Viper line, C line) | example row | comparison |
|---|---|---|---|---|---|---|
| clause-dropped | invariant | 2 | 2 | tests/memory/negative/cell_loop_later_clause_overflow_wrong.c V99 (tests/memory/negative/cell_loop_later_clause_overflow_wrong.c:21) | `invariant (((v_n__0 + 2147483600) > 0) ? 1 : 0) != 0` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/heap_handback_kept_leak_wrong.c V49 (tests/memory/negative/heap_handback_kept_leak_wrong.c:15) | `assert (!(((p_keep__1 == 0) ? 1 : 0) != 0)) ==> (!((perm(p_p__0.v_int) != write) // (perm(p_p__0.d_int) != write)))` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/heap_handback_kept_leak_wrong.c V44 (tests/memory/negative/heap_handback_kept_leak_wrong.c:15) | `assert (!(((p_keep__1 == 0) ? 1 : 0) != 0)) ==> (!((perm(loc(block_of(p_p__0), (-1)).tok) != write) // (!loc(block_of(p_p__0), (-1)).tok)))` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/heap_handback_kept_leak_wrong.c V45 (tests/memory/negative/heap_handback_kept_leak_wrong.c:15) | `assert (!(((p_keep__1 == 0) ? 1 : 0) != 0)) ==> (offset_of(p_p__0) == 0)` |  |
| assert-dropped | assert | 1 | 1 | tests/memory/negative/heap_handback_kept_leak_wrong.c V47 (tests/memory/negative/heap_handback_kept_leak_wrong.c:15) | `assert (!(((p_keep__1 == 0) ? 1 : 0) != 0)) ==> (perm(lvloc(block_of(p_p__0)).lv) == write)` |  |
| conjunct-dropped | assert | 1 | 1 | tests/memory/negative/heap_handback_kept_leak_wrong.c V53 (tests/memory/negative/heap_handback_kept_leak_wrong.c:15) | `assert forperm t: Ref [t.tok] :: (!(((p_keep__1 == 0) ? 1 : 0) != 0)) && ((offset_of(p_p__0) == 0) && (t == loc(block_of(p_p__0), (-1))))` |  |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| assert-dropped | assert | 11 | `assert false` |
| assert-dropped | assert | 2 | `assert (p_a__0 != null) ==> (perm(lvloc(block_of(p_a__0)).lv) == write)` |
| conjunct-dropped | assert | 2 | `assert ((p_a__0 != p_b__1) // (p_a__0 == null)) && (perm(P_nodes__1(p_b__1)) >= ((p_a__0 == p_b__1) ? (2 * write) : writ` |
| assert-dropped | assert | 1 | `assert !((1 == (-2147483648)) && (v_d__2 == (-1)))` |
| assert-dropped | assert | 1 | `assert (!(((p_keep__1 == 0) ? 1 : 0) != 0)) ==> (p_p__0 != null)` |
| assert-dropped | assert | 1 | `assert (!(((p_keep__1 == 0) ? 1 : 0) != 0)) ==> p_p__0.d_int` |
| assert-dropped | assert | 1 | `assert ((p_a__0 != p_b__1) // (p_a__0 == null)) && (perm(P_nodes__1(p_b__1)) >= ((p_a__0 == p_b__1) ? (2 * write) : writ` |
| assert-dropped | assert | 1 | `assert (p_pp__0 != null) ==> (!((perm(p_pp__0.v_ptr_int) < kv_p_pp__0__0) // (perm(p_pp__0.d_ptr_int) < kd_p_pp__0__0)))` |
| assert-dropped | assert | 1 | `assert (p_pp__0 != null) ==> (!(perm(lvloc(block_of(p_pp__0)).lv) < kl_p_pp__0__0))` |
| assert-dropped | assert | 1 | `assert loc(member(v_n__0, 1), 0).d_int` |
| assert-dropped | assert | 1 | `assert perm(P_nodes__1(p_a__0)) >= write` |
| assert-dropped | assert | 1 | `assert perm(loc(member(v_n__0, 1), 0).v_int) > none` |
| conjunct-dropped | assert | 1 | `assert forperm t: Ref [t.tok] :: (held_GB_g__0 && (offset_of(loc(GB_g__0(), 0).v_ptr_int) == 0)) && (t == loc(block_of(l` |
| conjunct-dropped | assert | 1 | `assert forperm t: Ref [t.tok] :: (exm_0 && (offset_of(loc(member(loc(GB_g__0(), 0), 0), 0).v_ptr_int) == 0)) && (t == lo` |
| conjunct-dropped | assert | 1 | `assert forperm t: Ref [t.tok] :: t__6 && (t == loc(block_of(t__5), (-1)))` |
