# il-analyst-L, report 1 (Step 0, table T-R)

**Outcome.** P section 3's Viper texts for global, member and local arrays of structures with a `const` member, and for `owns_range`/`reads_range`/element atoms, hold in Silicon:
right texts verify, wrong twins (store into a `const` leaf, one site left at `write`, short or missing freeze, `assert false`) fail at their own row. No wrong C program
verified. One wrong TEXT verifies, as section 3 "nets" says: `program_start` left at `write` (`hand-r/r1_w_psWrite_mainstore.vpr`); only the lint can catch it.
Table, seconds and failing rows: `S/t-r.md`; texts `S/hand-r/` (`build_all.py`, `mk.py`, `vrun.sh`, `collect.py`). 39 Silicon runs on texts of `S/frozen/base`'s Viper, 2 at a time.

**Does not hold as written (amend before R6):**
1. No heap form exists today for ANY element type: a counted allocation of structures is M8 (`encode.cpp` 50320; the const net at 50519 is dead code behind it), and a heap
   structure with a member array of structures is M8 (decision 0064 item 15). `const_mem_reject_array_heap.c` cannot flip: five flips, not six. Drop section 3 "The heap (C)".
2. Element and range atoms over a global array are refused for every element type; over a global only `owns(g)`/`reads(g)`.
3. A loop keeps `a[k].id` only with a NEW kept-value row for the `const` leaf (today's rows lose it); it must be left out when a call takes the half and does not restate.
   Both hold as hand texts. `ArrayPlace` and `RangePlace` need an `unsaid` (and `RangePlace` the flag).
1556 holds: nothing to state for the all-`const` pair; `two(x, x)` is rejected by the existing overlap row, the callee and disjoint callers verify.

**Sites section 1 leaves out** (all from one trap: `ArrLeaf::is_const` is the outer flag only): `freeze_rows` 6635/6653 (silent), `program_start` 2517 (silent), `scope_exit` 7187,
`atom` 15641, `call_atoms` 23143, `atom_returns` 29756, `range_places` 31972, the loop's `unsaid` 33121, `unsaid_const_fields` 13813. Details in `S/t-r.md`.

**Head proposal for the lint-owner:** `S/t-r.md`, last section. No text with a `const` leaf's half was found in a file without one of those heads.

**Not run:** `reads_range` in a loop; the heap; a range place in a loop with a call that takes the half; no prototype of the lowering; no edit of W's `src/`.
Counsel calls: none.
