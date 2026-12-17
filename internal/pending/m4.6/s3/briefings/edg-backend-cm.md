# edg-backend-cm, M4.6 session 3: assemble and prove Commit M's tree (the macro-channel fix, without V1 and V2)

Read first: `build/m4.6/s3/briefings/common.md`; decision `internal/decisions/0011-verify-driver.md` item 4's sub-item "No
program macro inside a trusted file"; the build reports `build/m4.6/s3/edg-backend-m2-report-1.md` and
`build/m4.6/s3/edg-backend-m3-report-1.md` (every hunk of the fix, with file:line). Role name: `edg-backend-cm`. Machine
share 2. Every Silicon run under `setsid timeout`; after any run check `ps` and kill leftovers by process group (the owner's
rule).

**Why.** The owner ordered the macro-channel fix (question 624) committed before V1 and V2. The commits are cut in order: Q
(the 597 lift; its tree is `refs/tmp/m4.6-s3-cq`), then M = Q + the fix, then V1, then V2. The m4.6 worktree holds all four
mixed. Commit M's tree has never existed: you assemble it and prove it builds and changes no existing program.

**Where.** The worktree `build/m4.6/s3/audit-cm` (detached at `refs/tmp/m4.6-s3-cq`, Commit Q's tree; `third_party/edg` and
`silicon` symlinked, `third_party/vlibc` an exported copy of the pinned `1636715` (Q and M keep the old pin), `build/edg` and
`build/tools` symlinked). Edit ONLY in this worktree; read the m4.6 worktree (`W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`).
Never commit; never touch the m4.6 worktree's files.

**Commit M's changes on top of Q** (the fix's files in the m4.6 worktree also carry V1 and V2: take only M's part):
- Whole files from `$W`: `cmake/EdgFrontEnd.cmake`, `scripts/check_edg_config.sh`, `src/backend/macro_channel.h`,
  `src/backend/edg_il.h` (if its only change since `31ca9b27` is M's guard: check with `git -C $W diff 31ca9b27 -- <file>`),
  `src/backend/CMakeLists.txt` (same check), `internal/decisions/0011-verify-driver.md`.
- `src/backend/macro_channel.cpp`: the **V2-free form** `build/m4.6/s3/m-only/macro_channel.cpp` (the marked V2 block's two
  functions return `false`; it must not reference `seq_in_vlibc_source_file`).
- Hunks onto Q's version (Q's file is what the worktree has now): `src/backend/encode.cpp` (M's two hunks: the include near
  line 43 and the call in `verify_encode`; NOT the V2 S1 hunk `byte_param_in_*`), `src/backend/diagnostics.def` (M's tag
  lines), `src/driver/selftest.cpp` (M's classifier checks), `internal/il-inventory.md` and `internal/encoding.md` (M's
  sections only, as edg-backend-m3 left them). Take them from `git -C $W diff refs/tmp/m4.6-s3-v2 -- <file>` (the v2
  snapshot predates M), dropping any hunk that is not M's; apply with `git apply --3way` or by hand.
- Tests and examples from `$W` (copy): `tests/annotations/negative/macro_channel_*`, `tests/annotations/macro_channel_*`,
  `tests/annotations/headers/macro_channel_inject.h`, `doc/modules/ROOT/examples/verifying/macro_in_system_file_*.c`. NOT
  `tests/vlibc/**` (they need V1's `<string.h>` or V2's sources), and not the harness (`scripts/run_tests.py`,
  `test_run_tests.py`, `viper_mutate.py`).
- Pages from `$W`: the paragraph `[[macro-in-system-file]]` of `doc/modules/ROOT/pages/verifying.adoc` and its example include,
  and the one added sentence of `doc/modules/ROOT/pages/error-messages.adoc` (take only those hunks: the other differences of
  those files are not M's).
- `internal/pending/m4.6/s3/part-m-encoder.md` (copy from `$W`).

**Prove** (in `audit-cm`, with its own build directory `build/cmake`; configure it as the m4.6 build is configured, with
`CERASTES_VLIBC_DIR` = this worktree's `third_party/vlibc` (1636715) and the include dir this worktree's `include/`; write a
`build/env.sh` for it; a full EDG rebuild is expected (the configuration option), `-j 8` under `flock
$W/build/m4.6/build.lock`):
1. The build, warnings none in `src/`; `scripts/format.sh --check`; `scripts/check_edg_config.sh`.
2. `cerastes --selftest`; the VIR self-test, byte-identical to `$W/build/m4.6/s3/q3/selftest`.
3. `scripts/regen_vpr.py` over this worktree's tests and examples (`--cerastes` its own binary): every program also in
   `$W/build/m4.6/s3/base/vpr` or `q2/vpr` byte-identical (the new `forall_not_*` tests compare with `q2/vpr`); the
   macro-channel pins write no Viper (refused).
4. `scripts/rejections.py` against `$W/build/m4.6/s3/base/rejections.txt`: only the `forall_not_reject_*` (Q's) and the
   `macro_channel_*` pins (M's, each at its `expect:` line) added; nothing changed or removed.
5. The fix's probes `$W/build/m4.6/s3/orch-z01/z01_stdio_inject.c`, `z05_*.c`, `m09`, `m10` refused; the feature-macro
   tests accepted (hook, no Silicon), and the z01 probe and one feature-macro test run to the end with Silicon.
6. `git -C build/m4.6/s3/audit-cm status --short` and `git diff --stat` listed in the report: the exact set of files changed.
Freeze `build/m4.6/s3/frozen/cm/` (README with sha256 last). Report `build/m4.6/s3/edg-backend-cm-report-1.md` (outcome
first), state `build/m4.6/s3/edg-backend-cm-state.md`; hand back. Never call the advisor.
