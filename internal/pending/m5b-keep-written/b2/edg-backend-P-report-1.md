# edg-backend-P report 1: question 2029 (a literal that a name touches)

**Outcome.** In C++ a name right after the closing quote of a string or character literal is refused as
`ambiguous_source_text`, unless the name begins with one `_` and no second. The programs y5, y4, n3, v1 to v3 and E3's
three are refused (the base accepts all nine; g++ 16 returns 7 for y5 and n3). Diff: `drafts/2029.diff`
(`pp_scan.cpp`, `pp_scan.h`, `selftest.cpp`). Build with 2029 alone: `frozen/pp1`; `cerastes --selftest` 1497 checks
passed (17 new).

## The comparison (edg-backend-P/cmp/, gen.py, run1 and run2)
6,336 pairs: 16 literal forms (ordinary, `L`, `u8`, `u`, `U`, raw, character, empty, adjacent, spliced), 38 names
and 10 predefined ones, in 11 states (not a macro, object-like, empty, function-like with and without `(`, defined
later, undefined before, in a replacement list, defined or undefined after that list, a macro's argument);
preprocessed by the front end (`-E`), g++ 16 / gcc 16 and clang 21, C++20 and C23.
- **Alike in every state:** names beginning with one `_` and no second (`_x`, `_R`, `_1`, `_`, `_x__y`, `_$`, `_é`,
  `_\<nl>x`): no difference at all, no error of any compiler.
- **g++ differs** wherever the name is a macro at the moment the literal is lexed, for every other name (`__r`,
  `abc`, `s`, `sv`, `h`, `PRId64`, `__LINE__`, `R`, `u8`, `L`, `x$`, `xé`, `if`, spliced `_\<nl>_x`).
- **The front end differs** for `$x`: it (and clang) reads two tokens where g++ reads one literal with a suffix.
- **Clang** refuses by default the suffixes that begin with no `_` (std's `s`, `sv`, ... excepted on some literals).
- **Command line:** `-DQ="a"s` before `-Ds=zz9` gives `"a"s` in g++, after it `"a" zz9`; the front end reads one literal.
- **C23:** no difference but predefined macros' values (`__GNUC__`, `__has_include`, `__LINE__`).
- **Paste:** `a##b` that forms such a literal is an error in g++ wherever it would split, so no other reading.

## The rule
- Positive: `name_after_literal` (pp_scan.cpp). It does not ask whether the name is a macro: a paste or a later
  `#define` can make it one. So it also refuses `"abc"s` / `"abc"sv` where no such macro exists. That costs nothing:
  the base already refuses them (`unsupported_type`, `std::basic_string`), now with this line added. `"abc"_w` and
  `3_w` are in the accepted class and keep their refusals. Touching keywords (`"a"if`, `extern "C"void`) are
  ill-formed for g++ already.
- It applies to verified files' text (skipped groups too), and through the same function to macro texts of the
  command line, system files and the front end (no new refusal over all libc++ headers, see report 2).
- Not asked: in the front end's skipped-group reading, where a digit separator opens a character literal
  (`0x1'ff'ff` would fire), and on `#error`, `#warning` and `#pragma` lines (`#error it's the user's` is an existing
  accepted test).
- Fails closed beyond the need: two apostrophes on one line of prose in an `#if 0` group (`it's the caller's`) are
  now refused. No test or doc example holds one (touch.py: the only hits are the `#error` line above and the existing
  raw-prefix test).

## Numbers
No hole. A number with letters after it (`1__x`, `0x1.0PRId64`, `.5PRId64`, `1s`, `0x1e+s`, `1'000abc`, `12__LINE__`,
with those names defined) is one pp-number in all three: g++'s split is for string and character literals only.
`kNumberSuffixCause` is about a raw string's prefix at a number's end.

## Side finding, not chased
The front end in C mode stops with `internal error: assoc_source_line_modif: bad address` on
`#define XS(x) ...` / `XS("a"é)` (fails closed).

## Proof
`cmp1` (pp0 = HEAD against pp1, `silicon_timeout` hook, status, output and Viper): tests/annotations, tests/scalar
and every `.cpp` of the other test folders and doc, C++ modes, verified and `error` tests: 1,776 runs, no difference.
Refused tests: see report 2 (`cmp3`, on the build with both parts). **Not run:** the whole regeneration and every
refusal text (waits for the baseline on the merged tree), run_tests.py.

## For the page (verifying.adoc, the list under `ambiguous_source_text`; not my file)
"in pass:[C++], a name right after the closing quote of a string or character literal (`+\"%\"PRId64+`), unless it begins
with one `+_+`: GCC ends the literal there where the name is a macro, cerastes reads a user-defined literal's suffix.
Put a space between them."

Counsel calls: none.
