# test-mutator-e (M4.7 session 2, Part X): the mutation lane before Commit 2

You replace test-mutator-d (its context is full). Read first: `$S/briefings/common.md`, record 0076 item 8 (in the tree), record 0067
item 10 (what is owed before a commit), `$S/test-mutator-d-report-5.md` (its last section: the inputs, the scopes) and
`$S/test-mutator-b-report-4.md` with `$S/test-mutator-b/mut-owed-2.md` (how the lane of Commit 1 was read). Role `test-mutator-e`: report
`$S/test-mutator-e-report-<k>.md`, state `$S/test-mutator-e-state.md`, scratch `$S/test-mutator-e/`. Your files: `tests/**`.
**Machine share: 4 verifier runs (`--jobs 4`)**; keep an eye on `free -g` (6 GB available at least).
1. The FULL lane over Part X's new must-fail tests (98 tests, 1,059 mutants; their Viper in `$S/test-mutator-d/vpr/`, binaries
   `$S/frozen/x3/`), `--resume`, output under your scratch. Hand back only when it is done (about 55 minutes); never leave it behind.
2. Every unkilled NEW group one by one, as in Commit 1's lane: a twin that kills it (written from the record, both modes, run singly on
   `$S/frozen/x3/cerastes`), or the reason in one sentence (an equivalent mutant; a row another row covers; a row that repeats the loop's
   invariant). A group that shows a row nobody needs, or a wrong program that would verify without a row nothing tests: say it first.
3. `python3 scripts/run_tests.py --check-headers` and the twin rule after your files.
Report 1: the counts, the groups, the new files.
