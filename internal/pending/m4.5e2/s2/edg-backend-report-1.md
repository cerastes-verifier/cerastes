# edg-backend report 1 (Step 0, Task 1) — M4.5e2 session 2, 2026-12-03, 14:42 to 14:53 UTC

Nothing under src/ touched. All of the below ran unless it says "not run".

## box.env
build/m4.5e2/box.env written: CERASTES_BOX_DIR=cerastes-e1e2, CERASTES_BOX_PREFIX=cerastes-e1e2-, CERASTES_BOX_ENV =
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2/build/m4.5e2/box.env, CERASTES_BOX_QUOTA=capped,
capped table il 4, edg 4, work 6, lint 6, audit 4, base 4; window table 32 a lane; cap 24. During the baseline
SUM_LANES was "base il edg work lint" (24); it is back at "il edg work lint audit" (24) now (`scripts/box_lane.sh quota`
accepts it). All runs in this report ran at no more than 4 (base), 4 (il), 4 (edg), 6 (work), 6 (lint) jobs.

## The box
- `df -h` (box): /dev/md2 874G, 570G used, 260G avail, 69%. `quota -s`: 172G used, soft 290G, hard 300G (7759k files).
- Load at the start (uptime): 28.9, 37.9, 45.6 (another tenant; lower than the 60 to 90 at the session's start).
- Lanes ~/cerastes-e1e2/{base,il,edg,work,lint,audit}: 11G, 30G, 11G, 11G, 11G, 11G (session 1's cleanup left them smaller).
  Containers cerastes-e1e2-{base,il,edg,work,lint,audit} all up. Earlier sessions' directories left alone.

## Lanes (branch m4.5e2-s2, commit ac8e9027)
Shipped to il, work, lint, edg, base (not audit), each by `box_lane.sh ship` (bundle 0 s, copy 10 to 12 s, fetch 3 to 4 s),
each built with `box_lane.sh build` (il 18 s, work 7 s, lint 6 s, edg 59 s, base 60 s; base re-run 6 s). `git status --short`
empty and HEAD ac8e90273 in all five (read back over ssh). Binaries: cerastes d92c8ec2.., cerastes-fe 30ad62f0..,
cerastes-vir-selftest 9b4f0523.. have the same md5 in il, edg, base, work and lint.
Round trip, as three timed legs (not one run in one lane): lane il's ship 15.6 s and its build 18 s (incremental), and the VIR self-test's run 16 s, which ran in lane base (it was not run in lane il); sum about 50 s.

## Baseline (lane base, before any change to src/; a new directory build/e2s2-base)
- VIR self-test: build/e2s2-base/vir: "3725 lowering cases written to build/e2s2-base/vir, 640 rejection cases checked,
  0 problems" (3725 .vpr + 3725 .map; vir.log), 16 s.
- `scripts/regen_vpr.py --out build/e2s2-base/regen -j 4`: run 20261203T144943Z-495c38d7, "files expected 7808, written 7808,
  missing 0 (87 s at -j 4)": 7808 .vpr + 7808 .map (MANIFEST inside, regen.log). 342M in all.
- Frozen binaries, lane work: ~/cerastes-e1e2/work/build/e2s2-frozen/{cerastes, cerastes-fe, cerastes-fe.sh,
  cerastes-vir-selftest}; the three binaries copied with cp -p on the box host from base's build/ (md5 equal);
  cerastes-fe.sh = scripts/cerastes-fe.sh with two edits (line 15 ROOT two levels up; line 51 execs
  $ROOT/build/e2s2-frozen/cerastes-fe). Smoke: frozen cerastes-fe.sh --c23 tests/scalar/abs_value.c rc 0; frozen
  `cerastes verify tests/scalar/abs_value.c` verified.

## Lines (also in build/m4.5e2/edg-backend-state.md)
LANE il READY at ac8e9027, LANE work READY at ac8e9027, LANE lint READY at ac8e9027, LANE edg READY at ac8e9027,
LANE base READY at ac8e9027.
BASELINE READY: ~/cerastes-e1e2/base/build/e2s2-base/regen (7808+7808) and ~/cerastes-e1e2/base/build/e2s2-base/vir (3725+3725)
FROZEN READY: ~/cerastes-e1e2/work/build/e2s2-frozen

## Notes
- The audit lane is untouched (session 1's last commit); ship it before its first use.
- The work lane's old build/e2-frozen from session 1 does not exist now (removed by cleanup); none of session 1's
  baselines is reused.
- Not run: anything of R1/R3, the lint reference, S52, S51.
- Box clock runs an hour ahead of UTC. The box rule holds through 2026-12-06 (today 12-03).

Tokens: roughly 230,000 used by the end of Task 2 (an estimate; the harness shows no count).
