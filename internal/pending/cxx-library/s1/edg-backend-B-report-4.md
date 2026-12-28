# edg-backend-B (instance 4), report 4
**OUTCOME: built. The pinned skipped-header self-test verifies again; v4 is closed. Two choices differ from the briefing (1, 2). v7/v7b (`__need_NULL`) and r1/ns4/ns5 (a program's redeclaration without noexcept) still verify wrong, as before. Nothing committed; S/frozen/p-v4 and final2 ready.**
W = cxx-library worktree, S = W/build/cxx-library/s1, I = S/edg-backend-B/i4, V = /home/matt/Documents/cerastes/vlibc-cstdlib.
## Deviations
1. Gate `__gnu_linux__`, not `__GLIBC__`: cerastes accepts `#undef __GLIBC__` (v4 would stay wrong), refuses #undef/-U of `__gnu_linux__`; `__has_include` is refused in shim headers (question 642). Cost: clang on musl (not supported by vlibc) no longer compiles; on macOS a program's `#define __gnu_linux__` would switch it on (not run).
2. The headers also save, #undef and restore `noexcept`: with the plain form, `#define noexcept` between `<cstdlib>` and `<vlibc/stdlib.h>` verified r==1 while g++ gave 2.
## Findings
- 3: done (push_macro/pop_macro). 7: done (beside the forwarder only the four vlibc_ functions stand untagged).
- 4 (r2): NOT fixed: #536 (at vlibc/stdlib.h on libstdc++ rows, where c1 and p-v1 accepted it). Fails closed.
## Proved (final headers)
- The pinned test OK; the 11 classes of test_run_tests.py that name vlibc most: 220 OK on the final freeze. tests/vlibc on final2, 3 runs: 780 passed, 0 failed.
- Audit programs: ty10*, pop_null*, v5 refuted as their binaries say; v4 verified, all 4 binaries 1; v4 plus `#undef __gnu_linux__` refused; ty/tyv/ty.c only their sentinel errors; late `#define noexcept`/`noexcept(x)`/`true 0` verified = binaries. ns5 and r1 verify while g++ (r1 on libc++: clang too) disagrees, ns4 too: older (finding 5). (I/audit, I/audit/bin-final.txt)
- vlibc build + ctest 136/136 x3; new checks fail on the older headers. check_vlibc_headers.sh: 33 clean. test_vlibc_contracts.py: 207 OK in final2; in W 206 + the pinned-list test (old pin, as in report 3).
- Self-test 1522 / 1613, vir 5938/1895 on p-v4 / final2. No tagged or contract line moved from HEAD. vlibc listing = W's trusted_contracts.txt.
## RED, not mine (test-mutator)
- shim_fingerprint.py --all --vlibc V: 421 differences in 14 groups, every one under a program-defined `_STDLIB_H`/`_STRING_H` (2130: the shim now declares there, type "front end 2"), and 2 stale PREDEFINED "reader front end" entries: the table needs them moved. (I/fp.log)
- test_shim_fingerprint.py: 38 of 44 pass; 6 mutants edit text that is gone: KEEPS_NOEXCEPT = `#define __vlibc_noexcept_as noexcept`, DROPS = `#define __vlibc_noexcept_as`, "labs alone" without the operand, GATE mutant -> e.g. `defined(__GLIBC__)` with `<cmath> #undef __GLIBC__ <cstdlib>`. (I/tsf.log)
## For the orchestrator
- Record 0083 item 4 (e) must say: plain noexcept, `__gnu_linux__`, noexcept saved; finding 4 and v7 to be stated.
- Commit message: S/edg-backend-B/vlibc-commit-message-final.txt. Files: V (stdlib.h, string.h, CLAUDE.md, test/CMakeLists.txt; cstdlib unchanged), W/scripts/vlibc_contracts.py, test_vlibc_contracts.py.
- Not run: check.sh, whole test_run_tests.py, macOS, vlibc sanitizers. Counsel 0 calls.
- One `rm $t/$d` of mine was refused by the safety check; I moved the directories aside instead. I/aside (2.8 GB, links into W/third_party) and I/vlibc-build may be deleted.
- Not mine, left alone: 4 `--cerastes_preprocess` processes in cerastes-cxxlib.slice, 3 h old at 05:46, deleted /tmp cwd.
