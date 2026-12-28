**Survey of the `m5b` worktree (read-only).** Commit 3 has not landed: HEAD is still `5408be799f`, and the index changed while I read (`MM` became `M `), so line numbers may drift. Unless named otherwise, lines are in `src/backend/encode.cpp`. [R] means read, [I] inferred. Nothing was run.

## Surprises

1. **The `FrontEndsOwn` exemption covers a whole expression tree** [R]. `init_element_value@45198` sets `front_ends_own_` before `expr(el.e)` too, not only for `el.c`. Inside any initializer element expression, a shared constant with no position and no mark therefore passes. Only `is_result_of_constexpr_call` still refuses. Whether a program reaches it is untested [I].
2. **Array bounds with no expression skip `kept_constant`** [R]. `check_array_bound_constant` (1294) and `check_one_type_bound` (1380) return true early. Only `reject_bounds` catches a dropped bound, and it returns at once for C. So C types' `number_of_elements` is never checked. Record 0020 item 5 says "in C and C++". Whether C can produce a dropped constant is untested [I].
3. **Some readers never ask** [R]: `is_zero_constant`, `seq_opcode`, `annotation_checks.cpp` `small_constant_value`, and the enumeration-value check near 51631.
4. **Some readers ask but stay silent** [R]. They call `constant_as_written` only, so a miss means "not a match" with no report, no verified-file exemption and no case-label strictness.
5. **`note_constant_not_kept` records nothing while `cx_.suppress` is set** (51313; set at 12896 and 13754) [R]. The comments there say the caller refuses once.
6. **No comment in `src/` names the EDG fork session or question 1616** [R]. The five related comments cite question 1610: `encode.cpp` 229, 19011, 51231; `verify_config.h` 42; `verify_main.cpp` 897.
7. **A constant with neither expression nor position is accepted** when it is a string, an enumerator definition, an integer zero (not at a bound or `case` label), or read under `FrontEndsOwn` [R: `constant_as_written`, 51247]. A constant with a position, no expression and no mark always passes (that is 1616).
8. **`folded_statement_expression`, `implicit_aggr_element` and `null_pointer_constant_ruled_out` are not used anywhere in `src/backend`** [R].

## 1. Functions Commit 3 adds or changes

`src/backend/encode.cpp`:

| Function (line) | What it does |
|---|---|
| `collect_constants_not_kept` (decl 230, def 53632) | Sorts the noted places, one per line, renders them into `VerifyOutput` |
| `lone_zero_chain` (5136) | Adds `constant_as_written` |
| `library_class_in` (18596), `reject_library_size` (18644) | 1615 |
| `reject_computed_sizeof_operand` (18660) | Calls `reject_library_size` first |
| `constant_value` (18298), `address_constant` (20183), `static_assertion_condition` (18998), `read_struct_global_init` (21006), `read_array_element` (21385), `encode_named_enumerator` (23601), `fn_initial_constant` (43408), `switch_statement` (48289) | Add `kept_constant`; `switch_statement` also adds `AtCaseLabel` |
| `first_vla_dimension` (22946), `note_vla_bounds` (22964), `reject_vla_bounds` (22986), members near 22551 | 1607 |
| `statement_by_kind` (48643) | Records statements already refused as VLAs |
| `reject_unread_lambdas` (23006) | 1608 |
| `bound_named_variable` (23049), `bound_constexpr_array` (23081), `bound_constant` (23114), `bound_form` (23135), `named_types_out`, `note_named_type`, `skip_entry`, `named_types` (23241–23281), `reject_bounds` (23287) | 1609 |
| `fn_source` (30935), `heap_is_null` (37456), `constant_int128` (49709) | Add `constant_as_written` |
| `init_element_value` (45198) | Sets `FrontEndsOwn` |
| `integer_text`, `decimal_value`, `constant_as_written`, `FrontEndsOwn`, `AtCaseLabel`, `kept_constant`, `note_constant_not_kept` (51219–51318) | 1614 |
| `Encoder::run` (52883), `verify_encode` (53652) | Wire in the new checks |

Other files:
- **`annotation_checks.cpp`/`.h`:** `note_type_transform_builtins` (2078), called from the text scan (near 2844); `is_annotation_lambda` (6403); `is_annotation_routine` (6416); `report_type_transform_builtins` (6421); `check_annotations` clears the new list. The builtins gate belongs to questions 1042/1603.
- **`verify_config.h`:** `constants_not_kept` and `constants_not_kept_count`.
- **`two_readings.cpp`/`.h`:** see section 4. Also `render` is split into `render_error` and `summary`, and `split_pragma_operator` now uses `SystemFiles`.
- **`verify_main.cpp`** (around 886–906): two new gates.
- **`selftest.cpp`:** `test_evaluation_modes` (about 2907), called from `run_selftest`.
- **Scripts:** `test_run_tests.py` (4 lines) and a new fixture `sysfix_mode_query.h`.

## 2. Readers of a constant's value

**`kept_constant(c, at)` (51301)** [R] returns true, meaning fine, if any of these holds, in order:
1. `c` is null.
2. `constant_as_written(c, front_ends_own_, !at_case_label_)`:
   - It holds an expression (`c->expr`) or the scope's reference (`c->local_expr_ref`; the node is fetched later with `expr_node_from_constant`, not `find_local_expr_node`): yes.
   - Else `is_result_of_constexpr_call`: no.
   - Else yes if it is under `FrontEndsOwn`, has a `decl_position`, is an enumerator definition, is `ck_string`, or (not at a `case` label) is integer 0.
3. `at` has a position outside the verified files.

Otherwise it notes the place and returns false. The report comes later, from the driver.

| Reader (function:line) | What is read | Guard |
|---|---|---|
| `constant_value`:18300 | any folded value, `case` labels | `kept_constant` |
| `static_assertion_condition`:19011 | condition | `kept_constant` |
| `address_constant`:20185 | address | `kept_constant` |
| `read_struct_global_init`:21127 | structure element | `kept_constant` |
| `read_array_element`:21417 | array element | `kept_constant`; also an orig-type refusal (long lists) |
| `encode_named_enumerator`:23607 | enumerator | `kept_constant` |
| `fn_initial_constant`:43410 | function pointer | `kept_constant` |
| `switch_statement`:48445 | enum `case` value | `kept_constant` under `AtCaseLabel` |
| `decimal_value`:51227 | every caller of it | `kept_constant` at `cx_.stmt_pos` |
| `reject_bounds`:23313–23317 | type's bound | own test: no expression or ref, not an enumerator, and (marked or no position); no zero exemption; C++ only |
| `lone_zero_chain`:5146, `bound_constant`:23129, `fn_source`:30981, `heap_is_null`:37464, `constant_int128`:49711 | zero or literal tests, integer value | `constant_as_written`, silent |
| `is_zero_constant`:47596 (used at 24102, 46501, 46522, 47925, 48877) | "is it 0" for classification | **none** |
| `seq_opcode`:35040; `annotation_checks.cpp` `small_constant_value`:4122 | opcodes 0/1/2 | **none** |
| enumeration check, about 51631 | enumerator values | **none** (`encode_named_enumerator` asks for written initializers) |
| `enumerator_literal`, about 49391 | enumerator value | needs a position in a verified file |
| `check_array_bound_constant`:1294, `check_one_type_bound`:1380 | bound | only when an expression or ref exists |
| `lone_zero_spelling_ok`:5166 | spelling of a zero | own `expr` / `is_simple_zero` tests |
| `literal`:18163, `constant_text`:18175 | digits | downstream of `constant_value` / `constant_initializer` (1346, 1420, 19487, 19825, 20374, 21228, 21495, 23669, 48519) |
| `render_constant` (`render.cpp`:300) | diagnostics only | none needed |
| string bytes (3950, 4498–4694, 5795) | `variant.string` | none, stated in record item 5 |

- **`decimal_value` callers** [R]: 3657, 18343, 20308, 21144, 21154, 21436, 29540, 32932, 39034, 39041, 39098, 39453, 43529, 44608, 44708, 48358, 48450, 50144, 51151.
- **`constant_initializer`** (43711) goes through `constant`, then `constant_value`, so it is guarded.
- **`init_element_value`** is called at 5392, 34285, 34330 and 45369.
- **`static_assert` that calls a library function** is skipped by `scan_for_skip`, by design (record item 5).

## 3. The other refusals

| Refusal | Called from | IL walked | Category and message | Language |
|---|---|---|---|---|
| 1607 VLA | `note_vla_bounds` in `run` (about 53015), `reject_vla_bounds` (about 53178) | `vla_dimensions`, recursively through `scopes`; `original_dimension` | `unsupported_declaration`, "a variable length array" | C++ only |
| 1608 lambda | end of `run` (53193) | `ents.types` with `is_lambda_closure_class`, minus annotation lambdas | `unsupported_expression`, "a lambda in an operand that is only measured or folded (`sizeof`, `decltype`, an array bound)" | C++ by nature |
| 1609 bound list | `run` (53194) | every IL-named type (`bound_constant`; `find_local_expr_node(…, lerk_array_bound)`), then each non-annotation body scope's `expr_node_refs` (`lerk_array_bound`, integer `lerk_constant_expr`) | `unsupported_expression`, "an array bound that is more than a constant built of literals, enumerators and named constants: compilers may evaluate it in the program" | C++ only |
| 1615 library size | `reject_computed_sizeof_operand` (18664, itself called at 18426 and 23647) and `bound_form` (23152) | the `sizeof`/`alignof` type: references, arrays, members (not pointers), bases | `unsupported_expression`, "the size/alignment of a class of the library (`X`): it depends on the C++ library that your build links" | C++ by nature |

`reject_bounds` reads only the function body scope's `expr_node_refs`, not nested scopes' [R]. `il_def.h` says the list is non-NULL only for certain function scopes.

## 4. The text gate (`src/driver/two_readings.cpp`)

- **Functions:** `is_mode_query`, `next_significant`, `begins_or_ends_statement`, `statement_expression_at`, `evaluation_mode_findings`, `TwoReadings::check_evaluation_modes`.
- **Refused names, C and C++:** any identifier containing `constant_evaluated`; exactly `__builtin_constant_p`, `__builtin_object_size`, `__builtin_dynamic_object_size`, `__is_valid_range`, `consteval`.
- **Statement expression, C++ only:** `(` then `{` or `<%`, whose matching group is followed by `)`, with `#` lines and `_Pragma(...)` skipped. Inside there must be one of `; if while for switch do try goto return asm __asm __asm__`.
- **Where:** tokens of the annotated reading, outside system files, one report per line. Text that cannot be tokenised is refused.
- **Message:** `unsupported_expression`, with either "a query of whether the code is evaluated at compile time (`X`): compilers may answer it differently (record 0020)" or "a statement expression".
- **Order** [R]: after the front end and back end have run, then `readings.finish()`, the pragma operators, **this gate**, the constants not kept, the refused pragmas. All of it before the Viper files and Silicon.
- **Self-test:** `test_evaluation_modes` in `selftest.cpp`: the eight names in both languages, accept cases, statement-expression shapes and the unsplittable text.

## 5. IL fields used in `src/backend`

| Field | Uses |
|---|---|
| `find_local_expr_node` | 1301 (bound check), 11516 (`contract_type`), 23324 (`reject_bounds`), 47282 |
| `lerk_array_bound` | those four, plus 23347 |
| `lerk_constant_expr` | 23349 only |
| `vla_dimensions` | 22948/22950 (`first_vla_dimension`), 23416 (mention walk) |
| `expr_node_refs` | 23345 only |
| `local_expr_ref` | 61 lines, nearly all as `c->expr != nullptr \|\| c->local_expr_ref` before `expr_node_from_constant` (44 calls) |
| `constant_bound_expr_in_local_expr_node_ref` | bound checks near 1290, 11520, 23313–23322 |
| `is_result_of_constexpr_call` | 23315, 51253 |
| `end_position` | `annotation_checks.cpp`:4933; `encode.cpp`:36412, 48583, 48717, 48996 |
| `is_simple_zero` | 5177 only |

## 6. Tests and pages

| Group (under `tests/scalar/`) | Expect | Pins |
|---|---|---|
| **Must verify** (`verified` + `native-ok`): `array_bound_accepted_forms` | | 1609 |
| `array_bound_constant_unevaluated` | | 1607 |
| `constant_front_end_made{.cpp,_c.c,_designators.c,_values.cpp,_zeros.cpp}` | | 1614 |
| `constant_written_{literals,through_macros,sizeof_tm,library_header}` | | 1614/1615 |
| `mode_query_system_headers` | | 1610 |
| `statement_expression_{braced_lists,c}`; `type_trait_remove_pointer` | | 1611; 1042/1603 |
| **Twins** (`negative/*_wrong`, `error check` or `error postcondition`) of the above | must fail | same |
| `negative/reject_vla_*`, `reject_sizeof_vla_effect.c` | `rejected` | 1607 |
| `negative/reject_lambda_*` (10) | `rejected` | 1608 |
| `negative/reject_array_bound_*` (13) | `rejected` (some with `frontend-warning`) | 1609 |
| `negative/reject_mode_query_*` (8) | `rejected` | 1610 |
| `negative/reject_statement_expression_*` (3) | `rejected` | 1611 |
| `negative/reject_constant_*` (11: array element, address, bound, case, converted, label converted, loop, sizeof, value, global element) | `rejected cerastes-unsupported_expression` | 1614 |
| `negative/reject_library_class_sizeof_wrong` | `rejected` | 1615 (its comment cites 1614) |
| `negative/reject_type_builtin_*` (12) | `rejected` | 1042/1603 |

Also staged, outside these questions: `reject_concept_*`, `reject_header_system_header_pragma_*`, four headers, `memory/negative/reject_structured_binding.cpp`, and `annotations/negative/{constant_context_*,ghost_reject_*,lemma_reject_*,spec_*}`.

**`doc/modules/ROOT/pages/verifying.adoc`**, under "What is not supported yet" (line 1880); Commit 3 adds 12 lines [R]:
- 2014–2016: values computed at compile time.
- 2017: the known gap (1616).
- 2018–2019: the size of a library class.
- 2020–2022: the bound list, lambdas and statement expressions.
- 2023–2025: mode queries and type builtins.

## 7. Where the IL layout is pinned

- **`src/backend/edg_il.h` 31–70:** `CERASTES_REQUIRE_` value checks on configuration macros. No struct-size or offset asserts [R].
- **`cmake/EdgFrontEnd.cmake`:** the macros (50–97) and the explicit EDG source list (about 106), so a new fork `.c` file must be added.
- **`scripts/check_edg_config.sh`:** mirrors the macro list against both binaries. `check_edg_options.sh` concerns only options.
- **`scripts/edg_tree.py`:** the stamp hashes `EdgFrontEnd.cmake` plus `edg_il.h`, and checks the gitlink is on the fork's `cerastes`.
- **The pattern for a new fork feature** is `#if !EDG_<FEATURE>` / `#error` in `src/backend/register_attributes.cpp` (36–82). A new `a_constant` flag or scope list should get one.
- **`internal/il-inventory.md`** records the IL facts and the pin (line 24).
- **Goldens:** 44 `.golden` files under `tests/il`. None contains `expr_node_refs`, `end_position`, `local_expr_node_ref` or `is_result_of_constexpr_call`. The 7 test files that mention `il_display` are not golden output. The walker follows the expressions recorded behind unnamed folded constants (`walker.cpp` header). So keeping more expressions could change walker goldens (21 contain "const ") [I]. A new flag alone would not.

**For the fork session:** the owner's note is `internal/notes/side-sessions.md`, line 156 onward. It also lists the `memcmp`/`strcmp` folding difference (item 4) and the pragma-operator and `noreturn` leftovers (item 5).