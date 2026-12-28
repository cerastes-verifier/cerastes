# test-mutator-C report 1 (M5b keep-written b2), 2026-12-28 about 14:40Z

## STOP
**A wrong program verifies on S/frozen/dev2 (the build Audit T reads), and on base.** `__underlying_type(std::memory_order) x = 0; return pick(x);`
with `pick(int)` -> 1 and `pick(unsigned)` -> 2: verified with 2, the g++ 16 and clang 21 binaries return 1. C7's text refuses
`__underlying_type`; dev2 does not. Draft: drafts/c7/tests/scalar/negative/reject_typeref_underlying_type.cpp (verifies on base and dev2).
- The same through `std::underlying_type_t<std::memory_order>` also verifies (probe/lib/p.cpp). C7 accepts an alias, so its text does not
  close this one: it is the C++ library's identity (libc++ read, libstdc++ built), record 0083's matter. **Your word.**
- dev2 also accepts `decltype(std::abs(1))`, which C7 (vi) refuses (values agree): drafts/c7/.../reject_operand_type_library.cpp L11, L12.

## C7 (drafts/c7, on dev2)
All positives verify and all wrong twins fail at the marked lines (prover). All refusal files refuse as written (hook) but the two above.
On base every must-fail verifies (43 units), so each pins something. Wrong today (binaries differ): 5 computed null arms, the selection over a
library bit-field, malloc of a selection, two `u8` elements, two `const` copies under `__typeof__`, `__extension__` (3), the `case` label.
The rest is list-refused although all three agree (stated in each header). No value test for the enumeration operator in `auto`: every
evaluated operator over an enumeration is refused by 0018 item 6 or 8 already; the deduced unit is a fixed enumerator (`auto x = low;`).
`typeof_unqual` of a `const` name is refused (stated in C7); it is a unit of reject_typeof_qualified_lvalue.c.
Refused by older gates, so no C7 pin is possible: block enumeration or structure (0018, 0043), `n * sizeof *p` in malloc (0065), reference
locals, default member initializers, anonymous qualified member, `_Atomic` excepted (accepted on base, refused on dev2).

## 2029 (drafts/2029)
7 wrong programs + one through `-DSEP=,7, -DKM='"k"SEP'` (g++ 7, verified 3) verify on base; pp1, pp2, pp4 refuse all (command line: `@ none`).
Positives and twins verify / fail with the prover on pp2. C: `"%"PRId64` is refused by 2025 (system macro string), so the C positive uses a
program macro.

## 2034 (drafts/2034)
The four words, a paste, a program macro, a command-line macro; a longer-name positive with its twin. On base: verifies except the `__imag`
value forms (refused: computed constant). The command-line form verifies today (g++ 5, verified 1). Not run on a build with the rule (none yet).

## C5 and commit3 (drafts/commit3)
- pp2 moved 7 existing lines; pp3 and pp4: every existing system_pragma test passes (run again on pp4).
- pp4: split drafts, popped macro, counter pass; EventsReaderTests 13 of 13 with selftest.diff. base: its new test fails (3 cases "accepted").
- **pp4's message for a split operand is the wrong cause** (split_lparen L12: "the macro "SF_OP" ... cerastes expands the arguments of the
  annotation macros ..."); before C5 the driver gave "does not stand with its whole operand in one system header". For edg-backend-P.
- C4 drafts: refused on base as expected; not run on a C4 build. New: array_bound_sizeof_everyday.c + twin (bound `sizeof *p`, C and C++),
  reject_array_bound_operand_type_wrong.c, reject_array_bound_call_argument_type_wrong.cpp. Older C4 must-fails: three give
  `unsupported_expression` today where they expect `side_effect_not_evaluated`; measure on the C4 build (question 160).

## back (drafts/back), no build yet
Prefixed, raw, trigraph lengths (positives, twins, the system-macro refusal beside); static_assert over a system enumerator (C, C++, twins,
bound and false-assertion refusals beside); message self-test (selftest.diff: fails on base for the bound only); left-out copies and element
address (positives, twins). Positives are refused on base, as expected.
**When back lands, these EXISTING tests flip and must be moved or re-expected: your word or the owner's:**
tests/scalar/negative/reject_static_assert_system_enumerator.{c,cpp}, reject_constant_prefixed_length_wrong.cpp,
tests/memory/negative/reject_const_path_left_out_wrong.cpp, reject_const_path_element_address_wrong.cpp.

## pin (drafts/pin), 0046 not built yet
devnull_include.c + twin; class CharacterDeviceHeaderTests (selftest.diff; fails on base and f2 as expected). Its `-I` case needs main's
2129/2140: on this tree `-I inc` passes by even a REGULAR inc/limits.h (a wrong program verifies; known, 2129).

## Not run
run_tests.py, run_selftests.py, --check-headers, format; native-ok of the pin and const-path positives beyond what is said above; mutation.

## Notes
- /tmp quota: my runs inside 14:24Z-14:26Z were run again. TMPDIR now S/test-mutator-C/tmp. The 17 GB in the shared scratchpad were not mine.
- pin/selftest.diff and back/selftest.diff each add one class at the end of test_run_tests.py; back applies with `patch` after pin.
- Runner: S/test-mutator-C/run.py (not the harness). fakeroot/ is a copy of scripts/ for self-test runs. P's fixture directory was not written
  (bwrap bind). Counsel 0 of 2. Nothing of mine is running.
