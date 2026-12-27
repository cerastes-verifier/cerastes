# il-analyst report 1 (M4.5e1f s1, Step 0), 2026-12-26

No source edited, no commit. Files: `t-k-predicate.md`, `t-a.md`, `t-c.md`, `il-analyst-state.md` (Part A sketch).
No counsel call.

## Commands that ran
- `memrun S/frozen/base/cerastes verify <probe> --cerastes_verify_selftest=silicon_timeout --keep-vpr=..` (emit only):
  `il-analyst/probes/guard.c`, `il-analyst/tc/copy_{int,kinds,structs,forms}.c` (kinds refused once for `(void)t` of a
  struct, fixed). The guard probe was emitted by the worktree's `build/cerastes`, the copy files by the frozen base.
- `S/test-mutator/minform.py --copy --mode inhale|witness`; smoke probes added by a script in `il-analyst/tc`.
- 12 Silicon runs, one at a time, through `S/test-mutator/sil.sh` (8 to 18 s each); `il-analyst/tc/results.txt`.
- Python scans of `S/base/st` (`il-analyst/ta/*.py`).

## Verdicts
- T-K: predicate written and accepted. PASS as a document; the marked-program count is edg-backend's.
- T-A: first table row holds (one lowered statement in the next binding's item; a pass over calls exists:
  `vir::calls_in_stmt`). No case outside the plan's section 2 lists would change category or C line, **by static
  analysis of the base Viper, not by running the edited text** (UNCLEAR for the order D semantics until Part D runs).
- T-C: one copy form (scalar-element array member; `int`, `char`, `bool`, pointer; guarded, unguarded, nested, global),
  T-S row 1: built. Struct arrays and matrix members have no `rd`. PASS.

## For the orchestrator
1. The lowering has no predicate for "a base tied to a read-only block" (item 3): t-a.md 7 gives a fail-closed
   recommendation; decide before Part A's sub-step 3.
2. The lowering has no kept-walk flag: Part A adds one.
3. In an uneven function an element given away whole now fails at the `0 < amount` row, not the marked row (same
   category, C line, message): a line for record 0081 and the twins.
4. The lint's questions (t-a.md 0): base always `t__<n>`, count `t__<n>` or a literal, receivers fit the grammar.
