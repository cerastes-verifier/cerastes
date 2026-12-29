# il-analyst-V, report 2 (S15 session 6, Part E's checker)

**Outcome.** check_program accepts the record's array forms and refuses (internal) the rest. Edited: `src/vir/check.cpp` only (155 lines added, 21 removed; format.sh clean for this file);
`vir.cpp`/`vir.h` need no change. No Silicon run.

## What it does now (record 0078 item 10, "Clarified in session 6")
- One element test, `const_element_supported` (= `frozen_element_problem` of a structure: every leaf, `const` or not, a cell or a one-dimensional array of cells), and over a type
  `const_element_arrays_accepted` (every array of structures with a `const` leaf: one dimension, under no `const` member, element passing).
- `global_rule`, `frozen_rules` (a members-frozen local may be such an array, or a structure holding one), `frozen_type_problem` (arrays under `members_only`; a member array of structures is judged by
  its ELEMENTS' `const` leaves, the leaf flag alone would skip it).
- `const_atom_rule`: range/element atoms, the global's whole-array atom, `owns`/`reads` of a member array or a holder accepted where the element passes. Still refused: counted `owns_block` (1560),
  `owns_block` of a holder, every such atom in a loop clause.
- 1552 (`owns_const_element`, ahead of `const_restated_rule`): requires atoms only; `OwnsRange` with `has_const_leaf(pointee)`, or `Owns` with `has_const_element_array(pointee)`.
  Compared with edg-backend's `reject_unchecked_const_element_owns` (encode.cpp ~16850): same answer on every reachable form (they differ only under a `const` member holding such an array, refused earlier by both).
- `const_member_rules`: a `const` member that is, or holds, an array of structures is refused (O1).
- O2: quantifiers unchanged (T-F: accepted as without `const`; member arrays of structures were refused already). New refusal: a named mutable global array, or members-frozen local array, of
  structures with a `const` leaf as the argument of an application.

## Needed from il-analyst-L (not reachable by name; please forward)
`src/viper/selftest_cases114.inc` and `117` are not mine, and **without this the self-test fails 3 cases**: `const_mem_rej_array_of_structs`, `const_mem_rej_range`, `const_mem_rej_array_member_atom`
asked for refusals of forms the amended record now accepts.
1. `S/il-analyst-V/selftest-114.patch`: adds `cm_cube` (an element with a matrix member, still refused) and uses it in those three cases; names and expected texts unchanged.
2. `S/il-analyst-V/selftest_cases117.inc`: six new cases `const_arr_rej_*`; needs `#include` after 116 and `define_const_arr_rejections();` after `define_const_mem_cases();` in `selftest.cpp`.
Whoever owns 114 should say yes to (1): it changes what three cases feed the checker (orchestrator's call).

## Run
- Private copy of the self-test with both applied, against the tree's libraries: `6201 lowering cases written, 2011 rejection cases checked, 0 problems`; lowering output identical to `S/base/st` (`diff -rq`: 0 lines).
- Accept probes (temporary cases, removed): check_program accepts a local array, a structure with a member array, a mutable global array, its whole-array `owns`, `owns_range`/`reads_range` with a body,
  `reads_range`/`reads` of a member array without one, `owns` of a member array or holder with a body; refuses `owns_range`, holder `owns`, member-array `owns` without a body (the 1552 text).
- Build of `cerastes cerastes-fe cerastes-vir-selftest` rc=0 (with the others' live edits).

## Not checked, open
- Not run: the accept probes for a mutable global STRUCTURE holding an array (the harness program lacked its initial values) and a parameter's copy (same code path as a local structure); the new
  application refusal has no self-test case; no `.c` test and no lowering of an accepted form (lower.cpp's).
- 1561 (`cerastes_owning(n)`) is the encoder's refusal alone: `vir::Param` has no owning or count field, so its implicit atom looks like a written `owns_range`.
- Counsel calls: none.
