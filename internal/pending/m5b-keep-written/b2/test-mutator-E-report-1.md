# test-mutator-E report 1 (M5b keep-written b2): set C7 (item 1) and question 2037

## Outcome
S/drafts/c7/ is complete on S/frozen/dev9: 25 files, hook 29 of 29 runs and Silicon 16 of 16 runs give the expected lines; native gcc 16 / clang 21
(and g++/clang++ for C++) clean on the native-ok files. No wrong program verifies on dev9 among these units. Audit T2's findings are NOT in the set
(no message and no report yet).
Question 2037 drafted (S/drafts/2029/): the changed existing file and a new test with a one-line raw literal, which DOES reach the older rule on p3all.

## C7: new since test-mutator-D (verified/refused on dev9; all of the three refusal files with older holes are accepted on base by the hook)
- memory/negative/reject_typeof_const_typedef.c (B1: d02, d06, d08, a parameter d04, d02n without cerastes_old)
- memory/typeof_typedef_old.c + memory/negative/typeof_typedef_old_wrong.c (accepted side with cerastes_old; cw2: permission)
  binaries of the positive: 6 6 5 (gcc, clang, -O0, -O2), the claims
- scalar/negative/reject_operand_type_statement_expression.c (B2: c02c, c02d, a unit for each condition of the block rule, the enum result, __typeof__)
- scalar/negative/reject_operand_type_statement_expression_evaluated.c (w02; refused on base too by 0084 C1 (a): a control, pins nothing new)
- scalar/negative/reject_alignof_function_and_atomic_type.c (B3, B4: q01, q04/alignfn, q05, void, sizeof of a function type, at1b, at2b, at6)
  sizeof(_Atomic(struct three)[2]) has no pin: an older gate answers first (unsupported_type).
- scalar/sizeof_operand_types_c.c and _c_wrong.c: + a statement expression with int/long/double declarations, __alignof__ and sizeof of plain types
  (binaries 12 and 14, the claims)
- reject_operand_type_places.c: the header's sentence about a bound reworded (C4 changes it); no line moved.

## Files for the C7 commit (copy S/drafts/c7/tests/ to W/tests/)
| tests/memory/negative/reject_operand_type_malloc.c | rej unsupported_expression L12 |
| tests/memory/negative/reject_typeof_const_typedef.c | rej unsupported_expression L14,30,40,52,59 |
| tests/memory/negative/sizeof_operand_malloc_wrong.c | error out-of-bounds L15 |
| tests/memory/negative/sizeof_operand_old_const_wrong.c | error postcondition L11 |
| tests/memory/negative/typeof_typedef_old_wrong.c | error permission L19; error postcondition L37 |
| tests/memory/sizeof_operand_malloc.c | verified; native-ok |
| tests/memory/sizeof_operand_old_const.c | verified; native-ok |
| tests/memory/typeof_typedef_old.c | verified; native-ok |
| tests/scalar/negative/reject_alignof_function_and_atomic_type.c | rej unsupported_expression L21,22,23,24,25,26,27,28; frontend-warning alignof_incomplete_type L24 |
| tests/scalar/negative/reject_decltype_extension.cpp | rej unsupported_expression L16,18,19,20; frontend-warning set_but_not_used L18,19,20 |
| tests/scalar/negative/reject_operand_type_forms.c | rej unsupported_expression L18,19,20,21,22,23,24,25,26; frontend-warning std_alignof_with_expr_arg L26 |
| tests/scalar/negative/reject_operand_type_library.cpp | rej unsupported_expression L19,20,21,22,23,24 |
| tests/scalar/negative/reject_operand_type_null_arm.c | rej unsupported_expression L13,14,15,16,17; frontend-warning expr_has_no_effect L16 |
| tests/scalar/negative/reject_operand_type_places.c | rej unsupported_expression L15,22,30,40,49 |
| tests/scalar/negative/reject_operand_type_statement_expression.c | rej unsupported_expression L19,20,21,22,23,24,25,26,27,28 |
| tests/scalar/negative/reject_operand_type_statement_expression_evaluated.c | rej unsupported_expression L9 |
| tests/scalar/negative/reject_typeof_enumeration_operator.c | rej unsupported_expression L17,18,19,20,21,22,23 |
| tests/scalar/negative/reject_typeof_qualified_lvalue.c | rej unsupported_expression L11,12,13; frontend-warning set_but_not_used L12 |
| tests/scalar/negative/reject_typeof_u8_element.c | rej unsupported_expression L9,10 |
| tests/scalar/negative/sizeof_operand_types_cpp_wrong.cpp | error postcondition L17,25,31,44,51 |
| tests/scalar/negative/sizeof_operand_types_c_wrong.c | error postcondition L19,25,33,42,49,57,65,71 |
| tests/scalar/negative/sizeof_operand_types_wrong.c | error postcondition L18,25,31,37,44,52,61 |
| tests/scalar/sizeof_operand_types.c | verified; native-ok |
| tests/scalar/sizeof_operand_types_c.c | verified; native-ok |
| tests/scalar/sizeof_operand_types.cpp | verified; native-ok |

## Question 2037 (with the 2029 commit)
- tests/annotations/negative/own_text_false_include_raw_string.cpp: line 1 now rejected cerastes-ambiguous_source_text @ L7, the Pins comment
  names 2037; nothing else (p3all: that line). Its '// <- here' mark stays on line 8 (inside the raw literal: changing it changes the program).
- tests/annotations/negative/own_text_raw_string_one_line_two_readings.cpp (new): rejected cerastes-unsupported_annotation @ L8; twin
  tests/annotations/own_text_raw_string_in_define.cpp (they differ by the 0'$' before the literal). p3all, p3base and base give that line;
  g++ 16 and clang++ 21 compile it without a warning.

## Checks
- --check-headers on a copy of the tree with c7: 15587 of 15587, 0 orphans.
- lint_viper over the 4 new or changed positive and twin files: only the missing MANIFEST of my directory is reported.
- No scripts/ count, list or floor moves. No Viper row is new (refusals only), so no mutation survivor.
- NOT run: run_tests.py on the set (my runner), format, the whole proof. Counsel 0 of 2.
