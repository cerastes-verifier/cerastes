# Audit WL2 (S15 session 7): the lint-owner's repair after Audit WL
Verdict: **PASS with should-fix**. Blocking: none. Lint only, no Silicon run, nothing edited outside S/audit-wl2. counsel: no call.
S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s7. Lines are of S/lint-wt/scripts/lint_viper.py, the same file as S/lint-v2/lint_viper.py (compared at the start and the end).
No wrong program verifies because of anything below, so "does the base verify it too" does not arise.

## The four items
- **B1 closed** (13098: receiver and field of the member). Left unrefused are only: exit rows of an array place after the last loop (clean at ANY amount, `write / 2` and `none` too, on the one text tried: an older silence,
  and the `ensures` asks the same), and a mutable SCALAR's invariant alone at the array's amount (Audit WL's N5). With that scalar's entry and back-edge rows changed too, an older rule refuses it.
- **B2 closed** (12851-12867: whole amounts; arrays 13071: the whole line).
- **S1 closed** for the case found (share rows gone, one or all, with or without the place rows). Its limit is a little larger than stated: see N1.
- **S2 closed**: guard, `|| true`, `!`, a block of its own, the share after the marked rows. Its limit is a little larger than stated: see N1.
Mutants of my own, on texts the lint-owner did not have: 22 texts, 2660 mutants: every one of B2 (540), S1 (372) and S2 (1368) refused; unrefused are 72 of B1's 314, all of the two kinds above.
(I stopped a sweep of 26 texts for time: 18 of them are counted here, with 4 of a second one.)

## Should fix
F1. **13072: a right text is refused when the array part has no guard at all.** The rule wants the positivity as `.. ==> ((av > none) && (ad > none))`; with no guard and no array place in the function the tool writes
   `invariant (aw_av0__0 > none) && (aw_ad0__0 > none)`. Then 13 problems. Programs: S/audit-wl2/src/y_make_rec.c (`struct rec *c = make();` with `ensures owns(*r)`, then `owns(*c)`), x_glob_rec.c and x_glob_mix.c (`c = &g`).
   The twin without `const` is clean, and so are base's texts of y_make_rec.c and x_glob_rec.c under the older lint. Older than the repair (lint-v1 says it too), but new with Commit 11. A test or doc example of this form cannot pass the lint.
   Change: `or lines[n] == f"invariant({av}>none)&&({ad}>none)"`.
F2. **13014: the entry's share row of ANOTHER atom counts as this atom's.** `(k <= 0 || owns(*c)) && (k > 0 || owns(c->in))` (y_two_excl.c, _rev, _i): two atoms over one cell under opposite guards;
   the first atom's row stands before the second's positivity row too, so "a guard that is not the atom's own" is a false alarm. lint-v1 refused these three as well, by another message; the older lint does not.
   Change: per positivity row, only the nearest such row above it.
   F1 and F2 tried in memory (S/audit-wl2/fix_no3.py): the texts named here are clean and all 310 `cm-aw` mutants of the 8 fixtures are still refused. The suites were not run on it.
F3. **No must-fail source test has B1's shape**, a mutable member of a `const` object under a loop's `owns(*c)`: none of the 22 `negative/const_mem_loop_owns_*` declares a `const` object. The lint-owner's Silicon run shows that
   the lint was the only net there. Add S/audit-wl/src/half_m.c as a must-fail test (by reading `permission` at the clause; its unmutated text was never run through Silicon: not determined).

## Notes (for m4.8.md: each needs a lowering fault, and a must-fail test stands behind it)
N1. The two limits, as they are. S2: not "every row of the atom" but the rows of ONE cell (three rows, value or flag) and the positivity row. S1: besides the `reads` wording, a leaf whose rows are ALL gone (shares, `>= aw`,
   positivity) is clean too, since no message then names the amount. Behind them: param_reads (entry), null_reads and guard_reads (back edge), array_reads and guard_reads_array. By reading, not run.
   Both close cheaply (tried in memory, `LIM=1`, on the 43 second-set texts and 30 guarded ones: no new alarm): refuse an amount that is neither `owns` nor `reads` when there is a map; ask that the invariant holding the cell stands under the rows' guard.
N2. Does the new code hide a row? The blanked share row is now the whole line, so nothing hides there. The blanked positivity invariant is matched by its END (13072): `G ==> acc(other, write / 2) && ((av > none) && (ad > none))`
   or `G ==> false && (..)` is clean. Harmless by reading: Silicon proves an invariant. The map category of a share row is not read, as for the older rows.
N3. Refused, and older: `owns(*x->it)`, `owns(**pp)` over a `const` scalar (no type word on the head), `free` after a guarded `owns_block` with an array member (without `const` too).
N4. Outside this diff: `*c = (struct rec){..}` and `a = b` with `struct rec { const int tag[2]; .. }` are accepted by the front end; gcc 15.2 refuses them. `a = b` gives the same text on w4, base and old; for the local the copy asks `write` of the frozen elements.

## Reproduced
- 311 texts of the audit: 20 flagged, the same names; 522 of S/w4/vpr: 0. New: 180 texts (7 structures, 4 loop forms, 7 roots): 0 flagged; 43 of other atom forms: 9 (F1: 2, F2: 3, N3: 4); 10 of the newest tests: 0.
- Rule off: `cm-aw-elsewhere` 5 of 13 and `cm-aw-share-all` 3 of 5 unrefused, as reported; with the rules on, 0 of 18.
- Not reproduced: the 1428 bulk mutants, the whole suites, the Silicon run on half_m_mutant.vpr. Not determined: that the programs of F1 and F2 verify (by reading they do; one Silicon run each settles it).
