# test-mutator-679b report 4 (M4.6 session 11): Job C and Job B's must-verify files on c3b, the -D comma self-test

## Outcome
**All of Job C's 40 test files and all 13 of Job B's must-verify files pass on `frozen/c3b`** (after one header correction),
and `CommandLineCommaPasteTests` is 2 of 2 (after changing the command it runs). c3b's SHA256SUMS OK. No committed test or
expectation changed; `git diff --stat -- tests/annotations` empty; `--check-headers` 11121 of 11121 ok [R].

## The run [R: test-mutator-679b/run_c3b.log, run_c3b.times]
06:22:59Z to 06:25:25Z, `-j 2`, 53 files: 195 passed, 2 failed, 0 skipped, native-ok clang 47, GCC 47.
- The 2 failures were one file in both modes, `negative/source_push_macro_prefixed_literal.c`: an unexpected warning
  `no_prior_push_macro` at the plain `pop_macro` (the front end ignored the `u8` push). The product's error and line were as
  pre-registered. Corrected (question 160, reason in its `Pins` line): added `frontend-warning no_prior_push_macro`; the
  other two expect lines moved L10 -> L11 with the added header line. Rerun: 2 of 2 PASS (`run_c3b_2.log`).
- Job B's 13 must-verify files are not caught by 683's rules.
- `assert(F(0) == 1)` and `assert(F(0, 7) == 2)` verify (`source_comma_paste_in_argument.c`).
- B1's over-refusal pin, new: `negative/source_raw_close_delimiter_splice.cpp` (listed limit, L9 as pre-registered; gcc and
  clang give the header's value 1). It is in jobC-files.txt: 41 lines, 40 tests and the fixture header.

## CommandLineCommaPasteTests
First run against c3b's `cerastes-fe`: the refusal case FAILED in both modes, exit 0 and no output. The mistake was the
test's: **`cerastes-fe` does not apply 683's rules** (an own-file `#define` with an empty-argument use also exits 0 [R]);
`report_evaluated_otherwise` is called from `encode.cpp` only, so verify mode only. `cerastes verify` gives the expected tag
at line 6. The class now runs `cerastes verify` (docstring says why; expected tag and line unchanged); 2 of 2 OK with
c3b's driver (`selftest_c3b.log`, through `selftest_c3b.py`, not a run of the whole `test_run_tests.py`).
683's hunk of `scripts/test_run_tests.py` is that class in its new form: take it from the worktree file.

## For you to decide
679's refusals come from both `cerastes-fe` and `cerastes verify` (record 0074 item 18); 683's only from `verify`. That fits
a rule of the verify driver's record (0011) and no wrong program can verify through `cerastes-fe`, which proves nothing.
Say it in the record or the page if you want it explicit; I see no test to change.

No process of mine is left. Never committed, nothing `git add`ed.
