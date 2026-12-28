# test-mutator-D report 2 (M5b keep-written b2): sets 2029, C5, pin (2143, 2036)

## Outcome
2029 and C5 are complete on S/frozen/pp5. The pin set is complete on f3 as far as f3 can show it; the 2036 (A) tests and /dev/zero await F2's build
(f4 or later: not there yet). No wrong program verifies on pp5 among these units.

## 2029: files for its commit (S/drafts/2029/, W's relative paths), build pp5
| file | expected | native |
|---|---|---|
| tests/scalar/literal_before_macro_name.cpp | verified | native-ok |
| tests/scalar/literal_touching_macro_name_c.c | verified | native-ok |
| tests/scalar/negative/literal_before_macro_name_wrong.cpp | postcondition L15 | - |
| tests/scalar/negative/literal_touching_macro_name_c_wrong.c | postcondition L14 | - |
| tests/scalar/negative/reject_literal_touching_macro_name.cpp | ambiguous_source_text L22,23,24,25,26,28,29 | - |
| tests/scalar/negative/reject_literal_touching_macro_name_command_line.cpp | ambiguous_source_text @ none | - |
| tests/scalar/negative/reject_literal_touching_prose.cpp (new: the over-refusal pin) | ambiguous_source_text L7 | native-ok (gcc 16, clang 21 exit 0) |
base (Silicon): the three reject files verify. g++ 16 returns 11 7 4 6 4 7 7 where the claims are 10 3 9 7 5 3 3 (command line: 7 where 3).
Added to C's drafts: the prose pin; `"k"_sep`, `"k"_` and `0x1'ff'ff` in a skipped group in the C++ positive; the prose in the C positive.
A single apostrophe in `#if 0` is refused already (unterminated literal, older gate), so the accepted side of the prose is the C file.

## C5: files (S/drafts/c5/, moved out of drafts/commit3/), build pp5
| file | expected |
|---|---|
| tests/memory/negative/system_pragma_split_lparen.c, _rparen.c, _string.c | preprocessor_state_change L12, c23 and c++20 |
| tests/memory/negative/system_pragma_counter_operand.c | preprocessor_state_change L8 twice |
| tests/memory/negative/system_pragma_popped_library_macro.cpp | program_macro_in_system_file L5 |
| scripts/testdata/system_fixture/include/sysfix_pragma_{close,counter,macro_open_paren,macro_rest,macro_unclosed}.h | |
| selftest.diff (scripts/test_run_tests.py) | EventsReaderTests' new test now also asserts pp5's cause text |
EventsReaderTests + SystemFixtureTests on pp5: 19 of 19 OK. On base the new test fails (3 of 3 cases "accepted").
All five test files already give these lines on base (the driver's check, and for counter and popped the older gates): C5 is pinned by the self-test alone.
The existing tests system_pragma_macro_operator.c (verified) and _macro_tail.c (L18) keep their outcomes on pp5.

## pin: files (S/drafts/pin/)
| file | expected | f3 | base |
|---|---|---|---|
| tests/scalar/devnull_include.c | verified, native-ok | verified, both modes | rejected (cannot open) L7 |
| tests/scalar/negative/devnull_include_wrong.c | postcondition L11 | L11, both modes | rejected L6 |
| selftest.diff: `import resource`, CharacterDeviceHeaderTests (C's, + the second directory's real header: must-verify and must-fail), HeaderThatCannotBeOpenedTests | | | |

Self-test cases by build (CharacterDeviceHeaderTests, HeaderThatCannotBeOpenedTests):
| case | base | f3 | expected on the final tree |
|---|---|---|---|
| link beside the program (`"limits.h"`), index out of bounds | wrongly verified | pass | pass |
| link in d1, real header in d2: claim of d2's value | wrongly verified | pass | pass |
| `-I inc` with inc/limits.h a platform name (link and empty regular) | wrongly verified | wrongly verified | pass after the merge of 89aeba1843 (2129) |
| blank.h under no platform name | refused | pass | pass |
| absent, directory, dangling link, `sub` a file in d1: d2 read (the accepted side of 2036 (A)) | pass | pass | pass |
| unreadable header; directory without permission; link loop | wrongly verified | wrongly verified | refused from f4 on |
| `n.h -> /dev/zero` | not run | NOT RUN (reads without end) | refused from f4 on |
Run on the new build: `S/test-mutator-D/pin.sh f4` (address space of the /dev/zero run bounded at 4 GB, inside memrun).
The `-I inc` case needs the fork AND 2129: on cxx-library's join build (2129, pin front end) the link verifies and the empty regular file is refused, so
after the merge it pins the fork's change. No build with both exists here: not run.
The `<foo>`/`foo.stdh` class is dropped (your message: 89aeba1843 has it).

## The kept `sizeof` operand without C7: none needed
Probed local enum, struct, union, typedef array and bit-field with `sizeof(x)` in them, base against f3: every one is refused on both, verdict and line
unchanged. One difference: a block-scope struct with `char c[sizeof(x)]` (0043) gets a second diagnostic on f3, same line (`unsupported_type`,
"an array bound that names a local variable outside a function"). Not a rule of its own; the pin move's comparison would show a test that has the shape.

## Checks
- --check-headers over a copy of the tree with c7, 2029, c5 and pin: 15595 of 15595 ok, 0 orphans.
- pin's and c5's selftest.diff each apply to 89aeba1843's test_run_tests.py, and together (c5 at offsets, pin with fuzz 1; parsed, not run there).
- Native: the native-ok files with gcc/g++ 16 and clang/clang++ 21, -Wall -Wextra -Werror.
- NOT run: run_tests.py on the sets (my runner), run_selftests.py, format.sh, the lint over these sets' Viper, mutation, anything on a merged tree.

Counsel 0 of 2.
