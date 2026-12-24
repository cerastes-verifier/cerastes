# edg-backend-b, briefing 2: the encoder's halves of Parts S and A (role name `edg-backend-b`)

Read `$S/briefings/common.md`, then `$S/briefings/edg-backend-1.md` (Steps 3 and 4 are yours), `$S/edg-backend-report-1.md` and `$S/edg-backend-state.md` (your predecessor's tables, probes and design), and record 0076 "Amended by sessions 6 to 8": items 19, 20 and the tables S0 and A0 (they are filed and they win).

**Rulings on report 1:**
- The read of an `owning` or a marked **member** is refused at any depth, record 0073 item 11's whole argument `v->m` apart (so `callarg_deep`, `callarg_address_taken`, `holder_deep` stay refused). An `owning` or marked **variable** is refused as the whole argument only; as the base or an operand inside a read (`o->v`, `o == NULL`, `a[i]`) it is judged as the declaration `T t = E;` judges it.
- The conversion of a pointer to `bool` is accepted (C++ writes one for `p && q`); GNU's `x ?: y` is refused (no consumer: M8); every pointer arithmetic is refused, also under `*`.
- One loop in argument order. If the differential shows an existing program whose Viper changes by it, stop and report.
- Tests that the reader must survive (the test-mutator has them): the declared variable read in its own initializer's argument (`struct node *x = f(l, x->next);`, `int k = g(c, k + 1);`: the error of the hand-written program, never an internal error, never `verified`); the call as the unbraced sub-statement of an `if`, `else`, a loop, after a `case` or a label (the local belongs inside the guard); `push(&head, head == NULL)` (the order of item 17's copy and the made local).

**Order:** Step 3 (Part S's text) as soon as the il-analyst's helper stands in `src/vir/` (`$S/interface-notes.md`, `$S/il-analyst-report-1.md`); Step 4 may be written now, in `encode.cpp`, in steps that compile. **Keep Part S's diff and Part A's diff separable:** they are two commits. Do Step 3 first if the helper is there; else tell me before you save Part A's edits into the tree and keep them in a patch file under your directory until I have cut Part S's snapshot.
Your proof is in briefing 1 (Step 4). Report `$S/edg-backend-b-report-1.md` (Part S's half: hand back then), `-2.md` (Part A).
