# Part B: the new Viper forms, as they print (il-analyst-Q3, 2026-12-30; for the lint-owner)

Files under S/q3 (triggers cut to `{..}`, quantifier bodies to `..`). Self-test cases: S/q3/st5/fqp_*.vpr. `lint_viper.py`
(your copy in W as it stood today) refuses a), b), c), d), e); run it on the files named to see the message.

a) loop invariant under `||` or a `?:` arm: one claim line, not split
   st5/fqp_inv_right_of_or.vpr:85   invariant (!v_g__0) ==> (forall q0 ..)
   st5/fqp_inv_arm.vpr:85           invariant v_g__0 ? (forall q0 ..) : true
   its rows (83, 84)                invariant (((v_i__2 >= 0) && (v_i__2 <= 3)) && v_g__0) ==> (forall q0 ..)
   a later obligation names the claim in its prior (86):
                                    invariant (((..)) && (v_g__0 ? (forall q0 ..) : true)) ==> (!(..overflow..))
b) `check` and do-once under an arm or `||`: split, one assert each; a bare bool guard is NOT parenthesised
   st5/fqp_check_right_of_or.vpr:66 assert (!v_g__0) ==> (forall q0 ..)
   st5/fqp_check_arm.vpr:66         assert v_g__0 ==> (forall q0 ..)
   its marked rows (67, 68)         assert forall q0: Int :: {..} ((range && !(!(..))) && v_g__0) ==> acc(loc(block_of(v_a__1), q0).v_int, wildcard)
   st5/fqp_once_arm.vpr:66          assert v_g__0 ==> (forall q0 ..)          (do-once prints as a `check`)
c) the guard reads memory
   st5/fqp_check_heap_guard.vpr:73  assert (!(v_p__0.v_int > 0)) ==> (forall q0 ..)
   its permission rows (74, 75) stand WITHOUT that guard:
                                    assert forall q0: Int :: {..} (range && !(!(..))) ==> acc(loc(..).v_int, wildcard)
d) `pure` `ensures` with the quantifier on the LEFT of `||`
   shape/ens_left.vpr:40            ensures (!(((result >= 0) ? 1 : 0) != 0)) ==> (forall q0 ..)
   in pf_first__0__wf the framing row stands under PRIOR only, not under the clause's guard `!(res >= 0)` (lines 61 to 63;
   stricter: record 0086 item 8, the left side's rows are never under `!g`)
   (right of `||` and in an arm, shape/ens_or_right.vpr and ens_arm.vpr, the lint accepts them)
   left of `||` elsewhere (st5/fqp_check_left_of_or.vpr:66 to 70): rows without any `!g`, claim `(!v_g__0) ==> (forall q0 ..)`
e) `g || (forall .. && x)` (question 2229: the rows of `x` no longer hold the quantifier)
   loop invariant, ONE claim line:  runs/r2/inv_right.vpr:92  invariant (!(..c > 0..)) ==> ((forall q0 ..) && (x))
   the rows of x (90, 91)           invariant ((0 <= v_i__2 && v_i__2 <= 4) && (!(..))) ==> (!(..bounds of b[0]..))
   a later obligation (93)          invariant (range && ((!(..)) ==> ((forall q0 ..) && (x)))) ==> (..)
   `check` and do-once are split:   runs/r2/chk_right.vpr:74  assert (!(..)) ==> (forall q0 ..)
   the rows of x (75 to 77)         assert (!(..)) ==> (!(..bounds of b[0]..))   -- no `forall` in the guard

What may NOT appear (the lint must still refuse each):
- a quantifier under a `!`;
- on the left of a `==>` that is a guard of a claim or of a read's row (only the prior of a LATER obligation line may name an
  earlier quantified invariant, a) and e));
- in the condition of a conditional (`(forall ..) ? a : b`);
- as an operand of `==`, `!=` or `<==>`;
- in the guard of the rows of a sibling of the quantifier under `&&` (e)).
