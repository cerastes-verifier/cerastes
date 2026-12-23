# test-mutator-d report 1: question 749's missing pins (13 files)

**Outcome.** 13 files written under `$S/q749-final/tests/memory{,/negative}/`. The 11 refusal files are refused on frozen `q1` at exactly their `expect:` lines, C23 and C++20 (the `.cpp` in C++20). The two-lends positive and its twin exit 3 on `q1` in both modes, as the briefing predicted; their headers are predictions for the fix. No wrong program verified. [R: `$S/test-mutator-d/run.sh <file> <mode>`, 2026-12-23 15:34 UTC]

Files (all `fnptr_kconst_`):
- positive `two_lends.c` (`verified`, `native-ok`; gcc and clang `-Wall -Wextra -Werror` clean in both modes [R]); twin `negative/two_lends_wrong.c` (`error check @ L65`).
- `negative/reject_`: `contract_mixed.c`, `more_levels.c` (2 lines), `static_local.c`, `array_elem.c`, `fn_type_param.c`, `cast.c` (2), `const_cast.cpp`, `void.c` (3), `forall_arg.c` (`forall_argument_mismatch`), `other_k_flow.c` (initializer, assignment, `?:`, `==`), `other_k_redecl.c` (`annotation_mismatch`).

**On `q1`, the two-lends pair** [R]: internal check ("cerastes bug") at the postcondition of the lending function (L54) and at `holder`'s precondition (L61), then `check` at L64 and L65 in the positive; the twin adds one at L66. So the loss also reaches `CERASTES_CHECK(p[i] == ...)` in the caller. After the fix, the twin must report L65 alone.

**Things that differ from what one would assume** [R]:
- A function type with a `K *const *` parameter is refused where a pointer to the type is used (L27, `int use(reader f)`), not at the typedef; the text says "specification functions, predicates and ghost code take none", which does not describe a function type's parameter. Fail closed; wording only.
- `void.c`: `void const *v` is itself refused (`unsupported_type`, a pointer to void), besides the conversion back.
- The pins' predictions were not independent of the code: they were written after 749's code, from record 0076 item 10's last point, and say so in their headers; one marker (the function type's) was moved to the observed line.

**Not run.** No `run_tests.py` test run. `--check-headers` on the staging tree reports dangling `twin:` lines only (paths are relative to the repository root); every twin target exists in the staging tree or in `$W/tests` [R]. No mutation check.
