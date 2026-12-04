THE BOX IS DOWN (matt@clang4.cpp.al unreachable since about 23:18 UTC on 2026-12-03: ssh times out, no ping;
not ours to repair). THE OWNER, 2026-12-04 00:37 UTC: "If the box is down run your testing locally since you are
running on x64 now." AND AT 00:50 UTC: "Now that you're running on a dedicated local machine if the local testing
is faster than the box testing prefer using the local testing." So for the rest of this session, whether or not
the box comes back, this replaces every "on the box / in your lane" of your briefing and of
build/m4.5e2/briefings/common.md (the orchestrator alone decides if a run goes to the box):

- Do not try ssh, scripts/box_lane.sh ship/build/run or anything else that needs the box; do not wait for it.
- THIS WORKSTATION RUNS THE PLAN'S TEST RUNS (Ubuntu 26.04 x86-64, 16 threads; the same pinned Silicon 6b540aa4
  and Z3 4.16.0 as the box: `. build/env.sh`): every run the plan's section 4 lists for your role and your
  briefing names, and nothing else. No run that is not listed.
- THE LOCAL LANES. The session worktree (.claude/worktrees/m4.5e2-s3) is where the il-analyst edits and builds;
  it plays lane `il`. The local lane /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local
  (detached, bootstrapped) plays lanes `base`, `edg` and `work` in turn: edg-backend owns it; a composed
  snapshot is checked out there detached (`git -C <lane> checkout -q -f --detach <ref>`), built with
  `cmake --build build/cmake -j 8` there, and `git -C <lane> status --short` must be empty before a result
  counts. Its outputs live under <lane>/build/e2s3-<what>/. Another agent uses it only when edg-backend's state
  file says "LOCAL LANE FREE at <ref>".
- THE LOCAL BASELINE (the reference of every neutrality proof from now on): the regeneration and the VIR
  self-test's output of the session's base aeffe16c, made in the local lane at
  <lane>/build/e2s3-base/{regen,vir}, with <lane>/build/e2s3-rejected-base.txt. A regeneration compared with it
  must be made in the SAME lane path (the kept Viper holds absolute paths). The box's baseline is not used
  while the box is down.
- JOBS: at most 8 for an agent's run (`-j 8`, CERASTES_JOBS=8). ONE run_tests.py runner at a time in a
  worktree, and ONE heavy run (a regeneration, a directory of tests, a mutation battery, the self-test through
  Silicon) at a time on the machine: take `flock /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/
  m4.5e2-s3/build/m4.5e2/local-run.lock <command>` around every such run, and hold no build in that worktree
  while it goes (the build lock is `flock build/m4.5e2/build.lock cmake --build build/cmake`).
- TWO LOCKS (from 03:10 UTC, Dec 4; the lint's batteries held the one lock for over ten minutes and an
  il-analyst's verdict run never started): `build/m4.5e2/local-run.lock` is for runs through Silicon, a
  regeneration, the rejection corpus and the self-test (at most 8 jobs); the lint-owner's batteries and lintcmp
  runs take `build/m4.5e2/lint-run.lock` instead, at most 4 jobs. A single file through Silicon (`-j 1`) needs
  no lock. A time measured while the other lock is held is reported with `uptime`.
- `export TMPDIR=<session worktree>/build/m4.5e2/tmp` in every shell call that runs a tool; write nothing
  large to /tmp (a small tmpfs with a per-user quota).
- A local verdict is evidence. A local time is reported with `uptime` beside it and with the words "local
  time"; this workstation's Z3 may be faster per query than the box's, so a test near 60 s locally is reported.
- Condition (d) of the il-analyst's sub-steps compares with the local baseline's vir directory when it exists
  ("LOCAL BASELINE READY" in edg-backend's state file); until then with the local output of e2-il53.
- Every run is listed in your report with its command, as "local".
- A snapshot is still a commit object under refs/tmp/ made with a temporary index (scripts/box_lane.sh snap
  works without the box); it is checked out in the local lane instead of being shipped.
