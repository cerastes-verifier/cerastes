# il-analyst-v, report 2 (2026-12-27 ~14:35Z): Part A in check.cpp

**Outcome: done, in the tree, not committed.** Files: `src/vir/check.cpp`, the comment of `Global::read_only` in `src/vir/vir.h` (`vir.cpp` unchanged), and the 14 self-test cases you gave me in `selftest_cases69.inc` (5), `105.inc` (4), `106.inc` (5). Format applied. No counsel call. 0 verifier runs (all checks are no-Silicon).

## What check_program accepts now (positive identification) [R: the diff]
- **K1**: a read-only array of cells (bool, integer, enumeration, function pointer, data pointer), of rows of cells, or of element structures (scalar leaves, function pointers included, and 1D arrays of scalars without function pointers); a structure's array member may be any of the three, none with function pointers. Types are checked BEFORE values (an array of zeros lists no element). Refused with texts of their own: three or more dimensions, a matrix / structure array / function-pointer array inside an element. Values: known, in range, a pointer null or an address (K12, unchanged, refuses a read-only target at every depth). The array message's tail is now "... not a one-dimensional array of scalars, rows or structures with known values (record 0075 item 11, record 0078 item 7)".
- **K2** (new `ro_place`): a place is the block's `GlobalAddr`, a `MemberAddr` of a structure place, `ElemAddr(A, e)` (Subscript/Add) where A points to an array, or `ElemAddr(ElemAddr(A,0),e)`. Positions by POINTEE TYPE: `Deref` of a bool/integer/pointer only; any place as a call argument or a pointer local's value (not a bare array `GlobalAddr`); null test only of a bare scalar/structure or a member chain over it (never an element); `ArrayCopy` source only a member place of a 1D scalar array; string root only a bare 1D 8-bit character array (tightened).
- **frozen_type_problem** (was `frozen_type`): scalar; array of scalars, rows or element structures; structure of scalars and such arrays. Refused: cube, element with a matrix member (texts of their own); function-pointer array in an element structure or as a matrix member of a structure; `owning`/`ref_to_uninit`.
- K3, K4, K5, K6 to K10, K12, holders: unchanged. The initializer walk of `read_only_rules` is now recursive.
- **main's new vir.cpp/vir.h** (M4.5e3: `bound_read`, `bound_index_form`): they read `ForallArg` chains only; nothing reads a global or a frozen local [R diff 1d95a36f9e..fceea164a0].

## Checks [R]
- `cmake --build` under the lock after my edits: rc 0 (before edg-backend's and il-analyst-L's edits of encode.cpp and lower.cpp).
- Old rules against new, same libraries, no-Silicon hook, 1,016 test files that declare `const` objects: **0 differ** in diagnostics or Viper.
- VIR self-test (private binary): lowering outputs byte-identical to the old rules'; the only failure left is `cof_raw_matrix_member` (lowering says "an array of arrays (c: int[2][2][2]) reached a walk of a structure's leaves that has no rows for it"; wanted "which holds an array of structures or of arrays, reached lowering"): **il-analyst-L's guard**.
- Draft cases for 107 (`il-analyst-v/rosa_draft.inc`, table in `il-analyst-v/selftest.md`): every refusal prints its listed text, the 9 accepted programs are accepted by check_program; their lowering is not run.
- Not run: `run_tests.py`, the lint, any Silicon.

## The 14 re-pointed cases (owner, with question 1532): name, expected text old -> new, program
69 (text unchanged: "a read-only block that is not a one-dimensional array"; each was the bare type, now the type with ONE listed element that is Unknown): `rorej_k1_bool`, `_enum`, `_pointer_elem`, `_struct_elem` (leaf `x` Unknown), `_row` (cell 0 Unknown).
106 (member of a structure; was no listed value, now one Unknown):
- `rosg2rej_k1_matrix`: "is a matrix or an array of rows" -> "has a cell 0 without a known value"
- `rosg2rej_k1_array_of_struct`: "is an array of structures" -> "has a member 'x' which has no known value"
- `rosg2rej_k1_array_of_bool`: "is an array of `bool`" -> "has an element 0 without a known value"
- `rosg2rej_k1_array_of_enum`: "is an array of enumerations" -> "has an element 0 without a known value"
- `rosg2rej_k1_array_of_pointers`: "is an array of pointers" -> "has an element 0 without a known value"
- (`rosg2rej_k1_array_of_fn` untouched.)
105:
- `cof_rej_array_of_structures`: "has a type whose const share is not given up" -> "is an array of structures with a matrix member"; element `{int x}` -> `{int m[2][2]}`
- `cof_rej_matrix_member`: same old text -> "is an array of three or more dimensions"; `{int m[2][2]}` -> `{int c[2][2][2]}`
- `cof_raw_array_of_structures`: text unchanged ("an array of structures or of arrays, reached lowering"); element `{int x}` -> `{int m[2][2]}`
- `cof_raw_matrix_member`: text unchanged ("which holds an array of structures or of arrays, reached lowering"); `{int m[2][2]}` -> `{int c[2][2][2]}`; fails until lower.cpp's guard fires for it

## For others
- edg-backend: `ArrayCopy` also needs both addresses to be array members (older rule); an initializer of a frozen array must not make a temporary pointer to `v` between the declaration and the freeze (`frozen_rules`).
- il-analyst-L: `il-analyst-v/selftest.md`; keep the two lower.cpp guards above.
