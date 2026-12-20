# owed

608 valid mutants of 12 tests in 113 (class, row shape) groups (shape: the whole folded row); 82 groups are unkilled (no test of the set kills any mutant of the group): **2 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 80 are old (their shape occurs in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/base/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

| class | row | survived | tests | example (test, Viper line, C line) | example row |
|---|---|---|---|---|---|
| exhale-dropped | exhale | 3 | 3 | tests/vlibc/negative/string_subobject_element_memset.c V311 | `exhale forall k: Int, j: Int :: { loc(member(loc(block_of(v_v__0), k), 1), j) } (((0 <= k) && (k < 2)) && ((0 <= j) && (j < 3))) ==> acc(loc(member(loc(block_of(v_v__0), k), 1), j).d_schar)` |
| exhale-dropped | exhale | 3 | 3 | tests/vlibc/negative/string_subobject_element_memset.c V310 | `exhale forall k: Int, j: Int :: { loc(member(loc(block_of(v_v__0), k), 1), j) } (((0 <= k) && (k < 2)) && ((0 <= j) && (j < 3))) ==> acc(loc(member(loc(block_of(v_v__0), k), 1), j).v_schar)` |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| bound-widened | assert | 39 | `assert forall k: Int :: { loc(block_of(t__8), k) } ((offset_of(t__8) <= k) && (k < (offset_of(t__8) + t__9))) ==> (loc(b` |
| conjunct-dropped | assert | 26 | `assert (((t__8 != null) && ((t__8 == null) // (((t__8 == loc(block_of(t__8), offset_of(t__8))) && (0 <= offset_of(t__8))` |
| bound-widened | assert | 21 | `assert forall k: Int :: { loc(block_of(t__8), k) } ((offset_of(t__8) <= k) && (k < (offset_of(t__8) + t__9))) ==> acc(lo` |
| bound-widened | assert | 21 | `assert forall k: Int :: { loc(block_of(t__8), k) } ((offset_of(t__8) <= k) && (k < (offset_of(t__8) + t__9))) ==> acc(lo` |
| bound-widened | assert | 18 | `assert forall k: Int :: { loc(block_of(t__1), k) } ((offset_of(t__1) <= k) && (k < (offset_of(t__1) + t__2))) ==> acc(lo` |
| bound-widened | assert | 18 | `assert forall k: Int :: { loc(block_of(t__1), k) } ((offset_of(t__1) <= k) && (k < (offset_of(t__1) + t__2))) ==> acc(lo` |
| assert-dropped | assert | 13 | `assert (((t__8 != null) && ((t__8 == null) // (((t__8 == loc(block_of(t__8), offset_of(t__8))) && (0 <= offset_of(t__8))` |
| assert-dropped | assert | 13 | `assert t__10 < write` |
| assert-dropped | assert | 13 | `assert forall k: Int :: { loc(block_of(t__8), k) } ((offset_of(t__8) <= k) && (k < (offset_of(t__8) + t__9))) ==> (loc(b` |
| assert-dropped | assert | 13 | `assert none < t__10` |
| assert-dropped | assert | 13 | `assert perm(lvloc(block_of(t__8)).lv) > none` |
| bound-widened | assert | 13 | `assert (((t__8 != null) && ((t__8 == null) // (((t__8 == loc(block_of(t__8), offset_of(t__8))) && (0 <= offset_of(t__8))` |
| guard-true | assert | 13 | `assert forall k: Int :: { loc(block_of(t__8), k) } ((offset_of(t__8) <= k) && (k < (offset_of(t__8) + t__9))) ==> (loc(b` |
| assert-dropped | assert | 12 | `assert perm(lvloc(block_of(t__1)).lv) >= (t__5 + ((lvloc(block_of(t__1)) == lvloc(block_of(t__3))) ? t__7 : none))` |
| bound-widened | assert | 12 | `assert ((((v_i__1 <= sl_s__0) ? 1 : 0) != 0) && (forall q0: Int :: { loc(block_of(v_s__0), q0) } ((0 <= (q0 - offset_of(` |
| assert-dropped | assert | 11 | `assert (t__11 != null) ==> (perm(lvloc(block_of(t__11)).lv) > none)` |
| guard-true | assert | 11 | `assert (t__11 != null) ==> (perm(lvloc(block_of(t__11)).lv) > none)` |
| exhale-dropped | exhale | 9 | `exhale acc(lvloc(block_of(v_v__0)).lv)` |
| assert-dropped | assert | 7 | `assert forall k: Int :: { loc(block_of(t__8), k) } ((offset_of(t__8) <= k) && (k < (offset_of(t__8) + t__9))) ==> acc(lo` |
| assert-dropped | assert | 7 | `assert forall k: Int :: { loc(block_of(t__8), k) } ((offset_of(t__8) <= k) && (k < (offset_of(t__8) + t__9))) ==> acc(lo` |
| exhale-dropped | exhale | 7 | `exhale forall k: Int :: { loc(block_of(t__9), k) } ((0 <= k) && (k < 4)) ==> acc(loc(block_of(t__9), k).d_schar)` |
| exhale-dropped | exhale | 7 | `exhale forall k: Int :: { loc(block_of(t__9), k) } ((0 <= k) && (k < 4)) ==> acc(loc(block_of(t__9), k).v_schar)` |
| guard-true | assert | 7 | `assert forall k: Int :: { loc(block_of(t__8), k) } ((offset_of(t__8) <= k) && (k < (offset_of(t__8) + t__9))) ==> acc(lo` |
| guard-true | assert | 7 | `assert forall k: Int :: { loc(block_of(t__8), k) } ((offset_of(t__8) <= k) && (k < (offset_of(t__8) + t__9))) ==> acc(lo` |
| amount-raised | assert | 6 | `assert forall k: Int :: { loc(block_of(t__1), k) } ((offset_of(t__1) <= k) && (k < (offset_of(t__1) + t__2))) ==> acc(lo` |
| amount-raised | assert | 6 | `assert forall k: Int :: { loc(block_of(t__1), k) } ((offset_of(t__1) <= k) && (k < (offset_of(t__1) + t__2))) ==> acc(lo` |
| assert-dropped | assert | 6 | `assert !((t__2 > 0) && ((perm(loc(block_of(t__1), offset_of(t__1)).v_schar) == none) // (perm(loc(block_of(t__1), offset` |
| assert-dropped | assert | 6 | `assert forall k: Int :: { loc(block_of(t__1), k) } ((offset_of(t__1) <= k) && (k < (offset_of(t__1) + t__2))) ==> acc(lo` |
| assert-dropped | assert | 6 | `assert forall k: Int :: { loc(block_of(t__1), k) } ((offset_of(t__1) <= k) && (k < (offset_of(t__1) + t__2))) ==> acc(lo` |
| assert-dropped | assert | 6 | `assert forall k: Int :: { loc(block_of(t__1), k) } ((offset_of(t__1) <= k) && (k < (offset_of(t__1) + t__2))) ==> loc(bl` |
| bound-widened | assert | 6 | `assert (((v_i__1 <= sl_s__0) ? 1 : 0) != 0) ==> (forall q0: Int :: { loc(block_of(v_s__0), q0) } (((0 <= (q0 - offset_of` |
| guard-true | assert | 6 | `assert forall k: Int :: { loc(block_of(t__1), k) } ((offset_of(t__1) <= k) && (k < (offset_of(t__1) + t__2))) ==> acc(lo` |
| guard-true | assert | 6 | `assert forall k: Int :: { loc(block_of(t__1), k) } ((offset_of(t__1) <= k) && (k < (offset_of(t__1) + t__2))) ==> acc(lo` |
| bound-widened | assert | 5 | `assert !(((((block_of(t__1) == block_of(t__3)) && (0 < t__2)) && (0 < t__4)) && (offset_of(t__1) < (offset_of(t__3) + t_` |
| assert-dropped | assert | 4 | `assert !(((offset_of(v_src__1) + 0) < 0) // (len(block_of(v_src__1)) < (offset_of(v_src__1) + 0)))` |
| assert-dropped | assert | 4 | `assert ((((v_i__1 <= sl_s__0) ? 1 : 0) != 0) && (forall q0: Int :: { loc(block_of(v_s__0), q0) } ((0 <= (q0 - offset_of(` |
| assert-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(t__1), k) } ((offset_of(t__1) <= k) && (k < (offset_of(t__1) + t__0))) ==> (loc(b` |
| assert-dropped | assert | 4 | `assert loc(block_of(t__1), offset_of(t__1) + t__0).v_schar == 0` |
| conjunct-dropped | assert | 4 | `assert (((p_a__0 != null) && ((p_a__0 == null) // (((p_a__0 == loc(block_of(p_a__0), offset_of(p_a__0))) && (0 <= offset` |
| conjunct-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(p_a__0), k) } ((offset_of(p_a__0) <= k) && (k < (offset_of(p_a__0) + (sl_a__0 + 1` |
| guard-true | assert | 4 | `assert ((((v_i__1 <= sl_s__0) ? 1 : 0) != 0) && (forall q0: Int :: { loc(block_of(v_s__0), q0) } ((0 <= (q0 - offset_of(` |
| assert-dropped | assert | 3 | `assert v_s__0 != null` |
| assert-dropped | assert | 3 | `assert perm(lvloc(block_of(t__8)).lv) >= t__10` |
| bound-widened | invariant | 3 | `invariant ((((v_i__1 <= sl_s__0) ? 1 : 0) != 0) && (forall q0: Int :: { loc(block_of(v_s__0), q0) } ((0 <= (q0 - offset_` |
| bound-widened | invariant | 3 | `invariant ((((v_i__1 <= sl_s__0) ? 1 : 0) != 0) && (forall q0: Int :: { loc(block_of(v_s__0), q0) } ((0 <= (q0 - offset_` |
| bound-widened | invariant | 3 | `invariant (((v_i__1 <= sl_s__0) ? 1 : 0) != 0) ==> (forall q0: Int :: { loc(block_of(v_s__0), q0) } (((0 <= (q0 - offset` |
| assert-dropped | assert | 2 | `assert !((0 < 0) // (len(member(v_s__0, 0)) < 0))` |
| assert-dropped | assert | 2 | `assert !((0 < 0) // (len(member(loc(block_of(v_v__0), offset_of(v_v__0) + 1), 1)) < 0))` |
| assert-dropped | assert | 2 | `assert ((((((-128) <= 0) ? 1 : 0) != 0) && (((0 <= 255) ? 1 : 0) != 0)) ? 1 : 0) != 0` |
| assert-dropped | assert | 2 | `assert (((p_a__0 != null) && ((p_a__0 == null) // (((p_a__0 == loc(block_of(p_a__0), offset_of(p_a__0))) && (0 <= offset` |
| assert-dropped | assert | 2 | `assert (((v_i__1 <= sl_s__0) ? 1 : 0) != 0) ==> (forall q0: Int :: { loc(block_of(v_s__0), q0) } (((0 <= (q0 - offset_of` |
| assert-dropped | assert | 2 | `assert (v_argv__1 != null) ==> ((perm(lvloc(block_of(v_argv__1)).lv) > none) // ARGV_LIVE(block_of(v_argv__1)))` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p_a__0), k) } ((offset_of(p_a__0) <= k) && (k < (offset_of(p_a__0) + (sl_a__0 + 1` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p_a__0), k) } ((offset_of(p_a__0) <= k) && (k < (offset_of(p_a__0) + (sl_a__0 + 1` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p_a__0), k) } ((offset_of(p_a__0) <= k) && (k < (offset_of(p_a__0) + (sl_a__0 + 1` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p_a__0), k) } ((offset_of(p_a__0) <= k) && (k < (offset_of(p_a__0) + (sl_a__0 + 1` |
| bound-widened | assert | 2 | `assert ((((((-128) <= 0) ? 1 : 0) != 0) && (((0 <= 255) ? 1 : 0) != 0)) ? 1 : 0) != 0` |
| bound-widened | assert | 2 | `assert (((p_a__0 != null) && ((p_a__0 == null) // (((p_a__0 == loc(block_of(p_a__0), offset_of(p_a__0))) && (0 <= offset` |
| bound-widened | invariant | 2 | `invariant forall q0: Int :: { loc(block_of(v_s__0), q0) } ((0 <= (q0 - offset_of(v_s__0))) && ((q0 - offset_of(v_s__0)) ` |
| conjunct-dropped | assert | 2 | `assert (v_s__0 != null) && (offset_of(v_s__0) < len(block_of(v_s__0)))` |
| guard-true | assert | 2 | `assert (((v_i__1 <= sl_s__0) ? 1 : 0) != 0) ==> (forall q0: Int :: { loc(block_of(v_s__0), q0) } (((0 <= (q0 - offset_of` |
| guard-true | assert | 2 | `assert (v_argv__1 != null) ==> ((perm(lvloc(block_of(v_argv__1)).lv) > none) // ARGV_LIVE(block_of(v_argv__1)))` |
| amount-raised | assert | 1 | `assert forall k: Int :: { loc(block_of(t__4), k) } ((offset_of(t__4) <= k) && (k < (offset_of(v_buf__0) + 3))) ==> acc(l` |
| assert-dropped | assert | 1 | `assert !((121 < (-128)) // (127 < 121))` |
| assert-dropped | assert | 1 | `assert (v_s__0 != null) && (offset_of(v_s__0) < len(block_of(v_s__0)))` |
| assert-dropped | assert | 1 | `assert forall k: Int :: { loc(block_of(t__4), k) } ((offset_of(t__4) <= k) && (k < (offset_of(v_buf__0) + 3))) ==> acc(l` |
| assert-dropped | assert | 1 | `assert loc(block_of(v_argv__1), offset_of(v_argv__1) + 0).d_ptr_schar` |
| assert-dropped | assert | 1 | `assert loc(block_of(t__0), offset_of(t__0) + 0).d_schar` |
| assert-dropped | assert | 1 | `assert perm(loc(block_of(v_argv__1), offset_of(v_argv__1) + 0).v_ptr_schar) > none` |
| bound-widened | assert | 1 | `assert !((121 < (-128)) // (127 < 121))` |
| bound-widened | assert | 1 | `assert (v_s__0 != null) && (offset_of(v_s__0) < len(block_of(v_s__0)))` |
| clause-dropped | invariant | 1 | `invariant ((((v_i__1 <= sl_s__0) ? 1 : 0) != 0) && (forall q0: Int :: { loc(block_of(v_s__0), q0) } ((0 <= (q0 - offset_` |
| clause-dropped | invariant | 1 | `invariant ((((v_i__1 <= sl_s__0) ? 1 : 0) != 0) && (forall q0: Int :: { loc(block_of(v_s__0), q0) } ((0 <= (q0 - offset_` |
| clause-dropped | invariant | 1 | `invariant (((v_i__1 <= sl_s__0) ? 1 : 0) != 0) ==> (forall q0: Int :: { loc(block_of(v_s__0), q0) } (((0 <= (q0 - offset` |
| exhale-dropped | exhale | 1 | `exhale forall k: Int :: { loc(member(loc(block_of(v_v__0), k), 0), 0) } ((0 <= k) && (k < 2)) ==> acc(loc(member(loc(blo` |
| exhale-dropped | exhale | 1 | `exhale forall k: Int :: { loc(member(loc(block_of(v_v__0), k), 0), 0) } ((0 <= k) && (k < 2)) ==> acc(loc(member(loc(blo` |
| guard-true | invariant | 1 | `invariant ((((v_i__1 <= sl_s__0) ? 1 : 0) != 0) && (forall q0: Int :: { loc(block_of(v_s__0), q0) } ((0 <= (q0 - offset_` |
| guard-true | invariant | 1 | `invariant ((((v_i__1 <= sl_s__0) ? 1 : 0) != 0) && (forall q0: Int :: { loc(block_of(v_s__0), q0) } ((0 <= (q0 - offset_` |
| guard-true | invariant | 1 | `invariant (((v_i__1 <= sl_s__0) ? 1 : 0) != 0) ==> (forall q0: Int :: { loc(block_of(v_s__0), q0) } (((0 <= (q0 - offset` |
| guard-true | invariant | 1 | `invariant forall q0: Int :: { loc(block_of(v_s__0), q0) } ((0 <= (q0 - offset_of(v_s__0))) && ((q0 - offset_of(v_s__0)) ` |
