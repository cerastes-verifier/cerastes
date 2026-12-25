# edg-backend report 1: Step 0 (build, tools, the base for Commit Q)

Outcome: done. The base for Commit Q's proof stands, with one caveat about the live `$W/build` (below).
[R] = read in output or files this session; [I] = inferred. `W` = the worktree, `S` = `W/build/s14/s1`.

## What stands where [R]
- `S/tools/`: `memrun` (already there; identical to S13's with `s14` substituted; `memrun true` rc=0; slice `cerastes-s14.slice` MemoryMax 20G, swap 0) and 21 tools
  copied from `internal/pending/s13/s1/tools/` with `build/s14/s1`, `worktrees/s14`, `refs/tmp/s14-s1-*`, branch `s14`, `build/s14/build.lock`. The briefing's
  `grep -rnE "worktrees/(s13|m4)|build/(s13|m4)|s13-s1|cerastes-s13" S/tools` is empty; also fixed one escaped `worktrees\/s13\/` in `watchdog.sh`'s awk pattern, which that grep does not see.
  `shellcheck S/tools/*.sh S/tools/memrun` rc=0; `py_compile` clean. Nothing was needed from `m4.7/s6/tools` (every named tool is in S13's set).
  `rowdiff.py` and `unnest.py` are copies of S13's record-specific proofs: models only.
- Submodules (with `--reference` to the main checkout's modules): edg `c8a18a5c4`, silicon `6b540aa45`, silver `f02e70106`, vlibc `3e4d20f`.
- `W/build`: bootstrap rc=0 in 120 s (`S/edg-backend/bootstrap.log`; script `S/edg-backend/bootstrap-run.sh`), `CERASTES_BUILD_JOBS=14`, under the build lock.
- Watchdog: pid 2887993, `S/tools/watchdog.sh 64800`, started 23:48:05Z (ends about 17:48Z on 12-25).
- Base for Commit Q, HEAD `97d618213d`: `S/frozen/base0` (README written 23:51:56Z), `S/base0/st`, `S/base0/vpr`, checkout `S/base0-wt` (keep: its `include/` is compiled in),
  logs `S/base0-logs`. No rejections and no raw texts.

## Counts [R] (`S/base0/steps.txt`, `S/base0-logs/{st,regen}.log`)
- Self-test: rc=0, 30 s: 5282 lowering cases, 1642 rejection cases checked, 0 problems; `S/base0/st` holds 10564 files (5282 `.vpr`, 5282 `.map`).
- Regeneration: rc=0, 615 s (570 s by the tool's own count) at `-j 14`: 16082 files expected, 16082 written, 0 missing; 16082 `.vpr`, 16082 `.vpr.map`. No Silicon.
- Frozen build of the three binaries: under 2 minutes (README at 23:51:56Z). The load was about 78 during the regeneration (other work on the machine).
- 31 `warning:` lines in base0's build log; none is in `src/` (EDG sources, a CMake warning).

## Deviations and things that did not go as the briefing said
1. `scripts/bootstrap.sh` in full, not `--build-only`: a fresh worktree has no `build/tools`, and `--build-only` stops at the missing pinned sbt. The full one downloads sbt, Z3 and
   clang-format (pinned, SHA-256 checked) and runs the doc tool chain's step. [R: bootstrap.log, bootstrap.sh:158-168]
2. **`W/build` is NOT a clean build of HEAD.** Commit Q's edits were already in the tree while the bootstrap built: `src/vir/lower.cpp` (mtime 23:48:05Z) is older than its object
   (23:48:39Z), and the self-test binary came after `selftest_cases100.inc` changed. So `W/build/cerastes` holds (part of) Commit Q's row. [R mtimes; I that the object has the edit]
   Anyone who needs a HEAD binary uses `S/frozen/base0/`.

## Not run
- No verifier (Silicon) run, no `run_tests.py`, no lint, no rejections corpus, no baseline (after Commit Q).

## Counsel calls
None.

## Processes
Only the watchdog is left running. Both of my background waits have ended.

## Next
On resume: the baseline, `unwand.py`, `cmpspike.py`. Read for it already: `unnest.py`, the planning's `kw.py`, `spikes.md`, `vpr/a1_last.kw.vpr` against `base/`.
