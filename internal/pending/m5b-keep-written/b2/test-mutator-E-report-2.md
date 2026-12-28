# test-mutator-E report 2 (M5b keep-written b2): items 2, 3 and 4, on S/frozen/asm2

## Outcome
All sets (99 new test files, 4 self-test diffs, 2037) are in S/drafts/ and listed per commit in S/COMMITS.md. On asm2 every file gives its lines
(hook, Silicon, native for native-ok) but two that need asm3; the 34 self-test cases of the four diffs pass; --check-headers over 89aeba1843 with every set
15765 of 15765; lint_viper over positives and twins clean.

## For the coordinator
1. asm2 VERIFIES a wrong program: ~JOIN(922337203685, 4775808) > 0 (a pasted number): verified as 1, g++ 16 returns 0. edg-backend-C3's bin1 (asm3's
   literals) refuses it. Pin: 2029/.../reject_large_decimal_literal_macro.cpp.
2. asm3 is not frozen: run that file and 2029/tests/scalar/literal_above_long_max_written_unsigned.c on it (both give their lines on bin1).
3. An unused macro that holds a bare number above 2^63 - 1 is STILL refused (asm2, bin1, base: the older rule on a #define's replacement list), so no
   must-verify for "an unused one is not"; the page and record must not say it is accepted.
4. commit3 refuses, although every binary agrees, a raw literal over a line's end as a macro's argument in an array's size (CR LF too) and a line splice
   inside a macro's literal there; the literals commit alone accepts them. Pinned as refused in back/.../reject_literal_length_over_a_line_end.cpp. For the page.
5. Record 0084 C4 says no library alias stands in a bound's operand; std::streamoff{} and openmode{} are accepted (settled, right); the sentence wants
   "but T{} of an alias, which leaves no alias".
6. Not run at its own commit: c7 and literals sets ran in a binary with all four diffs (earlier forms on dev9 and p3all).

## Changes to drafts since report 1 (all new tests; old copies under S/test-mutator-E/{before2029,before-c5,before-commit3,c7-before,c7-before-t2})
- literals: UTF-8 class (selftest.diff), raw literal rules (4''), (4'''), 2038 (A) (5 files), _sep and `operator""sv` units, Re-read Q2's byte twins.
- c7: re-read T2's units (3 files + positives), C header object and member in C++.
- commit3: overload and library-alias calls in a bound, 2038 (B) zeros (3 files), array_bound_sizeof_call(_wrong) rewritten with one declaration each.
- c5: the counter fixture's operator moved into a system macro (pins the operand's macros in the chain; base refuses it too).
- Expect lines corrected after first runs, only in new drafts: category ambiguous_source_text for 2038 (A); added warning and unsupported_type lines;
  a float unit that hid another removed; an M8 range form rewritten.
- 2037: the changed existing file's Pins comment also says the '<- here' mark is at the older rule's line.

## Not run, deviations
- run_tests.py itself, format.sh, run_selftests.py, mutation (refusals only: no new Viper row).
- My own runner; self-test classes under bwrap with my joined tree mounted over S/asm in a private namespace (S/asm not written).
- The first run on asm2 had started with 6 provers before your limit of 4 arrived; later runs used 4. Counsel 0 of 2.
