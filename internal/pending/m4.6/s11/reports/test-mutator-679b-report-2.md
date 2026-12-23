# test-mutator-679b report 2 (M4.6 session 11): the pins of Audit A's findings and of your answers

## Outcome
Written; no run_tests run, nothing run against c2d/c3. No committed test or expectation changed; `git diff --stat --
tests/annotations` is empty [R]. `--check-headers`: 11114 of 11114 ok [R]. Lists: `test-mutator-679b/jobB-files.txt` (64),
`jobC-files.txt` (34). All new files are front-end clean on frozen/base (no-Silicon hook, every mode, no diagnostic), so
base lets each wrong program through [R]. Records re-read: 0074 item 18 (2), (4)(c); 0011 (d), (g).

## Job B (c2d), under tests/scalar/ (negative/source_*, except the positive)
| file | line | part |
|---|---|---|
| raw_close_splice.cpp (skipped group) | L of `R"x(a)x\` | B1 |
| raw_close_splice_live.cpp | L of `DROP(R"x(a)x\` | B1 |
| raw_delimiter_splice.cpp | L of `R"\` | B2 |
| raw_delimiter_outside_basic.cpp (U+00E9) | L of `R"é(` | B2 |
| ../source_raw_string_holding_splice.cpp | verified | neighbour |
| include_less_after_macro.c (`#include EMPTY <stddef.h>`) | the include line | B3 |
| include_less_in_argument.c (`#include ID(<stddef.h>)`) | the include line | B3 |
| floor_in_block_comment.c | the line inside the comment | S2, listed limit |

Native [R, gcc-16 and clang-21]: close splice 1 (skipped) and 0 (live) where the headers say the front end has 0 and 1;
clang gives 0 for both delimiter files and gcc refuses them; the B3 and S2 files give 1 (fail closed).
B1's line is my choice (the record says only "at the line named"): the line of `)delimiter\`, not of the quote below it.
If c2d reports another, I correct it after the first run and say so (question 160).

## Job C (c3)
- (g): `negative/source_computed_include_angle.c` and `_angle_through_macro.c` (error at the `#include HDR` line);
  `source_computed_include_quoted.c` verified, with the fixture `tests/scalar/headers/source_computed_include.h` (included a
  second time literally: the harness does not see a computed include and would call the header an orphan).
- N1: `negative/source_integer_from_2_63_in_if.c` (`#if -1 < 9223372036854775808`; gcc and clang 0, the front end 1 [R/audit]).
  The accepted forms are in `source_largest_integer_in_if.c` (hex 2^63, `u` 2^63, decimal 2^63 - 1; `-Werror` clean [R]).
- Answer 1 (-D comma macro at the use's line): a test file cannot hold it, `verify-options:` takes no `...` in a parameter
  list (VERIFY_DEFINE_RE). Pinned in `scripts/test_run_tests.py`, new class `CommandLineCommaPasteTests` (error at L6 of the
  temporary file, and a clean neighbour). I did not widen the harness's option grammar. Both programs are clean on frozen/base
  [R]; the class itself has not been run.

## For the commits
`scripts/test_run_tests.py` is in jobB-files.txt, but the hunk `CommandLineCommaPasteTests` (just above
`def lone_carriage_returns`) belongs to 683's commit. `.gitattributes` is unchanged since report 1.

## Still waiting
Your word for: Job B's changed files on c2d, Job C on c3, the harness self-tests (`AmbiguousSourceTextTests`,
`SourceBytesOfTestFilesTests`, `CommandLineCommaPasteTests`). Also the implementer's word on a comma-form use inside another
macro's argument (pinned either way then).
