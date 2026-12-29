# edg-backend-A, briefing 1: the driver's side of the switch (first S/briefings/common.md)
Your files: src/driver/** (the driver's self-test with it), scripts/bootstrap.sh, scripts/cerastes-fe.sh, scripts/cpfe.sh, scripts/ci-linux.sh, scripts/ci_toolchains.toml. NOT: src/backend/** (edg-backend-B, who works beside you), scripts/run_tests.py and tests (test-mutator). Share: 1 prover run, 3 without. Report: S/edg-backend-A-report-1.md.
Read: record 0083 items 1, 2, 5, 9 (the uncommitted text of the working tree is the one that counts; items 1, 2 and 5 are settled and yours to build now); EV/edg-backend-A-report-1.md and -2.md, EV/auditor-report-t1.md (F3 to F6); internal/notes/cxx-library.md, "What session 1 found".
Build:
1. **The default by platform:** the first row of the table is `libstdc++` (as clang selects it) on Linux, `libc++` on macOS: bootstrap writes the table so, `cerastes --version`, the usage text and the refusal's list follow. **No libstdc++ row on Linux: bootstrap stops** with what to do (install the matching libstdc++-dev; the measured majors); never a silent fall back to libc++. `cerastes-fe.sh` and `cpfe.sh` read the same default row (check what `cpfe.sh`'s stock tests expect: it must not change a `tests/edg-smoke` outcome; if it does, stop).
2. **The success line** (item 5): the driver gives the back end the rows (interface below) and writes `; built with libstdc++ 16` where the back end says that a file of the chosen row was read, after every other clause, before the closing parenthesis. `PipelineOptions` gets one field. The order when `note` stands too: note first, the library last.
3. **`-I` of a directory that is, or lies under, a library directory of any row: refused on the command line**, exit status 2, naming the row (canonical paths, by device and inode where the directory exists); C++ and C. A `-I` ABOVE a library directory (`/usr/include`) keeps today's behaviour.
4. **CI and bootstrap leftovers of Audit T1:** F4 (one more assert in ci-linux.sh: the row `libstdc++-M` names `/c++/M`), F5 (`tomllib` needs Python 3.11 on macOS: a clear stop, or a reader without it). ci-linux.sh's two asserts of the default row change with the default; their pinned copies in scripts/test_run_tests.py are test-mutator's: send the new lines to "main" and to him in your report, exactly.
**Interface with edg-backend-B (settled; he adds it to src/backend/verify_config.h first, minutes from now):**
```cpp
// One installed C++ library (record 0083 item 5): the chosen row first; none for a C program.
struct CxxLibraryRow
{
    std::string label;         // "libstdc++ 16", as the success line and a refusal name it
    std::string version_macro; // "_GLIBCXX_RELEASE" or "_LIBCPP_VERSION"
    int major {0};             // 16, 21 (_LIBCPP_VERSION / 10000)
    std::vector<std::string> dirs; // canonical, the library's own
};
// VerifyConfig:  std::vector<CxxLibraryRow> cxx_libraries;
// VerifyOutput:  bool read_cxx_library {false}; // a file under cxx_libraries.front().dirs was read
```
Self-test: rows for each of these (the default per platform on fixed tables, the line's text with and without the note, `-I` refused for each row and accepted for a sibling directory such as /usr/include/c++x). The existing row `the default row is libc++ (decision 0083, part T)` pins the interim default and changes with item 2 of the record; list every self-test row that you change, with its old and new text; any OTHER row that fails is a stop.
**The switch itself (what bootstrap writes) goes into the tree last:** build and test it in a scratch worktree first (S/tools/mkwt.sh; its own bootstrap table by the CMake cache lines), since test-mutator and edg-backend-B use W's build. Tell "main" when 2, 3, 4 are in W and 1 is ready to go in.
