# edg-backend-B, briefing 4 (a fourth, fresh instance): the exception specification, the simple way

Read: S/briefings/common.md (S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1); S/auditor-report-p2.md (findings 1 to 4 and 7 are yours; programs: S/audit-p2/src); S/edg-backend-B-report-3.md (what stands, its proofs and tools);
record 0083 item 4 (c) to (e) in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/. Keep every command's output short (tail, head): your context is what limits you.
**You own:** the vlibc worktree V = /home/matt/Documents/cerastes/vlibc-cstdlib and scripts/vlibc_contracts.py, test_vlibc_contracts.py in W.
**Why:** the declarations now say `noexcept(noexcept((labs)(__j)))`. The operand names the function, so a program whose platform header was skipped (its guard defined by the program) no longer compiles, and
the pinned self-test test_vlibcs_contracts_hold_when_the_platforms_header_is_skipped_in_cpp flips from verified to refused. It must not. Checked by me: glibc declares all 17 functions
noexcept (2.43 by static assertions with g++ and clang, 2.39 by reading its headers); the macOS SDK declares none.
**Build:** the helper macro takes no argument: `noexcept` in C++ where the platform is glibc, empty otherwise. No operand, no parameter names in it. Its gate: the same for cerastes and for every other
compiler (so not `__CERASTES__`), and as hard to switch off for a program as you can make it; choose between __GLIBC__ (features.h defines it when the platform's header is read) and others, and say
what a program that defines or undefines the name gets, in cerastes, g++ and clang. In the self-test's program (the platform's header skipped) the contracts must hold as on S/frozen/c1.
Finding 3 (v5): a program's own macro of the helper's name must come out of the header as it went in, if vlibc_contracts.py's rules and the pragma list allow a way; else leave it (it will be stated).
Finding 4 (r2): a program's own `extern "C" long labs(long);` after <cmath> and before <cstdlib> should compile again where g++ and clang compile it: see what the plain form gives.
Finding 7: vlibc_contracts.py refuses a declaration of a standard function in a shim header without the contract's tag, and any beside the known group: cheap, if you can.
The nullptr contracts, (d), N1 and the forwarder stay as they are. No tagged declaration moves to another line.
**Prove, in this order:** the self-test above and its neighbours (scripts/test_run_tests.py: the classes that name vlibc); the audit's ty.cpp, tyv.cpp, ty10*, pop_null*, v4, v5, v7, r1, r2, ns4, ns5 with
the binaries' answers; W/scripts/shim_fingerprint.py --all --vlibc V (test-mutator's; it compares types over every row; say what is red, do not edit it); vlibc's build and ctest three times; test_vlibc_contracts.py;
check_vlibc_headers.sh; tests/vlibc through run_tests.py with the prover (3 runs at a time).
**Freeze** S/frozen/p-v4/ and S/frozen/final2/ exactly as S/frozen/p-v3/ and S/frozen/final/ were made (their READMEs), with the new vlibc; READMEs last.
Update S/edg-backend-B/i3/vlibc-commit-message.txt (its third paragraph) into S/edg-backend-B/vlibc-commit-message-final.txt.
**Your share:** 6 front-end workers, 3 runs with the prover. Report S/edg-backend-B-report-4.md, at most 35 lines, the hand-back the same; you commit nothing.
