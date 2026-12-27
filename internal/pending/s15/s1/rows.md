# Record 0078 item 2: which named test kills each row (S15 session 1, f2e388f863, c23 and c++20)

Test names are under `tests/memory/` (`neg/` = `tests/memory/negative/`), prefix `const_conv_` / `const_obj_` kept.  "Unfrozen" = the hand mutant "the local is not held as
`const` at all" (freeze gone, its exits and loop rows back to `write`; `unfreeze.py`'s inverse): the fault no class of `viper_mutate.py` makes. All entries [R] (`lane/`).

| row (item 2) | fault | killed by (what happens) |
|---|---|---|
| freeze, scalar leaf | dropped | neg/const_conv_write_frozen_scalar.c (loses permission@L13); neg/const_conv_write_frozen_through_callee.c (L19) |
| | unfrozen | the same: verify |
| freeze, pointer cell | dropped / unfrozen | neg/const_conv_ptrptr_write_frozen.c (permission@L15) |
| freeze, function pointer cell | dropped / unfrozen | neg/const_conv_write_frozen_fnptr.c (L24) |
| freeze, array leaf (`fz_arr_T`) | dropped / unfrozen | neg/const_conv_write_frozen_element_first.c, _element_last.c, _zero_fill.c (L12), _string.c (L12) |
| the method `fz_arr_T`'s `ensures` | `write` for `write / 2` | 22 write twins lose their permission error, e.g. neg/const_conv_write_frozen_element_first.c; verified tests report `internal` |
| freeze, structure leaf | dropped / unfrozen | neg/const_conv_write_frozen_member.c (L17), _nested.c (L22), neg/const_conv_struct_member_atom_wrong.c (L19) |
| freeze, array leaf in a structure | dropped / unfrozen | neg/const_conv_write_frozen_array_member.c (L17) |
| freeze, parameter copy | dropped / unfrozen | neg/const_conv_write_frozen_param.c (L11), _struct_param.c (L16) |
| freeze, owning pointer | dropped / unfrozen | neg/const_conv_write_frozen_owning_cell.c (loses permission@L18; then invalid-free@L19, leak@L20) |
| freeze, table of function pointers | dropped / unfrozen | neg/const_conv_write_frozen_table.c, _table_last.c (L25) |
| any freeze | moved behind the next store into the place | 120 (c23) mutants lose an expected error, the rest report new ones; no survivor among 255 |
| any freeze | doubled | verified tests report new errors; survivors only in must-fail tests whose path fails before a later use |
| edge freeze of a `switch` (dispatch without `default`, and `break`) | each dropped singly | const_obj_local_switch_body.c (10 edges), _switch_leave.c (3): every dropped freeze line reports new errors.  neg/const_obj_local_switch_keep.c alone does not notice its one edge |
| edge freeze of an array | dropped | neg/const_obj_local_uninit.c (internal@L31, from the exact row) |
| exit rows, amount `write / 2` | `write` | every verified test (new errors); neg/const_obj_struct_value_param_wrong.c, _case_value_wrong.cpp, _case_address_taken_wrong.cpp (lose their error) |
| exit `assert`, scalar leaf | dropped | neg/const_obj_local_scalar_keep.c (L18), _break_keep (L24), _do_while_keep (L18), _fnptr_keep (L25), _goto_out_keep (L21), _jumps_goto_keep (L22), _jumps_return_keep (L23), _switch_braces_keep (L19), _switch_continue_keep (L25), _switch_keep (L20), const_obj_param_keep (L17), const_obj_fnptr_param_address_keep (L16) |
| exit marked rows, array leaf (value, flag) | one dropped | NOT killed alone: the other of the pair reports the same line (every `reads` lends both) |
| | both dropped | neg/const_obj_local_array_brace_keep.c (the `lifetime`@L19 becomes `internal`, from the exact row).  In the other array keeps the liveness row reports the same line |
| exit rows, structure leaf | one or all dropped | NOT killed: the liveness row of the same exit reports `lifetime` at the same line (every lend of a cell lends a share of `lv` too). Redundant for the error; amount killed as above |
| exit `exhale`s of a frozen place | dropped | **NO test of Parts L and C** (103 must-fail tests, all verified tests: none notices).  Killed by the four drafts in `drafts/` (the mutant verifies a read after the block) |
| the exact row `perm(..0).v_T) == write / 2` | dropped | equivalent on the lowering as it is (48/48 same).  It is what reports a missing edge freeze of an array: edge-dropped + exact-dropped on neg/const_obj_local_uninit.c is silent |
| the `internal` rows before a freeze | dropped | equivalent (131/131 same): they cannot fail in a program the checker accepts |
| loop array place at `write / 2` | `write`; dropped | const_obj_local_array_loop.c, doc const_objects.c; neg/const_obj_local_array_loop_wrong.c (loses check@L20) |
| capped written `reads`, `min(held, write / 2)` | uncapped | const_obj_local_loop_reads.c (permission@L21, L36, L53) |
