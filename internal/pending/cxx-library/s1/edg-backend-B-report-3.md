# edg-backend-B (instance 3), report 3
**OUTCOME: F1, F2, F3 and N1 are closed; written into vlibc and W, nothing committed; freeze S/frozen/p-v2b/. W's check is RED until you settle 1 to 3 below. Still verifying wrong: vc_cerastes_h.cpp (2127's) and nt.cpp (F7).**
Use p-v2b, not p-v2: under p-v2 a program that #undefs both __THROW and __GLIBC__ verifies r == 2 where the binaries give 1 (my gate; closed). Agents were running p-v2: tell them.
S = build/cxx-library/s1 in W; I = S/edg-backend-B/i3; V = /home/matt/Documents/cerastes/vlibc-cstdlib.

## Decisions for you
1. New EDG warning #541 ("allowing all exceptions is incompatible...") when a program redeclares a library function without noexcept in C++. EDG says the same with the platform header alone; vlibc hid it. 11 tests fail on it (10 in tests/vlibc, plus memory/negative/lit_reject_defarg_byte_range.cpp), one a `verified` test (exit_redeclared_after.c as C++). Fix, not mine (src/driver): add `541` to `--diag_suppress=...` in verify_main.cpp (line 633 at HEAD). Tried in scratch: those tests pass. I recommend it; neither freeze has it.
2. Question 2145 flips expectations (invariant 1): vlibc_cxx_overload.cpp (verified -> annotation_reserved_library @L8); negative/vlibc_cxx_overload_precondition.cpp (precondition @L17 -> the same @L8); negative/string_reject_user_restrict_vlibc_twin.c (that error @L10 beside its @L16). Record 0050 item 8 and doc verifying.adoc ~405-413 (a C++-linkage vlibc_ function is "ordinary") are now false.
3. W's tests/vlibc/trusted_contracts.txt changed (6 lines, NULL -> nullptr): commit it with the third_party/vlibc pin move. Until then test_the_pinned_vlibc_matches_the_committed_list and check.sh fail.

## Built
- vlibc (V: stdlib.h, string.h, test/CMakeLists.txt, CLAUDE.md; cstdlib unchanged): I/vlibc.diff, I/vlibc-commit-message.txt. No tagged declaration changes line.
- W: scripts/vlibc_contracts.py, test_vlibc_contracts.py, check_vlibc_headers.sh (541 suppressed only for an older pin); src/backend/encode.cpp: new check_vlibc_own_declarations and its one call (check_reserved_library itself unchanged).
- Deviations, F1: the operand names the declaration's parameters, `(labs)(__j)`, not literals (`nullptr` drew warning #1622). The macro is on under `__CERASTES__ || __THROW || __GLIBC__`, not in all C++: g++ and clang answer true for a builtin's call, so clang rejects it where the platform declares no noexcept (simulated; macOS itself not run).
- F2: `vlibc_` names only (the list, plus what vlibc declares: realloc, aligned_alloc, the sized frees). `__vlibc_` helpers are not refused: a call of one in code is refused already (I/helper), and two tests pin a program overload. Members and block-local names pass.
- F5: refused beside the forwarder, and for C standard header names always (fixtures use x.h).

## Proved
- Audit's 59 files, three rows: ty10, ty10s, ty10v, ty10h and pop_null* refuted, f2 refused; libc++ row verdicts match the libc++ binaries except vc_cerastes_h (I/audit/sum-p2b.txt, bin.txt).
- Types: platform first, <vlibc/...>, early noexcept declaration, extern "C++", <cmath> first: front end = g++ 15/16 = clang 21 over both libraries. An earlier declaration WITHOUT noexcept is an error in all of them (I/types).
- Own names: 50 programs (I/f2), as intended but the two `__vlibc_` ones (see F2).
- vlibc build and ctest 136/136 under gcc, clang libc++, clang libstdc++; new checks fail on the old headers; header check 33 clean; script tests 206 OK (1 skip).
- No prover, p-v1 against p-v2, 9262 runs: status changes only in the two overload tests of item 2. Also: messages and Viper now name `__dest` where they said `arg1` (no golden moved), and #541.
- tests/vlibc with prover, p-v2: 735 passed, 13 failed = item 2's 3 and item 1's 10. p-v2b: same audit verdicts, 32 of 33 sampled tests pass (the other is a flip); the whole directory not rerun.
- Audit-like pass: `__nonnull` is covered (a zero-length range on null is refused); no default argument or linkage change; a program's own `__vlibc_noexcept_as` is overridden.

## Not run, and others' work
- check.sh, whole run_tests.py, macOS, shim_fingerprint.py, vlibc's sanitizers, libstdc++ 14.
- test-mutator: tests for 2144 (ty10, pop_null, the #undef programs in I/undef), 2145 (I/f2), N1; F5 in shim_fingerprint.py.
- Counsel 0 calls. No process of mine is left. One command of mine with `rm -rf $d` was refused by the safety check; I did without any removal. I holds 2.7 GB of scratch builds you may delete.
