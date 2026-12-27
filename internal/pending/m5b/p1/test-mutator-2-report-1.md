# test-mutator-2, report 1 (2026-12-26 16:15Z)

`W` = the m5b worktree. [R] = run or read in this session. `counsel`: 0 of 2. Nothing staged, no commit.

## Outcome
Items 1 to 5 are done and pass. The binary was `W/build` at the new pin (no source newer than it) [R].

1. `ChecksSelftestTests` (`W/scripts/test_run_tests.py`): `above` with a `forall` lambda on line 15; `annotation_substitution_error` count 3, and its lines pinned to [4, 4, 15]; comments and docstring brought up. `W/tests/README.md`, the self-test paragraphs, brought up.
2. New class `ListingFailureHookTests` (beside `EventsReaderTests`, added to the e2e classes that may not skip silently): with the hook exit 3, empty stdout, stderr exactly the one line; without it `l.c: verified (1 function; ...)`, exit 0.
3. `W/tests/scalar/negative/attr_dropped_static_assert.c`: `[[gnu::constructor]] static_assert(1);` on L20 with `rejected cerastes-unsupported_attribute @ L20`, passes in c23 and c++20. The file is one of this session's new tests. Its expect lines for L9 and L16 are unchanged and no code line above moved (the two comment lines `Pins:` and `Pre-registered` are joined to free the header line). The new expect line was written after H's fix, from H's report and record 0011, not before the code.
4. The harness has no message check for a `rejected` test, so the words are pinned by a self-test: `SystemFixtureTests.test_a_diagnostic_pragma_says_where_it_stands` (the header's pragma at its `#include`, and the twin written in the verified file; c23 and c++20; one error each).
5. No file under `tests/` or `doc/` (without `node_modules`) has blanks after a splice's backslash, and no `.c/.cpp/.h/.hpp` ends in a backslash [R: grep, awk]. `tests/scalar/source_crlf_line_ends.c` has splices with CR LF only and no pragma.

## Runs [R]
- `test_run_tests.py ChecksSelftestTests EventsReaderTests ListingFailureHookTests SystemFixtureTests E2EGateTests RealTagCoverageTests` with `CERASTES_REQUIRE_E2E=1`: 26 tests, OK.
- `run_tests.py -j 2` on `attr_dropped_static_assert.c`: 2 passed. `--check-headers`: 14351 of 14351.
- Not run: `run_selftests.py` (yours), the full suite. No mutant build was made to see the new self-tests fail.

## Open
- The tests Audit V asks for: not started, no Audit V report was on disk at 16:15Z. Resume me or spawn anew from `test-mutator-2-state.md`.
- No decision needed from you.

## Addendum (the symbolic link; after the hand-back)
- `tests/scalar/headers/pragma_named_link.h` removed: the file, and its intent-to-add entry (`git rm --cached`; it was in no commit). `pragma_header_two_names.c` now includes `"../headers/pragma_named.h"` (skipped) and `"../headers/../headers/pragma_named.h"` (live); the expect line is unchanged and no code line moved. The front end does not fold the two names (its `--list` output) [R].
- The test file alone no longer shows identity against name matching: the harness normalises paths, and a gate that matched by name would still refuse, naming the second name [I: the scan makes one entry per `full_name`, `annotation_checks.cpp` `done.insert(f->full_name)`]. So the new `PragmaSecondNameTests` (temporary directory, no link, c23 and c++20) pins that the report names the FIRST name. No mutant build.
- Runs [R]: `PragmaSecondNameTests E2EGateTests` 7 tests OK; the touched test 2 passed; `--check-headers` 14351 of 14351; `check_paths.py` exit 0.
- `check_paths.py --worktree` exits 1 now for reasons that are not this change [R]: the two moved tests (`fnptr_typedef_repeated.c`, `reject_pragma_gcc_diagnostic.c`) are missing until the commit stages the moves, and `third_party/edg` is not at its recorded gitlink until the commit.
- `internal/pending/m5b/p1/test-mutator-report-1.md` (lines 11, 85) still speaks of the link: a record of the earlier part, not mine to edit.

## Addendum 2 (Audit V's should-fix 1: the pragma operator's operand)
- **(a) does not verify** [R]: `program_macro_in_system_file @ L8` in c23 and c++20, one error. The must-verify twin without the `#define` verifies in both modes and is native-ok.
- New: `scripts/testdata/system_fixture/include/sysfix_pragma_operand.h` (libc++'s form), `tests/memory/pragma_operator_system_operand.c`, `tests/memory/negative/pragma_operator_system_operand_{program_macro,wrong}.c` (`git add -N`). The `_wrong` one is the `error` twin the harness needs for the positive.
- **(b)** `EventsReaderTests.test_a_system_pragma_operators_operand_is_in_no_chain`: the event is `accepted`, chain `SF_IGNORED` only, and the run's one error is `program_macro_in_system_file`; commented as the known limit and the gate order. The header's name is in `SystemFixtureTests`' list.
- **Correction of a new test's own line (question 160):** the `_wrong` test's expect line was written L11; the `return` it marks (`// <- here`) is line 12. A miscount; category and place as intended.
- Runs [R]: the three files 12 passed, 2 failed on that line, then the corrected file 2 passed; `EventsReaderTests SystemFixtureTests` 15 OK on the second run; `--check-headers` 14354 of 14354; `check_paths.py` exit 0.
- **The first run of those two classes failed once, not through my files** [R]: the fixture directory held `sysfix_zz_pack.h` at about 11:30:22 local (16:30Z), gone by 11:30:41. Someone is probing inside `W`'s fixture directory; while a file of theirs is there, `SystemFixtureTests` fails.

## Addendum 3 (the last tests of Commit 1)
- (a) `EventsReportingHookTests` (beside `EventsReaderTests`; in the e2e classes that may not skip silently): without a hook the scan's three reports; `drop_pp_scan` the gate's three, at the program's lines; `refuse_pp_events` five (no position, the `#include`, the three), so all three placements and both texts; on a program that verifies, `drop_pp_scan` ends 3 with its line and `refuse_pp_events` ends 2. c23 and c++20. The outputs are addendum 4's [R].
- (b) `scripts/testdata/system_fixture/include/sysfix_pragma_pack.h`, `tests/memory/system_pragma_pack.c` (no test pinned the acceptance before), `tests/memory/negative/system_pragma_pack_{program_macro,wrong}.c` (`git add -N`). All passed on the first run with the pre-written lines: 14 of 14 [R].
- Final runs [R]: the eight self-test classes this session's work touches, 32 tests OK; the six earlier touched tests, 20 passed (native-ok included); `--check-headers` 14357 of 14357; `check_paths.py` exit 0. `scripts/testdata/` holds nothing temporary and no untracked file: the three new headers are intent-to-add.
- Not run: `run_selftests.py`, the full suite, `check_paths.py --worktree` again (see the first addendum).

## Addendum 4 (counsel report 3, question 5: the empty chain)
- **The hole was real** [R]: the frozen builds `c1a` and `c1c` (before the check) say `verified` for both new programs, c23 and c++20 for `c1c`. In the tail shape the program's own `("STDC FP_CONTRACT ON")`, which the closed list refuses when written as `#pragma`, ran with no macro and no `_Pragma` in the program's text. GCC 16, clang 21 and the front end all take it as the operand [R]. It needs a system header that ends in a bare `_Pragma`; counsel found no such header.
- New: `sysfix_pragma_bare.h`, `sysfix_pragma_tail.h`; `tests/memory/negative/system_pragma_operator_{bare,tail}.c` (`rejected cerastes-preprocessor_state_change` at the `#include`, twin `pragma_operator_system_operand.c`; `git add -N`); the `EventsReaderTests` empty-chain case (chain empty, refused, reported once). Both `.c` tests passed with their pre-written lines on the new build.
- (d) The docstrings of `EventsReaderTests` and `EventsReportingHookTests` and the `Pins:` line of `pp_event_glibc_ivdep.c` no longer say that no test reaches the reader. `tests/README.md` held no such sentence.
- **Changed after writing (question 160):** the new reader case expected `"_Pragma" changes the state`; H's subject is now `"_Pragma" outside every macro in a system header changes the state`.
- Final runs [R]: eight self-test classes, 33 tests OK; twelve test files, 36 passed with native-ok; `--check-headers` 14359 of 14359; `check_paths.py` exit 0; `scripts/testdata/` holds only the five fixture headers of this session, all intent-to-add. Not run: `run_selftests.py`, the full suite.

## Addendum 5 (R3's class: a system header that ends in a macro for `_Pragma`, and edg-backend-G2's gate)
- (1) The empty-chain reader case expects `... can take its operand from the program, ` (my own new test, question 160).
- (2) Four must-fail tests in `tests/memory/negative/`, one program each way: `system_pragma_macro_tail` (`SF_OP`), `..._operand_macro` (`LP`), `system_pragma_half_tail` (`SF_DO2(GCC`), `system_pragma_open_tail` (`_Pragma(`). All four are a loop that returns 63 only when run in order, with the pragma `GCC ivdep`. Headers `sysfix_pragma_{macro_tail,half_tail,open_tail}.h`.
- The programs are wrong under the pragma [R]: gcc 16 `-O2` returns 4 in the `SF_OP`, `LP` and `_Pragma(` shapes, clang 21 returns 63; gcc refuses the `SF_DO2(GCC` shape ("unterminated argument list"), clang takes it (said in its `Pins:`). The distance `k` is a parameter fixed to 1 by the contract: with a written `a[i - 1]`, gcc computes 63 under `ivdep` too.
- (3) `tests/memory/system_pragma_macro_operator.c` with `sysfix_pragma_macro_whole.h` (the same loop, whole operators `SF_OP("GCC diagnostic push")`, `pop`), verified and native-ok, and its `error postcondition` twin `_wrong`.
- All 9 fixture headers of this session are intent-to-add; the new tests too.
- Runs [R], on G2's build: the six new files 20 passed on the first run with the pre-written lines; this session's twelve earlier test files rerun; eight self-test classes 33 OK; `--check-headers` 14365 of 14365; `check_paths.py` exit 0.
- Not run: `run_selftests.py`, the full suite; no mutant build of the gate.

## Addendum 6 (question 1606: `#pragma GCC system_header` is accepted)
- Removed `tests/scalar/negative/pragma_system_header_primary.c` (`git rm --cached` of the intent-to-add entry, and the file; in no commit). No other new test, proof tool or doc example named it or needs the refusal; `reject_header_system_header_pragma.c` (the own header's refusal) passes unchanged.
- A must-verify test for the primary file is not possible: a `verified` test may list only the warnings of `VERIFY_WARNING_TAGS` (decision 0025 item 4), and I did not widen that set. New `PrimaryFileSystemHeaderPragmaTests` instead (c23, c++20): exit 0 with exactly the warning `pragma_gcc_system_header_in_primary_file @ L3`; its twin, the false claim, exit 1 `postcondition`.
- Runs [R] on G2's build (12:25 local): the new class, `E2EGateTests`, the library-header acceptance case, `SystemFixtureTests`, `EventsReaderTests`, `EventsReportingHookTests`: 29 OK; two related test files 12 passed; `--check-headers` 14364 of 14364; `check_paths.py` exit 0.
