# test-mutator, phase 1b: two more pairs (the advisor's finding 7; invariant 2)

The record is filed (HEAD: record 0065 item 19, "Amended by S11"). Two code changes of Part A have an outcome no
pre-registered test covers. Add, pre-registered before any run and with the "before" column on the frozen base, both modes:
1. **The owner's flag clause** (`flag_follows`): `tests/memory/heap_array_loop_owner_handoff_read.c`
   (`tests/memory/owning_loop_handoff_read.c` plus an unrelated function that allocates an `int` array; the il-analyst's
   probe `$S/il-analyst/p/handoff_unit.c`; positive with `native-ok`; on the base: `uninitialized`), and
   `tests/memory/negative/heap_array_loop_owner_handoff_read_uninit.c` (its twin from
   `tests/memory/negative/owning_loop_handoff_read_uninit.c` plus the same function). These names are in the record.
2. **A written `owns_block` site beside a cell place** (line kind 5): a positive
   `tests/memory/heap_array_loop_cell_written_site.c` (a loop whose invariant writes `cerastes_owns_block(q)` for one pointer
   while it writes through `r = &s->b` of another structure, in a unit that allocates an `int` array;
   `$S/il-analyst/p/written*` is a start) and a false-check twin `negative/heap_array_loop_cell_written_site_wrong.c`.
   If no correct program of this shape verifies even without the array, say so and pin what does.
Same rules as phase 1 (share 1 verifier run; you are the one `run_tests.py` runner). Append to `prereg.md`; report
`$S/test-mutator-report-2.md`. Phase 1's probe with the array taken away is allowed for these four files.
**Settled:** the Part U tool keeps the `native-ok` line (accepted as a deviation).
