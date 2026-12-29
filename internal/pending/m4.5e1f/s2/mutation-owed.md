# owed

585 valid mutants of 40 tests in 152 (class, row shape) groups (shape: the whole folded row); 144 groups are unkilled (no test of the set kills any mutant of the group): **35 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 109 are old (their shape occurs in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s2/base/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

| class | row | survived | tests | example (test, Viper line, C line) | example row |
|---|---|---|---|---|---|
| bound-widened | assert | 6 | 1 | tests/memory/negative/range_loop_least_for_gone.c V201 (tests/memory/negative/range_loop_least_for_gone.c:41) | `assert ((((((((((((0 <= v_i__5) ? 1 : 0) != 0) && (((v_i__5 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_s__4 <= v_i__5) ? 1 : 0) != 0)) ? 1 : 0)` |
| bound-widened | assert | 6 | 1 | tests/memory/negative/range_loop_least_beside_owned_pin.c V143 (tests/memory/negative/range_loop_least_beside_owned_pin.c:25) | `assert ((((((0 <= v_i__6) ? 1 : 0) != 0) && (((v_i__6 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && (offset_of(p_p__0` |
| bound-widened | assert | 6 | 1 | tests/memory/negative/range_loop_least_long_pin.c V154 (tests/memory/negative/range_loop_least_long_pin.c:26) | `assert ((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && (offset_of(p_p__0)` |
| conjunct-dropped | assert | 4 | 1 | tests/memory/negative/range_loop_least_for_gone.c V201 (tests/memory/negative/range_loop_least_for_gone.c:41) | `assert ((((((((((((0 <= v_i__5) ? 1 : 0) != 0) && (((v_i__5 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_s__4 <= v_i__5) ? 1 : 0) != 0)) ? 1 : 0)` |
| conjunct-dropped | assert | 4 | 1 | tests/memory/negative/range_loop_least_long_pin.c V154 (tests/memory/negative/range_loop_least_long_pin.c:26) | `assert ((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && (offset_of(p_p__0)` |
| bound-widened | invariant | 3 | 1 | tests/memory/negative/range_loop_least_for_gone.c V219 (tests/memory/negative/range_loop_least_for_gone.c:41) | `invariant (((((((((((((((0 <= v_i__5) ? 1 : 0) != 0) && (((v_i__5 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_s__4 <= v_i__5) ? 1 : 0) != 0)) ? ` |
| bound-widened | invariant | 3 | 1 | tests/memory/negative/range_loop_least_for_gone.c V218 (tests/memory/negative/range_loop_least_for_gone.c:41) | `invariant ((((((((((((((0 <= v_i__5) ? 1 : 0) != 0) && (((v_i__5 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_s__4 <= v_i__5) ? 1 : 0) != 0)) ? 1` |
| bound-widened | invariant | 3 | 1 | tests/memory/negative/range_loop_least_for_gone.c V217 (tests/memory/negative/range_loop_least_for_gone.c:41) | `invariant ((((((((((((0 <= v_i__5) ? 1 : 0) != 0) && (((v_i__5 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_s__4 <= v_i__5) ? 1 : 0) != 0)) ? 1 :` |
| bound-widened | invariant | 3 | 1 | tests/memory/negative/range_loop_least_beside_owned_pin.c V161 (tests/memory/negative/range_loop_least_beside_owned_pin.c:25) | `invariant (((((((((0 <= v_i__6) ? 1 : 0) != 0) && (((v_i__6 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_a__4 == ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) &&` |
| bound-widened | invariant | 3 | 1 | tests/memory/negative/range_loop_least_long_pin.c V167 (tests/memory/negative/range_loop_least_long_pin.c:26) | `invariant (((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_a__2 == ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) &&` |
| bound-widened | invariant | 3 | 1 | tests/memory/negative/range_loop_least_beside_owned_pin.c V160 (tests/memory/negative/range_loop_least_beside_owned_pin.c:25) | `invariant ((((((((0 <= v_i__6) ? 1 : 0) != 0) && (((v_i__6 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_a__4 == ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && ` |
| bound-widened | invariant | 3 | 1 | tests/memory/negative/range_loop_least_long_pin.c V166 (tests/memory/negative/range_loop_least_long_pin.c:26) | `invariant ((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_a__2 == ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && ` |
| bound-widened | invariant | 3 | 1 | tests/memory/negative/range_loop_least_beside_owned_pin.c V159 (tests/memory/negative/range_loop_least_beside_owned_pin.c:25) | `invariant ((((((0 <= v_i__6) ? 1 : 0) != 0) && (((v_i__6 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && (offset_of(p_p` |
| bound-widened | invariant | 3 | 1 | tests/memory/negative/range_loop_least_long_pin.c V165 (tests/memory/negative/range_loop_least_long_pin.c:26) | `invariant ((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && (offset_of(p_p` |
| assert-dropped | assert | 2 | 1 | tests/memory/negative/range_loop_least_for_gone.c V201 (tests/memory/negative/range_loop_least_for_gone.c:41) | `assert ((((((((((((0 <= v_i__5) ? 1 : 0) != 0) && (((v_i__5 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_s__4 <= v_i__5) ? 1 : 0) != 0)) ? 1 : 0)` |
| assert-dropped | assert | 2 | 1 | tests/memory/negative/range_loop_least_beside_owned_pin.c V143 (tests/memory/negative/range_loop_least_beside_owned_pin.c:25) | `assert ((((((0 <= v_i__6) ? 1 : 0) != 0) && (((v_i__6 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && (offset_of(p_p__0` |
| assert-dropped | assert | 2 | 1 | tests/memory/negative/range_loop_least_long_pin.c V154 (tests/memory/negative/range_loop_least_long_pin.c:26) | `assert ((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && (offset_of(p_p__0)` |
| guard-true | assert | 2 | 1 | tests/memory/negative/range_loop_least_for_gone.c V201 (tests/memory/negative/range_loop_least_for_gone.c:41) | `assert ((((((((((((0 <= v_i__5) ? 1 : 0) != 0) && (((v_i__5 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_s__4 <= v_i__5) ? 1 : 0) != 0)) ? 1 : 0)` |
| guard-true | assert | 2 | 1 | tests/memory/negative/range_loop_least_beside_owned_pin.c V143 (tests/memory/negative/range_loop_least_beside_owned_pin.c:25) | `assert ((((((0 <= v_i__6) ? 1 : 0) != 0) && (((v_i__6 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && (offset_of(p_p__0` |
| guard-true | assert | 2 | 1 | tests/memory/negative/range_loop_least_long_pin.c V154 (tests/memory/negative/range_loop_least_long_pin.c:26) | `assert ((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && (offset_of(p_p__0)` |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/range_loop_least_for_gone.c V219 (tests/memory/negative/range_loop_least_for_gone.c:41) | `invariant (((((((((((((((0 <= v_i__5) ? 1 : 0) != 0) && (((v_i__5 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_s__4 <= v_i__5) ? 1 : 0) != 0)) ? ` |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/range_loop_least_for_gone.c V218 (tests/memory/negative/range_loop_least_for_gone.c:41) | `invariant ((((((((((((((0 <= v_i__5) ? 1 : 0) != 0) && (((v_i__5 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_s__4 <= v_i__5) ? 1 : 0) != 0)) ? 1` |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/range_loop_least_for_gone.c V217 (tests/memory/negative/range_loop_least_for_gone.c:41) | `invariant ((((((((((((0 <= v_i__5) ? 1 : 0) != 0) && (((v_i__5 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_s__4 <= v_i__5) ? 1 : 0) != 0)) ? 1 :` |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/range_loop_least_beside_owned_pin.c V161 (tests/memory/negative/range_loop_least_beside_owned_pin.c:25) | `invariant (((((((((0 <= v_i__6) ? 1 : 0) != 0) && (((v_i__6 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_a__4 == ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) &&` |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/range_loop_least_long_pin.c V167 (tests/memory/negative/range_loop_least_long_pin.c:26) | `invariant (((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_a__2 == ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) &&` |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/range_loop_least_beside_owned_pin.c V160 (tests/memory/negative/range_loop_least_beside_owned_pin.c:25) | `invariant ((((((((0 <= v_i__6) ? 1 : 0) != 0) && (((v_i__6 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_a__4 == ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && ` |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/range_loop_least_long_pin.c V166 (tests/memory/negative/range_loop_least_long_pin.c:26) | `invariant ((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_a__2 == ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && ` |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/range_loop_least_beside_owned_pin.c V159 (tests/memory/negative/range_loop_least_beside_owned_pin.c:25) | `invariant ((((((0 <= v_i__6) ? 1 : 0) != 0) && (((v_i__6 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && (offset_of(p_p` |
| clause-dropped | invariant | 1 | 1 | tests/memory/negative/range_loop_least_long_pin.c V165 (tests/memory/negative/range_loop_least_long_pin.c:26) | `invariant ((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && (offset_of(p_p` |
| guard-true | invariant | 1 | 1 | tests/memory/negative/range_loop_least_for_gone.c V219 (tests/memory/negative/range_loop_least_for_gone.c:41) | `invariant (((((((((((((((0 <= v_i__5) ? 1 : 0) != 0) && (((v_i__5 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_s__4 <= v_i__5) ? 1 : 0) != 0)) ? ` |
| guard-true | invariant | 1 | 1 | tests/memory/negative/range_loop_least_for_gone.c V217 (tests/memory/negative/range_loop_least_for_gone.c:41) | `invariant ((((((((((((0 <= v_i__5) ? 1 : 0) != 0) && (((v_i__5 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_s__4 <= v_i__5) ? 1 : 0) != 0)) ? 1 :` |
| guard-true | invariant | 1 | 1 | tests/memory/negative/range_loop_least_beside_owned_pin.c V161 (tests/memory/negative/range_loop_least_beside_owned_pin.c:25) | `invariant (((((((((0 <= v_i__6) ? 1 : 0) != 0) && (((v_i__6 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_a__4 == ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) &&` |
| guard-true | invariant | 1 | 1 | tests/memory/negative/range_loop_least_long_pin.c V167 (tests/memory/negative/range_loop_least_long_pin.c:26) | `invariant (((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_a__2 == ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) &&` |
| guard-true | invariant | 1 | 1 | tests/memory/negative/range_loop_least_beside_owned_pin.c V159 (tests/memory/negative/range_loop_least_beside_owned_pin.c:25) | `invariant ((((((0 <= v_i__6) ? 1 : 0) != 0) && (((v_i__6 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && (offset_of(p_p` |
| guard-true | invariant | 1 | 1 | tests/memory/negative/range_loop_least_long_pin.c V165 (tests/memory/negative/range_loop_least_long_pin.c:26) | `invariant ((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> ((((block_of(loc(block_of(v_p__0), offset_of(v_p__0) + 2)) == block_of(p_p__0)) && (offset_of(p_p` |

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| bound-widened | assert | 21 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| bound-widened | assert | 21 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| bound-widened | assert | 18 | `assert forall k: Int :: { loc(block_of(t__5), k) } ((offset_of(t__5) <= k) && (k < (offset_of(t__5) + 4))) ==> acc(loc(b` |
| bound-widened | assert | 18 | `assert forall k: Int :: { loc(block_of(t__5), k) } ((offset_of(t__5) <= k) && (k < (offset_of(t__5) + 4))) ==> acc(loc(b` |
| bound-widened | assert | 15 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| bound-widened | assert | 15 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| bound-widened | invariant | 12 | `invariant ((((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__2) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s_` |
| bound-widened | invariant | 8 | `invariant (((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__2) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__` |
| amount-raised | assert | 7 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| amount-raised | assert | 7 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| assert-dropped | assert | 7 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| assert-dropped | assert | 7 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| guard-true | assert | 7 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| guard-true | assert | 7 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| amount-raised | assert | 6 | `assert forall k: Int :: { loc(block_of(t__5), k) } ((offset_of(t__5) <= k) && (k < (offset_of(t__5) + 4))) ==> acc(loc(b` |
| amount-raised | assert | 6 | `assert forall k: Int :: { loc(block_of(t__5), k) } ((offset_of(t__5) <= k) && (k < (offset_of(t__5) + 4))) ==> acc(loc(b` |
| assert-dropped | assert | 6 | `assert forall k: Int :: { loc(block_of(t__5), k) } ((offset_of(t__5) <= k) && (k < (offset_of(t__5) + 4))) ==> acc(loc(b` |
| assert-dropped | assert | 6 | `assert forall k: Int :: { loc(block_of(t__5), k) } ((offset_of(t__5) <= k) && (k < (offset_of(t__5) + 4))) ==> acc(loc(b` |
| bound-widened | assert | 6 | `assert forall k: Int :: { loc(block_of(t__3), k) } ((offset_of(t__3) <= k) && (k < (offset_of(t__3) + 4))) ==> (((-21474` |
| bound-widened | assert | 6 | `assert forall k: Int :: { loc(block_of(t__3), k) } ((offset_of(t__3) <= k) && (k < (offset_of(t__3) + 4))) ==> loc(block` |
| bound-widened | assert | 6 | `assert forall k: Int :: { loc(block_of(p_q__2), k) } ((offset_of(p_q__2) <= k) && (k < (offset_of(p_q__2) + p_m__3))) ==` |
| bound-widened | assert | 6 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__2))) ==` |
| bound-widened | assert | 6 | `assert forall k: Int :: { loc(block_of(p_q__2), k) } ((offset_of(p_q__2) <= k) && (k < (offset_of(p_q__2) + p_m__3))) ==` |
| bound-widened | assert | 6 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__2))) ==` |
| bound-widened | assert | 6 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| bound-widened | assert | 6 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| bound-widened | invariant | 6 | `invariant ((((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__3) ?` |
| bound-widened | invariant | 6 | `invariant ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (!(((4 - v_i__3) < (-2` |
| guard-true | assert | 6 | `assert forall k: Int :: { loc(block_of(t__5), k) } ((offset_of(t__5) <= k) && (k < (offset_of(t__5) + 4))) ==> acc(loc(b` |
| guard-true | assert | 6 | `assert forall k: Int :: { loc(block_of(t__5), k) } ((offset_of(t__5) <= k) && (k < (offset_of(t__5) + 4))) ==> acc(loc(b` |
| amount-raised | assert | 5 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| amount-raised | assert | 5 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| assert-dropped | assert | 5 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| assert-dropped | assert | 5 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| guard-true | assert | 5 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| guard-true | assert | 5 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| assert-dropped | assert | 4 | `assert (v_argv__1 != null) ==> ((perm(lvloc(block_of(v_argv__1)).lv) > none) // ARGV_LIVE(block_of(v_argv__1)))` |
| assert-dropped | assert | 4 | `assert v_argv__1 != null` |
| bound-widened | assert | 4 | `assert (((0 <= res) ? 1 : 0) != 0) && (((res <= p_n__1) ? 1 : 0) != 0)` |
| bound-widened | invariant | 4 | `invariant (((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__3) ? ` |
| bound-widened | invariant | 4 | `invariant (((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0` |
| clause-dropped | invariant | 4 | `invariant ((((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__2) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s_` |
| clause-dropped | invariant | 4 | `invariant (((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__2) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__` |
| conjunct-dropped | assert | 4 | `assert (((0 <= res) ? 1 : 0) != 0) && (((res <= p_n__1) ? 1 : 0) != 0)` |
| conjunct-dropped | assert | 4 | `assert forall k: Int :: { loc(block_of(t__3), k) } ((offset_of(t__3) <= k) && (k < (offset_of(t__3) + 4))) ==> (((-21474` |
| conjunct-dropped | assert | 4 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| guard-true | invariant | 4 | `invariant ((((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__2) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s_` |
| bound-widened | assert | 3 | `assert forall k: Int :: { loc(block_of(v_p__1), k) } ((0 <= k) && (k < len(block_of(v_p__1)))) ==> acc(loc(block_of(v_p_` |
| bound-widened | assert | 3 | `assert forall k: Int :: { loc(block_of(v_p__1), k) } ((0 <= k) && (k < len(block_of(v_p__1)))) ==> acc(loc(block_of(v_p_` |
| bound-widened | assert | 3 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| bound-widened | assert | 3 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| bound-widened | assert | 3 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| amount-raised | assert | 2 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__2))) ==` |
| amount-raised | assert | 2 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__2))) ==` |
| assert-dropped | assert | 2 | `assert !(((offset_of(v_argv__1) + v_argc__0) < 0) // (len(block_of(v_argv__1)) <= (offset_of(v_argv__1) + v_argc__0)))` |
| assert-dropped | assert | 2 | `assert (((0 <= res) ? 1 : 0) != 0) && (((res <= p_n__1) ? 1 : 0) != 0)` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(t__3), k) } ((offset_of(t__3) <= k) && (k < (offset_of(t__3) + 4))) ==> (((-21474` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(t__3), k) } ((offset_of(t__3) <= k) && (k < (offset_of(t__3) + 4))) ==> loc(block` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p_q__2), k) } ((offset_of(p_q__2) <= k) && (k < (offset_of(p_q__2) + p_m__3))) ==` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__2))) ==` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p_q__2), k) } ((offset_of(p_q__2) <= k) && (k < (offset_of(p_q__2) + p_m__3))) ==` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__2))) ==` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| assert-dropped | assert | 2 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| assert-dropped | assert | 2 | `assert loc(block_of(v_argv__1), offset_of(v_argv__1) + v_argc__0).d_ptr_schar` |
| assert-dropped | assert | 2 | `assert perm(loc(block_of(v_argv__1), offset_of(v_argv__1) + v_argc__0).v_ptr_schar) > none` |
| bound-widened | assert | 2 | `assert !((2 < 0) // (len(member(v_p__1, 0)) <= 2))` |
| bound-widened | assert | 2 | `assert (((0 <= res) ? 1 : 0) != 0) && (((res <= 4) ? 1 : 0) != 0)` |
| bound-widened | assert | 2 | `assert (((p_p__0 != null) && (((p_p__0 == null) // (((p_p__0 == loc(block_of(p_p__0), offset_of(p_p__0))) && (0 <= offse` |
| clause-dropped | invariant | 2 | `invariant ((((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__3) ?` |
| clause-dropped | invariant | 2 | `invariant (((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__3) ? ` |
| clause-dropped | invariant | 2 | `invariant ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (!(((4 - v_i__3) < (-2` |
| clause-dropped | invariant | 2 | `invariant (((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0` |
| conjunct-dropped | assert | 2 | `assert (((0 <= res) ? 1 : 0) != 0) && (((res <= 4) ? 1 : 0) != 0)` |
| conjunct-dropped | assert | 2 | `assert (((p_p__0 != null) && (((p_p__0 == null) // (((p_p__0 == loc(block_of(p_p__0), offset_of(p_p__0))) && (0 <= offse` |
| conjunct-dropped | assert | 2 | `assert (((p_p__0 != null) && ((p_p__0 == null) // (((p_p__0 == loc(block_of(p_p__0), offset_of(p_p__0))) && (0 <= offset` |
| conjunct-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| conjunct-dropped | assert | 2 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| guard-true | assert | 2 | `assert forall k: Int :: { loc(block_of(t__3), k) } ((offset_of(t__3) <= k) && (k < (offset_of(t__3) + 4))) ==> (((-21474` |
| guard-true | assert | 2 | `assert forall k: Int :: { loc(block_of(t__3), k) } ((offset_of(t__3) <= k) && (k < (offset_of(t__3) + 4))) ==> loc(block` |
| guard-true | assert | 2 | `assert forall k: Int :: { loc(block_of(p_q__2), k) } ((offset_of(p_q__2) <= k) && (k < (offset_of(p_q__2) + p_m__3))) ==` |
| guard-true | assert | 2 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__2))) ==` |
| guard-true | assert | 2 | `assert forall k: Int :: { loc(block_of(p_q__2), k) } ((offset_of(p_q__2) <= k) && (k < (offset_of(p_q__2) + p_m__3))) ==` |
| guard-true | assert | 2 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__2))) ==` |
| guard-true | assert | 2 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| guard-true | assert | 2 | `assert forall k: Int :: { loc(member(loc(block_of(p_p__0), k), 0), 0) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p` |
| guard-true | invariant | 2 | `invariant ((((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((0 <= v_s__3) ?` |
| guard-true | invariant | 2 | `invariant ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 4) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (!(((4 - v_i__3) < (-2` |
| amount-raised | assert | 1 | `assert forall k: Int :: { loc(block_of(v_p__1), k) } ((0 <= k) && (k < len(block_of(v_p__1)))) ==> acc(loc(block_of(v_p_` |
| amount-raised | assert | 1 | `assert forall k: Int :: { loc(block_of(v_p__1), k) } ((0 <= k) && (k < len(block_of(v_p__1)))) ==> acc(loc(block_of(v_p_` |
| assert-dropped | assert | 1 | `assert !((2 < 0) // (len(member(v_p__1, 0)) <= 2))` |
| assert-dropped | assert | 1 | `assert (((0 <= res) ? 1 : 0) != 0) && (((res <= 4) ? 1 : 0) != 0)` |
| assert-dropped | assert | 1 | `assert (((p_p__0 != null) && (((p_p__0 == null) // (((p_p__0 == loc(block_of(p_p__0), offset_of(p_p__0))) && (0 <= offse` |
| assert-dropped | assert | 1 | `assert (((p_p__0 != null) && ((p_p__0 == null) // (((p_p__0 == loc(block_of(p_p__0), offset_of(p_p__0))) && (0 <= offset` |
| assert-dropped | assert | 1 | `assert (p_p__0 != null) ==> (!(perm(lvloc(block_of(p_p__0)).lv) < kl_p_p__0__0))` |
| assert-dropped | assert | 1 | `assert forall k: Int :: { loc(block_of(v_p__1), k) } ((0 <= k) && (k < len(block_of(v_p__1)))) ==> acc(loc(block_of(v_p_` |
| assert-dropped | assert | 1 | `assert forall k: Int :: { loc(block_of(v_p__1), k) } ((0 <= k) && (k < len(block_of(v_p__1)))) ==> acc(loc(block_of(v_p_` |
| assert-dropped | assert | 1 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| assert-dropped | assert | 1 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| assert-dropped | assert | 1 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| assert-dropped | assert | 1 | `assert loc(member(v_p__1, 0), 2).d_int` |
| assert-dropped | assert | 1 | `assert perm(loc(member(v_p__1, 0), 2).v_int) > none` |
| bound-widened | assert | 1 | `assert (((p_p__0 != null) && ((p_p__0 == null) // (((p_p__0 == loc(block_of(p_p__0), offset_of(p_p__0))) && (0 <= offset` |
| guard-true | assert | 1 | `assert (p_p__0 != null) ==> (!(perm(lvloc(block_of(p_p__0)).lv) < kl_p_p__0__0))` |
| guard-true | assert | 1 | `assert forall k: Int :: { loc(block_of(v_p__1), k) } ((0 <= k) && (k < len(block_of(v_p__1)))) ==> acc(loc(block_of(v_p_` |
| guard-true | assert | 1 | `assert forall k: Int :: { loc(block_of(v_p__1), k) } ((0 <= k) && (k < len(block_of(v_p__1)))) ==> acc(loc(block_of(v_p_` |
| guard-true | assert | 1 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| guard-true | assert | 1 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
| guard-true | assert | 1 | `assert forall k: Int :: { loc(block_of(p_p__0), k) } ((offset_of(p_p__0) <= k) && (k < (offset_of(p_p__0) + p_n__1))) ==` |
