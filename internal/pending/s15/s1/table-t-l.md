# Table T-L: programs expected to have a frozen local (test-mutator, by the base front end's IL display, 2026-12-25)

Method (the first 16 rows): `test-mutator/scan_tl.py` over the 1287 files of `tests/{memory,scalar,vlibc,annotations,long}` and `doc/modules/ROOT/examples`
that say `const` or `constexpr` and expect `verified` or `error` (the runs that write Viper), in the first mode of each. A local or parameter
counts when its own type is `const` (or it is `constexpr`) and it is an array, a structure, or has `address_taken`. Predicted, not
proved: edg-backend's first build gives the exact list (the programs whose Viper changes).

| File (under W) | Routine | Object | Kind |
|---|---|---|---|
| doc/modules/ROOT/examples/memory/const_arrays.c | local_sum | a | array |
| tests/memory/const_array_fold.c | from_local | a | array |
| tests/memory/const_array_local.c | main | a, s, t | arrays |
| tests/memory/const_array_local_dynamic.c | pair | a | array |
| tests/memory/const_array_local_index.c | pick | a | array |
| tests/memory/const_array_local_range.c | main | a, s | arrays |
| tests/memory/const_pointer.c | through_const | k | scalar, address taken |
| tests/memory/loop_return_frame_const_array.c | probe | w | array |
| tests/memory/owns_inner_const_cell.c | use | p (`int *const`) | pointer, address taken |
| tests/memory/negative/const_array_fold_wrong_local.c | from_local | a | array |
| tests/memory/negative/const_array_local_dynamic_wrong.c | pair | a | array |
| tests/memory/negative/const_array_local_index_wrong.c | pick | a | array |
| tests/memory/negative/const_array_local_range_wrong.c | main | s | array |
| tests/memory/negative/const_array_local_wrong.c | main | a, t | arrays |
| tests/memory/negative/const_pointer_post.c | through_const | k | scalar, address taken |
| tests/memory/negative/loop_return_frame_const_array_post.c | probe | w | array |
| tests/run_contracts/atoms_after_unknown.cpp | main | p | scalar, address taken |
| tests/run_contracts/atoms_after_unknown_cpp.cpp | main | p | scalar, address taken |
| tests/run_contracts/old_logic.cpp | main | flag | scalar (`bool`), address taken |
| tests/run_contracts/refused/old_argument.cpp | main | x | scalar, address taken |
| tests/run_contracts/refused/old_arm.cpp | main | x | scalar, address taken |
| tests/run_contracts/refused/old_cast.cpp | main | x | scalar, address taken |
| tests/run_contracts/refused/old_function.cpp | main | x | scalar, address taken |
| tests/run_contracts/refused/old_index.cpp | main | a | array |

**24 files** (17 positive, 7 `error`; corrected 2026-12-25 after the build: the prediction's scan missed `tests/run_contracts/`, whose 8 programs `unfreeze.py` names in `edg-backend-c/unfreeze-l1.log`), fewer than the plan's "some dozens" (const structure locals and `const` function pointers whose
address is taken are all refused today). Not counted: `fnptr_ct_spellings{,_implementers}.c` `by_const_pointer_typedef` `p`
(`const limit_ptr`, address not taken: no cell). `tests/vlibc/negative/string_src_*.c` (18 files): the scan's front end stops without
the fixture option (rc 4); by reading, their one `const` local is `const char value = (char)byte;`, not address-taken. Self-test cases are
VIR, not programs: none has a frozen local but the new `selftest_cases105.inc`. No `tests/long/` hit.

## Rejected tests that Part L changes (for T-F), from the base's raw rejection texts

| Pin (tests/memory/negative) | Expected after Part L | Listed in the plan |
|---|---|---|
| reject_struct_const_object.c, reject_struct_value_const_param.c, reject_case_const_address_taken.cpp, fnptr_const_address_taken.c | verified | yes (flips) |
| fnptr_cell_reject_const_struct_local.c | L23 accepted, L29 (static) stays | yes (survey) |
| **fnptr_cell_reject_const_param_address.c** (L19 parameter, L23 local) | verified by record 0078 item 2 | **no** |
| **fnptr_cell_reject_pointer_to_const_cell.c** (L23 local) | verified by record 0078 item 2 | **no** |

`scalar/negative/reject_const_uninit_local.c` stays (a `const` scalar without an initializer).
