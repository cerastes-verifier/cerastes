# lint-owner, M4.6 session 3: the string-call rule's full-expression limit; later, the 597 lift's row

Read first: `build/m4.6/s3/briefings/common.md`. Then record 0067 (`internal/decisions/0067-*.md`, the lint: items 1
and 17), record 0075 item 18 and item 7's "As built" bullet *The lint (item 18)*; Audit BL and its re-reads
(`internal/pending/m4.6/s2/auditor-report-4.md`, `auditor-report-6.md`: should-fix 2), the lint-owners' reports of
session 2 (`internal/pending/m4.6/s2/lint-owner-report-1.md`, `lint-owner-2-report-1.md`, `lint-owner-3-report-1.md`,
`lint-owner-3-report-2.md`). **Your files:** `scripts/lint_viper.py`, `scripts/viper_tokens/`, their tests
(`scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, `scripts/test_viper_tokens.py`) and testdata. Role
name: `lint-owner`. Machine share: 1 (every lint with `CERASTES_JOBS=1`).

## 1. The full-expression limit (now)

`_string_call_problem` (`scripts/lint_viper.py` ~17419) refuses a string call that shares a full expression with
another call (`return my_strlen(b) + (size_t)two();`, `my_strlen(b) + my_strlen(d)`), though such programs verify and
the lowering is right (re-read BL2, should-fix 2). Part V's tests write `strcmp(a, b) == 0 && strlen(c) > 0`,
`strcmp(x, y) == 0 && strcmp(x, x) == 0`, `strlen(strcpy(d, s))`-like nestings are not planned. Relax the rule by
**positive identification**: name exactly what may stand between a string argument's rows (the ghost binding, NEW-P or
NEW-Q, NEW-B, NEW-T, NEW-N) and its call when the full expression holds other calls (another call's own complete
group of rows and its call, the temporaries the printer writes for them, ...), and keep every guarantee Audit BL
asked for: each string call carries all its rows, the ghost passed is the one bound for it, no heap write, branch,
label or `goto` and no write of the ghost or the pointer between the binding and the call. Get the emitted text from
the encoder: write the programs in your scratch and print their Viper with the frozen baseline binaries
`build/m4.6/s3/base/bin/` (wait for its `README`) through the regeneration hook (`--cerastes_verify_selftest=
silicon_timeout --keep-vpr`); C23 and C++20. Battery: the mutants of session 2's rule (a dropped row, a regrouped
row, a heap write, a call between that writes the ghost, a ghost bound for the other call) are still refused,
including in the new shapes; add the new shapes' twins.

**Proof** (report 1): the lint over `build/m4.6/s3/base/vpr` and `build/m4.6/s3/base/selftest`: 0 refused; the lint
tests (`test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py` with
`CERASTES_TOKEN_CORPUS=build/m4.6/s3/base/vpr:build/m4.6/s3/base/selftest`) pass; the scratch programs in the new
shapes lint clean, their mutants refused. The diff then gets a scoped re-read by the auditor (the base lint is its
oracle), so keep your change easy to read and say in the report exactly which conditions you relaxed.

## 2. Later (the orchestrator sends it): the 597 lift's emitted row

When the il-analyst-q's design (`build/m4.6/s3/part-q-vir.md`) fixes the Viper text of a negated quantifier in a
function's postcondition, a rule that admits exactly that text, with its battery. Not now.
