# test-mutator-g report 6 (M4.5f3 s3, Part G): the run on g4b, the regex correction, pins for Audit G4's two routes

**Outcome.** On g4b (cerastes 10de01278330, checked against build/) the one `run_tests.py -j 5` pass over 116 files FINISHED: **606 passed, 0 failed**, native-ok runs clang 192, GCC 192, 2m31s [R: build/m4.5f3/s3/test-mutator-g/run5.out, run5.time; list files4.txt]. No verify test failed and no must-fail test verified. The full `python3 scripts/test_run_tests.py` on g4b was KILLED at your word (8m43s in, all dots so far, no summary): **not run to the end**; the harness classes that need no driver pass (below). `--check-headers`: 8982 of 8982 ok. Nothing running, nothing committed.

## Corrections
- `pp_system_regex_paste.c` [c23]: `@ L14` -> `@ L13` (the first use, the ghost initializer), the header's CORRECTED sentence rewritten (g3 reported the real-code use, g4b the earliest own-file place). Passed on g4b.
- The three `pp_paste_name_*` pins passed with my pre-registered lines as written (L14 each); the edg-backend's L16/L15 are in its report's own numbering, not the files' [I: the run decided, 3 of 3 pass in each mode].

## Harness change (needed by q02): function-like `-D`
`-D'X201907L(m)=_Pragma(#m)'` needs a parameter list, which my first rule refused. `VERIFY_DEFINE_RE` now takes `-D<name>[(<params>)][=<value>]`: identifier parameters separated by `,`, no spaces; still refused: `-DX(y`, `-DX(1)=2`, `-DX(y z)=1`, `-DX(y,)=1`, `-DX(y)(z)=1`, `-D__CERASTES__(x)=1`, `-U`, `-D X`. A macro is still defined once by name (`-DX(m)=1 -DX=2` is a duplicate). Self-tests extended (accepted: `-DX(m)=1`, the quoted `X201907L(m)=_Pragma(#m)`, `-DF(a,b)=a##b`, `-DG()`); hand mutations (spaces allowed in params, no params group, digit-start parameter) each FAIL the class [R]. `VerifyOptionsHeaderTests` and the header/tag classes: 121 tests OK [R: `-k Header -k VerifyOptions -k TagCoverage`]. tests/README.md updated.

## Pins for Audit G4 (pre-registered, NOT RUN: g5 does not exist), `tests/annotations/negative/`
- `pp_invalid_paste_pragma.c` (q01; both modes; native-ok; twin pp_pragma_in_comment_string.c): `X ## 1e+_Pragma` in two ghost initializers around a real `#define N 2`. Expect: `rejected concat_yields_invalid_token @ L17` and `@ L20`. **Form:** a `cerastes verify` test names EDG's error by its registry tag (EDG #1665 is `concat_yields_invalid_token` [R: registry lookup]), not `frontend-error` (that grammar is for the front-end tests). UNSURE [I]: if the fix reports the identifier run in the pp-number instead, or also, the tag is `preprocessor_state_change`; I correct the form after the run.
- `pp_invalid_paste_counter.c` (the `1e+__COUNTER__` variant; both modes; native-ok; twin pp_counter_in_comment_string.c): `CAT(X, 1e+__COUNTER__)` in one ghost initializer: `concat_yields_invalid_token @ L15` (an extra `preprocessor_state_change` at the same line is possible).
- `pp_has_attr_pragma.cpp` (q02; c++20; `// verify-options: -D'X201907L(m)=_Pragma(#m)'`; native-ok since the ghost is erased; twin pp_pragma_in_comment_string.c): `XCAT(X, __has_cpp_attribute(nodiscard))(push_macro("N"))` in two ghost initializers: `rejected cerastes-preprocessor_state_change @ L17` (the first use).
Not pinned, as the audit's other variants are [I] and you did not name them: `1._Pragma` (a `.` instead of `e+`), the piece variant `XCAT(CAT(X, 1e+__COUN), TER__)`, and C23's `__has_c_attribute` form. Say if you want them. Generator: test-mutator-g/gen7.py.

## For g5
`run_tests.py -j 5` over files4.txt plus the 3 pins above, then the full `python3 scripts/test_run_tests.py`.
