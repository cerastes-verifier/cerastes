// (included by selftest.cpp) M4.7 session 5, Part N1 (record 0076 items 13 to 16): a user predicate's instance over `*n`, the place of a parameter.  Cases `place_*`: each verifies, its twins fail at the
// row they name; `placerej_*` are the rules of `check_program`.  Built with `ListKit` of selftest_cases51.inc.
namespace {

// The atom `cerastes_owns(*n)` of parameter `k`
const Expr* pl_owns(Kit& k, Function* f, int i = 0, int amount = 0)
{
    return k.b.atom(AtomKind::Owns, k.F(f, i), amount, k.at());
}
// `*n` as a contract reads it
const Expr* pl_cell(Kit& k, Function* f, int i = 0)
{
    return k.b.text(k.deref(k.F(f, i)), "*n");
}
const Expr* pl_inst(Kit& k, const Function* pred, const Expr* arg)
{
    return k.b.instance(pred, arg, pred->c_name + "(*n)", k.at());
}
const Expr* pl_count(Kit& k, const ListKit& l, const Expr* arg)
{
    return k.b.apply(l.count, {arg}, "nodes_count(*n)", k.at());
}

// The `requires` of a by-reference function over `struct node **n`: `owns(*n) && nodes(*n)`, then, when `ens`, the same in the `ensures` with `len(*n) <= old(len(*n))`
void pl_contract(Kit& k, const ListKit& l, Function* f, bool measure, bool shorter = true)
{
    k.req(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
    const Expr* kept {k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f)))};
    if (shorter)
    {
        kept = k.land(
            kept, k.le(pl_count(k, l, pl_cell(k, f)),
                       k.b.old_value(pl_count(k, l, pl_cell(k, f)), "cerastes_old_value(nodes_count(*n))", k.at())));
    }
    k.ens(f, kept);
    if (measure)
    {
        k.dec(f, pl_count(k, l, pl_cell(k, f)));
    }
}

// The places of the twins of the filter by reference (`void filter(struct node **n)`: the nodes whose `x` is not positive are freed).  Modes: 0 verifies; 1 the old value's instance is returned (`*n = NULL`
// after the fold); 2 `free(node)` without `*n = next`; 3 a recursion that leaves the list at `*n` as long as it was; 4 a value of `*n` kept across the call; 5 a second `nodes(NULL)` folded at an empty
// list; 6 the whole list kept aside when `*n` is set to null
struct PlFilter
{
    SrcLoc where;
    SrcLoc atrow;
};

PlFilter pl_filter(Kit& k, int mode)
{
    const ListKit l {list_make(k)};
    Function* fr {heap_free_view(k, k.st(l.S))};
    PlFilter out;
    Function* f {k.fn("filter", k.vd, {{"n", k.ptr(l.SP)}})};
    pl_contract(k, l, f, true);
    Var* node {k.local(f, "node", l.SP)};
    const Var* n {f->param_var(0)};
    Var* next {k.local(f, "next", l.SP)};
    Var* first {k.local(f, "first", l.SP)};
    const Stmt* unfold {k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(node)), k.at())};
    // the keep branch
    std::vector<const Stmt*> keep;
    const Expr* rec_link {k.call(f, {k.mem(k.pn(node), 1)})};
    if (mode == 4)
    {
        keep.push_back(k.decl(first, k.deref(k.pn(n))));
    }
    const Stmt* fnode {k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(node)), k.at())};
    if (mode == 3)
    {
        const Expr* again {k.call(f, {k.pn(n)})};
        out.where = again->loc;
        keep.push_back(fnode);
        keep.push_back(k.es(again));
    }
    else
    {
        keep.push_back(k.es(rec_link));
        keep.push_back(fnode);
        if (mode == 1)
        {
            keep.push_back(k.store(k.pn(n), k.nul(l.SP)));
        }
        if (mode == 4)
        {
            const Stmt* stale {k.chk(k.eq(k.pn(first), k.nul(l.SP)))};
            out.where = stale->loc;
            keep.push_back(stale);
        }
    }
    // the drop branch
    std::vector<const Stmt*> drop;
    drop.push_back(k.decl(next, k.leaf(k.pn(node), 1)));
    const Expr* freed {k.call(fr, {k.pn(node)})};
    drop.push_back(k.es(freed));
    if (mode != 2)
    {
        drop.push_back(k.store(k.pn(n), k.pn(next)));
    }
    const Expr* rec_cell {k.call(f, {k.pn(n)})};
    drop.push_back(k.es(rec_cell));
    if (mode == 2)
    {
        out.where = rec_cell->loc;
    }
    const Stmt* empty_fold {k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(node)), k.at())};
    std::vector<const Stmt*> empty {empty_fold};
    if (mode == 5)
    {
        empty.push_back(k.b.fold_stmt(pred_inst(k, l.nodes, k.nul(l.SP)), k.at()));
    }
    f->body = k.blk({k.decl(node, k.deref(k.pn(n))), unfold,
                     k.iff(k.ne(k.pn(node), k.nul(l.SP)),
                           k.blk({k.iff(k.gt(k.leaf(k.pn(node), 0), k.num(k.i32, "0")), k.blk(keep), k.blk(drop))}),
                           k.blk(empty))});
    k.done(f);
    if (mode == 1 || mode == 5)
    {
        out.where = f->end_loc;
    }
    return out;
}

// `void clear(struct node **n) { *n = NULL; fold nodes(NULL); }`: the list the cell held is kept
SrcLoc pl_clear_keeps_list(Kit& k)
{
    const ListKit l {list_make(k)};
    Function* f {k.fn("clear", k.vd, {{"n", k.ptr(l.SP)}})};
    k.req(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
    k.ens(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
    f->body =
        k.blk({k.store(k.pn(f->param_var(0)), k.nul(l.SP)), k.b.fold_stmt(pred_inst(k, l.nodes, k.nul(l.SP)), k.at())});
    k.done(f);
    return f->end_loc;
}

// `struct stack { struct node *head; }` and a caller that passes `&s->head` to a by-reference callee.  Modes: 0 verifies; 1 the caller does not fold the stack back (permission)
SrcLoc pl_member_addr(Kit& k, int mode)
{
    const ListKit l {list_make(k)};
    Function* f {k.fn("walk", k.vd, {{"n", k.ptr(l.SP)}})};
    pl_contract(k, l, f, false);
    f->body = k.blk({});
    k.done(f);
    Function* c {k.fn("run", k.vd, {{"s", l.TP}})};
    k.req(c, pred_inst(k, l.stack, k.F(c, 0)));
    k.ens(c, pred_inst(k, l.stack, k.F(c, 0)));
    const Var* s {c->param_var(0)};
    const Expr* call {k.call(f, {k.mem(k.pn(s), 0)})};
    std::vector<const Stmt*> body {k.b.unfold_stmt(pred_inst(k, l.stack, k.pn(s)), k.at()), k.es(call),
                                   k.b.fold_stmt(pred_inst(k, l.stack, k.pn(s)), k.at())};
    if (mode == 1)
    {
        body.pop_back();
    }
    c->body = k.blk(body);
    k.done(c);
    return mode == 1 ? c->end_loc : call->loc;
}

// `void self(void)`: a node whose `next` is itself, `&node->next` passed: the cell lies in the block its own value points to (the separation row, `permission`)
SrcLoc pl_self_cell(Kit& k)
{
    const ListKit l {list_make(k)};
    Function* mn {heap_alloc_view(k, "malloc", k.st(l.S), false)};
    Function* ab {k.abort_fn()};
    Function* f {k.fn("walk", k.vd, {{"n", k.ptr(l.SP)}})};
    pl_contract(k, l, f, false, false);
    f->body = k.blk({});
    k.done(f);
    Function* c {k.fn("self", k.vd)};
    Var* node {k.local(c, "node", l.SP)};
    const Expr* call {k.call(f, {k.mem(k.pn(node), 1)})};
    c->body = k.blk({k.decl(node, k.call(mn, {})), k.iff(k.eq(k.pn(node), k.nul(l.SP)), k.blk({k.es(k.call(ab, {}))})),
                     k.lstore(k.pn(node), 0, k.num(k.i32, "0")), k.lstore(k.pn(node), 1, k.pn(node)), k.es(call)});
    k.done(c);
    return call->loc;
}

// The callee of the rejection cases: `void walk(struct node **n)` with the good contract
Function* pl_good(Kit& k, const ListKit& l, const std::string& name = "walk")
{
    Function* f {k.fn(name, k.vd, {{"n", k.ptr(l.SP)}})};
    pl_contract(k, l, f, false, false);
    f->body = k.blk({});
    k.done(f);
    return f;
}

// The create and destroy shapes (record 0076 item 13: the other clause list holds `owns(*n)` alone).  `make(n)` (`owns(*n)`, and `owns(*n) && nodes(*n)`), `destroy(n)`
// (`owns(*n) && nodes(*n)`, and `owns(*n) && *n == NULL`, with the old value of a getter over `*n`) and `run(p)`, which holds the cell alone.  Modes: 0 verifies (`make` then
// `destroy`); 1 `check false` at the start of `make`; 2 after the call of `make`; 3 after the call of `destroy`; 4 `destroy` twice (the second asks an instance no one holds);
// 5 `make` over a cell whose old list the caller holds and `destroy`s only the new one (`leak`)
SrcLoc pl_create_destroy(Kit& k, int mode)
{
    const ListKit l {list_make(k)};
    Function* fr {heap_free_view(k, k.st(l.S))};
    SrcLoc out;
    Function* d {k.fn("dispose", k.vd, {{"m", l.SP}})};
    k.req(d, pred_inst(k, l.nodes, k.F(d, 0)));
    k.dec(d, k.b.apply(l.count, {k.F(d, 0)}, "nodes_count(m)", k.at()));
    const Var* m {d->param_var(0)};
    Var* next {k.local(d, "next", l.SP)};
    d->body = k.blk(
        {k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(m)), k.at()),
         k.iff(k.ne(k.pn(m), k.nul(l.SP)),
               k.blk({k.decl(next, k.leaf(k.pn(m), 1)), k.es(k.call(fr, {k.pn(m)})), k.es(k.call(d, {k.pn(next)}))}))});
    k.done(d);

    Function* mk {k.fn("make", k.vd, {{"n", k.ptr(l.SP)}})};
    k.req(mk, pl_owns(k, mk));
    k.ens(mk, k.land(pl_owns(k, mk), k.land(pl_inst(k, l.nodes, pl_cell(k, mk)),
                                            k.eq(pl_count(k, l, pl_cell(k, mk)), k.num(k.i32, "0")))));
    std::vector<const Stmt*> made;
    if (mode == 1)
    {
        const Stmt* s {k.chk(k.no())};
        out = s->loc;
        made.push_back(s);
    }
    made.push_back(k.store(k.pn(mk->param_var(0)), k.nul(l.SP)));
    made.push_back(k.b.fold_stmt(pred_inst(k, l.nodes, k.nul(l.SP)), k.at()));
    mk->body = k.blk(made);
    k.done(mk);

    Function* ds {k.fn("destroy", k.vd, {{"n", k.ptr(l.SP)}})};
    k.req(ds, k.land(pl_owns(k, ds), pl_inst(k, l.nodes, pl_cell(k, ds))));
    k.ens(ds, k.land(pl_owns(k, ds), k.land(k.eq(pl_cell(k, ds), k.nul(l.SP)),
                                            k.ge_c(k.b.old_value(pl_count(k, l, pl_cell(k, ds)),
                                                                 "cerastes_old_value(nodes_count(*n))", k.at()),
                                                   k.i32, "0"))));
    Var* kept {k.local(ds, "kept", l.SP)};
    ds->body = k.blk({k.decl(kept, k.deref(k.pn(ds->param_var(0)))), k.es(k.call(d, {k.pn(kept)})),
                      k.store(k.pn(ds->param_var(0)), k.nul(l.SP))});
    k.done(ds);

    Function* r {k.fn("run", k.vd, {{"p", k.ptr(l.SP)}})};
    if (mode == 5)
    {
        k.req(r, k.land(pl_owns(k, r), pl_inst(k, l.nodes, pl_cell(k, r))));
    }
    else
    {
        k.req(r, pl_owns(k, r));
    }
    k.ens(r, pl_owns(k, r));
    const Var* p {r->param_var(0)};
    std::vector<const Stmt*> ran;
    ran.push_back(k.es(k.call(mk, {k.pn(p)})));
    if (mode == 2)
    {
        const Stmt* s {k.chk(k.no())};
        out = s->loc;
        ran.push_back(s);
    }
    ran.push_back(k.es(k.call(ds, {k.pn(p)})));
    if (mode == 3)
    {
        const Stmt* s {k.chk(k.no())};
        out = s->loc;
        ran.push_back(s);
    }
    if (mode == 4)
    {
        const Expr* again {k.call(ds, {k.pn(p)})};
        out = again->loc;
        ran.push_back(k.es(again));
    }
    r->body = k.blk(ran);
    k.done(r);
    if (mode == 5)
    {
        out = r->end_loc;
    }
    return out;
}

// A rejected contract over `struct node **n` (and `m`), written by `make`
void pl_rej(const std::string& name, const std::string& must, std::function<void(Kit&, const ListKit&, Function*)> make)
{
    rc("placerej_" + name, must,
       [=](Kit& k)
       {
           const ListKit l {list_make(k)};
           Function* f {k.fn("f", k.vd, {{"n", k.ptr(l.SP)}, {"m", k.ptr(l.SP)}})};
           make(k, l, f);
           if (f->body == nullptr)
           {
               f->body = k.blk({});
           }
           k.done(f);
       });
}

void define_place_instance_cases()
{
    lc("place_instance_filter",
       "a filter over `struct node **` with `owns(*n) && nodes(*n)`, a count measure over `*n` and `len(*n) <= old(len(*n))`: the recursion passes `&node->next` and `n`; every row holds",
       [](Kit& k)
       {
           pl_filter(k, 0);
       });
    lc("place_instance_old_value_returned",
       "`*n = NULL` after `fold nodes(node)`: the instance the cell then holds is not held at the return (permission)",
       [](Kit& k)
       {
           k.fail("permission", pl_filter(k, 1).where, 1U, "",
                  "`nodes(*n)` on return, but this function does not hold it");
       });
    lc("place_instance_free_without_store",
       "`free(node)` without `*n = next`: the recursive call asks the instance of the freed value (permission)",
       [](Kit& k)
       {
           k.fail("permission", pl_filter(k, 2).where, 1U, "",
                  "which needs `nodes(*n)`, which this function does not hold");
       });
    lc("place_instance_no_shorten",
       "the keep branch folds the node and recurses on `n`: the list at `*n` is as long as it was (termination)",
       [](Kit& k)
       {
           k.fail("termination", pl_filter(k, 3).where);
       });
    lc("place_instance_stale_read",
       "a value of `*n` read before the recursive call on `&node->next` is not the cell's afterwards (check)",
       [](Kit& k)
       {
           k.fail("check", pl_filter(k, 4).where);
       });
    lc("place_instance_second_null_unit",
       "a second `nodes(NULL)` folded at an empty list is not exempted by the one the `ensures` hands back (leak)",
       [](Kit& k)
       {
           k.fail("leak", pl_filter(k, 5).where, 1U, "", "may return while it still holds a second `nodes`");
       });
    lc("place_instance_leak_old_list",
       "the cell is set to null and the list it held is kept: the exemption is the value at the return (leak); when the old list is empty its unit is a second `nodes(NULL)`",
       [](Kit& k)
       {
           const SrcLoc w {pl_clear_keeps_list(k)};
           k.fail("leak", w, 1U, "", "may return while it still holds a `nodes` that its `ensures` does not hand back");
           k.fail("leak", w, 1U, "", "may return while it still holds a second `nodes`");
       });
    lc("place_instance_member_addr", "a caller passes `&s->head` to a callee with an instance over `*n`: verified",
       [](Kit& k)
       {
           pl_member_addr(k, 0);
       });
    lc("place_instance_member_addr_not_refolded",
       "the same without the fold of the stack: its instance is not held (permission)",
       [](Kit& k)
       {
           k.fail("permission", pl_member_addr(k, 1), 1U, "", "on return, but this function does not hold it");
       });
    lc("place_instance_self_cell",
       "`node->next = node; walk(&node->next)`: the separation row (permission) fails at the call",
       [](Kit& k)
       {
           k.fail("permission", pl_self_cell(k), 1U, "", "may point to the object that holds it");
       });

    lc("place_instance_create_destroy",
       "a create (`requires(owns(*n))`, `ensures(owns(*n) && nodes(*n))`) and a destroy (`requires(owns(*n) && nodes(*n))`, `ensures(owns(*n) && *n == NULL)`, the old value of a getter over `*n`): each has `owns(*n)` alone in one list, and a caller that holds the cell alone calls both",
       [](Kit& k)
       {
           pl_create_destroy(k, 0);
       });
    lc("place_instance_create_entry_false",
       "`check false` at the start of the create: its `requires` of `owns(*n)` alone is feasible (check)",
       [](Kit& k)
       {
           k.fail("check", pl_create_destroy(k, 1));
       });
    lc("place_instance_create_after_false",
       "`check false` in the caller after the call of the create: what it gives back is feasible (check)",
       [](Kit& k)
       {
           k.fail("check", pl_create_destroy(k, 2));
       });
    lc("place_instance_destroy_after_false",
       "`check false` in the caller after the call of the destroy: what it gives back is feasible (check)",
       [](Kit& k)
       {
           k.fail("check", pl_create_destroy(k, 3));
       });
    lc("place_instance_destroy_twice",
       "the caller calls the destroy again: it holds no instance of the cell's value any more (permission)",
       [](Kit& k)
       {
           k.fail("permission", pl_create_destroy(k, 4), 1U, "",
                  "which needs `nodes(*p)`, which this function does not hold");
       });
    lc("place_instance_create_over_old_list",
       "the create over a cell whose old list the caller holds: the old list stays with the caller (leak)",
       [](Kit& k)
       {
           k.fail("leak", pl_create_destroy(k, 5), 1U, "",
                  "may return while it still holds a `nodes` that its `ensures` does not hand back");
       });

    pl_rej("loaded", "neither a pointer parameter",
           [](Kit& k, const ListKit& l, Function* f)
           {
               // a member of a parameter: `nodes(s->head)`
               Function* g {k.fn("g", k.vd, {{"s", l.TP}})};
               k.req(g, k.b.instance(l.nodes, k.leaf(k.F(g, 0), 0), "nodes(s->head)", k.at()));
               g->body = k.blk({});
               k.done(g);
               static_cast<void>(f);
           });
    pl_rej("second_load", "neither a pointer parameter",
           [](Kit& k, const ListKit& l, Function* f)
           {
               static_cast<void>(f);
               Function* g {k.fn("g", k.vd, {{"pp", k.ptr(k.ptr(l.SP))}})};
               k.req(g, k.b.instance(l.nodes, k.deref(k.deref(k.F(g, 0))), "nodes(**pp)", k.at()));
               g->body = k.blk({});
               k.done(g);
           });
    pl_rej("list_predicate", "neither a pointer parameter",
           [](Kit& k, const ListKit& l, Function* f)
           {
               l.nodes->list_predicate = true;
               k.req(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
           });
    pl_rej("no_atom", "without an unguarded `owns`",
           [](Kit& k, const ListKit& l, Function* f)
           {
               k.req(f, pl_inst(k, l.nodes, pl_cell(k, f)));
           });
    pl_rej("atom_after", "without an unguarded `owns`",
           [](Kit& k, const ListKit& l, Function* f)
           {
               const Expr* i {pl_inst(k, l.nodes, pl_cell(k, f))};
               k.req(f, k.land(i, pl_owns(k, f)));
           });
    pl_rej("ensures_without_atom", "without an unguarded `owns`",
           [](Kit& k, const ListKit& l, Function* f)
           {
               k.req(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
               k.ens(f, pl_inst(k, l.nodes, pl_cell(k, f)));
           });
    // the list without an instance holds `owns(*n)` of the other list's place alone (record 0076 item 13): every other form there is an atom beside an instance
    pl_rej("alone_reads", "an atom beside an instance",
           [](Kit& k, const ListKit& l, Function* f)
           {
               const Expr* reads {k.b.atom(AtomKind::Reads, k.F(f, 0), 0, k.at())};
               k.req(f, reads);
               k.ens(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
           });
    pl_rej("alone_guarded", "an atom beside an instance",
           [](Kit& k, const ListKit& l, Function* f)
           {
               k.req(f, k.lor(k.eq(k.F(f, 1), k.nul(k.ptr(l.SP))), pl_owns(k, f)));
               k.ens(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
           });
    pl_rej("alone_other_param", "an atom beside an instance",
           [](Kit& k, const ListKit& l, Function* f)
           {
               k.req(f, pl_owns(k, f, 1));
               k.ens(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
           });
    pl_rej("alone_other_atom", "an atom beside an instance",
           [](Kit& k, const ListKit& l, Function* f)
           {
               k.req(f, k.land(pl_owns(k, f), pl_owns(k, f, 1)));
               k.ens(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
           });
    pl_rej("alone_twice", "a second `owns` of the place",
           [](Kit& k, const ListKit& l, Function* f)
           {
               k.req(f, k.land(pl_owns(k, f), pl_owns(k, f, 0, 1)));
               k.ens(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
           });
    pl_rej("alone_beside_plain_instance", "an atom beside an instance",
           [](Kit& k, const ListKit& l, Function* f)
           {
               Function* g {k.fn("g", k.vd, {{"n", k.ptr(l.SP)}, {"c", l.SP}})};
               k.req(g, k.land(pl_owns(k, g), pred_inst(k, l.nodes, k.F(g, 1))));
               k.ens(g, k.land(pl_owns(k, g), pl_inst(k, l.nodes, pl_cell(k, g))));
               g->body = k.blk({});
               k.done(g);
               static_cast<void>(f);
           });
    pl_rej("alone_beside_result_instance", "an atom beside an instance",
           [](Kit& k, const ListKit& l, Function* f)
           {
               Function* g {k.fn("g", l.SP, {{"n", k.ptr(l.SP)}})};
               k.req(g, k.land(pl_owns(k, g), pl_inst(k, l.nodes, pl_cell(k, g))));
               k.ens(g, k.land(pl_owns(k, g), pred_inst(k, l.nodes, k.R(g))));
               g->body = k.blk({k.ret(k.nul(l.SP))});
               k.done(g);
               static_cast<void>(f);
           });
    pl_rej("alone_getter", "is a pointer the callee's `reads` names",
           [](Kit& k, const ListKit& l, Function* f)
           {
               k.req(f, k.land(pl_owns(k, f), k.ge_c(pl_count(k, l, pl_cell(k, f)), k.i32, "0")));
               k.ens(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
           });
    pl_rej("atom_guarded", "without an unguarded `owns`",
           [](Kit& k, const ListKit& l, Function* f)
           {
               const Expr* guarded {k.lor(k.eq(k.F(f, 1), k.nul(k.ptr(l.SP))), pl_owns(k, f))};
               k.req(f, k.land(guarded, pl_inst(k, l.nodes, pl_cell(k, f))));
           });
    pl_rej("reads_atom", "without an unguarded `owns`",
           [](Kit& k, const ListKit& l, Function* f)
           {
               const Expr* reads {k.b.atom(AtomKind::Reads, k.F(f, 0), 0, k.at())};
               k.req(f, k.land(reads, pl_inst(k, l.nodes, pl_cell(k, f))));
           });
    pl_rej("other_atom", "an atom beside an instance",
           [](Kit& k, const ListKit& l, Function* f)
           {
               k.req(f, k.land(pl_owns(k, f, 1), k.land(pl_owns(k, f, 0, 1), pl_inst(k, l.nodes, pl_cell(k, f)))));
           });
    pl_rej("owns_twice", "a second `owns` of the place",
           [](Kit& k, const ListKit& l, Function* f)
           {
               k.req(f, k.land(pl_owns(k, f), k.land(pl_owns(k, f, 0, 1), pl_inst(k, l.nodes, pl_cell(k, f)))));
           });
    pl_rej("other_param", "without an unguarded `owns`",
           [](Kit& k, const ListKit& l, Function* f)
           {
               k.req(f, k.land(pl_owns(k, f, 1), pl_inst(k, l.nodes, pl_cell(k, f))));
           });
    pl_rej("marked_param", "marked or `restrict`",
           [](Kit& k, const ListKit& l, Function* f)
           {
               f->params[0U].is_restrict = true;
               k.req(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
           });
    pl_rej("second_instance", "a second instance beside an instance over a place",
           [](Kit& k, const ListKit& l, Function* f)
           {
               k.req(f, k.land(pl_owns(k, f), k.land(pl_inst(k, l.nodes, pl_cell(k, f)),
                                                     k.b.instance(l.nodes, k.deref(k.F(f, 1)), "nodes(*m)", k.at()))));
           });
    pl_rej("loop_invariant", "not a pointer variable",
           [](Kit& k, const ListKit& l, Function* f)
           {
               k.req(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
               k.ens(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
               const Expr* inv {k.b.instance(l.nodes, k.deref(k.pv(f, 0)), "nodes(*n)", k.at())};
               f->body = k.blk({k.whl(k.no(), {k.cl(inv)}, {k.cl(k.num(k.i32, "0"))}, k.blk({}))});
           });
    pl_rej("fold", "not a pointer variable",
           [](Kit& k, const ListKit& l, Function* f)
           {
               k.req(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
               k.ens(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
               f->body =
                   k.blk({k.b.fold_stmt(k.b.instance(l.nodes, k.deref(k.pv(f, 0)), "nodes(*n)", k.at()), k.at())});
           });
    pl_rej("apply_without_the_instance", "is a pointer the callee's `reads` names",
           [](Kit& k, const ListKit& l, Function* f)
           {
               k.req(f, k.land(pl_owns(k, f), k.ge_c(pl_count(k, l, pl_cell(k, f)), k.i32, "0")));
           });
    pl_rej("old_value_without_the_instance", "not a bare parameter",
           [](Kit& k, const ListKit& l, Function* f)
           {
               k.req(f, pl_owns(k, f));
               k.ens(f,
                     k.land(pl_owns(k, f), k.land(pl_inst(k, l.nodes, pl_cell(k, f)),
                                                  k.eq(pl_count(k, l, pl_cell(k, f)),
                                                       k.b.old_value(pl_count(k, l, pl_cell(k, f)), "old", k.at())))));
           });
    // the two lists name one place (record 0076 item 13): beside a list with the pair over `*n` the other holds that pair, `owns(*n)` alone, or no instance
    pl_rej("lists_other_place", "the two lists name one place",
           [](Kit& k, const ListKit& l, Function* f)
           {
               k.req(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
               k.ens(f, k.land(pl_owns(k, f, 1), pl_inst(k, l.nodes, pl_cell(k, f, 1))));
           });
    pl_rej("lists_other_predicate", "the two lists name one place",
           [](Kit& k, const ListKit& l, Function* f)
           {
               Function* other {pred_make(k, "other", l.SP)};
               predbody_nullable(other);
               k.req(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
               k.ens(f, k.land(pl_owns(k, f), pl_inst(k, other, pl_cell(k, f))));
           });
    pl_rej("lists_plain_in_ensures", "the two lists name one place",
           [](Kit& k, const ListKit& l, Function* f)
           {
               Function* g {k.fn("g", k.vd, {{"n", k.ptr(l.SP)}, {"c", l.SP}})};
               k.req(g, k.land(pl_owns(k, g), pl_inst(k, l.nodes, pl_cell(k, g))));
               k.ens(g, pred_inst(k, l.nodes, k.F(g, 1)));
               g->body = k.blk({});
               k.done(g);
               static_cast<void>(f);
           });
    pl_rej("lists_plain_in_requires", "the two lists name one place",
           [](Kit& k, const ListKit& l, Function* f)
           {
               Function* g {k.fn("g", k.vd, {{"n", k.ptr(l.SP)}, {"c", l.SP}})};
               k.req(g, pred_inst(k, l.nodes, k.F(g, 1)));
               k.ens(g, k.land(pl_owns(k, g), pl_inst(k, l.nodes, pl_cell(k, g))));
               g->body = k.blk({});
               k.done(g);
               static_cast<void>(f);
           });
    pl_rej("lists_result_in_ensures", "the two lists name one place",
           [](Kit& k, const ListKit& l, Function* f)
           {
               Function* g {k.fn("g", l.SP, {{"n", k.ptr(l.SP)}})};
               k.req(g, k.land(pl_owns(k, g), pl_inst(k, l.nodes, pl_cell(k, g))));
               k.ens(g, pred_inst(k, l.nodes, k.R(g)));
               g->body = k.blk({k.ret(k.nul(l.SP))});
               k.done(g);
               static_cast<void>(f);
           });
    // beside an instance over a place a getter is applied to `*n` alone, and a plain instance's list takes no getter over a place (record 0076 item 13)
    const auto getter_case = [](const std::string& name, const std::string& must, int mode)
    {
        rc("placerej_" + name, must,
           [mode](Kit& k)
           {
               const ListKit l {list_make(k)};
               Function* g {k.fn("g", k.vd, {{"n", k.ptr(l.SP)}, {"a", l.SP}})};
               const Expr* pair {k.land(pl_owns(k, g), pl_inst(k, l.nodes, pl_cell(k, g)))};
               const Expr* other {k.ge_c(pl_count(k, l, k.F(g, 1)), k.i32, "0")};
               if (mode == 0)
               {
                   k.req(g, k.land(pair, other));
                   k.ens(g, pair);
               }
               else if (mode == 1)
               {
                   k.req(g, pair);
                   k.ens(g, k.land(pair, k.ge_c(k.b.old_value(pl_count(k, l, k.F(g, 1)),
                                                              "cerastes_old_value(nodes_count(a))", k.at()),
                                                k.i32, "0")));
               }
               else if (mode == 2)
               {
                   k.req(g, pair);
                   k.ens(g, pair);
                   k.dec(g, pl_count(k, l, k.F(g, 1)));
               }
               else
               {
                   k.req(g,
                         k.land(pred_inst(k, l.nodes, k.F(g, 1)), k.ge_c(pl_count(k, l, pl_cell(k, g)), k.i32, "0")));
               }
               g->body = k.blk({});
               k.done(g);
           });
    };
    getter_case("getter_beside_place", "beside an instance over a place", 0);
    getter_case("old_value_getter_beside_place", "beside an instance over a place", 1);
    // (a measure over `a` is refused by the measure's own rule first: no plain instance is held)
    getter_case("measure_getter_beside_place", "an application of a `pure` function outside", 2);
    getter_case("place_getter_beside_plain", "is a pointer the callee's `reads` names", 3);
    rc("placerej_member_addr_plain_param", "neither a constant nor an unmarked variable",
       [](Kit& k)
       {
           const ListKit l {list_make(k)};
           Function* g {k.fn("g", k.vd, {{"n", k.ptr(k.ptr(k.st(l.S)))}})};
           k.req(g, pred_inst(k, l.stack, k.F(g, 0)));
           static_cast<void>(g);
           Function* plain {k.fn("plain", k.vd, {{"n", k.ptr(l.SP)}})};
           Function* take {k.fn("take", k.vd, {{"c", l.SP}})};
           k.req(take, pred_inst(k, l.nodes, k.F(take, 0)));
           take->body = k.blk({});
           k.done(take);
           plain->body = k.blk({});
           k.done(plain);
           Function* c {k.fn("run", k.vd, {{"v", l.SP}})};
           c->body = k.blk({k.es(k.call(take, {k.mem(k.pn(c->param_var(0)), 1)}))});
           k.done(c);
       });
    rc("placerej_addr_of_local", "neither a constant nor an unmarked variable",
       [](Kit& k)
       {
           const ListKit l {list_make(k)};
           Function* f {pl_good(k, l)};
           Function* c {k.fn("run", k.vd, {{"v", l.SP}})};
           Var* x {k.local(c, "x", l.SP)};
           x->address_taken = true;
           c->body = k.blkc({k.decl(x, k.pn(c->param_var(0))), k.es(k.call(f, {k.addr(x)}))});
           k.done(c);
       });
}
} // namespace
