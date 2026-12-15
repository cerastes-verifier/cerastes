# edg-backend report 1 (M4.5f3 session 6, Task 1: the baseline)

Written 2026-12-15 about 13:00 UTC. Nothing of mine is running. Going on to Task 2 (q1) at once, as the orchestrator's message said.

**Outcome: baseline done; `build/m4.5f3/s6/base/BASELINE-DONE` exists.**

## Build [R]
`flock build/m4.5f3/build.lock cmake --build build/cmake` ran 27 steps (49 s: relinked the three binaries again, damaged deps log as in sessions 4/5). sha256 before and after identical
(`edg-backend/sha-before.txt`, `sha-after.txt`: SAME). `git status` clean, HEAD 16862e67.

## Frozen base `build/m4.5f3/s6/frozen/base/` (SHA256 beside) [R]
- cerastes `09b13dfa993f7f144e89190814c070dabba6ef1bbaf68bf65037118f3492c37e`
- cerastes-fe `bd814b6076e8aa47f5d4088c1bcfe285386c1e9a895fd4f8d2c02e9e0affebe6` (session 5's was 3bde2645..., so the fe binary differs from session 5's; built 2026-12-14 20:55, unchanged by this rebuild)
- cerastes-vir-selftest `c69ccce5c9e2956710f5a307d1b71707d79f5b4dcf1da94fc17e2e98fda0766b` (same as session 5's)
- cerastes-fe.sh `8d3bf80464f6612196a560b004ab596f45f036899f8127aef6e965294bd7bad3` (scripts/cerastes-fe.sh without the pin check, ROOT fixed to this worktree, execs the cerastes-fe beside it; shellcheck clean; `--c++20 tests/edg-smoke/hello.cpp` exits 0)

## Baseline outputs `build/m4.5f3/s6/base/` [R] (counts against session 5's)
| What | Result (session 5) | Time |
|---|---|---|
| `vpr/` (regen_vpr.py -j 6) | 10593 expected, 10593 written, 0 missing (10541) | 106 s |
| `selftest/` | 4441 lowering cases, 1162 rejection cases, 0 problems (same) | 13 s |
| `rejections.txt` | 3908 runs, 5986 lines, 0 MISMATCH (3889, 5967) | 38 s |
| `rej-out/` | 3908 files, every run exit 2 (3889) | 39 s |
| `walk/walk.json` | 7556 files; exit 0 x 6796, 2 x 694, 4 x 66 (7539; 6796/677/66) | 63 s |
Not run: front-end sweep, attack.py, check.sh, run_tests.py, Silicon. Logs: `build/m4.5f3/s6/edg-backend/*.log`.
