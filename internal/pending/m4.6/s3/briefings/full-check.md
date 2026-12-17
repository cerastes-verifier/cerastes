# The full check of M4.6 session 3 on the box (edg-backend-fc)

The plan's rule: `CERASTES_LONG=1 scripts/check.sh` runs ONCE per session, after its last code change, the fastest way.
The last code change is the commit the orchestrator names (TIP below; branch `m4.6` of
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`). Read
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s3/briefings/common.md`. Report to
`build/m4.6/s3/edg-backend-fc-report-<k>.md` and your hand-back. Never call the advisor.

**The box:** `ssh matt@clang4.cpp.al` (key `~/.ssh/id_rsa`; the box's clock runs UTC+1: use `date -u`). No job cap from
21:00 to 05:00 UTC, at most 24 jobs outside it: **use `CERASTES_JOBS=24`** (the run would cross 05:00 UTC, and the long
tier's 900 s limits were sized near twice the clean times). Never touch other people's trees or containers (`drone-*`,
`cerastes-vlibc-shim*`, `fedora`, `runner` are not ours); containers always `docker run --init`. **The lane:**
`~/cerastes-e1e2/base` (detached at `f6d265da`, session 2's tip). Do not create another lane.

**What changed since the lane's commit, for the build:** the vlibc pin moved to `3e4d20f` (pushed: the lane's
submodule fetches it from `origin`); `cmake/EdgFrontEnd.cmake` sets EDG's `MACRO_INVOCATION_TREE_IN_IL` (a full EDG
rebuild; `scripts/bootstrap.sh --build-only` must rewrite `build/edg/edg-tree.stamp`, or `run_tests.py` refuses every
run with "built from a different EDG tree state": check the stamp after the bootstrap and say what it holds).

1. Locally: `git -C <worktree> bundle create build/m4.6/s3/m4.6-s3.bundle f6d265da..m4.6`; `scp` it to
   `~/cerastes-e1e2/m4.6-s3.bundle`.
2. On the box, in the lane: `git fetch ~/cerastes-e1e2/m4.6-s3.bundle m4.6:refs/tmp/m4.6-s3`; `git checkout --detach
   refs/tmp/m4.6-s3`; confirm `git rev-parse HEAD` = TIP and `git status` clean (but for the build directory); `git
   submodule update --init third_party/vlibc` and `git submodule status`: EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc
   `3e4d20f8` with no `+`.
3. Record first: zombies `ps -eo stat,ppid,user,args | awk '$1 ~ /^Z/' | wc -l` (and how many are ours); `df -h ~`; the
   image `cerastes-e1d:26.04` exists; remove the lane's old `build/m46s*-check.log`, `.exit`, `-boot.log`.
4. `docker run -d --init --name m4.6-s3-check -v ~/cerastes-e1e2/base:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04
   -e CERASTES_JOBS=24 cerastes-e1d:26.04 sleep infinity` (`docker inspect -f '{{.HostConfig.Init}}' m4.6-s3-check` must
   print `true`); then `docker exec -d m4.6-s3-check bash -c "cd /work/cerastes && scripts/bootstrap.sh --build-only >
   build/m46s3-boot.log 2>&1 && CERASTES_LONG=1 scripts/check.sh > build/m46s3-check.log 2>&1; echo \$? >
   build/m46s3-check.exit"`.
5. Hand back right after the start (the command lines, the container's Init, the time, zombies and disk). Do NOT keep a
   waiter in the background across a hand-back. When asked: the exit code, the last lines of `m46s3-check.log` (tests
   passed, failed, skipped; native-ok runs; check-headers; the VIR self-test; the lint; the token table; the walker
   oracle; docs), every failure quoted in full.
6. Cleanup when the orchestrator says: `docker rm -f m4.6-s3-check`; leave the lane at the new commit (say it); remove
   the bundle on both machines and the lane's `refs/tmp/m4.6-s3`; zombies and `df -h ~` after.
