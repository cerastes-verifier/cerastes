# il-analyst-v, report 1 (2026-12-27 ~14:20Z): the VIR of Part A's shapes

**Outcome: `interface-notes.md` is written** (fields per shape, the place grammar and positions, contract restrictions with their sites, frozen locals, traps, two questions). No source file changed yet. No counsel call, 0 verifier runs (VIR dumps only, `silicon_timeout`).

Points others need [R]:
- No new VIR kind, field or walker; `vir.cpp` unchanged; holders unchanged.
- The mutable reader emits "decay then index" `ElemAddr(ElemAddr(A,0),e)` for element and member arrays and rows; the read-only structure reader emits `ElemAddr(A,e)`. K2 will accept both (notes section 2).
- Matrix member copies are cell-by-cell `Deref`s, not `ArrayCopy`; 1D array members copy by `ArrayCopy`.
- `frozen_type` (check.cpp:5711) refuses arrays of structures and of rows today; I widen it. The encoder must keep refusing a `const` cube local and an element with a matrix member.

**Questions for the orchestrator** (scope; fail closed either way):
- **Q1.** `const struct { bool f[2]; } T[3]`: may an element structure of a `const` array have a `bool`/enum/pointer array member? Record 0078 item 7: "of structures (item 5's leaves per element)"; item 5 lists integer and character arrays only, item 7 adds "each also as a member of a `const` structure". Recommendation: accept (one leaf rule, the mutable element rule).
- **Q2.** Function-pointer cells in matrices and structure elements (survey pins `fnptr_const_tab_reject_{matrix,struct}.c`): K1 accepts them wherever a scalar cell stands; building them is edg-backend's and the flip is the table T-F's.
