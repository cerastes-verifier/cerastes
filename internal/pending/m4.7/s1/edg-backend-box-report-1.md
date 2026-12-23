# edg-backend-box report 1 (M4.7 s1, phase 1)

**Outcome: the lane is ready.** `~/cerastes-m4.7/base` on clang4 is at a66e596e, the full `scripts/bootstrap.sh` ran in our
container and exited 0 (about 22:05Z to before 22:10Z). No test, check or verifier run was made (not asked). [R]

## Before (22:03Z) [R]
- load 28.17/14.77/10.94; free -g: 251 total, 135 free, 219 available; `df -h ~`: 874G, 398G used, 433G avail (48%)
- zombies: none; no `m4.*` container running (so no `m4.6-s10*`); other containers: `cir-*`, `runner`,
  `cerastes-vlibc-shim`, `cerastes-vlibc-shim-ref`, `fedora` (untouched); image `cerastes-e1d:26.04` present

## The lane [R]
- Script: `$S/edg-backend-box/lane.sh` (shellcheck clean; copy on the box `~/cerastes-m4.7/lane.sh`): `git clone
  --no-hardlinks` of `~/cerastes-e1e2/base` (only read), bundle 47cc9a23..m4.7 (`$S/m4.7-s1.bundle`), detached at
  a66e596e225e11ee25b5db9f574c5066505f9b99; the clone's `origin` remote removed.
- Submodules cloned from the base lane's module stores as copies (no alternates file found), URLs set back to the real ones,
  remote-tracking refs copied: EDG f6ef17b29e, Silicon 6b540aa45e, silver f02e701, vlibc 3e4d20f; `git status` clean;
  `edg_tree.py check` and `vlibc_tree.py check` passed in the container.
- Container: `m4.7-s1-check`, `docker run -d --init ... -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=64
  cerastes-e1d:26.04 sleep infinity`; Init=true; user `runner` uid 1009 = `matt`, so its files are removable by `matt`.
  Left running (only `docker-init` and `sleep`).
- Bootstrap: `docker exec -d` with CERASTES_CLANG_MAJOR=21 CERASTES_GCC_MAJOR=16 (as the base lane's toolchain.env)
  CERASTES_BUILD_JOBS=48; log `build/m47s1-fullboot.log`, exit file 0. One warning: node v22.22.1 where
  `doc/.node-version` asks for 26 (the older lane's `ci-toolchain.txt` also shows v22.22.1). `build/cerastes`, `cerastes-fe`,
  `cerastes-vir-selftest`, `silicon.jar` present.

## After (22:10Z) [R]
load 11.20/11.88/11.06; 213 GB available; 428G disk avail; lane 6.4G; zombies none.

## Jobs for phase 2
**CERASTES_JOBS=64** (already in the container's env): 64 x about 2.5 GB = 160 GB of 213 GB available [I for the per-run
size, from the briefing]. Uncapped only from 21:00 to 05:00 UTC; if phase 2 starts outside that window I will use
`docker exec -e CERASTES_JOBS=24`. I recheck load, memory and `m4.6-s10*` containers before starting.

## Needed from you
The final hash (I bundle `a66e596e..m4.7`). No decision needed.
