# 0025 — A carriage return that no newline follows does not end a line

- **Labels:** `bug`
- **Found:** cerastes M4.6 session 10 (Audit A3, X2), confirmed on unmodified upstream `fffa9555cd` (`main`,
  2026-12-18) by M4.6 session 11 (question 679): `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`,
  Linux x86-64
- **Status:** open, not fixed in the fork (cerastes refuses the text shape, decision 0074 item 18)
- **Upstream issue:** not filed

## Summary

GCC and Clang end a source line at a lone carriage return (`\r` not followed by `\n`). The front end does not, in the
default modes, with `--clang` and with `--gcc`. A `//` comment followed by such a return therefore swallows the next
line, which the two compilers compile. (C leaves the mapping of source characters to them implementation-defined, so
this is a compatibility bug in the emulation modes rather than a conformance bug.)

## Reproducer

The first line ends in a single carriage return (written `\r` here):

```sh
printf '// a comment\r#define SEEN 1\n#ifndef SEEN\n#error the lone carriage return did not end the line\n#endif\nint main(void) { return 0; }\n' > x2.c
cpfe --c23 --clang --clang_version=210108 --no_code_gen x2.c
```

**Actual:**

```
"x2.c", line 3: catastrophic error: #error directive: the lone carriage return
          did not end the line
```

**Expected:** no diagnostic, as with `gcc -std=c23 -fsyntax-only` (16.0.1) and `clang -std=c23 -fsyntax-only` (21.1.8).

## Confirmation

Upstream `fffa9555cd`: the same in `--c11`, `--c23`, `--c++20` and `--c++23`, with and without
`--clang --clang_version=210108`; `--c23 --gcc --gnu_version=160000` also fails. The fork's pin shows the same.

## Suggested fix

Treat a lone carriage return as a line terminator in the GNU and Clang emulation modes (the reader already has
`carriage_return_is_line_terminator`; which builds and modes it covers should be checked). Not built or tested.

## Impact on cerastes

A wrong program verified with no macro. cerastes now refuses a file that holds a lone carriage return.
