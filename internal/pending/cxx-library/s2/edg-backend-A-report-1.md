# edg-backend-A, report 1: the driver's side of the switch

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library, S = W/build/cxx-library/s2, t = S/edg-backend-A/t. No commit. Counsel: none.

## Outcome: DONE. Items 1 to 4 are in W, the default is switched, W/build is rebuilt (bootstrap --build-only rc 0).
`cerastes --version`: libstdc++ (16, default), libc++ (21), libstdc++-15, libstdc++-16. Driver self-test 1660/1660.
Line endings: a C++ program with <string_view> "; built with libstdc++ 16)"; with --stdlib=libc++ "; built with libc++ 21)";
C++ without a library header and a C program: no such clause.

## Files
src/driver/{cxx_library.h,cxx_library.cpp,pipeline.h,pipeline.cpp,verify_main.cpp,selftest.cpp}; scripts/{bootstrap.sh,ci-linux.sh,
cpfe.sh,cerastes-fe.sh}.  ci_toolchains.toml: not touched by me (its change in W is test-mutator's).

## Self-test rows changed (old -> new)
1. "the list holds 223 names" (223U) -> "the list holds 227 names" (227U)
2. "the number of names of a group", front_end 20U -> 22U   (edg-backend-B's four names, 2137)
3. "the number of names of a group", compiler 35U -> 37U
4. `front().value == "libc++"`, "the default row is libc++ (decision 0083, part T)" -> `== by_platform` (libstdc++; macOS libc++),
   "the default row is libstdc++ on Linux and libc++ on macOS (decision 0083 item 2)"
New: test_cxx_library_rows (default per fixed table, back-end rows, built_with, -I refused and taken, the compiled table) and
two rows in test_pipeline (the line with the library; the library behind the note).  Rows 1 to 3 are not in my briefing's list
(B's briefing names the count).  No other row failed.

## What ran
- W before the switch and scratch with it: self-test 1660/1660; format.sh --check 183 conform; shellcheck on the four scripts.
- -I: refused (rc 2, row named) for c++/15, c++/16/bits, libc++'s v1 (also via /usr/include/c++/v1, also in a .c file);
  taken for /usr/include, /usr/include/c++, /usr/include/c++x.
- Bootstrap's new stop, section 6a alone with a FAKE clang++-21: no GCC; selected 16 without headers (names libstdc++-16-dev);
  selected 13 without headers; a toolchains file that measures only 15: each rc 1 with its text.
- tomllib stop with a fake python3: rc 1 with the text.  The ci-linux row assert on five values: fails where it must.
- tests/edg-smoke under libstdc++ 16 and 15 (cpfe.sh four files; cerastes-fe libcxx_headers_cerastes_fe.cpp): as under libc++.
  The libcxx_* files now read libstdc++ by default; libc++ for them comes from the second pass alone.

## Not run
macOS; a real host without libstdc++; libstdc++ 14; CI and its profiles; run_tests.py, test_run_tests.py, check.sh;
ci-linux.sh as a whole (only the row assert, lifted); mutation of the new self-test rows.

## For the orchestrator
- CI risk, unverified: if a runner image has a newer GCC without its libstdc++-dev than the profile's gcc_major, clang selects
  it and bootstrap now stops (ci-linux.sh installs libstdc++-$GCC_MAJOR-dev only).
- Linux bootstrap still stops without libc++ (unchanged behaviour), although libc++ is no longer the default there.
- test-mutator was sent the new ci-linux.sh lines; its pinned copies (test_run_tests.py, about 5969-5976 and mutation rows 8000-8009 at
  the old tree) follow them.
- Scratch worktree, its frozen binaries and ref refs/tmp/cxxlib-s2-edg-backend-A-switch: removed.
