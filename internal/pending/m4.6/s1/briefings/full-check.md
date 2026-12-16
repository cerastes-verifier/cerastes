# The full check of M4.6 session 1 on the box (edg-backend)

The plan's rule: `CERASTES_LONG=1 scripts/check.sh` runs ONCE per session, after its last code change, the fastest
way. Commit R is this session's last code change (the orchestrator's context was compacted, so the session closes at
its first split point; Part A moves to session 2). The orchestrator gives you the branch tip's hash. Report to
`build/m4.6/s1/edg-backend-report-<k>.md` (k from 7 on) and your hand-back. Never call the advisor.

**The box:** `ssh matt@clang4.cpp.al` (key `~/.ssh/id_rsa`; the box's clock runs UTC+1: use `date -u`). The owner's
rule: no job cap from 21:00 to 05:00 UTC, at most 24 jobs outside it (now, before 05:00 UTC: `CERASTES_JOBS=48`, as
session 5 of M4.5f3 used; if you start after 04:00 UTC, use 24). Never touch other people's trees or containers
(`cerastes-vlibc-shim`, `cerastes-vlibc-shim-ref`, `fedora`, `drone-*`, `runner` are not ours); containers always
`docker run --init`. **The lane:** `~/cerastes-e1e2/base` (detached at `59ec3976`, M4.5f3 session 6's tip). Do not
create another lane.

1. Locally: `git -C /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6 bundle create
   build/m4.6/s1/m4.6-s1.bundle 59ec3976..m4.6`; `scp` it to `~/cerastes-e1e2/m4.6-s1.bundle`.
2. On the box, in the lane: `git fetch ~/cerastes-e1e2/m4.6-s1.bundle m4.6:refs/tmp/m4.6-s1`, `git checkout --detach
   refs/tmp/m4.6-s1`; confirm `git rev-parse HEAD` equals the hash the orchestrator gave and `git status` is clean
   (but for the build directory); `git submodule status` shows the pins `f6ef17b29e`, `6b540aa45e`, `1636715fe4`
   with no `+` (no pin moved since `59ec3976`).
3. Record first: zombies `ps -eo stat,ppid,user,args | awk '$1 ~ /^Z/' | wc -l` (and how many are ours); `df -h ~`;
   the image `cerastes-e1d:26.04` exists (`docker image ls`); remove the lane's old `build/s*-check.log`,
   `build/s*-check.exit`, `build/s*-boot.log` (or judge by the exit file and the log's time).
4. `docker run -d --init --name m4.6-s1-check -v ~/cerastes-e1e2/base:/work/cerastes -e
   CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=48 cerastes-e1d:26.04 sleep infinity` (check `docker inspect -f
   '{{.HostConfig.Init}}' m4.6-s1-check` prints `true`); then `docker exec -d m4.6-s1-check bash -c "cd
   /work/cerastes && scripts/bootstrap.sh --build-only > build/m46s1-boot.log 2>&1 && CERASTES_LONG=1
   scripts/check.sh > build/m46s1-check.log 2>&1; echo \$? > build/m46s1-check.exit"`.
5. Hand back right after the start (the command lines, the container's Init, the time, zombies and disk). Do NOT keep
   a waiter in the background across a hand-back. When asked: the exit code, the last lines of `m46s1-check.log`
   (tests passed, failed, skipped; the native-ok runs; check-headers; the VIR self-test; the lint; the token table;
   the walker oracle; docs), every failure quoted in full.
6. Cleanup when the orchestrator says (after the result): `docker rm -f m4.6-s1-check`; leave the lane at the new
   commit (say it); remove the bundle on both machines and the lane's `refs/tmp/m4.6-s1`; zombies and `df -h ~` after.
