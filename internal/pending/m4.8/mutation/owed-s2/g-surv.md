# surv.owed

72 valid mutants of 5 tests in 21 (class, row shape) groups (shape: the whole folded row; a bound class's group also holds the changed comparison); 11 groups of the covering classes are unkilled (no test of the set kills any mutant of the group): **1 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 10 are old (their shape occurs in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s1/base/vpr`: M4.8's list).
Strengthening classes (amount-raised, bound-moved, bound-strengthened, guard-true), whose kills cover nothing: 0 of their groups have a survivor, 0 explained and **0 unexplained**.
Not measured: 0 mutants have no verdict; **0 groups have none with one and are unexplained**.

A survivor is a mutant after which Silicon reports exactly the base's errors.

## Unkilled groups of the covering classes

| class | row | survived | tests | example (test, Viper line, C line) | example row | comparison |
|---|---|---|---|---|---|---|
| clause-dropped | invariant | 5 | 2 | tests/memory/negative/heap_struct_array_member_inv_read_bound_wrong.c V155 (tests/memory/negative/heap_struct_array_member_inv_read_bound_wrong.c:24) | `invariant ((((((0 <= v_i__2) ? 1 : 0) != 0) && (((v_i__2 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (!((0 < 0) // (len(member(v_p__0, 0)) < 0)))` |  |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| exhale-dropped | exhale | 6 | `exhale acc(lvloc(block_of(v_a__0)).lv)` |
| exhale-dropped | exhale | 6 | `exhale forall k: Int :: { loc(block_of(v_a__0), k) } ((0 <= k) && (k < 3)) ==> acc(loc(block_of(v_a__0), k).d_int)` |
| exhale-dropped | exhale | 6 | `exhale forall k: Int :: { loc(block_of(v_a__0), k) } ((0 <= k) && (k < 3)) ==> acc(loc(block_of(v_a__0), k).v_int)` |
| assert-dropped | assert | 3 | `assert v_pk__1 != null` |
| assert-dropped | assert | 2 | `assert !(((v_i__2 + 1) < (-2147483648)) // (2147483647 < (v_i__2 + 1)))` |
| assert-dropped | assert | 2 | `assert (v_pk__1 != null) ==> (perm(lvloc(block_of(v_pk__1)).lv) > none)` |
| assert-dropped | assert | 2 | `assert loc(block_of(v_pk__1), offset_of(v_pk__1) + (v_i__2 + 1)).d_int` |
| assert-dropped | assert | 2 | `assert perm(loc(block_of(v_pk__1), offset_of(v_pk__1) + (v_i__2 + 1)).v_int) > none` |
| assert-dropped | assert | 1 | `assert v_pk__1.d_int` |
| assert-dropped | assert | 1 | `assert perm(v_pk__1.v_int) > none` |
