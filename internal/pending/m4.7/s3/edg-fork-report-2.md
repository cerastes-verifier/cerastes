# edg-fork report 2 (M4.7 s3): cerastes built against the series 59c521cb6e gives no difference

**Outcome: PASS, no STOP.** Every `.vpr` and `.map`, every rejection line and raw text, every walker listing and the
golden and front-end tests are the same with the series' front end as with the pin's. [R]

## Setup [R]
- Box lane `~/cerastes-m4.7/base` (cerastes `c17d04a6`, `git status` clean), series tree `~/cerastes-m4.7/compiler`
  (a clone, detached at 59c521cb6e, clean), container `m4.7-s3-edg` (`--init`, image `cerastes-e1d:26.04`, 24 jobs).
  Driver scripts `step2.sh`, `listing.py`, `compare.py` in `~/cerastes-m4.7/base/build/m47s3/` (local copies
  `build/m4.7/s3/edg-fork/step2/`).
- `CERASTES_EDG_SRC=/work/compiler scripts/bootstrap.sh --build-only` built `build/override/` (87 s).
  `build/override/edg/edg-tree.stamp`: tree `/work/compiler`, head 59c521cb6e, dirty 0. Positive check that it is the
  series: `build/override/cerastes{,-fe}` hold the series' string "attribute of a typedef"; `build/cerastes{,-fe}` do not.

## Comparisons, pin build against series build (same cerastes sources) [R]
| What | Command | Result |
|---|---|---|
| Viper | `regen_vpr.py ... -j 24`; `vprdiff.py --strict-new` | 13376 of 13376 written each, 0 missing; 13376 identical, 0 differences; byte compare of the 13376 `.vpr` and 13376 `.map`: 0 differ (only `MANIFEST`'s run-id line) |
| Rejections | `rejections.py ... -j 24`, series with `--bin-dir build/override --base` | 4908 runs, 7050 lines, "identical to build/m47s3/base-rejections.txt" |
| Raw rejection texts | `rejtexts.py ... -j 24` | 4908 files, 0 differ after the first line (the command; no other mapping was needed) |
| Walker listing + diagnostics (extra, not in the briefing) | `listing.py`: `scripts/cerastes-fe.sh <mode> --cerastes_walk` over every `.c`/`.cpp` of `tests/` and `doc/` | 10118 files (exit 0: 9177, 2: 803, 4: 138, the last without the vlibc include path), 0 differ |
| Golden and front-end tests on the series | `CERASTES_EDG_SRC=/work/compiler run_tests.py -j 24` on the 604 files that say `golden` or `frontend-*` | 1448 passed, 0 failed, 2 skipped (both "runs on macos only"), native-ok clang 381, GCC 381 |

`build/override/cerastes-fe.sh` is a two-line wrapper I wrote (`rejections.py --bin-dir` needs one).

## State left [R]
- The lane's `build/env.sh` is restored to the pin's (`bootstrap.sh --build-only` without the variable; `diff` with the
  saved copy empty; `build/cerastes` and `build/cerastes-fe` unchanged by sha256).
- Baseline for Part E, kept: `~/cerastes-m4.7/base/build/m47s3/base-{vpr,rejections.txt,rej-out,list}`; also `series-*`,
  `build/override/`.
- The clone `~/Documents/compiler` (read only): branch `cerastes` at f60b5cabed, `git status` clean; worktrees: itself
  and `.claude/worktrees/m4.7-fork` (`cerastes-fntype`, 59c521cb6e); remotes `cerastes-verifier`, `edgcpp`, `origin`.

Phase 2 follows (report 3).
