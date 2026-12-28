# il-analyst-v, report 1 (all three parts, 2026-12-28 16:4xZ)
Outcome: parts 1-3 stand. Files: `$S/il-evidence.md` (E1-E6), `$S/t-m.md` section "check.cpp, vir.cpp and encode.cpp" (copy
`$S/il-analyst-v/t-m-mine.md`), `$S/interface-notes.md`; probes and printers `$S/il-analyst-v/`. No source edited, no build, no counsel call,
no Silicon run (no-Silicon hook only, through memrun).
Headlines [R]:
1. Lifting the `struct_info` refusal alone is silently wrong at: the local freeze decision, the by-value parameter copy, `frozen_rules` (no default
   deny), `has_new_pointer_cells` (folded pointer constants), C++ heap views; compound-literal objects [I].
2. Two gates read one array level only; every member `const` test must be `f_get_type_qualifiers(.., FALSE)`.
3. C++: a `const` member deletes the implicit copy assignment, so `class_implicit_` refuses it after the member rules: a second gate to open.
4. No value of a `const` member of a non-`const` object is folded; no new `kept_constant` reader.
5. VIR proposal: `StructMember::is_const`, derived leaf flag, `Var::frozen` widened to "has a freeze" plus `frozen_members` (a forgotten reader
   over-freezes: fail closed), no new statement or kind.
Decisions wanted (defaults in interface-notes "OPEN"): refuse C++ heap; refuse list/tree nodes with a `const` member (M8) in the first commit;
accept that `owns(*p) && owns(*q)` over an all-`const` struct no longer says p != q; refuse arrays of structures with `const` leaves outside
whole-`const` arrays unless lowering says free; refuse `&(T){..}` objects and `const` beside `owning` (M8); who holds the other half of a C heap
block (il-analyst-l).
