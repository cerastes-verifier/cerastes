# Part A: pre-registration (test-mutator, S11 session 1)

Written 2026-12-21 22:23 UTC, before any verifier run of these files. Every test runs in c23 and c++20.
Oracle prediction for every file (the same program without the trailing array function `g`, same line numbers; F1: `g` emptied in place): the outcome equals the expect column (a twin's one error at its line), because Part A gives the unit-with-array the place a unit without it has.

| file | expect (predicted after Part A) | row expected to fail / why it verifies | predicted on the frozen base | UNSURE | before: frozen base, unit WITH the array | oracle: without the array (c23) |
|---|---|---|---|---|---|---|
| `tests/memory/heap_array_loop_cell_member_param.c` | verified, native-ok | cell place for x (param block member, no token at loc(block_of(x),-1)) carries the write | permission at the store in the loop (spike s08) | none | both modes: permission @ L23 | as expected |
| `tests/memory/negative/heap_array_loop_cell_member_param_vacuity.c` | check @ L26 | the added CERASTES_CHECK(i < n): after the loop i == n | permission at the store, perhaps with the check | none | both modes: permission @ L23 | as expected |
| `tests/memory/heap_array_loop_cell_nested_member.c` | verified, native-ok | cell place for r = &s->in.b; s->in.a and s->z are in no place, framed across the loop | permission at the store (spike s14) | none | both modes: permission @ L29 | as expected |
| `tests/memory/negative/heap_array_loop_cell_nested_member_wrong.c` | check @ L32 | s->z is 3, the check says 4 | permission at the store, perhaps with the check | none | both modes: permission @ L29 | as expected |
| `tests/memory/negative/heap_array_loop_cell_freed_before.c` | permission @ L30 | after free(s) the function holds nothing of the block: the cell place is on with kv = kd = none, the store permission row fails | permission at the store (the same: no evidence for the row by itself) | the category: `lifetime` if a liveness row of the member pointer precedes the permission row | both modes: as expected (PASS) | as expected |
| `tests/memory/negative/heap_array_loop_cell_never_freed.c` | leak @ L34 | no free: the function returns holding the struct block | permission at the store, and perhaps leak | none | both modes: permission @ L29 | as expected |
| `tests/memory/heap_array_loop_cell_array_member.c` | verified, native-ok | cell place for r = &s->a[1]; s->a[0], s->k framed | permission at the store (spike s16) | none | both modes: permission @ L28 | as expected |
| `tests/memory/negative/heap_array_loop_cell_array_member_wrong.c` | check @ L31 | s->a[0] is 5, the check says 6 | permission at the store, perhaps with the check | none | both modes: permission @ L28 | as expected |
| `tests/memory/heap_array_loop_cell_callee.c` | verified, native-ok | cell place for r = get() (a callee cell, no token); invariant *r == 9 framed by it | permission in the loop (invariant clause read and/or store; the unit HAS a heap call through g) | none | both modes: permission @ L25 | as expected |
| `tests/memory/negative/heap_array_loop_cell_callee_wrong.c` | check @ L28 | *r is 9, the check says 8 | permission in the loop, perhaps with the check | none | both modes: permission @ L25 | as expected |
| `tests/memory/negative/heap_array_loop_cell_callee_twice.c` | permission @ L30 | the first put(r) gave the cell back; the second call lacks permission | permission in the loop as well as at the second put | the category (`permission`, not `precondition`) | both modes: permission @ L25 | as expected |
| `tests/memory/heap_char_loop_cell_member.c` | verified, native-ok | cell place for the char member beside the char buffer (array-allocated char) | permission at the store (spike s06) | none | both modes: permission @ L27 | as expected |
| `tests/memory/negative/heap_char_loop_cell_member_wrong.c` | check @ L30 | s->k is 5, the check says 4 | permission at the store, perhaps with the check | none | both modes: permission @ L27 | as expected |
| `tests/memory/heap_array_loop_cell_array_and_member.c` | verified, native-ok | p: range place (token held); r: cell place (no token); apart conjunct 4 | permission at *r (store or invariant), not at p[i] (spike s18) | whether *r == 9 in the invariant survives the p[i] store (the array and the member block differ: it should) | both modes: permission @ L33 | as expected |
| `tests/memory/negative/heap_array_loop_cell_array_and_member_wrong.c` | check @ L37 | s->a is 1, the check says 2 | permission for r, perhaps with the check | none | both modes: permission @ L33 | as expected |
| `tests/memory/negative/heap_array_loop_cell_array_and_member_past_end.c` | out-of-bounds @ L34 | at i == n - 1 the store is p[n]: the bound row of the store | out-of-bounds plus permission for r (base fails r first) | whether a permission error stands beside out-of-bounds (heap_array_index_n: it did not) | both modes: permission @ L33 | as expected |
| `tests/memory/heap_array_loop_cell_either.c` | verified, native-ok | r = p (token held: range place) or &s->b (none: cell place) | permission at the store (spike s19) | none | both modes: permission @ L36 | not run (inherent array) |
| `tests/memory/negative/heap_array_loop_cell_either_old.c` | check @ L39 | the loop wrote 9 (n >= 2): *r == 1 is not provable | permission at the store, perhaps with the check | none | both modes: permission @ L36 | not run (inherent array) |
| `tests/memory/heap_array_loop_cell_invariant_read.c` | verified, native-ok | user invariant reads *r through the cell place; value carried across iterations | permission (invariant clause and/or store) | the unit-without-array form verifies (a user invariant reading a written member cell) | both modes: permission @ L28 | as expected |
| `tests/memory/negative/heap_array_loop_cell_invariant_read_wrong.c` | check @ L31 | *r is n - 1, the check says n | permission, perhaps with the check | none | both modes: permission @ L28 | as expected |
| `tests/memory/heap_array_loop_cell_unwritten.c` | verified, native-ok | the loop only reads *r; the invariant *r == 4 carries the value; s->a framed | permission (invariant clause and/or read) | the unit-without-array form verifies | both modes: permission @ L26 | as expected |
| `tests/memory/negative/heap_array_loop_cell_unwritten_wrong.c` | check @ L33 | *r is 4, the check says 5 | permission, perhaps with the check | none | both modes: permission @ L26 | as expected |
| `tests/memory/heap_array_loop_cell_interior.c` | verified, native-ok | r = &p[1]: the range place carries it (token held); the cell place is off | verified (not of the class: the range place already works) | none | both modes: as expected (PASS) | not run (inherent array) |
| `tests/memory/negative/heap_array_loop_cell_interior_wrong.c` | check @ L29 | *r is 9, the check says 8 | check (the same: not of the class) | none | both modes: as expected (PASS) | not run (inherent array) |
| `build/s11/s1/test-mutator/f1/heap_array_loop_struct_member_ptr_unit.c` | verified, native-ok (F1, pre-approved flip) | r = &s->b takes the cell place | permission at L-store (today's pin) | none | both modes: permission @ L35 | as expected |
| `build/s11/s1/test-mutator/f1/negative/heap_array_loop_struct_member_ptr_unit_false_check.c` | check @ L38 | s->a is 1, the check says 2 | permission at the store, perhaps with the check | none | both modes: permission @ L35 | as expected |
| `build/s11/s1/test-mutator/f1/negative/heap_array_loop_struct_member_ptr_unit_old_value.c` | check @ L38 | the loop wrote 9 into s->b: s->b == 1 is false (old value) | permission at the store, perhaps with the check | none | both modes: permission @ L35 | as expected |


Columns "before" and "oracle" added after the runs (logs: before-pos.log, before-neg.log, oracle.log). No `expect:` line was changed after a run.

## Phase 1b (briefings/test-mutator-2.md), written 2026-12-21 22:51 UTC, before any run of these files

| file | expect (predicted after Part A) | row expected to fail / why it verifies | predicted on the frozen base | predicted without the array (oracle) | UNSURE |
|---|---|---|---|---|---|
| `tests/memory/heap_array_loop_owner_handoff_read.c` | verified, native-ok | the owners' flag clause reaches the cell place of `w` (the early return of `flag_follows` goes) | `uninitialized` at the read (the il-analyst's probe) | verified (the existing test) | none |
| `tests/memory/negative/heap_array_loop_owner_handoff_read_uninit.c` | uninitialized @ L23 | the flag was not set at entry, so the clause gives nothing | the same error at L23 (no evidence for the new lines by itself: it guards against a clause that ignores the entry flag) | the same error | none |
| `tests/memory/heap_array_loop_cell_written_site.c` | verified, native-ok | cell place for `r = &s->b` beside the written `owns_block(u)` site: apart rows | `permission` at the invariant's `*r` or the store | verified | whether a written block site on a parameter beside a member pointer verifies without the array |
| `tests/memory/negative/heap_array_loop_cell_written_site_wrong.c` | check @ L34 | `*r` is 2 after the loop, the check says 1 | `permission`, perhaps with the check | check @ L34 | none |

After the runs (before-1b.log, oracle-1b.log; no `expect:` line changed): on the frozen base, both modes: handoff positive
`uninitialized @ L24`; handoff twin PASS (`uninitialized @ L23`); written_site positive `permission @ L30`; written_site
twin `permission @ L30` (not its own row). Without the array (c23): all four exactly as their `expect:` lines.


## The second judge of the read chains, written 2026-12-21 22:54 UTC, before any run of this file

| file | expect (predicted after Part A) | row expected to fail | predicted on the frozen base | predicted without the array (c23) | UNSURE |
|---|---|---|---|---|---|
| `tests/memory/negative/heap_array_loop_cell_invariant_about_zero.c` | invariant-entry @ L25 | the invariant's entry row: `*r` is 1, the clause says 0 | `permission` at the clause (no place for `r`) | invariant-entry @ L25 | none |


## T-C's two pairs (tc-report.md), written 2026-12-21 23:22 UTC, before any run of these files

| file | expect | predicted on the frozen base and on the new binary | why |
|---|---|---|---|
| `tests/memory/heap_array_loop_range_maybe_null.c` | verified; native-ok | the same | the range test is decided |
| `tests/memory/negative/heap_array_loop_range_maybe_null_wrong.c` | error check @ L27 | the same | i == n after the loop |
| `tests/memory/heap_array_share_given_no_loop.c` | verified; native-ok | the same | no loop: the store needs only slot 1's amount |
| `tests/memory/negative/heap_array_loop_share_given_false_alarm.c` | error permission @ L24 | the same | false alarm: the range place takes slot 0's amount |

The two share programs drop T-C's unused `int *a` parameter (native-ok would fail on it).


## The about-zero twin re-based (lint-owner report 3, item 1), written 2026-12-21 23:27 UTC, before any run of these files

A REPLACEMENT of a new, uncommitted file of this session, not a change of an existing expectation: `negative/heap_array_loop_cell_invariant_about_zero.c` first held a `malloc`'d structure's member, where `tk` is undecided and the flipped read arm was not detected. It now holds a cell from a declared function (no token), and has its own positive partner (`heap_array_loop_cell_callee.c` differs in more than the invariant). The first form's runs are in the sections above.

| file | expect (after Part A) | predicted on the frozen base | why |
|---|---|---|---|
| `tests/memory/heap_array_loop_cell_callee_read.c` | verified, native-ok | `permission` at the clause | the cell place frames `*r` |
| `tests/memory/negative/heap_array_loop_cell_invariant_about_zero.c` | invariant-entry @ L20 | `permission` at the clause | `*r` is 1, the clause says 0 |
