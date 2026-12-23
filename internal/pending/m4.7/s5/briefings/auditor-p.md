# Audit P (M4.7 session 5): the two VeriFast ports (Commit 8), 45 minutes

You are the soundness-auditor (read-only; never call the `advisor` tool). Rules: `$S/briefings/common.md` (`W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7`, `S=$W/build/m4.7/s5`). If your role forbids writing under `$S`, use the scratchpad and hand the text back. 1 Silicon run at a time through `$S/tools/memrun`; the build `$S/frozen/n1f/`, env `$S/n1f-wt/build/env.sh`.
**The object:** `$S/part-p-tests/tests/memory/` (`verifast/byref.c`, `verifast/functions.c`, `fnptr_map_plus_one.c`, eight twins); the report `$S/test-mutator-f-report-1.md`; the originals `$S/verifast/byref.c`, `functions.c`. Settled before: questions 701, 709, 710, 712, 716 (`$W/internal/questions.md`); the plan `$W/.claude/plans/m4-7-function-pointers.md` §6 "Part P". Earlier ports as the measure of honesty: `$W/tests/memory/verifast/reverse.c`, `sum_full.c`.
1. **Each adaptation against VeriFast's text**, clause by clause: is any contract of the port weaker than the original's (a caller learns less, a callee is asked more) without a line in the header that says so? In particular the filter's `ensures`, `nodes_ith`'s value clause, `map`/`maprec`, `stack_push`, `create`, `dispose`; the predicate's own body (a clause added or lost).
2. **Nothing left out that a built form covers**: the "Left out" lines, each: is it true that the form is not built (probe it)?
3. **The program is the original's**: control flow, order of statements, the calls; what was moved to locals and why; `plusOne`'s `abort()`: does the header say what it changes?
4. **The line map**: ten entries at random, each file.
5. **Not vacuous**: `check(1 == 0)` at the end of each function and after each call of the ports fails (copy, not edit).
6. The twins fail for the reason in their header.
Report: verdict first (blocking / should-fix / notes), [R] or [I], what you did not reach.
