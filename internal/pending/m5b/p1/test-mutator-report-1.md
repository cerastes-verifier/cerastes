# test-mutator, report 1 (2026-12-26): drafts and flips, before the code is run

Nothing in `tests/`, `doc/` or `scripts/` is changed. No draft has been run; `counsel` calls: 0. Paths are under `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/test-mutator/`.

## Checks done [R]
- `run_tests.py --check-headers` on a scratch copy of `tests/` + doc examples with `flips.diff` applied and the drafts copied in (EDG tables of `build/override`): 14342 of 14342 headers ok, 0 orphans.
- Every native-ok draft and the two flipped native-ok files compile with clang-21 and gcc-16 (and ++) with `-Wall -Wextra -Werror` in their modes.
- `git apply --check` of `flips.diff` and `fixture.diff` against W: both apply.

## How to move in (together)
`git -C W apply flips.diff`; `cp -a drafts/tests drafts/doc W/` (keeps the symlink `tests/scalar/headers/pragma_named_link.h`); `git -C W apply fixture.diff`. The two new `twin:` lines of the flips name a draft, so flips without drafts fail check-headers.
`gen.py` writes `drafts/` (line numbers computed); `flips.py` writes `flips.diff`.

## flips.diff against comparison.md
Rows 1 to 5 and 7 to 10: exactly the approved outcomes and lines. Row 6: the first line only; NOT changed, and so failing until the owner's word:
`tests/annotations/negative/forall_function_template_decltype.cpp` (`unsupported_annotation_expression @ L10`) and `doc/modules/ROOT/examples/annotations/errors/forall_decltype_parameter.cpp` (`... @ L9`).
Beyond the expect lines: row 1's file moves to `tests/scalar/pragma_gcc_diagnostic_push_pop.c` and gains `native-ok` and `twin-exempt` (the harness requires both there); removed expect lines became comment lines so no line moves; the `twin:` of the three fnptr files is now `tests/memory/fnptr_typedef_redeclared_equal.c`; `Pins:` comments and markers updated; a blank line removed in the moved fnptr file so L12 stays L12.

## Needs a decision
1. `fixture.diff` (a new system header and one name in `SystemFixtureTests`, `scripts/testdata` + `scripts/test_run_tests.py`) is outside my files: apply it, or drop `pragma_system_diag_pragma.c` (rule G5 then has no test).
2. `ignored`/`warning` cannot stand in a native-ok test (`_NEUTRALISE_RE`), and any positive that includes `<cerastes.h>` must be native-ok. So the positives and `pragmas_accepted.c` use `error` where the plan and your message say `ignored`; the accepted `ignored`/`warning` lines are pinned inside `negative/pragma_diagnostic_forms.c` (a refusal of them adds a report). I did not weaken the harness.
3. `[[maybe_unused]]` in a dropped position is refused by gcc and clang, so it cannot be a native-ok must-verify: pinned as accepted lines inside the `attr_dropped_*` tests; the positives use `__attribute__((unused))` after an enumeration's brace.

## Already covered, no new test
`once` in a header (`annotations/two_readings_header.c`); `noreturn` on a function (also in `attr_allowed_ok.c`); a libc++ header running `_Pragma` (`annotations/macro_channel_libcxx_nested_ok.cpp`, `<vector>`, linux); `__COUNTER__`/`_Pragma` by paste and `-D` (`pp_counter_paste*.c`, `pp_pragma_paste.c`, `pp_cmdline_*.c`) and inside CHECK/GHOST (`pp_counter_check.c`, `pp_counter_ghost.c`, `pp_pragma_check.c`, `pp_pragma_ghost.c`). No file under `tests/` can reach the events reader (the scan reports first): its must-fail is V's hook/self-test.
`rev1.c` became `pp_event_prevented_operator.c`: the scan refuses the own file's `_Pragma` first, so the two-readings comparison is not what reports it (the plan says it is the comparison's test).

## Uncertain lines (question 160 after the run)
- Warning tags of the `attr_dropped_*` tests come from table T-A (old pin); warnings on the held (`using`, namespace) rows and on the accepted `[[maybe_unused]]` lines are unknown.
- `attr_noreturn_macro_twice.c`: one report or two at the line. `attr_noreturn_two_declarators.c`: what stands on `g` is unknown. `unsupported` against `unrecognized` for `omp::` is the reader's choice.
- `attr_allowed_ok*.c`: an `unattached_attribute` warning on the dropped `unused` would fail a verified test (move the line into a rejected one).
- `pragma_ivdep_rejected.c`: that its invariant proves without the pragma is not run. `fnptr_typedef_redeclared_table_element.c`: the c++20 run was not probed.
- `pragma_gcc_diagnostic_push_pop.c` has no contract: the harness needs a position-map entry for a verified test; not run.

## Table (all results: not run)

| File | Rule | Expected (rej c- = rejected cerastes-, W = warning) | Result |
|---|---|---|---|
| `doc/modules/ROOT/examples/verifying/attribute_dropped_rejected.c` | 0017 / 0011 (page example) | rej c-unsupported_attribute@L11 | not run |
| `doc/modules/ROOT/examples/verifying/pragma_ivdep_rejected.c` | 0017 / 0011 (page example) | rej c-unsupported_pragma@L15 | not run |
| `doc/modules/ROOT/examples/verifying/pragmas_accepted.c` | 0017 / 0011 (page example) | verified | not run |
| `tests/annotations/negative/pp_event_annotation_macros.c` | 0074 item 18 | rej c-preprocessor_state_change@L40; rej c-preprocessor_state_change@L41; rej c-preprocessor_state_change@L47; rej c-preprocessor_state_change@L48; rej c-preprocessor_state_change@L52; rej c-preprocessor_state_change@L53; rej c-preprocessor_state_change@L54; rej c-preprocessor_state_change@L56; rej c-preprocessor_state_change@L68; rej c-preprocessor_state_change@L72; rej c-preprocessor_state_change@L77 | not run |
| `tests/annotations/negative/pp_event_glibc_ivdep.c` | 0074 item 18 | rej c-preprocessor_state_change@L16 | not run |
| `tests/annotations/negative/pp_event_prevented_operator.c` | 0074 item 18 | rej c-preprocessor_state_change@L14 | not run |
| `tests/memory/fnptr_typedef_redeclared_equal.c` | 0076 item 12 (744) | verified | not run |
| `tests/memory/negative/fnptr_typedef_redeclared_equal_requires.c` | 0076 item 12 (744) | error precondition@L18 | not run |
| `tests/memory/negative/fnptr_typedef_redeclared_table_element.c` | 0076 item 12 (744) | rej attr_redeclaration_mismatch@L10 | not run |
| `tests/memory/negative/pragma_system_diag_pragma.c` | 0017 item 5 | rej c-diagnostic_pragma_in_verify@L8 | not run |
| `tests/scalar/attr_allowed_ok.c` | 0011 attributes | verified | not run |
| `tests/scalar/attr_allowed_ok_cpp.cpp` | 0011 attributes | verified | not run |
| `tests/scalar/negative/attr_alias_alignas.cpp` | 0011 attributes | rej c-unsupported_attribute@L9; W unattached_attribute@L9 | not run |
| `tests/scalar/negative/attr_alignas_macro_argument.cpp` | 0011 attributes | rej c-unsupported_attribute@L11; W unattached_attribute@L11 | not run |
| `tests/scalar/negative/attr_dropped_beside_warning.c` | 0011 attributes | rej c-unsupported_attribute@L9; W assign_where_compare_meant@L15 | not run |
| `tests/scalar/negative/attr_dropped_class_scope.c` | 0011 attributes | rej c-unsupported_attribute@L11; W attributes_with_no_decl@L11 | not run |
| `tests/scalar/negative/attr_dropped_compound_literal.c` | 0011 attributes | rej c-unsupported_attribute@L13; W wrong_entity_for_attribute@L13 | not run |
| `tests/scalar/negative/attr_dropped_file_scope.c` | 0011 attributes | rej c-unsupported_attribute@L15; W exp_declaration@L15; rej c-unsupported_attribute@L16; W exp_declaration@L16; rej c-unrecognized_attribute@L17; W exp_declaration@L17; W exp_declaration@L18 | not run |
| `tests/scalar/negative/attr_dropped_file_scope_cpp.cpp` | 0011 attributes | rej c-unrecognized_attribute@L12; rej c-unrecognized_attribute@L16; rej c-unrecognized_attribute@L21; rej c-unrecognized_attribute@L26; rej c-unrecognized_attribute@L29 | not run |
| `tests/scalar/negative/attr_dropped_static_assert.c` | 0011 attributes | rej c-unsupported_attribute@L9; rej c-unsupported_attribute@L16 | not run |
| `tests/scalar/negative/attr_dropped_tag_without_declarator.c` | 0011 attributes | rej c-unsupported_attribute@L15; W unattached_attribute@L15; rej c-unsupported_attribute@L16; W unattached_attribute@L16; rej c-unsupported_attribute@L17; W unattached_attribute@L17; rej c-unsupported_attribute@L18; W unattached_attribute@L18 | not run |
| `tests/scalar/negative/attr_dropped_type_id.c` | 0011 attributes | rej c-unsupported_attribute@L14; W wrong_entity_for_attribute@L14; rej c-unsupported_attribute@L15; W wrong_entity_for_attribute@L15 | not run |
| `tests/scalar/negative/attr_dropped_using_enum_linkage.cpp` | 0011 attributes | rej c-unsupported_attribute@L22; rej c-unsupported_attribute@L24; W attributes_ignored@L24 | not run |
| `tests/scalar/negative/attr_dropped_void_parameter.c` | 0011 attributes | rej c-unsupported_attribute@L9; W wrong_entity_for_attribute@L9 | not run |
| `tests/scalar/negative/attr_mode_sizeof.c` | 0011 attributes | rej c-unsupported_attribute@L11 | not run |
| `tests/scalar/negative/attr_noreturn_macro_twice.c` | 0011 attributes | rej c-unsupported_attribute@L11 | not run |
| `tests/scalar/negative/attr_noreturn_two_declarators.c` | 0011 attributes | rej c-unsupported_attribute@L8 | not run |
| `tests/scalar/negative/attr_using_and_namespace.cpp` | 0011 attributes | rej c-unrecognized_attribute@L28; rej c-unrecognized_attribute@L29; rej c-unrecognized_attribute@L31 | not run |
| `tests/scalar/negative/pragma_diagnostic_forms.c` | 0017 closed list | rej c-unsupported_pragma@L15; rej c-unsupported_pragma@L16; W exp_string_literal@L16; rej c-unsupported_pragma@L17; rej c-unsupported_pragma@L18 | not run |
| `tests/scalar/negative/pragma_edg_own_report.c` | 0017 closed list | rej unrecognized_gcc_pragma@L10; rej unrecognized_pragma@L11; rej unrecognized_pragma@L12 | not run |
| `tests/scalar/negative/pragma_erased_only.c` | 0017 closed list | rej c-unsupported_pragma@L19 | not run |
| `tests/scalar/negative/pragma_forms.c` | 0017 closed list | rej c-unsupported_pragma@L20; rej c-unsupported_pragma@L35; rej c-unsupported_pragma@L52; rej c-unsupported_pragma@L70 | not run |
| `tests/scalar/negative/pragma_gcc_other.c` | 0017 closed list | rej c-unsupported_pragma@L21; rej c-unsupported_pragma@L36; rej c-unsupported_pragma@L44; rej c-unsupported_pragma@L45; rej c-unsupported_pragma@L46; rej c-unsupported_pragma@L47; rej c-unsupported_pragma@L48 | not run |
| `tests/scalar/negative/pragma_gcc_target.c` | 0017 closed list | rej c-unsupported_attribute@L9 | not run |
| `tests/scalar/negative/pragma_header_twice.c` | 0017 closed list | rej c-unsupported_pragma@pragma_twice.h:L2 | not run |
| `tests/scalar/negative/pragma_header_two_names.c` | 0017 closed list | rej c-unsupported_pragma@pragma_named.h:L2 | not run |
| `tests/scalar/negative/pragma_ivdep.c` | 0017 closed list | rej c-unsupported_pragma@L17; rej c-unsupported_pragma@L30; W pragma_must_precede_statement@L30 | not run |
| `tests/scalar/negative/pragma_ivdep_no_loop.c` | 0017 closed list | rej c-unsupported_pragma@L9; W pragma_must_precede_statement@L9 | not run |
| `tests/scalar/negative/pragma_operator.c` | 0017 closed list | rej c-preprocessor_state_change@L18; rej c-preprocessor_state_change@L9 | not run |
| `tests/scalar/negative/pragma_skipped_and_live.c` | 0017 closed list | rej c-unsupported_pragma@L19 | not run |
| `tests/scalar/negative/pragma_system_header_primary.c` | 0017 closed list | rej c-unsupported_pragma@L9; W pragma_gcc_system_header_in_primary_file@L9 | not run |
| `tests/scalar/pragma_diagnostic_ok.c` | 0017 closed list | verified | not run |
| `tests/scalar/pragma_diagnostic_word_macro_ok.c` | 0017 closed list | verified | not run |
| `tests/scalar/pragma_skipped_group_ok.c` | 0017 closed list | verified | not run |
| `tests/scalar/pragma_skipped_other_ok.c` | 0017 closed list | verified | not run |

Helper headers: `tests/scalar/headers/{pragma_skipped,pragma_twice,pragma_named}.h`, `pragma_named_link.h` (symlink).
