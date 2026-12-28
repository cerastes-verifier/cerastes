# edg-backend-B report 1 (part P)

**OUTCOME: UNSOUND, NEW: the record's exact forwarder (2131) lets a wrong program VERIFY. Part P needs a text decision before its commit; the rest is built and passes.**
`#define _LIBCPP_CSTDLIB` (libc++, the default) or `#define _GLIBCXX_CSTDLIB` (libstdc++), `#include <cstdlib>`, `#ifdef EXIT_FAILURE return 1 #else return 2`, ensures r == 1: the new driver says verified, the base says `error postcondition`, g++/clang binaries return 2. The guard empties the library's `<cstdlib>` for the compilers; the forwarder still includes `<stdlib.h>`. Under libc++ also through `<string>`, `<algorithm>`. Reserved names only. S/edg-backend-B/verdicts/hole_{cxx,std}.cpp.

**Q1, yours (rule text).** (a, recommended) wrap the forwarder's body: `#include_next <cstdlib>`, `#ifdef EXIT_FAILURE`, the ten lines as they are, `#endif`. Measured in scratch (S/edg-backend-B/vl-fix, run-fix.txt): no `_CSTDLIB` difference remains in any form or library. Then vlibc's `cstdlib`, FORWARDER_DIRECTIVES, record item 4 (a) and one vlibc check change. (b) state it beside 2130; but it is new, on the default library. The diff holds the record's text.
**Q2 (older, 2130 is wider than written).** Under a predefined `_STRING_H`, `_LIBCPP_STRING_H` or `_GLIBCXX_STDLIB_H` the shim's own redeclarations (abort, exit, malloc, free, abs, memcpy, strlen, strcmp, ...) exist for cerastes and no compiler, not only NULL/size_t. The same on the pinned vlibc, where more leaks (run-old.txt).
**Other, older, fails closed:** `extern "C" { #include <string.h> }` (also `<stdlib.h>`, `<cstring>`) is refused, #800 on `<cerastes.h>`'s templates (include/cerastes.h, not mine). One new spelling under libstdc++: `extern "C" { #include <cstdlib> }` was accepted and is now refused.

**Done, nothing committed.**
- vlibc worktree /home/matt/Documents/cerastes/vlibc-cstdlib (branch cstdlib-forwarder, 3d992b4). Diff: S/edg-backend-B/vlibc-cstdlib-forwarder.diff (new cstdlib, stdlib.h, string.h, test/CMakeLists.txt, CLAUDE.md). No line from 21 on moves in either header.
- W: scripts/vlibc_contracts.py (the forwarder by exact text; the `__need_` block by exact text), check_vlibc_headers.sh (forwarder, C++ over every row), test_vlibc_contracts.py (+7 tests).
**Deviations.** (1) The `__need_` block is *required* only where the shim holds `cstdlib`: unconditional would fail W's CMake configure on the pinned vlibc under the others' builds. (2) A `//` comment ending in a backslash is now refused in shim headers (it would hide a directive from the compiler and not from the reader). (3) vlibc's checks tell the overloads apart by `div`, since clang/libstdc++ warns on `abs(1L)`.

**Ran.**
- vlibc: gcc-16, clang-21 libc++, clang-21 libstdc++: build and ctest 136/136 each. Its new checks fail on the old headers, a plain forwarder, a guard-first forwarder and an unconditional undef.
- test_vlibc_contracts.py 197 OK (also with the new vlibc as CERASTES_VLIBC_INCLUDE_DIR before the new rows: 190 OK); 11 script mutants all caught; `check` passes on the new and the pinned vlibc; shellcheck clean.
- check_vlibc_headers.sh on W's part-T driver (vlibc path swapped): 33 compilations clean (new), 25 (pinned); an injected `#warning` fails 8; a failing driver command fails the script.
- Attack, C++ (attack.py): names and macros after ~113 include forms x 17 pre-definitions x libc++/libstdc++16/15 against g++/clang: 5,355 probes, 4,724 equal, 435 errors on both sides, 196 differ, all under the five guard pre-definitions above. C23 (attack_c.py): 1,860, 8 differ, all 2130. VLIBC_* and pass-through pre-definitions, `extern "C++"`, `.c` read as C++: equal.
- Without prover, old against new vlibc: libc++ 1,114 test-modes (tests/vlibc, C++ tests with includes, a sample of the C ones): only reject_guard_defined_before_stdlib.c (2120). libstdc++16, tests/vlibc, 422: that one and the four `<cstdlib>` tests, which now pass with the prover as their `expect:` lines say. The 56 source-fixture tests are identical (emitted Viper too) apart from paths.
- Prover (memrun, one at a time): `offsetof` behind `<string.h>` verified on the base, now `error postcondition`; `std::free` twice through `<cstdlib>` is `invalid-free`; unqualified `abs(x)` takes vlibc's `::abs(int)`; VLIBC_CSTDLIB gives `call_without_contract`.
- Not run: check.sh, run_tests.py, macOS, libstdc++ 14, clang 18/20/22, vlibc's sanitizer configs.

**Yours to do / tell others.**
- Sentences now false: doc verifying.adoc ~198 ("A vlibc header has the name of a C standard header": also C++ `cstdlib`) and ~206-208 (under libstdc++ `<cstdlib>` does not include `<stdlib.h>` itself and `<array>` includes neither: vlibc's `<cstdlib>` does it); tests/README.md `vlibc/` row likewise for `<array>`. installation.adoc ~303 (`std::malloc`) becomes true; record 0046 already says it. `<cmath>` alone still gives no contract (stated in 0083).
- Pin: third_party/vlibc needs a vlibc commit on vlibc's main; the scripts pass on old and new. trusted_contracts.txt unchanged.
- test-mutator (shim_fingerprint.py): expect gcc-only `::nullptr_t` after `<stddef.h>` (gcc against clang), `::_Exit` predeclared by EDG, and Q2's rows.
- Counsel: 0 calls. My processes: none left. Scratch 569 MB kept (drivers bin/cerastes-new-{libcxx,s16} need tree/).
