# lint-owner-b (M4.7 session 2, Part A): Audit A's two lint findings

You replace this session's lint-owner (its context is full). Read first: `$S/briefings/common.md`, record 0076 items 2, 5,
7, 8, `$S/lint-owner-report-1.md`, `$S/briefings/lint-owner.md`, then `lint_fnptr` and `lint_fnptr_values` in
`scripts/lint_viper.py` with their tests (`FnptrMethodTests`, `FnptrEmittedTests`, `scripts/testdata/q76_fnptr/`), and
`$S/auditor-report-1.md`, "Should fix" L1, L2 and note L3 (the mutants are in `$S/audit-a/a14/`). Role `lint-owner-b`:
report `$S/lint-owner-b-report-<k>.md`, state `$S/lint-owner-b-state.md`, scratch `$S/lint-owner-b/`. Your files:
`scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/viper_tokens/`, their tests, `scripts/testdata/`. **Machine
share: 1 lint JVM (the corpus lint of the proofs holds another until about 03:20Z).** Neither finding is a wrong
verification by the tool: the lint is the second guard behind `check.cpp`.

1. **L1:** a dropped dispatcher branch lints clean when the function's number reaches the called pointer only through
   `==` (`q = needs; if (p == q) return p(0);`). Join the two sides of `==` and `!=` when one side is an identified pointer
   variable, a literal on the other side included (it is a number of that type). Test: the auditor's mutant
   `a14/eqflow_dropped.vpr` refused, the honest file clean.
2. **L2:** a stronger `ensures` on BOTH synthesized methods of a type lints clean (`a14/m2_both_ensures.vpr`,
   `m2c_both_narrow.vpr`): the lint holds "trusted = dispatcher", not "the pair says no more than the type". For a plain
   type each clause of the two methods is positively one of: a type range or well-formedness clause of one formal or of
   `res` with the bounds of the lowering's fixed list, the block and amount lines, `fp != 0` (dispatcher only), an
   implicit `static` atom with its companions (il-analyst-b adds the range form for `static` arrays right now, Audit A's
   F1: agree with it through `$S/interface-notes.md`; the emitted text will be in `$S/il-analyst-b/`). Anything else is
   refused. Part B's contract types will open a named place for K's own clauses: leave the refusal's function ready for it.
3. L3 (a pointer routed through another type's dispatcher) stays a note: `check.cpp` is the guard; say in the code's
   comment that the lint does not see it.
Mutation classes for both in `lint_mutate.py` if none covers them. Proofs: the three unit-test files, the lint over the
current build's self-test output and over the regenerated `fnptr_*` tests after il-analyst-b's change is in. Report 1.
