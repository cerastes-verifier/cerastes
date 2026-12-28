# test-mutator-B3 report 1 (M5b keep-written b1): Part 1, the tests of Commit 1
**Outcome: Commit 1's drafts are ready and green on frozen/c1. No wrong program verifies there and no must-verify program is refused.** S = build/m5b-keep-written/b1.

## Land (S/drafts/commit1/, same relative paths)
- 18 tests, 8 fixture headers, and selftest.diff (`patch -p1`: scripts/test_run_tests.py, tests/README.md).
- B1: 7 rejected (`_Pragma(S(..))`, `LP`, `NONE`, the 4 split shapes), all at the `#include` line; memory/system_pragma_operator_loop.c (verified) + _wrong twin.
- pop_macro (2014): the pair, its header, annotations/warnings/pop_macro_redefined.c. `_Noreturn` two declarators: the pair.
- 2022: scalar/enum_unary_plus.c + _post twin; `c == +NA` and `c > +NA` rejected, both modes. `c == PEAR` stays refused: existing negative/reject_enum_eq_other_enumerator.c (`c == NB`).
- Self-tests: fixture list; the operand test's new text (existing expectation: needs the owner's word); two new event reader tests.

## Evidence
- c1: the 18 tests pass in every mode (native-ok clang, GCC); EventsReaderTests (all) and the fixture list test pass; headers ok with every draft overlaid.
- Pin (base): the 7 system pragma rejections give the same category and line; pop_macro fails there (value 2); `_Noreturn` is exit 3.
- Unfixed tip: all 7 fail (`_Pragma(S(..))` and `LP` verify; the others report another line). The new outside-macro self-test fails there too.
- sysfix_pragma_macro_places.h pins both conjuncts of `outside_every_macro` (same line, or same column, is still inside).

## Question 2019 (Commit 3), in S/drafts/tests/scalar/
- array_bound_sizeof_call.cpp + _wrong; negative/reject_array_bound_call_{library_callee,library_type,library_argument,argument_effect,pointer,lambda}_wrong.cpp; reject_sizeof_call_outside_bound_wrong.cpp. B2's refusal draft removed.
- No build has Commit 3: categories are expectations (question 160). Today pointer and argument_effect say `unsupported_expression` (enk_sizeof), expected `side_effect_not_evaluated`.
- "Callee whose type names a library class": the declaration is refused by itself, so library_type expects two lines; library_argument is the one-line form.

## How run / not run
- c1 reads fixtures from W's tree, which I did not touch: I ran patched scratch copies of the binaries (same-length fixture path, since deleted) over a mirror of tests/ and scripts/.
- Not run: anything under W itself; run_selftests.py; the rest of SystemFixtureTests (path artifact of the mirror); the 2019 must-verify (native only); Parts 2 and 3.
- 2017 "A": later/ unchanged. drafts/fixture-selftest.diff and events-selftest.diff need a rebase onto selftest.diff (state file). Counsel 0 of 3. Nothing of mine is running.
