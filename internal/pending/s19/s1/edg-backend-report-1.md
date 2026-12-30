# edg-backend report 1, S19 session 1 (01:40Z)
Outcome: steps 1, 2 and 4 done; step 3's binaries, self-test files and regeneration done; its refusal texts and record are still running.

- Tools: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/tools/ (README). Re-pointed, shellcheck clean on what I changed; memrun 12 GB (MEM_RUNNER=1 for a runner); the watchdog now
  stops groups only through stopours.sh. stopours tested on my own sleeps (-n, real stop, empty id refused).
- Watchdog: pid 3411555, detached, life 172800 s, /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/watchdog.log.
- Frozen base 6a648313a2: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/frozen/base/ (README; worktree /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/base-wt), `cerastes --version` runs. Self-test rc=0 (/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/base/st),
  regeneration rc=0, 19893 of 19893 files (/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/base/vpr).
- STILL RUNNING: tools/baseline.sh base 6a648313a2 8 2 (detached, process group 3420859): refusal texts, 571 of 7516 at 01:37Z, about
  55 minutes more; then the record. Logs /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/base-logs/{rejtexts,rejections}.log, /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/baseline-base.out. Complete when
  /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/base/steps.txt ends with ALL (both rc must be 0).
- Lane: container s19-lane on clang4 (--init true, 40 GB, image cerastes-e1d:26.04: cerastes-s8:26.04 has no clang 21, g++-16 or
  shellcheck), bootstrapped rc 0. How to use: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/lane.md (tools/lane_run.sh, tools/lane_build.sh). Smoke test: C23, C++20 and a direct
  Silicon run of one file, all exit 0; a memory and a time limit both give "not measured". lane_build tested with an empty patch only.

For the orchestrator:
1. Others already use the lane. test-mutator's jobs run with -j 10 (inside the 21:00-05:00 window; load 63 of 172 threads), and at 01:35Z the
   container was at its 40 GB (no OOM kill: memory.events oom_kill 0). I added a gate to the runner (new runs wait within 8 GB of the limit);
   jobs started before it run the old copy. Ask them to keep all jobs together at 8 or fewer. I did not raise the 40 GB.
2. The first runner wrote a crash of the tool as "not measured (signal, exit -11)" (job tm-t0-e2, 4 runs): those are SIGSEGV crashes, not
   limits. Fixed for new jobs ("crash (signal N)"). test-mutator should be told.
3. Zombies: clang4 none; this workstation 60 short-lived ones, none under a process of this worktree.
Counsel calls: none.
Cleanup owed at session end: watchdog, container s19-lane, ~/cerastes-lanes/s19 and s19.bundle on clang4, worktree /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/base-wt.
