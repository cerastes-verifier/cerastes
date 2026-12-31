# soundness-auditor, S19 session 2: Audit QL, the re-read of the lint's fixes (Opus; time box 20 minutes)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19, S = W/build/s19/s2. Read S/briefings/common.md for the shell rules (read-only in the repository; scratch and report under S/audit-ql2/).
**The diff:** S/audit-ql2/fix.diff (snapshots l1 to l2; read `git -C W show refs/tmp/s19-s2-l2:scripts/lint_viper.py`, because the working file changes while you read). It answers S/audit-ql/report.md (B1, B2, should-fix 1 to 4); report: S/lint-owner-5-report-1.md.
1. Are B1 and B2 closed: your predecessor's dangerous texts (S/audit-ql/p) are refused; three neighbours of your own for each (a row under a weaker, a stronger, a swapped guard; a row of the other of two elements; the rows of one arm for the claim of the other; a claim in a `do … while (0)`)?
2. The author's open point: only a line that is a chain of guards as a whole counts as a claim. Can a claim hide in a line that is no such chain, and lose its rows?
3. Is anything accepted now that l1 and HEAD's lint (S/audit-ql/lint_viper.head.py) both refused? Should-fix 3 loosens two places (a wrapped conjunction; every `pf_` function in the reach).
Findings that need an encoder fault of a kind HEAD's lint did not see either are notes for `internal/notes/s9.md`, not blocking. `CERASTES_JOBS=1`; at most 1 Silicon run here. Report: S/audit-ql2/report.md, handed back: verdict, blocking for the lint's commit, should-fix, notes, what ran and what not.
