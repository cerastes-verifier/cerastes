# The full check of M4.5f5 session 2 on the box (edg-backend-l)

Read `build/m4.5f5/s2/briefings/common.md`. The plan's rule: `CERASTES_LONG=1 scripts/check.sh` runs ONCE per session,
after its last code change, the fastest way (handoff §4; the memory note "fastest full check"). It is now: Commit 3 is
the session's last code commit. Report to `build/m4.5f5/s2/edg-backend-l-report-<k>.md` too.

**The box:** `ssh matt@clang4.cpp.al` (key `~/.ssh/id_rsa`). The owner's rule there: no job cap from 21:00 to 05:00 UTC,
**at most 24 jobs outside it (now)**; never touch other people's trees or containers; containers always
`docker run --init`.
**The lane:** `~/cerastes-e1e2/base` is kept for this check (clean, detached at `1d23712e` = session 1's Commit 1 before
the owner's rewrite of the branch onto `main`; it holds `acb6ecc1`, an ancestor of today's branch). Do not create
another lane.

Steps (report each with its output):
1. Locally: `git -C /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5 bundle create
   build/m4.5f5/s2/m4.5f5-s2.bundle acb6ecc1..m4.5f5`; `scp` it to the box (`~/cerastes-e1e2/m4.5f5-s2.bundle`).
2. On the box, in the lane: `git fetch ~/cerastes-e1e2/m4.5f5-s2.bundle m4.5f5:refs/tmp/m4.5f5-s2`, `git checkout
   --detach refs/tmp/m4.5f5-s2`; confirm `git rev-parse HEAD` equals the local branch tip and `git status` is clean
   (but for the build directory); `git submodule status` shows the pins `f0ed5525af`, `6b540aa45e`, `1636715fe4` with no
   `+` (no pin moved this row).
3. Count zombies first: `ps -eo stat,ppid,user,args | awk '$1 ~ /^Z/' | wc -l` (record it, and how many are the
   session's); `df -h ~` (record it).
4. `docker run -d --init --name m4.5f5-s2-check -v ~/cerastes-e1e2/base:/work/cerastes -e
   CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=24 cerastes-e1d:26.04 sleep infinity` (check
   `docker inspect -f '{{.HostConfig.Init}}' m4.5f5-s2-check` prints `true`; if the image name differs, use the one
   session 1 used and say so); then `docker exec -d m4.5f5-s2-check bash -c "cd /work/cerastes &&
   scripts/bootstrap.sh --build-only > build/s2-boot.log 2>&1 && CERASTES_LONG=1 scripts/check.sh > build/s2-check.log
   2>&1; echo \$? > build/s2-check.exit"`.
5. Hand back right after the start (the command lines, the container's Init, the time). Then the orchestrator asks you
   for the result; do NOT keep a waiter in the background across a hand-back; when asked: the exit code, the last lines
   of `s2-check.log` (the counts: tests passed, failed, skipped; the VIR self-test; the lint), every failure quoted.
6. Cleanup when the orchestrator says (after the result): `docker rm -f m4.5f5-s2-check`; leave the lane at the new
   commit (the next session's check uses it: say its commit); remove the bundle on both machines and the lane's
   `refs/tmp/m4.5f5-s2`; zombies and disk after.
