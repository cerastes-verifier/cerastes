# Audit P (Fable): vlibc's shim and its forwarder (saved by the orchestrator from the hand-back)

# soundness-auditor (Fable), Audit P: vlibc's shim and its forwarder `<cstdlib>` (record 0083 item 4)

**VERDICT: NOT SOUND as written. Three wrong programs verify on the frozen final driver (S/frozen/p-v1), and the base (S/frozen/c1, Commit 1 with the pinned vlibc) refutes each of them under `--stdlib=libstdc++`. So part P lets programs verify that the base refused, beyond the six `<cstdlib>` tests. Two are older on the default row and stated nowhere; one is new with the forwarder. The forwarder's two tests themselves held against every attack I made on them.**

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1; A = /tmp/claude-1000/s/036681104262/scratchpad/audit-p (programs in A/src).
- Verifier: `A/v.sh <file> <row>` = `env -C <dir> S/tools/memrun S/frozen/p-v1/cerastes verify --stdlib=<row> <file>`; `DRV=S/frozen/c1/cerastes` for the base.
- Builds: `A/b.sh <file>` = g++-16, g++-15, clang++-21, clang++-21 -stdlib=libc++, each `-std=c++20 -I S/frozen/p-v1/tree/include -I S/frozen/p-v1/vlibc/include`, then the binary's exit status.

## Findings

**F1, blocking, unsound: the shim's redeclarations take `noexcept` out of the functions' types.** No reserved name, no pragma. A/src/ty10.cpp:
```
#include <cstdlib>
#include <cerastes.h>
struct one { char c; }; struct two { char c[2]; };
one pick(long (*)(long) noexcept); two pick(long (*)(long));
enum { K = sizeof(pick(&std::labs)) };
int f() CERASTES_ENSURES(r, r == 2) { return K; }
int main() { return f(); }
```
- p-v1: `verified` under libstdc++, libstdc++-15 and the default libc++. All four binaries return 1.
- Base c1: libstdc++ `error postcondition` (right); default `verified` (older, in main). With `<cstring>` and `std::strlen` (ty10s.cpp) it is older in both rows.
- Cause, measured with the front ends only (rd0.cpp, rd1.cpp, rd2.cpp):
  - after `<cmath>` alone all agree (noexcept);
  - after a plain `extern "C" { long labs(long); }` g++ and the front end drop it, clang keeps it;
  - after a redeclaration with `noexcept(noexcept(labs(0L)))` all three keep it.
- By function (ty_cstdlib.cpp): labs, llabs, malloc, calloc, free and the eight string functions have lost it for cerastes; atoi, rand and realloc, which the shim does not redeclare, keep it.
- Consequences:
  - record item 4's property ("what g++ and clang see, plus the contracts") is false;
  - shim_fingerprint.py probes no type and is green;
  - with `<vlibc/stdlib.h>` written out, g++ answers 2 and clang 1 (ty10v.cpp), so the redeclaration is not neutral for g++ either;
  - a conforming program is refused: `long (*p)(long) noexcept = &std::labs;` gives #144 (ty9.cpp).
- In C nothing differs (`_Generic` over 11 functions, at2.c). The cerastes attributes change no type (at1.cpp).

**F2, blocking until closed or stated, unsound: the `vlibc_` functions exist for cerastes alone behind `<stdlib.h>` and `<cstdlib>`.** The names are not reserved. A/src/f2_vlibc_overload.cpp: `#include <cstdlib>`, `#include <cerastes.h>`, `int vlibc_abs(long) CERASTES_ENSURES(r, r == 7) { return 7; }`, `int f() CERASTES_ENSURES(r, r == 1) { return vlibc_abs(1); }`.
- p-v1: `verified` under libstdc++, libstdc++-15 and the default. All four binaries return 7.
- Base c1: libstdc++ `error postcondition`; default `verified` (older).
- Record item 10 and question 2127 state the macros of `<cerastes.h>` and vlibc's guards only. edg-backend-B's own attack masks the `::vlibc_` names (p2/undef.py, VMASK).
- Sibling that fails closed: a global `int vlibc_free = 3;` is refused with #147 (vg.cpp).

**F3, blocking, unsound, new with the forwarder (contrived: a pragma).** "The shim's own read is empty and only the contracts are new" is false: the read defines `NULL` again (`__need_NULL`). A/src/pop_null.cpp: `#pragma push_macro("NULL")`, `#include <cmath>`, `#pragma pop_macro("NULL")`, `#include <cstdlib>`, `#include <cerastes.h>`, then `#ifdef NULL return 1 #else return 2` under `CERASTES_ENSURES(r, r == 1)`.
- p-v1: `verified` under libstdc++ and libstdc++-15. g++ 16, g++ 15 and clang 21 over libstdc++ return 2.
- Base c1: libstdc++ `error postcondition`. With `<stdlib.h>` in place of `<cstdlib>` the base verifies too (pop_null_h.cpp: older).
- `#undef NULL` is refused (annotation_macro_changed); the pragma is not.
- No header under /usr/include changes `NULL`, so I found no route without the pragma.

**F4, should fix (rule text, session 2): `#include <vlibc/cstdlib>` gives the build nothing of vlibc and gives cerastes the shim.** With only `-I <vlibc>/include`, its `#include <stdlib.h>` finds the library's file. A/src/vc_cerastes_h.cpp (`#ifdef CERASTES_H` after that line): p-v1 `verified` in both rows; all four binaries return 2. Today this is 2127's class. But item 10's "Not refused: a line naming `<cerastes.h>` or a `<vlibc/...>` header" would keep it accepted: the exemption must not count `<vlibc/cstdlib>`.

**F5, should fix (your item 5): a third shim header passes both scripts.**
- A/vl3 is the frozen vlibc plus `stdio.h`, with `#include_next` inside its guard, the whole `<stdarg.h>` and no line of (d).
- `python3 -B scripts/vlibc_contracts.py check --include-dir A/vl3/include/vlibc --list tests/vlibc/trusted_contracts.txt` exits 0 (so does the control on the frozen copy).
- PLATFORM_READ knows two names and returns None for any other. No rule covers the place of `#include_next` or an include other than `<stddef.h>`.
- shim_fingerprint.py's headers are constants (CXX_C_HEADERS, C_HEADERS), with no listing of the directory: read from the code, not run.
- Fail closed would be: each script refuses a shim header it has no entry for.

**F6, should fix (invariant 2): no test under tests/ for the forwarder's second conjunct or for (d).** `grep -rl '_GLIBCXX_HOSTED\|_GLIBCXX_STDLIB_H\|_LIBCPP_STRING_H\|_LIBCPP_STDLIB_H' tests/vlibc` finds only a comment in cstdlib_libstdcxx.cpp. route2.cpp and freestanding_shim.cpp, which edg-backend-B2 asked to keep, are in scratch only. The self-tests' faulty shims test the scripts, not the driver.

**F7, should fix: the listed leftover `type_nullptr_t` is itself a real difference for a g++ build.** A/src/nt.cpp: `#include <stddef.h>`, `namespace app { struct nullptr_t { char a[100]; }; } using namespace app;`, `return sizeof(::nullptr_t);` under `r == 100`.
- p-v1 libstdc++: `verified`. g++ 16 and 15 return 8; clang 21 over libstdc++ returns 100.
- Not vlibc's doing: cerastes reads clang's `<stddef.h>` under a libstdc++ row. Older than P (Commit 1's rows).
- Not determined: whether a record states it. A grep of item 7 for stddef and nullptr_t finds nothing.

**Notes.**
- N1: on Linux, `#define _STDLIB_H_` (the macOS name) with `#define _GLIBCXX_STDLIB_H` gives the shim's part where nothing was read. g2.cpp, front ends only: cerastes has `NULL`, the three libstdc++ builds do not. This is 2130's class, but outside its words ("the platform's own guard") and outside the check's forms.
- N2: shim_fingerprint.py runs g++ on the row of its own major only, so the libstdc++-15 row is compared with clang alone and no line per row says so. Its probes cover 7 of the 17 redeclared functions (not labs, llabs, calloc, abort, memset, memcmp, strcmp, strcpy, strncmp, strncpy). The `_Exit` entry is bound to no form and no row.

## Attacks that failed (fail closed or equal)
- `#undef NULL` between two includes: refused.
- `#import <stdlib.h>` after `<cstdlib>`: #11, refused.
- `#define vlibc_abs my_abs` before the header: program_macro_in_system_file (C), annotation_reserved_library or #337 (C++).
- A program's own `cerastes_string(const char*)`: annotation_reserved_library.
- `__has_include(<vlibc/cstdlib>)`: refused.
- `std::abs(INT_MIN)` as a constant: `error precondition` in both rows.
- `__builtin_abs`, `__builtin_free`, `std::abs(long)`: call_without_contract.
- glibc 2.43 has no `__need_` form of `<stdlib.h>` or `<string.h>`, and no other file under /usr/include, clang's or gcc's directories defines one of the four guards.
- `#include_next <stdlib.h>` stands only in cstdlib:83, stdlib.h:30 and bits/std_abs.h:44 (libstdc++ 15 and 16).
- `noexcept(call)` is equal over 23 expressions and 6 include forms (ne_*.cpp).
- push/pop of `_GLIBCXX_CSTDLIB`, and the freestanding branch after an earlier `<cmath>`: reasoned equal from the texts, not run.

## Reproduced, and not
- Reproduced:
  - the README's five sha256 values, and the frozen vlibc include/ equals the worktree's;
  - route2, freestanding_shim and hole_std refuted, heap_double `invalid-free`, heap verified under libstdc++-15;
  - three of part P's tests as their `expect:` lines say (cstdlib_libstdcxx, cstdlib_library_guard_libstdcxx_wrong at L17, cstdlib_pass_macro_libstdcxx_wrong at L19);
  - `vlibc_contracts.py check` exits 0 on the frozen vlibc.
- Not run: shim_fingerprint.py (757 forms), the two script self-tests, check_vlibc_headers.sh, run_tests.py, libstdc++ 14, macOS, vlibc's ctest.

## Housekeeping
- Scratch is the harness scratchpad A, not S/audit-p: my role forbids writes in the repository tree. For the same reason there is no report file under S. Copy what you want to keep; a reboot may clear A.
- One slip: a `( cd /; sha256sum ... )` in a subshell, into no worktree.
- Counsel calls: 0. Agents: none. Prover runs at most 2 at a time through memrun. No process of mine is left; the three java processes now running are test-mutator's (S/test-mutator/x2140/mut).
- Machine clock: 03:26 to about 03:50 EST.
