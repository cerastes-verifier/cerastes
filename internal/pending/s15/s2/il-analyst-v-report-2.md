# il-analyst-v, report 2: Part G1 in `check.cpp`

**Outcome: done, in the tree, not committed.** Files: `src/vir/check.cpp`, the comment of `Global::read_only` in `src/vir/vir.h`. `vir.cpp` unchanged. `check.cpp` is clang-format clean.

## What check_program accepts now (positive identification) [R diff]
- **K1** (`ro_k1_scalar`): a read-only global whose type is bool or an integer type (enumerations and function pointers included), `init_kind == Value`, no `target`/`leaves`/`elems`, `rest == Zero`, no marker, `value` valid for the type (not range-checked for a function pointer, as for tables). A structure: "is a structure: a read-only structure is not accepted yet (record 0078 item 5)". A data pointer: refused. A null `init` with a value other than 0 is `global_value`'s / `fn_initial`'s refusal.
- **K2** (`ro_bare_ok`): the bare `GlobalAddr` of a scalar under a `Deref`, as a call argument, as the value of a non-cell non-ghost pointer local, and as an operand of `==`/`!=` against `Null` outside `requires`/`ensures` (new `RoAllow::NullCmp`, new `Binary` case).
- **The traps closed:** `ElemAddr` over a read-only global and the string `Root` now need `is_array()`; `ro_owns_param` reads the subject through `MemberAddr`/`ElemAddr` to the formal.
- **Arrays:** same conditions and the same K2 text byte for byte [I from the diff: each new branch is false for an array]; every older rejection case still passes [R self-test run below]. The new K2 text (with "or a null test", record 0078 item 4) is used only for a block that is no array.

## The K5 peel and the base's programs
- No test can change: a callee that receives an array block's address has a parameter pointing to an integer or a function pointer, so no `MemberAddr` over it exists; element atoms are range atoms over the bare formal (`tests/memory/ptr_spec_elem_atom_get_set.c`, header). [I]
- A scan of `tests/`, `examples/` and the code blocks of `doc/` found no program with an owning atom over `x[`, `x->`, `x.`, `*(` or `&` beside a `const` array of static storage (`il-analyst-v/k5scan.py`, `k5scan2.py`, `k5doc.py`). [R] Nothing held back. The regeneration and refusal comparison over the base is edg-backend's: **not run by me**.

## Checks [R]
- `cmake --build` under the lock: rc 0. One earlier build failed with a clang crash on `lower.cpp` ("IO failure on output stream: Bad address", exit 135; disk 15% used, 45 GB free memory); the retry passed. Cause unknown.
- Private self-test with my cases: 5515 lowering cases written, 1743 rejection cases checked, 0 problems.
- Silicon, one run at a time through `memrun`: 18 `rosg1_*` files, all as expected (6 verified; 12 with one error each at the expected line). It ran with il-analyst-L's `lower.cpp` of that moment (uncommitted).
- Not run: `run_tests.py`, the lint, the tests `const_stat_*`.

## For others
- il-analyst-L: the case texts are in `il-analyst-v/selftest-g1.md`.
- No counsel call. No decision needed. No process of mine is left running.
