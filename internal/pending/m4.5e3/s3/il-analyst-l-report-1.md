# il-analyst-l report 1 (M4.5e3 session 3, phase 1: read only)

No edit of src/; nothing built or run; no counsel call; nothing unsound found. All claims are from reading lower.cpp of f4327da6cd and record 0082/0061, not probed.

Table T-A and the edits by function: `build/m4.5e3/s3/il-analyst-l/loop-table.md` (state: `build/m4.5e3/s3/il-analyst-l-state.md`).

## Findings
- No loop place stores the structure type of its slots (cell places, array places, range places). New fields at their construction sites; `lowered.h` and `emit.cpp` need nothing.
- `inv_framing_any`'s existing binder exclusions can stay untouched: a leaf read takes a branch of its own, so scalar classes keep their text (V-0).
- The read must take its index from the element address below the member steps: `fq_loop_read` uses `e.a->b` today, which is not the index of a member address.
- The leaf table's insert in `forall_expr` uses `fq_pointee_struct` on the argument's root; a named array's root may not be typed as a pointer to the structure, so phase 2 takes the element's structure from the array's type (not probed).

## Places item 4 does not name (frame no leaf read; limits, fail closed)
Heap-array places (`HeapArr`: scalar array parts, whole integer blocks); written array parts (`WArr`, which frame no scalar either); read-only groups; holders; application interval frames.

## Two readings for the orchestrator to overrule if wanted (I build these)
1. Every `Place` kind is a "cell place" (parameter, local, heap variable, written atom, owner block, written `owns_block`), and the object at the steps before the leaf path frames (`p = &o.t`; record item 4's text; only contracts lack it, question 1979). Whether code accepts `&o.t` there was not probed.
2. A `check`'s null and liveness rows "once per root": dropped only when base and reach are both equal; reads with different non-memory path guards keep their own rows (otherwise an obligation is lost). Scalar classes keep today's per-read rows.

## For others
- lint-owner: a literal `false` (unheld `bool` leaf) stands in the antecedent of the SECOND read's framing assert, bound line and flag line (table section 5); exact text after phase 2's probe.
- mutator-ts: no fixture existed at the end of phase 1; section 5 of the table is the text I intend.
