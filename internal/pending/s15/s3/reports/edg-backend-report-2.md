# edg-backend report 2: Parts A and Z in the encoder (Steps A to F); proof of the tree still to come (report 3)

**Outcome: Steps A to F built in `src/backend/encode.cpp` + `internal/encoding.md`; the keep-written hunk applied verbatim. Builds with no warning.** No counsel call. All claims [R] (no Silicon; the no-Silicon hook) unless marked.

## Functions touched (encode.cpp)
- New: `is_const_array_any_depth`, `ConstShape`/`const_array_shape`, `pointer_cells_only`, `const_array_accepted`, `const_element_struct_reason`, `const_array_element_reason`, `const_aggregate_member_ok`, `row_of_cells`, `vir_holds_pointer`, `array_values_read`, `new_ro_shape`, `ro_root_of_address`, `ro_new_array_of_address`, `ro_new_array_root`, `register_ro_read_through`, `folded_const_path`, `folded_fn_cell`, `sizeof_literal_ok`, `parenthesized_macro_is_literal`.
- Changed: `const_array_gate`, `array_vtype` (const_ok to rows), `array_type_reason` (lost `size_operand`), `row_pointer_vtype`, `global_array_vtype`, `encode_named_variable`, `static_local_decl`, `declaration()` (gate, freeze), `const_struct_reason`, `const_struct_refusal`, `const_static_struct_reason`, `encode_read_only_global`, `read_{array,matrix,struct_array,deep_array}_global_init`, `ro_struct_of_address`, `ro_struct_address_ok`, `ro_block_of_address`, `ro_element_base`, `row_decay` (site check), `member_read`, `subscript_read`, `conversion`, `pointees_differ_only_in_const`, `expr_node`, `fn_table_element`, `reject_uncomputable_sizeof`, `array_of_integers`, the three `register_const_cell_address` deref callers. `bound_constexpr_array`: the hunk only.
- NOT touched of common.md's M4.5e3 list: `contract_element_address`, `element_base`, `subscript_address`, `member_array_decay`, `reject_named_array_in_contract`, `application`, `forall_*`. Of the S18/keep-written list: `contract_variable`, `contract_type`, `contract_expr`, `walk_contract_attribute`, `string_array_elems` untouched.

## Where a `GlobalAddr` of a new-shape block is made (existing sites, now reached by new types)
`element_base` (code reads and places), `contract_element_address` / `contract_place_address_raw` (contract reads), `array_decay` (`T`, `M`), `place_address` / `address_of` (struct `&g`, members), `ro_leaf_value` (a pointer cell's target, never a read-only block), `address_constant` (through the recorded expression). `address_target` refuses a read-only target as before.

## Refused forms (text)
- cube: "`T` (a `const` array of three or more dimensions: M8, record 0078 item 7)" (unsupported_type).
- element structure with a matrix member at static storage: the existing depth text; an array of structures or rows inside: the existing "does not stand directly" text; an array of function pointers inside an element or the rest: "an element structure with an array member of function pointers or of another type (M8, record 0078 item 7)" (all unsupported_type).
- string table, `volatile`/`_Atomic`, external-linkage no-initializer: the OLD gate text, byte for byte. `const` struct of static storage with a function-pointer array member: item 5's text.
- addresses outside the closed site list: the old "address of the `const` array/structure" texts; `&T[i] == NULL`, `&T[i].x == NULL` refused.
- folded reads: "an element, or a member of one, of the `const` array/structure `X` in a constant expression whose index is not a literal constant inside it / before its initializer is read (...: M8, record 0078 item 7)".

## Where test-mutator's drafts differ (his drafts, my build; all fail closed; list in S/edg-backend/drafts/out.txt)
1. `const_arr_header.c`: `r == htab[1].hi` in an external function's contract is refused (question 841: a member of an element is a new shape). The draft predicted verified. **Decision for you** if you read 841 otherwise (the narrow one is built).
2. `const_arr_{local_ptr,member_ptr,ptr}.c`, `struct_member_arrays.c`, `ptr_vacuity.c` (c23): the C front end folds `q[0] == &x` whole; its written tree takes `&x` in a constant context: refused (session 2's limit for `g.to == &cell`). Read the cell into a local.
3. `const_arr_row_param.c` L31: a local `const int (*p)[3] = C;` is a pointer-to-row local (M8, mutable too): use a parameter.
4. `reject_element.c`: tag is unsupported_type (the reader's own depth/shape refusals), not unsupported_declaration. `reject_member_fnptr.c`: a second error at L24, as on the base. `reject_owns_lend.c`: `free((void *)M)` is refused by the encoder (pointer to a row) before check.cpp's L38/L43 refusals; split it. `reject_case.c` L33: `(void)m;` extra refusal (row pointer).
5. `sizeof_string_reject_names.c` L25: `sizeof(MSG)` is ACCEPTED (your ruling 5): move it to the positive.

## Other limits
`static_assert(sizeof("abc") == 4)` stays refused (its own path, record 0024 item 6): say if it is to be built. A `const` static struct element copied by a LITERAL index in a C automatic initializer (`struct In c = G.v[1];`, element with an array member) is folded by the front end into a brace-less aggregate: refused (a mutable one is refused too, another text). Pointer-cell arrays are read after all globals: a C++ namespace-scope constant expression over one is refused.

## Forms new on C++ bounds (bounds-table.md)
See S/edg-backend/bounds-table.md: with the hunk only a one-dimensional const/constexpr int array (also through `using Arr = const int[2]`, newly) is a bound; matrix, bool, enum refused at the bound; every 1614 shape refused.
