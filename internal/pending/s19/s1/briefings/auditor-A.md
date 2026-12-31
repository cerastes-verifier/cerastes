# Audit A (Fable, 120 minutes): record 0086 items 1 to 5, the amounts a call lends

**You read a frozen snapshot,** not the live tree: the audit worktree and its commit are named in the call. Read-only; probes on the lane (`$S/lane.md`, at most 3 jobs, binary named in the call); your report goes to a scratch file whose path you hand back, with the verdict and the blocking list first.
S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1. **Base:** commit `6a648313a2`, worktree `$S/base-wt`, binary `$S/frozen/base` (on the lane `-b base`), its Viper `$S/base/vpr`.
**Read:** record 0086 (`internal/decisions/0086-repairs-at-calls.md`): "What Part A rests on", items 1 to 5, "Existing Viper that changes"; the diff of `src/vir/lower.cpp` against the base (about 450 lines: `call_atoms`, `lend_caps`, `LendState`, `unname_gapped_lends`, one line of `emit_full`), `src/viper/selftest_cases119.inc`; `$S/part-a-shapes.md`.
Not to read again: what the advisor read of the record (`$S/advisor-report-1.md`), unless the code differs from it. The lint is another audit's (AL).

**The question:** can a program that is wrong come out as "verified" with this diff, where the base refuses it or where it does not? And: is a program that the base verifies refused now, or a new exit 3?
Look at least at:
1. a call that lends more than the caller holds; an amount read after a statement that changes it (`unname_gapped_lends` decides on the emitted text: every statement kind, `goto`, an `if` with a call in it, a call in a loop's condition, step or measure, a call the lowering writes twice);
2. a name shared or reused: two methods, one body lowered twice, a loop body, a landing copied for each `return`, two calls in one expression, a recursion, a `pure` function's or a lemma's body, function pointers and dispatchers, `atexit`-like forms, constructors of `static` locals, `main`'s start;
3. the caps: `amt_j` of the wrong parameter or atom (guards, member paths, `**pp`, a parameter assigned or whose address is taken, a parameter's copy), an output temporary of the wrong call (a result assigned through `?:`, a comma, a nested assignment, a member, an array element, a pointer local declared in a loop), an index past the output temporaries (`nout - out`);
4. item 5: two globals that are one block, a global and its member, arrays of globals, a `const` global's group, two places read out of pointer globals;
5. a guarded atom's step (`g ? step : write`) where the guard reads memory, or is evaluated in another state;
6. right programs a cap refuses: two atoms over one block, a share partly given away, held groups beside a cap, a callee with several atoms on one place, `reads` through `reads`, results handed on.
Two results that alias; a call inside a loop; two calls in one expression are the plan's own list.
**The rule for older holes** (the owner, 2026-12-28): run a wrong program that verifies on the base's binary too. One that the base verifies as well is reported as older and does not block; one that the base refuses and this diff lets through blocks.
Report: verdict (pass / pass after changes / refuse), then blocking findings (program, command, outcome on both binaries, cause in the code, the smallest repair), should-fix, notes, and what you did not look at. Every claim with its command. Write probes under your scratch directory and leave them for the test-mutator.
