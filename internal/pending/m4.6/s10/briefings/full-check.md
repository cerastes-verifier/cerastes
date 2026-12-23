# The full check of M4.6 session 10 on the box (edg-backend-box)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s10`; you touch no repository file). Role `edg-backend-box`:
reports `$S/edg-backend-box-report-<k>.md`, state `$S/edg-backend-box-state.md`. Never call the advisor. The plan's
rule: `CERASTES_LONG=1 scripts/check.sh` runs ONCE per session, after its last code change. The orchestrator gives you
the branch tip's hash (question 667's commit) in the message that starts you.

**The box:** `ssh matt@clang4.cpp.al` (key `~/.ssh/id_rsa`; its clock runs UTC+1: use `date -u`). Shared with others'
CI (load about 700 at 03:20Z on 12-21; 16 at 20:43Z). No job cap from 21:00 to 05:00 UTC; the run is in that window:
check `uptime` and `free -g` first and use `CERASTES_JOBS=48` if the load is under about 100 and 200 GB are free, else
24 (say which and why). Never touch other people's trees or containers (`cerastes-vlibc-shim`, `cerastes-vlibc-shim-ref`,
`fedora`, `drone-*`, `runner`, `cir-config-*` (another project), the owner's `side-has-include-check` and `~/cerastes-e1e2/side-hasinc*` are not ours).
Containers always `docker run --init`. **The lane:** `~/cerastes-e1e2/base` (detached at `47cc9a23`, session 9's full-check
commit, per handoff). Do not create another lane.

1. Locally: `git -C $W bundle create $S/m4.6-s10.bundle 47cc9a23..m4.6`; `scp` it to `~/cerastes-e1e2/m4.6-s10.bundle`.
2. On the box, in the lane: `git fetch ~/cerastes-e1e2/m4.6-s10.bundle m4.6:refs/tmp/m4.6-s10`, `git checkout --detach
   refs/tmp/m4.6-s10`; confirm `git rev-parse HEAD` equals the hash given and `git status` is clean (but for the build
   directory); `git submodule status` shows `f6ef17b29e` (EDG), `6b540aa45e` (Silicon), `3e4d20f` (vlibc) with no `+`.
3. Record first: zombies `ps -eo stat,ppid,user,args | awk '$1 ~ /^Z/' | wc -l` (and how many are ours); `df -h ~`;
   `uptime`; `free -g`; `docker image ls` shows `cerastes-e1d:26.04`; remove the lane's old logs of earlier sessions
   (`build/m46s9-*` and older `build/m46*`, `build/s*-check.*`).
4. `docker run -d --init --name m4.6-s10-check -v ~/cerastes-e1e2/base:/work/cerastes -e
   CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=<48 or 24> cerastes-e1d:26.04 sleep infinity` (`docker inspect -f
   '{{.HostConfig.Init}}' m4.6-s10-check` must print `true`); then `docker exec -d m4.6-s10-check bash -c "cd
   /work/cerastes && scripts/bootstrap.sh --build-only > build/m46s10-boot.log 2>&1 && CERASTES_LONG=1
   scripts/check.sh > build/m46s10-check.log 2>&1; echo \$? > build/m46s10-check.exit"`.
5. Hand back right after the start (the command lines, the container's Init, the time, zombies, disk, load). Do NOT keep
   a waiter in the background across a hand-back. When resumed: the progress (the log's last lines, the count of PASS
   and FAIL lines so far) or, when `m46s10-check.exit` exists, the exit code and the last lines of `m46s10-check.log`
   (tests passed, failed, skipped; the native-ok runs; check-headers; the VIR self-test and its run; the lint; the
   token table; the walker oracle; docs; `check_parts.py verify`; the final line, which must be `check.sh: all green`),
   every failure quoted in full with its reason (a timeout says so).
6. Cleanup only when the orchestrator says: `docker rm -f m4.6-s10-check`; leave the lane at the new commit (say it);
   remove the bundle on both machines and the lane's `refs/tmp/m4.6-s10`; zombies and `df -h ~` after.
