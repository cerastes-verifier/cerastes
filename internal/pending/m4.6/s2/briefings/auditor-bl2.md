# Soundness re-read BL2: Audit BL's lint fixes, and the range-parameter fix of the encoder; 45 minutes

You are a fresh soundness-auditor of cerastes M4.6 session 2. You read and probe; you never edit any repository file,
and you never call the advisor. **Write your full report to
`/tmp/claude-1000/s/015643771245/scratchpad/bl2/auditor-report.md`** and hand back only the verdict line (PASS, or
BLOCKING with the count) and the blocking list; the orchestrator copies the file.

**Part 1 (30 minutes): the lint fixes.** Audit BL (`build/m4.6/s2/auditor-report-4.md`: read it) found three blocking
holes in Part B's lint (record 0075 item 18) — a regrouped nonzero row passed and let a must-fail test verify on a
bodyless callee; a ghost no binding wrote passed B6; dropped call rows passed — and a false refusal of the encoder's own
`CERASTES_CHECK(buf[i] == 0)`. The fixes: `git diff refs/tmp/m4.6-s2-bl1 refs/tmp/m4.6-s2-bl2 -- scripts` (`b57a45b3`) in
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`; the lint-owner's report
`build/m4.6/s2/lint-owner-3-report-1.md`. Audit BL's programs are in `/tmp/claude-1000/s/015643771245/scratchpad/m/`
and `fp/`. Decide: is each of Audit BL's programs (items 1 to 3 and 6) refused now, and is `fp.vpr` clean; can you
build a new program that passes the fixed rules while (a) a string row is regrouped or weakened, (b) the ghost at a
call is not the value the encoder's binding writes, (c) a call row is dropped; does any fix refuse the encoder's own
output (the proof: the lint over `build/m4.6/s2/b3f/vpr` and `b3f/selftest`, 11073 and 4474 files).

**Part 2 (15 minutes): the range-parameter fix.** `git diff refs/tmp/m4.6-s2-b2 refs/tmp/m4.6-s2-b3 -- src`
(`encode.cpp` +15/-1): a range parameter used as a string root, directly or as a local's initializer, is refused at the
call when it is assigned other than by a step or has its address taken (re-read B2's should-fix:
`build/m4.6/s2/auditor-report-5.md`). Decide: does any assignment form escape the new test (as in re-read B2's write
forms), and does the fix change anything else. The frozen binary is `build/m4.6/s2/frozen/b3/bin/cerastes` (sha256
7937a836…; `build/env.sh` of the main worktree sets the tools).

The audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s2/audit-b` is
checked out at `refs/tmp/m4.6-s2-bl2` (`b57a45b3`) with the b1 binaries in its `build/` (use `frozen/b3` for Part 2's probes). Every lint run with
`CERASTES_JOBS=1` and `PYTHONDONTWRITEBYTECODE=1`; at most 2 concurrent verifier runs; write only under your scratch
directory; stop every process you start.
