# test-mutator (fourth instance), report 6: DONE on p-v4. The check is green (0 not allowed, 0 stale); no entry for item 4 (e).
S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1; nothing committed.
- The `#undef __THROW, __GLIBC__` case is closed: report 5's two programs verify r == 1 and their g++ 16 binaries give 1.
- shim_fingerprint.py over every row of p-v4's vlibc: 1115 forms, 6365 runs, 0 not allowed, 0 stale.
- ALLOWED: question 2130's leak entries are back per guard and row (now also the "type" ones, and `_Exit`/`std::` names under the two-guard libc++ forms); the two "front end refuses the declaration" entries are removed. The libc++ "no reader" entry for `<cmath> #undef __THROW <cstdlib>` stays.
- New forms: `__need_NULL`, `__need_size_t`, `<stddef.h> #undef _SIZE_T`, `#define __vlibc_noexcept_as noexcept(false)`, before each C header. None differs, so none is listed.
- Self-test: 43 OK on p-v4, faulty shims on the new macro lines included (gate the program can switch off; the program's helper taken; its name not given back); script mutants 35/35 killed.
- The 44 part P files through run_tests.py with the prover on p-v4: 106 passed, 0 failed, native-ok clang 24, GCC 22.
- WiringCheckTests 10 OK; --check-headers and check_paths OK. test_check_parts not rerun (75 OK earlier; I changed nothing it reads since).
- Not run: check.sh, run_selftests.py whole, whole run_tests.py, the faulty drivers on p-v4, macOS, g++ 14.
- Still: the check and the self-test read the build's vlibc, so they are red until third_party/vlibc moves (with trusted_contracts.txt).
Counsel: 0 calls. No process of mine is left.
