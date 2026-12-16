# edg-backend-check report 3: cleanup after the green box check (f6d265da)

Outcome: cleanup done, nothing denied. Check result before cleanup [R]: m46s2-check.exit = 0, log tail "check.sh: all green", "long tier: ran (CERASTES_LONG=1)".

- Box before: zombies 0 (matt's 0); `df -h ~` 874G, 438G used, 392G free, 53%. Container m4.6-s2-check "Up 3 hours"; its processes: docker-init and `sleep infinity` only (no java, z3, cerastes, run_tests, nohup of matt's).
- Containers: removed `m4.6-s2-check` (`docker rm -f`). Kept (untouched): cerastes-vlibc-shim, cerastes-vlibc-shim-ref, fedora, drone-*, runner. `docker ps -a | grep -c m4.6` = 0 after.
- Processes: no process of ours left (0 matching java/z3/run_tests/nohup/cerastes owned by matt after).
- Removed on the box: ~/cerastes-e1e2/m4.6-s2.bundle; ref refs/tmp/m4.6-s2 (`git update-ref -d`; `for-each-ref refs/tmp` = 0); lane build/m46s2-boot.log, m46s2-check.log, m46s2-check.exit. Lane ~/cerastes-e1e2/base kept, detached at f6d265da399358d7e89946aaa5b8507eef8567c2, build/ kept; ~/cerastes-e1e2 holds only `base`.
- Removed locally: build/m4.6/s2/m4.6-s2.bundle (gone).
- Box after: zombies 0 (matt's 0); `df -h ~` 874G, 438G used, 392G free, 53% (unchanged).
