// (included by selftest.cpp) S15 session 6, record 0078 item 10, "Clarified in session 6": arrays of structures with a `const` member.  `const_arr_*` are the programs (a case that verifies beside
// a twin that fails at its own row), `const_arr_rej_*` check_program's refusals.  `cm_item`, `cm_cube` and `cm_owns` are selftest_cases114.inc's.
namespace {

// `struct shelf { struct item it[2]; int n; }`
StructType* cm_shelf(Kit& k, const StructType* item)
{
    return k.strukt("shelf", {{"it", k.prog.array_of(k.st(item), 2U)}, {"n", k.i32}});
}
// `void g(T *p [, int n]) requires(A) ensures(A);` without a body
void cm_bodyless(Kit& k, Function* g, const Expr* before, const Expr* after)
{
    k.req(g, before);
    k.ens(g, after);
    k.trusted(g);
    k.done(g);
}

// `L = v;` for member `m` of element `i` of the array that `base` points to
const Stmt* cm_put(Kit& k, const Expr* base, const Expr* i, int m, const char* v, const Var* frozen = nullptr)
{
    return cm_set(k, k.b.elem_addr(base, i, k.at()), m, v, frozen);
}
const Expr* cm_get(Kit& k, const Expr* base, const char* i, int m)
{
    return k.leaf(k.b.elem_addr(base, k.num(k.i32, i), k.at()), m);
}
// `struct item v[2] = {{1, 2}, {3, 4}};`: frozen in the `const` members of its elements
Var* cm_array(Kit& k, Function* f, const char* name, const StructType* s, std::vector<const Stmt*>& body)
{
    Var* v {f->new_local(name, k.prog.array_of(k.st(s), 2U), k.at())};
    f->mark_address_taken(v);
    f->mark_frozen(v, true);
    body.push_back(k.decl(v, nullptr));
    body.push_back(cm_put(k, k.addr(v), k.num(k.i32, "0"), 0, "1"));
    body.push_back(cm_put(k, k.addr(v), k.num(k.i32, "0"), 1, "2"));
    body.push_back(cm_put(k, k.addr(v), k.num(k.i32, "1"), 0, "3"));
    body.push_back(cm_put(k, k.addr(v), k.num(k.i32, "1"), 1, "4", v));
    return v;
}
// Writes and reads of a local array behind its freeze
void cm_arr_local(Kit& k, bool store)
{
    StructType* E {cm_item(k)};
    Function* f {k.fn("f", k.vd)};
    std::vector<const Stmt*> body;
    Var* v {cm_array(k, f, "v", E, body)};
    body.push_back(cm_put(k, k.addr(v), k.num(k.i32, "1"), 1, "5"));
    if (store)
    {
        const Stmt* w {cm_put(k, k.addr(v), k.num(k.i32, "1"), 0, "9")};
        k.fail("permission", w->loc);
        body.push_back(w);
    }
    body.push_back(k.chk(k.land(k.eq(cm_get(k, k.addr(v), "0", 0), k.num(k.i32, "1")),
                                k.eq(cm_get(k, k.addr(v), "1", 1), k.num(k.i32, "5")))));
    f->body = k.blkc(std::move(body));
    k.done(f);
}
// `void use(struct item *p) requires(owns_range(p, 2) [&& p[0].count == 2]) ensures(owns_range(p, 2))` writes `p[1].count`, or (`store`) `p[1].id`; the caller lends its local array.  The
// callee says nothing of the values, so the caller knows none of the `const` ones after it (`after`)
void cm_arr_range(Kit& k, bool store, bool after)
{
    StructType* E {cm_item(k)};
    Function* g {k.fn("use", k.vd, {{"p", k.ptr(k.st(E))}, {"n", k.i32}})};
    k.req(g, k.land(k.eq(k.F(g, 1), k.num(k.i32, "2")),
                    k.b.range_atom(AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 0, k.at())));
    k.ens(g, k.b.range_atom(AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 0, k.at()));
    const Stmt* w {cm_put(k, k.pv(g, 0), k.num(k.i32, "1"), store ? 0 : 1, "7")};
    if (store)
    {
        k.fail("permission", w->loc);
    }
    g->body = k.blk({w});
    k.done(g);
    Function* f {k.fn("f", k.vd)};
    std::vector<const Stmt*> body;
    Var* v {cm_array(k, f, "v", E, body)};
    body.push_back(k.es(k.call(g, {k.b.elem_addr(k.addr(v), k.num(k.i32, "0"), k.at()), k.num(k.i32, "2")})));
    if (after)
    {
        const Stmt* c {k.chk(k.eq(cm_get(k, k.addr(v), "1", 0), k.num(k.i32, "3")))};
        k.fail("check", c->loc);
        body.push_back(c);
    }
    f->body = k.blkc(std::move(body));
    k.done(f);
}
// A loop that writes `v[i].count` keeps `v[1].id` (the leaf is held below `write`); with a call in the loop that takes the half (`lent`), no value of it is kept
void cm_arr_loop(Kit& k, bool lent)
{
    StructType* E {cm_item(k)};
    Function* g {nullptr};
    if (lent)
    {
        g = k.fn("use", k.vd, {{"p", k.ptr(k.st(E))}, {"n", k.i32}});
        k.req(g, k.land(k.eq(k.F(g, 1), k.num(k.i32, "2")),
                        k.b.range_atom(AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 0, k.at())));
        k.ens(g, k.b.range_atom(AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 0, k.at()));
        g->body = k.blk({});
        k.done(g);
    }
    Function* f {k.fn("f", k.vd)};
    std::vector<const Stmt*> body;
    Var* v {cm_array(k, f, "v", E, body)};
    Var* i {k.local(f, "i", k.i32)};
    body.push_back(k.decl(i, k.num(k.i32, "0")));
    std::vector<const Stmt*> round;
    if (lent)
    {
        round.push_back(k.es(k.call(g, {k.b.elem_addr(k.addr(v), k.num(k.i32, "0"), k.at()), k.num(k.i32, "2")})));
    }
    else
    {
        round.push_back(k.lstore(k.b.elem_addr(k.addr(v), k.v(i), k.at()), 1, k.v(i)));
    }
    round.push_back(k.incS(i));
    body.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "2")),
                         {k.cl(k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "2"))))},
                         {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))}, k.blkc(std::move(round))));
    const Stmt* c {k.chk(k.eq(cm_get(k, k.addr(v), "1", 0), k.num(k.i32, "3")))};
    if (lent)
    {
        k.fail("check", c->loc);
    }
    body.push_back(c);
    f->body = k.blkc(std::move(body));
    k.done(f);
}
// A structure local with such a member array: `void use(struct shelf *p)` over `owns(*p)`, or (`member`) over `owns(p->it)`, writes `p->it[1].count`, or (`store`) `p->it[1].id`
void cm_arr_member(Kit& k, bool member, bool store)
{
    StructType* E {cm_item(k)};
    StructType* S {cm_shelf(k, E)};
    Function* g {k.fn("use", k.vd, {{"p", k.ptr(k.st(S))}})};
    const auto atom = [&]
    {
        return member ? k.b.atom(AtomKind::Owns, k.b.member_addr(k.F(g, 0), 0, k.at()), 0, k.at())
                      : cm_owns(k, g, 0, 0);
    };
    const auto items = [&](const Expr* p)
    {
        return k.b.elem_addr(k.mem(p, 0), k.num(k.i32, "1"), k.at(), ElemForm::Subscript);
    };
    k.req(g, atom());
    k.ens(g, atom());
    const Stmt* w {cm_set(k, items(k.pv(g, 0)), store ? 0 : 1, "7")};
    if (store)
    {
        k.fail("permission", w->loc);
    }
    g->body = k.blk({w});
    k.done(g);
    Function* f {k.fn("f", k.vd)};
    Var* s {cm_local(k, f, "s", S)};
    std::vector<const Stmt*> body {k.decl(s, nullptr)};
    for (const char* i : {"0", "1"})
    {
        const Expr* it {k.b.elem_addr(k.mem(k.addr(s), 0), k.num(k.i32, i), k.at(), ElemForm::Subscript)};
        body.push_back(cm_set(k, it, 0, "1"));
        body.push_back(cm_set(k, it, 1, "2"));
    }
    body.push_back(cm_set(k, k.addr(s), 1, "0", s));
    body.push_back(k.es(k.call(g, {k.addr(s)})));
    f->body = k.blkc(std::move(body));
    k.done(f);
}
// `static struct item g[2] = {{1, 2}, {3, 4}};` in `main`: `program_start` gives the half of each `id`
void cm_arr_global(Kit& k, bool store)
{
    StructType* E {cm_item(k)};
    Global* g {k.prog.add_global("g", k.prog.array_of(k.st(E), 2U), k.at(), nullptr)};
    for (const auto& [x, y] : {std::pair<const char*, const char*> {"1", "2"}, {"3", "4"}})
    {
        GlobalLeaf e;
        for (const char* v : {x, y})
        {
            GlobalLeaf l;
            l.value = v;
            l.init = k.num(k.i32, v);
            e.leaves.push_back(l);
        }
        g->elems.push_back(e);
    }
    g->rest = ArrayRest::Zero;
    Function* f {k.fn("main", k.i32)};
    const auto base = [&]
    {
        return k.b.global_addr(g, k.at());
    };
    std::vector<const Stmt*> body;
    body.push_back(cm_put(k, base(), k.num(k.i32, "1"), 1, "5"));
    if (store)
    {
        const Stmt* w {cm_put(k, base(), k.num(k.i32, "1"), 0, "9")};
        k.fail("permission", w->loc);
        body.push_back(w);
    }
    body.push_back(k.chk(k.land(k.eq(cm_get(k, base(), "1", 0), k.num(k.i32, "3")),
                                k.eq(cm_get(k, base(), "1", 1), k.num(k.i32, "5")))));
    body.push_back(k.ret(k.num(k.i32, "0")));
    f->body = k.blkc(std::move(body));
    k.done(f);
    k.prog.set_entry(f);
}

// C's `struct item v[2];` without an initializer: frozen at its declaration, nothing written into the `const` leaves.  `count` is written and read back, or (`store`) `id` is written
void cm_arr_noinit(Kit& k, bool store)
{
    StructType* E {cm_item(k)};
    Function* f {k.fn("f", k.vd)};
    Var* v {f->new_local("v", k.prog.array_of(k.st(E), 2U), k.at())};
    f->mark_address_taken(v);
    f->mark_frozen(v, true);
    std::vector<const Stmt*> body {k.b.with_freezes(k.decl(v, nullptr), v)};
    if (store)
    {
        const Stmt* w {cm_put(k, k.addr(v), k.num(k.i32, "0"), 0, "9")};
        k.fail("permission", w->loc);
        body.push_back(w);
    }
    else
    {
        body.push_back(cm_put(k, k.addr(v), k.num(k.i32, "0"), 1, "1"));
        body.push_back(cm_put(k, k.addr(v), k.num(k.i32, "1"), 1, "2"));
        body.push_back(k.chk(k.land(k.eq(cm_get(k, k.addr(v), "0", 1), k.num(k.i32, "1")),
                                    k.eq(cm_get(k, k.addr(v), "1", 1), k.num(k.i32, "2")))));
    }
    f->body = k.blkc(std::move(body));
    k.done(f);
}

void define_const_arr_cases()
{
    const auto one = [](const char* name, const char* doc, const std::function<void(Kit&)>& build)
    {
        lc(name, doc, build);
    };
    one("const_arr_local", "a local array of structures with a `const` member: frozen in those leaves",
        [](Kit& k)
        {
            cm_arr_local(k, false);
        });
    one("const_arr_local_store", "a store into a `const` member of an element behind the freeze",
        [](Kit& k)
        {
            cm_arr_local(k, true);
        });
    one("const_arr_noinit", "one without an initializer is frozen at its declaration",
        [](Kit& k)
        {
            cm_arr_noinit(k, false);
        });
    one("const_arr_noinit_store", "a store into a `const` member of one",
        [](Kit& k)
        {
            cm_arr_noinit(k, true);
        });
    one("const_arr_range", "`owns_range` over such elements: the half of each `const` leaf is lent and returned",
        [](Kit& k)
        {
            cm_arr_range(k, false, false);
        });
    one("const_arr_range_store", "the callee has no `write` of a `const` leaf",
        [](Kit& k)
        {
            cm_arr_range(k, true, false);
        });
    one("const_arr_range_after", "the value of a lent `const` leaf is known after the call only from the `ensures`",
        [](Kit& k)
        {
            cm_arr_range(k, false, true);
        });
    one("const_arr_loop", "a loop that writes a mutable leaf of the elements keeps the `const` ones",
        [](Kit& k)
        {
            cm_arr_loop(k, false);
        });
    one("const_arr_loop_lent", "a call in the loop takes the half and does not say the values: none is kept",
        [](Kit& k)
        {
            cm_arr_loop(k, true);
        });
    one("const_arr_member", "a member array of such structures, lent with its structure",
        [](Kit& k)
        {
            cm_arr_member(k, false, false);
        });
    one("const_arr_member_store", "the callee has no `write` of a `const` leaf of an element",
        [](Kit& k)
        {
            cm_arr_member(k, false, true);
        });
    one("const_arr_member_atom", "`owns(p->it)` states each leaf's own amount",
        [](Kit& k)
        {
            cm_arr_member(k, true, false);
        });
    one("const_arr_member_atom_store", "nor has its callee `write`",
        [](Kit& k)
        {
            cm_arr_member(k, true, true);
        });
    one("const_arr_global", "a global array in `main`: `program_start` gives the half of each `const` leaf",
        [](Kit& k)
        {
            cm_arr_global(k, false);
        });
    one("const_arr_global_store", "a store into one",
        [](Kit& k)
        {
            cm_arr_global(k, true);
        });
}

void define_const_arr_rejections()
{
    const char* const unchecked {"a function without a body, holds `owns` over a `const` member of an element"};
    rc("const_arr_rej_bodyless_range", unchecked,
       [](Kit& k)
       {
           StructType* E {cm_item(k)};
           Function* g {k.fn("g", k.vd, {{"p", k.ptr(k.st(E))}, {"n", k.i32}})};
           cm_bodyless(k, g, k.b.range_atom(AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 0, k.at()),
                       k.b.range_atom(AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 0, k.at()));
       });
    rc("const_arr_rej_bodyless_holder", unchecked,
       [](Kit& k)
       {
           StructType* S {cm_shelf(k, cm_item(k))};
           Function* g {k.fn("g", k.vd, {{"p", k.ptr(k.st(S))}})};
           cm_bodyless(k, g, cm_owns(k, g, 0, 0), cm_owns(k, g, 0, 0));
       });
    rc("const_arr_rej_bodyless_member_array", unchecked,
       [](Kit& k)
       {
           StructType* S {cm_shelf(k, cm_item(k))};
           Function* g {k.fn("g", k.vd, {{"p", k.ptr(k.st(S))}})};
           cm_bodyless(k, g, k.b.atom(AtomKind::Owns, k.b.member_addr(k.F(g, 0), 0, k.at()), 0, k.at()),
                       k.b.atom(AtomKind::Owns, k.b.member_addr(k.F(g, 0), 0, k.at()), 0, k.at()));
       });
    rc("const_arr_rej_const_member", "is, or holds, an array of structures",
       [](Kit& k)
       {
           StructType* E {k.strukt("pt", {{"x", k.i32}})};
           StructType* S {cm_shelf(k, E)};
           S->members[0U].is_const = true;
           Function* f {k.fn("f", k.vd)};
           f->body = k.blkc({});
           k.done(f);
       });
    rc("const_arr_rej_block_of_holder", "a permission atom over an array of structures",
       [](Kit& k)
       {
           StructType* S {cm_shelf(k, cm_item(k))};
           Function* g {k.fn("g", k.vd, {{"p", k.ptr(k.st(S))}})};
           k.req(g, k.b.atom(AtomKind::OwnsBlock, k.F(g, 0), -1, k.at()));
           k.trusted(g);
           k.done(g);
       });
    rc("const_arr_rej_apply_array", "as the argument of an application (record 0078 item 10)",
       [](Kit& k)
       {
           StructType* E {cm_item(k)};
           Function* h {k.fn("last", k.i32, {{"a", k.ptr(k.st(E))}, {"n", k.i32}})};
           h->pure = true;
           k.req(h, k.land(k.ge_c(k.F(h, 1), k.i32, "1"),
                           k.b.range_atom(AtomKind::ReadsRange, k.F(h, 0), k.F(h, 1), 0, k.at())));
           h->pure_body = k.num(k.i32, "0");
           k.done(h);
           Global* g {k.prog.add_global("g", k.prog.array_of(k.st(E), 2U), k.at(), nullptr)};
           Function* f {k.fn("f", k.vd)};
           const Expr* app {k.b.apply(h, {k.b.global_addr(g, k.at()), k.num(k.i32, "2")}, "last(g, 2)", k.at())};
           f->body = k.blk({k.chk(k.eq(app, k.num(k.i32, "0")))});
           k.done(f);
       });
    rc("const_arr_rej_global", "holds an array of structures with a `const` member of a form that is not built",
       [](Kit& k)
       {
           StructType* S {cm_shelf(k, cm_cube(k))};
           k.prog.add_global("g", k.st(S), k.at());
           Function* f {k.fn("f", k.vd)};
           f->body = k.blkc({});
           k.done(f);
       });
}

} // namespace
