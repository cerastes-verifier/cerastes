# Advisor call 3 (M4.7 session 7): the close

Session: M4.7 session 7; plan `W/.claude/plans/m4-7-sessions-6-to-8.md` (§7, §8); state log `W/build/m4.7/s7/orchestrator-state.md`; W = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7`. You run on Opus in Fable's place (829). Do not `cd`, do not edit.
**Kind of call:** the checkpoint before the close. The code is landed (`git log 6064d2ed..m4.7`); the full check runs on the test server at `c7b33450` since 18:25Z and its result is not in the drafts yet (marked PENDING or @@...@@). All nine questions 828 to 836 are settled as `W/internal/questions.md`, "M4.7 session 7", says.
**The drafts:** the status entry `W/build/m4.7/s7/close/status.md`; the handoff `W/internal/handoff.md` (assembled, uncommitted); the notes added to `internal/notes/{m8,m4.8,process}.md` (`git diff`); `plan.md`'s row; record 0076 as it stands (items 8, 19, 23, the tables, "Still to be built").
**Questions:**
1. Is any sentence in the drafts false, or stronger than the state log and the reports (`W/build/m4.7/s7/auditor-report-1.md` to `-8.md`, the agents' reports) show? Check the numbers, the commit hashes, who read what, what was not run.
2. Is anything unsound known from this session that neither the handoff's §5, the record nor the page names? (Look at the "Notes" and "Not reached" of the eight audit reports, and at what the pages now say: `doc/modules/ROOT/pages/memory.adoc`, "Calls that may come back"; `verifying.adoc`, "The single-unit assumption" and the not-supported list; `annotations.adoc`, "Pure functions".)
3. Were 832 to 836 mine to settle by the standing rule (fail closed, no existing expectation changes), or should one of them have waited for the owner (833 and 835 refuse accepted programs)? They are named to him in the status entry and the handoff's §2.
4. Two small things were read by me alone and by no auditor: the last widening of 836 (a C++ non-member function with internal linkage and a reserved name: Re-read F proposed exactly that) and the lint's guarded-check rule of B1. Is that enough, or does one need a read before the close?
5. Question 837: is it put to the owner fairly (its soundness, its cost, the options)?
Give for each the ruling and the sentences to change. Hand back the whole report.
