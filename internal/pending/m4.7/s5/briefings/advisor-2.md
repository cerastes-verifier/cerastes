# Advisor call 2 (M4.7 session 5): the checkpoint before Commits 6 and 6b, and record 0076 items 13 to 16 before Part N1's code

Session: M4.7 session 5, started 2026-12-23T13:27Z, no compaction so far. `W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7`, `S=$W/build/m4.7/s5`. Plan `$W/.claude/plans/m4-7-function-pointers.md` (§5 "Part R", §6 "Part N1", §9); record `$W/internal/decisions/0076-function-pointers.md`; state log `$S/orchestrator-state.md`. Your report: `$S/advisor-report-2.md` as well as handing it back. Your call 1: `$S/advisor-report-1.md`.

**Landed today:** Merge M of S16 (8f347dde, Audit M not blocking), its tests, a lighter slow test, the record's amendment (3deccb77).

## Q1. Commit 6 (Part R): may it land, and is anything missing before it?
Candidate `refs/tmp/m4.7-s5-c6` (then one tag text of a self-test case changed). Audit R `$S/auditor-report-2.md`: 357 programs, none verified wrongly; its S2 fixed (`$S/edg-backend-d-report-1.md`), S3 and S4 answered with 35 tests; the lint `$S/lint-owner-b-report-1.md`. Running: the candidate's proof (regeneration, rejections, self-test against `$S/m1`), Re-read R2 (the lint's diff with three widenings beyond its brief, the S2 fix: `$S/briefings/auditor-r2.md`), the mutation lane (`$S/briefings/test-mutator-3.md`). Your call 1's "Beyond the questions" 1 (a) to (e) are tests now (`$S/test-mutator-b-report-2.md`).
**Recommended:** land when the proof and R2 are clean; the mutation lane may report after the commit (session 4's precedent), its twins in a test commit.
## Q2. Commit 6b (question 749)
`refs/tmp/m4.7-s5-q1`, report `$S/edg-backend-c-report-1.md`, its Audit K runs (`$S/briefings/auditor-k.md`). **Recommended:** land after K, on Commit 6, with its tests and page text (`$S/q749-final`, `$S/tools/pages_k.py`).
## Q3. Part N1 in this session
The plan gives it a session of its own (7). This session is two hours old; the core parts took far less than planned. **Recommended:** start N1's code now in a side worktree (`$S/n1-wt`), land it only if its audit ends well before the ten-hour mark; else the side worktree is the next session's start. The full check runs once, after the last code change.
## Q4. Record items 13 to 16, before code
The rule in short `$S/briefings/part-n.md`; the evidence S62 (c) (`$W/internal/pending/m4.7/s1/il-analyst-s62-report-2.md`); this session's spike `$S/il-analyst-c-report-1.md`; the interface with every site `$S/interface-notes-n.md`. Is the text right and complete for the code? In particular: (a) the separation row per place against **each** instance's block (item 16 names only its own); (b) `n[0]` refused by the IL's node, `*&*n` read as `*n`; (c) `cerastes_unfolding(P(*n), E)` stays refused; (d) what a dispatcher does with it: a contract type takes no instance (713), so a function with a place instance is no implementer.
## Q5. Two instances in one contract with a place among them (`append(struct node **a, struct node **b)`)
*Soundness:* fail closed if refused. If opened, it needs the counted pair row and leak bound that 0074 item 10 has for loops, now at calls and returns, for pairs with a place only (0074 item 10 is amended; no existing program changes). Today's strict row is a false alarm for two empty lists, for two plain instances too (that one changes existing Viper: a question for the owner at the close, M8).
Options: (a) refused in Commit 7 with a pin; then opened as Commit 7b with its own audit in this row. (b) Refused, M8 (the port needs one instance). (c) Opened in Commit 7 itself.
**Recommended:** (a): `append` over two links is what a user writes next; the rule exists, and a separate audit reads it alone.
Look past the questions: what does N1 open that no question above names? Which hazard of `survey-instances.md` §6 has no program in S62 (c) or the new spike?
