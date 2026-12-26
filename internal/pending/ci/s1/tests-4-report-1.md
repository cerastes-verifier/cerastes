# tests-4, report 1 (CI side session: tests of Audit F2's B1 and B2), 2026-12-25 21:45Z

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci. Nothing committed; new files are `add -N`. No counsel call.
[R] = run or read by me, [I] = inferred. old = binary 3dfdf21c, new = 376fc018 (BUILT-B).

## BLOCKING: do not commit 376fc018 as it is. It refuses a program of the session's positive test [R]
- `tests/scalar/pp_paste_system_constant_use_ok.c`: old accepts (exit 3 with the `silicon_timeout` hook, c23 and c++20;
  tests-3's run passed it), new refuses at L11 (exit 2). Its twin `negative/pp_paste_system_constant_use_ok_wrong.c` is refused
  at L12 where verification errors are expected. These are the 4 failures of the final run.
- Message: `the replacement list of the macro "SYSFIX_UMAX", which the condition on line 2 of the system header
  ".../sysfix_has_cfg.h" reaches, holds the integer constant 18446744073709551615 in a condition ...`
- Minimal (tests-4/min.c): `#include <sysfix_stdint_shapes.h>`, `#define SYSFIX_CFG SYSFIX_UMAX`, `#include <sysfix_has_cfg.h>`
  (its line is `#if SYSFIX_CFG`). old verifies, new refuses.
- Cause [I, from reading the code; not built]: the B2 condition at `src/backend/annotation_checks.cpp:6167`,
  `refused_paste(macros, c.bare, c.numbered)`. The line's only name is a macro of the PROGRAM, which `refused_paste` does not
  accept in this position, so the exemption is withdrawn. Record 0011 item 4 (f) says this route is accepted (`#define P
  UINTMAX_MAX`, "read by the same function over the names of its list"). For the code agent.

## Files (mine)
- scripts/testdata/system_fixture/include/sysfix_raw_{null_condition,null_define,has_include_slashes,has_include_star,brackets}.h
- tests/scalar/negative/pp_system_raw_{null_condition,null_define,has_include_slashes,has_include_star,brackets}.c
- The two `null_*` headers hold one null byte each (written by tests-4/make_headers.py). git sees them as binary (`Bin`);
  check_paths.py passes; no attribute refuses them.

## expect: lines
Five set, all `rejected cerastes-ambiguous_source_text @ L8`, c23 and c++20. All held on the first run; none corrected; no
existing one touched.

## Before and after [R] (c23 and c++20 the same)
Old: every case VERIFIES `r == 1` and fails `r == 0` (postcondition). gcc-16, clang-21, g++-16, clang++-21 build programs
whose `f()` returns 0. New: refused at L8, for both claims.

| case | new message (start) |
|---|---|
| N1 null_condition | the condition on line 4 of the system header ".../sysfix_raw_null_condition.h" holds the integer constant `9223372036854775808` |
| N2 null_define | the definition of the macro `SYSFIX_RAW_é` on line 4 of the system header ".../sysfix_raw_null_define.h" holds a macro's name, or a macro parameter's, that holds a character outside ASCII |
| H1 has_include_slashes | the condition on line 4 of ".../sysfix_raw_has_include_slashes.h" holds the integer constant |
| H2 has_include_star | the condition on line 6 (the plain `#if` after the group) of ".../sysfix_raw_has_include_star.h" holds the integer constant |
| B2 brackets | the replacement list of the macro "SYSFIX_RAW_C1", which the condition on line 12 of ".../sysfix_raw_brackets.h" reaches, holds the integer constant |

N2 differs from the audit's shape: the number is pasted in an object-like macro of the header, so that the only non-ASCII
text is the system header's (the twin of pp_system_nonascii_function but for the null byte).
Controls on old [R]: N1, N2, H1, H2 with only the hiding step taken out (no null byte; `<sys/types.h>`) are refused by the
same rule. So each test turns on that step, and a fixture that LOST its null byte would still pass: see "Owed" 2.

## Further shapes against new (probes, removed): no gap found [R]
33 headers, c23 and c++20, all refused: up to three line-crossing comments after a null byte or a `//` header name; `/*/`;
`//` or `/*` inside such a comment; comments with newlines between `#` and `if`; `#<NUL>if`; `#/**/<NUL>/**/if`; `%:if`,
`%:define`; `#elif`; splices in `if`, a number and a name; `u'a'`; a list reached by a hidden line (`B$IG` too); hidden
`define` of a non-ASCII name. (The `\u0042IG` spellings are errors for the compilers, so they prove nothing.)
Logs: tests-4/shapes{,2,3}.log.

## Final runs (376fc018) [R]
- `run_tests.py -v -j 1` over 53 files (tests-4/final-files.txt): `153 passed, 4 failed, 1 skipped, native-ok runs: clang 28,
  GCC 28`, exit 1. The 4 are the two files above; the 10 runs of the new negatives pass; the skip is the macOS register test.
- The 17 other tests that use `sysfix_has_*.h` (tests/memory and tests/scalar): `42 passed, 0 failed` (run_tests-has.log).
- `--check-headers`: `14088 of 14088 headers ok, 0 orphan golden files, 1 skipped`. check_paths.py: pass.
- No probe header is left; no process of mine runs.

## Owed (not my files)
1. SystemFixtureTests (scripts/test_run_tests.py): the list is 26 headers, sorted:
   sysfix_has_{alias,args,cfg,operand,own,param,tail,wrapper}.h, sysfix_nonascii_{function,object,parameter,ucn,unused}.h,
   sysfix_own_condition{,_character,_elif,_if,_reached,_steered,_use}.h,
   sysfix_raw_{brackets,has_include_slashes,has_include_star,null_condition,null_define}.h, sysfix_stdint_shapes.h.
   Add `"sysfix_raw_"` to the tests/scalar prefixes (and `sysfix_raw_*.h` to the docstring and tests/README.md).
2. Pin the null bytes: `.gitattributes` `-text` for the two `sysfix_raw_null_*.h`, and a row in SourceBytesOfTestFilesTests
   (`data.count(b"\x00") == 1`, before `#if ` and before `#define `). Without it a lost byte goes unseen.
3. Not run: check.sh, run_selftests.py, test_run_tests.py, viper_mutate.py, macOS.
