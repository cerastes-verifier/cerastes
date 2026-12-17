# edg-backend-v2c report 1: the baseline at 879d402d is written (2026-12-17 12:51 UTC)

Outcome: `build/m4.6/s4/base/` is complete; `base/bin/README` was written last (12:50:32Z). Counts equal session 3's Commit 3 figures [R].

| Part | Command (cwd base-wt, `. build/env.sh`) | Exit | Counts | Time |
|---|---|---|---|---|
| worktree | `git worktree add --detach build/m4.6/s4/base-wt 879d402d`; empty `third_party/{edg,silicon,vlibc}` replaced by symlinks to the m4.6 worktree's (vlibc at 3e4d20f [R: `git -C third_party/vlibc log -1`]); `build/edg`, `build/tools` symlinked; own `build/env.sh` (sed of the worktree's: ROOT, INCLUDE_DIR, FE, VERIFY) | 0 | - | - |
| build | cmake configure with bootstrap.sh's arguments (lines 482-487: Debug, Ninja, clang-21, `CERASTES_OUTPUT_DIR=base-wt/build`, `CERASTES_VLIBC_DIR` = the m4.6 worktree's `third_party/vlibc`), then `flock build/m4.6/build.lock cmake --build base-wt/build/cmake -j 8`. Not `bootstrap.sh --build-only` (it would write stamps through the symlinks into the m4.6 worktree's build/); same method as session 3's audit-c3. | 0 | 117 steps; 30 warnings, all under third_party/edg, none in src/ | 1m02s |
| selftest | `base/bin/cerastes --selftest` (run from base-wt) | 0 | 264 checks passed | s |
| `bin/` | 3 binaries copied, `cerastes-fe.sh` (ROOT = base-wt, exec = base/bin/cerastes-fe), README with sha256 | 0 | cerastes 762f3893..., cerastes-fe 3bba7f11..., cerastes-vir-selftest 7ceff375... | - |
| `vpr/` | `python3 scripts/regen_vpr.py --out base/vpr --cerastes base/bin/cerastes -j 8` | 0 | expected 11322, written 11322, missing 0 (session 3's Commit 3: 11322) | 136 s (2m40 wall) |
| `selftest/` | `base/bin/cerastes-vir-selftest base/selftest` | 0 | 4487 lowering cases written, 1205 rejection cases checked, 0 problems (c3: 4487 / 1205) | 13 s |
| `rejections.txt` | `python3 scripts/rejections.py base/rejections.txt --bin-dir base/bin -j 8` | 0 | 4245 runs, 6367 lines (c3: 4245 / 6367); no MISMATCH (the vlibc path is the real one, as in the worktree) | 66 s |
| `rej-out/` | `python3 internal/pending/m4.5f5/s4/tools/rejtexts.py base/rej-out base/bin -j 6` | 0 | 4245 runs, 4245 files, all exit 2 | 59 s |

Logs: `base/regen.log`, `selftest.log`, `rejections.log`, `rej-out.log`, `build/m4.6/s4/base-build/{configure,build}.log`. Vlibc path normalisation: not needed (the maps name the m4.6 worktree's `third_party/vlibc`, the same path v2c's maps will name). No processes left running. Next: section 1 (the fix), then the proofs.
