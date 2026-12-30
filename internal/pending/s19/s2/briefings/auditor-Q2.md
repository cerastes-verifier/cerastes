# soundness-auditor, S19 session 2: Audit Q, the re-read (Opus; time box 45 minutes)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19, S = W/build/s19/s2, S1 = W/build/s19/s1. Read S/briefings/common.md for the machine and shell rules (you are read-only in the repository; scratch under S/audit-q2/).
Rule text: W/internal/decisions/0086-repairs-at-calls.md items 1, 4 (last paragraph) and 6 to 9. The first round: W/internal/pending/s19/s1/auditor-report-Q.md (Opus: nothing blocking), its probes `probes/audit-q.tar.xz` there.
**You read the diff of the fixes, not Part B again:** it is made for you: S/audit-q2/fix.diff (Part B as first audited against the snapshot `refs/tmp/s19-s2-b3`, src/ and include/). Reading copy: S/b3-wt; frozen build: S/frozen/b3 (env S/b3-wt/build/env.sh); what was done and where: S/il-analyst-Q5-report-1.md. The new tests: W/tests/memory (`forall_*pointer*`, `forall_reject_do_while_*`, `call_lend_*_literal*`).
The build for the lane: `S/tools/lane_build.sh b3 S/b3-wt` unless S/lane.md already lists `b3`.
Base for "is it older?": S1/frozen/base (6a648313a2) and S1/frozen/a2 (HEAD's code).

Questions, in this order:
1. **`unname_gapped_lends`** (Part A's function, now less strict): an assignment breaks only a name that was assigned before it and that reads its variable. Can a call now keep a name whose value is stale when the rows or the call read it? Any statement between the first assignment and the call: another call emitted between them, a fold or unfold, a heap write, a havoc, an assignment of a variable that a *cap* or a *step's guard* reads, a name assigned twice, a loop. A stale amount is a failed row or exit 3, never a proof (item 1's argument): test that claim on two programs of your own.
2. **Question 2235 (c):** find a wrong program that verifies in one of the opened positions because a predicate under `cerastes_forall` compares a pointer whose object has ended, in any shape: elements, members, through a level, `const`, `void *`, function pointers, a typedef, `cerastes_old`, a nested `pure` application, C++ `nullptr`, a pointer passed as a plain argument beside the array. The base accepts the comparison in a plain loop invariant (older; question 2235 (b), a row of its own): that is not a finding; a program that the base refuses and this build verifies is, and blocks.
3. **The invariant of a `do … while (0)`:** does it now have every refusal and every row of a `check`? The flag stands at three places: is there a fourth where `check` alone is tested (encoder, checker, lowering)?
4. The texts: does the way out that each message names work?
5. Regressions by the diff: a form that Part B's first text accepted rightly and the new one refuses without need.

At most 4 verifier jobs on the lane (S/lane.md), names `audq2-*`. **A run that a limit kills is "not measured".** Write the report to S/audit-q2/report.md and hand back: the verdict, the blocking list, should-fix, notes, what you ran and what not. For each finding say whether it fails closed and whether the base has it.
