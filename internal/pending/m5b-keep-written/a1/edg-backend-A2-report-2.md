# edg-backend-A2, report 2: the field (commit 2 of the fork, record 0084)

## Commit
**`789b19d6a797279e35599e700ee060dec300a464`** on `cerastes-keep-written` (F), on top of merge `af87a2a638` of branch `0035` (`fe443d74f1`).
"A constant records that its value was written [GH #?]", author Matt Borland, no trailer.  Diff: `git -C F diff af87a2a638 789b19d6a7`.
Nothing pushed.  A change asked by Audit M becomes an amend by the successor.  0036, the event and the merges of 0037 to 0039 are A3's.

## Table C (tables/tc.md section 4): what each edit became (F/src)
| E | where | what |
|---|---|---|
| E1 | il.c `copy_constant` | source with `expr` or `local_expr_ref`: the copy is cno_unknown |
| E2 | folding.c `type_change_constant_full`, before the copy back | cleared unless implicit and the types identical |
| E3 | exprutil.c `cast_operand_full`, il.c `carries_literal_origin` | implicit, operand literal, no expr, integer to integer (no enum, no bool, no pointer), same value |
| E4 | folding.c end of `unary_operation`, `binary_operation` | cleared |
| E5 | folding.c `do_padd`, `do_pdiff` | cleared |
| E6 | folding.c `fold_base_class_cast`, `fold_derived_class_cast`, `fold_pm_base_class_cast`, `fold_pm_derived_class_cast`, `fold_field_selection` | cleared |
| E7 | folding.c `implicit_or_explicit_cast` | cleared, implicit too |
| E8 | folding.c `fold_gnu_builtin_function_call_if_possible` | cleared when folded |
| E9 | folding.c `constant_value_at_address` (its one return) | cleared; `fold_object_expr` needs no edit (it copies the target that this return filled) |
| E10 | exprutil.c `make_sym_constant_operand`, `is_enumerator_definition` | cno_enumerator or cno_unknown on every path (C fixed-type enumerators included; a const-qualified member constant excluded) |
| E11 | exprutil.c `var_constant_value_full` (`copy_for_reuse` only, copy first), folding.c `constant_prvalue_pointer_full`, il.c `copy_template_param_expr` | cleared on the copy; a deep copy of an aggregate clears its members (`forget_origin_of_constant_copy`) |
| E12 | exprutil.c `conv_glvalue_expr_to_prvalue` | copy and clear, never in place |
| E13 | exprutil.c `do_question_operation` | cleared on the result operand |
| E14 | none (scratch copy, never stored) | |
| E15 | `drop_constant_expr` in class_decl.c, decl_spec.c, expr.c (spaceship, literal operator, bool constant, reflection, template arguments, rescan), exprutil.c (`clone_operand`, interpret/reclaim/extract sites, `prep_generic_template_argument_list`), folding.c (base casts, `type_change_constant_full`, `constant_glvalue_address_full`), il.c (`fix_memory_region_problems_in_copied_constant`, `alloc_shareable_constant`, rescan and substitution copies), interpret.c (base cast and token-sequence sites) | not edited, with reason: detach-and-restore sites (attribute.c, `prep_default_arg_expr`, il_to_str.c, `var_constant_value_full`, interpret.c `fold_field_selection` sites); `conv_glvalue_expr_to_prvalue` and `i_copy_constant_full` follow a `copy_constant` that E1 covers; inline.c, lower_il.c are stock lowering |
| E16 | expr.c `__builtin_choose_expr` (both), `_Generic`, `__real`, statement expression, `__builtin_addressof`, Microsoft `(void)0`, `__extension__` (after the node is made: the node keeps the literal), member selection of a constant | compound literal (30397) not edited: automatic is kept by rule, static is refused by M9 (C test) |
| E17 | il.c `copy_template_param_expr` (two raw copies), `copy_template_param_cast_constant`, `copy_template_param_con` (parameter: copy, never clear the argument's; generic-initializer and type-substitution copies; sizeof raw copy), exprutil.c `substitute_expr` | |
| E18 | interpret.c `make_interpreter_copy_of_constant` (only with a local ref), `copy_interpreter_object_to_constant` (run-time constant) | |
| E19 | decl_spec.c `scan_enumerator_list` (per enumerator), `check_enum_value_for_fixed_underlying_type` (wrap, trim), `change_enum_constants_type` | |
| E20 (M9) | exprutil.c `set_operand_written_range`, `operand_stands_as_written`, `check_operand_constant_origin`; sinks `extract_constant_from_operand` (also the shared constant behind the name reference) and `alloc_node_for_constant_operand`; expr.c `convert_generic_aggr_init_element`, the parenthesis scanner, `set_trapped_paren_position` (sizeof, alignof, typeof); handed on by `cast_operand_full`; cleared by `clear_operand` | |
| E21 | expr.c `record_literal_origin` at the float, string, `__null`, `nullptr`, integer/char/bool births of `scan_expr_full` (not `tok_gen_constant`); value 3's range at the end of `scan_identifier` | |
| E22 | il_alloc.c `set_constant_kind`, `clear_constant` | |
| E23 | il.c `clear_origin_of_explained_constant` in `move_local_constant_to_il`, `alloc_unshared_constant_full`, `alloc_shareable_constant`, `add_backing_expression_for_named_constant`; exprutil.c `conv_glvalue_expr_to_prvalue`, `conv_glvalue_to_prvalue` | |
| M2 value 2 | il.c `record_empty_initializer_origin`: overload.c `value_initialization` (both), decl_inits.c `fold_empty_parens_cast_to_aggregate`, `def_initializer`, `aggr_init_class_remainder_if_needed` (base, member left out), statements.c `check_void_return_okay` | |
| M1 aggregates | decl_inits.c `record_written_list_origin`, `aggregate_has_no_members` at the ends of `aggr_init_array`, `aggr_init_class` (elided braces count; a parenthesized list does not) | |
| M6 | il.c `compare_constants`, `forget_origin_of_shared_string` (option A: both pooled finds and the symbol path) | |
| M7 | il_def.h enum, field, `EDG_CONSTANT_ORIGIN`; il_display.c (with a `check_assertion` that no displayed constant has both); ext_intf.rst "Constant Origins" (strings, and the places that record nothing); src/pending_changes/gh-constant-origin.txt | |

## Additions beyond the table
- M4 where an expression is attached after the birth: folding.c `add_temp_init_backing_expression`, declarator.c `array_declarator` (a bound),
  interpret.c (four result sites), overload.c `prep_class_bitwise_copy_operand`.
- M9 compares the coordinates that the configuration records (all four only with FULLY_RESOLVED_MACRO_POSITIONS; the test configuration has
  it FALSE: counsel's "nothing without it" would have shown no origin there).
- Parenthesized aggregate initialization is not marked (the record says "braced list").
- A template argument that the interpreter evaluates has no origin (`B9{2119, 2120}`); a braced class template argument has none on the
  aggregate (M9).  Settled by the coordinator: keep.

## gh-725: can an `enk_constant` node in a function's region point at a constant on the stack?
No.  The only place that makes a node point at a constant that is not an IL entry is `constant_conv_function_result` (exprutil.c,
`src_node->variant.constant.ptr = &source_operand->variant.constant`; no other assignment of a constant's address to `constant.ptr`
exists).  It allocates `src_node` with the file-scope region switched in, and the nodes that it adds later are operations; the other
branch copies an expression operand's node, whose constant is an IL entry.  So K asks `in_file_scope` of a constant only at a node that is
not in file scope, and only there can the answer change a verdict.  There is no cheap "is this an IL entry" question (the magic number
exists only with EXPENSIVE_CHECKING).  Audit X read the same (re-read 1).

## Run, with results (old computer, lane `~/cerastes-lanes/keep-written`)
- **Six suites**, both 64-bit configurations, on `kw-snap-3` (the commit's code; the commit adds one ext_intf paragraph and the note's
  lines) against the commit's expectations: **no abort, no new failure**.  Every difference (`S/edg-backend-A2/diffsum-f3.txt`):
  (a) the 10 new field tests (no recording yet; now recorded; `edg_x86_64_cp` REQUIREMENTS NOT MET, 20 lines added);
  (b) `origin:` lines only: `EDGcpfe24848`, `GH-kept-expressions`(`-stmt-expr`), 20 `GH-postfunc*/predicate-instance/reg/result-name*/spec-only-*-ok*/typedef-fn*` tests;
  (c) M6, values unchanged: `edg/cmeerw/gnats-26294-fn-disp` (IL numbering: shared 1s and 2s now two constants each), `gnats-27216` in cp
      (generated `and_c< ((int)0)...>` for `(0)...`: `int{}`'s constant no longer shares the plain 0's; up, pin and 0035 print `(0)` [run]);
  (d) the base run's own mismatches, same text: coroutines `pr106188`, `lambda-04-templ-parm`, `pr115905`, `gnats/21769`, `cwg1835`, `cwg2881`.
  `gh-725`, `constexpr-switch2`, `attr-no-dangling9`, `p2-0x`, `builtin_file_name` clean [run].
- **Recordings** (`-W`, `runs/w-field`): 0 differences after, both configurations.  Diff for review: `S/edg-backend-A2/rto.diff`.  `-W` also
  re-sorted `edg_x86_64_cp/changes.log` and deleted cp recordings of other configurations of `gnats-26294`; neither was taken.
- **The field's 10 tests**, stock `cpfe` of the m86 build: all pass in both cases [run].  M5-off run: `S/suites/m9-bites.txt`, `S/tables/m9-bites.md`.
- **Copy lists made again**, both builds: only my own new copies (`tc-diff.txt`); writes of `expr` compared (`tc-writes-diff.txt`).
- `edg-collect-changes --check` with a number for `#?`: my two notes pass; three older notes of the series fail it (`gh-first-declaration`
  "noconst", `gh-incomplete-place-operands` and `gh-separate-pp-tokens` summary lines): not mine, not touched.
- **Not run:** the other configurations (edg_x86_32, macos, windows, variants, legacy): their recordings of tests that print IL will differ
  by `origin:` lines; no `cerastes verify` run.

## What an auditor should try first
- Forms that hand on a constant and are not in Table C: `x.*pm`, `__builtin_launder`, `__builtin_bit_cast`, `co_yield`, `new int(5)`,
  `int x(5)`, a statement expression inside a template argument.
- Macro texts where the first and last token are one (`#define E (ONE == D ? T : ONE)`): M9 is blind there, M5 must hold.
- The clears on IL nodes (E9, E11, E12, E17, E18) and `clear_origin_of_explained_constant`: no test holds them beyond the display
  assertion (`S/tables/m9-bites.md`).  Programs I would try: a member or element read of a `constexpr` aggregate (E9, E12); a named
  constant in a template argument and in `sizeof` (E11); a template instance with a literal argument (E17); a `consteval` result and an
  address constant rebuilt by the interpreter (E18); for E23 a constant that gets an expression after allocation (a declared array's
  bound, `sizeof` of a local, a Microsoft-mode `case` label conversion).

## Counsel
1 call (of 3): names (`counsel-report-edg-backend-A2-1.md`): taken, `cno_empty_initializer` included.
