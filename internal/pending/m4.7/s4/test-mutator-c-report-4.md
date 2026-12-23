# test-mutator-c report 4 (M4.7 s4): the grant rule's set

**Outcome.** `$S/part-d-tests/grants/tests/memory/`: 7 positives, 19 negatives (12 `rejected`, 7 `error`). **All pass first run: 84 passed, 0 failed** [R: `test-mutator-c/g-run1.log`, `frozen/g1`, C23 and C++20, native-ok, 2 workers, 74 s]. Nothing written in the tree.

## STOP: y3 is NOT refused on frozen/g1
[R] `audit-p/t/y3_f1_ext_reaches_k.c` **encodes** on `frozen/g1` (C23 and C++20; sha256 `63e0c1681a1d4f47`, the README's). It was refused on `frozen/c2` for another reason (the node fence) and encodes on `p1` too.
[I] By G1 that is right: `walker_t` is a plain type, so it gives nothing of the list, and an implementer here is caught by the ordinary marked edges; a foreign walker over its own list is record 0076's "given earlier and kept" limit. So I wrote **no refusal pin**.
Held for you, outside `tests/`: `grants/held/fnptr_grant_list_walker.c`, y3's shape made verifiable (the walker from a declared-only function): `verified` [R, C23]. Land it as a positive (it needs an `error` twin) if acceptance is intended; if y3 must be refused, the rule or the build is not what report 3 describes.

## Also true of the list holder
[R] `void fire(struct stack *s);` without a contract is **accepted** on g1, so my `pred/` pin `fnptr_node_reject_recursion_bodiless.c` flips with this commit (the only one of the 30 pred rejection runs that changes: 28 pass, its 2 fail). Delete it in the grants commit; `fnptr_grant_list_holder.c` is its accepting form.
[R] No road grants a list node's cell to a function without a body or to a function type: atoms (0071 item 4), an `owning` parameter (0071 item 3), a by-value holder (0071 item 3) are each refused by older rules. A user predicate's structure is still granted (`pred/fnptr_pred_reject_recursion_bodiless.c` stays refused).

## Flips and their homes
| existing test | verdict now | replacement |
|---|---|---|
| `negative/fnptr_fence_sibling_operation.c` | verified | `fnptr_grant_sibling.c` (delete the old) |
| `negative/fnptr_cell_reject_recursion_bodiless_nested.c` | verified (report 3) | `fnptr_grant_not_followed.c` (what now verifies) and `negative/fnptr_grant_reject_through_load.c` (what stays refused) |

Both old files are `rejected` twins, so no positive loses an `error` twin.

## The set
- Positives, each with an `error` twin: sibling operation; plain type over a late structure (`p06`); `file` `read` calling `f->sops->size(f)`; no contract; `cerastes_live` only and an unrelated atom; not followed; list holder.
- Refusal pins, one per road: `owning` member, `owning` parameter, `K **` under `reads`, a global the contract names, a place through a load, a guarded atom, a by-value parameter, a second type's `requires`, its result's `ensures`; also an atom on the member, nested by value, `owns_block`.
- No pin for `ref_to_uninit`: without an `owns` atom an older rule refuses it, with one it is the `owns` road. None for `owns_range`/`reads_range`: a range over a structure that holds a K is Part R [I, from record 0076 item 9; not probed].

Generator: `test-mutator-c/gen_grants.py`; runner `run-g.py`, `env-g.sh`. No process of mine is left.
