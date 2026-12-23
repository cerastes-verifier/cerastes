# test-mutator-667b report 7: corrections applied, harness self-test, the single runner on c7

**Outcome: c7 run 239 passed, 0 failed, 0 skipped** over **86 files** (the 86 of report 6; none added since: `files3.txt` equals `files2.txt`), `-j 3`, native-ok runs clang 37, GCC 37, **wall 45.8 s** (`time`: real 0m45.816s). Log `build/m4.6/s10/test-mutator-667b/run-c7.log`. Harness self-test: 1448 tests, 1 failure found and fixed (below). `--check-headers`: 11014 of 11014 ok.

## 1. Corrections applied (question 160; each header states the reason and that it was corrected after the first run on c6) [R]
* `tests/scalar/negative/config_read_command_line_paste_undefined.c`: `@ none` -> `@ L8`.
* `tests/scalar/negative/config_read_hidden_direct_dollar_number.c`: -> `rejected cerastes-preprocessor_scan_incomplete @ L1` (native-ok kept).
* `config_read_hidden_paste_{control,dollar_digsep,utf8_digsep}.c` and `tests/annotations/negative/config_read_hidden_paste_dollar_digsep.cpp`: `native-ok` line replaced by a plain comment (no line moved).
The six, rerun alone on c6 before c7: 19 passed, 0 failed (native-ok clang 2, GCC 2).

## 2. Harness self-test (`python3 scripts/test_run_tests.py -v`, run directly on `build/`) [R: `selftest-v.log`]
`Ran 1448 tests in 1040.560s, FAILED (failures=1, skipped=1)`. The five doc-lint failures of before are gone (all `... ok`). The one failure:
`RealTagCoverageTests.test_every_back_end_diagnostic_has_a_test_or_a_reason`: "the allowlist entry `preprocessor_scan_incomplete` is stale: a frontend-error or rejected test names it now (remove the entry)".
Cause: the corrected e03 pin now names the tag in a `rejected` test, so the harness's own coverage check wants the `STDIN_ONLY_TAGS` entry removed. **Fixed in `scripts/test_run_tests.py`** (the entry removed, a two-line comment says why); rerun `RealTagCoverageTests PreprocessorScanIncompleteTests`: 5 tests OK (29.8 s). The three new `@ none` cases (`test_a_position_less_error_needs_the_none_form`, `test_rejected_none_grammar`, `test_rejected_none_form_in_a_verify_run`) pass in the full run and alone. I did not rerun the full 17-minute self-test after the allowlist edit; `check.sh` will.
Note for you: the same check will want the `STDIN_ONLY_TAGS` entry back if the e03 pin is ever retired.

## 3. The c7 run
Command `python3 build/m4.6/s10/tools/wrap_run_tests.py build/m4.6/s10/frozen/c7 -j 3 $(cat build/m4.6/s10/test-mutator-667b/files3.txt)`. 0 failures: every one of the 86 files passes in every mode and native-ok compile it runs, including the six corrected files, the gate pin `config_read_paste_gate_comment_reach.c`, the closed-gate must-verify, the group H pins and the ten Audit A2 pins. No FAIL lines to quote. Nothing of mine is running.
