# soundness-auditor, S19 session 2: Audit Q, second re-read, scoped to one fix (Opus; time box 25 minutes)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19, S = W/build/s19/s2. Read S/briefings/common.md for the machine and shell rules (read-only in the repository; scratch and report under S/audit-q3/).
**The fix:** S/audit-q3/fix.diff (snapshot b3 to b4, src/ and include/). It answers S/audit-q2/report.md, "BLOCKING" 1, note 3 and should-fix 2. Report: S/il-analyst-Q6-report-1.md. Reading copy S/b4-wt, frozen build S/frozen/b4. Rule: record 0086 item 8, "Not over pointer elements" (W/internal/decisions/0086-repairs-at-calls.md), questions 2235 and 2239.
Base: S1/frozen/base and S1/frozen/a2 (S1 = W/build/s19/s1).

1. In an opened position (left of `||` anywhere; right of `||` and an arm of `?:` in a loop invariant and a `check`; the invariant of a `do … while (0)`): is there still a program with a comparison of a pointer whose object has ended **by the quantifier (body or argument)** that verifies on b4 and that the base refuses? Read `forall_uses_pointer` in both layers node by node: which expression kinds does its walk not enter, or take as "reading through the pointer"? Try each kind it skips (C23 and C++20).
2. Do the two layers agree? A form that the encoder lets through and the checker refuses is an internal error for the user (a should-fix); the other way round is a hole of the mirror.
3. Is something refused in an opened position that compares no pointer (a false refusal of an ordinary form: `s->n`, `a + 1`, `&s.val[1]`, `*n`, a string literal, a `char` cast)?
4. The `cerastes_old` fix in the invariant of a `do … while (0)`.
Not in scope: the rest of Part B; comparisons beside the quantifier (`g || p != NULL`), which are older (2235 (b)).
At most 2 verifier runs here (memrun), 1 job on the lane. Write S/audit-q3/report.md and hand back: verdict, blocking list, should-fix, notes, what ran and what not; for each finding whether it fails closed and whether the base has it.
