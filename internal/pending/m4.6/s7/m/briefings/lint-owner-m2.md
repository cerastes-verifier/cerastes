# lint-owner-m2 (M4.6 session 7): Part M's lint rows, code phase (in a private copy, then ported)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s7`). Role `lint-owner-m2` (you replace lint-owner-m, who wrote
the design): report `$S/lint-owner-m2-report-<k>.md`, state `$S/lint-owner-m2-state.md`, scratch `$S/lint-owner-m2/`.
**Machine share: 1 verifier run** (`CERASTES_JOBS=1` for every lint). Read: `$S/lint-owner-m-state.md`,
`$S/lint-owner-m-report-1.md`, `$S/design-m-lint.md` (the design: yours to build), `$S/go-m-lint.md` (the
orchestrator's changes to it: they win), `$S/m0-decisions.md`, record 0075 item 17's paragraph "Amended before Part M's
code" (e) (`internal/decisions/0075-chars-and-strings.md`), Audit M0's should-fix 7 (`$S/auditor-m0-report.md`).

**Why a private copy.** Another lint-owner (`lint-owner-g`, question 654: the grouping hole) still holds
`$W/scripts/lint_viper.py` and its tests; its code is final and under audit, and it will be committed before yours.
Until the orchestrator tells you it is committed, **edit nothing under `$W/scripts/`**: copy `$W/scripts/` as it stands
now into `$S/lint-owner-m2/tree/scripts/` and build Part M's rules there (`lint_entry_args` and its tables, the twins in
`test_lint_viper.py`, the `arg-*` classes in `lint_mutate.py` and `test_lint_mutate.py`, the corpus
`scripts/testdata/part_m/`). Keep your change as one diff against that copy's starting state
(`$S/lint-owner-m2/tree.base/`, a second untouched copy). When the orchestrator says question 654's commit has landed,
apply your diff to `$W/scripts/` (if it does not apply cleanly, merge by hand: your rules are new code beside
lint-owner-g's), then run the proofs on `$W`.

**The real text** to align with: the frozen Part M binaries are in `$S/frozen/m/` (README present). Regenerate the
Part M tests (`$W/tests/memory/main_args_*.c|cpp`, `$W/tests/memory/negative/main_args_*`) with `scripts/regen_vpr.py
--cerastes $S/frozen/m/cerastes` (or the `silicon_timeout` hook, file by file) into `$S/lint-owner-m2/vpr/`; the VIR
self-test's Part M outputs are `$S/il-analyst-m2/st/ma_*.vpr` (the whole new self-test directory is
`$S/il-analyst-m2/st/`). il-analyst-m2's notes for you (`$S/il-analyst-m2-report-1.md`): row 12 is printed
`... ==> (loc(...).v_ptr_schar != null)` (parenthesized; S61 has none); unnamed formals are `p_arg__0`, `p_arg__1`;
the entry's order is the `var` lines, the call, `amt_0 := write / 2`, the parameter copies.

**Proofs** (on `$W` after the port; `go-m-lint.md` item 4 lists them): the four lint test files; `lint_viper.py` over
`$S/base/st/*.vpr`, `$S/base/vpr`, `$S/il-analyst-m2/st/*.vpr` and your Part M regeneration: 0 refused; every `arg-*`
class with its counts and its non-vacuity; `lintcmp.py` against question 654's commit: 0 newly refused real files.
Report 1 when the rules pass in the private copy (with the diff's path), report 2 after the port and the proofs.
