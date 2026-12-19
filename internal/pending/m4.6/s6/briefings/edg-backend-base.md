# edg-backend-base (M4.6 session 6): the baseline at the branch tip, then Commit 6's proofs

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s6`). Role `edg-backend-base`: report
`$S/edg-backend-base-report-<k>.md`, state `$S/edg-backend-base-state.md`, scratch `$S/edg-backend-base/`. **Machine
share: 3 verifier runs; builds `-j 6`.** You edit nothing under `$W/src`, `$W/tests`, `$W/scripts`, `$W/internal`.

**Why.** Every proof of this session compares against the branch tip `cfe85aa1` (Commit 5, `e51c70e7`, plus the
self-test fix `dc7d606b` and the session-5 close, which changed no code). The session worktree holds Part C2
uncommitted, so the baseline is built from a side worktree of the tip. Another agent (edg-backend-c2) freezes C2 at
the same time and writes its outputs into `$S/c2/` (`$S/frozen/c2/README` = freeze ready, `$S/c2/REGEN_DONE`,
`$S/c2/ALL_DONE`).

1. **The side worktree** `$S/base-wt`: `git -C $W worktree add --detach $S/base-wt cfe85aa1`; symlink its
   `third_party/*` and `build/edg`, `build/tools` (and whatever else `build/env.sh` names that is not built by CMake)
   to `$W`'s; configure its own `build/cmake` from `$W/build/cmake/CMakeCache.txt`'s `CERASTES_*` settings with its
   own output paths (session 5 did this for `fix5-wt` and `c1c-wt`; `git status` there errors on the symlinked
   submodules: take diffs against `git show cfe85aa1:<path>`). Build `cerastes cerastes-fe cerastes-vir-selftest`
   (not under `$W`'s build lock: it is a separate build directory). Freeze into `$S/frozen/base/` with sha256 and a
   README. The binaries compile the worktree's `include/` path in: keep `base-wt` until the orchestrator removes it.
2. **Base outputs** into `$S/base/`: the VIR self-test (`st/`, 0 problems expected) and its lint (`CERASTES_JOBS=1
   python3 scripts/lint_viper.py`, 0 refused expected: this is the base lint, the oracle of the lint audit); the
   regeneration of every test (`vpr/`, `scripts/regen_vpr.py --cerastes $S/frozen/base/cerastes -j 3`); the corpus
   lint over it (0 refused expected); `rejections.py` (`rejections.txt`) and the raw outputs for
   `internal/pending/m4.5f5/s4/tools/rejtexts.py` (`rej-out/`). Run the scripts from `base-wt` (the tip's scripts).
3. **The proofs of Commit 6** (when `$S/c2/ALL_DONE` exists; if it does not yet, report 1 and hand back, and the
   orchestrator resumes you). Pre-registered outcomes (anything else: report it as a STOP, change nothing):
   - **VIR self-test:** no case of the base differs (`.vpr` and map); the only new files are the cases of
     `src/viper/selftest_cases69.inc` (C2's `ro_*` cases).
   - **Regeneration** (`scripts/vprdiff.py`): every program in both is byte-identical (Viper and map); the only new
     programs are the `tests/memory/**/const_array_*` tests and `tests/memory/negative/lit_recursion_own_literal_keeps_alarm.c`
     (in both modes where the test runs both); nothing only in the base.
   - **Rejections** (`rejections.py --base $S/base/rejections.txt`): 0 MISMATCH; removed only
     `tests/memory/negative/array_reject_const_array.c` (both modes); changed only
     `tests/memory/negative/global_array_reject_qualifiers.c` [c23] (its L11 `const` row gone, L12 and L13 keep tag and
     line); added only C2's new rejection pins.
   - **Raw texts** (`rejtexts.py`, by file, line and tag of every `error #` line, and by text): beside the two above,
     text-only changes are allowed only in `array_rows_reject_const`, `static_local_const`,
     `reject_struct_static_const_local` and `global_array_reject_qualifiers` (session 5's list, c2c report §4).
     **Normalize the worktree path** (`$S/base-wt` versus `$W`) before comparing: texts that quote
     `include/cerastes.h` or a test's path differ by it alone (session 5 saw 30 such files).
4. Report (`-report-2.md` if you handed back after step 2) and hand back: each proof's numbers and the lists.
