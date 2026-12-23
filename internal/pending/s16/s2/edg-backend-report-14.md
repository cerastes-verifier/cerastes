# edg-backend report 14 (S16 session 2; agent edg-backend-6): the full check is started on the box

**Outcome: running** [R]. `box.sh check 1d1126052feb6d09863013b141c73028ae7baa06 64`, started 03:40:10Z, after the M5b EDG suite
(cerastes-edg-m5b-U-3054369) had ended (seen gone 03:38:55Z; past its 03:35Z last start). No cerastes check of another session ran.
- Load at start 67.6 / 89.9 / 89.2 (others' drone CI; a cir-lib-x4i container, not cerastes), 210 GB available, 470G free.
- Lane ~/cerastes-s16/base: HEAD 1d1126052f, `git status --porcelain` empty; EDG f6ef17b29e, Silicon 6b540aa45e, vlibc 3e4d20f.
- s16-check: Init true, memory 182536110080 (170g).
- The check.sh process: CERASTES_LONG=1, CERASTES_JOBS=64, CERASTES_CHECK_BASE unset (the container's own env says JOBS=16; the
  exec's 64 overrides it).
- Bootstrap ended; check.sh passed edg tree, vlibc tree, build, lint, edg configuration; in "harness self-test" at 03:46:23Z
  (5 min in, 1.5 min CPU). No result yet.
- Zombies on the box: up to 17 seen, all cpfe-cir under a python3 of another container (user matt too, so "mine" counts them);
  none under s16-check.

On the box: log /home/matt/cerastes-s16/base/build/s16/full-check.log (bootstrap: full-boot.log), exit file
/home/matt/cerastes-s16/base/build/s16/full.exit.

    ssh -o BatchMode=yes -i ~/.ssh/id_rsa matt@clang4.cpp.al 'cd ~/cerastes-s16/base/build/s16; cat full.exit 2>/dev/null || echo running; tail -15 full-check.log'

Cleanup later, on the orchestrator's word: S2/tools/box.sh cleanup row (container, lane, bundles, refs/tmp/s16-s2-box).
