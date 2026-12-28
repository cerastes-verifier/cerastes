# Audit P2 (Opus): part P after the Fable audit (saved by the orchestrator from the hand-back)

# soundness-auditor (Opus), round P2: part P after the Fable audit

**VERDICT: F1 is closed for every program that touches no reserved name. All 17 functions have the exact type that g++ sees, `noexcept` included. Part P is NOT READY TO COMMIT: finding 1 flips a pinned self-test (it fails closed). Findings 2 and 3 are contrived programs that still verify wrong and that Commit 1 refuted; each needs a reserved macro name. Close them or state them.**

Driver: S/frozen/p-v3, whose vlibc equals the worktree's. Programs: P = /tmp/claude-1000/s/036681104262/scratchpad/p2/src. I did not use S/audit-p2, because my role forbids writes in the repository tree; copy what you want to keep.

## Findings
1. **Blocking (invariant 1), fails closed, not in B's report.** `test_vlibcs_contracts_hold_when_the_platforms_header_is_skipped_in_cpp` (scripts/test_run_tests.py:20542, unchanged from HEAD) pins `verified`.
   - Its program text (gs1.cpp) on the default row: c1 and p-v1 `verified`; p-v3 `error #20: identifier "abort" is undefined` (vlibc/stdlib.h:27).
   - Cause: the operand names a function that the skipped header never declared. This closes 2130's rest in C++, but 2130 (c) was chosen so as not to flip this test. It needs the owner's word.
   - Record item 4's "Not closed (2130)" now holds for C only. I ran the program, not the self-test.
2. **Should fix, unsound, new with 2144, contrived.** v4.cpp: `<cstdlib>`, `#undef __THROW`, `#undef __GLIBC__`, `#include <vlibc/stdlib.h>`.
   - p-v3 verifies `r == 1` in both rows. g++ 16 and 15 return 2, clang returns 1. c1 and p-v1 refute it.
   - Cause: the gate is always on for cerastes and off for g++.
   - Possible fix, measured on labs, llabs, exit, abort and malloc (tb.cpp): `noexcept(noexcept(static_cast<decltype(&labs)>(nullptr)(__j)))`. It needs no gate and also cures finding 4. `abs` is overloaded and needs another form; `(&abs)(__j)` does not work.
3. **Should fix or state, unsound, contrived: F3 is not fully closed.** `r` is verified against all three libstdc++ builds; c1 refutes each under libstdc++.
   - v5.cpp, new: a program's own `#define __vlibc_noexcept_as` is gone after the header (both rows; all four builds keep it). push/pop_macro around the helper would do.
   - v7.cpp, v7b.cpp: with `#define __need_NULL`, the shim's `<stddef.h>` brings `NULL` back, which is F3's own effect. v6.cpp: `__need_size_t` vanishes. v12.cpp: `#undef _SIZE_T` is undone. Older behind `<stdlib.h>`, new with the forwarder behind `<cstdlib>`.
   - Record item 4 (c), "defines no macro but its guards", is therefore not true.
4. **Should fix, fails closed, new.** r2.cpp: `<cmath>`, `extern "C" long labs(long);`, `<cstdlib>`. g++ and clang over libstdc++ build it and p-v1 verified it. p-v3 gives #536 inside vlibc/stdlib.h:97. Seen for 8 of the 9 `<stdlib.h>` functions; `abort` passes.
5. **Should fix (text), unsound and older: 2147's second sentence is wrong.** It says that g++ and the front end both drop `noexcept` after a program's redeclaration.
   - The front end keeps it for `abort` and `rand` (ns4.cpp, ns5.cpp: `r == 1` verified, g++ returns 2) and after a program's own `noexcept` declaration (e4.cpp: front end 1, g++ 2).
   - On the default libc++ row, which only clang builds, r1.cpp verifies `r == 2` and the binary returns 1.
   - Warning #541 was the only sign of this, and it is now suppressed. Say so in the record, or refuse such a redeclaration in a later session.
6. **Note, for M5.** The operand does overload resolution, so a program's `labs` template declared before the header is instantiated for cerastes alone (o4.cpp: front end 61, builds 62). Today every such program is refused because templates are unsupported. An ambiguous overload (`void free(void*&)`) is refused with #308.
7. **Note.** `vlibc_contracts.py check` accepts an untagged second `long labs(long __j);`, and `realloc` or `atoi`, without the group (exit 0). shim_fingerprint.py catches the `labs` and `atoi` cases (run); I did not run it on `realloc`.

## Your six items
- **1 (F1):** 17 functions in 28 forms, plus 16 forms for `abs`, over 3 rows, against g++ 16, g++ 15 and clang 21 with both libraries.
  - Every form without a program redeclaration agrees. Exact types (ty.cpp, tyv.cpp) hold for the 17, for `std::` and for the 14 `vlibc_` twins; C23 agrees by `_Generic` (ty.c).
  - Clang alone also puts `noreturn` into the types of abort, exit and _Exit. That is not the shim's doing (`quick_exit` and a program's own function behave the same), and `is_same_v` is refused by the driver.
  - Refused: `#define noexcept(x)`, `#define nullptr` (C and C++), `#define false`, `#undef __CERASTES__`, `#undef __cplusplus`. `#define labs my_labs` gives the right answer. A header inside a namespace, after `<cmath>`, compiles nowhere.
- **2:** the operand is unevaluated; a deleted overload template is harmless; see finding 6.
- **3:** ty10, ty10s, pop_null and pop_null_h are right in both rows; see finding 3.
- **4:** N1 is closed (n1.cpp; with `#define __APPLE__` libstdc++ rows are refused). For the forwarder, route2, freestanding_shim, hole_std, heap, heap_double and three of its tests are as expected.
- **5:** the list equals the old one with `NULL` changed to `nullptr`, six lines. The Viper of two programs is byte-identical in C23, and in C++ identical up to parameter names (`arg` became `__dest` and so on).
- **6:** only the warning is hidden. Hard #541 errors stay (e1, e2, e5, e8), and nothing in src/ reads the number.

## Not run, or not determined
- shim_fingerprint.py from the p-v3 tree is red: 59 differences, 23 stale entries. They are finding 2's form, 2130's C++ forms now refused, and forms that do not compile. test-mutator is editing the worktree's copy, which I did not run.
- Not run: check.sh, the self-tests, run_tests.py, macOS, libstdc++ 14, vlibc's ctest, B's 9,262-run comparison.
- s.cpp's proof was not finished: I stopped my p-v1 run after about 80 s, and its Viper was compared only. No process of mine is left. Counsel calls: 0. About 23 minutes used.

