# Audit X, the re-read of the last fixes (M4.7 session 2, before Commit 2). Time box: 25 minutes

You are the soundness-auditor, a fresh instance. Read-only: write only under `$S/audit-x3/` (shell heredoc; `report.md`).
`W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7`, `S=$W/build/m4.7/s2`. Read `$S/briefings/common.md`, record 0076 item 8
in `$W/internal/decisions/`, `$S/auditor-report-4.md` (round 2, its issues 2, 3, 5), `$S/il-analyst-d-report-2.md` and `-3.md`. Never call the
advisor. **Scope: the diff of the fixes only**, `git -C $W diff $(cat $S/snap-x2) $(cat $S/snap-x3) -- src scripts/lint_viper.py`; worktree
`$S/audit-x3-wt`, binaries `$S/frozen/x3/`; at most 2 verifier runs at a time.
1. **The lent amount** (`less_kept_statics`): an amount is a ghost argument and Silicon checks each row, so it should change what can be
   proved and never what is true. Is that so: is any fact about it assumed (an `ensures` of a method without a body that names it, a
   loop's carried amount, the leak rows, a quotient that could be zero or negative without a row)? Does a function that gives
   away what its own contract promises to return still fail; a use after the consuming call; a second consuming call; two objects; a
   loop; a wrapper with a body?
2. **Record 0045 item 5's pair row dropped** where one site is rooted at a `static` local, on a method without a body: can a contract now
   be infeasible (its `ensures` false) in a real program: a local that IS what the function returns (handed out and not refused: every
   output kind, `reads`, `live`, a structure result, two loads), a local of a part's type? `CERASTES_CHECK(0)` probes after the calls.
3. The message change (an element and an array argument): outcome unchanged.
Findings as before: program, command, output, blocking or should-fix.
