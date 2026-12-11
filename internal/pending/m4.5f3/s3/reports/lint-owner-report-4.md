# lint-owner report 4 (M4.5f3 session 3, Audit GL2 should-fix 1 and note 4): built, gates green

Outcome: both items built in `scripts/lint_viper.py` with twins in `scripts/test_lint_viper.py` (`GhostValueTests`, `GhostLocalTests`-style residue test). Gates: `test_lint_viper.py` **2213 tests OK** (was 2212: +1 test; the residue test grew 7 spellings), `test_lint_mutate.py` 59 OK, `test_viper_tokens.py` (CERASTES_TOKEN_CORPUS=g1/run2/vpr:g1/run2/selftest) 118 OK; `lint_viper.py g1/run2/selftest/*.vpr`: 4410 files clean; `lint_viper.py g1/run2/vpr`: 4 problems, the 4 MANIFEST lines only, 0 refused files; differential against base (`git archive 6cbd327f`, lintcmp): 29482 files, **0 newly refused, 0 new-not-in-base lines**, 126 "gone" lines (same as report 3). Outputs in `build/m4.5f3/s3/lint-owner/`: `full_tests4.out`, `tlm4.out`, `tvt4.out`, `g1c_selftest.out`, `g1c_vpr.out`, `lintcmp4.out`. Nothing committed; no process of mine runs. [R]

## (1) Cell-read rows compared with whitespace removed only (Audit GL2 finding 1)
- `_assert_run_norms(src, lineno, exact=False)` gained `exact`: with it the run's texts are `_squash`ed (whitespace removed), not `norm_viper`ed. `ghost_cell_reads` uses `exact=True` and compares `_squash(row)`; so a grouping parenthesis counts. Probes `l08d` (d row over `(offset_of(a) + i) * 0`) and `l08` (both rows) are now refused at the assignment line; the docstring says so. [R: lint_viper.py ~17189, ~17207, ~17226]
- The encoder's own shape passes: `ghost_loop_prefix` fixture (rows 132-133, read 134) is clean in the new twin test and in the g1/run2 corpora. [R]
- Consequence to know: the auditor's `l08c` (rows regrouped to `+ (v_i__2 * 0)` over a read `+ v_i__2 * 0`: the same cell by arithmetic) is now refused too. The encoder writes the read and the rows from one text, so this is fail-closed only; there is a twin that pins it. [R]
- **Not done: the `pf_` callee-row comparison (Audit GL2 note 1).** It is not the one-line change: `ghost_pf_rows_problems` substitutes the arguments as `(a)` (so `sq_len((sq_empty())) > 0`), while the encoder writes `sq_len(sq_empty()) > 0` (fixture `ghost_init_callee_requires` line 58). A squash comparison would refuse the encoder's own row. Making it exact needs a rule for when the encoder parenthesises an argument (a change in the substitution, then a check against `apply_check` in the encoder). It fails closed and Silicon checks the precondition at the application itself (auditor note 1), so I left it, per the task. [R: lint_viper.py ~17250, fixture]

## (2) Residue words on a word boundary (Audit GL2 note 4)
The G4 residue check (~17451) is now `perm` or `pg_...` followed by `(` or whitespace (as before) OR `old|forperm|unfolding|acc|wildcard` with `(?<![\w$'])` before and `(?![\w$'])` after. So `wildcard)`, `wildcard,`, a trailing `wildcard`, `old[`, `(acc)`, `f(unfolding, 1)`, `(forperm)` are refused. Fails closed in both directions: the boundary is the only change; `v_old__1`, `x.v_acc` and the like stay untouched (`_`/`'` count as word characters). Seven new spellings in `test_old_and_state_words_stand_on_no_line_that_a_getter_owns`. [R]

## Twins
- `GhostValueTests.test_a_cell_rows_text_counts_its_grouping_parentheses`: clean control (all three lines `+ v_i__2 * 0`), l08d shape, l08 shape, perm-row-only regroup, same-cell regroup (refused), whitespace variant (clean).
- Seven residue spellings added to `test_old_and_state_words_stand_on_no_line_that_a_getter_owns`.

## Mutants (by hand, each run against `GhostValueTests`; file restored and `cmp`ed after each) [R]
- Cell rows back to `norm_viper` on both the run and the row: killed (1 failure: the new twin).
- Run back to `norm_viper` only: killed (3 failures). Row back to `norm_viper` only: killed (1 failure).
- Residue back to `\s*[(\s]`: killed (7 failures). Each word dropped from the residue alternation: old 5, forperm 2, unfolding 2, acc 2, wildcard 4 failures; all killed.

## Notes
- The differential ran with `--jobs 2` (two lint processes, so up to two `java`), not one; the machine was otherwise quiet. I did not restart it.
- Files changed: `scripts/lint_viper.py`, `scripts/test_lint_viper.py` (and the fixtures of report 3, unchanged). Scratch: `build/m4.5f3/s3/lint-owner/lint_viper.good4.py` (copy of the final lint). `python3 scripts/run_tests.py --check-headers`: 8982 of 8982 headers ok. State: `build/m4.5f3/s3/lint-owner-state.md`.
