# lint-owner-L5: the lint of F5 (record 0087 items 2 and 4)

## Outcome
Done. `lpb_`/`lob_` rules, tests and `cg-` mutant classes are in W/scripts/{lint_viper,lint_mutate,test_lint_viper,test_lint_mutate}.py (612 lines added, none removed; no existing assertion, fixture or `expect:` line changed). Not committed. Not taken from 2L.patch: `hdb_`, `nul_`, fill flags, `lint_bound_exemptions` (no mutant of these forms survives without it).

| what (frozen f5a) | result |
|---|---|
| f5a/vpr and f5a/st (26211 files, final lint; none has a `lob_`) | 0 findings; the 1 problem is st's missing MANIFEST |
| F5 programs: il-analyst-P5/all + st lown_taken_* (74 files) | same, 0 findings |
| the 47 new `owning_field_loop_taken*` tests and example, emitted with regen_vpr.py (78 files, 54 with ghosts) | 78 clean |
| `cg-` mutants: 74 files (53 carry) / 78 files (54 carry) | 1769 / 1682, 0 survivors, all refused by the new rules |
| ablation, each of 30 conditions removed (ablate.py; control passes) | each fails CarriedGhostTests |

## Rules
One assignment of each ghost in one run before the `while`, one after the site's rows at the body's end; both conjuncts once; the site's own `guard ==> p != null`; no entry ghost or `vsb_` for that site; `lob_` only as the guard of a place or of an invariant-read row, `lpb_` only inside it; never in `inhale`/`assume`.

**"Only in a loop with a user's site": the text cannot show it** (a user's site has the rows and messages of an automatic one). What it does check (new): some block token clause of that loop reads its pointer under `lob_`.

## For the audit: where the lint is looser than F3's (both needed by emitted files)
1. **A chain of places:** where a layer's guard fails, the next layer `(G && ((A == B') && true)) ? A.f : ..` of the same cell, ending in null/0/false (two carried sites: two_*; two `owning` members: second_*).
2. **`B` need not have `A`'s member path** (second_*: `*v`'s cell 0 against `lpb`'s member 2). In exchange the loop must hold a field at `B` (F3: only "where it holds any"), in read and check rows alike.

The whole-consequent row `assert G ==> (lob && ((A == B) && true))` is needed: 45 of the 53 carried files (e.g. f5_pos, c2m_ok, doz_ok).

## Not seen by the lint
The case splits' place under permission after the loop; the order of the two sites; `v`'s site without `wef_` (the current lint already accepted it); which held member a layer compares (a wrong one loses a place: fails closed).

## Run / not run
CERASTES_JOBS=1. Classes: CarriedGhostTests (10), CarriedGhostClassTests (3), test_lint_mutate Generation/Verdict/Witness/Lend/GroupLoop/Joined/HeapSnapshot, test_lint_viper -k GroupLoop/Abp/Ghost/LoopEntry/Carri (206): all OK. **Not run:** the two whole suites, check.sh, run_tests.py, Silicon. No counsel call. Nothing of mine is running.

## Touched outside S21's column
`_lint_vpr_once` (one added call; the plan lists it as shared); lint_mutate's `CLASSES`, `CG_CLASSES`, `cg_mutants`, one dispatch in `generate`; tests appended. New lint code stands before `lint_abp_ghosts`.

If the audit's repair moves a form: lint the new emission, then `lint-owner-L5/mut.py <dir> 0 1 1` (CERASTES_JOBS=1).
