# Part L: the VIR form and the lowering of lemmas (design note, Task 1)

il-analyst, M4.5f3 session 4, 2026-12-14. **Nothing under `src/` or `tests/` was edited for this note** (Task 0's two `return` lines are the only `src/` edit; report 1). Tags: [R] = read in the tree (HEAD `333bb9f4` plus Task 0's two lines;
every line number below is the tree's today and moves once Task 2 edits) or output I produced; [I] = inferred, with the self-test case that will prove it. No build, no verifier run was needed for this note.

## 0. Summary, and what I need decided

**The form.** (a) `Function::lemma` (a flag, set beside `pure`/`predicate`). (b) One new statement kind **`Stmt::Kind::GhostCall`**, appended after `GhostAssign`; its `expr` is an ordinary `Expr::Kind::Call` of the lemma
(type void), its arguments annotation expressions. (c) A lemma's locals are **ordinary `Var`s** declared by ordinary `Decl` (with an initializer, never assigned: nothing in a lemma body may `Assign`), not `Var::ghost`; the
function flag, not new statement kinds, switches a lemma body's `If`/`Decl` expressions to annotation mode (check_program: `Ctx::Annot` with `in_check_`; lowering: `annot_`). A sequence-typed local and a sequence-typed
parameter copy are accepted in a lemma and nowhere else outside item 15's ghost locals. (d) The call graph needs no edit: `calls_in_expr`/`calls_in_stmt` read `Stmt::expr`, so a lemma call is an edge for `compute_cycles`,
`check_cycles`, `call_cycles` and `in_cycle` because it IS a `Call` node under `GhostCall::expr`.

**Decisions I need (defaults if you say nothing, each fail-closed):**
1. *Method name prefix.* The S60 fixtures call lemma methods `f_lemma_<name>__<id>`; `method_name` (`lower.cpp:68-82`) gives `f_<name>__<id>` for every verified function. [R: `scripts/lint_viper.py:16536` accepts any `f_` prefix,
   and the lint has no `lemma` token at all (`grep -n lemma scripts/lint_viper.py` prints nothing).] **Default: no prefix change** (`f_`; record 0074 item 19 says a lemma's method and call are "an ordinary method's, call's"), so the
   lowered Viper differs from the fixture's text in the name only; say if you want `f_lemma_` (a one-line change in `method_name`, but it then needs the lint's `f_` rules and `lint_wf` name patterns read for it: lint-owner).
2. *Lemma parameters with markers* (`ref_to_uninit`, `must_init`, `not_invalidating`, `restrict`) and an `owning` local: **refused** (positive identification: item 16 names "integers, pointers and sequences" and no marker).
3. *`CERASTES_GHOST(...)` inside a lemma body* (a `GhostDecl`/`GhostAssign`, whose Part G rules are for ordinary functions): **refused in a lemma** by check_program (item 16's list has no ghost statement; the lemma's own locals are plain declarations). The reader's side of the same refusal is edg-backend's pin.
4. *A lemma call may stand in a `switch` body after a `case` label* as Part G's ghost statements do (through `child()`); before the first `case` the existing refusal (`check.cpp:5396`, "a statement before the first case label") already fires. Nothing to decide, listed for the test pins.
5. *The mutual-recursion refusal is check_program's* (item 18 says "a lemma calls only itself and earlier lemmas"); the reader refuses a call of a later lemma by name lookup (EDG: not declared yet), VIR refuses any lemma-call cycle but a self-call, by the call graph and not by function order (so a reader that builds functions in another order is still caught).

## 1. The representation

### 1.1 `Function::lemma`

```cpp
// vir.h, Function (beside `pure`, `predicate`):
// Record 0074 items 13 (a), 16 and 18 (M4.5f3 Part L): a LEMMA, a spec-only function: void, parameters of integer, pointer and sequence types, a contract as an ordinary function's, a statement `body` that is all ghost
// (Block, If, Decl with an initializer, Check, Fold, Unfold, Return without a value, GhostCall), verified like a function's and called only by GhostCall.  Neither `pure`, `predicate`, trusted, `noreturn` nor `deallocates`.
bool lemma {false};
```
`verified()` stays `!pure && !predicate && body != nullptr` [R: `vir.h:1153-1156`]: a lemma IS verified (a method with its body, its `__wf` method, its leak rows), so every `f.verified()` test already treats it as one, which is what
item 18 wants (`fold`/`unfold` allowed `check.cpp:5014-5019`, `getter_measure_rules` `:8775`, `instance_ok_` `:2823`). `Program::add_function` is unchanged; the reader sets `f->lemma = true` before it builds the body.

### 1.2 The call: a new statement kind `GhostCall` whose `expr` is a `Call`

```cpp
// vir.h, Stmt::Kind, appended after GhostAssign:
// ---- a lemma call (record 0074 items 13 (b), 16 and 18; appended, M4.5f3 Part L) ----
// `expr` is an `Expr::Kind::Call` (type void) of a lemma (`Function::lemma`); each argument is an annotation expression of exactly the parameter's type (a pointer argument a pointer variable).  Stands only as a direct statement of
// a Block (check_program, as the ghost statements do) in a verified function: an ordinary function's body or a lemma's.  Lowered as the method call of an ordinary call, with the callee's `requires` as rows at the statement's line.
GhostCall
// Builder: const Stmt* ghost_call(const Expr* call, SrcLoc loc);   // call = b_.call(lemma, args, loc); the statement's `expr` is `call`
```
Fields used: `expr`, `loc`. `Stmt::var` is null.

**Why a new kind and not `ExprStmt` with a flag** [R, the sites that compare kinds]:
- Every `Stmt::Kind` switch is exhaustive since Part G (the ten `default` arms were removed; Task 0 added the unreachable `return` after two of them): a new kind is a **compile error at each of the 15 switches** until it gets an arm
  (section 5). An `ExprStmt` carrying a lemma call would be accepted by all of them silently, and by `Checker::stmt`'s `ExprStmt` arm (`check.cpp:5126-5138`), which checks the Call in code context (`Ctx::Body`): the
  arguments of a lemma call are annotation expressions (an `Apply`, a sequence node, a ghost or lemma `Local` of sequence type, a getter application), which `Ctx::Body` refuses by design (`apply()`, `check.cpp:8379-8390`).
- `check.cpp:5006-5010` (`mark_alone`) and `instance_call_rules` (`:2334`) are keyed on `ExprStmt`/`Return`/`Decl`/`Assign`: a `GhostCall` is in none, so no code rule meant for a call in code touches it; its own rules are
  `ghost_call` (section 3.4). A lemma callee met by `Checker::call()` (code, a condition, an initializer, an argument) is refused there (section 3.5): **a lemma call is accepted at exactly one place, the `GhostCall` arm**.
- The call node itself is the ordinary one (not a new `Expr::Kind`): so **no `Expr::Kind` switch gains an arm**, and every walker that already understands a `Call` reads it (section 5.3): the call graph (`calls_in_expr`
  `vir.cpp:3603`), `writes_in_expr`'s callee-atom fields (`lower.cpp:23957-23980`), `expr_touches`' `requires_atom_count` (`:23156`), `has_effect`, `call_takes_address_of`, `expr_has_call`, `mem_scan`, `touches_cells`.
  The alternative (callee and arguments as `Stmt` fields) would make `calls_in_stmt` blind to the edge: `check_cycles` then reports "the recursion components ... differ from the call graph of the emitted methods" (`lower.cpp:2492`),
  fail closed but unusable for the first recursive lemma, and `call()` (an `Expr`-based function of 270 lines, `lower.cpp:18292-18620`) would need duplicating or a refactor.

### 1.3 A lemma's locals: ordinary locals, never assigned

Item 16: "declarations of locals with an initializer (integers, pointers, sequences; never assigned again)". I keep them **ordinary `Var`s** (`Function::new_local`, not `new_ghost_local`), declared by `Decl` with an initializer:
- A ghost local (`Var::ghost`, Part G) is an integer or a sequence only (`check.cpp:4991-4995` `ghost_var_ok`) and a ghost `Local` is readable only under `Ctx::Annot` with `in_check_`/`in_invariant_` (`:5802-5812`); a lemma local
  of pointer type is the argument of a `fold`/`unfold` (`Expr::Kind::Instance` over a pointer variable `Local`: `check.cpp:5014-5057`, `instance_argument`) and of a lemma call (item 16: "a pointer argument a pointer variable"), and G7/G5 refuse a ghost `Var` there.
  The S60 fixture's `nodes_unroll` (`s60_d_lemmas.vpr:185-190`: `v_next__1 := t__0` after the liveness row of a loaded pointer) is the ordinary `Decl` lowering of a pointer local [R: `lower.cpp:20481`: `full_expr(*s.expr, out, s.var->type.is_ptr())`,
  "a pointer copy is a use of the pointer's value"].
- One representation for the three types, one rule: "in a lemma `Decl` has an initializer and a type that is an integer without enumeration, an accepted pointer or an accepted sequence; there is no `Assign`".
- The unassigned property is **structural**: no statement kind that writes a variable is in the lemma list (section 3.2): `Assign` is refused, and no `AssignE`/`StoreE`/`Comma` can be built in an annotation context (`check.cpp:7267, 7326, 7405`: `effects_allowed`).
- Sequence-typed locals: `declare()` refuses them today (`check.cpp:4900`, `!value_type`), and `seq_type_gate` refuses a `Local` of sequence type that is not ghost (`:8220-8228`). Both gain "or `fn_->lemma`" (3.3). A lemma's
  sequence PARAMETERS' copies (`is_param_copy`, never `declare`d: `:2586-2588`) are `Local` reads of the same rule, so the lemma body can say `a` (read as `Local(param copy)`, `v_a__0 := p_a__0` in the Viper) as well as `Formal` in its contract.
Cost of the alternative (ghost locals for integers and sequences, ordinary `Decl` for pointers only): two representations, G2's type list widened to pointers anyway for no other case, and Part G's `ghost_stmt` (no `ptr_use` row) would lose the loaded-pointer liveness row that the S60 fixture has. I advise against.

### 1.4 What the flag changes in the statements of a lemma body (nothing else does)

A lemma body's expressions are annotation expressions (item 16). `check_program` and the lowering decide the mode from `fn_->lemma`, per statement:
| statement | ordinary function | lemma |
|---|---|---|
| `Decl` initializer, `If` condition | `Ctx::Body`; lowering `annot_` false | `Ctx::Annot` with `in_check_` set (as a `Check`'s, and a ghost statement's: `check.cpp:4933-4987`); lowering `annot_` true |
| `Check` | as today | as today (`from_assert` refused: 3.2) |
| `Fold`/`Unfold` | `expr(.., Ctx::Body)` on the `Instance` | unchanged (an `Instance` is mode-free: `check.cpp:5057`) |
| `Return` | `return` or `return e` | `return;` only: `s.expr == nullptr` (the function is void) |
| `GhostCall` | the lemma call | the lemma call (a self-call or an earlier lemma) |
Lowering: `function()` (`lower.cpp:31880-32280`) wraps `stmt(*f.body, m.body)` (`:32260`) in `annot_ = f.lemma` (saved and restored) and sets `ghost_stmt_ = f.lemma` the same way (so `apply_who` says "this ghost statement", `:32969`, for a getter in a lemma
body's `If`/`Decl`/`Check`). The contracts are lowered under `cmode_ != None` already. No arm of `stmt()` changes for `If`/`Decl`/`Check`/`Block`/`Return`/`Fold`/`Unfold`.

## 2. What the reader hands over (edg-backend's contract)

For `CERASTES_LEMMA(void f(int n, node* p, cerastes_seq(int) s) contract { body })`:
1. `Function* f {prog.add_function(name, Type::void_type(), loc, end_loc)}`; `f->lemma = true`; `f->add_param(name, type, loc)` for each parameter (integer, no enumeration; `Ptr` to an accepted pointee; `Seq` of integer),
   `Param::init == None`, `not_invalidating` false, `is_restrict` false; `requires_`, `ensures_`, `decreases_` as for an ordinary function (instances, atoms, `Apply`, `OldValue` all as today); `f->body` a `Block` (never null:
   a lemma with no body is the reader's refusal, and check_program's backstop `lemma_rules` refuses a null body: no `decreases _`, 4.1); `end_loc` the closing brace. `Function::pure`, `predicate`, `trusted_reason`, `noreturn`,
   `deallocates`, `pure_body`, `direct_form`, `list_predicate` at their defaults; the reader never calls `Program::set_entry` on a lemma.
2. Body statements, from this list and no other (3.2): `b_.block`, `b_.if_stmt(cond, then, else)`, `b_.decl(var, init)` (`Var` from `new_local`, never `address_taken`, never `owning`, an initializer always), `b_.check(c, loc)`
   (not `from_assert`), `b_.fold_stmt`/`b_.unfold_stmt` (the `list_derefs` `unfold`s inserted before a statement whose expression dereferences a list node, as for a `check`: `encode.cpp:28440-28448`; **the arm for `GhostCall` in `list_derefs_stmt`
   (`encode.cpp:28223-28228`) is the reader's: the lemma call's ARGUMENTS can dereference**), `b_.return_stmt(nullptr, loc)`, and the call. Every expression is built as a `check`'s is (`cx_.annotation = true; cx_.check_clause = true`,
   `encode.cpp:28413-28455`), a pointer argument as a `Local` of a pointer variable.
3. The call: `b_.ghost_call(b_.call(callee, {a_1, ..., a_m}, loc), loc)`; `callee` a lemma that already exists in the Program (**the Function is created before its own body, so a self-call is possible; an earlier lemma exists because it was defined earlier**); `m == callee->params.size()`; each `a_k`
   an annotation expression of exactly the type of the parameter `k` (the reader converts with `Convert` and its row, as for a ghost initializer); `loc` the position of the ghost statement (rows are drawn at the nodes' own positions, so a one-line `CERASTES_GHOST(f(a, b));` has one line,
   exactly as Part G's note says for a `check`). The statement stands directly in a `Block` (the `CERASTES_GHOST` statement is never an unbraced `if` body: the fork refuses it).
4. **The call-graph edges.** `edges_` (`encode.cpp:21820-21843`, read by `require_measures_in_cycles` `:37285-37315` and `settle_instance_measures` `:37161-37215`) holds code calls only today [R: backend.md section 5]: the reader adds an edge for **every lemma call it builds**
   (a self-call and a call of an earlier lemma, from a lemma's body; a call from an ordinary function is an edge too, harmlessly: no lemma calls an ordinary function, so it is on no cycle), so that `missing_decreases` (record 0013) fires at a recursive lemma with no `decreases`.
   VIR does not depend on it: `call_cycles`/`compute_cycles` recompute the graph from the statements (1.2) and `lemma_rules` (3.1) refuses a lemma on a call cycle with no measure.
5. A lemma used as a value or in a contract (`Apply`/`Instance` of it) is never built: a lemma is not `pure` and not a predicate; `Checker::apply` requires a `pure` callee (`check.cpp:8379 ff.`).
6. What the reader refuses (item 16's "owed by Part L" list, pins are edg-backend's and test-mutator's): not at file scope or in a namespace, a name another declaration shares, `= delete`, `static`, `inline`, `constexpr`, `consteval`, `_Noreturn`/`[[noreturn]]`, a trailing return type,
   `noexcept`, default arguments, variadic, function-try-block, `main`, arrays/references/`volatile`/`auto` in parameters or locals, a call of a `_Noreturn` function, a loop/`goto`/`switch`/write/call-of-non-lemma in a body. VIR's backstops are 3.1/3.2.

## 3. `check.cpp`: what `check_program` checks behind the reader (positive identification)

### 3.1 `lemma_rules(f)`, called from `Checker::function` for every `f.lemma`
Accept exactly: `f.verified()` (a body: **so a lemma never reaches the bodiless path that prints `decreases _`, `lower.cpp:32046-32053`**); `!f.pure && !f.predicate && !f.direct_form && !f.list_predicate && f.pure_body == nullptr`;
`f.trusted_reason.empty()`; `!f.noreturn && !f.deallocates && f.allocator == Platform && f.result_init == None`; `f.ret.is_void()`; `&f != prog_.entry()`; `f.loc.known()` and `f.end_loc.known()`; no `local_consts()` (a case value names one: no `switch`);
each parameter: an integer type that is no enumeration (1 to 128 bits), or `accepted_pointer` (and not `any_row_param_type`), or `seq_type_ok`; `init == None`, `!not_invalidating`, `!is_restrict`; no `bool`, struct, array, enumeration parameter.
The existing param loop `check.cpp:2631-2722` refuses a sequence parameter unless `f.pure && !is_getter` (`:2714`): that condition becomes `(f.lemma || (f.pure && !is_getter(f)))`; the result rule at `:2655-2661` keeps a sequence result `pure`-only (a lemma returns void).
**The call graph (backstop for record 0013):** over `call_cycles_of_program()` (`check.cpp:8678`): a lemma in a component of two or more functions is refused ("mutual recursion among lemmas: M8"); a lemma in a one-function component (a self-call) with `f.decreases_.empty()` is refused
("a recursive lemma has no measure", message `missing_decreases`'s wording); a measure that is an instance is `instance_measure_rules`' (`:8692`; a lemma over a predicate takes `decreases sq_len(g(p))`: `getter_measure_rules` `:8775`, `fn_->verified()` true).
Also: **every callee of a lemma is a lemma** (3.4 enforces it at each call; this is a restatement that a lemma's component holds only lemmas, so an ordinary function in a lemma's cycle is impossible).
Locals (the per-function loop `:2579-2620`): a `Var` of sequence type that is neither ghost nor a lemma's is an error ("a sequence local that is no ghost local and in no lemma", the G10 analogue), a `Var::ghost` in a lemma is an error.

### 3.2 The statements of a lemma body (checked at the top of `Checker::stmt` AND `child()` when `fn_->lemma`)
Accept exactly `Block`, `If` (both bodies scoped as today), `Decl` (`s.var` non-null, `!ghost`, `!address_taken`, `!owning`, `!ref_to_uninit`, `!compound_literal`, `!zero_filled`, `s.expr != nullptr`, the type of 1.3), `Check` (`!from_assert`), `Fold`, `Unfold`
(an `inserted` one is the reader's list-node `unfold`: accepted as `:5028-5045` accepts it), `Return` (`s.expr == nullptr`), `GhostCall`. Anything else (`Assign`, `ExprStmt`, `While`, `Switch`, `Case`, `Break`, `Continue`, `Goto`, `Label`, `Store`, `ArrayZero`,
`ArrayCopy`, `GhostDecl`, `GhostAssign`) is an error naming item 16 ("not allowed in a lemma"). **That is the whole of "never assigned again" and "no write to memory, a parameter or a local, no loop, `goto`, `switch`, no call of anything but a lemma"**: a write to memory is a
`Store`/`StoreE`, to a variable an `Assign`/`AssignE`, both absent from the list and refused in an annotation context; a call of a non-lemma is an `ExprStmt`/`Call` refused by `Ctx::Annot` (`:8118`).
The `Decl`'s and `If`'s expressions are checked as in 1.4; the `Decl` goes through `declare()`, which accepts a sequence type when `fn_->lemma` and still refuses it otherwise.

### 3.3 Expressions: three small admissions, all keyed on `fn_->lemma`
- `seq_type_gate` `Local` case (`:8220-8228`): accept a `Local` of sequence type when `e.var->ghost` **or** `fn_ != nullptr && fn_->lemma && owned(*e.var)`; where it may stand is `seq_position_ok` (`Ctx::Annot` + `in_check_`: set by 1.4, so a lemma's `If`, `Decl` and `Check` and a ghost call's arguments all pass).
- `Expr::Kind::Local` (`:5802-5832`): no change (an ordinary local is readable under `Ctx::Annot`; the ghost rule does not apply to it). A lemma's `Local` pointer variable is read as in a `check`.
- `apply()`'s getter-in-`check` admission (`check_getter`, Part G step G6) already reads `ctx == Annot && in_check_ && fn_->verified()`: a getter in a lemma's `If`/`Decl`/`Check` and in a ghost call's argument (item 17) passes without an edit. `OldValue`/`Unfolding` stay refused there.

### 3.4 `Checker::ghost_call(const Stmt& s)` (the `GhostCall` arm; `child()` routes to it as it routes the ghost statements, `check.cpp:3034-3047`)
1. Where: a direct statement of a `Block` (including a `Switch`'s body after the first `case`: `child()`); `stmt()`'s own `GhostCall` arm is an error "a lemma call that is not directly in a block". `fn_->verified()`. **`GhostCall` is not accepted in a loop condition, a `for` step (`step_shape`: false), a contract, an invariant or a `check`** (it is a statement, never an `Expr`).
2. What: `s.expr != nullptr`, `s.expr->kind == Call`, `s.expr->type.is_void()`, `callee != nullptr && functions_.count(callee) != 0U && callee->lemma` ("a lemma call whose callee is no lemma": the S1 check that no ordinary function is callable by `GhostCall`), `callee->verified()`;
   `args.size() == callee->params.size()`; `seen_effects_.insert(&e)` once (as `call()` does); `&callee != prog_.entry()`.
3. Arguments: each `expr(*arg, Ctx::Annot, false)` with `in_check_ = true` (saved/restored), so an application, a sequence node, a getter application and an ordinary or param-copy `Local` pass by the rules above and a call, assignment, store, comma, quantifier outside a marked position, `old` and `Result` do not;
   `arg->type == callee->params[k].type` exactly (`Seq` by `Type::operator==`, which compares elements, `vir.h:166`; an integer argument has exactly the parameter's integer type, the reader having converted); for a pointer parameter the argument, after stripping `Convert`/`ReportAt`, is
   a `Null`, or a `Local` with `pointer_var_unmarked(*var)` (0069 item 4's rule: `check.cpp:2347-2363`, the same predicate) - **applied to every pointer argument, whether or not the callee holds an instance** (item 16's text), unlike `instance_call_rules`, which also refuses
   an integer or sequence argument of an instance-holding callee (`:2352`: its test is "Const, Null or pointer Local" for EVERY argument), which would make `lemma(n, drop(s, 1))` over a predicate unwritable; so `instance_call_rules` is NOT called here.
4. `list_site_handover_in_loop(e)` is called (it reads only `e.callee`, `e.args` and `loops_`; a lemma whose `requires` holds a block site over a list leaf, called in a loop, gets the same M8 refusal as an ordinary call, record 0073 item 14).
5. The statement's own rules: `s.loc.known()`; no `var`, no `addr`, no `invariants`.

### 3.5 The lemma callee met anywhere else, and the lemma as a value
- `Checker::call()` (`:8109`), reached only for a `Call` outside a `GhostCall` (the arm bypasses it): **new first rule** `if (e.callee != nullptr && e.callee->lemma) err("a call of the lemma 'f' outside a ghost statement (record 0074 items 16 and 18)")` (`:8130` area, beside `f.predicate`). With
  `Ctx::Annot` refusing every call (`:8118`) and a contract refusing it (`:8123`), **no `Call` node of a lemma exists in an accepted program except as the `expr` of a `GhostCall`** (A2's VIR half).
- `apply()` requires a `pure` callee; `instance_node` a predicate: a lemma is neither (`lemma_rules`), so neither accepts it.
- Lowering backstop (4.3): `call()` refuses a lemma callee unless `lemma_call_ok_` (set by `ghost_call` alone).

### 3.6 Sequence parameters in a lemma's contract and `__wf`
`requires`/`ensures` over a sequence parameter are today's pure-function rules: `Formal` of sequence type is accepted by `seq_type_gate` (`:8210`); `old` of a sequence stays refused (`:8240`). Nothing to add.

## 4. What the lowering writes

### 4.1 The method (`Lowerer::function`, `lower.cpp:31880-32280`)
Verified-method path, unchanged but for four edits and one guard:
1. **Guard first** (`function()` after `fn_.f = &f`): `if (f.lemma && (f.body == nullptr || !f.trusted_reason.empty() || !f.ret.is_void())) { internal_error(f.loc, "a lemma without a body ... (record 0074 item 18: no lemma's method prints `decreases _`)"); return; }`
   so that **`m.decreases_assumed = true` (`:32052`) can never be set on a lemma's method**, whatever check_program missed; and then, after the method is built, a second one at the end (`if (f.lemma && m.decreases_assumed)` internal error): two independent checks of item 18's "no lemma's method prints `decreases _`".
2. **Implied `requires` of a sequence parameter**: the loop at `:31943-31963` has `internal_error(... "a method with a sequence parameter reached lowering (record 0074 item 1: lemmas are Part E)")` for a sequence leaf; for `f.lemma` it becomes
   `m.requires_.push_back(clause_checks(sq_in_range(lv.var, lv.type, f.loc), f.loc, false, f.c_name))` (the same text `wf_method` writes at `:35021-35027`; `sq_in_range` calls `use("sq_")`, so the prelude is printed); for a non-lemma it stays the internal error. The line is `requires sq_in(p_a__0, (-2147483648), 2147483647)`, first among the lemma's
   requires, per parameter in order, before the amounts, the pointer WF lines and the user's clauses: **exactly the fixture's order** (`s60_d_lemmas.vpr:97-100`).
3. **Void result**: `result_vars(f)` is empty for `void`; nothing.
4. **`annot_`/`ghost_stmt_` around the body** (1.4): `const bool sa {annot_}; const bool sg {ghost_stmt_}; annot_ = f.lemma; ghost_stmt_ = f.lemma; ... stmt(*f.body, m.body); ... annot_ = sa; ghost_stmt_ = sg;`.
5. **The `decreases` line**: `m.decreases_` is lowered from `f.decreases_` as for every verified function (`:32068-32140`: integer measure, getter measure, instance measure), so a lemma prints `decreases` (empty) when it has no measure and `decreases sq_len(p_a__0)` (or the getter-length form) when it has one;
   `m.decreases_check = termination.failed` at the first measure's position. **Never `_`** (guard 1; the emitter prints `_` only for `decreases_assumed`: `emit.cpp:447-449`).
The rest is the existing method: parameter copies `v_a__0 := p_a__0` (also for a sequence: `assign(m.body, var_name(copy), low::var(formal_name))`, `:32178`), the prologue, `entry_snapshots`/`entry_checks`, the body, then at the end of a void function `postconditions(f.end_loc, ...)`
(the `ensures` rows: **a lemma's `ensures` is proved from its body, never assumed**), `label l_end`, and `leak_row(f, m.body)` (`:32287`: the token row, `perm(P(p)) <= write`, the per-predicate `forperm` rows: **"the leak rows hold at its end"**, so a lemma cannot drop what it handles; the fixture lines `s60_d_lemmas.vpr:215-218` are exactly these). A `Return` in a body is `ret()` (`:20977`):
no value, no scope exits (no cell), the postconditions, then the jump to `l_end`.
Locals: the loop at `:32289-32293` declares each `Var` (`var v_rest__2: Seq[Int]`, `ltype` gives `SeqInt`, `:196`); `out_.memory` is set only by pointer/cell locals.

### 4.2 `__wf`
`wf_method(f)` is called for every non-predicate function with a clause (`lower.cpp:967-975`): **no edit**. It already assumes `sq_in` for a sequence parameter (`:35021-35027`), lowers the contract under `CMode::Wf`, makes the `hva_`/`hvq` ghosts of the applications, and has no `decreases _` (`:34261`; a `__wf` method's `decreases` is empty).
Its shape is `s60_d_lemma_wf.vpr`'s (for `sum_cat` and `nodes_unroll`).

### 4.3 The call (`ghost_call`, a new arm of `Lowerer::stmt` beside `ghost_stmt`, `lower.cpp:20631`)
```cpp
case Stmt::Kind::GhostCall:
    ghost_call(s, out);
    break;
void ghost_call(const Stmt& s, std::vector<low::LStmt>& out)
{
    // positive identification: anything else is an internal error and writes nothing
    if (s.expr == nullptr || s.expr->kind != Expr::Kind::Call || s.expr->callee == nullptr || !s.expr->callee->lemma || s.expr->callee->body == nullptr ||
        !s.expr->type.is_void() || fn_.f == nullptr || !fn_.f->verified() || s.expr->args.size() != s.expr->callee->params.size())
    { internal_error(s.loc, "a lemma call that check_program should have refused reached lowering (record 0074 item 18)"); return; }
    const bool sa {annot_}; const bool sg {ghost_stmt_}; const bool sc {lemma_call_ok_};
    annot_ = true; ghost_stmt_ = true; lemma_call_ok_ = true;      // the arguments are annotation expressions, as a `check`'s
    full_expr(*s.expr, out, false);                                // the ordinary call: rows, then the method call
    annot_ = sa; ghost_stmt_ = sg; lemma_call_ok_ = sc;
}
```
`call()` (`:18292`) starts with `if (e.callee->lemma && !lemma_call_ok_) internal_error(...)` (the VIR half of A2 at lowering). Everything below it is the existing call machinery and is what the fixture shows [R: `s60_d_lemmas.vpr:114-118, 183-186, 217-224, 288-299`]:
- the rows, in this order (all `obl(...)`, positioned at `e.loc` = the statement's call node): `struct_pointer_rows` (WF of a structure pointer), `call_atoms` (the callee's atoms), `block_call_rows`, `instance_call_rows` (**`perm(P(arg)) >= write`, `(arg != null) ==> perm(lvloc(block_of(arg)).lv) == write`**, record 0069 item 4), then each pointer argument's `ptr_use`
  (the liveness row `(arg != null) ==> perm(lvloc(...).lv) > none`), then for each `requires` clause of the callee its `precondition` row (`"the precondition of `f` may not hold"`, note at the callee's clause), the getter framing rows (`getter_frame_rows`) first. [R: `:18322-18420`]
- **One row is new: the element range of a sequence argument.** The callee's method `requires sq_in(p, lo, hi)` for each sequence parameter (4.1 item 2), and Silicon checks it at the call as `call.precondition` (an `internal` backstop, not a user's row), so each sequence argument gets, **before the callee's user clauses and after the instance rows**, one row
  `obl(full, nullptr, {}, sq_in_range(args[k].e, callee.params[k].type, e.loc), args[k].dep, meta("precondition", e.loc, "the sequence passed to `" + callee.c_name + "` as `" + callee.params[k].name + "` may hold an element outside its element type"), &pre.ex)` - the text of the `SeqRange` row an application draws
  (`PfLine::SeqRange`, `:32504-32506`; its category there is also `precondition`). The fixture has exactly these lines first (`assert sq_in(v_rest__2, ...)`, `assert sq_in(v_b__1, ...)`, `:114-115`) and the user clauses after (`:116-117`). [I: the order inside `call()` is: `struct_pointer_rows`, `call_atoms`, `block_call_rows`,
  `instance_call_rows`, the `ptr_use` loop, then `requires_`; I put the sequence rows in the `ptr_use` loop's neighbour, before the `requires_` loop. The self-test checks the text order.]
- **Termination** (self-call or a call inside a cycle): `callee.body != nullptr && !callee.decreases_.empty()` (`:18501`): `item.has_termination`, the `termination.failed` check with the note at the callee's measure; and, when `in_cycle(fn_.f, &callee)` (self-call included: `compute_cycles`' `on_cycle_`), `explicit_termination(full, id, pre, callee, cenv, tm)` writes the
  explicit row ("the recursion through this call to `f` may not terminate: its measure may not decrease, or may not be bounded below by zero", or the instance text); **a recursive lemma with no measure reaches the internal error `:18538-18542`** (the VIR backstop behind `missing_decreases`, and behind 3.1).
- The emitted call is `f_<lemma>__<id>(args)` with the amounts after the arguments: `LStmt::Kind::Call` with the `call.precondition` backstop.
**The frame of a call in a loop.** A `GhostCall` in a loop body changes nothing in `loop()`'s own machinery beyond what the existing `Call` arms give: `writes_in` (`:24098`) reads `writes_in_expr(s->expr)`, whose `Call` arm adds the callee's `owns`/`owns_range` atom fields and block-site fields (`:23957-24013`): **a lemma whose contract holds an `owns(*p)`
atom is a write of that cell's field to the loop, conservatively, whatever its body does** (sound: the lemma proves its `ensures` from its body; the caller assumes only that); a lemma that holds only instances or only sequences adds no field. The instances the callee holds are exhaled and inhaled by the call's own Viper contract (`instance_call_rows` above + the callee's `requires`/`ensures`), so no
loop frame has to name them. **A loop that holds a lemma call whose contract holds an instance is a predicate loop** (item 16): `stmt_holds_fold` (`vir.cpp:2934`) gets an explicit rule (5.1 row 2): a `GhostCall` whose callee `holds_instance` (any predicate, `vir.cpp:2576`) makes the loop a predicate loop (the existing `calls_list_holder` covers only list predicates, and a
user's `nodes(n)` instance is not one: `fixture nodes_sum_dispose` has the instance in its invariant as well, and a loop without it is the case this rule is for). `is_predicate_loop` is the one definition the reader (`encode.cpp:29031`), `check.cpp:5214` and `lower.cpp:24298, 24862, 26172` read, so one edit.

### 4.4 `check_cycles`' view of lemma calls
`compute_cycles` (`lower.cpp:2396-2437`) collects callees by `calls_in_stmt(f.body, ...)` over every `Function` (the lemma's body included: `f.body` of a lemma is a `Block` and `calls_in_stmt` recurses into `then_body`/`else_body`/`stmts` and reads `s->expr`); a `GhostCall`'s `expr` IS the `Call`, so the lemma's self-call is a self-edge (`on_cycle_`,
`component_`) and a caller's call of a lemma an edge. `check_cycles` (`:2454-2492`) compares with `calls_in_lowered` over the emitted methods' `LStmt::Kind::Call`s: the lemma's call is one (4.3), so **the two graphs agree and no code is added**. A lemma's `__wf` method makes no call (`:2469` passes). The self-test hook `opt_.cycles_ignore_nested_calls`
(under-approximation) fires on a lemma's self-call inside an `if` exactly as for a function's: one case (6).

## 5. Every site

### 5.1 `Stmt::Kind` switches and defaults (15 today; `GhostCall` is a compile error at each exhaustive one: no `default` is left)
| # | site | `GhostCall` branch | |
|---|---|---|---|
| 1 | `vir.cpp:492` `scan_assigned` (S1, local write set) | `scan_assigned_expr(s.expr, assigned)` (the arm of `ExprStmt`); the call's arguments can write no local | S1 |
| 2 | `vir.cpp:2934` `stmt_holds_fold` (no switch; reads `s->expr`) | **edit**: `if (s->kind == Stmt::Kind::GhostCall && s->expr != nullptr && s->expr->callee != nullptr && holds_instance(*s->expr->callee)) return true;` beside `calls_list_holder` (4.3) | the one real edit |
| 3 | `check.cpp:5571` `Checker::stmt` | error "not directly in a block" (the work is `ghost_call`, 3.4, via `child()`), as `GhostDecl`/`GhostAssign` | |
| 4 | `check.cpp:7618` `step_shape` (S3) | explicit `return false` (never a loop step) | S3 |
| 5 | `check.cpp:9378` `GotoWalk::walk` (S3) | explicit `break` (no label, jump, declaration) | S3 |
| 6 | `check.cpp:10147` `Sequencer::stmt` | `expr(s->expr)` as `ExprStmt` (annotation arguments: no write is possible, `effects_allowed`) | |
| 7 | `lower.cpp:20631` `stmt` | `ghost_call` (4.3) | |
| 8 | `lower.cpp:3383` `find_flagged` (S3) | explicit `break` (a call declares nothing) | S3 |
| 9 | `lower.cpp:20743` `label_depths` (S3) | explicit `break` | S3 |
| 10 | `lower.cpp:20813` `collect_jumps` (S3) | explicit `break` | S3 |
| 11 | `lower.cpp:20875` `collect_gotos` (S3) | explicit `break` | S3 |
| 12 | `lower.cpp:23281` `stmt_touches` (S2) | explicit `return expr_touches(s->expr)`: the `Call` node answers (`requires_atom_count > 0`, a pointer argument, an application argument: true; a lemma over integers and sequences only with no global atom: false). **Not `true`**: a lemma call over sequences in a loop must not make it "touch memory" (fill_ones' loop is an ordinary loop) | S2 |
| 13 | `lower.cpp:23336` `exits_of` (S3) | explicit `break` (a call returns and jumps nowhere) | S3 |
| 14 | `lower.cpp:24102` `writes_in` (S1) | explicit `writes_in_expr(s->expr, w)` (with `ExprStmt`'s arm): the callee's atom fields enter the loop's writes (4.3) | **S1** |
| 15 | `lower.cpp:31415` `case_checks` (S3) | explicit `break` | S3 |
| - | `encode.cpp:28228` `list_derefs_stmt` (edg-backend's) | `list_derefs` over each argument, as `Check` does | S3 |
Each "explicit break" replaces nothing (no `default` left); the proof is the build (`-Wswitch -Werror`) plus the self-test and `vprdiff` against `build/m4.5f3/s4/base/`. [R: Part G's grep, redone: `grep -rn GhostAssign src/` lists exactly these 15 sites plus the declaration, the Builder and the checker's `child()`.]

### 5.2 `backend.md` section 7's sites
- **S1** `writes_in` (row 14) and `scan_assigned` (row 1): above. **S2** `stmt_touches` (row 12). **S3**: rows 4, 5, 8-11, 13, 15 and `list_derefs_stmt`: above.
- **E1** `reads_heap` (`vir.cpp:2124`) and `value_reads_memory`: a `Call` node is not in them (they classify expressions that carry a value): `reads_heap` of a call's arguments is asked per argument as before; nothing is asked of the statement. No edit.
- **E2** `expr_touches`: no new `Expr::Kind`; the lemma `Call` is its `Call` case (row 12). **E3** `pure_body_rules` (a pure body has no statements): a lemma is not pure; no edit. **E4** `closed_expr` (`lower.cpp:31235` lists `Call`): a contract, never a lemma call. No edit.
- **T1** `Type::operator==` compares sequence elements (`vir.h:166`, Part A): a lemma's argument-type test (3.4 item 3) uses it. **T2** `ltype` (`lower.cpp:193-201`) maps `Seq` to `SeqInt`: the lemma's formals, locals and the `Seq[Int]` parameters. **T3** `inv_dummy` (`:6319`): the guarded application default `(G ? pf(args) : d)` has a sequence arm (Part A/B); a lemma adds none. **T4** `dummy_value` (`:3494`, `:3558`):
  not reached (no loop in a lemma, no reset: `reset()` is only for a `Decl` without an initializer and for loops). **T5** `LType` has no parameters: only `Seq[Int]` exists (`type_name`, `emit.cpp:259`).
- **A1**: a lemma marker nobody reads is ignored (`check_attributes` skips every registered cerastes attribute): the `ghost` attribute's consumers are the reader's sweeps (Part E/G) and now the lemma reader; VIR has no attribute and its `Function::lemma` is set only by the reader's lemma path. **A2** a lemma callable from code: VIR's halves are 3.5 (`Checker::call()` refuses a lemma callee) and 4.3 (`call()` refuses unless `lemma_call_ok_`), and the converse, `GhostCall` of a non-lemma (3.4 item 2, 4.3 guard).
- **P1** the leak rows see only top-level tokens and instances: a lemma's end uses the same `leak_row`; what it cannot see (a wand) is M8 and not built. **D1** the driver's row table accepts `assertion.false`, the three termination reasons and a marked row's reason (`report.cpp:185-200`): a lemma's rows are `precondition`/`postcondition`/`check`/`leak`/`termination`, all existing; the unmapped `predicateinstance.no.access` at a lemma's `decreases` line (a measure that is an instance) is Part M's row (item 20).

### 5.3 Walkers with no kind switch (they read `s->expr`, `s->var`, the child pointers); a `GhostCall` is read as the `ExprStmt` of a `Call`
Verdict: **no edit**, by the same argument as Part G's note (they ask about pointer/owner variables and `Call` nodes, conservatively). The ones that matter for a lemma call [R]:
`calls_in_stmt`/`calls_in_expr` (`vir.cpp:3603-3650`): sees the `Call`: **the reason for 1.2**. `stmt_holds_inserted_fold` (`vir.cpp:2644`), `stmt_reads_member` (`:3015`), `stmt_declares` (`:3040`; `Decl` only: a lemma's `Decl` is an ordinary one and answers as for code), `collect_local_uses` (`:3195`).
In `lower.cpp`: `touches_cells`/`mem_scan` (`:15139, 15185`: `memory_fields(callee)` of the lemma's atoms), `call_takes_address_of` (`:28723`: no `AddrOf` argument is possible), `expr_has_call` (`:28779`), `expr_hands_global` (`:29451`), `assigned_class` (`:30607`: a `Decl`/`Assign` of a call result: a lemma returns void),
`stmt_may_fill`, `escapes_in_stmt`, `has_loop_block_site`, `collect_global_uses`, `may_replace_local`, `touches_cells_of_type`, `stores_type`, `owner_values`: each reads the `Call` as an unknown callee (conservative). `check.cpp:2276` (`mark_alone`), `:5133`, `:5705`, `:6606` (the `Call` arm: not reached by a `GhostCall`), `:6941, :6973` (struct values: a lemma returns void),
`:7559` (`has_effect`), `:9002`, `:9969` (`Sequencer` `Call`: arguments unsequenced siblings, no write): unchanged.
**Reaching a lemma from a loop:** `loop()` (`lower.cpp:26172`) with a predicate loop, `loop_places`, `loop_holders` (which pointer variables the invariants and the body use): a lemma call's pointer argument is "used in the loop" and must be a holder (0070 item 11), exactly as the pointer argument of an ordinary call; the fixture's `nodes_sum_dispose` is that shape.
**An unlisted reach I looked for and did not find:** a switch over `Expr::Kind` that a lemma call or body adds a node to (none: no new `Expr::Kind`), and a `Function::lemma` reader anywhere but `Checker`'s new rules, `Lowerer::function`/`call`/`ghost_call`: a function that is a lemma and goes through `pure_function`, `predicate_decl` or `alloc_methods` is impossible (`lemma_rules`: not pure, not predicate, not `deallocates`).

## 6. The self-test cases (new file `src/viper/selftest_cases64.inc`, `define_lemma_cases()` called from `selftest.cpp` beside `define_ghost_cases()` at `:2022`, `#include` at `:1589`'s neighbour; cases `lemma_*`; `git add -N` needed)
Each lowering case is built in VIR (`Kit`) and its verdict taken from Silicon in the harness (`k.done(f)`, `k.fail("<category>", loc)`), as `ghost_*`; the fixture it matches is named. **Invariant 2 per row: a must-verify and a must-fail.**
| row | must-verify | must-fail | S60 (d) fixture |
|---|---|---|---|
| lemma over sequences, no recursion | `lemma_seq_len`: `requires len(a)==2 ensures len(a)==2`, empty body, a caller passes `of(1,2)` | `lemma_seq_pre_fail`: the caller passes a one-element sequence: `precondition` at the ghost statement's line | - (new; `s60_d_lemmas.vpr:114-118` row shapes) |
| the `ensures` is proved from the body | `lemma_ensures_from_check`: a body `check(len(a)==2)` then `ensures len(a)==2` | `lemma_ensures_false_fail`: `ensures false`, empty body: `postcondition` at the lemma's end | `s60_d_bad_lemma_nocall_fail.vpr` (L115) |
| recursion with a measure: sum_cat's shape | `lemma_sum_cat`: `if (len(a) != 0) { rest = drop(a, 1); sum_cat(rest, b); }`, `ensures seq_sum(a ++ b) == seq_sum(a) + seq_sum(b)`, `decreases len(a)` (a pure `seq_sum` as the S60 prelude) | `lemma_sum_cat_no_call_fail` (the call left out: `check`/`postcondition`); `lemma_sum_cat_no_decrease_fail` (`sum_cat(a, b)`: `termination` at the call) | `s60_d_lemmas.vpr` (1), `s60_d_sum_cat_no_call_fail`, `s60_d_sum_cat_no_decrease_fail`, `s60_d_lemma_terminates`, `s60_d_bad_lemma_measure_fail`, `s60_d_bad_lemma_decrease_fail` |
| recursion needs a measure | - | rejection `lemma_cycle_no_measure` (check_program, 3.1); and the lowering backstop `lemma_cycle_no_measure_lowering` (a hand-built program skipping check_program: internal error) | `s60_d_bad_lemma_fail.vpr` (cannot occur through cerastes) |
| a lemma over a predicate | `lemma_nodes_unroll`: `unfold`, a pointer local `next = n->next`, the recursive call on `next`, `fold`; `decreases sq_len(node_values(n))` | `lemma_nodes_unroll_self_call_fail`: the call is on `n` (instance unfolded: `permission`/held row at the call) | `s60_d_lemmas.vpr` (2), `s60_d_nodes_unroll_self_call_fail.vpr` (L163) |
| a predicate loop calls a lemma | `lemma_pred_loop`: `nodes_sum_dispose`'s shape (a lemma call before the loop and in each iteration; instance in the invariant) | `lemma_pred_loop_no_call_fail` (`invariant-entry`), `lemma_pred_loop_wrong_arg_fail` (held row at the call) | `s60_d_lemmas.vpr` (3), `s60_d_dispose_no_lemma_fail`, `s60_d_dispose_call_wrong_arg_fail` |
| a loop that holds a lemma call whose contract holds an instance, with NO instance in the invariant, is a predicate loop | `lemma_call_makes_pred_loop`: the loop is accepted and lowered as a predicate loop (the Viper has the token/`forperm` rows of 0070 item 11) | `lemma_call_makes_pred_loop_fail`: a pointer variable the loop uses and no instance names it (refused as an ordinary predicate loop's holder rule) | - (item 16) |
| a ghost sequence kept by a loop, a lemma call per iteration | `lemma_fill_ones`: `fill_ones`' shape (ghost local assigned in the loop, `sum_cat(g, [1])`, invariant `seq_sum(g) == i`) | `lemma_fill_no_call_fail` (`invariant-preserved`), `lemma_fill_wrong_invariant_fail` (`invariant-entry`) | `s60_d_lemmas.vpr` (4), `s60_d_fill_no_lemma_fail`, `s60_d_fill_wrong_invariant_fail` |
| `__wf` of a lemma's contract | `lemma_wf_ok` (the contract's applications and `old(getter)`) | `lemma_wf_no_bound_fail`, `lemma_wf_no_fact_fail` (a contract whose row cannot be proved) | `s60_d_lemma_wf.vpr`, `s60_d_lemma_wf_no_bound_fail`, `s60_d_lemma_wf_no_fact_fail` |
| a lemma calls an earlier lemma | `lemma_calls_earlier`: B calls A, A's `requires` established by B's body | `lemma_calls_earlier_pre_fail`: the call's `requires` fails at the call's line in B | - |
| a lemma cannot drop what it handles | `lemma_returns_instance`: `requires nodes(n) ensures nodes(n)`, `return;` early on one branch | `lemma_drops_instance_fail`: `requires nodes(n)`, no `ensures`: the leak row at its end (`leak`); `lemma_forges_instance_fail`: `ensures nodes(n)`, no `requires`: `postcondition` | - (item 18 (iv)) |
| a getter in a lemma call's argument and in a lemma's `If` (item 17) | `lemma_getter_arg`: `CERASTES_GHOST(f(node_values(n)))` over a held instance | `lemma_getter_arg_not_held_fail`: after the instance was consumed (`permission` row "this ghost statement calls `node_values(n)` without holding `nodes(n)`") | - |
| the method has no `decreases _`; the prelude is printed | all verify cases: `ghost_has(k, "decreases _", 0, 0)` on every lemma program | the lowering backstops: a hand-built bodiless lemma, a lemma with a result, a lemma whose method would be trusted: internal error and no method | - |
| `check_cycles` sees the call | `lemma_cycles_agree` (a self-call inside an `if` and a nested block: `check_cycles` accepts) | `lemma_cycles_hook` with `opt_.cycles_ignore_nested_calls`: the "components differ" internal error | - |
**Rejections** (`check_program`, one case each, expected message; the pre-existing helper from `selftest_cases63.inc`): lemma flags: no body, trusted, noreturn, deallocates, result type, a `pure`/predicate lemma, entry; parameters: bool, enumeration, struct, array, a marker, `restrict`; locals: no initializer, address-taken, owning, a sequence local in an ORDINARY function (still refused), a ghost `Var` in a lemma;
body: `Assign`, `ExprStmt`, `While`, `Switch`, `Goto`, `Label`, `Store`, `GhostDecl`, `GhostAssign`, `Check` from `assert`, `Return` with a value; calls: `GhostCall` not directly in a block (`if` body without a block), in a loop step, callee an ordinary function, callee a lemma defined later (a cycle of two), a self-call with no measure, argument count, argument type, a pointer argument that is not a pointer variable (`p->next`, `p + 1`, a marked or address-taken variable),
an argument that is a call, a lemma `Call` inside an `If` condition / an initializer / a `check` / an `ExprStmt` of an ordinary function, a lemma call in a contract; `GhostCall` in a function that is not verified; the sequence-parameter rule still refusing an ordinary function and a getter. `ghost_call`'s and `function()`'s internal-error branches are covered by hand-built `Stmt`/`Function`s that skip `check_program` (as `ghost_stmt`'s are).
Counts: about 28 lowering cases (14 must-verify, 14 must-fail) and 40 rejection cases.
**Proofs before Commit 6** (as the briefing): `vprdiff` against `build/m4.5f3/s4/base/` (**no existing program's Viper or map changes**: every edit is guarded by `f.lemma`, `GhostCall` or a sequence type; the explicit arms replace no `default`); the VIR self-test against the base (only `lemma_*` files added; `selftest_cases49`'s retired-by-Part-G cases untouched);
`scripts/format.sh --check` over my files.

## 7. Open points and what each costs
1. **Item 1 of section 0** (`f_lemma_` prefix): a decision for you; default none.
2. **The lint** (lint-owner): the new Viper shapes in a lemma's method are a `Seq[Int]` formal, local and copy (`var v_a__0: Seq[Int]`, `v_a__0 := p_a__0`), a first `requires sq_in(p, lo, hi)` per sequence parameter, a method `decreases sq_len(p)` (or the getter-length form), a method call with sequence arguments and the preceding `assert sq_in(arg, lo, hi)` rows, a method comment; I cannot tell without a Part L Viper whether more shapes fail. I will hand the exact shapes and example files over in report 3 after the build, as in Part G.
3. **`instance_call_rules` is not reused** for a lemma call (3.4 item 3): the cost is one new predicate for the pointer arguments (a copy of five lines of `:2347-2363`); the benefit is that a lemma with an instance AND a sequence or integer parameter is callable. If you prefer the stricter rule (every argument a constant or an unmarked pointer variable when the callee holds an instance), say so: it is a one-line change in 3.4 and refuses `lemma(n, drop(s, 1))` over a predicate.
4. **A recursive lemma's measure when the callee is an *earlier* lemma**: Silicon checks decreases only inside a component (4.3); a call of an earlier lemma has no termination row (it is not in the component): exactly an ordinary call's. Not a gap, listed because item 18 (iii) says "terminates".
5. I did not read the encoder (`src/backend`) beyond the sites cited; the reader's half (section 2) is a contract for edg-backend, not a check of what it does.
