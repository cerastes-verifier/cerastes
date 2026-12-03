# test-mutator report 10 (question 480's Add form; Part B's two uncovered owner paths), M4.5e2 session 1, 2026-12-02
Base b1344a78. **No test was run through the verifier.** Rows registered in the files first. Ran: native compile of the changed positive ptr_arith_copy_sub.c in the lane-work container (clang-21 and gcc-16, both modes, `-Wall -Wextra -Werror`): 4 of 4 rc=0; two frozen-binary probes (build/m4.5e2/t9/o1.c, o2.c: single `cerastes verify` runs of scratch files in the lane-work container); `run_tests.py --check-headers tests/memory` (local, static): **3404 of 3404 ok**; `rt.cross_file_problems()` empty.

## (1) Question 480, the Add form
- negative/ptr_arith_reject_copy_array_member.c (both modes, twin ptr_arith_copy_sub.c): a second function `copy_add` (`struct Q *p = v; struct Q w = *(p + 1);`, `struct Q { int a[2]; int k; }`): `rejected cerastes-unsupported_expression @ L28`; the first row (`copy_array_member`, `*(p - 1)`) is `@ L19` (the Pins now says "from *(p - k) or from *(p + k), the Add form too").
- Positive: tests/memory/ptr_arith_copy_sub.c gained `struct Q` and `copy_subscript_array_member` (`struct Q w = p[1]; return w.a[1];`, `r == 5`): a verifying copy of a structure WITH an array leaf by subscript; native 4 of 4. Its wrong twin, in negative/ptr_arith_copy_sub_wrong.c (same `struct Q`): `copy_subscript_array_member` claiming `r == 2`: `error postcondition @ L55`. That file's rows are now L27 [copy_local], L36 [copy_param], L46 [store_local], L55 [copy_subscript_array_member] (the struct added three lines above; every row recomputed from its marker).

## (2) Part B: two owner paths (il-analyst-3's report 2, finding 9), two new negatives
Frozen-binary probes first, to see the shape of the report (the step itself cannot run on the frozen build, so `= NULL` stands in; the update gate is closed there):
- an owning local reassigned in a loop (o1.c `loop_owner_reassign`: `p = NULL;` in the body, with `free(p)` after): **`leak: assigning to owning `p` still holds its block` at the assignment line, in both modes, and no other error**; the same loop writing `*p = i;` verifies.
- an owning member assigned through a pointer (o2.c: `struct buf { int *q CERASTES_OWNING; int n; }`, `requires owns(*p) && p->q != NULL`, `ensures owns(*p)`, body `p->q = NULL;`): **`leak: `reset_member` may return while it still owns an allocation that its `ensures` does not hand back`, at the CLOSING BRACE, both modes** (not at the assignment). The sibling `free(p->q); p->q = NULL;` verifies.
Rows (both modes):
- **negative/ptr_step_owning_loop.c** (twin owning_local_free.c): `loop_step`, `p++` in the body of `while (i < n)` over an owning local from `malloc(sizeof(int))`, invariant `0 <= i <= n` only: `error leak @ L21` (the step line).
- **negative/ptr_step_owning_member.c** (twin owning_field_alloc.c): `step_member`, `p->q++` with the member owning, `owns(*p) && p->q != NULL`: **`error leak @ L18`, the closing brace of the function, not the step** (the probe's evidence; your note said "at the step": a stepped owning member of a structure LOCAL (`s.q++`, il-analyst-3) reports at the step, but the through-a-pointer shape is a contract's ending row. The first run decides which line; if it is the step, the row is L17). No `out-of-bounds` expected: the member's block is one cell, so `p->q + 1` is one past the end.
Arrays of owning pointers: not tested (M4.8).
The positive that steps a NON-owning pointer member through a pointer **already exists**: ptr_step_member.c's `ps_inc_post`, `ps_inc_pre`, `ps_dec_post`, `ps_dec_pre`, `ps_add`, `ps_sub` step `ps->p` through `struct S *ps = &s` (a local structure's pointer). A parameter version (`struct S *ps` with the pointee owned) needs a range atom on a loaded pointer (M8), so no further positive is possible now; none added.

## State
- Files this task: changed (untracked) negative/ptr_arith_reject_copy_array_member.c, ptr_arith_copy_sub.c, negative/ptr_arith_copy_sub_wrong.c; new negative/ptr_step_owning_loop.c, ptr_step_owning_member.c. No tracked file touched in this task.
- Part B is 24 files (22 + 2); Part A 44.
- First-run risks: the line of `ptr_step_owning_member.c` (L18 or L17), `loop_step` (one error: leak ends the path), `copy_add`'s single rejection.
- Waiting for "joined build ready".
