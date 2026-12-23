# test-mutator-679b report 5 (M4.6 session 11): Job C reworked for Audit B and the amended 0011 (c), (d), (f), (g)

## Outcome
Written; nothing run with the amended rules (waits for c3c). `jobC-files.txt`: 50 lines (49 tests and the fixture header).
No committed test or expectation changed; `git diff --stat -- tests/annotations` empty; `--check-headers` 11130 of 11130 [R].
All new and changed files are front-end clean on frozen/base; native values as each header says (gcc-16, clang-21, c23 and
c++20; positives with -Werror) [R].

## New pins, under tests/scalar/negative/source_* (line = the refused one)
| file | error at | what |
|---|---|---|
| constant_formed_name_in_paste.c (H1 as audited) | TWO: `#define A_UL u'a'` (L10) and the `#if UINT64_C(A_)` (L11) | (c) + (f) |
| constant_in_unreached_macro.c | the `#define` | (c) listed limit |
| integer_in_unreached_macro.c | the `#define` | (d) listed limit |
| paste_argument_formed_name.c (`A_UL` is 1) | the `#if` | (f) alone |
| system_condition_constant.c (H2, platform: linux) | `#define _POSIX_C_SOURCE` | (c) |
| system_condition_predicate.c (`... + 0 * cpu`, linux) | `#define _POSIX_C_SOURCE` | the system-condition rule ALONE |
| computed_include_pasted.c (H3, `CAT(HD, R)`) | the include | (g) |
| computed_include_stringized.c (H4, `XSTR(...)`) | the include | (g) |
| ../source_system_condition_macro.c | verified | `_POSIX_C_SOURCE 200809L` before <limits.h> |

H3 and H4 use the fixture header, no file with a space in its name, so the three compilers agree there (fail closed pins).
H1 has two expect lines because one shape draws two refusals; the two single pins beside it hold each half alone.

## Neighbours re-registered (my own uncommitted files, each with the reason in its header)
- `source_plain_char_constant_in_if.c`: the unreached `#define UNIT u'a'` is now `L'a'`.
- `source_largest_integer_in_if.c`: the unreached `TOO_BIG` (2^64) is now `LARGEST` (2^64 - 1, `u`).
- `negative/source_u_char_constant_command_line.c` (`-DC=u'a'`): L12 -> `@ none`.
- `source_system_paste_in_condition.c`: `UINT64_C(5) == 5`, `SIZE_MAX == UINT64_MAX` as you named them.
- `source_computed_include_quoted.c`: a direct `#define DIRECT "..."` + `#include DIRECT` added.

## For the implementer (please pass on)
`-DC=u'a'` with `#if C - 98 > 0`: I expect ONE error, with no position. If c3c also reports the reached `-D` macro at the
`#if` line (as c3b did), that is a second error and the pin fails: say which is intended.

## Waiting
c3c: Job C's 49 tests, Job B's 13 must-verify, `CommandLineCommaPasteTests`.
