# test-mutator report 3 (M4.7 session 4, step 3: Part C's tests)

## Outcome
**195 files are in `$S/part-c-tests/tests/` (54 positives, 141 in `negative/`: 74 `error`, 67 `rejected`), with `part-c-tests/FLIPS.txt`.
Nothing is in the tree, and no Silicon run was made: every outcome is a prediction.**

Checks [R]:
- `--check-headers` on a mirror (the tree plus the set, the flips' deletions applied; mirror removed): 12003 of 12003 ok, 0 orphan goldens,
  every positive has its `error` twin.
- `gcc-16` and `clang-21` `-fsyntax-only` in each of a file's modes (742 runs), positives with `-Wall -Wextra -Werror`: no error
  (`test-mutator/syntax.sh`). Every `@ L<n>` matches its `// <- here` line (`test-mutator/checkmarks.py`; its two remaining lines are meant:
  two rows at one line, and the kept `forall_function @ L20`).
- Front end only (`cerastes-fe`, frozen base1) on 12 of the added files whose forms I doubted, not on all: no diagnostic but the
  ghost-code one of the lemma pin. Session 3 ran it over its own files.

## For you (decide or pass on)
1. **A callback contract that owns its own structure cannot be written** [R]: `typedef void cb_fn(struct w *self) CERASTES_REQUIRES(cerastes_owns(*self));`
   before `struct w { cb_fn *cb; };` is a front-end error (`incomplete type`). C9.9 accepts it only "if the front end takes the contract": it does not,
   for any contract that reads `*self`. The pair uses `self != NULL`. This is the object-with-methods shape; the owner may care (M8 note at least).
2. **The `pure` reader takes a pointer to a pointer today** [R] (`int **pp` with `reads(*pp)` is accepted), so `int (**pp)(int)` reaches a body read
   once Part C's cells exist. edg-backend needs a refusal there; `fnptr_cell_reject_pure_read.c` pins it (one line, no use site: an unused `pure`
   function with a function-pointer *parameter* is ignored today, so a use-site refusal would not show).
3. **A user-visible false alarm by item 8** [I]: an exported function with two `static` local function pointers cannot call the second after calling
   the first (the call through a pointer counts as calling the owner). Session 3's `fnptr_cell_static_local.c` predicted `verified` for that; I made
   its owner `static`. For the page.
4. **C23 `auto` over a function pointer is accepted today** and keeps the contract type [R]; `decltype(f)` too. Refused today: C++ `auto`,
   `const auto`, `auto *`, `static auto`, `auto &`. 740 (a) is read as: all but `auto &` open (`fnptr_auto_forms_cpp.cpp`, separate so it can be dropped).
5. **`fnptr_cell_reject_predicate_member.c` is a pin that 722 (b)'s commit retires**: a flip to approve there.
6. `forall_reject_form_pointer_global.c`: I replaced the dropped `expect:` line by a comment line, so the kept `forall_function @ L20` does not move.

## What the set is
- **105 carried from session 3** (`cells/` and `rule-c/` of 114). Dropped 9: `global_contract` and its two twins, the `param_address` pair,
  `member_calloc_check`, `zero_fill_omitted`, `pp_caller_no_null`, `pp_under_reads`. **Kept against the report's drop list:** `zero_fill_empty` (the only
  C++ zero fill), `struct_nested` (C5 names `s.in.cb(x)`), `reject_const_struct_global` (C6 names it).
- **Changed in the carried ones:** `static_local` and its twin (item 3 above); `reject_pp_types` (its declared-only `take_plain` had no contract, which
  is a second diagnostic of its own; it has a body now).
- **Flips** (13 files; `FLIPS.txt` says which to delete and which to replace): F4's member pin; `fnptr_fence_global` (`permission @ L13`) and
  `_pointer_to_pointer` (`lifetime @ L11`); `fence_static_local`, `fence_address_taken`, `ext_reject_pointer_to_pointer` and `reject_auto_cpp` moved out of
  `negative/` as `verified`, program unchanged, each with a new `error` twin; `forall_reject_form_pointer_global` without its L17.
- **Added:** `K **`/`K ***` at every site and redeclarations at depth 2 and 3; tag redefinition (C23); byte copies and casts; arrays, ranges, counted
  heap; every `const` place of C6 that was missing; `volatile`/`_Atomic`; declared-only functions through `struct s *`, by value, `K **`, nested,
  and with a `static`-local initializer (cycle); implementers registered by a static initializer only (3, with control); `pure`, lemma, predicate,
  ghost, sequence, `decreases`; C5 sequencing; C++ `auto`; rule (C) in C++.
- **C9:** points 1, 3, 4, 5, 6 (`owning` pair and `ref_to_uninit` pair on `K **`), 8, 9. Not pinned: 11 (a stated limit; a test would freeze it).
- **Audit M S1:** five pairs `fnptr_join_*.c`, the auditor's programs with expectations from his c23 observations (c++20 not observed). `p8_bad`
  is changed: `p[i] = 0;` added before each lend, so his `uninitialized` rows go; in `fd` (`&p[i + 1]`) I keep both `permission` and `uninitialized`.
  These need no Part C code: they can run on the merge binary.

## Predictions I am unsure of
- **Tags and lines of new refusals** (rows marked U below): every Part R / M8 refusal of an array, range, subscript, counted block, node or
  `owning` payload; the by-value self types; the `pure` and lemma reads; `K **` mismatches (`unsupported_expression`) and which declaration an
  `annotation_mismatch` names at depth.
- `fnptr_cell_call_unsequenced_global.c`: `unsequenced` (as for a global written by a call in the other argument, seen on the base).
- `fnptr_cell_pointer_array` pair: an element of an array of structure pointers beside function-pointer cells.
- `fnptr_cell_pp_sites.c`: a `first_fn **` result and `==` on it in an `ensures`.
- `fnptr_join_element_lend_wrong.c`: which rows stay after the added writes.
- Session 3's unsure rows still stand for the carried files (`$W/internal/pending/m4.7/s3/test-mutator-d-report-1.md`, the table): the structure
  result, `freed_read`'s category, the `static`-initializer fixtures, `reject_const_global`'s tag, the `rule-c` unprototyped pin.

## Note for whoever runs the set early
edg-backend-b was probing files of this set while I was still adding to it. Added or renamed after about 02:25Z: the C9 files, `fnptr_join_*`,
and `fnptr_cell_incomplete_contract_requires.c` (it replaces `..._null.c`, removed).

## The files that are new against session 3 (path under `part-c-tests/tests/memory/`)
| file | expected | |
|---|---|---|
| fnptr_address_taken_compare.c | verified |  |
| fnptr_auto.c | verified |  |
| fnptr_auto_cpp.cpp | verified |  |
| fnptr_auto_forms_cpp.cpp | verified | U |
| fnptr_cell_bodiless_struct.c | verified |  |
| fnptr_cell_call_sequenced.c | verified |  |
| fnptr_cell_heap_single.c | verified |  |
| fnptr_cell_incomplete_contract.c | verified |  |
| fnptr_cell_owning_pp.c | verified |  |
| fnptr_cell_pointer_array.c | verified | U |
| fnptr_cell_pp_sites.c | verified |  |
| fnptr_cell_static_init_escape.c | verified |  |
| fnptr_cell_static_other_type_cpp.cpp | verified |  |
| fnptr_cell_uninit_pp.c | verified |  |
| fnptr_ext_bodiless_pointer_to_pointer.c | verified |  |
| fnptr_join_element_lend.c | verified |  |
| fnptr_join_kept_cell.c | verified |  |
| fnptr_join_loop_implementer.c | verified |  |
| fnptr_join_loop_lend.c | verified |  |
| fnptr_join_returned_cell.c | verified |  |
| fnptr_static_local_compare.c | verified |  |
| neg/fnptr_address_taken_compare_wrong.c | error check @ L13 |  |
| neg/fnptr_auto_contract_requires.c | error precondition @ L17 |  |
| neg/fnptr_auto_cpp_wrong.cpp | error check @ L12 |  |
| neg/fnptr_auto_forms_null_cpp.cpp | error null-dereference @ L11 |  |
| neg/fnptr_auto_null.c | error null-dereference @ L13 |  |
| neg/fnptr_auto_reject_as_plain.c | rejected unsupported_expression @ L23,30,37 |  |
| neg/fnptr_auto_wrong_value.c | error check @ L23 |  |
| neg/fnptr_cell_bodiless_struct_clobber.c | error null-dereference @ L27 |  |
| neg/fnptr_cell_call_reject_unsequenced_member.c | rejected unsequenced_modification @ L26,33 |  |
| neg/fnptr_cell_call_unsequenced_global.c | error unsequenced @ L27 | U |
| neg/fnptr_cell_heap_single_uninit.c | error uninitialized @ L20 |  |
| neg/fnptr_cell_incomplete_contract_requires.c | error precondition @ L25 |  |
| neg/fnptr_cell_owning_pp_null.c | error null-dereference @ L15 |  |
| neg/fnptr_cell_pointer_array_nulled.c | error null-dereference @ L26 | U |
| neg/fnptr_cell_pp_sites_nulled.c | error check @ L25 |  |
| neg/fnptr_cell_reject_array_of_pp.c | rejected unsupported_type @ L12 | U |
| neg/fnptr_cell_reject_array_of_struct.c | rejected unsupported_type @ L22 | U |
| neg/fnptr_cell_reject_atomic.c | rejected unsupported_type @ L12; rejected unsupported_declaration @ L15 | U |
| neg/fnptr_cell_reject_by_value_self.c | rejected unsupported_type @ L11,12 | U |
| neg/fnptr_cell_reject_byte_copy.c | rejected byte_range @ L22,30,37,44,51 |  |
| neg/fnptr_cell_reject_cell_cast.c | rejected unsupported_expression @ L20,25,30,37 | U |
| neg/fnptr_cell_reject_compound_literal.c | rejected unsupported_expression @ L22 | U |
| neg/fnptr_cell_reject_const_param_address.c | rejected unsupported_type @ L19,23 |  |
| neg/fnptr_cell_reject_const_struct_local.c | rejected unsupported_declaration @ L23,29 |  |
| neg/fnptr_cell_reject_counted_heap_struct.c | rejected unsupported_expression @ L19 | U |
| neg/fnptr_cell_reject_extern_only.c | rejected unsupported_declaration @ L10 |  |
| neg/fnptr_cell_reject_ghost_values.c | rejected sequence @ L21; rejected ghost @ L28; rejected unsupported_expression @ L37 |  |
| neg/fnptr_cell_reject_global_array.c | rejected unsupported_declaration @ L10 | U |
| neg/fnptr_cell_reject_global_array_of_struct.c | rejected unsupported_declaration @ L15 | U |
| neg/fnptr_cell_reject_lemma_read.c | rejected ghost @ L10 | U |
| neg/fnptr_cell_reject_member_array.c | rejected unsupported_declaration @ L11 | U |
| neg/fnptr_cell_reject_member_array_of_struct.c | rejected unsupported_declaration @ L16 | U |
| neg/fnptr_cell_reject_node.c | rejected unsupported_declaration @ L10 | U |
| neg/fnptr_cell_reject_owning_payload.c | rejected unsupported_declaration @ L11 | U |
| neg/fnptr_cell_reject_pointer_to_const_cell.c | rejected unsupported_type @ L16,23 | U |
| neg/fnptr_cell_reject_pp_sites.c | rejected unsupported_expression @ L29,34,40,45,51,56,61 | U |
| neg/fnptr_cell_reject_predicate_member.c | rejected predicate @ L14 | U |
| neg/fnptr_cell_reject_pure_read.c | rejected pure_function @ L10 | U |
| neg/fnptr_cell_reject_pure_read_member.c | rejected pure_function @ L14 |  |
| neg/fnptr_cell_reject_range.c | rejected unsupported_annotation @ L18,23 | U |
| neg/fnptr_cell_reject_recursion_bodiless_nested.c | rejected function_pointer_recursion @ L32 |  |
| neg/fnptr_cell_reject_recursion_bodiless_pp.c | rejected function_pointer_recursion @ L27 |  |
| neg/fnptr_cell_reject_recursion_bodiless_static_init.c | rejected function_pointer_recursion @ L27 | U |
| neg/fnptr_cell_reject_recursion_bodiless_struct.c | rejected function_pointer_recursion @ L27 |  |
| neg/fnptr_cell_reject_recursion_bodiless_value.c | rejected function_pointer_recursion @ L26 |  |
| neg/fnptr_cell_reject_redeclared_deep.c | rejected annotation_mismatch @ L17,19,21,26 | U |
| neg/fnptr_cell_reject_static_array_of_struct.c | rejected unsupported_declaration @ L17 | U |
| neg/fnptr_cell_reject_subscript.c | rejected unsupported_expression @ L22,29,34,40 | U |
| neg/fnptr_cell_reject_tag_redefined.c | rejected unsupported_declaration @ L21 |  |
| neg/fnptr_cell_reject_volatile.c | rejected unsupported_type @ L13,27,33; rejected unsupported_declaration @ L16 |  |
| neg/fnptr_cell_static_init_escape_global.c | error check @ L18 |  |
| neg/fnptr_cell_static_init_escape_local.c | error check @ L18 |  |
| neg/fnptr_cell_static_init_escape_member.c | error check @ L18 |  |
| neg/fnptr_cell_static_other_type_unknown_cpp.cpp | error check @ L16 |  |
| neg/fnptr_cell_static_reject_parameters_cpp.cpp | rejected unsupported_declaration @ L17 |  |
| neg/fnptr_cell_uninit_pp_read_first.c | error uninitialized @ L17 |  |
| neg/fnptr_ext_bodiless_pointer_to_pointer_requires.c | error precondition @ L16 |  |
| neg/fnptr_fence_global.c | error permission @ L13 |  |
| neg/fnptr_fence_pointer_to_pointer.c | error lifetime @ L11 |  |
| neg/fnptr_join_element_lend_wrong.c | error check @ L40,131; error null-dereference @ L64; error lifetime @ L91; error permission @ L107; error uninitialized @ L107 | U |
| neg/fnptr_join_kept_cell_wrong.c | error check @ L34,55,93; error permission @ L76 |  |
| neg/fnptr_join_loop_implementer_wrong.c | error function-type:postcondition @ L58; error permission @ L68 |  |
| neg/fnptr_join_loop_lend_wrong.c | error invariant-preserved @ L41; error check @ L76,79; error null-dereference @ L99,120 |  |
| neg/fnptr_join_returned_cell_wrong.c | error check @ L44,47,68,105,106; error permission @ L86,87 |  |
| neg/fnptr_reject_auto_reference.cpp | rejected unsupported_type @ L10 |  |
| neg/fnptr_static_local_compare_wrong.c | error check @ L13 |  |
| neg/forall_reject_form_pointer_global.c | rejected forall_function @ L20 |  |
| neg/struct_function_pointer_member_null.c | error null-dereference @ L18 |  |
| struct_function_pointer_member.c | verified |  |
