# Audit W2b (Opus): include_next, exception specification, five wide functions, directory check, W1's fixes; snapshot dd1c0e93b8 (frozen/w2)

**Verdict: NOT APPROVED as it stands: one blocking finding.** It is older than the session (the base verifies the program too), but it makes the sentence of 0011 (2) false on which that rule leaves a case open. The rules as filed are built right: I found no way past `#include_next`, the redeclaration rule, the five names or the directory check.

B = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s2/audit-w2-scratch/b : programs `B/p` (`old2` holds the y and x series), comparisons `B/t`; `B/acc.sh` (all gates, no prover), `B/ver.sh` (whole run), `B/nat.sh` (g++-16, g++ 15, clang++-21).

## Blocking
1. **The operand of a `noexcept(E)` specifier is judged by almost no reader, and its value is part of a function's type** (unsound, older).
   0011 (2), "Not refused" (internal/decisions/0011-verify-driver.md): "No such program verifies today, in code or in a constant expression: a call in the operand is refused ...". That holds in code, enumerators, bounds, `case`, `static_assert` and default arguments (tried, all refused), not in a specifier:
   ```cpp
   #include "nx.h"   // pick(int(*)(const char*)) returns 1, pick(int(*)(const char*) noexcept) returns 2, both with contracts
   extern "C" int abs(int);
   int foo(const char*) noexcept(noexcept(abs(1)));
   int f(void) CERASTES_ENSURES(r, r == 5) { char a[1] = {5}; decltype(&foo) q = nullptr; return a[pick(q) - 1]; }
   ```
   `B/p/ub1.cpp`: **verified by w2 and w1**; its plain form (`old2/x1.cpp`) also by the base. g++-16, g++ 15 and clang++-21 all take the other overload; their sanitizers say "index 1 out of bounds for type 'char [1]'". No library header is needed. The same through a typedef (`ub2.cpp`, `strlen`, verified and out of bounds in all three).
   Accepted by every gate, not run through the prover: an alias, a parameter's type, `my::abs`, `isalpha`, `(*abs)(1)`, `(&abs)(1)` (`old2/y8, y11, y14, y17 to y19`).
   Cause: `names_library_function` (src/backend/encode.cpp, about 28031; called about 28393) asks whether a *system file* declares the callee; record 0020's `side_effect_not_evaluated` never reads this operand.
   **The same hole without a builtin,** each verified, each wrong for clang++-21 (2 claimed, g++ 2, clang 1):
   - `nr3.cpp`: `noexcept(__is_same(decltype(&exit), void(*)(int) noexcept))`; `nr4.cpp`: the same over the program's own `__attribute__((noreturn)) void ex(int);`. Clang keeps `noreturn` in the function type; g++ and the front end do not. In code `__is_same` and a pointer to such a function are refused.
   - `z3b.cpp`: `noexcept(std::source_location::current().column() > 40)`. This is W1 finding 4's class by another door, so half B's C7 must cover it or this fix must.
   Fix, narrow and closed: in a file of the program refuse a `noexcept(E)` specifier, wherever a function type is written (declaration, definition, typedef, alias, parameter, pointer), unless E is a literal (`true`, `false`, a number), also through a macro. A rule on calls alone leaves nr3, nr4 and z3b open. By grep one accepted test uses the form, with `noexcept(true)`. Needs must-fail tests for ub1, nr4, z3b, and the record's sentence corrected.

## Should fix
2. **Public glibc macros follow the build's `-O` and are not on the closed list** (unsound, older, C and C++; the class of W1's finding 3, whose sentence "No public macro followed `-O2`" is wrong).
   - `B/p/ct.c`: `#include <ctype.h>`, `#ifdef toupper`, `return a[1];` over `char a[1]`: verified; gcc-16 without `-O` returns 5, gcc-16 `-O2` returns 1 and clang-21 `-O2` returns 232 (reads behind the array).
   - `B/p/hn.c`, `hn.cpp`: `<netinet/in.h>`, `#ifdef htonl`: verified with 0 (`hn.c` by the base too); g++-16, gcc-16 and clang 21 return 1 at `-O2`.
   All public names found (245 headers, gcc-16/g++-16 with and without `-O2`): C and C++ `htonl htons ntohl ntohs`; C only `tolower toupper tolower_l toupper_l fwrite_unlocked gettext dgettext ngettext dngettext`; and behind `<libintl.h>` alone in C, `NULL` and the `LC_*` names (the cause, its include of `<locale.h>`, is stated in 0011). A token rule would refuse any use of `toupper`; refusing the names in `#if`, `#ifdef` and `defined` is enough for these programs. Not looked at: a use of the macro's expansion.
3. **0011 (2) says a function that only the program declares "has the program's type for every reader".** True for `noexcept` (12 builtins measured), false for `__attribute__((noreturn))` under clang (nr4). Correct the text with finding 1.

## Notes
4. The directory check passes when `/usr/include/c++/16` holds 15's files while the machine directory is 16's own: `sl.cpp` is accepted. No packaged state gives this.
5. `declared_in_system` reads `decl_position`, which a redeclaration by the program moves (edg-backend-B-state.md), so C6's refusal can be lost that way too. By reading only; the fix of finding 1 closes it.

## By the points
1. **`#include_next`: held.** Refused: `%:`, comments, splices, CRLF, `#if 0`, in C and C++, a header by quotes, by absolute path, by symbolic link; with `--keep-vpr` (no file written). A header through `-I` ends in a front-end error. `__has_include_next` is refused by an older rule. Lookalikes in a raw string and `#X` are accepted, rightly. By reading verify_main.cpp, no path reaches the prover without the late gate; under the hooks library_fixture, include_evidence and system_fixture a rule 2 program is still refused.
2. **Exception specification: held for redeclarations.** Refused, by this rule, an older one or the front end: typedef without `noexcept`, empty macro, `std::abs(long) noexcept`, user header beside and through `-I`, `extern "C"` in another namespace before and after the header, block scope, friend, every `nothrow` spelling, `operator new` and `delete`. Accepted, and all three compilers agree: `noexcept`, `throw()`, `noexcept(true)`, `__THROW`, `__typeof__(atoi)`, a `noexcept` typedef.
   *Types:* of 2,394 libc and libm functions the front end agrees with g++-16 on 2,392 (two could not be written; those with a `va_list` by `noexcept` alone); g++ 15 equals g++-16, and g++-16 equals itself at `-O2`. Clang agrees on every `noexcept` and differs only by `noreturn`: abort, exit, quick_exit, longjmp, siglongjmp, pthread_exit, err, errx.
3. **Five names: held.** Refused: direct, pasted, spliced, in a user header, through `-D`, as a variable's name. Accepted: in a comment, in C. 98 further expressions (`<string.h>`, `<bit>`, `<charconv>`, `<functional>`, `<ranges>`, `<cmath>`): g++-16 and clang agree on every type and `noexcept`.
4. **Directory check: held.** Exit 3 with the row and the directory named: 16 gone, 15 gone with `--stdlib=libstdc++-15`, libc++ gone, a first directory with `cstddef` alone. 15's headers at both of 16's paths end in the internal error; an empty machine directory in a front-end error. A C program still runs.
5. **Mode names: held.** `__valid_range`, `__check_singular` and `__can_advance` are refused in a constant, in code by the older refusal of compile-time calls; `__valid_range` inside `noexcept(...)` by the new name. `__valid_range_aux` was not tried.

Also reproduced: self-test 1683 passed; the implementer's p3, f1, f2, f4 as he reports; W1's oob, w1, w2, w3, w6, w8, as1 now refused, w4 and w5 still accepted (stated). No inhale, assume or axiom in the source diff that I read (src/backend and src/driver). False refusals: none found without a stated reason, in a few ordinary programs only.
**Not determined:** run_tests.py and the flips; macOS; `--stdlib=libc++` for findings 1 and 2; run-time values of `<functional>` and `<ranges>` call wrappers; C function types, gcc against clang; whether an accepted test other than by grep uses `noexcept(E)`.
