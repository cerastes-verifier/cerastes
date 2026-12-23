# edg-backend-base report 1 (session 10): baseline of 6e27aaf7 built, frozen, all base outputs in

Outcome: all done, no STOP, nothing failed. [R] everything is from commands I ran. Ready signals: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/frozen/base/README (written 19:32Z) and /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/base/DONE.

## Build and freeze
- Side worktree /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/base-wt (detached at 6e27aaf7, HEAD checked; third_party/{edg,silicon,vlibc}, build/edg, build/tools are symlinks to $W's; own build/cmake: Debug, Ninja, clang-21, CERASTES_* from $W's cache, CERASTES_OUTPUT_DIR=base-wt/build; log edg-backend-base/configure.log).
- ninja -j 6 cerastes cerastes-fe cerastes-vir-selftest: 67 s, 118 steps (edg-backend-base/build.log).
- Frozen into /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/frozen/base/ (3 binaries, SHA256SUMS OK, README). base-wt/build/env.sh = $W's with CERASTES_ROOT/INCLUDE_DIR at base-wt, CERASTES_FE/VERIFY at the frozen files; base-wt/build/{cerastes,cerastes-fe,cerastes-vir-selftest} symlink to them. The binaries compile base-wt/include in: keep base-wt until you remove it (git -C $W worktree remove --force /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/base-wt). Note: git status inside base-wt errors (third_party symlinks), harmless.

## Base outputs (/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/base/, scripts run from base-wt; driver edg-backend-base/run_all.sh; times in base/times.txt)
- VIR self-test st/: 4802 lowering cases written, 1418 rejection cases checked, 0 problems (14 s). Session 9's close said 4,802 / 1,418: equal. Lint (CERASTES_JOBS=1): "4802 files clean", rc 0, 253 s.
- Regeneration vpr/ (-j 2): 12696 files expected, written 12696, missing 0 (477 s). Session 9's start was 12380: +316 files = session 9's tests. Corpus lint: "12696 files clean", rc 0, 1452 s.
- rejections.txt: 4731 runs, 6873 lines, rc 0, 172 s (-j 2). rej-out/: 4731 files, every run exit 2, 217 s (-j 1). Raw texts quote base-wt paths: normalize /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/base-wt vs $W when comparing.
- Driver self-test (cerastes --selftest, tool paths compiled in): "selftest: 302 checks passed", rc 0, 8 s (base/driver-selftest.log).
- base/DONE written.

## Notes
- At most 3 verifier runs live at once (lint 1 + regen 2; lint 1 + rejections 2; lint 1 + rejtexts 1).
- Orchestrator message mid-run (c2 differential): c2 regen from $W finished at rc 1 after 655 s (expected: the refused pair has no Viper); its rejections run was then stopped on the orchestrator's order (c3 replaces c2), process group killed, ps shows no java/z3/cerastes of mine. The c2 partial outputs under /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c2/ are moot and not analysed.
