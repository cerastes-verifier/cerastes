# edg-backend report 1 (M4.6 session 2): the baseline is in (`build/m4.6/s2/base/`), at 7246a705; nothing is wrong

Outcome [R]: all five parts done, every exit 0, every count equal to session 1's (10738 .vpr; 4441 + 1162 self-test cases; 3937 rejection runs, 6048 lines). `base/bin/README` is written (last). src/ is open. No process of mine is running.

| Part | Command (worktree, after `. build/env.sh`) | Exit | Counts | Time |
|---|---|---|---|---|
| build | `flock build/m4.6/build.lock cmake --build build/cmake` | 0 | "ninja: no work to do" (binaries of Dec 15 19:13 already contain Commit R's messages; HEAD since R changed no src/) | 0 s |
| `bin/` | `cp build/cerastes build/cerastes-fe build/cerastes-vir-selftest base/bin/`; `base/bin/cerastes-fe.sh` = `scripts/cerastes-fe.sh` with ROOT fixed to this worktree and its final `exec` pointing at `base/bin/cerastes-fe` | 0 | 3 binaries + wrapper + README (sha256 in README; `cerastes` equals build/cerastes) | - |
| `vpr/` | `python3 scripts/regen_vpr.py --out build/m4.6/s2/base/vpr --cerastes build/m4.6/s2/base/bin/cerastes -j 8` | 0 | expected 10738, written 10738, missing 0 | 78 s (script) / 96 s wall |
| `selftest/` | `base/bin/cerastes-vir-selftest build/m4.6/s2/base/selftest` | 0 | "4441 lowering cases written, 1162 rejection cases checked, 0 problems" | 13 s |
| `rejections.txt` | `python3 scripts/rejections.py build/m4.6/s2/base/rejections.txt --bin-dir build/m4.6/s2/base/bin -j 8` | 0 | 3937 runs, 6048 lines | 35 s |
| `rej-out/` | `python3 internal/pending/m4.5f5/s4/tools/rejtexts.py build/m4.6/s2/base/rej-out build/m4.6/s2/base/bin -j 6` | 0 | 3937 runs, all exit 2, 3937 files | 41 s |

Logs: `base/regen.log`, `selftest.log`, `rejections.log`, `rej-out.log`; step times in `build/m4.6/s2/edg-backend/base-steps.txt`.
Note [I]: session 1's own base tree is deleted, so I compared counts only (all equal), not files; the rejection texts of `rej-out` are the Commit R texts by construction (the binary is the R build).
Continuing into Part A now.
