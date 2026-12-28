# test-mutator-B5 report 1 (M5b keep-written b1): Commit 2's test set, run on frozen/dev18
**STOP for edg-backend-C3: dev18 refuses a correct program. No wrong program verifies.** Fails closed: a program that only includes `<condition_variable>` or `<filesystem>`
is refused (shared_ptr.h:202, "the size of a class of the library"); the LANDED tests/scalar/constant_written_library_header.cpp falls (and its twin), so does the draft
constant_written_library_filesystem.cpp. dev17 accepts both; likely "reject_library_size no longer excused by position" (undo, per its briefing). test-mutator-B5-finding-1.md.
Set: S/drafts/commit2/ = 120 test files + headers/constant_one.inc; selftest.diff (now with the two new fixture headers) applies to HEAD. Left for Commit 3: array_bound_sizeof_*,
reject_array_bound_{call,operand}_*, reject_sizeof_call_outside_bound_wrong, all five memory/negative/system_pragma_* (their fixture headers are C5's).
dev18, run_tests (mirror, prover): 202 runs passed, 7 failed: 2 = the finding (filesystem draft and twin); 5 = my new drafts' guessed lines, corrected, rerun 18/0.
Question 2024's files (all 13): equal to what is landed on dev18. check-headers 15022 ok; the fixture-header self-test passes (mirror).
New: 2025 (constant_written_string_lengths + twin; reject_constant_system_macro_length_wrong.{c,cpp}; reject_constant_stringized_space_wrong.c); 2027 (stdint_fast_types + twin;
4 config_read_int_fast*, all ten names); struct copy (const_struct_copy_negative_member + 2 twins, computed-member reject); sizeof_member_forms + twin, reject_sizeof_qualified_member_wrong;
std::array reject (C3's template arm now has a must-fail); conditional_written_null + twin, reject_conditional_computed_null_wrong. Six old comments "computes 2" corrected (drafts).
On dev17 every 2025 and 2027 must-fail verified with its claim, so only the new refusals fail them.
Corrections to NEW lines (question 160): the three 2025 rejects unsupported_type -> unsupported_expression (the report is the array-length gate with C3's text, not the type gate);
computed null: per function unsupported_expression + unsupported_type + warning nonobject_pointer_arithmetic (older pointer rules); before the first run: [[maybe_unused]], modes, c-only.
Item 6: NO program reaches the driver's consteval or statement-expression check end to end (about 60 shapes, S/test-mutator-B5/probes and the run notes): consteval is refused as a
function (unsupported_declaration), lambda, `if consteval` (also in a discarded branch) or unrecognized attribute; statement expressions exist only in bodies, which are walked or refused.
Only the self-test covers both. Aside, older (base too): a statement expression as a local struct's bit-field width crashes the front end (#2656, exit 3, fail closed).
Not run: the set again after the corrections (only the corrected files), run_selftests, the other self-tests of selftest.diff, Commit 3's drafts. Counsel 0 of 3.
