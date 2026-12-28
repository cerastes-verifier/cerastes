# il-analyst-2, report 1 (question 2040). Outcome first. Paths below are under S/il-analyst-2/.
**A name list does not close this.** The list is measured (below), but wrong programs also verify through names every program uses (presence after a header, spelling). All verify on S/frozen/w-1250 while a compiler answers otherwise: probe/p/{b1,b2,c1,c2,d2,f1,f2,g1,g2}, probe/q/{k2,k4,m7,m8}, probe/cpp/{m1..m5} (each dir's run.sh shows the compilers' answers; probe/p/run.sh uses the base driver, I rechecked those nine on w-1250).
New, not from the compilers' own headers: the front end's PREDEFINED macros differ even from clang-21: `__cpp_constexpr` 201907L (gcc, clang 202002L: m1 verified with 2, all three return 1), `__cpp_structured_bindings`, `__cpp_static_assert`, `__cpp_pack_indexing` (absent), `__cpp_coroutines` (front end only: m3); C: `ATOMIC_CHAR8_T_LOCK_FREE` is 0 in `#if` (all compilers 2: c1).

## Job 1: the lists (not yet on config_macros.cpp as W has it; without cerastes.h's and vlibc's names = 0083 item 10)
| file | names | public | reserved, testable | reserved internal | intrinsic |
|---|---|---|---|---|---|
| names-C.tsv | 1694 | 88 | 437 | 435 | 734 |
| names-cpp.tsv | 1661 | 117 | 425 | 383 | 736 |
Union 1765. Kinds 1a (one side never defines it) and 2 (other value or type) against gcc-16, gcc-15 or clang-21. Every row, with headers and who has what, also listed names: table.tsv (3990).
- names-ordinary.tsv (7, programs write them; left off the lists): static_assert, thread_local, noreturn, FLT_ROUNDS, FLT_EVAL_METHOD, BITINT_MAXWIDTH, ATOMIC_CHAR8_T_LOCK_FREE.
- names-presence.tsv (365, 109 public; kind 1b): both define it, not after the same headers: INT32_MAX and the <stdint.h> family behind <stdatomic.h>/<unwind.h>, offsetof, NULL, unreachable. Listing them would refuse ordinary programs.
- Kind 2, not intrinsic, unlisted: `_MM_*` 25 (type, as T3), bit_PKU, FLT_*, ATOMIC_CHAR8_T_LOCK_FREE, 7 `__cpp_*`, `__STDCPP_DEFAULT_NEW_ALIGNMENT__`, `_PSTL_GCC_VERSION`.
- Kind 3 (another text, same value and type): 200 names vs gcc in C, 281 in C++, 0 or 1 vs clang. Shown by: the compiler's program prints type and value; the front end passes static_assert on both (`_Generic`/`__is_same`, bytes).
- Differing text with NO value compared (function-like, non-expression): 1450 intrinsic, 237 others (101 public: tgmath 69, stdbit 14, ckd, RES_*...). Types of tgmath, stdbit, ckd calls agree for all three (fncheck.py); values agree vs clang, vs gcc only ckd's. atomic_* and intrinsics not compared.
- Refused already through a listed name: 3 only (_GLIBCXX_CLANG, _PSTL_CLANG_VERSION, _PSTL_GCC_VERSION). `_Pragma` is on the lists: compilers answer `#ifdef _Pragma` yes.

## Cost in S/base-wt (job 3)
- Lists: NO test and NO doc example holds a listed candidate, directly or through a system macro. Self-tests: `_Pragma(...)` the operator, src/driver/selftest.cpp 2627, 2797-2801, 3206, 3297; scripts/test_run_tests.py 20930, 21086 (cost-candidates.tsv; its round/floor/rint rows are false matches in Python/Viper text).
- If the 7 ordinary ones were listed: cost-ordinary.tsv, 14 lines in 9 files (lit_assert_beside.c, lit_nonvalue_only*.c `verified`/`error`; il/m3/p13_attributes.c golden; three define_static_assert pins).

## The kind no list closes: facts (coordinator's two questions)
1. Other SPELLING, both define it (spelling.tsv). vs clang-21: only FLT_EVAL_METHOD, ATOMIC_CHAR8_T_LOCK_FREE. vs gcc 16/15: limits.h MIN/MAX (INT, LONG, LLONG, SHRT, CHAR, SCHAR, U*), SSIZE_MAX, WCHAR_MIN/MAX, 17 float.h names, values.h MAX*, HUGE_VAL_F*, M_*f*, cpuid bit_*, tgmath, atomic_*, stdbit, ckd. Spacing only (only `#` sees): NULL, offsetof, va_*, NAN, INFINITY, PTHREAD_MUTEX_INITIALIZER. SAME spelling: <stdint.h> INT*_MAX, SIZE_MAX, INT*_C, <inttypes.h> PRI*/SCN*.
 Routes: `##` on first/last token (f1, f2); on a digit, changing a VALUE (m8 `CAT(SHRT_MAX, 0)`); after dropping parentheses with `UNP` (m7); WITHOUT paste or string: "does it start with `(`" by argument matching (k2, DBL_MIN). Predefined macros too (k4 __SCHAR_MAX__). `__VA_OPT__`/comma counting: no such public name differs in emptiness or commas.
 `#`: every route tried is refused (probe/q/j*): sizeof of the char array (unsupported_type; 0063 item 14, 0024 item 6), subscript (unsupported_expression, "a string literal not written out in the program's own text"), folded __builtin_strlen, enum/_Generic/template/bit-field (unsupported). Not exhaustive.
2. Narrow `##` refusal (shape.py, cost-paste-shape.log): 14356 .c/.cpp files, 85 define a `##` macro; in 9 an argument names an outside macro; in 5 its expansion is pasted: pp_invalid_paste_counter.c (__COUNTER__), tests/vlibc/negative/reject_steal_symbol_{function,user_trusted,variable}.c and reject_redirect_user_contract.c (__USER_LABEL_PREFIX__); their expects rest on that paste. Both are spelled alike everywhere: NO test pastes a name whose spelling differs. The other 4 (utf8_boundary x3: only selects a __VA_OPT__; two_readings_stringize.c `verified`: not pasted) break only under "names it in any argument". Self-test paste programs read: none takes an outside macro.

## Method, for scripts/stdlib_macros.py
common.py (readers = `cerastes --cerastes_print_edg_command` + cerastes-fe; units) -> dump.py (-dM / --list_macros) -> builtins.py (`#ifdef` of 175k strings from the binaries, for macros no dump shows) -> defined.py -> reps.py -> eval.py (type, value) -> aggregate.py -> report.py -> lists.py. Headers: both compilers' own dirs, libc6-dev and libcrypt-dev, libstdc++ 16/15, libc++ 21; alone and behind stdlib/string/stddef. Every candidate also shows with headers ALONE (0 need a prefix). NOT fit for check.sh as is: about 1.5 h here at 3 jobs, load 110; definedness over lone headers would be about a quarter of the dumps (estimate).

## Job 2 (group H) and limits
- 107 H names against the MATCHED library: 0 differ in any C++ pair or vs clang C; 79 differ vs gcc 15/16 in C23; 28 differ in no pair here (they part only across libraries: il-analyst/macros/h.tsv). The four of 2137 are on W's list.
- Only this machine (gcc 16.0.1, 15.2, clang 21.1.8, x86-64), `-std=c23/c++20`. Not in the lists: `-std=gnu23` gcc defines 1436 more public names (cerastes reads strict C23); gcc `-O2` 23 more (LC_*, htonl, toupper). Values taken at representative units; identical definitions of literals only were not evaluated. 59 headers only a compiler reads (omp.h, quadmath.h...): `__has_include` is refused already.
- No repository file edited; no test suite run; counsel not called; box not used.
