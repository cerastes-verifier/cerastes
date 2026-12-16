# edg-backend report 7: the session's full check is started on the box (not finished; no waiter left)

Started 2026-12-16 00:23 UTC (box clock 01:23). Lane `~/cerastes-e1e2/base` on `matt@clang4.cpp.al`, HEAD `d27523d1912b9d7c77fc1d0e7425b026553e708e` (= the branch tip you gave), `git status` clean, `git submodule status`: `f6ef17b29e` (edg), `6b540aa45e` (silicon), `1636715fe4` (vlibc), no `+`. [R]

Commands (all run):
1. Local: `git bundle create build/m4.6/s1/m4.6-s1.bundle 59ec3976..m4.6` (372 KB); `scp -i ~/.ssh/id_rsa build/m4.6/s1/m4.6-s1.bundle matt@clang4.cpp.al:cerastes-e1e2/m4.6-s1.bundle` (exit 0).
2. Box, lane: `git fetch ~/cerastes-e1e2/m4.6-s1.bundle m4.6:refs/tmp/m4.6-s1`; `git checkout --detach refs/tmp/m4.6-s1`.
3. Before: zombies 0 on the box; `df -h ~` 874G, 399G used, 432G free (49%); image `cerastes-e1d:26.04` present; box load average about 57-70 (other users' drone and cir-config containers up; not ours). Removed the lane's old `build/s*-check.*`, `s*-boot*` logs (kept `e1d-work-bootstrap21.log`, `f2s2-*`, `m4.5f4-s3-check.*`, which my patterns do not name).
4. `docker run -d --init --name m4.6-s1-check -v ~/cerastes-e1e2/base:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=48 cerastes-e1d:26.04 sleep infinity` (container id `c850cb10...`; `docker inspect -f '{{.HostConfig.Init}}'` prints `true`), then `docker exec -d m4.6-s1-check bash -c "cd /work/cerastes && scripts/bootstrap.sh --build-only > build/m46s1-boot.log 2>&1 && CERASTES_LONG=1 scripts/check.sh > build/m46s1-check.log 2>&1; echo $? > build/m46s1-check.exit"`.
5. After 20 s: bootstrap done ("toolchain ready", java 17, z3 4.16.0, clang-format 23.1.3, clang-21, gcc-16); `m46s1-check.log` is at "==== lint" (shellcheck running); container `Up`; zombies 1 (a transient one; none listed by the next `ps`); disk 398G used.

Files on the box (lane `build/`): `m46s1-boot.log`, `m46s1-check.log`, `m46s1-check.exit` (written when the check ends; absent while it runs). No waiter of mine runs, here or on the box. Cleanup (step 6) waits for your word: `docker rm -f m4.6-s1-check`, the bundle on both machines, `refs/tmp/m4.6-s1`, zombies and `df -h ~`; the lane stays at `d27523d1`.
