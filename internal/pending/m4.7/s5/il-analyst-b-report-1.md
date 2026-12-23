# il-analyst-b report 1 (M4.7 s5): Part R in src/vir and src/viper

## Outcome
My half stands. Self-test 5112 lowering / 1530 rejection cases, 0 problems [R: il-analyst-b/st.log]; every file of `m1/st` byte-identical (the only differences are the 90 new `fnptr_arr_*` /
`fnptr_res_*` files) [R: diff -rq]. The 45 new lowering cases pass Silicon (42 at first run, 3 had a wrong expectation of mine, fixed and rerun) [R: il-analyst-b/silicon.log].
Format clean. No process of mine left. **The current lint refuses the new cases' Viper** (lint-owner's Part R; [R: il-analyst-b/lint.log]).

## Decision for you
**A plain `static` table handed out is not refused** (pre-registered `fnptr_tab_reject_static_handed_out` predicts `rejected cerastes-unsupported_declaration`). It ends exit 3: `internal check: Silicon's own
check of the postcondition of 'where'` beside a `permission` error at the `return` [R: edg-backend-b/sil.txt]. The same program over `int` does the same on base0 (58d8bcb6, before Part R)
[R: il-analyst-b/p/sh_int.c]. Cause [R: vir.cpp:1253, 3888]: the implicit atom of an array is a range atom, `implicit_cover` answers `None` for one, so an array is never "handed out".
Fail closed. A structure holding a table is handed out and refused (case `fnptr_arrrej_static_table_handed_out`, and the pre-registered struct twin). Record 0076 item 8 (C) / part-r R8 (b) say
"refused". My recommendation: build nothing in Commit 6 (refusing it changes what integer arrays print), correct the test and the record's sentence, and note the exit 3 text for M8.
[I] not tried on `main`.

## What changed
- `check.cpp` `FnRules`: `array_rule`/`member_rule` removed (arrays are storage like any other; `Program::seq_of` already builds no sequence of a K, vir.cpp:725). Range atoms accepted; a counted
  block refused when the pointee leads to a K at any pointer depth or holds one. Static initial values checked by type at every array and structure level (`leaf_initial`). `returns_fn`: a K result for a
  function with a body or a declaration, never a specification function; `return` gives the function's own K; `Call`/`Result` the callee's; `ElemValue` of a structure value's table. Quantifier body: a K
  node is an element read (or under `old`) or the null constant. Read-only block of K accepted (K1); its address is never lent (the one line to lift for 6b: `lend` in `ro_walk`).
- `lower.cpp`: `element_range` answers nothing for a K; 11 guards `!is_bool()` -> `!no_range()` around it. Nothing else.
- `vir.cpp`: **nothing** (`same_for_output` compares arrays by element, and K by result since Part C; `cover_leaf` lists no element). `vir.h`: one comment.
- `selftest_cases83.inc` (new, `git add -N` done), `selftest.cpp` include; `selftest_cases80.inc`: 6 flipped `fnptr_rej_*` removed, `fnptr_rej_counted_block`'s text.
- Texts moved (R11, mine): the `M4.7, not built yet` lines of `check.cpp` are gone (switch/ghost now `record 0076: M8`).
These edits sit on top of the merge's resolution in the same files; the merge alone is e3bf91d9.

## Asks of edg-backend (report 0)
1 open (above). 2 done. 3 done (`is_known_scalar_elems` and `array_start_rows` took K unchanged: values, no range row). 4 done; **O1: a `check` stays open, no line of its own** (`fq_check_rows`;
`check.cpp` refuses only pointer elements there), self-test `fnptr_arr_fill`, verified by Silicon. 5 nothing to build. 6 designed, not built. Whole-array atom over a global/member table: accepted,
cases `fnptr_arr_whole_*`.

## Sites of lower.cpp (every range_check / element_range / cell_range / dec::range_of reader; line numbers of this tree)
| sites | for a K element |
|---|---|
| 9282 `leaf_range` (9378, 9769, 32500, 33174); 11585 `cell_range` (19189, 19194, 23987, 24021, 28437); 13304; 33497 `cell_range_inv` (2066, 2118, 2304, 2440, 2505 `program_start` unknowns, 28340, 29838-30030, 30628); 37420, 37657 | `no_range` already (Part C): no row |
| 6254 `element_range`; guarded callers 9415, 9824, 12979, 13358, 19925, 24256, 24517, 28064, 28139, 32515, 33182; null-safe callers 34993-35006, 36182 | **changed**: no row |
| 3610 dummy value; 29298 loop range invariant; 34399, 34480, 37600, 37620 method params/results | `is_fn` excluded already |
| 612, 2187, 7653, 17289-17323, 18069-18420, 18828, 23104, 29279 (literals, argc, arithmetic, sequences, counts) | no K can stand there; `dec::range_of` throws if one did |
| 9352, 9750 (counted and whole blocks) | refused by check.cpp |
| 15016-15431, 35965, 36133 | the bound variable's type, never K |
| 35029, 36266, 36603 (`pure` parameters and results) | K refused in specification functions |

## The pre-registered run (edg-backend-b/sil.txt, 218 tests), as it bears on me [R]
No internal error from check or lowering apart from the static table above. Three other mismatches are not mine: `fnptr_const_tab_reject_folded_contract` verifies (encoder; record item 10 says refused);
`fnptr_tab_grant_struct_nothing` / `_nested_nothing` report `lifetime` on `&o` (the callee's `requires(cerastes_live(s))` has no `ensures`: the test's program, [I]).

## Also
- Spike shapes with real function pointers (C23, a contract type; il-analyst-b/c/, `gen.py`): tables of 2, 8, 16 (global and local `const`), the hole twins (`null-dereference`), mutable tables of 8 and 16
  under `cerastes_forall` and the hole twin (`precondition`): all as expected, 3-4 s each, the local table of 16 12 s (spike: 37 s) [R: c/results.txt].
- Paragraphs for `internal/encoding.md`: il-analyst-b/encoding-text.md.
- Not run: `run_tests.py`, `rejections.py`, `test_lint_viper.py`, a regeneration of the existing tests' Viper against the merge (the changes differ only for K in forms refused before, [I]).
  Not covered by a self-test case (C tests cover them): compound literals, matrix row parameters, copies of a structure with a table.
