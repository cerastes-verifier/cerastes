# edg-backend-box report 1: the full check STARTED (not finished)

Outcome: the session's full check is running on the box in container `m4.6-s10-check`, lane `~/cerastes-e1e2/base`
at 0d353fb0ae178d4f8fd98caf8f679300876d5ec5 (question 667's commit). Started 2026-12-21 23:51:47Z. Nothing else done yet.

- Bundle: `git -C $W bundle create $S/m4.6-s10.bundle 47cc9a23..m4.6`, scp to `~/cerastes-e1e2/m4.6-s10.bundle` [R].
- Lane: fetched to `refs/tmp/m4.6-s10`, detached checkout; `git rev-parse HEAD` = 0d353fb0ae178d4f8fd98caf8f679300876d5ec5
  (matches), `git status --short` empty, submodules f6ef17b29e (EDG), 6b540aa45e (Silicon), 3e4d20f8 (vlibc), no `+` [R].
- Before start: load 296.5 / 296.9 / 279.6 (1/5/15 min) at 00:51 box time (23:51Z), so CERASTES_JOBS=24 (not 48: load
  far over 100) [R]. free -g: 251 total, 65 to 74 used, 107 to 115 free, 177 to 185 available; `df -h ~`: 874G, 409G
  used, 421G free (50%) [R]. `cerastes-e1d:26.04` present [R]. Old logs `build/m46s9-*`/`build/m46*`/`build/s*-check.*`:
  none present (nothing removed; other old logs `f2s2-check.*`, `m4.5f4-s3-check.*`, `s5-prebuild.*` left, not in the
  briefing's list) [R].
- Zombies on the box: 2 `[java] <defunct>` entries, both with parent 1606429 = `python3 scripts/run_tests.py
  --pr-base= --long` of the M4.7 lane (container m4.7-s1-check); none ours [R]. Containers present: jovial_dubinsky
  (not ours, 2 minutes old), m4.7-s1-check, runner, cerastes-vlibc-shim-ref, cerastes-vlibc-shim, fedora; untouched.
- Commands run on the box:
  `docker run -d --init --name m4.6-s10-check -v ~/cerastes-e1e2/base:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=24 cerastes-e1d:26.04 sleep infinity`
  `docker inspect -f '{{.HostConfig.Init}}' m4.6-s10-check` printed `true`.
  `docker exec -d m4.6-s10-check bash -c "cd /work/cerastes && scripts/bootstrap.sh --build-only > build/m46s10-boot.log 2>&1 && CERASTES_LONG=1 scripts/check.sh > build/m46s10-check.log 2>&1; echo \$? > build/m46s10-check.exit"`
- 20 s after start: bootstrap.sh was in `ninja -C build/cmake` (compiling encode.cpp); doc deps current. The lane's
  build/ is the incremental one from session 9 (not wiped), as the briefing did not ask for a clean build [R].
- Logs (inside the lane): `~/cerastes-e1e2/base/build/m46s10-boot.log`, `m46s10-check.log`, `m46s10-check.exit`
  (exists only when finished). No waiter of mine is running locally or on the box.
- Not done: the result. Resume me to read progress or the final result; cleanup (step 6) waits for the orchestrator.

## Addendum (02:35Z, orchestrator's request after the exit-1 full check)
- Full check log copied back gzipped: `$S/box-full-check.log.gz` (151275 bytes; last line "31137 passed, 1 failed, 12 skipped, native-ok runs: clang 5997, GCC 5997") [R].
- check-remainder.sh scp'd to `~/cerastes-e1e2/base/build/check-remainder.sh` after reading it (it matches the stages of check.sh from the rerun of the timed-out test to the end) [R].
- Load at 02:34Z was 19.5/30/45.6, 24 GB used, 226 GB available: under 100, so I used CERASTES_JOBS=48 (not 24).
- Started 02:35:09Z: `docker exec -d m4.6-s10-check bash -c "cd /work/cerastes && CERASTES_JOBS=48 bash build/check-remainder.sh > build/m46s10-remainder.log 2>&1; echo \$? > build/m46s10-remainder.exit"`. 15 s later the log shows "==== rerun of the timed-out test". No waiter left.
