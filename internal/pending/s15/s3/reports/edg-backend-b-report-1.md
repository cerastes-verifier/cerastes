# edg-backend-b report 1 (16:58Z): question 2018 closed for the newly accepted cells (nulls and addresses); ready for the audit snapshot

**Outcome [R]:** all six computed-null programs and pick_arr/pick_elem/pick_local are refused at the element; pick_fn/pick_fnmat stay refused as before; mut_arr, scalar, struct_base are accepted as on the base. Written spellings (C and C++) accepted. `format.sh --check`: 178 files conform. Build clean. No Silicon run; final proof (step 4) NOT run. No counsel call.

## What stands in src/backend/encode.cpp
- Other session's functions: `null_as_written`/`null_expression`/`null_initialization`/`null_constant_at_end`/`written_zero`/`computed_null_text` verbatim; `address_as_written`/`computed_address_text` verbatim EXCEPT that clang-format rewraps 3 loop/return lines of `address_as_written`. **Their branch should take the formatted text:** S/edg-backend-b/address_formatted.txt.
- Mine: `computed_null`, `picked_address` (refuses an address constant with no expression, then `address_as_written(c)`, members=false), `reject_computed_null`, `has_new_pointer_cells`, `base_held_const_struct`, `NewPointerCells`/`new_pointer_cells_` (set in `read_global_init`, `array_initializer`, `struct_initializer`); every call marked question 2018.
- Hunks in M4.5e3's / half B's functions: one three-line check in `init_element_value` (half B's list: its FrontEndsOwn use is untouched); none in the M4.5e3 list.
- Doc: internal/encoding.md, the `const` arrays section, one bullet.

## Cell kinds: what each reader takes and what judges it (NEW cells; static = global and static local; auto = local)
| cell | place | reader | taken from the constant | judged by |
|---|---|---|---|---|
| integer, char, bool, enum | 1-D, row, element leaf, member array; static | read_array_element (struct scalar leaf: read_struct_global_init) | leaf.value = the folded value | the SAME constant's kept expression, encoded (constant_initializer) |
| same | auto | array_element_value / init_cell_value / init_element_value -> constant_value | nothing | the kept expression |
| object pointer, K** : null | static, auto | the two static readers; constant_value; conversion() (int 0) | "null" | null_as_written (new cells); no expression: kept_constant |
| object pointer, K** : address | static | read_array_element, read_struct_global_init -> address_target | the variable | picked_address (new cells) |
| same | auto | element readers; address_constant without an expression | nothing (expression encoded) | picked_address too (same rule both places) |
| function pointer: null | static, auto | fn_initial_constant, fn_read_source | 0 | null_as_written (new cells) |
| function pointer: function | static, auto | fn_initial_constant -> fn_source | the routine | fn_source: `f`/`&f`, or a table element; anything else refused (no new rule) |
| any cell, folded read `T[1].x`, `M[1][2]` | static | folded_const_path / ro_leaf_value | nothing: the block's leaf | judged at the declaration |
| `sizeof`/zero fill | - | no element constant | - | - |

**Third road: none found [R]** (probes S/edg-backend-b/p2018/k_*, r_*): 33 runs of `(&g+1==&h)?1:2`, `sizeof(std::string)==24`(?1:2) as matrix, bool, enum, element cells, static/static local/auto/constexpr: all refused (address arithmetic; library class size). `&g==&h` static: refused; `&g<&h`: static refused (dynamic init), auto accepted (ordinary runtime comparison, as on the base). Folded reads of LOCAL frozen arrays were only seen to be accepted, not proved under Silicon here.

## Nulls with no expression (what stands there)
Arrive WITHOUT one: `{}` as an element or leaf, `IP{}`, C `{{}}`. A zero fill has no constant at all. Arrive WITH one: `0`, `0L`/`0u`/`0x0`, `nullptr`, `NULL` (C and C++), `__null`, `(void *)0`, `(int *)0`, `IP()`, lists of 1,100 elements. `kept_constant` is asked before each is taken (constant_value, both static readers, fn_initial_constant; conversion() via decimal_value). null_as_written itself answers true without an expression.
Addresses with no expression: none seen for a written form (C, C++ casts, parentheses, designated, braces, 1,100-element lists, the new tests): all keep it.

## Decisions / for others
1. **test-mutator:** const_arr_ptr_null_computed.cpp expects a refusal at L40 (`constexpr int *NUL = nullptr; {NUL, &g}`): their function ACCEPTS a named `const` pointer object so written. Move it to the written twin. const_arr_ptr_pick_places.cpp needs `@ L42` as well (the existing follow-on error at a use of a rejected element-structure array). Every other const_arr_ptr_* rejection matches.
2. The address rule is stricter than theirs for a named const pointer (`{P}` as an address is refused; for null it is accepted). Fail closed.
3. Forms for tests (tag unsupported_expression, at the element): computed null or picked address in 1-D, row, element leaf, member array, new struct's scalar leaf, callback cell (null only); `1 - 1`, `(void *)(1 - 1)`, `sizeof(int)-4`, conditional, a folded `{T[0]}`. `(int *)'\0'` is accepted (their written_zero).

## The two texts (briefing point 2) and point 3
(a) DONE [R]: a file-scope `const` array with external linkage and no initializer (not 1-D int/char/function pointers: their text is unchanged) now says so; tag unchanged (unsupported_type), texts change for matrix, struct, `bool`, pointer and typedef'd forms. `extern const int X[2][2];` (a declaration) keeps the typedef text. If a base test holds one of those forms, the final proof lists it.
(b) The brace-elision text for `{"ab"}` is a BASE text (frozen/base prints it for a mutable structure): not ours, left alone.
(3) `format.sh --check` passes; encoding.md holds the rule. **Ready for the audit snapshot** (final build S/edg-backend-b/cerastes-e).
