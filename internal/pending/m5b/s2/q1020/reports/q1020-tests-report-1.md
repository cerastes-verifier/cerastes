# q1020-tests report 1 (questions 1020 and 1021, 2026-12-23T19:19Z)

## Outcome
[R] All new tests but one pass on the new build. FAILS: `tests/annotations/negative/two_readings_unread_file.c` (c23, c++20), an
implementation defect (below); I did not change its expect line.
[R] Harness self-test, whole: 1471 tests OK, 2 skipped (682 s). `--check-headers` 11396 of 11396. `check_doc_examples.py` 0 problems.
[R] Not run: the whole suite, check.sh, build_docs. My 45-test set ran once on the new build (229 pass, 3 fail); after it I fixed one
of my tests (native_unfolding) and checked it by a direct `cerastes verify` (refused at L30) and natively, not through run_tests:
the differential holds the verifier slots. Re-run both `two_readings_native_unfolding.c` and the unread-file test.

## Defect for q1020-impl (src/driver/two_readings.cpp)
[R] "another compiler reads the file ..." points one line early when a directive line stands directly before the `#include`: it
names the `#ifndef`/`#if` line (4 probes). With two blank lines between them the line is right. In the test: L11 reported, L12 is
the `#include`. [I] `from_line` is the includer's stream line when the line marker arrives.

## 1020: tests (tests/annotations/, each must-fail `rejected cerastes-annotation_changes_program`)
Old build (m5b/build): [R] all 21 must-fail programs VERIFIED (both modes where listed); all positives verified.
New build: [R] 20 pass, unread_file fails as above; 7 positives and 2 doc examples pass.
Must-fail `negative/two_readings_*`: va_opt_direct, va_opt_nested, va_opt_nested_cpp, va_opt_statement, stringize_bound,
prevented_invocation, empty_probe, condition, formed_name, unfolding_counted, ghost_argument, lemma_stringized, owning_marker,
uninit_marker, pure_marker, header (error in headers/two_readings_opt.h:L10), command_line (-D), erased_error, unread_file,
attributes_macro (`#ifdef CERASTES_ATTRIBUTES_`), native_unfolding (pins that the operand is erased from cerastes's reading only).
Each header gives the native binary's value [R, clang-21 and gcc; clang++-21 and g++]; erased_error has no native binary and
unread_file's claim is right (fail-closed pins).
Must-verify `two_readings_*.c`: unit_test_macro, contract_wrapper, va_opt, stringize, hand_written, unfolding, header.
Doc examples (names the page already includes): examples/verifying/annotation_changes_program_rejected.c, annotation_in_macro.c.
Self-test: `TwoReadingsHeaderTests` (the header's macros, from its text, against a table; the record's rewriting in Python against
gcc and clang; twins on a changed header) and `TwoReadingsDriverTests` (a program using every macro is accepted; each differing
macro, stringized, is refused). [R] On the old build the driver class gives 22 failures (every refusal), so it needs the check.

## 1021: tests (tests/scalar/)
[R] All pass on the new build. Must-fail `negative/pp_value_wraps_*` (`rejected pp_value_wraps`): char_product, char_shift,
comparison_shift, unsigned, negative_to_unsigned, intmax_remainder, macro_list, elif, header (headers/pp_value_wraps.h:L2), pragma
(`#pragma diag_suppress pp_value_wraps` is refused: diagnostic_pragma_in_verify). Positives pp_value_wraps_ok.c/.cpp with `error
postcondition` twins pp_value_wraps_ok_wrong.c/.cpp. Example examples/verifying/pp_value_wraps_rejected.c.
[R] Old build verified the claim of every must-fail there except pragma (not run on it).
[R] `main` already refuses two C++ forms (error #61): `true << 31` (so I wrote no test for true.cpp) and the char product in
C++20 (so char_product.c is c23 only, with `// c-only:`).

## Corrections to my new tests after a first run
- expect lines: native_unfolding L23 -> L30 (my design was wrong: a definition in the native-only branch was itself the first
  difference; the program was rewritten so that only the macro's list differs); char_product L9 -> L10 (the `// c-only:` line, old build).
- programs only, expect unchanged, before the new build: stringize (claim 18 -> 24; `#msg` as a value is refused), unfolding
  (predicate body, set's contract), unit_test_macro (loop annotation placement), annotation_in_macro (unused variable natively),
  pp_value_wraps_ok and _wrong (macros A..H renamed SEEN_*: refused as config_macro_read).

## Not written, and why
- A system macro's name in the prevented invocation: no form that compiles natively found (INT32_C tries refused by EDG/cerastes).
- `__has_c_attribute(cerastes::requires)` tested by the program: refused earlier (`config_macro_read`).
- `_Pragma` inside an annotation: refused earlier (`preprocessor_state_change`).

## Probes that found no hole [R]
`_Pragma` push/pop_macro in code: refused (state change). `#pragma pop_macro`: executed by `-E`, the difference is seen.
`cerastes_unfolding(side effect, e)` in ordinary code: refused (`spec_call_in_code`).

## Files of mine
tests/ (new), tests/README.md, scripts/test_run_tests.py, doc/modules/ROOT/examples/verifying/ (3 new). scripts/run_tests.py unchanged.
