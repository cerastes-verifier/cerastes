# test-mutator report 15: the Silicon mutation on Part A's new `error` twins (frozen/a4, 2026-12-10)

Outcome: **the plan's expectation "each new check row killed" is NOT met by this run: 328 of 429 mutants survive and 192 of 254 (class, row shape) groups are unkilled (the tool's own count, no `--new-vs`, so all are "new").** What does hold: all 52 bases equal their expected errors (none skipped), and every twin kills the mutant that drops its own subject row (51 of 52 by an `assert-dropped` or `clause-dropped` kill; the 52nd, `seq_measure_not_decreasing.c`, by hand, see tool gap 1). No `invalid` mutant. A real gap in a twin is not established by this run: the survivors read below are rows on the twin's line that the twin is not about. I changed no expectation and no test.

## The run [R]
- Binary: build/cerastes sha256 9b41de3d0922c6ef... = frozen/a4. Tests: the 52 files under tests/annotations/negative/seq_*.c with `// expect: error` (list: test-mutator/mut/error-twins.txt), Viper regenerated without Silicon for them into `test-mutator/mut/vpr` (`regen_vpr.py --only`, 104 files = 52 x 2 modes; the tool mutates the first mode of each test, `c23`).
- Command: `python3 scripts/viper_mutate.py --vpr-dir build/m4.5f3/s1/test-mutator/mut/vpr --jobs 5 --out mut/results.jsonl --summary --owed mut/owed.md <the 52>`; all classes (the default set), `--rows expected`, no `--new-vs` (no pre-part Viper to compare against). Started 21:32:10 UTC, ended 21:39:58 UTC, real 7m47.8s, user 34m54s, 5 workers (a lint run of the orchestrator's may have been beside it). 429 mutants (the `--count-only` count equals the run's).
- Files: results.jsonl (481 lines = 429 mutants + 52 bases), run.log, owed.md (192 unkilled groups, one example each), per-test.md (mutants/killed/survived per test), survivors-assert-clause.md (the 98 surviving assert/clause-dropped, conjunct-dropped, amount-raised rows with Viper line), manual/nodecr.vpr.

| class | mutants | survived | killed | invalid | mean CPU s |
|---|---|---|---|---|---|
| assert-dropped | 117 | 83 | 34 | 0 | 4.79 |
| clause-dropped | 37 | 15 | 22 | 0 | 4.61 |
| conjunct-dropped | 14 | 14 | 0 | 0 | 6.02 |
| bound-widened | 183 | 162 | 21 | 0 | 4.81 |
| amount-raised | 4 | 4 | 0 | 0 | 4.97 |
| guard-true | 74 | 54 | 20 | 0 | 5.09 |
(exhale-dropped and measure-dropped produced no mutant: see tool gap 1.) Kills by kind: verified 45, new 40, lost 12.
Unkilled groups by class (my recount with a coarser fold, 194 of 257): assert-dropped 68, bound-widened 65, guard-true 43, clause-dropped 9, conjunct-dropped 5, amount-raised 4.

## Reading of the survivors [I] (not a triage of every row: the per-test lists are in the files)
1. **Rows on the twin's line that the twin is not about (the bulk).** A twin fails for one row; `--rows expected` mutates every check row that maps to the expected C line, and dropping or loosening a row that holds anyway cannot change a verdict. Examples [R]: `seq_sum_wrong_bound.c` V67 to V71 (the `sq_at`, `sq_drop` and length rows of the body's one line; the failing row is the postcondition), `seq_reverse_wrong.c` V67/V68, `seq_row_forall_count_fail.c` V89 to V91 (the three length-conversion rows of `_take`/`_cat`/`+1`) and V92 to V98 (the exhale-side `forall` rows and two `amount-raised`). Such a row is killed only by a twin whose subject it is: e.g. the `sq_drop` bound row by `seq_drop_negative.c`/`seq_drop_past_len.c`. The tool matches groups on the WHOLE folded row, so `sq_drop(p_s__0, 1)` and `sq_drop(p_s__0, 0)` are different groups: this inflates the unkilled count. Re-run with a shorter `--shape-width` would show how many groups collapse onto a killed one (not run).
2. **`bound-widened` (162 survivors) on rows whose twin's failure does not depend on the boundary**: the mutated row is a bound that still fails (or still holds) after widening by one. Only a twin sitting exactly at the boundary kills it (`seq_element_range_off_by_one.c`, `seq_take_past_len.c` do; most others are not at-boundary twins by design).
3. **Constant rows** such as `seq_of_unsigned_negative.c` V77 `assert 1 != (-2147483648)` and `seq_at_empty.c` `0 < 0`: a row with no variable that holds can never be exercised; redundant by construction [I].
4. **Possibly real gaps, for the orchestrator's decision** (rows a Part A rule emits that no twin of this set exercises, and which are not constant): `conjunct-dropped` 14/14 survive, all in the `seq_row_index_*`, `seq_range_*` family (V102/V107 of `seq_range_wrong_len.c`, `seq_row_index_requires_fail.c`, `seq_row_index_invariant_fail.c`): the conjuncts of the pointer-reads-in-range assertion (offset, block length, permission) are not exercised individually; the `perm(...)` rows of `seq_row_index_check_fail.c`/`seq_row_owning_loop_fail.c` (15 assert-dropped survivors of kind `perm`) likewise. These rows exist from earlier milestones (the pointer-row rules, M4.5e1b), not from Part A: the Part A twins merely sit on their lines; I read them as old rows [I, not checked: no `--new-vs` baseline was available].
Never fixed by changing an expectation; no twin written (the brief asks to report).

## Tool gaps found (scripts/viper_mutate.py, mine, not changed)
1. **A Viper `function`'s `decreases` is not mutated.** `measure-dropped` only handles methods; the termination twins of PURE functions (`seq_measure_not_decreasing.c`: `pf_stuck__0`, error at the recursive call) get no mutant, and the tool names no such test on stderr either (run.log has only the table). Checked by hand [R]: dropping line 46 (`decreases sq_len(p_s__0)`) of `mut/vpr/.../seq_measure_not_decreasing.c.c23.vpr` (copy in mut/manual/nodecr.vpr) turns Silicon's one error ("Function might not terminate. Termination measure might not decrease", V49) into "finished verification successfully": the row IS exercised; the tool just cannot say so. It is the only termination twin of the set: `seq_measure_function_fail.c`, `seq_measure_pure_fail.c` and `seq_measure_loop_fail.c` expect `out-of-bounds` [R, head -1].
2. Only the first mode (c23) of each test is mutated (by design; stated in the docstring).

Processes: the lane finished; none left. Harness self-test (report 16) runs next.
