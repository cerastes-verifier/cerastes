# lint-owner-2, S15 session 7: F1, F2 and the two small checks of Audit WL2
State: final in S/lint-wt (uncommitted). Whole suites NOT run (yours). counsel: no call. No Silicon.

## Changed (S/lint-wt/scripts)
- lint_viper.py, F1: an array atom with no guard and no array place: the positivity row without outer parentheses counts, and `invariant (aw < write) ==> (forall ..)` loses the amount's test like the guarded form (the third edit of fix_no3.py; without it the text stays flagged).
- F2: per positivity row only the nearest entry share row above it (rows alone between).
- Check (a): a cell held at an amount that no row states of an `owns` or a `reads` atom is refused (with a map only). Check (b): rows under a guard need the invariant holding the cell to stand under it. Both small; no right text newly refused.
- lint_mutate.py: "every row of one cell atom, the positivity too" dropped (class cm-aw-share-all) and under `false ==>` (cm-aw-share-guard). No new class.
- test_lint_viper.py: 4 tests in ConstWrittenAtomTests, 2 fixtures in NAMES. test_lint_mutate.py: the 2 fixtures in CmAwClassTests.
- New fixtures testdata/part_sp/cm_aw_unguarded (S/audit-wl2/src/y_make_rec.c) and cm_aw_two_atoms (y_two_excl.c), both lowered with S/frozen/w4 (same bytes as the auditor's), paths made `t.c`.

## Proof
- cm-aw mutants over the 10 fixtures: 477, 0 unrefused.
- Rule (a) off: 3 leaf-gone mutants unrefused; rule (b) off: 4 wrong-guard unrefused. The previous lint fails 4 of the 17 ConstWrittenAtomTests (the 2 new fixtures not clean, (a), (b)).
- The two new mutants over the audit's texts with a written atom: 522, 0 unrefused.
- Right texts: audit's 311: 20 flagged, the same names as before. 522 of S/w4/vpr: 0.
- S/orch/held/w4 + S/audit-wl2 (266): flagged 30 before, 8 now: x_box_item, x_pp_item (b/ and v/), x_malloc2_rec (b/, v/), x_malloc2_mix, z_x_malloc2_rec_nc: the N3 forms (untyped head, `free` after a guarded owns_block with an array member). The older committed lint flags them too.
- Tests run: ConstMemberTests, ConstLeafTempRootTests, ConstArrayLeafTests, ConstWrittenAtomTests (17 of this class OK after my last test edit; the other three OK in the run before it), CmAwClassTests, CmClassTests, CmCarrClassTests (OK).

## Stays open (for m4.8.md)
- F2's limit: two atoms over one cell under the SAME guard: a dropped share row of the second is covered by the first's (as before; such a clause is a double ownership, by reading unprovable).
- (a) does not see rows gone AND the rest worded as a `reads` atom's. (b) asks one invariant of the cell, not each. N2 (blanked positivity invariant read by its end), N3, N4 as the auditor wrote them.
- Exit rows of an array place after the last loop, and a mutable scalar's invariant alone at the array's amount: unchanged.
- F3 (a must-fail SOURCE test of B1's shape, S/audit-wl/src/half_m.c) is not a lint edit and was not mine: still owed.

## Not run
Whole lint suites, run_selftests.py, check.sh, Silicon.
