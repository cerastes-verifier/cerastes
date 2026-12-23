# lint-owner (M4.7 session 2, Part A): `scripts/lint_viper.py` and its tests

Read first: `$S/briefings/common.md`. Role `lint-owner`: report `$S/lint-owner-report-<k>.md`, state
`$S/lint-owner-state.md`, scratch `$S/lint-owner/`. **Machine share: 1 lint JVM, only after `$S/base/steps.txt` ends
with `ALL`.** Your files: `scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/viper_tokens/`,
`scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, `scripts/test_viper_tokens.py`, `scripts/testdata/`.

Your predecessor's survey is your plan: `internal/pending/m4.7/s1/lint-owner-report-1.md` sections 1, 2a, 3 and 5 (its
decisions 1 to 4 are settled in record 0076 items 5 and 8: the wrapped message's grammar, one note, no groups on a
bodiless method). Build for Part A:
1. The stems: `fnptr_ext_<k>`, `fnptr_call_<k>` and their `__wf`, as the generated text spells them (the method names
   carry the usual prefix and id: `f_fnptr_call_1__7`; read `$S/il-analyst/EMITTED.md` or the self-test's output when
   it exists; until then write the rules against `internal/pending/m4.7/s1/s62/fixtures/s62_a_int.vpr`): any other
   `fnptr` name refused; the pinned trusted reason; `ext` bodiless, `call` with a body; the branch conditions `fp == N`
   with distinct positive literals; the calls of a branch; the tail calls the `ext` of the same K.
2. **`ext`'s formals, `requires` and `ensures` equal the dispatcher's without `fp != 0`, clause for clause** (its
   `ensures` are assumed and Silicon checks none of them: the rule that matters most).
3. Any range or other fact about a pointer's formal (`fp`, and any formal, local or result of the kind) refused, in
   trusted positions first; the field prefix `fn_` (no cell is printed before Part C, but a range on one is accepted
   today, `_leaf_kind`): refuse it now, a `Ref` or `Bool` field of that name too.
4. The category: `function-type` only inside a branch of a dispatcher, with the wrapped message's grammar; the row's own
   category read back from the bracket once, so that every existing category pin still judges the row; any other
   non-`internal` category inside a branch refused, and any non-`internal` one in the dispatcher outside a branch.
5. The implicit atoms of the two methods are a set (one block's `owns` twice in a `requires` is refused, if no rule does
   it today).
6. `lint_mutate.py`: the families your survey lists; new classes `fnptr-ext-ensures-changed`, `fnptr-ext-tag-dropped`,
   `function-type-moved`, `fnptr-branch-dropped`.
`function-type` enters `DRIVER_CATEGORIES` in `scripts/run_tests.py`, which is the test-mutator's.

Every rule is positive identification with a unit test that is refused for exactly its reason and one that is clean.
Proofs: `python3 scripts/test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py`; the lint over the
self-test's output of the current build (`cerastes-vir-selftest <dir>`, then `lint_viper.py <dir>/*.vpr`) and over a
regeneration of Part A's tests, each 0 refused (your JVM slot; the whole corpus is the edg-backend's proof later).
Report 1 when the rules stand against the real emitted text.
