# edg-backend-A, report 2: a chosen library whose directories are gone (Audit W1, finding 2): FIXED in W, built (lock), no commit
Change: `cxx::library_missing(row)` (cxx_library.{h,cpp}): every directory of the chosen row is a directory, the first holds `cstddef` (a row
without directories is refused too). One call in verify_command, right after build_edg_command, C++ only: exit 3, names the directory and
"run scripts/bootstrap.sh". `--version` marks such a row "not installed any more". Other rows with missing directories change nothing.
Readings and listing runs: none can start before the check (readings.start, edg_main and check_unlisted_pragmas all come after it).
Simulation (audit-w1-scratch/stale.sh, st1.cpp): the audit's binary "verified", no library named; now rc 3 with "/usr/include/c++/16 is not
a directory". --stdlib=libstdc++-15 and libc++ there: still refuted (rc 1). --version marks libstdc++ and libstdc++-16. A C program verifies.
This host: unchanged ("built with libstdc++ 16"). Self-test 1679/1679; format.sh --check conforms.
Self-test: new rows in test_cxx_library_rows (all there; first missing; later missing; a file in its place; first without cstddef; no
directories; --version's mark; every compiled row installed). One existing row changed in code, not in expected text: "the line of --version"
now passes mark_missing=false (its fixed table names directories that no machine has).
Not run: check.sh, run_tests.py, macOS; a host whose package was really removed (bwrap simulation only); mutation of the new rows.
Note: the check is at start only; a library removed during a run is not covered.
