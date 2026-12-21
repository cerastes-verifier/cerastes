# lint-owner-668b (M4.6 session 9): Audit QL's fixes to `lint_held_lends` (replaces lint-owner-668)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s9`), then `$S/briefings/lint-owner-668.md` (your files, the
rule), `$S/lint-owner-668-state.md` and reports `$S/lint-owner-668-report-1.md`, `-2.md`. Role `lint-owner-668b`:
report `$S/lint-owner-668b-report-<k>.md`, state `$S/lint-owner-668b-state.md`. **Share: 1** (`CERASTES_JOBS=1`).

Audit QL (`$S/auditor-ql-report-1.md`, its scripts and texts in `$S/audit-ql-probes/ql/`) found no unsound acceptance;
take these, each with fixtures or unit tests and `lint_mutate.py` classes:
1. **B1:** on a line with an accepted chain, refuse a `perm` of the same place whose cell has a held group of its field
   (liveness: any held group) but carries no chain (the left `perm` of an `assert perm(..) >= A` row is exempt); the
   auditor's `rc_v3`, `rc_v4` must be refused at their lines. Prove on the fix's real output (`$S/il-analyst-668b/`
   lend Viper of the 98 tests, the 47 `mc_*` cases) that nothing new is refused.
2. **Should-fix 1 and 2:** a chain must be a parenthesized subexpression where it stands next to `/` (keep the chain's
   own parentheses in `marked`; refuse `CHAIN` adjacent to `/` or as an operand of another arithmetic operator); a
   mutant class "parentheses dropped before `/`" and "division appended", and unit twins that tell `(chain) / 2` from
   `chain / 2`.
3. **Should-fix 3:** the context check's comment says what it checks (a chain in a conditional's condition is
   accepted with either polarity, as the base accepts any condition).
4. Note only (no change): should-fix 4 (the call frame's closing parenthesis) and the rows-versus-argument note.
**Proofs:** `$S/base/vpr` and `$S/base/st` still "files clean" with `CERASTES_JOBS=1`; the fix's real output clean;
`HeldLendTests`, `LendClassTests` and the new classes: every mutant refused. Report 1 and hand back with the diff of
`scripts/` since `$S/audit-ql.diff` written to `$S/audit-ql2.diff`.
