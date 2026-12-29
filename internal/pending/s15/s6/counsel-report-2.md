# Counsel call 2 (Opus, 2026-12-29 ~19:35Z): the checkpoint before Commit 10. Verdict: proceed after the changes. No wrong program verifies; nothing for the owner.
## Must change: B1. Rows of the record without a must-fail test in the tree (audit programs exist for all but (e))
| | Row | What the tree has | Program, measured outcome |
|---|---|---|---|
| a | the half under `owns(g)`, `owns(gs)`, `owns(gs.stock)` | `const_mem_arr_global_owns_keep.c` keeps an `id` and a `count` share alike, so it does not isolate the const amount; the three `program_start` twins do not use the atom | S/audit-e/p/e02c.c: `permission` L25, L32, L39 (L46 is depth two) |
| b | Loops: places of an `owns_range` parameter, a local's member array, a pointee | `const_mem_arr_loop_store.c` is a LOCAL array though its `Pins:` line says "the range's place" | S/audit-e/p/l02_loop_stores.c: `permission` L23, L47, L60 |
| c | the jumps; the freeze of an array without an initializer | none | S/audit-ep/p/f11_goto.c, f23_switch_case.c: both refused; the `case` refusal asks `Var::frozen` (encode.cpp near 60479), so it tests the encoder's decision to freeze |
| d | an element with a matrix member, an array of function pointers, an array of structures | only the checker's self-tests | S/audit-ep/p/f31_matrix_member.c, f32_fnptr_array_member.c; S/audit-e/p/n/n04_array_of_shelves.c: refused |
| e | the exit of a MEMBER array (the member arm of `scope_exit`) | `const_mem_arr_local_keep.c` covers an array local only | not measured: `keep(&s.stock[1])` on a structure local; expected `lifetime` at the return |
| f | a local that is `const` as a whole, lent to `owns_range`; a C heap block of one, lent as a range of one | none | S/audit-e/p/w01b_const_whole.c: `permission` L27; S/audit-e/p/hp01_heap_one.c: `check` L35 |
B2: format and header checks on the cut tree; selftest_cases117.inc is only intent-to-add.
## Settled: the flips (four moved pins, _global.c deleted, five and not six); the three self-test inputs of selftest_cases114.inc are a deviation to report, not a question.
## Should fix, all taken: the commit message's "162 programs" (74 Silicon runs, a few without an answer); question 1562 logged; t-w.md's correction restored; the page (heap: a structure that holds one; "keeps its value" unless a call may take it); verifying.adoc:666 for the join; a test for the forall sentence.
Owed before the close: the mutation lane. Owed before 10L: the re-read of lint-owner-4's diff. If (e) is no error at the exit: call counsel again.
