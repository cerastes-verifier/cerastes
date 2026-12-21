# auditor-ql2 (M4.6 session 9): re-read of the lint fix after Audit QL (scoped, 25 minutes)

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9`).
You cannot write files: write your report to a scratch file you can create and hand back its path, the verdict and the
blocking list. **Share: 1** (one lint JVM, `CERASTES_JOBS=1`; no Silicon). Time box: 25 minutes, scoped to the fix.

Audit QL (`$S/auditor-ql-report-1.md`, its texts `$S/audit-ql-probes/ql/`) found B1 (a held-group term dropped from one
`perm` of an amount linted clean) and should-fix items (a chain next to `/` not a parenthesized subexpression; the
context check's comment). The fix: `$S/audit-ql2.diff` (the lint as audited vs now: `_held_lend_bare_perm`,
`_held_lend_chain_operand_ok`, three mutation classes, unit tests); the owner's report `$S/lint-owner-668b-report-1.md`.
**Questions:** (1) Are B1 and should-fix 1 closed (rerun Audit QL's texts `rc_v3`, `rc_v4`, `ro_pd`, `p1`)? (2) Can the
new rules be dodged (a bare `perm` of the same place spelled another way; a chain inside a `?:` next to `/`; a chain as
the divisor)? (3) Does the fix refuse anything the emitter writes (the real output under `$S/il-analyst-668b/` and
`$S/proof-q/`, the base corpora `$S/base/vpr`, `$S/base/st`)? Report: verdict, blocking items, should-fix, not checked.
