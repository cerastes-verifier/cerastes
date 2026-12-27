# il-analyst-L, report 1 (S15 session 1, Step 1: table T-P). Table: build/s15/s1/table-t-p.md

**Outcome.** T-P done, no code. The plan's expected rows are all of them (`scope_exit`, `array_scope_exit`, `ap_perm`'s three users), BUT one exit is a join where the freeze has run on some paths only: a `switch` body. With item 2 as written, two programs that verify today would report a false `lifetime` [R: Silicon].
`range_perm` needs no change; no row inside `loop()` or `ret()` states `write` for a local itself, so nothing of S14's functions is edited.

**Your three paths.**
1. **Switch: broken** [R]. Cells are allocated before the dispatch (lower.cpp 23835-23838); with no default the dispatch is `goto l_brk__n` (23886), and `break` runs no exit of the body (23884); the body's ONE exit stands behind `label l_brk__n` (23902-23906), behind the freeze in the text.
   Your program (`case 0:; const int k = 5;`, n == 1) and `case 0: break; default:; const int k = 5;`: both `verified` today; with the freeze hand-added both fail at the exit (`perm(v_k__1.v_int) != write / 2`). The case/default refusal does not close this. Arrays pass (`>=`-like rows); scalar leaves fail.
2. **Landings: right** [R]. Only `ret()` makes them; the rows are generated at the return and then moved (24071-24078), so the set is the jump's. A landing prints the exits of every open scope (loop body first, parameter copies last).
   But a landing is PRINTED behind the freeze even when its `return` stands before the declaration (probe jumps.vpr 173-175 against the write at 119): the lint may not judge it by text order.
3. **Gotos: right** [R]. Each `goto` prints its own exits inline before the jump (jumps.vpr 114 before the declaration, 165 after); the label prints nothing. `break`/`continue` of loops likewise.

**Decisions I need.**
- **D1, the switch join** (rule text, item 2). **B (recommended): freeze on the edge**: before each `goto l_brk__n` that has not passed the freeze (such a `break`, and the no-default dispatch) lower the same freeze rows. Exit rows stay `== write/2`, "Which exits" holds as written; probes `*_edges.vpr` verify and the kept-share twin fails. The lint's "once per frozen local" becomes "once per path".
  A: the switch exit states `perm >= write/2` (verified, twin fails; a second exit rule). C: refuse (newly refuses accepted programs). Fail-closed as it stands (false alarm), not unsound.
- **D2, item 13's message** "writes to the `const` object `x`" is in my file; the plan gives me nothing in Part C. I would build it in Step 2 with a self-test case. Say if not.
- For the others: lint-owner (landings, and B's extra freeze rows); edg-backend (the struct gate must refuse array members of structures or rows: the lowering makes them an internal error; il-analyst-V's interface-notes 5.2 agrees).

**Evidence.** build/s15/s1/il-analyst-l/probes/ (3 programs, their .vpr, hand-edited variants and Silicon `.out`), made by il-analyst-l/mk.py and run by il-analyst-l/sil.sh (memrun). Today's build of W: sw_nodefault.c, sw_break.c, jumps.c all `verified`.
**counsel calls:** none. **Processes:** none left running. **State:** il-analyst-l-state.md. No file of the tree changed.
