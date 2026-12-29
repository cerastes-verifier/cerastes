# test-mutator-D report 3 (M5b keep-written b2): set 4 (C4 with 2019 (b), the lifted forms, question 2035), build S/frozen/dev6

## Outcome
S/drafts/commit3/ (22 files) and S/drafts/back/ (15 files, MOVES.txt, selftest.diff) give the lines below on dev6; positives verify and wrong twins fail
with Silicon. No wrong program verifies on dev6 among these units. dev6 has C7 as dev4: a later build with C's `__alignof__` and Audit T fixes is
not tested.

## Question 2035 (S/drafts/back/MOVES.txt)
Four of the five verify on dev6 and move out of negative/; the fifth (element address) is still refused at L16 and stays as it is.
The prefixed-length file loses its trigraph function: the front end warns `trigraph_ignored`, which a verified test may not name
(VERIFY_WARNING_TAGS). TrigraphLengthTests in the selftest.diff holds it (verified with the warning; a wrong length is a `check` error).
The other choice is to add the tag to the harness's list (yours; needs a decision).

## For you to decide
1. `char b[sizeof(*p)]` and `char b[sizeof x]` (a parameter or a local) are refused on dev6 ("an expression of kind enk_sizeof"), as on base.
   Record 0084 C4 says that a bound accepts what `sizeof` accepts outside one. Objects of the file, members of a null pointer, temporaries and
   calls are accepted. Draft pin: commit3/tests/scalar/negative/reject_array_bound_sizeof_local.c ("refused although right"); drop it if C lifts the form.
2. A call in a bound whose argument is a member of a system C structure (`one(((struct iphdr*)0)->tot_len)`) is refused as
   side_effect_not_evaluated (fail closed; not pinned).

## Changed against test-mutator-C's drafts (old copies S/test-mutator-D/bak/)
- Effect and function-pointer refusals name no local (globals), so that record 0020's rule answers and not the older gate; lines moved.
- call_argument_type: a comma as the argument (the bit-field form was refused for another reason); the accepted `one(1 + 2)` is in array_bound_sizeof_call.cpp.
- operand_type_wrong.c: no operand names a local; both functions are reported (L15, L23).
- everyday positive and twin: operands over objects of the file.
- literal_lengths_raw.cpp: the delimited raw literal's claim was wrong (6, it is 5).
- element-address positive and twin removed (not lifted).

## Files
| file | expected (dev6) | native |
|---|---|---|
### commit3
| tests/scalar/array_bound_sizeof_call.cpp | verified | native-ok |
| tests/scalar/array_bound_sizeof_everyday.c | verified | native-ok |
| tests/scalar/array_bound_sizeof_operand.cpp | verified | native-ok |
| tests/scalar/negative/array_bound_sizeof_call_wrong.cpp | out-of-bounds L13; postcondition L22 | - |
| tests/scalar/negative/array_bound_sizeof_everyday_wrong.c | postcondition L16,23 | - |
| tests/scalar/negative/array_bound_sizeof_operand_wrong.cpp | out-of-bounds L12; postcondition L21; out-of-bounds L27 | - |
| tests/scalar/negative/reject_array_bound_call_argument_effect_wrong.cpp | side_effect_not_evaluated L13 | - |
| tests/scalar/negative/reject_array_bound_call_argument_type_wrong.cpp | side_effect_not_evaluated L12 | - |
| tests/scalar/negative/reject_array_bound_call_lambda_wrong.cpp | side_effect_not_evaluated L9 | - |
| tests/scalar/negative/reject_array_bound_call_library_argument_wrong.cpp | side_effect_not_evaluated L11 | - |
| tests/scalar/negative/reject_array_bound_call_library_callee_wrong.cpp | side_effect_not_evaluated L10 | - |
| tests/scalar/negative/reject_array_bound_call_library_type_wrong.cpp | unsupported_type L7; side_effect_not_evaluated L12 | - |
| tests/scalar/negative/reject_array_bound_call_pointer_wrong.cpp | side_effect_not_evaluated L17 | - |
| tests/scalar/negative/reject_array_bound_operand_lambda_wrong.cpp | unsupported_expression L10 | - |
| tests/scalar/negative/reject_array_bound_operand_library_class_wrong.cpp | unsupported_expression L11 | - |
| tests/scalar/negative/reject_array_bound_operand_run_time_bound_wrong.cpp | unsupported_type L12; unsupported_declaration L12 | - |
| tests/scalar/negative/reject_array_bound_operand_side_effect_wrong.cpp | side_effect_not_evaluated L13 | - |
| tests/scalar/negative/reject_array_bound_operand_statement_expression_wrong.cpp | unsupported_expression L10 | - |
| tests/scalar/negative/reject_array_bound_operand_type_wrong.c | unsupported_expression L15,23 | - |
| tests/scalar/negative/reject_array_bound_sizeof_local.c | unsupported_expression L13; unsupported_type L14 | - |
| tests/scalar/negative/reject_sizeof_call_outside_bound_wrong.cpp | side_effect_not_evaluated L10 | - |
### back
| tests/memory/const_path_left_out.cpp | verified | native-ok |
| tests/memory/negative/const_path_left_out_wrong.cpp | postcondition L15 | - |
| tests/scalar/constant_prefixed_lengths.cpp | verified | native-ok |
| tests/scalar/literal_lengths_prefixed.c | verified | native-ok |
| tests/scalar/literal_lengths_raw.cpp | verified | native-ok |
| tests/scalar/negative/constant_prefixed_lengths_wrong.cpp | check L8,9,10 | - |
| tests/scalar/negative/literal_lengths_prefixed_wrong.c | postcondition L12,19 | - |
| tests/scalar/negative/literal_lengths_raw_wrong.cpp | postcondition L11,19 | - |
| tests/scalar/negative/reject_literal_length_prefixed_system.cpp | unsupported_expression L11 | - |
| tests/scalar/negative/reject_static_assert_system_enumerator_false.c | rejected static_assert L8 | - |
| tests/scalar/negative/reject_system_enumerator_bound_beside_static_assert.c | unsupported_expression L11 | - |
| tests/scalar/negative/static_assert_system_enumerator_wrong.c | postcondition L15 | - |
| tests/scalar/negative/static_assert_system_enumerator_wrong.cpp | postcondition L14 | - |
| tests/scalar/static_assert_system_enumerator.c | verified | native-ok |
| tests/scalar/static_assert_system_enumerator.cpp | verified | native-ok |

Native: gcc/g++ 16 and clang/clang++ 21, -Wall -Wextra -Werror, exit 0 for the native-ok files.
Base: every unit of the new refusals that C7 or C4 adds (reject_array_bound_operand_type_wrong.c) verifies on base; the positives of back/ and the call
and temporary positives of commit3/ are refused on base; the effect, lambda, library and run-time-bound refusals are refused on base alike (they hold C4's
acceptance to its limits); the everyday positive verifies on base too.
selftest.diff (back): SystemEnumeratorMessageTests (fails on base: the bound's message) and TrigraphLengthTests; both pass on dev6.
--check-headers over a copy with c7, 2029, c5, pin, commit3, back and the four moves: 15627 of 15627. lint_viper over 18 positive and twin files: clean.
pin's, c5's and back's selftest.diff apply together to 89aeba1843's test_run_tests.py (fuzz 1; parsed, not run there).
NOT run: run_tests.py on the sets, run_selftests.py, format.sh, mutation, a merged tree. Counsel 0 of 2.

## pin on S/frozen/f4 (89aeba1843 over the fork's tip with 0046 and 0047), run after the above
CharacterDeviceHeaderTests + HeaderThatCannotBeOpenedTests: 10 of 10 OK, /dev/zero, the unreadable header and directory, the link loop and `-I inc` included.
One correction to a new test's line, after its first run on a build with 2129: the `-I inc` refusal is reported at p.c line 6 (where the two readings
part), not at the include in line 1; the test now also asserts that the message names "inc/limits.h". The regular empty file gives the same line.
devnull_include.c and its twin were not re-run on f4.
