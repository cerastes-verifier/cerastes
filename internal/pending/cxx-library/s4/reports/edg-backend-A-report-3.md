# edg-backend-A, instance 2: G1 and counsel's B1 repaired; on Linux every framework line is refused. Self-test 6215 (+7)
B1 reproduced before the repair: edg-backend-A/clang-fwtbb (clang++-21 -Xclang -internal-iframework, tbb.framework/Headers/tbb.h)
on audit-C2/p/pstl.cpp: "verified ... libstdc++ 16", status 0 (real run); the wrapper's builds exit 1 at -O0 and -O2. After: status 2.
Diff (src/driver): `choose_by_compiler` takes `macos` (verify_main.cpp: true under __APPLE__). False: a " (framework directory)"
line is refused wherever it stands: "searches the framework directory <line> (or a directory of that name), which is left out
of the comparison only on macOS". True: left out only behind the last C directory, absolute, naming nothing. The comment says
why; cxx_library.h lost the sentence about the self-test and <cerastes.h>. selftest.cpp: macOS rows pass true, +2 rows false.
No existing row or `expect:` line changed. Not committed.
Runs: build no warnings; --selftest 6215 passed; format.sh --check 192 conform; F1 (5), F2 (3), G1 (2), B1 (1) all status 2;
g++-16, g++, clang++-21, --stdlib=libstdc++, --stdlib=libc++ verified (16, 15, 16, 16, 21);
scripts/test_compiler_option.py 23 tests OK (its files were updated by another agent at 20:19 for the new behaviour).
By reading, macOS only (untried): a REAL framework directory added behind the last C directory is still left out there.
No counsel calls of mine. Logs: s4/edg-backend-A/{build-6,selftest-6,compiler-option-6,all-*}.log, runs.txt.
