# owed

69 valid mutants of 12 tests in 35 (class, row shape) groups (shape: the whole folded row); 20 groups are unkilled (no test of the set kills any mutant of the group): **0 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 20 are old (their shape occurs in `build/m4.5f3/s5/base/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

No new unkilled group is owed.

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| bound-widened | assert | 6 | `assert (((p_x__0 < p_lo__1) ? 1 : 0) != 0) // ((((((((-2147483648) <= p_x__0) && (p_x__0 <= 2147483647)) && (((-21474836` |
| assert-dropped | assert | 2 | `assert v_s__0 != null` |
| assert-dropped | assert | 2 | `assert perm(P_stack__3(v_s__0)) > none` |
| assert-dropped | assert | 2 | `assert perm(P_stack__3(v_s__0)) >= write` |
| assert-dropped | assert | 2 | `assert perm(lvloc(block_of(v_s__0)).lv) == write` |
| bound-widened | assert | 2 | `assert !((2 < 0) // (sq_len(hva_f_third__0__pf_tbl__1_pre()) <= 2))` |
| bound-widened | assert | 2 | `assert (((p_i__1 <= sq_len(p_s__0)) ? 1 : 0) != 0) ==> (!((p_i__1 < 0) // (sq_len(p_s__0) <= p_i__1)))` |
| bound-widened | invariant | 2 | `invariant (((((((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((sq_len(v_p` |
| bound-widened | invariant | 2 | `invariant (((((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((sq_len(v_pre` |
| conjunct-dropped | assert | 2 | `assert ((v_s__0 == null) // (((v_s__0 == loc(block_of(v_s__0), offset_of(v_s__0))) && (0 <= offset_of(v_s__0))) && (offs` |
| assert-dropped | assert | 1 | `assert ((v_s__0 == null) // (((v_s__0 == loc(block_of(v_s__0), offset_of(v_s__0))) && (0 <= offset_of(v_s__0))) && (offs` |
| assert-dropped | assert | 1 | `assert (v_s__0 != null) ==> (perm(lvloc(block_of(v_s__0)).lv) > none)` |
| assert-dropped | assert | 1 | `assert sq_in(sq_cat(sq_one(20), sq_cat(sq_one(10), sq_empty())), (-2147483648), 2147483647)` |
| bound-widened | assert | 1 | `assert !((sq_len(p_s__0) < 0) // (18446744073709551615 < sq_len(p_s__0)))` |
| clause-dropped | invariant | 1 | `invariant (((((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((sq_len(v_pre` |
| clause-dropped | invariant | 1 | `invariant ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (!((v_i__3 < 0) /` |
| guard-true | assert | 1 | `assert (((p_i__1 <= sq_len(p_s__0)) ? 1 : 0) != 0) ==> (!((p_i__1 < 0) // (sq_len(p_s__0) <= p_i__1)))` |
| guard-true | assert | 1 | `assert (v_s__0 != null) ==> (perm(lvloc(block_of(v_s__0)).lv) > none)` |
| guard-true | invariant | 1 | `invariant (((((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((sq_len(v_pre` |
| guard-true | invariant | 1 | `invariant ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (!((v_i__3 < 0) /` |
