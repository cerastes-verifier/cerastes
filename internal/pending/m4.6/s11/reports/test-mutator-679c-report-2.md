# test-mutator-679c report 2 (M4.6 session 11): the run on frozen/c3e

## Outcome
**Everything passed on c3e. No `expect:` line was corrected; no file was changed after report 1.**
- One run, `wrap_run_tests.py frozen/c3e <78 files> -j 3`, 08:34:22Z to 08:35:18Z, exit 0: **223 passed, 0 failed, 0 skipped,
  native-ok clang 36, GCC 36** [R, test-mutator-679c/run_c3e.log]. 78 files asked, 78 in the log [R, `comm -3` empty]: the 63
  tests of test-mutator-679b/jobC-files.txt (one of its 64 lines is the fixture header, not a test) and my 15
  (test-mutator-679c/run_c3e-files.txt).
- `CommandLineCommaPasteTests` (2) and `EvaluatedOtherwiseLiveTests` (3): 5 of 5 OK, `CERASTES_VERIFY` = frozen/c3e/cerastes
  [R, test-mutator-679c/selftest_c3e.py, selftest_c3e.log]. These two classes only, not the whole harness self-test.
- `source_condition_string_in_list.c` passed with the `#if` line, as registered.
- `--check-headers` 11159 of 11159, 0 orphans; `git diff --stat -- tests doc/modules/ROOT/examples` empty; c3e's
  SHA256SUMS OK [R].

## Not run
The whole `scripts/test_run_tests.py`, the doc examples, check.sh, any mutation run. The new pins were not run on c3d, so
this run does not show by itself that each fails without its rule; the front-end and compiler values of report 1 and
Audit D's runs are the evidence for that.

No process of mine is left; nothing committed or `git add`ed.
