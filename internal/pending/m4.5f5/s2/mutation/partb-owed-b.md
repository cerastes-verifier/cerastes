# owed-b

143 valid mutants of 25 tests in 14 (class, row shape) groups (shape: the whole folded row); 11 groups are unkilled (no test of the set kills any mutant of the group): **1 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 10 are old (their shape occurs in `build/m4.5f5/s2/base/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

| class | row | survived | tests | example (test, Viper line, C line) | example row |
|---|---|---|---|---|---|
| conjunct-dropped | assert | 2 | 1 | tests/memory/negative/own_tree_rec_dispose_unheld.c V202 (tests/memory/negative/own_tree_rec_dispose_unheld.c:29) | `assert (true && (((v_q__1 != null) ? 1 : 0) != 0)) && (((v_q__1 != v_q__1) ? 1 : 0) != 0)` |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| conjunct-dropped | assert | 38 | `assert ((v_t_x2d_x3eleft__1 == null) // (((v_t_x2d_x3eleft__1 == loc(block_of(v_t_x2d_x3eleft__1), offset_of(v_t_x2d_x3e` |
| bound-widened | assert | 6 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| conjunct-dropped | assert | 6 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| bound-widened | assert | 4 | `assert ((v_n__0 == null) // (((v_n__0 == loc(block_of(v_n__0), offset_of(v_n__0))) && (0 <= offset_of(v_n__0))) && (offs` |
| bound-widened | assert | 4 | `assert ((null == null) // (((null == loc(block_of(null), offset_of(null))) && (0 <= offset_of(null))) && (offset_of(null` |
| bound-widened | assert | 4 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| bound-widened | assert | 4 | `assert (v_tree_clear_x28_x2e_x2e_x2e_x29__2 != null) ==> (!((!(perm(lvloc(block_of(v_tree_clear_x28_x2e_x2e_x2e_x29__2))` |
| conjunct-dropped | assert | 4 | `assert ((v_n__0 == null) // (((v_n__0 == loc(block_of(v_n__0), offset_of(v_n__0))) && (0 <= offset_of(v_n__0))) && (offs` |
| conjunct-dropped | assert | 4 | `assert ((null == null) // (((null == loc(block_of(null), offset_of(null))) && (0 <= offset_of(null))) && (offset_of(null` |
| conjunct-dropped | assert | 4 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
