# test-mutator-3, report 2: Part T (Commit 3) tests

## Outcome
Patch `test-mutator-3/commit3-tests.diff` against 8b8cce916d: 33 new files (30 tests, 3 headers), no existing file touched; `git apply --check` on `W` passes; it needs G2's `commit3-t.diff`.
In `t-wt`: 30 tests, 51 checks pass (`test-mutator-3/t-run2.log`), `--check-headers` 14413 ok [R]. Every owed or listed outcome is a refusal or an error: no stop. counsel: 0 calls.

## Read before running anything in `t-wt`
`t-wt/build/env.sh` (written 12:56:20) names `frozen/t0` for `CERASTES_VERIFY` and `CERASTES_FE`, the build WITHOUT Part T: `run_tests.py` there silently tests that one (my first run: 10 builtin tests "verified") [R].
I did not change it; `test-mutator-3/run_t.py` runs the harness with a copy that names `frozen/t1/cerastes` (byte-equal to `t-wt/build/cerastes`) and `t-wt/build/cerastes-fe`.

## Files (under `tests/`)
- Audit B (owed 10): `annotations/negative/spec_marker_on_assignment_body.cpp` (the `operator=` branch), `spec_overload_{default_argument,requires_clause}.cpp`, `constant_context_never_instantiated_{sizeof,decltype,default_argument}.cpp`.
- Owed 9: `annotations/negative/constant_context_destructor_stack_growth.cpp`. The old pin's build (main checkout) gives no front-end error on it, only the two marker refusals; 512 temporaries are needed (256 do not show the gap) [R].
- Owed 11: `memory/negative/reject_structured_binding.cpp`.
- Owed 16: `annotations/negative/lemma_reject_not_alone_prefixes.c` (7 lines, both languages), `ghost_reject_not_alone.c` (5 ghost statements). `[[deprecated]]`, `__extension__`, `extern "C"` alone already stood. `__declspec` is another error in these modes: not testable.
- Open findings: `annotations/negative/ghost_reject_stmt_expr_{constant.cpp,static_assert.c}`; `scalar/negative/reject_concept_lambda_{uses,static_assert}.cpp`, `reject_concept_id_library.cpp`. C23 `constexpr` is not parsed: no C form of the first.
- R5: `scalar/negative/reject_header_system_header_pragma_{in_argument,second_read}.c` with two headers. Only the plain form stood.
- Builtins: `scalar/type_trait_remove_pointer.cpp` + `negative/..._wrong.cpp`; `negative/reject_type_builtin_{statement,parameter,cast,sizeof,typedef,global,extent_evaluated,skipped_group,header,all_names,behind_float}.cpp`.
  `all_names` holds all sixteen (a name dropped from the list loses a line); `behind_float` pins the last gate. Without the refusal (t0) the ten refusal tests with a single builtin form and `all_names` verify [R].

## Expect lines: how they were set, and corrections (question 160)
Where the notes say only "refused", I read the tag from probes (`test-mutator-3/t/`) before writing the file. Corrected after the first harness run, all in my new files:
`static_assert` -> `terse_static_assert` (3 files); `type_trait_..._wrong` L9 -> L13 (a wrong line of mine); `behind_float`: `unsupported_expression` -> `unsupported_type`, and the refusal moved to a parameter (the local drew a warning);
`type_trait_remove_pointer.cpp` (program only): `sizeof` of a string literal is refused, the name now stands in a `static_assert` message.

## For you
1. **Owed by M5, not yet listed** (notes "Owed by M5" 1 to 8 do not name it) [R, `spec_overload_*`]: a `pure`/`predicate` `constexpr` function evaluated in a template's substitution silently selects ANOTHER overload than clang and g++: `static_assert(pick(0, 0) == 1)`
   passes native and fails here, and without the assertion nothing reports it. Fail closed today (`verify` refuses every template and the evaluated call); unsound once M5 verifies templates. Older than this pin move (commit P). Library templates that evaluate a user's function: not checked.
2. `internal/notes/m5.md` line 17 says a class-scope `static_assert(q(sizeof(T)))` of a never-instantiated template is accepted; my probe with a `pure` function is refused (`spec_call_in_code`): the note looks stale (fail closed; no test).
