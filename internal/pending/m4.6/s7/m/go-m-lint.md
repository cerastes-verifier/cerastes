# go-m-lint (M4.6 session 7, orchestrator): Part M's lint rows, code phase

Start on the committed result of question 654 (lint-owner-g's commit; `git -C $W log --oneline -3` shows it). Build
`design-m-lint.md` with:
1. `m0-decisions.md` item 9 and record 0075 item 17's paragraph "Amended before Part M's code" (e): rules D (with the
   closed list of `domain Block`'s functions), P (the 13 rows, the last rows of `program_start`, `_exact`), E, B (wide:
   the disjunct in every use row of the entry's body, two shapes: `ptr_use` and its `with_wf` form, and
   `struct_ptr_uses`'s; B3 drops), S (the token sweep), and a rule for the `Perm` local `amt_0` (declared once, assigned
   once, exactly `write / 2`, the statement right after the call, only in the entry of a program whose `program_start`
   has the two formals). Rule L becomes "never in a loop invariant" (S covers it).
2. **Audit M0 S7:** E1 and E2 (the one call `program_start(A, V)` with the entry's own formals as actuals) are
   soundness pins, not hygiene: a second call holds `write` on every cell of `argv` (Audit M0 runs a14, b04); other
   actuals state the rows of another array. Say so in the code's comment and the report; keep `arg-call-doubled`,
   `arg-call-moved`, `arg-call-actuals` as counted mutation classes with ablation twins. Two more twins: an accepted
   rule-B line with a second statement after it on the same line (show the base's one-statement-per-line rule refuses
   it for this line too), and a rule-B line whose compound `X` is crafted to unbalance the text.
3. The exact text from the encoder: read `$S/il-analyst-m2-report-1.md` and `$S/edg-backend-m-report-2.md` (the
   parameter names, the order of the entry's statements) and the real Viper of Part M's tests from the freeze
   (`$S/frozen/m/` when its README exists: regenerate `tests/memory/**/main_args_*` with `scripts/regen_vpr.py --cerastes
   $S/frozen/m/cerastes` into `$S/lint-owner-m/vpr/`, and the self-test's `ma_*` cases from
   `$S/il-analyst-m2/st/`); the corpus `scripts/testdata/part_m/` from those files.
4. **Proofs** (`CERASTES_JOBS=1`): `test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py` (corpus: the base
   regeneration and self-test plus the Part M outputs), `test_lintcmp.py`; `lint_viper.py` over `$S/base/st/*.vpr`,
   `$S/base/vpr`, the Part M self-test outputs and the Part M regeneration: 0 refused; every `arg-*` class run with its
   counts (0 clean mutants but the controls); non-vacuity against the base lint or by ablation, as the design says;
   `lintcmp.py --base <archive of the 654 commit> --new $W scripts/testdata`: 0 newly refused real files. Report 2 and
   hand back. Machine share 1.
