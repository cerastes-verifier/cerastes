# The full check of M4.5f3 session 2 on the box (edg-backend)

The plan's rule: `CERASTES_LONG=1 scripts/check.sh` runs ONCE per session, after its last code change, the fastest way
(handoff §4). It is now: Commit 3 is the session's last code commit (the tip of the branch `m4.5f3`; I give its hash). Report
to `build/m4.5f3/s2/edg-backend-report-<k>.md` too (k from 5 on).

**The box:** `ssh matt@clang4.cpp.al` (key `~/.ssh/id_rsa`; the box's clock runs UTC+1: use `date -u`). The owner's rule:
no job cap from 21:00 to 05:00 UTC, at most 24 jobs outside it (now: use `CERASTES_JOBS=24`); never touch other
people's trees or containers (`cerastes-vlibc-shim`, `cerastes-vlibc-shim-ref`, `fedora` are not ours); containers
always `docker run --init`. **The lane:** `~/cerastes-e1e2/base` (detached at `aa48ba11`, session 1's Commit 1 BEFORE the owner rebased the
branch: `aa48ba11` is not on the branch now; it holds `fff1fa2f`, which is). Do not create another lane.

1. Locally: `git -C /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3 bundle create
   build/m4.5f3/s2/m4.5f3-s2.bundle fff1fa2f..m4.5f3`; `scp` it to `~/cerastes-e1e2/m4.5f3-s2.bundle`.
2. On the box, in the lane: `git fetch ~/cerastes-e1e2/m4.5f3-s2.bundle m4.5f3:refs/tmp/m4.5f3-s2`, `git checkout
   --detach refs/tmp/m4.5f3-s2`; confirm `git rev-parse HEAD` equals the local branch tip and `git status` is clean (but
   for the build directory); `git submodule status` shows the pins `f0ed5525af`, `6b540aa45e`, `1636715fe4` with no `+`
   (no pin moved in session 2).
3. Record first: zombies `ps -eo stat,ppid,user,args | awk '$1 ~ /^Z/' | wc -l` (and how many are ours); `df -h ~`;
   remove the lane's old `build/s*-check.log` and `build/s*-check.exit` (or judge by the exit file and the log's time).
4. `docker run -d --init --name m4.5f3-s2-check -v ~/cerastes-e1e2/base:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04
   -e CERASTES_JOBS=24 cerastes-e1d:26.04 sleep infinity` (check `docker inspect -f '{{.HostConfig.Init}}'
   m4.5f3-s2-check` prints `true`); then `docker exec -d m4.5f3-s2-check bash -c "cd /work/cerastes &&
   scripts/bootstrap.sh --build-only > build/s2f3-boot.log 2>&1 && CERASTES_LONG=1 scripts/check.sh >
   build/s2f3-check.log 2>&1; echo \$? > build/s2f3-check.exit"`.
5. Hand back right after the start (the command lines, the container's Init, the time). Do NOT keep a waiter in the
   background across a hand-back. When asked: the exit code, the last lines of `s2f3-check.log` (tests passed, failed,
   skipped; the VIR self-test; the lint; the token table; the walker oracle; docs), every failure quoted.
6. Cleanup when the orchestrator says (after the result): `docker rm -f m4.5f3-s2-check`; leave the lane at the new commit
   (say it); remove the bundle on both machines and the lane's `refs/tmp/m4.5f3-s2`; zombies and disk after.
