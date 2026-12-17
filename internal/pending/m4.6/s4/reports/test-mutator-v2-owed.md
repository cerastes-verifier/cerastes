# owed

612 valid mutants of 16 tests in 116 (class, row shape) groups (shape: the whole folded row); 61 groups are unkilled (no test of the set kills any mutant of the group): **10 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 51 are old (their shape occurs in `build/m4.6/s4/base/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

| class | row | survived | tests | example (test, Viper line, C line) | example row |
|---|---|---|---|---|---|
| bound-widened | assert | 6 | 3 | tests/vlibc/negative/string_src_forms_call_argument.c V224 (tests/vlibc/negative/string_src_forms_call_argument.c:15) | `assert forall q0: Int, q1: Int :: { loc(block_of(p___dest__0), q0), loc(block_of(p___src__1), q1) } (((0 <= (q0 - offset_of(p___dest__0))) && ((q0 - offset_of(p___dest__0)) <= 18446744073709551615)) &` |
| bound-widened | assert | 4 | 2 | tests/vlibc/negative/string_src_forms_call_defined.c V270 (tests/vlibc/negative/string_src_forms_call_defined.c:15) | `assert forall q0: Int, q1: Int :: { loc(block_of(p___dest__0), q0), loc(block_of(p___src__1), q1) } (((0 <= (q0 - offset_of(p___dest__0))) && ((q0 - offset_of(p___dest__0)) <= 18446744073709551615)) &` |
| bound-widened | invariant | 3 | 1 | tests/vlibc/negative/string_src_memset_store_first_zero.c V231 (tests/vlibc/negative/string_src_memset_store_first_zero.c:35) | `invariant (((v_i__6 <= v___n__2) ? 1 : 0) != 0) ==> (forall q0: Int :: { loc(block_of(v_s__3), q0) } (((0 <= (q0 - offset_of(v_s__3))) && ((q0 - offset_of(v_s__3)) <= 18446744073709551615)) && ((!(((!` |
| guard-true | assert | 3 | 3 | tests/vlibc/negative/string_src_forms_call_argument.c V224 (tests/vlibc/negative/string_src_forms_call_argument.c:15) | `assert forall q0: Int, q1: Int :: { loc(block_of(p___dest__0), q0), loc(block_of(p___src__1), q1) } (((0 <= (q0 - offset_of(p___dest__0))) && ((q0 - offset_of(p___dest__0)) <= 18446744073709551615)) &` |
| assert-dropped | assert | 2 | 2 | tests/vlibc/negative/string_src_forms_call_defined.c V267 (tests/vlibc/negative/string_src_forms_call_defined.c:15) | `assert forall k: Int :: { loc(block_of(p___dest__0), k) } ((offset_of(p___dest__0) <= k) && (k < (offset_of(p___dest__0) + (sl___src__1 + 1)))) ==> (loc(block_of(p___dest__0), k).d_schar ==> (((-128) ` |
| bound-widened | assert | 2 | 1 | tests/vlibc/negative/string_src_forms_loop_conversion.c V234 (tests/vlibc/negative/string_src_forms_loop_conversion.c:26) | `assert forall q0: Int :: { loc(block_of(p___s__0), q0) } ((0 <= (q0 - offset_of(p___s__0))) && ((q0 - offset_of(p___s__0)) <= 18446744073709551615)) ==> ((((!((((q0 - offset_of(p___s__0)) < p___n__2) ` |
| clause-dropped | invariant | 1 | 1 | tests/vlibc/negative/string_src_memset_store_first_zero.c V231 (tests/vlibc/negative/string_src_memset_store_first_zero.c:35) | `invariant (((v_i__6 <= v___n__2) ? 1 : 0) != 0) ==> (forall q0: Int :: { loc(block_of(v_s__3), q0) } (((0 <= (q0 - offset_of(v_s__3))) && ((q0 - offset_of(v_s__3)) <= 18446744073709551615)) && ((!(((!` |
| guard-true | assert | 1 | 1 | tests/vlibc/negative/string_src_forms_loop_conversion.c V234 (tests/vlibc/negative/string_src_forms_loop_conversion.c:26) | `assert forall q0: Int :: { loc(block_of(p___s__0), q0) } ((0 <= (q0 - offset_of(p___s__0))) && ((q0 - offset_of(p___s__0)) <= 18446744073709551615)) ==> ((((!((((q0 - offset_of(p___s__0)) < p___n__2) ` |
| guard-true | assert | 1 | 1 | tests/vlibc/negative/string_src_strcpy_terminator_first.c V279 (tests/vlibc/negative/string_src_strcpy_terminator_first.c:25) | `assert forall q0: Int, q1: Int :: { loc(block_of(p___dest__0), q0), loc(block_of(p___src__1), q1) } (((0 <= (q0 - offset_of(p___dest__0))) && ((q0 - offset_of(p___dest__0)) <= 18446744073709551615)) &` |
| guard-true | invariant | 1 | 1 | tests/vlibc/negative/string_src_memset_store_first_zero.c V231 (tests/vlibc/negative/string_src_memset_store_first_zero.c:35) | `invariant (((v_i__6 <= v___n__2) ? 1 : 0) != 0) ==> (forall q0: Int :: { loc(block_of(v_s__3), q0) } (((0 <= (q0 - offset_of(v_s__3))) && ((q0 - offset_of(v_s__3)) <= 18446744073709551615)) && ((!(((!` |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| assert-dropped | assert | 20 | `assert (((v_i__5 <= v___n__2) ? 1 : 0) != 0) ==> (forall q0: Int :: { loc(block_of(v_dest__3), q0) } (((0 <= (q0 - offse` |
| guard-true | assert | 20 | `assert (((v_i__5 <= v___n__2) ? 1 : 0) != 0) ==> (forall q0: Int :: { loc(block_of(v_dest__3), q0) } (((0 <= (q0 - offse` |
| conjunct-dropped | assert | 14 | `assert (((p___dest__0 != null) && ((p___dest__0 == null) // (((p___dest__0 == loc(block_of(p___dest__0), offset_of(p___d` |
| bound-widened | assert | 12 | `assert ((((((v_i__2 <= sl___s1__0) ? 1 : 0) != 0) && (((v_i__2 <= sl___s2__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (forall` |
| assert-dropped | assert | 10 | `assert perm(lvloc(block_of(p___dest__0)).lv) >= (amt_0 + ((lvloc(block_of(p___dest__0)) == lvloc(block_of(p___src__1))) ` |
| guard-true | invariant | 10 | `invariant (((v_i__5 <= v___n__2) ? 1 : 0) != 0) ==> (forall q0: Int :: { loc(block_of(v_dest__3), q0) } (((0 <= (q0 - of` |
| conjunct-dropped | assert | 8 | `assert (((p___src__1 != null) && ((p___src__1 == null) // (((p___src__1 == loc(block_of(p___src__1), offset_of(p___src__` |
| assert-dropped | assert | 7 | `assert (((p___dest__0 != null) && ((p___dest__0 == null) // (((p___dest__0 == loc(block_of(p___dest__0), offset_of(p___d` |
| assert-dropped | assert | 7 | `assert (v___dest__0 != null) ==> (perm(lvloc(block_of(v___dest__0)).lv) > none)` |
| bound-widened | assert | 7 | `assert (((p___dest__0 != null) && ((p___dest__0 == null) // (((p___dest__0 == loc(block_of(p___dest__0), offset_of(p___d` |
| guard-true | assert | 7 | `assert (v___dest__0 != null) ==> (perm(lvloc(block_of(v___dest__0)).lv) > none)` |
| bound-widened | invariant | 6 | `invariant ((((((v_i__2 <= sl___s1__0) ? 1 : 0) != 0) && (((v_i__2 <= sl___s2__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (for` |
| conjunct-dropped | assert | 6 | `assert forall k: Int :: { loc(block_of(p___src__1), k) } ((offset_of(p___src__1) <= k) && (k < (offset_of(p___src__1) + ` |
| guard-true | invariant | 5 | `invariant forall q0: Int, q1: Int :: { loc(block_of(v_dest__3), q0), loc(block_of(v_src__4), q1) } (((0 <= (q0 - offset_` |
| assert-dropped | assert | 4 | `assert ((((((v_i__2 <= sl___s1__0) ? 1 : 0) != 0) && (((v_i__2 <= sl___s2__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (forall` |
| assert-dropped | assert | 4 | `assert (((p___src__1 != null) && ((p___src__1 == null) // (((p___src__1 == loc(block_of(p___src__1), offset_of(p___src__` |
| assert-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(p___src__1), k) } ((offset_of(p___src__1) <= k) && (k < (offset_of(p___src__1) + ` |
| assert-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(p___dest__0), k) } ((offset_of(p___dest__0) <= k) && (k < (offset_of(p___dest__0)` |
| assert-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(p___dest__0), k) } ((offset_of(p___dest__0) <= k) && (k < (offset_of(p___dest__0)` |
| assert-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(p___dest__0), k) } ((offset_of(p___dest__0) <= k) && (k < (offset_of(p___dest__0)` |
| bound-widened | assert | 4 | `assert ((((block_of(loc(block_of(p___dest__0), offset_of(p___dest__0) + sl___src__1)) == block_of(p___src__1)) && (offse` |
| bound-widened | assert | 4 | `assert (((p___src__1 != null) && ((p___src__1 == null) // (((p___src__1 == loc(block_of(p___src__1), offset_of(p___src__` |
| conjunct-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(p___src__1), k) } ((offset_of(p___src__1) <= k) && (k < (offset_of(p___src__1) + ` |
| guard-true | assert | 4 | `assert ((((((v_i__2 <= sl___s1__0) ? 1 : 0) != 0) && (((v_i__2 <= sl___s2__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (forall` |
| assert-dropped | assert | 3 | `assert v___dest__0 != null` |
| assert-dropped | assert | 3 | `assert forall k: Int :: { loc(block_of(p___src__1), k) } ((offset_of(p___src__1) <= k) && (k < (offset_of(p___src__1) + ` |
| assert-dropped | assert | 3 | `assert forall k: Int :: { loc(block_of(p___src__1), k) } ((offset_of(p___src__1) <= k) && (k < (offset_of(p___src__1) + ` |
| assert-dropped | assert | 3 | `assert forall k: Int :: { loc(block_of(p___src__1), k) } ((offset_of(p___src__1) <= k) && (k < (offset_of(p___src__1) + ` |
| assert-dropped | assert | 2 | `assert ((((block_of(loc(block_of(p___dest__0), offset_of(p___dest__0) + sl___src__1)) == block_of(p___src__1)) && (offse` |
| assert-dropped | assert | 2 | `assert (((v_i__6 <= v___n__2) ? 1 : 0) != 0) ==> (forall q0: Int :: { loc(block_of(v_s__3), q0) } (((0 <= (q0 - offset_o` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p___src__1), k) } ((offset_of(p___src__1) <= k) && (k < (offset_of(p___src__1) + ` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p___dest__0), k) } ((offset_of(p___dest__0) <= k) && (k < (offset_of(p___dest__0)` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p___src__1), k) } ((offset_of(p___src__1) <= k) && (k < (offset_of(p___src__1) + ` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p___dest__0), k) } ((offset_of(p___dest__0) <= k) && (k < (offset_of(p___dest__0)` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p___src__1), k) } ((offset_of(p___src__1) <= k) && (k < (offset_of(p___src__1) + ` |
| clause-dropped | invariant | 2 | `invariant ((((((v_i__2 <= sl___s1__0) ? 1 : 0) != 0) && (((v_i__2 <= sl___s2__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (for` |
| guard-true | assert | 2 | `assert (((v_i__6 <= v___n__2) ? 1 : 0) != 0) ==> (forall q0: Int :: { loc(block_of(v_s__3), q0) } (((0 <= (q0 - offset_o` |
| guard-true | invariant | 2 | `invariant ((((((v_i__2 <= sl___s1__0) ? 1 : 0) != 0) && (((v_i__2 <= sl___s2__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (for` |
| assert-dropped | assert | 1 | `assert !(((offset_of(v___dest__0) + 1) < 0) // (len(block_of(v___dest__0)) < (offset_of(v___dest__0) + 1)))` |
| assert-dropped | assert | 1 | `assert !(((offset_of(v_dest__3) + 0) < 0) // (len(block_of(v_dest__3)) <= (offset_of(v_dest__3) + 0)))` |
| assert-dropped | assert | 1 | `assert !(((offset_of(v_dest__3) + v___n__2) < 0) // (len(block_of(v_dest__3)) < (offset_of(v_dest__3) + v___n__2)))` |
| assert-dropped | assert | 1 | `assert (loc(block_of(v___dest__0), offset_of(v___dest__0) + 1) != null) ==> (perm(lvloc(block_of(loc(block_of(v___dest__` |
| assert-dropped | assert | 1 | `assert (loc(block_of(v_dest__3), offset_of(v_dest__3) + v___n__2) != null) ==> (perm(lvloc(block_of(loc(block_of(v_dest_` |
| assert-dropped | assert | 1 | `assert perm(loc(block_of(v_dest__3), offset_of(v_dest__3) + 0).v_schar) > none` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(p___s__0)).lv) >= amt_0` |
| bound-widened | assert | 1 | `assert !(((offset_of(v___dest__0) + 1) < 0) // (len(block_of(v___dest__0)) < (offset_of(v___dest__0) + 1)))` |
| clause-dropped | invariant | 1 | `invariant forall q0: Int, q1: Int :: { loc(block_of(v___s1__0), q0), loc(block_of(v___s2__1), q1) } (((0 <= (q0 - offset` |
| guard-true | assert | 1 | `assert (loc(block_of(v___dest__0), offset_of(v___dest__0) + 1) != null) ==> (perm(lvloc(block_of(loc(block_of(v___dest__` |
| guard-true | assert | 1 | `assert (loc(block_of(v_dest__3), offset_of(v_dest__3) + v___n__2) != null) ==> (perm(lvloc(block_of(loc(block_of(v_dest_` |
| guard-true | invariant | 1 | `invariant (((v_i__6 <= v___n__2) ? 1 : 0) != 0) ==> (forall q0: Int :: { loc(block_of(v_s__3), q0) } (((0 <= (q0 - offse` |
| guard-true | invariant | 1 | `invariant forall q0: Int, q1: Int :: { loc(block_of(v___s1__0), q0), loc(block_of(v___s2__1), q1) } (((0 <= (q0 - offset` |
