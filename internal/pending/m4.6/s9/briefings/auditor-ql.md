# auditor-ql (M4.6 session 9): the lint's rule for question 668's lends (`lint_held_lends`), 50 minutes

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9`).
You cannot write files: write your report to a scratch file you can create and hand back its path, the verdict and the
blocking list. **Machine share: 1** (one lint JVM, `CERASTES_JOBS=1`; no Silicon unless a lint-accepted text needs it).
Time box: 50 minutes.

**What to read.** The lint change in the session worktree: `$S/audit-ql.diff` (`scripts/lint_viper.py`
`lint_held_lends` and its hook, `scripts/lint_mutate.py`'s 16 `lend-*` classes, the tests), the fixtures
`$W/scripts/testdata/q668_lends/`, the report `$S/lint-owner-668-report-1.md`. The rule it guards: decision 0038 item
9's line "Amended by record 0075 item 9 (M4.6 session 9, question 668)" and record 0075 item 9's amendment; the
lowering's emitted text: `$S/frozen/q0/` (the fix's binary; `$S/il-analyst-668b/` has its regenerated Viper). The base
lint (the oracle): `$S/base-wt/scripts/lint_viper.py`. Question 657's lint audit, the model:
`internal/pending/m4.6/s7/l1/auditor-l1l-report-1.md`.

**Questions (the lint is there to catch an encoder that writes a wrong row):**
1. Is the accepted form exactly the record's (one term per held group of the method, in the rows' order, shares,
   blocks and bounds equal to the method's `requires` rows, the same receiver everywhere)? Write accepted texts that
   would lend MORE than the plain amount, or lend another place's amount, or drop a group, and say whether the lint
   accepts any of them (a lint-accepted text that Silicon would verify where the encoder's row is wrong is BLOCKING).
2. The rewrite to the plain form: can a rewritten line hide a wrong row from a later rule (the amount frames: `t__N :=`,
   `assert none < A`, `assert A < write`, `assert perm(..) >= A`, a call argument)?
3. The base corpora: the lint's verdicts unchanged (`$S/base/vpr`, `$S/base/st`: "files clean").
Report: verdict, blocking items, should-fix items, what you did not check.
