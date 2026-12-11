# lint-owner #2, report 3 (M4.5f3 session 2): Audit B2's three lint issues

Outcome: **issues 1, 2 and 3 are fixed in `scripts/lint_viper.py`** (nothing committed). Issue 1 restores the base lint's per-occurrence
count; issue 2 narrows the length clause; issue 3 admits all 10 refused real programs of the auditor's `corp/` (0 of 95 refused now; the
only message is the directory's `no MANIFEST`). Gate results: see "Gate" (all [R] below are runs of this session, scratch under
`build/m4.5f3/s2/lint-owner3/`). One deviation to flag: **two existing lint unit-test lines of this session's own uncommitted
Part B tests had to change** (item "Deviation" below); no `expect:` line, golden, tool verdict or Viper output was touched.

## Issue 1: the `__wf` framing rows (`lint_viper.py:8600-8640`, the block that ends `if not guard_copy:`)

- The key `(line, conjunct, old, text, guard)` and `seen_contract_apps` are gone: **every occurrence of an application adds its guards** (the
  base lint's count), except the **guard copy of a `pure` application**, identified positively [R: code]: the conditional stands as the
  first argument of `sq_in(` (plain, or under `old(`), is followed by `, lo, hi) ? pf_...(` (`lo`, `hi` integer literals, the callee a
  `pf_` name by `PF_NAME_RE`), and the text after `pf_...(` is the same conditional (`norm_viper` equal). The argument copy counts as
  usual.
- Twins [R]: the auditor's seven deletions (`wd.py` of the audit: `w1b` x2, `w1c`, `w2`, `w3`, `w4` x2) all **refused** with `has no row
  prior ==> ...` by the final lint (`lint-owner3/wd.py` output), and the five real files clean. In `test_lint_viper.py`:
  `FramingRowCountTests` (new; fixtures `wf_rows_w1b_int_only`, `wf_rows_w1c_int_only_held`, `wf_rows_w2_seq_req_two_priors`,
  `wf_rows_w3_seq_old_ens_two_priors`, `wf_rows_w4_seq_ens_held_then_unheld`, Audit B2's real output unedited): the files clean, the seven deletions
  refused, a repeated row accepted, and three twins that make the guard copy a second application (the argument copy without `old`, the
  guard no `sq_in`, the callee no `pf_`), each refused with `has no row prior ==> p_s__0==p_s__0` on `seqb_stack_reverse.vpr:114`.
  Two old test names were renamed (`..._per_distinct_application...` -> `..._per_occurrence_but_the_guard_copy`), bodies unchanged and still pass.
- Real files [R]: `seqb_stack_reverse`, `seqb_entry_sum_wrong` and all fixtures clean; the 3 `seqb_entry_sum_wrong` row deletions still refused.

## Issue 2: the value clause (`lint_viper.py:5362-5366`)

A length operand (`sq_len(g(link))`) is now compared with `("int", text)` only and a text that does not start with `-`: not another
length, not an integer getter, not a negative constant (the reader's `len_ok`, record 0074 item 3) [R]. Auditor's `lint/m/V04_*`, `V04b_*`
refused (`runm.py V*`: V04 and V04b refused at the three sites; V00, V20 identities clean; V14, V15 (a clause or fold row deleted) and V28
(getter against getter, which the reader accepts) are the auditor's accepted notes 3 and 4, unchanged). Twins: `ValueClauseLengthTests` (new):
all three sites of `seqb_len_clause.vpr` with `< sq_len(..)` and `< (-1)` refused at line 73, and nine clauses through
`_pred_value_clause_problem` (accepted: `< 2147483647`, `< 0`, `== 5`, `0 <= len`; refused: `< (-1)`, `(-1) < len`, len against len, len against an integer
getter in both orders).

## Issue 3: the getter value (taken; fits)

Changes [R: code `lint_viper.py:7820-7870`, `7916-8010`]:

1. `_guarded_unit_problem`: a unit `(x != null) ? X : d` may be an **argument of a call** the printer writes its arguments bare in, by the
   table `_UNIT_CALLS` (call -> default, positions, arity) and `_enclosing_call(head)`: default `sq_empty()` as the first argument of `sq_take`,
   `sq_drop`, `sq_at`, either argument of `sq_cat`; default `0` as the argument of `sq_one` or either of `c_div`, `c_rem`, `c_udiv`,
   `c_urem`; the tail after the default is `,` after a non-last argument and `)` after the last. The old rule "any call whose argument
   follows a `,` with default `sq_empty()` and `)`" is replaced by this table (positive: the callee is named).
2. `_seq_value_ok`: integer expressions are literals, leaves (bare over a predicate that is not nullable, a unit over a nullable one; the scalar
   pointee `x.v_<t>` too), `+`, `-`, `*` of such (the expression reads at least one leaf: the front end folds constants), `c_div|c_rem|c_udiv|c_urem`
   of two, `c ? i : i`; conditions are a null test of `x` (nullable only), a `bool` leaf (`false`-defaulted unit), `!`, `&&`, `||`, or a comparison
   `== != < <= > >=` of two integer expressions; a conditional `c ? v : v` of sequences stands over a predicate that is not nullable as well.
   `true`/`false` literals as conditions stay refused (an existing test pins `true ? ... :` refused).
3. All 10 of the auditor's refused programs are clean; each is a fixture now (`seqg_*`, the b3 encoder's output copied unedited from `audit-b2/corp/`).

Twins [R]: `SequenceGetterValueShapeTests` (new, 6 tests): the 10 files clean; units refused in the wrong position, with the wrong default,
or with the wrong tail (`sq_take(0, U)`, `sq_drop(1, U)`, `sq_at(0, U)`, `sq_in(U, ..)`, an integer unit in `sq_take`, `sq_cat(U)`,
`sq_one(U, 1)`); the admitted operations and comparisons (`c_rem`, `c_udiv`, `c_urem`, `c_div(2, U)`, `-`, `*`, `(-1)`, a conditional integer, `&&`, `||`, `!`, `==`,
`!=`, `<=`, `>=`, `<`); refused: `/`, `==>`, `+ p_n__0`, a leaf not under its guard, a call to `pf_`, a pointer leaf, a leaf of another name, `true` default of a
`bool` unit, a `bool` leaf as an integer, an integer leaf as a condition, `== null` as the unit's guard, `c_zz`, `c_div(1, 2)`, `0 + 1`. Plus
`SequenceApplicationShapeTests.test_a_getter_over_a_predicate_that_is_not_nullable_holds_no_guarded_application`.

**Deviation (two existing lines of this session's uncommitted tests, none on `main`).** Issue 3 admits "arithmetic on a leaf": the Part B test
`SequenceApplicationShapeTests.test_a_value_has_only_the_parts_of_the_grammar` asserted `sq_one(<leaf> + 1)` refused (line 80 of `seqb_getter_box.vpr`). I changed
that one mutation to `sq_one(<leaf> + p_p__0)` (still refused, same fragment, same line) and wrote the reason beside it; `sq_one(0 + 1)`
and `true ? ... :` in `EmittedSequenceGetterTests` stay refused because I kept the grammar narrower (an operation must read a leaf; no `true`/`false`
conditions) rather than change them. Nothing else of an existing test changed. If you want the old line restored, issue 3's arithmetic admission must go.

## Mutation battery (`lint-owner3/srcmut11.py`, `srcmut12.py`; test classes FramingRowCountTests, ValueClauseLengthTests, SequenceGetterValueShapeTests, SequenceApplicationShapeTests, SequenceValueClauseTests, SeqGetterTests, EmittedSequenceGetterTests)

about 55 mutants of the new code (srcmut11: 45, srcmut12: 10): **all killed** after closing the survivors with twins. First-run survivors and what closed them: `c_div first only` -> twin `c_div(2, U)`;
`tail either` -> `sq_cat(U)`, `sq_one(U, 1)`; `cmp ops any` -> the check was equivalent (`_split_cmp` returns only the six operators), removed from the code;
`bool leaf kind`, `unit guard` -> the three twins `p.v_bool`, `leaf ?` , `(x == null) ? leaf : 0`; `value ternary non-nullable` -> the guarded application over `p_s__0`;
`callee any name` -> the regex was redundant with `PF_NAME_RE`, now only `PF_NAME_RE` decides and the twin `? pg_zz__9(` kills the mutant; `c_ reads a leaf` -> `c_div(1, 2)`; `true literal condition` killed by the old test.
Not mutated: `_enclosing_call`'s bracket handling (a dead path for the encoder's text) [I].

## Gate

- `lint_viper.py build/m4.5f3/s2/b3/vpr`: **10304 files clean** (`gate_vpr_final.out`, 12 min, started after the last change to the lint).
- `lint_viper.py build/m4.5f3/s2/b3/selftest2/*.vpr`: **4384 files clean** (`gate_selftest_final.out`).
- the auditor's `corp/` (95 real files): **0 refused** (only the directory's `no MANIFEST`) [R].
- `test_lint_viper.py`: **Ran 2174 tests, OK** (`full_tests2.out`; the run started a minute before my last three twins, which I ran on their own class afterwards: `SequenceGetterValueShapeTests` 6 OK; the first full run of this session, before the `reads`/`true` narrowing, had the 3 failures named under "Deviation").
- `test_lint_mutate.py`: **59 OK** (`mutate_tests.out`). `test_viper_tokens.py` with `CERASTES_TOKEN_CORPUS=build/m4.5f3/s2/b3/vpr:build/m4.5f3/s2/b3/selftest2`: **118 OK** (`tokens.out`).
- Not run: any verifier run (I started no `cerastes verify`; the lint is Python only); `scripts/run_tests.py`; the harness self-test (not touched).

## Handoff list

- Issue 3 is done for the ten shapes found; **the encoder's other value shapes are unknown** (a getter's value built of `sq_of_range`-like or `pure` calls is refused by
  the "no pure function" rule, correctly). The corpus of 95 real programs is the evidence; a further real shape the lint refuses is refused at its value line, fail closed.
- The accepted notes of the audit (3 to 6) are untouched.

## Files

Changed: `scripts/lint_viper.py`, `scripts/test_lint_viper.py`. New fixtures (each with `.map`), `scripts/testdata/predicates/`: `wf_rows_w1b_int_only.vpr`,
`wf_rows_w1c_int_only_held.vpr`, `wf_rows_w2_seq_req_two_priors.vpr`, `wf_rows_w3_seq_old_ens_two_priors.vpr`, `wf_rows_w4_seq_ens_held_then_unheld.vpr`, and `seqg_{a1_a1_arith,a1_a1_bool_pay,a8_l3_at_nested_nobound,a8_l4_drop_nested_nobound,a9_e2_scalar_pointee,a9_e3_two_leaves_cond,g10_nested_cond,g12_take_tail_lit,g1_snoc,g7_arith_leaf}.vpr`.
State: `build/m4.5f3/s2/lint-owner-state.md`. No process of mine is running at hand-back [R: `ps` over python/lint/unittest names empty].
