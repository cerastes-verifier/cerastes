# edg-backend-b report 3 (S11 session 1): the box prepared for the full check

Times UTC (2026-12-22). All [R] (my commands' output; logs `S/edg-backend-b/box-{lane,build}.log`, box `build/s11/boot-c1.log`).

**The lane is ready and Commit 1 is built in it. `check.sh` was not started.**

- Before (03:17:47Z): zombies 0; disk 390G free (54%); load 1.47, 6.46, 32.59; 235 GB available. No other session's check
  container (only `cir-config-*`, `runner`, the two vlibc shims, `fedora`: none ours, none touched).
- Lane `~/cerastes-s11/base`: `cp -a` of `~/cerastes-e1e2/base` (no container was on it), `build/cmake`, the three binaries
  and old logs removed from the copy; checked out `cb9497fd364256b88d1f8db74327203be64d3379` from a bundle;
  `git status --porcelain` empty.
- Pins: EDG `f6ef17b29e`, Silicon `6b540aa45e` (silver `f02e70106`), vlibc `3e4d20f8`; none marked `+`, `-` or `U`.
- Container `s11-check` (`cerastes-e1d:26.04`, `--init` confirmed, running `sleep infinity` only).
- `scripts/bootstrap.sh --build-only` with `CERASTES_JOBS=24`: rc 0, ended about 03:23Z; binaries also frozen in the
  lane at `build/s11/frozen/c1/`. One warning, the known one (node v22.22.1, `doc/.node-version` asks 26).
- After (03:23:36Z): zombies 0; disk 378G free (55%); load 15.9, 7.9, 24.5.

Next, on your hash: `S/tools/box.sh check <final commit>` (bundle, checkout, `bootstrap --build-only`,
`CERASTES_LONG=1 scripts/check.sh`, detached). Jobs: 48 until 05:00Z if load <= 100, else 24; `box.sh poll` reads it.

Small script change: `box.sh build` takes an optional job count. A local ref `refs/tmp/s11-s1-box` exists until
`box.sh cleanup`. No process or waiter of mine is running here; the container stays up on the box for the check.
