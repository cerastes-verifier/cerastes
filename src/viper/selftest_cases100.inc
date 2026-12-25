// (included by selftest.cpp) S13 Part F, record 0073 item 17: the fold on demand closes every open node below the one handed over.  `open_nodes` counts the nodes a function can have open and the depth `d` of a
// hand-over is that number, capped by the most links a node predicate it can reach has.  `s13f_*` cases: with `d` == 1 the text of items 8 and 14; the nested block (its head, its place, the order (C1) of the
// links' rows), the caps, the texts, the separation rows of the block sites at every level (C2) and of a nested node's payloads, the literal `NULL`, a loop, a mutual pair; the twins that fail.
namespace {

// A node of `links` owning members of itself: `struct node { int x; struct node *next; }` (one link, the list's own kit) or `struct t { int x; struct t *a, *b, ...; }`, its node predicate, malloc, free, abort
struct Deep
{
    StructType* S {nullptr};
    Type SP;
    Function* P {nullptr};
    Function* mn {nullptr};
    Function* frn {nullptr};
    Function* ab {nullptr};
    std::string noun;
};

Deep deep_kit(Kit& k, size_t links)
{
    Deep r;
    if (links == 1U)
    {
        r.S = list_node(k);
        r.P = list_pred(k, r.S);
        r.noun = "list";
    }
    else
    {
        r.S = k.strukt("node", {{"x", k.i32}});
        const char* names[] {"a", "b", "c", "d"};
        for (size_t i {0U}; i < links; ++i)
        {
            k.prog.add_member(r.S, names[i], k.ptr(k.st(r.S)), k.at());
            r.S->members.back().owning = true;
        }
        r.P = pred_make(k, "node", k.ptr(k.st(r.S)));
        r.P->pbody.nullable = true;
        for (size_t i {0U}; i < links; ++i)
        {
            predbody_nest(r.P, r.P, static_cast<int>(i) + 1);
        }
        r.P->list_predicate = true;
        r.noun = "tree";
    }
    r.SP = k.ptr(k.st(r.S));
    r.mn = heap_alloc_view(k, "malloc", k.st(r.S), false);
    r.frn = heap_free_view(k, k.st(r.S));
    r.ab = k.abort_fn();
    return r;
}

const Expr* deep_inst(Kit& k, const Deep& d, const Expr* arg, const char* name)
{
    return pred_inst(k, d.P, k.b.text(arg, name));
}

const Stmt* deep_unfold(Kit& k, const Deep& d, const Var* v)
{
    return k.b.unfold_stmt(pred_inst(k, d.P, k.pn(v)), k.at(), true);
}

// `void <name>(T *n) requires P(n) ensures P(n) { T *p = NULL; p = NULL; ...; unfold P(p) }`, the inserted unfold: `p` has `defs` definitions, so the function can have `defs` nodes open.  Nothing is opened
// (`p` is null), so the nested blocks are dead code: these cases are about the text
Function* deep_count_fn(Kit& k, const Deep& d, size_t defs, const std::string& name = "f")
{
    Function* f {k.fn(name, k.vd, {{"n", d.SP}})};
    k.req(f, deep_inst(k, d, k.F(f, 0), "n"));
    k.ens(f, deep_inst(k, d, k.F(f, 0), "n"));
    Var* p {k.local(f, "p", d.SP)};
    std::vector<const Stmt*> body {k.decl(p, k.nul(d.SP))};
    for (size_t i {1U}; i < defs; ++i)
    {
        body.push_back(k.asg(p, k.nul(d.SP)));
    }
    body.push_back(deep_unfold(k, d, p));
    f->body = k.blk(body);
    k.done(f);
    return f;
}

// the held row of the last level of a hand-over of `n` with depth `levels` over a node with the link `link`: the path goes `levels` times through it
std::string deep_last_row(const Deep& d, const std::string& who, const std::string& link, size_t levels)
{
    std::string path {"n"};
    for (size_t i {0U}; i < levels; ++i)
    {
        path += "->" + link;
    }
    return who + " without holding the " + d.noun + " `" + path + "` owns: cerastes folds " + std::to_string(levels) +
           " nodes back here, write `CERASTES_FOLD` for the nodes beyond";
}

// `p` blocks: the nested guards of the emitted text, one `if (((((` each
void deep_blocks(Kit& k, size_t n)
{
    pb_has(k, "if (((((", n, n);
}

// The list programs that are run: `void f(T *n) requires P(n) && n != NULL ensures P(n)` opens `n` and its successor `m`.  `mode`: 0 writes `m->x` (verifies); 1 links a new node whose value is never written
// (`uninitialized` in the nested block); 2 frees `m` and leaves `n->next` dangling; 3 makes `m->next` point back to `n`; 4 opens a third node `o` too (verifies, depth 3); 5 writes a `fold` of `n` and no
// other (a written fold is one node deep, question 1204)
SrcLoc deep_open_program(Kit& k, int mode, Function** out = nullptr)
{
    const Deep d {deep_kit(k, 1U)};
    Function* f {k.fn("f", k.vd, {{"n", d.SP}})};
    if (out != nullptr)
    {
        *out = f;
    }
    k.req(f, deep_inst(k, d, k.F(f, 0), "n"));
    k.req(f, k.ne(k.F(f, 0), k.nul(d.SP)));
    k.ens(f, deep_inst(k, d, k.F(f, 0), "n"));
    const Var* n {f->param_var(0)};
    Var* m {k.local(f, "m", d.SP)};
    Var* o {k.local(f, "o", d.SP)};
    std::vector<const Stmt*> body {deep_unfold(k, d, n)};
    SrcLoc where;
    if (mode == 1)
    {
        body.push_back(k.decl(m, k.call(d.mn, {})));
        body.push_back(k.iff(k.eq(k.pn(m), k.nul(d.SP)), k.blk({k.es(k.call(d.ab, {}))})));
        body.push_back(k.lstore(k.pn(m), 1, k.leaf(k.pn(n), 1)));
        body.push_back(k.lstore(k.pn(n), 1, k.pn(m)));
    }
    else
    {
        body.push_back(k.decl(m, k.leaf(k.pn(n), 1)));
        body.push_back(deep_unfold(k, d, m));
        std::vector<const Stmt*> in;
        if (mode == 2)
        {
            in.push_back(k.es(k.call(d.frn, {k.pn(m)})));
        }
        else
        {
            in.push_back(k.lstore(k.pn(m), 0, k.num(k.i32, "1")));
        }
        if (mode == 3)
        {
            in.push_back(k.lstore(k.pn(m), 1, k.pn(n)));
        }
        if (mode == 4)
        {
            in.push_back(k.decl(o, k.leaf(k.pn(m), 1)));
            in.push_back(deep_unfold(k, d, o));
        }
        body.push_back(k.iff(k.ne(k.pn(m), k.nul(d.SP)), k.blk(in)));
    }
    if (mode == 5)
    {
        const Stmt* s {k.b.fold_stmt(pred_inst(k, d.P, k.pn(n)), k.at(), false)};
        where = s->loc;
        body.push_back(s);
    }
    f->body = k.blk(body);
    k.done(f);
    if (mode != 5)
    {
        where = f->end_loc;
    }
    return where;
}

// `void take(T *h, T *x)` with `requires P(h) && owns_block(x) && P(x->next) && x->next == NULL` (a list handed over beside a node by its block site; the value clause so that the node comes back without
// a list behind it), its body empty; the caller `run(T *h)` opens `h` and `h->next` and passes either `h->next` itself (`same`, the (C2) row fails: the node would be folded away) or a new node (verifies)
SrcLoc deep_site_program(Kit& k, bool same)
{
    const Deep d {deep_kit(k, 1U)};
    const auto contract = [&](Function* g, bool ens)
    {
        // the unit over the loaded leaf `x->next` stands right behind the block site of its root, as the reader writes it
        const Expr* c {k.land(k.land(k.land(deep_inst(k, d, k.F(g, 0), "h"),
                                            k.b.atom(AtomKind::OwnsBlock, k.b.text(k.F(g, 1), "x"), -1, k.at())),
                                     pred_inst(k, d.P, k.b.text(k.deref(k.mem(k.F(g, 1), 1)), "x->next"))),
                              k.eq(k.leaf(k.F(g, 1), 1), k.nul(d.SP)))};
        if (ens)
        {
            k.ens(g, c);
        }
        else
        {
            k.req(g, c);
        }
    };
    Function* take {k.fn("take", k.vd, {{"h", d.SP}, {"x", d.SP}})};
    contract(take, false);
    contract(take, true);
    take->body = k.blk({});
    k.done(take);
    Function* run {k.fn("run", k.vd, {{"h", d.SP}})};
    k.req(run, deep_inst(k, d, k.F(run, 0), "h"));
    k.req(run, k.ne(k.F(run, 0), k.nul(d.SP)));
    k.ens(run, deep_inst(k, d, k.F(run, 0), "h"));
    const Var* h {run->param_var(0)};
    Var* m {k.local(run, "m", d.SP)};
    Var* x {k.local(run, "x", d.SP)};
    std::vector<const Stmt*> body {deep_unfold(k, d, h), k.decl(m, k.leaf(k.pn(h), 1))};
    const Expr* call {nullptr};
    if (same)
    {
        call = k.call(take, {k.pn(h), k.pn(m)});
        body.push_back(
            k.iff(k.ne(k.pn(m), k.nul(d.SP)),
                  k.blk({deep_unfold(k, d, m), k.iff(k.eq(k.leaf(k.pn(m), 1), k.nul(d.SP)), k.blk({k.es(call)}))})));
    }
    else
    {
        call = k.call(take, {k.pn(h), k.pn(x)});
        body.push_back(
            k.iff(k.ne(k.pn(m), k.nul(d.SP)), k.blk({deep_unfold(k, d, m), k.lstore(k.pn(m), 0, k.num(k.i32, "1"))})));
        body.push_back(k.decl(x, k.call(d.mn, {})));
        body.push_back(k.iff(k.eq(k.pn(x), k.nul(d.SP)), k.blk({k.es(k.call(d.ab, {}))})));
        body.push_back(k.lstore(k.pn(x), 0, k.num(k.i32, "0")));
        body.push_back(k.lstore(k.pn(x), 1, k.nul(d.SP)));
        body.push_back(k.es(call));
        body.push_back(deep_unfold(k, d, x));
        body.push_back(k.es(k.call(d.frn, {k.pn(x)})));
    }
    run->body = k.blk(body);
    k.done(run);
    return call->loc;
}

// The same over the PAYLOAD of the second node: `take(struct entry *h, struct record *r)` with `requires P(h) && owns_block(r)`; `run(h)` opens `h` and `h->next` and passes `h->next->rec` (`same`) or a new
// record
SrcLoc deep_payload_program(Kit& k, bool same)
{
    StructType* R {pay_record(k)};
    const PayNode n {pay_node(k, {{"rec", k.st(R)}})};
    const Type RP {k.ptr(k.st(R))};
    Function* mr {heap_alloc_view(k, "malloc", k.st(R), false)};
    Function* frr {heap_free_view(k, k.st(R))};
    Function* take {k.fn("take", k.vd, {{"h", n.SP}, {"r", RP}})};
    const auto contract = [&]()
    {
        return k.land(pay_inst(k, n, k.F(take, 0), "h"),
                      k.b.atom(AtomKind::OwnsBlock, k.b.text(k.F(take, 1), "r"), -1, k.at()));
    };
    k.req(take, contract());
    k.ens(take, contract());
    take->body = k.blk({});
    k.done(take);
    Function* run {k.fn("run", k.vd, {{"h", n.SP}})};
    k.req(run, pay_inst(k, n, k.F(run, 0), "h"));
    k.req(run, k.ne(k.F(run, 0), k.nul(n.SP)));
    k.ens(run, pay_inst(k, n, k.F(run, 0), "h"));
    const Var* h {run->param_var(0)};
    Var* m {k.local(run, "m", n.SP)};
    Var* r {k.local(run, "r", RP)};
    const auto open = [&](const Var* v)
    {
        return k.b.unfold_stmt(pred_inst(k, n.P, k.pn(v)), k.at(), true);
    };
    std::vector<const Stmt*> body {open(h), k.decl(m, k.leaf(k.pn(h), n.link))};
    const Expr* call {nullptr};
    if (same)
    {
        call = k.call(take, {k.pn(h), k.pn(r)});
        body.push_back(
            k.iff(k.ne(k.pn(m), k.nul(n.SP)), k.blk({open(m), k.decl(r, k.leaf(k.pn(m), n.member[0U])),
                                                     k.iff(k.ne(k.pn(r), k.nul(RP)), k.blk({k.es(call)}))})));
    }
    else
    {
        call = k.call(take, {k.pn(h), k.pn(r)});
        body.push_back(k.iff(k.ne(k.pn(m), k.nul(n.SP)), k.blk({open(m)})));
        body.push_back(k.decl(r, k.call(mr, {})));
        body.push_back(k.iff(k.eq(k.pn(r), k.nul(RP)), k.blk({k.es(k.call(n.ab, {}))})));
        body.push_back(k.lstore(k.pn(r), 0, k.num(k.i32, "0")));
        body.push_back(k.lstore(k.pn(r), 1, k.num(k.i32, "0")));
        body.push_back(k.es(call));
        body.push_back(k.es(k.call(frr, {k.pn(r)})));
    }
    run->body = k.blk(body);
    k.done(run);
    return call->loc;
}

// The same at a `return`: `T *ret(T *h)` with `ensures P(h) && owns_block(r) && P(r->next)` returns a node it must not give away: `h->next` itself (`payload` false), or with `payload` the record of the
// second node (`struct record *ret(struct entry *h)`, `ensures P(h) && owns_block(r)`).  The nested block at the return would fold it away: the (C2) row fails, with the note at the `ensures`.  `note`
// receives the line of that clause
SrcLoc deep_return_program(Kit& k, bool payload, int& note)
{
    if (payload)
    {
        StructType* R {pay_record(k)};
        const PayNode n {pay_node(k, {{"rec", k.st(R)}})};
        const Type RP {k.ptr(k.st(R))};
        Function* f {k.fn("ret", RP, {{"h", n.SP}})};
        k.req(f, pay_inst(k, n, k.F(f, 0), "h"));
        k.req(f, k.ne(k.F(f, 0), k.nul(n.SP)));
        k.ens(f,
              k.land(pay_inst(k, n, k.F(f, 0), "h"), k.b.atom(AtomKind::OwnsBlock, k.b.text(k.R(f), "r"), -1, k.at())));
        note = f->ensures_.back().loc.line;
        const Var* h {f->param_var(0)};
        Var* m {k.local(f, "m", n.SP)};
        Var* r {k.local(f, "r", RP)};
        const auto open = [&](const Var* v)
        {
            return k.b.unfold_stmt(pred_inst(k, n.P, k.pn(v)), k.at(), true);
        };
        const Stmt* ret {k.ret(k.pn(r))};
        f->body = k.blk({open(h), k.decl(m, k.leaf(k.pn(h), n.link)),
                         k.iff(k.eq(k.pn(m), k.nul(n.SP)), k.blk({k.es(k.call(n.ab, {}))})), open(m),
                         k.decl(r, k.leaf(k.pn(m), n.member[0U])),
                         k.iff(k.eq(k.pn(r), k.nul(RP)), k.blk({k.es(k.call(n.ab, {}))})), ret});
        k.done(f);
        return ret->loc;
    }
    const Deep d {deep_kit(k, 1U)};
    Function* f {k.fn("ret", d.SP, {{"h", d.SP}})};
    k.req(f, deep_inst(k, d, k.F(f, 0), "h"));
    k.req(f, k.ne(k.F(f, 0), k.nul(d.SP)));
    k.ens(f, k.land(k.land(deep_inst(k, d, k.F(f, 0), "h"),
                           k.b.atom(AtomKind::OwnsBlock, k.b.text(k.R(f), "r"), -1, k.at())),
                    pred_inst(k, d.P, k.b.text(k.deref(k.mem(k.R(f), 1)), "r->next"))));
    note = f->ensures_.back().loc.line;
    const Var* h {f->param_var(0)};
    Var* m {k.local(f, "m", d.SP)};
    const Stmt* ret {k.ret(k.pn(m))};
    f->body = k.blk({deep_unfold(k, d, h), k.decl(m, k.leaf(k.pn(h), 1)),
                     k.iff(k.eq(k.pn(m), k.nul(d.SP)), k.blk({k.es(k.call(d.ab, {}))})), deep_unfold(k, d, m), ret});
    k.done(f);
    return ret->loc;
}

// The ROOT node's payload handed over by a block site too (item 17 (C2, payloads) at the root): `take(struct entry *h, struct record *r)` with `requires P(h) && owns_block(r)`; `run(h)` opens `h`, with `second`
// the second node too (the hand-over then folds two levels), and passes `h` beside `h->rec` (`same`) or beside a new record
SrcLoc deep_root_payload_program(Kit& k, bool same, bool second)
{
    StructType* R {pay_record(k)};
    const PayNode n {pay_node(k, {{"rec", k.st(R)}})};
    const Type RP {k.ptr(k.st(R))};
    Function* mr {heap_alloc_view(k, "malloc", k.st(R), false)};
    Function* frr {heap_free_view(k, k.st(R))};
    Function* take {k.fn("take", k.vd, {{"h", n.SP}, {"r", RP}})};
    const auto contract = [&]()
    {
        return k.land(pay_inst(k, n, k.F(take, 0), "h"),
                      k.b.atom(AtomKind::OwnsBlock, k.b.text(k.F(take, 1), "r"), -1, k.at()));
    };
    k.req(take, contract());
    k.ens(take, contract());
    take->body = k.blk({});
    k.done(take);
    Function* run {k.fn("run", k.vd, {{"h", n.SP}})};
    k.req(run, pay_inst(k, n, k.F(run, 0), "h"));
    k.req(run, k.ne(k.F(run, 0), k.nul(n.SP)));
    k.ens(run, pay_inst(k, n, k.F(run, 0), "h"));
    const Var* h {run->param_var(0)};
    Var* m {k.local(run, "m", n.SP)};
    Var* r {k.local(run, "r", RP)};
    const auto open = [&](const Var* v)
    {
        return k.b.unfold_stmt(pred_inst(k, n.P, k.pn(v)), k.at(), true);
    };
    std::vector<const Stmt*> body {open(h)};
    if (second)
    {
        body.push_back(k.decl(m, k.leaf(k.pn(h), n.link)));
        body.push_back(k.iff(k.ne(k.pn(m), k.nul(n.SP)), k.blk({open(m)})));
    }
    const Expr* call {k.call(take, {k.pn(h), k.pn(r)})};
    if (same)
    {
        body.push_back(k.decl(r, k.leaf(k.pn(h), n.member[0U])));
        body.push_back(k.iff(k.ne(k.pn(r), k.nul(RP)), k.blk({k.es(call)})));
    }
    else
    {
        body.push_back(k.decl(r, k.call(mr, {})));
        body.push_back(k.iff(k.eq(k.pn(r), k.nul(RP)), k.blk({k.es(k.call(n.ab, {}))})));
        body.push_back(k.lstore(k.pn(r), 0, k.num(k.i32, "0")));
        body.push_back(k.lstore(k.pn(r), 1, k.num(k.i32, "0")));
        body.push_back(k.es(call));
        body.push_back(k.es(k.call(frr, {k.pn(r)})));
    }
    run->body = k.blk(body);
    k.done(run);
    return call->loc;
}

// The same at a `return`: `struct record *ret(struct entry *h)` with `ensures P(h) && owns_block(r)` returns the ROOT node's record while the second node is open.  `note` receives the line of the `ensures`
SrcLoc deep_root_payload_return(Kit& k, int& note)
{
    StructType* R {pay_record(k)};
    const PayNode n {pay_node(k, {{"rec", k.st(R)}})};
    const Type RP {k.ptr(k.st(R))};
    Function* f {k.fn("ret", RP, {{"h", n.SP}})};
    k.req(f, pay_inst(k, n, k.F(f, 0), "h"));
    k.req(f, k.ne(k.F(f, 0), k.nul(n.SP)));
    k.ens(f, k.land(pay_inst(k, n, k.F(f, 0), "h"), k.b.atom(AtomKind::OwnsBlock, k.b.text(k.R(f), "r"), -1, k.at())));
    note = f->ensures_.back().loc.line;
    const Var* h {f->param_var(0)};
    Var* m {k.local(f, "m", n.SP)};
    Var* r {k.local(f, "r", RP)};
    const auto open = [&](const Var* v)
    {
        return k.b.unfold_stmt(pred_inst(k, n.P, k.pn(v)), k.at(), true);
    };
    const Stmt* ret {k.ret(k.pn(r))};
    f->body = k.blk({open(h), k.decl(m, k.leaf(k.pn(h), n.link)),
                     k.iff(k.eq(k.pn(m), k.nul(n.SP)), k.blk({k.es(k.call(n.ab, {}))})), open(m),
                     k.decl(r, k.leaf(k.pn(h), n.member[0U])),
                     k.iff(k.eq(k.pn(r), k.nul(RP)), k.blk({k.es(k.call(n.ab, {}))})), ret});
    k.done(f);
    return ret->loc;
}

void define_s13f_cases()
{
    // ---- the depth: with `d` == 1 the text of items 8 and 14 ----
    lc("s13f_depth_one",
       "record 0073 item 17: a function that can have one node open folds one node deep, with the text of items 8 and 14",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           deep_count_fn(k, d, 1U);
           deep_blocks(k, 0U);
           k.require_map(
               "permission",
               "`f` returns without holding the list `n->next` owns: cerastes folds one node back, write `CERASTES_FOLD` for the nodes beyond");
       });
    lc("s13f_depth_two",
       "item 17: two nodes can be open, so one nested block stands right behind the empty instance's fold, its head over the link, its flag and the pointee's predicate; the root's held row ends after \"owns\" and the advice stands at the last level",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           deep_count_fn(k, d, 2U);
           deep_blocks(k, 1U);
           pb_has(
               k,
               "if (((((p_n__0 != null) && (perm(loc(member(p_n__0, 1), 0).v_ptr_struct_0_node) > none)) && loc(member(p_n__0, 1), 0).d_ptr_struct_0_node) && (loc(member(p_n__0, 1), 0).v_ptr_struct_0_node != null)) && (perm(PL_node__0(loc(member(p_n__0, 1), 0).v_ptr_struct_0_node)) < write)) {",
               1U, 1U);
           k.require_map("permission", deep_last_row(d, "`f` returns", "next", 2U));
           k.forbid_map("`n->next` owns: cerastes folds");
       });
    // ---- the caps: at most 8 where every predicate has one link, 4 with two, 3 with three, 2 with more ----
    lc("s13f_cap_list_eight", "item 17: a list's depth is at most 8 (twelve definitions)",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           deep_count_fn(k, d, 12U);
           deep_blocks(k, 7U);
           k.require_map("permission", deep_last_row(d, "`f` returns", "next", 8U));
       });
    lc("s13f_cap_tree_four", "item 17: a tree's depth is at most 4: fourteen nested blocks, fifteen in all",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 2U)};
           deep_count_fn(k, d, 6U);
           deep_blocks(k, 14U);
           k.require_map("permission", deep_last_row(d, "`f` returns", "a", 4U));
       });
    lc("s13f_cap_three_links", "item 17: a node of three links has depth at most 3: twelve nested blocks",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 3U)};
           deep_count_fn(k, d, 5U);
           deep_blocks(k, 12U);
           k.require_map("permission", deep_last_row(d, "`f` returns", "a", 3U));
       });
    lc("s13f_cap_four_links", "item 17: a node of four links has depth at most 2: four nested blocks",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 4U)};
           deep_count_fn(k, d, 4U);
           deep_blocks(k, 4U);
           k.require_map("permission", deep_last_row(d, "`f` returns", "a", 2U));
       });
    lc("s13f_tree_two_order",
       "item 17 (C1): the links' rows stand after all nested blocks: the root's held row of the first link comes after the second link's nested block",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 2U)};
           deep_count_fn(k, d, 2U);
           deep_blocks(k, 2U);
           k.text_checks.push_back(
               [](const std::string& t) -> std::string
               {
                   const size_t second {t.find("&& loc(member(p_n__0, 2), 0).d_ptr_struct_0_node)")};
                   const size_t held {t.find(
                       "assert (p_n__0 != null) ==> (perm(PL_node__0(loc(member(p_n__0, 1), 0).v_ptr_struct_0_node)) >= write)")};
                   return second != std::string::npos && held != std::string::npos && second < held
                              ? std::string {}
                              : "the held row of the first link does not stand after the nested block of the second";
               });
       });
    // ---- a mutual pair: the nested block is over the pointee's own predicate ----
    lc("s13f_mutual_pair",
       "item 17 over two structures that own each other: the folder's nested block folds an item, the depth capped by the item's two links",
       [](Kit& k)
       {
           const MutKit m {mut_kit(k)};
           Function* f {k.fn("f", k.vd, {{"f", m.FP}})};
           k.req(f, mut_inst(k, m.PF, k.F(f, 0), "f"));
           k.req(f, k.ne(k.F(f, 0), k.nul(m.FP)));
           k.ens(f, mut_inst(k, m.PF, k.F(f, 0), "f"));
           const Var* p {f->param_var(0)};
           Var* i {k.local(f, "i", m.IP)};
           f->body = k.blk({mut_unfold(k, m.PF, p), k.decl(i, k.leaf(k.pn(p), 0)), mut_unfold(k, m.PI, i)});
           k.done(f);
           deep_blocks(k, 1U);
           pb_has(k, "fold acc(PL_item__1(loc(member(p_f__0, 0), 0).v_ptr_struct_1_item), write)", 1U, 1U);
           k.require_map(
               "permission",
               "`f` returns without holding the nodes `f->items->next` owns: cerastes folds 2 nodes back here");
       });
    // ---- the nodes are open: the programs that run ----
    lc("s13f_two_open_verifies",
       "a function that opens a node and its successor hands the first over at its return: both folds are made",
       [](Kit& k)
       {
           deep_open_program(k, 0);
       });
    lc("s13f_two_value_unset_fails", "its twin: a new node linked in whose value was never written",
       [](Kit& k)
       {
           const SrcLoc at {deep_open_program(k, 1)};
           k.fail("uninitialized", at, 1U, "", "`n->next->x`");
       });
    lc("s13f_two_freed_fails", "its twin: the successor was freed and is still linked",
       [](Kit& k)
       {
           const SrcLoc at {deep_open_program(k, 2)};
           // of the four permission rows of the block (token, offset, liveness, the cells) the token's fails
           k.fail_only("permission", at, 4U, 0U, "`n->next` points to");
       });
    lc("s13f_two_cycle_fails",
       "its twin: the successor points back to the node: the cycle ends at the held row of the last level",
       [](Kit& k)
       {
           const SrcLoc at {deep_open_program(k, 3)};
           k.fail("permission", at, 1U, "", "`n->next->next` owns: cerastes folds 2 nodes back here");
       });
    lc("s13f_three_open_verifies", "three nodes open, depth 3",
       [](Kit& k)
       {
           deep_open_program(k, 4);
           deep_blocks(k, 2U);
       });
    lc("s13f_written_fold_one_deep_fails",
       "question 1204: a written `fold` of the node stays one node deep: the successor's list is not held",
       [](Kit& k)
       {
           const SrcLoc at {deep_open_program(k, 5)};
           k.fail("permission", at, 1U, "", "`n` owns without holding the list `n->next` owns");
       });
    // ---- a call beside a block site: the separation rows at every level (C2) ----
    lc("s13f_site_new_node_verifies", "a list handed over beside another node by its block site, the list two deep",
       [](Kit& k)
       {
           deep_site_program(k, false);
           k.require_map(
               "permission",
               "calls `take` with the list `h->next` owns, but it may share a block with a block site of its `requires`");
           k.require_map("permission",
                         "`take` needs the list `h` owns, and cerastes folds the open nodes back on demand");
       });
    lc("s13f_site_second_node_fails",
       "item 17 (C2): the node handed over by the block site is the second node of the list, which the nested block would fold away",
       [](Kit& k)
       {
           const SrcLoc at {deep_site_program(k, true)};
           k.fail("permission", at, 1U, "", "with the list `h->next` owns, but it may share a block");
       });
    lc("s13f_payload_site_new_record_verifies",
       "item 17 (C2, payloads): a record handed over by its block site beside the list, the list two deep",
       [](Kit& k)
       {
           deep_payload_program(k, false);
           k.require_map(
               "permission",
               "calls `take` with the allocation `h->next->rec` points to, but it may share a block with a block site of its `requires`");
       });
    lc("s13f_payload_site_second_record_fails",
       "item 17 (C2, payloads): the record handed over is the second node's payload, which the nested block would fold away",
       [](Kit& k)
       {
           const SrcLoc at {deep_payload_program(k, true)};
           k.fail("permission", at, 1U, "", "with the allocation `h->next->rec` points to, but it may share a block");
       });
    // ---- the ROOT node's payload handed over by a block site too: its row stands at every depth, one level included ----
    lc("s13f_root_payload_site_call_fails",
       "item 17 (C2, payloads) at the root: the record handed over by the block site is the first node's payload, with a second node open",
       [](Kit& k)
       {
           const SrcLoc at {deep_root_payload_program(k, true, true)};
           k.fail("permission", at, 1U, "", "with the allocation `h->rec` points to, but it may share a block");
       });
    lc("s13f_root_payload_site_return_fails",
       "item 17 (C2, payloads) at the root at a return, with the note at the postcondition",
       [](Kit& k)
       {
           int note {0};
           const SrcLoc at {deep_root_payload_return(k, note)};
           k.fail("permission", at, 1U, "",
                  "promises the allocation `h->rec` points to on return, but it may share a block");
           k.require_note("on return, but it may share a block with a block site of the `ensures`", note);
       });
    lc("s13f_root_payload_site_one_level_has_its_row",
       "a hand-over of one level has the root's payload separation row too (question 1208): no nested block; a new record beside the list verifies",
       [](Kit& k)
       {
           deep_root_payload_program(k, false, false);
           deep_blocks(k, 0U);
           k.require_map("permission", "with the allocation `h->rec` points to, but it may share a block");
       });
    // ---- at a return: the nested separation rows carry the root's note ----
    lc("s13f_return_second_node_fails",
       "item 17 (C2) at a return: the node the function gives back by its block site is the second node of the list, with the note at the postcondition",
       [](Kit& k)
       {
           int note {0};
           const SrcLoc at {deep_return_program(k, false, note)};
           k.fail("permission", at, 1U, "", "promises the list `h->next` owns on return, but it may share a block");
           k.require_note("on return, but it may share a block with a block site of the `ensures`", note);
       });
    lc("s13f_return_second_record_fails",
       "item 17 (C2, payloads) at a return: the record the function gives back is the second node's payload, with the note at the postcondition",
       [](Kit& k)
       {
           int note {0};
           const SrcLoc at {deep_return_program(k, true, note)};
           k.fail("permission", at, 1U, "",
                  "promises the allocation `h->next->rec` points to on return, but it may share a block");
           k.require_note("on return, but it may share a block with a block site of the `ensures`", note);
       });
    // ---- the literal NULL gets no nested block and the text of `d` == 1 ----
    lc("s13f_null_literal",
       "item 17: a hand-over of the literal NULL has no node below it: no nested block, and its rows are those of one node",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* take {deep_count_fn(k, d, 1U, "take")};
           Function* run {k.fn("run", k.vd)};
           Var* p {k.local(run, "p", d.SP)};
           run->body = k.blk({k.decl(p, k.nul(d.SP)), k.asg(p, k.nul(d.SP)), deep_unfold(k, d, p),
                              k.es(k.call(take, {k.nul(d.SP)}))});
           k.done(run);
           deep_blocks(k, 0U);
           k.require_map("permission", "`take` needs the list `NULL` owns, and cerastes folds one node back on demand");
       });
    // ---- a loop's entry and back edge ----
    lc("s13f_loop_entry_and_back_edge",
       "item 17: a predicate loop folds the node handed to its invariant two deep at its entry and its back edge, with the words of more than one node",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {k.fn("f", k.vd, {{"n", d.SP}})};
           k.req(f, deep_inst(k, d, k.F(f, 0), "n"));
           k.ens(f, deep_inst(k, d, k.F(f, 0), "n"));
           const Var* n {f->param_var(0)};
           Var* p {k.local(f, "p", d.SP)};
           Var* i {k.local(f, "i", k.i32)};
           f->body =
               k.blk({k.decl(p, k.nul(d.SP)), k.asg(p, k.nul(d.SP)), deep_unfold(k, d, p), k.decl(i, k.num(k.i32, "0")),
                      k.whl(k.lt(k.pn(i), k.num(k.i32, "1")),
                            {k.cl(k.land(k.le(k.num(k.i32, "0"), k.pn(i)), k.le(k.pn(i), k.num(k.i32, "1")))),
                             k.cl(pred_inst(k, d.P, k.pn(n)))},
                            {k.cl(k.sub(k.num(k.i32, "1"), k.pn(i)))},
                            k.blk({k.asg(i, k.add(k.pn(i), k.num(k.i32, "1")))}))});
           k.done(f);
           deep_blocks(k, 3U);
           k.require_map(
               "permission",
               "the loop's invariant needs the list `n` owns, and cerastes folds the open nodes back on demand");
           k.require_map(
               "permission",
               "an iteration of this loop ends without holding the list `n->next->next` owns: cerastes folds 2");
       });
}

} // namespace

// ---- S13 Part V, record 0073 item 18: the inserted `unfold` over a chain of links.  `s13v_*` cases: the reader's shape (the root's own `unfold` and one per prefix of the chain) over a list, a tree and a mutual pair and
// from a holder, the guard's text, the depth a chain adds, the `switch`; and the shapes check_program and lowering refuse. ----
namespace {

// the nested blocks of item 17 in the emitted text: the lines that open with a chain's or a nested block's brackets and end in `< write)) {` (the chain's guard ends in `>= write)) {`)
void fold_blocks(Kit& k, size_t n)
{
    k.text_checks.push_back(
        [n](const std::string& t) -> std::string
        {
            size_t found {0U};
            for (size_t at {t.find("if (((((")}; at != std::string::npos; at = t.find("if (((((", at + 1U))
            {
                const size_t end {t.find('\n', at)};
                const std::string line {t.substr(at, end - at)};
                found += line.size() > 12U && line.compare(line.size() - 12U, 12U, " < write)) {") == 0 ? 1U : 0U;
            }
            return found == n
                       ? std::string {}
                       : "expected " + std::to_string(n) + " nested blocks of item 17, found " + std::to_string(found);
        });
}

// `root->m1->...`: the expression the reader builds for a chain, and the inserted `unfold` of `P` over it
const Expr* chain_expr(Kit& k, const Var* root, const std::vector<int>& members)
{
    const Expr* p {k.pn(root)};
    for (const int m : members)
    {
        p = k.leaf(p, m);
    }
    return p;
}

const Stmt* chain_unfold(Kit& k, const Function* P, const Var* root, const std::vector<int>& members,
                         const char* spelled, bool inserted = true)
{
    return k.b.unfold_stmt(pred_inst(k, P, k.b.text(chain_expr(k, root, members), spelled)), k.at(), inserted);
}

// `if (cond) { unfold ...; then }` with `cond` over the chain `n->next`...
const Expr* chain_not_null(Kit& k, const Var* n, const std::vector<int>& members, const Type& t)
{
    return k.ne(chain_expr(k, n, members), k.nul(t));
}

// `void f(T *n) requires P(n) && n != NULL ensures P(n)`: the reader's shape for `if (n->next != NULL && ... ) { n->next->...->x = 1; }` with `links` links: the variable's own `unfold` before each statement
// that reads through `n`, then one per prefix of its chain
void chain_program(Kit& k, size_t links, bool twice = false)
{
    const Deep d {deep_kit(k, 1U)};
    Function* f {k.fn("f", k.vd, {{"n", d.SP}})};
    k.req(f, deep_inst(k, d, k.F(f, 0), "n"));
    k.req(f, k.ne(k.F(f, 0), k.nul(d.SP)));
    k.ens(f, deep_inst(k, d, k.F(f, 0), "n"));
    const Var* n {f->param_var(0)};
    const char* names[] {"n->next", "n->next->next", "n->next->next->next"};
    const auto prefix = [&](size_t len) -> std::vector<int>
    {
        return std::vector<int>(len, 1);
    };
    std::vector<const Stmt*> in;
    for (size_t len {1U}; len <= links; ++len)
    {
        in.push_back(chain_unfold(k, d.P, n, prefix(len), names[len - 1U]));
    }
    in.push_back(k.lstore(chain_expr(k, n, prefix(links)), 0, k.num(k.i32, "1")));
    if (twice)
    {
        in.push_back(chain_unfold(k, d.P, n, prefix(links), names[links - 1U]));
        in.push_back(k.lstore(chain_expr(k, n, prefix(links)), 0, k.num(k.i32, "2")));
    }
    // the `if` nests one test per link: each level opens the chain it reads
    const Stmt* body {k.blk(in)};
    for (size_t len {links}; len >= 1U; --len)
    {
        std::vector<const Stmt*> level;
        for (size_t i {1U}; i < len; ++i)
        {
            level.push_back(chain_unfold(k, d.P, n, prefix(i), names[i - 1U]));
        }
        level.push_back(k.iff(chain_not_null(k, n, prefix(len), d.SP), body));
        body = k.blk(level);
    }
    f->body = k.blk({deep_unfold(k, d, n), body});
    k.done(f);
}

// The guard of the chain `n->next` over a list, as the record writes it
const char* const chain_guard_one {
    "if (((((v_n__0 != null) && (perm(loc(member(v_n__0, 1), 0).v_ptr_struct_0_node) > none)) && "
    "(loc(member(v_n__0, 1), 0).v_ptr_struct_0_node != null)) && "
    "(perm(loc(member(loc(member(v_n__0, 1), 0).v_ptr_struct_0_node, 1), 0).v_ptr_struct_0_node) == none)) && "
    "(perm(PL_node__0(loc(member(v_n__0, 1), 0).v_ptr_struct_0_node)) >= write)) {"};

// The holder programs: `int f(struct stack *s) requires owns_block(s) && list(s->head) [&& s->head != NULL] ensures owns_block(s) && list(s->head) { return s->head->x; }`
void holder_program(Kit& k, bool nonnull, SrcLoc* where)
{
    const LPlKit lk {lpl_kit(k)};
    Function* f {k.fn("f", k.i32, {{"s", lk.TP}})};
    k.req(f, list_site(k, lk, k.F(f, 0)));
    if (nonnull)
    {
        k.req(f, k.ne(k.leaf(k.F(f, 0), 0), k.nul(lk.SP)));
    }
    k.ens(f, list_site(k, lk, k.F(f, 0)));
    const Var* s {f->param_var(0)};
    const Expr* read {k.leaf(chain_expr(k, s, {0}), 0)};
    if (where != nullptr)
    {
        *where = read->loc;
    }
    f->body = k.blk({chain_unfold(k, lk.P, s, {0}, "s->head"), k.ret(read)});
    k.done(f);
}

void define_s13v_cases()
{
    // ---- a chain from a node variable: one, two and three links, the guard's text, the map ----
    lc("s13v_one_link_verifies",
       "record 0073 item 18: the reader's shape for `n->next->x = 1`: the root's `unfold`, then the chain's, with the guard of the record, cells read left to right",
       [](Kit& k)
       {
           chain_program(k, 1U);
           pb_has(k, chain_guard_one, 1U, 1U);
           pb_has(k, "unfold acc(PL_node__0(loc(member(v_n__0, 1), 0).v_ptr_struct_0_node), write)", 1U, 1U);
           k.require_map("internal", "internal check: Viper's own unfold of the list `n->next` owns");
           // the chain adds one to the depth: the variable's own node and the chain's
           fold_blocks(k, 1U);
       });
    lc("s13v_two_links_verifies", "item 18: a chain of two links, one `unfold` per prefix, shortest first; depth 3",
       [](Kit& k)
       {
           chain_program(k, 2U);
           pb_has(
               k,
               "unfold acc(PL_node__0(loc(member(loc(member(v_n__0, 1), 0).v_ptr_struct_0_node, 1), 0).v_ptr_struct_0_node), write)",
               1U, 100U);
           k.require_map("internal", "internal check: Viper's own unfold of the list `n->next->next` owns");
           fold_blocks(k, 2U);
       });
    lc("s13v_three_links_verifies", "item 18: a chain of three links; depth 4",
       [](Kit& k)
       {
           chain_program(k, 3U);
           k.require_map("internal", "internal check: Viper's own unfold of the list `n->next->next->next` owns");
           fold_blocks(k, 3U);
       });
    lc("s13v_the_same_chain_counts_once",
       "item 17: the depth counts each distinct chain once: the chain `n->next` opened twice gives depth 2, not 3",
       [](Kit& k)
       {
           chain_program(k, 1U, true);
           fold_blocks(k, 1U);
       });
    lc("s13v_null_link_fails", "item 18's twin: a chain through a link that is not tested for null",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {k.fn("f", k.vd, {{"n", d.SP}})};
           k.req(f, deep_inst(k, d, k.F(f, 0), "n"));
           k.req(f, k.ne(k.F(f, 0), k.nul(d.SP)));
           k.ens(f, deep_inst(k, d, k.F(f, 0), "n"));
           const Var* n {f->param_var(0)};
           const Stmt* st {k.lstore(chain_expr(k, n, {1}), 0, k.num(k.i32, "1"))};
           f->body = k.blk({deep_unfold(k, d, n), chain_unfold(k, d.P, n, {1}, "n->next"), st});
           k.done(f);
           k.fail_only("null-dereference", st->loc, 1U, 0U, "");
       });
    // ---- from a holder ----
    lc("s13v_holder_verifies",
       "item 18: a chain from a holder, `s->head->x`: no `unfold` of `s`, one guard over `s`, the holder's link and the node",
       [](Kit& k)
       {
           holder_program(k, true, nullptr);
           pb_has(
               k,
               "if (((((v_s__0 != null) && (perm(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node) > none)) && "
               "(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node != null)) && "
               "(perm(loc(member(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node, 1), 0).v_ptr_struct_0_node) == none)) && "
               "(perm(PL_node__0(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node)) >= write)) {",
               1U, 1U);
           k.require_map("internal", "internal check: Viper's own unfold of the list `s->head` owns");
       });
    lc("s13v_holder_null_head_fails",
       "its twin: the holder's list may be empty: the guard skips the `unfold` and the read's own row fails",
       [](Kit& k)
       {
           SrcLoc at {};
           holder_program(k, false, &at);
           k.fail_only("null-dereference", at, 1U, 0U, "");
       });
    // ---- a tree's second link and a mutual pair ----
    lc("s13v_tree_second_link_verifies", "item 18 over a tree: the chain over the second link, `t->b->x`",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 2U)};
           Function* f {k.fn("f", k.vd, {{"n", d.SP}})};
           k.req(f, deep_inst(k, d, k.F(f, 0), "n"));
           k.req(f, k.ne(k.F(f, 0), k.nul(d.SP)));
           k.ens(f, deep_inst(k, d, k.F(f, 0), "n"));
           const Var* n {f->param_var(0)};
           f->body =
               k.blk({deep_unfold(k, d, n), k.iff(chain_not_null(k, n, {2}, d.SP),
                                                  k.blk({chain_unfold(k, d.P, n, {2}, "n->b"),
                                                         k.lstore(chain_expr(k, n, {2}), 0, k.num(k.i32, "1"))}))});
           k.done(f);
           pb_has(k, "unfold acc(PL_node__0(loc(member(v_n__0, 2), 0).v_ptr_struct_0_node), write)", 1U, 1U);
       });
    lc("s13v_mutual_pair_verifies",
       "item 18 over two structures that own each other: `f->items->next->size`, the prefixes over the item's own predicate",
       [](Kit& k)
       {
           const MutKit m {mut_kit(k)};
           Function* f {k.fn("f", k.vd, {{"f", m.FP}})};
           k.req(f, mut_inst(k, m.PF, k.F(f, 0), "f"));
           k.req(f, k.ne(k.F(f, 0), k.nul(m.FP)));
           k.ens(f, mut_inst(k, m.PF, k.F(f, 0), "f"));
           const Var* p {f->param_var(0)};
           f->body = k.blk({mut_unfold(k, m.PF, p),
                            k.iff(chain_not_null(k, p, {0}, m.IP),
                                  k.blk({chain_unfold(k, m.PI, p, {0}, "f->items"),
                                         k.iff(chain_not_null(k, p, {0, 0}, m.IP),
                                               k.blk({chain_unfold(k, m.PI, p, {0}, "f->items"),
                                                      chain_unfold(k, m.PI, p, {0, 0}, "f->items->next"),
                                                      k.lstore(chain_expr(k, p, {0, 0}), 2, k.num(k.i32, "1"))}))}))});
           k.done(f);
           k.require_map("internal", "internal check: Viper's own unfold of the nodes `f->items->next` owns");
       });
    // ---- the `switch`: the reader puts the chain's `unfold` before it ----
    lc("s13v_switch_verifies", "item 18: the `unfold`s of a `switch`'s condition stand before it",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {k.fn("f", k.vd, {{"n", d.SP}})};
           k.req(f, deep_inst(k, d, k.F(f, 0), "n"));
           k.req(f, k.ne(k.F(f, 0), k.nul(d.SP)));
           k.ens(f, deep_inst(k, d, k.F(f, 0), "n"));
           const Var* n {f->param_var(0)};
           const int id {k.jid()};
           const Stmt* sw {k.sw(k.leaf(chain_expr(k, n, {1}), 0),
                                k.blk({k.cs(k.num(k.i32, "0")), k.brk(id), k.dflt(), k.brk(id)}), id)};
           f->body = k.blk({deep_unfold(k, d, n),
                            k.iff(chain_not_null(k, n, {1}, d.SP),
                                  k.blk({deep_unfold(k, d, n), chain_unfold(k, d.P, n, {1}, "n->next"), sw}))});
           k.done(f);
       });
    // ---- check_program: what is no chain ----
    rc("s13v_written_unfold_over_a_chain_refused", "is not a pointer variable",
       [=](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {k.fn("f", k.vd, {{"n", d.SP}})};
           f->body = k.blk({chain_unfold(k, d.P, f->param_var(0), {1}, "n->next", false)});
           k.done(f);
       });
    rc("s13v_chain_over_an_address_taken_root_refused", "is address-taken, owning or marked",
       [=](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {k.fn("f", k.vd, {{"n", d.SP}})};
           Var* q {k.cell(f, "q", d.SP)};
           f->body = k.blk({k.decl(q, k.pn(f->param_var(0))), chain_unfold(k, d.P, q, {1}, "q->next")});
           k.done(f);
       });
    rc("s13v_chain_over_an_owning_root_refused", "is address-taken, owning or marked",
       [=](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {k.fn("f", k.vd, {{"n", d.SP}})};
           Var* q {k.local(f, "q", d.SP)};
           q->owning = true;
           f->body = k.blk({k.decl(q, k.pn(f->param_var(0))), chain_unfold(k, d.P, q, {1}, "q->next")});
           k.done(f);
       });
    rc("s13v_chain_through_a_member_that_is_no_link_refused",
       "not of a list instance over a pointer variable or a chain of links",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           k.prog.add_member(S, "prev", k.ptr(k.st(S)), k.at());
           const Function* P {list_pred(k, S)};
           Function* f {k.fn("f", k.vd, {{"n", k.ptr(k.st(S))}})};
           f->body = k.blk({chain_unfold(k, P, f->param_var(0), {2}, "n->prev")});
           k.done(f);
       });
    rc("s13v_chain_through_a_global_refused", "not of a list instance over a pointer variable or a chain of links",
       [=](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           const Global* g {k.prog.add_global("g", d.SP, k.at())};
           Function* f {k.fn("f", k.vd)};
           const Expr* p {k.leaf(k.deref(k.b.global_addr(g, k.at())), 1)};
           f->body = k.blk({k.b.unfold_stmt(pred_inst(k, d.P, k.b.text(p, "g->next")), k.at(), true)});
           k.done(f);
       });
    rc("s13v_chain_through_a_holder_in_a_holder_refused",
       "not of a list instance over a pointer variable or a chain of links",
       [=](Kit& k)
       {
           const LPlKit lk {lpl_kit(k)};
           StructType* O {k.strukt("outer", {{"s", lk.TP}})};
           O->members[0U].owning = true;
           Function* f {k.fn("f", k.vd, {{"o", k.ptr(k.st(O))}})};
           f->body = k.blk({chain_unfold(k, lk.P, f->param_var(0), {0, 0}, "o->s->head")});
           k.done(f);
       });
    rc("s13v_holder_chain_in_a_loop_refused", "over a chain from a holder inside a loop",
       [=](Kit& k)
       {
           const LPlKit lk {lpl_kit(k)};
           Function* f {list_fn(k, lk, "f")};
           Var* i {k.local(f, "i", k.i32)};
           f->body = k.blk({k.decl(i, k.num(k.i32, "0")),
                            k.whl(k.lt(k.pn(i), k.num(k.i32, "1")), {k.cl(k.le(k.num(k.i32, "0"), k.pn(i)))},
                                  {k.cl(k.sub(k.num(k.i32, "1"), k.pn(i)))},
                                  k.blk({chain_unfold(k, lk.P, f->param_var(0), {0}, "s->head"),
                                         k.asg(i, k.add(k.pn(i), k.num(k.i32, "1")))}))});
           k.done(f);
       });
    // ---- lowering's backstop: a shape that is no chain ----
    ru("s13v_lower_chain_through_a_member_that_is_no_link",
       "a chain of links reached lowering (record 0071 item 6, record 0073 item 18)",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           k.prog.add_member(S, "prev", k.ptr(k.st(S)), k.at());
           const Function* P {list_pred(k, S)};
           Function* f {k.fn("f", k.vd, {{"n", k.ptr(k.st(S))}})};
           f->body = k.blk({chain_unfold(k, P, f->param_var(0), {2}, "n->prev")});
           k.done(f);
       });
}

} // namespace
