# COMMITS.md (test-mutator-F, last by test-mutator-H): what each commit takes from S/drafts/ on the merged tree

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b2
Commits in this order: pin, c7, literals, commit3.  A file of set `X` is copied from S/drafts/X/<path> to W/<path>.

## Added by test-mutator-G (re-read Z's two findings, the noreturn audit, the alias pair)
- The new rows stand at the end of the c7 and commit3 tables; `reject_empty_braces_type_wrong.cpp` was split (its three rows that only the
  check at the constant's place refuses are in `..._type_at_its_place_wrong.cpp`: once the scan refuses, the other check's errors are not printed).
- Nine of E's and F's files (`sizeof_operand_types*`, `array_bound_sizeof_{call,operand}*`) printed `set_but_not_used` in runs that reach
  Silicon, which the harness refuses: each now reads the variable on its `return` line.  Same values, same `expect:` lines, same line numbers.
- `empty_braces_of_a_structure_alias.cpp` and its twin hold **from asm5 on** (asm4 refuses both wrongly).  The refused one beside them holds on
  asm4 and asm5-try.
- Two wrong programs found with these tests: noreturn through a library trait (question 2042, the C++ library row closes it;
  S/test-mutator-G/finding/) and `__datasizeof` in front of the braces (closed in asm4; pinned by `..._behind_a_unary_operator.cpp`).

## Added by test-mutator-H (re-read Z2's two roads, and C7 (v) as committed)
- New `c7/.../reject_empty_braces_behind_a_comparison.cpp` (seven rows; each, and the whole file, verified on asm4 and p3base with the value that the binaries do not have).
- `empty_braces_that_hide_no_type.cpp` and its twin gained variables named like a library's alias (C7 (v) (4)): **these hold from asm5 on** (asm4 refuses `int* pointer{}` and
  `const char* iterator{}`; verified on p3base, native-ok). `reject_empty_braces_of_a_library_alias.cpp` gained the refused row of a class named like a library's alias (asm4: L12,14).
- On asm5: the accepted file lost `of_a_computed_alias_of_the_same_name` (`-> Nil {}` is now judged by the name, C7 (v) (2)); the case is a refused row (L30) of
  `reject_empty_braces_of_a_computed_alias.cpp`, whose earlier rows moved to L24..27.  The accepted file's comments say that a trailing return type is judged by its name.

## Added after re-read Z3 (record 0084 C7 (v) points (1) and (3)); measured on asm6, **set c7 is to run again on asm7**
- New `c7/.../reject_empty_braces_behind_a_less_than_in_arguments.cpp` (the auditor's co_g, te_g, te_loop, nsfun, min_sizeof as five rows; the whole file verified on asm6, g++-16 and
  clang++-21 return 1,2,7,2,8 where 4,1,0,1,4 is verified).
- The accepted file gained `cerastes::seq<..>{}` with a class template's arguments inside its own (with `<vector>`), and its twin an `error check` row.

## Added on asm7 and asm8 (the coordinator's words; re-read Z4; `mutate.py --validate` over the merged tree)
- `reject_empty_braces_behind_a_less_than_in_arguments.cpp` gained the two label rows (re-read Z4), now seven rows.
- For `mutate.py --validate` (no target in an empty body; no raw string or splice outside a directive in its lexer): functions moved into new headers of the tests, and
  three c7 functions got something to mutate.  **Headers to copy with their sets** (each is a row below).  With doc/ a real directory, validate is clean over the merged tree.
- The row with class templates' arguments inside arguments is back in the accepted file (asm7 refused it, asm8 takes it), with `<vector>`.

## Read first
- **State of W:** pin and walker are committed (404ac20508, 1d45ccd40d).  Start at section 2.
- **Build:** c7 (with `tests/annotations/seq_class_construct.cpp`) on S/frozen/asm6: 52 files, 89 passed, 0 failed (S/test-mutator-H/asm6-c7.log).  2029, 2034, commit3,
  c5 and back on asm5: 80 files, 143 passed, 0 failed (asm5-2029.log).  Real harness on the merged tree (refusals, Silicon, native-ok).  asm6 differs from
  asm5 in one over-refusal alone (`cerastes::seq<int>{}`), so asm5's results of the other sets stand.
  Self-test classes on asm5 (45 tests, the three selftest diffs applied): 44 OK and one `SystemFixtureTests` failure that comes from the copy's path (the
  fixtures are compiled into the build); that class alone, at the build's compiled-in path, on asm6: 6 of 6 OK (selftests-fixture.log).
  `--check-headers` on the merged tree: 15799 of 15799, 0 orphans.
- **Not run:** each commit by itself (all diffs were in one binary); the whole `run_tests.py`; lint_viper, format.sh, run_selftests.py, mutation.
- **The selftest diffs** `2029`, `c5`, `back` apply in that order (offsets; back with fuzz 1).
- **Order:** c7 needs the pin (the fork's `unattached_contract_attributes`).  The literals commit alone accepts a raw literal over a line's end as a macro's
  argument in an array's size; commit3's literal rule refuses it (back/.../reject_literal_length_over_a_line_end.cpp).

## What changed since E's version
- c7: new `annotations/contracts/redecl_written_same.c`, `annotations/negative/redecl_contract_later_judged.{c,cpp}` (question 2039), `scalar/
  empty_braces_of_a_plain_type.cpp` with its wrong twin and `negative/reject_empty_braces_type_wrong.cpp` (C7 (v)).
- literals: `literal_above_long_max_written_unsigned.c` and its twin gained `-9223372036854775807 - 1`.
- commit3: new `overload_string_literal.cpp`, `overload_other_namespace.cpp` (+ wrong twins), `negative/reject_overload_{string_literal,braced_list,
  reached_by_name}_wrong.cpp`, `negative/reject_array_bound_call_{library_header,library_return,deduced_return}_wrong.cpp`; `array_bound_sizeof_call.cpp` gained a
  trailing return type and a `<stdint.h>` type.  **Dropped** (S/test-mutator-F/dropped/): `reject_array_bound_call_library_{alias,argument,callee,type}_wrong.cpp`:
  each includes a header of the C++ library, which C4 now refuses by itself.

## 1. pin (fork pin move; question 2143, bugs 0046 and 0047): COMMITTED, 404ac20508
(For reference.)  Script diff, first: `patch -p1 < S/drafts/pin/selftest.diff` (scripts/test_run_tests.py: `import resource`, CharacterDeviceHeaderTests,
HeaderThatCannotBeOpenedTests; applies with fuzz 1).  Not tests, for you: S/drafts/pin/guard.cpp (the `#error` block for
register_attributes.cpp), S/drafts/pin/il-inventory-entry.md (into internal/il-inventory.md).  No count or floor of scripts/ moves.

| source under S/drafts/ (destination: the same path below the set name) | expect |
|---|---|
| pin/tests/scalar/devnull_include.c | verified; native-ok |
| pin/tests/scalar/negative/devnull_include_wrong.c | error postcondition L11 |

## 2. c7 (questions 2026 and 2039, record 0084 C7)
No script diff; no count, list or floor of scripts/ moves.

| source under S/drafts/ (destination: the same path below the set name) | expect |
|---|---|
| c7/tests/scalar/headers/empty_braces_at_the_end_of_a_head.h | (user header of empty_braces_that_hide_no_type.cpp) |
| c7/tests/annotations/contracts/redecl_written_same.c | verified; native-ok |
| c7/tests/annotations/negative/redecl_contract_later_judged.c | rej unsupported_expression L15,18,21,24,30 |
| c7/tests/annotations/negative/redecl_contract_later_judged.cpp | rej unsupported_expression L13,16 |
| c7/tests/memory/negative/reject_old_forged_by_a_macro.c | rej unsupported_expression L15,18 |
| c7/tests/memory/negative/reject_old_in_a_type_in_code.c | rej spec_call_in_code L15,16,17,22,31,37 |
| c7/tests/memory/negative/reject_operand_type_malloc.c | rej unsupported_expression L12 |
| c7/tests/memory/negative/reject_typeof_const_typedef.c | rej unsupported_expression L14,30,40,52,59 |
| c7/tests/memory/negative/sizeof_operand_malloc_wrong.c | error out-of-bounds L15 |
| c7/tests/memory/negative/sizeof_operand_old_const_wrong.c | error postcondition L13,24,31 |
| c7/tests/memory/negative/typeof_typedef_old_wrong.c | error permission L19; error postcondition L37 |
| c7/tests/memory/sizeof_operand_malloc.c | verified; native-ok |
| c7/tests/memory/sizeof_operand_old_const.c | verified; native-ok |
| c7/tests/memory/typeof_typedef_old.c | verified; native-ok |
| c7/tests/scalar/empty_braces_of_a_plain_type.cpp | verified; native-ok |
| c7/tests/scalar/negative/empty_braces_of_a_plain_type_wrong.cpp | error postcondition L14,15,16 |
| c7/tests/scalar/negative/reject_alignof_function_and_atomic_type.c | rej unsupported_expression L21,22,23,24,25,26,27,28; frontend-warning alignof_incomplete_type L24 |
| c7/tests/scalar/negative/reject_decltype_extension.cpp | rej unsupported_expression L16,18,19,20; frontend-warning set_but_not_used L18,19,20 |
| c7/tests/scalar/negative/reject_empty_braces_type_wrong.cpp | rej unsupported_expression L17,18,19 |
| c7/tests/scalar/negative/reject_operand_type_forms.c | rej unsupported_expression L18,19,20,21,22,23,24,25,26; frontend-warning std_alignof_with_expr_arg L26 |
| c7/tests/scalar/negative/reject_operand_type_library.cpp | rej unsupported_expression L19,20,21,22,23,24 |
| c7/tests/scalar/negative/reject_operand_type_null_arm.c | rej unsupported_expression L13,14,15,16,17; frontend-warning expr_has_no_effect L16 |
| c7/tests/scalar/negative/reject_operand_type_overloaded_call.c | rej unsupported_expression L10,11 |
| c7/tests/scalar/negative/reject_operand_type_places.c | rej unsupported_expression L15,22,30,40,49 |
| c7/tests/scalar/negative/reject_operand_type_statement_expression.c | rej unsupported_expression L19,20,21,22,23,24,25,26,27,28 |
| c7/tests/scalar/negative/reject_operand_type_statement_expression_evaluated.c | rej unsupported_expression L9 |
| c7/tests/scalar/negative/reject_typeof_enumeration_operator.c | rej unsupported_expression L17,18,19,20,21,22,23 |
| c7/tests/scalar/negative/reject_typeof_qualified_lvalue.c | rej unsupported_expression L11,12,13; frontend-warning set_but_not_used L12 |
| c7/tests/scalar/negative/reject_typeof_u8_element.c | rej unsupported_expression L9,10 |
| c7/tests/scalar/negative/sizeof_operand_types_c_wrong.c | error postcondition L20,26,34,43,50,58,66,72,80 |
| c7/tests/scalar/negative/sizeof_operand_types_cpp_wrong.cpp | error postcondition L21,29,35,48,55,61,67 |
| c7/tests/scalar/negative/sizeof_operand_types_wrong.c | error postcondition L18,25,31,37,44,52,61 |
| c7/tests/scalar/sizeof_operand_types.c | verified; native-ok |
| c7/tests/scalar/sizeof_operand_types.cpp | verified; native-ok |
| c7/tests/scalar/sizeof_operand_types_c.c | verified; native-ok |
| c7/tests/scalar/empty_braces_that_hide_no_type.cpp | verified; native-ok |
| c7/tests/scalar/headers/empty_braces_behind_parentheses.h | (user header of reject_empty_braces_in_a_header.cpp) |
| c7/tests/scalar/negative/empty_braces_that_hide_no_type_wrong.cpp | error postcondition L17,18,19,20,21; error check L22 |
| c7/tests/scalar/negative/reject_empty_braces_behind_a_comparison.cpp | rej unsupported_expression L27,28,29,30,31,32,33; frontend-warning deprecated_string_conv L33 |
| c7/tests/scalar/negative/reject_decltype_of_a_library_member.cpp | rej unsupported_expression L16,17 |
| c7/tests/scalar/negative/reject_empty_braces_behind_a_less_than_in_arguments.cpp | rej unsupported_expression L28,29,30,31,32,33,34 |
| c7/tests/scalar/negative/reject_empty_braces_behind_a_unary_operator.cpp | rej unsupported_expression L12,13,14,15 |
| c7/tests/scalar/negative/reject_empty_braces_behind_punctuation.cpp | rej unsupported_expression L19,20,21,22,24,26 |
| c7/tests/scalar/negative/reject_empty_braces_in_a_header.cpp | rej unsupported_expression @ tests/scalar/headers/empty_braces_behind_parentheses.h:L9 |
| c7/tests/scalar/negative/reject_empty_braces_in_a_later_contract.cpp | rej unsupported_expression L9 |
| c7/tests/scalar/negative/reject_empty_braces_of_a_computed_alias.cpp | rej unsupported_expression L24,25,26,27,30 |
| c7/tests/scalar/negative/reject_empty_braces_of_a_library_alias.cpp | rej unsupported_expression L12,14 |
| c7/tests/scalar/negative/reject_empty_braces_type_at_its_place_wrong.cpp | rej unsupported_expression L15,16,17 |
| c7/tests/scalar/negative/reject_empty_braces_under_sizeof.cpp | rej unsupported_expression L12,14,15,17; frontend-warning set_but_not_used L15 |
| c7/tests/scalar/negative/reject_empty_braces_written_by_a_command_line_macro.cpp | rej unsupported_expression L16; (verify-options -DPAIR={}) |
| c7/tests/scalar/negative/reject_empty_braces_written_by_a_macro.cpp | rej unsupported_expression L15,16 |
| c7/tests/scalar/empty_braces_of_a_structure_alias.cpp | verified; native-ok |
| c7/tests/scalar/negative/empty_braces_of_a_structure_alias_wrong.cpp | error postcondition L12,13 |
| c7/tests/scalar/negative/reject_empty_braces_of_a_computed_structure_alias.cpp | rej unsupported_expression L15 |

## 3. literals = 2029 + 2034 + question 2038 (A)   (own_text_false_include_raw_string.cpp is the EXISTING file, question 2037)
Script diff, second: `patch -p1 < S/drafts/2029/selftest.diff` (new class LiteralBytesTests before EvaluatedOtherwiseLiveTests).
No count or floor moves.

| source under S/drafts/ (destination: the same path below the set name) | expect |
|---|---|
| 2029/tests/scalar/headers/literal_before_macro_name_splice.h | (user header of literal_before_macro_name.cpp) |
| 2029/tests/scalar/headers/literal_raw_over_lines.h | (user header of literal_raw_over_lines.cpp) |
| 2029/tests/annotations/negative/own_text_false_include_raw_string.cpp | rej ambiguous_source_text L7 |
| 2029/tests/annotations/negative/own_text_raw_string_one_line_two_readings.cpp | rej unsupported_annotation L8 |
| 2029/tests/scalar/literal_above_long_max_written_unsigned.c | verified; native-ok |
| 2029/tests/scalar/literal_before_macro_name.cpp | verified; native-ok |
| 2029/tests/scalar/literal_raw_over_lines.cpp | verified; native-ok |
| 2029/tests/scalar/literal_touching_macro_name_c.c | verified; native-ok |
| 2029/tests/scalar/negative/literal_above_long_max_written_unsigned_wrong.c | error postcondition L13,19,25,31 |
| 2029/tests/scalar/negative/literal_before_macro_name_wrong.cpp | error postcondition L17,23 |
| 2029/tests/scalar/negative/literal_raw_over_lines_wrong.cpp | error postcondition L15,22 |
| 2029/tests/scalar/negative/literal_touching_macro_name_c_wrong.c | error postcondition L14 |
| 2029/tests/scalar/negative/reject_large_decimal_literal.cpp | rej ambiguous_source_text L15,16,17,18,19,20,21,22 |
| 2029/tests/scalar/negative/reject_large_decimal_literal_command_line.cpp | rej ambiguous_source_text @ none |
| 2029/tests/scalar/negative/reject_large_decimal_literal_macro.cpp | rej ambiguous_source_text L9 |
| 2029/tests/scalar/negative/reject_literal_touching_macro_name.cpp | rej ambiguous_source_text L22,23,24,25,26,28,29 |
| 2029/tests/scalar/negative/reject_literal_touching_macro_name_command_line.cpp | rej ambiguous_source_text @ none |
| 2029/tests/scalar/negative/reject_literal_touching_prose.cpp | rej ambiguous_source_text L8,13; native-ok |
| 2029/tests/scalar/negative/reject_raw_literal_over_lines.cpp | rej ambiguous_source_text L12,14,21; frontend-warning white_space_inside_splice L21 |
| 2034/tests/scalar/negative/real_word_longer_name_wrong.c | error postcondition L12 |
| 2034/tests/scalar/negative/reject_real_imag_words.c | rej unsupported_expression L19,20,21,22,23; frontend-warning real_and_imag_applied_to_real_value L19,20,21,22,23 |
| 2034/tests/scalar/negative/reject_real_imag_words.cpp | rej unsupported_expression L27,28,29,30,31,32,33,34; frontend-warning real_and_imag_applied_to_real_value L27,28,29,30,31,32,33,34 |
| 2034/tests/scalar/negative/reject_real_imag_words_command_line.cpp | rej unsupported_expression L8; frontend-warning real_and_imag_applied_to_real_value L8 |
| 2034/tests/scalar/real_word_longer_name.c | verified; native-ok |

## 4. commit3 = C4 + C5 + back + question 2038 (B)
First the moves (question 2035): `git mv` old new, then copy the draft of the new path (in set back) over it.

| old | new |
|---|---|
| tests/scalar/negative/reject_static_assert_system_enumerator.c | tests/scalar/static_assert_system_enumerator.c |
| tests/scalar/negative/reject_static_assert_system_enumerator.cpp | tests/scalar/static_assert_system_enumerator.cpp |
| tests/scalar/negative/reject_constant_prefixed_length_wrong.cpp | tests/scalar/constant_prefixed_lengths.cpp |
| tests/memory/negative/reject_const_path_left_out_wrong.cpp | tests/memory/const_path_left_out.cpp |

tests/memory/negative/reject_const_path_element_address_wrong.cpp stays as it is.
New fixture headers: copy S/drafts/c5/scripts/testdata/system_fixture/include/*.h to the same directory of W (sysfix_pragma_close.h, sysfix_pragma_counter.h, sysfix_pragma_macro_open_paren.h, sysfix_pragma_macro_rest.h, sysfix_pragma_macro_unclosed.h).
Script diffs, in this order: third `patch -p1 < S/drafts/c5/selftest.diff` (the fixture header list, EventsReaderTests' new test; applies at an offset),
fourth `patch -p1 < S/drafts/back/selftest.diff` (SystemEnumeratorMessageTests, TrigraphLengthTests; fuzz 1).  The list of fixture headers is in
c5's diff; no other count or floor moves.

| source under S/drafts/ (destination: the same path below the set name) | expect |
|---|---|
| commit3/tests/scalar/headers/overload_reach_arguments.h | (user header of overload_reach_of_one_function.cpp) |
| commit3/tests/scalar/array_bound_sizeof_call.cpp | verified; native-ok |
| commit3/tests/scalar/array_bound_sizeof_everyday.c | verified; native-ok |
| commit3/tests/scalar/array_bound_sizeof_operand.cpp | verified; native-ok |
| commit3/tests/scalar/negative/array_bound_sizeof_call_wrong.cpp | error out-of-bounds L12; error postcondition L21 |
| commit3/tests/scalar/negative/array_bound_sizeof_everyday_wrong.c | error postcondition L16,23 |
| commit3/tests/scalar/negative/array_bound_sizeof_operand_wrong.cpp | error out-of-bounds L12,27; error postcondition L21 |
| commit3/tests/scalar/negative/overload_other_namespace_wrong.cpp | error postcondition L9 |
| commit3/tests/scalar/negative/overload_string_literal_wrong.cpp | error postcondition L17,18,19 |
| commit3/tests/scalar/negative/overload_zero_argument_other_wrong.cpp | error postcondition L13,19 |
| commit3/tests/scalar/negative/reject_array_bound_call_argument_effect_wrong.cpp | rej side_effect_not_evaluated L13; frontend-warning set_but_not_used L8 |
| commit3/tests/scalar/negative/reject_array_bound_call_argument_type_wrong.cpp | rej side_effect_not_evaluated L12; frontend-warning expr_has_no_effect L12 |
| commit3/tests/scalar/negative/reject_array_bound_call_deduced_return_wrong.cpp | rej side_effect_not_evaluated L12,13; rej unsupported_type L12,13 |
| commit3/tests/scalar/negative/reject_array_bound_call_lambda_wrong.cpp | rej side_effect_not_evaluated L9 |
| commit3/tests/scalar/negative/reject_array_bound_call_library_header_wrong.cpp | rej side_effect_not_evaluated L10; rej unsupported_type L10 |
| commit3/tests/scalar/negative/reject_array_bound_call_library_return_wrong.cpp | rej side_effect_not_evaluated L11; rej unsupported_type L11 |
| commit3/tests/scalar/negative/reject_array_bound_call_overloaded_wrong.cpp | rej side_effect_not_evaluated L14,15; rej unsupported_type L14,15 |
| commit3/tests/scalar/negative/reject_array_bound_call_pointer_wrong.cpp | rej side_effect_not_evaluated L17; frontend-warning set_but_not_used L12 |
| commit3/tests/scalar/negative/reject_array_bound_operand_lambda_wrong.cpp | rej unsupported_expression L10 |
| commit3/tests/scalar/negative/reject_array_bound_operand_library_class_wrong.cpp | rej unsupported_expression L11 |
| commit3/tests/scalar/negative/reject_array_bound_operand_run_time_bound_wrong.cpp | rej unsupported_type L12; rej unsupported_declaration L12 |
| commit3/tests/scalar/negative/reject_array_bound_operand_side_effect_wrong.cpp | rej side_effect_not_evaluated L13; frontend-warning set_but_not_used L7 |
| commit3/tests/scalar/negative/reject_array_bound_operand_statement_expression_wrong.cpp | rej unsupported_expression L10 |
| commit3/tests/scalar/negative/reject_array_bound_operand_type_wrong.c | rej unsupported_expression L15,23; frontend-warning set_but_not_used L12 |
| commit3/tests/scalar/negative/reject_array_bound_sizeof_local.c | rej unsupported_expression L13; rej unsupported_type L14 |
| commit3/tests/scalar/negative/reject_overload_braced_list_wrong.cpp | rej unsupported_expression L23,24,25; frontend-warning nonstd_braces L23 |
| commit3/tests/scalar/negative/reject_overload_reached_by_name_wrong.cpp | rej unsupported_expression L27,28,29,34 |
| commit3/tests/scalar/negative/reject_overload_string_literal_wrong.cpp | rej unsupported_expression L24,25,26,27,28,29; frontend-warning deprecated_string_conv L24,25,26,27 |
| commit3/tests/scalar/negative/reject_overload_zero_argument_wrong.cpp | rej unsupported_expression L15,16,17,18,19 |
| commit3/tests/scalar/negative/reject_sizeof_call_outside_bound_wrong.cpp | rej side_effect_not_evaluated L10 |
| commit3/tests/scalar/overload_other_namespace.cpp | verified; native-ok |
| commit3/tests/scalar/overload_string_literal.cpp | verified; native-ok |
| commit3/tests/scalar/overload_zero_argument.cpp | verified; native-ok |
| commit3/tests/scalar/negative/overload_reach_of_one_function_wrong.cpp | error postcondition L16,17,18 |
| commit3/tests/scalar/negative/reject_overload_c_linkage_wrong.cpp | rej unsupported_expression L33,34,35; frontend-warning deprecated_string_conv L33; frontend-warning nonstd_braces L35 |
| commit3/tests/scalar/negative/reject_overload_function_argument_wrong.cpp | rej unsupported_expression L31,32,33; frontend-warning deprecated_string_conv L31; frontend-warning nonstd_braces L33 |
| commit3/tests/scalar/negative/reject_overload_inline_namespace_wrong.cpp | rej unsupported_expression L27,28,29; frontend-warning deprecated_string_conv L27; frontend-warning nonstd_braces L29 |
| commit3/tests/scalar/overload_reach_of_one_function.cpp | verified; native-ok |
| c5/tests/memory/negative/system_pragma_counter_operand.c | rej preprocessor_state_change L9,9 |
| c5/tests/memory/negative/system_pragma_popped_library_macro.cpp | rej program_macro_in_system_file L5 |
| c5/tests/memory/negative/system_pragma_split_lparen.c | rej preprocessor_state_change L12 |
| c5/tests/memory/negative/system_pragma_split_rparen.c | rej preprocessor_state_change L12 |
| c5/tests/memory/negative/system_pragma_split_string.c | rej preprocessor_state_change L12 |
| back/tests/scalar/headers/constant_prefixed_raw_length.h | (user header of constant_prefixed_lengths.cpp) |
| back/tests/scalar/headers/literal_lengths_raw.h | (user header of literal_lengths_raw.cpp) |
| back/tests/memory/const_path_left_out.cpp | verified; native-ok |
| back/tests/memory/negative/const_path_left_out_wrong.cpp | error postcondition L15 |
| back/tests/scalar/constant_prefixed_lengths.cpp | verified; native-ok |
| back/tests/scalar/literal_lengths_prefixed.c | verified; native-ok |
| back/tests/scalar/literal_lengths_raw.cpp | verified; native-ok |
| back/tests/scalar/negative/constant_prefixed_lengths_wrong.cpp | error check L8,9,10 |
| back/tests/scalar/negative/literal_lengths_prefixed_wrong.c | error postcondition L12,19 |
| back/tests/scalar/negative/literal_lengths_raw_wrong.cpp | error postcondition L11,18 |
| back/tests/scalar/negative/reject_literal_length_over_a_line_end.cpp | rej unsupported_expression L12,14 |
| back/tests/scalar/negative/reject_literal_length_prefixed_system.cpp | rej unsupported_expression L11 |
| back/tests/scalar/negative/reject_static_assert_system_enumerator_false.c | rejected static_assert L8 |
| back/tests/scalar/negative/reject_system_enumerator_bound_beside_static_assert.c | rej unsupported_expression L11 |
| back/tests/scalar/negative/static_assert_system_enumerator_wrong.c | error postcondition L15 |
| back/tests/scalar/negative/static_assert_system_enumerator_wrong.cpp | error postcondition L14 |
| back/tests/scalar/static_assert_system_enumerator.c | verified; native-ok |
| back/tests/scalar/static_assert_system_enumerator.cpp | verified; native-ok |
