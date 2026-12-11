# edg-backend report 1 (M4.5f3 session 2): the baseline is in; the tree is unedited

Outcome: **baseline complete, every tool exit 0, nothing missing.** Written 2026-12-11 01:34 UTC (8:34 PM EST). Tree `7deedf9e`
(= `main`), `git status --short` empty before and after; I edited no tracked file. Other agents may build and start.

## Build [R]
- `flock build/m4.5f3/build.lock cmake --build build/cmake`: **not a no-op**: it rebuilt (24 steps: recompiles of the backend/viper
  objects and the three links), 47 s. The earlier binaries were from `fff1fa2f`-era session-1 builds (Dec 10 16:03 and 14:39).
- `. build/env.sh`: fine (`CERASTES_EDG_KIND=upstream`, the submodule pin).

## Freeze `build/m4.5f3/s2/frozen/base/` (cp -p, `cmp` identical to `build/`) [R]
sha256 (first 12): `cerastes` **9b41de3d0922**, `cerastes-fe` **8d159c844b6f**, `cerastes-vir-selftest` **9327a5dbea54**,
`cerastes-fe.sh` **48633210bee8**. (Same cerastes, cerastes-fe and selftest shas as session 1's `frozen/a4`, as expected for the same
source.) Session 1's `base/bin/` was gone (cleaned up), so `cerastes-fe.sh` is rewritten by me: `scripts/cerastes-fe.sh` without the
pin check, `exec`ing the `cerastes-fe` beside it (sources `build/env.sh` for the include paths; shellcheck clean). Smoke-tested:
`frozen/base/cerastes-fe.sh --c23 --cerastes_walk tests/edg-smoke/hello.c` prints its walk.
**Caution (as in session 1):** the frozen binaries read the LIVE `include/cerastes.h` (compiled-in include dir / `CERASTES_INCLUDE_DIR`);
do not regenerate the base from `frozen/base` after the header changes. The outputs below were made before any edit.

## Baseline `build/m4.5f3/s2/base/` (run from the worktree root after `. build/env.sh`)
| What | Command | Exit | Counts | Time |
|---|---|---|---|---|
| `vpr/` | `python3 scripts/regen_vpr.py --out build/m4.5f3/s2/base/vpr --cerastes build/m4.5f3/s2/frozen/base/cerastes -j 8` | 0 | **10174** files expected, written 10174, missing 0 (10174 `.vpr`, 10174 `.map`, `MANIFEST`); the briefing said "about 10,156" | 54 s (70 s wall with startup) |
| `selftest/` | `build/m4.5f3/s2/frozen/base/cerastes-vir-selftest build/m4.5f3/s2/base/selftest` | 0 | **4361** lowering cases, **1075** rejection cases, 0 problems; 8722 files | 13 s |
| `rejections.txt` | `python3 scripts/rejections.py build/m4.5f3/s2/base/rejections.txt --bin-dir build/m4.5f3/s2/frozen/base -j 8` | 0 | **3491** runs, **5489** lines (scalar/negative 1038 runs/1090 lines, memory/negative 2019/3887, vlibc/negative 76/79, annotations/negative 78/137, annotations frontend-error 280/296); notes: two macos-only tests and two warnings tests "not run" | 28 s |
| `rej-out/` | `python3 internal/pending/m4.5f5/s4/tools/rejtexts.py build/m4.5f3/s2/base/rej-out build/m4.5f3/s2/frozen/base -j 6` | 0 | 3491 files; "3491 runs [2]": every run exit 2 | 29 s |
Logs beside them: `regen.log`, `selftest.log`, `rejections.log`, `rej-out.log`. Sizes: `base/` 523 MB, `frozen/base/` 275 MB.
No Silicon was run; no process of mine is left (ps check for run_tests/viper_mutate/lint_viper/rejections/rejtexts/regen: empty).

## Files
Created only under `build/m4.5f3/s2/` (`frozen/base/`, `base/`, `edg-backend-state.md`, this report). Task 2 not started.
