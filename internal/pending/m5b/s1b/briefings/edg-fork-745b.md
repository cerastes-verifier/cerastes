# edg-fork-745b: the audit's points on question 745 (replaces edg-fork-745, whose context is full)

Read `$S/briefings/common.md` first (`S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1b`), then `$S/edg-fork-745-report-1.md`, `-report-2.md`, `$S/edg-fork-745-state.md`, `$S/auditor-report-745.md` (its probes: `$S/audit-745-probes/`), and the two commits
`7ca74c058a..m5b-745`. Worktree `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-745` (branch `m5b-745`); build `$S/745/stock` (incremental); scratch `$S/745/`. Reports `$S/edg-fork-745b-report-1.md`, state `$S/edg-fork-745b-state.md`.

**Decided** (audit item 1; fail closed): **the flag takes effect in C only. In C++ the operand keeps today's error**, flag or not. Why: in C++ the completion can change which function the contract calls (a base class, a conversion function, a hidden friend) or what the operand is (`*(D *)bp`, `*&r`), so the same text means two things; in C neither exists (check
clang's `overloadable` again: the audit's `d7c.c`), and the consumer is C (C++ code writes `cerastes::owns(*p)`, a template, accepted already).
**Do**, as new small commits on `m5b-745` (no rewriting of the two that are there):
1. The C-only rule, with its reason in the comment; `ext_intf.rst`, the pending-change note and `attribute.h` corrected (they say that the empty class is the only difference: it is gone with C++; say why C++ is left out, with the `pred(const Base &)`/`pred(...)` example). Code that only C++ needed (the constant-folding skip, the per-unit C++ wrap-up, the template and class-instance tests) goes away, if nothing else needs it: say
   what you removed and what you kept and why.
2. Tests: the C++ files become refusals (every form that was accepted, with the type completed later: today's error at the operand; the audit's `c2`, `c2x`, `d6`, `c3`, `c4`, `k1` too); recordings of accepted C++ go. In the C refusal file every case whose `w` is never completed gets `struct w { int n; };` at its end, so that "refused at the place" is what it shows (audit item 2), and one case stays for "never completed".
   New C cases (item 3): a flagged test attribute with the signature that cerastes's `decreases` has (`(X+)`, target `r|s:+i!`, see `src/backend/register_attributes.cpp` of the cerastes worktree), the flag together with `RAF_FIRST_DECLARATION`, the refusals in clang mode too; `void f(struct w *p) [[…(owns(*p))]] { struct w { int n; }; }` (item 4: accepted; pin it), two units and a precompiled header if the test format can say it (else say so).
3. Every new or changed case fails on its parent or records what holds (say which); all `GH-*` tests that name `r_` attributes unchanged against `7ca74c058a`'s build; the C comparisons of `ilcmp.py` SAME.
4. `$S/745/upstream-section.md` rewritten for the C-only rule.
Report 1: the commits, the proofs, what was not tested. About 75 minutes.
