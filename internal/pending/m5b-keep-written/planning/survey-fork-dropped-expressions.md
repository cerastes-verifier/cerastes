# EDG survey: what "keep the expression always" takes

All at 9a224d16f2, by reading only; nothing was run. [R] read, [I] inferred.

## Surprises

1. **One site drops all four probes, and its region test is always true.** `evaluate_expr` tests `in_file_scope(result_con)` (interpret.c:36857). Its callers pass a `local_constant()`, which is always in the file-scope region (il_alloc.c:1032-1066) [R]. So every mixed tree is dropped, wherever the constant ends up [I: I did not trace every `result_con`].
2. **`find`'s default argument makes the tree mixed because of its cast.**
   - Copying a default argument copies the `enk_constant` node but shares the file-scope constant (il.c:24183-24203) [R].
   - `size_type __pos = 0` has a backing cast from `int` (exprutil.c:10730-10800), so that cast node lies in file scope.
   - The mixed test follows constants into their `expr` (il.c:27038, il_walk.c:2970) [R].
   - Predictions [I]: an `int p = 0` default does not trigger the drop. A namespace-scope enumerator written `E = 1 + 1` does, because its node points at the enumerator's own constant (il.c:9834-9860).
3. **Copying the tree instead would abort on x9_find.** `copy_expr_tree` hits `unexpected_condition` on `enk_statement` (il.c:24615-24632) [R].
4. **Some sites change what was written instead of dropping it.** In file-scope memory inside a function, `sizeof expr` is recorded as `sizeof(type)` (expr.c:15463-15474; `alignof` 15761-15772) [R].
5. **The drop is upstream's**: 20f4cc541d, 2 Sep 2026, no test in the commit [R]. The sibling `interpret_constexpr_call` records without a mixed test (interpret.c:37295-37301) [R].
6. **Side find:** expr.c:54773 discards the result of `copy_expr_tree`. That code is not compiled for cerastes [R].

## 1. Drop sites

**(a) The macro.** `BACKING_EXPR_FOR_NONTYPE_TEMPL_ARG` is FALSE (host_envir.h:1536-1545), so exprutil.h:1394 applies. `ek_pp` never records, and `ek_template_arg` records only inside a template declaration [R]. It has 38 callers:

| Guards | Sites |
|---|---|
| Interpreter result | interpret.c 36856, 37297; exprutil.c 6619, 6945; expr.c 47652 |
| Pairwise folding, casts | exprutil.c 10730, 15864, 15995, 16940, 17361; expr.c 30691, 31675, 35755 |
| `sizeof`, `alignof`, `noexcept`, `offsetof`, traits, builtins | expr.c 5449, 5881, 5908, 15460, 15759, 15994, 16101, 16435, 17245, 20469 |
| Names, value conversion, addresses | exprutil.c 6580, 6908, 17671, 21232, 23136, 23720, 24024; overload.c 12785 |
| Class values, constructors | exprutil.c 7414, 18682; overload.c 22907, 26664, 28524 |
| GNU extension mark; final wipe of a template argument | expr.c 43339; 55257 |

**(b)-(d) Sites that lose the expression** [R unless marked]:

| Site | Condition | Example |
|---|---|---|
| interpret.c:36854-36868 | mixed tree | the four probes |
| same; 37295 | `expr->next != NULL` | operand already on a list; no source example found |
| interpret.c:37130-37149 with il.c:7084-7091 | the interpreted node is already a constant (master-copy option) | reachability not traced |
| expr.c:55257, plus the macro | template argument outside a template | `A<f() + 1>` |
| exprutil.c:17671-17681 | local variable named while in file-scope memory | `const int n = 4; struct L { int b : n; };`, `enum { E = n }` |
| overload.c:12787-12794; exprutil.c:22848-22857 | selector dropped, same situation | `s.E` in a local class |
| il.c:6297-6300 (`copy_constant`) | clears `local_expr_ref`; the copy has neither pointer nor reference | copy of a constant with an indirect expression |
| il.c:7092-7097 | copy from file scope to function scope | |
| il.c:5701-5703 | no function scope reachable | |
| exprutil.c:8726 | value of a template parameter | `int a[N]` in an instance |
| expr.c:56809; il.c:21830, 22813, 23455, 23465 | rescan or substitution | constant in an instantiated signature |
| exprutil.c:10207-10216 | template argument in a prototype instantiation: no scope, or a statement expression | |
| exprutil.c:10733-10750 | long static initializer: implicit cast only (`orig_type` kept) | `unsigned char b[] = {…}` |
| decl_spec.c:6037 | enumerator without `=` | `B` in `{A = f(), B}` |

- exprutil.c:23148-23157 only clears an expression that another site already declined.
- The other `->expr = NULL` hits I opened are compiler-made constants, temporary clears or reclaiming. I did not open every hit in il_alloc.c, lower_il.c and statements.c.
- The mixed tests at expr.c:54758-54768 are not compiled for cerastes.
- il.c:5687 keeps the expression: it copies the tree and records a reference.

**(e) Consumers** [R]:

| Consumer | Keeps the expression? |
|---|---|
| Array bound | Yes, in `variant.array.bound_constant` (il_def.h:10387), or as `lerk_array_bound` if it names a local entity (declarator.c:5216-5250). Skipped for a bare named constant; a lambda call still gets a `lerk_constant_expr` |
| `case` | Yes (expr.c:58307-58318, statements.c:8971) |
| Enumerator with `=` | Yes (decl_spec.c:5765, 6195); scanned in file-scope memory |
| Bit-field width | Yes (class_decl.c:22065-22130, 20860); scanned in file-scope memory |
| `alignas` | Yes, with a repair for a dropped one (attribute.c:2757-2770) |
| Template argument | No |
| `static_assert` | Yes, no mixed test (interpret.c:36948, decls.c:15819) |
| `constexpr` scalar, aggregate element | Via `evaluate_expr` (overload.c:27735) |
| Whole dynamic initializer | Yes, always (interpret.c:37586-37604) |

## 2. The local reference mechanism [R]

- **Structure:** `a_local_expr_node_ref` holds `next`, `expr`, `kind` and a tagged `referrer` (il_def.h:14910-14937). The list is `expr_node_refs`, on function scopes only (18748).
- **Kinds:** `generic_sizeof` and `tpl_param_expr` need `PROTOTYPE_INSTANTIATIONS_IN_IL`. Always present: `array_bound`, `dep_array_bound`, `decltype`, `bit_field_width`, `constant_expr`, `scoped_expr`.
- **Creation:** `make_local_expr_node_ref` (il.c:14978). The expression must be outside file scope and the referrer inside it. It sets the referrer's `enclosing_routine` and flag.
- **Lookup:** `find_local_expr_node` (15146) searches linearly by referrer and kind. `expr_node_from_constant` (15206) is the general reader.
- **Copying:** only array types duplicate an entry (15919-15925). Constants do not.
- **Copy option:** `CE_COPYING_FOR_LOCAL_EXPR_NODE_REF` also copies constants and reuses nodes already copied.
- **Walk:** walk_entry.h:3058 and 4003-4011, except in the needed-flag walk.
- **Display:** "array-bound referrer", "constant-expr referrer" and so on (il_display.c:4688-4726).

## 3. `vla_dimensions` [R]

- **Structure:** `next`, `type`, `dimension_expr`, `original_dimension`, `in_prototype_scope`, `has_size_statement`, `position` (il_def.h:11140).
- **Filled** by `array_declarator` (declarator.c:5141-5164) through `make_vla_dimension` (il.c:17564), also in expression contexts. C parameters go through a fixup list (func_def.c:900-930).
- **Copied type:** gets an entry that points to the original one (il.c:15902-15916).
- **Survival:** I found no code that unlinks an entry when its type is discarded, so it stays until the body is eliminated or lowered [I].
- `--il_display` omits the list for C++ (il_display.c:7195).

## 4. Removing the mixed drop

**Why it exists.** The commit message says only "aborts uncovered by overnight testing". Two structures are bad:
- a file-scope node that points into a function's memory;
- a file-scope node reached directly from a function's tree, which is lost on IL write and read (il.c:5688-5694).

A function's tree that reaches a file-scope *constant* with its own expression is neither. Every run-time call with such a default has that shape [I].

**Smallest fix [I].** In `check_node_for_mixed_memory_regions` (il.c:27171), set `suppress_subtree_walk` at an `enk_constant` whose constant is in file scope. All four probes then stop being mixed, and x9_find needs no copy. The same function decides at il.c:5687 and exprutil.c:10182, so a stock build with IL write and read must test it.

**Trees that are still mixed.**
- Copy them late, where the constant is allocated. `interpret_expr` also runs speculatively, so copying there wastes memory.
- `fix_memory_region_problems_in_copied_constant` covers only a file-scope constant whose top node is in function memory. It would also need the reverse case and function-scope constants.
- A tree with a statement expression cannot be copied: keep the drop and flag it.

**Is a function scope reachable?** `get_innermost_function_scope` handles local classes and alias templates (scope_stk.c:15512); other instantiation contexts can return NULL. At file scope all nodes are file-scope, so a tree is mixed only if it names a routine's variable [I].

## 5. The probes

All are dropped at interpret.c:36854-36868, by the cast behind `__pos = 0`. Code paths [R], outcome [I].

| Probe | Reached through |
|---|---|
| x9_find | bound of the cast's type: expr.c:54565 → `expr_interpret_expression_operand` |
| z21 | same path, declared array |
| dropped_case | expr.c:58308 → 47493 |
| c09 | twice: the bound `DIFF`, then all of `x` |

In c09, a `constexpr` variable sets `in_consteval_context` (decl_inits.c:5809), which turns pairwise folding off (exprutil.c:15796). The whole tree is then interpreted at overload.c:27735, and `MIX`'s unevaluated call makes it mixed. Without `MIX`, `x` keeps its expression, but the bound inside it is still lost.

## 6. Cost of "always"

**Functions to change:**
- the mixed check;
- `fix_memory_region_problems_in_copied_constant` and `copy_constant` or its callers;
- `expr_to_record_for_variable`, `scan_sizeof_operator`, `scan_alignof_operator`;
- the two selector sites;
- the template-argument path.

**Risks:**
- **IL write/read:** see section 4.
- **Lowering:** the macro's other variant limits recording (exprutil.h:1376-1386), and the fix-up refuses to add references during lowering (il.c:5661).
- **Generators and type names:** cp_gen_be.c and il_to_str.c print kept expressions, so recorded test output will change [I].
- **Mangling:** lower_name.c:4630 uses `con->expr` in dependent expressions, so names can change [I].
- **Rescans:** expressions are cleared because their nodes may be reclaimed. Keeping them needs copies.
- **Sharing and memory:** a constant with an expression is never shared (il.c:9864).

**Cannot be kept, even in principle:**
- `#if` constants, which are never saved;
- a template argument *at the instance*: many spellings share one instance (host_envir.h:1521-1528), so only the use site could hold it;
- enumerators without `=`, and subobjects the interpreter makes;
- a statement expression that needs copying.

**Main limit:** a literal has `expr == NULL` by design (il_def.h:4798). With the expression alone, a missed site still looks like a literal. Only a positive mark, or a "lost" bit set at each drop, closes that.

## 7. A list of bounds

**Where bounds are scanned.** `scan_nonconstant_dimension_expression` is the real name (expr.c:54461). It interprets at 54565, and the tree is intact just before that. Bounds that must be constant take another path: `scan_constant_dimension_expression` (54445) → `process_converted_constant_expression`, interpreted at 47493. Both need the hook.

**What a new list takes:**
- a structure and IL kind; fields for expression, position and a nullable type;
- allocation, scope initialization (il_alloc.c:4750), walk, display and size table;
- handling in inlining (inline.c:1997) and lowering (lower_il.c:22673).

No copy is needed when the bound is scanned in the function's memory.

**Cheaper variant [I]:** always create a `lerk_array_bound` entry. It uses an existing kind and outlives a discarded type. It also sets the type's flag, which il_to_str.c:3837 and cerastes read as "names a local".

**Not covered:**
- `case` labels, initializers, elements, enumerators, bit-field widths and template arguments. That means dropped_case and c09's `x`; c09's inner bound would be listed;
- bounds at file scope, which stay on the type;
- bounds in local classes, which are scanned in file-scope memory (scope_stk.c:3042-3052) and would need a copy.