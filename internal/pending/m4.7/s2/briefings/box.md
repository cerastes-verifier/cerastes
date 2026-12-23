# edg-backend-box (M4.7 session 2): the session's full check on the box

Read first: `$S/briefings/common.md` (S = `$W/build/m4.7/s2`; you touch no repository file) and session 1's briefing and reports
`internal/pending/m4.7/s1/briefings/box.md`, `internal/pending/m4.7/s1/edg-backend-box-report-1.md`, `-2.md`. Role `edg-backend-box`:
reports `$S/edg-backend-box-report-<k>.md`, state `$S/edg-backend-box-state.md`. The rule: `CERASTES_LONG=1 scripts/check.sh` runs ONCE,
at the hash I give you.
**The box:** as session 1's briefing says; 24 jobs now (the uncapped window is 21:00 to 05:00 UTC). **S11's container `s11-check` runs its
full check since 05:38Z: ours starts only when it is over** (its owner's state log says so, or its `check.sh` process is gone and an exit
file is there; you only look). Give our container a memory limit (`--memory 170g`: S11's first run at 48 jobs without one
exhausted the box's memory at 03:30Z). The lane `~/cerastes-m4.7/base` exists at `60c53de0`.
1. Record: `uptime`, `free -g`, `df -h ~`, zombies, `docker ps`.
**The hash: `c17d04a66384aaadd748b5390d2c22aae186f1de` (Commit 2, branch `m4.7`).** S11's check
is at its VIR self-test stage at 08:33Z (its tests done): it should end within about half an hour. Others' load was very high at 08:26Z (load
average near 4,000): record it before the start.
2. A bundle of `60c53de0..m4.7` into the lane, `git checkout --detach` the hash, `git status` clean, submodules unchanged (`f6ef17b29e`, `6b540aa45e`,
   `3e4d20f`); `docker run -d --init --memory 170g --name m4.7-s2-check …` as session 1's; `scripts/bootstrap.sh --build-only`.
3. When S11's check is over (its `check.sh` process gone; look every few minutes, in the foreground, for at most 60 minutes): the check with
   24 jobs, `docker exec -d m4.7-s2-check bash -c "cd /work/cerastes && CERASTES_LONG=1 scripts/check.sh > build/m47s2-check.log 2>&1; echo \$?
   > build/m47s2-check.exit"`. Make sure after two minutes that it runs (its log grows). Hand back right after; no waiter left behind.
When asked: the exit code, every stage's numbers, every failure in full. Cleanup only when told: the container, the bundles, the logs and
generated Viper; zombies and disk after.
