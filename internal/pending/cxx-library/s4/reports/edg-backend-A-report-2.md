# edg-backend-A-2: repairs of Audit C (record 0083 item 3, 2163)

Outcome: F1 to F5 are repaired; every wrapper of the audit that verified before is refused with status 2, and every case of the "Held" list is still accepted. Driver self-test 6208 checks, all pass (base 6113: +95; report 1 had 6159). Build without warnings; format.sh --check clean. Not committed. Frozen: S/frozen/c2 (W's include/ and src/backend as they stood at the build).

Files: src/driver/{cxx_library.h,cxx_library.cpp,selftest.cpp} only (on top of report 1).

## Each finding, c1 -> c2 (S/edg-backend-A/audit2.sh; outputs in S/edg-backend-A/audit2/)
- F1 gxx-abi0: verified -> refused, "gives _GLIBCXX_USE_CXX11_ABI the value `0`"
- F1 gxx-debug, clang-cfg-debug, clang-cfg-include, CCC_OVERRIDE_OPTIONS: verified -> refused, "defines _GLIBCXX_DEBUG: the compiler's own configuration sets this switch of the library, and cerastes verifies the library without it"
- F2 clang-cfg-fw (ok.cpp, dbg.cpp), CPLUS_INCLUDE_PATH="fw (framework directory)" under g++-16 and clang++-21: verified -> refused, "searches the framework directory ... before its last C directory"
- F3: no run (not reachable with a compiler here); self-test rows for both sides
- F4 fake/twice: verified -> refused, "defines _GLIBCXX_RELEASE twice"
- F5 fake/cr: verified -> refused (carriage return); "ccache g++-16": refused both times, now says to give g++-16; COLLECT_ lines are not quoted (self-test row)
- Accepted both times: g++-16 (libstdc++ 16), g++ (15), clang++-21 and with --stdlib=libstdc++ (16), --gcc-install-dir=.../15 and -nostdinc++ with 15's -isystem (15), COMPILER_PATH (15), gxx-assert (16). clang++-21 --stdlib=libc++ and clang-cfg-libcxx are read as libc++: status 1 on ok.cpp, as before (its sizeof is libstdc++'s).

## The list of switches
`library_switches()` (cxx_library.cpp), one line a name: item 6's 4 for libstdc++, 7 for libc++. The self-test reads include/cerastes.h at run time and compares both ways: it parses the lines `CERASTES_BUILD_VALUE_(lib, NAME, value);` and `CERASTES_BUILD_UNSET_(lib, NAME);`, one a line, inside the two `define CERASTES_BUILT_WITH_*` macros. A name added to one side only fails the self-test (edg-backend-B's header and my table change together). switches.tsv was not there when I finished; no addition reached me.

## Choices the text does not spell out (all fail closed)
- A name the library always defines, and the answer does not: refused.
- A function-like definition of a switch counts as a definition; a switch defined twice is refused.
- A switch of the other library is not looked at.
- A carriage return: any line that ends in one, in either output.

Not run: run_tests.py, test_run_tests.py, the test-mutator's files, check.sh. No counsel call.
