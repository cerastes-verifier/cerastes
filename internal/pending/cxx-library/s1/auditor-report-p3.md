# Audit P3 (Opus): the last change of vlibc's headers (saved by the orchestrator from the hand-back)

# soundness-auditor (Opus), round P3: the last change of vlibc's headers

**VERDICT: the change is sound and can be committed. I found no new wrong program that verifies. All 17 functions have the same types as under p-v3. P2's findings 1 and 2 and the v5 part of 3 are closed. v6, v7, v7b, v12 (unsound, contrived) and r2 (fails closed) stay. Before the commit, fix the record's text (finding 2) and a new check that passes vacuously (finding 3).**
Driver: S/frozen/p-v4 (its headers and `vlibc_contracts.py` are byte-equal to the worktrees'). Evidence: P = /tmp/claude-1000/s/036681104262/scratchpad/p3.

## Findings
1. **Should fix or state; unsound, contrived, from the row's `<stddef.h>` lines, not from this change.** vlibc/stdlib.h:11-12, vlibc/string.h:13-14. v6 (`__need_size_t`), v7 and v7b (`__need_NULL`), v12 (`#undef _SIZE_T`) verify on libstdc++, and g++ 16, g++ 15 and clang over libstdc++ give the other value. Commit 1 refutes v6, v7 and v12 there.
   - Possible fix: replace the two lines with `typedef __SIZE_TYPE__ size_t;`. With that header first on the path, g++ 16 and clang over libstdc++ give the build's value in all four. The front end's macros agree in the 96 forms of finding 3.
   - Its cost: `vlibc_contracts.py` pins the two lines, and the full fingerprint run then shows one differing form (`_STRING_H` with `_LIBCPP_STRING_H`, where the script itself expects `<stddef.h>`) and 13 stale entries. I did not run it through `cerastes verify`, because the driver's vlibc path is compiled in.
2. **Should fix (text), record 0083 item 4.** (c) "leaves no macro behind but its guards" is false while finding 1 stands. (e) still says that the helper is "defined and undefined", and lists as not closed glibc's own names taken away and the helper's name; both are closed. It does not name `#undef _SIZE_T`.
3. **Should fix, vacuous check.** scripts/shim_fingerprint.py:148 and :203 (worktree copy of 06:12, still being edited). The `RESERVED_FIRST` forms set the names before the platform's header, which consumes them, so the 112 forms my filter matched show 0 differences. With `<cmath>` in front (my scratch copy), 27 differences appear: `_SIZE_T`, `__need_NULL` and `__need_size_t` on the libstdc++ rows.
4. **Stays, fails closed: r2.** #536 at vlibc/stdlib.h:97 on the libstdc++ rows for 8 of the 9 `<stdlib.h>` functions (`abort` passes). g++ now refuses r2 as well if the shim directory is first in the build; with the committed vlibc it did not.
5. **Note.** 2130's rest is open again in C++, where p-v3 refused it. All 421 differences of p-v4's own fingerprint run are forms that define `_STDLIB_H` or `_STRING_H` themselves. The worktree's copy lists them as allowed.
6. **Note.** `vlibc_contracts.py` accepts a second, different declaration of an `UNTAGGED_NAMES` function (`int vlibc_realloc(int);`, exit 0). My other 28 mutants are refused, P2's finding 7 included.
7. **Note.** `#undef noexcept` (stdlib.h:19, string.h:23) draws "undefining keyword" from g++ 16 in C++26 with `-Wpedantic`. No test program has its own `noexcept` or `__vlibc_noexcept_as` macro; only the fingerprint covers the second.

## The five items
- **1. Types:** 476 programs (17 functions, 28 forms) and 16 for `abs`, over 3 rows against g++ 16, g++ 15 and clang 21 with both libraries. Every value equals p-v3's. The one change: g++ now also refuses `<cstdlib>`, own `abort`, `<vlibc/stdlib.h>`. ty.cpp, tyv.cpp and ty.c give only the errors they are built to give (clang's `noreturn` aside, as P2 found).
- **2. Gate:** `__gnu_linux__` is 1 in the front end, g++ and clang, in C++20 and C23.
  - Refused: `#undef` (also spliced, as a digraph, in an included header, after `#line`), `#define` to 0, `_Pragma`, `-D`, `-U`.
  - Accepted and harmless: `#define` to 1, push, push then pop, a pop without a push (warning only).
  - No accepted program made the platform's type and the shim's differ, except through 2130. Changing `__THROW`, `true` or `noexcept` is refused where a system header expands it.
  - One older mismatch, not the shim's: `__GNUC_PREREQ` set to 0 and `<sys/cdefs.h>` read again verifies `r == 1` where g++ gives 2. Commit 1 does the same on libstdc++.
- **3. push/pop:** 128 cases over both names, C and C++, up to two pushes deep: all agree with the compilers, and no entry of the program's stack is lost or gained. In most C++ cases with a `noexcept` macro both sides refuse. nk1 (own `noexcept(x)` kept across the header) and c23n verify, and their wrong twins are refuted. The driver accepts the header's pragmas; what guards their text is `vlibc_contracts.py`.
- **4. P2's findings:** 1 closed: the self-test passes on p-v4 (1 test, OK). 2 closed: v4 verifies, all four builds give 1, its twin is refuted. 3: v5 closed, the rest is finding 1. 4: finding 4. 5 (2147) is unchanged.
- **5. Own declarations:** 240 programs (5 functions, 6 specifications, 8 orders). No type differs beyond 2147. Refused by cerastes alone, fail closed: `noexcept(false)` after `<cstdlib>` (g++ accepts), and `__attribute__((nothrow))` before the header on libc++ (clang accepts). Accepted by cerastes and clang, refused by g++: an own declaration without `noexcept` between `<cstdlib>` and `<vlibc/stdlib.h>`.

## Limits
- Not run: check.sh, run_tests.py, the other self-tests, macOS, libstdc++ 14, vlibc's ctest.
- My error: for about three minutes one batch ran 5 verifier runs at once, over the cap of 2. I stopped it and finished at 2. No process of mine is left, and I edited nothing in the repository. Counsel calls: 0. About 20 minutes used.

