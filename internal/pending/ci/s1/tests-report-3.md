# tests agent, report 3 (CI side session: the fourth condition of rule (d)), 2026-12-25

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci. All run by me. Nothing committed.

## Added
- sysfix_stdint_shapes.h: `#define SYSFIX_LP SYSFIX_APART_LEFT(`, `#define SYSFIX_RP )`,
  `#define SYSFIX_SPLIT (-1 < SYSFIX_LP SYSFIX_UL_C(9223372036854775808) SYSFIX_RP)`. The LEFT is the APART case's
  `SYSFIX_APART_LEFT` (`SYSFIX_LEFT` is already the `u ## v` constant of the maker file).
- tests/scalar/negative/pp_system_constant_use.c: sixth line `#if SYSFIX_SPLIT`, `rejected cerastes-ambiguous_source_text`
  (expect lines now L15, L20, L25, L30, L35, L40; generated, the first five moved down by the added expect line only).
  `-1 <` is kept: the front end's wrap diagnostic does not fire on this shape.

## SPLIT on each
| | result |
| a4f9ac1c | `r == 1` VERIFIED in c23 and c++20 (`r == 0` fails): the wrong program |
| 42969275 | refused in c23 and c++20: "the replacement list of the macro SYSFIX_SPLIT ... holds the integer constant 9223372036854775808" |
| gcc 15, gcc-16, clang-21, g++-16, clang++-21 | the built program prints f() = 0, with a too-large-constant warning; -E of the macro: `(-1 < 9223372036854775808 )`, no suffix |
Sources: build/ci/s1/tests/split/.

## Final run (binary 42969275)
`run_tests.py -v -j 1`, the same 48 files: `158 passed, 0 failed, 1 skipped, native-ok runs: clang 31, GCC 31`, exit 0
(build/ci/s1/tests/run_tests-3.log). `--check-headers`: `14067 of 14067 headers ok, 0 orphan golden files, 1 skipped`.

Not run: check.sh, test_run_tests.py. No counsel call. I touched no sysfix_auditf_* header; nothing of mine is running.
