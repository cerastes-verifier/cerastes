# lint-owner-c report 3 (S11 s1): step 2, the leak row's admission and T-L on Part B's text, 2026-12-22 04:02Z

S = W/build/s11/s1. [R] = output I produced this session.

## Outcome
- **Step 2 is done; no blocker.** Diff against `S/c1/` (= HEAD 053f1695's two scripts, sha256 d1eaa583... and 8f0fe17d... [R]):
  `S/lint-owner-c/step2.diff` (both scripts, four new fixture files `scripts/testdata/s11b/null_root_{local,loaded}.vpr{,.map}`).
  Tree: `lint_viper.py` 916b80cb..., `test_lint_viper.py` 9adf1ee3... [R].
- **No wrong program verified**: of the clean mutants run through Silicon, none loses an error of its unmutated input.

## The change
- `null_tested_alias`: the `kt` family's alias guards also admit exactly `(O != null) ==> (block_of(P) != block_of(O))`, P the term's own
  pointer, one O in both places, O neither P nor `null` (Audit B finding 1).
- `carried_binding_problem` + `lint_carried_exemptions`: a carried `kt` term of a back-edge row is exactly
  `(G && (kt > none)) && (t == loc(block_of(P), (-1)))`, G the guard of the one invariant `G ==> acc(loc(block_of(P), (-1)).tok, kt)` of
  the loop in whose own block the row stands. It refuses no line of base, a1, b1, il-analyst-b, testdata [R], so it stays.
- Existing `CarriedTermFamilyTests` put a loop-row message on a row outside any loop; the binding now reports those fixtures too, in a
  message their filter does not read. They stay green; no existing test was edited.

## T-L [R]
- **Leak row:** 453 mutants (151 lines x no-null-test, wrong-root, own-root): all refused, 151 by the binding, 302 by the family.
- **Other classes** (`lint-owner-c/tl2/bounded.tsv`; at most 3 per (class, site, line kind) over the new tests and the changed or new
  self-test cases; 65 files in scope, 1040 such mutants, 63 picked): 6 refused (token-place invariants), 57 clean, 0 of the 10 unmutated
  inputs with a problem. No rule reads the other sites' guards; they are invariants or rows Silicon proves.
- **Silicon**, one run at a time (9 unmutated inputs and 31 clean mutants: `lint-owner-c/silicon_cmp.log`, `redo/cmp.log`): 26 mutants
  valid at first (19 the same errors, 7 more); 5 `wrong-root` ones had named a variable of a neighbouring body-less method (a defect of
  `tools/lint_battery.py`'s `methods()`, fixed) and were redone: 4 the same errors, 1 more. **31 of 31: no error lost.**
  Six of the 31 are on `loop_escape_store`, a positive case (no must-fail file holds that site in the bounded scope).

## The four reshaped tests (your decision (a))
- Originals and README: `internal/pending/s11/s1/lint-limits/`.
- Reshape: **the contract of `f` stands in two `CERASTES_REQUIRES` clauses** instead of one conjunction, plus a sentence on the `Pins:`
  line. No program changes, the null root stays a parameter in all four, nothing deleted. The lint refuses one clause holding a
  guarded or scalar conjunct together with the block's array rows in that order, not the two-clause form.
- `expect:` changes (one line added above): past_end L26 -> L27; beside_part_param_wrong L29 -> L30. Pre-registered in
  `S/test-mutator-b/prereg.md` before the runs.
- Runs, `-j 1`, both modes [R] (`lint-owner-c/reshape/run-{b1,a1}.log`): b1 20 passed, 0 failed (native-ok clang 4, GCC 4); a1 the four
  fail with `permission` at the call or the write of `*x`, as predicted (L23/L24, beside L27 and L30 in the twins).
- Their new Viper (frozen/b1, both modes, 8 files) lints clean [R]. `S/b1/vpr` still holds the OLD text of these four; regenerate before
  anyone lints or diffs b1 again.

## Lint and suites [R]
- Whole lint over the changed or new b1 files (165): 8 problems, all in the four tests' old text; the other 157 clean; the 8 new texts
  clean. So 0 refused on the unmutated text.
- On the combined text: `test_lint_viper.py` 2602 of 2602 (`suite_final.log`); `test_lint_mutate.py` 103 OK; `test_viper_tokens.py`
  121 OK (1 skipped); `format.sh --check` 141 conform; `run_tests.py --check-headers` 11000 of 11000.
- Weakenings of each part of the step-2 rules fail a new test (`lint-owner-c/weaken.py`, run before the c1 fix moved the base text; the
  rules and their tests are unchanged since).
- NOT run: the whole-corpus lint on this text (rule-only runs instead), `check.sh`.

## For the notes
- `tools/lint_battery.py` `methods()` changed (a body-less method ends before the next declaration).
- Older than S11: the two lint limits above; and `w11.c` c11a's owner term without `offset_of == 0` (report 1).

No process of mine is running.
