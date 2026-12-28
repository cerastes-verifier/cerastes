# test-mutator-c report 2 (S15 session 4, briefing 3 step 2: Part P; 07:30Z 2026-12-28)

Outcome: Part P's tests are in the worktree and pass on frozen/p3 (e036c6264a) in every mode; no wrong program verified; no existing `expect:` line touched. Counsel calls: none. No process of mine left.
Final run on p3: 276 passed, 0 failed (all `const_ptr_init_*`, `str_result_reject_count.c`, and 32 T-F Part P "stays" files: tags and lines unchanged), slowest 21 s [R `test-mutator-c/logs/p3-final.log`]. `--check-headers` 15719 of 15719 [R].

## Files in the worktree (all new unless said) [R git status]
- `tests/memory/const_ptr_init_*`: 17 positives; `tests/memory/negative/const_ptr_init_*`: 73; `tests/memory/headers/const_ptr_init_header_designate.h`; `negative/str_result_reject_count.c` (twin `str_result_find.c`).
- Audit P: `negative/const_ptr_init_escape_{struct,table,chain,struct_array,const_struct,const_table,const_used}.cpp` (fail `check`), controls `_direct`, `_external_block`; positive `const_ptr_init_escape_block.cpp`; C: `_escape_c.c` + `_wrong`. Also `lend_back`/`lend_kept` (l02), `through_pp` + `_wrong`/`_unowned` (`**pp`), `shadow` + `_wrong`, `reassigned_inv` (stale invariant).
- Audit P2: `const_ptr_init_fnptr_escape` + `negative/..._wrong` (x7), `const_ptr_init_fnptr_designate` + `_wrong`, `negative/const_ptr_init_reject_fnptr_designate.cpp` (2x03).
- `doc/modules/ROOT/examples/memory/const_pointer.c`, `const_pointer_switch.c`, `const_pointer_switch_error.c` (18 passed, 0 failed, on p2) [R `logs/exp-run.log`].
- `Pins:` comment reworded (stale "Part P (session 4)", question 1541): `negative/const_stat_struct_reject_{static_init,const_target}.c`, `const_arr_reject_pointer_const_target.c`. `tests/README.md` memory row names `const_ptr_init_*`.

## For the page
- Error line: `const_pointer_switch_error.c:24: error: precondition: the precondition of `second_of_small` may not hold` then `const_pointer_switch_error.c:13: note: this is the requirement of `second_of_small``.
- The switch verifies only as `const int *next = large; current = next;`: `current = large;` is refused (item 9), so the page should say so. A setter `use_table(const int *table) { current = table; }` with only `owns(current)` fails (`lifetime` on the assignment).

## Decisions for the orchestrator
1. `str_result_reject_count.c` expects `cerastes-unsupported_annotation` (the count rule, 0060 item 3), not `cerastes-string`: on p3 that is the only line; s1 also printed the `cerastes-string` line that Audit S had removed [R].
2. An EMPTY range lent through `gp` into a held block is `permission` (the lent amount is 0, `none < amt` fails), though item 11 says the range's row passes an empty range. Fail closed. Pinned as a listed false alarm: `negative/const_ptr_init_lend_empty_range.c`. The record needs the sentence, or say drop the pin.
3. Question 1540 drafts, NOT in `tests/` (14 passed, 0 failed on p2): `test-mutator-c/q1540/negative/const_array_reject_ptr_global_init.c` (new header, `error permission @ L13`, twin `const_ptr_init_global.c`); `q1540/const_ptr_init_scalar.c` + `q1540/negative/const_ptr_init_scalar_wrong.c` replace `const_stat_scalar_reject_ptr_global_init.c` (delete it). Until one of these lands, the two old pins fail.

## Mutation lane (c23 Viper of p3, Silicon; `logs/lanemut.log`, `logs/lanerows.log`) [R]
| row dropped or weakened | noticed by |
|---|---|
| own amount (group share not subtracted) | `lend_holder`, `lend_other_block`, `lend_empty_range` (permission becomes exit 3) |
| group share `write / 2` made `write` | `store`, `store_both` (the stores verify), `lend_holder`, `lend_other_block`, `lend_owns`, `lend_empty_range` |
| `program_start`'s value row of `gp` | `global`, `lend`, `lend_back`, `store`, `lend_owns`, `lend_kept` |
| `assert none < amt` before a lend to a holder | `lend_holder`, `lend_other_block`, `lend_empty_range` |
| range row `count <= 0 \|\| block differs` | NO test (0 of 5 mutants noticed) |
The range row is redundant for the verdict: with it gone, `none < amt` fails at the same line with the same category (the amount is 0 wherever the row would fail); only the message is lost ("lends `gp`'s object to `of_k_range`, which also holds ... write `gp == K`"), and the harness does not compare messages. The other `none < amt` mutants (lends to non-holders) are not noticed either: the callee's own `none < amt_0` stands behind them [I].

## Corrections to the new tests after their first run (question 160); the tool was right, or failed closed [R `logs/p-run1.log` to `p-run3.log`]
- `global`: `get` needs `gp == K`. `global_moved`, `moved_wrong`, `external_read`, `reassigned_{bodyless,loop}`: a comparison in code with `gp` unknown also gives `lifetime` and `pointer-comparison`; `external_read` is C only.
- `no_designation`: four rows (`null-dereference`, `lifetime`, `out-of-bounds`, `permission`). Two checks in one function hid the second (`reassigned`, `shadow_wrong`): split.
- Refusal tags and lines as report edg-backend-3 said (`unsupported_type`, `unsupported_annotation`, `array_address_null_test`, template line). `cast_store_const` is now `negative/const_ptr_init_reject_cast_store_const.c` (a direct store through `cp` is refused).
- `lend_other_block`: a sum in the callee's contract gave `overflow`; split into two conjuncts. Header rules: five missing must-fail twins added, `c-only:` lines.
- `reject_class_member.cpp` pins little of Part P (a class with a static data member is refused at its head, M7): drop it if you like.

## Not done
- The three exit-3 limits of il-analyst-l-b are not pinned: the harness fails every exit-3 test whatever it expects (tests/README.md). Note only.
- Not run: `run_contracts.py` over Part P; the whole tree.
