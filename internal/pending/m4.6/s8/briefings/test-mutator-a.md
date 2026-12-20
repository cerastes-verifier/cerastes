# test-mutator-a (M4.6 session 8): Commit A's tests (the macOS CI fix) and the CI timeouts

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s8`). Role `test-mutator-a`: report
`$S/test-mutator-a-report-<k>.md`, state `$S/test-mutator-a-state.md`, scratch `$S/test-mutator-a/`. **Machine share: 5
verifier runs, and only once the orchestrator says the session's one `run_tests.py` runner is yours** (the
orchestrator's own background runner holds it until about 02:15Z; ask with a message or wait for the go in
`$S/go-test-mutator-a-runner`). Your files: the tests named below, their `twin:` partners' header lines that name a
moved path, `scripts/test_run_tests.py` (step 4). Nothing else.

**Why.** CI is red. The nightly 50490091122 (`506c145d`, the first nightly in parts) and run 50435915072 (macOS) failed
for these causes, all fail closed (no wrong verdict): the orchestrator's sorted list is
`$S/ci/nightly-fails-by-test.txt` (raw logs `$S/ci/nightly-failed.log`). Session 7's macOS diagnosis:
`internal/pending/m4.6/s7/mac/edg-backend-mac-report-1.md` sections (3) and (4). The owner's answers:
`internal/questions.md` 656, 660, 661.

1. **Answer 660:** in `tests/vlibc/negative/string_cxx_reject_user_restrict.cpp` and
   `string_cxx_reject_user_restrict_definition.cpp`, spell the program's `__restrict` as `__restrict__` (xnu's
   `<sys/cdefs.h>` defines `__restrict` as nothing in C++, so on macOS the programs had no `restrict`); the line stays
   L9, no `expect:` change; add one sentence to each Pins line saying why `__restrict__`.
2. **Answer 661:** in `tests/annotations/macro_channel_feature_posix.c`, `#define _DARWIN_C_SOURCE 1` (under
   `#ifndef`) after the `_POSIX_C_SOURCE` block, with a comment (Apple's `<stdlib.h>` hides `quick_exit` at a bare POSIX
   level in C++, and Homebrew GCC's libstdc++ `<cstdlib>` uses it); no `expect:` change; one sentence in the Pins line.
   If on this platform the verifier refuses the new define in either mode, report it and use the report's fallback
   (keep the `_POSIX_C_SOURCE` define out of C++ builds on `__APPLE__`) instead.
3. **Answer 656:** `tests/memory/negative/forall_not_loop_allsame_inverted.c` timed out again at 300 s (the nightly:
   `ubuntu-26.04-clang20-gcc15` and `ubuntu-26.04-gcc15-build`, C23): move it to `tests/long/memory/negative/` with a
   `// timeout:` line (the time you measure, about three times over, rounded up to a multiple of 300, at most 1800), its
   `expect:` lines unchanged, every `twin:` line that names it updated, `run_tests.py --check-headers` over both trees
   clean. Follow session 6's move `git show f052b35b` (message and diff) as the pattern.
4. **The driver's macOS define** (record 0075 item 14 as amended this session: on macOS the driver's EDG command gets
   `-D_FORTIFY_SOURCE=0` after `-D__CERASTES__=1`; elsewhere nothing): one case in `scripts/test_run_tests.py` beside the
   one at about line 20888 that reads `--cerastes_print_edg_command`: the word is present when `sys.platform ==
   "darwin"` and absent otherwise, for `c23` and `c++20`. It fails on Linux against no binary; it is run once the
   orchestrator gives you the frozen binary of Commit A (`$S/frozen/a/`): `python3 scripts/test_run_tests.py` with
   that binary in its environment (say how).
5. **Time, do not move** (the orchestrator decides from your numbers): once the runner is yours, run each of these once
   on the tip's binary (`$S/frozen/base/cerastes` when its README exists, else ask), both modes, timed:
   `tests/memory/negative/heap_loop_param_atoms_write_under_reads.c`, `tests/vlibc/negative/string_strcmp_string_wrong.c`,
   `tests/memory/negative/insertion_sort_array_wrong.c`, and the moved file of step 3. For each, give `git log -3
   --format='%h %ad %s' --date=short` of the file and say whether its program's Viper changed in sessions 6 and 7 (the
   orchestrator's base regeneration will be in `$S/base/vpr/` for the tip; for older Viper, use any copy you find under
   `internal/pending/m4.6/` or say "not found").
Report 1 (steps 1 to 3 and 5; step 4 written, not run) and hand back.
