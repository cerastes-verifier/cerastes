# edg-backend, briefing 1 (Step 0: tools, lane, base, baseline)

Read `$S/briefings/common.md` first. Role `edg-backend`. You own: `$S/tools/`, the lane, the frozen builds, the proofs;
later in the row `src/backend/encode.cpp`'s places of S19, `src/vir/check.cpp`'s, `src/viper/selftest.cpp`'s argument check, `internal/encoding.md`.

In this order; hand back after 4 and go on with 5 when resumed (others wait for 1 to 3, so write `$S/lane.md` and the README of the
frozen base as soon as each is ready):
1. Copy `internal/pending/s15/s6/tools/` to `$S/tools/`, and re-point every script (its README): worktree `s15` -> `s19`, `build/s15/s6` ->
   `build/s19/s1`, `s6/` -> `s1/`, lock `build/s19/build.lock`, slice `cerastes-s19.slice` with **MemoryMax=12G** in all (a single run 12G, a whole
   runner `MEM_ONE` at most 12G too), refs `refs/tmp/s19-s1-*`, the watchdog's and `stopours.sh`'s worktree. `grep -rn 's15\|s6' $S/tools` must show
   only history in comments. Test `stopours.sh -n` on a `sleep` of your own. shellcheck them.
2. Start the watchdog in the background (its argument is its life in seconds: 172800) and note its pid and log in your state file.
3. **The frozen base:** `tools/baseline.sh base 6a648313a2 8 2`: worktree `$S/base-wt`, binaries `$S/frozen/base` (README last), the self-test's files,
   the regeneration with maps, every refusal with its raw text and the record. The bootstrap of `$W/build` is done when you start (the
   orchestrator says so); the base build links `$W/build/edg` and `$W/build/tools`. Run it in the background and look every few minutes.
4. **The lane on clang4** (no `~/cerastes-lanes` exists there now): look first (`uptime`, `free -g`, `docker ps`, `df -h ~`, zombies counted by
   `ps -eo stat,ppid,user,args | awk '$1 ~ /^Z/'`; write the numbers to `$S/lane.md`, "before"). Image `cerastes-s8:26.04`; if it does not hold the toolchain the current bootstrap
   needs (clang 21, g++-16, libc++-21-dev, JDK 17, Node), say what is missing and use `cerastes-e1d:26.04`. The container: `docker run -d --init --name s19-lane
   --memory 40g -v ~/cerastes-lanes/s19:/work/cerastes ... sleep infinity`; check `docker inspect -f '{{.HostConfig.Init}}'`. The tree by a git
   bundle of `s19` (recipe: `internal/pending/m4.6/s11/briefings/full-check.md`, but our own lane), submodules at the pins (vlibc's pin is
   on GitHub; else bundle it too), `scripts/bootstrap.sh` once inside, `scripts/box_lane.sh` read first: it may do much of this.
   Then `$S/lane.md`: how an agent ships one C or `.vpr` file, runs `cerastes verify` (C23 and C++20, `--timeout`), runs Silicon directly on a hand-edited `.vpr` with
   the driver's own arguments, ships a new binary, and takes a job slot (write a small `tools/lane_run.sh` that takes a list of commands, holds `flock` slots so that all agents
   together stay at 4 jobs by day, bounds each run by a time limit, and writes outcome, seconds and peak memory per run to a table; a killed run is written "not measured").
5. (When resumed) Part B's encoder and checker places in `$S/q-wt`, with il-analyst-Q: the briefing follows.
