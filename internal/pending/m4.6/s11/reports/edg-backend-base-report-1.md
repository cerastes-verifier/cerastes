# edg-backend-base report 1 (M4.6 session 11): baseline of c220ed2e built, frozen, all base outputs in

Outcome: all done, no STOP, nothing failed. [R] every item is from commands run this session.
Ready signals: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/frozen/base/README (04:04:40Z, 2026-12-22) and /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/base/DONE (04:32:06Z).

## Build and freeze
- [R] Side worktree /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/base-wt (detached at c220ed2e; third_party/{edg,silicon,vlibc}, build/edg, build/tools are
  symlinks to $W's). Own build/cmake: CERASTES_* settings and compilers from $W's CMakeCache.txt; the only value
  that differs is CERASTES_OUTPUT_DIR=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/base-wt/build. Logs: edg-backend-base/configure.log, build.log.
- [R] ninja -j 6 cerastes cerastes-fe cerastes-vir-selftest: rc 0, 160 s.
- [R] Frozen into /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/frozen/base/ (3 binaries, SHA256SUMS OK after all runs, README). base-wt/build/env.sh = $W's
  with CERASTES_ROOT and CERASTES_INCLUDE_DIR at base-wt and CERASTES_FE and CERASTES_VERIFY at the frozen files;
  base-wt/build/{cerastes,cerastes-fe,cerastes-vir-selftest} are symlinks to them.
- [R] The binaries compile base-wt/include in: keep base-wt until you remove it
  (git -C $W worktree remove --force /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/base-wt).

## Base outputs (/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/base/, scripts run from base-wt; times in base/times.txt)
| output | result | time |
|---|---|---|
| driver-selftest.log (cerastes --selftest) | 613 checks passed, rc 0 | 14 s |
| rejections.txt (-j 3) | 4867 runs, 7021 lines, rc 0, no MISMATCH | 246 s |
| rej-out/ (rejtexts.py -j 3) | 4867 files, every run exit 2 | 232 s |
| st/ (VIR self-test, no lint) | 4802 lowering cases, 1418 rejection cases, 0 problems | 26 s |
| vpr/ (regen_vpr.py -j 3, no corpus lint) | files expected 12709, written 12709, missing 0 (12709 .map) | 1115 s |

- [R] The self-test counts equal session 10's (4,802 and 1,418).
- [R] Raw texts in rej-out/ quote base-wt paths: normalise /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/base-wt against $W when comparing.
- Lints: not run (per the briefing; the full check lints).

## Notes
- At most 3 verifier runs of mine at once; the self-test generator (no Silicon) ran beside the regeneration.
  Times are longer than session 10's because other sessions loaded the machine (load average 11 to 20).
- [R] At the end no java, z3, cerastes, ninja or python3 process has its cwd under /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/base*. Processes of other
  agents of this session (test-mutator-679, il-analyst-679) were running and were left alone.
- [R] git -C $W status shows changes under doc/, internal/decisions/ and tests/ made by others; none is mine
  (I wrote only under /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11, plus git's worktree metadata for base-wt).
