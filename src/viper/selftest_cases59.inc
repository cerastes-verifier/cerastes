// (included by selftest.cpp) M4.5f5 session 3, Part C (record 0073 items 1 to 3, 8 and 10).  Step 1: the definition of a node over any cycle of the owning graph (`vir::is_node`, `is_node_link`, `node_links`) with
// check_program's agreement rule, while check_program still refuses every shape that is not a self-link node: `nodedef_*`.  A mutual pair, a cycle of three and a shelf over another cycle are NODES for the agreement
// rule (a node without its predicate is refused: "has 0 node predicates"); a chain and a holder are no node.
namespace {

// `struct <tag> { struct <next> *<m> [[owning]]; }`: the members given as (name, pointee) pairs, all owning pointers
StructType* nodedef_struct(Kit& k, const std::string& tag,
                           const std::vector<std::pair<std::string, StructType*>>& links)
{
    StructType* S {k.prog.add_struct(tag, "struct " + tag, k.at())};
    for (const auto& l : links)
    {
        k.prog.add_member(S, l.first, k.ptr(k.st(l.second)), k.at());
        S->members.back().owning = true;
    }
    return S;
}

// a structure to be completed later (a forward declaration): one scalar member, so that it is never empty
StructType* nodedef_fwd(Kit& k, const std::string& tag)
{
    return k.strukt(tag, {{"v", k.i32}});
}

void nodedef_add_link(Kit& k, StructType* S, const std::string& name, StructType* to)
{
    k.prog.add_member(S, name, k.ptr(k.st(to)), k.at());
    S->members.back().owning = true;
}

void define_node_definition_cases()
{
    // ---- a cycle of two: both are nodes, in either declaration order; check_program still refuses the member (owning_field_cycle_pair) ----
    rc("nodedef_pair_first_is_a_node",
       "the struct 'struct A' is a node (it lies on a cycle of owning members) and has 0 node predicates",
       [=](Kit& k)
       {
           StructType* A {nodedef_fwd(k, "A")};
           StructType* B {nodedef_struct(k, "B", {{"a", A}})};
           nodedef_add_link(k, A, "b", B);
       });
    rc("nodedef_pair_second_is_a_node",
       "the struct 'struct B' is a node (it lies on a cycle of owning members) and has 0 node predicates",
       [=](Kit& k)
       {
           StructType* A {nodedef_fwd(k, "A")};
           StructType* B {nodedef_struct(k, "B", {{"a", A}})};
           nodedef_add_link(k, A, "b", B);
       });
    // a cycle of three, each structure a node
    for (const char* who : {"A", "B", "C"})
    {
        rc(std::string("nodedef_three_cycle_") + who + "_is_a_node",
           std::string("the struct 'struct ") + who +
               "' is a node (it lies on a cycle of owning members) and has 0 node predicates",
           [=](Kit& k)
           {
               StructType* A {nodedef_fwd(k, "A")};
               StructType* B {nodedef_fwd(k, "B")};
               StructType* C {nodedef_fwd(k, "C")};
               nodedef_add_link(k, A, "b", B);
               nodedef_add_link(k, B, "c", C);
               nodedef_add_link(k, C, "a", A);
           });
    }
    // a self-loop and a link to a node of another cycle (a shelf over an entry list): both are nodes, as before for the shelf; the ENTRY too (its own self-loop)
    rc("nodedef_shelf_entry_is_a_node",
       "the struct 'struct entry' is a node (it lies on a cycle of owning members) and has 0 node predicates",
       [=](Kit& k)
       {
           StructType* E {nodedef_fwd(k, "entry")};
           nodedef_add_link(k, E, "next", E);
           StructType* S {nodedef_fwd(k, "shelf")};
           nodedef_add_link(k, S, "next", S);
           nodedef_add_link(k, S, "entries", E);
       });
    // ---- twins: no node.  A chain A -> B -> C (no cycle) is refused by nothing and no struct has a predicate; the holder of an entry list is no node ----
    lc("nodedef_chain_is_no_node",
       "A -> B -> C by owning members, no cycle: none is a node, so none needs a node predicate and the program is accepted",
       [=](Kit& k)
       {
           StructType* C {nodedef_fwd(k, "C")};
           StructType* B {nodedef_struct(k, "B", {{"c", C}})};
           nodedef_struct(k, "A", {{"b", B}});
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({});
           k.done(f);
       });
    lc("nodedef_holder_of_a_node_is_no_node",
       "a holder `struct set { struct entry *e [[owning]]; }` over a node `entry` (a self-loop): the holder is no node (no predicate needed); the entry is one",
       [=](Kit& k)
       {
           StructType* E {nodedef_fwd(k, "entry")};
           nodedef_add_link(k, E, "next", E);
           nodedef_struct(k, "set", {{"e", E}});
           Function* P {pred_make(k, "entry", k.ptr(k.st(E)))};
           P->pbody.nullable = true;
           predbody_nest(P, P, 1);
           P->list_predicate = true;
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({});
           k.done(f);
       });
    // a node predicate over the holder is over no node
    rc("nodedef_predicate_over_a_holder", "is not over a list node",
       [=](Kit& k)
       {
           StructType* E {nodedef_fwd(k, "entry")};
           nodedef_add_link(k, E, "next", E);
           StructType* H {nodedef_struct(k, "set", {{"e", E}})};
           Function* P {pred_make(k, "set", k.ptr(k.st(H)))};
           P->pbody.nullable = true;
           predbody_nest(P, P, 0);
           P->list_predicate = true;
       });
    // a cycle that needs a by-value edge is no node cycle: B holds A by value, A owns a pointer to B.  Neither is a node; the member is refused as before
    rc("nodedef_by_value_edge_is_no_node_cycle", "makes the struct own itself",
       [=](Kit& k)
       {
           StructType* A {nodedef_fwd(k, "A")};
           StructType* B {k.prog.add_struct("B", "struct B", k.at())};
           k.prog.add_member(B, "a", k.st(A), k.at());
           nodedef_add_link(k, A, "b", B);
       });
}

// ---- Part C, step 2: structures that own each other, and a link into another cycle (record 0073 items 1, 2, 8, 10) ----

// `struct folder { struct item *items [[owning]]; int id; }; struct item { struct item *next [[owning]]; struct folder *sub [[owning]]; int size; }` and their two node predicates, created together (the functions
// first, then each one's links), the typed `free` and `malloc` of each
struct MutKit
{
    StructType* F {nullptr};
    StructType* I {nullptr};
    Type FP;
    Type IP;
    Function* PF {nullptr};
    Function* PI {nullptr};
    Function* frf {nullptr};
    Function* fri {nullptr};
    Function* mi {nullptr};
    Function* ab {nullptr};
};

MutKit mut_structs(Kit& k)
{
    MutKit r;
    r.F = k.prog.add_struct("folder", "struct folder", k.at());
    r.I = k.prog.add_struct("item", "struct item", k.at());
    r.FP = k.ptr(k.st(r.F));
    r.IP = k.ptr(k.st(r.I));
    nodedef_add_link(k, r.F, "items", r.I);
    k.prog.add_member(r.F, "id", k.i32, k.at());
    nodedef_add_link(k, r.I, "next", r.I);
    nodedef_add_link(k, r.I, "sub", r.F);
    k.prog.add_member(r.I, "size", k.i32, k.at());
    return r;
}

MutKit mut_kit(Kit& k)
{
    MutKit r {mut_structs(k)};
    r.PF = pred_make(k, "folder", r.FP);
    r.PI = pred_make(k, "item", r.IP);
    r.PF->pbody.nullable = true;
    r.PI->pbody.nullable = true;
    predbody_nest(r.PF, r.PI, 0);
    predbody_nest(r.PI, r.PI, 0);
    predbody_nest(r.PI, r.PF, 1);
    r.PF->list_predicate = true;
    r.PI->list_predicate = true;
    r.frf = heap_free_view(k, k.st(r.F));
    r.fri = heap_free_view(k, k.st(r.I));
    r.mi = heap_alloc_view(k, "malloc", k.st(r.I), false);
    r.ab = k.abort_fn();
    return r;
}

const Expr* mut_inst(Kit& k, const Function* P, const Expr* arg, const char* name)
{
    return pred_inst(k, P, k.b.text(arg, name));
}

const Stmt* mut_unfold(Kit& k, const Function* P, const Var* v)
{
    return k.b.unfold_stmt(pred_inst(k, P, k.pn(v)), k.at(), true);
}

// `void items_dispose(struct item *i)` and `void folder_dispose(struct folder *f)`, each `requires` its instance and `decreases` it, calling each other: items_dispose frees the item after `items_dispose(i->next)`
// and (when `call_sub`) `folder_dispose(i->sub)`; folder_dispose frees the folder after `items_dispose(f->items)`.  `self_call_on_i`: items_dispose calls itself on `i` (a call that does not get smaller)
struct MutDisp
{
    Function* idisp {nullptr};
    Function* fdisp {nullptr};
    const Expr* bad_call {nullptr};
};

MutDisp mut_disposers(Kit& k, const MutKit& m, bool call_sub = true, bool self_call_on_i = false)
{
    MutDisp r;
    r.idisp = k.fn("items_dispose", k.vd, {{"i", m.IP}});
    r.fdisp = k.fn("folder_dispose", k.vd, {{"f", m.FP}});
    k.req(r.idisp, mut_inst(k, m.PI, k.F(r.idisp, 0), "i"));
    k.dec(r.idisp, mut_inst(k, m.PI, k.F(r.idisp, 0), "i"));
    k.req(r.fdisp, mut_inst(k, m.PF, k.F(r.fdisp, 0), "f"));
    if (call_sub && !self_call_on_i)
    {
        // `folder_dispose` is in a recursion cycle only when `items_dispose` calls it: a function in no cycle gets no measure
        k.dec(r.fdisp, mut_inst(k, m.PF, k.F(r.fdisp, 0), "f"));
    }
    {
        const Var* i {r.idisp->param_var(0)};
        Var* n {k.local(r.idisp, "n", m.IP)};
        Var* s {k.local(r.idisp, "s", m.FP)};
        std::vector<const Stmt*> body;
        if (self_call_on_i)
        {
            r.bad_call = k.call(r.idisp, {k.pn(i)});
            body.push_back(k.es(r.bad_call));
        }
        else
        {
            body.push_back(mut_unfold(k, m.PI, i));
            body.push_back(k.decl(n, k.leaf(k.pn(i), 0)));
            body.push_back(k.es(k.call(r.idisp, {k.pn(n)})));
            if (call_sub)
            {
                body.push_back(mut_unfold(k, m.PI, i));
                body.push_back(k.decl(s, k.leaf(k.pn(i), 1)));
                body.push_back(k.es(k.call(r.fdisp, {k.pn(s)})));
            }
            body.push_back(mut_unfold(k, m.PI, i));
            body.push_back(k.es(k.call(m.fri, {k.pn(i)})));
        }
        r.idisp->body = k.blk({k.iff(k.ne(k.pn(i), k.nul(m.IP)), k.blk(body))});
    }
    {
        const Var* f {r.fdisp->param_var(0)};
        Var* it {k.local(r.fdisp, "it", m.IP)};
        r.fdisp->body =
            k.blk({k.iff(k.ne(k.pn(f), k.nul(m.FP)), k.blk({mut_unfold(k, m.PF, f), k.decl(it, k.leaf(k.pn(f), 0)),
                                                            k.es(k.call(r.idisp, {k.pn(it)})), mut_unfold(k, m.PF, f),
                                                            k.es(k.call(m.frf, {k.pn(f)}))}))});
    }
    k.done(r.idisp);
    k.done(r.fdisp);
    return r;
}

// `shelf { next, entries, n }` over `entry { next, key }`: a link into another cycle
struct ShelfKit
{
    StructType* S {nullptr};
    StructType* E {nullptr};
    Type SP;
    Type EP;
    Function* PS {nullptr};
    Function* PE {nullptr};
    Function* frs {nullptr};
    Function* fre {nullptr};
};

ShelfKit shelf_kit(Kit& k)
{
    ShelfKit r;
    r.S = k.prog.add_struct("shelf", "struct shelf", k.at());
    r.E = k.prog.add_struct("entry", "struct entry", k.at());
    r.SP = k.ptr(k.st(r.S));
    r.EP = k.ptr(k.st(r.E));
    nodedef_add_link(k, r.S, "next", r.S);
    nodedef_add_link(k, r.S, "entries", r.E);
    k.prog.add_member(r.S, "n", k.i32, k.at());
    nodedef_add_link(k, r.E, "next", r.E);
    k.prog.add_member(r.E, "key", k.i32, k.at());
    r.PS = pred_make(k, "shelf", r.SP);
    r.PE = pred_make(k, "entry", r.EP);
    r.PS->pbody.nullable = true;
    r.PE->pbody.nullable = true;
    predbody_nest(r.PS, r.PS, 0);
    predbody_nest(r.PS, r.PE, 1);
    predbody_nest(r.PE, r.PE, 0);
    r.PS->list_predicate = true;
    r.PE->list_predicate = true;
    r.frs = heap_free_view(k, k.st(r.S));
    r.fre = heap_free_view(k, k.st(r.E));
    return r;
}

// `entries_dispose(e)` (a list, decreases PE(e)) and `shelf_dispose(s)`: frees the next shelf, hands the entries to entries_dispose (unless `drop_entries`), frees the shelf
Function* shelf_dispose(Kit& k, const ShelfKit& sk, bool drop_entries, Function** entries_fn = nullptr)
{
    Function* ed {k.fn("entries_dispose", k.vd, {{"e", sk.EP}})};
    k.req(ed, mut_inst(k, sk.PE, k.F(ed, 0), "e"));
    k.dec(ed, mut_inst(k, sk.PE, k.F(ed, 0), "e"));
    {
        const Var* e {ed->param_var(0)};
        Var* n {k.local(ed, "n", sk.EP)};
        ed->body =
            k.blk({k.iff(k.ne(k.pn(e), k.nul(sk.EP)),
                         k.blk({mut_unfold(k, sk.PE, e), k.decl(n, k.leaf(k.pn(e), 0)), k.es(k.call(ed, {k.pn(n)})),
                                mut_unfold(k, sk.PE, e), k.es(k.call(sk.fre, {k.pn(e)}))}))});
        k.done(ed);
    }
    Function* sd {k.fn("shelf_dispose", k.vd, {{"s", sk.SP}})};
    k.req(sd, mut_inst(k, sk.PS, k.F(sd, 0), "s"));
    k.dec(sd, mut_inst(k, sk.PS, k.F(sd, 0), "s"));
    const Var* s {sd->param_var(0)};
    Var* n {k.local(sd, "n", sk.SP)};
    Var* es {k.local(sd, "es", sk.EP)};
    std::vector<const Stmt*> body {mut_unfold(k, sk.PS, s), k.decl(n, k.leaf(k.pn(s), 0)), k.es(k.call(sd, {k.pn(n)}))};
    if (!drop_entries)
    {
        body.push_back(mut_unfold(k, sk.PS, s));
        body.push_back(k.decl(es, k.leaf(k.pn(s), 1)));
        body.push_back(k.es(k.call(ed, {k.pn(es)})));
    }
    body.push_back(mut_unfold(k, sk.PS, s));
    body.push_back(k.es(k.call(sk.frs, {k.pn(s)})));
    sd->body = k.blk({k.iff(k.ne(k.pn(s), k.nul(sk.SP)), k.blk(body))});
    k.done(sd);
    if (entries_fn != nullptr)
    {
        *entries_fn = ed;
    }
    return sd;
}

// `struct A { struct B *b [[owning]]; int v; }; struct B { struct C *c [[owning]]; int v; }; struct C { struct A *a [[owning]]; int v; }`: a ring of three, the predicates nesting in a ring
struct RingKit
{
    StructType* S[3] {nullptr, nullptr, nullptr};
    Type P[3];
    Function* PR[3] {nullptr, nullptr, nullptr};
    Function* fr[3] {nullptr, nullptr, nullptr};
};

RingKit ring_kit(Kit& k)
{
    RingKit r;
    const char* tags[3] {"A", "B", "C"};
    for (int n {0}; n < 3; ++n)
    {
        r.S[n] = k.prog.add_struct(tags[n], std::string("struct ") + tags[n], k.at());
        r.P[n] = k.ptr(k.st(r.S[n]));
    }
    const char* links[3] {"b", "c", "a"};
    for (int n {0}; n < 3; ++n)
    {
        nodedef_add_link(k, r.S[n], links[n], r.S[(n + 1) % 3]);
        k.prog.add_member(r.S[n], "v", k.i32, k.at());
    }
    for (int n {0}; n < 3; ++n)
    {
        r.PR[n] = pred_make(k, tags[n], r.P[n]);
        r.PR[n]->pbody.nullable = true;
    }
    for (int n {0}; n < 3; ++n)
    {
        predbody_nest(r.PR[n], r.PR[(n + 1) % 3], 0);
        r.PR[n]->list_predicate = true;
    }
    for (int n {0}; n < 3; ++n)
    {
        r.fr[n] = heap_free_view(k, k.st(r.S[n]));
    }
    return r;
}

// `a_dispose(a)`, `b_dispose(b)`, `c_dispose(c)`: each `requires` and `decreases` its instance, frees its node after the next structure's dispose of its link
void ring_disposers(Kit& k, const RingKit& r)
{
    const char* names[3] {"a_dispose", "b_dispose", "c_dispose"};
    const char* params[3] {"a", "b", "c"};
    Function* fn[3];
    for (int n {0}; n < 3; ++n)
    {
        fn[n] = k.fn(names[n], k.vd, {{params[n], r.P[n]}});
        k.req(fn[n], mut_inst(k, r.PR[n], k.F(fn[n], 0), params[n]));
        k.dec(fn[n], mut_inst(k, r.PR[n], k.F(fn[n], 0), params[n]));
    }
    for (int n {0}; n < 3; ++n)
    {
        const Var* p {fn[n]->param_var(0)};
        Var* next {k.local(fn[n], "next", r.P[(n + 1) % 3])};
        fn[n]->body = k.blk({k.iff(k.ne(k.pn(p), k.nul(r.P[n])),
                                   k.blk({mut_unfold(k, r.PR[n], p), k.decl(next, k.leaf(k.pn(p), 0)),
                                          k.es(k.call(fn[(n + 1) % 3], {k.pn(next)})), mut_unfold(k, r.PR[n], p),
                                          k.es(k.call(r.fr[n], {k.pn(p)}))}))});
        k.done(fn[n]);
    }
}

// `void a_release(struct A *a)`: `requires` the block site of `a` and the instance over its link leaf `a->b` (a node held by its site), frees `a` after `b_dispose(a->b)` (unless `drop`); the function is no
// part of the recursion cycle (it takes no measure).  Needs `ring_disposers` first; returns the function
Function* ring_release(Kit& k, const RingKit& r, bool drop)
{
    Function* bd {nullptr};
    for (Function& f : k.prog.functions())
    {
        if (f.c_name == "b_dispose")
        {
            bd = &f;
        }
    }
    Function* f {k.fn("a_release", k.vd, {{"a", r.P[0]}})};
    k.req(f, k.land(k.b.atom(AtomKind::OwnsBlock, k.F(f, 0), -1, k.at()),
                    pred_inst(k, r.PR[1], k.b.text(k.deref(k.mem(k.F(f, 0), 0)), "a->b"))));
    const Var* a {f->param_var(0)};
    Var* b {k.local(f, "b", r.P[1])};
    std::vector<const Stmt*> body {k.decl(b, k.leaf(k.pn(a), 0))};
    if (!drop)
    {
        body.push_back(k.es(k.call(bd, {k.pn(b)})));
    }
    body.push_back(k.es(k.call(r.fr[0], {k.pn(a)})));
    f->body = k.blk(body);
    k.done(f);
    return f;
}

// `struct folder { items }`, `struct item { next, alt, sub, size }`: two links of one predicate (`next`, `alt`) beside one to another (`sub`)
struct Item2Kit
{
    StructType* F {nullptr};
    StructType* I {nullptr};
    Type FP;
    Type IP;
    Function* PF {nullptr};
    Function* PI {nullptr};
    Function* mi {nullptr};
    Function* ab {nullptr};
};

Item2Kit item2_kit(Kit& k)
{
    Item2Kit r;
    r.F = k.prog.add_struct("folder", "struct folder", k.at());
    r.I = k.prog.add_struct("item", "struct item", k.at());
    r.FP = k.ptr(k.st(r.F));
    r.IP = k.ptr(k.st(r.I));
    nodedef_add_link(k, r.F, "items", r.I);
    k.prog.add_member(r.F, "id", k.i32, k.at());
    nodedef_add_link(k, r.I, "next", r.I);
    nodedef_add_link(k, r.I, "alt", r.I);
    nodedef_add_link(k, r.I, "sub", r.F);
    k.prog.add_member(r.I, "size", k.i32, k.at());
    r.PF = pred_make(k, "folder", r.FP);
    r.PI = pred_make(k, "item", r.IP);
    r.PF->pbody.nullable = true;
    r.PI->pbody.nullable = true;
    predbody_nest(r.PF, r.PI, 0);
    predbody_nest(r.PI, r.PI, 0);
    predbody_nest(r.PI, r.PI, 1);
    predbody_nest(r.PI, r.PF, 2);
    r.PF->list_predicate = true;
    r.PI->list_predicate = true;
    r.mi = heap_alloc_view(k, "malloc", k.st(r.I), false);
    r.ab = k.abort_fn();
    return r;
}

// `struct item *item_new(void)` (`share` false): `next`, `alt` and `sub` NULL, a written `fold`; `share` true: `struct item *item_share(struct item *x)` requires the item instance over `x` and stores `x` in BOTH `next`
// and `alt`.  Returns the location of the `fold`
SrcLoc item2_new(Kit& k, const Item2Kit& m, bool share)
{
    Function* f {share ? k.fn("item_share", m.IP, {{"x", m.IP}}) : k.fn("item_new", m.IP)};
    if (share)
    {
        k.req(f, mut_inst(k, m.PI, k.F(f, 0), "x"));
        k.req(f, k.ne(k.F(f, 0), k.nul(m.IP)));
    }
    k.ens(f, mut_inst(k, m.PI, k.R(f), "r"));
    k.ens(f, k.ne(k.R(f), k.nul(m.IP)));
    Var* n {k.local(f, "n", m.IP)};
    const Expr* v1 {share ? static_cast<const Expr*>(k.pv(f, 0)) : k.nul(m.IP)};
    const Expr* v2 {share ? static_cast<const Expr*>(k.pv(f, 0)) : k.nul(m.IP)};
    const Stmt* fold {k.b.fold_stmt(pred_inst(k, m.PI, k.pn(n)), k.at())};
    f->body = k.blk({k.decl(n, k.call(m.mi, {})), k.iff(k.eq(k.pn(n), k.nul(m.IP)), k.blk({k.es(k.call(m.ab, {}))})),
                     k.lstore(k.pn(n), 0, v1), k.lstore(k.pn(n), 1, v2), k.lstore(k.pn(n), 2, k.nul(m.FP)),
                     k.lstore(k.pn(n), 3, k.num(k.i32, "0")), fold, k.ret(k.pn(n))});
    k.done(f);
    return fold->loc;
}

void define_part_c_cases()
{
    // ---- structures that own each other (item 1), the predicates nesting each other (item 2), the disposers calling each other with instance measures of two predicates (item 10) ----
    lc("owning_field_cycle_pair",
       "two structures that own each other: `struct folder { items }` and `struct item { next, sub }` with their two node predicates (each nests the other), `items_dispose` and `folder_dispose` calling each other with the instance measures of two predicates",
       [=](Kit& k)
       {
           const MutKit m {mut_kit(k)};
           mut_disposers(k, m);
           // each body nests the unit of the link's pointee predicate: the folder's over its items, the item's over its next and its sub
           pb_has(k, "acc(PL_item__1(loc(member(p, 0), 0).v_ptr_struct_1_item), write)", 2U, 2U);
           pb_has(k, "acc(PL_folder__0(loc(member(p, 1), 0).v_ptr_struct_0_folder), write)", 1U, 1U);
           pb_has(k, "decreases PL_item__1(p_i__0)", 1U, 1U);
           pb_has(k, "decreases PL_folder__0(p_f__0)", 1U, 1U);
           partb_measure_text(k, "items_dispose", "the nodes `i` owns", "fewer");
           partb_measure_text(k, "folder_dispose", "the nodes `f` owns", "fewer");
       });
    lc("partc_pair_recursion_on_the_same_instance_fails",
       "`items_dispose(i)` called on the parameter itself: the recursion does not get fewer nodes, the one `termination` error at the call",
       [=](Kit& k)
       {
           const MutKit m {mut_kit(k)};
           const MutDisp d {mut_disposers(k, m, true, true)};
           k.fail("termination", d.bad_call->loc, 1U, "", "may not terminate");
       });
    lc("partc_pair_dropping_the_sub_folder_leaks",
       "`items_dispose` that never calls `folder_dispose(i->sub)`: the sub-folder's unit is held at the end, the one `leak` error",
       [=](Kit& k)
       {
           const MutKit m {mut_kit(k)};
           const MutDisp d {mut_disposers(k, m, false)};
           k.fail_only("leak", d.idisp->end_loc, 3U, 1U);
       });
    lc("partc_pair_call_row_text",
       "the call row of a hand-over of a folder: the noun of a node with a link to another node is `nodes`",
       [=](Kit& k)
       {
           const MutKit m {mut_kit(k)};
           Function* consume {k.fn("consume", k.vd, {{"f", m.FP}})};
           k.req(consume, mut_inst(k, m.PF, k.F(consume, 0), "f"));
           k.ens(consume, mut_inst(k, m.PF, k.F(consume, 0), "f"));
           consume->body = k.blk({});
           k.done(consume);
           Function* caller {k.fn("caller", k.vd, {{"f", m.FP}})};
           k.req(caller, mut_inst(k, m.PF, k.F(caller, 0), "f"));
           k.ens(caller, mut_inst(k, m.PF, k.F(caller, 0), "f"));
           caller->body = k.blk({k.es(k.call(consume, {k.pn(caller->param_var(0))}))});
           k.done(caller);
           k.require_map(
               "permission",
               "calls `consume` without owning the whole allocation `f` points to: `consume` needs the nodes `f` owns, and cerastes folds one node back on demand");
       });
    // two instances of two predicates in one clause list: the pair row is `a == null || a != b`
    lc("partc_pair_two_instances_one_clause_list",
       "`both(f, i)` requires the instances of two predicates and a caller that holds both hands them over: each fold on demand, the pair row between different predicates",
       [=](Kit& k)
       {
           const MutKit m {mut_kit(k)};
           Function* both {k.fn("both", k.vd, {{"f", m.FP}, {"i", m.IP}})};
           k.req(both, mut_inst(k, m.PF, k.F(both, 0), "f"));
           k.req(both, mut_inst(k, m.PI, k.F(both, 1), "i"));
           k.ens(both, mut_inst(k, m.PF, k.F(both, 0), "f"));
           k.ens(both, mut_inst(k, m.PI, k.F(both, 1), "i"));
           both->body = k.blk({});
           k.done(both);
           Function* caller {k.fn("caller", k.vd, {{"f", m.FP}, {"i", m.IP}})};
           k.req(caller, mut_inst(k, m.PF, k.F(caller, 0), "f"));
           k.req(caller, mut_inst(k, m.PI, k.F(caller, 1), "i"));
           k.ens(caller, mut_inst(k, m.PF, k.F(caller, 0), "f"));
           k.ens(caller, mut_inst(k, m.PI, k.F(caller, 1), "i"));
           caller->body = k.blk({k.es(k.call(both, {k.pn(caller->param_var(0)), k.pn(caller->param_var(1))}))});
           k.done(caller);
       });
    lc("partc_pair_unheld_instance_fails",
       "the same caller holding the folder's instance only: the item's unit is not held at the call, the one `permission` error",
       [=](Kit& k)
       {
           const MutKit m {mut_kit(k)};
           Function* both {k.fn("both", k.vd, {{"f", m.FP}, {"i", m.IP}})};
           k.req(both, mut_inst(k, m.PF, k.F(both, 0), "f"));
           k.req(both, mut_inst(k, m.PI, k.F(both, 1), "i"));
           k.ens(both, mut_inst(k, m.PF, k.F(both, 0), "f"));
           k.ens(both, mut_inst(k, m.PI, k.F(both, 1), "i"));
           both->body = k.blk({});
           k.done(both);
           Function* caller {k.fn("caller", k.vd, {{"f", m.FP}, {"i", m.IP}})};
           k.req(caller, mut_inst(k, m.PF, k.F(caller, 0), "f"));
           k.ens(caller, mut_inst(k, m.PF, k.F(caller, 0), "f"));
           const Expr* call {k.call(both, {k.pn(caller->param_var(0)), k.pn(caller->param_var(1))})};
           caller->body = k.blk({k.es(call)});
           k.done(caller);
           k.fail_only("permission", call->loc, 20U, 6U);
       });
    // a written `fold` of an item: its two links nest the units of two predicates (the empty instance of each first, the held and liveness rows of each)
    lc("partc_pair_written_fold",
       "`item_new`: a new item with `next` and `sub` NULL and a written `fold`: one empty instance of each link's predicate, the unit of the item handed back by the instance over the result",
       [=](Kit& k)
       {
           const MutKit m {mut_kit(k)};
           Function* f {k.fn("item_new", m.IP, {{"v", k.i32}})};
           k.ens(f, mut_inst(k, m.PI, k.R(f), "r"));
           k.ens(f, k.ne(k.R(f), k.nul(m.IP)));
           Var* n {k.local(f, "n", m.IP)};
           f->body = k.blk(
               {k.decl(n, k.call(m.mi, {})), k.iff(k.eq(k.pn(n), k.nul(m.IP)), k.blk({k.es(k.call(m.ab, {}))})),
                k.lstore(k.pn(n), 0, k.nul(m.IP)), k.lstore(k.pn(n), 1, k.nul(m.FP)), k.lstore(k.pn(n), 2, k.pv(f, 0)),
                k.b.fold_stmt(pred_inst(k, m.PI, k.pn(n)), k.at()), k.ret(k.pn(n))});
           k.done(f);
           pb_has(k, "fold acc(PL_item__1(null), write)", 1U, 2U);
           pb_has(k, "fold acc(PL_folder__0(null), write)", 2U, 2U);
       });
    // ---- a link into another cycle (item 1: shelf over an entry list) ----
    lc("partc_shelf_verifies",
       "`shelf_dispose` hands each shelf's entries to `entries_dispose`: a node whose second link points to a node of another cycle, two predicates, two instance measures",
       [=](Kit& k)
       {
           const ShelfKit sk {shelf_kit(k)};
           shelf_dispose(k, sk, false);
           partb_measure_text(k, "entries_dispose", "the list `e` owns", "shorter");
           partb_measure_text(k, "shelf_dispose", "the nodes `s` owns", "fewer");
       });
    lc("partc_shelf_dropping_the_entries_leaks",
       "`shelf_dispose` that frees the shelf and never hands its entries to `entries_dispose`: the entries' unit is held at the end, the one `leak` error",
       [=](Kit& k)
       {
           const ShelfKit sk {shelf_kit(k)};
           Function* sd {shelf_dispose(k, sk, true)};
           k.fail_only("leak", sd->end_loc, 3U, 2U);
       });

    // ---- a ring of three structures (any cycle length): A owns B owns C owns A ----
    lc("partc_ring_verifies",
       "`struct A { B *b; } struct B { C *c; } struct C { A *a; }`, three node predicates nesting in a ring, `a_dispose`, `b_dispose` and `c_dispose` calling each other with three different instance measures, and `a_release`, a node's block site with the instance over its link leaf",
       [=](Kit& k)
       {
           const RingKit r {ring_kit(k)};
           ring_disposers(k, r);
           ring_release(k, r, false);
           pb_has(k, "decreases PL_A__0(p_a__0)", 1U, 1U);
           pb_has(k, "decreases PL_B__1(p_b__0)", 1U, 1U);
           pb_has(k, "decreases PL_C__2(p_c__0)", 1U, 1U);
           partb_measure_text(k, "a_dispose", "the nodes `a` owns", "fewer");
       });
    lc("partc_ring_release_without_the_link_leaks",
       "`a_release` that frees the node and never hands its link leaf `a->b` to `b_dispose`: the ring's next unit is held at the end, the one `leak` error",
       [=](Kit& k)
       {
           const RingKit r {ring_kit(k)};
           ring_disposers(k, r);
           Function* rel {ring_release(k, r, true)};
           k.fail_only("leak", rel->end_loc, 4U, 2U);
       });
    // ---- the sibling row: two links of ONE predicate beside a link to another predicate ----
    lc("partc_item_new_with_two_item_links",
       "`item2 { next, alt, sub }`: `next` and `alt` both NULL and `sub` NULL, written `fold`: a sibling row between `next` and `alt` only (one pointee predicate), none against `sub`",
       [=](Kit& k)
       {
           const Item2Kit m {item2_kit(k)};
           item2_new(k, m, false);
           pb_has(k, "fold acc(PL_item__1(null), write)", 4U, 4U);
           pb_has(k, "fold acc(PL_folder__0(null), write)", 2U, 2U);
           // the sibling row stands between `next` (member 0) and `alt` (member 1) only: never against `sub` (member 2), a link to another predicate
           pb_has(k, ".v_ptr_struct_1_item != loc(member(v_n__0, 1), 0).v_ptr_struct_1_item))", 1U, 1U);
           pb_has(k, "!= loc(member(v_n__0, 2), 0)", 0U, 0U);
       });
    lc("partc_item_two_links_to_one_node_fails",
       "the same fold with `next` and `alt` both holding one item `x`: the sibling row (`next` and `alt` point to the same node) is the one `permission` error; the link to the folder gets no such row",
       [=](Kit& k)
       {
           const Item2Kit m {item2_kit(k)};
           const SrcLoc where {item2_new(k, m, true)};
           k.fail("permission", where, 1U, "", "point to the same node");
       });

    // ---- the refused twins: each says why ----
    rc("owning_field_cycle_pair_no_predicates", "has 0 node predicates",
       [=](Kit& k)
       {
           mut_structs(k);
       });
    rc("owning_field_cycle_pair_one_predicate", "has 0 node predicates",
       [=](Kit& k)
       {
           const MutKit m {mut_structs(k)};
           Function* PI {pred_make(k, "item", m.IP)};
           PI->pbody.nullable = true;
           predbody_nest(PI, PI, 0);
           predbody_nest(PI, PI, 1);
           PI->list_predicate = true;
       });
    rc("owning_field_cycle_pair_predicate_nests_itself", "does not nest itself over each owning member",
       [=](Kit& k)
       {
           // the item's `sub` link nests the item's own predicate: the callee is not the node predicate of the link's pointee, the folder
           const MutKit m {mut_kit(k)};
           m.PI->pbody.links[1U].callee = m.PI;
       });
    rc("owning_field_cycle_pair_link_to_a_user_predicate", "does not nest itself over each owning member",
       [=](Kit& k)
       {
           const MutKit m {mut_kit(k)};
           Function* U {pred_make(k, "ufolder", m.FP)};
           m.PI->pbody.links[1U].callee = U;
       });
    rc("partc_user_predicate_nests_a_node_predicate", "nests an instance of a node predicate",
       [=](Kit& k)
       {
           const MutKit m {mut_kit(k)};
           StructType* W {k.strukt("w", {{"p", m.IP}})};
           Function* U {pred_make(k, "w", k.ptr(k.st(W)))};
           U->pbody.nullable = true;
           predbody_nest(U, m.PI, 0);
       });
    rc("partc_three_cycle_missing_a_predicate", "has 0 node predicates",
       [=](Kit& k)
       {
           StructType* A {nodedef_fwd(k, "A")};
           StructType* B {nodedef_fwd(k, "B")};
           StructType* C {nodedef_fwd(k, "C")};
           nodedef_add_link(k, A, "b", B);
           nodedef_add_link(k, B, "c", C);
           nodedef_add_link(k, C, "a", A);
           Function* PA {pred_make(k, "A", k.ptr(k.st(A)))};
           Function* PB {pred_make(k, "B", k.ptr(k.st(B)))};
           PA->pbody.nullable = true;
           PB->pbody.nullable = true;
           predbody_nest(PA, PB, 1);
           predbody_nest(PB, PA, 1);
           PA->list_predicate = true;
           PB->list_predicate = true;
       });
    // The three texts of a cycle through a by-value member in check.cpp's `struct_type` (Audit C, issue 1), one case per site, each pinned by its own text.
    // Site 1 (a by-value STRUCT member, `struct_type`'s `m.type.is_struct()` branch): `struct A { struct B b; struct B *nb [[owning]]; }; struct B { struct A *a [[owning]]; }`: A and B own each other (both are nodes, so
    // both owning members are links and neither owning-member rule fires: `A.nb` and `B.a` pass `is_node_link`, and A's `list_node` shape failure has its own text), and A holds B by value: `A.b`'s struct B reaches A
    // through the owning member `B.a`, and `contains_by_value` (by-value edges only) does not see it: only this site fires with the by-value text.
    rc("partc_by_value_cycle_struct_member_site",
       "the member 'b' of the struct 'struct A' makes the struct own itself through a by-value member (record 0073 item 1:",
       [=](Kit& k)
       {
           StructType* A {k.prog.add_struct("A", "struct A", k.at())};
           StructType* B {k.prog.add_struct("B", "struct B", k.at())};
           k.prog.add_member(A, "b", k.st(B), k.at());
           nodedef_add_link(k, A, "nb", B);
           nodedef_add_link(k, B, "a", A);
       });
    // Site 3 (the OWNING member rule, a non-link owning member whose pointee reaches the struct): `struct A { struct B *p [[owning]]; }; struct B { struct A a; }`.  A is no node (B has no owning member), so `A.p` is no
    // link and `owning_reaches(B, A)` (by-value edge B -> A) holds.  This site cannot stand alone for a STRUCTURE member: every cycle through a by-value structure edge has that edge's member `X.m` with `owning_reaches(U, X)` true (the cycle), so
    // site 1 fires at it as well; here at `B.a`, whose text is `the member 'a' of the struct 'struct B' makes ...` and is pinned by the next case (for a structure member only; for an ARRAY member of structures the array rule refuses first, or the contains rule fires: site 2 is dead, below)
    rc("partc_by_value_cycle_owning_member_site",
       "the owning member 'p' of the struct 'struct A' makes the struct own itself through a by-value member (decision 0055 item 2, record 0073 item 1:",
       [=](Kit& k)
       {
           StructType* A {k.prog.add_struct("A", "struct A", k.at())};
           StructType* B {k.prog.add_struct("B", "struct B", k.at())};
           k.prog.add_member(A, "p", k.ptr(k.st(B)), k.at());
           A->members.back().owning = true;
           k.prog.add_member(B, "a", k.st(A), k.at());
       });
    rc("partc_by_value_cycle_owning_member_site_also_fires_site_1",
       "the member 'a' of the struct 'struct B' makes the struct own itself through a by-value member (record 0073 item 1:",
       [=](Kit& k)
       {
           StructType* A {k.prog.add_struct("A", "struct A", k.at())};
           StructType* B {k.prog.add_struct("B", "struct B", k.at())};
           k.prog.add_member(A, "p", k.ptr(k.st(B)), k.at());
           A->members.back().owning = true;
           k.prog.add_member(B, "a", k.st(A), k.at());
       });
    // Site 2 (an ARRAY member of structures, `struct_type`'s `m.type.is_array()` branch) is not reachable.  Its `else if` chain is entered only when `local_array_type` ACCEPTS the array, and an accepted array element holds no
    // owning member anywhere in its by-value nest (`struct_has_marked(element)` is false).  Then `owning_reaches(inner, st)` follows by-value edges only, so it equals `contains_by_value(inner, st)`, which the branch before
    // it already took: site 2 is dead (Audit C re-read, issue 1).  The two cases below pin what stands in its place.  First the by-value cycle `X { U arr[2]; }`, `U { X x; }`: the array rule refuses first, because the element
    // U holds X by value and X holds the array (without that rule the contains branch would fire, never site 2)
    rc("partc_by_value_cycle_through_an_array_stops_at_the_array_rule",
       "the member 'arr' of the struct 'struct X' is an array of struct U, whose elements hold an array member",
       [=](Kit& k)
       {
           StructType* X {k.prog.add_struct("X", "struct X", k.at())};
           StructType* U {k.prog.add_struct("U", "struct U", k.at())};
           k.prog.add_member(U, "x", k.st(X), k.at());
           const Type arr {k.prog.array_of(k.st(U), 2U)};
           k.prog.add_member(X, "arr", arr, k.at());
       });
    // Site 2's own shape, `X { U arr[2]; }`, `U { owning X* p; }` (the cycle comes back through an owning edge).  check_program says three things (read with the self-test's diagnostic list, 2026-12-09): `struct X` has an array
    // member of structures or arrays and an owning member (`array_with_marked`, decision 0064 item 15, at the struct); the member `arr` is an array of struct U whose elements hold an `owning` member (the array rule,
    // decision 0064 item 2, at `X.arr`); and the owning member `p` of `struct U` points to a struct with an array member of structures (decision 0064 item 15, at `U.p`).  Neither site 2 nor the contains rule fires: the
    // element holds an owning member, so `local_array_type` refuses the array before the chain.  This case pins the array rule's text at `X.arr`
    rc("partc_by_value_cycle_through_an_array_with_an_owning_member",
       "the member 'arr' of the struct 'struct X' is an array of struct U, whose elements hold an `owning` or `ref_to_uninit` member",
       [=](Kit& k)
       {
           StructType* X {k.prog.add_struct("X", "struct X", k.at())};
           StructType* U {k.prog.add_struct("U", "struct U", k.at())};
           k.prog.add_member(U, "p", k.ptr(k.st(X)), k.at());
           U->members.back().owning = true;
           const Type arr {k.prog.array_of(k.st(U), 2U)};
           k.prog.add_member(X, "arr", arr, k.at());
       });
    rc("partc_payload_of_a_node_refused", "payload of a node",
       [=](Kit& k)
       {
           StructType* P {nodedef_fwd(k, "payload")};
           StructType* N {nodedef_fwd(k, "node")};
           nodedef_add_link(k, N, "next", N);
           nodedef_add_link(k, N, "data", P);
       });
    rc("partc_measure_mixed_with_an_integer_refused", "whose measure is not an instance of a node predicate",
       [=](Kit& k)
       {
           const MutKit m {mut_kit(k)};
           const MutDisp d {mut_disposers(k, m)};
           d.fdisp->decreases_.clear();
           k.dec(d.fdisp, k.num(k.i32, "0"));
       });
    ru("partc_lower_link_to_the_wrong_node_predicate", "has 2 links and 0 payloads, which this step does not lower",
       [=](Kit& k)
       {
           const MutKit m {mut_kit(k)};
           m.PI->pbody.links[1U].callee = m.PI;
       });
}

} // namespace
