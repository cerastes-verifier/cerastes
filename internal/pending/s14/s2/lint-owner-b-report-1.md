# lint-owner-b, report 1 (S14 s2)

## Audit FL (ready for Commit 3)

**Outcome: the three false refusals and note 6 are fixed in `$W/scripts`. Part F's final corpus lints clean, and `KeptClassTests` is split (it was already over 10 minutes before Part F).**
[R] = run or read this session; [I] = inferred. `S` = `$W/build/s14/s2`.

### What changed (positive identification; nothing else was widened)
- [R] Ghost equality (`_kept_ghost_equality`, new `_kept_call`): besides a parenthesised group, a name or a number, the right side may be ONE call of a function in `_KEPT_OPERATOR_RE` whose `)` closes the line. Address functions are not admitted: the reader refuses a pointer-typed part (record 0077 line 131), so no bare address call is a ghost's value [I].
- [R] Zero-valued ghost: a line already read as entry or step is not counted as a reset (`and n not in done`).
- [R] `_KEPT_ANY_ROW_RE`: also `<= ((a == b) ? (2 * write) : write)` (record 0074 item 10). Unlike the auditor's prototype, `a` and `b` are `_ARG`, as `PRED_PERM_LE_ROW_RE` reads them (a cell's value too).
- [R] Note 6: renamed to `test_the_classes_stand_apart_from_the_others_and_change_contracts_scope_only`.
- [R] Fixtures `scripts/testdata/part_f/false_refusals/{x1_div,z7_zero,p7_two_good}` (**NEW, needs `git add`** with the rest of `testdata/part_f/`): his programs plus one comment line, emitted by `frozen/f2`, no Silicon. A subdirectory, so the mutant sweep does not run over them.
- [R] Three tests in `KeptUserWalkTests`, each with must-refuse mutants. All three fail against the unfixed lint.

### Split
[R] `test_lint_mutate.py`: the sweep is now `KeptSweep0Tests` to `KeptSweep3Tests` (every 4th mutant of the same list). `KeptClassTests` keeps the clean-fixture, every-class-occurs, minimum-count and shares-cover-everything checks. `run_selftests.py` needs no change.

| loaded workstation (load 25 to 75) | wall |
|---|---|
| before Part F (`HEAD` scripts), `KeptClassTests` | 1343 s (sweep 1134 s) |
| Part F + fixes, unsplit | 1577 s (sweep 1349 s) |
| split: `KeptClassTests` | 146 s |
| split: each of the four sweeps (3 units at a time) | 272 to 285 s |

### Proofs [R]
- `S/f2/vpr` + `S/f2/st` (22,069 files): clean (the one line is the no-MANIFEST note of `st`).
- Probe texts: every emitted text under `audit-fl/o`, `audit-f/{out,rout}`, `edg-backend-b/ops` is clean but the known rule of record 0074 item 15 (`the character .`). Before the fixes: 3150 problems over the same 297 files, after: 2547, all of the rest being that rule or altered texts.
  - `audit-f/el` and `el3` (55 files) are corpus texts with one `assert false` probe line and no map; without that line each equals a corpus text. `el2` and `v` are altered texts.
  - `audit-fl/{mut,tok}` (altered): the same accepted set before and after.
- `kept-*`: every mutant refused (the unsplit sweep to its end, and the four shares).
- `test_lint_viper.py` by class: 246 classes, 3063 tests, OK (`Check`, `Row`, `FnCheck` are helper classes, not tests). `test_viper_tokens.py`: 126, OK (1 skipped). `run_tests.py --check-headers`: ok.
- Not run: `run_selftests.py`, `run_tests.py` on tests, any Silicon. The other `test_lint_mutate.py` classes were not rerun after the fixes (they passed on my Commit E copy before them; the fixes read only texts with a walk) [I].

### Found, not fixed (the orchestrator's)
- [R] A false refusal on the BASE binary and lint too, so not Part F's: a function that holds a string literal and whose `ensures` hands back a list node's block is refused by "a holder's return rows stand just before the `goto l_end`" (record 0075 item 10 (i)), because fold-on-demand blocks stand between them. Program: `S/lint-owner-b/probe/globals.c`, `globals-base.vpr` (6 problems). No committed test has the form [I: the corpus lints clean]. Fails closed (`check.sh` red on a test of the form). Recommendation: pin it (M8).

## Commit E (question 1421): paused, not handed over for commit
The rule, tests, mutate classes and fixtures are built in the copy `S/lint-owner-b/scripts/`, now brought up to the fixed `$W/scripts`. Patch: `S/lint-owner-b/commit-e-lint.patch` (dry run applies). **It must land with Commit E's lowering, never in Commit 3**: it refuses the base's texts.
- [R] Proof so far (on the copy before the Audit FL fixes): his `vpr` 16,516, `st` 5,389 and `joint-st` 5,399 files clean; in the base's texts 174 methods (176 `return` tails, 144 files) are refused by the presence rule; in each of them the number of refused rows equals the number of blocks in his text. After the fixes: `ReturnUnfoldTests`, `ReturnUnfoldClassTests`, `LandingClassTests`, `KeptUserWalkTests` OK.
- Owed after the resume: `test_lint_viper.py` by class and the corpus on the final base; the full write-up (what the rule accepts, the `s9.md` sentences).

## Counsel calls
None.

## Processes
None left.
