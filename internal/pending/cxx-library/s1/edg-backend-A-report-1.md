# edg-backend-A, report 1 (Step 0, first half). S = W/build/cxx-library/s1, A = S/edg-backend-A

**FIRST: on main's own driver a wrong arm is encoded (prover NOT run, my share had none, so "verifies" is not shown).**
vlibc's stdlib.h and string.h include <stddef.h> and <cerastes.h>. So behind them cerastes sees macros that no build has:
`offsetof` (after <cstdlib>, <cstring>, <algorithm>, <valarray>; C23 <stdlib.h>, <string.h>), `unreachable` (C23), 36 to 38 CERASTES_*, cerastes_*, VLIBC_* names.
None is on config_macros. `#ifdef offsetof return a[0]; #else return a[1];` (int a[1]) behind the header: the Viper checks
a[0], both compilers build a[1]. Tried on W/build/cerastes: A/offsetof/{o.cpp,os.cpp,o.c (--std=c23),u.c,own.cpp}, all reach
Silicon. To confirm: S/tools/memrun W/build/cerastes verify <file>. The library switch does not close it. Yours to decide (soundness).

## Stops of the briefing: none (no header fails to parse, no front-end/compiler row over libstdc++, no fingerprint differs)

1. **Drivers**: S/bin/README (04:36Z): base-v1, x-v1, x-s16, x-s15, cerastes-fe, walk.sh, fe.sh. Directory lists from the
   scrape tool equal the planning's. base-v1's EDG command equals W/build/cerastes's (tree paths apart); walk.sh base-v1
   equals scripts/cerastes-fe.sh on hello.cpp. The four cerastes-fe are byte-identical. A/conf.sh.
2. **Sweep** (A/sweep/results.tsv): libc++ 107 clean, libstdc++16 117, 15 111 (rest not shipped); no error, no warning.
3. **libstdc++ 14** (ubuntu:24.04, gcc 14.2.0, clang 20.1.2, glibc 2.39; container and image removed): 109 shipped headers, all clean,
   with clang 21's directory/emulation and with the profile's clang 20 ones (A/g14/sweep/results.tsv).
4. **Values** (A/values/, gen.py, compare.py): 598 rows + 350 new = 948. The first 598 equal the planning's five outputs.
   clang = g++ on 16, 15, 14. libstdc++ 16, 15, 14: front end = compilers on every row (only R184/185/188 fail, in all readers).
   - **libc++ 21: the front end alone fails 34 rows**, all wchar_t compare/</<=>/char_traits::compare/string::compare with
     one negative operand (values/libcxx.differ.tsv): EDG bug 0043 IS reached by libc++ in constant expressions. char, char8_t,
     char16_t, char32_t, lt, find, length: equal. Smallest: `#include <string_view>` +
     `static_assert(std::wstring_view(L"a") < std::wstring_view(L"\xffffffff"));` : front end (libc++) accepts, clang fails.
     cerastes refused every route I tried into code (A/wide/: if constexpr, folded call, array bound, enumerator, case,
     template, conditional_t, requires, explicit(bool)). For part S: stdlib_values.py would be red on libc++ with these rows.
   - libraries differ (not the front end): libc++ vs 16: 80 lines (planning 79 + to_int_type(u'\xffff') 65535/65533);
     **14 vs 16: 4 lines** (std::string().max_size() % 1000 807/806; noexcept std::begin/end(a), begin(v) 0/1).
5. **Fingerprint** (A/fp/{s16,s15,s14,v1}.tsv): all 13 forms equal the planning's table: compilers = x-s16, x-s15, x-v1,
   x-s14 and x-s14c20 (extra drivers in A/b/); libc++ likewise (115; cmath, cstring 0).
6. **Public macros per header** (A/macros/: <fe|fev>.<lib>.tsv with headers, summary.txt, versions.*.tsv, compare.py).
   Over one library the front end differs from clang ONLY by: linux, unix (listed A), __cpp_lib_modules (unlisted, <version>,
   15/16), and with vlibc offsetof (unlisted; the CERASTES_*/VLIBC_* names counted apart). All else is g++ alone.
   LC_ALL (2032) agrees over one library.
   Unlisted-name counts, no vlibc | with: s16 22|3, s15 22|16, s14 36|31, libc++ 0|1. Union, all 37 (A/macros/unlisted-union.txt):
   - front end alone: __cpp_lib_modules, offsetof
   - g++ alone, other presence: __cpp_lib_is_layout_compatible, __cpp_lib_is_pointer_interconvertible (75 headers);
     on 14: HUGE_VAL_F128 SNANF128 M_1_PIf128 M_2_PIf128 M_2_SQRTPIf128 M_Ef128 M_LN10f128 M_LN2f128 M_LOG10Ef128
     M_LOG2Ef128 M_PI_2f128 M_PI_4f128 M_PIf128 M_SQRT1_2f128 M_SQRT2f128 (6 headers)
   - g++ alone, other text: CHAR_MAX INT_MIN LLONG_MIN LONG_LONG_MIN LONG_MIN SCHAR_MIN SHRT_MIN UCHAR_MAX UINT_MAX
     ULLONG_MAX ULONG_LONG_MAX ULONG_MAX USHRT_MAX (<climits>, gcc's own <limits.h>), FLT_ROUNDS (<cfloat>: 1 against a
     builtin call), offsetof (parameter names), va_arg va_copy va_end va_start (<cstdarg>)
   - C mode, <stdlib.h>/<string.h> with vlibc, front end alone: linux unix offsetof unreachable (c23-shim.tsv).
   **15 against 16** (same for fe, clang, g++; 112 headers): 738 names present after some header only with 15 (384 after no
   header of 16: 382 SYS_*, SEM_FAILED, one __cpp_lib_), 257 only with 16, 1 other text (__cpp_lib_concepts). 12 headers,
   chiefly <latch> <atomic> <memory> <barrier> <semaphore> <thread> <stop_token> <future> <condition_variable> <execution>.
   Ten likely #ifdef tests (my pick): errno, EINTR, EAGAIN (<atomic>, <latch>); INT_MAX, SIZE_MAX, PATH_MAX, STDOUT_FILENO,
   SYS_gettid (<memory>, <thread>, ...); SEEK_SET, ENOENT. All unlisted. 14 against 16: 713 | 284 | 43.

Not run: the prover (none in my share). Counsel calls: none.
No file of the repository edited; no commit. My processes and the container are gone (the runs in ps are others').
