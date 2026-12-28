# Audit X3 (Opus), record 0011 (6): NOT APPROVED. Four blocking findings, one should-fix hole, one group of new refusals of ordinary code
Every wrong program below verifies with the prover on frozen/x3 and a compiler's binary answers otherwise. None is opened by this change (frozen/w3's gates accept the nine I repeated there, without the prover); they block because the text says the class is closed or says nothing.
Programs: S/audit-x3-scratch/p (wrong ones), ord (ordinary ones). S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s2.
Held: the generated table, and the paste rule with exemptions (i) to (iii).

## Blocking (unsound)
1. **`defined` reached through a macro is missed for the 13 `-O` names** (annotation_checks.cpp, `config_macro_condition_reads`: a `#define` counts only if its own text holds `defined`, a `-D` body likewise).
   `#include <ctype.h>` / `#define HAVE(x) defined(x)` / `#define USE_FAST HAVE(toupper)` / `#if USE_FAST`. ex2.c verifies; with gcc-16 -O2 the sanitizer reports index 4 of `int[4]`.
   Same: cd1.c, cd3.c (`#define DEF defined`), cd4.c (the name through an alias), cd9.cpp (`htons`), cd12.c and cd13.c (`-DHAS=D(toupper)`): verified r == 1, all compilers return 2 at -O2. The text says "or under `defined`", so the code is narrower than the rule.
   Fix: refuse one of the 13 names in the replacement list of any `#define` of the program and in any `-D` body.
2. **"In code it is read as before" is unsound for the 13 names.** co6.c: `handler *toupper = add1; return toupper(3);` (contract r == x + 1) verifies 4; every compiler gives 4 at -O0 and 3 at -O2. co7.cpp, the same with `htons` behind <arpa/inet.h>: 4 against 0 at -O2. The draft's reason ("no contract, no call") does not cover a name that the program declares itself.
   Fix: refuse a program's own declaration of one of the 13 names, or one of them followed by `(` that does not name the library's function. The new test config_differ_ctype_no_call.c (`int toupper = x;`, never called) can stay with the second form.
3. **The names left off "by decision" verify wrongly**, and the draft does not say so.
   - Conditions: `#ifdef static_assert` (<assert.h>), `thread_local` (<threads.h>), `_andn_u32` in C; `noreturn` (<stdnoreturn.h>), `atomic_load` (<stdatomic.h>) in C++: verified 2, gcc returns 1, clang 2. `_mm_prefetch` in C++: gcc 2 at -O0, 1 at -O2.
   - Paste: kd3.c, `CAT(X_, static_assert)`: verified 2, gcc 1. Code: kd.cpp, a local function pointer `kill_dependency` in C++: verified 3, g++ 4.
   Fix: "programs write it" is a reason for code, not for conditions. Give all left-off names rows with `in_conditions` (what group O has); no test or doc line in W tests one (grep). Put `static_assert`, `thread_local`, `noreturn` on the spelling list. Cost to weigh: `#ifndef static_assert` is a common idiom in C.
4. **Names with another value or text that are on neither list, because the measurement compared no value for function-like macros and for macros without a value.** The first two need no paste.
   - `__pacify_uint8`, `__pacify_uint16` (<stdbit.h>, C): a cast here, `(n)` in gcc. nv8.c, `sizeof(__pacify_uint8(1)) == 1`: verified, gcc 0.
   - Empty here, not in gcc: `__attribute_nonstring__`, `__LEAF`, `__LEAF_ATTR`, `__attr_dealloc_free` and others. nv2.c, nv3.cpp (`__VA_OPT__` counts the tokens): verified 1, gcc and g++ 2.
   - `__f32 __f32x __f64 __f64x __f128`: `x##f` against `x##f32`. nv7.c, ft5.c: verified 1, gcc 2.
   Fix: S/audit-x3-scratch/nv.py prints the whole remainder (60 names in C, 54 in C++; many are intrinsics whose difference is harmless). Put the first two kinds on list I and the third on the spelling list, or state them.

## Should fix (unsound, but the program breaks a rule of the standard)
5. **The program redefines a limit after <limits.h>.** rb5.c: `#undef INT_MAX` / `#define INT_MAX 100`, then `UINT_MAX == 4294967295u`: verified 7, gcc 8, because gcc's `UINT_MAX` is written with `INT_MAX` and clang's with `__INT_MAX__`. Also rb1.c, rb2.c (`CHAR_MAX` through `SCHAR_MAX`), rb3.cpp, rb4.c. C23 7.1.3 and [macro.names] forbid it; cerastes accepts it silently. The records cannot show it (the front end never expands the program's macro there).
   Fix: refuse a program's `#define` or `#undef` of a spelling-list name that a system header of the same translation unit defines; config_differ_own_int_max.c includes no such header and stays.

## Ordinary code newly refused (w3 accepts all of these, and all three compilers agree on them)
6. should fix, or name on the page. The draft admits only "a macro that pastes through a helper and also names INT_MAX elsewhere". In fact any pasting macro beside a limit in one outer macro call is refused, and every contract clause and every `assert` is such a call:
   - a2.c, a5.cpp: `CERASTES_REQUIRES(p.m_x < INT_MAX && p.FIELD(x) > 0)` with `#define FIELD(n) m_##n`; b2.c: `assert(p.FIELD(x) < INT_MAX)`; a3.c: `MIN(p.FIELD(x), INT_MAX)`.
   - a4.c, o9.c: an X-macro table with two rows and a limit, `X(i8, SCHAR_MIN, SCHAR_MAX) X(i16, ...)`, with a direct paste of the name column.
   - a6.c: `CHECK_EQ` with a helper paste and `assert` in its body; o4.c: `TEST(b, INT_MAX)`.
   Possible exemption (iv), for the first group: the pasting call is written whole in the source text (name to closing parenthesis) and the limit's name is not between them, so its expansion cannot be an operand. Not proven; it needs the fuzz. It does not help the X-macro tables.
7. note. `#define HAS_CONCEPTS (__cpp_concepts >= 201907L)` is refused (cc2.cpp), the same test in an `#if` is not. `#ifndef gettext` with a fallback is refused though no header is read (or2.c).
8. note, older. With <inttypes.h>, <float.h> and others included, a paste macro and parameters called `a`, `t`, `n`, the program is refused because "atan2pi can be formed" (o1.c, a7.c; also `ffma`). w3 does the same.

## Reproduced
- **Table.** My own comparison instead of 40 + 40 samples: `-dM -E` of gcc-16, gcc-15, clang-21 (g++, clang++) against the front end's `--list_macros`, each header of the compilers, glibc and libstdc++ alone, and 5 combinations. 937 of 944 C rows and 873 of 882 C++ rows of groups I and F differ as listed; the other 16 are 7 clang builtins that `-dM` does not print (in both languages), `ATOMIC_CHAR8_T_LOCK_FREE` and one simd name in C++. No object-like name with another presence or value is missing except those in 3 and 4, the rest of nv.py's list (`__CFLOAT32` and kin differ in type) and the stated presence-only names. All 213 `__cpp_*` names: the 23 that differ are all listed. `config_macros_table.py --check` passes; `--selftest` 2784.
- **`-O` names.** gcc-16 and clang-21 at -O1, -O2, -O3, -Os against -O0: no public name beyond the 13, `NULL` and `LC_*`; `fpclassify` has another text at -Os only.
- **Paste rule.** Fuzz with new ingredients (aliases, a macro name as argument, `__VA_OPT__`, `%:%:`, `__CONCAT`, calls opened by a macro): 2,201 uses, 162 leaks, 0 missed, 63 others refused. By hand, all refused: `#if`, `#elif`, enumerators, constexpr, a spliced `##`, push_macro, a later redefinition of the paster or of the name, `-D` bodies.
- **Other routes, refused:** reached, formed, record and command line for new names; a computed `#include`; `__LINE__` in a split call; 13 of 14 ways to use `#` (st1.c did not parse).
- **The 13 exempt names:** found no listed name that comes through them; all are object-like, and value, type and text agree.

## Not determined
- libc++ was not in my comparison, nor were pairs of headers beyond the 5 combinations.
- Values of <tgmath.h>, <stdbit.h> and <stdatomic.h> macros against gcc: the calls I tried from <stdbit.h> and <stdckdint.h> are refused (no contract). A run with contracts supplied would settle it.
- Reserved names that only `-O` defines: not looked at (being added).
- e.diff holds no file under tests/. The config_differ_* tests now in W were not run by me, and none has the shapes of 1 to 5.
