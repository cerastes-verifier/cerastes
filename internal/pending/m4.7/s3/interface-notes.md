# Interface notes, M4.7 session 3

## il-analyst -> lint-owner (2026-12-22): the type-clause mark is emitted
`low::LClause::type_clause` -> `emit.cpp` appends ` // cerastes:type-clause` to the `requires`/`ensures` line. Set in `lower.cpp` for every
part of a clause the typedef writes (`vir::type_clauses`: `check_program`'s own split, less `fp != NULL`, the `static` atoms and
their companions), on `fnptr_call_<k>` and `fnptr_ext_<k>`; never on `__wf` methods. Plain types' Viper is unchanged; no line moves.
Built in `$W/build` (cerastes and cerastes-vir-selftest); emitted self-test text: `$S/il-analyst/selftest-b/` (e.g. fnptr_int.vpr
lines 9, 11, 17, 20). **Re-emit your four fixtures.** Question 737 is in the same build: the dispatcher's outputs are covered by
handed-out locals only (cases `fnptr_ct_static_apart`, `fnptr_ct_static_handed`).
