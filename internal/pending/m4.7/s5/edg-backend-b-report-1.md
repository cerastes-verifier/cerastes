# edg-backend-b report 1 (M4.7 s5, Part R, phase 1: the reader)

S = `$W/build/m4.7/s5`, D = `S/edg-backend-b`. [R] = run or read this session, [I] = inferred.

## Outcome

The reader stands: plan points 1 to 11 with D1, D2, O1 open, O3 refused, O2 (749) still refused. [R] Builds without a warning, format clean.

- **Pre-registered tests with Silicon** (the set as it stood at 14:00Z, one run at a time through memrun): c23 218 accepted programs, 213 as predicted; c++20 217, 212 as predicted (D/sil.txt, D/silcpp.txt). Every other mismatch is listed below; none is a wrong program that verifies against the record except as noted in decision 2.
- **Existing Viper**: 2720 of 2720 regenerated files over `fnptr_* array_* matrix_* forall_* const_array_* struct_array_*` are byte-identical to `S/m1/vpr` [R: D/vprdiff.txt; every "difference" there is "only in base", not regenerated].
- **Existing rejections** against `S/m1/rejections.txt` [R: D/rejections.txt]: the R12 flips, plus **two pins outside R12's plain list**:
  - `fnptr_cell_reject_range.c` (L18, L23) now verifies: it pins the two range forms R5 opens. It must flip.
  - `fnptr_node_reject_array.c`: the L14 error is gone (the member array is read), L13 stays (the node is still refused). Its second `expect:` line has to go.
  - `fnptr_cell_reject_subscript.c` flips to `lifetime` / `null-dereference` at L34 and L40 (the mutator's doubt 3).

## Decisions needed

1. **A `K **` parameter of a function type** (`typedef void visit_fn(unop_fn **t)`) is refused (`unsupported_type`), as before this session: `fn_routine_signature` reads parameters by `signature_vtype`. Record item 1 ("what a function's signature takes") would allow it; no Part R line names it. Pre-registered `fnptr_tab_grant_type_nothing{,_unmet}` and `reject_grant_type` expect it. Fail closed. Opening it: about 10 lines here (`fn_type_of` for that parameter) plus check.cpp's view [I]. I built nothing.
2. **A folded element in a contract** is refused as record item 10 says, but the front end folds one only inside a larger expression: `requires(ct[1] != NULL)` and `requires(p == ct[1])` read the cell and are accepted; `requires(x > 0 && ct[1] != NULL)` is refused [R: D/il/fc.c]. So the record's sentence holds for what is folded, and a user sees it depend on the clause's shape. Recommendation: keep for Commit 6, say it on the page; accepting it needs the tables read before the contracts.
3. **A plain `static` table handed out** (`fnptr_tab_reject_static_handed_out`): exit 3 ("Silicon's own check of the postcondition of `where`") beside a `permission` error. Same for `static int tab[2]` on base0 [R: D/il/so.c]. I agree with il-analyst-b: build nothing, fix the test and the record's sentence, note the exit-3 text for M8.

## The advisor's probe [R: D/il/{n,m2,pp,cx.cpp}]

Nothing past the end folds. `ct[N]`, `ct[N + 1]`, `ct[-1]`, `*(ct + N)`, `(ct + 1)[N - 1]` are ordinary expressions as a value, a callee and under `!= NULL` (warning 175 / 170); in a static initializer the subscripts are a C error. Ordinary ones end at `out-of-bounds`, or at record 0075 item 11's "pointer arithmetic" refusal. In range, `*(ct + c)`, `(ct + 1)[c]`, `(0, ct[c])`, `1 ? ct[c] : ct[0]`, `ct[3 - 1]` fold, each with its own tree, and each is refused. So `fn_source` judges a null constant by its tree as built. In range `ct[c]` folds in assignments, arguments and initializers, not in `return ct[c]`.

For 749: `fn_t **q = t;` from a `K *const *` is a warning plus a generated cast in stock EDG, and an error (167 / 144) under `cerastes verify`'s options [R: D/il/decay.c]. C++: an error. `peel_fn_casts` compares depths only and would read through such a cast: 6b must close that.

## Design

K of an element is read by `fn_type_of` inside `array_vtype`; every object that may be declared twice then takes the K of **every declaration's own type** and puts it in place of the composite's (`fn_leaf_type`, `vir_with_fn_leaf`). A node's type check accepts the VIR's K through arrays (`same_fn_chain`), and every destination still compares K. A `const` table is read after functions exist; a folded element is read from its subscript tree.

| position or site | function (`encode.cpp`) | accepts | refuses |
|---|---|---|---|
| element of an array, matrix, member array, literal | `array_vtype` | K, `K **` (any depth), structures that hold K | what `fn_type_of` refuses (`volatile`, `_Atomic`, ..) |
| global / `static` local array | `global_vtype` + `variable_fn_type(leaf)` | one K over all declarations | two K: `annotation_mismatch` |
| automatic array | `declaration` + `fn_leaf_type` | K of `declared_type` | a composite reading that differs |
| parameter `K *t[]`, row `K t[][3]` | `parameter_vtype`, `fn_type_of`, `fn_signature_type(leaf)` | every declaration the same K | rows of K in `pure`, predicate, lemma, library signatures |
| result | `result_vtype` | K, `K **`, with a body or without | specification functions |
| initializer element | `array_element_value`, `read_array_element` | names, `&f`, null, folded element: a conversion site each | other K; designators `[i] =` (as both models) |
| argument, `return`, assignment, comparison | `value_as`, the argument check (`vir_fn_in_chain`) | equal chains | any other K at any level, matrices included |
| subscript, step, range, `owns_range` over `K **` / struct with K | gates removed | as over an enumeration | step or range over `K *` itself; `owning(n)` (counted: M8); counted allocation (existing texts) |
| `const` table | `const_array_gate`, `encode_read_only_global` | element K (also through `kref`) | matrix, structures, `K **`: S15 |
| folded `ct[c]` | `fn_source`, `fn_table_element` | table named directly, static storage, literal index, agrees with initializer | every other tree, local tables, contracts, `pure` |
| quantifier | `read_forall_function`, `check_signature` | a `K **` parameter | a K parameter; designator in the body (`fn_designator`); matrices (as integers) |

Also: point (6)'s text is now "cerastes cannot tell who holds that block"; R11's texts moved; `M4.7, not built yet` is gone from `encode.cpp`. Whole-array atoms over global and member K arrays needed nothing (they verify) [R: D/il/ga.c].

## Pre-registered predictions that are wrong

| test | what happens | fix |
|---|---|---|
| `const_tab_reject_folded_contract` | `ct[0] != NULL` alone is not folded: verified | `x > 0 && ct[1] != NULL` (decision 2) |
| `const_tab_two_types{,_plain}` | a call through a pointer in a `check`: `call_in_annotation` | move the call out of the `check` |
| `result_parameter{,_wrong}`, `tab_range_decay` | two calls in one expression: `unsequenced_calls` | bind to locals |
| `tab_unsequenced` | `rejected unsequenced_modification`, as `f(i++, i)` | change the expect line |
| `tab_grant_{struct,nested}_nothing` | `lifetime` on `&o`: callee has `live` and no `ensures` (same for `int` on base0) | add the `ensures` |
| `tab_member_pointer_no_atom` | two errors at the line: `out-of-bounds` and `permission` | expect both |
| `tab_redecl` (c++20 only) | an external global is unknown in C++ (0041 item 3): `null-dereference` | `static`, or c23 only |
| `tab_grant_type_*`, `reject_grant_type` | decision 1 | |
| `tab_reject_static_handed_out` | decision 3 | |
| `forall_reject_call` | `call_in_annotation` @ L18 | change |
| `forall_reject_designator`, `_two_k` | reported at the quantifier's use (L23, L29) | change the line |
| `tab_reject_designator_init`, `_union` | `unsupported_declaration` (existing texts) | change |
| `tab_reject_void_cast` | `unsupported_type` @ L20 and L21 (`void *` local) | change |

## Files, not run

Changed: `src/backend/encode.cpp`, `internal/encoding.md` (my section and il-analyst-b's text), `internal/il-inventory.md` (the session's facts). `src/driver` untouched.
Not run: `run_tests.py` (so no lint over the new Viper: lint-owner's), `check.sh`, the VIR self-test, a regeneration of tests outside the six globs.
Processes: none of mine left. Context is past 300k tokens: a fresh agent should take 6b.
