# Audit A4 (M4.5e2 session 4): D3 (`cerastes_old(a[k])` under a binder in a loop invariant) and D2
(Saved by the orchestrator from the auditor's hand-back. Probes: copied from the scratchpad to build/m4.5e2/s4/audit-A4/
{site,gate,frame,d2,sil,tests,vir}.) Snapshot refs/tmp/e2-s4-d3a (44ee8ab3); worktree src identical; ~110 runs.

VERDICT: no blocking finding; no wrong program verifies. One should-fix answers check 3: THE ROW DECISION DOES NOT STAND.

1. SHOULD FIX (fail closed; check 3): the entry read's framing row tests the loop's CURRENT frame, not the entry state.
   lower.cpp:6821-6883 (inv_framing_any: disjunction over every place of the loop: parameter cells, cells of locals,
   loaded places eb_/lb_, heap places, written atoms, array and range places), 6703-6755 (inv_read_at: value and flag
   chains over the same places), 12317-12334 (old_ wraps the whole chain), 6899-6905 (the OLDFRAME text on that row).
   The premise "the loop's range places are exactly the requires range atoms of unassigned parameters" holds of range
   places only; other disjuncts appear inside old(...) (p_q__2 f8; v_x__2, block_of(v_b__4) f3; eb_3/lb_4__0 f11;
   v_q__2 && aw_v0__0 > none f12b).
   (a) frame holds but the entry state did not own the slot: EXIT 3. frame/f12b_given_eq.c (a trusted `get()` returns
   `q` with owns(*q), a trusted `eq(q, a + n)`, the invariant `q == a + n && owns(*q) && forall(same, a, n + 1)`):
   "Silicon reported invariant.not.established ... insufficient.permission, not a failed assertion" and
   "not.wellformed ... insufficient permission to access loc(block_of(v_a__0), q0).d_int". With `*q == *q` instead of the
   quantifier it verifies. The user gets a tool failure, not the permission line item 14 promises (invariant 7).
   f12_given.c (run-time q == a + n): same exit 3 plus pointer-comparison.
   (b) the requires owns the slot but the loop has no place: FALSE MESSAGE. frame/f15_assigned_other.c (b == a + n with
   owns_range(b, 1), `b = a;` after the loop): "permission: in oldeq: this loop invariant reads the entry value of a[k],
   which the function's requires does not own"; the requires does own a[n] through b's atom; without `b = a;` it
   verifies (question 237's pinned false alarm, now with a sentence the row does not test).
   NOT a soundness hole: Silicon checks permission in the old state (sil/oldperm.vpr: not well-formed / might not hold
   on entry / assert might fail, insufficient permission; control verifies); every hit condition inside old(...) is
   heap-independent (formals, ghost locals kv_/eb_/lb_/aw_, locals; a range atom's guard that reads memory is rejected,
   decision 0060 item 4), so old(hit ? read : dummy) == hit ? old(read) : dummy.
   RECOMMENDED: build the entry read's value chain, flag chain and framing row over ENTRY PLACES ONLY (the function's
   requires range atoms over the formals, assigned or not: item 12's shape); then the row is the OLDFRAME sentence,
   old(...) is well-formed by the precondition, (a) becomes a mapped permission row and (b) verifies. A separate
   assert-only line beside today's chain is probably not enough (f12b's second error is Silicon's own not.wellformed of
   the invariant). Tests: f12b (permission entry text), f15 (verifies), and a decision on f8 and f11 (entry-owned through
   a parameter's cell atom and through a loaded place; verify today; would become mapped false alarms under a
   ranges-only rule). Reachability of (a): needs a trusted callee that hands over a cell plus a way to learn its address.
2. Note (check 7): rules with no C test (each with a probe): entry flag row from C (gate/uninit.c: uninitialized ... reads
   the entry value of a[k], which the function's requires does not initialize); OLDFRAME row from C (frame/f10_pastrange.c
   -DONLYOLD); the gate's check arm (gate/gate.c -DG=20: old_outside_ensures at the CHECK line); a parameter without a
   requires range atom (misc.c -DP=1, -DP=2); an argument at an offset a + 1 (misc.c -DP=30); a pointer element (misc.c
   -DP=6). The address-taken branch of check.cpp:6253 is unreachable from C with its own text (&a makes a a cell: an
   earlier rule fires); only e2d3_old_address_taken_pointer_refused covers it. No VIR must-fail case fails because of
   the entry value alone (e2d3_inc_all_off_by_one fails with or without old); the tautology direction is caught only by
   the C test inc_all_second_invariant_wrong.c.
3. Note: the gate accepts more element types than reported: encode.cpp:15597 tests is_int() || is_bool(): enum, long,
   unsigned, unsigned char accepted and verify; write twins for enum, unsigned char, _Bool fail invariant-preserved;
   long, unsigned have no twin; no wrong result. State the accepted set in the record, or narrow.
4. Note (check 5): keep the order (the plain read's row first is true; after fix 1 the two rows test different things).
   The count per defect is not stable (frame/f6_guard.c -DNOTEST: two permission errors).
5. Note: Silicon goes on after a failed assert (--numberOfErrorsToReport 0; f6n); in f10 the identical second row is not
   reported (reading: Silicon assumes the failed assertion afterwards; not determined).
6. Note: lower.cpp:12225-12241 (old_in_invariant) does not check that fq_old_ was consumed; add an internal_error if it
   was not (backstop independent of routing).
7. Note: encode.cpp:14887 "a range atom written in an invariant: M4.5e2" is stale (item 14's fallback: M4.8; item 1's
   amendment: M8); selftest_cases45.inc:227 describes e2d3_unchanged_past_range as the framing row's while its expectation
   is the plain read's row.
8. Note: no inhale, assume or axiom added; none in the emitted Viper of inc_all and the five tutorial examples.
Checks: 1 lowering holds (21 wrong programs fail; old means function entry: misc.c -DP=15/16 fail invariant-entry);
2 site condition holds (a long list of assignment forms rejected with the M8 text; &a forms by an earlier rule; C++
references and [&] lambdas unsupported); 3 does not stand (issue 1); 4 gate holds (a[k], k[a], (a[k]) accepted; *(a+k),
a[k+0], a[n], a[k-1], nested old, a[old(k)], pointer element, hand-written old_ rejected with the new text; a check
keeps old_outside_ensures; three pins byte-identical); 5 keep; 6 D2 no reason to doubt (loc_inv is the tagged axiom
cerastes:axiom-ok 0033, prelude.cpp:216; ordering-only and difference-only draw the false permission); 7 present, gaps
of note 2. Reproduced: inc_all/twin, tutorial copies, selftest 4104/735/0 byte-identical to il/d3b/vir2, Silicon on
the nine e2d3 cases at their expected lines. Not run: run_tests, regen, check.sh, format --check.
