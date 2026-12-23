# lint-owner-c report 1: the copy of a table (step 1), 2026-12-23T15:48Z

## Outcome
Done. The lint takes the two value rows of the trusted copy `copy_arr_fn_*`; the four Viper files that hold such a method (`fnptr_tab_struct_array_init{,_hole}`, C23 and C++20, under `c6/vpr`) lint clean [R].
`test_lint_viper` whole in 6 shards: 2,821 tests OK; `test_lint_mutate` whole: 126 OK; `run_tests.py --check-headers`: 12540 ok [R: `lint-owner-c/shards/`]. Not run: Silicon, `run_tests.py` tests, `test_run_tests.py`, `test_viper_tokens`.

## The rule (`lint_viper.py`, new `fn_copy_rows`, used by `lint_fn_cells`)
Exempt from the quantified-row rule: exactly the lines `d.v_t == old(s.v_t)` and `s.v_t == old(s.v_t)` of a method that `is_pinned_array_copy` accepts whole (the integer copy's rule, `array_copy_clauses(t)`:
header, formals, bounds, triggers, clause set), `t` the method's own suffix, so one field stands on both sides. Every other rule still reads those lines.
The diff: `lint-owner-c/step1.diff` (final; the auditor may read it).

## Tests and mutants
- `testdata/q76_elems/copy_member.vpr(.map)` (new; byte copy of the C23 Viper of `fnptr_tab_struct_array_init.c`); 3 tests in `FnptrElementTests`: accepted; another field (old side, new side, both), another or a fixed
  index, the other formal, swapped formals, no `old`, `!=`, a number, another bound or trigger; the row in another method, the method renamed, a precondition gone.
- The two refusal tests fail when the rule is weakened to "any `copy_arr_` method" (17 failures) or to "any `== old(` row" (19) [R: `lint-owner-c/weakened.py`].
- Mutant class `fn-copy-field` (both scopes; in `ELEM_CLASSES`); one test in `ElemClassTests`: every mutant refused at its own row.

## Siblings (rows, matrices, structure elements)
`copy_arr_<t>` is the only trusted copy (`lower.cpp:1686`, `8066`) [R]. Probes (frozen c6, no Silicon, `lint-owner-c/probe/`): a matrix member of function pointers copied with its structure, and a structure element of an
array assigned from another, lint clean [R]. A matrix of structures, and an array element initialized from a value, are rejected by the front end [R]. Copy through pointer parameters: not probed (my probe misspelled the contract).

## For the orchestrator (not mine to decide; nothing changed for it)
**An older false refusal of the lint, integers too (fail-closed):** `struct tab { int t[2]; }; struct out { struct tab s[2]; }; ... struct out a = {..}; struct tab c = a.s[1];` is refused at a copy's row: "`forall` outside the
shapes of decision 0059 ... the local `t__9` is bound to `loc(member(t__10,0), 0)`" (the source is named through two temporaries). `$S/m1-wt`'s lint refuses it too [R: `lint-owner-c/probe/vpr/struct_elem_int.c.c23.vpr:178`;
the function-pointer form `struct_elem.c.c23.vpr:194`]. No test has the shape. Recommendation: leave it, note it for M8 beside lint-owner-b's item 3.

## Files (for your `git add`)
`scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, `scripts/testdata/q76_elems/copy_member.vpr`, `.vpr.map`. No process of mine is left.
