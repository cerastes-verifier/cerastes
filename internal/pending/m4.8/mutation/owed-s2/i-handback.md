# cov.owed

24 valid mutants of 3 tests in 8 (class, row shape) groups (shape: the whole folded row; a bound class's group also holds the changed comparison); 6 groups of the covering classes are unkilled (no test of the set kills any mutant of the group): **4 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 2 are old (their shape occurs in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s1/base/vpr`: M4.8's list).
Strengthening classes (amount-raised, bound-moved, bound-strengthened, guard-true), whose kills cover nothing: 0 of their groups have a survivor, 0 explained and **0 unexplained**.
Not measured: 3 mutants have no verdict; **0 groups have none with one and are unexplained**.

A survivor is a mutant after which Silicon reports exactly the base's errors.

## Unkilled groups of the covering classes

| class | row | survived | tests | example (test, Viper line, C line) | example row | comparison |
|---|---|---|---|---|---|---|
| assert-dropped | assert | 3 | 3 | tests/memory/negative/heap_handback_kept_leak_wrong.c V49 (tests/memory/negative/heap_handback_kept_leak_wrong.c:15) | `assert (!(((p_keep__1 == 0) ? 1 : 0) != 0)) ==> (!((perm(p_p__0.v_int) != write) // (perm(p_p__0.d_int) != write)))` |  |
| assert-dropped | assert | 3 | 3 | tests/memory/negative/heap_handback_kept_leak_wrong.c V44 (tests/memory/negative/heap_handback_kept_leak_wrong.c:15) | `assert (!(((p_keep__1 == 0) ? 1 : 0) != 0)) ==> (!((perm(loc(block_of(p_p__0), (-1)).tok) != write) // (!loc(block_of(p_p__0), (-1)).tok)))` |  |
| assert-dropped | assert | 3 | 3 | tests/memory/negative/heap_handback_kept_leak_wrong.c V45 (tests/memory/negative/heap_handback_kept_leak_wrong.c:15) | `assert (!(((p_keep__1 == 0) ? 1 : 0) != 0)) ==> (offset_of(p_p__0) == 0)` |  |
| assert-dropped | assert | 3 | 3 | tests/memory/negative/heap_handback_kept_leak_wrong.c V47 (tests/memory/negative/heap_handback_kept_leak_wrong.c:15) | `assert (!(((p_keep__1 == 0) ? 1 : 0) != 0)) ==> (perm(lvloc(block_of(p_p__0)).lv) == write)` |  |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| assert-dropped | assert | 3 | `assert (!(((p_keep__1 == 0) ? 1 : 0) != 0)) ==> (p_p__0 != null)` |
| assert-dropped | assert | 3 | `assert (!(((p_keep__1 == 0) ? 1 : 0) != 0)) ==> p_p__0.d_int` |
