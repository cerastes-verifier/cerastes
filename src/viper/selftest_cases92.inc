// (included by selftest.cpp) M4.7 session 6, record 0076 item 22: two instances in one clause list.  Cases `pair22_*`: each verifies, its twins fail at the row they name; `pair22rej_*` are the rules
// of `check_program` and `pair22low_*` the lowering's guard behind them.  Built with `ListKit` of selftest_cases51.inc and the place helpers of selftest_cases85.inc.  `nodes` and `marks` are two
// nullable list predicates over `struct node`, `stack` a predicate that does not hold for null.
namespace {

struct Pair22
{
    ListKit l;
    Function* marks {nullptr};
};

// `with_marks`: the second nullable predicate is part of the program (an unread predicate is not: record 0069 item 1)
Pair22 p22_kit(Kit& k, bool with_marks = false)
{
    Pair22 r;
    r.l = list_make(k);
    if (with_marks)
    {
        r.marks = pred_make(k, "marks", r.l.SP);
        predbody_nullable(r.marks);
        predbody_nest(r.marks, r.marks);
    }
    return r;
}

const Stmt* p22_fold_null(Kit& k, const Pair22& p, const Function* pred)
{
    return k.b.fold_stmt(pred_inst(k, pred, k.nul(p.l.SP)), k.at());
}
// `unfold P(z)` of a local `z` that holds NULL
const Stmt* p22_unfold_of(Kit& k, const Function* pred, const Var* z)
{
    return k.b.unfold_stmt(pred_inst(k, pred, k.pn(z)), k.at());
}

// `void <name>(node *a, node *b) requires P(a) && Q(b) ensures P(a) && Q(b) {}`
Function* p22_keep(Kit& k, const Pair22& p, const std::string& name, const Function* P, const Function* Q)
{
    Function* f {k.fn(name, k.vd, {{"a", p.l.SP}, {"b", p.l.SP}})};
    k.req(f, k.land(pred_inst(k, P, k.F(f, 0)), pred_inst(k, Q, k.F(f, 1))));
    k.ens(f, k.land(pred_inst(k, P, k.F(f, 0)), pred_inst(k, Q, k.F(f, 1))));
    f->body = k.blk({});
    k.done(f);
    return f;
}

// Two empty instances at a call: `run()` folds `P(NULL)` and `Q(NULL)` (`one`: only the first), calls `keep(NULL, NULL)` and unfolds them
SrcLoc p22_two_nulls(Kit& k, const Pair22& p, const Function* Q, bool one)
{
    Function* keep {p22_keep(k, p, "keep", p.l.nodes, Q)};
    Function* f {k.fn("run", k.vd)};
    Var* z {k.local(f, "z", p.l.SP)};
    const Expr* call {k.call(keep, {k.nul(p.l.SP), k.nul(p.l.SP)})};
    std::vector<const Stmt*> body {k.decl(z, k.nul(p.l.SP)), p22_fold_null(k, p, p.l.nodes)};
    if (!one)
    {
        body.push_back(p22_fold_null(k, p, Q));
    }
    body.push_back(k.es(call));
    body.push_back(p22_unfold_of(k, p.l.nodes, z));
    body.push_back(p22_unfold_of(k, Q, z));
    f->body = k.blk(body);
    k.done(f);
    return call->loc;
}

// `void w(node *a) requires nodes(a) ensures nodes(a) { keep(a, a); }`
SrcLoc p22_same_pointer(Kit& k, const Pair22& p, const Function* Q)
{
    Function* keep {p22_keep(k, p, "keep", p.l.nodes, Q)};
    Function* f {k.fn("w", k.vd, {{"a", p.l.SP}})};
    k.req(f, pred_inst(k, p.l.nodes, k.F(f, 0)));
    k.ens(f, pred_inst(k, p.l.nodes, k.F(f, 0)));
    const Var* a {f->param_var(0)};
    const Expr* call {k.call(keep, {k.pn(a), k.pn(a)})};
    f->body = k.blk({k.es(call)});
    k.done(f);
    return call->loc;
}

// `void give(node *a, node *b) requires a == NULL && b == NULL ensures nodes(a) && nodes(b)` (with `handed`: `requires a != NULL && b == NULL && nodes(a)`) `{ fold nodes(NULL) x folds }`
SrcLoc p22_give(Kit& k, const Pair22& p, int folds, bool handed)
{
    Function* f {k.fn("give", k.vd, {{"a", p.l.SP}, {"b", p.l.SP}})};
    if (handed)
    {
        k.req(f, k.land(k.ne(k.F(f, 0), k.nul(p.l.SP)), k.eq(k.F(f, 1), k.nul(p.l.SP))));
        k.req(f, pred_inst(k, p.l.nodes, k.F(f, 0)));
    }
    else
    {
        k.req(f, k.land(k.eq(k.F(f, 0), k.nul(p.l.SP)), k.eq(k.F(f, 1), k.nul(p.l.SP))));
    }
    k.ens(f, k.land(pred_inst(k, p.l.nodes, k.F(f, 0)), pred_inst(k, p.l.nodes, k.F(f, 1))));
    std::vector<const Stmt*> body;
    for (int i {0}; i < folds; ++i)
    {
        body.push_back(p22_fold_null(k, p, p.l.nodes));
    }
    f->body = k.blk(body);
    k.done(f);
    return f->end_loc;
}

// `void late(node *a, node *b, int n) requires a == NULL && b == NULL && 0 <= n ensures nodes(a) && nodes(b) { int i = 0; while (i < n) invariant(0 <= i) { fold nodes(NULL); [fold nodes(NULL);]
// return; } fold nodes(NULL); fold nodes(NULL); }`: the counted row at the landing of a `return` inside a loop (record 0038, "Amended by S12" item 7a)
SrcLoc p22_return_in_loop(Kit& k, const Pair22& p, bool one)
{
    Function* f {k.fn("late", k.vd, {{"a", p.l.SP}, {"b", p.l.SP}, {"n", k.i32}})};
    k.req(f, k.land(k.land(k.eq(k.F(f, 0), k.nul(p.l.SP)), k.eq(k.F(f, 1), k.nul(p.l.SP))),
                    k.ge_c(k.F(f, 2), k.i32, "0")));
    k.ens(f, k.land(pred_inst(k, p.l.nodes, k.F(f, 0)), pred_inst(k, p.l.nodes, k.F(f, 1))));
    Var* i {k.local(f, "i", k.i32)};
    std::vector<const Stmt*> inside {p22_fold_null(k, p, p.l.nodes)};
    if (!one)
    {
        inside.push_back(p22_fold_null(k, p, p.l.nodes));
    }
    const Stmt* back {k.ret(nullptr)};
    inside.push_back(back);
    const SrcLoc at {back->loc};
    const Stmt* loop {k.whl(k.lt(k.v(i), k.pv(f, 2)), {k.cl(k.ge_c(k.v(i), k.i32, "0"))},
                            {k.cl(k.sub(k.pv(f, 2), k.v(i)))}, k.blk(inside))};
    f->body =
        k.blk({k.decl(i, k.num(k.i32, "0")), loop, p22_fold_null(k, p, p.l.nodes), p22_fold_null(k, p, p.l.nodes)});
    k.done(f);
    return at;
}

// `void dispose(node *m) requires nodes(m) decreases nodes_count(m) { unfold nodes(m); if (m != NULL) { next = m->next; free(m); dispose(next); } }`
Function* p22_dispose(Kit& k, const Pair22& p)
{
    Function* fr {heap_free_view(k, k.st(p.l.S))};
    Function* d {k.fn("dispose", k.vd, {{"m", p.l.SP}})};
    k.req(d, pred_inst(k, p.l.nodes, k.F(d, 0)));
    k.dec(d, k.b.apply(p.l.count, {k.F(d, 0)}, "nodes_count(m)", k.at()));
    const Var* m {d->param_var(0)};
    Var* next {k.local(d, "next", p.l.SP)};
    d->body = k.blk(
        {k.b.unfold_stmt(pred_inst(k, p.l.nodes, k.pn(m)), k.at()),
         k.iff(k.ne(k.pn(m), k.nul(p.l.SP)),
               k.blk({k.decl(next, k.leaf(k.pn(m), 1)), k.es(k.call(fr, {k.pn(m)})), k.es(k.call(d, {k.pn(next)}))}))});
    k.done(d);
    return d;
}

// `*a` for parameter `i`, spelled `text`
const Expr* p22_cell(Kit& k, Function* f, int i, const std::string& text)
{
    return k.b.text(k.deref(k.F(f, i)), text);
}

// `owns(*a) && nodes(*a) && owns(*b) && nodes(*b)` over the two parameters of `f`
const Expr* p22_both_places(Kit& k, const Pair22& p, Function* f)
{
    return k.land(k.land(pl_owns(k, f, 0, 0), k.b.instance(p.l.nodes, p22_cell(k, f, 0, "*a"), "nodes(*a)", k.at())),
                  k.land(pl_owns(k, f, 1, 1), k.b.instance(p.l.nodes, p22_cell(k, f, 1, "*b"), "nodes(*b)", k.at())));
}

Function* p22_two_lists(Kit& k, const Pair22& p, const std::string& name)
{
    Function* f {k.fn(name, k.vd, {{"a", k.ptr(p.l.SP)}, {"b", k.ptr(p.l.SP)}})};
    k.req(f, p22_both_places(k, p, f));
    k.ens(f, p22_both_places(k, p, f));
    return f;
}

// `run(a, b)` holds both lists and passes the two cells on.  `drop`: the caller first gives up the (empty) instance of `*a`
SrcLoc p22_places_call(Kit& k, const Pair22& p, bool drop)
{
    Function* callee {p22_two_lists(k, p, "both")};
    callee->body = k.blk({});
    k.done(callee);
    Function* f {p22_two_lists(k, p, "run")};
    const Var* a {f->param_var(0)};
    const Var* b {f->param_var(1)};
    Var* x {k.local(f, "x", p.l.SP)};
    const Expr* call {k.call(callee, {k.pn(a), k.pn(b)})};
    std::vector<const Stmt*> body;
    if (drop)
    {
        k.req(f, k.land(k.eq(p22_cell(k, f, 0, "*a"), k.nul(p.l.SP)), k.eq(p22_cell(k, f, 1, "*b"), k.nul(p.l.SP))));
        body.push_back(k.decl(x, k.deref(k.pn(a))));
        body.push_back(k.b.unfold_stmt(pred_inst(k, p.l.nodes, k.pn(x)), k.at()));
    }
    body.push_back(k.es(call));
    f->body = k.blk(body);
    k.done(f);
    return call->loc;
}

// `run(a, b)` frees both lists, stores NULL in both cells and folds `nodes(NULL)` `folds` times: the return rows over the two cells and the bound of the end
SrcLoc p22_places_return(Kit& k, const Pair22& p, int folds)
{
    Function* d {p22_dispose(k, p)};
    Function* f {p22_two_lists(k, p, "run")};
    const Var* a {f->param_var(0)};
    const Var* b {f->param_var(1)};
    Var* x {k.local(f, "x", p.l.SP)};
    Var* y {k.local(f, "y", p.l.SP)};
    std::vector<const Stmt*> body {k.decl(x, k.deref(k.pn(a))),     k.decl(y, k.deref(k.pn(b))),
                                   k.es(k.call(d, {k.pn(x)})),      k.es(k.call(d, {k.pn(y)})),
                                   k.store(k.pn(a), k.nul(p.l.SP)), k.store(k.pn(b), k.nul(p.l.SP))};
    for (int i {0}; i < folds; ++i)
    {
        body.push_back(p22_fold_null(k, p, p.l.nodes));
    }
    f->body = k.blk(body);
    k.done(f);
    return f->end_loc;
}

// The cell of the first place lies inside the node that the second cell points to, whose list is not folded: `node->next = NULL; h->head = node; both(&node->next, &h->head);`
SrcLoc p22_cross(Kit& k, const Pair22& p)
{
    Function* mn {heap_alloc_view(k, "malloc", k.st(p.l.S), false)};
    Function* ms {heap_alloc_view(k, "malloc", k.st(p.l.T), false)};
    Function* ab {k.abort_fn()};
    Function* callee {p22_two_lists(k, p, "both")};
    callee->body = k.blk({});
    k.done(callee);
    Function* f {k.fn("run", k.vd)};
    Var* node {k.local(f, "node", p.l.SP)};
    Var* h {k.local(f, "h", p.l.TP)};
    const Expr* call {k.call(callee, {k.mem(k.pn(node), 1), k.mem(k.pn(h), 0)})};
    f->body =
        k.blk({k.decl(node, k.call(mn, {})), k.iff(k.eq(k.pn(node), k.nul(p.l.SP)), k.blk({k.es(k.call(ab, {}))})),
               k.decl(h, k.call(ms, {})), k.iff(k.eq(k.pn(h), k.nul(p.l.TP)), k.blk({k.es(k.call(ab, {}))})),
               k.lstore(k.pn(node), 0, k.num(k.i32, "0")), k.lstore(k.pn(node), 1, k.nul(p.l.SP)),
               k.lstore(k.pn(h), 0, k.pn(node)), k.es(call)});
    k.done(f);
    return call->loc;
}

// `void push_all(node **a, node *m) requires owns(*a) && nodes(*a) && nodes(m) && nodes_count(m) <= 10 ensures owns(*a) && nodes(*a) && nodes_count(*a) == old(nodes_count(*a)) &&
// old(nodes_count(m)) >= 0` (`wrong`: `== 0`) `{ dispose(m); }`: a getter over the plain instance beside a place, in both lists
void p22_getter(Kit& k, const Pair22& p, bool wrong)
{
    Function* d {p22_dispose(k, p)};
    Function* f {k.fn("push_all", k.vd, {{"a", k.ptr(p.l.SP)}, {"m", p.l.SP}})};
    const auto first = [&]()
    {
        return k.b.instance(p.l.nodes, p22_cell(k, f, 0, "*a"), "nodes(*a)", k.at());
    };
    const auto count_a = [&]()
    {
        return k.b.apply(p.l.count, {p22_cell(k, f, 0, "*a")}, "nodes_count(*a)", k.at());
    };
    const auto count_m = [&]()
    {
        return k.b.apply(p.l.count, {k.F(f, 1)}, "nodes_count(m)", k.at());
    };
    k.req(f, k.land(k.land(pl_owns(k, f, 0), first()),
                    k.land(pred_inst(k, p.l.nodes, k.F(f, 1)), k.le(count_m(), k.num(k.i32, "10")))));
    const Expr* before_a {k.b.old_value(count_a(), "cerastes_old_value(nodes_count(*a))", k.at())};
    const Expr* before_m {k.b.old_value(count_m(), "cerastes_old_value(nodes_count(m))", k.at())};
    const Clause post {k.cl(wrong ? k.eq(before_m, k.num(k.i32, "0")) : k.ge_c(before_m, k.i32, "0"))};
    k.ens(f, k.land(k.land(pl_owns(k, f, 0), first()), k.eq(count_a(), before_a)));
    f->ensures_.push_back(post);
    f->body = k.blk({k.es(k.call(d, {k.pn(f->param_var(1))}))});
    k.done(f);
    if (wrong)
    {
        k.fail_with_note("postcondition", f->end_loc, post.loc.line);
    }
}

// A rejected contract over `node **a, node **b, node *m, node *n`, written by `make`
void p22_rej(const std::string& name, const std::string& must, std::function<void(Kit&, const Pair22&, Function*)> make)
{
    rc("pair22rej_" + name, must,
       [=](Kit& k)
       {
           const Pair22 p {p22_kit(k, name == "place_two_predicates")};
           Function* f {k.fn("f", k.vd, {{"a", k.ptr(p.l.SP)}, {"b", k.ptr(p.l.SP)}, {"m", p.l.SP}, {"n", p.l.SP}})};
           make(k, p, f);
           f->body = k.blk({});
           k.done(f);
       });
}

// `owns(*a) && nodes(*a) && nodes(m) && nodes(n)`
const Expr* p22_three_beside_a_place(Kit& k, const Pair22& p, Function* f)
{
    return k.land(k.land(pl_owns(k, f, 0), k.b.instance(p.l.nodes, p22_cell(k, f, 0, "*a"), "nodes(*a)", k.at())),
                  k.land(pred_inst(k, p.l.nodes, k.F(f, 2)), pred_inst(k, p.l.nodes, k.F(f, 3))));
}

void define_two_instance_cases()
{
    // ---- two of one nullable predicate: the counted row ----
    lc("pair22_two_nulls",
       "two empty lists held twice at one call: the counted row and the counted bound of the callee's end",
       [](Kit& k)
       {
           const Pair22 p {p22_kit(k)};
           p22_two_nulls(k, p, p.l.nodes, false);
           pb_has(k, "? (2 * write) : write", 3U, 9U);
       });
    lc("pair22_two_nulls_one_unit", "one empty instance held where two are named: the counted row",
       [](Kit& k)
       {
           const Pair22 p {p22_kit(k)};
           const SrcLoc at {p22_two_nulls(k, p, p.l.nodes, true)};
           k.fail("permission", at, 1U, "",
                  "calls `keep`, which needs `nodes(NULL)` and `nodes(NULL)`, held once each");
       });
    lc("pair22_same_pointer", "`keep(a, a)`: the one counted row",
       [](Kit& k)
       {
           const Pair22 p {p22_kit(k)};
           const SrcLoc at {p22_same_pointer(k, p, p.l.nodes)};
           k.fail("permission", at, 1U, "", "calls `keep`, which needs `nodes(a)` and `nodes(a)`, held once each");
           // `a` may be null: both conjuncts of the row fail, one error each at the one line (the driver keeps one of two identical rendered errors)
           k.expects.back().repeat = 2U;
       });
    lc("pair22_return_two_nulls", "two empty lists handed back: the counted row at the return and the counted bound",
       [](Kit& k)
       {
           p22_give(k, p22_kit(k), 2, false);
       });
    lc("pair22_return_one_unit", "one empty instance where two are promised: the counted row at the return",
       [](Kit& k)
       {
           const SrcLoc at {p22_give(k, p22_kit(k), 1, false)};
           k.fail("permission", at, 1U, "", "held once each");
       });
    lc("pair22_return_third_null", "a third empty instance beside the two handed back: the counted bound",
       [](Kit& k)
       {
           const SrcLoc at {p22_give(k, p22_kit(k), 3, false)};
           k.fail_only("leak", at, 2U, 0U, "may return while it still holds more `nodes`");
       });
    lc("pair22_return_second_null",
       "one list and one null handed back, a second null held: the bound is `write` where the pointers differ",
       [](Kit& k)
       {
           const SrcLoc at {p22_give(k, p22_kit(k), 2, true)};
           k.fail_only("leak", at, 2U, 1U, "may return while it still holds more `nodes`");
       });
    lc("pair22_return_in_loop", "a `return` inside a loop: the counted row stands at its landing too",
       [](Kit& k)
       {
           p22_return_in_loop(k, p22_kit(k), false);
           pb_has(k, "(2 * write) : write))", 2U, 2U);
       });
    lc("pair22_return_in_loop_one_unit", "one empty instance where two are promised at the `return` inside the loop",
       [](Kit& k)
       {
           const SrcLoc at {p22_return_in_loop(k, p22_kit(k), true)};
           k.fail("permission", at, 1U, "", "held once each");
       });
    // ---- two of two different nullable predicates: the pair row lets two null pointers through ----
    lc("pair22_two_predicates", "`nodes(NULL)` and `marks(NULL)` at one call",
       [](Kit& k)
       {
           const Pair22 p {p22_kit(k, true)};
           p22_two_nulls(k, p, p.marks, false);
           pb_has(k, "assert (p_a__0 != p_b__1) || (p_a__0 == null)", 1U, 1U);
           pb_has(k, "assert (null != null) || (null == null)", 1U, 1U);
           pb_has(k, "? (2 * write) : write", 0U, 0U);
       });
    lc("pair22_two_predicates_same_pointer", "`keep(a, a)` of two predicates holding one: the held row of the other",
       [](Kit& k)
       {
           const Pair22 p {p22_kit(k, true)};
           const SrcLoc at {p22_same_pointer(k, p, p.marks)};
           k.fail("permission", at, 1U, "", "calls `keep`, which needs `marks(a)`, which this function does not hold");
       });
    // ---- the strict rows stay ----
    lc("pair22_non_nullable_strict", "two instances of a predicate that does not hold for null: the row `s != t` alone",
       [](Kit& k)
       {
           const Pair22 p {p22_kit(k)};
           Function* f {k.fn("two", k.vd, {{"s", p.l.TP}, {"t", p.l.TP}})};
           k.req(f, k.land(pred_inst(k, p.l.stack, k.F(f, 0)), pred_inst(k, p.l.stack, k.F(f, 1))));
           k.ens(f, k.land(pred_inst(k, p.l.stack, k.F(f, 0)), pred_inst(k, p.l.stack, k.F(f, 1))));
           f->body = k.blk({});
           k.done(f);
           pb_has(k, "? (2 * write) : write", 0U, 0U);
           pb_has(k, "assert p_s__0 != p_t__1", 1U, 1U);
       });
    lc("pair22_three_strict", "three instances keep the strict pair rows: three empty lists fail",
       [](Kit& k)
       {
           const Pair22 p {p22_kit(k)};
           Function* three {k.fn("three", k.vd, {{"a", p.l.SP}, {"b", p.l.SP}, {"c", p.l.SP}})};
           // (null pointers in the callee, so that its body gives the three instances up with no block to free)
           k.req(three, k.land(k.eq(k.F(three, 0), k.nul(p.l.SP)),
                               k.land(k.eq(k.F(three, 1), k.nul(p.l.SP)), k.eq(k.F(three, 2), k.nul(p.l.SP)))));
           k.req(three, k.land(pred_inst(k, p.l.nodes, k.F(three, 0)),
                               k.land(pred_inst(k, p.l.nodes, k.F(three, 1)), pred_inst(k, p.l.nodes, k.F(three, 2)))));
           three->body = k.blk({k.b.unfold_stmt(pred_inst(k, p.l.nodes, k.pn(three->param_var(0))), k.at()),
                                k.b.unfold_stmt(pred_inst(k, p.l.nodes, k.pn(three->param_var(1))), k.at()),
                                k.b.unfold_stmt(pred_inst(k, p.l.nodes, k.pn(three->param_var(2))), k.at())});
           k.done(three);
           Function* f {k.fn("run", k.vd)};
           const Expr* call {k.call(three, {k.nul(p.l.SP), k.nul(p.l.SP), k.nul(p.l.SP)})};
           f->body = k.blk({p22_fold_null(k, p, p.l.nodes), p22_fold_null(k, p, p.l.nodes),
                            p22_fold_null(k, p, p.l.nodes), k.es(call)});
           k.done(f);
           pb_has(k, "? (2 * write) : write", 0U, 0U);
           k.fail_only("permission", call->loc, 3U, 0U, "but they may be the same object");
       });
    // ---- over places ----
    lc("pair22_places", "two lists by reference passed on: the counted row over the two cells and four separation rows",
       [](Kit& k)
       {
           p22_places_call(k, p22_kit(k), false);
           pb_has(k, "? (2 * write) : write", 4U, 20U);
       });
    lc("pair22_places_one_unit", "both lists empty and one instance given up: the counted row at the call",
       [](Kit& k)
       {
           const SrcLoc at {p22_places_call(k, p22_kit(k), true)};
           k.fail("permission", at, 1U, "", "held once each");
       });
    lc("pair22_places_return", "both lists freed and two empty instances folded",
       [](Kit& k)
       {
           p22_places_return(k, p22_kit(k), 2);
       });
    lc("pair22_places_return_one_unit", "one empty instance for two cells: the counted row at the return",
       [](Kit& k)
       {
           const SrcLoc at {p22_places_return(k, p22_kit(k), 1)};
           k.fail("permission", at, 1U, "", "held once each");
       });
    lc("pair22_places_return_third_null",
       "a third empty instance: the counted bound over the snapshots of the two cells",
       [](Kit& k)
       {
           const SrcLoc at {p22_places_return(k, p22_kit(k), 3)};
           k.fail_only("leak", at, 2U, 0U, "may return while it still holds more `nodes`");
       });
    lc("pair22_cross_separation",
       "the first cell lies in the node the second points to: the separation row of the first place against the second instance",
       [](Kit& k)
       {
           const SrcLoc at {p22_cross(k, p22_kit(k))};
           k.fail_only("permission", at, 2U, 0U, "may point to the object that holds `");
       });
    lc("pair22_place_getter",
       "a getter over the plain instance beside a place, in the `requires` and under `cerastes_old_value`",
       [](Kit& k)
       {
           p22_getter(k, p22_kit(k), false);
           // one `old(..)` around the whole application, its guard's read of `*a` included
           pb_has(k, "== old(p_a__0.v_ptr_struct_0_node)", 0U, 0U);
       });
    lc("pair22_place_getter_wrong", "and the value is not the getter's default",
       [](Kit& k)
       {
           p22_getter(k, p22_kit(k), true);
       });
    // ---- check_program ----
    p22_rej("place_two_predicates", "not one more of its predicate",
            [](Kit& k, const Pair22& p, Function* f)
            {
                k.req(f, k.land(k.land(pl_owns(k, f, 0, 0),
                                       k.b.instance(p.l.nodes, p22_cell(k, f, 0, "*a"), "nodes(*a)", k.at())),
                                k.land(pl_owns(k, f, 1, 1),
                                       k.b.instance(p.marks, p22_cell(k, f, 1, "*b"), "marks(*b)", k.at()))));
            });
    p22_rej("place_three", "not one more of its predicate",
            [](Kit& k, const Pair22& p, Function* f)
            {
                k.req(f, p22_three_beside_a_place(k, p, f));
            });
    p22_rej("same_place", "not one more of its predicate",
            [](Kit& k, const Pair22& p, Function* f)
            {
                k.req(f, k.land(k.land(pl_owns(k, f, 0),
                                       k.b.instance(p.l.nodes, p22_cell(k, f, 0, "*a"), "nodes(*a)", k.at())),
                                k.b.instance(p.l.nodes, p22_cell(k, f, 0, "*a"), "nodes(*a)", k.at())));
            });
    p22_rej("lists_places_differ", "the two lists name one place",
            [](Kit& k, const Pair22& p, Function* f)
            {
                k.req(f, p22_both_places(k, p, f));
                k.ens(f,
                      k.land(pl_owns(k, f, 0), k.b.instance(p.l.nodes, p22_cell(k, f, 0, "*a"), "nodes(*a)", k.at())));
            });
    ru("pair22low_place_three", "instances beside an instance over a place at a call",
       [](Kit& k)
       {
           const Pair22 p {p22_kit(k)};
           Function* f {k.fn("f", k.vd, {{"a", k.ptr(p.l.SP)}, {"b", k.ptr(p.l.SP)}, {"m", p.l.SP}, {"n", p.l.SP}})};
           k.req(f, p22_three_beside_a_place(k, p, f));
           f->body = k.blk({});
           k.done(f);
           Function* g {k.fn("g", k.vd, {{"a", k.ptr(p.l.SP)}, {"m", p.l.SP}, {"n", p.l.SP}})};
           g->body = k.blk({k.es(k.call(
               f, {k.pn(g->param_var(0)), k.pn(g->param_var(0)), k.pn(g->param_var(1)), k.pn(g->param_var(2))}))});
           k.done(g);
       });
}

} // namespace
