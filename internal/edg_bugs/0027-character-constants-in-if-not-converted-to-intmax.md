# 0027 — In `#if`, character constants keep their own type instead of acting as `intmax_t` or `uintmax_t`

- **Labels:** `bug`
- **Found:** cerastes M4.6 session 11 (`u'a'` signed in `#if`) and M5b session 2 (lane I, the 32-bit `U'a'`).
  Reproduced on unmodified upstream `6c9d69db9f` (`main`, 2026-12-23) by M5b session 2, `linux-clang-debug` preset,
  clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** open, not fixed
- **Upstream issue:** not filed

## Summary

In a `#if` expression every signed or unsigned integer type acts as `intmax_t` or `uintmax_t` (C11 6.10.1p4, C++
[cpp.cond]; the text includes the values of character constants). The front end converts integer literals so, but not
character constants: `'a'` stays a 32-bit `int`, `U'a'` a 32-bit `unsigned int`, and `u'a'` a `char16_t` that is
promoted to `int`. The condition then has another value than in GCC and Clang, so another group is compiled,
sometimes with no diagnostic.

## Reproducer

```c
#if U'a' > -1
#warning U'a' is signed
#endif
#if ~U'a' <= 0xFFFFFFFF
#warning ~U'a' has 32 bits
#endif
#if u'a' > -1
#warning u'a' is signed
#endif
#if 'a' * 'a' * 'a' * 'a' * 'a' != 8587340257
#warning 'a' * ... * 'a' is computed in int
#endif
int x;
```

Command: `cpfe --c23 --no_code_gen --no_wrap_diagnostics chars.c` (`EDG_BASE=bases/docker/dev-env/gcc`).

**Actual:** all four `#warning`s print (the last with "integer operation result is out of range"; in the C++ modes
that one is an error).

**Expected:** none of the four conditions is true, as with `gcc -std=c23` (15.2.0) and `clang -std=c23` (21.1.8), and
`-std=c++20` of both.

## Confirmation

Upstream `6c9d69db9f`, `--c23`, `--c11`, `--c++20`, with and without `--gcc --gnu_version=150200` and `--clang
--clang_version=210108`: the first conditions are true. `u8'a' > -1` is also true in C23 and C++20 (in C++17 `u8'a'`
is a `char`, so there it is right). Integer literals are right: `~1u <= 0xFFFFFFFF` and `100000 * 100000 !=
10000000000` are false.

One point for the reader: in C++ `char16_t` is not an "unsigned integer type" in the strict sense and promotes to
`int`, so for `u'a'` alone the standard's text is weaker; GCC and Clang treat it as unsigned. `U'a'` (which promotes
to `unsigned int`) and the plain `char` arithmetic have no such reading.

## Suggested fix

`literals.c` gives an integer literal `targ_intmax_kind` or `targ_uintmax_kind` when `in_pp_if_expression` (line 432);
`conv_char_literal` (line 1820) has no such case. Convert a character constant's value to `intmax_t` or `uintmax_t`,
by the signedness of its type, under the same condition (with `char16_t` and `char8_t` unsigned, as GCC and Clang
do). Not built or tested.

## Impact on cerastes

**A wrong program was verified, in C and in C++** (question 1021, 2026-12-23): `#if ('a' << 25) < 0` and `#if 'a' * 'a' * 'a' * 'a' * 'a' !=
8587340257` in C, `#if ((1 < 2) << 31) < 0` in C++ selected another group than GCC and Clang compile. The C++ form is the same cause for
comparisons and `true`, which stay `bool` and are computed in `int`; it was seen in cerastes's front end (the fork) and **not run on
unmodified upstream**: run it before the bug is filed with it. Closed since: a diagnostic of the fork, `pp_value_wraps`, reports every such
wrap, and `cerastes verify` makes it an error (record 0011 item 4 (k)). `u`, `U` and `u8` constants in conditions are refused by a rule of
cerastes's own (0011 item 4 (c)): they differ without any wrap.
