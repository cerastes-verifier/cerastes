# edg-backend report 1 (M4.5f3 session 5, Task 1: the baseline)

Written 2026-12-15 about 01:49 UTC. Nothing of mine is running. Going on to Task 2.

**Outcome: baseline done; `base/BASELINE-DONE` exists.** One deviation: `cmake --build` was NOT a no-op (see below).

## Build [R]
`flock build/m4.5f3/build.lock cmake --build build/cmake` ran 27 steps (rebuilt about 20 objects, relinked the three binaries, 52 s), as session 4 said (damaged
deps log: ninja relinks every time). The sha256 of the three binaries before and after it are identical [R] (`edg-backend/sha-before.txt`, `diff` says SAME), so
the rebuild changes nothing; `git rev-parse HEAD` = `bc7b702e...`, `git status` clean (apart from the lint-owner's `scripts/lint_viper.py`, not mine).

## Frozen base `build/m4.5f3/s5/frozen/base/` (SHA256 file beside) [R]
- cerastes `0d042f38564cde8b156568f3f78873d399a2fe2a05a8407cf9cf49a1a8d393ac`
- cerastes-fe `3bde26453c60abe6faad605a7e54b9b505ed0977a5f54b90163a4a550264b28b`
- cerastes-vir-selftest `c69ccce5c9e2956710f5a307d1b71707d79f5b4dcf1da94fc17e2e98fda0766b`
- cerastes-fe.sh (the wrapper the tools need: `scripts/cerastes-fe.sh` without the pin check, ROOT fixed to this worktree, execs the `cerastes-fe` beside it;
  shellcheck clean) `27c23220c2b017ddc9b481dd17423dd78a8ffcd55184d854f2252c7b442dc91d`
They read the live `include/cerastes.h`.

## Baseline outputs `build/m4.5f3/s5/base/` [R] (worktree root, `. build/env.sh`, FB = frozen/base)
| What | Command | Result | Time |
|---|---|---|---|
| `vpr/` | `python3 scripts/regen_vpr.py --out base/vpr -j 6 --cerastes $FB/cerastes` | 10541 expected, 10541 written, 0 missing | 96 s |
| `selftest/` | `$FB/cerastes-vir-selftest base/selftest` | 4441 lowering cases written, 1162 rejection cases checked, 0 problems | 13 s |
| `rejections.txt` | `python3 scripts/rejections.py base/rejections.txt --bin-dir $FB -j 6` | 3889 runs, 5967 lines (scalar/negative 1038/1090, memory/negative 2045/3911, vlibc/negative 76/79, annotations/negative 440/581, annotations frontend-error 290/306), 0 MISMATCH | 42 s |
| `rej-out/` | `python3 internal/pending/m4.5f5/s4/tools/rejtexts.py base/rej-out $FB -j 6` | 3889 files, every run exit 2 | 42 s |
| `walk/walk.json` | `python3 internal/pending/m4.5f3/s4/tools/pp/cmpwalk.py capture $FB base/walk -j 6` | 7539 files; exit 0 x 6796, 2 x 677, 4 x 66 | 67 s |
(The counts are above session 4's because tests were added in session 4 after its baseline.) Not run: the front-end sweep, attack.py, `scripts/check.sh`, `run_tests.py`, Silicon.
