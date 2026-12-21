# test-mutator report 1 (M4.7 session 1): the flips' lists by rule

## Outcome
The rules give the lists below. **Five findings that the plan's F1 to F7 do not cover** (1 is a certain flip; 2 to 5 are
ways Part A or later can change an existing expect line). No test was edited; no verifier run. F6 and F7 are empty.
[R] = read in output/code this session; [I] = inferred.

## Findings for the orchestrator
1. **Missed flip (Part C).** `tests/memory/negative/forall_reject_form_pointer_global.c` expects
   `unsupported_type @ L17` (the global `bool (*gfp)(int, const int *, int) = other;`) and `forall_function @ L20` [R].
   When globals of function pointer type are accepted (item 9), the L17 line goes [I]; L20 stays. It is in no F group.
   What I would do: add it to F4 (drop the L17 line, rewrite the header's "No C shape reaches ..." text).
2. **F5 is filed under the wrong part, and it is not an array case.** `range_reject_function_pointer.c` is
   `cerastes_owns_range(p, n)` on ONE function pointer parameter `void (*p)(void)`; its `unsupported_type @ L9` comes
   from the signature reader (`check_signature` -> `reject_type`, `enc` about 7188) [R]. **Part A** accepts that
   parameter, so the line or category changes in session 2, not Part R [I]. It must stay rejected for ever (not a
   range over `K **`). Decide: F5 moves to Part A with the new expect taken from the code's refusal (at L10, the
   contract line, I expect), or Part A keeps the refusal at L9 for a function pointer named by a range atom.
3. **The lemma pin needs a Part A requirement.** `lemma_reject_function_pointer_parameter.c` (F2 "keeps its line",
   `unsupported_type @ L10`): today `check_signature` rejects the type first; `lemma_signature_rules` runs after it
   (`enc:10093`, `10098`) and its fall-through for a pointer to a routine is `refuse_ghost` = category `ghost`
   (`enc:33824`, `33762`, `33399`) [R]. Once the signature reader accepts function pointers the pin reports `ghost`
   unless `routine_vtype` (`enc:6119`) still refuses them for spec-only routines with `unsupported_type`.
4. **pure / predicate / getter signatures must refuse the new kind themselves** (`enc:11614`, `12942`, `23725`: they
   only test `!pt.ok`) [R], with the text "a type a contract cannot hold" (`pure_function` / `unsupported_annotation`
   as today). Existing pins that depend on it: `seq_lookalike_const.c`, `seq_noexcept_lookalike.c`,
   `seq_wur_lookalike.c` (`pure_function @ L11`, a `pure` function with a function pointer parameter; their parameter
   type has a pointer to an incomplete struct, so K may be refused anyway [I]).
5. **"A marker or `owning` in a function type's parameter list, once the type is used" must mean used as a POINTER's
   type.** Nine existing tests declare a function THROUGH a marked function typedef (`fn_t init;`) and must not change:
   `init_typedef.c`, `owning_typedef.c`, `owning_typedef_twice.c` (verified), `init_typedef_missing_write.c`,
   `owning_typedef_null.c`, `owning_typedef_twice_null.c` (error lines), `reject_marker_typedef_mismatch.c`,
   `reject_owning_typedef_mismatch.c`, `reject_owning_typedef_order_mismatch.c` (all under `tests/memory[/negative]`) [R].
   And the new refusal behind `reject_not_invalidating_typedef_used.c` (F2, same line) must be category
   `unsupported_type`.
Also for Part A: `ptr_arith_reject_pointee{,_add}.c` rely on the arithmetic check on the operand's IL type
(`enc:3053`) running before the cast to `fn *` is read [R code, I order]; `seq_reject_operators.c:56` (`s(0)`) relies on
`seq_shape` before the indirect-call path (the plan says so).
6. **F1 gap in §1:** F1 sends `encode.cpp:44312` ("a function type with an array parameter: M4.7") to a home, but §1's
   "Not built" does not list that form and record 0063 line 115 says "(function types: M4.7)" [R]. Record 0076 should
   list it (M8). Its pin `tests/scalar/negative/reject_typedef_function_array_param.c` (expect unchanged) refuses the
   typedef where it is declared.

## F1 (Commit R): `grep -rn 'M4\.7' src/ tests/ doc/ include/ scripts/` = 27 lines; doc/, include/, scripts/ none [R]

Reword (the row does not build the form):

| Where | Old -> new |
|---|---|
| `src/backend/encode.cpp:7638`, `:26165` | `(a pointer to a function: M4.7)` -> `(a pointer to a function: M8)` |
| `:32261`, `:32440` | `` `void *` objects: M4.7, M8 `` -> `` `void *` objects: M8 `` |
| `:43609`, `:43659` | `a pointer to a function: M4.7;` -> `a pointer to a function: M8;` |
| `:44312` | `a function type with an array parameter: M4.7;` -> `...: M8;` (finding 6) |

Test comment lines (all under `tests/memory/negative/`, line 4 unless said):

| File | Old -> new |
|---|---|
| `reject_void_pointer_param.c`, `reject_free_null.c`, `reject_malloc_truth_test.c`, `reject_free_malloc.c` | `(M4.7, M8)` -> `(M8)` |
| `reject_malloc_discarded.c:6`, `reject_malloc_discarded_glibc.c:6` | `(M4.7, M8)` -> `(M8)` |
| `global_void_pointer.c` | `(M4.7 and M8: record ...` -> `(M8: record ...` |
| `reject_struct_void_pointer_member.c`, `reject_void_pointer.c` | `M4.7 and M8` -> `M8` |
| `reject_void_to_int_pointer.c:5` | `M4.7 and M8` -> `M8` (`M4.5d2a` on the same line stays) |
| `reject_owning_function_pointer.c`, `reject_owning_global_function_pointer.c`, `reject_owning_field_function_pointer.c` | `(M4.7)` -> `(M8)` |
| `reject_marked_field_function_pointer.c` | `(M4.7)` -> `(M8)` |
| `reject_marker_function_pointer.c`, `reject_not_invalidating_function_pointer.c` | `(M4.7 owns function pointers)` -> `(M8)` |
| `reject_not_invalidating_typedef_used.c` | `(M4.7)` -> `(M8)` |

Keep `M4.7` (a later part builds the form): `encode.cpp:17036` ("the address of a function", static initializers,
Part C), `:43782` (function pointer member, Part C), `reject_struct_function_pointer_member.c:4` (retired by Part C).

No expect line or golden contains the text [R: grep of tests/]; proof by `rejections.py --base` + `rejtexts.py`.

## F2 to F7

| Group | Rule | Files and verdict |
|---|---|---|
| F2 (A) | `astscan.py` rows of function pointer declarations | retired: `tests/scalar/negative/reject_function_pointer.c` (`unsupported_type @ L7`). Keep: `reject_marker_function_pointer.c` L7, `reject_owning_function_pointer.c` L8, `reject_not_invalidating_function_pointer.c` L8 (`unsupported_annotation`, the marker check), `lemma_reject_function_pointer_parameter.c` (finding 3), `ptr_arith_reject_pointee{,_add}.c`, `ptr_step_reject_pointee.c` (row pointers only, no function pointer), `reject_not_invalidating_typedef_used.c` L10 (new text, finding 5) |
| F3 (B) | typedef/using lines with `CERASTES_`/`[[cerastes` | `requires_on_typedef.cpp` -> positive; `requires_on_alias.cpp`, `requires_on_function_pointer.cpp` keep. No other contract on a typedef (the other 11 hits are marker typedefs: finding 5). `nested_declarator_requires/_reference.cpp`, `ensures_binder_nested_declarator.cpp` are `using`/nested function declarators: not typedef declarators, keep |
| F4 (C) | `astscan.py` `FieldDecl`/global `VarDecl` rows | retired: `reject_struct_function_pointer_member.c`. Keep: `reject_owning_field_function_pointer.c`, `reject_marked_field_function_pointer.c`, `reject_owning_global_function_pointer.c`. **Add: finding 1** |
| F5 (R) | `ParmVarDecl` rows in files with a range atom | `range_reject_function_pointer.c` (finding 2) |
| F6 (N1) | `instscan.py`: instance/getter arguments that load | **none refuses exactly item 13's form.** The only `*x` argument is `pred_get_reject_apply_argument_forms.c:34` (`cell_value(*pp)` under `reads(*pp)`, no instance held): still refused. The four named pins keep (none has `*n` with `owns(*n)`) |
| F7 (N2) | `atomscan.py`: `&` arguments of a callee holding an instance | **none.** `pred_reject_call_address_taken_argument.c` is not item 17's form (argument `d` by value; `&d` is stored in `pd`): keeps. `own_list_unfold_addr_taken.c`, `own_list_store_through_alias.c`, `own_list_reject_unfold_address_taken.c`, `own_list_reject_invariant_variables.c`, `pred_loop_reject_cell_*.c` keep (the address is used otherwise, or a loop) |

## The sweep beyond the rules
`astscan.py 4` (clang-21 AST of 9678 `.c`/`.cpp` under tests/ and doc examples; 10 did not parse, all
`lit_*has_include_sys*` files whose text has no function pointer), `textscan.py` (text, annotation arguments),
`instscan.py`, `atomscan.py`, all in `build/m4.7/s1/test-mutator/`, outputs `*.tsv` there. Run from the worktree root.
- **No doc example** has a function pointer type, designator value, indirect call or typedef contract [R].
- Designators used as values in code: only quantifier functions (`cerastes_forall(f, ...)` in annotations and in `pure`
  bodies, refused or accepted by the quantifier reader as today) and front-end-refused `spec_*`/`old_address_*` files.
- Indirect calls: only `seq_reject_operators.c:56` and front-end-refused `spec_*` files.
- Not affected (front-end errors, goldens of the front end, member pointers, false positives): the rest of the list
  below.
- Pages: no page names M4.7. `doc/.../verifying.adoc:1541` lists "function pointers" as not supported (changes at
  Part A, with the other function pointer sentences of annotations.adoc 502/580/604/649/1437 and memory.adoc
  1488/1517 to be re-read in Part D).
- Comments that go stale at a retirement: `seq_lookalike_const.c:4` cites `reject_function_pointer.c`;
  `reject_owning_field_function_pointer.c:4` cites the member pin's "collision".

## Appendix: every file the scans hit (expect lines unchanged unless named above)
- `tests/annotations/contracts/returns_function_pointer.cpp`: golden;native-ok;
- `tests/annotations/header/cerastes_h.cpp`: golden;native-ok;
- `tests/annotations/negative/annotation_on_lambda_member_initializer.cpp`: frontend-error cerastes-annotation_on_lambda @ L11;native-ok;
- `tests/annotations/negative/ensures_binder_nested_declarator.cpp`: frontend-error attr_result_name_not_allowed @ L13;native-ok;
- `tests/annotations/negative/ghost_reject_use_argument.c`: rejected spec_only_name_in_code @ L17;
- `tests/annotations/negative/lemma_reject_function_pointer_parameter.c`: rejected cerastes-unsupported_type @ L10;native-ok;
- `tests/annotations/negative/nested_declarator_reference.cpp`: frontend-error wrong_entity_for_attribute @ L15;native-ok;
- `tests/annotations/negative/nested_declarator_requires.cpp`: frontend-error wrong_entity_for_attribute @ L11;native-ok;
- `tests/annotations/negative/old_address_in_pure_body.cpp`: frontend-error cerastes-old_outside_ensures @ L25;native-ok;
- `tests/annotations/negative/pp_system_paste_middle.c`: rejected cerastes-preprocessor_state_change @ L9;native-ok;
- `tests/annotations/negative/requires_on_alias.cpp`: frontend-error wrong_entity_for_attribute @ L8;native-ok;
- `tests/annotations/negative/requires_on_function_pointer.cpp`: frontend-error wrong_entity_for_attribute @ L8;native-ok;
- `tests/annotations/negative/requires_on_typedef.cpp`: frontend-error wrong_entity_for_attribute @ L8;native-ok;
- `tests/annotations/negative/seq_class_reject_sizeof_member_pointer.cpp`: rejected cerastes-sequence @ L17;rejected cerastes-sequence @ L22;rejected cerastes-sequence @ L27;native-ok;
- `tests/annotations/negative/seq_redeclared_before_code.c`: rejected cerastes-spec_call_in_code @ L18;rejected cerastes-spec_call_in_code @ L18;
- `tests/annotations/negative/seq_reject_operators.c`: rejected cerastes-sequence @ L20;rejected cerastes-sequence @ L26;rejected cerastes-sequence @ L32;rejected cerastes-sequence @ L38;rejected cerastes-sequence @ L44;rejected cerastes-sequence @ L50;rejected cerastes-sequence @ L56;rejected cerastes-sequence @ L62;frontend-warning nonobject_pointer_arithmetic @ L20;
- `tests/annotations/negative/spec_address_constexpr_variable.cpp`: frontend-error cerastes-spec_call_in_code @ L14;frontend-error cerastes-spec_call_in_code @ L15;native-ok;
- `tests/annotations/negative/spec_address_of_old_constexpr.cpp`: frontend-error cerastes-spec_call_in_code @ L13;native-ok;
- `tests/annotations/negative/spec_address_static_member.cpp`: frontend-error cerastes-spec_call_in_code @ L14;frontend-error cerastes-spec_call_in_code @ L15;native-ok;
- `tests/annotations/negative/spec_address_template_argument.cpp`: frontend-error cerastes-spec_call_in_code @ L14;frontend-error cerastes-spec_call_in_code @ L15;native-ok;
- `tests/annotations/negative/spec_call_address_taken.cpp`: frontend-error cerastes-spec_call_in_code @ L13;native-ok;
- `tests/annotations/negative/spec_call_function_template_argument.cpp`: frontend-error cerastes-spec_call_in_code @ L20;native-ok;
- `tests/annotations/negative/spec_call_member_pointer.cpp`: frontend-error cerastes-spec_call_in_code @ L18;native-ok;
- `tests/annotations/negative/spec_call_member_pointer_local.cpp`: frontend-error cerastes-spec_call_in_code @ L20;native-ok;
- `tests/annotations/negative/spec_call_member_pointer_template_argument.cpp`: frontend-error cerastes-spec_call_in_code @ L20;native-ok;
- `tests/annotations/regressions/user_forall_in_template.cpp`: golden;native-ok;
- `tests/il/contrast/alias_attribute.cpp`: golden;
- `tests/il/walker/function_type_attributes.cpp`: golden;
- `tests/memory/init_typedef.c`: verified;native-ok;
- `tests/memory/negative/forall_not_reject_pure_body.c`: rejected cerastes-unsupported_annotation @ L17;
- `tests/memory/negative/forall_reject_form_cast.c`: rejected cerastes-forall_function @ L20;
- `tests/memory/negative/forall_reject_form_pointer_global.c`: rejected cerastes-unsupported_type @ L17;rejected cerastes-forall_function @ L20;
- `tests/memory/negative/forall_reject_nested.c`: rejected cerastes-unsupported_annotation @ L20;
- `tests/memory/negative/init_typedef_missing_write.c`: error postcondition @ L15;
- `tests/memory/negative/lit_reject_macro_command_line_arg.c`: rejected cerastes-string @ L24;
- `tests/memory/negative/owning_typedef_null.c`: error null-dereference @ L13;
- `tests/memory/negative/owning_typedef_twice_null.c`: error null-dereference @ L14;
- `tests/memory/negative/ptr_arith_reject_pointee.c`: rejected cerastes-unsupported_expression @ L16;rejected cerastes-unsupported_type @ L21;rejected cerastes-unsupported_expression @ L27;frontend-warning nonobject_pointer_arithmetic @ L16;
- `tests/memory/negative/ptr_arith_reject_pointee_add.c`: rejected cerastes-unsupported_expression @ L15;rejected cerastes-unsupported_expression @ L20;frontend-warning nonobject_pointer_arithmetic @ L15;frontend-warning nonobject_pointer_arithmetic @ L20;
- `tests/memory/negative/range_reject_function_pointer.c`: rejected cerastes-unsupported_type @ L9;
- `tests/memory/negative/reject_marked_field_function_pointer.c`: rejected cerastes-unsupported_annotation @ L9;
- `tests/memory/negative/reject_marker_function_pointer.c`: rejected cerastes-unsupported_annotation @ L7;
- `tests/memory/negative/reject_marker_typedef_mismatch.c`: rejected cerastes-annotation_mismatch @ L10;
- `tests/memory/negative/reject_not_invalidating_function_pointer.c`: rejected cerastes-unsupported_annotation @ L8;
- `tests/memory/negative/reject_not_invalidating_typedef_used.c`: rejected cerastes-unsupported_type @ L10;
- `tests/memory/negative/reject_owning_field_function_pointer.c`: rejected cerastes-unsupported_annotation @ L9;
- `tests/memory/negative/reject_owning_function_pointer.c`: rejected cerastes-unsupported_annotation @ L8;
- `tests/memory/negative/reject_owning_global_function_pointer.c`: rejected cerastes-unsupported_annotation @ L9;
- `tests/memory/negative/reject_owning_typedef_mismatch.c`: rejected cerastes-annotation_mismatch @ L11;
- `tests/memory/negative/reject_owning_typedef_order_mismatch.c`: rejected cerastes-annotation_mismatch @ L9;
- `tests/memory/negative/reject_pure_body_forall.c`: rejected cerastes-unsupported_annotation @ L16;
- `tests/memory/negative/reject_struct_function_pointer_member.c`: rejected cerastes-unsupported_declaration @ L8;
- `tests/memory/negative/str_reject_strlen_in_pure.c`: rejected cerastes-unsupported_annotation @ L12;
- `tests/memory/not_invalidating_typedef_unused.c`: verified;native-ok;
- `tests/memory/owning_typedef.c`: verified;native-ok;
- `tests/memory/owning_typedef_twice.c`: verified;native-ok;
- `tests/scalar/negative/reject_function_pointer.c`: rejected cerastes-unsupported_type @ L7;
- `tests/scalar/negative/reject_sizeof_vector.c`: rejected cerastes-unsupported_type @ L11;
- `tests/scalar/negative/reject_typedef_function_array_param.c`: rejected cerastes-unsupported_declaration @ L7;
- `tests/scalar/negative/reject_vector.c`: rejected cerastes-unsupported_type @ L10;
- `tests/vlibc/negative/string_src_memset_sizeof_function_type.c`: rejected cerastes-byte_range @ L14;
