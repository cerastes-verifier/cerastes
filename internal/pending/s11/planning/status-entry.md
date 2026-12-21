## The planning of S11 (2026-12-21): the plan (two sessions), four spikes, one cold read; questions 750 to 757; nothing on `main`

(Text for `internal/status.md`, folded in by S11's first close.)

- **What it wrote.** `.claude/plans/s11-loop-places.md` (40.6 KB): the row's fix as a second place of a pointer
  local of an array-allocated type (today's one-cell place under `B != null && !tk`, record 0065 item 19a), the
  three guard residuals of `internal/notes/m8.md` by the owner's answer 751 (19b, 19c), a sweep that tests the
  row's claim (Part U), the Flips F1, V-A and V-B with their proofs, four Step 0 tables. One commit on the branch
  `s11` (worktree `.claude/worktrees/s11`, from `main` `6e27aaf7`); no file of `src/`, `tests/` or `scripts/`;
  `plan.md` and `internal/handoff.md` untouched (M4.6 session 10 and M4.7 were live).
- **What it found** (`internal/pending/s11/planning/spikes.md`): the limit's class is wider than the pin (a member
  of a parameter's block, a nested member, an element of an array member, a `char` member, a callee's cell); the
  place added by hand verifies seven shapes with their vacuity twins reported; no cost seen (one run a side);
  residuals 1 and 2 shown by three correct programs that fail today and verify with the null test; no program for
  residual 3. The base regeneration: 38 programs and 30 self-test cases change in Part A, at most 134 programs in
  Part B.
- **The cold read** (`cold-read.md`; a Plan agent on Opus, read-only): no way for the rule text to verify a wrong
  program; five blocking items for the plan's execution, all taken (the kinds of Viper line Part A changes; rows
  missing in tables T-L and T-B; Part U's claim and triage; the session tools of M4.6 session 9 name that
  session's worktree) and nine should-fix items, all taken.
- **Sessions:** planned 2 against the row's "1 (short)" (answer 751). The owner was told at the question.
- **The orchestrator's start-up reading:** about 95 KB (the plan 40.6, the handoff 21.6, record 0065's excerpt
  8.9, 0047 item 10 4.9, 0060 item 11 5.1, 0054 item 3 9.5, `spikes.md` 5).
- **Deviations.** (1) The spikes ran in plan mode, on the owner's answer 750, with scratch files only in the
  session scratchpad; they read M4.6 session 10's frozen base binary and base regeneration (nothing of that
  session was written). (2) The question to the owner said residuals 1 and 2 change "hundreds of programs"; the
  count is at most 134 (corrected in `questions.md`, 751). (3) The cold-read agent `cd`'d into M4.6 session 10's
  build directory for some greps, against its brief (it wrote nothing there), and left a stray file
  `/dev/shm/.none` (a list of paths), which the planning removed. (4) An early shell command of the planning
  `cd`'d into the M4.6 worktree to read its build directory (read only; later commands used absolute paths).
- **Cleanup (this workstation; the box was not used).** No process of the planning is left: the spikes ran one at
  a time, and the merge sort's repeats were stopped by process group (no `java` or `z3` of the main checkout's
  tools remains). The session scratchpad (3.9 MB) deleted after its copy to `internal/pending/s11/planning/`;
  `/dev/shm/.none` removed. No worktree but `.claude/worktrees/s11`, which the row keeps; no `refs/tmp`.
