# 0067 — The Viper lint: trust-point rules stay a gate; row rules freeze behind a Silicon mutation check

- **Status:** accepted (owner, 2026-12-04: "Follow your recommendation", decision 3 of the re-plan of 2026-12-04,
  `.claude/plans/m4-replan-2-efficiency.md`). **The freeze is conditional on spike S55 (item 4).** Amends decision
  0012 item 11 (the lint) and the lint items that extended it: 0043 item 13, 0059 item 12, 0060 item 16, 0061 item 11,
  0062 item 12, 0063 item 15, 0064 item 17. Reverses the owner's answers 407 (a fourth agent holds the lint), 408 and 409
  (S9: tighten the lint) for what follows the spike. Invariant 4 is unchanged.
- **Milestone:** the re-plan of 2026-12-04; built in M4.5e2 session 4.

## Context

`scripts/lint_viper.py` reads the Viper that `cerastes verify` emits for the test suite and the VIR self-test, and
`check.sh` fails on its refusals. It never runs inside `cerastes verify`: a user's program does not pass through it.
It began (M3, 569 lines) as invariant 4's check of the places where Viper text becomes unsound by assumption: untagged
`inhale`/`assume`, axioms, domains, bodyless methods, `decreases *`. It is an allow-list, so every encoding that put a
new shape into the Viper (ranges in 0060, quantifiers in 0061, structures, arrays of structures, offsets in 0065) had
to be admitted by a new rule. It is now 12,137 lines with 19,081 lines of tests and 7 MB of fixtures; the encoder
writes a type-witness comment only so that the lint can read structure tables (0064 item 17, Part W: one session).

What the session record shows (the post-mortem of 2026-12-04, method: status, handoff, every record, the pending
reports and the lint's commit log searched for the lint finding or refusing something, each hit read):
- The lint's own real catches are in the trust-point family: question 279 (two facts `f__wf` could not assume
  safely; left out, fail closed). Audits also found the lint too permissive more than once (0061 item 11's unguarded
  keep fact; `d507551c`; 0064's "a lint relaxation that hid an obligation").
- Every refusal of real emitted text found in the row rules was a false alarm on a correct program that verifies,
  with its wrong twin failing: questions 357, 375, 390, 442, 532, 540, 0063's R4; one audit counted 288 such problems
  over 329 files. In M4.5e2 session 3's mutation table (62 mutants of the offset's readers) Silicon caught 39 and the
  lint none.
- The row rules narrow the language: question 480 rejects a correct structure copy at its C line because the lint
  refuses its Viper; tests hold one structure type per member key because a second declaration makes a clean file
  show 18 problems (0064 item 17). They also pin the encoder's binder names, an obstacle to refactoring the lowering.
- Cost in M4.5e2 session 3: the lint lane was 8.0 of 33.6 agent-hours, and three reserved row rules blocked Part C's
  commit (question 532).

**What the row rules do give** (soundness first): a backstop for a row that the encoder drops or weakens in a shape
that no must-fail twin exercises. Silicon cannot see a missing row either. Freezing them without a replacement would
open that gap, so the freeze comes with a check that closes it with Silicon as the oracle.

## Decision

1. **Two families.** Session 4 classifies every function of `lint_viper.py` that can append a problem (the `lint_*`
   passes and the `*_problem(s)` checks, listed and counted first) into one of them, and a
   soundness-auditor reads the classification before item 3 takes effect:
   - **G (gate, unchanged):** what Silicon assumes or cannot check by itself:
     - tags and trust points: `inhale`/`assume` with `// cerastes:inhale-ok <reason>`; bodyless methods with
       `// cerastes:trusted-contract`; the `Block` domain and its four axioms exactly, and no other domain or axiom
       but the tagged ghost domains of 0061/0062; no bodyless top-level function; no `new(...)`; `wildcard` only where
       admitted; termination (`decreases _`, `decreases *`, conditional measures); jumps (backward `goto`, labels with
       invariants, a `goto` into a block);
     - **quantifiers and facts in assumed positions:** the facts assumed in `f__wf` methods (keep facts, ties, type
       ranges, `hva_`/`hvq_` facts), the exact text of trusted methods and typed views (`alloc_*`, `zero_arr_*`,
       `copy_arr_*`, vlibc's views), `program_start`'s assumed facts, `pf_` function shapes;
     - ghost-state discipline: `Perm` formal and result bounds, `Perm` locals assigned only snapshots, the heap token
       and `forperm`, the uninitialized flags set only by the write, the owner ghosts;
     - the position map's format and completeness (invariant 7).
   - **R (rows, frozen):** the rules that re-derive which checked rows, guards, amounts and groups a construct must
     produce: quantified and range rows, loop conjuncts of array and range places, scope-exit completeness, global
     and member groups read against structure tables and the type witness, call and return rows (at offsets too),
     partner sums, kept-flag rows, the bound-local grammar.
   A rule that mixes both is split or stays G. A G rule is never weakened by this record.
2. **The Silicon mutation check** (`scripts/viper_mutate.py`, new, built in session 4 from `lint_mutate.py`'s
   generator): it takes the kept Viper of must-fail tests (tests with an `expect: error` line) and of the VIR
   self-test's failing cases, makes mutants that model a dropped or weakened row (a body `assert` row dropped, a
   `requires`/`ensures` row dropped, a conjunct dropped, a bound widened by one, an amount raised, a guard set to
   `true`), and runs Silicon on each. A mutant that still reports the test's expected error is caught. A mutant that
   verifies or loses an expected error is a **survivor**: a row no twin exercises. A survivor in a part's new tests is
   fixed before the part's commit (a twin added, or the row shown redundant in the part's status entry); survivors in
   the older corpus are listed for M4.8's mutation run.
3. **The freeze (after item 4's spike says adopt):** the R rules keep running and print their findings as warnings;
   `lint_viper.py` exits non-zero on G findings only. Byte-identical regeneration against the base (the neutrality
   gate every session already runs) catches a change to an existing program's rows; the mutation check carries the
   new shapes. No new R rule is written; an R rule that refuses a correct program is not "fixed" by an admission.
   S9 is re-scoped to "retire the R rules the mutation check covers" and planned only if the owner asks for it.
4. **Spike S55, before the freeze** (session 4, the lint lane, beside Part C's landing). Thresholds fixed here,
   before it runs:
   - Input: Part C's 69 new must-fail test files (of its 137 new test files; counted in the worktree on 2026-12-04) and a
     sample of every 29th of the 2,945 older ones by sorted path (about 101). Capped at 2 hours; past the cap, the
     sampled branch.
   - Measure: mutants per test and class, Silicon CPU-seconds per mutant, survivors; the wall times below are
     projected as CPU-seconds divided by 16 (this workstation's threads), not read while other lanes run.
   - **Adopt** if the full mutation check over a part of Part C's size takes **at most 60 minutes** of wall time at
     `-j16`: it runs at each part's end on the part's new and changed twins, and once over the whole corpus at M4.8.
   - **Adopt with sampling** if it takes **60 to 180 minutes**: one mutant per class per test, same cadence.
   - **Do not freeze** if even the sampled check exceeds 180 minutes: the R rules stay a gate, the owner is asked,
     and Part D keeps the lint-owner lane.
   - The spike's survivors in Part C's tests are fixed before session 4 closes (twins), or listed with a reason.
5. **What Part D does on each branch:** adopt → Part D writes no lint rule; its new shapes show as R warnings,
   listed in its status entry, and its twins go through item 2. Do not freeze → Part D's lint work is as planned in
   `.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md`, Part D, with the lint-owner lane.
6. **Question 532's three patch pairs** (the owner's "Admit") are applied first, as the handoff says: they make the
   tree's check green before the freeze, and they are R rules unless the classification says otherwise.
7. **The ensemble:** after the freeze the lint is the test-mutator's again (three Sonnet agents, as before
   2026-12-01); the lint-owner lane ends with S55 and the classification.

## Consequences

- `check.sh`'s two lint commands gate on G only; R warnings appear in their output.
- The type witness (0064 item 17) stays in the emitted Viper until a refactor removes the R rules that read it.
- What the lint does not do (0064 item 17's lists, S9's row) becomes M4.8's or M8's only where the mutation check
  shows a survivor; `internal/notes/s9.md` keeps the list.
- A must-fail twin per encoding rule (invariant 2) is now also what keeps a row from being dropped silently;
  test-mutator briefings say so.
