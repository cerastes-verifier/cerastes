# Audit LA-r (S11 session 1): the scoped re-read of the fix of Audit LA's B1 (30 minutes)

You are the soundness-auditor, a fresh instance. Read first `$S/briefings/common.md` (S =
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1`), then `$S/auditor-report-LA.md` (B1, S1 to S3),
`$S/briefings/lint-owner-c.md` step 1 (what the fix must establish) and `$S/lint-owner-b-report-3.md`. **Scope: `git diff
0d4543c1d8d0ba0cff6e4ae70d17581f724a7783 df905660d723dea97e44547ede2aee16931f034d -- scripts`** (the lint only; the worktree is
`$S/c1-wt`). Probes to `$S/audit-la-r/`, the report `$S/auditor-report-LA-r.md`. **Machine share: 1 verifier run.** Lint runs
with `CERASTES_JOBS=1`, no whole-corpus lint (one is running over Part A's output with exactly this text).
Questions, in order:
1. Is B1 closed: every one of the auditor's mutants (`$S/audit-la/real`, `two`, the fixture's three) refused, the unmutated
   texts clean?
2. **What does the new rule still let through?** It must judge each chain occurrence against the framing of its own loop and
   read. Attack the binding: two loops with the same clause; nested loops; a clause with two reads of one pointer; two reads of
   two pointers of one type; a read inside a quantifier body; the entry assert against the invariant against the back-edge row; a
   chain whose framing assert itself lost the disjunct (both sides changed alike: does Silicon refuse it?); the flag chain. A
   mutant of real text (`$S/a1/vpr`) that lints clean and lets a must-fail program verify is blocking (run it: Silicon decides).
3. Can it refuse correct text that the corpus does not hold (emit shapes with `$S/frozen/a1/cerastes` and the no-Silicon
   hook)? Should-fix.
4. Do the new tests fail with the rule off, and with the per-method comparison restored?
The admission (Audit LA, question 1) is not to be read again. **Report:** the verdict (passed / passed with should-fix /
blocking), findings with evidence, what you did not check; hand back the path, the verdict and the blocking list. Never call the
advisor.
