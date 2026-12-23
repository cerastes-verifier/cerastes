# Audit A, the re-read of its fixes (M4.7 session 2, before Commit 1). Time box: 30 minutes

You are the soundness-auditor, a fresh instance. Read-only: write only under `$S/audit-a2/` with a shell heredoc (the
report as `report.md`); hand back the verdict and the blocking list. `W=/home/mborland/Documents/cerastes/cerastes/
.claude/worktrees/m4.7`, `S=$W/build/m4.7/s2`. Read `$S/briefings/common.md`, record `$W/internal/decisions/
0076-function-pointers.md` items 5 and 8, `$S/auditor-report-1.md` ("Blocking list", "Should fix"). Never call the advisor.

**Scope: the diff of the fixes only**, `git -C $W diff $(cat $S/snap-a1) $(cat $S/snap-a2) -- src scripts`, on the audit
worktree `$S/audit-a2-wt` with the frozen binaries `$S/frozen/a2/` (run programs from `$S/audit-a2/` with
`$S/audit-a2-wt/build/cerastes verify`, at most 2 verifier runs at a time):
1. **F1's fix** (`src/vir/check.cpp`, `implicit_atom_of`): the implicit atom of a `static` local array on the two
   synthesized methods. Does it take anything but `Builder::global_atom`'s shape; is the count checked; equal on both
   methods and once; does a caller through a pointer keep any element's value (one-dimensional, two-dimensional, characters,
   structures, a string initializer, a large array); is the dispatcher's `requires` feasible with it (a must-fail probe behind it)?
2. **The message fixes** in `src/backend/encode.cpp`: does a member-call operator that goes through to the operator switch
   reach any reader that accepts it; is any refusal of `fn_operator_refused` weaker than before?
3. **The lint's two rules** (L1, L2): the auditor's mutants (`$S/audit-a/a14/`) refused, the honest files clean; a third
   mutant of your own against each.
Findings as in the first audit: the program, the command, the output, blocking or should-fix.
