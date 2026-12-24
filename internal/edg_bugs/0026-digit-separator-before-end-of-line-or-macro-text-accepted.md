# 0026 — A digit separator at the end of a line, or at the end of a pasted token, is accepted and ignored

- **Labels:** `bug`
- **Found:** cerastes M4.5f3 session 4 (Audit G8: the pasted `0x1'a'`). Reproduced on unmodified upstream
  `6c9d69db9f` (`main`, 2026-12-23) by M5b session 2, `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`,
  Linux x86-64. The form at the end of a line, with no macro, was found while reducing it
- **Status:** open, not fixed
- **Upstream issue:** not filed

## Summary

Where digit separators are enabled, a `'` that follows the last digit of a number is accepted, and dropped, when what
comes after it is the end of the line or the end of a macro's text: `12'` at the end of a line is the constant 12, and
`CAT(0x1, 'a')` (which forms `0x1'a'`) is the constant `0x1a`. GCC and Clang reject both. A `'` followed by another
character (`12';`) is correctly diagnosed ("digit separator cannot appear here").

## Reproducer

```c
int v = 12'
;
#define CAT(a, c) a ## c
int w[CAT(0x1, 'a') == 0x1a ? 1 : -1];
```

Command: `cpfe --c23 --no_code_gen --no_wrap_diagnostics sep.c` (`EDG_BASE=bases/docker/dev-env/gcc`).

**Actual:** no diagnostic, exit 0.

**Expected:** errors for line 1 and line 4. `gcc -std=c23` (15.2.0): `error: missing terminating ' character` and
`error: pasting "0x1" and "'a'" does not give a valid preprocessing token`. `clang -std=c23` (21.1.8): the same two.

## Confirmation

Upstream `6c9d69db9f`. The end-of-line form is accepted with `--c23`, `--c23 --strict`, `--c23 --clang
--clang_version=210108` and `--c23 --gcc --gnu_version=150200` (decimal, octal, hexadecimal, binary and floating
constants, `#define N 12'` used on the next line, `#if 12'`), and with `--c++14`, `--c++20`, `--c++20 --strict`,
`--c++20 --g++` and `--c++20 --clang` (decimal and floating constants and `#if 12'`; the other bases were not run in
C++). The pasted form is accepted in C23 and C++14 on, in the same emulation modes (`CAT(1, '2') == 12` holds); where
digit separators are not enabled (C11, and `--gcc` without `--gnu_version`) the result is read as two tokens.

## Suggested fix

`skip_digit_separator` (`src/lexical.c` line 12124) tests the character after the apostrophe with
`strchr(valid_chars, next)`. The end of a line or of a macro's text is a lexical escape, whose first byte is
`LE_ESCAPE`, which is 0 (`lexical.h` line 2493): `strchr` finds the terminator of `valid_chars`, so the apostrophe
counts as a separator between two digits. Test `next != '\0'` as well. Not built or tested.

## Impact on cerastes

At the end of a line cerastes refuses the file (the scan's rule for a quote that opens no literal). The pasted form is
accepted and verified, but no other compiler builds the program, so no built program differs from the verified one.
