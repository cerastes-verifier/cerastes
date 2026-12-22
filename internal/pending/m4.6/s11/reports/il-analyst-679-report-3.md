# il-analyst-679 report 3 (M4.6 session 11): directive-level matrix; one finding an ordinary user can hit

A = build/m4.6/s11/il-analyst-679. All [R] unless marked. EDG = compile mode. "Viper" = frozen/base with the no-Silicon hook.
Sent early: finding A is ordinary code. The glued-pair generator is still running (no hole so far).

## A. GNU `, ## __VA_ARGS__` (and `, ## x` of `x...`) with an empty variadic argument. ORDINARY USER. Unsound.
A/probe/va.c:
    #define N(a, b, c, ...) c
    #define G(...) N(__VA_ARGS__, 2, 1, 0)
    #define COUNT(...) G(0, ##__VA_ARGS__)
    int f(void) [[cerastes::ensures(r, r == 1)]] { return COUNT(); }
Reaches Viper (`--std=c23`). gcc-16 and clang-21 `-std=c23` both return 2, with no diagnostic for it under -Wall -Wextra.
EDG always deletes the comma (GNU rule). The strict modes of the compilers keep it in these cases (dm3.py, va*):
| invocation | c23: gcc, clang | c++20: gcc, clang |
| only `...`/`x...`, `F()` or `F(E)` through a forwarder `O(E)` | keep, keep | keep, delete |
| named parameter and a present but empty argument, `F(0,)`, `F(,)`, `F(0,1,)` | keep, keep | keep, keep |
| argument omitted, `F(0)`; non-empty tokens that expand to nothing, `F(0, E)`; direct `F(E)` | delete (same as EDG) | |
`va2.cpp` (`F(0, )`, C++20): same wrong verification. No system header under /usr/include or libc++ uses the form
(grep found none); in the repository only tests/annotations/pp_gnu_comma_paste.c and its negative twin do.
Narrowest positive refusals:
 1. (recommended) refuse the `, ## <variadic>` form in a verified file and a -D body: "write `__VA_OPT__(,) __VA_ARGS__`"
    (`__VA_OPT__` agreed in all my cases). Text rule. It flips the two pp_gnu_comma_paste tests (one is must-verify).
 2. Refuse per invocation (variadic argument empty at a macro that uses the form): keeps those tests, needs the front
    end's macro invocation records, and does not see invocations on `#if` lines.

## B. `__LINE__` gives another value. A user can write it; a proof rarely states it. Unsound.
 - In the argument of a macro call that spans lines EDG gives the line of the closing `)`, gcc and clang the token's line:
   A/probe/ln.c, `return LINE_OF(\n __LINE__\n );` gets the value 7 (the `)` line; EDG's generated C) while gcc-16 and clang-21 give 6; `ensures r == 7` reaches Viper.
 - `__LINE__` in the replacement list of a call spanning lines: EDG and clang the `)` line, gcc the name's line.
 - A token preceded by splice-only lines: `int M = \\\n\\\n__LINE__;` EDG 1, gcc and clang 3.
Narrowest refusal I can name: `__LINE__` (written or from a system macro's expansion) whose value reaches the program
from a macro call that spans lines, or after a splice on its logical line; a blanket refusal of multi-line calls would
hit every multi-line `assert`. An EDG fix or a stated limit may be better: your call.

## C to E. Contrived, but silent and they reach Viper
 - C. `#if u'a' - 98 > 0` (also `U'a'`, `u8'a'`, and through `#define C u'a'`): false for EDG, true for gcc and clang,
   both languages. Refusal: a `u`, `U` or `u8` character constant on a `#if`/`#elif` line or in a macro's list.
 - D. `#if 18446744073709551616` (above 2^64-1): EDG 1 silently, gcc 0 with a warning, clang rejects. Refusal: an integer
   constant above 2^64-1 on a `#if` line or in a macro's list.
 - E. `#pragma push_macro(u8"N")` / `(L"N")` (gcc restores N, EDG ignores with a warning) and `push_macro(P)` with P a
   macro (clang). Refusal: `push_macro`/`pop_macro` whose argument is not one plain string literal in parentheses, or
   both pragmas altogether in verified files (repository use not checked).

## Looked at, no difference that reaches Viper
Character constants (high bits, multi-character, UTF-8, escapes, `L`), intmax arithmetic and shifts, division, suffixes
(`wb`, `z`, `ll`, `0b`), `true`/`false`/alternative tokens, `defined` produced by a macro, `defined` of built-ins
(`_Pragma` is refused), empty or ill-formed `#if` expressions, extra tokens after `#else`/`#endif`/`#ifdef`, repeated
`#else`, `#line` forms (a `#line` that changes file names and linemarkers are refused), `__INCLUDE_LEVEL__`,
`push_macro` with a plain string, `__VA_OPT__`, stringizing.
Not covered yet: `#pragma once` with two copies, `#include_next`, `#import` twice, clang's `__include_macros`.

## Generator so far (gen2.py seed 2, stopped early to report; 20,501 files)
Accepted by EDG, a native and the model: c 1,639, c++ 1,619 (short of the 3,000 asked), 0 holes. Model = record (4)(a)
with the Latin table U+00C0..U+024F, (b), (c), (6); 1,645 earlier files: 0 divergent ones accepted; 9,807 repository
files: the same 23 refused, none by the new parts. Next when resumed: the generator to 3,000+, job 2 (-D bodies),
`#pragma once`/`#include_next`/`#import`, upstream X1/X2.
