# 0024 — A `'` in a pp-number in a skipped preprocessing group is read as the start of a character literal, so a `/*` after it on the line opens no comment

- **Labels:** `bug`
- **Found:** cerastes M4.6 session 10 (Audit A3), confirmed on unmodified upstream `fffa9555cd` (`main`,
  2026-12-18) by M4.6 session 11 (question 679): `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`,
  Linux x86-64. Run again on upstream `6c9d69db9f` (`main`, 2026-12-23) by M5b session 2: the same
- **Status:** open, not fixed in the fork (cerastes refuses the text shape, decision 0074 item 18)
- **Upstream issue:** not filed

## Summary

In a skipped group (`#if 0`), `lexical.c`'s `skip_digit_separator` does nothing (`!currently_in_pp_if_skip && ...`), so
the `'` of a number such as `1'0` starts a character literal that runs to the end of the line. A `/*` on that line is
then inside the literal and opens no comment. C++14 and C23 require the skipped group to be read as preprocessing
tokens: `1'0` is one pp-number and `/*` after it starts a comment. GCC and Clang do that. The front end therefore
compiles a different program from them, with no diagnostic.

## Reproducer

```c
#if 0
1'0 /*
#endif
#define SEEN 1
#if 0
*/
#endif
#ifdef SEEN
#error SEEN is defined, so the skipped group's quote was read as a character literal
#endif
int main(void) { return 0; }
```

Command: `cpfe --c23 --no_code_gen x1.c` (the same with `--c++20` and `--c++23`, with and without
`--clang --clang_version=210108`).

**Actual:**

```
"x1.c", line 9: catastrophic error: #error directive: SEEN is defined, so the
          skipped group's quote was read as a character literal
```

**Expected:** no diagnostic. `gcc -std=c23 -fsyntax-only` (16.0.1) and `clang -std=c23 -fsyntax-only` (21.1.8) accept
the file; `-std=c++20` the same for both.

## Confirmation

Upstream `fffa9555cd`: all six mode combinations above fail. The cerastes fork's pin shows the same.

## Suggested fix

Let `skip_digit_separator` treat the separator in a skipped group too, when digit separators are enabled (drop the
`!currently_in_pp_if_skip` condition for the skip itself and keep it for the diagnostics, which a skipped group must
not produce). Not built or tested.

## Impact on cerastes

A wrong program verified with no macro (`__COUNTER__` or a definition hidden in the lines the front end reads and the
compilers do not). cerastes now refuses a file in which a line's end is read in two ways (`ambiguous_source_text`).
