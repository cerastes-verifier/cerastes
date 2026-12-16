# edg-backend report 2: the baseline is in (`build/m4.6/s1/base/`), at commit b646f329 (worktree HEAD; doc/memory.adoc has the orchestrator's one prose line, irrelevant to the tools)

Outcome: all five parts done, every exit 0; src/ is open. [R]

| Part | Command (from the worktree, after `. build/env.sh`) | Exit | Counts | Time |
|---|---|---|---|---|
| `bin/` | `cp build/cerastes build/cerastes-fe build/cerastes-vir-selftest base/bin/`; `base/bin/cerastes-fe.sh` = `scripts/cerastes-fe.sh` with ROOT fixed to this worktree and its final `exec` pointing at `base/bin/cerastes-fe` (the front-end tests of rejections.py need it); sha256 of cerastes equals build/cerastes | 0 | 4 files + README | - |
| `vpr/` | `python3 scripts/regen_vpr.py --out build/m4.6/s1/base/vpr --cerastes build/m4.6/s1/base/bin/cerastes -j 8` | 0 | expected 10738, written 10738, missing 0 (10738 .vpr + 10738 .map + MANIFEST + lock) | 87 s (1m45s wall) |
| `selftest/` | `base/bin/cerastes-vir-selftest build/m4.6/s1/base/selftest` | 0 | "4441 lowering cases written, 1162 rejection cases checked, 0 problems"; 8882 files, 102 MB | 14 s |
| `rejections.txt` | `python3 scripts/rejections.py build/m4.6/s1/base/rejections.txt --bin-dir build/m4.6/s1/base/bin -j 8` | 0 | 3937 runs, 6048 lines | 37 s |
| `rej-out/` | `python3 internal/pending/m4.5f5/s4/tools/rejtexts.py build/m4.6/s1/base/rej-out build/m4.6/s1/base/bin -j 6` | 0 | 3937 runs, all exit code 2 (the rejection exit), 3937 files | 42 s |

Logs beside them: `base/regen.log`, `selftest.log`, `rejections.log`, `rej-out.log`. No processes left running. Next: P93 (report 3).
