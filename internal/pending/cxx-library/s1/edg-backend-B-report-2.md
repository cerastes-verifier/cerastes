# edg-backend-B2, report 2 (the forwarder's final text, and question 2141)

**OUTCOME: done, nothing committed. Forwarder line `#if defined(_GLIBCXX_CSTDLIB) && defined(_STDLIB_H)`, headers under 2141; drivers frozen in S/frozen/p-v1/. Both conditions of your 2141 word hold.**
S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1; P = S/edg-backend-B/p2.

**Unsound things found on the way (each confirmed with the prover, all closed in the final text):**
- The filed `&& _GLIBCXX_HOSTED` was refused for every `<cstdlib>` under libstdc++ (fail closed). Without any second test: P/prove/route2.cpp verified, binaries return 2.
- With the pinned vlibc under `--stdlib=libstdc++` (Commit 1, no part P): P/prove/freestanding_shim.cpp verified, binaries return 2 (question 2141). Refuted with the final headers.
- test-mutator: keep both as must-fail tests (libstdc++, linux).

**Change.**
- vlibc (/home/matt/Documents/cerastes/vlibc-cstdlib): one diff against 3d992b4, S/edg-backend-B/vlibc-cstdlib-forwarder-v2.diff; message S/edg-backend-B/vlibc-commit-message.txt. New `cstdlib`; stdlib.h and string.h as you worded; lines 21 on unmoved (the tests' line pins hold); 9 more check units; CLAUDE.md (with the `-ffreestanding` sentence: libstdc++ then reads no platform header and vlibc adds nothing).
- W: scripts/vlibc_contracts.py (forwarder and both `#if` lines by exact text; the `#if` is required beside the forwarder), test_vlibc_contracts.py, check_vlibc_headers.sh.

**Proved.**
- vlibc build and ctest, gcc 16, clang 21 libc++, clang 21 libstdc++: 136/136 each. Its new checks fail on the old headers and on the forwarder mutants (one mutant, without the `_GLIBCXX_CSTDLIB` conjunct, is equivalent).
- Scripts: 200 OK; `check` passes on the new and the pinned vlibc; shellcheck clean; check_vlibc_headers.sh 33 compilations clean.
- shim_fingerprint.py --vlibc (frozen copy): 757 forms, 4235 runs, 0 not allowed, 0 stale.
- Attacks on the final headers (names and macros against g++/clang; libc++, libstdc++ 16, 15, 14; pre-definitions singly and in pairs; C23): 12,384 + 6,552 + 9,672 rows. Left: programs that define `_STDLIB_H` or `_STRING_H` themselves (2130), `#include` inside `extern "C"` (older, refused), `::nullptr_t` under g++ only.
- `#undef` of the macros that <cstdlib>/<stdlib.h> test, singles and pairs, through the driver to the encoder (forwarder line, unguarded headers; 5,100 rows): differences only `::nullptr_t`, `::_Exit` (the front end predeclares it, without any include: older, EDG), 2141 (now closed) and `_STDLIB_H` defined by the program.
- Prover, frozen drivers: std::malloc/free verified and double free `invalid-free` under all four rows; `<string>` alone under libc++ likewise; hole_cxx, hole_std, the two-name hole, route2, freestanding_shim, offsetof/unreachable programs all refuted.
- No prover, old vlibc against final (predecessor's selection): his result exactly (libc++ 1056 same, 58 stderr; libstdc++16 4 `<cstdlib>` tests now reach the prover, reject_guard 2120, rest paths). Unguarded against guarded: Viper identical, only paths differ.
- Existing tests with the guarded headers: 95 vlibc-related self-tests OK (the glibc-guard one verifies). tests/vlibc: 738 passed, 10 failed: 5 line pins (my first headers moved lines; rerun: lines match, the path is my scratch copy's), 5 test-mutator drafts since rewritten (current ones verify). Not rerun whole after the line fix.

**Freeze.** S/frozen/p-v1/README: Commit 1 (076022acda) plus part P's scripts, vlibc copy inside; no 2129 code (W's src is mid-change). It replaces my earlier p-v1 and p-v1t.

**Verified-file rules.** A library file may not read a listed configuration macro in any form (`#if`, `#ifdef`, `defined`): only `_GLIBCXX_HOSTED` was one. The other lines of the forwarder and the two headers are accepted (verified under every row).

**Yours.**
- Record: item 4 (c) / 2130 is now "a program that defines the platform's own guard (`_STDLIB_H`, `_STRING_H`)": it sees the shim's declarations, size_t and NULL.
- shim_fingerprint.py and its self-test are test-mutator's; nothing changed there.
- Pages still false (report 1): verifying.adoc ~198 and ~206-208; tests/README.md `vlibc/` row.
- Pin: third_party/vlibc needs the vlibc commit on vlibc's main.

**Not run.** check.sh, the whole run_tests.py, macOS (under libstdc++ there the forwarder adds nothing; the SDK guard names are the repository's, not read from an SDK), g++ 14 (14 was compared with clang 21 over its headers, and through a driver with an added row), clang 18/20/22, vlibc's sanitizer configs.
Counsel calls: none. Share: 6 front-end workers and 2 prover runs; for a few minutes the comparison ran in the prover slots. No process of mine is left.
