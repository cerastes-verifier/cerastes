# lint-owner (M4.5f3 session 5): the row above a lemma call, compared with the callee's `requires` (about an hour)

You are the lint-owner (a test-mutator instance): you own `scripts/lint_viper.py`, `scripts/test_lint_viper.py`,
`scripts/lintcmp.py` and their tests and `scripts/testdata/` for this round, nothing else. Read
`build/m4.5f3/s5/briefings/common.md` first (the rules for every agent; they bind you: worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`, no commits, never the `advisor` tool, stop every
process you start, no `&` loops). **Your machine share: 2 concurrent verifier runs** (the lint's own JVM counts as one).
State file `build/m4.5f3/s5/lint-owner-state.md`; report `build/m4.5f3/s5/lint-owner-report-<k>.md` (and the hand-back);
scratch `build/m4.5f3/s5/lint-owner/`.

## Why

Audit MR (session 4) found, and the last lint-owner confirmed (`internal/pending/m4.5f3/s4/reports/lint-owner-m2-report-1.md`,
"Task 3"), that the lint does not compare the `assert` row(s) right above a lemma call (the callee's `requires` restated
at the call's arguments) with the callee's `requires`: on `scripts/testdata/part_l/ctest_cellarg_param.vpr` (line 57 is
that row, line 58 the call `f_lem__0(v_p__0.v_int)`), a row turned into another precondition (`>= 5`), a row over
another declared local, a deleted row and `assert true` are all admitted. Fail closed today (Silicon checks the
precondition at the call itself; that failure is an `internal` row, which the driver refuses), but the user-facing
`precondition` message at the row is what the lint must guarantee, and record 0067's rule is positive identification of
every line the encoder writes. The ordinary analogue already exists: the applications of `pf_` functions in a ghost
assignment's value, whose callee's `requires` "stand as `assert` rows at the arguments right above the statement"
(`scripts/lint_viper.py` about lines 17515 to 17545, record 0062 item 12). Reuse that approach for a lemma call.

## Read

- Record 0074 items 16 ("The call", "As built": the lowering writes the call as a method call with one `precondition`
  row `sq_in(arg, lo, hi)` per sequence argument before the callee's own rows) and 19 (its last paragraph, "After Part
  M") in `internal/decisions/0074-ghost-sequences-and-ghost-code.md`.
- The encoder's writer of those rows: `src/vir/lower.cpp`, the lowering of `Stmt::Kind::GhostCall` (grep `GhostCall`,
  `ghost_call`); read it to list exactly what stands above a lemma call: which of the callee's `requires` become `assert`
  rows (value clauses, pure lines, ranges?) and which do not (instances, `acc(...)`: exhaled by the call itself), their
  order, guards, the argument substitution (a temporary, a field read, an argument expression?), and the cell rows of
  record 0069 item 12 for an argument that reads memory (G4's rule, `lint_ghost_locals`).
- `lint_lemmas` and the lemma-call line rule (`scripts/lint_viper.py`, about 17580 to 17700: "Whether the `assert`
  line `n` is in the run of `assert` lines whose next line is the call of a lemma's method"), and the `pf_` analogue
  above. Every lemma call in the real corpus: `scripts/testdata/part_l/*.vpr` now; `build/m4.5f3/s5/base/vpr/` once
  the edg-backend has written the session's baseline there (it starts now; wait for the file
  `build/m4.5f3/s5/base/BASELINE-DONE` before you use that directory), and `build/m4.5f3/s5/base/selftest/`.

## Task

1. **Survey [R]:** every lemma call in the corpus and the run of `assert` lines right above it; classify each line
   (cell row of an argument, `sq_in` row, callee `requires` at the arguments, anything else). List the shapes with
   counts in your report. If the encoder writes something the record does not describe, report it before you write a
   rule for it.
2. **Rule (positive identification):** the run of `assert` rows right above a lemma call is exactly, in order: the cell
   rows the existing rule admits; one `assert sq_in(<argument>, lo, hi)` per sequence argument, in argument order,
   with the bounds of the formal's element type; then each of the callee's `requires` clauses that the encoder
   restates, with every formal replaced by the call's actual argument (textually, as the `pf_` rule substitutes), in
   the callee's order, none missing, none extra. A row that differs, is missing, is over another local, is `assert
   true`, or is a clause the callee does not have is refused at its line with a message naming record 0074 items 16
   and 19. A callee whose `requires` the rule cannot read is refused (fail closed), unless the corpus shows the encoder
   writes it, in which case report it.
3. **Twins** in `test_lint_viper.py` (a new class): the witness mutants B to E of the last report on
   `ctest_cellarg_param.vpr` (each refused at its line); its variant A (the consistent swap to another pointer local,
   which is the encoder's shape for `lem(*q)`: admitted); a sequence-argument fixture with the `sq_in` row dropped,
   reordered and with wrong bounds (refused); a callee with two `requires` value clauses, rows swapped (refused) and
   one dropped (refused); a control per real shape (clean). Mutate the new rule (`mutate.py` in your scratch, a copy
   of `scripts/` per mutant, as the last report did) and name every mutant and whether it was killed.
4. **Record text:** write, in your report, a replacement for the sentence of item 19's last paragraph that begins
   "the row above a lemma call that states the callee's `requires` at its arguments is not compared", stating the rule
   as built (I paste it into the record).

## Proofs (one pass, at the end)

The lint (CLI, with the token check) over `build/m4.5f3/s5/base/vpr`, `build/m4.5f3/s5/base/selftest` (pass the files by
name if the directory has no MANIFEST) and `scripts/testdata/{part_m,part_l,predicates}` top-level files: 0 problems;
`scripts/lintcmp.py --base <a checkout of bc7b702e's scripts/ under your scratch> --new scripts` over the base `vpr` and
`selftest`: 0 newly refused; `test_lint_viper.py` full; `test_lintcmp.py`; `test_lint_mutate.py`. Nothing else is in
scope: list anything else you notice under "not done". Time box: about an hour of work plus the proof pass; if the
rule needs more than that, report where you are and why.
