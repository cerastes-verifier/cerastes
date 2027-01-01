# A1 state (security evaluator, S10 session 1): closed at the hand-back

## Done
- Read: briefing, evaluator-common, dossier common + A1, bench README; record 0028 (items 1-14), 0088 item 1, 0037 item 12,
  0065 items 2, 5, 6, 17, 18; lower.cpp: deref, address_or_null, ptr_use, one_past_end, ptr_diff, ptr_order, c_order,
  member_addr, elem_addr, struct_ptr_uses, the two liveness disjuncts, cells_of/opens_scope, scope_exit, array_scope_exit,
  leave_to/label_depths, register_access (21415-21527), the atoms of a call's record (26640-26745); encode.cpp
  pointer_conversion, allocation_view (head), report_goto_problems.
- 36 hypotheses in ledger.md: 1 refuted (F-A1-01), 31 held, 1 known class, 1 held by a refusal, 2 not reached.
- Finding: findings/F-A1-01.{c,twin.c,global.c,claim.md,cause.md}.

## What I learned about the code
- Liveness is a permission (`lvloc(block_of(p)).lv`); every scope exit and `free` asserts and exhales cell, flag and lv. An ended
  object is unreachable through any alias unless a row is skipped by shape. Every shape I tried draws its row.
- Sequencing: reads are snapshots in temporaries once the full expression has an effect; pairs come from `accs_`
  (`register_access`). A CALL's record holds cell atoms (owns/reads, also through a load) and an `lv` atom ONLY for a
  consuming block site. A callee's liveness SHARE has no atom: the caller's `ptr_use` of a pointer ARGUMENT stands in for it.
  That is the hole of F-A1-01 (a `live` of a loaded or global pointer).
- Orderings (0088): `c_order` read and found as the record says; c23 decides members' order, c++20 refuses it.
- The bench: validate a sweep template with one variant first (`(void)arr;`, `<stddef.h>` beside `<stdlib.h>` in c++20, constant
  `malloc` counts, constant out-of-range subscripts (EDG #175) all refuse); one `main` with many aggregates runs past 120 s.

## Next (for a successor)
- Widen F-A1-01's class: other atoms that give liveness without a cell of the freed block (`cerastes_string`, a range atom of
  count 0, `live` inside a predicate body or a kept walk, a function-pointer type's contract), and a liveness share held by a
  callee while another callee ENDS A SCOPE-less object (only `free`/`owns_block` can end an object inside an expression).
- H08 as a sweep (one-past equality over rows of a matrix, heap members, arrays of structures) and H11.
- Not started: 0041 items 7-9, 12 (what a callee keeps of a global it does not name), 0042 markers, 0045 beyond the forms in
  sweeps 3 to 5, conversions (`const` at depth 2), `--strict-init`/`--strict-owner`, anything with loops' invariants over
  pointers beyond H04, H14, H17, H31, H34.
