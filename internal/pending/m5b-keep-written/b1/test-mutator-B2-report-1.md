# test-mutator-B2 report 1 (M5b keep-written b1)
**Outcome: no wrong program verifies. On edg-backend-C's S/frozen/dev3 every Commit 2 draft now gives its expect lines (Silicon for the must-verify and twins; no prover for refusals); only three Commit 3 files differ, as expected. One conflict for you (1), one thing for edg-backend-C (2).**
S = build/m5b-keep-written/b1. Runs: S/test-mutator-B2-runs.txt. Corrections and why: -corrections.md (with what the rule table loses).

## Needs you
1. **Plan/C4 conflict: `j32`, `int b[sizeof(f(1)) / sizeof(int)]`, cannot must-verify under C4 as written.** A call in a `sizeof` operand outside a bound is refused `side_effect_not_evaluated` (base and dev3; declared, defined or overloaded callee). The plan says j32 verifies. (a) keep C4: later/reject_array_bound_operand_call_wrong.cpp (fail closed; my recommendation); (b) calls accepted in bounds only, or everywhere (rule change): later/array_bound_sizeof_call.cpp. j29, j31 are fine; they are the drafted positives.
2. **C5 and the report's line.** A split `_Pragma` with "(", the string or ")" from the program is ALREADY refused by the driver's annotated reading ("does not stand with its whole operand in one system header"), same category, at the program's token. The drafts system_pragma_split_{lparen,string,rparen}.c expect that line: so C5 should add the operand positions to report_pp_event's candidates (without them it reports at the `#include`). Those three do NOT pin C5: drafts/events-selftest.diff does (event verdict "refused as the program's own"; "accepted" on dev3).
3. **A self-test flips at Commit 1:** EventsReaderTests.test_a_system_pragma_operators_operand_is_in_no_chain (the chain now holds the operand's macros; seen on dev3). Rewritten in events-selftest.diff: an existing expectation, so your word.
4. **Five more fixture headers** for C5 (later/fixture-headers-for-C5/); the self-test diff lists them, so land them with C5 or drop those lines.

## Which gate refuses (C5, C4)
- `__COUNTER__` in a system operand: events gate alone (driver accepts): pins the chain rule, not C5's new positions.
- libc++ macro redefined between push and pop (system_pragma_popped_library_macro.cpp): `program_macro_in_system_file` by itself, at base too. A program word stringized by a system macro, -D too: the same gate (existing test).
- C4 must-fail (run-time bound, lambda, statement expression, library class, side effect): each has its own older gate; none pins bound_form's new branch.

## Done
- Part 1: the header form works: no warning at pin and tip front ends; g++ 16 and clang 21 return 1; pin's value 2, tip's 1. tests/scalar/pop_macro_system_redefinition.c + negative twin: verified / postcondition on dev3, both modes. drafts/fixture-selftest.diff (3 names, scalar prefixes, README). Apply it before events-selftest.diff.
- Part 3: previous doubts settled: strlen of a name (b3, c2) refused; rows 35, 36, 50 side_effect_not_evaluated alone; 27, 29, 47, 48 two lines; explicit(bool), template arguments are older gates; system-header object, __generic pass.
- later/ enumeration bound: enum at file scope, line L14, `sizeof a` out of the return (dev3: the bound plus the declaration's type, which S15's Part A lifts).

## Not run
run_tests.py and run_selftests.py (nothing under tests/ or scripts/ written; both diffs only applied to a scratch copy and parsed); existing tests (the 17 row tests, flips); native-ok by the harness (by hand: g++ 16, clang 21 only); the annotations/warnings pin (B ran it); any build with C4 or C5.
To run fixture tests I copied 8 headers into S/dev's fixture directory for about 25 min and removed them. Counsel 0 of 3. Nothing of mine is running.
