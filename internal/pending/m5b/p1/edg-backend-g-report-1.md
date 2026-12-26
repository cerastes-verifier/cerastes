# edg-backend-G, report 1: V3's accepted set and Part G (2026-12-26, 15:20Z to 15:36Z)

`W` = the m5b worktree. Builds with `CERASTES_EDG_SRC=<m5b-fork>` (`build/override/`). `counsel`: 0 calls. No commit. [R] run here, [I] inferred.

## Outcome
Part G (items 1 to 5) and V3's accepted set are built, wired with edg-backend-V's calls, and build with no warning. `cerastes --selftest`: 1288 checks pass [R].
`format.sh --check`: only `src/backend/pp_events.cpp` differs (V's file, not touched). Ten-plus verified files: 14 files, both modes, 28 `.vpr` and maps byte-identical to `tip-cerastes` (`regen_vpr.py`) [R].
18 existing pragma tests: all pass but the approved flip `reject_pragma_gcc_diagnostic.c` (verified, both modes) [R].

## Rules as built (what each reads, where it stands)
- **V3 set** (`backend/accepted_attributes.h`, new; `encode.cpp`): `check_attributes` records each entry it visits and accepts (family, namespace, name, the whole position); nothing for skipped entries or `seq` 0. `allowed_attribute_name` moved to file scope.
- **Scan** (`pp_scan.{h,cpp}`): every `#pragma`/`%:pragma` line of a text in all four readings (union), skipped groups and macro arguments included: `#` line, last line, column, words (splices and comments gone). `pp_accepted_pragma` is the list; anything after an accepted form refuses.
- **Collect** (`annotation_checks.cpp`, `check_preprocessor_operators`, verify mode): unlisted lines of the scanned own files (the verified files) go to `verify_config().out.unlisted_pragmas`, rendered.
- **Gate** (`driver/pragma_gate.{h,cpp}`, new; `verify_main.cpp`): after `readings.finish()` and `refused_pragmas`, only when the list is not empty: both readings again with `--list` (`TwoReadings::start_listing`); a line is exempt only if `S` at every occurrence of the file (by `stat` identity) in both, and every occurrence's `N`/`S` lines are the file's lines in number and text (trailing blanks, CR, BOM aside). An occurrence name that does not resolve, a quote or control character in a name, an unknown line code: nothing exempt. A failed or late run: exit 3. One report per line of a file.
- **Item 5** (`encode.cpp`): every recorded diagnostic pragma is refused; one not in a verified file at the `#include` that reaches it (`include_reaching_system_file`, annotation_checks), else without a position.
- **Events:** `request_front_end_events()` in `verify_main.cpp` and `main.cpp`; `report_preprocessing_events()` then `report_unaccounted_attributes()` in `verify_encode` after `report_evaluated_otherwise()`; hooks `list_events`, `unknown_event` in `is_hook`.

**Tags:** `unsupported_pragma` (new): "a `#pragma <words>`: cerastes accepts only the pragmas that are known to leave the program's meaning alone (`once`, `push_macro`, `pop_macro`, `GCC diagnostic`)". `diagnostic_pragma_in_verify`: unchanged text, wider reach.

## "No other report"
- Back end: any cerastes report makes `edg_status` non-zero (`flush_diagnostics` adds to EDG's errors), so the driver returns 2 before readings, `refused_pragmas` and the list. An EDG error means `back_end` is not run. Warnings do not count.
- Driver: the list gate is reached only with `edg_status` 0, encoded, functions > 0, readings equal, `refused_pragmas` empty; every earlier return is 2 or 3; nothing between it and the pipeline returns. The collected lines cannot be dropped on a path that ends 0.
- [R] `#607` warning beside the refusal (`ivdep` before an annotation): one `unsupported_pragma`, exit 2.

## Probes before the exemption
- Counsel 6 [R]: conditionals inside a macro's arguments are applied (`#if 0` lines `S`, `#elif 1` live, `#else` `S`); a skipped `GCC ivdep` there verifies, one under `#if 1` is refused.
- Listing run time [R]: `<vector>` 0.61 s (0.55 s without `--list`; 146k lines), `<cerastes.h>` only 0.01 s; the two run in parallel.
- Listing lines against file lines [R]: every 5th test file (2,480) and all of `tests/vlibc` (303): 0 differences (own files, vlibc, `include/`).
- A `#line` or linemarker prints `L n "name"` with no kind: the parser keeps the current file (in a verified file it is refused anyway).
- Every C and C++ standard header together, C and C++: verified, no diagnostic pragma run [R].

## Test-mutator's programs (by hand) [R]
Refused with `unsupported_pragma`: `ivdep` (with a loop's annotations in either order, inside macro arguments, `%:`, a comment over lines, `#if 1` in arguments, away from a loop, header twice live second, symlinked name, live only in the erased reading inside macro arguments, once skipped and once live), `visibility`, `STDC FP_CONTRACT`, `unroll`, `novector`, `GCC diagnostic` with a word more, no string, two strings. Verified: `GCC diagnostic` push/ignored/pop, `once` in a header, `#pragma warning` under `_MSC_VER` (file and own header), `#define ignored error` beside an accepted pragma.

**Drafts will need adjusting (say to test-mutator):**
- `_Pragma` forms and `__glibc_macro_warning1(GCC ivdep)`: `preprocessor_state_change` (the scan), as expected.
- `GCC target`: today's `unsupported_attribute` (the front end makes it an attribute). `GCC optimize`: `#1675`. Live `mark` and `omp`: `#161`.
- `unroll`/`novector` on a loop without `CERASTES_DECREASES` show `missing_decreases` only (the list is last).
- `#ifndef CERASTES_ATTRIBUTES_` with `<cerastes.h>` and a plain or `%:` pragma: `annotation_changes_program` comes first; only the form inside macro arguments reaches the list.
- The system-header diagnostic pragma needs `system_fixture` (I used a temporary header there and removed it).

## What it cannot see
A group skipped in both readings and read by a native build (`#ifndef __CERASTES__`, `__AVX2__`, `__cpp_*`); it trusts the listing runs' `S` marks; pragmas of system files other than item 5's.

## For the orchestrator
- A new refusal not in the flips' list: `#pragma GCC system_header` in the primary file (today a `#2320` warning only) is now `unsupported_pragma`. No existing test has it [R grep]. It follows the record ("every other live pragma").
- Changed files outside my list, needed by the design: `backend/verify_config.h` (the output field), `backend/annotation_checks.h` (one declaration); new `accepted_attributes.h`, `driver/pragma_gate.{h,cpp}` (`git add -N` done).
- Not run: the full suite, `run_selftests.py`, the rejection-corpus proof, a macOS build. Audit V/G and test-mutator's tests are next.
