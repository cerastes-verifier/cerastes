# The full check of M4.6 session 2 on the box (a fresh edg-backend)

The plan's rule: `CERASTES_LONG=1 scripts/check.sh` runs ONCE per session, after its last code change, the fastest
way. Commit 2 (Part B, the string atoms) is this session's last code change. The orchestrator gives you the branch tip's hash. Report to
`build/m4.6/s2/edg-backend-check-report-<k>.md` and your hand-back. Never call the advisor.

**The box:** `ssh matt@clang4.cpp.al` (key `~/.ssh/id_rsa`; the box's clock runs UTC+1: use `date -u`). The owner's
rule: no job cap from 21:00 to 05:00 UTC, at most 24 jobs outside it: **`CERASTES_JOBS=24`** (the check starts after
05:00 UTC). Never touch other people's trees or containers
(`cerastes-vlibc-shim`, `cerastes-vlibc-shim-ref`, `fedora`, `drone-*`, `runner` are not ours); containers always
`docker run --init`. **The lane:** `~/cerastes-e1e2/base` (detached at `d27523d1`, session 1's Commit R; its `build/` is kept). Do not
create another lane.

1. Locally: `git -C /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6 bundle create
   build/m4.6/s2/m4.6-s2.bundle d27523d1..m4.6`; `scp` it to `~/cerastes-e1e2/m4.6-s2.bundle`.
2. On the box, in the lane: `git fetch ~/cerastes-e1e2/m4.6-s2.bundle m4.6:refs/tmp/m4.6-s2`, `git checkout --detach
   refs/tmp/m4.6-s2`; confirm `git rev-parse HEAD` equals the hash the orchestrator gave and `git status` is clean
   (but for the build directory); `git submodule status` shows the pins `f6ef17b29e`, `6b540aa45e`, `1636715fe4`
   with no `+` (no pin moved since `d27523d1`).
3. Record first: zombies `ps -eo stat,ppid,user,args | awk '$1 ~ /^Z/' | wc -l` (and how many are ours); `df -h ~`;
   the image `cerastes-e1d:26.04` exists (`docker image ls`); remove the lane's old `build/s*-check.log`,
   `build/s*-check.exit`, `build/s*-boot.log` (or judge by the exit file and the log's time).
4. `docker run -d --init --name m4.6-s2-check -v ~/cerastes-e1e2/base:/work/cerastes -e
   CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=24 cerastes-e1d:26.04 sleep infinity` (check `docker inspect -f
   '{{.HostConfig.Init}}' m4.6-s2-check` prints `true`); then `docker exec -d m4.6-s2-check bash -c "cd
   /work/cerastes && scripts/bootstrap.sh --build-only > build/m46s2-boot.log 2>&1 && CERASTES_LONG=1
   scripts/check.sh > build/m46s2-check.log 2>&1; echo \$? > build/m46s2-check.exit"`.
5. Hand back right after the start (the command lines, the container's Init, the time, zombies and disk). Do NOT keep
   a waiter in the background across a hand-back. When asked: the exit code, the last lines of `m46s2-check.log`
   (tests passed, failed, skipped; the native-ok runs; check-headers; the VIR self-test; the lint; the token table;
   the walker oracle; docs), every failure quoted in full.
6. Cleanup when the orchestrator says (after the result): `docker rm -f m4.6-s2-check`; leave the lane at the new
   commit (say it); remove the bundle on both machines and the lane's `refs/tmp/m4.6-s2`; zombies and `df -h ~` after.

**Before the box run (handoff §4):** the session's new VIR self-test lowering cases (Part A's 16 `fql_widen_*`, Part
B's 17 `str_*` in `src/viper/selftest_cases32.inc` and `selftest_cases66.inc`) through `run_tests.py --expect-passed
<n>` as the handoff and `internal/notes/process.md` describe (find the exact invocation there; on this workstation, the
frozen build `build/m4.6/s2/frozen/b3/bin/`, at most 5 runs at a time); report the count and the result first.
Then, also locally on the frozen b3 build, the steps of `check.sh` that follow the self-test (the walker oracle, the
tree checks: read `scripts/check.sh` for them), so the one box check cannot stop before them (`internal/notes/process.md`
lines 104 to 110). A failure there is reported at once, before the box run starts.
