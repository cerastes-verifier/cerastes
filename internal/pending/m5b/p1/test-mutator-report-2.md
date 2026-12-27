# test-mutator, report 2 (2026-12-26): moved in and run on frozen/c1a

**No net fails to refuse what its rule says** [R]. One tag finding (F1 below), not a soundness one.

## Done
- `flips.diff`, drafts, `fixture.diff` moved into W; `git add -N`, nothing staged, no commit.
- 1604: the second expect line replaced by a comment (lines unmoved) in `forall_function_template_decltype.cpp` and the page example, `Pins:` brought up; both pass.
- 1605: eight new tests `tests/memory/{,negative/}struct_array_*temporary*.cpp` (element at a symbolic index, bound, wrong value, `sizeof` pair, `case` label pair, the pointer pin). All give the rule's result; no refusal of the forms is needed.
- Audit C a: `annotation_substitution_error` back in `SELFTEST_ONLY_TAGS`; tests/README.md and the `ChecksSelftestTests` comment brought up; `Pins:`/`c-only`/`Mutation` texts of the flipped files say what the tip does.
- b: `memory/negative/reject_qualified_pointer_return.c` (encoder refusal beside #120): pass.
- c: `EventsReaderTests` (8 tests) in `scripts/test_run_tests.py`, added to the list of e2e classes that may not skip silently: pass. It checks the class and the chain of each event.

## Runs [R]
- `run_tests.py -j 6` over 63 new and flipped files: 150 passed, 8 failed (five files, below); after the corrections each passes. 1605 tests: 8 files, `sizeof` pair corrected. Both modes where the header says so.
- Self-test classes `RealTagCoverageTests ChecksSelftestTests SystemFixtureTests EventsReaderTests UsedTagsTwinTests E2EGateTests`: 26 OK. `--check-headers`: 14351 of 14351.
- Run from a private copy of `scripts/ tests/ doc examples` with its own `build/env.sh` on frozen/c1a (W/build/env.sh is stale and untouched); removed afterwards. For `cerastes-fe.sh` its `CERASTES_EDG_SRC_ACTIVE` was set to `W/third_party/edg` (path check only).
- Not run: the whole `run_selftests.py`, the full suite, the rejection-corpus proof.

## F1: a tag finding (yours, and V's file)
The attribute gate says `unrecognized_attribute` for every standard-syntax `[[gnu::X]]`: `constructor`, `cold`, `aligned`, on a static assertion or after a struct's brace (C23, and `constructor` in C++20). `__attribute__((constructor))` gets `unsupported_attribute`. Record 0011 says `unrecognized` where the front end does not know the attribute. Probably `known_to_front_end` (`src/backend/pp_events.cpp`): `attribute_is_supported` answers FALSE for (`gnu`, std family) [I]. The refusal stands either way. No test expects either tag for a `gnu::` form. I would fix the reader and add one line.

## Corrections of new tests' own lines (question 160)
1. `struct_array_temporary_sizeof{,_wrong}.cpp`: `r == 2 * sizeof(int)` compares an `int` with `size_t` and adds a `conversion` row of the contract's own; the contracts say 8 and 4.
2. `attr_allowed_ok{,_cpp}`: `unused` after an enumeration's brace warns #1866, which a verified test may not list. The line moved, as an accepted line, to `attr_dropped_tag_without_declarator.c`.
3. `attr_dropped_tag_without_declarator.c`: `__attribute__((constructor))` after a struct's brace is HELD in the IL (table T-A, C.after-close, gctor), so the encoder refused it and the last gate, rightly, stayed silent on the other three lines (each refused when alone [R]). The line now says `[[nosuch::a]]` (`unrecognized_attribute`); `[[gnu::constructor]]` there showed F1.
4. `attr_dropped_beside_warning.c`: EDG also warns `set_but_not_used`.
5. `attr_using_and_namespace.cpp`: the accepted `[[maybe_unused]]` lines warn `wrong_entity_for_attribute` (accepted all the same).

## For your pages
- `annotations.adoc` (about L1717) still names `cerastes-annotation_substitution_error` as a user's error; only the hook reaches it now.
- `memory.adoc` (about L537): a braced temporary's array element inside a larger initializer now verifies (1605).
- `pragma_ivdep_rejected.c` without its pragma verifies in both modes [R], so the refusal is its only report.

## Table (file, expected, result)

| File | Expected (rej c- = rejected cerastes-, W = warning, FE = frontend-error) | Result |
|---|---|---|
| `ex:annotations/errors/forall_decltype_parameter.cpp` | FE bad_attribute_template_substitution@L9 | pass |
| `ex:verifying/attribute_dropped_rejected.c` | rej c-unsupported_attribute@L11 | pass |
| `ex:verifying/pragma_ivdep_rejected.c` | rej c-unsupported_pragma@L15 | pass |
| `ex:verifying/pragmas_accepted.c` | verified | pass |
| `annotations/negative/forall_function_template_decltype.cpp` | FE bad_attribute_template_substitution@L10 | pass |
| `annotations/negative/forall_function_template_decltype_plain_param.cpp` | FE bad_attribute_template_substitution@L9 | pass |
| `annotations/negative/forall_function_template_decltype_unused.cpp` | FE bad_attribute_template_substitution@L9 | pass |
| `annotations/negative/generic_lambda_pack_in_template_contract.cpp` | FE generic_lambda_not_scanned_again@L12; FE no_matching_function@L12; FE bad_attribute_template_substitution@L12 | pass |
| `annotations/negative/lemma_reject_call_in_code_before_lemma.c` | rej spec_only_redeclares@L16; W implicit_func_decl@L13; W decl_incompatible_with_previous_use@L16 | pass |
| `annotations/negative/lemma_reject_call_later_lemma.c` | rej spec_only_redeclares@L18; W implicit_func_decl@L15; W decl_incompatible_with_previous_use@L18 | pass |
| `annotations/negative/lemma_reject_unanchored_hand_assert_deprecated.c` | rej spec_only_not_alone@L14 | pass |
| `annotations/negative/lemma_reject_unanchored_hand_assert_extension.c` | rej spec_only_not_alone@L14 | pass |
| `annotations/negative/lemma_reject_unanchored_hand_assert_extern_c.cpp` | rej spec_only_not_alone@L10 | pass |
| `annotations/negative/pp_event_annotation_macros.c` | rej c-preprocessor_state_change@L40; rej c-preprocessor_state_change@L41; rej c-preprocessor_state_change@L47; rej c-preprocessor_state_change@L48; rej c-preprocessor_state_change@L52; rej c-preprocessor_state_change@L53; rej c-preprocessor_state_change@L54; rej c-preprocessor_state_change@L56; rej c-preprocessor_state_change@L68; rej c-preprocessor_state_change@L72; rej c-preprocessor_state_change@L77 | pass |
| `annotations/negative/pp_event_glibc_ivdep.c` | rej c-preprocessor_state_change@L16 | pass |
| `annotations/negative/pp_event_prevented_operator.c` | rej c-preprocessor_state_change@L14 | pass |
| `il/m3/p3d_diag_pragmas.cpp` | W integer_overflow@L10; W integer_overflow@L14; W unrecognized_pragma@L15; W integer_overflow@L16; W integer_overflow@L18 | pass |
| `memory/fnptr_typedef_redeclared_equal.c` | verified | pass |
| `memory/negative/fnptr_typedef_redeclared_equal_requires.c` | error precondition@L18 | pass |
| `memory/negative/fnptr_typedef_redeclared_table_element.c` | rej attr_redeclaration_mismatch@L10 | pass |
| `memory/negative/fnptr_typedef_repeated.c` | rej attr_redeclaration_mismatch@L12 | pass |
| `memory/negative/fnptr_typedef_repeated_plain_first.c` | rej attr_redeclaration_mismatch@L12 | pass |
| `memory/negative/fnptr_typedef_repeated_requires.c` | rej attr_redeclaration_mismatch@L12 | pass |
| `memory/negative/pragma_system_diag_pragma.c` | rej c-diagnostic_pragma_in_verify@L8 | pass |
| `memory/negative/reject_qualified_pointer_arg.c` | rej incompatible_param@L18 | pass |
| `memory/negative/reject_qualified_pointer_init.c` | rej bad_initializer_type@L13 | pass |
| `memory/negative/reject_qualified_pointer_return.c` | rej c-unsupported_expression@L11; W bad_return_value_type@L11 | pass |
| `memory/negative/struct_array_reject_temporary_pointer.cpp` | rej c-unsupported_expression@L15 | pass |
| `memory/negative/struct_array_temporary_case_wrong.cpp` | error postcondition@L20 | pass |
| `memory/negative/struct_array_temporary_element_bound.cpp` | error out-of-bounds@L17 | pass |
| `memory/negative/struct_array_temporary_element_wrong.cpp` | error postcondition@L17 | pass |
| `memory/negative/struct_array_temporary_sizeof_wrong.cpp` | error postcondition@L15 | pass |
| `memory/struct_array_temporary_case.cpp` | verified | pass |
| `memory/struct_array_temporary_element.cpp` | verified | pass |
| `memory/struct_array_temporary_sizeof.cpp` | verified | pass |
| `scalar/attr_allowed_ok.c` | verified | pass |
| `scalar/attr_allowed_ok_cpp.cpp` | verified | pass |
| `scalar/negative/attr_alias_alignas.cpp` | rej c-unsupported_attribute@L9; W unattached_attribute@L9 | pass |
| `scalar/negative/attr_alignas_macro_argument.cpp` | rej c-unsupported_attribute@L11; W unattached_attribute@L11 | pass |
| `scalar/negative/attr_dropped_beside_warning.c` | rej c-unsupported_attribute@L10; W set_but_not_used@L15; W assign_where_compare_meant@L16 | pass |
| `scalar/negative/attr_dropped_class_scope.c` | rej c-unsupported_attribute@L11; W attributes_with_no_decl@L11 | pass |
| `scalar/negative/attr_dropped_compound_literal.c` | rej c-unsupported_attribute@L13; W wrong_entity_for_attribute@L13 | pass |
| `scalar/negative/attr_dropped_file_scope.c` | rej c-unsupported_attribute@L15; W exp_declaration@L15; rej c-unsupported_attribute@L16; W exp_declaration@L16; rej c-unrecognized_attribute@L17; W exp_declaration@L17; W exp_declaration@L18 | pass |
| `scalar/negative/attr_dropped_file_scope_cpp.cpp` | rej c-unrecognized_attribute@L12; rej c-unrecognized_attribute@L16; rej c-unrecognized_attribute@L21; rej c-unrecognized_attribute@L26; rej c-unrecognized_attribute@L29 | pass |
| `scalar/negative/attr_dropped_static_assert.c` | rej c-unsupported_attribute@L9; rej c-unsupported_attribute@L16 | pass |
| `scalar/negative/attr_dropped_tag_without_declarator.c` | rej c-unsupported_attribute@L15; W unattached_attribute@L15; rej c-unsupported_attribute@L16; W unattached_attribute@L16; rej c-unrecognized_attribute@L17; rej c-unsupported_attribute@L18; W unattached_attribute@L18; W unattached_attribute@L19 | pass |
| `scalar/negative/attr_dropped_type_id.c` | rej c-unsupported_attribute@L14; W wrong_entity_for_attribute@L14; rej c-unsupported_attribute@L15; W wrong_entity_for_attribute@L15 | pass |
| `scalar/negative/attr_dropped_using_enum_linkage.cpp` | rej c-unsupported_attribute@L22; rej c-unsupported_attribute@L24; W attributes_ignored@L24 | pass |
| `scalar/negative/attr_dropped_void_parameter.c` | rej c-unsupported_attribute@L9; W wrong_entity_for_attribute@L9 | pass |
| `scalar/negative/attr_mode_sizeof.c` | rej c-unsupported_attribute@L11 | pass |
| `scalar/negative/attr_noreturn_macro_twice.c` | rej c-unsupported_attribute@L11 | pass |
| `scalar/negative/attr_noreturn_two_declarators.c` | rej c-unsupported_attribute@L8 | pass |
| `scalar/negative/attr_using_and_namespace.cpp` | rej c-unrecognized_attribute@L31; rej c-unrecognized_attribute@L32; rej c-unrecognized_attribute@L34; W wrong_entity_for_attribute@L24; W wrong_entity_for_attribute@L25; W wrong_entity_for_attribute@L27 | pass |
| `scalar/negative/pragma_diagnostic_forms.c` | rej c-unsupported_pragma@L15; rej c-unsupported_pragma@L16; W exp_string_literal@L16; rej c-unsupported_pragma@L17; rej c-unsupported_pragma@L18 | pass |
| `scalar/negative/pragma_edg_own_report.c` | rej unrecognized_gcc_pragma@L10; rej unrecognized_pragma@L11; rej unrecognized_pragma@L12 | pass |
| `scalar/negative/pragma_erased_only.c` | rej c-unsupported_pragma@L19 | pass |
| `scalar/negative/pragma_forms.c` | rej c-unsupported_pragma@L20; rej c-unsupported_pragma@L35; rej c-unsupported_pragma@L52; rej c-unsupported_pragma@L70 | pass |
| `scalar/negative/pragma_gcc_other.c` | rej c-unsupported_pragma@L21; rej c-unsupported_pragma@L36; rej c-unsupported_pragma@L44; rej c-unsupported_pragma@L45; rej c-unsupported_pragma@L46; rej c-unsupported_pragma@L47; rej c-unsupported_pragma@L48 | pass |
| `scalar/negative/pragma_gcc_target.c` | rej c-unsupported_attribute@L9 | pass |
| `scalar/negative/pragma_header_twice.c` | rej c-unsupported_pragma@pragma_twice.h:L2 | pass |
| `scalar/negative/pragma_header_two_names.c` | rej c-unsupported_pragma@pragma_named.h:L2 | pass |
| `scalar/negative/pragma_ivdep.c` | rej c-unsupported_pragma@L17; rej c-unsupported_pragma@L30; W pragma_must_precede_statement@L30 | pass |
| `scalar/negative/pragma_ivdep_no_loop.c` | rej c-unsupported_pragma@L9; W pragma_must_precede_statement@L9 | pass |
| `scalar/negative/pragma_operator.c` | rej c-preprocessor_state_change@L18; rej c-preprocessor_state_change@L9 | pass |
| `scalar/negative/pragma_skipped_and_live.c` | rej c-unsupported_pragma@L19 | pass |
| `scalar/negative/pragma_system_header_primary.c` | rej c-unsupported_pragma@L9; W pragma_gcc_system_header_in_primary_file@L9 | pass |
| `scalar/pragma_diagnostic_ok.c` | verified | pass |
| `scalar/pragma_diagnostic_word_macro_ok.c` | verified | pass |
| `scalar/pragma_gcc_diagnostic_push_pop.c` | verified | pass |
| `scalar/pragma_skipped_group_ok.c` | verified | pass |
| `scalar/pragma_skipped_other_ok.c` | verified | pass |
