# edg-backend-b report 1 (M4.7 s4, Part C): the reader stands

Outcome: Part C's reader is built in `src/backend` and works end to end. [R] All 13720 kept-Viper files are identical to `base1/vpr` (full `regen_vpr.py`, `vprdiff.py`: 0 differences; after two late edits, the 813 files of the `fnptr_*`, `struct_*`, `ghost_*` tests again identical). The pre-written Part C tests verify or fail as expected, apart from test predictions that are wrong (below) and one open decision.

## Decisions needed

1. **C9.5, "an `owning` payload that holds a K".** I read "payload" as a node's payload (record 0073). A holder that is no node, `struct box { CERASTES_OWNING struct ops *payload; };` with `ops` holding a K, is **accepted**. [R] probe `edg-backend-b/p/holder.c` verifies; use after free fails with `permission`, a null callback fails the `check`. cerastes writes no predicate over a holder. The pre-written `fnptr_cell_reject_owning_payload.c` (marked UNSURE) expects a refusal. My recommendation: keep it accepted and turn that test into a must-verify. Refusing it is about 5 lines in `struct_info`.
2. **C9.10 narrows one form the base accepted.** [R] `CERASTES_GHOST(int k = f != NULL);` with `f` a K parameter is accepted by the base binary (`base1`) and is now refused (`ghost`). C9.10 and record 0076 "Not built" say refused; no existing test has the form. To undo: the two `refuse_ghost_fn_value` calls in `ghost_value` and `lemma_value`.

## Design

`vtype` is not taught function types. Each position opens one by name through `fn_type_of`, now at any pointer depth; everything else stays refused. K comes from declarations and VIR values; the IL expression type is checked for depth only (`il_fn_depth` / `vir_fn_depth`).

## Positions and sites (`encode.cpp` unless said)

| position or site | function | accepts | refuses |
|---|---|---|---|
| type reader | `fn_type_of` | typedefs, pointers, function type; `const` pointers | `volatile`/`_Atomic`/`restrict` at any level, arrays, references, `K *const *` |
| member (nested, heap) | `struct_info` | K, `K **`, ... | `const`, arrays, markers on K, a list or tree node with a cell, a node's payload with a cell |
| global, `static` local | `global_vtype` -> `variable_fn_type` (`il_query`: `variable_secondary_types`) | one K over all declarations, block `extern` included (`annotation_mismatch`) | `const` |
| local, parameter, `K **` result | `declaration`, `check_signature`, `function_of`, `result_vtype` | address taken too | `const` whose address is taken; a K result of a body (Part R) |
| C++ `auto` | `is_deduced_auto`, `fn_local_type`, `variable_fn_type` | the deduced type, initializer compared | |
| static initializers, zero fills | `read_global_init`, `read_struct_global_init`, `resolve_fn_global_inits`, `zero_leaf`, `heap_zero_clause` | `f`, `&f`, null; `value` the number or "0"; read before the first body; unknown-value rule spread again | casts and the rest of item 4 |
| assignment, initializer, element, argument, return, `?:`, `==`/`!=` | `value_as`, `fn_conditional`, `fn_comparison`, `comparison`, `call_arguments`, `return_statement`, `init_element_value` | equal VIR types; null takes the destination's | `K1` for `K2` at depth 0 to 3 |
| conversions | `conversion` -> `fn_pointer_conversion` | generated no-op conversions; the one-object `malloc`/`calloc` view | every cast, `(void *)`, implicit `void *` |
| heap | `allocation_view`, `heap_call` | one cell (`K **`), structures with cells, `free` | counted blocks |
| arrays and arithmetic | `array_vtype`, `const_array_gate`, `element_base`, `contract_element_address`, `range_pointee_ok`, `owning(n)`, `*_pointee_reason`, `pointer_pointee_ok` | array of pointers to structures with a cell | array of K, `K **`, structures with a cell; subscript, range, arithmetic, ordering over them |
| contract type met inside a structure | `contract_fn_type`, `pending_type_contracts_` | contract read once structures are complete | K taking or returning by value a structure with a cell |
| completion point | `complete_fn_types` | marked edges through pointees, elements, members | |
| ghost values | `refuse_ghost_fn_value` | | any K value |
| predicates, pure, lemma | `check.cpp` (il-analyst) and signature refusals | | |

## The briefing's attack points

- `K1 **` as `K2 **`: [R] `fnptr_cell_reject_pp_sites.c` (argument, assignment, return, `?:`, `==`, `!=`, depth 3) all refused; own probe (member assignment, member initializer, static scalar, static member) all refused.
- Static initializer implementer registered late or not at all: [R] globals read before the first body, static locals with their body, both before `complete_fn_types`; `*_init_impl*` and `static_init_escape` tests behave.
- Byte copy or conversion: [R] `(void *)&s->cb`, `(char *)`, `(int *)`, `memset((char *)&p, ..)` refused; `memcpy`/`memset` of a struct pointer or `K **` is `byte_range` (those take `char` pointers only).
- `const` cell: [R] local and parameter with address taken, global, static, member, `K *const *`, typedef'd `const` all refused.
- Array on the way: [R] member, typedef, compound literal, matrix path, pointer to array, parameter `K t[]` refused. Parameter and member forms rest on `array_vtype`.
- Half-read structure: by-value check is an IL walk before any `struct_info`; contracts deferred; [R] a K contract over a later-completed structure verifies.

## Ran

- Builds with `-Werror`; `clang-format --dry-run` clean on my three files.
- Pre-written tests (`build/m4.7/s4/part-c-tests`, which grew while I worked): encoder pass over all; Silicon over the must-verify and `expect: error` ones, one at a time.
- Rejected runs of the base capture whose source can hold a function type (217): 196 same text, 6 text only (`fnptr_const_address_taken`, `fnptr_fence_array`, `fnptr_fence_result`), 15 changed diagnostics, all of them the flips of C7/F4 and 740 (a).
- **Not run:** `run_tests.py`, `check.sh`, lints, lint self-tests, the other rejected runs (my changes are gated on a function type being present), C17 mode, `--long`.

## Pre-written tests whose prediction is wrong (mine to report, not to edit)

Each agrees with the base's behaviour for the object analog unless said.

| test | got | why |
|---|---|---|
| `fnptr_auto.c` | `unsequenced_calls` L48 | two calls in one expression; split, it encodes |
| `fnptr_auto_forms_cpp.cpp` | `unsupported_statement` L29 | `if` with a declaration; rewritten, it encodes |
| `fnptr_cell_loop.c`, `_loop_nulled.c` | `unsequenced` in `use` | `apply_n(&s, 3) * 0 + s.k` |
| `fnptr_cell_self_struct.c`, `_incomplete_contract.c` | `lifetime` | `(void)self` with no atom |
| `fnptr_cell_freed_read.c` | `permission`, not `lifetime` | the same with an `int` member (probe) |
| `..reject_array_of_struct.c`, global and static twins | a second report at the use | existing behaviour for a refused array of structures; the global twins want `unsupported_declaration`, get `unsupported_type` |
| `..reject_global_array.c` | `unsupported_type` | the base's category |
| `..reject_block_extern_type.c` | also L16/L17 | atoms on a refused global report again (as with an `_Atomic` global) |
| `..reject_global_noreturn.c` | also L11, L13 | the program's own `ensures` on `noreturn` and unmeasured loop |
| `..reject_lemma_read.c` | `unsupported_type`, not `ghost` | the base's tag |
| `..reject_by_value_self.c` | `unsupported_declaration` | a refused member |
| `..reject_compound_literal.c` | `unsupported_type` | the literal's type |
| `fnptr_reject_auto_reference.cpp` | also L11 | the base does too |

## Left

- 722 (b): the user predicate over a structure with such a member (its own commit).
- Question 744 (a repeated typedef): a stated limit, not fixed (C9.11).

## Files

- `src/backend/encode.cpp`, `src/backend/il_query.cpp`, `src/backend/il_query.h`
- `internal/encoding.md` (new subsection "Function pointers in memory"; two lines of Part A's text updated), `internal/il-inventory.md` (session 4's facts)
- Scratch: `build/m4.7/s4/edg-backend-b/` (probes `p/`, `t/`; `encode.cpp.orig` is the file before my edits)
