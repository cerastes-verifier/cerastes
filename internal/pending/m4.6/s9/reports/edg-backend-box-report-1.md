# edg-backend-box report 1: the full check of 3ed5d389 is started on clang4.cpp.al

Outcome: started 2026-12-21 15:32:27Z (box clock 16:32 UTC+1). Not finished; no result yet.

- [R] Bundle `1e4a48da..m4.6` made in $W, copied to `~/cerastes-e1e2/m4.6-s9.bundle`. Lane `~/cerastes-e1e2/base` now detached at `refs/tmp/m4.6-s9`; `git rev-parse HEAD` = 3ed5d389474500f6af0f2bc082070f31ed2c5a4e (as given); `git status --short` empty; submodules f6ef17b29e (EDG), 6b540aa45e (Silicon), 3e4d20f8fe (vlibc), no `+`.
- [R] Before: zombies 0 (none ours); `df -h ~` 874G, 485G used, 346G avail (59%); load 1.61/2.71/3.03; free -g: 251 total, 174 free, 236 available; image `cerastes-e1d:26.04` present. Old logs: no `build/m46*` and no `build/s*-check.*` existed in the lane (only f2s2-check.*, m4.5f4-s3-check.* of much older work, left alone); nothing removed.
- [R] Container (name `m4.6-s9-check`, id d9fc0cae727d), `docker inspect -f '{{.HostConfig.Init}}'` = `true`:
  `docker run -d --init --name m4.6-s9-check -v ~/cerastes-e1e2/base:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=24 cerastes-e1d:26.04 sleep infinity`
  `docker exec -d m4.6-s9-check bash -c "cd /work/cerastes && scripts/bootstrap.sh --build-only > build/m46s9-boot.log 2>&1 && CERASTES_LONG=1 scripts/check.sh > build/m46s9-check.log 2>&1; echo \$? > build/m46s9-check.exit"`
- [R] 20 s after start: bootstrap running (`ninja -C build/cmake` compiling); zombies 0; load 1.88/2.65/2.99; df unchanged.
- Logs on the box (lane `build/`): `m46s9-boot.log`, `m46s9-check.log`, `m46s9-check.exit` (exists only when finished).
- No waiter left running locally. Cleanup (`docker rm -f m4.6-s9-check`, bundles on both machines, `refs/tmp/m4.6-s9`) is pending the orchestrator's word. Local bundle: $S/m4.6-s9.bundle.
