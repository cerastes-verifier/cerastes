# lint-owner, S15 session 7, report 1: the lint of a loop's written atom (Audit WL: B1, B2, S1, S2)
State: files final in S/lint-wt (uncommitted). The two whole suites are NOT run (yours: `bash S/tools/lintsuites.sh S/lint-wt S/lintsuites2 16 10`). counsel: no call.

## Silicon on S/audit-wl/half_m_mutant.vpr (one run, memrun, pinned Z3, the tool's flags, 4 provers)
It VERIFIES: "Silicon finished verification successfully in 11.27s", rc 0 (S/lint-owner/sil/). The text is hand-mutated, not the tool's: it is what a lowering with B1's fault would write for
a program that must fail (audit-wl/src/half_m.c). So the lint was the only net; it now refuses the text (12 problems). The unmutated text was not run through Silicon.

## Changed (S/lint-wt/scripts)
- lint_viper.py: new `_aw_row` (replaces `_perm_rows`: a row is `assert [G ==>] (perm(X) >=|== A)` and nothing else, A compared whole). `_written_const_body`: which cell atom owes share rows = snapshot
  `perm` AND the map's messages of the rows naming it say "without owning" (a `reads` atom says "the permission to read"; a map that says neither: the rows decide, as before); the leaf must be `const` by the word.
  Entry share row: beside the `while`, before the atom's positivity row with only asserts between. Back edge: two lines after the atom's `>= aw` row, same guard; the entry's guard the same; a non-empty guard
  must be the positivity row's guard or its first conjunct. `_written_const_arrays`: the share row is the whole line and the member's two marked rows are the next two lines; only the member's own `acc`s
  (receiver and field) lose the amount (B1). `lint_written_const` takes the map entries. Block comment updated.
- lint_mutate.py: classes `cm-aw-elsewhere` (B1), `cm-aw-share-amount` (B2), `cm-aw-share-all` (S1), `cm-aw-share-guard` (S2).
- test_lint_viper.py: 6 tests in ConstWrittenAtomTests. test_lint_mutate.py: the class list, the new fixture.
- New fixture testdata/part_sp/cm_aw_two_arrays.vpr(.map): the auditor's w4 text of half_m.c (paths made `t.c`): a lint-clean text of a program that fails in Silicon by the audit's reading.

## Mutants: all refused (8 fixtures, 310 cm-aw mutants); each new class is red with its rule off
| class | mutants | unrefused with the rule off |
| elsewhere | 13 | 5 (B1 off) |
| share-amount | 32 | 20 (B2 off) |
| share-all | 5 | 3 (S1 off) |
| share-guard | 138 | 20 (guard rule off), 8 (array adjacency off) |
Over the 305 audit texts with a written atom (lint-owner/bulk.py: every/one share row gone, entry only, back only, `|| true`, all under `false ==>`): 1428 mutants, 0 unrefused.

## Right texts
- S/audit-wl 311: the same 20 flagged as before (names unchanged), none new.
- S/w4/vpr with a `cerastes:const-leaves` word: 522 texts (47 with written atoms), 0 flagged.
- Classes run: ConstMemberTests, ConstLeafTempRootTests, ConstArrayLeafTests, ConstWrittenAtomTests (45 tests OK); CmAwClassTests, CmClassTests, CmCarrClassTests (OK).

## Stays open (audit's m1..m7 again: 24 clean mutants, none new against the old lint)
- N1: no rule reads the liveness amount `aw_l`. N2: rows of a mutable scalar leaf are not read. N3: a wrong structure's root word with its type word is believed (two faults).
- Place rows weakened/dropped, a place's marked row at another amount, the positivity guard, an invariant guard naming another block, a mutable scalar's invariant at the array's amount: lose knowledge or
  fail at another row, by reading.
- S1's limit: a lowering that drops the share rows AND words the atom's rows as a `reads` atom's is not seen. S2's limit: a wrong guard written on every row of the atom, positivity included, is not seen.
- One message change: a mutable leaf taken by `perm` now gets the "no word names" refusal beside the old "asks `write` .. takes it at".

## Not run
The two whole suites, run_selftests.py, check.sh; Silicon beyond the one run; no run of the lint over the regenerated texts that carry no `const` word (the rules return at once there).
