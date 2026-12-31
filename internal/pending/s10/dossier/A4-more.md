# A4 extras (see A4.md)

## More rule places (`internal/decisions/`)
- 0043 i3 (88) layout, i4 (95) struct locals are blocks, i11 (267, amended by 0085). 0044 i8 (168) struct globals.
- 0047 i4 (169) `cerastes_owns_block`, i9 (307) calls beside accesses, i10 (325) loops.
- 0050 i5 (104) rows and loops in a `vlibc_` heap program.
- 0059 i3 (101) allocation, i7 (196) marked range rows, i9 (253) sequencing of elements.
- 0061 i3 (123) the quantifier, i6 (193) binders/triggers, i8 (280) `old` under the binder, i10 (317) in `check`.
- 0062 i8 (324) the facts `f__wf` assumes about applications (with its "Narrowings"), i11 (393) the two native rows.
- 0063 i5 (174), i7 (234), i9 (298), i13 (391): member and global arrays. 0064 i5, i7, i9, i12, i13 (437-969).
- 0069 i8 (126) getters, i10 (156) `cerastes_old_value`. 0070 i6-i10 (80-126), i12 (162) getter as measure.
- 0071 i4 (68) closure, i7 (132) stores to the owning member, i9 (162) written fold. 0073 i2-i8 (67-104).
- 0074 i4 (116) element ranges, i16 (459) lemmas, i20 (828) measure's instance at a recursive call.
- 0075 i12 (560) byte-range routines, i17 (912) `argv`.

## More functions
- L: allocation methods (trusted): 1312 `alloc_methods`, 1390 `agg_array_alloc_method`, 1558, 1657, 1944
  `array_alloc_method`, 2094 `alloc_struct_method`; freezes 1772 `array_freeze_method`, 1834 `agg_freeze_method`,
  6628 `freeze`, 6659 `freeze_rows`.
- L: 9341 `array_copy_stmt`; 13270 `fold_stmt`; 12036 `fold_node`; 13242 `guarded_unfold`; 12960 `unfold_condition`;
  11495 `instance_measure_row`; 18910 `forall_expr`; 33063 `row_triggers`; 44191 `pf_atom_quants`; 44972
  `apply_site_forall`; 29715 `ghost_call`, 29738 `ghost_stmt`; 16274 `held_literals`, 16293 `literal_lend_cap`,
  16343 `literal_facts_row`; 26816 `explicit_termination`.
- E: 7133 `literal_check`; 36574 `strlen_count_ok`, 37230 `spec_strlen`; 17839 `predicate_shape`, 18669
  `predicate_clauses`, 18280 `check_predicate_graph`; 20098 `pure_function_rules`, 20440 `encode_pure_body`; 39268
  `read_forall_function`, 39498 `forall_body_ok`, 39099 `forall_trigger_sets_ok`; 17040 `getter_measure`, 17162
  `list_measure_instance`; 52914 `insert_unfolds`; 53477 `ghost_marked_statement`, 53794
  `lemma_pointer_argument_ok`; 55063 `read_keeps`, 55436 `settle_predicate_loops_of`.
- C: 6424 `initialization_kind`, 6431 `freeze_places`, 14949 `literal_addr_rules`, 17312 `pure_contract_rules`.

## More open mutation units (origin function, survived, message)
- `apply_inv`/`apply_node`/`call` (target 45201, 45009, 26016): "the sequence passed to `x` as `y` may hold a value
  outside the range" (13, 8, 7, 6).
- `call_atoms`: "calls `x`, which needs the `owning` local of `y` to have a value" (37); "passes a pointer / the null
  pointer to `x`, whose parameter needs every element of the range" (8, 3).
- `struct_cell_write`: "writes a member of the compound literal without owning it" (2).
- `elem_addr`: "writes .., whose index may be outside the compound literal" (4).

ready
