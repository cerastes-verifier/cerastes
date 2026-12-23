# edg-fork-r report 1: table T-R and the proposed fixes (2026-12-23 03:35Z)

**Outcome:** cases 10, 11, 14 reproduced natively and explained; a small R1 fix exists (no re-recording); many
silent shapes found, all from one cause (a `decltype` inside the rescanned lambda). No question blocks: I go
on with the code. One side finding (a requires-expression in a rescanned lambda evaluates wrongly; upstream
behaviour as far as I can tell) needs a home: your decision, not fixed by me.

The table with probes and evidence: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/r/table-TR.md`.

## Proposed fixes
**R1** (about 35 lines: class_decl.c scan_lambda, il.c, attribute.c)
- a lambda whose scan at the declaration issued an error is not rescanned for an attribute: the substitution
  fails at once (cases 11, 14 return to their recordings);
- attribute.c issues `bad attribute argument substitution` only if the substitution of that argument issued no
  error itself (case 10 returns to its recording).
The plan's words "restores the suppression" do not fit what T-R found (no suppression was lost); the result is
the recordings unchanged.
**R2** (about 90 lines: il.c, expr.c, exprutil.h/il.h, attribute.c)
- in copy_template_param_lambda_expr, for a registered attribute, the substitution fails when the rescan issued
  an error, or its own expression stack entry has a suppressed error, or a `decltype` of the lambda's header
  failed (noted in scan_decltype_operator; nested deductions and requires-expressions are not counted);
- in such a lambda's body a failed `decltype` is no longer suppressed (it is printed like every other body
  error; this also removes four internal errors); addition: a check of the new call operator's signature and
  capture types for error types.
