# edg-backend-check report 2: the box full check STARTED (not finished)

Outcome: started 2026-12-16 09:02:34 UTC (box clock 10:02) on `f6d265da399358d7e89946aaa5b8507eef8567c2` (= `git rev-parse m4.6`, working tree clean). No waiter left; poll `build/m46s2-boot.log`, `build/m46s2-check.log`, `build/m46s2-check.exit` in `~/cerastes-e1e2/base` on matt@clang4.cpp.al.

Steps [R]:
1. `git bundle create build/m4.6/s2/m4.6-s2.bundle d27523d1..m4.6` (459458 bytes); `scp` to `~/cerastes-e1e2/m4.6-s2.bundle`.
2. Lane `~/cerastes-e1e2/base` was at d27523d1; `git fetch <bundle> m4.6:refs/tmp/m4.6-s2`, `git checkout --detach refs/tmp/m4.6-s2`: HEAD = f6d265da399358d7e89946aaa5b8507eef8567c2 (equals the hash given); `git status --short` empty; submodules f6ef17b29e (edg), 6b540aa45e (silicon), 1636715fe4 (vlibc), no `+`.
3. Before: zombies 0 (0 ours); `df -h ~`: 874G, 438G used, 392G free (53%); image cerastes-e1d:26.04 present; no m4.6 container existed. Removed the lane's old `build/s*-check.*`, `s*-boot.log` (none matched) and session 1's `build/m46s1-{boot.log,check.log,check.exit}`.
4. `docker run -d --init --name m4.6-s2-check -v ~/cerastes-e1e2/base:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=24 cerastes-e1d:26.04 sleep infinity`; `docker inspect -f '{{.HostConfig.Init}}'` prints `true`. Then `docker exec -d m4.6-s2-check bash -c "cd /work/cerastes && scripts/bootstrap.sh --build-only > build/m46s2-boot.log 2>&1 && CERASTES_LONG=1 scripts/check.sh > build/m46s2-check.log 2>&1; echo $? > build/m46s2-check.exit"`.
5. After 20 s: boot log at `ninja -C build/cmake`; zombies 0; disk unchanged.

Cleanup still to do when told (briefing step 6): `docker rm -f m4.6-s2-check`; remove the bundle on both machines (local build/m4.6/s2/m4.6-s2.bundle, box ~/cerastes-e1e2/m4.6-s2.bundle) and the lane's `refs/tmp/m4.6-s2`; the lane stays detached at f6d265da; zombies and `df -h ~` after.
Local scratch of the preflight deleted (selftest/, new/); logs and report 1 kept in build/m4.6/s2/edg-backend-check/.
