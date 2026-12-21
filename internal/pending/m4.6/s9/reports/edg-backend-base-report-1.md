# edg-backend-base report 1 (session 9): baseline of e27bfed6 built, frozen, all base outputs in

Outcome: all done, no STOP, nothing failed, no decision needed. [R] everything is from commands I ran. Ready signals: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9/frozen/base/README and /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9/base/DONE.

## Build and freeze
- Side worktree /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9/base-wt (detached at e27bfed6, HEAD checked; third_party/{edg,silicon,vlibc} and build/{edg,tools} symlinks to $W's; own build/cmake: Debug, Ninja, clang-21, CERASTES_* settings from $W's cache, CERASTES_OUTPUT_DIR=base-wt/build; configure log edg-backend-base/configure.log).
- ninja -j 6 cerastes cerastes-fe cerastes-vir-selftest: 65 s, 118 steps (edg-backend-base/build.log).
- Frozen into /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9/frozen/base/ (cerastes, cerastes-fe, cerastes-vir-selftest, SHA256SUMS verified OK, README). base-wt/build/env.sh = $W's with CERASTES_ROOT and CERASTES_INCLUDE_DIR at base-wt and CERASTES_FE/CERASTES_VERIFY at the frozen files; base-wt/build/{cerastes,cerastes-fe,cerastes-vir-selftest} are symlinks to the frozen files. The binaries compile base-wt/include in: keep base-wt until you remove it (git -C $W worktree remove --force /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9/base-wt).

## Base outputs (/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9/base/, scripts run from base-wt)
- VIR self-test st/: 4701 lowering cases written, 1323 rejection cases checked, 0 problems (13 s; st.log). Counts equal session 8's. Lint (CERASTES_JOBS=1, st/*.vpr): "4701 files clean", exit 0, 261 s (st-lint.log).
- Regeneration vpr/ (regen_vpr.py --out base/vpr --cerastes frozen/base/cerastes -j 2): 12380 files expected, written 12380, missing 0, 534 s (regen.log, MANIFEST). Session 8's was 12312: +68 files = the tests/docs added by session 8's close. Corpus lint (lint_viper.py on the directory vpr/, CERASTES_JOBS=1): "12380 files clean", exit 0, 1434 s (vpr-lint.log).
- rejections.txt: 4602 runs, 6742 lines, exit 0 (-j 1, 450 s; rejections.log). rej-out/: 4602 files, every run exit 2 (rejtexts.py rej-out build -j 2, 162 s; rejtexts.log). Counts equal session 8's (4602 / 6742). The texts quote base-wt paths: normalize /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9/base-wt vs $W when comparing.
- base/DONE written.

## Notes
- Lint, regen and rejections were run at -j 1 or 2 so that at most 3 verifier runs were live at once (the share); scripts in /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9/edg-backend-base/phase{1,2,3,4}.sh.
- Nothing of mine is running (checked ps: no lint_viper/regen/rejections/java/z3 of mine). git status at $W shows only other agents' edits; no odd entries from the self-test (it was given an output directory).
- Waiting to be resumed for the proofs of each commit.
