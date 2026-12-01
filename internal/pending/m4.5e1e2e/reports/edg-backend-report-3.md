# edg-backend report 3: questions 396 and 397 built, the 381 probe, the table of whole-value positions (gate `kOpenDepth3` still false)

2026-12-01. Task 3. Nothing committed. Only `src/backend/encode.cpp` changed (now +77/-7 lines against the base). Snapshot `refs/tmp/e1e2e-edg3` (commit 8676519865; `src/backend` only, base cd6ffb4c + that one file), shipped to lane `edg`, built there clean (`git status --short` empty). Context: well under 550k tokens (my estimate is about 300k), so the next task can stay with this instance.

## What I built

1. **Question 396: one predicate** (replaces report 2's "element copy" test, which is gone). In `encode.cpp`, next to `value_depth_closed`:
   - `vir_place_index_steps(place)`: the number of `ElemAddr` nodes on a place's `MemberAddr`/`ElemAddr` chain (`v[i]`, `p[i]`, `z->v[0]`: 1; `*p`, `t`, `u.w`: 0).
   - `whole_value_too_deep(type, place)`: `type.is_struct() && vir_index_depth(type) + vir_place_index_steps(place) >= 3`. So `struct W { int m[2][3]; }` (depth 2) at an element (1 step) is 3, `w = u;` of two locals (0 steps) is 2, a structure of depth 3 is 3 anywhere; item 12's depth-2 types are unchanged where no index step stands above them.
   - `whole_value_place_text()`: the message, `unsupported_type`, naming record 0064 item 13 "Three dimensions", question 396 and "copy the cells one by one instead".
   - Called from the two functions that read or write a structure as a whole: `object_value` (every by-value argument, result and copy-source read leaf by leaf goes through it: `take(v[i])`, `return p[0];`, `struct W t = v[i];` ...) and the struct-copy routine (both the source's and the destination's place). `value_depth_closed(type)` stays for the positions that have no place (a signature, a literal). Not one test per form: two call sites of one predicate, and every whole-value position of the table below reaches one of them or an older, stricter rule.
2. **Question 397: guarded range atoms.** In the guarded-atom rule of question 384 (the loop over `sites`), a range atom on a pointer parameter (`owns_range(p, n)`, `reads_range(a, n)`) under a guard now joins the check: `param_range = kOpenDepth3 && !on_global && is_range_atom(...)`, with the same `part_e` shape test (a pointee that is a structure with a matrix member, or an array of arrays: the matrix `int[2][3]` that `int a[][2][3]` points to). `unsupported_annotation`, the message of 384's family ("... under a guard ... over structures with a matrix member or over rows that are matrices (the guarded well-formedness row of such a range: M4.5e2, decision 0064 item 13, question 397)"). The branch is dead while the gate is closed (it depends on `kOpenDepth3`, so it cannot change an existing program's outcome by construction; shown below as well).
3. **Question 381 at depth 3:** no change needed, see the probe below: already rejected.

`scripts/format.sh --check`: 94 files conform. Mac compile clean (`-Werror`).

## Table of item 1: what the encoder writes at each whole-value position, BEFORE the rejection

Measured on report 2's tree with the element-copy test switched off (throwaway gate-open build with the dumper in lane `edg`, `struct W { int a; int m[2][2]; }`, probes `probesH`, both modes identical). "Struct-valued node" = a node of struct type that `check_program` can see and refuse; "cells" = `Decl copy_*` temporaries read by `Deref` and `Store`s to the destination's cells, which `check.cpp` cannot tell from field-by-field code.

| Position | What the encoder writes (VIR) | check.cpp can refuse it? | Who stops it now |
|---|---|---|---|
| `v[i] = v[j];` (local array) | cells: `Decl copy_0 = Deref(v[j].a)`, four `Decl copy_agg_k = Deref(v[j].m[r][c])` (row major), then `Store`s of the five temporaries to `v[i]`'s cells; ~12 statements, no struct-valued node | **no** (only the declaration of `v`, which it refuses today because the matrix member is not accepted; once that opens, nothing) | encoder only (396 predicate, copy routine) |
| `t = v[i];`, `struct W t = v[i];` | cells, as above (source `v[i]`, destination `t`) | no | encoder only |
| `v[i] = t;` | cells (source `t`, destination `v[i]`) | no | encoder only |
| `p[i] = q[j];` (range pointers) | cells over `Deref` of `ElemAddr(Local q, j)` ... | no | encoder only |
| `*q = p[0];`, `p[0] = *q;` | cells | no | encoder only |
| `z->v[0] = q->v[1];`, `t = z->v[0];` (member array of `struct W`) | cells over `MemberAddr(... ElemAddr(MemberAddr(Local z,0),0) ...)` | no | encoder only |
| `take(v[i])`, `take(p[0])`, `take(z->v[0])` (by-value argument) | **struct-valued node**: `Call take(Aggregate : struct W (Deref a) (Deref m[0][0]) ... (Deref m[1][1]))`: five `Deref`s of three-index paths | it sees an `Aggregate` of type `struct W` (depth 2, which it accepts as a value); it has no notion of the place the cells came from, so it cannot refuse by place | encoder only |
| `return v[i];`, `return p[0];`, `return gv[i];` (result) | **struct-valued node**: `Return expr=Aggregate : struct W (five Deref cells)` | same: an accepted `Aggregate`, place invisible | encoder only |
| `t = c ? v[0] : v[1];`, `take(c ? v[0] : v[1])`, `t = (make(), v[0]);`, `take((make(), v[0]))` | never reaches VIR: the older rule "a struct `?:`, comma, assignment or cast used as a value (M8, decision 0044 item 5)" refuses it | n/a | older encoder rule (`unsupported_expression`) |
| `v[i] = make();`, `v[i] = (struct W){...};` | never reaches VIR: the older rule "a structure value stored into an element of an array of structures ... (`v[i] = f();`)" | n/a | older encoder rule |
| `make().m[0][1]` (a cell of a temporary) | refused: "a cell of a matrix member of a structure value" | n/a | older encoder rule |
| `struct W *p = &v[i]; t = *p; take(*p);` | accepted, unchanged: the place is `*p` (root `Local p`, 0 index steps), cells read through `p->m[j][l]`; the copy writes cells, the argument is an `Aggregate` | no | **not rejected** (the predicate counts index steps in the place as written; a pointer variable hides them). Same shape as depth 2's `*p = *q` of a pointer to an element; see the note below |
| `t.m[j][l] = v[i].m[j][l];` (cell by cell) | `Store` of `Deref` over the three-index path | n/a: the ordinary access | built (accepted) |

Reading of the table for the record: where a structure is read or written by copying cells (every copy form), `check.cpp` is blind to the position and **the encoder's rejection is the only one**; where it is passed or returned as a value (argument, result), `check.cpp` sees an `Aggregate` of an accepted type but not its source place, so again only the encoder can refuse by place. Nothing in `check.cpp` stands behind any of these positions (today it refuses the array's declaration, which hides the question).

Note on `*p` of a pointer into an element: the cells of `*p` are read through a pointer whose block is known to the lowering (`p->m[j][l]` is a two-index access of a pointer to a structure with a matrix member, item 13's depth 2); the three-step path exists only in `v[i]`'s own place. It is the same VIR as the accepted depth-2 `t = *p;` for a standalone `struct W`. Fail closed would be to reject any whole-value read of a struct W through a pointer that may point into an element, which cannot be decided from the place; the record's predicate says "counted from the root object of its place", and `*p`'s root is the pointer's pointee, so I left it accepted. Please confirm (a probe pair in slice 1 would settle whether the lowering is sound for it: `p = &v[i]; t = *p;`).

## After the build (gate open, same probes, `probesH`)

Every row of the table that was "accepted" above is now `unsupported_type` at its C line in both modes (`arg_p`, `arg_v`, `elem_eq_star_q`, `init_t_v`, `member_elem_arg`, `member_elem_assign`, `member_elem_to_t`, `p_eq_q`, `ret_global_elem`, `ret_p`, `ret_v`, `star_p_eq_elem`, `t_eq_v`, `v_eq_t`, `v_eq_v`), with the message of `whole_value_place_text()`. Still accepted: `cell_by_cell_ok`, `plain_locals_ok` (`b = a;` of two `struct W` locals and `take(b)`), `star_ptr_to_elem`, `init_from_call_elem`. The older rules for `?:`, comma, calls and literals fire as before.

## The question-397 probes (gate open, `probesI`)

- Refused, `unsupported_annotation`, "... under a guard ... over structures with a matrix member or over rows that are matrices (... question 397)", both modes: `z == 0 || owns_range(p, n)` and `z == 0 || reads_range(p, n)` for `struct W *p`; `z == 0 || owns_range(a, n)` and an arm of `?:` for `int a[][2][3]`.
- Unchanged (verified by Silicon, exit 0): the same guard on `int a[][3]` (guarded range over a row at two dimensions), on `struct P *p` (scalar array member), on `struct Q *p` (cells only) and on `int *p`.
- Unguarded `owns_range` over `struct W *p` and over `int a[][2][3]`: accepted by the encoder (reach `check.cpp`), as before.

## The 381 probe at depth 3 (gate open, `probesI`)

| Form | Outcome |
|---|---|
| `cerastes_old(gv[e].m[e2][e3])`, `static struct W gv[2]` (symbolic indexes) | **already refused by the encoder**, `unsupported_annotation`: "`cerastes_old` of a cell of a matrix member of a global structure (`old(gv[e].m[e2][e3])`, question 346: M4.5e2, decision 0064 items 7 and 14)" (both modes) |
| `cerastes_old(gv[1].m[1][0])` (constant indexes) | refused, same text |
| `cerastes_old(gv[1].a)` (a scalar member of the element) | accepted by the encoder, as at depth 2 |
| comparison: `cerastes_old(g[e].a[e2])`, `static struct P g[2]` with `int a[3]` | refused, `unsupported_annotation` ("`cerastes_old` of a cell of an array member of an element of a global array ..."), today's rejection |
| `cerastes_old(g[1].a[2])`, `cerastes_old(g[1].n)` | `[1].a[2]` refused as above; `g[1].n` (a scalar member) accepted |
| `cerastes_old(p[0].m[1][1])` through a range parameter | accepted by the encoder (as `p[1].a[0]` at depth 2) |

So 381's depth-3 form needed no new rule: the existing rule already keys on the global array's element member being an array (scalar or matrix). No code change.

## The proof with the gate closed (lane `edg`, clean build of edg3)

| Check | Result |
|---|---|
| `rejections.py build/e1e2e-edg3/rej-closed.txt --base build/e1e2e-edg1/rejected-base.txt` (= the test-mutator's s0 base, 4039 lines) | 2,701 runs, 4,039 lines, **"identical to build/e1e2e-edg1/rejected-base.txt"**, exit 0 |
| `regen_vpr.py` | 7,439 expected, 7,439 written, 0 missing |
| `vprdiff.py` against the baseline regeneration | **7,439 identical, 0 differences** |
| `scripts/format.sh --check` | 94 files conform |
| lane `edg` after the build | HEAD 8676519865 (the snapshot), `git status --short` empty |

## What did not run
No Silicon run of any depth-3 program (none passes `check.cpp`); no `run_tests.py`; the VIR self-test and `check.sh` not run; the gate-open comparison of `rejections.py` was run on report 2's tree only (one difference, `matrix_reject_slice4_staging.c`), not repeated on edg3; the table's measurement was made with the element-copy test disabled in a throwaway build, then the final tree was probed again. The throwaway tools are in `build/m4.5e1e2e/edg2/` (never in a snapshot); `mkprobe.py` gained `--no-elemcopy`, which no longer applies to the final source.

## Questions
- **Q6 (fail closed; for the record's measurement).** `*p` of a pointer that may point into an element (`struct W *p = &v[i]; t = *p;`) stays accepted by the 396 predicate (above). Confirm or ask me to reject whole-value reads/writes through a pointer to a structure with a matrix member whenever the pointer's value is not known to be a standalone object (which the encoder cannot decide).

Wait for the interim joined proof.
