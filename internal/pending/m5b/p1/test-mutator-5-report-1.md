# test-mutator-5 report 1: Commit 4 (Part L), the tests' and the lists' side (21:06Z)

## Outcome
Done. tests/vlibc: 666 passed, 0 failed (native-ok clang 108, gcc 108); the 7 callers added after that run: 14 passed (both modes); the new long test: 1 passed.
Patch (against the merge result, paths from C): /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/test-mutator-5/commit4-tests.diff [R: applied to a copy, reproduces C]
Separate, NOT applied, for question 1613: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/test-mutator-5/proposal-three-more.diff

## Finding: frozen/c4 does not hold the new vlibc [R]
`strings frozen/c4/cerastes` and c4-wt/build/cmake/src/driver/tool_paths.h: vlibc is W/third_party/vlibc, commit 3e4d20f (the old pin); c4-wt/build/env.sh says the same.
Cause: tools/mkwt-c4.sh copies W's CMakeCache, CERASTES_VLIBC_DIR included. What was read from frozen/c4 about vlibc's contracts is about the old ones (names list too).
I built /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/test-mutator-5/bin/{cerastes,cerastes-fe,cerastes-vir-selftest} with CERASTES_VLIBC_DIR=c4-wt/third_party/vlibc (3d992b4; /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/test-mutator-5/build.sh) and ran through /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/test-mutator-5/runner.py with /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/test-mutator-5/env.sh. C was not rebuilt. Audit T's runs use these binaries too (seen in ps): keep them until it is done.

## STOP item: three tests outside 1029 change their outcome (asked: 1613) [R]
Old binary / new binary:
- tests/memory/compiler_knows_near.cpp: verified / rejected annotation_reserved_library @ L7, L8
- tests/memory/negative/compiler_knows_near_wrong.cpp: error check @ L24 / rejected annotation_reserved_library @ L6, L7
- tests/memory/negative/compiler_knows_abs.c: rejected unsupported_declaration @ L13 / rejected annotation_reserved_library @ L13 (define it), L14 (give it ensures)
vlibc's list speaks first and the compiler-knows report is not added, as planned; but it is two reports, not one, when the definition has a contract.
Consequence for users (fail closed): a C++ program's own global `int abs(int)` with a contract is refused now.
The proposal keeps all three expect lines: `abs` -> `ffs` in the two near tests (g++ and clang++ run near.cpp to exit 0); `abs` -> `long imaxabs(long)` in compiler_knows_abs.c, comment lines 4 to 7 rewritten, because only gcc's C binary takes imaxabs as built-in (exit 1; clang and both C++ compilers exit 0; the original `abs` exits 1 under gcc and clang).
The other choice is new expect lines as listed above; then nothing pins that the compiler-knows table still refuses a C `abs`-like name beyond isalpha, toupper, realloc.

## The patch
- trusted_contracts.txt: +12 lines, 0 changed; equal to the note's twelve; `vlibc_contracts.py check` green (and red against the old file).
- 1029: abs_user_contract.cpp -> ffs_user_contract.cpp, negative/abs_user_contract_post.cpp -> negative/ffs_user_contract_post.cpp: `ffs` of <strings.h>, glibc declares it const; a user-written const on the same declaration is refused unsupported_attribute (probe), so the positive rests on the skip by position. Expect line L16 unchanged.
- 1029: string_cxx_reject_overload_strlen.cpp: + L124, L130; its Pins text now says five contracts, not three.
- internal/notes/README.md: both lines kept.
- Audit T S1: negative/abs_call_{labs,llabs,vlibc_abs,vlibc_labs,vlibc_llabs}_lowest.c, negative/string_strncpy_vlibc_short_dest.c, negative/string_strncmp_vlibc_unterminated.c.
- Audit T S2: tests/long/vlibc/negative/string_strncmp_body_one.c (timeout 600, c23; 65 s through the runner). Long and not ordinary: the source-file form took 67 s at load 14 to 25, 3.5 times that is 235 s, and the user form 45 s (114 s under the auditor's load). The source form cannot be long: the fixture option reads tests/vlibc/negative only. It is a COPY of the header's ensures: it does not notice a change of the header's text (trusted_contracts.txt does).

## Other checks
- test_vlibc_contracts.py with CERASTES_VLIBC_INCLUDE_DIR=C's vlibc (the knob is that one, not CERASTES_VLIBC_SRC): 190 tests OK. --check-headers: 14417 ok. check_paths.py: ok.
- Beyond the briefing: 62 files outside tests/vlibc that include a string header: 211 passes, 0 failed.
- No test failed for a moved path or line.
- First tests/vlibc run (6 jobs, MEM_ONE=24G): killed for memory, exit 137 (kernel OOM in my scope at 18.3 GB; the 24 GB slice is shared and was at its peak). Repeated with 4 jobs, MEM_ONE=16G: passed.

## Not run
check.sh, the docs build, the other self-test suites, check_vlibc_headers.sh, run_contracts.py, the tests/long files that include a string header (13), edg-smoke, macOS.
[I] test_vlibc_contracts.py's default (the vlibc clone's working tree, main) stays red until vlibc main is fast-forwarded.
For the pages (yours): verifying.adoc near L2032 names `abs` among what a compiler knows; `abs` is now refused by vlibc's list first.
counsel: 0 calls.
