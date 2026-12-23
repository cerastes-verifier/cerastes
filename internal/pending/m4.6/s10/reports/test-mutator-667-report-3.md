# test-mutator-667 report 3: the `@ none` form, the command-line tests, the macOS pins (parked)

Outcome: items 1 to 3 done. Nothing run on c1/c2/c3 (waiting for `frozen/c3/README` and your word). Base runs: one more invocation (4 files).

## 1. The harness form `rejected <tag> @ none`
* `scripts/run_tests.py` [R: `git diff scripts/run_tests.py`]: `ExpectedDiag.positionless` (line 0), `_REJECTED_NONE_RE`
  (`^rejected\s+<tag>\s+@\s+none$`), a branch in `parse_header` (kind `rejected`), and `compare_diags`: a diagnostic with no file is judged
  against `@ none` lines only when the test has one; it matches a diagnostic with no file and no line and the same tag, one line one error
  (a second position-less error is "unexpected", a second line is "missing"); a position-less error with no such line still fails as before
  ("unexpected error (in no file)"); a positioned error is never matched by it (the `@ none` line is then "missing" and the positioned one "unexpected").
  The form exists only on `rejected` lines: `error`, `frontend-error`, `frontend-warning`, a `verified` mix, `@ None`, `@ none extra`, `@ L0` and `rejected @ none` (no tag) are header errors.
* `tests/README.md`: the grammar block and the `rejected` bullet (what it matches, that it is for `rejected` only, the self-tests that pin it).
* `scripts/test_run_tests.py`: three new tests, each failing if the form is weakened: `test_rejected_none_grammar` (parse, str, nine bad spellings), `CompareDiagsTests.test_a_position_less_error_needs_the_none_form`
  (matches beside a positioned error in both orders; absent form leaves "unexpected error (in no file)"; form without the error is "missing"; form does not match a positioned error; one line one error; the tag must match),
  `test_rejected_none_form_in_a_verify_run` (a real `evaluate_verify` run: no-position error + `#if` line, both ways).
  The three pass alone (`python3 -m unittest scripts.test_run_tests -k ...`: 5 tests OK with the two neighbouring grammar tests).
* **Whole harness self-test** (`python3 scripts/test_run_tests.py`, directly on build/, 878.8 s): **Ran 1448 tests, FAILED (failures=5, skipped=1)**; log `build/m4.6/s10/test-mutator-667/selftest-1.log`.
  The five failures are all the doc lint on `doc/modules/ROOT/pages/verifying.adoc:57` ("wrap it in a literal span (`+...+`): a doubled formatting mark opens unconstrained formatting"):
  `DocBuildWarningsTests.test_code_that_evades_the_lint_fails_the_html_check`, `...test_walker_listings_render_from_golden_files_and_are_checked`, `RealDocTreeTests.test_the_command_line_passes_on_the_real_tree`,
  `RealDocTreeTests.test_the_real_documentation_passes_the_lint`, `WalkerFingerprintTests.test_the_real_documentation_has_no_false_positives`. They come from the working tree's uncommitted `verifying.adoc` (not my file; the page's owner must fix line 57); none touches the new form. [R] The README row I edited in the run's middle (moved the new grammar line after "(so may verified ...)") was re-checked by `--check-headers` (green, 10991).
  I did not re-run the whole self-test after the last README edit (a one-line move); say if you want a second run.

## 2. The command-line tests (tests/scalar/negative/, `mode: c23, c++20`, twin `config_own_macro_ifdef.c`, no native-ok)
* `config_read_command_line.c`: `verify-options: -DX=__EDG_VERSION__`, `#if X > 0` at L9: `rejected ... @ none` + `@ L9`.
* `config_read_command_line_undefined.c`: `-DX=__OPTIMIZE__`, `#if X` at L9: `@ none` + `@ L9`.
* `config_read_command_line_unused.c`: `-DX=__EDG__`, unused: `@ none` only.
* `config_read_command_line_tainted_unused.c` (`platform: linux`, includes <float.h> so that `FLT_EVAL_METHOD` exists to be tainted): `-DX=FLT_EVAL_METHOD`, unused: `@ none` only.
The held drafts are gone (moved in). Base run (`base-run-3.log`): all four verify on the base; the harness reports "missing error: expected ... @ none (an error with no position)" and "expected a rejection, but the program verified" (the escape, and the new form parsed and judged). UNSURE until c3: that the driver prints this error as `error #cerastes-config_macro_read: ...` with no file prefix (what `@ none` requires: no file AND no line).

## 3. macOS pins: PARKED
Read: `src/driver/verify_main.cpp:593` suppresses `61,62,63,39,179,68,69,188,546,940,1305,2803` (+257 in C) and nothing about #47 or `#undef`; the macOS paragraph of record 0075 item 14 and the s7 report (`edg-backend-mac-report-1.md:30`) say only "EDG's redefinition diagnostic, then the macros are active, so `call_without_contract`".
Measured on Linux (base cerastes-fe, a non-reserved name because the driver refuses `-D_FORTIFY_SOURCE`): `-DMYFORT=0` + source `#define MYFORT 2` gives `warning #47-D: incompatible redefinition of macro` at the define line (rc 0), `#undef MYFORT` prints nothing [R: probe/r1.c, r2.c]. So the warning half is read.
The other half (`call_without_contract` at the `memcpy` call, through Apple's `<secure/_string.h>`, with no other error from `__builtin_object_size`) has never been seen on macOS: still a guess, so both files are in `build/m4.6/s10/test-mutator-667/parked/` (with a README holding the facts), out of `tests/`. I removed their sentence from the `scalar/` README row. Name them in the handoff.

## State of the tree (my files)
New tests 4 more (command line) and the earlier set minus the two parked macOS files: `--check-headers` green. Existing files changed by me: the two question-673 tests, the seven re-pointed twin lines, `scripts/run_tests.py`, `scripts/test_run_tests.py`, `tests/README.md`.
Waiting: `build/m4.6/s10/frozen/c3/README` and your word; then ONE runner on c3 over `files.txt` + the later additions (stdc_hosted, flt_eval_method, define_in_macro_argument, macro_body_used, paste_va_opt, the four command-line tests).
