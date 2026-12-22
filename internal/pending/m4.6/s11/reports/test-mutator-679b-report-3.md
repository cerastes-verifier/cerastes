# test-mutator-679b report 3 (M4.6 session 11): Job B on c2d, 679's self-tests, the 679-only harness copy, Job C's new pins

## Outcome
- Job B on `frozen/c2d`, 05:58:10Z to 06:01:16Z, `-j 3`: **158 passed, 0 failed, 0 skipped**, native-ok clang 23, GCC 23 [R:
  `test-mutator-679b/run_b_c2d.log`]. All 62 test files of the list appear as PASS (the list's other two lines are
  `tests/README.md` and `scripts/test_run_tests.py`). Both null-character tests pass. B1's two pins pass at the line I chose
  (that of `)delimiter\`). No expect line corrected. c2d's SHA256SUMS OK before the run [R].
- 679's harness self-tests (`AmbiguousSourceTextTests`, `SourceBytesOfTestFilesTests`): **9 of 9 OK**, run from the 679-only
  copy with the front end of `frozen/c2d` [R: `selftest_c2d.log`]. `build/` had moved on, so this is not a run of
  `scripts/test_run_tests.py` as a whole: `selftest_c2d.py` replaces `FE_COMMAND` with `fe-c2d.sh`.
- 679-only copy: `test-mutator-679b/test_run_tests-679.py` = `scripts/test_run_tests.py` without the class
  `CommandLineCommaPasteTests` (39 lines); against HEAD it adds only the two classes and `lone_carriage_returns` [R].

## Job C: new pins (list now 40; nothing run with the rules; front-end clean on frozen/base, every mode) [R]
- `source_comma_paste_in_argument.c` (verified; `assert(F(0) == 1)`, `assert(F(0, 7) == 2)`, `ID(F(0))`; native 12) and
  `negative/source_comma_paste_empty_in_argument.c` (`assert(F(0, ) == 1)` at the assert's line; gcc and clang abort, rc 134).
  "Such an assert verifies" is not yet shown: that is c3b's run.
- Suffixes from 2^63: `negative/source_integer_wb_from_2_63_in_if.c` (c-only, c23), `_z_..._in_if.cpp` (c++20),
  `_uz_..._in_if.cpp` (c++20). Measured: `-1 < ...wb` in C23 and `-1 < ...z` in C++20 are true for EDG, false for gcc and
  clang; `...uz > 0` agrees (fail closed). `uwb` (not in your list): EDG and gcc agree, not pinned.
- (f): `negative/source_system_paste_of_parameters.c` (`__CONCAT(u, 'a')`, platform: linux; EDG SEEN 0, gcc and clang 1);
  the accepted `UINT64_MAX == SIZE_MAX` added to `source_system_paste_in_condition.c` (its `Pins` line reworded).
- `--check-headers`: 11120 of 11120 ok; `git diff --stat -- tests/annotations` empty [R].

## Not pinned (say if you want it)
B1's over-refusal (a splice inside the closing delimiter, as `b8/close_mid.cpp`): you did not ask; it is one Job B file and
one more run of it on c2d.

## Waiting
c3b: Job C's run (40 files) and `CommandLineCommaPasteTests`.
