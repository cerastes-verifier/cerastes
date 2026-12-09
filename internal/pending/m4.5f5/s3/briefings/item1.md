# Item 1 (the owner's, session 3): a void function called through a function-like macro — briefing

Read with `build/m4.5f5/s3/briefings/common.md`. Its own small commit, before Part C. Under an hour of work.

**Why.** The owner asked for it at session 2's close (`internal/questions.md`, the block "M4.5f5 session 2's close",
question 3). It is older than this row and outside it: in ANY program,

```c
void nop(int x) { }
#define NOP(x) nop(x)
int main(void) { NOP(1); return 0; }
```

is refused with two errors (probe `build/m4.5f5/s3/probes/macro.c`, Commit 3's binary):
`line 7: error #cerastes-unsupported_expression: the value of a void call is used ...` (pointing at the `#define`)
and `line 11: error #cerastes-unsupported_expression: an expression of type void that is not a call ...` (at
`NOP(1);`). No test pins it.

**Settled (do not re-decide):**
- The reader's expression statement removes the macro's position wrapper around a void call, and nothing else:
  **positive identification**: exactly the EDG node kind that carries a macro invocation's position (find it in the IL:
  `scripts/cerastes-fe.sh --c++20 --il_display`; both modes), wrapping a call of void type that is the WHOLE
  expression statement. No other operator, cast, comma or nesting is peeled; a void call through a macro anywhere
  else stays as it is today.
- **Invariant 7:** every diagnostic about that call (a refusal, a precondition, a leak row at the call ...) points at
  the INVOCATION line (`NOP(1);`), not at the `#define`. Today's first error points at the `#define`: find which
  position the call node carries and which the wrapper carries, and make the call's rows take the invocation's.
- **What must stay refused** (record 0073 item 11 and the owner's answer 2 at session 2's close: item 11's macro forms
  stay in M8): with the fix, a call through a macro whose argument item 11 would rewrite, e.g.
  `#define DISPOSE(t) tree_dispose(t)` and `DISPOSE(t->left);` (a tree as in `tests/memory/own_tree_*.c`), must NOT
  reach item 11's rewriting: it stays refused (M8, record 0073 item 11), and gets a pin. Probe it, and probe
  `t->left = ID(t->left);` and `tree_dispose(LEFT(t));` (their pins exist; they must not change).
- The commit is cut from a snapshot: **no other change to `src/` until the orchestrator says item 1's snapshot is cut.**

**By agent:**
- **edg-backend** (`src/backend`): the fix; probes (both modes: c23 and c++20); then the proofs below.
- **test-mutator** (`tests/`): `tests/scalar/` or wherever void calls are tested today (find the nearest family): a
  positive (a void call through a macro verifies; one where the callee has a `requires` that holds) and a must-fail
  twin (the callee's `requires` fails through the macro: one error, at the INVOCATION line, for that reason), both
  modes; a pin for `DISPOSE(t->left);` (rejected, M8, at the invocation line; `// Pins:` names record 0073 item 11 and
  M8). Header comments say "Pre-registered from ... before any run". No runs until edg-backend's build is in and the
  orchestrator gives you the runner.

**Proofs** (edg-backend, on the final build, against `build/m4.5f5/s3/base`): the regeneration byte-identical (no
existing program changes: a void call through a macro refuses the whole program today); `scripts/rejections.py
--base build/m4.5f5/s3/base/rejections.txt`: no change (state any difference exactly; a difference is a STOP); the VIR
self-test unchanged; `scripts/format.sh --check`; then (with the orchestrator's go for the runner) the new tests through
`run_tests.py`, once, timed. Report the snapshot-ready state: the exact files changed in `src/` and `tests/`.
