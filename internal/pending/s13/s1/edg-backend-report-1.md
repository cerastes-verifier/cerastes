# edg-backend report 1 (S13 session 1): Steps A and B done

Outcome: the frozen base and the baseline are ready. Base = 76b9c7b7ae (Commit R, 6d1f43fef3, is documents only). 14:45 to 15:13 UTC.
Nothing tracked in the worktree was changed by me. [R] = output read this session.

## Where things are (S = <worktree>/build/s13/s1)
- memrun: S/tools/memrun (slice cerastes-s13.slice, 20 GB session, 12 GB a run, no swap; MEM_ONE=20G for a whole runner).
- Frozen binaries: S/frozen/base/{cerastes,cerastes-fe,cerastes-vir-selftest}, SHA256SUMS, README written last. [R]
- Frozen checkout: S/base-wt (keep it: its include/ is compiled in); S/base-wt/build/env.sh points at the frozen binaries.
- Baseline: S/base/st (VIR self-test), S/base/vpr (regeneration, MANIFEST), S/base/rejections.txt, S/base/rej-out. Logs S/base-logs, timings S/base/steps.txt.
- Worktree build: build/cerastes, build/env.sh (build lock: <worktree>/build/s13/build.lock).

## Counts [R] (S/base-logs/*.log, S/base/steps.txt)
- VIR self-test: 5200 lowering cases written (10400 files), 1597 rejection cases checked, 0 problems.
- Regeneration: 15534 files expected, 15534 written, 0 missing (15534 .vpr and 15534 .map).
- Rejections: 5880 runs, 8330 lines in rejections.txt; rej-out 5880 files, all exit 2.
- st 34 s, regen 923 s (-j 10), rejections 249 s, rejtexts 133 s. Load on this machine was 70 to 130 during the regeneration.

## Watchdog
pid 1317469, `S/tools/watchdog.sh 50400`, detached, started 14:47:07Z; patterns name worktrees/s13/ only; log S/tools/watchdog.log. It is the one process left running. [R]

## Deviations from the briefing
1. Full scripts/bootstrap.sh, not --build-only: in a fresh worktree --build-only dies (no build/tools, no doc/node_modules) and the main checkout has no build/tools either. Pinned downloads with their SHA-256 checks. Log S/edg-backend/bootstrap.log. [R: bootstrap.sh sections 1, 5, 5b]
2. Tools (S/tools): copied by S/edg-backend/copytools.py. mkwt.sh and devwt.sh build under build.lock at -j 14; baseline.sh/proof.sh run rejections and rejtexts inside memrun and use S/tools/rejtexts.py (not the M4.5f5 copy); watchdog-m47.sh is S/tools/watchdog.sh; postland.sh covers selftest_cases*.inc; shellcheck clean. `grep 'm4\.7|m47' S/tools` finds only memrun's origin comment. [R]
3. land.sh, sidecut.sh, snap.sh, postland.sh, devwt.sh, testwt.sh, prove.sh, static-stages.sh are copied and shellchecked but not run.

## Step C (not started as a table; prepared)
41 probe programs (S/edg-backend/gen_probes.py -> S/edg-backend/tv) and a scratch VIR-dump patch (S/edg-backend/dump_patch.py, for a devwt, never for W) are written; neither has been run.

## Decisions needed
None.
