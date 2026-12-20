# edg-backend-base report 1 (session 8): baseline of 07708f61 built, frozen and all base outputs in

Outcome: all done, no STOP, nothing failed. Ready signals: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/frozen/base/README` and `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/base/DONE`. [R] everything below is from commands I ran.

## Build and freeze
- Side worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/base-wt` (detached at 07708f61; HEAD checked, third_party gitlinks equal the session worktree's submodule HEADs: edg f6ef17b2, silicon 6b540aa4, vlibc 3e4d20f8). third_party/* and build/edg, build/tools are symlinks to $W's. Own `build/cmake` (Debug, Ninja, clang-21, `CERASTES_*` settings from $W's cache, `CERASTES_OUTPUT_DIR=base-wt/build`).
- `ninja -j 6 cerastes cerastes-fe cerastes-vir-selftest`: 4 m 11 s (EDG recompiled), log `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/edg-backend-base/build.log`.
- Frozen into `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/frozen/base/` (cerastes, cerastes-fe, cerastes-vir-selftest, SHA256SUMS verified OK, README written last):
  cerastes c858f1a4576c..., cerastes-fe 02d30fb3be49..., cerastes-vir-selftest 1429d0363935... (full sums in SHA256SUMS).
- base-wt/build/env.sh = $W's with CERASTES_ROOT and CERASTES_INCLUDE_DIR at base-wt, CERASTES_FE and CERASTES_VERIFY at the frozen files; base-wt/build/{cerastes,cerastes-fe,cerastes-vir-selftest} are symlinks to the frozen files, so every script run from base-wt (and scripts/cerastes-fe.sh there) uses the frozen binaries. The binaries have base-wt/include compiled in: keep base-wt until you remove it (`git -C $W worktree remove --force /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/base-wt`).

## Base outputs (`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/base/`, every script run from base-wt)
- VIR self-test `st/`: 4701 lowering cases written, 1323 rejection cases checked, 0 problems (34 s; `st.log`). Lint `CERASTES_JOBS=1 lint_viper.py st/*.vpr`: "4701 files clean", exit 0, 708 s (`st-lint.log`). I did not run the run_tests.py harness over st/ (it starts Silicon, barred until 02:40Z, and the briefing did not ask).
- Regeneration `vpr/` (`regen_vpr.py --out ... --cerastes frozen/base/cerastes -j 3`): 12312 files expected, written 12312, missing 0, 492 s (`regen.log`, MANIFEST). Corpus lint over vpr/: "12312 files clean", exit 0, 1864 s (`vpr-lint.log`).
- `rejections.txt`: 4602 runs, 6742 lines, 0 MISMATCH, exit 0, 241 s (-j 2) (per dir: scalar/negative 1093 runs/1153 lines; memory/negative 2538/4416; vlibc/negative 162/174; annotations/negative 519/693; annotations frontend-error 290/306; `rejections.log`). `rej-out/`: 4602 files, every run exit 2, 129 s (-j 2) (`rejtexts.log`; tool: `internal/pending/m4.5f5/s4/tools/rejtexts.py rej-out build`, run from base-wt, so the texts quote base-wt paths: normalize `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/base-wt` vs $W when comparing).
- `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/base/DONE` written.

## Notes
- Lint and rejections each used at most 3 concurrent runs; the lint JVM at CERASTES_JOBS=1. Nothing of mine is still running (checked `ps`); lint/regen wrapper scripts are in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/edg-backend-base/`.
- No odd entries at $W's root from tool runs; the self-test was given an output directory as its only argument.
- No decisions needed. Waiting to be resumed for the proofs of each commit.
