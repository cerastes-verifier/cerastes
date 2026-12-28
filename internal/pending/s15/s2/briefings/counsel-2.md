# Counsel, call 2: the checkpoint before Commit 4 (S15 session 2, Part G2)

Session S15, session 2; plan `$W/.claude/plans/s15-const-objects.md` (§2 row G2, §3 items 4 to 6 and 13, §4 "Session 2", §7, §8); state log `$S/orchestrator-state.md`; your first report `$S/counsel-report-1.md`. `W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15`, `S=$W/build/s15/s2`. Never `cd`. You write only `$S/counsel-report-2.md` (through Bash) and hand it back.

**What is committed:** the tree of `$S/g2-wt` over Commit 3 (`9604346b7e`): `src`, `tests`, `scripts`, `doc`, `internal` (the diff: `git -C $W diff 9604346b7e <snapshot>`, the hash in my message). Commit message draft: `$S/orch/msg4.txt`.
**Evidence:** Audit G `$S/auditor-report-3.md`, GL2 `$S/auditor-report-4.md`, the re-read of the fixes `$S/auditor-report-5.md`; the lint's fixes and its re-read (my message); tests `$S/test-mutator-c-report-1.md`, `$S/test-mutator-d-report-1.md`, `$S/t-f-g2.md`; proofs `$S/pg2b/`; reports of edg-backend-b, -c, il-analyst-v-b, -l-b, -l-c, lint-owner-b, -c.

**Questions**
1. Is anything the plan's §7 and §8 ask before a commit missing or claimed without evidence? (`viper_mutate.py` "after Commits 2, 4, ..." runs behind the commit; the full check is the joint one with the pin move's session, after a merge.)
2. Record 0078 (items 4 and 5 with their clarifications, "As built"), the amendments in 0044, 0075, 0076, `internal/notes/m4.8.md` and `m8.md`: do they say what the code does; does one change the rule rather than clarify it? (Known: question 1529, one place more than item 4's approved text, goes to the owner at the close.)
3. The page text (`git -C $W diff 9604346b7e <snapshot> -- doc`): is a sentence false or misleading for a user?
4. The limits left (fail closed), each with a home: a `cerastes_live` lend to a callee that holds the block; a `cerastes_reads` lend of a pointer from a call to such a callee; `ensures(r, cerastes_reads(*r))` on a result that is a block's address; an element's value in a contract; the lend of a whole structure, exponential in its members (question 1528, older). Is one of them a hole that should hold the commit?
5. Is a sentence of the commit message not supported?
