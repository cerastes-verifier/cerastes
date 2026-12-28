# T-F, the rejection corpus's half (test-mutator, session 1; base 104d615009; the self-test's half is il-analyst-V's)

Source: the raw texts of all 6720 rejection runs on the frozen base (`test-mutator/rej-out/`, captured by
`test-mutator/rejtexts_abs.py` with `S/frozen/base`'s binaries; every run exit 2, 0 failures; S/base/rej-out was not
ready). Classifier `test-mutator/tf.py`, full output `test-mutator/tf.out`. Doc examples and `tests/run_contracts`
refusals are outside `rejections.py`: read by their expect lines, none is on a lifted path.

## Outside §2 (one row; a question for the owner before Commit 7's code, session 5)

| Row | Today | Part | Finding |
|---|---|---|---|
| `tests/memory/negative/const_stat_struct_reject_quantifier.c` L22 (`cerastes_forall(above, P.x)`, `P` a `static const` structure; Pins: "M8: a member as the argument of a quantifier") | `rejected cerastes-unsupported_annotation`, "an argument of a quantifier that reads memory ... question 248" | A1 | Record item 8 as written ACCEPTS it: `P.x` is a read the contract accepts outside a quantifier (probe `test-mutator/probe/a1_const_struct_read.c`: `requires(P.x == 3)` verifies on the base, both modes), `above`'s `v` is no index and not under `old`. So the pin would flip, and it is not among F-1 to F-4. |

Options: (a) A1 refuses a read of a read-only block in a quantifier's argument (keeps the pin's tag and line; record 0075
item 11 keeps read-only blocks under a quantifier M8); (b) a fifth flip, the program verifying. Recommended: (a),
fail-closed, no approved flip changes. Nothing blocks sessions 1 to 4.

## §2's flips: all confirmed, each row emits a diagnostic its part lifts
- F-1 (F1a): `forall_reject_member_array_code.c` L52, the only row with "a parameter is not a `bool` ... (a pointer to
  a structure ... Part F".
- F-2 (F3): `global_array_reject_expressions.c` L52, L57.
- F-3 (F2): `forall_reject_member_array_code.c` L23, L35; `struct_array_reject_annotations.c` L62, L75.
- F-4 (A1): `forall_reject_argument_reads_memory.c` L15, `forall_reject_argument_cell_by_name.c` L20.

## Text only (§2's list), seen emitting a lifted or re-worded text
`const_array_reject_pure_arg.c` L17 (F3), `const_array_reject_quantifier.c` L17 (read-only block),
`forall_reject_base_loaded.c` L15, `forall_reject_old_argument.c` L16, `reject_pure_forall_argument_reads_memory.c` L23
(A1), `old_loop_forall_reject_{cell,offset,pointer_element,scalar,trailing_index}.c` (A2: these are "the five"),
`forall_reject_e_global.c` L17, `ptr_spec_reject_quantifier_bases.c` L102 and L124 (F2),
`ptr_spec_reject_apply_quantified_callee.c` (12 rows, "passes an element address"),
`reject_pure_struct_pointer_parameter.c` L13. `array_rows_param_depth3_reject_pure.c` L8 prints "a parameter has a
type a contract cannot hold", which no part re-words (its Part F mention is in the header only): no change expected.

## Watch (no part is planned to change them; if one does, they join the text list)
- A2: `old_loop_forall_reject_{assigned_param,cell_only,no_range_atom,offset_arg,local_copy}.c` print the other
  invariant text ("reads the entry value through `a`, which is not a pointer parameter ...").
- F1b: `array_struct_reject_loop_pointer.c` L18 (a structure atom only; not a quantifier; stays).
- F2: `struct_array_reject_expressions.c` L24 (`&s.a`, the address of the member; stays).
- F1a's C text "a read in the body of a quantifier that is not `p[e]` or `*p`" (check.cpp 10154) and the encoder's
  "element of a pointer to a structure in the function" are printed by no corpus row.
- Part D (416): the rows naming M4.5e1e2 / M4.5e3 are the flips, `const_array_reject_pure_arg.c`,
  `ptr_spec_reject_quantifier_bases.c` L124, and three files with an "M4.5e1e2 (continuation) Part E" declaration text
  (`array_rows_param_depth3_reject_struct_elements.c`, `array_rows_struct_elem_nested_reject_positions.c`,
  `fnptr_const_tab_reject_struct.c`), which 416's list does not name.
