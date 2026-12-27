# edg-backend-g2, part 0: a `_Pragma` whose operand the program supplies

## Outcome
Closed. In the annotated reading every `_Pragma`, `(`, one string literal, `)` must stand in one system file; else `preprocessor_state_change`, exit 2, one report. [R] No decision of yours blocks. No Silicon-visible change to any accepted program.

## Messages (exact) [R]
Template now `"%s %s (decision 0074 item 18)"`; the two reason texts are in the new `src/backend/pp_reasons.h` (`git add -N`).
1. New gate (driver): `"_Pragma" that does not stand with its whole operand in one system header can take its operand from the program, so another compiler may run a pragma that no check of cerastes has seen: it is not allowed in a program cerastes verifies (decision 0074 item 18)`
2. Empty chain in a system header (back end): `"_Pragma" outside every macro in a system header can take its operand from the program, so another compiler may run a pragma that no check of cerastes has seen: it is not allowed in a program cerastes verifies (decision 0074 item 18)`
3. Every other case keeps its sentence, byte for byte; so does `__COUNTER__` outside every macro in a system header.

## For the test-mutator
- ONE self-test now fails: `scripts/test_run_tests.py:20274` pins `... in a system header changes the state `; replace `changes the state ` by `can take its operand from the program, `. `EventsReaderTests` + `EventsReportingHookTests`: 14 run, 13 pass, that one fails (`edg-backend-g2/events.log`).
- Lines for new negatives (system-fixture headers; no declaration in a header that stands between an invariant and its loop):
  header ends `#define SF_OP _Pragma` / `SF_OP`, program `("GCC ivdep")`: message 1 at the program's `(` line;
  header ends `SF_DO2(GCC`, program `ivdep)`: message 1 at that line (gcc rejects this one, so no native-ok);
  program `#define LP ("GCC ivdep")` behind the first header, then `LP`: message 1 at the `LP` line;
  header ends `_Pragma(`, program `"GCC ivdep")`: message 2 at the `#include` (the back end refuses it already).
  Must-verify twin: a header with `#define SF_W _Pragma("GCC diagnostic push")` / `SF_W` (probe `edg-backend-g2/v/t/whole.c`: verified).

## Checks [R]
- Shapes `SF_OP`, `_Pragma(`, `SF_DO2(GCC`, `LP`, and R3's `iw_macro.c`: refused, C23 and C++20 (`edg-backend-g2/v/`, headers mounted over the system fixture by `bwrap` for my processes only; nothing written there).
- The pre-change binary on the `SF_DO2(GCC` shape: `verified` (the hole was real). Program macro as operand of a system `_Pragma(SF_ARG)`: still `program_macro_in_system_file`.
- 43 verified tests and programs with libc++/glibc headers (the 11 header groups carry 1,400 to 2,000 `_Pragma` each in the reading): `.vpr`, `.map` and output identical before and after, all pass the gate (`edg-backend-g2/corpus/`).
- `--selftest` 1311 passed (21 new token-text cases); `format.sh --check` 174 conform; build without warnings.
- Six header ends without a final newline, or with a trailing backslash: the program's tokens always stand under its own line marker.
- `_Pragma` of 38 operands: `-E` prints every one as tokens, none as a `#pragma` line.

## Code
`split_pragma_operator` and `TwoReadings::check_pragma_operators` (`two_readings.cpp`), called in `verify_main.cpp` behind `finish()`, before `refused_pragmas`. Verified files: `is_system_file` on the marker's name (no new `verify_config().out` field); a name that does not resolve counts as verified. "One file" is one name of the output (stricter than one inode). `pp_events.cpp`: reason by case, one comment; `annotation_checks.cpp`: the second argument at 9 reports.

## Notes
- `__pragma`: not covered. In both of our modes it is an ordinary identifier, not an operator (`cerastes-fe`: `__pragma(message("x")) int w;` is a parse error), so no verified program holds one that runs.
- `doc/.../verifying.adoc:1370` says only that an operator outside every macro is rejected; a clause for this gate is the doc owner's.
- `counsel`: 0 calls. Silicon: 2 runs (whole.c; the baseline). The `silicon_timeout` comparison runs start Java and kill it at once.
- Diff: `build/m5b/p1/edg-backend-g2/fixes-d.diff`.

## Part 0b (question 1606), 2026-12-26 about 17:27Z
`pp_accepted_pragma` accepts exactly `GCC system_header` (comment in pp_scan.cpp and pp_scan.h; the message list unchanged). Driver self-test: the form accepted, `GCC system_header x` and `clang system_header` refused; 1314 passed [R]. LibraryFixtureTests 30/30 [R]. 28 probes C23 and C++20 (edg-backend-g2/sh/): own headers by "", by <> with -I, included by an own header, after declarations, in macro arguments: `system_header_pragma_in_verify`, as tip-cerastes; skipped group: passes, as tip; primary: `verified` with warning #2320 (real runs), also in macro arguments and skipped (reach Silicon, as tip); only difference from tip: `GCC system_header x` is `unsupported_pragma` [R]. format.sh --check 174 conform. Diff edg-backend-g2/fixes-e.diff. Silicon: 2 runs plus LibraryFixtureTests.
