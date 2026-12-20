# test-mutator-c (M4.6 session 8): the owner's defaults for questions 3 and 4 (CI timeouts, ubuntu-24.04)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s8`). Role `test-mutator-c`: report `$S/test-mutator-c-report-<k>.md`,
state `$S/test-mutator-c-state.md`, scratch `$S/test-mutator-c/`. **Machine share: 5 verifier runs, `run_tests.py` only
when the orchestrator's go file `$S/go-test-mutator-c-runner` exists.** Your files: the two tests moved below (old and
new paths), any `twin:` line naming them, `scripts/ci_toolchains.toml` (the ubuntu-24.04 profile's exclusions only).

**Why.** The nightly 50490091122 (the orchestrator's sorted list `$S/ci/nightly-fails-by-test.txt`, raw logs
`$S/ci/nightly-failed.log`) failed on Silicon timeouts at the driver's 300 s on GitHub's runners and on two ubuntu-24.04
differences. The owner was asked (questions 3 and 4 of 2026-12-20 ~02:50Z); the orchestrator's go for this briefing
means the answer (or its 15-minute default) is (a) for both:
1. **Question 3 (a):** move `tests/memory/negative/heap_loop_param_atoms_write_under_reads.c` (timed out in 7 of 10
   nightly runs; 106 s per mode here under load) and `tests/vlibc/negative/string_strcmp_string_wrong.c` (3 of 10; 84 /
   75 s) to the long tier (`tests/long/memory/negative/`, `tests/long/vlibc/negative/`) with `// timeout: 900`, their
   `expect:` lines unchanged (keep each `expect:` line's L number valid: session 7's sibling removed a blank line to
   make room for the `timeout:` line), every `twin:` line naming them updated (a positive whose only twin moves keeps
   another twin outside the long tier if `--check-headers` asks for one; say what you did). Follow `git show
   f052b35b` (message and diff) and your sibling's move of `forall_not_loop_allsame_inverted.c` in this session's
   working tree.
2. **Question 4 (a):** two profile exclusions for `ubuntu-24.04` in `scripts/ci_toolchains.toml`, beside its three
   existing ones and in their form, each with its reason: `tests/vlibc/negative/string_reject_fortified.c` in `c23` and
   `c++20` (glibc 2.39 also fortifies `strcpy`, so a third `annotation_reserved_library` appears at the shim's line 72;
   still a rejection) and `tests/memory/negative/matrix_row_truth_const_assert_c_linux.c` in `c23` (glibc 2.39's
   `assert` is not glibc 2.43's C23 form, so `array_address_null_test` appears where `unsupported_expression` is expected;
   still a rejection). Quote the nightly's lines for each in your report. Validate the file the way CI does
   (`scripts/ci_profile.py` / `scripts/check_parts.py`: find the validation command and run it).
Proofs: `run_tests.py --check-headers` (whole tree), `python3 scripts/check_parts.py verify`, and once the runner is
yours, the two moved files once each through the long tier (`--long`, frozen binaries `$S/frozen/a/`, wrapper
`$S/test-mutator-a/wrap_run_tests.py`), timed. Report 1 and hand back.
