# test-mutator-a2 (M4.6 session 8): Commit A's fixes after Audit A1 (also vlibc-owner for one script)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s8`). Role `test-mutator-a2` (a test-mutator instance that also
acts as the plan's vlibc-owner for `scripts/check_vlibc_headers.sh`): report `$S/test-mutator-a2-report-<k>.md`, state
`$S/test-mutator-a2-state.md`, scratch `$S/test-mutator-a2/`. **Machine share: 5 verifier runs, and `run_tests.py` only
once the orchestrator gives you the runner** (go file `$S/go-test-mutator-a2-runner`; another agent holds it first).
Your files: `scripts/check_vlibc_headers.sh`; new test files `tests/vlibc/string_subobject_*.c` and
`tests/vlibc/negative/string_subobject_*.c`. Nothing else.

**Why.** Commit A makes the driver pass `-D_FORTIFY_SOURCE=0` to EDG on macOS only (`src/driver/verify_main.cpp`,
record 0075 item 14 as amended this session: read its paragraph "**macOS (amended in session 8 ...)**"). The audit
(`$S/auditor-report-a-1.md`, read all of it) found:
- **B1 (blocking, CI only):** `scripts/check_vlibc_headers.sh` passes the driver's probe words (`cerastes
  --cerastes_print_edg_command <mode>`) to `cerastes-fe`, dropping only `-D__CERASTES__=*`; `cerastes-fe` refuses a `-D`
  of a reserved identifier, so on macOS every header check would fail. **Fix:** drop `-D_FORTIFY_SOURCE=*` words too
  (one line, with a comment citing record 0075 item 14); on macOS the header check then reads the SDK's default
  headers. Prove it: (i) the script still passes on Linux as `check.sh` runs it (see `scripts/check.sh` around line
  121 for how); (ii) with a wrapper standing in for `$CERASTES_VERIFY` that prints the real probe words plus
  `-D_FORTIFY_SOURCE=0` after `-D__CERASTES__=1` (what macOS prints), the script passes, and without your change it
  fails with `cerastes-fe`'s refusal (quote it). Keep the wrapper under `$S/test-mutator-a2/`.
- **S1:** the property the soundness argument rests on (a cerastes range never extends past the innermost array that
  holds its first element, so the compiler's object size, type 1 for `strcpy`, bounds it) has no test. **Pins:** from
  the auditor's probes (`/tmp/claude-1000/s/725945654988/scratchpad/auditor-a/over.c`, `fit.c`, `over2b.c`, `fit2b.c`;
  read them), write must-fail tests `tests/vlibc/negative/string_subobject_*.c` (each one over-size call, `error
  permission @ L<n>` at it) and must-verify twins `tests/vlibc/string_subobject_*.c` (the fitting call, then a read
  that shows the copy), for: `strcpy` into a row of `char m[2][4]`; `strcpy` into a member array `char a[4]` followed
  by another member; `memset` into an element's member array; `memset` into a member through an owned pointer
  parameter; `memcpy` through a pointer local into a row. C23 and C++20 (`<cstring>` spelling where the existing
  `tests/vlibc/string_*.cpp` twins do it; otherwise `mode: c23, c++20` in a `.c` file as the existing `string_*.c` tests
  do). Each test's header as the existing `tests/vlibc/string_*` tests have them (Pins line: record 0075 item 14,
  Audit A1's S1), `twin:` lines pairing them. **Pre-register** each `expect:` line from the probes' outputs before the
  first run; a new test's line may be corrected after its first run only with the reason in its header (question 160).
Once the runner is yours: run the new tests once each (both modes), timed, through the frozen binaries
`$S/frozen/a/` (wrapper: `$S/test-mutator-a/wrap_run_tests.py <frozen dir> -j 5 <files>`), and `run_tests.py
--check-headers` over `tests/vlibc`. Report 1 and hand back the runner.
