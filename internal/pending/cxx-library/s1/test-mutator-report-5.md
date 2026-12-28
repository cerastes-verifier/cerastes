# test-mutator (fourth instance), report 5
**A WRONG PROGRAM VERIFIES ON p-v3, new with part P (frozen/c1 refutes it): `<cstdlib>`, `#undef __THROW`, `#undef __GLIBC__`, `<vlibc/stdlib.h>`; `enum { K = sizeof(pick(&std::labs)) }` over a noexcept/plain pair; `r == 1` is `verified` (libc++, libstdc++), g++ 15 and 16 binaries give 2 (clang 21 gives 1). `<cstring>` + `<vlibc/string.h>` + `std::strlen` does the same.**
S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1; T = S/test-mutator/v4. Programs: T/undef/gxx.cpp, gxxs.cpp. Cause: the gate `__CERASTES__ || __THROW || __GLIBC__` is on for cerastes and off for that g++ build, which then drops noexcept. It takes two reserved names undefined.
**So the check is RED on the final vlibc** (scripts/shim_fingerprint.py, p-v3: 1003 forms, 5677 runs, 68 differences "front end 2, g++ 1" in those two forms, 0 stale). I did not allow them: your call. Either vlibc's gate changes (not one that the program can switch off; not tried), or it is stated and gets one `Allowed("type", ...)` entry bound to `#undef __THROW #undef __GLIBC__ <vlibc/`, detail `^front end 2, g\+\+ 1$`.

## Check (scripts/shim_fingerprint.py)
- New: comparison "type" (`&f` of all 17 at global scope and in std; C `_Generic`); take forms (NULL, and every public macro of the two headers, push/pop); `_STDLIB_H_`/`_STRING_H_` on Linux; `#undef __THROW/__GLIBC__` forms; lists the shim directory, refuses an unknown header or declared function; one line per row naming the compilers; `_Exit` entry bound to forms, rows and name.
- Red as asked on p-v1 and the pin (noexcept names, NULL); red on p-v2 on the gate fault.
- ALLOWED changes: libstdc++ overload/type leaks under `_STDLIB_H`/`_STRING_H` gone. Two new entries, both fail closed, for you to see: the front end REFUSES the shim's declaration ("abort"/"memcpy" undefined) in C++ where the program defines the platform's guard; libc++ `<cmath> #undef __THROW <cstdlib>` compiles for no reader.
## Tests and self-test (all on p-v3)
- 44 part P files through run_tests: 106 passed, 0 failed, native-ok clang 24, GCC 22.
- New in tests/vlibc: cstdlib_noexcept_{libstdcxx,libcxx}, cstdlib_noexcept_macros_taken_libstdcxx, cstdlib_null_taken_libstdcxx, stdlib_null_taken_libstdcxx, cstdlib_freestanding_libstdcxx (route2), stdlib_freestanding_libstdcxx (freestanding_shim), stdlib_other_guard_libstdcxx (N1), each with its `_wrong` twin(s) in negative/.
- Faulty drivers, runs failing of 53: no noexcept 7, `__need_NULL` 4, macOS guard on Linux 2, part without the platform header 4, forwarder without `_STDLIB_H` 4, gate without `__CERASTES__` 2. T/kill.log, kill2.log, build2.py.
- test_shim_fingerprint 44 OK (faulty shims included); script mutants 37/37 killed by the toolchain-free classes. test_check_parts 75 OK with the DEFAULT_COMMANDS line; test_run_tests WiringCheckTests 10 OK; --check-headers and check_paths OK.
## Not written, or for you
- F2: no test (2145 to session 2). #541: no new test (exit_redeclared_after.c as C++ covers it).
- ty9 cannot be a `verified` test: the front end now accepts `&std::labs` as a noexcept pointer (was #144), and cerastes then refuses `unsupported_expression` (a library routine as a value, M8). No test kept (copies in T/).
- Record 0083 item 4 (d) still says `defined(_STRING_H) || defined(_STRING_H_)`; the headers take the `_H_` name on macOS only.
- The check and FaultyShimTests read the build's vlibc: red until third_party/vlibc moves (with trusted_contracts.txt).
- Not run: check.sh, run_selftests.py whole, whole run_tests.py, macOS, g++ 14. The load was 40 at the end (other sessions).
Counsel: 0 calls. No process of mine is left. Nothing committed.
