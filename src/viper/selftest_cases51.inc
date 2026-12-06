// (included by selftest.cpp) M4.5f2 session 2, Part B (record 0070 items 1, 6, 8 and 14): a recursive getter over a nullable predicate (`nodes_count`: the nested application under the body's guard, the measure
// and the `ensures`), a predicate's value clause (`nodes_count(p->next) < INT_MAX`) with its `fold` row (category `fold`), a getter over the nesting predicate (`stack_count`), and the rules that refuse
// everything else (`getb_*`: check_program's; `getb_lower_*`: the backstops of lowering).  The programs are S57's (a) `stack.c` written as VIR; their Viper is the fixtures' form.
namespace {

// `struct node { int x; struct node *next; }` (member 0 a scalar, 1 the link), `struct stack { struct node *head; }`, the predicates `nodes` (nullable, nests itself over `next`; with the value clause
// `nodes_count(p->next) < INT_MAX` when `clause`) and `stack` (nests `nodes` over `head`), and the getters `nodes_count` (over `nodes`: `n == NULL ? 0 : 1 + nodes_count(n->next)`, `ensures 0 <= r
// <= INT_MAX`, `decreases nodes(n)`) and `stack_count` (`unfolding stack(s) in nodes_count(s->head)`, the same `ensures`).  `guard` false: `nodes_count`'s value is `1 + nodes_count(n->next)`
// (the null case is not tested); `ens_ok` false: its `ensures` is `r < 0`.
struct ListKit
{
    StructType* S {nullptr};
    StructType* T {nullptr};
    Type SP;
    Type TP;
    Function* nodes {nullptr};
    Function* stack {nullptr};
    Function* count {nullptr};
    Function* scount {nullptr};
    const Expr* plus {nullptr}; // the `1 + ..` of nodes_count
    const Expr* rec {nullptr};  // its application on the nested instance
};

ListKit list_make(Kit& k, bool clause = true, bool guard = true, bool ens_ok = true)
{
    ListKit r;
    r.S = link_struct(k, "node");
    r.SP = k.ptr(k.st(r.S));
    r.T = k.strukt("stack", {{"head", r.SP}});
    r.TP = k.ptr(k.st(r.T));
    r.nodes = pred_make(k, "nodes", r.SP);
    predbody_nullable(r.nodes);
    predbody_nest(r.nodes, r.nodes);
    r.stack = pred_make(k, "stack", r.TP);
    predbody_nest(r.stack, r.nodes, 0);
    // int nodes_count(struct node *n) requires nodes(n) ensures 0 <= r <= INT_MAX decreases nodes(n)
    Function* c {k.fn("nodes_count", k.i32, {{"n", r.SP}})};
    c->pure = true;
    k.req(c, pred_inst(k, r.nodes, k.F(c, 0)));
    k.ens(c, ens_ok ? k.land(k.le(k.num(k.i32, "0"), k.R(c)), k.le(k.R(c), k.num(k.i32, "2147483647")))
                    : k.lt(k.R(c), k.num(k.i32, "0")));
    k.dec(c, pred_inst(k, r.nodes, k.F(c, 0)));
    const Expr* rec {k.b.apply(c, {k.leaf(k.F(c, 0), 1)}, "nodes_count(n->next)", k.at())};
    r.rec = rec;
    r.plus = k.add(k.num(k.i32, "1"), rec);
    c->pure_body = k.b.unfolding(pred_inst(k, r.nodes, k.F(c, 0)),
                                 guard ? k.cond(k.eq(k.F(c, 0), k.nul(r.SP)), k.num(k.i32, "0"), r.plus) : r.plus,
                                 "nodes_count(n)", k.at());
    k.done(c);
    r.count = c;
    // int stack_count(struct stack *s) requires stack(s) ensures 0 <= r <= INT_MAX
    Function* sc {k.fn("stack_count", k.i32, {{"s", r.TP}})};
    sc->pure = true;
    k.req(sc, pred_inst(k, r.stack, k.F(sc, 0)));
    k.ens(sc, k.land(k.le(k.num(k.i32, "0"), k.R(sc)), k.le(k.R(sc), k.num(k.i32, "2147483647"))));
    sc->pure_body =
        k.b.unfolding(pred_inst(k, r.stack, k.F(sc, 0)),
                      k.b.apply(c, {k.leaf(k.F(sc, 0), 0)}, "nodes_count(s->head)", k.at()), "stack_count(s)", k.at());
    k.done(sc);
    r.scount = sc;
    if (clause)
    {
        PredicateBody::ValueClause vc;
        vc.op = BinaryOp::Lt;
        vc.lhs = k.b.apply(c, {k.leaf(k.F(r.nodes, 0), 1)}, "nodes_count(n->next)", k.at());
        vc.rhs = k.num(k.i32, "2147483647");
        vc.loc = k.at();
        vc.text = "nodes_count(n->next) < INT_MAX";
        r.nodes->pbody.clauses.push_back(vc);
    }
    return r;
}

// a function with no heap in it and the entry `main`, so that the program is a plain one (the getter programs)
void list_main(Kit& k)
{
    Function* mn {k.fn("main", k.i32)};
    mn->body = k.blk({k.ret(k.num(k.i32, "0"))});
    k.done(mn);
}

void define_recursive_getter_cases()
{
    // ---- the getters and the predicate's value clause (alone: no function folds, so no row of a `fold` stands) ----
    lc("getb_getters_alone",
       "nodes_count (guarded recursion on the nested instance, `ensures`, `decreases nodes(n)`) and stack_count (one application on the nested instance, no measure): the Viper functions and their `__wf` methods",
       [=](Kit& k)
       {
           list_make(k);
           list_main(k);
           // S57 (a)'s text: the ensures lines, the measure of the recursive getter, an empty one for the other; each leaf and the application under `p != null`; the function applied once at the start of its line
           pb_has(k, "ensures (0 <= result) && (result <= 2147483647)", 2U, 2U);
           pb_has(k, "decreases P_nodes__0(p_n__0)", 1U, 1U);
           pb_has(k, "((p_n__0 != null) ? \n  pg_nodes_count__2(loc(member(p_n__0, 1), 0).v_ptr_struct_0_node) : 0)",
                  1U, 1U);
           pb_has(
               k,
               "unfolding acc(P_stack__1(p_s__0), wildcard) in pg_nodes_count__2(loc(member(p_s__0, 0), 0).v_ptr_struct_0_node)",
               1U, 1U);
           // the predicate: the value clause last, over the link leaf
           pb_has(k, " && (pg_nodes_count__2(loc(member(p, 1), 0).v_ptr_struct_0_node) < 2147483647)", 1U, 1U);
           // the method `pg_nodes_count__2__wf` assumes, under the body's guard, the block's lines, the ghost leaf's well-formedness and the value clause (never unconditionally)
           pb_has(
               k,
               "requires (p_n__0 != null) ==> (hva_pg_nodes_count__2__pg_nodes_count__2_pre(hv_0_m1_pre) < 2147483647)",
               1U, 1U);
           pb_has(k, "assert (!(p_n__0 == null)) ==> (p_n__0 != null)", 1U, 1U);
       });

    // ---- the operations of S57 (a): create_stack, push, pop, dispose over the getters and the clause ----
    // Modes: 0 verifies; 1 push without `stack_count(s) < INT_MAX` in its `requires` (and without the count in its `ensures`): the `fold nodes(n)` row of category `fold`; 2 pop of a possibly empty stack
    // (no `0 < stack_count(s)`): the read of `h->x` where `h` may be null; 3 push promises `stack_count(s) == old + 2`: the `postcondition` at its return; 4 push without `fold nodes(n)`: the nested
    // held row of `fold stack(s)`
    const auto stack_program = [=](Kit& k, int mode, SrcLoc* other = nullptr) -> SrcLoc
    {
        const ListKit l {list_make(k)};
        Function* mn {heap_alloc_view(k, "malloc", k.st(l.S), false)};
        Function* ms {heap_alloc_view(k, "malloc", k.st(l.T), false)};
        Function* fr {heap_free_view(k, k.st(l.S))};
        Function* ab {k.abort_fn()};
        SrcLoc where;
        const auto notnull = [&](Var* c, const Type& t)
        {
            return k.iff(k.eq(k.pn(c), k.nul(t)), k.blk({k.es(k.call(ab, {}))}));
        };
        const auto count_of = [&](Function* f)
        {
            return k.b.apply(l.scount, {k.F(f, 0)}, "stack_count(s)", k.at());
        };
        // struct stack *create_stack(void) ensures stack(r) && stack_count(r) == 0
        {
            Function* cs {k.fn("create_stack", l.TP)};
            Var* s {k.local(cs, "s", l.TP)};
            k.ens(cs, k.land(pred_inst(k, l.stack, k.R(cs)),
                             k.eq(k.b.apply(l.scount, {k.R(cs)}, "stack_count(r)", k.at()), k.num(k.i32, "0"))));
            cs->body = k.blk({k.decl(s, k.call(ms, {})), notnull(s, l.TP), k.lstore(k.pn(s), 0, k.nul(l.SP)),
                              k.b.fold_stmt(pred_inst(k, l.nodes, k.nul(l.SP)), k.at()),
                              k.b.fold_stmt(pred_inst(k, l.stack, k.pn(s)), k.at()), k.ret(k.pn(s))});
            k.done(cs);
        }
        // void push(struct stack *s, int v) requires stack(s) && stack_count(s) < INT_MAX ensures stack(s) && stack_count(s) == old(stack_count(s)) + 1
        {
            Function* push {k.fn("push", k.vd, {{"s", l.TP}, {"v", k.i32}})};
            const Expr* bound {k.lt(count_of(push), k.num(k.i32, "2147483647"))};
            k.req(push,
                  mode == 1 ? pred_inst(k, l.stack, k.F(push, 0)) : k.land(pred_inst(k, l.stack, k.F(push, 0)), bound));
            const Expr* after {count_of(push)};
            const Expr* before {k.b.old_value(count_of(push), "cerastes_old_value(stack_count(s))", k.at())};
            const Expr* plus_n {k.add(before, k.num(k.i32, mode == 3 ? "2" : "1"))};
            if (mode == 3)
            {
                *other = plus_n->loc;
            }
            k.ens(push, mode == 1 ? pred_inst(k, l.stack, k.F(push, 0))
                                  : k.land(pred_inst(k, l.stack, k.F(push, 0)), k.eq(after, plus_n)));
            const Var* s {push->param_var(0)};
            Var* n {k.local(push, "n", l.SP)};
            std::vector<const Stmt*> body {k.b.unfold_stmt(pred_inst(k, l.stack, k.pn(s)), k.at()),
                                           k.decl(n, k.call(mn, {})),
                                           notnull(n, l.SP),
                                           k.lstore(k.pn(n), 1, k.leaf(k.pn(s), 0)),
                                           k.lstore(k.pn(n), 0, k.pv(push, 1)),
                                           k.lstore(k.pn(s), 0, k.pn(n))};
            const Stmt* fnode {k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at())};
            if (mode == 1)
            {
                where = fnode->loc;
            }
            if (mode != 4)
            {
                body.push_back(fnode);
            }
            const Stmt* fs {k.b.fold_stmt(pred_inst(k, l.stack, k.pn(s)), k.at())};
            if (mode == 4)
            {
                where = fs->loc;
            }
            body.push_back(fs);
            push->body = k.blk(body);
            k.done(push);
            if (mode == 3)
            {
                where = push->end_loc;
            }
        }
        // int pop(struct stack *s) requires stack(s) && 0 < stack_count(s) ensures stack(s) && stack_count(s) == old(stack_count(s)) - 1
        {
            Function* pop {k.fn("pop", k.i32, {{"s", l.TP}})};
            k.req(pop, mode == 2 ? pred_inst(k, l.stack, k.F(pop, 0))
                                 : k.land(pred_inst(k, l.stack, k.F(pop, 0)), k.lt(k.num(k.i32, "0"), count_of(pop))));
            k.ens(pop,
                  mode == 2
                      ? pred_inst(k, l.stack, k.F(pop, 0))
                      : k.land(pred_inst(k, l.stack, k.F(pop, 0)),
                               k.eq(count_of(pop),
                                    k.sub(k.b.old_value(count_of(pop), "cerastes_old_value(stack_count(s))", k.at()),
                                          k.num(k.i32, "1")))));
            const Var* s {pop->param_var(0)};
            Var* h {k.local(pop, "h", l.SP)};
            Var* r {k.local(pop, "r", k.i32)};
            const Expr* rd {k.leaf(k.pn(h), 0)};
            if (mode == 2)
            {
                where = rd->loc;
            }
            pop->body = k.blk({k.b.unfold_stmt(pred_inst(k, l.stack, k.pn(s)), k.at()), k.decl(h, k.leaf(k.pn(s), 0)),
                               k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(h)), k.at()), k.decl(r, rd),
                               k.lstore(k.pn(s), 0, k.leaf(k.pn(h), 1)), k.es(k.call(fr, {k.pn(h)})),
                               k.b.fold_stmt(pred_inst(k, l.stack, k.pn(s)), k.at()), k.ret(k.v(r))});
            k.done(pop);
        }
        return where;
    };
    lc("getb_stack",
       "create_stack, push and pop over stack_count and the value clause of nodes: each `fold nodes(n)` row of the clause holds, the counts are proved from the getters' `ensures` and the folded instances",
       [=](Kit& k)
       {
           stack_program(k, 0);
       });
    lc("getb_push_without_the_bound",
       "push folds nodes(n) without `stack_count(s) < INT_MAX`: the row of the value clause (category `fold`) fails at the `fold`, and no other",
       [=](Kit& k)
       {
           const SrcLoc w {stack_program(k, 1)};
           k.fail_only("fold", w, 1U, 0U, "folds `nodes(n)` while `nodes_count(n->next) < 2147483647` may not hold");
       });
    lc("getb_pop_of_a_possibly_empty_stack",
       "pop without `0 < stack_count(s)`: the read of `h->x` under the unfolded `nodes(h)` where h may be null (null-dereference)",
       [=](Kit& k)
       {
           k.fail("null-dereference", stack_program(k, 2));
       });
    lc("getb_push_wrong_count",
       "push promises `stack_count(s) == old + 2`: the postcondition fails at the closing brace, and so does `old + 2` in the contract's own definition check (the bound `count < INT_MAX` leaves room for one)",
       [=](Kit& k)
       {
           SrcLoc other;
           k.fail("postcondition", stack_program(k, 3, &other));
           k.fail("overflow", other);
       });
    lc("getb_push_without_fold_nodes",
       "push folds stack(s) without fold nodes(n): the nested held row (permission) fails, and the row of the value clause is not reached",
       [=](Kit& k)
       {
           k.fail_only("permission", stack_program(k, 4), 6U, 4U);
       });

    // ---- a getter applied in a contract over a nullable predicate: the instance in view, the framing rows at a call ----
    // `keep(n)` requires nodes(n) && nodes_count(n) < 100, ensures nodes(n) && nodes_count(n) == old(nodes_count(n)); `caller(a, b)` requires nodes(a) && nodes(b) && nodes_count(b) < 100 && a != b and calls keep(b).
    // Modes: 0 verifies; 1 the caller's `requires` lacks the bound: the callee's `requires` value (precondition); 2 the caller holds no `nodes(b)`: the held row of the call (permission)
    const auto keep_program = [=](Kit& k, int mode) -> SrcLoc
    {
        const ListKit l {list_make(k)};
        Function* keep {k.fn("keep", k.vd, {{"n", l.SP}})};
        const auto count_n = [&](Function* f, int i)
        {
            return k.b.apply(l.count, {k.F(f, i)}, "nodes_count(n)", k.at());
        };
        k.req(keep, k.land(pred_inst(k, l.nodes, k.F(keep, 0)), k.lt(count_n(keep, 0), k.num(k.i32, "100"))));
        k.ens(keep, k.land(pred_inst(k, l.nodes, k.F(keep, 0)),
                           k.eq(count_n(keep, 0),
                                k.b.old_value(count_n(keep, 0), "cerastes_old_value(nodes_count(n))", k.at()))));
        keep->body = k.blk({});
        k.done(keep);
        Function* caller {k.fn("caller", k.vd, {{"a", l.SP}, {"b", l.SP}})};
        const Expr* ia {pred_inst(k, l.nodes, k.F(caller, 0))};
        const Expr* ib {pred_inst(k, l.nodes, k.F(caller, 1))};
        const Expr* bound {k.lt(count_n(caller, 1), k.num(k.i32, "100"))};
        if (mode == 0)
        {
            k.req(caller, k.land(ia, k.land(ib, k.land(bound, k.ne(k.F(caller, 0), k.F(caller, 1))))));
            k.ens(caller, k.land(pred_inst(k, l.nodes, k.F(caller, 0)), pred_inst(k, l.nodes, k.F(caller, 1))));
        }
        else if (mode == 1)
        {
            k.req(caller, k.land(ia, k.land(ib, k.ne(k.F(caller, 0), k.F(caller, 1)))));
            k.ens(caller, k.land(pred_inst(k, l.nodes, k.F(caller, 0)), pred_inst(k, l.nodes, k.F(caller, 1))));
        }
        else
        {
            k.req(caller, ia);
            k.ens(caller, pred_inst(k, l.nodes, k.F(caller, 0)));
        }
        const Expr* c {k.call(keep, {k.pn(caller->param_var(1))})};
        caller->body = k.blk({k.es(c)});
        k.done(caller);
        return c->loc;
    };
    lc("getb_contract_over_nullable",
       "keep(n) holds nodes(n) and states its count unchanged; caller(a, b) calls keep(b): the instance is in view of the application (`n == n`), the framing rows hold at the call and the return",
       [=](Kit& k)
       {
           keep_program(k, 0);
       });
    lc("getb_call_without_the_callees_bound",
       "caller calls keep(b) without `nodes_count(b) < 100`: the callee's `requires` value (precondition) fails at the call",
       [=](Kit& k)
       {
           k.fail("precondition", keep_program(k, 1));
       });
    lc("getb_call_without_the_instance",
       "caller holds no nodes(b) and calls keep(b): the held row of the call (permission) fails at the call, and the callee's bound (precondition) with it",
       [=](Kit& k)
       {
           const SrcLoc call {keep_program(k, 2)};
           k.fail_only("permission", call, 3U, 0U);
           // the callee's bound `nodes_count(b) < 100` is not known either (a path goes on after a failed row)
           k.fail("precondition", call);
       });

    // ---- the getter's own checks (the definition check `pg_..__wf`, the postcondition, the measure) ----
    // Modes of `getter_program`: 1 the predicate has no value clause: the `1 + nodes_count(n->next)` of nodes_count may overflow (the clause is what `pg_nodes_count__wf` assumes); 2 nodes_count's value does
    // not test `n == NULL`: the application on the nested instance where n may be null; 3 a getter reads `n->x` under the nullable nodes(n); 4 nodes_count's `ensures` is `r < 0`
    const auto getter_program = [=](Kit& k, int mode, SrcLoc* other = nullptr) -> SrcLoc
    {
        const ListKit l {list_make(k, mode != 1, mode != 2, mode != 4)};
        SrcLoc where;
        if (mode == 1)
        {
            where = l.plus->loc;
            *other = l.count->pure_body->loc;
        }
        if (mode == 2)
        {
            where = l.rec->loc;
        }
        if (mode == 3)
        {
            Function* g {k.fn("nodes_x", k.i32, {{"n", l.SP}})};
            g->pure = true;
            k.req(g, pred_inst(k, l.nodes, k.F(g, 0)));
            const Expr* rd {k.leaf(k.F(g, 0), 0)};
            g->pure_body = k.b.unfolding(pred_inst(k, l.nodes, k.F(g, 0)), rd, "nodes_x(n)", k.at());
            k.done(g);
            where = rd->loc;
        }
        if (mode == 4)
        {
            where = l.count->pure_body->loc;
            *other = l.scount->pure_body->loc;
        }
        list_main(k);
        return where;
    };
    lc("getb_no_value_clause_overflow",
       "without the value clause, `1 + nodes_count(n->next)` of nodes_count may exceed INT_MAX: the overflow row of `pg_nodes_count__wf` fails at the `+`, and so does the function's own `ensures r <= INT_MAX`",
       [=](Kit& k)
       {
           SrcLoc other;
           k.fail("overflow", getter_program(k, 1, &other));
           k.fail("postcondition", other);
       });
    lc("getb_application_where_p_may_be_null",
       "nodes_count without the `n == NULL` test applies itself to `n->next` where n may be null: the null-dereference row of `pg_nodes_count__wf` at the application",
       [=](Kit& k)
       {
           k.fail("null-dereference", getter_program(k, 2));
       });
    lc("getb_leaf_read_where_p_may_be_null",
       "a getter that reads `n->x` under the nullable nodes(n): the null-dereference row of its `__wf` method at the read",
       [=](Kit& k)
       {
           k.fail("null-dereference", getter_program(k, 3));
       });
    lc("getb_ensures_not_proved",
       "nodes_count states `ensures r < 0`: Silicon does not prove it, `postcondition` at the getter's `return`; stack_count's `0 <= r`, which it proved from nodes_count's, is not proved either",
       [=](Kit& k)
       {
           SrcLoc other;
           const SrcLoc w {getter_program(k, 4, &other)};
           k.fail("postcondition", w);
           k.fail("postcondition", other);
       });

    // ---- check_program: the value clause (item 1) ----
    const auto bad_clause =
        [=](Kit& k, const std::function<void(Kit&, const ListKit&, PredicateBody::ValueClause&)>& edit)
    {
        const ListKit l {list_make(k, false)};
        PredicateBody::ValueClause vc;
        vc.op = BinaryOp::Lt;
        vc.lhs = k.b.apply(l.count, {k.leaf(k.F(l.nodes, 0), 1)}, "nodes_count(n->next)", k.at());
        vc.rhs = k.num(k.i32, "2147483647");
        vc.loc = k.at();
        edit(k, l, vc);
        l.nodes->pbody.clauses.push_back(vc);
    };
    rc("getb_clause_of_constants", "applies no getter",
       [=](Kit& k)
       {
           bad_clause(k,
                      [](Kit& kk, const ListKit&, PredicateBody::ValueClause& c)
                      {
                          c.lhs = kk.num(kk.i32, "0");
                      });
       });
    rc("getb_clause_over_a_member", "an operand that is not an integer constant or an application of a getter",
       [=](Kit& k)
       {
           bad_clause(k,
                      [](Kit& kk, const ListKit& l, PredicateBody::ValueClause& c)
                      {
                          c.lhs = kk.leaf(kk.F(l.nodes, 0), 0);
                      });
       });
    rc("getb_clause_on_the_predicate_itself", "applies something that is not a getter of the nested instance",
       [=](Kit& k)
       {
           bad_clause(k,
                      [](Kit& kk, const ListKit& l, PredicateBody::ValueClause& c)
                      {
                          c.lhs = kk.b.apply(l.count, {kk.F(l.nodes, 0)}, "nodes_count(n)", kk.at());
                      });
       });
    rc("getb_clause_over_another_getter", "applies something that is not a getter of the nested instance",
       [=](Kit& k)
       {
           bad_clause(k,
                      [](Kit& kk, const ListKit& l, PredicateBody::ValueClause& c)
                      {
                          c.lhs = kk.b.apply(l.scount, {kk.leaf(kk.F(l.nodes, 0), 1)}, "stack_count(n->next)", kk.at());
                      });
       });
    rc("getb_clause_narrowing", "a conversion that is not a widening of an integer",
       [=](Kit& k)
       {
           bad_clause(k,
                      [](Kit& kk, const ListKit&, PredicateBody::ValueClause& c)
                      {
                          const Type i8 {Type::integer(kk.prog.int_type("signed char", 8, true))};
                          c.lhs = kk.cv(i8, c.lhs);
                          c.rhs = kk.num(i8, "100");
                      });
       });
    rc("getb_clause_constant_out_of_range", "a constant that is not an integer in the range of its type",
       [=](Kit& k)
       {
           bad_clause(k,
                      [](Kit& kk, const ListKit&, PredicateBody::ValueClause& c)
                      {
                          c.rhs = kk.num(kk.i32, "2147483648");
                      });
       });
    rc("getb_clause_operand_types_differ", "compares operands that are not integers of one type",
       [=](Kit& k)
       {
           bad_clause(k,
                      [](Kit& kk, const ListKit&, PredicateBody::ValueClause& c)
                      {
                          c.rhs = kk.num(kk.i64, "2147483647");
                      });
       });
    rc("getb_clause_not_a_comparison", "is not a comparison",
       [=](Kit& k)
       {
           bad_clause(k,
                      [](Kit&, const ListKit&, PredicateBody::ValueClause& c)
                      {
                          c.op = BinaryOp::Add;
                      });
       });
    // a getter over `nodes` that is not exactly one instance on one parameter (item 1 and item 8: "exactly one instance of Q"): `shape` 0 a second `requires` clause, 1 a second conjunct of the one clause, 2 a
    // second parameter
    const auto odd_getter = [=](Kit& k, const ListKit& l, int shape) -> Function*
    {
        Function* h {shape == 2 ? k.fn("odd", k.i32, {{"n", l.SP}, {"v", k.i32}}) : k.fn("odd", k.i32, {{"n", l.SP}})};
        h->pure = true;
        const Expr* inst {pred_inst(k, l.nodes, k.F(h, 0))};
        const Expr* nn {k.ne(k.F(h, 0), k.nul(l.SP))};
        if (shape == 1)
        {
            k.req(h, k.land(inst, nn));
        }
        else
        {
            k.req(h, inst);
        }
        if (shape == 0)
        {
            k.req(h, nn);
        }
        h->pure_body = k.b.unfolding(pred_inst(k, l.nodes, k.F(h, 0)), k.num(k.i32, "0"), "odd(n)", k.at());
        k.done(h);
        return h;
    };
    const auto odd_args = [=](Kit& k, const ListKit& l, Function* h, int shape, const Expr* link)
    {
        std::vector<const Expr*> args {link};
        if (shape == 2)
        {
            args.push_back(k.num(k.i32, "0"));
        }
        (void)l;
        return k.b.apply(h, args, "odd(n->next)", k.at());
    };
    for (int shape : {0, 1, 2})
    {
        const std::string tag {shape == 0 ? "second_requires" : shape == 1 ? "second_conjunct" : "second_parameter"};
        rc("getb_clause_getter_with_" + tag, "applies something that is not a getter of the nested instance",
           [=](Kit& k)
           {
               bad_clause(k,
                          [=](Kit& kk, const ListKit& l, PredicateBody::ValueClause& c)
                          {
                              c.lhs = odd_args(kk, l, odd_getter(kk, l, shape), shape, kk.leaf(kk.F(l.nodes, 0), 1));
                          });
           });
        rc("getb_value_getter_with_" + tag, "to something other than the link of the nested instance",
           [=](Kit& k)
           {
               const ListKit l {list_make(k, false)};
               Function* h {odd_getter(k, l, shape)};
               Function* g {k.fn("outer", k.i32, {{"n", l.SP}})};
               g->pure = true;
               k.req(g, pred_inst(k, l.nodes, k.F(g, 0)));
               g->pure_body = k.b.unfolding(pred_inst(k, l.nodes, k.F(g, 0)),
                                            odd_args(k, l, h, shape, k.leaf(k.F(g, 0), 1)), "outer(n)", k.at());
               k.done(g);
           });
    }
    // the widening of an operand is accepted (a `long` constant against the `int` count, written with a conversion)
    lc("getb_clause_widened",
       "a value clause `(long)nodes_count(n->next) < 2147483647L`: the conversion is a widening and has no row; the clause is the same Viper condition over the unbounded Int",
       [=](Kit& k)
       {
           const ListKit l {list_make(k, false)};
           PredicateBody::ValueClause vc;
           vc.op = BinaryOp::Lt;
           vc.lhs = k.cv(k.i64, k.b.apply(l.count, {k.leaf(k.F(l.nodes, 0), 1)}, "nodes_count(n->next)", k.at()));
           vc.rhs = k.num(k.i64, "2147483647");
           vc.loc = k.at();
           l.nodes->pbody.clauses.push_back(vc);
           list_main(k);
           pb_has(k, " && (pg_nodes_count__2(loc(member(p, 1), 0).v_ptr_struct_0_node) < 2147483647)", 1U, 1U);
       });

    // ---- check_program: a getter's value, measure and ensures (item 8) ----
    rc("getb_getter_applied_to_the_unfolded_pointer", "to something other than the link of the nested instance",
       [=](Kit& k)
       {
           const ListKit l {list_make(k, false)};
           Function* g {k.fn("again", k.i32, {{"n", l.SP}})};
           g->pure = true;
           k.req(g, pred_inst(k, l.nodes, k.F(g, 0)));
           g->pure_body = k.b.unfolding(pred_inst(k, l.nodes, k.F(g, 0)),
                                        k.b.apply(l.count, {k.F(g, 0)}, "nodes_count(n)", k.at()), "again(n)", k.at());
           k.done(g);
       });
    rc("getb_getter_applied_over_another_predicate", "to something other than the link of the nested instance",
       [=](Kit& k)
       {
           // stack_count applied to the link of `stack`'s ... a nodes getter's value that applies stack_count to `n->next`
           const ListKit l {list_make(k, false)};
           Function* g {k.fn("other", k.i32, {{"n", l.SP}})};
           g->pure = true;
           k.req(g, pred_inst(k, l.nodes, k.F(g, 0)));
           g->pure_body = k.b.unfolding(pred_inst(k, l.nodes, k.F(g, 0)),
                                        k.b.apply(l.scount, {k.leaf(k.F(g, 0), 1)}, "stack_count(n->next)", k.at()),
                                        "other(n)", k.at());
           k.done(g);
       });
    rc("getb_self_application_without_a_measure", "does not have exactly one measure",
       [=](Kit& k)
       {
           const ListKit l {list_make(k, false)};
           l.count->decreases_.clear();
       });
    rc("getb_measure_on_a_getter_that_applies_nothing", "which applies no getter of its own kind",
       [=](Kit& k)
       {
           const ListKit l {list_make(k, false)};
           k.dec(l.scount, pred_inst(k, l.stack, k.F(l.scount, 0)));
       });
    rc("getb_measure_not_the_unfolded_instance", "is not the instance",
       [=](Kit& k)
       {
           const ListKit l {list_make(k, false)};
           l.count->decreases_.clear();
           k.dec(l.count, k.F(l.count, 0));
       });
    rc("getb_self_application_over_a_non_recursive_predicate", "is not recursive",
       [=](Kit& k)
       {
           // a getter over `stack` that applies itself to `s->head`: the nested instance is a `nodes`, never the getter's own predicate
           const ListKit l {list_make(k, false)};
           Function* g {k.fn("loop", k.i32, {{"s", l.TP}})};
           g->pure = true;
           k.req(g, pred_inst(k, l.stack, k.F(g, 0)));
           g->pure_body =
               k.b.unfolding(pred_inst(k, l.stack, k.F(g, 0)),
                             k.b.apply(g, {k.leaf(k.F(g, 0), 0)}, "loop(s->head)", k.at()), "loop(s)", k.at());
           k.dec(g, pred_inst(k, l.stack, k.F(g, 0)));
           k.done(g);
       });
    rc("getb_ensures_reads_a_parameter", "that is not a comparison of the result and integer constants",
       [=](Kit& k)
       {
           const ListKit l {list_make(k, false)};
           k.ens(l.scount, k.le(k.R(l.scount),
                                k.cond(k.eq(k.F(l.scount, 0), k.nul(l.TP)), k.num(k.i32, "0"), k.num(k.i32, "1"))));
       });
    rc("getb_ensures_applies_a_getter", "that is not a comparison of the result and integer constants",
       [=](Kit& k)
       {
           const ListKit l {list_make(k, false)};
           k.ens(l.scount, k.le(k.R(l.scount),
                                k.b.apply(l.count, {k.leaf(k.F(l.scount, 0), 0)}, "nodes_count(s->head)", k.at())));
       });

    // ---- lowering: what the checker keeps from it (each program is refused by check_program; lowered raw) ----
    ru("getb_lower_clause_without_operand", "a value clause without an operand reached lowering",
       [=](Kit& k)
       {
           const ListKit l {list_make(k)};
           l.nodes->pbody.clauses[0U].rhs = nullptr;
           list_main(k);
       });
    ru("getb_lower_clause_operand_not_a_value", "a node that is no operand of a value clause reached lowering",
       [=](Kit& k)
       {
           const ListKit l {list_make(k)};
           l.nodes->pbody.clauses[0U].rhs = k.leaf(k.F(l.nodes, 0), 0);
           list_main(k);
       });
    ru("getb_lower_measure_without_an_argument", "a measure that is an instance without a predicate or an argument",
       [=](Kit& k)
       {
           const ListKit l {list_make(k)};
           l.count->decreases_.clear();
           k.dec(l.count, k.b.instance(nullptr, k.F(l.count, 0), "nodes(n)", k.at()));
           list_main(k);
       });
}

} // namespace
