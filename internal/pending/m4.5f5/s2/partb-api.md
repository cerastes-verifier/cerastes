# Part B API note (il-analyst -> edg-backend), 2026-12-09

Nothing in `src/` is edited yet. [R] = read in code (file:line at HEAD 8d08b069), [I] = inferred. No new VIR field is needed:
every item below is an existing node used in a new place.

## (a) The function measure: an `Instance` clause in `decreases_`

Reuse the getter's clause, not its function. `finish_getter_measure` (encode.cpp:8884) cannot be called for a method (it reads
`pure_body`'s `Unfolding` and `pure_edges_`), but the CLAUSE it pushes (encode.cpp:8938-8941) is exactly the shape a method takes [R]:

    const Expr* arg = b_.formal(*f, k, where);          // k = the 0-based parameter index; Kind::Formal
    b_.text(arg, "<the parameter's spelling, e.g. t>");  // arg->c_text: shows in "the tree `t` owns"
    f->decreases_.push_back(vir::Clause{b_.instance(pred, arg, "<same spelling>", where), where});

- `pred` is the node predicate's `vir::Function*` (`list_pred_of(list_node_of(type))`), the same one the `requires` instance names.
- `where` = the written `CERASTES_DECREASES`'s position, or, when implied, the function's own `f->loc`. Lowering puts the note
  "this is the measure of `f`" there.
- `decreases_` holds exactly ONE clause, the Instance, and nothing else. Never an Instance beside an integer component.
- The argument is a bare `Formal` of a parameter whose instance the function's `requires` holds (a top-level conjunct, as
  `contract_instances` lists it). Not a `Local`, not `Result`, not a loaded leaf.
- Push it BEFORE `require_measures_in_cycles` (so `decreases_.empty()` is false there), only for a function the reader found IN a
  recursion cycle. A function in no cycle gets none: `check.cpp` will refuse an Instance measure on a verified function that is in no
  cycle of the call graph (positive identification; you do not have to detect that twice, but write no such clause).
- How lowering tells a method's measure from a getter's: by the FUNCTION, not the clause. A getter (`is_getter`: `pure` and holds an
  instance) is lowered to a Viper function whose loop at lower.cpp:32910 turns the clause into `decreases PL(a)`; a verified function
  (`f.verified()`: body, not `pure`, not a predicate) is lowered to a method, where I add the Instance branch at lower.cpp:31315 (today
  `lower()` of an Instance there would emit the unit, a type error). Both emit `low::fn(method_name(pred), {formal})`. A clause that is an
  Instance on any other kind of function (bodiless, `pure` non-getter, predicate) is a `check_program` error.
- What `check.cpp` will require of a function with an Instance measure: `f.verified()` or getter (the getter rules stay as they are);
  the callee `is_list_predicate`; `a->kind == Formal` with the index in range; one `requires` instance (not `ensures`) of the same
  predicate over `Formal` index k; `f` is in a recursion cycle of the call graph (self-call or through others); every function of that
  cycle has exactly one clause, an Instance (a cycle never mixes). A cycle with integer measures only is untouched.

## (b) The result instance's key

- The VIR node: `b_.instance(pred, resnode, text, loc)` with `resnode = b_.result(*f, loc)` (Kind::Result), in an `ensures` conjunct
  only. Set `resnode->c_text` to the user's spelling of the result (`r`), as `convert_list_sites` does for `v->c_text`
  (encode.cpp:8497); it appears in "the tree `r` owns" at a return.
- `Builder::result` leaves `index` at 0 (trees.md "Result key collision"). NOTHING in the VIR reads `index` of a Result for this:
  `check.cpp:2335` (`instance_rules`) already keys a plain instance as `{kind == Result ? -1 : index, -1}` [R] (a loaded leaf as
  `{root key, member}`, never -1 as a member), so a result instance and parameter 0's are two keys, and two result instances in one
  `ensures` is the "a pointer that is the argument of two instances in one clause list" error [R]. `instance_ok_` is a set of Expr
  POINTERS (check.cpp:8518), not keyed by index; the only key is that pair.
- The reader's own dedup set (`cx_.instance_args[...].insert(v->index)`, encode.cpp:8489) is yours: insert -1 for `v->kind == Result`,
  `v->index` otherwise. Do not change `Builder::result`.
- Lowering already handles a bare `Result` at a return and in the leak row: `instance_arg_value` maps `Result` to `env.result`
  (lower.cpp:9960-9984), `instance_returns` (10390) and `predicate_leak_rows` (22150-22160) use it, and a call receives the unit from
  the callee's postcondition (`instance_call_rows` skips `ensures`, 10287). I will check this with self-test cases once the build is
  allowed; I expect no lowering change for item 5's result.
- A comparison `r != NULL` beside the instance is an ordinary `Binary` clause; nothing to arrange.

## (c) Item 11's reader-made local

An ordinary `Var` from `f->new_local(name, ptr_to_node_type, loc)`, a `Stmt::Decl` (with its initializer `t->m`'s load) or `Stmt::Assign`
in the statement list at the position of the statement it rewrites. No flag, no new field:
- `address_taken = false`, `owning = false`, `is_param_copy = false`, `compound_literal = false`, `ref_to_uninit = false`
  (`pointer_var_unmarked`, check.cpp:1677, and `instance_argument` need exactly this).
- Name: any string no program can spell. Lowering writes `v_<sanitize(name)>__<id>` (lower.cpp:95; `$` becomes `_D_`, any other
  non-identifier character `_xHH`), so uniqueness is by `id`; suggest `"$arg"` or `"$res"`. `Var::name` appears only in internal
  checker messages; user texts use the `c_text` of the expression that mentions the local, so give the argument's `Local` node the
  C spelling of what the user wrote (`b_.text(local_expr, "t->left")`): that is the text at the call's fold-on-demand and held rows
  ("the tree `t->left` owns") [R, lower.cpp:10311 use `e.args[k]->c_text`].
- Declared at the statement it rewrites: in a loop's body it is a `Decl` of that body, and the predicate loop's holder rule skips
  variables declared in the body (check.cpp:8140-8185 (decls at 8166): `declared` is collected from `Decl`s of `s.body` and `s.step`; a pointer local
  used in the loop and not declared there must be a holder) [R]. A local you declare OUTSIDE the loop for a statement inside it would be
  refused there: declare it at the statement.
- The call must stay alone as today: `Decl l2 = call(l)`, `Assign l2 = call(l)` or an expression statement, with the instance
  arguments unmarked locals or constants (check.cpp:2066-2093, `call_alone_ok_`). The store of item 11's second form is today's `Store`
  of a link member with the local's value.
- The inserted unfold: the statement `l = t->m` dereferences `t`, so the reader's usual inserted `unfold` stands first (item 9).

## (d) What else I need from edg-backend

1. The per-cycle rule "a cycle whose functions do not all take instance measures (or all integer ones) is refused" stays in the
   reader (the user-facing refusal naming M8). `check.cpp` repeats it on the VIR as a backstop in the form "any Instance measure in a
   cycle => every function of the cycle has exactly one"; it is not a substitute.
2. A written instance measure the reader cannot turn into this clause (not over a parameter whose instance the `requires` holds, not
   alone) is a reader refusal, never an integer fallback and never a dropped clause: a dropped clause would leave `decreases_` empty
   in a cycle, which lowering reports as an internal error at the call (lower.cpp:18144); I want that to stay the only way to lose one.
3. Lowering's texts at a recursive call to a function with an Instance measure: "the recursion through this call to `f` may not
   terminate: the tree `t` owns may not get smaller", `t` = the Instance argument's `c_text` (the callee's parameter), note at the
   measure. For a list node the loop's wording is "shorter" (lower.cpp:27284 "may not get shorter in this loop"): I will say
   "the list `l` owns may not get shorter" for a list and "smaller" for a tree unless the orchestrator says otherwise (the record's
   example is the tree text only). Tests that pin text should pin the noun and the verb accordingly.
4. A bodiless or `pure` function never takes an Instance measure (reader refusal).
5. The Viper of every existing program stays byte-identical: the only emitted change is `decreases PL_x(p)` on a method that has an
   Instance measure.

## Open points for the orchestrator

- Texts: "shorter" for a list, "smaller" for a tree (item 3 above).
- A written `CERASTES_DECREASES(instance)` on a function in no cycle: I refuse it in `check.cpp`; the reader should refuse it first
  with a user diagnostic (record 0073 item 10: "A function in no recursion cycle gets no measure").
