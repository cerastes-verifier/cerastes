# S20 session 2, edg-backend report 1 (Step 0)

Outcome: items 1 to 3 done; item 4 (the baseline) started and running. No file under src/, tests/, scripts/, internal/,
doc/ touched. No counsel call.

1. Tools, `S/tools/` [R]: s15/s6's copied, s20's over them, paths re-pointed to this worktree and `build/s20/s2`,
   slice `cerastes-s20.slice`, `stopours.sh` with `OURS` = the worktree. `python3 S/tools/unkeep.py --test`: rc 0,
   "self-test: ok". Two changes beyond paths: memrun sets the slice to MemoryMax 12G (the copied one said 24G; the row's
   rule is 12 GB); proof.sh runs every step at `nice -n 10`. README in the folder.
   Watchdog: pid 3385175, detached (setsid), 86400 s from 2026-12-30T13:19:09Z; `S/watchdog.log`, `S/memory.log`.
2. Frozen base [R]: `mkwt.sh base-wt 8c3676888e base`, rc 0, `S/frozen/base/README` present; `S/base-wt` HEAD is
   8c3676888ee9. sha256: cerastes 7fa723bf.., cerastes-fe 29c89858.., cerastes-vir-selftest 6514d21a..
   (`S/frozen/base/SHA256SUMS`). `git -C S/base-wt status` fails ("expected submodule path 'third_party/edg' not to be
   a symbolic link"): mkwt's symlinks, use `rev-parse HEAD`.
3. Lane [R]: `lane.sh setup` (init=true mem=42949672960 running), `lane.sh ship-frozen base` rc 0. In the container the
   three sha256 are OK, the frozen cerastes ran one no-Silicon probe (tests/memory/add_through_pointer.c, ended at
   "Silicon did not finish within 0 seconds", as the hook intends), JDK 17.0.20.1 is there. After it `lane.sh status`
   shows only docker-init and `sleep infinity`: **quiet**. Other containers on the box are other sessions' (load about
   8 to 10 of 251 GB machine at 13:21 UTC).
4. Baseline [R]: `bash S/tools/proof.sh base S/base-wt base 8` detached, process group 3432786, output in `S/base/`,
   logs in `S/base-logs/`. base-wt's `build/{cerastes,cerastes-fe,cerastes-vir-selftest}` are symlinks to
   `S/frozen/base/`, and its env.sh names the frozen cerastes-fe and cerastes (the trap, checked). At 13:23 UTC:
   st rc=0 (25 s, 12,454 files), regen running (780 .vpr after about 70 s).
   State: `cat S/base/steps.txt` (complete when the last line is ALL; lines st, regen, rejtexts, rejections each with
   rc=). A rc != 0 line does not stop proof.sh: read the rc of every line. Progress:
   `find S/base/vpr -name '*.vpr' | wc -l; ls S/base/rej-out | wc -l`.

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s2

Seen, not mine: the worktree has an uncommitted diff in internal/decisions/0085-what-a-loop-keeps.md (3 lines); the
base is the commit, so the frozen build does not depend on it.
