# test-mutator-6, M4.6 session 3: V2's tests (record 0075 item 15) and the harness's new option

Read first: `build/m4.6/s3/briefings/common.md`; record 0075 item 15 with its block "As designed"; `build/m4.6/s3/GO-V2`;
the design `build/m4.6/s3/part-v2-encoder.md` (§1.3 the attacks, §3 the option, §7 the tests it needs); the build
report `build/m4.6/s3/edg-backend-v2b-report-1.md` (its probes in `build/m4.6/s3/edg-backend-v2b/`); the vlibc-owner's
report `build/m4.6/s3/vlibc-owner-2-report-1.md` (each body's time; **a `memcmp` fault seeded in the invariant or the
result does not finish in 280 s: seed a fast one, the measure failed in 91 s**); vlibc's `src/string.c` (`git -C
/home/mborland/Documents/cerastes/vlibc show 3e4d20f:src/string.c`). **Your files:** `tests/`, the harness
(`scripts/run_tests.py`, `scripts/test_run_tests.py`), `scripts/viper_mutate.py`. Role name: `test-mutator-6`. **Write
only** (test-mutator-4 holds the `run_tests.py` runner); probes through the regeneration hook (no Silicon) on
`build/m4.6/s3/frozen/v2p/` when it exists (an m4.6 build that reads the new vlibc pin `3e4d20f` and whose compiled-in
fixture directory is this worktree's `tests/vlibc/negative`; being built now: wait for its README), share 1.

1. **The include test:** `tests/vlibc/string_src.c` (C23 only, `// mode: c23`): `#include <../src/string.c>`, verified
   (95 s measured: if your clean timing later shows over 120 s, the orchestrator decides `tests/long/`).
2. **Must-fail twins** (invariant 2), one per body, under `tests/vlibc/negative/` (directly in it: the option's
   compiled-in directory), each a copy of one `vlibc_` body with one seeded fault that fails fast, with
   `// verify-options: --cerastes_verify_selftest=vlibc_source_fixture`, one error at one line for one cause.
3. **Pins** of the path rule and the definition rules (one cause each, the text from a probe): a user file defining
   `vlibc_strlen` outside the vlibc tree; a C++ unit including `<../src/string.c>`; a standard name defined (`strlen`);
   a `static` or `inline` `vlibc_` definition in a twin; a contract repeated differently; a second conversion of a
   `void *` parameter; a conversion to `unsigned char *`; a twin outside `tests/vlibc/negative` run with the option
   (exit 2: if the harness cannot express it, a `test_run_tests.py` case instead).
4. **The harness:** add `--cerastes_verify_selftest=vlibc_source_fixture` to `run_tests.py`'s allowed
   `verify-options` with its `test_run_tests.py` case, as the other self-test hooks are (the design §3.4).
Write the list first (`build/m4.6/s3/test-mutator/part-v2-tests.md`), then the files; `run_tests.py --check-headers` on
them. Report `build/m4.6/s3/test-mutator-6-report-1.md` and hand back.
