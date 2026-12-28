# T-V, first pass: every constant without an expression and without a scope reference, reachable from each test's own file (il-analyst, A0)

**Result** [run]: 17,344 runs (every file under `tests/` and `doc/modules/ROOT/examples/` with `expect: verified` or
`expect: error`, once a mode; `verify-options` `-D` macros passed), no failure. 184 groups; every constant falls into a
row of T-O (`to.md`). Groups that the rule of §2, as written, refuses and that verified tests hold: function-name
**uses of an enumerator as a whole initializer or case label (20 verified files, the widest)**, function-name strings,
`static_assert` messages and attribute strings, run-time elements and designators, the end pointer of a range `for` (and,
if a cast clears the field, `int{}`): see `to.md`, "Findings". **So the plan's expectation "nothing that a verified test
holds is left without a row" holds only with new (g) rows or fork changes.**

**Tool** (general, for the second pass): `S/il-analyst/tools/tv.py --list L --out T.tsv [--fe BIN]` (`ildisp.py` parses
the display and walks by addresses; `gdbcomplete.py` completes it; `mklist.py W` makes the list; `tvgroup.py` makes the
table below; `torows.py` the assignment to T-O's rows). The second pass adds C1's clauses on the same rows. Full rows:
`S/il-analyst/tv1.tsv` (one line a constant and run: kind, type, flags, position class, holder, operation, text, value,
file:line).

**Finding about the display itself** [run]: `--il_display` of the pin prints a file-scope entry only when the file-scope
walk reaches it: a type, constant or expression node that only a function's region refers to has a reference and no
record (on `tests/scalar/array_bound_accepted_forms.cpp`: 70 types and 20 constants, the `constant-expr referrer` bounds
among them). The tool completes it under gdb (`call disp_entry`) before reading it. **Whatever else compares or reads
IL displays (T-I's `cmp2.sh`, a second pass without the completion) does not see these entries.**

**How a constant is found:** all records of the memory regions of the functions whose name stands in the test's own file
or its own headers (not a system directory), and the file-region variables, constants, types, routines, fields, static
assertions, dynamic initializations, templates and attributes at positions of those files; from them, references are
followed (expression trees, aggregate elements, `bound_constant`, template argument lists, default arguments, `noexcept`
arguments, case values, the scope's bound referrers), never back links (`parent_scope`, `next` of a named entry, called
routines and variables). A type of a library is followed only to its bound, element, pointed-to type and template
arguments.

**What it cannot see:** numbers without an `a_constant` (T-N); constants inside prototype instantiations are listed but
are not verified; constants that the front end used and did not keep (template argument computations, `#if`); a constant
held only by a library entity that no own entity names; whether cerastes verifies a function, what its `orig_type`
conversion check accepts, and what its readers do with a kept expression; the warnings and errors that `cerastes verify`
adds to the front end's options (the front end got `verify`'s include directories in its order, the pin's vlibc copy and
the m5b build's `cerastes.h`, not its `--diag_*` options). Source-text classes are taken from the columns (wrong on a
line with characters outside ASCII: 2 groups show a stray character).

## Assignment to T-O's rows

| row | constants | files | source-text classes | examples |
|---|---|---|---|---|
| R-ADDR (bare address constant) | 2 | 2 | n/a:2 | scalar/static_assert_skipped.cpp:?; scalar/negative/static_assert_skipped_neighbor.cpp:? |
| R-AGG (container) | 9046 | 1769 | other:8984 lit-int:44 n/a:16 ident:2 | long/memory/memcmp_callers.c:51; long/memory/owning_field_loop_chain3.c:26 |
| R-ATTRSTR (attribute string argument) | 2 | 1 | n/a:2 | memory/lit_nonvalue_only.c:? |
| R-BFILE (address target of a source-position builtin) | 35 | 35 | n/a:35 | memory/lit_assert_beside.c:?; memory/own_list_unfold_assert.c:? |
| R-DESIG | 92 | 29 | n/a:92 | memory/array_struct_cpp.cpp:64; memory/array_struct_init.c:46 |
| R-DYN (run-time element) | 379 | 122 | other:226 ident:153 | memory/array_init_dynamic.c:12; memory/array_loop_ptr_elem.c:13 |
| R-ENUMEXPL (enumerator defined by one literal) | 104 | 38 | other:104 | memory/const_array_global_list_forms.c:8; memory/global_types.c:7 |
| R-ENUMIMPL (enumerator without initializer) | 699 | 132 | n/a:697 other:2 | modules/ROOT/examples/integer-semantics/enum_order.c:8; modules/ROOT/examples/integer-semantics/enumeration_range.c:7 |
| R-FNAME (function-name variable) | 90 | 35 | n/a:90 | memory/lit_assert_beside.c:?; memory/own_list_unfold_assert.c:? |
| R-FOLDELEM (element of a folded aggregate that has an expression) | 18 | 9 | n/a:18 | memory/struct_init_self.cpp:?; memory/struct_literal_member.c:? |
| R-LIT (written literal) | 86523 | 7742 | lit-int:85043 lit-char:997 lit-bool:477 other:6 | annotations/ghost_cpp_local.cpp:27; annotations/ghost_int_chain.c:17 |
| R-MACLIT (literal through a macro) | 97383 | 8329 | ident:97381 other:2 | annotations/config_own_macro_cpp.cpp:14; annotations/ghost_cpp_local.cpp:18 |
| R-MAINRET (the return added to main) | 8 | 5 | n/a:8 | memory/heap_exit_holds.c:?; scalar/main_implicit.c:? |
| R-NAMEUSE (an enumerator as a whole initializer or case label: a bare copy that carries its name) | 84 | 42 | ident:72 other:12 | memory/array_type_enum.c:13; memory/global_array_values.c:14 |
| R-NULL (__null) | 3612 | 3612 | n/a:3612 | annotations/seq_owning_loop_rows.c:?; annotations/seq_predicate_loop_rows.c:? |
| R-NULLPTR | 81 | 76 | n/a:81 | annotations/requires_on_typedef.cpp:?; annotations/negative/requires_on_typedef_call.cpp:? |
| R-ORPHAN (held by nothing) | 1486 | 320 | ident:1486 | annotations/lemma_call_each_iteration.c:17; annotations/lemma_calls_earlier_lemma.c:17 |
| R-RFOR (end of a range-based for over an array) | 2 | 2 | n/a:2 | memory/static_local_ext_pure_constant_local.cpp:?; memory/negative/static_local_ext_pure_constant_local_wrong.cpp:? |
| R-SACOND (static_assert condition, C) | 232 | 116 | ident:230 lit-bool:1 lit-char:1 | annotations/lemma_call_each_iteration.c:17; annotations/lemma_call_in_branch.c:18 |
| R-SAMSG (static_assert message) | 478 | 172 | n/a:478 | annotations/lemma_call_each_iteration.c:?; annotations/lemma_call_in_branch.c:? |
| R-STR (string literal) | 1630 | 610 | n/a:1255 lit-str:367 ident:8 | annotations/two_readings_stringize.c:?; long/memory/lit_long_64.c:? |
| R-SYSNX (noexcept(true) of a system header, not a verified position) | 1211 | 1210 | ident:1211 | annotations/macro_channel_feature_file_offset.c:752; annotations/macro_channel_feature_gnu_source.c:752 |
| R-VALCAST (int{}, E{}: a value initialization spelled as a cast) | 6 | 2 | n/a:4 other:2 | scalar/constant_front_end_made_values.cpp:?; scalar/negative/constant_front_end_made_values_wrong.cpp:? |
| R-VALINIT ({} of a scalar) | 49 | 9 | n/a:49 | scalar/constant_front_end_made_designators.c:?; scalar/negative/constant_front_end_made_designators_wrong.c:? |
| R-VALINITELEM ({} of a member in a braced list) | 7 | 5 | n/a:7 | memory/struct_value_cpp.cpp:?; memory/negative/struct_value_cpp_check.cpp:? |
| TMPL (prototype instantiation; templates are not verified) | 37 | 5 | n/a:37 | scalar/static_assert_skipped.cpp:492; scalar/static_assert_skipped_gap.cpp:? |

## The groups

| # | ck | type | flags | pos | holder | text | constants | files | npcro | operations (top) | examples |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | address | fnptr | abk_routine | none | no-referrer | n/a | 2 | 2 | 0 | -:2 | scalar/static_assert_skipped.cpp:?; scalar/negative/static_assert_skipped_neighbor.cpp:? |
| 2 | aggregate | array | explicit_braces_on_aggregate | own | element | - | 1914 | 297 | 0 | -:1914 | memory/array_rows_alias.c:43 `{0, 0, 0}`; memory/array_rows_alias_reads.c:29 `{0, 0, 0}` |
| 3 | aggregate | class | explicit_braces_on_aggregate | own | element | - | 1401 | 216 | 0 | -:1401 | memory/array_rows_struct_elem_call.c:75 `{1, {2, 3, 4}}`; memory/array_rows_struct_elem_copy.c:16 `{{1, 2, 3}, 4}` |
| 4 | aggregate | array | explicit_braces_on_aggregate,is_partially_initialized,partial_aggr_value | own | element | - | 129 | 34 | 0 | -:129 | memory/array_rows_struct_elem_start.c:14 `{4, 5}`; memory/array_rows_struct_elem_start_two_members.c:14 `{4}` |
| 5 | aggregate | class | is_partially_initialized,partial_aggr_value | own | element | - | 24 | 6 | 0 | -:24 | memory/array_struct_init_zero.c:35 `0`; memory/struct_init_literal_zero_c.c:40 `00` |
| 6 | aggregate | class | explicit_braces_on_aggregate,is_partially_initialized | own | element | - | 22 | 8 | 0 | -:22 | memory/array_rows_struct_elem_start.c:14 `{7, {1}}`; memory/array_rows_struct_elem_start_two_members.c:14 `{{1, 2}, 3, {4}}` |
| 7 | aggregate | array | is_partially_initialized,partial_aggr_value | own | element | - | 18 | 11 | 0 | -:18 | memory/array_struct_cpp.cpp:56 `0`; memory/array_struct_init_zero.c:51 `0` |
| 8 | aggregate | class | explicit_braces_on_aggregate,is_partially_initialized,partial_aggr_value | own | element | - | 5 | 3 | 0 | -:5 | memory/global_array_struct_values.c:14 `{.x = 3}`; memory/negative/global_array_struct_leaf_omitted_wrong.c:13 `{.x = 3}` |
| 9 | aggregate | array | explicit_braces_on_aggregate,is_partially_initialized | own | element | - | 2 | 1 | 0 | -:2 | memory/matrix_struct_local.c:30 `{{1, 2, 3}, {4}}` |
| 10 | aggregate | class | - | own | element | - | 1 | 1 | 0 | -:1 | memory/array_struct_cpp.cpp:64 `0` |
| 11 | aggregate | class | is_partially_initialized | own | element | - | 1 | 1 | 0 | -:1 | memory/array_struct_cpp.cpp:56 `0` |
| 12 | aggregate | class | is_partially_initialized,partial_aggr_value | own+macro | element | - | 2 | 2 | 0 | -:2 | memory/struct_init_literal_zero_c.c:61 `Z`; memory/negative/struct_init_literal_zero_post.c:61 `Z` |
| 13 | aggregate | class | explicit_braces_on_aggregate,is_partially_initialized,partial_aggr_value | own | expr-node | - | 2 | 2 | 0 | dynamic-init.expression:2 | scalar/constant_front_end_made_zeros.cpp:14 `{}`; scalar/negative/constant_front_end_made_zeros_wrong.cpp:14 `{}` |
| 14 | aggregate | array | explicit_braces_on_aggregate | own | init(dynamic-init) | - | 2473 | 783 | 0 | -:2473 | long/memory/memcmp_callers.c:51 `{1, 2}`; long/memory/negative/memcmp_callers_swapped.c:51 `{1, 2}` |
| 15 | aggregate | class | explicit_braces_on_aggregate | own | init(dynamic-init) | - | 1384 | 524 | 0 | -:1384 | long/memory/owning_field_loop_chain3.c:26 `{ NULL, 0 }`; long/memory/negative/owning_field_loop_chain3_free_mid.c:27 `{ NULL, 0 }` |
| 16 | aggregate | array | explicit_braces_on_aggregate,is_partially_initialized,partial_aggr_value | own | init(dynamic-init) | - | 503 | 111 | 0 | -:503 | memory/array_and_guarded.c:12 `{0}`; memory/array_block_scopes.c:17 `{0}` |
| 17 | aggregate | class | explicit_braces_on_aggregate,is_partially_initialized | own | init(dynamic-init) | - | 83 | 43 | 0 | -:83 | memory/array_struct_cpp.cpp:56 `{0}`; memory/fnptr_cell_member_auto.c:28 `{.cb = &dec, .k = 1}` |
| 18 | aggregate | class | explicit_braces_on_aggregate,is_partially_initialized,partial_aggr_value | own | init(dynamic-init) | - | 47 | 26 | 0 | -:47 | memory/array_struct_init_zero.c:51 `{.s = 0}`; memory/fnptr_cell_zero_fill.c:28 `{0}` |
| 19 | aggregate | array | explicit_braces_on_aggregate,is_partially_initialized | own | init(dynamic-init) | - | 22 | 8 | 0 | -:22 | memory/array_struct_init.c:46 `{{.x = 7, .y = 8}, {.x = 9, .y = 10}}`; memory/matrix_depth3_init.c:19 `{{{1, 2, 3, 4}, {5}}, {{9}}}` |
| 20 | aggregate | class | explicit_braces_on_aggregate,explicit_cast_applied | own | init(dynamic-init) | - | 10 | 9 | 0 | -:10 | memory/struct_array_temporary_case.cpp:17 `{{4, 5}}`; memory/struct_array_temporary_element.cpp:25 `{{1, 2}, 3}` |
| 21 | aggregate | class | explicit_braces_on_aggregate,explicit_cast_applied,is_partially_initialized,partial_aggr_value | own | init(dynamic-init) | - | 6 | 6 | 0 | -:6 | memory/struct_value_cpp.cpp:20 `{}`; memory/struct_value_cpp_nested.cpp:25 `{}` |
| 22 | aggregate | class | explicit_braces_on_aggregate,explicit_cast_applied,implicit_cast | own | init(dynamic-init) | - | 2 | 2 | 0 | -:2 | memory/struct_value_cpp.cpp:26 `{1, 2}`; memory/negative/struct_value_cpp_check.cpp:26 `{1, 2}` |
| 23 | aggregate | class | explicit_braces_on_aggregate,explicit_cast_applied,implicit_cast,is_partially_initialized,partial_aggr_value | own | init(dynamic-init) | - | 2 | 2 | 0 | -:2 | scalar/constant_front_end_made_values.cpp:55 `{}`; scalar/negative/constant_front_end_made_values_wrong.cpp:55 `{}` |
| 24 | aggregate | array | explicit_braces_on_aggregate | own | init(local-static) | - | 70 | 32 | 0 | -:70 | memory/array_rows_struct_elem_static.c:16 `{{1, {2, 3, 4}}, {5, {6, 7, 8}}}`; memory/const_array_fold.c:20 `{5, 6}` |
| 25 | aggregate | array | explicit_braces_on_aggregate,is_partially_initialized,partial_aggr_value | own | init(local-static) | - | 38 | 18 | 0 | -:38 | memory/array_rows_struct_elem_static.c:23 `{{1, {2, 3, 4}}}`; memory/char_array_static_local.c:26 `{0}` |
| 26 | aggregate | class | explicit_braces_on_aggregate | own | init(local-static) | - | 12 | 6 | 0 | -:12 | memory/fnptr_cell_static_struct_main.c:23 `{inc, 0}`; memory/marked_field_strict_global.c:20 `{ NULL, 2 }` |
| 27 | aggregate | class | explicit_braces_on_aggregate,is_partially_initialized,partial_aggr_value | own | init(local-static) | - | 2 | 2 | 0 | -:2 | scalar/constant_front_end_made_zeros.cpp:110 `{}`; scalar/negative/constant_front_end_made_zeros_wrong.cpp:110 `{}` |
| 28 | aggregate | array | explicit_braces_on_aggregate | own | init(variable) | - | 673 | 282 | 0 | -:673 | memory/array_rows_struct_elem_global.c:13 `{{{1, 2, 3, 4}, 5}, {{6, 7, 8, 9}, 10}}`; memory/array_rows_struct_elem_global_wf.c:13 `{{1, {2, 3, 4}}, {5, {6, 7, 8}}}` |
| 29 | aggregate | class | explicit_braces_on_aggregate | own | init(variable) | - | 120 | 64 | 0 | -:120 | memory/array_rows_struct_elem_member_atom.c:18 `{{{{1, 2, 3, 4}, 5}, {{6, 7, 8, 9}, 10}}, 11}`; memory/array_rows_struct_elem_seq_distinct.c:19 `{{{{1, 2, 3, 4}, 5}, {{6, 7, 8, 9}, 10}}, 11}` |
| 30 | aggregate | array | explicit_braces_on_aggregate,is_partially_initialized,partial_aggr_value | own | init(variable) | - | 73 | 37 | 0 | -:73 | memory/array_rows_struct_elem_start.c:14 `{{7, {1}}, {8, {4, 5}}}`; memory/array_rows_struct_elem_start_two_members.c:14 `{{{1, 2}, 3, {4}}}` |
| 31 | aggregate | class | explicit_braces_on_aggregate,is_partially_initialized,partial_aggr_value | own | init(variable) | - | 3 | 3 | 0 | -:3 | memory/array_struct_init_zero.c:29 `{0}`; memory/struct_global_escape_cpp.cpp:15 `{}` |
| 32 | aggregate | class | explicit_braces_on_aggregate,is_partially_initialized | own | init(variable) | - | 2 | 1 | 0 | -:2 | modules/ROOT/examples/memory/struct_global.c:13 `{.hits = 0, .misses = 2}` |
| 33 | designator | void | - | own-noend | element | - | 92 | 29 | 0 | -:92 | memory/array_struct_cpp.cpp:64; memory/array_struct_init.c:46 |
| 34 | dynamic_init | ptr | - | own | element | other | 162 | 65 | 0 | -:162 | memory/array_loop_ptr_elem.c:13 `&x`; memory/array_type_ptr.c:12 `&x` |
| 35 | dynamic_init | integer | - | own | element | ident | 88 | 35 | 0 | -:88 | memory/array_init_dynamic.c:12 `x`; memory/array_struct_init.c:63 `a` |
| 36 | dynamic_init | integer | - | own | element | other | 64 | 28 | 0 | -:64 | memory/array_init_dynamic.c:12 `y + 1`; memory/array_struct_init.c:63 `a + 1` |
| 37 | dynamic_init | ptr | - | own | element | ident | 61 | 17 | 0 | -:61 | memory/result_struct_live_given.c:18 `p`; memory/result_struct_member.c:24 `p` |
| 38 | dynamic_init | fnptr | - | own | element | ident | 4 | 2 | 0 | -:4 | memory/fnptr_tab_k_same.c:28 `o`; memory/negative/fnptr_tab_k_same_claim.c:28 `o` |
| 39 | integer | integer | - | own | bound | lit-int | 6215 | 1806 | 0 | -:6215 | long/memory/memcmp_callers.c:50 `2`; long/memory/negative/matrix_value_copy_ptr_two_wrong.c:11 `2` |
| 40 | integer | char | - | own | bound | lit-char | 16 | 2 | 0 | -:16 | scalar/constant_written_literals.cpp:742 `u8'6'`; scalar/negative/constant_written_literals_wrong.cpp:749 `'\\'` |
| 41 | integer | integer | non_arithmetic | own | bound | lit-int | 10 | 2 | 0 | -:10 | scalar/constant_written_literals.cpp:734 `0b101`; scalar/negative/constant_written_literals_wrong.cpp:740 `0xFFu` |
| 42 | integer | integer | - | own | bound | lit-char | 4 | 2 | 0 | -:4 | scalar/constant_written_literals.cpp:743 `u'7'`; scalar/negative/constant_written_literals_wrong.cpp:744 `U'8'` |
| 43 | integer | integer | - | own | bound | other | 2 | 1 | 0 | -:2 | annotations/two_readings_utf8_names.c:31 `[` |
| 44 | integer | integer | is_simple_zero,zero | own | bound | lit-int | 2 | 2 | 0 | -:2 | memory/array_param_accepted_zero.c:8 `0`; memory/negative/array_param_accepted_zero_past.c:9 `0` |
| 45 | integer | bool | non_arithmetic | own | bound | lit-bool | 2 | 2 | 0 | -:2 | scalar/constant_written_literals.cpp:751 `true`; scalar/negative/constant_written_literals_wrong.cpp:751 `true` |
| 46 | integer | integer | - | own+macro | bound | ident | 73 | 7 | 0 | -:73 | scalar/negative/alignof_array_wrong.c:10 `C`; scalar/negative/sizeof_array_type_wrong.c:10 `C` |
| 47 | integer | char | - | own+macro | bound | ident | 42 | 2 | 0 | -:42 | scalar/constant_written_literals.cpp:1368 `M`; scalar/negative/constant_written_literals_wrong.cpp:2584 `D` |
| 48 | integer | integer | non_arithmetic | own+macro | bound | ident | 30 | 2 | 0 | -:30 | scalar/constant_written_literals.cpp:1984 `N`; scalar/negative/constant_written_literals_wrong.cpp:2579 `D` |
| 49 | integer | bool | non_arithmetic | own+macro | bound | ident | 6 | 2 | 0 | -:6 | scalar/constant_written_literals.cpp:1369 `M`; scalar/negative/constant_written_literals_wrong.cpp:2587 `D` |
| 50 | integer | enum | has_init,is_named_constant_definition,named | own | bound,enumerator,expr-node | other | 1 | 1 | 0 | eok_cast:1 | scalar/array_bound_accepted_forms.cpp:6 `three = 3` |
| 51 | integer | enum | is_named_constant_definition,named | own-noend | bound,expr-node | n/a | 4 | 4 | 0 | eok_cast:4 | scalar/constant_front_end_made.cpp:15; scalar/constant_front_end_made_c.c:11 |
| 52 | integer | integer | is_named_constant_definition,named | own-noend | bound,expr-node | n/a | 2 | 2 | 0 | eok_cast:2 | scalar/constant_front_end_made_c.c:11; scalar/negative/constant_front_end_made_c_wrong.c:11 |
| 53 | integer | integer | - | own | case-value | lit-int | 234 | 83 | 0 | -:234 | memory/array_case_after_plain.c:13 `1`; memory/array_exit_switch_break.c:13 `1` |
| 54 | integer | integer | is_simple_zero,zero | own | case-value | lit-int | 138 | 67 | 0 | -:138 | memory/const_obj_local_switch_leave.c:33 `0`; memory/const_obj_local_switch.c:29 `0` |
| 55 | integer | integer | - | own | case-value | lit-char | 14 | 8 | 0 | -:14 | scalar/char_literal_const.c:36 `'a'`; scalar/constant_front_end_made_c.c:45 `'A'` |
| 56 | integer | enum | named | own | case-value | ident | 12 | 7 | 0 | -:12 | scalar/enum_fixed_negative.c:20 `IM`; scalar/enum_fixed_switch.c:29 `L1` |
| 57 | integer | integer | non_arithmetic | own | case-value | lit-int | 6 | 2 | 0 | -:6 | scalar/constant_written_literals.cpp:268 `0b101`; scalar/negative/constant_written_literals_wrong.cpp:268 `0b101` |
| 58 | integer | enum | named | own | case-value | other | 6 | 3 | 0 | -:6 | scalar/enum_class.cpp:26 `Mode::Auto`; scalar/negative/enum_class_over.cpp:23 `Mode::On` |
| 59 | integer | enum | named,zero | own | case-value | ident | 6 | 4 | 0 | -:6 | scalar/enum_fixed_switch.c:14 `U0`; scalar/enum_switch_fixed.c:26 `L0` |
| 60 | integer | enum | named,zero | own | case-value | other | 4 | 4 | 0 | -:4 | scalar/enum_class.cpp:22 `Mode::Off`; scalar/enum_switch_scoped.cpp:15 `S::SA` |
| 61 | integer | integer | - | own+macro | case-value | ident | 64 | 6 | 0 | -:64 | scalar/constant_written_literals.cpp:1774 `N`; scalar/negative/constant_written_literals_wrong.cpp:866 `M` |
| 62 | integer | integer | non_arithmetic | own+macro | case-value | ident | 18 | 2 | 0 | -:18 | scalar/constant_written_literals.cpp:1514 `N`; scalar/negative/constant_written_literals_wrong.cpp:931 `M` |
| 63 | integer | enum | named | own+macro | case-value | ident | 2 | 2 | 0 | -:2 | scalar/constant_written_through_macros.cpp:34 `L`; scalar/negative/constant_written_through_macros_wrong.cpp:17 `L` |
| 64 | integer | enum | named,zero | own+macro | case-value | ident | 2 | 2 | 0 | -:2 | scalar/constant_written_through_macros.cpp:32 `L`; scalar/negative/constant_written_through_macros_wrong.cpp:15 `L` |
| 65 | integer | integer | - | none | element | n/a | 18 | 9 | 18 | -:18 | memory/struct_init_self.cpp:?; memory/struct_literal_member.c:? |
| 66 | integer | integer | zero | none | element | n/a | 6 | 4 | 6 | -:6 | memory/struct_value_cpp.cpp:?; memory/negative/struct_value_cpp_check.cpp:? |
| 67 | integer | ptr | implicit_cast,zero | none | element | n/a | 1 | 1 | 1 | -:1 | scalar/constant_written_through_macros.cpp:? |
| 68 | integer | integer | - | own | element | lit-int | 12668 | 1057 | 0 | -:12668 | long/memory/negative/pure_check_local_false_fact.c:18 `2`; long/memory/negative/pure_sum_caller_write_between.c:33 `3` |
| 69 | integer | integer | is_simple_zero,zero | own | element | lit-int | 1747 | 373 | 0 | -:1747 | long/memory/owning_field_loop_chain3.c:26 `0`; long/memory/negative/owning_field_loop_chain3_free_mid.c:27 `0` |
| 70 | integer | char | - | own | element | lit-char | 123 | 31 | 0 | -:123 | memory/fnptr_prog_command_table.c:44 `'0'`; memory/str_call_array.c:41 `'b'` |
| 71 | integer | bool | non_arithmetic,zero | own | element | lit-bool | 40 | 10 | 0 | -:40 | memory/array_loop_bool.c:11 `false`; memory/array_type_bool.c:11 `false` |
| 72 | integer | bool | non_arithmetic | own | element | lit-bool | 34 | 9 | 0 | -:34 | memory/array_loop_bool.c:11 `true`; memory/array_type_bool.c:11 `true` |
| 73 | integer | integer | non_arithmetic,zero | own | element | lit-int | 12 | 4 | 0 | -:12 | memory/struct_init_literal_zero_c.c:47 `0b0`; memory/struct_init_literal_zero_member_c.c:34 `0x0` |
| 74 | integer | enum | named,zero | own | element | ident | 10 | 3 | 0 | -:10 | memory/array_type_enum.c:13 `RED`; memory/matrix_depth3_cells.c:23 `RED` |
| 75 | integer | enum | named | own | element | ident | 4 | 3 | 0 | -:4 | memory/array_type_enum.c:13 `BLUE`; memory/global_array_values.c:14 `BLUE` |
| 76 | integer | integer | - | own+macro | element | ident | 20 | 6 | 0 | -:20 | scalar/constant_written_literals.cpp:1887 `N`; scalar/negative/constant_written_literals_wrong.cpp:1887 `N` |
| 77 | integer | integer | is_simple_zero,zero | own+macro | element | ident | 2 | 2 | 0 | -:2 | memory/struct_init_literal_zero_c.c:61 `Z`; memory/negative/struct_init_literal_zero_post.c:61 `Z` |
| 78 | integer | enum | is_named_constant_definition,named,zero | own-noend | enumerator | n/a | 56 | 49 | 0 | -:56 | modules/ROOT/examples/integer-semantics/enum_order.c:8; modules/ROOT/examples/integer-semantics/enumeration_range.c:7 |
| 79 | integer | integer | is_named_constant_definition,named,zero | own-noend | enumerator | n/a | 30 | 30 | 0 | -:30 | modules/ROOT/examples/integer-semantics/enum_order.c:8; modules/ROOT/examples/integer-semantics/enumeration_range.c:7 |
| 80 | integer | integer | has_init,is_named_constant_definition,named | own | enumerator,expr-node | other | 25 | 25 | 0 | eok_cast:21 eok_negate:2 eok_padd:2 | memory/const_array_global_list_forms.c:8 `A = 2`; memory/negative/ptr_spec_range_offset_enumerator_bare_c_wrong.c:9 `N = 1` |
| 81 | integer | enum | has_init,is_named_constant_definition,named | own | enumerator,expr-node | other | 24 | 24 | 0 | eok_cast:21 eok_multiply:2 eok_complement:2 | memory/const_array_global_list_forms.c:8 `A = 2`; memory/negative/static_header_constants_wrong.c:4 `LIMIT = 10` |
| 82 | integer | enum | has_init,is_named_constant_definition,named,zero | own | enumerator,expr-node | other | 2 | 2 | 0 | eok_cast:2 | scalar/enum_switch_values.c:8 `A = 0`; scalar/negative/enum_switch_dup_post.c:7 `A = 0` |
| 83 | integer | integer | has_init,is_named_constant_definition,named,zero | own | enumerator,expr-node | other | 2 | 2 | 0 | eok_cast:2 | scalar/enum_switch_values.c:8 `A = 0`; scalar/negative/enum_switch_dup_post.c:7 `A = 0` |
| 84 | integer | enum | is_named_constant_definition,named,zero | own-noend | enumerator,expr-node | n/a | 80 | 62 | 0 | eok_cast:70 eok_call:23 eok_assign:5 | modules/ROOT/examples/integer-semantics/enumerations.c:8; memory/fnptr_signatures.c:9 |
| 85 | integer | integer | is_named_constant_definition,named,zero | own-noend | enumerator,expr-node | n/a | 66 | 64 | 0 | eok_cast:62 statement.expr:2 eok_comma:2 | modules/ROOT/examples/integer-semantics/enumerations.c:8; memory/array_type_enum.c:8 |
| 86 | integer | bool | non_arithmetic | sys+macro | exception-specification.noexcept_arg | ident | 1211 | 1210 | 0 | -:1211 | annotations/macro_channel_feature_file_offset.c:752 `_`; annotations/macro_channel_feature_gnu_source.c:752 `_` |
| 87 | integer | integer | null_keyword,zero | none | expr-node | n/a | 3612 | 3612 | 0 | eok_cast:3612 | annotations/seq_owning_loop_rows.c:?; annotations/seq_predicate_loop_rows.c:? |
| 88 | integer | nullptr | implicit_cast,nullptr_keyword,zero | none | expr-node | n/a | 81 | 76 | 81 | eok_cast:81 | annotations/requires_on_typedef.cpp:?; annotations/negative/requires_on_typedef_call.cpp:? |
| 89 | integer | integer | zero | none | expr-node | n/a | 10 | 7 | 0 | statement.expr:10 eok_assign:2 eok_call:2 | memory/heap_exit_holds.c:?; scalar/main_implicit.c:? |
| 90 | integer | ptr | implicit_cast,zero | none | expr-node | n/a | 4 | 4 | 4 | eok_call:4 param-type.default_arg_expr:2 eok_assign:2 | scalar/constant_front_end_made_values.cpp:?; scalar/constant_front_end_made_zeros.cpp:? |
| 91 | integer | enum | zero | none | expr-node | n/a | 4 | 4 | 0 | eok_call:2 param-type.default_arg_expr:2 eok_assign:2 | scalar/constant_front_end_made_values.cpp:?; scalar/constant_front_end_made_zeros.cpp:? |
| 92 | integer | bool | zero | none | expr-node | n/a | 4 | 4 | 0 | eok_call:4 param-type.default_arg_expr:2 eok_assign:2 | scalar/constant_front_end_made_values.cpp:?; scalar/constant_front_end_made_zeros.cpp:? |
| 93 | integer | integer | - | none | expr-node | n/a | 2 | 2 | 0 | eok_padd:2 | memory/static_local_ext_pure_constant_local.cpp:?; memory/negative/static_local_ext_pure_constant_local_wrong.cpp:? |
| 94 | integer | integer | explicit_cast_applied,zero | none | expr-node | n/a | 2 | 2 | 0 | eok_add:2 eok_call:2 param-type.default_arg_expr:2 | scalar/constant_front_end_made_values.cpp:?; scalar/negative/constant_front_end_made_values_wrong.cpp:? |
| 95 | integer | enum | explicit_cast_applied,zero | none | expr-node | n/a | 2 | 2 | 0 | eok_cast:2 | scalar/constant_front_end_made_values.cpp:?; scalar/negative/constant_front_end_made_values_wrong.cpp:? |
| 96 | integer | integer | - | own | expr-node | lit-int | 36439 | 6192 | 0 | eok_assign:5405 eok_call:5343 eok_subscript:5301 | annotations/ghost_cpp_local.cpp:27 `3`; annotations/ghost_int_chain.c:17 `2` |
| 97 | integer | integer | is_simple_zero,zero | own | expr-node | lit-int | 20019 | 4896 | 0 | statement.expr:5651 eok_subscript:5181 eok_cast:1859 | annotations/ghost_seq_range_after_loop.c:11 `0`; annotations/lemma_call_each_iteration.c:14 `0` |
| 98 | integer | integer | - | own | expr-node | lit-char | 389 | 161 | 0 | eok_cast:303 statement.expr:19 eok_eq:15 | memory/const_conv_find_string.c:57 `'c'`; memory/const_conv_owns.c:33 `'X'` |
| 99 | integer | char | - | own | expr-node | lit-char | 383 | 139 | 0 | eok_cast:283 eok_assign:75 eok_call:23 | memory/const_conv_find_string.c:28 `'l'`; memory/const_conv_owns.c:33 `'X'` |
| 100 | integer | bool | non_arithmetic | own | expr-node | lit-bool | 213 | 85 | 0 | statement.expr:86 eok_assign:46 eok_call:39 | annotations/seq_class_construct.cpp:52 `true`; long/memory/own_walk_return_in_inner_walk.c:27 `true` |
| 101 | integer | integer | non_arithmetic,zero | own | expr-node | lit-int | 163 | 79 | 0 | eok_eq:36 eok_cast:30 eok_complement:30 | memory/fnptr_impl_measured_recursion.c:12 `0U`; memory/fnptr_no_cycle.c:18 `0L` |
| 102 | integer | bool | non_arithmetic,zero | own | expr-node | lit-bool | 142 | 65 | 0 | statement.expr:75 eok_cast:28 eok_call:14 | annotations/seq_class_construct.cpp:52 `false`; long/memory/own_walk_return_in_inner_walk.c:33 `false` |
| 103 | integer | integer | non_arithmetic | own | expr-node | lit-int | 116 | 30 | 0 | eok_cast:60 eok_complement:28 eok_or:16 | memory/char_plain_is_signed.c:26 `0xff`; memory/negative/heap_malloc_size_overflow.c:11 `0x4000000000000001u` |
| 104 | integer | enum | has_init,is_named_constant_definition,named | own | expr-node | other | 25 | 22 | 0 | eok_cast:23 eok_call:6 eok_or:2 | memory/const_array_global_list_forms.c:8 `B = 5`; memory/global_types.c:7 `GREEN = 5` |
| 105 | integer | char | zero | own | expr-node | lit-char | 24 | 10 | 0 | eok_cast:24 | scalar/char_literal.c:29 `'\0'`; scalar/negative/char_literal_cast_uchar.c:29 `'\0'` |
| 106 | integer | integer | has_init,is_named_constant_definition,named | own | expr-node | other | 19 | 19 | 0 | eok_cast:17 eok_or:2 | memory/const_array_global_list_forms.c:8 `B = 5`; memory/global_types.c:7 `GREEN = 5` |
| 107 | integer | integer | zero | own | expr-node | lit-char | 15 | 13 | 0 | eok_ne:7 statement.expr:6 eok_cast:2 | scalar/char_literal.c:29 `'\0'`; scalar/negative/char_literal_cast_uchar.c:29 `'\0'` |
| 108 | integer | integer | - | own | expr-node | other | 4 | 2 | 0 | eok_add:4 | annotations/source_names_outside_ascii.c:20 ` `; annotations/two_readings_utf8_names.c:18 `+` |
| 109 | integer | enum | is_named_constant_definition,named | own | expr-node | other | 2 | 2 | 0 | eok_cast:2 | scalar/constant_front_end_made.cpp:16; scalar/negative/constant_front_end_made_wrong.cpp:16 |
| 110 | integer | integer | - | own+macro | expr-node | ident | 52233 | 6246 | 0 | eok_eq:11005 eok_le:8383 eok_lt:5626 | annotations/ghost_cpp_local.cpp:18 `C`; annotations/ghost_int_chain.c:16 `C` |
| 111 | integer | integer | is_simple_zero,zero | own+macro | expr-node | ident | 43545 | 6797 | 0 | eok_cast:16123 eok_le:11910 eok_eq:5439 | annotations/config_own_macro_cpp.cpp:14 `C`; annotations/ghost_cpp_local.cpp:18 `C` |
| 112 | integer | bool | non_arithmetic | own+macro | expr-node | ident | 402 | 168 | 0 | attribute-arg.expr:259 eok_cast:50 local-expr-node-ref.expr:44 | memory/block_guard_heap_requires.c:10 `C`; memory/call_contract_struct_value.c:14 `C` |
| 113 | integer | char | - | own+macro | expr-node | ident | 327 | 94 | 0 | eok_cast:326 eok_call:1 | annotations/pp_paste_ident_outer_harmless.c:28 `D`; annotations/seq_char.c:29 `C` |
| 114 | integer | bool | non_arithmetic,zero | own+macro | expr-node | ident | 313 | 94 | 0 | attribute-arg.expr:191 local-expr-node-ref.expr:90 eok_cast:26 | long/memory/negative/forall_not_or_chain_wrong.c:27 `C`; memory/forall_not_or_chain.c:27 `C` |
| 115 | integer | integer | non_arithmetic | own+macro | expr-node | ident | 92 | 9 | 0 | eok_cast:78 eok_complement:10 eok_and:4 | scalar/bit_accepted_shapes.c:64 `C`; scalar/mask_remainder_closed.c:51 `C` |
| 116 | integer | integer | non_arithmetic,zero | own+macro | expr-node | ident | 57 | 24 | 0 | eok_eq:46 eok_gt:6 eok_lt:2 | scalar/bit_contract.c:58 `C`; scalar/bit_mask.c:53 `C` |
| 117 | integer | char | zero | own+macro | expr-node | ident | 27 | 5 | 0 | eok_cast:27 | run_contracts/strlen.cpp:10 `C`; run_contracts/strlen_cpp_empty.cpp:11 `C` |
| 118 | integer | integer | - | own+macro | expr-node | other | 2 | 1 | 0 | eok_add:2 | annotations/source_macro_for_name_outside_ascii.c:19 `+` |
| 119 | integer | enum | is_named_constant_definition,named | own-noend | expr-node | n/a | 141 | 77 | 0 | eok_cast:94 eok_call:51 eok_assign:20 | modules/ROOT/examples/integer-semantics/enum_order.c:8; modules/ROOT/examples/integer-semantics/enumerations.c:8 |
| 120 | integer | integer | is_named_constant_definition,named | own-noend | expr-node | n/a | 102 | 67 | 0 | eok_cast:100 eok_comma:2 eok_complement:2 | modules/ROOT/examples/integer-semantics/enum_order.c:8; modules/ROOT/examples/integer-semantics/enumerations.c:8 |
| 121 | integer | enum | is_named_constant_definition,named,zero | own-noend | expr-node | n/a | 1 | 1 | 1 | eok_cast:1 | scalar/enum_order_negative.c:7 |
| 122 | integer | integer | is_named_constant_definition,named,zero | own-noend | expr-node | n/a | 1 | 1 | 0 | eok_cast:1 | scalar/enum_order_negative.c:7 |
| 123 | integer | integer | is_simple_zero,zero | sys+macro | expr-node | ident | 26 | 20 | 0 | eok_cast:17 eok_eq:8 eok_lt:1 | vlibc/negative/stdlib_src_abs_no_negation.c:103 `C`; vlibc/negative/stdlib_src_labs_negates_positive.c:106 `C` |
| 124 | integer | integer | - | sys+macro | expr-node | ident | 18 | 9 | 0 | eok_cast:9 eok_negate:6 eok_le:3 | vlibc/negative/stdlib_src_abs_no_negation.c:103 `C`; vlibc/negative/stdlib_src_labs_negates_positive.c:106 `C` |
| 125 | integer | bool | non_arithmetic,zero | sys+macro | expr-node | ident | 2 | 2 | 0 | attribute-arg.expr:2 | vlibc/exit_redeclared_after.c:30 `C`; vlibc/negative/exit_redeclared_after_removed.c:30 `C` |
| 126 | integer | enum | is_named_constant_definition,named,zero | own-noend | expr-node,scope-list | n/a | 4 | 4 | 0 | eok_eq:4 | scalar/enum_class.cpp:7; scalar/enum_switch_scoped.cpp:7 |
| 127 | integer | integer | zero | none | init(dynamic-init) | n/a | 13 | 7 | 0 | -:13 | scalar/constant_front_end_made_designators.c:?; scalar/negative/constant_front_end_made_designators_wrong.c:? |
| 128 | integer | ptr | implicit_cast,zero | none | init(dynamic-init) | n/a | 6 | 6 | 6 | -:6 | scalar/constant_front_end_made_designators.c:?; scalar/negative/constant_front_end_made_designators_wrong.c:? |
| 129 | integer | enum | zero | none | init(dynamic-init) | n/a | 2 | 2 | 0 | -:2 | scalar/constant_front_end_made.cpp:?; scalar/negative/constant_front_end_made_wrong.cpp:? |
| 130 | integer | char | zero | none | init(dynamic-init) | n/a | 2 | 2 | 0 | -:2 | scalar/constant_front_end_made.cpp:?; scalar/negative/constant_front_end_made_wrong.cpp:? |
| 131 | integer | bool | zero | none | init(dynamic-init) | n/a | 2 | 2 | 0 | -:2 | scalar/constant_front_end_made.cpp:?; scalar/negative/constant_front_end_made_wrong.cpp:? |
| 132 | integer | integer | is_simple_zero,zero | own | init(dynamic-init) | lit-int | 5410 | 1967 | 9 | -:5410 | annotations/ghost_int_in_loop.c:13 `0`; annotations/ghost_seq_in_loop.c:12 `0` |
| 133 | integer | integer | - | own | init(dynamic-init) | lit-int | 1161 | 438 | 98 | -:1161 | annotations/pp_paste_ident_outer_harmless.c:26 `4`; annotations/source_macro_for_name_outside_ascii.c:18 `3` |
| 134 | integer | bool | non_arithmetic,zero | own | init(dynamic-init) | lit-bool | 24 | 14 | 1 | -:24 | memory/own_walk_break.c:18 `false`; memory/own_walk_nested.c:23 `false` |
| 135 | integer | integer | non_arithmetic | own | init(dynamic-init) | lit-int | 24 | 2 | 0 | -:24 | scalar/constant_written_literals.cpp:915 `017`; scalar/negative/constant_written_literals_wrong.cpp:2133 `017` |
| 136 | integer | enum | named,zero | own | init(dynamic-init) | ident | 15 | 13 | 4 | -:15 | memory/pointer_enum.c:12 `RED`; memory/pointer_params_types.c:41 `RED` |
| 137 | integer | enum | named | own | init(dynamic-init) | ident | 12 | 7 | 7 | -:12 | memory/pred_arg_operators.c:105 `GREEN`; memory/negative/pred_arg_operators_guard.c:105 `GREEN` |
| 138 | integer | char | - | own | init(dynamic-init) | lit-char | 11 | 11 | 0 | -:11 | scalar/char_literal.c:53 `'\x7f'`; scalar/char_literal_u8.c:22 `u8'\xff'` |
| 139 | integer | bool | non_arithmetic | own | init(dynamic-init) | lit-bool | 10 | 6 | 0 | -:10 | memory/ptr_step_values.c:190 `true`; memory/negative/ptr_step_values_wrong.c:207 `true` |
| 140 | integer | integer | non_arithmetic,zero | own | init(dynamic-init) | lit-int | 2 | 1 | 0 | -:2 | scalar/negative/conv_unsigned_assign.c:10 `0u` |
| 141 | integer | ptr | explicit_cast_applied,implicit_cast,zero | own | init(dynamic-init) | other | 2 | 2 | 2 | -:2 | scalar/constant_front_end_made_values.cpp:33 `P{}`; scalar/negative/constant_front_end_made_values_wrong.cpp:33 `P{}` |
| 142 | integer | enum | named | own | init(dynamic-init) | other | 2 | 2 | 0 | -:2 | scalar/constant_front_end_made_zeros.cpp:223 `E::b`; scalar/negative/constant_front_end_made_zeros_wrong.cpp:223 `E::b` |
| 143 | integer | integer | - | own+macro | init(dynamic-init) | ident | 63 | 10 | 4 | -:63 | annotations/pp_paste_ident_outer_harmless.c:28 `D`; annotations/two_readings_utf8_names.c:24 `W` |
| 144 | integer | integer | is_simple_zero,zero | own+macro | init(dynamic-init) | ident | 19 | 10 | 0 | -:19 | annotations/ghost_int_in_loop.c:14 `C`; annotations/pp_cmdline_plain.c:16 `C` |
| 145 | integer | integer | zero | none | init(variable) | n/a | 8 | 4 | 4 | -:8 | scalar/constant_front_end_made_values.cpp:?; scalar/constant_front_end_made_zeros.cpp:? |
| 146 | integer | bool | zero | none | init(variable) | n/a | 2 | 2 | 2 | -:2 | scalar/constant_front_end_made_values.cpp:?; scalar/negative/constant_front_end_made_values_wrong.cpp:? |
| 147 | integer | integer | is_simple_zero,zero | own | init(variable) | lit-int | 381 | 178 | 5 | -:381 | memory/compiler_calls_near.c:18 `0`; memory/fnptr_ct_global.c:8 `0` |
| 148 | integer | integer | - | own | init(variable) | lit-int | 296 | 150 | 30 | -:296 | memory/block_guard_global.c:9 `1`; memory/compiler_calls_near.cpp:15 `3` |
| 149 | integer | char | - | own | init(variable) | lit-char | 12 | 9 | 6 | -:12 | memory/negative/global_points_to_syntax_check.c:12 `'b'`; memory/negative/global_points_to_syntax_post.c:12 `'b'` |
| 150 | integer | bool | non_arithmetic | own | init(variable) | lit-bool | 10 | 5 | 4 | -:10 | scalar/const_global.c:11 `true`; scalar/negative/const_global_contract_div.c:10 `true` |
| 151 | integer | enum | named | own | init(variable) | ident | 9 | 9 | 7 | -:9 | memory/global_types.c:9 `GREEN`; memory/negative/global_types_check.c:9 `GREEN` |
| 152 | integer | integer | - | own | init(variable) | lit-char | 6 | 6 | 0 | -:6 | scalar/char_literal_const.c:8 `'\n'`; scalar/negative/char_literal_case_excluded.c:8 `'\n'` |
| 153 | integer | bool | non_arithmetic,zero | own | init(variable) | lit-bool | 2 | 1 | 1 | -:2 | scalar/negative/const_global_enabled_false.c:9 `false` |
| 154 | integer | integer | - | own+macro | init(variable) | ident | 2 | 2 | 2 | -:2 | scalar/constant_front_end_made.cpp:27 `I`; scalar/negative/constant_front_end_made_wrong.cpp:27 `I` |
| 155 | integer | enum | has_init,is_named_constant_definition,named,zero | own | no-referrer | other | 2 | 2 | 0 | -:2 | scalar/enum_switch_values.c:8 `B = 0`; scalar/negative/enum_switch_dup_post.c:7 `B = 0` |
| 156 | integer | integer | has_init,is_named_constant_definition,named,zero | own | no-referrer | other | 2 | 2 | 0 | -:2 | scalar/enum_switch_values.c:8 `B = 0`; scalar/negative/enum_switch_dup_post.c:7 `B = 0` |
| 157 | integer | enum | has_init,is_named_constant_definition,named | own | no-referrer | other | 2 | 2 | 0 | -:2 | scalar/constant_front_end_made.cpp:16 `middle = 5`; scalar/negative/constant_front_end_made_wrong.cpp:16 `middle = 5` |
| 158 | integer | integer | - | own+macro | no-referrer | ident | 918 | 232 | 0 | -:918 | annotations/lemma_call_each_iteration.c:17 `C`; annotations/lemma_calls_earlier_lemma.c:17 `C` |
| 159 | integer | integer | is_simple_zero,zero | own+macro | no-referrer | ident | 562 | 198 | 0 | -:562 | annotations/lemma_calls_earlier_lemma.c:28 `C`; annotations/requires_on_typedef.cpp:7 `C` |
| 160 | integer | bool | non_arithmetic | own+macro | no-referrer | ident | 6 | 3 | 0 | -:6 | memory/fnptr_ct_static_internal.c:9 `C`; memory/negative/fnptr_ct_impl_global.c:11 `C` |
| 161 | integer | enum | is_named_constant_definition,named | own-noend | no-referrer | n/a | 103 | 71 | 7 | -:103 | modules/ROOT/examples/integer-semantics/enum_order.c:8; modules/ROOT/examples/integer-semantics/enumeration_range.c:7 |
| 162 | integer | integer | is_named_constant_definition,named | own-noend | no-referrer | n/a | 74 | 54 | 0 | -:74 | modules/ROOT/examples/integer-semantics/enum_order.c:8; modules/ROOT/examples/integer-semantics/enumeration_range.c:7 |
| 163 | integer | enum | is_named_constant_definition,named,zero | own-noend | no-referrer | n/a | 11 | 11 | 11 | -:11 | scalar/enum_eq_signed_ok.c:10; scalar/enum_eq_truth_ok.c:8 |
| 164 | integer | integer | is_named_constant_definition,named,zero | own-noend | no-referrer | n/a | 9 | 9 | 0 | -:9 | scalar/enum_eq_signed_ok.c:10; scalar/enum_eq_truth_ok.c:8 |
| 165 | integer | enum | is_named_constant_definition,named,zero | own-noend | scope-list | n/a | 13 | 11 | 0 | -:13 | scalar/enum_class.cpp:8; scalar/constant_front_end_made.cpp:16 |
| 166 | integer | bool | non_arithmetic | own | static-assert.condition | lit-bool | 1 | 1 | 0 | -:1 | scalar/type_trait_remove_pointer.cpp:12 `true` |
| 167 | integer | integer | - | own | static-assert.condition | lit-char | 1 | 1 | 0 | -:1 | scalar/negative/static_assert_lone_char.c:8 `'\xff'` |
| 168 | integer | bool | non_arithmetic | own+macro | static-assert.condition | ident | 122 | 114 | 0 | -:122 | annotations/lemma_call_each_iteration.c:17 `C`; annotations/lemma_call_in_branch.c:18 `C` |
| 169 | integer | integer | - | own+macro | static-assert.condition | ident | 108 | 104 | 0 | -:108 | annotations/lemma_call_each_iteration.c:17 `C`; annotations/lemma_call_in_branch.c:18 `C` |
| 170 | string | array | not-a-literal | none | address-target | n/a | 35 | 35 | 0 | -:35 | memory/lit_assert_beside.c:?; memory/own_list_unfold_assert.c:? |
| 171 | string | array | ordinary-string-literal | none | address-target | n/a | 22 | 20 | 0 | -:22 | memory/lit_addr_subscript_forms.c:?; memory/lit_equal3_offsets.c:? |
| 172 | string | array | ordinary-string-literal | none | address-target,expr-node | n/a | 836 | 335 | 0 | eok_array_to_pointer:836 | long/memory/lit_long_64.c:?; long/memory/negative/heldgroup_lend_strcpy_into_range_param_wrong.c:? |
| 173 | string | array | ordinary-string-literal | none | attribute-arg | n/a | 2 | 1 | 0 | -:2 | memory/lit_nonvalue_only.c:? |
| 174 | string | array | ordinary-string-literal | none | expr-node | n/a | 229 | 114 | 0 | eok_array_to_pointer:224 enk_sizeof.expr:5 | annotations/two_readings_stringize.c:?; memory/heldgroup_alias_reads_kept_loop_abort.c:? |
| 175 | string | array | ordinary-string-literal | own | init(dynamic-init) | lit-str | 310 | 134 | 0 | -:310 | long/vlibc/string_cxx_strcmp.cpp:15 `"abc"`; long/vlibc/string_strcmp_differ.c:15 `"abd"` |
| 176 | string | array | is_partially_initialized,ordinary-string-literal,partial_aggr_value | own | init(dynamic-init) | lit-str | 55 | 24 | 0 | -:55 | memory/char_strinit_braced.c:13 `"\xff"`; memory/char_strinit_cxx_forms.cpp:11 `"x\xffz"` |
| 177 | string | array | ordinary-string-literal | own+macro | init(dynamic-init) | ident | 6 | 3 | 0 | -:6 | memory/lit_macro_user_array_init.c:12 `S`; memory/lit_macro_init_undef.c:15 `M` |
| 178 | string | array | is_partially_initialized,ordinary-string-literal,partial_aggr_value | own+macro | init(dynamic-init) | ident | 2 | 1 | 0 | -:2 | memory/lit_macro_user_array_init.c:13 `S` |
| 179 | string | array | ordinary-string-literal | none | init(variable) | n/a | 142 | 60 | 0 | -:142 | memory/char_strinit_global.c:?; memory/char_strinit_static_local.c:? |
| 180 | string | array | not-a-literal | none | init(variable) | n/a | 90 | 35 | 0 | -:90 | memory/lit_assert_beside.c:?; memory/own_list_unfold_assert.c:? |
| 181 | string | array | is_partially_initialized,ordinary-string-literal,partial_aggr_value | none | init(variable) | n/a | 14 | 4 | 0 | -:14 | memory/char_strinit_global.c:?; memory/char_strinit_static_local.c:? |
| 182 | string | array | ordinary-string-literal | own | init(variable) | lit-str | 2 | 1 | 0 | -:2 | memory/char_strinit_braced.c:20 `"abc"` |
| 183 | string | array | ordinary-string-literal | none | no-referrer | n/a | 12 | 5 | 0 | -:12 | scalar/static_assert_skipped.cpp:?; scalar/static_assert_skipped_gap.cpp:? |
| 184 | string | array | ordinary-string-literal | none | static-assert.string_literal | n/a | 478 | 172 | 0 | -:478 | annotations/lemma_call_each_iteration.c:?; annotations/lemma_call_in_branch.c:? |

184 groups; 0 failures
