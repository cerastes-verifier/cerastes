# Advisor call 1 (M4.7 session 3): may Part B open in this session?

Session: M4.7 session 3 (hour 0.6 of about 10; no compaction). Kind of call: a question of order, no soundness content; not blocking (the answer is needed
when Commit 3 lands, in about 2 to 3 hours, and earlier for the test-writer's lane, which could start now). W =
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7, S = $W/build/m4.7/s3. Plan: $W/.claude/plans/m4-7-function-pointers.md §4 "Part E", §5 "Part B", §9, §10.
Record: $W/internal/decisions/0076-function-pointers.md. State log: $S/orchestrator-state.md. Handoff: $W/internal/handoff.md §3. Your report: $S/advisor-report-1.md
as well as handing it back.

## Q1 (number 733). Part B (contract types, Commit 4; the plan's session 4) after Commit 3 in this session

**Facts.** The plan gives session 3 Part X, the fork lane's end and Part E. Session 2 did Part X already (question 724, your predecessor's ruling, under gates). What
is left for this session by the plan is about 3 hours of work: the suites on the box, Audit F (both running since 15:25Z), the merge, the pin. The handoff's §3
says: "If time is left, Part B is session 4's (contract types): it opens with P94 (d) on the series." The plan's §9 asks for the owner on a list that has no
line about order; its §4 of the ensemble rule says the orchestrator does not divide the work again. `plan.md` and the owner watch sessions used against planned (9, likely 11).
Part B is one part, about 35 tests, an audit of 60 minutes, in one session of its own by the plan.

**Options.** (a) Part B opens in this session when Commit 3 has landed, under gates: Commit 3 landed by about hour 5; no compaction; Audit F without a blocking finding still
open; if Part B cannot land by about hour 10, the session closes on Commit 3 and Part B's work is kept as patches for session 4 (as Part A's tests were);
**one full check**, after the last code change of the session. (b) Close on Commit 3: a short session, one full check (3.6 h) for a pin move, one more for Part B.
**Recommended: (a).**

## Q2 (number 734). P94 (d) before the merge of the series, not after

**Facts.** The plan's table gives P94 (d) (how the contract sits in the IL under the series) to Part B's first step, in the worktree `m4.7-edg`. I start it now (an edg-backend,
`$S/briefings/edg-backend-1.md`, read-only for the product), because an outcome that needs a change of the series is cheaper before its merge, the second suites, the pin and
the owner's push. I list it as a deviation of order. **Recommended: do so.** Say if you see a reason against it.

## Q3. Anything you would check in this session that the briefings do not
Audit F's briefing: `$S/briefings/auditor-f.md`; the fork lane's: `$S/briefings/edg-fork-1.md`. The pin moves to the series' tip (contained in the fork's `cerastes`), not to the merge commit: the
merge holds an upstream merge whose pin move is M5b's (question 579). The merge has to move the branch `cerastes`, which the owner's clone `~/Documents/compiler` has checked out (clean,
`f60b5cabed`): I would make the merge commit in a temporary detached worktree and then `git merge --ff-only` it in the clone, so that its files follow the branch. Is anything in that order wrong?
Keep it short: the rulings, the reasons, what I have not asked.
