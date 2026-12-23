# edg-fork-745: a contract that names a structure completed later in the file (question 745)

Read `$S/briefings/common.md` first (`S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1b`). Worktree: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-745`
(branch `m5b-745`, at the fork's tip `7ca74c058a`). Builds and scratch: `$S/745/`. State file, reports: `$S/edg-fork-745-*`.

**Read:** `$W/internal/pending/m5b/s1/probes/fork-asks/fork-asks.md` part B and `orch/inc1.c`, `inc2.c` (`$W` = the cerastes worktree `m5b`); `$W/include/cerastes.h` (how `cerastes_owns`, `cerastes_reads`, `cerastes_live`, `cerastes_old` are declared, C and C++);
`$W/src/backend/register_attributes.cpp` (the signatures and flags cerastes registers); `$W/internal/upstream/attribute-registration.md` §5.3 to §5.11 (how an argument is scanned, class-scope contracts parsed late, equivalence of redeclarations); in the
fork, `src/attribute.c` (the scan of a registered attribute's argument), `src/decls.c`, and the machinery that saves tokens and scans them later (`cache_*`, the deferred scans of in-class attributes and of member function bodies).

**Why.** `struct w; typedef void cb_fn(struct w *self) CERASTES_REQUIRES(cerastes_owns(*self) && self->n > 0); struct w { cb_fn *cb; int n; };` is what a user of callbacks writes; the front end refuses it: "incomplete type is not allowed". It fails closed; the change accepts more, so
**nothing it accepts may have another meaning than the same contract written after the completion**.

**Step 1: a report on which form is possible, before any code** (`$S/edg-fork-745-report-1.md`, within 75 minutes). Two forms:
- **(L) Late:** the argument's tokens are saved when a scan would meet an incomplete type (or always for such attributes: say which, and why the choice does not change any program accepted today), and scanned once every type of the file is complete: at the completion of the type, or at the end of the translation unit. Then
  `self->n > 0` works too. This is the better form if it is possible.
- **(P) Place only:** inside the argument of an attribute with a flag, an lvalue `*p` (or a longer place) of a class type that is incomplete at that point is accepted as the operand of a function that the registration marks as taking places; a member access stays an error; if the type is never completed, today's error at the operand.
For each, with evidence from the code and small experiments: what is scanned when and in which scope (the parameters, `result`, the names visible **at the contract's own position**: a name declared or a macro redefined between the contract and the completion must not change the meaning, nor `#pragma`s, a changed `struct` in an inner scope, or a typedef name that shadows; C has
no two-phase lookup, so say how the late scan sees only what was declared before the contract, or that it cannot); what reads the contract **between** its place and the completion (a redeclaration's must-match comparison, a call, a conversion of a function to the typedef, a constant evaluation, a template's instantiation, a second typedef declaration) and
what it would see; spec-only code and lambdas in the argument; the diagnostics' positions; a type that is never completed; functions declared, typedefs, members, templates; C23 and C++20; whether an IL layout change would be needed (then stop). Give a table, your recommendation, its size, and the soundness questions you
see: **is there a program whose late meaning differs from the meaning of the same text at its own position with the type complete?**
Then **stop and hand back**: the orchestrator says which form is built.
