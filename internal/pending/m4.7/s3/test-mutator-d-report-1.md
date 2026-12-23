# test-mutator-d report 1 (M4.7 session 3, Part C's tests and F4's list)

## Outcome
**135 test files written under `$S/part-c/tests/` (`cells/` 104, `pred-722b/` 21, `rule-c/` 10), each mirroring `tests/memory/[negative/]`.**
No verifier run: **every outcome is a prediction.** Nothing outside `$S` changed (`$S/part-c/tests/` and `$S/test-mutator-d*`).
This is more than twice the asked "about 60"; a drop list is below.

Checks [R]:
- `run_tests.py --check-headers` on a mirror (`tests/` of W plus the new files; mirror deleted): 11660 of 11660 ok, 0 orphan goldens.
- `gcc-16` and `clang-21` `-fsyntax-only` in each mode, positives with `-Wall -Wextra -Werror` (`test-mutator-d/syntax.sh`): no error.
- `scripts/cerastes-fe.sh` (front end only, no Silicon; `test-mutator-d/fe.sh`, log `fe.log`): the only diagnostics are the
  `spec_call_in_code` pin's own error (seen in both modes) and the increment pin's listed #1143 warning.
- Not run: any verification, the lint, `viper_mutate.py`, `test_run_tests.py`.

## Decisions for the orchestrator
1. **Two of the row's fences do not become `verified` when Part C opens them** [I, from the programs]: `fnptr_fence_global.c` reads a
   global with no atom (predicted `error permission @ L13`), `fnptr_fence_pointer_to_pointer.c` compares a `K **` parameter with no
   atom (predicted `error lifetime @ L11`).
2. **`fnptr_const_address_taken.c` must keep `unsupported_type @ L16`, and may not by itself.** A `const int` local whose address is
   taken is accepted as a cell today (`tests/memory/const_pointer.c` [R]). If Part C only removes the `is_fn` address-taken gate
   (`encode.cpp` ~37207 [R]), a `const` function-pointer local becomes a cell and the pin flips to `verified` [I]. Record 0076
   "Not built" (S15) needs an explicit refusal. Tell edg-backend.
3. **`fnptr_cell_static_reject_unprototyped.c`**: my reading of the notes' "`int (*)()` against any prototype before C23" is that a
   handed-out `int (*)(int)` local beside a method with output `int (**)(void)` is refused. If the rule does not read that far, this
   pin is wrong (it would verify). If it does, parameter lists that differ are one type through a C17 `()`, so more than `(void)`
   is affected. My accepted twin differs in the RETURN type, safe either way.
4. **Three refusals the record does not spell out**, pinned as refused: a bare `h->cb` clause, a getter that reads the callback,
   and a designator or `== NULL` clause. If the bare member gives the same node as `!= NULL`, accepting it is sound and that pin goes.

## Facts for the builders
- `src/vir/vir.cpp:4021` [R]: `same_for_output` excludes `is_fn` unless the two types are identical, so today two contract types
  never match. The `rule-c/` rejections are the must-fail tests of question 736.
- `K **` pointee mismatch (`limit_fn **` as `int (**)(int)`, another contract type's member address, a store of a plain value
  through `limit_fn **`) compiles under gcc and clang once contracts are erased [R]: `fnptr_cell_reject_pp_types.c`.
- The static-initializer reader needs the designator refusals of its own: a signature cast (`(int (*)(int))wide`), `main`,
  `noreturn` (`fnptr_cell_reject_global_*.c`). A `pure` designator there is already refused by the front end [R].
- A static initializer's implementer obligation with no body and no call: `fnptr_cell_global_init_impl_bad.c`, `_struct_bad.c`,
  `fnptr_cell_static_init_impl_bad.c`.
- A result name cannot stand on a nested declarator: `int (**where(void))(int)` with `ensures(r, ...)` is front-end error #3610 [R].
  The `rule-c/` tests use typedefs.

## F4: existing tests Part C flips or retexts
Rule used: every test with a `rejected` line whose program declares a function pointer (or a function-type typedef), each
looked at for a Part C position (member, global, `static` local, address-taken local or parameter, pointee of a pointer) [R: script
over `tests/` and `doc/modules/ROOT/examples/`]. `verified`/`error` tests cannot hold these forms today.

| file (under tests/) | line today | line it should have | kind |
|---|---|---|---|
| memory/negative/reject_struct_function_pointer_member.c | `rejected cerastes-unsupported_declaration @ L8` | `verified` (+ `native-ok`); moves to `tests/memory/`, needs an `error` twin or `twin-exempt` | plan F4 |
| memory/negative/forall_reject_form_pointer_global.c | `rejected cerastes-unsupported_type @ L17` and `forall_function @ L20` | the L17 line goes, L20 stays; its `Pins:` text is now wrong | owner, question 718 |
| memory/negative/fnptr_fence_global.c | `unsupported_type @ L9` | `error permission @ L13` [I] (stays in `negative/`, twin `fnptr_cell_global_owns.c`) | row fence |
| memory/negative/fnptr_fence_static_local.c | `unsupported_type @ L11` | `verified` [I]: retire or move (a `negative/` test must expect an error) | row fence |
| memory/negative/fnptr_fence_pointer_to_pointer.c | `unsupported_type @ L9` | `error lifetime @ L11` [I] (twin `fnptr_cell_pp.c`) | row fence |
| memory/negative/fnptr_fence_address_taken.c | `unsupported_type @ L11` | `verified` [I]: retire or move | row fence |
| memory/negative/fnptr_ext_reject_pointer_to_pointer.c | `unsupported_type @ L8` | `verified` [I]: retire or move. Its `Pins:` says "until Part C" but the notes' list of row flips omits it | row fence |

**For the owner: no other pin found** that neither F4 nor the row's fences name.

Keep their lines [I]: `reject_owning_global_function_pointer.c`, `reject_owning_field_function_pointer.c`,
`reject_marked_field_function_pointer.c` (the marker checks run before the member-kind check: keep that order),
`fnptr_const_address_taken.c` (decision 2), `fnptr_reject_object_pointer_{global,static_local,automatic}.c`,
`fnptr_ct_reject_member.cpp`, `fnptr_ct_static_reject_*.c`, `fnptr_ext_reject_owning_cover.c`; `fnptr_fence_result.c`,
`fnptr_fence_array.c`, `range_reject_function_pointer.c` are Part R's.

Text that changes with Part C (no test line reads it) [R lines at 3bf88bf8]:
- `encode.cpp` 6360, 17152 (to M8), 29948-29951, 37212, 42711, 45695.
- `check.cpp` 1449, 1458, 1468, 1508, 1525, 1608, 1714 (1517 and the elements are Part R's).
- VIR self-test rejections that flip: `selftest_cases75.inc` `fnptr_rej_member` (1247), `_global` (1254), `_address_taken` (1263),
  `_pointer_to` (1273).
- Lint: `lint_viper.py` 22171 and 23152 refuse every `fn_` field; `test_lint_viper.py:37281` pins it.
- `doc/modules/ROOT/pages/verifying.adoc` ~1560-1575 (not-supported list).

## Drop first, if the count must come down (near-duplicates, about 22 files)
`fnptr_cell_zero_fill_empty` pair; `fnptr_cell_struct_nested` pair; `fnptr_cell_member_calloc_check`;
`fnptr_cell_zero_fill_omitted`; `fnptr_cell_pp_caller_no_null`, `fnptr_cell_pp_under_reads`; `fnptr_cell_global_contract` and its two
twins; `fnptr_cell_reject_const_struct_global`; `fnptr_pred_two_callbacks`, `fnptr_pred_contract`, `fnptr_pred_guarded` pairs;
`fnptr_cell_param_address` pair.
Do not drop: `rule-c/`, `reject_pp_types`, the static-initializer implementers and designators, `store_impl`, `static_clobber`,
`pred_call_no_clause` and `_fold_null`.

## Regenerating
`python3 -I $S/test-mutator-d/gen.py` writes every file and computes each `@ L<n>` from the `// <- here` marker (remove
`part-c/tests/` first; hand edits are overwritten). `test-mutator-d/table.py` makes the table below.

## The files
`neg/` is `tests/memory/negative/`; "0076 item" is read from each `Pins:` line. An empty "unsure" cell is still a prediction.

| file (under part-c/tests/) | 0076 item | expected | twin | unsure why |
|---|---|---|---|---|
| cells: fnptr_cell_member_auto.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_member_auto_nulled.c | 9 | error null-dereference @ L24 | fnptr_cell_member_auto.c |  |
| cells: fnptr_cell_member_heap.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_member_heap_uninit.c | 9 | error uninitialized @ L22 | fnptr_cell_member_heap.c |  |
| cells: fnptr_cell_member_calloc.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_member_calloc_call.c | 9 | error null-dereference @ L22 | fnptr_cell_member_calloc.c |  |
| cells: neg/fnptr_cell_member_calloc_check.c | 9 | error check @ L22 | fnptr_cell_member_calloc.c |  |
| cells: fnptr_cell_zero_fill.c | 9 | verified |  |  |
| cells: fnptr_cell_zero_fill_empty.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_zero_fill_empty_call.c | 9 | error null-dereference @ L18 | fnptr_cell_zero_fill_empty.c |  |
| cells: neg/fnptr_cell_zero_fill_nested_call.c | 9 | error null-dereference @ L24 | fnptr_cell_zero_fill.c |  |
| cells: neg/fnptr_cell_zero_fill_omitted.c | 9 | error check @ L19 | fnptr_cell_zero_fill.c |  |
| cells: fnptr_cell_member_contract.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_member_contract_no_null.c | 9 | error null-dereference @ L19 | fnptr_cell_member_contract.c |  |
| cells: neg/fnptr_cell_member_contract_keeps.c | 9 | error postcondition @ L25 | fnptr_cell_member_contract.c |  |
| cells: fnptr_cell_member_atoms.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_member_atoms_reads_write.c | 9 | error permission @ L29 | fnptr_cell_member_atoms.c |  |
| cells: neg/fnptr_cell_member_atoms_wrong_fn.c | 9 | error postcondition @ L30 | fnptr_cell_member_atoms.c |  |
| cells: fnptr_cell_struct_copy.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_struct_copy_source.c | 9 | error null-dereference @ L25 | fnptr_cell_struct_copy.c |  |
| cells: fnptr_cell_struct_value.c | 9 | verified |  | a struct result holding a function pointer: result_rule's holds_fn may recurse into structures (Part R) |
| cells: neg/fnptr_cell_struct_value_zero.c | 9 | error precondition @ L24 | fnptr_cell_struct_value.c | as fnptr_cell_struct_value.c |
| cells: fnptr_cell_struct_nested.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_struct_nested_no_null.c | 9 | error null-dereference @ L23 | fnptr_cell_struct_nested.c |  |
| cells: fnptr_cell_member_address.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_member_address_nulls.c | 9 | error null-dereference @ L37 | fnptr_cell_member_address.c |  |
| cells: fnptr_cell_uninit_member.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_uninit_member_one_branch.c | 9 | error uninitialized @ L27 | fnptr_cell_uninit_member.c |  |
| cells: fnptr_cell_freed.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_freed_read.c | 9 | error lifetime @ L29 | fnptr_cell_freed.c | category (lifetime) and whether the row is at the read |
| cells: neg/fnptr_cell_freed_maker.c | 9 | error postcondition @ L25 | fnptr_cell_freed.c |  |
| cells: fnptr_cell_global_init.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_global_init_wrong_fn.c | 9 | error check @ L24 | fnptr_cell_global_init.c |  |
| cells: fnptr_cell_global_zero.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_global_zero_call.c | 9 | error null-dereference @ L14 | fnptr_cell_global_zero.c |  |
| cells: neg/fnptr_cell_global_zero_check.c | 9 | error check @ L14 | fnptr_cell_global_zero.c |  |
| cells: fnptr_cell_global_owns.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_global_owns_no_null.c | 9 | error null-dereference @ L16 | fnptr_cell_global_owns.c |  |
| cells: neg/fnptr_cell_global_owns_no_atom.c | 9 | error permission @ L19 | fnptr_cell_global_owns.c |  |
| cells: fnptr_cell_global_struct.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_global_struct_zero_call.c | 9 | error null-dereference @ L19 | fnptr_cell_global_struct.c |  |
| cells: fnptr_cell_global_extern_init.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_global_extern_init_check.c | 9 | error check @ L20 | fnptr_cell_global_extern_init.c |  |
| cells: neg/fnptr_cell_global_extern_unknown.cpp | 9 | error null-dereference @ L19 | fnptr_cell_global_extern_init.c |  |
| cells: fnptr_cell_global_unknown.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_global_unknown_unguarded.c | 9 | error null-dereference @ L14 | fnptr_cell_global_unknown.c |  |
| cells: fnptr_cell_global_contract.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_global_contract_requires.c | 9 | error precondition @ L25 | fnptr_cell_global_contract.c |  |
| cells: neg/fnptr_cell_global_contract_ensures.c | 9 | error check @ L26 | fnptr_cell_global_contract.c |  |
| cells: fnptr_cell_global_address.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_global_address_nulls.c | 9 | error null-dereference @ L27 | fnptr_cell_global_address.c |  |
| cells: fnptr_cell_global_init_impl.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_global_init_impl_bad.c | 9 | error function-type:postcondition @ L20 | fnptr_cell_global_init_impl.c |  |
| cells: neg/fnptr_cell_global_init_impl_struct_bad.c | 9 | error function-type:precondition @ L26 | fnptr_cell_global_init_impl.c |  |
| cells: neg/fnptr_cell_static_init_impl_bad.c | 9 | error function-type:postcondition @ L22 | fnptr_cell_global_init_impl.c |  |
| cells: fnptr_cell_store_impl.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_store_impl_member_bad.c | 9 | error function-type:precondition @ L26 | fnptr_cell_store_impl.c |  |
| cells: neg/fnptr_cell_store_impl_through_bad.c | 9 | error function-type:precondition @ L23 | fnptr_cell_store_impl.c |  |
| cells: fnptr_cell_static_local.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_static_local_unguarded.c | 9 | error null-dereference @ L18 | fnptr_cell_static_local.c |  |
| cells: fnptr_cell_static_clobber_internal.c | 8 | verified |  |  |
| cells: neg/fnptr_cell_static_clobber_exported.c | 8 | error null-dereference @ L21 | fnptr_cell_static_clobber_internal.c |  |
| cells: neg/fnptr_cell_static_clobber_declared.c | 8 | error null-dereference @ L23 | fnptr_cell_static_clobber_internal.c |  |
| cells: fnptr_cell_pp.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_pp_no_null.c | 9 | error null-dereference @ L14 | fnptr_cell_pp.c | the caller passes `&p` with null: the callee's row only |
| cells: neg/fnptr_cell_pp_write_null.c | 9 | error postcondition @ L20 | fnptr_cell_pp.c |  |
| cells: neg/fnptr_cell_pp_caller_no_null.c | 9 | error precondition @ L20 | fnptr_cell_pp.c |  |
| cells: neg/fnptr_cell_pp_under_reads.c | 9 | error permission @ L19 | fnptr_cell_pp.c |  |
| cells: fnptr_cell_address_taken.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_address_taken_nulled.c | 9 | error null-dereference @ L20 | fnptr_cell_address_taken.c |  |
| cells: neg/fnptr_cell_address_taken_uninit.c | 9 | error uninitialized @ L14 | fnptr_cell_address_taken.c |  |
| cells: fnptr_cell_param_address.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_param_address_no_install.c | 9 | error null-dereference @ L13 | fnptr_cell_param_address.c |  |
| cells: fnptr_cell_tutorial.c | 9 and 1 | verified |  |  |
| cells: neg/fnptr_cell_tutorial_handler_adds_two.c | 5 | error function-type:postcondition @ L30 | fnptr_cell_tutorial.c |  |
| cells: neg/fnptr_cell_tutorial_no_null.c | 6 | error null-dereference @ L23 | fnptr_cell_tutorial.c |  |
| cells: neg/fnptr_cell_tutorial_state_max.c | 6 | error precondition @ L23 | fnptr_cell_tutorial.c |  |
| cells: fnptr_cell_self_struct.c | 9 | verified |  | a plain type gives no atom for `self`: passing it must need none |
| cells: neg/fnptr_cell_self_struct_no_null.c | 9 | error null-dereference @ L23 | fnptr_cell_self_struct.c |  |
| cells: fnptr_cell_loop.c | 9 | verified |  |  |
| cells: neg/fnptr_cell_loop_nulled.c | 9 | error invariant-preserved @ L25 | fnptr_cell_loop.c | invariant-preserved at the invariant line, not at the call |
| cells: neg/fnptr_cell_reject_recursion_member.c | 7 | rejected cerastes-function_pointer_recursion @ L26 | fnptr_cell_self_struct.c |  |
| cells: neg/fnptr_cell_reject_recursion_global.c | 7 | rejected cerastes-function_pointer_recursion @ L12 | fnptr_cell_global_init.c |  |
| cells: fnptr_cell_types_same.c | 3 | verified |  |  |
| cells: neg/fnptr_cell_types_same_wrong.c | 1 | error check @ L25 | fnptr_cell_types_same.c |  |
| cells: neg/fnptr_cell_reject_member_types.c | 3 | rejected cerastes-unsupported_expression @ L24; rejected cerastes-unsupported_expression @ L32; rejected cerastes-unsupported_expression @ L39 | fnptr_cell_types_same.c |  |
| cells: neg/fnptr_cell_reject_pp_types.c | 3 | rejected cerastes-unsupported_expression @ L24; rejected cerastes-unsupported_expression @ L30; rejected cerastes-unsupported_expression @ L42; rejected cerastes-unsupported_expression @ L50 | fnptr_cell_types_same.c | the tag; `annotation_mismatch` or `unsupported_type` would also be a sound refusal, a verified run would not |
| cells: neg/fnptr_cell_reject_redeclared.c | 1 | rejected cerastes-annotation_mismatch @ L15; rejected cerastes-annotation_mismatch @ L18 | fnptr_cell_global_init.c | whether the second declaration or the definition is the line named |
| cells: neg/fnptr_cell_reject_block_extern_type.c | 1 | rejected cerastes-annotation_mismatch @ L19 | fnptr_block_extern.c |  |
| cells: fnptr_block_extern.c | 1 and 9 | verified |  |  |
| cells: neg/fnptr_block_extern_no_null.c | 6 and 9 | error null-dereference @ L24 | fnptr_block_extern.c |  |
| cells: neg/fnptr_reject_block_extern_no_definition.c | - | rejected cerastes-unsupported_declaration @ L12 | fnptr_block_extern.c |  |
| cells: neg/fnptr_cell_reject_const_global.c | Not built | rejected cerastes-unsupported_type @ L15 | fnptr_cell_global_init.c | the tag: today's text for a `const` pointer global is 'a pointer global variable', `unsupported_type` |
| cells: neg/fnptr_cell_reject_const_static_local.c | Not built | rejected cerastes-unsupported_declaration @ L17 | fnptr_cell_static_local.c |  |
| cells: neg/fnptr_cell_reject_const_member.c | Not built | rejected cerastes-unsupported_declaration @ L16 | fnptr_cell_member_auto.c |  |
| cells: neg/fnptr_cell_reject_const_struct_global.c | Not built | rejected cerastes-unsupported_declaration @ L20 | fnptr_cell_global_struct.c |  |
| cells: neg/fnptr_cell_reject_global_main.c | Not built | rejected cerastes-unsupported_expression @ L13 | fnptr_cell_global_init.c |  |
| cells: neg/fnptr_cell_reject_global_signature.c | 4 | rejected cerastes-unsupported_expression @ L17; rejected cerastes-unsupported_expression @ L23 | fnptr_cell_global_init.c |  |
| cells: neg/fnptr_cell_reject_global_noreturn.c | Not built | rejected cerastes-unsupported_expression @ L17 | fnptr_cell_global_init.c | how the fixture is spelled beside record 0075's noreturn rules |
| cells: neg/fnptr_cell_reject_global_pure.c | Not built | rejected cerastes-spec_call_in_code @ L15 | fnptr_cell_global_init.c |  |
| cells: neg/fnptr_cell_reject_member_arithmetic.c | 2 | rejected cerastes-unsupported_expression @ L17; rejected cerastes-unsupported_expression @ L22 | fnptr_cell_member_contract.c |  |
| cells: neg/fnptr_cell_reject_member_increment.c | 2 | rejected cerastes-unsupported_expression @ L20 | fnptr_cell_member_contract.c |  |
| cells: neg/fnptr_cell_reject_counted_heap.c | Not built | rejected cerastes-unsupported_expression @ L16 | fnptr_cell_pp.c | the tag; as `reject_malloc_count_pointer.c` |
| cells: neg/fnptr_cell_reject_marker_global.c | Not built | rejected cerastes-unsupported_annotation @ L10 | fnptr_cell_global_init.c | the tag, as `reject_owning_global_function_pointer.c` |
| rule-c: fnptr_cell_static_other_type.c | 8 | verified |  | two structures with two tags are two types whatever their members; K ** results are Part C by my reading (an object pointer, not a function pointer) |
| rule-c: neg/fnptr_cell_static_other_type_wrong.c | 8 | error null-dereference @ L22 | fnptr_cell_static_other_type.c |  |
| rule-c: neg/fnptr_cell_static_reject_contract_types.c | 8 | rejected cerastes-unsupported_declaration @ L22 | fnptr_cell_static_other_type.c |  |
| rule-c: neg/fnptr_cell_static_reject_contract_and_plain.c | 8 | rejected cerastes-unsupported_declaration @ L24 | fnptr_cell_static_other_type.c |  |
| rule-c: neg/fnptr_cell_static_reject_struct_member.c | 8 | rejected cerastes-unsupported_declaration @ L30 | fnptr_cell_static_other_type.c |  |
| rule-c: neg/fnptr_cell_static_reject_member_of_other.c | 8 | rejected cerastes-unsupported_declaration @ L27 | fnptr_cell_static_other_type.c |  |
| rule-c: neg/fnptr_cell_static_reject_enum_result.c | 8 | rejected cerastes-unsupported_declaration @ L21 | fnptr_cell_static_other_type.c |  |
| rule-c: neg/fnptr_cell_static_reject_struct_parameter.c | 8 | rejected cerastes-unsupported_declaration @ L27 | fnptr_cell_static_other_type.c |  |
| rule-c: neg/fnptr_cell_static_reject_enum_parameter.c | 8 | rejected cerastes-unsupported_declaration @ L21 | fnptr_cell_static_other_type.c |  |
| rule-c: neg/fnptr_cell_static_reject_unprototyped.c | 8 | rejected cerastes-unsupported_declaration @ L19 | fnptr_cell_static_other_type.c | whether the rule reads this far; the alternative is the positive twin, which it is not |
| pred-722b: fnptr_pred_call.c | 9 | verified |  |  |
| pred-722b: neg/fnptr_pred_call_fold_null.c | 9 | error fold @ L34 | fnptr_pred_call.c |  |
| pred-722b: neg/fnptr_pred_call_refold_null.c | 9 | error fold @ L32 | fnptr_pred_call.c |  |
| pred-722b: neg/fnptr_pred_call_no_clause.c | 9 | error null-dereference @ L25 | fnptr_pred_call.c |  |
| pred-722b: neg/fnptr_pred_call_uninit.c | 9 | error uninitialized @ L33 | fnptr_pred_call.c | category of fold over an unwritten member |
| pred-722b: neg/fnptr_pred_call_calloc.c | 9 | error fold @ L33 | fnptr_pred_call.c |  |
| pred-722b: neg/fnptr_pred_call_leak.c | 9 | error leak @ L29 | fnptr_pred_call.c | leak line (closing brace, as pred_* leak tests) |
| pred-722b: fnptr_pred_guarded.c | 9 | verified |  |  |
| pred-722b: neg/fnptr_pred_guarded_no_clause.c | 9 | error null-dereference @ L27 | fnptr_pred_guarded.c |  |
| pred-722b: fnptr_pred_two_callbacks.c | 9 | verified |  |  |
| pred-722b: neg/fnptr_pred_two_callbacks_one_clause.c | 9 | error null-dereference @ L26 | fnptr_pred_two_callbacks.c |  |
| pred-722b: fnptr_pred_contract.c | 9 | verified |  |  |
| pred-722b: neg/fnptr_pred_contract_wrong.c | 9 | error check @ L28 | fnptr_pred_contract.c |  |
| pred-722b: fnptr_pred_getter.c | 9 | verified |  | il-analyst's risk 2: getter over a predicate with a clause may be refused today (plain()) |
| pred-722b: neg/fnptr_pred_getter_wrong.c | 9 | error postcondition @ L33 | fnptr_pred_getter.c | as fnptr_pred_getter.c |
| pred-722b: fnptr_pred_list.c | 9 | verified |  |  |
| pred-722b: neg/fnptr_pred_list_fold_null.c | 9 | error fold @ L31 | fnptr_pred_list.c |  |
| pred-722b: neg/fnptr_pred_reject_clause_equal_null.c | 9 | rejected cerastes-predicate @ L20 | fnptr_pred_call.c | the line and tag, record 0070 item 1's one `predicate` diagnostic |
| pred-722b: neg/fnptr_pred_reject_clause_designator.c | 9 | rejected cerastes-predicate @ L20 | fnptr_pred_call.c | as the `== NULL` pin |
| pred-722b: neg/fnptr_pred_reject_clause_bare.c | 9 | rejected cerastes-predicate @ L20 | fnptr_pred_call.c | the front end may give the same node as `!= 0`, in which case accepting it is sound and this pin goes |
| pred-722b: neg/fnptr_pred_reject_getter_reads_callback.c | 9 | rejected cerastes-unsupported_annotation @ L34 | fnptr_pred_call.c | the tag |
