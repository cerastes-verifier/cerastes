# test-mutator-a report 1 (M4.6 session 8, 2026-12-20 ~02:20Z)

**Outcome:** steps 1 to 3 done and run green, step 4 written and run green on frozen/a, step 5 timed. Nothing committed or
staged. The runner is handed back (no run_tests.py, java, z3 or cerastes process of mine is running). `--check-headers`:
10701 of 10701 ok [R: `python3 scripts/run_tests.py --check-headers`].

## Files changed (working tree)
- tests/vlibc/negative/string_cxx_reject_user_restrict.cpp, ..._definition.cpp: `__restrict` -> `__restrict__`, L9 unchanged,
  one sentence appended to each Pins line (answer 660). [R] Probe on frozen/a, c++20: both refuse at L9 `unsupported_type` (restrict-qualified pointer).
- tests/annotations/macro_channel_feature_posix.c: `#ifndef _DARWIN_C_SOURCE` / `#define _DARWIN_C_SOURCE 1` after the `_POSIX_C_SOURCE`
  block, with a comment, one sentence in Pins (answer 661). [R] The verifier accepts the define in both modes on Linux
  (front end passes, regen hook reaches Silicon); under the harness both modes PASS, with native-ok clang and GCC, and the twin
  negative/macro_channel_feature_posix_wrong.c still PASSes in both modes (it keeps its own copy of the program without the define: not mine to edit; it
  has the same `#include <stdlib.h>` shape, so on macOS it may want the same define: orchestrator to decide). The report's fallback was not needed on Linux; macOS itself is untested [I].
- tests/memory/negative/forall_not_loop_allsame_inverted.c -> tests/long/memory/negative/ (rm of the old, new file written): `// timeout: 900`
  (see below), the blank line after the includes removed so `expect: error postcondition @ L33` stays unchanged (the pattern of f052b35b), a "Moved" note
  appended to the Pre-registered line. No `twin:` line anywhere names it (grep over tests/ scripts/ doc/: none); its own `twin:` partner
  tests/memory/forall_not_loop_allsame.c is unchanged. [R] Under the harness (frozen/a): both modes PASS.
- scripts/test_run_tests.py: new case `SystemIncludeRouteTests.test_fortify_source_define_is_the_macos_drivers_alone` (just before `assert_platform_order_kept`, beside the
  `--cerastes_print_edg_command` helper `edg_words`): for c23 and c++20, on darwin the only `-D_FORTIFY_SOURCE*` word is `-D_FORTIFY_SOURCE=0` and it comes right after
  `-D__CERASTES__=1`; elsewhere no such word.

## Step 4: how it was run, and the twin
`python3 build/m4.6/s8/test-mutator-a/wrap_selftest.py build/m4.6/s8/frozen/a SystemIncludeRouteTests` (wrapper: copies build/env.sh with CERASTES_VERIFY and
CERASTES_FE pointed at the frozen directory, sets `run_tests.ENV_SH` before importing test_run_tests, then unittest.main; add `-v` or a test id). [R] The new case: ok;
the class: 6 tests ok. Twin for the case itself: `wrap_selftest_darwin.py` (same, with `sys.platform = "darwin"` forced): the case FAILS (2 subtests: expected
`['-D_FORTIFY_SOURCE=0']`, got `[]`), so dropping the define on macOS is caught; the Linux branch fails if the define is ever emitted elsewhere. I did NOT run the whole
`python3 scripts/test_run_tests.py` (long; it was not asked beyond the class): [not run].

## Step 5: timings (frozen/base binary = the tip `07708f61`; its README did not exist, so by the SHA256SUMS dated 20:47-20:50 local; frozen/a's Viper for these programs equals base's, below)
Wall seconds, one `cerastes verify <file> --std=<mode> --timeout=1500` per mode, 4 runs at a time, while the orchestrator's regen (5 verifier processes) ran too, so
the machine had about 9 Silicon runs: loaded, not quiet. [R] build/m4.6/s8/test-mutator-a/t/times.txt

| file | c23 | c++20 | last 3 commits of the file |
|---|---|---|---|
| tests/long/memory/negative/forall_not_loop_allsame_inverted.c (moved) | 71.3 | 65.7 | e49cf210 2026-12-16 M4.6 Commit Q (question 597) (only commit) |
| tests/memory/negative/heap_loop_param_atoms_write_under_reads.c | 106.1 | 105.6 | dbd2859d 2026-11-04 M4.5d2v Part 1 (only commit) |
| tests/vlibc/negative/string_strcmp_string_wrong.c | 83.9 | 75.1 | 91cc5de9 2026-12-16 M4.6 Commit 3 (Part V, V1) (only commit) |
| tests/memory/negative/insertion_sort_array_wrong.c | 65.3 | 43.4 | 43a7754f 2026-12-04 M4.5e2 session 4 (long tier move, question 285), 577b0c06 2026-12-04 (Commit 4) |

(git log of insertion_sort_array_wrong.c lists a long-tier move, but the file is still at tests/memory/negative/ with no `timeout:` line [R: grep]; the move was of the
positive tests/long/memory/insertion_sort_array.c.) Every run produced the file's expected error line (L33 postcondition; L20 permission; L15 postcondition; L24 invariant-preserved).

Reading: all four finish in 43 to 106 s here, well under 300. The nightly's failures at 300 s are therefore a factor of 3 to 7 slower than these loaded numbers, as
for string_memcpy_string_wrong.c in session 6 (97 s measured, moved with 900). Applying the briefing's rule literally to the moved file gives ceil(3 x 71 / 300) x 300 =
300, which equals the default and would make the move pointless; I set **900** (the precedent of f052b35b) and the orchestrator may change the one `timeout:` line.
heap_loop_param_atoms_write_under_reads.c (106 s) is the slowest of the other three and the likeliest next nightly timeout; none of the other three is flagged by the nightly in the
list I was given [I: I did not read nightly-fails-by-test.txt for them].

Did the programs' Viper change in sessions 6 and 7? **Older Viper: not found** (no copy of these four under internal/pending/m4.6/ or build/m4.6; find by name). What I can
say: the tip's Viper from frozen/base (my runs) is byte-identical (sha256) to the orchestrator's `$S/base/vpr` copy for all 8 (4 programs x 2 modes) [R]; and the moved file's Viper does
not depend on its path (map/vpr identical to the pre-move base copy under tests/memory/negative/). The only commits touching these files are those in the table, all before session 6.

## Decisions for the orchestrator
1. The `timeout:` value of the moved file (900 set; rule-literal 300).
2. macro_channel_feature_posix_wrong.c (the twin) has no `_DARWIN_C_SOURCE`: leave it (it is a must-fail at L20 whose program differs from the positive only by the seeded fault) or add it for macOS parity (its twin line says "the same program").
3. Whether you want the whole `scripts/test_run_tests.py` run on frozen/a (not run).

Tools left in build/m4.6/s8/test-mutator-a/: wrap_selftest.py, wrap_selftest_darwin.py, wrap_run_tests.py (`<frozen dir> <run_tests args>`), one.sh, t/ (outputs, vpr, times).
