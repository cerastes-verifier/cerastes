# lint-owner-668 (M4.6 session 9): the lint's rule for question 668's lend amounts (`lint_held_lends`)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s9`). Role `lint-owner-668` (a test-mutator instance): report
`$S/lint-owner-668-report-<k>.md`, state `$S/lint-owner-668-state.md`, scratch `$S/lint-owner-668/`. **Machine share: 1
verifier run** (one lint JVM: `CERASTES_JOBS=1` always).

**Your files:** `scripts/lint_viper.py`, `scripts/test_lint_viper.py`, `scripts/lint_mutate.py`, `scripts/viper_tokens/`
(only if the token stage needs it), `scripts/test_lint_mutate.py`, `scripts/test_viper_tokens.py`, and new fixtures under
`scripts/testdata/` (a new directory `scripts/testdata/q668_lends/`). Nothing in `src/`, `tests/`, `doc/`.

**Why.** Question 668's fix (record 0075 item 9, the paragraph "Amended in session 9 (question 668 ...)"; decision 0038
item 9's new line "Amended by record 0075 item 9 (M4.6 session 9, question 668)") makes the lowering lend, from a
parameter's own place beside held groups, `perm(...)` less one conditional term per group, exactly as question 657's
loop snapshots do (`lint_held_snapshots`, the 657 rule). The lint (record 0067) refuses arithmetic in a lend amount
today; it must admit exactly the new form and read it as the plain `perm(...)` for every other rule. The design:
`$S/668/design-668.md` §6 (the accepted form, where to hook it, the refusals to mutate), §2.1 (the exact Viper the
fix emits, by hand) and `$S/668/e/*.vpr` (hand-edited Viper that Silicon verifies: your first fixtures). 657's lint
work, your model: `internal/pending/m4.6/s7/l1/lint-owner-m3-report-3.md`, `lint-owner-m4-report-1.md`, Audit L1L's
report `auditor-l1l-report-1.md` (its should-fix items name the holes a shape rule must not have); in
`scripts/lint_viper.py`, `lint_held_snapshots` and its hook.

**Steps.**
1. Run the base lint (`$S/base-wt/scripts/lint_viper.py`, or the worktree's, which is still the tip's) on
   `$S/668/e/*.vpr` and record what it refuses (expected: the new arithmetic). Write your plan into your state file.
2. Build `lint_held_lends` as positive identification (design §6 point 1): exactly one term per held group (all of the
   method's groups for a liveness cell, the cell field's groups for a value or flag cell, with the range test), in the
   rows' order, shares, blocks and bounds equal to the method's `requires` rows, the same receiver in the `perm` and
   every term; rewritten to the plain form before the other rules read the line; anything near it that is not exactly
   that is reported at its line. The 657 rule and its fixtures are untouched.
3. Fixtures (`scripts/testdata/q668_lends/`) and `lint_mutate.py` classes for every refusal of §6 point 1; the unit
   tests. The emitter's exact printed form may differ from the hand-edited text in parentheses: when the fix's binary
   exists (`$S/frozen/q/README`, later), regenerate the fixtures from it and re-run; until then work from the hand text.
4. Proofs (pre-registered): the base corpus (`$S/base/vpr/`, 12380 files) and the base self-test Viper (`$S/base/st/`)
   lint clean with your lint, byte-identical verdicts to the base lint ("files clean"); `test_lint_viper.py`,
   `test_lint_mutate.py` pass; every mutant of your classes refused. Report 1 to `$S/lint-owner-668-report-1.md`.
