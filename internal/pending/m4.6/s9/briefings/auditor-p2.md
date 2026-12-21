# auditor-p2 (M4.6 session 9): re-read of question 663's fix after Audit P (scoped, 40 minutes)

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9`).
You cannot write files: write your report to a scratch file you can create and hand back its path, the verdict and the
blocking list. **Machine share: 3 verifier runs** (direct Silicon under `timeout`, or the regeneration hook; no
`run_tests.py`). Time box: 40 minutes, scoped to the fix.

**What to read.** Audit P (`$S/auditor-report-p-1.md`, its programs `$S/audit-p-probes/p/`) blocked two classes of
the first snapshot (`refs/tmp/m4.6-s9-p`): the frame tie (B1a to B1c) and orderings with null pointers (B2a, B2b). The
fix: `$S/audit-p2.diff` (`src/vir/check.cpp` and `src/viper/selftest_cases73.inc` against that snapshot) and decision
0037 item 12's narrowed text (`$S/audit-p2-record.diff`: (ii'), the ordering designation, (iv) with its global root,
*Where*). Binaries: `$S/frozen/p4/` (the fix), `$S/frozen/p2/` (the audited snapshot), `$S/frozen/base/`. Reports:
`$S/il-analyst-663b-report-3.md`, `-report-4.md`.

**Questions (soundness; [R] or [I]):**
1. Are B1a to B1c and B2a, B2b closed on `p4` (run each program)?
2. **Dominance:** a prefix tie must be a conjunct of a positive `&&` that encloses the deep tie. Attack it: under `||`,
   a `?:` arm, `!`, in another clause, after the deep tie, a prefix tied by a designation rather than a tie.
3. **Aliasing through owning closures:** two parameters whose owning chains could reach one cell; a global root and a
   parameter root reaching one cell; a tie of a global under `owns(g)` beside a designation of the same cell through a
   parameter that points to `g`.
4. **Null through each ordering input form:** the input bare, `p + i`, `&p[i]`, `old(p)`, under each atom kind
   (`owns`, `reads`, string, `owns_range`/`reads_range` at count 0) and under a guarded atom: can the input be null
   where the designation is accepted?
5. `seen_` cleared between the passes; the reworded tails true of what they refuse.
Report: verdict, blocking items (each with its program), should-fix items, what you did not check.
