# test-mutator-4, M4.6 session 3: V1's tests: the pending pins, then the runs on frozen/v1-vlibc

Read first: `build/m4.6/s3/briefings/common.md`; `build/m4.6/s3/briefings/test-mutator-2.md` §2 (V1's tests) and its
report `build/m4.6/s3/test-mutator-2-report-1.md`; the list `build/m4.6/s3/test-mutator/part-v1-tests.md`;
test-mutator-3's state file `build/m4.6/s3/test-mutator-3-state.md` (how it ran on a frozen binary: `run_tests.py`
ignores an inherited `CERASTES_VERIFY`, `build/env.sh` is authoritative, so it used a wrapper
`build/m4.6/s3/test-mutator-3/run_q.py` that sets `VERIFY_COMMAND`); record 0075 items 12 to 14 and question 616; the
V1 build report `build/m4.6/s3/edg-backend-v1b-report-1.md` (refusals, tags). **Your files:** `tests/`, the harness,
`scripts/viper_mutate.py`. Role name: `test-mutator-4`. **You hold the `run_tests.py` runner** (test-mutator-3 has handed
it back). Machine share: 5 (a mutation lane of test-mutator-3 may still run at 4).

**The binary:** `build/m4.6/s3/frozen/v1-vlibc/` (sha256 of `cerastes` `b058a1e6…`): V1's encoder on top of the 597
lift, built in `.claude/worktrees/m4.6-vlibc`, reading the vlibc clone `/home/mborland/Documents/cerastes/vlibc` (its
working tree at `m4.6-v` `3e4d20f`, header identical to `fd179cd`) as vlibc, so `<string.h>` is the shim. Never use
`build/cerastes`. For the native compiles (`native-ok`), the vlibc include directory the harness uses must be the
clone's (`CERASTES_VLIBC_DIR`): make your wrapper set it, and say how.

1. **The pending files.** The lint-owner's fix for a string call sharing a full expression with another call is in
   the tree: move `string_strcmp_and_strlen.c` and its twin (V21, T35) from
   `build/m4.6/s3/test-mutator/pending/tests/vlibc/` into the tree (`sed` their `twin:` paths). Write the pins whose tags
   were unknown (R7, R8: a user definition of a reserved name; R10: the fortified-glibc pin, `platform: linux` if it
   is), reading each tag and line from a no-Silicon probe on `frozen/v1-vlibc` (the regeneration hook); say which.
   S61 (c)'s fixtures in `tests/viper-smoke/memory/s61_c_*.vpr` (22, entered by test-mutator; one vacuity twin derived,
   `s61_c_strcmp_vacuity_fail.vpr`, never run) are run too.
2. **The runs:** every V1 file (`tests/vlibc/string_*`, `tests/vlibc/negative/string_*`, the `s61_c_*.vpr`), both
   modes, `-j 5`, timed (per file). Every verdict as its `expect:` line says. **Report at once by message:** a twin
   that verifies (a possible wrong verification: above all `s61_c_strcmp_vacuity_fail.vpr`); and **any file over 120 s**
   (the plan's stop rule), with its time, its shape (which calls, over arrays, ranges or string parameters) and the
   load. Corrections of a new test's `expect:` line only as question 160 allows, each with its reason.
3. `run_tests.py --check-headers` on them; `viper_mutate.py` on the new must-fail twins in a private `--vpr-dir`
   (share 4): each new check row killed, survivors listed with a reason.
Report `build/m4.6/s3/test-mutator-4-report-1.md` (outcome first; the timing table sorted by time) and hand back.
