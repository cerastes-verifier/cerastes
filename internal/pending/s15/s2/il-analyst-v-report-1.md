# il-analyst-v, report 1: the interface notes are written

**Outcome:** `$S/interface-notes.md` (points 1 and 4 of the briefing). [R] code read only; no build, no verifier run, no file of the worktree changed; no counsel call.
- No new VIR kind, field or walker. Scalar: `read_only` + `init_kind = Value`, `value`, `init`. Structure: `leaves` in `struct_object_leaves` order, no `Unknown`.
- Holders need no change in `vir.cpp` (`read_only_in_expr` walks every operand) [R vir.cpp:5741-5900].
- Three silent traps in `check.cpp`, to be closed in Part G1: `ro_walk` `ElemAddr` (13153) and `Root` (13146) accept any read-only global, not only arrays; `ro_owns_param` (13102) misses `owns(p->x)`.

**For the orchestrator (no decision blocks):**
1. My reading of record item 4, to strike if wrong: the null test is accepted in code and loop clauses, not in a `requires`/`ensures`; a string root stays arrays only; a `const` data pointer object is refused by K1 until Part P.
2. [I, for edg-backend and il-analyst-L] a scalar that is both a named constant and a `Global` has its initializer checked by both prologue paths; look at the Viper.

Next on resume: Part G1's code.
