# test-mutator-c: pre-registration (2026-12-22 05:27 UTC, before any verifier run of these files)

All under tests/memory/negative/, c23 and c++20, on S/frozen/b1. Group numbers are those of test-mutator-c/groups.py over lane/all.jsonl.

| file | expect | kills (predicted) |
|---|---|---|
| heap_array_loop_cell_invariant_past_end.c | permission @ L21 | G4 (framing assert dropped), G1 (bound of offset_of < len widened) |
| heap_array_loop_cell_invariant_unwritten.c | uninitialized @ L20 | G14 (definedness invariant row dropped) |
| heap_array_loop_cell_invariant_guard_false.c | invariant-entry @ L21 | G10 (framing assert's guard replaced by true) |
| heap_loop_null_root_member_unset.c | permission @ L27 | G6 (back-edge flag row dropped); UNSURE whether the callee's ensures keeps the flag (then this verifies and the file is dropped) |
| heap_loop_null_root_second_leak.c | leak @ L28 | G23 (forperm leak row dropped), G11 G12 G13 (guard true on the back-edge rows of the null root's members) |
(unwritten rewritten before any verifier run: the front end refuses ref_to_uninit on an int* result without owns_block; it now takes a malloc'ed, unwritten block; line 20)

After run 1 (run1.log, 05:30 UTC): guard_false and second_leak as predicted. member_unset VERIFIED (the callee's ensures carries old(d_int) ==> d_int): deleted, no expect line changed.
past_end: the predicted error, plus front-end warning #550-D (r used by the annotation alone): `return r == NULL ? -1 : 0;` added; expect unchanged.
unwritten: uninitialized @ L20 AND invariant-entry @ L20 (two errors, one cause): clause `*r == 0` changed to `*r == *r` (question 160, reason in the header); the header's extra line moves it to L21.

After the first mutation pass (05:33 UTC): unwritten's `*r == *r` has two definedness rows (two reads), each covering the other: clause now `*r <= 2147483647` (expect unchanged, L21). guard_false's framing row mapped to the line below the expected one, so `--rows expected` never mutated it: the two clauses now share one line (expect unchanged, L21). Predictions unchanged.
