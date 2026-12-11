# edg-backend report 1 (M4.5f3 session 3): the baseline is in; the tree is unedited

Outcome: **baseline complete, every tool exit 0, nothing missing.** Written 2026-12-11 13:37 UTC (8:37 AM EST). Tree `99aa3ed7` (= `main`),
`git status --short` empty before and after; I edited no tracked file. Other agents may edit and build now. Task 2 not started.

## Build [R]
- `flock build/m4.5f3/build.lock cmake --build build/cmake`: **a no-op** ("ninja: no work to do", 0.02 s; log `build/m4.5f3/s3/edg-backend/build.log`).
  Binaries unchanged from session 2's (Dec 10 21:44 / 22:06). `. build/env.sh` fine (`CERASTES_EDG_KIND=upstream`, pin `f0ed5525af`).

## Freeze `build/m4.5f3/s3/frozen/base/` (cp -p; `cmp` identical to `build/`) [R]
sha256 (first 12): `cerastes` **c4c6acb656cd**, `cerastes-fe` **8464cc95eb7d**, `cerastes-vir-selftest` **bf4b70ee9c47**,
`cerastes-fe.sh` **f81311c08f31**. (The session-2 `frozen/base` and session 1's `base/bin` were gone, so `cerastes-fe.sh` is rewritten by me:
`scripts/cerastes-fe.sh` without the pin check, sources `build/env.sh` for the include paths, `exec`s the `cerastes-fe` beside it; shellcheck
clean; smoke-tested on `tests/edg-smoke/hello.c`.) These shas differ from session 2's (9b41de3d0922 etc.) because the sources changed since.
**Caution (as before):** the frozen binaries read the LIVE `include/cerastes.h`; do not regenerate the base from `frozen/base` after the
header changes. Everything below was made before any edit.

## Baseline `build/m4.5f3/s3/base/` (from the worktree root after `. build/env.sh`; logs beside each)
| What | Command | Exit | Counts | Time |
|---|---|---|---|---|
| `vpr/` | `python3 scripts/regen_vpr.py --out build/m4.5f3/s3/base/vpr --cerastes build/m4.5f3/s3/frozen/base/cerastes -j 8` | 0 | **10308** files expected, written 10308, missing 0 (10308 `.vpr`, 10308 `.map`, `MANIFEST`) | 54 s (70 s wall) |
| `selftest/` | `build/m4.5f3/s3/frozen/base/cerastes-vir-selftest build/m4.5f3/s3/base/selftest` | 0 | **4384** lowering cases, **1086** rejection cases, **0 problems** | 13 s |
| `rejections.txt` | `python3 scripts/rejections.py build/m4.5f3/s3/base/rejections.txt --bin-dir build/m4.5f3/s3/frozen/base -j 8` | 0 | **3519** runs, **5517** lines (scalar/negative 1038 runs/1090 lines, memory/negative 2047/3915, vlibc/negative 76/79, annotations/negative 78/137, annotations frontend-error 280/296); warnings tests "not run" as before | 26 s |
| `rej-out/` | `python3 internal/pending/m4.5f5/s4/tools/rejtexts.py build/m4.5f3/s3/base/rej-out build/m4.5f3/s3/frozen/base -j 6` | 0 | 3519 files; "3519 runs [2]": every run exit 2 | 29 s |
| `walk/walk.json` | `python3 build/m4.5f3/s3/edg-backend/cmpwalk.py capture build/m4.5f3/s3/frozen/base build/m4.5f3/s3/base/walk -j 8` | 0 | **7211** files (every `.c`/`.cpp` under `tests/`); exit codes: 0 x 6790, 2 x 355, 4 x 66 | 58 s |
Sizes: `base/` 550 MB, `frozen/base/` 275 MB. No Silicon was run; no process of mine is left.

## The walker-corpus tool [R]
`build/m4.5f3/s3/edg-backend/cmpwalk.py`, adapted from `internal/pending/m4.5f3/s2/tools/fork/cmpfe3.py`: it runs
`<bin-dir>/cerastes-fe.sh --sys_include=third_party/vlibc/include --c23|--c++20 --cerastes_walk <file>` (cwd = worktree root, relative file
names, timeout 120 s, exit code and stdout+stderr stored) over `tests/**/*.c` and `*.cpp`, 8 threads, one JSON file.
- capture: `cmpwalk.py capture <bin-dir> <out-dir> [-j N]`
- compare: `cmpwalk.py compare <bin-dir> <base-dir> <out-file> [-j N]` (reruns the base's file list; reports DIFF/REMOVED lines, lists files ADDED since
  the base without comparing them; exit 1 on any difference).
**Determinism check:** `compare` of `frozen/base` against `base/walk` itself: "ran 7211 files, 0 differ, 0 added" (53 s), output
`build/m4.5f3/s3/edg-backend/walk-self.out`. Note: the test-mutator's new files under `tests/` will show as "added" in later compares: compare
the frozen/e build against the base before they exist, or accept the ADDED list (they are not compared).
Count: 7211 files in 58 s at 8 threads (the fork lane's 7130 in 3 min 34 s ran 2 threads over two builds, on the tree before session 2's later tests).

## Files / state
Created only under `build/m4.5f3/s3/` (`frozen/base/`, `base/`, `edg-backend/`, `edg-backend-state.md`, this report). Waiting for Task 2.
