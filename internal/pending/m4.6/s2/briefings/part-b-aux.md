# Part B: write now in the source-only worktree `aux-b` (the orchestrator, 04:0x UTC)

Audit A found a blocking item in Part A (a fix to `src/backend/encode.cpp`'s item 2 and a 30-minute re-read follow),
so Commit 1 moves by about an hour. So that Part B does not wait:
- **Write your Part B edits now in the source-only worktree**
  `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s2/aux-b` (detached at the Part A
  snapshot `refs/tmp/m4.6-s2-a1` = `61fc7e06`: Part A's `src/` as audited, before the fix). Edit only your own files
  there (`src/vir`, `src/viper` for the il-analyst-b2; `src/backend`, `src/driver`, `include/cerastes.h`,
  `internal/encoding.md` for the edg-backend-b2). **Never build or run anything in `aux-b`** (it has no build tree and
  no submodules); never edit the main worktree's `src/` or `include/` before `GO-PART-B`.
- The il-analyst-b2 writes the VIR headers and builders first and writes their exact signatures into its state file
  ("VIR HEADERS WRITTEN"), so the edg-backend-b2 can write against them; neither can compile yet.
- **When `build/m4.6/s2/GO-PART-B` exists:** port your diff into the main worktree with a three-way apply (from the
  main worktree: `git -C build/m4.6/s2/aux-b diff -- <your paths> > build/m4.6/s2/<role>/aux.patch` then `git apply
  --3way build/m4.6/s2/<role>/aux.patch`; a conflict is yours to resolve in your own files, and say so), then build
  with the flock as usual. The il-analyst-b2 ports first (the VIR the encoder needs), then the edg-backend-b2.
- A new file (the il-analyst-b2's `src/viper/selftest_cases66.inc`) needs `git add -N` in the main worktree after the
  port: ask the orchestrator.
- In `aux-b`, run `git -C build/m4.6/s2/aux-b add -N <new file>` for every new file you create there, so that `git
  diff` carries it (that is not a commit; it is allowed there).
