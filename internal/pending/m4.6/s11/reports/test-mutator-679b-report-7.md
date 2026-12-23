# test-mutator-679b report 7 (M4.6 session 11, last): Audit C's pins on c3d, and the final list

## Outcome
**All 14 new test files pass on `frozen/c3d`, and the 3 new live self-test cases are OK.** No existing test or expectation
changed; `git diff --stat -- tests/annotations` empty; `--check-headers` 11144 of 11144; c3d's SHA256SUMS OK [R]. No new
expect line needed a correction.

- 07:42:09Z to 07:42:21Z, 12 files, `-j 2`: 35 passed, 0 failed, native-ok 4 and 4 (`run_c3d.log`).
- 2 files for the as-built (h) branches: 7 passed, 0 failed, native-ok 1 and 1 (`run_c3d_2.log`).
- `EvaluatedOtherwiseLiveTests` 3 of 3 (`selftest_c3d.log`, the class alone against c3d, not the whole suite).
- **Not re-run on c3d by me:** Job C's earlier 49 tests, Job B's 13 must-verify and `CommandLineCommaPasteTests` (last run by
  me on c3c; c3d's README reports hook runs of every `source_*` test as their headers say).

## New since report 6
(h): `source_defined_grouped.c` (verified), `source_defined_alternative_tokens.cpp` (verified: C++ `not`/`or` group);
must-fail `negative/source_defined_in_argument.c`, `_in_argument_keyword.cpp`, `_in_replacement_argument.c` (at the `#if`),
`_in_system_condition_argument.c`, `source_system_condition_defined.c` (a grouping `defined` in a system condition's macro).
S1: `negative/source_system_condition_paste.c`, `_comma.c` (two errors, one at each `#define`), `source_defined_paster.c`
(verified), `negative/source_system_paste_on_the_left.c` (glibc's `__GLIBC_USE(5)`, platform: linux: this machine has one),
`negative/source_computed_include_{function_like,two_tokens,predefined}.c`.

## Things to know
- `HAS_X` live: gcc and clang reject it under `-Wall -Wextra -Werror` (`-Wexpansion-to-defined`), so no `native-ok` test can
  hold it. `source_defined_grouped.c` has it in a skipped group; the LIVE form is a case of `EvaluatedOtherwiseLiveTests`.
- A GNU comma use on a line that is not UTF-8 is also a case there: the harness reads a test as UTF-8. You asked about
  `.gitattributes`: `git diff --no-index --numstat` shows `1 0` for a file with byte 0x80, so git calls it text; no line needed.
- The system-condition pins (paste, comma, the two `defined`) use the `system_fixture` hook, so they carry no
  `platform: linux` (a deviation from your wording: the fixture is portable).
- `scripts/test_run_tests.py` differs from HEAD by two classes, both 683's: `CommandLineCommaPasteTests`,
  `EvaluatedOtherwiseLiveTests`.

No process of mine is left; nothing committed or `git add`ed.

## Final jobC-files.txt (64 lines: 63 tests and the fixture header), `build/m4.6/s11/test-mutator-679b/jobC-files.txt`
```
tests/annotations/pp_va_opt_comma.c
tests/annotations/negative/pp_va_opt_comma_precondition.c
tests/scalar/negative/source_comma_paste_named_parameter.c
tests/scalar/negative/source_comma_paste_count.c
tests/scalar/source_assert_over_lines.c
tests/scalar/negative/source_line_in_multi_line_call.c
tests/scalar/negative/source_line_after_splice.c
tests/scalar/negative/source_line_single_use.c
tests/scalar/source_plain_char_constant_in_if.c
tests/scalar/negative/source_u_char_constant_in_if.c
tests/scalar/negative/source_u8_char_constant_through_macro.c
tests/scalar/source_largest_integer_in_if.c
tests/scalar/negative/source_integer_above_u64_in_if.c
tests/scalar/negative/source_integer_above_u64_through_macro.c
tests/scalar/negative/source_u_char_constant_command_line.c
tests/scalar/source_system_paste_in_condition.c
tests/scalar/negative/source_paste_reached_from_if.c
tests/scalar/negative/source_assertion_formed_by_paste.c
tests/scalar/source_push_macro_plain_literal.c
tests/scalar/negative/source_push_macro_prefixed_literal.c
tests/scalar/negative/source_pop_macro_argument_from_macro.c
tests/scalar/source_comma_paste_uses.c
tests/scalar/source_comma_paste_unused.c
tests/scalar/source_predicate_names_outside_conditions.c
tests/scalar/negative/source_comma_paste_empty_argument.c
tests/scalar/negative/source_comma_paste_through_macro.c
tests/scalar/negative/source_comma_paste_on_if_line.c
tests/scalar/negative/source_predicate_name_in_if.c
tests/scalar/negative/source_line_command_line.c
tests/scalar/source_computed_include_quoted.c
tests/scalar/headers/source_computed_include.h
tests/scalar/negative/source_computed_include_angle.c
tests/scalar/negative/source_computed_include_angle_through_macro.c
tests/scalar/negative/source_integer_from_2_63_in_if.c
tests/scalar/source_comma_paste_in_argument.c
tests/scalar/negative/source_comma_paste_empty_in_argument.c
tests/scalar/negative/source_integer_wb_from_2_63_in_if.c
tests/scalar/negative/source_integer_z_from_2_63_in_if.cpp
tests/scalar/negative/source_integer_uz_from_2_63_in_if.cpp
tests/scalar/negative/source_system_paste_of_parameters.c
tests/scalar/negative/source_raw_close_delimiter_splice.cpp
tests/scalar/source_system_condition_macro.c
tests/scalar/negative/source_constant_in_unreached_macro.c
tests/scalar/negative/source_integer_in_unreached_macro.c
tests/scalar/negative/source_constant_formed_name_in_paste.c
tests/scalar/negative/source_paste_argument_formed_name.c
tests/scalar/negative/source_system_condition_constant.c
tests/scalar/negative/source_system_condition_predicate.c
tests/scalar/negative/source_computed_include_pasted.c
tests/scalar/negative/source_computed_include_stringized.c
tests/scalar/source_defined_grouped.c
tests/scalar/source_defined_paster.c
tests/scalar/negative/source_defined_in_argument.c
tests/scalar/negative/source_defined_in_argument_keyword.cpp
tests/scalar/negative/source_defined_in_replacement_argument.c
tests/scalar/negative/source_defined_in_system_condition_argument.c
tests/scalar/negative/source_system_condition_paste.c
tests/scalar/negative/source_system_condition_comma.c
tests/scalar/negative/source_system_paste_on_the_left.c
tests/scalar/negative/source_computed_include_function_like.c
tests/scalar/negative/source_computed_include_two_tokens.c
tests/scalar/negative/source_computed_include_predefined.c
tests/scalar/source_defined_alternative_tokens.cpp
tests/scalar/negative/source_system_condition_defined.c
```
