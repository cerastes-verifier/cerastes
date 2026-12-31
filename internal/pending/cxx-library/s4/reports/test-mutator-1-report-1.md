# test-mutator-1: the tests of `--compiler=<program>` (Part C)
Outcome: done. On S/frozen/c2only everything passes; the one later change (`gxx_framework` refused on Linux, 0083 item 3 (b)) fails there as it must and was NOT run on a build that has it. No accepted answer found that should be refused. Driver self-test checks added by me: 0. No counsel call.

## Commit C, my files
scripts/run_tests.py, scripts/test_run_tests.py, scripts/run_selftests.py (one SUITES line), scripts/test_compiler_option.py (new),
scripts/testdata/compiler_fixture/ (new: _answer.py, the executables, mode 755, and norow/, sysroot/), tests/README.md,
tests/scalar/compiler_gxx_library.cpp, tests/scalar/compiler_clangxx_library.cpp,
tests/scalar/negative/{compiler_gxx_library_wrong,compiler_clangxx_library_wrong,compiler_sysroot_refused,compiler_debug_refused}.cpp
(edg-backend-A's: src/driver/{CMakeLists.txt,compiler_query.cpp,compiler_query.h,cxx_library.cpp,cxx_library.h,selftest.cpp,verify_main.cpp}.)

## How the harness treats such a test
- `// verify-options: --compiler=<name>`: a fixture by name, listed in COMPILER_FIXTURE_LIBRARIES; parsed to its absolute path, so regen_vpr, mutate and rejections pass it unchanged.
- Tied to the library the fixture answers: c++20 only, skipped by name where the table has no such row, native-ok with that library, never in the second pass (a selection of only such tests ends "selects no test", status 2).
- New outcome, for the orchestrator to accept: `// expect: driver-refused <substring>` (status 2, no stdout, one `cerastes: error:` line). `rejected` could not say it (it needs a front-end diagnostic).
  VERIFY_KINDS is pinned by test_the_categories_are_pinned, so it is unchanged; the new kind is in DRIVER_RUN_KINDS beside it. S/tools/scan.py therefore passes these tests by.

## Ran
- c2only: the six --compiler= tests 14/14 (native-ok clang 2, GCC 1); second pass: all six skipped by name; test_compiler_option 23 tests OK before the two later changes; harness classes 122 OK.
- Pooled suite (final file) on c2only: 23 tests, 115 cases, 58 s; before: 23 tests, 115 cases, 152 s here (202 s yours). Same labels but one: gxx_framework moved from accepted to refused, and is the one failure there.
- test_run_tests without run_selftests' ALONE and SPLIT classes: 1485 tests, 3 failures, all TwoReadingsHeaderTests naming Part B's new CERASTES_BUILD* macros (not listed yet at that moment).
- check-headers, check_paths, test_run_selftests, format-free files; regen_vpr + lint_viper on the four verified/error tests (clean); run_contracts --sweep on the two positives (1 same, clang one skipped by its tie).
- Mutants, c1 (45, test-mutator/mutants.py): all killed (one only after wrong_flood was added).
- Mutants, c2only repairs (19, mutants2.py): 18 killed by the suite; `the C directory of this cerastes does not exist` removed survives it (compiled-in list, no fixture can reach it) and the driver's --selftest kills it.

## Not run
- The final suite on a build with the Linux framework refusal (yours, on the landing tree).
- test_run_tests' ALONE/SPLIT classes, run_selftests, check.sh, mutate.py on the new tests, macOS.

## Left
S/test-mutator/wt (a registered git worktree, its src/driver = c2-wt's) and S/frozen/test-mutator-base: mine, remove with the session's cleanup. Mutant binaries removed. No process of mine is left.
