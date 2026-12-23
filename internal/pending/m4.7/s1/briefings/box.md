# edg-backend-box (M4.7 session 1): a lane of our own on the box, then the session's full check

Read first: `$S/briefings/common.md` (S = `$W/build/m4.7/s1`; you touch no repository file). Role `edg-backend-box`: reports
`$S/edg-backend-box-report-<k>.md`, state `$S/edg-backend-box-state.md`. The rule: `CERASTES_LONG=1 scripts/check.sh` runs
ONCE per session, after its last code change; the last code change (Commit R) is not landed yet, so phase 1 only prepares.

**The box:** `ssh matt@clang4.cpp.al` (key `~/.ssh/id_rsa`; its clock runs UTC+1: use `date -u`). Shared with others' CI. No
job cap from 21:00 to 05:00 UTC; 24 jobs outside it. Never touch other people's trees, containers or processes
(`cerastes-vlibc-shim*`, `fedora`, `drone-*`, `runner`, `~/cerastes-s8`, `~/cerastes-m4.5d1`, `~/cerastes-vlibc-shim`); **M4.6 session
10, live, owns `~/cerastes-e1e2/` and the container `m4.6-s10-check`: change nothing there** (reading files or a `git clone
--no-hardlinks` from `~/cerastes-e1e2/base` is allowed: it writes nothing in it). **If `m4.6-s10-check` (or any `m4.6-s10*`
container) is running when you are about to start our check, do not start: report it.** Containers always `docker run
--init`, image `cerastes-e1d:26.04`, ours named `m4.7-s1-*`.

**Phase 1, now: the lane `~/cerastes-m4.7/base`.**
1. Record first: `uptime`, `free -g`, `df -h ~`, zombies (`ps -eo stat,ppid,user,args | awk '$1 ~ /^Z/'`), `docker ps`.
2. Make the lane at our commit `a66e596e` (branch `m4.7`, local only: ship it by a bundle from `$W`, e.g. `git -C $W bundle
   create $S/m4.7-s1.bundle 6e27aaf7..m4.7` if the clone's base holds `6e27aaf7`, else from an older common commit). A plain
   `git clone --no-hardlinks` of an existing lane (submodules included, by `git submodule update --init --recursive` with
   `--reference` or from the lane's own `.git/modules`) is the quickest base. Then `git checkout --detach` our commit; the
   submodules at `f6ef17b29e` (EDG), `6b540aa45e` (Silicon, silver `f02e701`), `3e4d20f` (vlibc); `git status` clean.
3. The build in the container: `docker run -d --init --name m4.7-s1-check -v ~/cerastes-m4.7/base:/work/cerastes -e
   CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=<jobs> cerastes-e1d:26.04 sleep infinity` (`docker inspect -f
   '{{.HostConfig.Init}}'` prints `true`), then `scripts/bootstrap.sh` inside it: a fresh lane needs the full bootstrap (tools,
   Silicon, docs), not `--build-only` (how the older lanes were made: `internal/pending/m4.6/s9/briefings/full-check.md`,
   `internal/notes/process.md`, `grep -rn 'cerastes-e1d' $W/internal | head`). Mind the user the container runs as: files it
   leaves in the lane must be removable by `matt` at the close.
4. Choose `<jobs>` for the check: `uptime` and `free -g` decide (172 cores, 251 GB; about 2.5 GB per verifier run; the owner
   wants as many as memory allows in the uncapped window; session 6 ran 80). It was load 24 with 216 GB available at 22:02Z: 64 is
   my proposal; go lower if others' load has grown. Report 1: the lane, the build's result, the numbers.
**Phase 2, when the orchestrator sends the final hash:** a second bundle, checkout, `scripts/bootstrap.sh --build-only`, then
   the check: `docker exec -d m4.7-s1-check bash -c "cd /work/cerastes && scripts/bootstrap.sh --build-only >
   build/m47s1-boot.log 2>&1 && CERASTES_LONG=1 scripts/check.sh > build/m47s1-check.log 2>&1; echo \$? >
   build/m47s1-check.exit"`. Hand back right after the start; no waiter left behind. When asked: the exit code, the last lines
   (tests passed, failed, skipped; native-ok; headers; the VIR self-test; the lint; the token table; the walker oracle; docs;
   `check_parts.py`; the final line must be `check.sh: all green` and the long tier must have run), every failure in full.
**Phase 3, cleanup, only when told:** `docker rm -f m4.7-s1-check`; the bundles, the lane's temporary refs and logs; zombies
   and disk after. The lane stays for session 2 unless told otherwise.
