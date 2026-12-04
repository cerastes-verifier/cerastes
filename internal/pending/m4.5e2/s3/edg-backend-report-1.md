# edg-backend report 1 (Step 0, Task 1) — M4.5e2 session 3, 2026-12-03, 20:46 to 20:57 UTC

Nothing under src/ touched. All of the below ran unless it says "not run".

## box.env
build/m4.5e2/box.env written (CERASTES_BOX_DIR=cerastes-e1e2, PREFIX cerastes-e1e2-, CERASTES_BOX_ENV = its absolute path in
the m4.5e2-s3 worktree, QUOTA=capped; capped il 4, edg 4, work 6, lint 6, audit 4, base 4, cap 24; window 32 a lane; TMPDIR =
build/m4.5e2/tmp). SUM_LANES was "base il edg work lint" (24) during the baseline and is back at "il edg work lint audit" (24);
`quota capped` accepts it. Table in force at the end: capped (20:55 UTC; the window opens at 21:00, the orchestrator switches).
Every run below ran at no more than the lane's capped count (base 4, work 6, others 4/6 for builds).

## The box
- `df -h /home/matt`: /dev/md2 874G, 571G used, 259G avail, 69%. `quota -s`: 173G used (soft 290G, hard 300G), 7773k files.
- Load on the box (`ssh ... uptime`, the only readings I have): 513 / 155 / 66 at 20:46 UTC (box clock 21:46), and 1150 / 971 / 775
  at 21:12 UTC (box clock 22:12): another tenant. I read no load between those two times, so EVERY timing in this report and in
  report 2 (builds, the self-test's 23 s, regen's 152 s and 139 s at -j 4 against session 2's 87 s at the same -j on a quieter box,
  rejections.py's 49 and 53 s) was taken under an UNKNOWN, probably high, box load and decides nothing. (The `1.1 / 1.6 / 1.6` an
  earlier draft showed was this workstation's `uptime`, not the box's.)
- Lanes ~/cerastes-e1e2/{audit 11G, base 11G, edg 11G, il 30G, lint 11G, work 11G}; containers cerastes-e1e2-* all up.
  Earlier sessions' directories left alone. The box clock runs an hour ahead of UTC.

## Lanes (branch m4.5e2-s3 = aeffe16c)
Shipped to work, lint, il, edg, base (not audit): bundle 0-1 s, copy 8-15 s, fetch 3-4 s each. Built with `box_lane.sh build`:
work 92 s (first, while the box was loaded), lint/il/edg/base in parallel (4 lanes at once; their job counts 6+4+4+4 = 18, with
work idle, within the cap 24) about 78 s together. `git status --short` empty and HEAD aeffe16c in all five (read back over ssh). Binaries have the same md5
in all five lanes: cerastes 8a4e719c2483, cerastes-fe 37a43497d0d4, cerastes-vir-selftest 2dd7fd5d812d.
Round trip as one lane's real legs (lane edg, e2-edg40 ship about 14 s, `build --fast` 21 s, a `rejections.py` run 49 s, measured in
report 2; the first full builds above are not a round trip). Earlier draft's mixed-lane figure dropped. All under unknown load.
The audit lane is untouched (still at c80c7ba120, session 2's commit); ship it before its first use.

## Baseline (lane base, before any change to src/; new directory build/e2s3-base)
- VIR self-test (23 s): build/e2s3-base/vir: "3738 lowering cases written to build/e2s3-base/vir, 641 rejection cases checked,
  0 problems"; 3738 .vpr + 3738 .map; vir.log.
- `scripts/regen_vpr.py --out build/e2s3-base/regen -j 4`: run 20261203T205222Z-15de031b, "files expected 7832, written 7832,
  missing 0 (152 s at -j 4)": 7832 .vpr + 7832 .map, MANIFEST and regen.log inside. 344M for the directory.
  (Session 2's baseline was 7808 / 3725: the difference is Part X's flips and cases.)
- Frozen binaries, lane work: ~/cerastes-e1e2/work/build/e2s3-frozen/{cerastes, cerastes-fe, cerastes-fe.sh, cerastes-vir-selftest}
  (cp -p of the work lane's own build, md5 equal to base's); cerastes-fe.sh = scripts/cerastes-fe.sh with two edits (line 15 ROOT
  two levels up; line 51 execs $ROOT/build/e2s3-frozen/cerastes-fe). It must run inside the work container (build/env.sh names
  /work/cerastes): `box_lane.sh run work build/e2s3-frozen/cerastes-fe.sh ...`. The driver `cerastes` embeds the front end
  in-process (no cerastes-fe lookup), so the frozen `cerastes` is self-contained. Smoke: frozen cerastes-fe.sh --c23
  tests/scalar/abs_value.c rc 0; frozen `cerastes verify tests/scalar/abs_value.c` verified (rc 0).

## Runs that are not listed for me in plan section 4, and the table
- The baseline's `rejections.py` record (build/e2s3-rejected-base.txt, 4221 lines, 53 s, lane base, -j 4) is R3, which plan section 4
  (line 295) lists for the test-mutator in lane `work` on frozen binaries; line 300 lists for me only the encoder half's
  `rejections.py --base` in lane edg. I needed a base record to compare against and made one on the baseline binaries (lane base,
  aeffe16c, the same binaries as the frozen ones); report it as an UNLISTED run. The copy of the baseline's regen into lane edg
  (`cp -r`, 344M) is a copy, not a run. Both are reusable: the test-mutator can compare its R3 with mine.
- Of the lane base runs, the self-test (20:51) and regen (20:52 to 20:55) ran while SUM_LANES was still "base il edg work lint" (24);
  the `rejections.py` record (20:56 UTC, 53 s, -j 4) ran AFTER I had set SUM_LANES back to "il edg work lint audit", so base's 4 jobs
  were outside the sum then (the other lanes' counts add up to 24 without base). Nothing else of mine ran beside it; I did not check
  what the other agents ran at that minute.

## Lines written into the state file
BOX.ENV READY; LANE work/lint/il/edg/base READY at aeffe16c; BASELINE READY: ~/cerastes-e1e2/base/build/e2s3-base/{regen,vir};
FROZEN READY: ~/cerastes-e1e2/work/build/e2s3-frozen.
Not run: anything of Task 2.
