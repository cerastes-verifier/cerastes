# test-mutator report 3 (session 3 of M4.5e2, Task 4: the set brought to what was decided and seen), 2026-12-03, instance 3

Worktree `.claude/worktrees/m4.5e2-s3`, base `aeffe16c`. Desk work: **I ran nothing through the verifier** (no cerastes, no run_tests.py over tests, no Silicon; the box is down). What I ran locally (fallback), all on this workstation, none a verdict of the tool:
- `python3 build/m4.5e2/check_here.py <every negative>`: every `@ L` row equals the `// <- here` lines (all ok).
- `sh build/m4.5e2/native.sh <abs path>` (clang 23 / gcc 15, `-Wall -Wextra -Werror`, c23 and c++20) over the positives I added or changed (diff_operations, diff_compare, static_neighbours, apply_noread, order_do_once, struct_values, elem_atom_zero, offset_struct, local_array_pairs.cpp, check_add, the doc positive): all rc=0 after I added the `(void)` uses (the box's clang-21/gcc-16 decide).
- `. build/env.sh; python3 scripts/run_tests.py --check-headers` in a SCRATCH copy of the repo (`build/m4.5e2/tmp/s3chk`: scripts/, tests/, doc examples, `diagnostics.def`, the set overlaid; deleted afterwards): **7101 of 7101 headers ok, 0 orphan golden files** (last run after all edits except one `(void)i;` in the .cpp, which touches no header).
Nothing in `tests/`, `doc/`, `src/` or `scripts/` was touched; no `expect:` line of an existing test was edited. Read: edg-backend-report-4, auditor-report-C-a, record 0065 items 1 and 7 to 10 (with the orchestrator's re-amendment), the files below.

## The set now
**74 files under `build/m4.5e2/partC-tests/memory{,/negative}/`: 22 positives (21 .c + 1 .cpp) and 52 negatives (50 .c + 2 .cpp), plus 3 doc examples** under `partC-tests/doc-examples/memory/`. (Was 53: minus the case pair (2), plus 15 positives/negatives new in this task = 66 after the first part, plus 8 after the orchestrator's corrections.)

## Corrections under question 160 (every changed row is of a NEW file; the orchestrator's corrections included)
1. `ptr_spec_diff_no_order.c`: rewritten to fail ONCE with `pointer-comparison @ L10`. It now differs from the positive's `advance_ordered` in TWO ways (the ordering dropped AND the pointer result replaced by a parameter `q`, `diff_unordered(p, n, q, k)` with `q - p == k` in the ensures; the caller `diff_unordered(a, 3, a, 0)` takes no pointer back): the `lifetime` at L15 was the program's own flaw (the result pointer had no live/block fact without the ordering). The overflow row at L10 goes with question 522 (a direct comparison with an `int` drops it). No positive has the parameter form. UNSURE: no extra error from the caller.
2. `ptr_spec_order_check_no_leak_wrong.c`: `leak` (failed check) removed; rows are now `pointer-comparison @ L16` (`leak_true`) and `@ L29` (`leak_negated`). **Deviation from the brief:** `leak_true` uses pointer locals, `int *p = a; int *q = b; check(p <= p + 1); if (p < q)`, not `check(a <= a + 1)` and `if (a < b)` over the array names, because comparing two arrays by name warns natively (`-Warray-compare`, `-Werror`). UNSURE: no error of its own from `check(p <= p + 1)`; the lifetime rows of a check's value form (audit finding 12).
3. `ptr_spec_result_add_bound_wrong.c`: `neighbor_unbounded` now `CERASTES_ENSURES(r, cerastes_owns_range(p, n))` (gives the range back); rows `out-of-bounds @ L13, L17, L20` (the added header line moved them from L12, L16, L19).
4. `ptr_spec_check_add_wrong.c`: `(void)a;` becomes `(void)a[0];` (as in the positive; C++ rejects `(void)a`); row `@ L13` (one comment line added; was L12).
5. Question 515, refused: `ptr_spec_check_index_diff.c` and `..._two_arrays_wrong.c` DELETED; their form is one new row `unsupported_expression @ L51` (`check(a[q - p] == 0)`, function `check_index_diff`) in `ptr_spec_reject_diff_operands.c` (the other four rows unchanged; its header text "UNSURE ON EVERY ROW" is re-worded: L51 rests on edg-backend report 3's probes s08 and s09, L17 to L40 were never probed on the frozen build).
6. `ptr_spec_reject_global_null_c.c`: row `unsupported_expression` becomes `array_address_null_test @ L14`; header re-worded (the tag was a guess, now the audit's).
7. `tests/memory/negative/ptr_arith_reject_pure_arg.c`: DELETED with the other three (standing answer 404); in the Flips C list below.
8. `ptr_spec_offset_struct.c` (my copy): `addr` moved out to `ptr_spec_struct_values.c` (orchestrator point 6: the value form over structures decided apart from the range-at-an-offset functions). The positive keeps `first_x`, `set_first_y`, `use_range`, `get_x`, `set_y`, `use_elem`. **`negative/ptr_spec_offset_struct_addr_bound_wrong.c`: twin re-pointed to `ptr_spec_struct_values.c` (its row `out-of-bounds @ L15` unchanged), and it waits with finding 6.** The Flips C row for `range_struct_reject_later.c` L45 (`&p[1] != p`) now has its replacement in `ptr_spec_struct_values.c`; if finding 6 ends REFUSED, that row stays a pin (see the Flips list).
9. Question 522 as re-amended (orchestrator's message): `ptr_spec_diff_operations.c` (+ `_wrong`) kept over ONE LOCAL ARRAY of 4 (the array bounds the difference, so `(q - p) + 1`, `(int)(q - p)` and `ident(q - p)` verify), Pins re-worded. New pair `ptr_spec_diff_compare.c` (`requires(live(p) && live(q) && p <= q && q - p == k)`, and `q - p <= n`, `int k`/`n`: verified) with `negative/ptr_spec_diff_compare_wrong.c` (`(q - p) + 1 == k` in the requires: `overflow @ L9`), and `negative/ptr_spec_diff_unsigned_wrong.c` (`q - p == n`, `unsigned long n`: `overflow @ L9`). **UNSURE (category): the brief says "conversion or overflow"; I registered `overflow`. UNSURE: `int k` counts as "a signed operand of the difference's type or a wider one" (the correction's own example uses an int); if the first run reports overflow at the positive's requires, ask, do not edit the row.**
10. Doc example `pointer_arithmetic_contract.c`: the caller uses one pointer type throughout (`const int *b = a;`, then `at(b, ...)`, `find(b, ...)`, `check(b <= f && f <= b + 4)`, `e - b`), after the advisor's note that an ordering across `int *` and `const int *` is refused (audit finding 8); `at`'s and `find`'s parameters are `const int *` with `reads_range`, as `range_reads.c` has.

## New files (audit round C-a, item 8, and the orchestrator's corrections)
- Finding 3: `negative/ptr_spec_reject_static_pairs.c` (9 rows: `&g[1] < &g[2]`, `g + 1 < g + 2`, `&g[3] - g == 3`, each alone, as a later conjunct and in a loop invariant; `unsupported_expression`, unsure). Non-refused neighbours: `ptr_spec_static_neighbours.c` (`q < g + 2` with a local `q = g + 1`, `g + i < g + n`, each alone and as a later conjunct) with twins `negative/ptr_spec_static_neighbours_wrong.c` (`q < g + 1`) and `..._vars_wrong.c` (`g + n < g + i`). Local-array shape (orchestrator point 4, rows DECIDED BY THE FIRST RUN): `negative/ptr_spec_local_array_pairs_c.c` (c23 only, 4 rows, pre-registered refused) and `ptr_spec_local_array_pairs.cpp` (C++, verified) with `negative/ptr_spec_local_array_pairs_wrong.cpp` (`== 3`, `check @ L11`). The C++/C split follows record 0065 item 1 (only C folds the local-array forms); if C accepts them the `_c.c` file becomes a positive.
- Finding 4: `negative/ptr_spec_reject_addr_value_positions.c` (4 rows: `&p[e]` as a value in an element's index, a quantifier's trailing argument, a `pure` function's own `requires`, a function's `decreases`; written as `(int)(&p[1] != p)`; all registered `unsupported_expression`, unsure, esp. the pure contract and the `decreases`).
- Finding 5: `ptr_spec_order_do_once.c` (`CERASTES_INVARIANT(!(p < q))` over two arrays verifies) + `negative/ptr_spec_order_do_once_wrong.c` (`p < q`: `invariant-entry @ L15`). WAITS on finding 5's fix: until then the first run prints `pointer-comparison` at the invariant line.
- Finding 1: `ptr_spec_apply_noread.c` (`pick(p + 1, 0)` and `pick(&p[1], 0)` in a requires with a caller and in a check; `a + 1`, `&a[1]`, `g + 1` in checks of `main`; `a + 1` and `g + 1` in a loop invariant) + `negative/ptr_spec_apply_noread_wrong.c` (`check @ L19`, `precondition @ L35`, `invariant-entry @ L43`).
- Finding 6: `ptr_spec_struct_values.c` (`addr` moved in, `step` (`r == p + i`), `last` (`p <= r && r < p + n`), `seek` (loop invariant `q == p + i`, `q++`) over `struct P *`) + `negative/ptr_spec_struct_values_wrong.c` (`postcondition @ L19`). MARKED "waits on the orchestrator".
- Finding 2: NOT a test for the negation (no `verified` row anywhere). One fail-closed test: `negative/ptr_spec_order_members_wrong.c` (`error check @ L19`): `p = &gs.x; q = &gs.y; check(p < q)` over a GLOBAL structure. **Deviation from the correction's spelling**: the written `check(&gs.x < &gs.y)` is an integer constant the front end folds and is refused at its C line (record item 1, question 478), so it can never print `error check`; the local pointers avoid the fold (the audit's own probe `k11b.c` has the global). I wrote no pin row for the folded spelling (not asked).
- Finding 10: `ptr_spec_elem_atom_zero.c` (`owns(p[0])` setter/getter and a caller that owns a range of n >= 1) + `negative/ptr_spec_elem_atom_zero_wrong.c` (`1 <= n` dropped: `permission @ L20`).
- Finding 8 (orchestrator point 5): `negative/ptr_spec_reject_diff_qualifiers.c` (`int *unconst(const int *p)`, `ensures(r, live(p) && r - p == 0)`: `unsupported_expression @ L10`, unsure).
- Doc examples (partC-tests/doc-examples/memory/): `pointer_arithmetic_contract.c` (verified: `at`, `find` with `p <= r && r <= p + n && r - p <= n`, a caller), `pointer_arithmetic_contract_error.c` (`error out-of-bounds @ L9`: the same `at` without `i < n`, **as a bodiless declaration with a caller**, because a body would add a second error at its `return`; the file's header comment says so, outside the tag), `pointer_order_statement_error.c` (`error check @ L14`: `check(!(p < q)); check(q <= p);`).

## Registered rows of every new or changed file (written before any verify run of this task; `@ L` = the `// <- here` line)
| file | rows |
|---|---|
| ptr_spec_diff_no_order.c (changed) | error pointer-comparison @ L10 |
| ptr_spec_order_check_no_leak_wrong.c (changed) | error pointer-comparison @ L16, L29 |
| ptr_spec_result_add_bound_wrong.c (changed) | error out-of-bounds @ L13, L17, L20 |
| ptr_spec_check_add_wrong.c (changed) | error out-of-bounds @ L13 |
| ptr_spec_reject_diff_operands.c (changed) | unsupported_annotation @ L17, L25; unsupported_expression @ L33, L40, L51 |
| ptr_spec_reject_global_null_c.c (changed) | array_address_null_test @ L14 |
| ptr_spec_offset_struct_addr_bound_wrong.c (changed: twin, header) | error out-of-bounds @ L15 |
| ptr_spec_offset_struct.c (changed: `addr` removed) | verified |
| ptr_spec_diff_operations.c / _wrong.c (new) | verified; error check @ L20, L30, L40 |
| ptr_spec_diff_compare.c / _wrong.c / ptr_spec_diff_unsigned_wrong.c (new) | verified; error overflow @ L9; error overflow @ L9 |
| ptr_spec_reject_static_pairs.c (new) | unsupported_expression @ L20, L26, L32, L38, L44, L50, L57, L68, L79 |
| ptr_spec_static_neighbours.c / _wrong.c / _vars_wrong.c (new) | verified; error check @ L13; error check @ L14 |
| ptr_spec_local_array_pairs_c.c / .cpp / _wrong.cpp (new) | unsupported_expression @ L15, L22, L29, L36; verified; error check @ L11 |
| ptr_spec_reject_addr_value_positions.c (new) | unsupported_expression @ L17, L24, L31, L38 |
| ptr_spec_order_do_once.c / _wrong.c (new) | verified; error invariant-entry @ L15 |
| ptr_spec_apply_noread.c / _wrong.c (new) | verified; error check @ L19, precondition @ L35, invariant-entry @ L43 |
| ptr_spec_struct_values.c / _wrong.c (new) | verified; error postcondition @ L19 |
| ptr_spec_elem_atom_zero.c / _wrong.c (new) | verified; error permission @ L20 |
| ptr_spec_order_members_wrong.c (new) | error check @ L19 |
| ptr_spec_reject_diff_qualifiers.c (new) | unsupported_expression @ L10 |
| doc examples (3) | verified; error out-of-bounds @ L9; error check @ L14 |

## Waiting (not for the first copy into tests/)
`ptr_spec_struct_values.c`, `negative/ptr_spec_struct_values_wrong.c`, `negative/ptr_spec_offset_struct_addr_bound_wrong.c` (finding 6); `ptr_spec_order_do_once.c`, `negative/ptr_spec_order_do_once_wrong.c` (finding 5).

## Rows still unsure (the first run decides, question 160)
The local-array pair files (refused or accepted in C; verified or refused in C++); the unsigned twin's category (conversion or overflow) and `int k` as a signed operand; every row of `ptr_spec_reject_diff_operands.c` L17 to L40 and L51's tag; the four `reject_addr_value_positions.c` tags; the nine `reject_static_pairs.c` tags and whether C++ refuses all nine; `reject_diff_qualifiers.c`'s tag; `apply_noread` (whole file, and the twin's second error at the invariant); `order_members_wrong` (an extra pointer-comparison); `diff_no_order` (no extra error from its caller); the leak test's two rows; `pure_forms` L52 (open question to the orchestrator since report 2: is a difference in a `pure` body refused at all?); `static_neighbours` (C23's folded `g + 2` beside a local operand); everything report 1 and 2 list as unsure and still unrun.

## Flips C list (applied in ONE step when the orchestrator names the joined build; NOT in the tree)
| file in tests/ | row | what happens | positive and twin(s) |
|---|---|---|---|
| tests/memory/negative/array_reject_element_atom.c | unsupported_annotation @ L9 | **deleted** (section 11) | ptr_spec_elem_atom_get_set.c; ptr_spec_elem_atom_caller_wrong.c, ptr_spec_elem_atom_other_element_wrong.c; ptr_spec_elem_atom_zero.c + _wrong |
| tests/memory/negative/range_reject_address_in_contract.c | unsupported_expression @ L10 | **deleted** | ptr_spec_result_add.c (`neighbor`); ptr_spec_result_add_bound_wrong.c |
| tests/memory/negative/range_struct_reject_later.c | @ L26, L33, L45 | the three rows leave, each line keeps a comment in place of its `expect:` line; L39, L58, L67, L74 keep theirs. **L45 (`&p[1] != p` over structures) waits on finding 6: if the value form over structures is REFUSED, L45 keeps its row** | ptr_spec_offset_struct.c (L26, L33); ptr_spec_struct_values.c (`addr`, L45) with ptr_spec_offset_struct_addr_bound_wrong.c; ptr_spec_offset_struct_range_short_wrong.c |
| tests/memory/negative/forall_reject_base_address.c | unsupported_annotation @ L15 | **deleted** | ptr_spec_forall_offset_args.c; ptr_spec_forall_offset_index_wrong.c, ptr_spec_forall_offset_caller_wrong.c |
| tests/memory/negative/forall_reject_base_arithmetic.c | unsupported_expression @ L15 | **deleted** | same |
| tests/memory/negative/reject_pure_argument_address_in_check.c | unsupported_annotation @ L19 | **deleted** | ptr_spec_check_base_offsets.c (`use_apply`); ptr_spec_apply_offset_check_wrong.c (L20); ptr_spec_apply_noread.c |
| tests/memory/negative/reject_pure_argument_address_in_contract.c | unsupported_annotation @ L18 | **deleted** | ptr_spec_check_base_offsets.c (`tail_sum`, `use_tail`); ptr_spec_apply_offset_check_wrong.c (L32) |
| tests/memory/negative/global_array_reject_expressions.c | L47 | row unchanged, text/`Pins:` re-pointed (M8, a global base) | ptr_spec_reject_range_forms.c's `g[1]` |
| tests/memory/negative/array_rows_reject_forms.c | L17 | row unchanged, text re-pointed | n/a |
| tests/memory/negative/array_struct_reject_loop_pointer.c | L18 | row unchanged, text re-pointed | n/a |
| tests/memory/negative/reject_contract_pointer_add.c (owner, question 501) | unsupported_expression @ L10 | **deleted** | ptr_spec_result_add.c (`at`, `neighbor`); ptr_spec_result_add_bound_wrong.c |
| tests/memory/negative/reject_range_at_offset.c (501) | unsupported_annotation @ L10 | **deleted** | ptr_spec_range_offset_get_set.c; ptr_spec_range_offset_caller_short_wrong.c (+ read_below_wrong) |
| tests/memory/negative/reject_range_at_element_address.c (501) | unsupported_annotation @ L10 | **deleted** | ptr_spec_range_offset_var.c (`at_addr`); ptr_spec_range_offset_neg_k_wrong.c |
| tests/memory/negative/ptr_arith_reject_pure_arg.c (501; decided) | unsupported_expression @ L17 (its ONLY row) | **deleted** (a rejected file with no row is not accepted by the harness; standing answer 404) | ptr_spec_check_base_offsets.c (`use_pick`); ptr_spec_apply_noread.c; ptr_spec_apply_offset_check_wrong.c; ptr_spec_apply_noread_wrong.c |

## For the orchestrator
1. Finding 2: I wrote no `verified` for `!(&s.x < &s.y)`; the one test is `ptr_spec_order_members_wrong.c`. The literal spelling `check(&gs.x < &gs.y)` cannot be tested as `error check` (folded, refused at its C line); if you want it as a pin row, say so.
2. Orchestrator point 1's ambiguity: `int k` as "a signed operand of its type or a wider one" is read as accepted (the correction's own example). If the first run says otherwise, the positive `ptr_spec_diff_compare.c` should use `long k`; do not edit the row.
3. Still open since report 2: does the frozen or joined build refuse a pointer difference in a `pure` body at all (`ptr_spec_reject_pure_forms.c` L52)?
4. Never re-run: `merge_pins.py`, `gen_item8.py`, `gen_item8b.py` (state file).
