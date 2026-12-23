# test-mutator-b, M4.7 session 5, report 2 (step 3, snapshot p1)

W = the worktree; S = W/build/m4.7/s5; B = S/test-mutator-b. [R] = run or read this session; [I] = inferred.

## Outcome
**No must-fail verified.** Every installed file and every probe file now gives its expected outcome on frozen/p1 [R: B/core.log, run2.log, run3.log]. No tool defect found; every first-run failure was a prediction or a test's own fault.

- Installed in W/tests/memory: **200 files** (77 verified, 88 error, 35 rejected), list B/core-fixed.txt; never q749/.
- Installed in W/doc/modules/ROOT/examples/memory: function_pointer_table.c, function_pointer_table_error.c.
- Retired: 11 pins deleted in the working tree (R12's ten and fnptr_cell_reject_range.c); fnptr_node_reject_array.c lost its L14 expect line, replaced by a comment line so that L13 stands.
- Probes, not installed: **91 files** (B/rest.txt, corrected copies under B/pr/); they show nothing further.
- `--check-headers` on W: 12,505 of 12,505 ok, 0 orphan goldens [R].
- Existing `rejected` fnptr pins and range_reject_function_pointer.c on p1: 182 files, 347 passed, 0 failed [R: B/pins.log].

First runs: core (200 files with the examples) 688 passed, 14 failed; then fixes and the 91: 298 passed, 5 failed; then 4 files: 16 passed, 0 failed.

## (d) The message of function_pointer_table_error.c [R: run on frozen/p1; as predicted]
    function_pointer_table_error.c:32: error: null-dereference: calls `steps[op]`, which may be null
    function_pointer_table_error.c:32: note: a call through a function pointer needs it to be non-null
function_pointer_table.c verifies (7 functions), c23 and c++20, native-ok.

## Corrected expectations (all in new tests; no existing expect line but the node pin's, as you named it)
| test (fnptr_...) | now | reason |
|---|---|---|
| const_tab_reject_folded_contract | clause `x > 0 && ct[1] != NULL`; c-only | the front end folds only inside a larger expression (record item 10); your ruling |
| NEW const_tab_contract_literal, _hole | verified; `precondition` | your ruling: the bare `ct[0] != NULL` is accepted |
| const_tab_two_types, _plain | call moved out of `check`; two calls bound to locals | `call_in_annotation`, `unsequenced_calls` (existing rules) |
| result_parameter, _wrong; tab_range_decay | calls bound to locals | `unsequenced_calls` |
| tab_unsequenced | `rejected cerastes-unsequenced_modification` | as `f(i++, i)` |
| NEW tab_sequenced_index | `out-of-bounds` | tab_sequenced needs an error twin once the above is a rejection |
| NEW tab_sequenced_element, tab_unsequenced_element | verified; `unsequenced` | keeps R4 pinned as a proof obligation: `t[0](step(&t[0]))` |
| tab_grant_struct_nothing, _nested_nothing, their _unmet | callee has `ensures(cerastes_live(s))` | without it `lifetime` on `&o`, as for `int` |
| tab_member_pointer_no_atom | `out-of-bounds` and `permission` | the same two rows over an `int` member array (probed on p1) |
| tab_redecl | null test before the call | an external global is unknown in C++ (0041 item 3) |
| tab_grant_type_nothing, _unmet | removed | your ruling (`K **` parameter of a function type: M8) |
| tab_reject_grant_type | `unsupported_type @ L16`, twin tab_grant_nothing | the same ruling |
| tab_reject_static_handed_out | removed | your ruling |
| forall_reject_call / _designator / _two_k | `call_in_annotation @ L18` / L23 / L29 | existing tag; reported at the quantifier's use |
| tab_reject_designator_init, _union | `unsupported_declaration` (union: two, L12 and L20) | existing texts |
| tab_reject_void_cast | program now `(void *)a != NULL`, line and tag as predicted | a `void *` local was refused as a type before the conversion was read: it pinned nothing; now the item 9 text |
| tab_range_owns_wrong_ensures | the caller checks `t[0]` only | it failed for two reasons (postcondition and the check) |
| const_tab_reject_matrix | symbolic index `m[i][0]` | in C `m[0][0]` folds and draws a second rejection |
| const_tab_reject_struct | second `unsupported_expression @ L32` | the use of a refused `const` array of structures, existing text |
| const_tab_reject_null_comma, _null_index_expression | the callee function removed (two rejections) | in a `return` nothing is folded: the callee is read, `null-dereference` |
| const_tab_reject_null_conditional | the callee's line is `unsupported_type` | a `?:` between function pointers as a callee is refused earlier |
| NEW const_tab_callee_forms, _null | verified; two `null-dereference` | pins that reading for `(0, ct[c])(x)` and `ct[a - b](x)` in a `return` |
| tab_matrix_row_parameter_index (probe) | second `out-of-bounds` | an `int` matrix row parameter gives the same three |
| modes | const_tab_external(+_wrong), reject_extern, reject_null_past_arithmetic, reject_past_end_arithmetic: c23, c++20; 10 others `// c-only:` with the reason | the harness requires both modes or a reason; verdicts run in c++20 |

## Failures that are not a prediction's fault
None of the tool. Two were mine while correcting (an unused local natively; `step` not promising a non-null element) and are fixed.

## For the page or the record (behaviour a user will see; not defects as far as I can tell)
- Whether an element of a `const` table is folded depends on the statement: `int b = (ct[2 - 1])(5);` is refused ("... whose index is not a literal constant (the front end folded it ...)"), `return (ct[2 - 1])(x);` is accepted [R]. With the contract-clause case (`ct[1] != NULL` accepted, `x > 0 && ct[1] != NULL` refused), one sentence on the page would cover both.
- Over a null element the unfolded forms in a `return` give `null-dereference`; past the end the front end's `subscript_out_of_range` [R: B/probes/callee/].

## Times
No installed or probe test takes over 20 s: 464 single runs at 5 at a time, the longest 16.7 s (negative/fnptr_forall_copy_loop_wrong.c, c23; 12.3 s c++20), then 11.6 s [R: B/times.txt].

## Not run
The mutation check (viper_mutate.py), lints, check.sh, q749/. The runs are of p1 (before Audit R's and any later fix).
No process of mine left.
