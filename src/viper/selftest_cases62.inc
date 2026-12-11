// (included by selftest.cpp) M4.5f3 session 2, Part B (record 0074 items 4, 8 to 11): sequences over predicates.  Cases `seqb_*`; additions only.  Item 10's rows first (cases `seqb_pair_*`): two instances of ONE
// nullable user predicate in a loop's invariant have ONE assertion, `(a != b || a == null) && perm(P(b)) >= (a == b ? 2 * write : write)`, in place of the pair row and the later instance's held row, at the entry and the back edge, no fold; three instances, a call and a
// contract keep the strict rows.
namespace {

// `f(c, c2)` over the NULLABLE one-member `cell` (a user predicate, no link).  modes: 0 `requires cell(c) && cell(c2) && c != c2`, the loop (`d = c`, `e = c2`) holds `cell(d) && cell(e)` and counts: verifies;
// 1 `requires cell(c) && c != NULL`, `d = c`, `e = c`: the combined row fails at the entry (the one error: the first failing row of the path); 2 no parameters, `d = e = NULL`, one `fold cell(NULL)`: the pair
// condition holds (both null), the counted condition asks two units and one is held: the combined row fails at the entry; 6 as 3 and the body folds a third empty instance: at the back edge three units of `cell(NULL)` are held and the loop
// carries two (the leak row's bound `(d == e) ? 2 * write : write` fails); `where` is then the body's closing brace; 3 two folds of `cell(NULL)`: verifies (the retired false alarm of `pred_loop_pair_two_nulls.c`); 4 three instances
// `cell(d) && cell(e) && cell(g)`, the strict rows only, verifies; 5 a call of `g(c, c2)` whose contract holds both instances (`c != c2` required): the strict rows at the call and the return, verifies.
// `where` receives the position the failing rows stand at (the later instance's conjunct)
void seqb_pair_program(Kit& k, int mode, SrcLoc* where = nullptr)
{
    const CellKit c {cell_kit(k)};
    c.P->pbody.nullable = true;
    // the getter over a nullable predicate reads its leaf under the body's guard (as `nodes_count` is written: `n == NULL ? 0 : n->x`): `__wf` cannot frame a read through a pointer that may be null
    c.g->pure_body = k.b.unfolding(pred_inst(k, c.P, k.F(c.g, 0)),
                                   k.cond(k.eq(k.F(c.g, 0), k.nul(c.SP)), k.num(k.i32, "0"), k.leaf(k.F(c.g, 0), 0)),
                                   "cell_value(c)", k.at());
    const bool nulls {mode == 2 || mode == 3 || mode == 6};
    const bool alias {mode == 1};
    std::vector<Kit::P> params;
    if (!nulls)
    {
        params.push_back({"c", c.SP});
        if (!alias)
        {
            params.push_back({"c2", c.SP});
        }
        if (mode == 4)
        {
            params.push_back({"c3", c.SP});
        }
    }
    Function* g {nullptr};
    if (mode == 5)
    {
        g = k.fn("g", k.vd, {{"a", c.SP}, {"b", c.SP}});
        k.req(g,
              k.land(k.land(pred_inst(k, c.P, k.F(g, 0)), pred_inst(k, c.P, k.F(g, 1))), k.ne(k.F(g, 0), k.F(g, 1))));
        k.ens(g, k.land(pred_inst(k, c.P, k.F(g, 0)), pred_inst(k, c.P, k.F(g, 1))));
        g->body = k.blk({});
        k.done(g);
    }
    Function* f {k.fn("f", k.vd, params)};
    Var* i {k.local(f, "i", k.i32)};
    Var* d {k.local(f, "d", c.SP)};
    Var* e {k.local(f, "e", c.SP)};
    Var* h {mode == 4 ? k.local(f, "h", c.SP) : nullptr};
    if (nulls)
    {
        // no contract: the function owns the two empty instances it folds
    }
    else if (alias)
    {
        k.req(f, k.land(pred_inst(k, c.P, k.F(f, 0)), k.ne(k.F(f, 0), k.nul(c.SP))));
        k.ens(f, pred_inst(k, c.P, k.F(f, 0)));
    }
    else if (mode == 4)
    {
        k.req(f, k.land(k.land(k.land(pred_inst(k, c.P, k.F(f, 0)), pred_inst(k, c.P, k.F(f, 1))),
                               pred_inst(k, c.P, k.F(f, 2))),
                        k.land(k.land(k.ne(k.F(f, 0), k.F(f, 1)), k.ne(k.F(f, 1), k.F(f, 2))),
                               k.ne(k.F(f, 0), k.F(f, 2)))));
        k.ens(f,
              k.land(k.land(pred_inst(k, c.P, k.F(f, 0)), pred_inst(k, c.P, k.F(f, 1))), pred_inst(k, c.P, k.F(f, 2))));
    }
    else
    {
        k.req(f,
              k.land(k.land(pred_inst(k, c.P, k.F(f, 0)), pred_inst(k, c.P, k.F(f, 1))), k.ne(k.F(f, 0), k.F(f, 1))));
        k.ens(f, k.land(pred_inst(k, c.P, k.F(f, 0)), pred_inst(k, c.P, k.F(f, 1))));
    }
    const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
    const Expr* inst_d {pred_inst(k, c.P, k.pn(d))};
    const Expr* inst_e {pred_inst(k, c.P, k.pn(e))};
    const Expr* inst_h {h != nullptr ? pred_inst(k, c.P, k.pn(h)) : nullptr};
    const Expr* inv {
        k.land(inst_h != nullptr ? k.land(k.land(inst_d, inst_e), inst_h) : k.land(inst_d, inst_e), range)};
    std::vector<const Stmt*> body_stmts;
    if (mode == 6)
    {
        body_stmts.push_back(k.b.fold_stmt(pred_inst(k, c.P, k.pn(d)), k.at()));
    }
    body_stmts.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
    const Stmt* body_block {k.blkc(body_stmts)};
    if (where != nullptr)
    {
        *where = mode == 6 ? body_block->end_loc : inst_e->loc;
    }
    std::vector<const Stmt*> before;
    before.push_back(k.decl(i, k.num(k.i32, "0")));
    if (nulls)
    {
        before.push_back(k.decl(d, k.nul(c.SP)));
        before.push_back(k.decl(e, k.nul(c.SP)));
        before.push_back(k.b.fold_stmt(pred_inst(k, c.P, k.pn(d)), k.at()));
        if (mode == 3 || mode == 6)
        {
            before.push_back(k.b.fold_stmt(pred_inst(k, c.P, k.pn(e)), k.at()));
        }
    }
    else
    {
        before.push_back(k.decl(d, k.pn(f->param_var(0))));
        before.push_back(k.decl(e, alias ? k.pn(f->param_var(0)) : k.pn(f->param_var(1))));
        if (h != nullptr)
        {
            before.push_back(k.decl(h, k.pn(f->param_var(2))));
        }
        if (mode == 5)
        {
            before.push_back(k.es(k.call(g, {k.pn(f->param_var(0)), k.pn(f->param_var(1))})));
        }
    }
    before.push_back(
        k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(inv)}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, body_block));
    if (nulls)
    {
        before.push_back(k.b.unfold_stmt(pred_inst(k, c.P, k.pn(d)), k.at()));
        before.push_back(k.b.unfold_stmt(pred_inst(k, c.P, k.pn(e)), k.at()));
    }
    f->body = k.blk(before);
    k.done(f);
}

// The sequence getters of S60 (a) and (b) written as VIR: `struct node { int x; struct node *next; }`, `struct stack { struct node *head; }`, the predicates `nodes` (nullable, nests itself over `next`; with the
// value clause `cerastes_seq_len(node_values(n->next)) < INT_MAX` when `clause`) and `stack` (nests `nodes` over `head`), the getters `node_values` (over `nodes`: `n == NULL ? seq_empty :
// seq_of(n->x) ++ node_values(n->next)`, `decreases nodes(n)`) and `stack_values` (`unfolding stack(s) in node_values(s->head)`).  Both return `cerastes_seq(int)`; the implied `ensures sq_in` is the lowering's
struct SeqListKit
{
    StructType* S {nullptr};
    StructType* T {nullptr};
    Type SP;
    Type TP;
    Type seq;
    Function* nodes {nullptr};
    Function* stack {nullptr};
    Function* values {nullptr};
    Function* svalues {nullptr};
};

SeqListKit seqb_list_make(Kit& k, bool clause = false)
{
    SeqListKit r;
    r.S = link_struct(k, "node");
    r.SP = k.ptr(k.st(r.S));
    r.T = k.strukt("stack", {{"head", r.SP}});
    r.TP = k.ptr(k.st(r.T));
    r.seq = k.prog.seq_of(k.i32);
    r.nodes = pred_make(k, "nodes", r.SP);
    predbody_nullable(r.nodes);
    predbody_nest(r.nodes, r.nodes);
    r.stack = pred_make(k, "stack", r.TP);
    predbody_nest(r.stack, r.nodes, 0);
    Function* g {k.fn("node_values", r.seq, {{"n", r.SP}})};
    g->pure = true;
    k.req(g, pred_inst(k, r.nodes, k.F(g, 0)));
    k.dec(g, pred_inst(k, r.nodes, k.F(g, 0)));
    const Expr* rec {k.b.apply(g, {k.leaf(k.F(g, 0), 1)}, "node_values(n->next)", k.at())};
    const Expr* cons {k.b.seq_concat(k.b.seq_one(k.leaf(k.F(g, 0), 0), "cerastes_seq_of(int, n->x)", k.at()), rec,
                                     "cerastes_seq_concat(s, t)", k.at())};
    g->pure_body = k.b.unfolding(
        pred_inst(k, r.nodes, k.F(g, 0)),
        k.cond(k.eq(k.F(g, 0), k.nul(r.SP)), k.b.seq_empty(r.seq, "cerastes_seq_empty(int)", k.at()), cons),
        "node_values(n)", k.at());
    k.done(g);
    r.values = g;
    Function* sv {k.fn("stack_values", r.seq, {{"s", r.TP}})};
    sv->pure = true;
    k.req(sv, pred_inst(k, r.stack, k.F(sv, 0)));
    sv->pure_body =
        k.b.unfolding(pred_inst(k, r.stack, k.F(sv, 0)),
                      k.b.apply(g, {k.leaf(k.F(sv, 0), 0)}, "node_values(s->head)", k.at()), "stack_values(s)", k.at());
    k.done(sv);
    r.svalues = sv;
    if (clause)
    {
        PredicateBody::ValueClause vc;
        vc.op = BinaryOp::Lt;
        vc.lhs = k.b.seq_len(k.b.apply(g, {k.leaf(k.F(r.nodes, 0), 1)}, "node_values(n->next)", k.at()), k.u64,
                             "cerastes_seq_len(node_values(n->next))", k.at(), true);
        vc.rhs = k.num(k.u64, "2147483647");
        vc.loc = k.at();
        vc.text = "cerastes_seq_len(node_values(n->next)) < INT_MAX";
        r.nodes->pbody.clauses.push_back(vc);
    }
    return r;
}

void define_seqb_cases()
{
    // ---- item 8: entry values of a sequence-valued getter ----
    // `f(n)`: `requires nodes(n)`, `ensures nodes(n) && node_values(n) == cerastes_old_value(node_values(n))` (mode 0: the entry value as an operand of a sequence equality, fact (i) in `f__wf`); mode 1: the claim
    // `node_values(n) == cerastes_seq_empty` instead (fails at the return: `n` may hold elements); mode 2: the loop of item 8 (`d = n`, the invariant holds `nodes(d)` and `node_values(d) ==
    // cerastes_old_value(node_values(n))`, measure `3 - i`), mode 3 the same with an invariant that is false at the entry (`seq_len(node_values(d)) == 5`; fails at the entry)
    const auto old_program = [=](Kit& k, int mode, SrcLoc* where = nullptr)
    {
        const SeqListKit l {seqb_list_make(k)};
        list_main(k);
        Function* f {k.fn("f", k.vd, {{"n", l.SP}})};
        k.req(f, pred_inst(k, l.nodes, k.F(f, 0)));
        const auto app = [&](const Expr* arg)
        {
            return k.b.apply(l.values, {arg}, "node_values(n)", k.at());
        };
        const Expr* entry {k.b.old_value(app(k.F(f, 0)), "cerastes_old_value(node_values(n))", k.at())};
        const Expr* claim {
            mode == 1
                ? k.b.seq_eq(app(k.F(f, 0)), k.b.seq_empty(l.seq, "cerastes_seq_empty(int)", k.at()), "s == t", k.at())
                : k.b.seq_eq(app(k.F(f, 0)), entry, "s == t", k.at())};
        k.ens(f, k.land(pred_inst(k, l.nodes, k.F(f, 0)), claim));
        if (mode >= 2)
        {
            Var* i {k.local(f, "i", k.i32)};
            Var* d {k.local(f, "d", l.SP)};
            const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
            const Expr* same {k.b.seq_eq(app(k.pn(d)),
                                         k.b.old_value(app(k.F(f, 0)), "cerastes_old_value(node_values(n))", k.at()),
                                         "s == t", k.at())};
            // mode 3 adds the conjunct that nothing establishes beside the entry-value one, so that the `ensures` still follows from the invariant and the entry is the one error
            const Expr* kept {mode == 2 ? same
                                        : k.land(same, k.eq(seq_a3_len(k, app(k.pn(d)), true), k.num(k.u64, "5")))};
            const Expr* inv {k.land(k.land(pred_inst(k, l.nodes, k.pn(d)), range), kept)};
            const Clause inv_clause {k.cl(inv)};
            if (where != nullptr)
            {
                *where = inv_clause.loc;
            }
            f->body =
                k.blk({k.decl(i, k.num(k.i32, "0")), k.decl(d, k.pn(f->param_var(0))),
                       k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {inv_clause}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                             k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
        }
        else
        {
            f->body = k.blk({});
        }
        k.done(f);
        if (where != nullptr && mode < 2)
        {
            *where = f->end_loc;
        }
    };
    lc("seqb_old_value_ensures",
       "`ensures nodes(n) && node_values(n) == cerastes_old_value(node_values(n))`: the entry value is a `Seq[Int]` ghost function of the `__wf` method with fact (i) `sq_in(<ghost>, lo, hi)`, an `old(...)` of the application in the `ensures`",
       [=](Kit& k)
       {
           old_program(k, 0);
           pb_has(k, "requires sq_in(hva_pg_node_values__2__pg_node_values__2_pre(", 1U, 8U);
       });
    lc("seqb_old_value_ensures_wrong_claim_fails",
       "the claim `node_values(n) == cerastes_seq_empty` in the `ensures`: the list may have elements, the postcondition fails at the return",
       [=](Kit& k)
       {
           SrcLoc at;
           old_program(k, 1, &at);
           k.fail("postcondition", at);
       });
    lc("seqb_old_value_loop_invariant",
       "a loop over `d = n` whose invariant holds `nodes(d)` and `node_values(d) == cerastes_old_value(node_values(n))`: the entry value as `old(...)` in a loop invariant (S60 (e)), an operand of a sequence equality",
       [=](Kit& k)
       {
           old_program(k, 2);
           pb_has(k, "old(", 2U, 24U);
       });
    lc("seqb_loop_invariant_false_at_entry_fails",
       "the same loop with the invariant conjunct `seq_len(node_values(d)) == 5` added beside the entry-value one, which nothing establishes: it fails at the loop's entry, the one error (the `ensures` still follows from the entry-value conjunct)",
       [=](Kit& k)
       {
           SrcLoc at;
           old_program(k, 3, &at);
           k.fail_only("invariant-entry", at, 1U, 0U);
       });

    // ---- item 9: `cerastes_seq_len(g(p))` as a measure ----
    // `nodes_walk(n)`: `requires nodes(n)`, `ensures nodes(n) && node_values(n) == cerastes_old_value(node_values(n))`, `decreases cerastes_seq_len(node_values(n))`, the recursion after the `unfold` (mode 0).  Mode 1:
    // the call passes `n` itself (a measure that does not descend): the termination row fails at the call
    const auto walk_program = [=](Kit& k, int mode, SrcLoc* where = nullptr)
    {
        const SeqListKit l {seqb_list_make(k)};
        list_main(k);
        Function* w {k.fn("nodes_walk", k.vd, {{"n", l.SP}})};
        const auto app = [&](const Expr* arg)
        {
            return k.b.apply(l.values, {arg}, "node_values(n)", k.at());
        };
        k.req(w, pred_inst(k, l.nodes, k.F(w, 0)));
        k.ens(w, k.land(pred_inst(k, l.nodes, k.F(w, 0)),
                        k.b.seq_eq(app(k.F(w, 0)),
                                   k.b.old_value(app(k.F(w, 0)), "cerastes_old_value(node_values(n))", k.at()),
                                   "s == t", k.at())));
        k.dec(w, seq_a3_len(k, app(k.F(w, 0)), true));
        const Var* n {w->param_var(0)};
        Var* next {k.local(w, "next", l.SP)};
        const Expr* call {k.call(w, {mode == 1 ? k.pn(n) : k.pn(next)})};
        // mode 1 refolds `n` before the call (the callee needs `nodes(n)`, so that the permission row holds and the termination row is the one that fails) and unfolds it again after, for the closing `fold`
        std::vector<const Stmt*> then_part {k.decl(next, k.leaf(k.pn(n), 1))};
        if (mode == 1)
        {
            then_part.push_back(k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at()));
        }
        then_part.push_back(k.es(call));
        if (mode == 1)
        {
            then_part.push_back(k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at()));
        }
        w->body = k.blk({k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at()),
                         k.iff(k.ne(k.pn(n), k.nul(l.SP)), k.blk(then_part)),
                         k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at())});
        k.done(w);
        if (where != nullptr)
        {
            *where = call->loc;
        }
    };
    lc("seqb_len_measure_function",
       "a recursive function measured by `cerastes_seq_len(node_values(n))` over its `requires` instance: `decreases sq_len((G ? pg_node_values(n) : sq_empty()))` on the method, the recursive call after the `unfold`, the termination row at the call",
       [=](Kit& k)
       {
           walk_program(k, 0);
           pb_has(k, "decreases sq_len(", 1U, 1U);
       });
    lc("seqb_len_measure_function_not_descending_fails",
       "the recursive call passes `n` itself: the measure does not descend, the termination row fails at the call",
       [=](Kit& k)
       {
           SrcLoc at;
           walk_program(k, 1, &at);
           k.fail("termination", at);
       });

    // a loop measured by `cerastes_seq_len(node_values(m))` over the instance its invariant holds: `nodes_dispose(n)` frees the list node by node (mode 0); mode 1 frees nothing and keeps the pointer (the measure
    // does not descend: the termination row fails at the loop's measure)
    const auto dispose_program = [=](Kit& k, int mode, SrcLoc* where = nullptr)
    {
        const SeqListKit l {seqb_list_make(k)};
        Function* fn {heap_free_view(k, k.st(l.S))};
        list_main(k);
        Function* d {k.fn("nodes_dispose", k.vd, {{"n", l.SP}})};
        k.req(d, pred_inst(k, l.nodes, k.F(d, 0)));
        Var* m {k.local(d, "m", l.SP)};
        Var* next {k.local(d, "next", l.SP)};
        const Clause measure {k.cl(seq_a3_len(k, k.b.apply(l.values, {k.pn(m)}, "node_values(m)", k.at()), true))};
        if (where != nullptr)
        {
            *where = measure.loc;
        }
        std::vector<const Stmt*> body {k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(m)), k.at()),
                                       k.decl(next, k.leaf(k.pn(m), 1))};
        if (mode == 0)
        {
            body.push_back(k.es(k.call(fn, {k.pn(m)})));
            body.push_back(k.asg(m, k.pn(next)));
        }
        else
        {
            body.push_back(k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(m)), k.at()));
        }
        d->body =
            k.blk({k.decl(m, k.pn(d->param_var(0))),
                   k.whl(k.ne(k.pn(m), k.nul(l.SP)), {k.cl(pred_inst(k, l.nodes, k.pn(m)))}, {measure}, k.blk(body)),
                   k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(m)), k.at())});
        k.done(d);
    };
    lc("seqb_len_measure_loop",
       "a loop that frees a list node by node, measured by `cerastes_seq_len(node_values(m))` over the instance its invariant holds: `decreases sq_len(<guarded application>)` on the loop",
       [=](Kit& k)
       {
           dispose_program(k, 0);
           pb_has(k, "decreases sq_len((v_m__", 1U, 1U);
       });
    lc("seqb_len_measure_loop_not_descending_fails",
       "the loop unfolds, reads the link and folds the node back without moving on: the measure does not descend, the termination row fails",
       [=](Kit& k)
       {
           SrcLoc at;
           dispose_program(k, 1, &at);
           k.fail("termination", at);
       });

    // ---- item 3: the value clause `cerastes_seq_len(node_values(n->next)) < INT_MAX` (and `==`, `!=` of sequences) ----
    lc("seqb_value_clause_alone",
       "the predicate `nodes` with the value clause `cerastes_seq_len(node_values(n->next)) < INT_MAX` and the getters: the clause is the predicate's last conjunct over the link leaf (`sq_len(pg_node_values(..)) < 2147483647`), assumed in the getter's `__wf` method under the body's guard",
       [=](Kit& k)
       {
           seqb_list_make(k, true);
           list_main(k);
           pb_has(k, " && (sq_len(pg_node_values__2(loc(member(p, 1), 0).v_ptr_struct_0_node)) < 2147483647)", 1U, 1U);
           pb_has(
               k,
               "requires (p_n__0 != null) ==> (sq_len(hva_pg_node_values__2__pg_node_values__2_pre(hv_0_m1_pre)) < 2147483647)",
               1U, 1U);
       });
    // `push(s, v)`: `requires stack(s) && cerastes_seq_len(stack_values(s)) < INT_MAX`, `ensures stack(s) && stack_values(s) == cerastes_seq_concat(cerastes_seq_of(int, v), cerastes_old_value(stack_values(s)))`;
    // mode 0 verifies, mode 1 has no length bound in its `requires`: the `fold nodes(n)` row of the clause fails (category `fold`)
    const auto push_program = [=](Kit& k, int mode, SrcLoc* where = nullptr)
    {
        const SeqListKit l {seqb_list_make(k, true)};
        Function* mn {heap_alloc_view(k, "malloc", k.st(l.S), false)};
        Function* ab {k.abort_fn()};
        list_main(k);
        Function* push {k.fn("push", k.vd, {{"s", l.TP}, {"v", k.i32}})};
        const auto values = [&](const Expr* arg)
        {
            return k.b.apply(l.svalues, {arg}, "stack_values(s)", k.at());
        };
        const Expr* bound {k.lt(seq_a3_len(k, values(k.F(push, 0)), true), k.num(k.u64, "2147483647"))};
        k.req(push,
              mode == 1 ? pred_inst(k, l.stack, k.F(push, 0)) : k.land(pred_inst(k, l.stack, k.F(push, 0)), bound));
        const Expr* old {k.b.old_value(values(k.F(push, 0)), "cerastes_old_value(stack_values(s))", k.at())};
        const Expr* cons {k.b.seq_concat(k.b.seq_one(k.F(push, 1), "cerastes_seq_of(int, v)", k.at()), old,
                                         "cerastes_seq_concat(s, t)", k.at())};
        k.ens(push,
              k.land(pred_inst(k, l.stack, k.F(push, 0)), k.b.seq_eq(values(k.F(push, 0)), cons, "s == t", k.at())));
        const Var* s {push->param_var(0)};
        Var* n {k.local(push, "n", l.SP)};
        const Stmt* fnode {k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at())};
        push->body =
            k.blk({k.b.unfold_stmt(pred_inst(k, l.stack, k.pn(s)), k.at()), k.decl(n, k.call(mn, {})),
                   k.iff(k.eq(k.pn(n), k.nul(l.SP)), k.blk({k.es(k.call(ab, {}))})),
                   k.lstore(k.pn(n), 1, k.leaf(k.pn(s), 0)), k.lstore(k.pn(n), 0, k.pv(push, 1)),
                   k.lstore(k.pn(s), 0, k.pn(n)), fnode, k.b.fold_stmt(pred_inst(k, l.stack, k.pn(s)), k.at())});
        k.done(push);
        if (where != nullptr)
        {
            *where = fnode->loc;
        }
    };
    lc("seqb_push",
       "VeriFast's stack_push over the sequence getters: the `fold nodes(n)` row of the length clause holds from `cerastes_seq_len(stack_values(s)) < INT_MAX`, the `ensures` is a sequence equality with an entry value and `_concat`",
       [=](Kit& k)
       {
           push_program(k, 0);
       });
    lc("seqb_push_no_length_bound_fails",
       "the same without the length bound in the `requires`: the `fold nodes(n)` row of the value clause fails (category `fold`)",
       [=](Kit& k)
       {
           SrcLoc at;
           push_program(k, 1, &at);
           k.fail("fold", at);
       });
    // a clause that compares two sequences: `node_values(n->next) != cerastes_seq_empty` (the list after this node is not empty) in a predicate over a node
    lc("seqb_value_clause_sequence_comparison",
       "the clause `node_values(n->next) != cerastes_seq_empty`: a comparison of two sequences, `pg_node_values(..) != sq_empty()` in the predicate",
       [=](Kit& k)
       {
           const SeqListKit l {seqb_list_make(k, false)};
           PredicateBody::ValueClause vc;
           vc.op = BinaryOp::Ne;
           vc.lhs = k.b.apply(l.values, {k.leaf(k.F(l.nodes, 0), 1)}, "node_values(n->next)", k.at());
           vc.rhs = k.b.seq_empty(l.seq, "cerastes_seq_empty(int)", k.at());
           vc.loc = k.at();
           vc.text = "node_values(n->next) != cerastes_seq_empty(int)";
           l.nodes->pbody.clauses.push_back(vc);
           list_main(k);
           pb_has(k, " && (pg_node_values__2(loc(member(p, 1), 0).v_ptr_struct_0_node) != sq_empty())", 1U, 1U);
       });

    // ---- check_program's rules for Part B (positive identification: each form of items 3, 8 and 9 and nothing else) ----
    const auto bad_seq_clause =
        [=](Kit& k, const std::function<void(Kit&, const SeqListKit&, PredicateBody::ValueClause&)>& edit)
    {
        const SeqListKit l {seqb_list_make(k, false)};
        PredicateBody::ValueClause vc;
        vc.op = BinaryOp::Lt;
        vc.loc = k.at();
        edit(k, l, vc);
        l.nodes->pbody.clauses.push_back(vc);
        list_main(k);
    };
    const auto link_app = [](Kit& k, const SeqListKit& l)
    {
        return k.b.apply(l.values, {k.leaf(k.F(l.nodes, 0), 1)}, "node_values(n->next)", k.at());
    };
    rc("seqb_rej_clause_length_not_exact", "has a length that is not the exact length",
       [=](Kit& k)
       {
           bad_seq_clause(k,
                          [&](Kit& kk, const SeqListKit& l, PredicateBody::ValueClause& vc)
                          {
                              vc.lhs = seq_a3_len(kk, link_app(kk, l), false);
                              vc.rhs = kk.num(kk.u64, "2147483647");
                          });
       });
    rc("seqb_rej_clause_length_of_a_cat", "has a length that is not the exact length",
       [=](Kit& k)
       {
           bad_seq_clause(k,
                          [&](Kit& kk, const SeqListKit& l, PredicateBody::ValueClause& vc)
                          {
                              vc.lhs = seq_a3_len(
                                  kk, kk.b.seq_concat(link_app(kk, l), link_app(kk, l), "s ++ t", kk.at()), true);
                              vc.rhs = kk.num(kk.u64, "2147483647");
                          });
       });
    rc("seqb_rej_clause_take_operand", "has an operand that is not an integer constant or an application of a getter",
       [=](Kit& k)
       {
           bad_seq_clause(k,
                          [&](Kit& kk, const SeqListKit& l, PredicateBody::ValueClause& vc)
                          {
                              vc.op = BinaryOp::Eq;
                              vc.lhs = kk.b.seq_take(link_app(kk, l), kk.num(kk.i32, "0"), "cerastes_seq_take(s, 0)",
                                                     kk.at());
                              vc.rhs = link_app(kk, l);
                          });
       });
    rc("seqb_rej_clause_order_of_sequences", "or with an operator other than `==` and `!=`",
       [=](Kit& k)
       {
           bad_seq_clause(k,
                          [&](Kit& kk, const SeqListKit& l, PredicateBody::ValueClause& vc)
                          {
                              vc.lhs = link_app(kk, l);
                              vc.rhs = kk.b.seq_empty(l.seq, "cerastes_seq_empty(int)", kk.at());
                          });
       });
    rc("seqb_rej_clause_two_empty_sequences", "applies no getter",
       [=](Kit& k)
       {
           bad_seq_clause(k,
                          [&](Kit& kk, const SeqListKit& l, PredicateBody::ValueClause& vc)
                          {
                              vc.op = BinaryOp::Eq;
                              vc.lhs = kk.b.seq_empty(l.seq, "cerastes_seq_empty(int)", kk.at());
                              vc.rhs = kk.b.seq_empty(l.seq, "cerastes_seq_empty(int)", kk.at());
                          });
       });
    rc("seqb_rej_clause_sequence_against_integer", "compares operands that are not integers of one type",
       [=](Kit& k)
       {
           bad_seq_clause(k,
                          [&](Kit& kk, const SeqListKit& l, PredicateBody::ValueClause& vc)
                          {
                              vc.op = BinaryOp::Eq;
                              vc.lhs = link_app(kk, l);
                              vc.rhs = kk.num(kk.i32, "0");
                          });
       });
    // the measure `cerastes_seq_len(g(n))`: not exact (it gets a row: no component), or over an instance the function does not hold
    const auto bad_measure = [=](Kit& k, bool exact, bool holds)
    {
        const SeqListKit l {seqb_list_make(k)};
        list_main(k);
        Function* w {k.fn("nodes_walk", k.vd, {{"n", l.SP}})};
        if (holds)
        {
            k.req(w, pred_inst(k, l.nodes, k.F(w, 0)));
            k.ens(w, pred_inst(k, l.nodes, k.F(w, 0)));
        }
        k.dec(w, seq_a3_len(k, k.b.apply(l.values, {k.F(w, 0)}, "node_values(n)", k.at()), exact));
        w->body = k.blk({});
        k.done(w);
    };
    rc("seqb_rej_measure_length_not_exact", "an application of a `pure` function outside a `check`",
       [=](Kit& k)
       {
           bad_measure(k, false, true);
       });
    rc("seqb_rej_measure_length_of_an_unheld_instance", "an application of a `pure` function outside a `check`",
       [=](Kit& k)
       {
           bad_measure(k, true, false);
       });
    rc("seqb_rej_old_value_of_a_sequence_in_a_requires", "`cerastes_old_value` outside the `ensures`",
       [=](Kit& k)
       {
           const SeqListKit l {seqb_list_make(k)};
           list_main(k);
           Function* f {k.fn("f", k.vd, {{"n", l.SP}})};
           k.req(f, k.land(pred_inst(k, l.nodes, k.F(f, 0)),
                           k.b.seq_eq(k.b.old_value(k.b.apply(l.values, {k.F(f, 0)}, "node_values(n)", k.at()),
                                                    "cerastes_old_value(node_values(n))", k.at()),
                                      k.b.seq_empty(l.seq, "cerastes_seq_empty(int)", k.at()), "s == t", k.at())));
           f->body = k.blk({});
           k.done(f);
       });
    rc("seqb_rej_unfolding_of_a_sequence_beside_no_instance", "an `unfolding` that is not the whole value of a getter",
       [=](Kit& k)
       {
           const SeqListKit l {seqb_list_make(k)};
           list_main(k);
           Function* g {k.fn("not_a_getter", l.seq, {{"n", l.SP}})};
           g->pure = true;
           g->pure_body =
               k.b.unfolding(pred_inst(k, l.nodes, k.F(g, 0)), k.b.seq_empty(l.seq, "cerastes_seq_empty(int)", k.at()),
                             "not_a_getter(n)", k.at());
           k.done(g);
       });
    rc("seqb_rej_getter_takes_a_sequence", "that is no getter may take",
       [=](Kit& k)
       {
           const SeqListKit l {seqb_list_make(k)};
           list_main(k);
           Function* g {k.fn("with_seq", l.seq, {{"n", l.SP}, {"s", l.seq}})};
           g->pure = true;
           k.req(g, pred_inst(k, l.nodes, k.F(g, 0)));
           g->pure_body = k.b.unfolding(pred_inst(k, l.nodes, k.F(g, 0)), k.F(g, 1), "with_seq(n, s)", k.at());
           k.done(g);
       });

    // ---- the whole of VeriFast's reverse.c `stack_reverse` (S60 (a) and (c)): items 8, 9 and 10 together ----
    // `seq_reverse(s)` (a `pure` function over a sequence, measure its length), the getters, `stack_reverse(s)` with the loop `nodes(n) && nodes(m) && seq_reverse(old(stack_values(s))) ==
    // cat(seq_reverse(node_values(n)), node_values(m))` measured by `seq_len(node_values(n))`.  Mode 1 swaps the invariant's operands of `cat` (it holds at the entry, `m` being empty, and fails at the back edge)
    const auto reverse_program = [=](Kit& k, int mode, SrcLoc* where = nullptr)
    {
        const SeqListKit l {seqb_list_make(k)};
        list_main(k);
        Function* rev {k.fn("seq_reverse", l.seq, {{"s", l.seq}})};
        rev->pure = true;
        k.dec(rev, seq_a3_len(k, k.F(rev, 0), true));
        const Expr* rest {k.b.seq_drop(k.F(rev, 0), k.num(k.i32, "1"), "cerastes_seq_drop(s, 1)", k.at())};
        const Expr* self {k.b.apply(rev, {rest}, "seq_reverse(cerastes_seq_drop(s, 1))", k.at())};
        const Expr* head {k.b.seq_one(k.b.seq_at(k.F(rev, 0), k.num(k.i32, "0"), "cerastes_seq_at(s, 0)", k.at()),
                                      "cerastes_seq_of(int, cerastes_seq_at(s, 0))", k.at())};
        rev->pure_body = k.cond(seq_a3_len_is(k, k.F(rev, 0), "0"), k.F(rev, 0),
                                k.b.seq_concat(self, head, "cerastes_seq_concat(s, t)", k.at()));
        k.done(rev);
        Function* f {k.fn("stack_reverse", k.vd, {{"s", l.TP}})};
        const auto values = [&](const Expr* arg)
        {
            return k.b.apply(l.svalues, {arg}, "stack_values(s)", k.at());
        };
        const auto reversed_old = [&]()
        {
            return k.b.apply(rev, {k.b.old_value(values(k.F(f, 0)), "cerastes_old_value(stack_values(s))", k.at())},
                             "seq_reverse(cerastes_old_value(stack_values(s)))", k.at());
        };
        k.req(f, pred_inst(k, l.stack, k.F(f, 0)));
        k.ens(f, k.land(pred_inst(k, l.stack, k.F(f, 0)),
                        k.b.seq_eq(
                            values(k.F(f, 0)),
                            k.b.apply(rev,
                                      {k.b.old_value(values(k.F(f, 0)), "cerastes_old_value(stack_values(s))", k.at())},
                                      "seq_reverse(cerastes_old_value(stack_values(s)))", k.at()),
                            "s == t", k.at())));
        const Var* s {f->param_var(0)};
        Var* n {k.local(f, "n", l.SP)};
        Var* m {k.local(f, "m", l.SP)};
        Var* next {k.local(f, "next", l.SP)};
        const auto nv = [&](const Var* v)
        {
            return k.b.apply(l.values, {k.pn(v)}, "node_values(n)", k.at());
        };
        const Expr* lhs {reversed_old()};
        const Expr* sum {mode == 1
                             ? k.b.seq_concat(nv(m), k.b.apply(rev, {nv(n)}, "seq_reverse(node_values(n))", k.at()),
                                              "cerastes_seq_concat(s, t)", k.at())
                             : k.b.seq_concat(k.b.apply(rev, {nv(n)}, "seq_reverse(node_values(n))", k.at()), nv(m),
                                              "cerastes_seq_concat(s, t)", k.at())};
        const Clause inv {k.cl(k.land(k.land(pred_inst(k, l.nodes, k.pn(n)), pred_inst(k, l.nodes, k.pn(m))),
                                      k.b.seq_eq(lhs, sum, "s == t", k.at())))};
        if (where != nullptr)
        {
            *where = inv.loc;
        }
        const Clause measure {k.cl(seq_a3_len(k, nv(n), true))};
        const Stmt* loop {
            k.whl(k.ne(k.pn(n), k.nul(l.SP)), {inv}, {measure},
                  k.blk({k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at()), k.decl(next, k.leaf(k.pn(n), 1)),
                         k.lstore(k.pn(n), 1, k.pn(m)), k.asg(m, k.pn(n)), k.asg(n, k.pn(next)),
                         k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(m)), k.at())}))};
        f->body = k.blk({k.b.unfold_stmt(pred_inst(k, l.stack, k.pn(s)), k.at()), k.decl(n, k.leaf(k.pn(s), 0)),
                         k.decl(m, k.nul(l.SP)), k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(m)), k.at()), loop,
                         k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at()), k.lstore(k.pn(s), 0, k.pn(m)),
                         k.b.fold_stmt(pred_inst(k, l.stack, k.pn(s)), k.at())});
        k.done(f);
    };
    lc("seqb_stack_reverse",
       "VeriFast's reverse.c `stack_reverse` whole: a `pure` function over sequences, two instances of one nullable predicate in the loop's invariant (item 10's rows, the user's `fold nodes(m)` with `m` null, no fold inserted), `seq_reverse(cerastes_old_value(stack_values(s)))` (an entry value as an argument of an application), the measure `cerastes_seq_len(node_values(n))` (S60 (a), (c))",
       [=](Kit& k)
       {
           reverse_program(k, 0);
           pb_has(k, ") ? (2 * write) : write)", 4U, 4U);
           pb_has(k, "decreases sq_len(", 2U, 2U);
       });
    lc("seqb_stack_reverse_swapped_invariant_fails",
       "the invariant's operands of `cerastes_seq_concat` swapped: it holds at the entry (`m` is empty, so the order of the operands does not matter) and fails at the back edge, `invariant-preserved`",
       [=](Kit& k)
       {
           SrcLoc at;
           reverse_program(k, 1, &at);
           k.fail("invariant-preserved", at);
       });

    // ---- item 8: a sequence-valued getter (record 0074 item 8; item 4's implied `ensures`) ----
    lc("seqb_getters_alone",
       "node_values (recursion on the nested instance under the body's guard, `decreases nodes(n)`) and stack_values (one application on the nested instance): the Viper functions of type Seq[Int], their implied `ensures sq_in(result, lo, hi)`, their `__wf` methods",
       [=](Kit& k)
       {
           seqb_list_make(k);
           list_main(k);
       });

    // ---- item 10: two instances of one nullable user predicate in a loop invariant ----
    lc("seqb_pair_two_instances",
       "a loop that holds two instances of one nullable user predicate over two pointers the function knows to differ: the one assertion `(d != e || d == null) && perm(cell(e)) >= (d == e ? 2 * write : write)` at the entry and the back edge, and the back edge's leak rows `perm(cell(x)) <= (d == e ? 2 * write : write)` for `d` and `e` (the held-row's shape four times in all), the strict `d != e` row is gone, no fold: verifies",
       [=](Kit& k)
       {
           seqb_pair_program(k, 0);
           pb_has(k, ") ? (2 * write) : write)", 4U, 4U);
       });
    lc("seqb_pair_alias_fails_at_the_pair_row",
       "`d` and `e` are one non-null pointer and one instance is held: the combined row fails at the entry (both of its conjuncts do; Silicon reports one error at its line), the first failing row of the path and the only report (the combined row and the liveness row stand at the later conjunct: two checks in the map)",
       [=](Kit& k)
       {
           SrcLoc at;
           seqb_pair_program(k, 1, &at);
           // corrected after the first run (question 160): both conjuncts of the combined row fail here (the two are equal and not null; one instance is held), but Silicon reports ONE raw error at the one
           // line (the first failed conjunct; run 3, b3), so one expectation, not two
           k.fail_only("permission", at, 2U, 0U);
       });
    lc("seqb_pair_two_nulls_one_held_fails_at_the_counted_row",
       "`d` and `e` are both null and ONE empty instance is folded: the pair condition holds (`d == null`), the counted condition asks two units, one is held: the combined row fails at the entry, as the only report",
       [=](Kit& k)
       {
           SrcLoc at;
           seqb_pair_program(k, 2, &at);
           k.fail_only("permission", at, 2U, 0U);
       });
    lc("seqb_pair_two_nulls_verifies",
       "`d` and `e` are both null and two empty instances are folded: the combined row holds (both conditions): verifies (the retired false alarm of the strict row)",
       [=](Kit& k)
       {
           seqb_pair_program(k, 3);
       });
    lc("seqb_pair_two_nulls_back_edge_leak_rows",
       "the same program: the back edge's leak rows of the counted pair are `perm(cell(d)) <= ((d == e) ? (2 * write) : write)` and the same for `e` (record 0074 item 10, amended: two null instances are carried, so two units are legal there); the two folds at the entry and the held rows of the entry and the back edge keep their text",
       [=](Kit& k)
       {
           seqb_pair_program(k, 3);
           pb_has(k, "perm(P_cell__0(v_d__1)) <= ((v_d__1 == v_e__2) ? (2 * write) : write)", 1U, 1U);
           pb_has(k, "perm(P_cell__0(v_e__2)) <= ((v_d__1 == v_e__2) ? (2 * write) : write)", 1U, 1U);
           pb_has(k, "<= write", 0U, 0U);
           // one assertion at the entry and the back edge, the pair row no longer a row of its own
           pb_has(
               k,
               "assert ((v_d__1 != v_e__2) || (v_d__1 == null)) && (perm(P_cell__0(v_e__2)) >= ((v_d__1 == v_e__2) ? (2 * write) : write))",
               2U, 2U);
           pb_has(k, "assert (v_d__1 != v_e__2) || (v_d__1 == null)\n", 0U, 0U);
           pb_has(k, "assert v_d__1 != v_e__2\n", 0U, 0U);
       });
    lc("seqb_pair_two_nulls_third_instance_carried_leaks",
       "the twin: the body folds a third empty instance of `cell(NULL)` that the invariant does not carry: at the back edge three units are held, the bound `(d == e) ? 2 * write : write` of the leak row fails (a leak, `more `cell``), and nothing else fails",
       [=](Kit& k)
       {
           SrcLoc at;
           seqb_pair_program(k, 6, &at);
           k.fail_only("leak", at, 2U, 0U, "more `cell`");
       });
    lc("seqb_pair_three_instances_keep_the_strict_rows",
       "three instances of one nullable user predicate in one invariant (the function knows the three pointers differ): the strict row `a != b` for each pair, no counted row (record 0074 item 10: M8)",
       [=](Kit& k)
       {
           seqb_pair_program(k, 4);
           pb_has(k, "2 * write", 0U, 0U);
       });
    lc("seqb_pair_call_and_contract_keep_the_strict_rows",
       "a call of a function whose contract holds two instances of one nullable user predicate (the strict rows at the call and the return), then the loop of item 10: the counted rows stand in the loop only (four times: the held rows of the entry and the back edge and the two leak rows of the back edge)",
       [=](Kit& k)
       {
           seqb_pair_program(k, 5);
           pb_has(k, "2 * write", 4U, 4U);
       });
}

} // namespace
