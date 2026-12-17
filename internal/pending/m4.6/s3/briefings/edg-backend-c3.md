# edg-backend-c3, M4.6 session 3: assemble and prove Commit 3's tree (V1 on top of Q and M, without V2)

Read first: `build/m4.6/s3/briefings/common.md`; record 0075 items 12 to 14 and their block "Items 12 to 14 as built (session
3, V1 …)" (in the m4.6 worktree's `internal/decisions/0075-chars-and-strings.md`); `build/m4.6/s3/edg-backend-cm-report-1.md`
(how Commit M's tree was assembled; follow the same method); `build/m4.6/s3/edg-backend-v1d-report-1.md` (V1's own proofs).
Role name: `edg-backend-c3`. Machine share 2. Every Silicon run under `setsid timeout`; after any run, `ps` and kill leftovers
by process group (the owner's rule). `W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`.

**Why.** Commits are cut in order: Q (the 597 lift), M (the macro-channel fix, the owner's order, question 624), 3 (V1: a
byte-range library routine, `restrict` on a library declaration, vlibc's `<string.h>`), 4 (V2, next session). Commit 3's tree
has never existed: you assemble it in `build/m4.6/s3/audit-c3` and prove it.

**Where.** `build/m4.6/s3/audit-c3`, detached at `refs/tmp/m4.6-s3-v1d` (= the 597 lift's audited q3 + V1 with Audit V1's
fixes, built and proven as `frozen/v1d`; gitlink vlibc `3e4d20f`; `third_party/{edg,silicon,vlibc}` symlinked to the m4.6
worktree's, whose vlibc checkout is at `3e4d20f`; `build/edg`, `build/tools` symlinked). Edit only there; never commit.

**Layers to add onto v1d** (each file decided by these rules; list every file and its source in the report):
1. **M** (Commit M's tree is `build/m4.6/s3/audit-cm`: take M's part from `git -C audit-cm diff` and its new files, i.e. what
   audit-cm changed against `refs/tmp/m4.6-s3-cq`): whole files `cmake/EdgFrontEnd.cmake`, `scripts/check_edg_config.sh`,
   `src/backend/macro_channel.{h,cpp}` (audit-cm's V2-free form), `src/backend/CMakeLists.txt`, `src/backend/edg_il.h`,
   `internal/decisions/0011-verify-driver.md`, the `tests/annotations/**/macro_channel_*` files, the header, the doc examples,
   `internal/pending/m4.6/s3/part-m-encoder.md`; hunks (onto v1d's versions) of `encode.cpp` (M's two), `diagnostics.def`,
   `src/driver/selftest.cpp`, `internal/il-inventory.md`, `internal/encoding.md`, `verifying.adoc`, `error-messages.adoc`.
   **edg-backend-m4 is changing audit-cm's `macro_channel.cpp` and `selftest.cpp` now** (a classifier repair, frozen as
   `frozen/cm2`): take those two from audit-cm only after `build/m4.6/s3/edg-backend-m4-report-1.md` exists.
2. **Q's files that changed after q3**: the lint (`scripts/lint_viper.py`, `scripts/test_lint_viper.py`,
   `scripts/testdata/part_q/`, `part_s/`) as they stand in `$W` when you assemble (a lint round is running: take them last,
   and say at what time); `tests/memory/forall_not_*` and `tests/memory/negative/forall_not_*` exactly as in `$W` (including
   that `tests/memory/negative/forall_not_loop_allsame_no_stop.c` is gone).
3. **V1's test and script changes after v1d**, from `$W`: every file under `tests/vlibc/`, `tests/long/vlibc/`,
   `tests/viper-smoke/memory/s61_c_*`, `scripts/vlibc_contracts.py`, `scripts/test_vlibc_contracts.py`,
   `scripts/testdata/library_fixture/` that differs from v1d **except V2's**: V2's are every file whose name contains
   `string_src` (`tests/vlibc/string_src.c`, `tests/vlibc/negative/string_src_*`), `tests/vlibc/negative/user_tree/`,
   any file that includes `<../src/` or carries `vlibc_source_fixture` (check with grep: e.g.
   `tests/vlibc/negative/string_macro_while_src.c`). Deleted or moved files (the long-tier moves, the renamed
   `string_reject_byte_range_void_expr.c`, the left-out `strcmp_and_strlen` forms, the removed
   `s61_c_strcmp_vacuity_fail.vpr`): reproduce the deletions. `scripts/check_vlibc_headers.sh`: v1d's version (its newer
   change is V2's). The harness (`scripts/run_tests.py`, `test_run_tests.py`, `viper_mutate.py`, `mutate.py`,
   `regen_vpr.py`, `rejections.py`): leave at v1d's; a test-mutator makes the harness cut.
4. `src/` must then equal: v1d's `src` + M's hunks (nothing of V2: no `vlibc_source_definition`, no `byte_param_in_*`, no
   `vlibc_source_fixture` option, no `seq_in_vlibc_source_file`). Show `git diff refs/tmp/m4.6-s3-v1d -- src` = M's hunks only.

**Prove** (own `build/cmake` configured like the m4.6 build but with this worktree's `include/` and
`third_party/vlibc`, and its own `build/env.sh`; `flock $W/build/m4.6/build.lock`, `-j 8`):
1. Build clean (no warnings in `src/`); `scripts/format.sh --check`; `scripts/check_edg_config.sh`.
2. `cerastes --selftest`; the VIR self-test byte-identical to `$W/build/m4.6/s3/q3/selftest`.
3. `scripts/regen_vpr.py --cerastes <its binary>` over this worktree's tests and examples; `vprdiff` against
   `$W/build/m4.6/s3/v1d/vpr` (normalise the vlibc path prefix as v1d's report did) and against `$W/build/m4.6/s3/m2/vpr`:
   every program present in both byte-identical; list the rest.
4. `scripts/rejections.py` against `$W/build/m4.6/s3/v1d/rejections.txt`: list added / changed / removed (expected: the M
   pins added; the moved and renamed files as moves).
5. `scripts/vlibc_contracts.py check` with `tests/vlibc/trusted_contracts.txt`, `scripts/test_vlibc_contracts.py`,
   `scripts/check_vlibc_headers.sh` (v1d's), `python3 scripts/vlibc_tree.py check` (say what it says about the pin).
6. Hook probes: `$W/build/m4.6/s3/orch-z01/m04_return_macro_direct.c` refused; the M vlibc pins
   `tests/vlibc/negative/string_macro_*` (not `_while_src`) at their lines.
Freeze `build/m4.6/s3/frozen/c3/`. Report `build/m4.6/s3/edg-backend-c3-report-1.md` (outcome first, every file and its
source), state `build/m4.6/s3/edg-backend-c3-state.md`; hand back. Never call the advisor.
