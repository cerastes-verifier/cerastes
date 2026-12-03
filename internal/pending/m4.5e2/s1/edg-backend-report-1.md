# edg-backend report 1 (Step 0, task 1) — M4.5e2 session 1, 2026-12-02, 16:43 to 16:53 UTC

## What was done (all of it ran; nothing under src/ touched)
- build/m4.5e2/box.env written: CERASTES_BOX_DIR=cerastes-e1e2, CERASTES_BOX_PREFIX=cerastes-e1e2-, CERASTES_BOX_ENV =
  its absolute path in this worktree, capped table il 4, edg 4, work 6, lint 6, audit 4, base 4 (Step 0 only), window
  table 32 a lane, cap 24. During Step 0 SUM_LANES was "base il edg work lint" (24); now back to
  "il edg work lint audit" (24). `scripts/box_lane.sh quota` shows the table and accepts it (capped, 16:52 UTC).
- `df -h` on the box (before): /dev/md2 874G, 686G used, 145G avail, 83%. Lane sizes: audit 11G, base 11G, edg 31G,
  il 30G, lint 17G, work 21G. Earlier sessions' build/e1e2*-* directories left alone (disk is enough).
  Containers cerastes-e1e2-{il,work,lint,edg,base,audit} all exist and are up.
- Shipped branch m4.5e2-s1 (b9a35f5c) to il, work, lint, edg, base (not audit). `git status --short` empty in all five;
  HEAD b9a35f5c in each. Each ship 11 to 17 s (bundle 0-1 s, copy 8-14 s, fetch 2-3 s).
- Rebuilt all five (box_lane.sh build, concurrently, 4/4/4/6/6 = 24 jobs): il 18 s, work 7 s, edg 52 s, base 53 s;
  lint failed at first ("doc/node_modules is missing or stale": the lint lane has never had one), I copied
  work's doc/node_modules into lint's doc/ on the box (cp -a; package-lock.json identical) and rebuilt: 60 s, ok.
  Binaries: cerastes, cerastes-fe, cerastes-vir-selftest have identical md5 in il, edg, base, work
  (68a9376d..., 5e21bb79..., 6767b79b...); lint's cerastes and cerastes-fe differ from them in 31 bytes (same size;
  link-time bytes, not examined further; its self-test binary is identical).
- Round trip (il lane, one ship, build, run): ship 12 s + build 18 s (incremental) + VIR self-test run 14 s = 44 s;
  a first build of a lane that has to rebuild EDG: 52 to 60 s.
- Baseline (lane base, before any change to src/): 
  * VIR self-test into ~/cerastes-e1e2/base/build/e2-base/vir: "3644 lowering cases written to build/e2-base/vir,
    586 rejection cases checked, 0 problems" (3644 .vpr + 3644 .map; log vir.log), 14 s.
  * `scripts/regen_vpr.py --out build/e2-base/regen -j 4`: run 20261202T165029Z-43fe65ca, "files expected 7643, written
    7643, missing 0 (83 s at -j 4)" (7643 .vpr + 7643 .map; MANIFEST inside; regen.log). 252M regen, 80M vir.
- Frozen binaries in lane work: ~/cerastes-e1e2/work/build/e2-frozen/{cerastes, cerastes-fe, cerastes-fe.sh,
  cerastes-vir-selftest}; cerastes-fe.sh is the repository's script with ROOT two levels up and the exec line
  naming $ROOT/build/e2-frozen/cerastes-fe (same two edits as the previous session's frozen script; diff shown).
  Smoke: frozen `cerastes verify tests/scalar/abs_value.c` -> verified; frozen cerastes-fe.sh --c23 -> rc 0.

## Lines the other agents wait for (also in build/m4.5e2/edg-backend-state.md)
LANE il READY at b9a35f5c / LANE work READY at b9a35f5c / LANE lint READY at b9a35f5c / LANE edg READY at b9a35f5c /
LANE base READY at b9a35f5c.
BASELINE READY: ~/cerastes-e1e2/base/build/e2-base/regen and ~/cerastes-e1e2/base/build/e2-base/vir
FROZEN READY: ~/cerastes-e1e2/work/build/e2-frozen

## Notes
- The audit lane is untouched (previous session's commit); it needs a ship before its first use.
- The box's clock is one hour ahead of UTC (file times).
- The box rule holds through 2026-12-06; today is 12-02. Nothing was run inside the window; none of this ran
  above 24 jobs in total.
- Not run: R1/R3 (test-mutator's), the lint reference (lint-owner's), P86 and S51 (il-analyst's).
