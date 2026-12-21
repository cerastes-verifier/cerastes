# lint-owner-668b report 1 (M4.6 session 9): Audit QL's items in `lint_held_lends`

S = build/m4.6/s9. All lints with `CERASTES_JOBS=1`. No `advisor` call. Nothing committed; no process of mine is running (the background chain ended: `chain.end`).

## Outcome
B1, should-fix 1/2 and 3 are done in `scripts/lint_viper.py`, with 3 new mutation classes and 4 new unit tests. Every mutant of all 19 `lend-*` classes (3475) is refused at its line with the rule's message; the three new classes are accepted when their check is ablated (except 5 of the 12 `lend-div-appended`, which other base rules still refuse: defense in depth, not survivors). Base corpora and the fix's real output lint clean. `rc_v3` and `rc_v4` of the audit are refused at line 117.

## Changes [R: scripts/lint_viper.py, `_held_lend_*`]
1. **B1, `_held_lend_bare_perm`** (called from `_held_lend_line`): `_held_lend_line` collects the line's heads that carry no chain (`bare`) and the places of its accepted chains (`chained`). A bare head whose place is in `chained`, in a cell the method holds a group of (liveness: any group in `live`; value/flag cell: a group row of its field), is reported ("is a lend amount of the place X without its terms, on a line where another amount of that place has them", with the rule's fragment "Amended in session 9"). Exempt: the left `perm(..)` of `assert perm(..) >= A` (head start equals the end of `assert `). A line with such a reason is not rewritten. "Same place" is the head's place text `x` (string equality; `loc(block_of(A), offset_of(A))` is not identified with `A`: not needed on the real output, and a different spelling is simply not seen, as before).
2. **Should-fix 1 and 2, `_held_lend_chain_operand_ok`**: the marked text keeps the printer's own pair (`(CHAIN)`); a chain next to `/` must be inside its own parentheses and a dividend: refused are `CHAIN` directly followed by `/` (bare dividend) and `/ CHAIN`, `/ (CHAIN)`, `/ ((CHAIN))` (divisor). Other operators were already outside the context alphabet (`+ - *`). Separate function so a twin can ablate it; separate message ("a lend amount stands next to a `/` only as its own parenthesized dividend").
3. **Should-fix 3**: the comment of `_held_lend_context_ok` says it reads where a chain stands, not the polarity of a condition (accepted with either polarity, as the base accepts any condition), and points at the operand check; a unit test pins both the behaviour and the sentence ("either polarity" is asserted in the function's source).
4. Notes only, no change (as briefed): should-fix 4 (call frame's closing parenthesis), the rows-versus-argument cross-line tie (auditor's `ro_rows_plain`), and the auditor's `rc_v8` (`<` turned `>` in a chain-in-condition) stay accepted: that is should-fix 3's stated behaviour.

## Mutation classes [R: scripts/lint_mutate.py `lend_mutants`, appended to `CLASSES`, so `LEND_CLASSES` includes them]
- `lend-perm-bare`: a chain replaced by its plain `perm(..)` while another chain of the same place stands on the line (145 mutants over the 20 fixtures; the auditor's rc_v3/rc_v4 are all-cells and all-liveness variants of it).
- `lend-paren-dropped`: `(chain) / N` to `chain / N` (9 mutants; auditor's 9 of 9).
- `lend-div-appended`: ` / 3` appended to a chain with no parentheses of its own (12 mutants; auditor's 12, of which 7 passed the whole lint before).
The 16 older classes' counts are unchanged (COUNTS of `LendClassTests` extended by the three).

## Proofs [R: files under $S/lint-owner-668b/]
- Mutants, real lint (`mut.py real`, all 19 classes, 3475 mutants): `mut-real-all.out`: bad 0 (every mutant has a problem at its line carrying "Amended in session 9"). Ablation of the new classes (`mut.py ablate`, the check replaced): `lend-perm-bare` 145 and `lend-paren-dropped` 9 accepted whole (no problem at all); `lend-div-appended` 12: the rule's message gone from all 12, 7 accepted whole, 5 still refused by the `Perm` local rule at the same or the next line (`... / 3` is not an amount form it reads).
- The auditor's texts (`t1.py`, `audit-ql-probes/ql/sil`): `rc_v3` and `rc_v4` refused at 117 by B1; `ro_pd` (rows and argument `chain / 2`) refused at 110, 111, 112, 114; `p1` (`perm - T / 2`) refused at 112; `rc_orig`, `ro_orig`, `orig` accepted and rewritten as before; `ro_rows_plain`, `ro_arg_plain`, `rc_v8` remain accepted (notes 4, should-fix 3).
- Real output of the fix: `real.py` (in process, `lint_held_lends` and the full Python-level `lint_vpr` where a map exists) on 364 files: `il-analyst-668b/lend` (196), `st/mc_*` (47), `st2/mc_*`, `q` (probes), and the 20 fixtures: 0 problems, 480 lines rewritten. CLI (JVM token stage too): `cli-lend.out`: `lint_viper: 196 files clean`; `cli-mc.out`: `47 files clean`. So B1 and the operand check refuse nothing the fix emits (every real chain line has chains on every `perm` of the place, the `assert perm(..) >=` left perm exempt: confirmed by the 0).
- Base corpora, CLI, JVM included: `cli-base-vpr.out`: `lint_viper: 12380 files clean (run 20261220T132846Z-1ebe0229)` (`$S/base/vpr`); `cli-base-st.out`: `lint_viper: 4701 files clean` (`$S/base/st/*.vpr`, the form of the base's own run).
- Unit tests: `HeldLendTests` 19 tests OK (4 new: `test_the_context_check_reads_where_a_chain_stands_and_not_the_polarity_of_a_condition`, `test_a_chain_next_to_a_slash_is_a_parenthesized_dividend_and_nothing_else` (tells `(chain) / 2` from `chain / 2` on marked text and on real lines; ablation makes the unparenthesized text read as `perm / 2`), `test_a_lend_without_its_terms_beside_a_chain_of_the_same_place_is_refused` (rc_v3-like, rc_v4-like and one-value-cell; ablated: whole text clean), `test_the_left_perm_of_a_holding_row_and_the_cells_the_method_holds_no_group_of_are_not_lends`; the sampled-mutant test and the function-name test extended). `LendClassTests` 5 tests OK (its CLI test takes `lend_cell_ro.vpr` too, so the `lend-paren-dropped` row exists).
- Audit QL's unit-test remark: the old accepted marked texts `CHAIN / 2` are now `(CHAIN) / 2` in the context test.

## Whole-file runs [R: `$S/lint-owner-668b/test_lint_mutate.out`, `test_lint_viper.out`, after the last edit]
`python3 test_lint_mutate.py`: Ran 103 tests in 463 s, OK. `python3 test_lint_viper.py`: Ran 2551 tests in 1696 s, OK (`CERASTES_JOBS=1`).

## Diff
`$S/audit-ql2.diff`: diff -u of the audited text (e27bfed6 + `audit-ql.diff`, in `$S/lint-owner-668b/audited/a/scripts`) against the current `scripts/` files (`audited/b/scripts` is a snapshot of them taken after the last edit). Files: `scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`. The fixtures `scripts/testdata/q668_lends/` are unchanged.

## Not done / residual
- Rows-versus-argument tie across lines (`ro_rows_plain`): no rule reads the rows against the argument (base level; note 4).
- B1 compares place text; a cell place spelled `loc(block_of(A), offset_of(A))` next to a liveness chain of `A` is not identified (none occurs in the real output).

## Processes
The chain (`chain.sh`) and its waiters ended; `ps` checked for lint_viper/java/z3 of mine below the report time.
