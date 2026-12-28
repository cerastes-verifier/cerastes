# edg-backend-A, briefing 2: part T, the table of installed libraries and --stdlib=

You are a fresh instance: edg-backend-A's report 1 (S/edg-backend-A-report-1.md) and its tools (S/edg-backend-A/) are yours to use.
Read: S/briefings/common.md; record /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/0083-the-cxx-library-that-the-build-links.md items 1 and 2 (they win over the
plan); the plan's section 3 "Commit 1, part T" and section 4; record 0011 items 2 and 3; 0053 item 1 for the CI profiles.
**You own:** scripts/bootstrap.sh (section 6), scripts/cerastes-fe.sh, scripts/cpfe.sh, scripts/ci-linux.sh, scripts/ci_toolchains.toml,
src/driver/CMakeLists.txt, src/driver/tool_paths.h.in, src/driver/verify_main.cpp, src/driver/selftest.cpp. test-mutator owns scripts/*.py and tests/
and works beside you: agree on the interface below, do not edit his files.

**Build**
1. bootstrap.sh section 6 makes the table: one row a library found, from EDG's scrape tool as today (libc++ through the wrapper;
   libstdc++ as clang selects it; every other GCC installation that clang lists and that has headers, by --gcc-install-dir=), with name,
   major version (asked with -dM -E), the library's directories and the whole list. The default row is marked. **The default stays
   libc++ in this part, on every platform.** **A libstdc++ row only for a major that scripts/ci_toolchains.toml names (14, 15, 16 today;
   question 2133): another installation gets no row, and bootstrap says which and why.** libc++ keeps today's rule. A row whose scrape
   fails or whose tail is not the C list is a bootstrap error, not a dropped row. macOS: one row; nothing else of the macOS path changes.
2. The table reaches the driver through CMake and tool_paths.h (0011 item 3: never from the environment) and the harness through
   build/env.sh. **Interface (fixed; tell test-mutator at once if you must change it):** CERASTES_CXX_LIBRARIES holds the rows' option
   values, space-separated, the default first (example: "libc++ libstdc++ libstdc++-15 libstdc++-16"); CERASTES_CXX_LIBRARY_<ID>_INCLUDES
   holds a row's list, <ID> being the value in capitals with + as X and - as _ (LIBCXX, LIBSTDCXX, LIBSTDCXX_15). EDG_CLANG_INCL_SCRAPE keeps
   its meaning: the default row's list. "libstdc++" and "libstdc++-16" may be the same row.
3. cerastes verify --stdlib=<value>: item 2's rule and refusals (exit status 2, the message lists what is installed), the usage text,
   --version names the default and the rows. build_edg_command takes the row's list; everything that asks "is this a system directory"
   takes the same list. The hidden command --cerastes_print_edg_command <mode> takes the option too (part P's checks need it).
4. cerastes-fe.sh and cpfe.sh take --stdlib=<value> in the same words (the walker's goldens and test-mutator's second pass use it).
5. ci-linux.sh installs what the rows need and asserts the table (today it asserts libc++ and no libstdc++): say in your report which lines
   changed, because scripts/test_run_tests.py holds pinned copies (test-mutator's).
6. selftest.cpp: a row for each refusal, for the option with each installed row, and one that the list of system directories follows
   the row.

**Proof that nothing changes for a user:** with the default, the EDG command line is byte for byte the base's in both modes
(--cerastes_print_edg_command, W's driver against S/bin/base-v1). The whole regeneration is run by the orchestrator's order later.
Style: scripts/format.sh over what you touch, and record 0051's rules in CLAUDE.md.
**Stops:** a change needed in third_party/edg; a refusal that would change an existing test's outcome.
