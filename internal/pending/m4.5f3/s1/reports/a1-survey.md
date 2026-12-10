# A1 survey (il-analyst, M4.5f3 session 1): loud plumbing for `Type::Kind::Seq`, `LType::SeqInt`, the sequence `Expr` kinds

Base `fff1fa2f`, worktree `m4.5f3`. Nothing under `src/` was edited for this survey. Evidence: my own scripted greps, kept
beside this file so the auditor can re-run them: `switches.py` (every `switch` with its subject, case count, default),
`defaults.py` (the default arm of each), `funcs.py` (every function that reads `kind` and walks `args`, i.e. the generic
walkers); outputs `sw-small.txt` (vir.h, vir.cpp, emit.cpp), `sw-big.txt` (check.cpp, lower.cpp), `fn-check.txt`,
`fn-lower.txt` (all under `build/m4.5f3/s1/il-analyst/`). Marks: [R] read in code this session (file:line), [I] inferred.
**Not read line by line** (listed in section 3 as "generic walker, [I]"): the bodies of about 60 walkers whose shape I
classified from the `funcs.py` listing and a sample of 12 read in full; section 6 says which.

## 0. Result in four lines

1. **Design rule that makes most sites free:** every new `Expr` kind keeps its operands only in `a` and `b` (never `c`, never
   `args`; `_of(T, e1..en)` is built by the reader as `SeqCat(SeqOne(e1), SeqOne(e2), ...)`, which is also the prelude's
   `sq_one` / `sq_cat`). The codebase's walkers recurse over `{a, b, c}` and `args` generically (reads_heap, has_effect,
   mentions_state, escapes_in_expr, expr_may_fill, guard_ok, mentions_old, ... [R] vir.cpp:1990-2014, check.cpp:7358-7456,
   lower.cpp:5014-5070, 4759-4790), so a seq node is walked correctly with no code. Only the walkers with a **deny list or an
   allow list** need a branch.
2. **Compile-forced sites** (exhaustive `switch`, no `default`, `-Wall -Wextra -Werror` [R] CMakeLists.txt:29): 3 over
   `Expr::Kind` (check.cpp:5601, check.cpp:9338, lower.cpp:15960), 1 over `Type::Kind` (vir.cpp:13), 1 over `LType`
   (emit.cpp:248). Everything else is silent: the list in section 3.
3. **Silent traps that need a branch** (not compile-forced): `Type::operator==` (T1), `ltype` (T2), `inv_dummy` (T3), the
   null `int_type` dereferences (T4: 8 sites reachable by a type that is not a cell type, section 2), `closed_expr` (E4),
   `dummy_value`, `fkey`, `cell_suffix`, `use_cell_type`, `type_name`'s trailing `return "Int"`.
4. **No new `Stmt` kind and no new `LExpr`/`LStmt` kind in A1.** Ghost locals are `Decl`/`Assign` of a Seq-typed `Var`
   (a later part adds a `Var` flag), sequence operations lower to `LExpr::Kind::Fn` calls of prelude names and `==` to
   `LExpr::Kind::Bin Eq` (A3). The `Stmt` sites (S1 to S3) are listed in section 4 for Parts E to G, with no A1 edit.

## 1. The VIR forms (d)

### Type (`src/vir/vir.h`)
- `Type::Kind::Seq` appended after `Array` (vir.h:89-98; nothing numbers the enumerators [R] no `static_cast<int>(...kind)`
  in `src/`: grep `static_cast<int>(.*kind` empty [I, not run for `Type::kind`; the auditor may re-run]).
- Element: the existing `const Type* element` (vir.h:102), whose comment becomes "Array and Seq"; `count` stays 0. Interned by a
  new `Program::seq_of(const Type& element)` next to `array_of` (vir.cpp:647), in the same `pointees_` deque. `seq_of` throws
  `std::logic_error` unless `element.is_int()` and not an enumeration (positive identification at the one constructor; the
  check backstop repeats it). `bool is_seq() const`.
- `operator==` (T1, vir.h:163-185): a branch **before** `if (kind != Kind::Int) return true;`:
  `if (kind == Kind::Seq) return element != nullptr && o.element != nullptr && *element == *o.element;`
  Also add `Kind::Void`, `Kind::Bool` explicitly there? No: byte-identical, leave. (A Seq of unsigned int equals a Seq of
  char32_t, as the Int types do: same bits and signedness.)
- `Type::str()` (vir.cpp:13-29, exhaustive): `case Kind::Seq: return "cerastes_seq(" + element->str() + ")"` (the C spelling;
  the C++ class later uses the same text in messages unless the orchestrator wants `cerastes::seq<T>`); the trailing
  `return "?"` stays.

### LType (`src/vir/lowered.h:51-57`)
- `LType::SeqInt` appended after `Perm`. `type_name` (emit.cpp:246-259) gets `case SeqInt: return "Seq[Int]"` and its trailing
  `return "Int"` becomes `throw std::logic_error("type_name: an LType outside the switch")` (fail closed; T5). `LType` has no
  parameters on purpose: every sequence is `Seq[Int]` in Viper, the element range is a fact (`sq_in`), not a type.
- `ltype()` (lower.cpp:193-196): `t.is_seq() ? low::LType::SeqInt : <today's expression>`. The residue (Void and Array still
  map to Int) is kept: changing it moves bytes; recorded below as a pre-existing T2 residue, not an A1 item.

### Expr kinds (`vir.h:211-...`, appended after `OldValue`): **eight kinds, not one kind with an operator field**
| Kind | operands | `type` | rule at the node |
|---|---|---|---|
| `SeqEmpty` | none | `Seq(T)` | `c_text` = the site spelling |
| `SeqOne` | `a`: an Int of exactly `T` (the reader inserts the `Convert` and its `conversion` row) | `Seq(T)` | |
| `SeqLen` | `a`: a sequence | `size_t`'s IntType | item 6: carries no range fact; see the question in section 7 |
| `SeqAt` | `a`: sequence, `b`: Int index | `T` | row `0 <= i < len` at `loc` (A3) |
| `SeqCat` | `a`, `b`: sequences of one `Seq(T)` | `Seq(T)` | |
| `SeqTake` / `SeqDrop` | `a`: sequence, `b`: Int count | `Seq(T)` | row `0 <= n <= len` at `loc` (A3) |
| `SeqEq` | `a`, `b`: sequences of one `Seq(T)` | Bool | `!=` is `Unary Not` over `SeqEq` (one kind, no `bop`) |
`c ? s : t` is the existing `Cond` (Builder::cond takes `a->type`, vir.cpp:897); `Binary Eq/Ne` of two sequences stays refused by
check.cpp:7723 (`a != b || !(a.is_int() || a.is_bool())`, [R]) so sequence equality can never be the integer `Eq`.
*Why eight kinds:* (1) `same_pure_expr`, `same_member_chain`-style comparers and every `a.kind != b.kind` test tell
`SeqCat` from `SeqTake` with no extra field to forget (one kind with an operator field makes "forgot to compare `sop`" a silent
trap, the T1 shape again); (2) the exhaustive switches force one arm per operation, which is what item 11 asks; (3) cost: 8
labels in 3 switches (grouped in each: the arms are identical).

`reads_heap` (vir.cpp:1990): **no change and no branch needed**: it recurses over `{a,b,c}` and `args`, so a sequence expression
reads memory exactly when an operand does [R] vir.cpp:1999-2012. A comment line naming the eight kinds is added so a grep for
`SeqCat` finds the decision. `same_pure_expr` (vir.cpp:2036-2085): default `return false` is fail closed (never equal); A1
leaves it, A3 may add arms for terms it wants proved equal.

### Builder (vir.h:1683-1748 region, definitions beside `Builder::cond`, vir.cpp:897)
```
const Expr* seq_empty(Type seq_type, SrcLoc loc);                      // seq_type.is_seq() else std::logic_error
const Expr* seq_one(const Expr* e, SrcLoc loc);                        // type Program::seq_of(e->type)
const Expr* seq_len(const Expr* s, Type size_type, SrcLoc loc);        // type size_type (an Int)
const Expr* seq_at(const Expr* s, const Expr* i, SrcLoc loc);          // type *s->type.element
const Expr* seq_concat(const Expr* s, const Expr* t, SrcLoc loc);      // type s->type
const Expr* seq_take(const Expr* s, const Expr* n, SrcLoc loc);
const Expr* seq_drop(const Expr* s, const Expr* n, SrcLoc loc);
const Expr* seq_eq(const Expr* s, const Expr* t, SrcLoc loc);          // Bool
```
Like `Builder::binary` they do not check operand types beyond a null / not-a-sequence `std::logic_error`; the rules are
check_program's (A3). `seq_of(const Type&)` also on `Builder`? No: `Program::seq_of` only, as `pointer_to` / `array_of`.

## 2. Type-kind sites (T1 to T5), re-read at today's lines [R each unless marked]

| id | site | today | A1 branch | why fail closed |
|---|---|---|---|---|
| T1 | vir.h:163-185 `Type::operator==` | `kind != Int` -> `true`, so `Seq == Seq` of any element | Seq branch before it (section 1) | compares elements; two Seq of different `T` differ |
| T1' | every `a.type == b.type`: check.cpp Cond/Apply/result checks (check.cpp:5751 Cond arm, 2724 pure result), vir.cpp:2036 same_pure_expr, lower.cpp:4759 expr_may_fill `e->type == pt` | rely on operator== | none | follow T1 |
| T2 | lower.cpp:193-196 `ltype` | Bool / Ptr+Struct -> Ref / else Int | `is_seq()` -> `SeqInt` first | a Seq never becomes `Int`. Its 23 callers (list below) need nothing else |
| T2 callers | lower.cpp:3531, 7506, 15562, 15678, 18295, 18308, 18868, 19167, 25572, 26977, 29388, 31484, 31494, 31846, 33207, 33209, 33391, 33395, 34292, 34429, 34440, 34444 | | none | after T2 each yields `SeqInt`; the emitter prints it |
| T3 | lower.cpp:6272-6275 `inv_dummy` | ptr -> null, bool -> false, else `0` | `if (t.is_seq()) return low::fn("sq_empty", {})` **is A3**; in A1: `is_seq()` -> a `low::var("__seq_dummy__")` poison is not wanted; use a non-static `inv_dummy`? It is `static`. A1: make the Seq arm `throw std::logic_error("inv_dummy: a sequence before A3")` | cannot produce an ill-typed `0` |
| T3 callers | 34 sites, lower.cpp:6301...15576, 32687, 32739, 32844, 32888, 33000 | guarded application default arm | none (they get the throw only for a Seq-typed `e.type`) | |
| T4a | lower.cpp:3381-3389 `dummy_value(Var)` | not bool, not ptr -> `*v.type.int_type` | `is_seq()` -> throw `std::logic_error` (as T3; the function is `E dummy_value(const Var&)`, a member) | null deref today |
| T4b | lower.cpp:14705-14727 `fkey(Type)` | falls to `*t.int_type` | `is_seq()` -> `"seq(" + fkey(*t.element) + ")"` (a key, behaviour neutral, A3 needs it for `hvq_`/`hva_` keys) | |
| T4c | lower.cpp:3465-3500 `cell_suffix(Type)` | falls to `*t.int_type` after bool | `is_seq()` -> `internal_error(SrcLoc{}, "a sequence has no cell")` and return `"seq"` | sequences are never in memory (item 1) |
| T4d | lower.cpp:3525-3535 `use_cell_type` | `cell_types[suffix] = ltype(t)` | `is_seq()` -> `internal_error` (cell of a sequence) | else `field v_x: Seq[Int]` would print |
| T4e | lower.cpp:5972 `element_range`, 8979 `leaf_range`, 9049 `kept_arr_row`, 9433 `token_held`, 11147 `cell_range`, 12781 `atom`, 30705 `cell_range_inv`, 14727 `fkey`, 12486/12835/9101/9507/21869/25337/25412/29716/30383 (`!is_bool()` -> `*int_type`) | "not bool, so integer" on a **cell/leaf/element type** | each is reached with a memory cell's type; a Seq cannot be one because `use_cell_type`/`cell_suffix` refuse it first and `check.cpp` `scalar_type` (362-369) refuses a Seq member, array element, pointee and global | no edit; listed so the audit sees them. **Residue [I]:** `element_range` (5958-5973) is the one whose argument is a caller-supplied type: add `if (t.is_seq()) { internal_error(...); return E(); }` beside its struct/array refusal |
| T4f | `range_check(...)` in `loop` 26537, 31521, 31559, 32047, 34305, 34469, 34476, 34510 (`*lv.type.int_type`, `*t.int_type`) | guarded by `is_int()` today (31519 `if (!lv.type.is_int()) continue;`, 31556 likewise; 32047, 34305, 34469..., 34510 take formals/keys of `pf_`/`hva_`/`hvq_`) | the `is_int()` guards stay; a Seq formal is **skipped silently by them**. A1: none (no Seq reaches a method: `value_type` refuses it, check.cpp:2616, 2662). A3 must add the implied `requires`/`ensures` of item 4 at each | listed as A3 work: these are where a Seq parameter would be silently unconstrained |
| T5 | lowered.h:51-57 `LType`; emit.cpp:246-259 `type_name`; emit.cpp:264 `decl`; 133 forall binders; 396 ghost fn; 518 function result; 598 cell types | | `SeqInt` + `type_name` case (section 1) | -Wswitch (compile) plus the trailing `return "Int"` replaced by a throw |
| gate | check.cpp:362-369 `scalar_type`, 813-820 `value_type`, 2616, 2662, 531, 889, 4828, 5562 | refuse any type that is not bool/int(<=128 bits) | **none, deliberately unchanged**: it is the backstop that refuses a Seq-typed expression/parameter/result/local/member/global with "an expression of an unsupported type" (check.cpp:5562-5565 [R]) until A3 lifts it for the listed places | positive identification |

## 3. Expression-kind sites (E1 to E4 and every default arm) [R unless "generic [I]"]

### 3a. Exhaustive switches over `Expr::Kind`: an arm for the eight kinds is **compile-forced**
| site | what the new arm does |
|---|---|
| check.cpp:5601 (`Checker::expr`, 34 cases) | `case SeqEmpty..SeqEq: err(e.loc, "a sequence expression before its rules are built (record 0074 item 11)"); break;` (A3 replaces with the rules). Note check.cpp:5562 already refuses the Seq type of the node first |
| check.cpp:9338 (sequence-point `Wr expr`) | operands `a`, `b` unsequenced siblings like a non-lazy `Binary` (code never holds one; conservative) |
| lower.cpp:15960 (`lower_node`) | `internal_error(e.loc, "a sequence expression reached lowering (record 0074 item 11: A3 builds it)"); return {low::int_lit("0"), {}};` same shape as the Bound arm (lower.cpp:16135-16139) |
(emit.cpp:66 `expr` over `LExpr::Kind` and emit.cpp:272 `stmt` are exhaustive too but get no new `LExpr`/`LStmt` kind.)

### 3b. Switches or if-chains with a deny/allow list or a non-generic default: **a branch is needed**
| site | today | A1 branch |
|---|---|---|
| E1 vir.cpp:1990 `reads_heap` | generic | none (comment) |
| E1' encode.cpp:11130 `value_reads_memory` | generic | none |
| E2 lower.cpp:22787 `expr_touches` | classification by `e->type.is_ptr()` then switch with `default: break` then generic recursion | none: a Seq-typed node is not a pointer, its operands are walked. (A getter application is an `Apply` arm that returns true.) Comment only |
| E3 check.cpp:8565 `pure_body_rules` | deny list (`Old`, `Atom`, ... ), generic recursion | add the eight kinds as an explicit **allowed** arm (`break`) with the comment "item 3: a sequence stands in a pure body" so the list shows them; behaviour same |
| E4 lower.cpp:30825 `closed_expr` | deny list, default `break` then recursion | **add the eight kinds to the deny arm** (a prologue (named constant, global initializer, case value) never holds a sequence: `internal_error`) |
| check.cpp:3383 `constants_only` | allow list, default `false` | none (fail closed) |
| check.cpp:67 `eval_const` | default `unknown()` | none |
| check.cpp:261 `pointer_node` | `e.type.is_ptr()` then list, default false | none |
| check.cpp:5511 forall-body allow list | default errs | none (a sequence in a quantifier body is refused: correct) |
| encode.cpp:20233 `forall_body_ok` | allow list, default rejects | none |
| check.cpp:1671 `value_clause_rules` operand switch | default errs ("not an integer constant or a getter application") | none (item 3: only `seq_len(g(...))` and `==` in a value clause: A3 widens it deliberately) |
| check.cpp:2120 `getter_ensures_rules` | default `break` then `err` | none |
| check.cpp:4256 `mark_forall_positions`, 4583 `forall_multi_class`, 7518 `new_pointer_form`, 6773 struct-value arm, vir.cpp:1358 `array_object_address`, 2184 `place_key` root, 1932 `AtomCollector::walk`, lower.cpp:8112, 8387, 8748, 9547 `clause_operand` (default -> internal_error already), 9596, 11646 `arg_spelling`, 15134 `n->kind`, 23797 `lb_chain` | default is a "not this shape" answer (false / return / break / empty string / internal_error) | none: all positive identification of pointer/place shapes; a sequence node is not one |
| vir.cpp:2036 `same_pure_expr` | default `false` | none (comment) |
| vir.cpp:1882 `guard_ok`, 1932 above | default break then generic recursion | none |

### 3c. Generic walkers (recurse `{a,b,c}` + `args`, no kind-specific decision for a new kind) [I from funcs.py; 12 read in full: reads_heap, has_effect, mentions_state, mentions_result_or_local, marked_reads, mentions_old, guard_ok, escapes_in_expr, expr_may_fill, value_reads_memory, list_derefs, scan_assigned_expr]
check.cpp: collect_atoms 3002, mentions_forall 4170, mentions_bound 4196, mentions_old 4222, reads_cell 4376, forall_classes_in 4510, forall_first_class 4537, has_effect 7358, mentions_state 7409, mentions_result_or_local 7434, collect_applications 8681, marked_reads 3761.
vir.cpp: scan_assigned_expr 452, contains_instance 2381, calls_list_holder 2631, collect_atom_nodes 2720, calls_in_expr 3435.
lower.cpp: has_atom 350, poison_in 986, expr_may_fill 4759, escapes_in_expr 5014, shares_node 7423, has_forall 13251, writes_cell 14962, touches_cells 14991, mem_scan 15024, has_effect 18804, collect_writes 18833, expr_touches 22787, writes_in_expr 23540, field_reads 27965, collect_global_uses_expr 28256, expr_has_call 28365, touches_cells_of_type 28469, may_replace_global 28992, expr_hands_global 29090, has_range_atom 31251, subst_vars 31945, has_apply 32138, subst_formals 32600, lexpr_* (LExpr walkers: unaffected), check_function_cycles 33595.
encode.cpp (edg-backend): index_reads_memory 2121, holds_forall 8384, holds_atom 8411, value_reads_memory 11130, list_derefs 27299, variable_read_by 32467, mentions_bound/old 19865/19891, forall_classes_in 19953.
**Rule that keeps them right:** operands only in `a`/`b`. A walker that ignores `b` or `c` today would also ignore Binary's; none was seen.

### 3d. Kind-specific walkers in `lower.cpp` / `check.cpp` that decide per kind (non-generic; each must **not** treat a sequence node as the integer fall-through)
vir.cpp: expr_reads_member 2851, is_nested_application 3208, collect_quantified_formals 3227, quantified_callee_offset 3277.
lower.cpp: closed_value 493 (LExpr, unaffected), lexpr_free_var 3842, instance_call_rows 10360, getter_apps 10621, getter_frame_rows 10643, range_call_text 11802, lreads_heap 12908 (LExpr), fq_base_formals 13321, fq_collect 13417, fq_resolve 13484, forall_expr 13595, contract_read 14189 (458 lines), first_slot_block 16507, struct_pointer_rows 17948, call 18037, call_takes_address_of 28301, expr_may_replace 28392, apply_inv 32850, apply_check 33005, self_calls_in_print_order 33152 (LExpr), wf_keep_facts 33403, getter/value-clause lowering 9535-9610.
check.cpp: value_clause_rules 1645, unfolding_value_rules 2002, old_value_node 2156, list_site_handover_in_loop 2253, instance_call_rules 2300, forall_shape 4403, forall_multi_class 4565, forall_node 4646, old_in_invariant 7784, apply 7971, invariant_getter_rules 8187, getter_measure_rules 8361, predicate_loop_rules 8408.
**Status:** these take their decisions on `Apply`, `Instance`, `Forall`, `Deref`, `Atom`, `Old...`; none switch on a kind a sequence node could be mistaken for, because a sequence node is none of those and every one ends in a generic recursion or an error [I: skimmed the kind lists in funcs.py, did not read each]. The auditor's grep should still list them; the A3 owner reads each one when sequences reach its position (contract_read 14189 and apply_inv/apply_check are the three that matter: they lower an `Apply` whose arguments may be sequences).

## 4. Statement-kind sites (S1 to S3): **no A1 edit; no new `Stmt::Kind` in A1** (a ghost local is a `Decl`/`Assign` of a Seq-typed `Var`)
Exhaustive (loud): vir.cpp:474, check.cpp:4873, check.cpp:9661, lower.cpp:20184.
With `default:`: lower.cpp:3319 `find_flagged`, 20399 `label_depths`, 20468 `collect_jumps`, 20507 `collect_gotos`, 22862 `stmt_touches`
(S2), 22932 `exits_of`, 23640 `writes_in` (S1: a ghost assignment is an `Assign`, handled), 30957 `case_checks`; check.cpp:7387
`step_shape` (default false), 8910 `walk`; encode.cpp:27341 `list_derefs_stmt` (default return). A statement kind added by Parts E to G
(a lemma call, ghost statements) gets each of these in that part; this survey is the starting list.

## 5. Backend (edg-backend's) sites over VIR kinds, today's lines
`Expr::Kind` switches with `default:` in `src/backend/encode.cpp`: 1549, 1598, 7429, 7544, 10091, 10116, 17957, 17981, 18183,
18689, 18736, 19987, 20235, 20791, 22504, 22674; `Stmt::Kind`: 27341. Non-switch walkers: section 3c (encode.cpp column) and
`value_reads_memory` 11130, `list_derefs` 27299, `forall_body_ok` 20233, `index_reads_memory` 2121, `getter_foreign_read` 12088,
`getter_pointer_use` 12140, `old_value_form` 12720, `check_invariant_atoms` 19119, `contract_equates_result` 20813,
`clause_has_atom` 27130. The reader's side of A2 (the type recognition, `vtype`, `signature_vtype` encode.cpp:594-650, 4622, 4656-4775
`tk_` switch, `diagnostics.def`) is the edg-backend's, not listed. `src/driver/selftest.cpp` has `LType` uses only for constructions.
Rule for them: same as section 3: operands in `a`/`b` makes every generic walker correct; the allow lists (forall_body_ok) refuse.

## 6. What this survey does NOT claim
- Sections 3c and 3d are classified from the listings plus 12 functions read in full; I did not read every body. The 8 compile-forced
  sites and the 14 silent sites with a branch (T1, T2, T3, T4a-d, E3, E4, type_name, element_range) were read. The auditor's fresh
  grep for `default:` should reproduce `sw-small.txt`/`sw-big.txt` exactly (same line numbers: base `fff1fa2f`).
- `grep` of `switch` misses `if (kind == A) ... else if (kind == B)` chains with a fall-through; `funcs.py` finds the walkers among
  them by the presence of `args` + `kind`; a walker with no `args` loop is not listed (it would also be blind to a call's arguments today).
- The byte-identity proof is not run (nothing is edited).

## 7. Questions for the orchestrator (default in brackets)
1. `SeqLen`'s VIR `type`: `size_t`'s IntType, with item 6's rule enforced by position in `check.cpp` (A3) [default]; or a flag on the
   node `exact` that makes the lowering skip fact (i) for it. The first is simpler; the risk is `range_check(app, ...)` at a getter-free
   expression typed `size_t` assuming a range (Audit A's grep list).
2. Eight kinds vs one kind + operator field [eight, section 1].
3. `Type::str` spelling `cerastes_seq(T)` in all messages, C++ included [yes].
4. New VIR self-test cases for A1 (additions only, existing verdicts untouched): `Type ==` of Seq(int) vs Seq(long), `Type::str`, each Builder
   function building, `reads_heap` of a seq node over a Deref, check_program refusing each of the eight kinds, lowering one raising the
   internal error. About 6 cases in one new `selftest_cases*.inc` [do it, if the orchestrator allows a new `.inc`; else none and the
   byte-identity proof stands alone].
