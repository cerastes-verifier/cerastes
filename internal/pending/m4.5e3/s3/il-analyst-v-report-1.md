# il-analyst-v report 1: phase 1 (read only, base f4327da6cd)
No file under src/, scripts/ or tests/ edited; nothing built, nothing run (all by reading); no counsel call.
Table and case list (about 50 cases): il-analyst-v/loop-table.md. State: il-analyst-v-state.md.

## What phase 2 changes in check.cpp (vir.h, vir.cpp: nothing)
1. forall_member_read (8129): ctx widened to loop invariant and check.
2. Deref rule: in an invariant, insert the admitted read's ElemAddr (base ForallArg) into loop_struct_elem_ok_. Without it the rule at 11034 refuses every admitted p[i].x (mark_read_places, 10166, makes elem_value_form false).
3. forall_shape, invariant, leaf read through an element of a pointer VARIABLE: it must be a parameter's copy with a range over structures in requires (the predicate of the unquantified p[e].x). New text names the heap array.
4. forall_shape, check: a pointer leaf gets its own text (today's says "pointer elements").
Unchanged and enough: &p[i], &p[i].x, p[i].a[j], a load in the chain, whole structure, unindexed p[r].x / p->x in a check, old of a member (old_in_invariant wants Deref(ElemAddr)).
Self-test: selftest_cases110.inc is free (no live worktree or branch holds 110-119). The two flip programs, verbatim, become the must-fail twins; the positives add the fact to requires.

## For the orchestrator (scope: record 0082 item 1 does not say)
A `check` over a pointer variable that is no parameter with a struct range: a heap array of structures, or `S *q = p`. The scalar quantified check and the unquantified `check(q[0].x == 1)` accept such a pointer; the record names "a parameter's range, a local array, a global array" as built, and refuses the heap array only "in a loop invariant".
  (a) admit in a check what the scalar check admits (any non-address-taken pointer variable): the rows are per state and generic; 2 more cases, and the lowering/encoder owners must agree.
  (b) refuse there too, as in an invariant: fail closed, a hole a user would meet.
I would do (a) if il-analyst-L's check rows are base-independent. Until told, check.cpp leaves a check with scalar's base rule (forall_loop_base) since it is the backstop and the encoder decides first; no case is written for it.

## For edg-backend and il-analyst-L
- encode.cpp forall_loop_body_ok (29205): its `a[r]`-in-a-check test matches `addr->kind == ElemAddr` only. When member steps are admitted it must peel them first, or `p[r].x` in a check gets through or gets the wrong text. The pointer test (`in_check && x.type.is_ptr()`) already catches a pointer leaf.
- "`permission`: a member the loop does not hold" (my briefing): by reading I see no program where a range-framed loop holds one member of an element and not another. il-analyst-L, who owns the loop places, to say; not written until shown.
