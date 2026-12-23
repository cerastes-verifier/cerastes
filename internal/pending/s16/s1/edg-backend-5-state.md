# For a fresh edg-backend-5 (S16 s1): the box and the full check.  Written 2026-12-22 22:32Z by edg-backend-4
S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1, W = the s16 worktree.
Read: S/briefings/common.md, S/briefings/edg-backend.md (ownership), then this.  Reports: S/edg-backend-report-1..12.md
(8 lane A, 9 lane C, 10 assembled Commit 1, 11 assembled Commit 3, 12 lint).  Yours start at 13.

## Where things stand
- s16 HEAD 597cf2af (Commit 2) when this was written; Commit 1 and Commit 3 are the orchestrator's landings. Read
  `git -C W log` and S/orchestrator-state.md (its tail) before doing anything.
- Proven without Silicon: lane A (frozen/a2), lane C (frozen/c2), the joined trees ab1 and abc1 (reports 10, 11), and the
  abc1 lint (report 12).
- VIR self-test floor: 4890 with all three lanes (lane-c/scripts/check.sh, uncommitted when written; A+B = 4867).
  Check that the committed scripts/check.sh says so at the landing.
- Expected outputs of the landed tree: S/edg-backend-4/abc1/{vpr,st} (12996 Viper files, 4890 cases). Compare a new
  regeneration with scripts/vprdiff.py.
- Lists: S/lists/va-list.txt, va-final*.txt, vb-final*.txt, va-kinds.txt (V-A's kinds and, 4th column, routing);
  S/tools/classify_va.py (41 tests, not audited).  S/edg-backend-4/assemble.py and assemble3.py: the assembled proofs.
- Lane C's internal/encoding.md paragraph (the lend) was written by me; it goes in with Commit 3.

## The box and the full check
- Tools: S/tools/box.sh (usage in its head; nothing but `status` without the orchestrator naming the commit),
  box_remote.sh, box_pair_times.py, time_rule.py.  Lane ~/cerastes-s16/base, container s16-check, memory cap 170g.
  None of box.sh's other commands has been run this session ("no lane yet").
- Box lists prepared by the test-mutators: S/test-mutator-b/box/, S/test-mutator-c/ (their reports say what is owed).
- Box at 22:31Z: load 36/22/38, 239 GB available, cir-lib and runner containers, no cerastes check running (m4.6 and m4.7
  run theirs there: look before every start, touch nothing of theirs).
- Full check: scripts/check.sh with CERASTES_CHECK_BASE unset (CERASTES_LONG=1 on the box, which box.sh `check` sets);
  once, after the last code change (owner's rule).  Invariant 1; a killed run is cleaned up (containers, z3/java).

## Mine
No process of mine is running, nothing on the box. No git add. state file of my own: S/edg-backend-4-state.md.
