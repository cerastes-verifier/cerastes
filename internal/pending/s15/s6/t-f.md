# Table T-F (test-mutator, S15 session 6, Step 0)

Base: `S/frozen/base` (`ff9789120b`). Raw texts: `S/test-mutator/gates/` (the 836 `rejected` tests and doc examples that hold the word `const`, run with `--cerastes_verify_selftest=silicon_timeout`); probes: `S/test-mutator/probe/`. Outcomes after the part are **not** predicted here.

## 1. Which tests name a gate

| File (tests/memory/negative/) | Expect lines today | Gate that answers today | By P §2 |
|---|---|---|---|
| const_mem_reject_array_local.c | `unsupported_declaration` L17, `unsupported_expression` L18 | `array_vtype` (L17); L18 is the follow-on "element of an array ... not accepted" | opens |
| const_mem_reject_array_global.c | `unsupported_declaration` L15, `unsupported_expression` L19 | the same pair | opens (f holds nothing of g) |
| const_mem_reject_array_member.c | `unsupported_declaration` L15 | `array_vtype` | opens |
| const_mem_reject_array_owns_range.c | `unsupported_annotation` L16, L17 | `make_range_atom` | opens (a function with a body) |
| const_mem_reject_array_reads_range.c | `unsupported_annotation` L16, L17 | `make_range_atom` | opens |
| const_mem_reject_array_heap.c | `unsupported_expression` L17 | **not one of the gates**: "a constant allocation size other than sizeof(T) (a literal count: M8, 0065 item 1)" | **stays refused** (see 2) |
| const_mem_reject_owning_range.c | `unsupported_annotation` L14 | **a fourth gate**, encode.cpp 9830 ("`cerastes::owning` with a count ... an array of such structures is M8"), not in §1 | a function without a body: stays refused by 1552 |
| const_mem_loop_owns_local.c / _param.c | `permission` L20 / L19 | no gate: the loop row | Part W |

No other test or doc example names a gate. So no existing `expect:` outside §2's flips is expected to move by these gates; the whole-tree comparison of the first build decides.

## 2. Forms of P §2 that have no program on the base, without `const` (measured, the base's own refusals)

| Form | Base text for the same program without `const` |
|---|---|
| `malloc(2 * sizeof(T))` | literal count: M8 (0065 item 1) |
| `malloc(n * sizeof(struct item))` | "a counted allocation of structures (M8, 0065 items 1 and 20)" |
| `calloc(n, ..)` of a non-character type | M8 (0065 item 1) |
| `realloc` | `call_without_contract` |
| `cerastes_owns_block(p, n)` in user code | "the two-argument form is vlibc's own" (0065 item 21 is not built; m8.md 329) |
| a heap structure with a member array of structures | `free` refused: M8 (0064 item 15, question 348) |
| `free(p)` of a `CERASTES_OWNING_N(2)` parameter (int or struct) | `invalid-free` |
| a contract type with a counted `owning` parameter over structures | `unsupported_type` at the typedef's line |
| a `pure` application over a range of structures | `pure_function` (0062): M8 |

So on the base **no heap array of structures exists for any element type**: §2 row E's "In C a view of several from malloc, calloc, realloc, with owns_block(p, n) and free", §3 "The heap (C)", "the counted view (C only)" as a net to open, and 1552's way out `cerastes_owns_block(p, n)` name forms that are not built. The counted-view gate (50524) stands before the older refusals, so lifting it opens nothing. A rule or scope text change: the orchestrator's.

## 3. 1558: quantifiers (measured on the drafts without `const`, both modes)
Accepted without `const`: `cerastes_forall(f, p, n)` with `f` reading `p[i].m` in `requires`/`ensures` over a parameter's range, a `check`, a loop invariant over a parameter's range, a `check` over a local array and over a global array, a contract over a global array (`drafts/const_mem_arr_forall.c`, verified; `_forall_wrong.c`, `precondition`). Refused without `const`: a `pure` application over such a range. 0082's `forall_member_*` are over member arrays of scalars; their `const` forms are already covered by `const_mem_forall*`.

## 4. The contract of 1552 (drafts)
`const_mem_arr_reject_bodyless.c` (four forms, both modes), `_bodyless_owning.c` (C), `_reject_contract_type.c` (four forms), `_bodyless_ensures.c` (the atom licenses no read). The counted-`owning` form as a contract type cannot be written on the base at all (dropped). Ways out: `const_mem_arr_unchecked_ways_out.c` (`reads_range` without a body, `owns_range` with one), `const_mem_arr_body_owning.c` (a body that writes `count`; verified without `const`). No `owns_block(p, n)` draft (not built). Without `const` each of the reject drafts is accepted, so the refusal is the only reason. Expected: `rejected cerastes-unsupported_annotation` at each atom's line.

## 5. Twins and why each row (`drafts/`, generator `test-mutator/mkdrafts.py`)
- `*_store` (local, noinit, global, static, member, member_param, member_pointee, range, element, loop, ptr_member, ptr_member_global, loop_owns_local_store): `permission` at the store: the leaf is at the half. Without `const` each verifies (measured), so the store row is the only one.
- `local_keep`: `lifetime` at `return`: the exit states the half of every `id`. `global_owns_keep`, `range_keep`: `permission` at the closing brace (the `ensures` cannot be given back). `heap` twins: dropped (no heap array).
- `local_wrong`, `whole_keep`, `loop_call_forgets`, `loop_owns_forgets`: `check` (wrong or forgotten value). `range_wrong`: `postcondition` at the closing brace. `forall_wrong`: `precondition` at the call.
- `*_vacuity` (local, global, loop, loop_owns): `check` at `check(false)`.
- `range_meet`: `permission` at the call (the mutable leaf twice).
- `loop_owns_no_half`: `permission` at the invariant; `loop_owns_back_edge`: `permission` at the loop body's closing brace.
- `ptr_member_computed`: `unsupported_expression`. **It does not isolate `has_new_pointer_cells`:** record 0084 C1 (a) already refuses a computed null or address in a member of a non-`const` array (measured). edg-backend or il-analyst should say whether question 2018's silent site is still reachable.

## 6. Part W
`loop_owns_walk` (dropped from the drafts): **without `const`** the base fails an internal check ("cerastes bug: ... an automatic permission invariant of this loop (decision 0038 item 3) might not hold", exit 3) for a pointer that walks a local array of structures under a written `owns(*c)`. By P §4's T-W rule the walking pointer is not Part W's; the internal error itself is a base finding (program `test-mutator/probe/walk_base.c`).
`loop_owns_local2/param2/array`: the `check`/`ensures` on `id` or `tag` rests on §3's "the value: kept" (without `const` they fail, as expected).

## 7. Not in the drafts
`later/const_mem_caller_share_gap.c`, `_return_row_gap.c` (not array forms: copy as they are); `later/count/e2.c` waits for the lint.
