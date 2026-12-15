# lint-owner report 1 (M4.5f3 session 5): the rows above a lemma call, compared with the callee's `requires`

Outcome: **done, with two stated limits.** The lint now compares the `assert` rows right above a lemma call with the callee's `requires` at the call's arguments (new rule G6, `lemma_row_problems`);
the four witnesses of the last report (B, C, D, E) are refused at their lines, variant A (the encoder's shape) stays clean; 12 new twins (and 5 existing tests' ops completed, below); 24 mutants of the rule, all killed; all proofs green
(table at the end). Files changed (nothing else, nothing committed): `scripts/lint_viper.py`, `scripts/test_lint_viper.py`, new `scripts/testdata/lemma_rows/` (two encoder files, their maps, README).
Time: 01:40 to 02:35 UTC 2026-12-15 (the design and twins took about an hour; the proof pass ran in parallel with the end of the work). Tags: [R] read or run this session, [I] inferred.

## 1. Survey [R] (`build/m4.5f3/s5/lint-owner/survey_cls.py`, over the 136 lemma files of `base/vpr` (c23 and c++20) and the 31 of `scripts/testdata/part_l`)

187 lemma calls. By callee formals (I Int, R Ref, S Seq, P Perm amount) and by whether the callee holds an atom-bearing clause ("opaque": `acc`, `perm`, instance, quantifier, getter, `pure` application, heap read):

| callee shape | calls |
|---|---|
| I, no atoms | 59 (+3 with no value clause) |
| S S (two sequences), no atoms | 38 |
| S, no atoms | 12 (+2) |
| R, atoms (a pointer the callee owns) | 41 (+2) |
| R S, atoms | 10 |
| I R S P, atoms | 5 |
| R P, atoms | 5 |
| R I P, atoms | 4 |
| R, no atoms | 4 (+2 with no value clause) |

Per line above a call (the run of `assert` lines; 703 lines): callee rows (the tail the rule compares) 205; ordinary-protocol rows of an atom-bearing callee (`perm(...)` rows 126, a pointer's use `(p != null) ==> perm(lvloc(...)) > none` 114,
the callee's pure atom lines and pointer well-formedness 134 "other", range-atom `forall` rows 20); cell rows `p != null`, `perm(p.v_t) > none`, `p.d_t` 54; the argument's own checks `assert !(( ... < lo) || (hi < ...))` (an overflow of `n - 1`, the `sq_drop` precondition `!((1 < 0) || (sq_len(s) < 1))`) 35;
`sq_in` rows of an atom-bearing callee 15.

What the record does not say, found by the survey (reported before any rule was written for it):
* **The head's own clauses are no row.** A callee's method head states, for its formals, `((lo) <= p) && (p <= hi)` of an `Int`, `sq_in(p, lo, hi)` of a `Seq[Int]`, `(none < amt) && (amt < write)` of an amount and the pointer's well-formedness; only the `sq_in` becomes a row of the call.
* **An atom-bearing callee's `requires` are written as separate clauses for the atoms' own pure lines** (`p != null`, `0 <= n`, `off + n <= len`: `ctest_unfold_steps.vpr` lines 66 to 70) and the call states them as the ordinary protocol's rows of its own form (`assert 0 <= t__1`, ...), so they cannot be compared clause by clause.
* **A clause that mixes atoms and values is restated with the atoms left out** (`ctest_locals_three_types.vpr` line 156: `(... ((0 <= 5) ? 1 : 0) != 0 ...) && (v_pv__1.v_int == 5)) && (sq_len(v_one__2) == 1 ...)`), not as the whole clause.
* **Rows of other kinds stand above the callee's, contiguous with them** (a `CERASTES_CHECK(k >= 0)`'s row right above a lemma call; an argument's overflow and `sq_drop` checks). So "none extra" cannot be enforced above the tail (see limits).
* **The argument's text in the row is as the emitter prints it there:** bare where the formal is an argument of an application (`sq_in(<arg>, lo, hi)` even for a conditional `(G) ? pg(x) : sq_empty()`; `sq_len(<arg>)`), the argument in parentheses as the operand of an operator (`((v_n__0 - 1) >= 0)`), an atom (name, field read, application) bare.

## 2. The rule (G6) [R: `scripts/lint_viper.py`, `lemma_callee_rows`, `lemma_row_problems`, hooked at the end of `lemma_call_problems`]

For the call `f(args)` of a lemma (G5's accepted shape), the **expected rows** are, in order: (1) per `Seq[Int]` formal, in formal order, the callee's own `requires sq_in(<formal>, lo, hi)` at the argument; (2) each other `requires` clause of the callee that is none of the head's clauses and reads no memory and holds no permission, instance, quantifier, getter,
`pure` application, `none`, `write`, `let`, `unfolding` or amount (a "value clause"), at the arguments, in the callee's order. Substitution is textual, as the emitter prints it (see above).
* **Callee with value clauses only** (no atom-bearing clause): the last *m* lines of the run of `assert` lines above the call are exactly the *m* expected rows, in order (whitespace aside, parentheses compared exactly). A mismatch is refused at the call line (naming the expected rows) and at every line of the run that stands where an expected row must (message: record 0074 items 16 and 19). A missing row (run shorter) is refused at the call.
* **Callee with an atom-bearing clause** (67 of the 187 calls): the ordinary protocol's other rows stand in the run, so the `sq_in` rows and the clauses its expressions lower to (`((...) ? 1 : 0) != 0`) must stand in the run as a subsequence, in that order; a missing one is refused at the call.
* A `Seq[Int]` formal with no `requires sq_in(<formal>, ...)` in the callee, or two, is refused at the call (fail closed).
* An implied clause is recognised by exact shape: an `Int` formal's standard C range, an amount's `none < a && a < write`, a `Ref` formal's well-formedness (with a structure pointer's member lengths). A user clause that has such a shape over a non-standard range is a value clause (twin `test_a_clause_that_looks_like_the_heads_range_of_another_range_is_a_row`).

## 3. Twins and results [R] (`LemmaCallRowTests`, 12 tests, before `InstanceMeasureRowTests`; fixtures: `testdata/part_l/` and the new `testdata/lemma_rows/`)

* Witness mutants of `ctest_cellarg_param.vpr` (row 57 / call 58): B (`>= 5`) refused at 57 and 58; C (row over another declared local) refused; D (row deleted) refused at 56 and 57 (the call moved up); E (`assert true`) refused at 57 and 58; also the row over the pointer instead of its cell, and the negated row: refused. **A (the consistent swap to another pointer local) is clean.** A row inserted between the cell rows and the callee's row is refused.
* Sequence fixture `lemma_calls_earlier` (rows 64 `sq_in`, 65 `sq_len == 2`, call 66): `sq_in` dropped, with other bounds, over another sequence, after the clause row, clause row with another value, dropped, both dropped, `assert true` for the clause row: each refused; control clean.
* Callee with two value clauses (a third `requires sq_len(p_x__0) <= 100` added to `first`): the right rows clean; the two rows swapped refused; one dropped refused; an extra row of another clause refused.
* Encoder files `check_then_lemma` (the arithmetic argument `n - 1`: the overflow check then the callee's row at `(v_n__0 - 1)`; a `CERASTES_CHECK` row right above a call) and `seq_drop_argument` (`sq_drop(...)` argument): control clean; each row mutated or deleted refused.
* Atom-bearing callees (`ctest_locals_three_types`, `lemma_arg_reads_consumed_instance`): the `sq_in` row dropped or over other bounds refused; a second user value clause added to an atom-bearing callee: its row must follow the `sq_in` row (clean right, refused out of order, missing, wrong).
* A callee without its `sq_in` clause; a clause of the head's shape over a non-standard range; the substitution helpers (`_wrap_actual`, `_substitute_actuals`) pinned.
* `test_the_rows_of_every_lemma_call_of_the_fixtures_are_the_callees`: no `part_l` file has a G6 problem.

Mutants of the new rule (`build/m4.5f3/s5/lint-owner/mutate_rows.py`: a copy of `scripts/*.py` per mutant with `testdata` linked, `LemmaCallRowTests` run; **all 24 KILLED** (re-run on the final code)):
M01 hook off; M02 strict mode off; M03 rows compared with `norm_viper` on one side; M03b `norm_viper` on both sides (grouping parentheses ignored); M04 only the last row compared; M05 `sq_in` rows dropped; M06 value rows dropped; M07 `sq_in` rows after the value rows; M08 argument always wrapped (even in an argument position);
M09 argument never wrapped; M10 atom-bearing callee compares nothing; M11 atom-bearing callee ignores the order; M12 no implied integer range; M13 any range implied (not only standard ones); M14 no implied pointer well-formedness; M15 atom clauses not detected; M16 an atom-bearing callee keeps every pure clause (not only `? 1 : 0`);
M17 a missing `sq_in` clause not reported; M18 row lines not reported; M19 call line not reported; M20 `ensures` read as `requires`; M21 alignment from the top; M22 an amount clause not implied; M23 no implied structure-pointer well-formedness. (Not mutated: the implied-range formal-type test `ftype == "Int"`, whose replacement cannot be told by a Viper the encoder writes.)
An earlier design of mine was dropped: a "no other row above the callee's rows" rule for callees of integers and sequences over name arguments (it refused `CERASTES_CHECK(k >= 0); lem(k);`, the encoder's own output, `check_then_lemma.vpr` lines 45 to 47), which is why the fixture exists.

## 4. Replacement for the sentence of record 0074 item 19's last paragraph

Replace "the row above a lemma call that states the callee's `requires` at its arguments is not compared with that `requires` (Audit MR note 7: a wrong or missing row is admitted; fail closed, since Silicon checks the precondition at the call itself and the driver refuses its `internal` row; `internal/notes/s9.md`)." by:

> the rows above a lemma call that state the callee's `requires` at its arguments are compared with them (session 5, rule G6 of the lint, `lemma_row_problems`): the expected rows are, in order, the callee's own `requires sq_in(<formal>, lo, hi)` of each sequence formal at the argument, then each other
> `requires` clause that reads no memory and holds no permission, instance, quantifier, getter or `pure` application (the clauses the callee's head states for its formals, a standard range of an integer, a pointer's well-formedness and an amount's bounds, are no row), at the arguments, each argument printed as the emitter prints it there
> (bare as the argument of an application, in parentheses as an operator's operand unless it is an atom). A callee with no other clause has exactly these as the last `assert` lines right above the call, in that order, none missing and none extra among them; a row that differs, is over another local, is `assert true`, is missing or belongs to a clause the callee does not have is refused
> at the call and at the line that stands in its place. A callee with an atom-bearing clause (an `acc`, `perm`, instance, quantifier, getter or `pure` application, and the pure lines of its atoms) has the ordinary protocol's other rows in the run too: its `sq_in` rows and the clauses its expressions lower to (`((...) ? 1 : 0) != 0`) must stand in the run in that order. Not compared (declared limits, fail closed since Silicon checks the precondition at the call and the
> driver refuses its `internal` row): the rows above the callee's (the cell rows of record 0069 item 12, a pointer's use, an argument's own checks, a `check`'s row, which cannot be told apart by position), and the restated part of a clause that mixes atoms and values (5 of the 187 calls of the corpus).

## Existing tests edited (five, all in `LemmaTests`; flag for the orchestrator)

The first full run of `test_lint_viper.py` with the rule failed 5 existing tests, each a `clean` case that changes a lemma call's arguments (to test the argument grammar) and leaves the rows above it as they were: Viper the encoder would not write, which G6 now refuses as designed. In each I added, to the same ops, the rows the encoder would write at the new argument;
the assertions (`clean`) and every other case are unchanged, and no `expect:` line of a C test is touched:
`test_a_getter_application_in_a_lemma_calls_argument_is_the_guarded_unit_over_a_held_instance` (row 156 `sq_in(sq_cat(unit, sq_empty()), ...)`), `test_a_lemma_call_has_one_argument_per_formal_of_the_formals_kind` (rows 62 and 63 over `sq_drop(sq_cat(...), 0)`),
`test_a_lemmas_requires_sq_in_is_the_range_of_one_of_its_sequence_formals` (row 62 with the callee's other bounds, two cases), `test_the_cell_of_a_pointer_variable_is_a_lemma_calls_argument_with_its_three_rows` and `test_the_lints_cell_placeholders_are_no_values_a_program_may_write` (row 57 at `v_p__0.v_int + 1`).
A consequence for the plan: any later `clean` fixture that edits a lemma call's argument by hand must edit its rows too.

## Limits (not done) [R unless marked]

1. **A row above the callee's rows is not compared.** Rows of other statements stand contiguously above (a `check`'s, an argument's overflow check; shown by `check_then_lemma.vpr` 45 to 47), so an extra `assert` line there is admitted by this rule (it is the older rules' to identify; I did not check that each is). An extra row *between* the callee's rows, or a row for a clause the callee does not have right above the call, is refused (tail alignment).
2. **An atom-bearing callee's mixed clause (atoms and values) is not compared**: 5 of 187 calls (`ctest_locals_three_types` line 156, `lemma_owning_field_member` line 109, ...). Reproducing the emitter's removal of the atom conjuncts would need its own rule (and is M8 material if wanted); the other clauses of those callees and the `sq_in` rows are compared.
3. A value clause of an atom-bearing callee without `? 1 : 0)` (a bare comparison) is not compared (the atoms' pure lines have that form, so they cannot be told apart); whether the corpus has one is not determined [I: user comparisons lower with `? 1 : 0`, so none is expected].
4. Not run: no verifier or Silicon run (the one `cerastes verify` was through the `silicon_timeout` hook, to produce `check_then_lemma.vpr`); `run_tests.py` not run.
5. The CLI/lintcmp/test runs use the final code except for one docstring-only edit of `scripts/lint_viper.py` (the header's G6 paragraph) made after they started; the 12 twins were re-run after it (OK).

## Proofs (one pass, at the end) [R]

| proof | result |
|---|---|
| CLI lint (token check) over `build/m4.5f3/s5/base/vpr` | `lint_viper: 10541 files clean` (`lint-owner/cli-base-vpr.out`) |
| CLI lint over `base/selftest` (4441 files by name) and the top-level files of `testdata/{part_m,part_l,predicates}` and the new `testdata/lemma_rows` (137) | 1976 + 2202 + 400 = 4578 files clean (`cli-selftest-testdata.out`) |
| `lintcmp.py --base <bc7b702e scripts/ + internal/decisions, git archive> --new scripts --jobs 4` over base `vpr` and `selftest` | TOTAL files 14982, newly refused files 0, new-not-in-base lines 0, gone lines 0 (`lintcmp.out`) |
| `scripts/test_lint_viper.py`, full | Ran 2293 tests, OK (741 s; 2281 before + 12; after the five existing tests' ops were completed; `test_lint_viper2.out`; the first run had the five failures above) |
| `scripts/test_lintcmp.py` | Ran 13 tests, OK |
| `scripts/test_lint_mutate.py` | Ran 59 tests, OK |
| mutants of the rule | 24 of 24 killed |

Processes: none left (checked with `ps`: no lint, lintcmp, test, mutate or java of mine; the `until` waiters ended). The lint's own JVM and the one `cerastes verify` (silicon_timeout hook) are finished. State file: `build/m4.5f3/s5/lint-owner-state.md`. Scratch: `build/m4.5f3/s5/lint-owner/` (`survey_cls.py`, `mutate_rows.py`, `mut/`, `base-tree/`, the outputs above).

