# test-mutator-3, M4.6 session 3: the 597 lift's test defects fixed, then their runs on frozen/q

Read first: `build/m4.6/s3/briefings/common.md`; `build/m4.6/s3/briefings/test-mutator-2.md` (your predecessor's
briefing: §1 is what the tests pin) and its report `build/m4.6/s3/test-mutator-2-report-1.md` and state file
`build/m4.6/s3/test-mutator-2-state.md` (read only; start `build/m4.6/s3/test-mutator-3-state.md`); the list
`build/m4.6/s3/test-mutator/part-q-tests.md`; the edg-backend's proof report `build/m4.6/s3/edg-backend-report-3.md`
(its last section: the defects) and `build/m4.6/s3/edg-backend/missing-q.txt`; `build/m4.6/s3/GO-Q`; record 0075 item
14's block "The negated quantifier, as designed". **Your files:** `tests/`, the harness, `scripts/viper_mutate.py`.
Role name: `test-mutator-3`. **You hold the session's `run_tests.py` runner** until you hand back. Machine share: 5.

## 1. The defects (first; they are in tests that are not run yet, so their `expect:` lines may be corrected)

- `cerastes_forall`'s trailing arguments take the parameter's type exactly (record 0061 item 3): a literal `0` for a
  `size_t` parameter is `forall_argument_mismatch`. Write `(size_t)0` (as vlibc's header does) in
  `forall_not_loop_allsame`, `_memcmp_like`, `_strcmp_like`, their negatives, `forall_not_reject_two_clauses_one.c`,
  and every other new file with the same pattern.
- `forall_not_caller_*` in C++20: "array `a` used as a value": fix the programs (or make them C-only if the form is
  C's, saying why in the header).
- `tests/memory/negative/forall_not_reject_trusted.c` has no caller ("nothing to verify", which also stops
  `rejections.py`): give it one.
- `forall_not_reject_lemma.c` gives `cerastes-ghost` (a lemma cannot take a `bool` parameter): rewrite it so the
  quantifier's position is the one cause, or drop it with the reason if a lemma cannot carry the shape at all.
- `forall_not_reject_cxx_spelling.cpp`: the C++20 text is the front end's `unsupported_annotation_expression`, not
  `forall_namespace`'s: make the `expect:` line what the binary says, if that is the existing behaviour of
  `cerastes::forall` in that position (check an existing pin of `cerastes::forall`).
Check each fixed file with a no-Silicon probe on frozen/q (the regeneration hook) before the run.

## 2. The runs on frozen/q

`frozen/q` = `build/m4.6/s3/frozen/q/` (sha256 of `cerastes` `e88736ea…`; `build/cerastes` is being rebuilt by V1's
agent, so never use it): make a copy of `build/env.sh` at `build/m4.6/s3/test-mutator-3/env-q.sh` with
`CERASTES_VERIFY` and `CERASTES_FE` pointing at `frozen/q`'s `cerastes` and `cerastes-fe.sh`, source it, and run **only
the 597 lift's files** (`tests/memory/forall_not_*.c`, `tests/memory/negative/forall_not_*`) through `run_tests.py`,
both modes, `-j 5`, timed. Every verdict as its `expect:` line says; a positive that fails or a twin that verifies is
reported with its output (a twin that verifies is a possible wrong verification: report it at once, by message). Then
`run_tests.py --check-headers` on them, and `viper_mutate.py` on the new must-fail twins in a private `--vpr-dir`
(share 4 while it runs alone): each new check row killed, survivors listed with a reason. Report
`build/m4.6/s3/test-mutator-3-report-1.md` (outcome first; every question-160 correction listed with its reason) and
hand back. The V1 files under `tests/vlibc/` are not run now (they need the vlibc pin).
