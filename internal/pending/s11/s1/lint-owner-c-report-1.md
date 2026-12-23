# lint-owner-c report 1 (S11 s1): the Commit 1 fix (Audit LA-r S1 to S3), 2026-12-22 ~03:10Z

S = W/build/s11/s1. [R] = output I produced this session.

## Outcome
- `S/c1/lint_viper.py` and `S/c1/test_lint_viper.py` are updated and Commit 1's fix is proved. sha256 bcb59589... and 9d908f09... [R]
- Diff against df905660 (both scripts and the 10 new fixture files): `S/lint-owner-c/c1fix.diff`.
- New fixtures for the cut, `scripts/testdata/s11/`: cell_chain_measure, cell_chain_measure_bad, cell_chain_guard, cell_chain_nested,
  cell_chain_nested_skip (each `.vpr` and `.vpr.map`; emitted by frozen/a1 from the auditor's probes, byte-identical to his Viper) [R].
- The tree holds Commit 1's text PLUS my step 2 on top: cut Commit 1 from `S/c1/`, not from `scripts/`.

## What changed
- S1: `_loop_of_line` binds every header line (`invariant`, `decreases`) to its loop. `measure_ok`, `guard_ok` lint clean;
  `measure_bad` with the arm removed on its `decreases` line only is refused; the auditor's next-loop-arm mutant is refused [R].
- S3: a chain no loop holds is refused with or without a cell arm. The corpora hold none in a method with a token ghost
  (base, a1, b1, vpr and st), so nothing is bound by name [R].
- One point beyond the text of S1: a chain on the `while (` line itself is now unbound, hence refused (before: taken for the NEXT loop).
  No corpus line has one [R]; a test pins it.
- The comment and docstring say what is judged: the cell disjuncts of each occurrence; not the range arm, not a clause whose chain is
  gone. It names `internal/notes/m4.8.md, "From S11"`: **that section is not in the tree's m4.8.md yet** [R].
- S2: tests for nested loops (inner entry rows bound to the outer loop: fails), chains on `assert` lines and on `decreases` lines
  (unjudged: fails) [R].

## Proofs [R]
- `test_lint_viper.py` whole, on exactly the c1 text: 2584 of 2584, 0 failed, 0 skipped (4 processes over the classes,
  `lint-owner-c/par_suite.py`, log `suite_c1fix.log`).
- Rule-only (`lint-owner-b/rule_only.py`) over base, a1, b1 {vpr, st}: 0 problems.
- The 356 arm mutants: 356 refused by `lint_cell_place_chains`.
- Weakenings (`lint-owner-c/weaken_c1.py`): body-first, assert unjudged, decreases unjudged, header = invariant lines only, unbound
  without a cell arm passed: each fails at least one test; the unweakened control passes.
- `format.sh --check`: 141 files conform. NOT run: `test_lint_mutate.py`, `test_viper_tokens.py`, the whole-corpus lint on this text
  (the rule is the only change).

## Step 2 (not finished; state file `S/lint-owner-c-state.md`)
- Done: the leak row's admission (`null_tested_alias`) and the binding (`carried_binding_problem`, `lint_carried_exemptions`: the whole
  term is `(G && (kt > none)) && (t == ...)` with G from the one token invariant of that kt and pointer in the loop whose own block holds
  the row). It refuses no line of base, a1, b1, il-analyst-b, testdata [R], so it stays in. 22-odd new tests; each weakening caught [R].
- T-L: 3213 mutants generated; every leak-row mutant (453) refused: 151 by the binding (no-null-test), 302 by the family [R].
- Not run: the whole lint over the other mutants and over the unmutated changed b1 files (waits for the running c1 corpus lint),
  Silicon, the whole suite on the combined text. Resume me, or a fresh instance from the state file.
- Existing `CarriedTermFamilyTests` put a loop-row message on a row outside any loop: the binding now reports those fixtures too, in a
  message their filter does not read, so they stay green; no existing test was edited.

## Found, not Part B's
The lint refuses a correct program's text: audit-b's probe `w11.c`, function c11a (an owning local that stays null beside a plain local),
emitted by **frozen/base**: line 1172's term `held_v_v__2 && (t == loc(block_of(v_v__2), (-1)))` has no `offset_of == 0`. The base lint
refuses it too (`lint-owner-c/w11/`). Fail closed, older than S11; for a row in the backlog, not fixed here.
