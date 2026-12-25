// (included by selftest.cpp) M4.7 session 4, 722 (b) (record 0076 item 9, question 722 (b)): a user predicate over a structure with a pointer-to-function member.  The member's cell stands in the block
// atom with no range; the member clause `p->m != NULL` (`PredicateBody::member_clauses`) is a conjunct of the Viper predicate, owed at a `fold` by a row of category `fold` and given by an `unfold`.
// The programs are `fnptr_pred_*`; the refusals `fnptr_pred_rej_*` are check_program's.  `fnptr_node_*` (record 0076 item 9, question 743 (d)): a NODE predicate over a cell of a pointer to a function, the
// node's own or its `owning` payload's: cerastes writes it, so it holds the cell and its flag and states nothing about the value.
namespace {

// `p->m != NULL` over the member `member` (name `name`) of the predicate `P`'s structure
void sel_member_clause(Kit& k, Function* P, int member, const std::string& name)
{
    PredicateBody::MemberClause c;
    c.member = member;
    c.member_name = name;
    c.loc = k.at();
    c.null_text = "NULL";
    P->pbody.member_clauses.push_back(c);
}

// `struct two { K cb; K cb2; int n; }` over the contract type of `sel_cell`, the implementer `inc` converted in `reg`, and the allocator and `free`
struct SelPred
{
    SelCell c;
    StructType* S {nullptr};
    Type SP;
    Function* P {nullptr};
    Function* ma {nullptr};
    Function* ca {nullptr};
    Function* fr {nullptr};
};

SelPred sel_pred(Kit& k, bool two, bool nullable, bool clause = true, bool clause2 = true, bool zeroed = false)
{
    SelPred r;
    r.c = sel_cell(k);
    sel_reg(k, r.c.t, r.c.inc);
    r.S = two ? k.strukt("two", {{"cb", FnSel::ptr(r.c.t)}, {"cb2", FnSel::ptr(r.c.t)}, {"n", k.i32}}) : r.c.box;
    r.SP = k.ptr(k.st(r.S));
    r.P = pred_make(k, "box", r.SP);
    if (nullable)
    {
        predbody_nullable(r.P);
    }
    if (clause)
    {
        sel_member_clause(k, r.P, 0, "cb");
    }
    if (two && clause2)
    {
        sel_member_clause(k, r.P, 1, "cb2");
    }
    if (zeroed)
    {
        r.ca = heap_alloc_view(k, "calloc", k.st(r.S), true);
    }
    else
    {
        r.ma = heap_alloc_view(k, "malloc", k.st(r.S), false);
    }
    r.fr = heap_free_view(k, k.st(r.S));
    return r;
}

// Modes of the programs over `box`:
enum class SelPredMode
{
    Good,    // verifies
    Vacuity, // `check false` after the `unfold` in `run` and at the end of `make`: each fails (the predicate is satisfiable and no row is vacuous)
    VacuityEnd, // `check false` at the end of `run` (after the `fold`; a separate program, since nothing after a failed `check false` is reported)
    NoClause,   // no member clause: the call after the `unfold` needs the test nobody made (null-dereference)
    NullStored, // `p->cb = NULL` between the `unfold` and the `fold`: the clause's row at that `fold`
    Zeroed,     // `calloc` then `fold`: the row of the clause
    Unwritten   // `malloc`, `cb` never written, then `fold`
};

// `void run(struct box *p) requires box(p) ensures box(p) { unfold box(p); [if (p != NULL)] p->cb(1); [p->cb = NULL;] fold box(p); }` and `void make() { [fold box(NULL); run(NULL); unfold box(NULL);] p = malloc;
// if (p != NULL) { p->cb = inc; p->n = 1; fold box(p); run(p); unfold box(p); free(p); } }`
void sel_pred_program(Kit& k, SelPredMode mode, bool two, bool nullable)
{
    const SelPred s {sel_pred(k, two, nullable, mode != SelPredMode::NoClause, mode != SelPredMode::NoClause,
                              mode == SelPredMode::Zeroed)};
    const int members {two ? 2 : 1};
    Function* run {k.fn("run", k.vd, {{"p", s.SP}})};
    k.req(run, pred_inst(k, s.P, k.F(run, 0)));
    k.ens(run, pred_inst(k, s.P, k.F(run, 0)));
    const Var* p {run->param_var(0)};
    std::vector<const Stmt*> calls;
    std::vector<const Expr*> call_exprs;
    for (int m {0}; m < members; ++m)
    {
        if (mode == SelPredMode::NullStored)
        {
            // (the stored null is the second member's when there are two: one row at the `fold`, for that member)
            if (m == members - 1)
            {
                calls.push_back(k.lstore(k.pn(p), m, k.b.fn_null(s.c.t, k.at())));
            }
            continue;
        }
        const Expr* call {sel_through(k, s.c.t, k.leaf(k.pn(p), m))};
        call_exprs.push_back(call);
        calls.push_back(k.es(call));
    }
    std::vector<const Stmt*> in {k.b.unfold_stmt(pred_inst(k, s.P, k.pn(p)), k.at())};
    if (mode == SelPredMode::Vacuity)
    {
        const Stmt* c {k.chk(k.no())};
        k.fail("check", c->loc);
        in.push_back(c);
    }
    if (nullable)
    {
        in.push_back(k.iff(k.ne(k.pn(p), k.nul(s.SP)), k.blk(calls)));
    }
    else
    {
        in.insert(in.end(), calls.begin(), calls.end());
    }
    const Stmt* f {k.b.fold_stmt(pred_inst(k, s.P, k.pn(p)), k.at())};
    in.push_back(f);
    if (mode == SelPredMode::NullStored)
    {
        // one `fold` row per clause; the last member's holds the stored null
        k.fail_only("fold", f->loc, static_cast<size_t>(members), static_cast<size_t>(members - 1));
    }
    if (mode == SelPredMode::VacuityEnd)
    {
        const Stmt* c {k.chk(k.no())};
        k.fail("check", c->loc);
        in.push_back(c);
    }
    run->body = k.blk(in);
    k.done(run);

    Function* mk {k.fn("make", k.vd)};
    std::vector<const Stmt*> body;
    if (nullable)
    {
        // a null instance folds: no clause is owed for it (the `unfold` takes a variable: record 0069 item 6)
        Var* z {k.local(mk, "z", s.SP)};
        body.push_back(k.decl(z, k.nul(s.SP)));
        body.push_back(k.b.fold_stmt(pred_inst(k, s.P, k.nul(s.SP)), k.at()));
        body.push_back(k.es(k.call(run, {k.pn(z)})));
        body.push_back(k.b.unfold_stmt(pred_inst(k, s.P, k.pn(z)), k.at()));
    }
    Var* q {k.local(mk, "q", s.SP)};
    std::vector<const Stmt*> held;
    if (mode != SelPredMode::Zeroed)
    {
        for (int m {0}; m < members; ++m)
        {
            if (mode != SelPredMode::Unwritten || m != 0)
            {
                held.push_back(k.lstore(k.pn(q), m, FnSel::value(k, s.c.t, s.c.inc)));
            }
        }
        held.push_back(k.lstore(k.pn(q), members, k.num(k.i32, "1")));
    }
    const Stmt* mf {k.b.fold_stmt(pred_inst(k, s.P, k.pn(q)), k.at())};
    held.push_back(mf);
    held.push_back(k.es(k.call(run, {k.pn(q)})));
    held.push_back(k.b.unfold_stmt(pred_inst(k, s.P, k.pn(q)), k.at()));
    held.push_back(k.es(k.call(s.fr, {k.pn(q)})));
    if (mode == SelPredMode::Zeroed)
    {
        // every clause's row would fail; Silicon reports the first and goes on assuming it, which is `false` here
        k.fail_only("fold", mf->loc, static_cast<size_t>(members), 0U);
    }
    if (mode == SelPredMode::Unwritten)
    {
        // the block atom's `uninitialized` rows come one per leaf (the callback's first), then the clause's
        k.fail_only("uninitialized", mf->loc, static_cast<size_t>(members + 1), 0U);
        k.fail_only("fold", mf->loc, static_cast<size_t>(members), 0U);
    }
    if (mode == SelPredMode::NoClause)
    {
        for (const Expr* c : call_exprs)
        {
            k.fail("null-dereference", c->loc);
        }
    }
    body.push_back(k.decl(q, k.call(mode == SelPredMode::Zeroed ? s.ca : s.ma, {})));
    body.push_back(k.iff(k.ne(k.pn(q), k.nul(s.SP)), k.blk(held)));
    if (mode == SelPredMode::Vacuity)
    {
        const Stmt* c {k.chk(k.no())};
        k.fail("check", c->loc);
        body.push_back(c);
    }
    mk->body = k.blk(body);
    k.done(mk);
    FnSel::body(k, s.c.t);
    sel_no_range(k);
}

// The node `struct node { K cb; struct node *next; }` of a list of callbacks: `nodes(p)` nullable, with both kinds of clause, `nodes_count(p->next) < INT_MAX` and `p->cb != NULL`
struct SelList
{
    SelCell c;
    StructType* S {nullptr};
    Type SP;
    Function* nodes {nullptr};
    Function* count {nullptr};
    Function* ma {nullptr};
    Function* fr {nullptr};
};

SelList sel_list(Kit& k, bool clause = true)
{
    SelList r;
    r.c = sel_cell(k);
    sel_reg(k, r.c.t, r.c.inc);
    r.S = k.strukt("node", {{"cb", FnSel::ptr(r.c.t)}});
    r.SP = k.ptr(k.st(r.S));
    k.prog.add_member(r.S, "next", r.SP, k.at());
    r.nodes = pred_make(k, "nodes", r.SP);
    predbody_nullable(r.nodes);
    predbody_nest(r.nodes, r.nodes);
    // int nodes_count(struct node *n) requires nodes(n) ensures 0 <= r <= INT_MAX decreases nodes(n)
    Function* n {k.fn("nodes_count", k.i32, {{"n", r.SP}})};
    n->pure = true;
    k.req(n, pred_inst(k, r.nodes, k.F(n, 0)));
    k.ens(n, k.land(k.le(k.num(k.i32, "0"), k.R(n)), k.le(k.R(n), k.num(k.i32, "2147483647"))));
    k.dec(n, pred_inst(k, r.nodes, k.F(n, 0)));
    const Expr* rec {k.b.apply(n, {k.leaf(k.F(n, 0), 1)}, "nodes_count(n->next)", k.at())};
    n->pure_body = k.b.unfolding(pred_inst(k, r.nodes, k.F(n, 0)),
                                 k.cond(k.eq(k.F(n, 0), k.nul(r.SP)), k.num(k.i32, "0"), k.add(k.num(k.i32, "1"), rec)),
                                 "nodes_count(n)", k.at());
    k.done(n);
    r.count = n;
    PredicateBody::ValueClause vc;
    vc.op = BinaryOp::Lt;
    vc.lhs = k.b.apply(n, {k.leaf(k.F(r.nodes, 0), 1)}, "nodes_count(n->next)", k.at());
    vc.rhs = k.num(k.i32, "2147483647");
    vc.loc = k.at();
    vc.text = "nodes_count(n->next) < INT_MAX";
    r.nodes->pbody.clauses.push_back(vc);
    if (clause)
    {
        sel_member_clause(k, r.nodes, 0, "cb");
    }
    r.ma = heap_alloc_view(k, "malloc", k.st(r.S), false);
    r.fr = heap_free_view(k, k.st(r.S));
    return r;
}

// Modes of the list programs: 0 verifies; 1 `check false` after the `unfold` in `run_all` and at the end of `push` and `drive`; 2 no member clause (the call); 3 `push` stores null (the clause's row at its
// `fold`); 4 `run_all` stores null into the first callback before it folds again (the clause's row at that `fold`); 5 `check false` at the end of `run_all`
void sel_list_program(Kit& k, int mode)
{
    const SelList l {sel_list(k, mode != 2)};
    const auto vac = [&](std::vector<const Stmt*>& v, int only = 1)
    {
        if (mode == only)
        {
            const Stmt* c {k.chk(k.no())};
            k.fail("check", c->loc);
            v.push_back(c);
        }
    };
    const auto count_of = [&](Function* f, int i)
    {
        return k.b.apply(l.count, {k.F(f, i)}, "nodes_count(n)", k.at());
    };
    // struct node *push(struct node *h) requires nodes(h) && nodes_count(h) < INT_MAX ensures nodes(result) { n = malloc; if (n == NULL) abort(); n->cb = inc; n->next = h; fold nodes(n); return n; }
    Function* push {k.fn("push", l.SP, {{"h", l.SP}})};
    {
        Function* ab {k.abort_fn()};
        k.req(push, k.land(pred_inst(k, l.nodes, k.F(push, 0)), k.lt(count_of(push, 0), k.num(k.i32, "2147483647"))));
        k.ens(push, pred_inst(k, l.nodes, k.R(push)));
        Var* n {k.local(push, "n", l.SP)};
        std::vector<const Stmt*> body {
            k.decl(n, k.call(l.ma, {})), k.iff(k.eq(k.pn(n), k.nul(l.SP)), k.blk({k.es(k.call(ab, {}))})),
            k.lstore(k.pn(n), 0, mode == 3 ? k.b.fn_null(l.c.t, k.at()) : FnSel::value(k, l.c.t, l.c.inc)),
            k.lstore(k.pn(n), 1, k.pv(push, 0))};
        const Stmt* f {k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at())};
        body.push_back(f);
        if (mode == 3)
        {
            // the getter clause's row holds (the count is bounded), the member clause's fails
            k.fail_only("fold", f->loc, 2U, 1U);
        }
        vac(body);
        body.push_back(k.ret(k.pn(n)));
        push->body = k.blk(body);
        k.done(push);
    }
    // void run_all(struct node *n) requires nodes(n) ensures nodes(n) && nodes_count(n) == old(nodes_count(n)) decreases nodes_count(n)
    //   { unfold nodes(n); if (n != NULL) { next = n->next; run_all(next); n->cb(1); [n->cb = NULL;] } fold nodes(n); }
    Function* run {k.fn("run_all", k.vd, {{"n", l.SP}})};
    {
        k.req(run, pred_inst(k, l.nodes, k.F(run, 0)));
        k.ens(run, k.land(pred_inst(k, l.nodes, k.F(run, 0)),
                          k.eq(count_of(run, 0),
                               k.b.old_value(count_of(run, 0), "cerastes_old_value(nodes_count(n))", k.at()))));
        k.dec(run, count_of(run, 0));
        const Var* n {run->param_var(0)};
        Var* next {k.local(run, "next", l.SP)};
        std::vector<const Stmt*> in {k.decl(next, k.leaf(k.pn(n), 1)), k.es(k.call(run, {k.pn(next)}))};
        const Expr* call {sel_through(k, l.c.t, k.leaf(k.pn(n), 0))};
        in.push_back(k.es(call));
        if (mode == 2)
        {
            k.fail("null-dereference", call->loc);
        }
        if (mode == 4)
        {
            in.push_back(k.lstore(k.pn(n), 0, k.b.fn_null(l.c.t, k.at())));
        }
        std::vector<const Stmt*> body {k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at())};
        vac(body, 1);
        body.push_back(k.iff(k.ne(k.pn(n), k.nul(l.SP)), k.blk(in)));
        const Stmt* f {k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at())};
        body.push_back(f);
        if (mode == 4)
        {
            k.fail_only("fold", f->loc, 2U, 1U);
        }
        vac(body, 5);
        run->body = k.blk(body);
        k.done(run);
    }
    // struct node *drive(struct node *h) requires nodes(h) && nodes_count(h) < INT_MAX ensures nodes(result) { m = push(h); run_all(m); return m; }
    Function* drive {k.fn("drive", l.SP, {{"h", l.SP}})};
    {
        k.req(drive,
              k.land(pred_inst(k, l.nodes, k.F(drive, 0)), k.lt(count_of(drive, 0), k.num(k.i32, "2147483647"))));
        k.ens(drive, pred_inst(k, l.nodes, k.R(drive)));
        Var* m {k.local(drive, "m", l.SP)};
        std::vector<const Stmt*> body {k.decl(m, k.call(push, {k.pv(drive, 0)})), k.es(k.call(run, {k.pn(m)}))};
        vac(body);
        body.push_back(k.ret(k.pn(m)));
        drive->body = k.blk(body);
        k.done(drive);
    }
    FnSel::body(k, l.c.t);
    sel_no_range(k);
}

// A getter over `box` that reads ANOTHER member, `int box_n(struct box *p) { return cerastes_unfolding(box(p), p->n); }`, used by `run`'s contract: `ensures box(p) && box_n(p) == old(box_n(p))`.  `wrong`:
// `box_n(p) == old(box_n(p)) + 1`, which the unchanged member refutes (the postcondition at the return; `old + 1` is also an overflow in the contract's own definition check)
void sel_getter_program(Kit& k, bool wrong)
{
    const SelPred s {sel_pred(k, false, false)};
    Function* g {k.fn("box_n", k.i32, {{"p", s.SP}})};
    g->pure = true;
    k.req(g, pred_inst(k, s.P, k.F(g, 0)));
    g->pure_body = k.b.unfolding(pred_inst(k, s.P, k.F(g, 0)), k.leaf(k.F(g, 0), 1), "box_n(p)", k.at());
    k.done(g);
    Function* run {k.fn("run", k.vd, {{"p", s.SP}})};
    const auto app = [&]()
    {
        return k.b.apply(g, {k.F(run, 0)}, "box_n(p)", k.at());
    };
    const Expr* before {k.b.old_value(app(), "cerastes_old_value(box_n(p))", k.at())};
    const Expr* want {wrong ? k.add(before, k.num(k.i32, "1")) : before};
    const SrcLoc add_at {want->loc};
    k.req(run, pred_inst(k, s.P, k.F(run, 0)));
    k.ens(run, k.land(pred_inst(k, s.P, k.F(run, 0)), k.eq(app(), want)));
    const Var* p {run->param_var(0)};
    const Expr* call {sel_through(k, s.c.t, k.leaf(k.pn(p), 0))};
    run->body = k.blk({k.b.unfold_stmt(pred_inst(k, s.P, k.pn(p)), k.at()), k.es(call),
                       k.b.fold_stmt(pred_inst(k, s.P, k.pn(p)), k.at())});
    k.done(run);
    if (wrong)
    {
        k.fail("postcondition", run->end_loc);
        k.fail("overflow", add_at);
    }
    FnSel::body(k, s.c.t);
    sel_no_range(k);
}

// Every `.v_fn_` of a `predicate PL_` block stands as `acc(loc(..).v_fn_..)`: the node predicate states nothing about the callback's value; and there is one
void sel_node_body_silent(Kit& k)
{
    k.text_checks.push_back(
        [](const std::string& vpr)
        {
            bool held {false};
            for (size_t p {vpr.find("predicate PL_")}; p != std::string::npos; p = vpr.find("predicate PL_", p + 1U))
            {
                const std::string body {vpr.substr(p, vpr.find("\n}", p) - p)};
                for (size_t at {body.find(".v_fn_")}; at != std::string::npos; at = body.find(".v_fn_", at + 1U))
                {
                    size_t after {at + 1U};
                    while (after < body.size() && (std::isalnum(static_cast<unsigned char>(body[after])) != 0 ||
                                                   body[after] == '_' || body[after] == '$'))
                    {
                        ++after;
                    }
                    // the `)` before `.v_fn_` closes `loc(`: walk back to its `(`
                    size_t open {at};
                    int depth {0};
                    do
                    {
                        --open;
                        depth += body[open] == ')' ? 1 : body[open] == '(' ? -1 : 0;
                    } while (open > 0U && depth > 0);
                    if (after >= body.size() || body[after] != ')' || open < 7U ||
                        body.compare(open - 7U, 7U, "acc(loc") != 0)
                    {
                        return std::string("a node predicate says something about the value of a callback");
                    }
                    held = true;
                }
            }
            return held ? std::string() : std::string("no node predicate holds the cell of a pointer to a function");
        });
}

// `struct node { K cb; struct node *next [[owning]]; }`, or with `payload` `struct node { int n; struct node *next [[owning]]; struct handler *h [[owning]]; }` with `struct handler { K cb; }`; the node
// predicate `node(p)`, the allocators, `abort`, and `f`, the function converted to K (the contract type's `inc`, or for the plain type `int keep(int x) { return x; }`)
struct SelNode
{
    FnType* t {nullptr};
    Function* f {nullptr};
    StructType* H {nullptr};
    StructType* S {nullptr};
    Type SP;
    Function* P {nullptr};
    Function* ma {nullptr};
    Function* hma {nullptr};
    Function* ab {nullptr};
};

SelNode sel_node(Kit& k, bool contracted, bool payload, bool zeroed)
{
    SelNode r;
    r.t = FnSel::shell(k, "int (int)", k.i32, {k.i32});
    if (payload)
    {
        r.H = k.strukt("handler", {{"cb", FnSel::ptr(r.t)}});
    }
    r.S = k.prog.add_struct("node", "struct node", k.at());
    r.SP = k.ptr(k.st(r.S));
    k.prog.add_member(r.S, payload ? "n" : "cb", payload ? k.i32 : FnSel::ptr(r.t), k.at());
    k.prog.add_member(r.S, "next", r.SP, k.at());
    r.S->members.back().owning = true;
    if (payload)
    {
        k.prog.add_member(r.S, "h", k.ptr(k.st(r.H)), k.at());
        r.S->members.back().owning = true;
    }
    r.P = list_pred(k, r.S);
    if (payload)
    {
        PredicateBody::Payload pay;
        pay.member = 2;
        pay.member_name = "h";
        pay.loc = k.at();
        pay.pointee = k.st(r.H);
        r.P->pbody.payloads.push_back(pay);
    }
    r.ma = heap_alloc_view(k, zeroed ? "calloc" : "malloc", k.st(r.S), zeroed);
    if (payload)
    {
        r.hma = heap_alloc_view(k, "malloc", k.st(r.H), false);
    }
    r.ab = k.abort_fn();
    FnSel::routines(k, r.t, {k.i32}, sel_int_contract(contracted));
    if (contracted)
    {
        r.f = sel_inc(k, "inc", "1000");
    }
    else
    {
        Function* keep {k.fn("keep", k.i32, {{"x", k.i32}})};
        keep->body = k.blk({k.ret(k.pv(keep, 0))});
        k.done(keep);
        r.f = keep;
    }
    return r;
}

enum class SelNodeMode
{
    Good,      // verifies
    Vacuity,   // `check false` after the `unfold` in `run`, and at the end of the other bodies
    AfterCall, // `check false` after the call
    NoTest,    // the call without `if (cb != NULL)`
    Unwritten  // `push` never writes the callback: `uninitialized` at its `fold`
};

// `void run(struct node *n) requires node(n) ensures node(n) { unfold node(n); if (n != NULL) { if (n->cb != NULL) n->cb(1); } fold node(n); }` (with a payload the call is `x = n->h; if (x != NULL) ..
// x->cb ..`)
Function* sel_node_run(Kit& k, const SelNode& s, SelNodeMode mode)
{
    Function* run {k.fn("run", k.vd, {{"n", s.SP}})};
    k.req(run, pred_inst(k, s.P, k.F(run, 0)));
    k.ens(run, pred_inst(k, s.P, k.F(run, 0)));
    const Var* n {run->param_var(0)};
    Var* x {s.H != nullptr ? k.local(run, "x", k.ptr(k.st(s.H))) : nullptr};
    const Expr* holder {x != nullptr ? k.v(x) : k.pn(n)};
    const Expr* call {sel_through(k, s.t, k.leaf(holder, 0))};
    std::vector<const Stmt*> at_call {k.es(call)};
    if (mode == SelNodeMode::AfterCall)
    {
        const Stmt* c {k.chk(k.no())};
        k.fail("check", c->loc);
        at_call.push_back(c);
    }
    if (mode == SelNodeMode::NoTest)
    {
        k.fail("null-dereference", call->loc);
    }
    else
    {
        const Expr* held {FnSel::nonnull(k, s.t, k.leaf(x != nullptr ? k.v(x) : k.pn(n), 0))};
        at_call = {k.iff(held, k.blk(at_call))};
    }
    if (x != nullptr)
    {
        const Expr* there {k.ne(k.v(x), k.nul(k.ptr(k.st(s.H))))};
        at_call = {k.decl(x, k.leaf(k.pn(n), 2)), k.iff(there, k.blk(at_call))};
    }
    std::vector<const Stmt*> body {k.b.unfold_stmt(pred_inst(k, s.P, k.pn(n)), k.at())};
    if (mode == SelNodeMode::Vacuity)
    {
        const Stmt* c {k.chk(k.no())};
        k.fail("check", c->loc);
        body.push_back(c);
    }
    body.push_back(k.iff(k.ne(k.pn(n), k.nul(s.SP)), k.blk(at_call)));
    body.push_back(k.b.fold_stmt(pred_inst(k, s.P, k.pn(n)), k.at()));
    run->body = k.blk(body);
    k.done(run);
    return run;
}

// `push` (a new node with `f` in the callback, before `h`), `run`, and `struct node *drive(struct node *h) { m = push(h); run(m); return m; }`
void sel_node_program(Kit& k, bool contracted, bool payload, SelNodeMode mode)
{
    const SelNode s {sel_node(k, contracted, payload, false)};
    const auto vac = [&](std::vector<const Stmt*>& v)
    {
        if (mode == SelNodeMode::Vacuity)
        {
            const Stmt* c {k.chk(k.no())};
            k.fail("check", c->loc);
            v.push_back(c);
        }
    };
    Function* push {k.fn("push", s.SP, {{"h", s.SP}})};
    {
        k.req(push, pred_inst(k, s.P, k.F(push, 0)));
        k.ens(push, pred_inst(k, s.P, k.R(push)));
        std::vector<const Stmt*> body;
        Var* r {nullptr};
        if (payload)
        {
            const Type HP {k.ptr(k.st(s.H))};
            r = k.local(push, "r", HP);
            body.push_back(k.decl(r, k.call(s.hma, {})));
            body.push_back(k.iff(k.eq(k.pn(r), k.nul(HP)), k.blk({k.es(k.call(s.ab, {}))})));
            body.push_back(k.lstore(k.pn(r), 0, FnSel::value(k, s.t, s.f)));
        }
        Var* e {k.local(push, "e", s.SP)};
        body.push_back(k.decl(e, k.call(s.ma, {})));
        body.push_back(k.iff(k.eq(k.pn(e), k.nul(s.SP)), k.blk({k.es(k.call(s.ab, {}))})));
        if (payload)
        {
            body.push_back(k.lstore(k.pn(e), 0, k.num(k.i32, "1")));
            body.push_back(k.lstore(k.pn(e), 2, k.pn(r)));
        }
        else if (mode != SelNodeMode::Unwritten)
        {
            body.push_back(k.lstore(k.pn(e), 0, FnSel::value(k, s.t, s.f)));
        }
        body.push_back(k.lstore(k.pn(e), 1, k.pv(push, 0)));
        const Stmt* f {k.b.fold_stmt(pred_inst(k, s.P, k.pn(e)), k.at())};
        body.push_back(f);
        if (mode == SelNodeMode::Unwritten)
        {
            // the `fold`'s `uninitialized` rows come one per leaf, the callback's first
            k.fail_only("uninitialized", f->loc, 2U, 0U);
            // (no conversion in this program: the function converted to K is converted here)
            sel_reg(k, s.t, s.f);
        }
        vac(body);
        body.push_back(k.ret(k.pn(e)));
        push->body = k.blk(body);
        k.done(push);
    }
    Function* run {sel_node_run(k, s, mode)};
    Function* drive {k.fn("drive", s.SP, {{"h", s.SP}})};
    {
        k.req(drive, pred_inst(k, s.P, k.F(drive, 0)));
        k.ens(drive, pred_inst(k, s.P, k.R(drive)));
        Var* m {k.local(drive, "m", s.SP)};
        std::vector<const Stmt*> body {k.decl(m, k.call(push, {k.pv(drive, 0)})), k.es(k.call(run, {k.pn(m)}))};
        vac(body);
        body.push_back(k.ret(k.pn(m)));
        drive->body = k.blk(body);
        k.done(drive);
    }
    FnSel::body(k, s.t);
    sel_no_range(k);
    sel_node_body_silent(k);
}

// `struct node *make() ensures node(result) { q = calloc; if (q == NULL) abort(); fold node(q); run(q); return q; }`: the callback of a zeroed node is null, and the `fold` owes nothing for it
void sel_node_zeroed_program(Kit& k, SelNodeMode mode)
{
    const SelNode s {sel_node(k, true, false, true)};
    Function* run {sel_node_run(k, s, mode)};
    Function* mk {k.fn("make", s.SP)};
    k.ens(mk, pred_inst(k, s.P, k.R(mk)));
    Var* q {k.local(mk, "q", s.SP)};
    std::vector<const Stmt*> body {k.decl(q, k.call(s.ma, {})),
                                   k.iff(k.eq(k.pn(q), k.nul(s.SP)), k.blk({k.es(k.call(s.ab, {}))})),
                                   k.b.fold_stmt(pred_inst(k, s.P, k.pn(q)), k.at()), k.es(k.call(run, {k.pn(q)}))};
    if (mode == SelNodeMode::Vacuity)
    {
        const Stmt* c {k.chk(k.no())};
        k.fail("check", c->loc);
        body.push_back(c);
    }
    body.push_back(k.ret(k.pn(q)));
    mk->body = k.blk(body);
    k.done(mk);
    sel_reg(k, s.t, s.f);
    FnSel::body(k, s.t);
    sel_no_range(k);
    sel_node_body_silent(k);
}

void define_fnptr_node_cases()
{
    const auto node =
        [](const std::string& name, const std::string& what, bool contracted, bool payload, SelNodeMode mode)
    {
        lc(name, what,
           [=](Kit& k)
           {
               sel_node_program(k, contracted, payload, mode);
           });
    };
    node(
        "fnptr_node_plain",
        "a list node with a plain type's callback: push, `unfold`, test, call, `fold`; the node predicate states nothing about the callback",
        false, false, SelNodeMode::Good);
    node("fnptr_node_plain_untested", "the call without the test may be through a null pointer", false, false,
         SelNodeMode::NoTest);
    node("fnptr_node_plain_check_after_the_call", "`check false` after the call fails", false, false,
         SelNodeMode::AfterCall);
    node("fnptr_node_plain_vacuity", "`check false` after the `unfold` and at the end of `push` and `drive` fails",
         false, false, SelNodeMode::Vacuity);
    node("fnptr_node_contract", "a list node with a contract type's callback", true, false, SelNodeMode::Good);
    node("fnptr_node_contract_untested", "the call without the test may be through a null pointer", true, false,
         SelNodeMode::NoTest);
    node("fnptr_node_contract_check_after_the_call", "`check false` after the call fails", true, false,
         SelNodeMode::AfterCall);
    node("fnptr_node_contract_vacuity", "`check false` after the `unfold` and at the end of `push` and `drive` fails",
         true, false, SelNodeMode::Vacuity);
    node("fnptr_node_contract_unwritten", "a callback never written: `uninitialized` at the `fold` of the node", true,
         false, SelNodeMode::Unwritten);
    node("fnptr_node_payload", "a node whose `owning` payload structure holds the callback", true, true,
         SelNodeMode::Good);
    node("fnptr_node_payload_untested", "the call without the test may be through a null pointer", true, true,
         SelNodeMode::NoTest);
    node("fnptr_node_payload_check_after_the_call", "`check false` after the call fails", true, true,
         SelNodeMode::AfterCall);
    node("fnptr_node_payload_vacuity", "`check false` after the `unfold` and at the end of `push` and `drive` fails",
         true, true, SelNodeMode::Vacuity);
    const auto zeroed = [](const std::string& name, const std::string& what, SelNodeMode mode)
    {
        lc(name, what,
           [=](Kit& k)
           {
               sel_node_zeroed_program(k, mode);
           });
    };
    zeroed("fnptr_node_zeroed", "a `calloc`'d node folds (its callback is null) and `run` tests before it calls",
           SelNodeMode::Good);
    zeroed("fnptr_node_zeroed_untested", "and without the test the call fails", SelNodeMode::NoTest);
    zeroed("fnptr_node_zeroed_check_after_the_call", "`check false` after the call fails", SelNodeMode::AfterCall);
    zeroed("fnptr_node_zeroed_vacuity", "`check false` after the `unfold` and at the end of `make` fails",
           SelNodeMode::Vacuity);
}

void define_fnptr_predicate_cases()
{
    define_fnptr_node_cases();
    lc("fnptr_pred_getter_over_another_member",
       "a getter over `box` reads `p->n`: the member clause changes nothing for it",
       [](Kit& k)
       {
           sel_getter_program(k, false);
       });
    lc("fnptr_pred_getter_wrong", "and its value is not the old one plus one",
       [](Kit& k)
       {
           sel_getter_program(k, true);
       });
    // record 0076 item 24 (iii): until it, this was the refusal "... a specification function"
    lc("fnptr_pred_getter_reads_the_callback", "a getter `p->cb != NULL` over `box`, and `run` requires it",
       [](Kit& k)
       {
           const SelPred s {sel_pred(k, false, false)};
           Function* g {k.fn("box_cb_ok", k.bl, {{"p", s.SP}})};
           g->pure = true;
           k.req(g, pred_inst(k, s.P, k.F(g, 0)));
           g->pure_body = k.b.unfolding(pred_inst(k, s.P, k.F(g, 0)),
                                        k.ne(k.leaf(k.F(g, 0), 0), k.b.fn_null(s.c.t, k.at())), "box_cb_ok(p)", k.at());
           k.done(g);
           Function* run {k.fn("run", k.vd, {{"p", s.SP}})};
           const auto ok = [&]()
           {
               return k.b.apply(g, {k.F(run, 0)}, "box_cb_ok(p)", k.at());
           };
           k.req(run, k.land(pred_inst(k, s.P, k.F(run, 0)), ok()));
           k.ens(run, k.land(pred_inst(k, s.P, k.F(run, 0)), ok()));
           run->body = k.blk({});
           k.done(run);
           FnSel::body(k, s.c.t);
           sel_no_range(k);
       });
    lc("fnptr_pred_unfold_call",
       "`box(p)` holds `p->cb != NULL`: the fold after the store owes it, the `unfold` gives it, and the call through `p->cb` needs no test",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::Good, false, false);
           sel_has(k, ".v_fn_1_int_x20_x28int_x29 != 0");
       });
    lc("fnptr_pred_unfold_call_vacuity", "`check false` after the `unfold` and at the end of `make` fail",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::Vacuity, false, false);
       });
    lc("fnptr_pred_unfold_call_vacuity_end", "`check false` at the end of `run` fails",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::VacuityEnd, false, false);
       });
    lc("fnptr_pred_without_the_clause", "without the clause the call after the `unfold` may be through a null pointer",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::NoClause, false, false);
       });
    lc("fnptr_pred_null_stored_before_fold",
       "a null stored between `unfold` and `fold`: the row of the clause, category `fold`",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::NullStored, false, false);
           k.require_map("fold", "folds `box(p)` while `p->cb != NULL` may not hold");
       });
    lc("fnptr_pred_fold_after_calloc", "`calloc` gives a null callback, which the clause refuses at the `fold`",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::Zeroed, false, false);
       });
    lc("fnptr_pred_fold_unwritten", "a member never written: `uninitialized`, and the clause's row",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::Unwritten, false, false);
       });
    lc("fnptr_pred_guarded",
       "a nullable `box`: `fold box(NULL)` owes no clause, the clause stands under the guard, and the call follows the `unfold` under `p != NULL`",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::Good, false, true);
           sel_has(k, "(p != null) ==> (");
       });
    lc("fnptr_pred_guarded_vacuity", "`check false` after the `unfold` and at the end of `make` fail",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::Vacuity, false, true);
       });
    lc("fnptr_pred_guarded_vacuity_end", "`check false` at the end of `run` fails",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::VacuityEnd, false, true);
       });
    lc("fnptr_pred_guarded_without_the_clause", "without the clause the call under the guard fails",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::NoClause, false, true);
       });
    lc("fnptr_pred_guarded_null_stored", "a null stored under the guard: the row of the clause at the `fold`",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::NullStored, false, true);
       });
    lc("fnptr_pred_guarded_fold_after_calloc", "a `calloc`'d object under the guard: the row of the clause",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::Zeroed, false, true);
       });
    lc("fnptr_pred_two", "two callbacks, a clause each: both calls follow one `unfold`",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::Good, true, false);
       });
    lc("fnptr_pred_two_vacuity", "`check false` after the `unfold` and at the end of `make` fail",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::Vacuity, true, false);
       });
    lc("fnptr_pred_two_vacuity_end", "`check false` at the end of `run` fails",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::VacuityEnd, true, false);
       });
    lc("fnptr_pred_two_without_clauses", "without the clauses each of the two calls fails",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::NoClause, true, false);
       });
    lc("fnptr_pred_two_null_stored_in_the_second",
       "a null stored in the second member only: one row at the `fold`, for that member",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::NullStored, true, false);
           k.require_map("fold", "folds `box(p)` while `p->cb2 != NULL` may not hold");
       });
    lc("fnptr_pred_two_fold_after_calloc", "both clauses fail at the `fold` of a `calloc`'d object",
       [](Kit& k)
       {
           sel_pred_program(k, SelPredMode::Zeroed, true, false);
       });
    lc("fnptr_pred_list",
       "a list of callbacks, both kinds of clause in a nullable recursive predicate: push, a recursive function that unfolds, recurses, calls and folds, and a two-step use",
       [](Kit& k)
       {
           sel_list_program(k, 0);
       });
    lc("fnptr_pred_list_vacuity", "`check false` after the `unfold` and at the end of `push` and `drive` fails",
       [](Kit& k)
       {
           sel_list_program(k, 1);
       });
    lc("fnptr_pred_list_vacuity_end", "`check false` at the end of `run_all` fails",
       [](Kit& k)
       {
           sel_list_program(k, 5);
       });
    lc("fnptr_pred_list_without_the_clause", "without the member clause the recursive function's call fails",
       [](Kit& k)
       {
           sel_list_program(k, 2);
       });
    lc("fnptr_pred_list_push_null", "`push` stores a null callback: the clause's row at its `fold`",
       [](Kit& k)
       {
           sel_list_program(k, 3);
           k.require_map("fold", "folds `nodes(n)` while `n->cb != NULL` may not hold");
       });
    lc("fnptr_pred_list_null_stored_before_fold",
       "`run_all` clears the first callback before it folds: the clause's row at that `fold`",
       [](Kit& k)
       {
           sel_list_program(k, 4);
       });

    // ---- check_program: the member clause (positive identification) ----
    const auto refused =
        [](const std::string& name, const std::string& must, int member, const std::string& mname, int times)
    {
        rc(name, must,
           [=](Kit& k)
           {
               const SelPred s {sel_pred(k, false, false, false, false)};
               for (int t {0}; t < times; ++t)
               {
                   sel_member_clause(k, s.P, member, mname);
               }
               FnSel::body(k, s.c.t);
           });
    };
    refused("fnptr_pred_rej_clause_over_an_integer", "is over a member that is not the pointer to a function", 1, "n",
            1);
    refused("fnptr_pred_rej_clause_wrong_name", "is over a member that is not the pointer to a function", 0, "n", 1);
    refused("fnptr_pred_rej_clause_out_of_range", "is over no member", 9, "cb", 1);
    refused("fnptr_pred_rej_clause_repeated", "repeats the clause of one member", 0, "cb", 2);
}

} // namespace
