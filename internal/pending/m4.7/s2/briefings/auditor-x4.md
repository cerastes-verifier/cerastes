# Audit X, the re-read of the enumeration rule (M4.7 session 2, before Commit 2). Time box: 15 minutes

You are the soundness-auditor, a fresh instance. Read-only: write only under `$S/audit-x4/` (shell heredoc; `report.md`).
`W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7`, `S=$W/build/m4.7/s2`. Read `$S/briefings/common.md`, record 0076 item 8's bullet
"A handed-out local is refused at its declaration" in `$W/internal/decisions/`, `$S/advisor-report-5.md` finding 2, `$S/il-analyst-e-report-1.md`.
Never call the advisor. **Scope: `git -C $W diff $(cat $S/snap-x3) $(cat $S/snap-x4) -- src` only**; worktree `$S/audit-x4-wt`, binaries `$S/frozen/x4/`;
1 verifier run (most of it needs only the hook: `--cerastes_verify_selftest=silicon_timeout`).
1. Can the change accept anything that x3 refused, or change any emitted Viper? (It is meant to be refusal-only.)
2. Which C-compatible pairs without a cast does the type test still miss: an enumeration under a pointer to pointer, in an array member, in a
   nested structure, an enumeration of another width, a `bool`, `char` against `signed char`, C++ `enum : T` and `enum class`, a bit-field; a function
   that hands out a part. Each as a program in this unit (handed-out local; declared-only output; a wrong `check`): `verified` is a finding
   if another file can return the local with no cast (say how: which compilers accept it without a diagnostic).
3. Does it refuse an ordinary program for no reason (a local nobody hands out; an `enum` unrelated to the output)?
Findings: the program, the command, the output, blocking or should-fix.
