# tests-3, report 1 (CI side session: questions 1714 and 1715, tests), 2026-12-25

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci. Nothing committed; new files are `add -N`. No counsel call.
[R] = read or run by me, [I] = inferred. "old" = binary 89553b15 (tests-2/bin-f4), "new" = 3dfdf21c (BUILT-I, build/cerastes).

## Files
- scripts/testdata/system_fixture/include/: sysfix_own_condition_use.h, sysfix_nonascii_{function,object,ucn,parameter,unused}.h (new);
  sysfix_own_condition.h (+ `#define SYSFIX_NA_OK größe` and its comment, at the end).
- tests/scalar/negative/: pp_system_own_condition_use.c, pp_system_nonascii_{function,object,ucn,parameter,unused}.c (new).
- tests/scalar/pp_system_own_condition_ok.c: comment only (Pins and Pre-registered now name (i)/1715).

## expect: lines (question 160)
Six set, all `rejected cerastes-ambiguous_source_text @ L8` (the program's `#include` of the header), c23 and c++20. All held
on the first run of a binary that has the rule. None corrected, none of an existing test touched [R].

## Before and after [R] (same in c23 and c++20; compilers = gcc-16, g++-16, clang-21, clang++-21 with -E)
| test | claim r==1 on old | compilers return | new |
| own_condition_use | refused | 1 | refused |
| nonascii_function | VERIFIES (wrong branch) | 0 | refused |
| nonascii_object | VERIFIES (wrong branch) | 0 | refused |
| nonascii_ucn | VERIFIES (wrong branch) | 0 | refused |
| nonascii_parameter | verifies (right branch) | 1 | refused (beyond the need on this shape) |
| nonascii_unused | verifies (`return 1`) | not asked | refused |
| own_condition_ok (+ SYSFIX_NA_OK) | verifies | | verifies; twin ok_wrong: postcondition L14 |

Message, item 1: `the condition on line 4 of the system header ".../sysfix_own_condition_use.h" holds the integer constant
`18446744073709551615` in a condition, which the front end takes for another value than GCC and Clang without a word ...`
Message, item 2: `the definition of the macro `SYSFIX_NA_é` on line 4 of the system header ".../sysfix_nonascii_function.h"
holds a macro's name, or a macro parameter's, that holds a character outside ASCII (...): write the name with ASCII letters ...`
(object: `SYSFIX_NA_ó` line 3; ucn: `SYSFIX_NA_\u00e8` line 3; unused: `SYSFIX_NA_ü` line 2; parameter: line 3, and it names
the MACRO `SYSFIX_NA_ID`, not the parameter).

Parameter: I found no shape in which a non-ASCII parameter alone gave a wrong branch on old (paste, signed suffix on a big
number, shadowing a constant macro: each refused already or right). So its negative pins the rule's text only.
SYSFIX_NA_OK: chosen as a line of the existing positive (no new test); the header is shared with its twin ok_wrong.

## Item 3: shapes tried against new (probes, not tests): no gap found [R]
Refused: digraph `%:define`; splice inside the name and inside the UCN; CRLF splice; splice with a trailing space (name and
number); CR-only line ends; form feed and vertical tab; comments around `#`/`define`; BOM before `#define` and before `#if`;
`\U000000E8`, `\N{..}`, `\u{..}`; a bare `é` and a bare `\u00e9` as the name; `$é`; variadic `é...`; a second parameter;
a header with no digit at all; a nested header; a define after `"/*"`, `'"'`, `1'000`, a raw string (C++), `// /*`, and
`#error don't /*` in a skipped group.
Accepted, rightly: the name in comments and in a string only. `-DCMD_é=...` is rejected by the driver already (old and new).
Refused and worth knowing (fail closed): a definition in a skipped `#if 0` group, and one that is `#undef`ed, though no
condition can see either.
Not mine, seen in edg-backend-3-state.md: its stated residual (a system condition that only NAMES `X\N{..}`); I did not try it.

## Fixture list for SystemFixtureTests (scripts/test_run_tests.py, not my file) [R]
["sysfix_has_alias.h", "sysfix_has_args.h", "sysfix_has_cfg.h", "sysfix_has_operand.h", "sysfix_has_own.h",
 "sysfix_has_param.h", "sysfix_has_tail.h", "sysfix_has_wrapper.h", "sysfix_nonascii_function.h", "sysfix_nonascii_object.h",
 "sysfix_nonascii_parameter.h", "sysfix_nonascii_ucn.h", "sysfix_nonascii_unused.h", "sysfix_own_condition.h",
 "sysfix_own_condition_character.h", "sysfix_own_condition_elif.h", "sysfix_own_condition_if.h",
 "sysfix_own_condition_reached.h", "sysfix_own_condition_steered.h", "sysfix_own_condition_use.h", "sysfix_stdint_shapes.h"]
No probe header is left. New header -> its test: sysfix_own_condition_use.h -> tests/scalar/negative/pp_system_own_condition_use.c;
sysfix_nonascii_X.h -> tests/scalar/negative/pp_system_nonascii_X.c (X = function, object, ucn, parameter, unused).
Area rule there: `name.startswith(("sysfix_own_condition", "sysfix_stdint_", "sysfix_nonascii_"))` -> "scalar".
tests/README.md lines 430-432 should also name `sysfix_own_condition*.h` and `sysfix_nonascii_*.h` as tests/scalar headers
(record 0011 item 4 (c), (d), (f), (i)).

## Final runs (build/cerastes 3dfdf21c) [R]
- `MEM_ONE=24G memrun python3 scripts/run_tests.py -v -j 1` over 48 files (tests-3/final-files.txt: the session's tests under
  tests/scalar{,/negative}, pp_value_wraps*, the three register_asm_label* tests): `147 passed, 0 failed, 1 skipped,
  native-ok runs: clang 28, GCC 28`, exit 0 (tests-3/run_tests-final.log). The skip is the macOS register test.
- `run_tests.py --check-headers`: `14083 of 14083 headers ok, 0 orphan golden files, 1 skipped`.
- Real headers, one include each (37 C, 40 C++), `silicon_timeout` hook: old and new give the same exit 3 and no diagnostic
  for all 77 (tests-3/hdrs/sweep.log): rule (i) refuses none of them.

## Not run, owed
Not run: check.sh, run_selftests.py, test_run_tests.py (SystemFixtureTests will fail until the list above is in),
viper_mutate.py. Apple's and macOS headers: CI. Owed: the list and area rule, the README line.
Left in my scratch (build/ci/s1/tests-3): bin-i/ (a 112 MB copy of the new binary) and probe .vpr files, to be removed at
the session's cleanup.
