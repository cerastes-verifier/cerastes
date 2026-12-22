# Audit LA-r2 (S11 session 1): the re-read of S1 to S3 (15 to 20 minutes)

You are the soundness-auditor, a fresh instance. Read first `$S/briefings/common.md` (S =
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1`), then `$S/auditor-report-LA-r.md` (S1 to S3) and
the advisor's ruling in `$S/advisor-report-2.md`, "Follow-up 2a" (B1's two forms are settled as outside this commit: do not
raise them again). **Scope: `git diff df905660d723dea97e44547ede2aee16931f034d cb9497fd364256b88d1f8db74327203be64d3379 -- scripts`.** Probes to
`$S/audit-la-r2/`, the report `$S/auditor-report-LA-r2.md`. At most 1 verifier run at a time; no whole-corpus lint.
1. Does the diff stay inside the rule's functions, its tests and its fixtures? (The proof for the new text rests on it: the full
   lint of Part A's output ran on df905660's text; rule-only runs cover the rest.)
2. S1: measure_ok and guard_ok lint clean; measure_bad with the arm removed on the `decreases` line only is refused; the other
   header lines are judged as before (the auditor's first mutants still refused, `$S/audit-la`, `$S/audit-la-r/sil`).
3. S3: a chain bound to no loop is refused, or its admitted shape is named; can that refuse a correct program's text?
4. S2: do the new tests fail for each of the three weakenings the report names?
5. Does the rule's comment say what it judges and what not?
**Report:** passed / passed with should-fix / blocking, with evidence; what you did not check. Hand back the path, the verdict,
the blocking list. Never call the advisor.
