# wa.owed

144 valid mutants of 1 tests in 29 (class, row shape) groups (shape: the whole folded row; a bound class's group also holds the changed comparison); 27 groups of the covering classes are unkilled (no test of the set kills any mutant of the group): **6 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 21 are old (their shape occurs in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s1/base/vpr`: M4.8's list).
Strengthening classes (amount-raised, bound-moved, bound-strengthened, guard-true), whose kills cover nothing: 0 of their groups have a survivor, 0 explained and **0 unexplained**.
Not measured: 0 mutants have no verdict; **0 groups have none with one and are unexplained**.

A survivor is a mutant after which Silicon reports exactly the base's errors.

## Unkilled groups of the covering classes

| class | row | survived | tests | example (test, Viper line, C line) | example row | comparison |
|---|---|---|---|---|---|---|
| assert-dropped | assert | 6 | 1 | tests/memory/negative/loop_written_moved_atom_array_read_wrong.c V163 (tests/memory/negative/loop_written_moved_atom_array_read_wrong.c:22) | `assert (((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__0) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__3 == v_x__1) ? 1 : 0) != 0) // (((v_q__3 == v_y__2) ? 1 : 0) != 0)) ? 1 : 0) != 0)) ?` |  |
| bound-widened | assert | 6 | 1 | tests/memory/negative/loop_written_moved_atom_array_read_wrong.c V163 (tests/memory/negative/loop_written_moved_atom_array_read_wrong.c:22) | `assert (((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__0) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__3 == v_x__1) ? 1 : 0) != 0) // (((v_q__3 == v_y__2) ? 1 : 0) != 0)) ? 1 : 0) != 0)) ?` | `0 < 0` |
| bound-widened | invariant | 6 | 1 | tests/memory/negative/loop_written_moved_atom_array_read_wrong.c V202 (tests/memory/negative/loop_written_moved_atom_array_read_wrong.c:22) | `invariant ((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__0) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__3 == v_x__1) ? 1 : 0) != 0) // (((v_q__3 == v_y__2) ? 1 : 0) != 0)) ? 1 : 0) != 0))` | `0 <= N` |
| bound-widened | invariant | 3 | 1 | tests/memory/negative/loop_written_moved_atom_array_read_wrong.c V201 (tests/memory/negative/loop_written_moved_atom_array_read_wrong.c:22) | `invariant (((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__0) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__3 == v_x__1) ? 1 : 0) != 0) // (((v_q__3 == v_y__2) ? 1 : 0) != 0)) ? 1 : 0) != 0)` | `0 < 0` |
| clause-dropped | invariant | 3 | 1 | tests/memory/negative/loop_written_moved_atom_array_read_wrong.c V201 (tests/memory/negative/loop_written_moved_atom_array_read_wrong.c:22) | `invariant (((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__0) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__3 == v_x__1) ? 1 : 0) != 0) // (((v_q__3 == v_y__2) ? 1 : 0) != 0)) ? 1 : 0) != 0)` |  |
| clause-dropped | invariant | 3 | 1 | tests/memory/negative/loop_written_moved_atom_array_read_wrong.c V200 (tests/memory/negative/loop_written_moved_atom_array_read_wrong.c:22) | `invariant ((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__0) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_q__3 == v_x__1) ? 1 : 0) != 0) // (((v_q__3 == v_y__2) ? 1 : 0) != 0)) ? 1 : 0) != 0))` |  |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| exhale-dropped | exhale | 12 | `exhale acc(loc(member(v_y__2, 0), 0).v_int) && acc(loc(member(v_y__2, 0), 0).d_int)` |
| exhale-dropped | exhale | 12 | `exhale acc(lvloc(block_of(v_y__2)).lv)` |
| exhale-dropped | exhale | 12 | `exhale forall k: Int :: { loc(block_of(t__9), k) } ((0 <= k) && (k < 2)) ==> acc(loc(block_of(t__9), k).d_int)` |
| exhale-dropped | exhale | 12 | `exhale forall k: Int :: { loc(block_of(t__9), k) } ((0 <= k) && (k < 2)) ==> acc(loc(block_of(t__9), k).v_int)` |
| assert-dropped | assert | 6 | `assert false` |
| conjunct-dropped | assert | 6 | `assert ((v_q__3 == null) // (((v_q__3 == loc(block_of(v_q__3), offset_of(v_q__3))) && (0 <= offset_of(v_q__3))) && (offs` |
| conjunct-dropped | assert | 6 | `assert ((loc(member(v_q__3, 0), 0) != loc(member(v_x__1, 0), 0)) && (loc(member(v_q__3, 0), 0) != loc(member(v_y__2, 0),` |
| assert-dropped | assert | 3 | `assert !((loc(member(v_q__3, 0), 0).v_int < (-2147483648)) // (2147483647 < loc(member(v_q__3, 0), 0).v_int))` |
| assert-dropped | assert | 3 | `assert ((v_q__3 == null) // (((v_q__3 == loc(block_of(v_q__3), offset_of(v_q__3))) && (0 <= offset_of(v_q__3))) && (offs` |
| assert-dropped | assert | 3 | `assert ((loc(member(v_q__3, 0), 0) != loc(member(v_x__1, 0), 0)) && (loc(member(v_q__3, 0), 0) != loc(member(v_y__2, 0),` |
| assert-dropped | assert | 3 | `assert ((lvloc(block_of(v_q__3)) != lvloc(block_of(v_x__1))) && (lvloc(block_of(v_q__3)) != lvloc(block_of(v_y__2)))) ==` |
| assert-dropped | assert | 3 | `assert v_q__3 != null` |
| assert-dropped | assert | 3 | `assert forall k: Int :: { loc(member(v_q__3, 1), k) } ((0 <= k) && (k < 2)) ==> acc(loc(member(v_q__3, 1), k).d_int)` |
| assert-dropped | assert | 3 | `assert forall k: Int :: { loc(member(v_q__3, 1), k) } ((0 <= k) && (k < 2)) ==> acc(loc(member(v_q__3, 1), k).v_int)` |
| assert-dropped | assert | 3 | `assert loc(member(v_q__3, 0), 0).d_int` |
| assert-dropped | assert | 3 | `assert offset_of(v_q__3) < len(block_of(v_q__3))` |
| assert-dropped | assert | 3 | `assert perm(loc(member(v_q__3, 0), 0).d_int) == write` |
| assert-dropped | assert | 3 | `assert perm(loc(member(v_q__3, 0), 0).v_int) == write` |
| assert-dropped | assert | 3 | `assert perm(lvloc(block_of(v_q__3)).lv) > none` |
| bound-widened | assert | 3 | `assert ((v_q__3 == null) // (((v_q__3 == loc(block_of(v_q__3), offset_of(v_q__3))) && (0 <= offset_of(v_q__3))) && (offs` |
| bound-widened | assert | 3 | `assert offset_of(v_q__3) < len(block_of(v_q__3))` |
