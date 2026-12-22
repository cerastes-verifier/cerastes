# Audit LB (S11 session 1): the lint's diff of Part B (30 minutes)

You are the soundness-auditor, a fresh instance. Read first `$S/briefings/common.md` (S =
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1`), then `$S/auditor-report-B.md` finding 1,
`$S/briefings/lint-owner-c.md` step 2 and the lint-owner's report `$S/lint-owner-c-report-3.md` (and -1, -2 for its step 2). **Scope: `git diff 053f1695 5b5589be1c1db669d8fc6c729186f28fd2044dac -- scripts`**, in the
worktree `$S/audit-lb-wt` (binaries `$S/frozen/b1`). The oracle for older text is the base lint (`$S/base-wt/scripts/lint_viper.py`). Probes to
`$S/audit-lb/`, the report `$S/auditor-report-LB.md`. At most 1 verifier run at a time; no whole-corpus lint.
**What changed:** the leak row's exemption term (`carried_term_family`): the `kt` family admits `(O != null) ==> (block_of(P) !=
block_of(O))`; and a term's guard is bound to the guard of its own `kt_`'s token invariant (if the lint-owner kept that).
**The leak row is the one row of Part B that gets easier to prove**: an exemption wider than what the loop's token invariant
carries hides a leak. So, in this order:
1. Can a leak row lint clean whose exemption is wider than its invariant? Mutate real text (`$S/b1/vpr`): the wrong root tested,
   the place's own root, the test without the block conjunct, `== null`, `||`, a conjunct dropped, another loop's invariant, a
   `kt_` of another place, vlibc's `ktv_`. One that lints clean and with which a must-fail `leak` twin verifies is blocking.
2. Does the diff accept anything else the base lint refused?
3. Can it refuse correct text the corpus does not hold (nested loops, two loops, a loaded root, a global root, a synthetic or
   written block site, `main`'s end)?
4. T-L on Part B's text: is each clean mutant's classification right?
5. Do the tests fail when each part of the rule is weakened?
**Report:** the verdict, findings with evidence, what you did not check. Hand back the path, the verdict, the blocking list.
Never call the advisor.
