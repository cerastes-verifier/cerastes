# edg-backend report 1: Step 0 (ship, build, baseline, frozen binaries)

2026-12-01, 00:46 to 00:56 UTC. Task 1 only; nothing in the worktree's tree was edited and nothing was committed.

## Verdict

Step 0 is complete. The `work` lane is built at the base cd6ffb4c and `build/e1e2e-frozen/` exists in it
(the test-mutator can start). The baseline is in lane `base`. Nothing failed. Nothing that Task 1 asked for did not run.

## The box before the ship

- Disk: `/` 874G, 643G used, 187G free (78%). Load 0.25 at the start, 1.33 at the end (no other users' CI running).
- All five containers (`cerastes-e1e2-{base,il,edg,work,audit}`) were up 5 days.
- Lanes before the ship, from the last session: base at 42880a1541, il at b49f9d64bf (snapshot il246), edg at 588dfc38b5,
  work at 42eda3f42, audit at 8fdbec82c4. All had an empty `git status --short`.

## 1. Ship and rebuild

- Snapshots: `refs/tmp/e1e2e-base-{base,il,edg,work,audit}`, each created with `git update-ref` at the worktree's HEAD
  cd6ffb4c (a plain ref to the base commit, not a `snap`: nothing differs from HEAD; none of the names existed before).
  Each shipped with `scripts/box_lane.sh ship <lane> <ref>` (bundle 0-1 s, copy 5 s, fetch/checkout 2-3 s).
- After the ship, in every lane: `git rev-parse HEAD` = cd6ffb4c172bce9cd3036f825c52907f00ce5a37 and `git status --short`
  empty. **Untracked tree files removed: none** (the ship left none behind; `git status --short --ignored` outside `build/`
  lists only `doc/node_modules/` and `scripts/__pycache__/`, both ignored and left). Submodule pins identical in all five lanes
  (edg f0ed5525af, silicon 6b540aa45e, vlibc 6e41fbeef4).
- Rebuild: `scripts/box_lane.sh build <lane>` (`bootstrap.sh --build-only`) in all five, rc 0 each.
  base 44 s (alone, timed), then il 15 s, edg 6 s, work 6 s, audit 6 s (the last four in parallel).
  The short times are real, not a skipped build: the lanes edg, work and audit were last built from trees whose src/,
  include/ and build files equal the base's (`git diff --stat HEAD@{1} HEAD -- src include CMakeLists.txt cmake third_party`
  prints nothing for them; only plan.md, scripts/check.sh and tests/doc/internal differ), so ninja had no work and their
  binaries keep their 2026-11-27 timestamps. Lanes base and il, whose previous trees had different src/, did rebuild
  (binaries dated today 00:48). **Proof that every lane's binaries are the base tree's:** `sha256sum` of `build/cerastes`,
  `build/cerastes-fe` and `build/cerastes-vir-selftest` is identical in all five lanes (e8b8588e14852f34...,
  cc365ab96d071d6c..., 50f223954d025665...), including base's, which was freshly rebuilt today. `ninja -C build/cmake` in
  `work` after the build: "no work to do".
- **Round trip (ship, build, run), lane base:** ship about 9 s, build 44 s, then `regen_vpr.py` 38 s wall, about 1.5 minutes
  in all; far under the five-minute line. Times are on a nearly idle box (load 1 to 2), not on the loaded box the handoff
  describes; under load they will be longer.

## 2. Baseline (lane `base`, HEAD cd6ffb4c, before any change to src/)

| What | Path (lane base, under ~/cerastes-e1e2/base) | Count |
|---|---|---|
| `scripts/regen_vpr.py --out build/e1e2e-base/regen -j 32` | `build/e1e2e-base/regen` | 7,439 programs expected, 7,439 written, 0 missing (27 s at -j 32; 36.7 s wall); 7,439 `.vpr` + 7,439 `.map` + `MANIFEST` = 14,879 files (find counted 14,880 incl. the lock file) |
| `cerastes-vir-selftest build/e1e2e-base/vir` | `build/e1e2e-base/vir` | 3,351 lowering cases written (3,351 `.vpr` + 3,351 `.map`), 554 rejection cases checked, 0 problems (10 s) |
| `lint_viper.py build/e1e2e-base/regen` | | "7439 files clean" (2 min 46 s) |
| `lint_viper.py build/e1e2e-base/vir/*.vpr` (the form check.sh uses) | | "3351 files clean" (55 s) |

Comparison with the last session's full check (7,439 lint-clean files, 3,351 self-test cases): **identical on both counts**,
as expected since src/, include/, tests/, scripts/ and doc/ equal 0a4eb26. Note: `lint_viper.py build/e1e2e-base/vir` (the
directory form) reports "1 problems": the directory has no MANIFEST (the self-test writes none); it is the tool's stale-directory
guard, not a Viper finding, and the glob form passes. Later comparisons must use the glob form for `vir`.
Run id of the regeneration: 20261201T004953Z-007c7eac. Logs: `build/e1e2e-base-regen.log` in lane base; local build logs in
`build/m4.5e1e2e/logs/build-<lane>.log`.

## 3. Frozen binaries (lane `work`)

`~/cerastes-e1e2/work/build/e1e2e-frozen/` (in the container: `/work/cerastes/build/e1e2e-frozen/`):
`cerastes`, `cerastes-fe`, `cerastes-vir-selftest` (copied with `cp -p` from the lane's build after `ninja` reported no work; sha256
identical to the base lane's fresh build, see above) and `cerastes-fe.sh`, the fe wrapper, made like the earlier sessions'
`build/e1e2-frozen/cerastes-fe.sh` from `scripts/cerastes-fe.sh` by two edits: `ROOT` is `.../../..` (the wrapper sits two
directories below the lane root) and the last line executes `$ROOT/build/e1e2e-frozen/cerastes-fe` instead of `$CERASTES_FE`.
`diff` against `build/e1e2-frozen/cerastes-fe.sh` shows only that last line's directory name.
Smoke test in lane `work`: `build/e1e2e-frozen/cerastes verify tests/memory/add_through_pointer.c --std=c23 --keep-vpr=/tmp/frz.vpr`
printed "verified" (4.6 s); its `.vpr` is byte-identical (sha256) to `build/e1e2e-base/regen/tests/memory/add_through_pointer.c.c23.vpr`
in lane base; `build/e1e2e-frozen/cerastes-fe.sh --c23 --cerastes_walk <file>` prints the walker listing.
Note: the driver `cerastes` carries EDG in-process, so it needs no wrapper; the wrapper is for what runs `scripts/cerastes-fe.sh`
(golden and frontend-refused tests).

## 4. Final state of the lanes (checked at 00:56 UTC)

| Lane | HEAD | `git status --short` | Holds |
|---|---|---|---|
| base | cd6ffb4c17 | empty | the baseline (`build/e1e2e-base/{regen,vir}`); not rebuilt again |
| il | cd6ffb4c17 | empty | built, nothing run |
| edg | cd6ffb4c17 | empty | built, nothing run (edg-backend's lane for the encoder half) |
| work | cd6ffb4c17 | empty | built; `build/e1e2e-frozen/`; the test-mutator's runner lane |
| audit | cd6ffb4c17 | empty | built, nothing run |

Earlier sessions' build subdirectories (`build/e1e2-*`, `build/e1e1-*`, `build/audit-*`, ...) were left untouched.

## Not run / notes

- No `run_tests.py` run (not in Task 1). No Silicon run except the one-file smoke test above.
- The orchestrator's "tell the moment the work lane is built" could not be sent from inside this task (no messaging tool
  in my set); this report, delivered at the end, is that message. The work lane and frozen directory were ready at about 00:53 UTC.
- State file: `build/m4.5e1e2e/edg-backend-state.md`. Waiting for the encoder's task for three dimensions; not started.
