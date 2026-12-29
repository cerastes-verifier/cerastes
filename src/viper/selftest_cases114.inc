// (included by selftest.cpp) S15 session 5, record 0078 item 10 (Part M), and 13: `const` members of structures that are not themselves `const`.  A local or a by-value parameter's copy is frozen in its
// `const` leaves (`Var::frozen_members`), a structure global starts with their half, a whole-object `owns` atom asks and gives the half of them, a heap block's owner keeps `write`.  `const_mem_*`
// are the programs (a case that verifies beside a twin that fails at its own row), `const_mem_rej_*` check_program's refusals (`const_member_rules`, `frozen_rules`).
namespace {

// `struct item { const int id; int count; }`
StructType* cm_item(Kit& k)
{
    StructType* s {k.strukt("item", {{"id", k.i32}, {"count", k.i32}})};
    s->members[0U].is_const = true;
    return s;
}
// `struct cube { const int id; int m[2][3]; }`: an element that no array of structures with a `const` member may have
StructType* cm_cube(Kit& k)
{
    StructType* s {k.strukt("cube", {{"id", k.i32}, {"m", k.prog.array_of(k.prog.array_of(k.i32, 3U), 2U)}})};
    s->members[0U].is_const = true;
    return s;
}
// `struct pos { const int x; const int y; }`
StructType* cm_pos(Kit& k)
{
    StructType* s {k.strukt("pos", {{"x", k.i32}, {"y", k.i32}})};
    s->members[0U].is_const = true;
    s->members[1U].is_const = true;
    return s;
}
// `L = v;` where `L` is a member of the object `base` points to; with `frozen`, the statement that ends the initialization of the local
const Stmt* cm_set(Kit& k, const Expr* base, int member, const char* v, const Var* frozen = nullptr)
{
    const Stmt* s {k.lstore(base, member, k.num(k.i32, v))};
    return frozen != nullptr ? k.b.with_freezes(s, frozen) : s;
}
// A local `struct S name = {a, b};` with a `const` member: frozen in its members
Var* cm_local(Kit& k, Function* f, const char* name, const StructType* s)
{
    Var* x {k.scell(f, name, s)};
    f->mark_frozen(x, true);
    return x;
}
void cm_init(Kit& k, std::vector<const Stmt*>& body, const Var* x, const char* a, const char* b)
{
    body.push_back(k.decl(x, nullptr));
    body.push_back(cm_set(k, k.addr(x), 0, a));
    body.push_back(cm_set(k, k.addr(x), 1, b, x));
}
const Expr* cm_owns(Kit& k, Function* f, int i, int amount)
{
    return k.b.atom(AtomKind::Owns, k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name), amount, k.at());
}
// `void bump(struct item *p) requires(owns(*p) && p->count < 100) ensures(owns(*p) && p->count == old(p->count) + 1 [&& p->id == old(p->id)]) { p->count = p->count + 1; }`
Function* cm_bump(Kit& k, const StructType* s, bool says_id)
{
    Function* g {k.fn("bump", k.vd, {{"p", k.ptr(k.st(s))}})};
    k.req(g, k.land(cm_owns(k, g, 0, 0), k.lt(k.leaf(k.F(g, 0), 1), k.num(k.i32, "100"))));
    const Expr* kept {
        k.land(cm_owns(k, g, 0, 0), k.eq(k.leaf(k.F(g, 0), 1), k.add(k.old(k.leaf(k.F(g, 0), 1)), k.num(k.i32, "1"))))};
    k.ens(g, says_id ? k.land(kept, k.eq(k.leaf(k.F(g, 0), 0), k.old(k.leaf(k.F(g, 0), 0)))) : kept);
    g->body = k.blk({k.lstore(k.pv(g, 0), 1, k.add(k.leaf(k.pv(g, 0), 1), k.num(k.i32, "1")))});
    k.done(g);
    return g;
}

enum class CmLocal
{
    Good,    // the values stand, `count` is written, a call lends it
    Store,   // `*(int *)&s.id = 9;` behind the freeze
    Forgets, // the callee's `ensures` does not say `p->id == old(p->id)`
    Vacuity, // `check false` at the end fails
    Heap,    // a C heap block: `owns(*p)` in between, then `free`
    HeapVacuity
};

void cm_item_program(Kit& k, CmLocal mode)
{
    StructType* S {cm_item(k)};
    Function* bump {cm_bump(k, S, mode != CmLocal::Forgets)};
    const bool heap {mode == CmLocal::Heap || mode == CmLocal::HeapVacuity};
    Function* f {k.fn("f", k.vd)};
    std::vector<const Stmt*> body;
    if (heap)
    {
        const Type pt {k.ptr(k.st(S))};
        Function* mal {heap_alloc_view(k, "malloc", k.st(S), false)};
        Function* fre {heap_free_view(k, k.st(S))};
        Var* p {k.local(f, "p", pt)};
        body.push_back(k.decl(p, k.call(mal, {})));
        std::vector<const Stmt*> then;
        then.push_back(cm_set(k, k.pn(p), 0, "1"));
        then.push_back(cm_set(k, k.pn(p), 1, "2"));
        then.push_back(k.es(k.call(bump, {k.pn(p)})));
        then.push_back(
            k.chk(k.land(k.eq(k.leaf(k.pn(p), 0), k.num(k.i32, "1")), k.eq(k.leaf(k.pn(p), 1), k.num(k.i32, "3")))));
        then.push_back(k.es(k.call(fre, {k.pn(p)})));
        if (mode == CmLocal::HeapVacuity)
        {
            const Stmt* c {k.chk(k.no())};
            then.push_back(c);
            k.fail("check", c->loc);
        }
        body.push_back(k.iff(k.ne(k.pn(p), k.nul(pt)), k.blkc(std::move(then))));
    }
    else
    {
        Var* s {cm_local(k, f, "s", S)};
        cm_init(k, body, s, "1", "2");
        if (mode == CmLocal::Store)
        {
            const Stmt* w {cm_set(k, k.addr(s), 0, "9")};
            k.fail("permission", w->loc);
            body.push_back(w);
        }
        body.push_back(cm_set(k, k.addr(s), 1, "2"));
        body.push_back(k.es(k.call(bump, {k.addr(s)})));
        const Stmt* c {k.chk(
            k.land(k.eq(k.leaf(k.addr(s), 0), k.num(k.i32, "1")), k.eq(k.leaf(k.addr(s), 1), k.num(k.i32, "3"))))};
        if (mode == CmLocal::Forgets)
        {
            k.fail("check", c->loc);
        }
        body.push_back(c);
        if (mode == CmLocal::Vacuity)
        {
            const Stmt* v {k.chk(k.no())};
            body.push_back(v);
            k.fail("check", v->loc);
        }
    }
    f->body = k.blkc(std::move(body));
    k.done(f);
}

// `int get(struct item p) requires(p.id == 5) ensures(r == 5) { p.count = 7; return p.id; }` and its caller with a local
void cm_param_program(Kit& k, bool store)
{
    StructType* S {cm_item(k)};
    Function* g {k.fn("get", k.i32, {{"p", k.st(S)}})};
    g->mark_address_taken(g->param_var(0));
    g->mark_frozen(g->param_var(0), true);
    k.req(g, k.eq(k.b.field(k.F(g, 0), 0, k.at()), k.num(k.i32, "5")));
    k.ens(g, k.eq(k.R(g), k.num(k.i32, "5")));
    const Expr* self {k.addr(g->param_var(0))};
    std::vector<const Stmt*> gb;
    gb.push_back(cm_set(k, self, 1, "7"));
    if (store)
    {
        const Stmt* w {cm_set(k, k.addr(g->param_var(0)), 0, "6")};
        k.fail("permission", w->loc);
        gb.push_back(w);
    }
    gb.push_back(k.ret(k.leaf(k.addr(g->param_var(0)), 0)));
    g->body = k.blkc(std::move(gb));
    k.done(g);
}

// `struct outer { struct item in; int m; }`: the leaf under a nested structure is `const` where its member is
void cm_nested_program(Kit& k, bool store)
{
    StructType* I {cm_item(k)};
    StructType* O {k.strukt("outer", {{"in", k.st(I)}, {"m", k.i32}})};
    Function* f {k.fn("f", k.vd)};
    Var* o {cm_local(k, f, "o", O)};
    std::vector<const Stmt*> body;
    body.push_back(k.decl(o, nullptr));
    body.push_back(cm_set(k, k.mem(k.addr(o), 0), 0, "1"));
    body.push_back(cm_set(k, k.mem(k.addr(o), 0), 1, "2"));
    body.push_back(cm_set(k, k.addr(o), 1, "3", o));
    body.push_back(cm_set(k, k.addr(o), 1, "4"));
    body.push_back(cm_set(k, k.mem(k.addr(o), 0), 1, "5"));
    if (store)
    {
        const Stmt* w {cm_set(k, k.mem(k.addr(o), 0), 0, "9")};
        k.fail("permission", w->loc);
        body.push_back(w);
    }
    body.push_back(k.chk(k.eq(k.leaf(k.mem(k.addr(o), 0), 0), k.num(k.i32, "1"))));
    f->body = k.blkc(std::move(body));
    k.done(f);
}

// `struct tagged { const int tag[3]; int n; }`: the array member is frozen whole
void cm_array_program(Kit& k, bool store)
{
    StructType* T {k.strukt("tagged", {{"tag", k.prog.array_of(k.i32, 3U)}, {"n", k.i32}})};
    T->members[0U].is_const = true;
    Function* f {k.fn("f", k.vd)};
    Var* s {cm_local(k, f, "s", T)};
    const auto at = [&](const char* i)
    {
        return k.b.elem_addr(k.mem(k.addr(s), 0), k.num(k.i32, i), k.at(), ElemForm::Subscript);
    };
    std::vector<const Stmt*> body;
    body.push_back(k.decl(s, nullptr));
    body.push_back(k.store(at("0"), k.num(k.i32, "1")));
    body.push_back(k.store(at("1"), k.num(k.i32, "2")));
    body.push_back(k.store(at("2"), k.num(k.i32, "3")));
    body.push_back(cm_set(k, k.addr(s), 1, "0", s));
    body.push_back(cm_set(k, k.addr(s), 1, "1"));
    if (store)
    {
        const Stmt* w {k.store(at("2"), k.num(k.i32, "9"))};
        k.fail("permission", w->loc);
        body.push_back(w);
    }
    body.push_back(k.chk(k.eq(k.deref(at("2")), k.num(k.i32, "3"))));
    f->body = k.blkc(std::move(body));
    k.done(f);
}

// `static struct item g = {1, 2};` and `int main(void) { bump(&g); check(g.id == 1); }`: `program_start` gives the half of `g.id`
void cm_global_program(Kit& k, bool store)
{
    StructType* S {cm_item(k)};
    Function* bump {cm_bump(k, S, true)};
    Global* g {k.prog.add_global("g", k.st(S), k.at(), nullptr)};
    for (const char* v : {"1", "2"})
    {
        GlobalLeaf l;
        l.value = v;
        l.init = k.num(k.i32, v);
        g->leaves.push_back(l);
    }
    Function* m {k.fn("main", k.i32)};
    const auto at = [&]
    {
        return k.b.global_addr(g, k.at());
    };
    std::vector<const Stmt*> body;
    if (store)
    {
        const Stmt* w {cm_set(k, at(), 0, "9")};
        k.fail("permission", w->loc);
        body.push_back(w);
    }
    body.push_back(k.es(k.call(bump, {at()})));
    body.push_back(k.chk(k.land(k.eq(k.leaf(at(), 0), k.num(k.i32, "1")), k.eq(k.leaf(at(), 1), k.num(k.i32, "3")))));
    body.push_back(k.ret(k.num(k.i32, "0")));
    m->body = k.blkc(std::move(body));
    k.done(m);
    k.prog.set_entry(m);
}

// `void two(struct pos *p, struct pos *q) requires(owns(*p) && owns(*q)) ensures(owns(*p) && owns(*q)) {}` over a type whose every leaf is `const`: the two halves of a cell would fit, so
// the `requires` states `p != q`, and a call with one object fails at its own row
void cm_two_program(Kit& k, bool same)
{
    StructType* S {cm_pos(k)};
    const Type pt {k.ptr(k.st(S))};
    Function* g {k.fn("two", k.vd, {{"p", pt}, {"q", pt}})};
    k.req(g, k.land(cm_owns(k, g, 0, 0), cm_owns(k, g, 1, 1)));
    k.ens(g, k.land(cm_owns(k, g, 0, 0), cm_owns(k, g, 1, 1)));
    g->body = k.blk({});
    k.done(g);
    Function* f {k.fn("f", k.vd)};
    Var* s {cm_local(k, f, "s", S)};
    Var* t {cm_local(k, f, "t", S)};
    std::vector<const Stmt*> body;
    cm_init(k, body, s, "1", "2");
    cm_init(k, body, t, "3", "4");
    const Expr* c {k.call(g, {k.addr(s), k.addr(same ? s : t)})};
    if (same)
    {
        // every row of the call stands at its line: this one is the separation of the two atoms
        k.fail("permission", c->loc, 1U, "", "twice, but one of the two places is to be owned");
    }
    body.push_back(k.es(c));
    f->body = k.blkc(std::move(body));
    k.done(f);
}

// The loops' places of a `const` array member: of a local (an array place at the half), of a parameter held by `owns(*p)` (a range place at the half) and of a structure global in `main`
enum class CmLoop
{
    Local,
    Param,
    ParamStore,
    Global
};
void cm_loop_program(Kit& k, CmLoop mode)
{
    StructType* T {k.strukt("tagged", {{"tag", k.prog.array_of(k.i32, 3U)}, {"n", k.i32}})};
    T->members[0U].is_const = true;
    const bool param {mode == CmLoop::Param || mode == CmLoop::ParamStore};
    Global* g {nullptr};
    if (mode == CmLoop::Global)
    {
        g = k.prog.add_global("g", k.st(T), k.at(), nullptr);
        GlobalLeaf tag;
        for (const char* v : {"1", "2", "3"})
        {
            GlobalLeaf e;
            e.value = v;
            e.init = k.num(k.i32, v);
            tag.elems.push_back(e);
        }
        g->leaves.push_back(tag);
        GlobalLeaf n;
        n.value = "0";
        n.init = k.num(k.i32, "0");
        g->leaves.push_back(n);
    }
    Function* f {param          ? k.fn("walk", k.vd, {{"p", k.ptr(k.st(T))}})
                 : g != nullptr ? k.fn("main", k.i32)
                                : k.fn("f", k.vd)};
    Var* s {mode == CmLoop::Local ? cm_local(k, f, "s", T) : nullptr};
    const auto base = [&]() -> const Expr*
    {
        return param ? k.pv(f, 0) : g != nullptr ? k.b.global_addr(g, k.at()) : k.addr(s);
    };
    const auto tag = [&](const Expr* of)
    {
        return k.b.elem_addr(k.mem(of, 0), k.num(k.i32, "1"), k.at(), ElemForm::Subscript);
    };
    if (param)
    {
        const auto two = [&]
        {
            return k.eq(k.deref(tag(k.F(f, 0))), k.num(k.i32, "2"));
        };
        k.req(f, k.land(cm_owns(k, f, 0, 0), two()));
        k.ens(f, k.land(cm_owns(k, f, 0, 0), two()));
    }
    std::vector<const Stmt*> body;
    if (s != nullptr)
    {
        body.push_back(k.decl(s, nullptr));
        for (const char* i : {"0", "1", "2"})
        {
            body.push_back(k.store(k.b.elem_addr(k.mem(k.addr(s), 0), k.num(k.i32, i), k.at(), ElemForm::Subscript),
                                   k.num(k.i32, "2")));
        }
        body.push_back(cm_set(k, k.addr(s), 1, "0", s));
    }
    Var* i {k.local(f, "i", k.i32)};
    body.push_back(k.decl(i, k.num(k.i32, "0")));
    std::vector<const Stmt*> round;
    round.push_back(k.lstore(base(), 1, k.v(i)));
    if (mode == CmLoop::ParamStore)
    {
        const Stmt* w {k.store(tag(base()), k.num(k.i32, "9"))};
        k.fail("permission", w->loc);
        round.push_back(w);
    }
    round.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
    // an array place's values are kept by itself only where no write of the loop can reach the field, and `s.n = i` reaches `int`: the invariant states the value, over the place's permission
    std::vector<Clause> inv {k.cl(k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "2"))))};
    inv.push_back(k.cl(k.eq(k.deref(tag(base())), k.num(k.i32, "2"))));
    body.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "2")), std::move(inv), {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))},
                         k.blk(std::move(round))));
    if (!param)
    {
        body.push_back(k.chk(k.eq(k.deref(tag(base())), k.num(k.i32, "2"))));
    }
    if (g != nullptr)
    {
        body.push_back(k.ret(k.num(k.i32, "0")));
    }
    f->body = k.blkc(std::move(body));
    k.done(f);
    if (g != nullptr)
    {
        k.prog.set_entry(f);
    }
}

// The same over a type whose every member is `const` and one of them an array: the `requires` states the difference over the array part too
void cm_two_array_program(Kit& k, bool same)
{
    StructType* S {k.strukt("rec", {{"tag", k.prog.array_of(k.i32, 2U)}, {"n", k.i32}})};
    S->members[0U].is_const = true;
    S->members[1U].is_const = true;
    const Type pt {k.ptr(k.st(S))};
    Function* g {k.fn("two", k.vd, {{"p", pt}, {"q", pt}})};
    k.req(g, k.land(cm_owns(k, g, 0, 0), cm_owns(k, g, 1, 1)));
    k.ens(g, k.land(cm_owns(k, g, 0, 0), cm_owns(k, g, 1, 1)));
    g->body = k.blk({});
    k.done(g);
    Function* f {k.fn("f", k.vd)};
    Var* s {cm_local(k, f, "s", S)};
    Var* t {cm_local(k, f, "t", S)};
    std::vector<const Stmt*> body;
    for (const Var* v : {s, t})
    {
        body.push_back(k.decl(v, nullptr));
        for (const char* i : {"0", "1"})
        {
            body.push_back(k.store(k.b.elem_addr(k.mem(k.addr(v), 0), k.num(k.i32, i), k.at(), ElemForm::Subscript),
                                   k.num(k.i32, "2")));
        }
        body.push_back(cm_set(k, k.addr(v), 1, "0", v));
    }
    const Expr* c {k.call(g, {k.addr(s), k.addr(same ? s : t)})};
    if (same)
    {
        k.fail("permission", c->loc, 1U, "", "twice, but one of the two places is to be owned");
    }
    body.push_back(k.es(c));
    f->body = k.blkc(std::move(body));
    k.done(f);
}

// A contract that nothing checks over `struct item` (the `requires` holds `owns(*p)`)
void cm_trusted(Kit& k, int which)
{
    StructType* S {cm_item(k)};
    const Type pt {k.ptr(k.st(S))};
    Function* g {k.fn("g", k.vd, {{"p", pt}, {"q", pt}})};
    const auto p = [&]
    {
        return k.F(g, 0);
    };
    k.req(g, cm_owns(k, g, 0, 0));
    k.ens(g, cm_owns(k, g, 0, 0));
    if (which == 0)
    {
        k.ens(g, k.eq(k.leaf(p(), 0), k.num(k.i32, "5")));
    }
    else if (which == 1)
    {
        k.ens(g, k.lor(k.eq(k.leaf(p(), 1), k.num(k.i32, "0")), k.gt(k.leaf(p(), 0), k.num(k.i32, "0"))));
    }
    else
    {
        k.req(g, k.b.atom(AtomKind::Reads, k.F(g, 1), 1, k.at()));
        k.ens(g, k.b.atom(AtomKind::Reads, k.F(g, 1), 1, k.at()));
        k.ens(g, k.eq(k.leaf(k.F(g, 1), 0), k.num(k.i32, "5")));
    }
    k.trusted(g);
    k.done(g);
}

// A call of the loop that takes the whole half of a `const` leaf and does not say it (`LoopWrites::unsaid`): no row keeps the value; with `L == old(L)` in its `ensures` the row stands.
enum class CmLend
{
    Plain,      // `while (i < 2) { bump(&s); i++; }`: `s.count` from the invariant; verifies
    PlainAfter, // and `check(s.id == 1)` behind it fails: nothing says it
    PlainInv,   // an invariant `s.id == 1` is not preserved
    Kept,       // `bump` says `p->id == old(p->id)`: `check(s.id == 1)` verifies
    Nested,     // the call in an inner loop: the outer loop keeps no row either
    Param,      // `walk(p)` holds `owns(*p)` and lends it
    ParamKept,  // `walk`'s `ensures` says `p->id == old(p->id)`, and so does `bump`'s
    ParamWrong  // `walk`'s says it and `bump`'s does not: the postcondition fails
};
void cm_lend_program(Kit& k, CmLend mode)
{
    StructType* S {cm_item(k)};
    const bool says {mode == CmLend::Kept || mode == CmLend::ParamKept};
    Function* bump {cm_bump(k, S, says)};
    const bool param {mode == CmLend::Param || mode == CmLend::ParamKept || mode == CmLend::ParamWrong};
    Function* f {param ? k.fn("walk", k.vd, {{"p", k.ptr(k.st(S))}}) : k.fn("f", k.vd)};
    Var* s {param ? nullptr : cm_local(k, f, "s", S)};
    const auto base = [&]() -> const Expr*
    {
        return param ? k.pv(f, 0) : k.addr(s);
    };
    SrcLoc post;
    if (param)
    {
        const auto zero = [&]
        {
            return k.eq(k.leaf(k.F(f, 0), 1), k.num(k.i32, "0"));
        };
        k.req(f, k.land(cm_owns(k, f, 0, 0), zero()));
        const Expr* back {cm_owns(k, f, 0, 0)};
        if (mode != CmLend::Param)
        {
            back = k.land(back, k.eq(k.leaf(k.F(f, 0), 0), k.old(k.leaf(k.F(f, 0), 0))));
        }
        k.ens(f, back);
        post = f->ensures_.back().loc;
    }
    std::vector<const Stmt*> body;
    if (s != nullptr)
    {
        cm_init(k, body, s, "1", "2");
    }
    Var* i {k.local(f, "i", k.i32)};
    body.push_back(k.decl(i, k.num(k.i32, "0")));
    const auto bounds = [&](const Var* n)
    {
        return k.cl(k.land(k.le(k.num(k.i32, "0"), k.v(n)), k.le(k.v(n), k.num(k.i32, "2"))));
    };
    const auto counted = [&](const Expr* sum)
    {
        return k.cl(k.eq(k.leaf(base(), 1), sum));
    };
    const auto step = [&](const Var* n)
    {
        return k.asg(n, k.add(k.v(n), k.num(k.i32, "1")));
    };
    const auto measure = [&](const Var* n)
    {
        return std::vector<Clause> {k.cl(k.sub(k.num(k.i32, "2"), k.v(n)))};
    };
    // the count before the loop
    const auto start = [&]() -> const Expr*
    {
        return k.num(k.i32, param ? "0" : "2");
    };
    std::vector<const Stmt*> round;
    std::vector<Clause> inv {bounds(i)};
    if (mode == CmLend::Nested)
    {
        const auto outer = [&]
        {
            return k.add(start(), k.add(k.v(i), k.v(i)));
        };
        inv.push_back(counted(outer()));
        Var* j {k.local(f, "j", k.i32)};
        round.push_back(k.decl(j, k.num(k.i32, "0")));
        std::vector<Clause> inner {bounds(j)};
        inner.push_back(bounds(i));
        inner.push_back(counted(k.add(outer(), k.v(j))));
        round.push_back(k.whl(k.lt(k.v(j), k.num(k.i32, "2")), std::move(inner), measure(j),
                              k.blk({k.es(k.call(bump, {base()})), step(j)})));
    }
    else
    {
        inv.push_back(counted(k.add(start(), k.v(i))));
        round.push_back(k.es(k.call(bump, {base()})));
    }
    round.push_back(step(i));
    if (mode == CmLend::PlainInv)
    {
        inv.push_back(k.cl(k.eq(k.leaf(base(), 0), k.num(k.i32, "1"))));
        k.fail("invariant-preserved", inv.back().loc);
    }
    body.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "2")), std::move(inv), measure(i), k.blk(std::move(round))));
    if (!param)
    {
        const char* count {mode == CmLend::Nested ? "6" : "4"};
        body.push_back(k.chk(k.eq(k.leaf(base(), 1), k.num(k.i32, count))));
        if (mode == CmLend::PlainAfter || mode == CmLend::Kept)
        {
            const Stmt* c {k.chk(k.eq(k.leaf(base(), 0), k.num(k.i32, "1")))};
            body.push_back(c);
            if (mode == CmLend::PlainAfter)
            {
                k.fail("check", c->loc);
            }
        }
    }
    if (param)
    {
        const Stmt* out {k.ret(nullptr)};
        body.push_back(out);
        if (mode == CmLend::ParamWrong)
        {
            k.fail_with_note("postcondition", out->loc, post.line);
        }
    }
    f->body = k.blkc(std::move(body));
    k.done(f);
}

// The `const` members a call takes beside a place that keeps them: a parameter held by `reads(*p)` (a read share cannot be taken whole), and a written `reads(*q)` over the local that
// the loop lends (`written`)
void cm_lend_reads_program(Kit& k, bool written)
{
    StructType* S {cm_item(k)};
    Function* bump {cm_bump(k, S, false)};
    Function* f {written ? k.fn("f", k.vd) : k.fn("walk", k.vd, {{"p", k.ptr(k.st(S))}})};
    Var* s {cm_local(k, f, "s", S)};
    if (!written)
    {
        const auto reads = [&]
        {
            return k.b.atom(AtomKind::Reads, k.b.text(k.F(f, 0), "p"), 0, k.at());
        };
        k.req(f, reads());
        k.ens(f, k.land(reads(), k.eq(k.leaf(k.F(f, 0), 0), k.old(k.leaf(k.F(f, 0), 0)))));
    }
    std::vector<const Stmt*> body;
    cm_init(k, body, s, "1", "2");
    Var* q {written ? k.local(f, "q", k.ptr(k.st(S))) : nullptr};
    if (q != nullptr)
    {
        body.push_back(k.decl(q, k.addr(s)));
    }
    Var* i {k.local(f, "i", k.i32)};
    body.push_back(k.decl(i, k.num(k.i32, "0")));
    std::vector<Clause> inv {k.cl(k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "2"))))};
    inv.push_back(k.cl(k.eq(k.leaf(k.addr(s), 1), k.add(k.num(k.i32, "2"), k.v(i)))));
    if (q != nullptr)
    {
        inv.push_back(k.cl(k.b.atom(AtomKind::Reads, k.v(q), 1, k.at())));
    }
    body.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "2")), std::move(inv), {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))},
                         k.blk({k.es(k.call(bump, {k.addr(s)})), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))})));
    f->body = k.blkc(std::move(body));
    k.done(f);
}

// A structure global in `main` that the loop lends: `check(g.id == 1)` behind it holds where `bump` says `p->id == old(p->id)`
void cm_lend_global_program(Kit& k, bool says)
{
    StructType* S {cm_item(k)};
    Function* bump {cm_bump(k, S, says)};
    Global* g {k.prog.add_global("g", k.st(S), k.at(), nullptr)};
    for (const char* v : {"1", "2"})
    {
        GlobalLeaf l;
        l.value = v;
        l.init = k.num(k.i32, v);
        g->leaves.push_back(l);
    }
    Function* m {k.fn("main", k.i32)};
    const auto at = [&]
    {
        return k.b.global_addr(g, k.at());
    };
    std::vector<const Stmt*> body;
    Var* i {k.local(m, "i", k.i32)};
    body.push_back(k.decl(i, k.num(k.i32, "0")));
    std::vector<Clause> inv {k.cl(k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "2"))))};
    inv.push_back(k.cl(k.eq(k.leaf(at(), 1), k.add(k.num(k.i32, "2"), k.v(i)))));
    body.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "2")), std::move(inv), {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))},
                         k.blk({k.es(k.call(bump, {at()})), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))})));
    const Stmt* c {k.chk(k.eq(k.leaf(at(), 0), k.num(k.i32, "1")))};
    body.push_back(c);
    if (!says)
    {
        k.fail("check", c->loc);
    }
    body.push_back(k.ret(k.num(k.i32, "0")));
    m->body = k.blkc(std::move(body));
    k.done(m);
    k.prog.set_entry(m);
}

// A `const` array member lent whole in a loop: no value of it is kept behind
void cm_lend_array_program(Kit& k, bool wrong)
{
    StructType* T {k.strukt("tagged", {{"tag", k.prog.array_of(k.i32, 2U)}, {"n", k.i32}})};
    T->members[0U].is_const = true;
    const Type pt {k.ptr(k.st(T))};
    Function* g {k.fn("clear", k.vd, {{"p", pt}})};
    k.req(g, cm_owns(k, g, 0, 0));
    k.ens(g, k.land(cm_owns(k, g, 0, 0), k.eq(k.leaf(k.F(g, 0), 1), k.num(k.i32, "0"))));
    g->body = k.blk({k.lstore(k.pv(g, 0), 1, k.num(k.i32, "0"))});
    k.done(g);
    Function* f {k.fn("f", k.vd)};
    Var* s {cm_local(k, f, "s", T)};
    const auto at = [&](const char* i)
    {
        return k.b.elem_addr(k.mem(k.addr(s), 0), k.num(k.i32, i), k.at(), ElemForm::Subscript);
    };
    std::vector<const Stmt*> body;
    body.push_back(k.decl(s, nullptr));
    body.push_back(k.store(at("0"), k.num(k.i32, "1")));
    body.push_back(k.store(at("1"), k.num(k.i32, "2")));
    body.push_back(cm_set(k, k.addr(s), 1, "0", s));
    Var* i {k.local(f, "i", k.i32)};
    body.push_back(k.decl(i, k.num(k.i32, "0")));
    std::vector<Clause> inv {k.cl(k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "2"))))};
    body.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "2")), std::move(inv), {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))},
                         k.blk({k.es(k.call(g, {k.addr(s)})), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))})));
    if (wrong)
    {
        const Stmt* c {k.chk(k.eq(k.deref(at("1")), k.num(k.i32, "2")))};
        body.push_back(c);
        k.fail("check", c->loc);
    }
    f->body = k.blkc(std::move(body));
    k.done(f);
}

// Two atoms over a type whose every member is `const`, `owns(*p)` and `owns(*q)` or `reads(*q)`: one object for both fails at the call's row, called by name or, with `through`,
// through a pointer to a function (the dispatcher's and the trusted method's `requires` state the difference too)
void cm_pair_program(Kit& k, bool through, bool reads, bool same)
{
    StructType* S {cm_pos(k)};
    const Type pt {k.ptr(k.st(S))};
    const AtomKind second {reads ? AtomKind::Reads : AtomKind::Owns};
    const auto contract = [second](Kit& kk, Function* f)
    {
        const auto atoms = [&]
        {
            return kk.land(cm_owns(kk, f, 0, 0), kk.b.atom(second, kk.b.text(kk.F(f, 1), "q"), 1, kk.at()));
        };
        kk.req(f, atoms());
        kk.ens(f, atoms());
        // a contract that nothing checks says of every `const` member that `owns` holds that it kept its value
        for (int i {0}; i < (second == AtomKind::Owns ? 2 : 1); ++i)
        {
            for (int m {0}; m < 2; ++m)
            {
                kk.ens(f, kk.eq(kk.leaf(kk.F(f, i), m), kk.old(kk.leaf(kk.F(f, i), m))));
            }
        }
    };
    Function* g {k.fn("two", k.vd, {{"p", pt}, {"q", pt}})};
    contract(k, g);
    g->body = k.blk({});
    k.done(g);
    FnType* t {through ? FnSel::type(k, "void (struct pos *, struct pos *)", k.vd, {pt, pt}, contract) : nullptr};
    if (t != nullptr)
    {
        std::vector<SrcLoc> sites;
        sel_register(k, t, {g}, sites);
    }
    Function* f {through ? k.fn("f", k.vd, {{"fp", FnSel::ptr(t)}}) : k.fn("f", k.vd)};
    if (t != nullptr)
    {
        k.req(f, FnSel::nonnull(k, t, k.F(f, 0)));
    }
    Var* s {cm_local(k, f, "s", S)};
    Var* u {cm_local(k, f, "u", S)};
    std::vector<const Stmt*> body;
    cm_init(k, body, s, "1", "2");
    cm_init(k, body, u, "3", "4");
    const Expr* first {k.addr(s)};
    const Expr* other {k.addr(same ? s : u)};
    const Expr* c {t != nullptr ? k.call(t->call, {first, other, k.b.text(k.pv(f, 0), "fp")})
                                : k.call(g, {first, other})};
    if (same)
    {
        k.fail("permission", c->loc, 1U, "", "twice, but one of the two places is to be owned");
    }
    body.push_back(k.es(c));
    f->body = k.blkc(std::move(body));
    k.done(f);
    if (t != nullptr)
    {
        FnSel::body(k, t);
    }
}

// `(bool)p->id == (bool)cerastes_old(p->id)` as C writes it, over `f`'s first parameter
const Expr* cm_truth_kept(Kit& k, Function* f)
{
    const auto truth = [&](const Expr* x)
    {
        return k.b.bool_to_int(k.i32, k.b.to_bool(x, k.at()), k.at());
    };
    return k.eq(truth(k.leaf(k.F(f, 0), 0)), truth(k.old(k.leaf(k.F(f, 0), 0))));
}

// A contract that nothing checks over `struct item` (`struct rec` with a `const` array member for 4), each of which does not give a `const` leaf back unchanged
void cm_unsaid(Kit& k, int which)
{
    StructType* S {cm_item(k)};
    if (which == 3)
    {
        S->members[1U].is_const = true;
    }
    if (which == 4)
    {
        S = k.strukt("rec", {{"tag", k.prog.array_of(k.i32, 2U)}, {"n", k.i32}});
        S->members[0U].is_const = true;
    }
    Function* g {k.fn("g", k.vd, {{"p", k.ptr(k.st(S))}})};
    const auto kept = [&](int m)
    {
        return k.eq(k.leaf(k.F(g, 0), m), k.old(k.leaf(k.F(g, 0), m)));
    };
    k.req(g, cm_owns(k, g, 0, 0));
    if (which == 0) // silent
    {
        k.ens(g, cm_owns(k, g, 0, 0));
    }
    else if (which == 1) // the object does not come back
    {
        k.ens(g, kept(0));
    }
    else if (which == 2) // kept under a condition that the `requires` does not have
    {
        k.ens(g, cm_owns(k, g, 0, 0));
        k.ens(g, k.lor(k.eq(k.leaf(k.F(g, 0), 1), k.num(k.i32, "0")), kept(0)));
    }
    else if (which == 3) // one of two
    {
        k.ens(g, cm_owns(k, g, 0, 0));
        k.ens(g, kept(1));
    }
    else if (which == 5) // the truth value alone: `(bool)p->id == (bool)cerastes_old(p->id)`
    {
        k.ens(g, cm_owns(k, g, 0, 0));
        k.ens(g, cm_truth_kept(k, g));
    }
    else if (
        which ==
        6) // two casts that lose bits: `(unsigned char)(unsigned)p->id == (unsigned char)(unsigned)cerastes_old(p->id)`
    {
        const auto cut = [&](const Expr* x)
        {
            return k.b.convert(k.u8, k.b.convert(k.u32, x, true, k.at()), true, k.at());
        };
        k.ens(g, cm_owns(k, g, 0, 0));
        k.ens(g, k.eq(cut(k.leaf(k.F(g, 0), 0)), cut(k.old(k.leaf(k.F(g, 0), 0)))));
    }
    else // a `const` array member, element by element
    {
        const auto elem = [&](const char* i)
        {
            return k.deref(k.b.elem_addr(k.mem(k.F(g, 0), 0), k.num(k.i32, i), k.at(), ElemForm::Subscript));
        };
        k.ens(g, cm_owns(k, g, 0, 0));
        k.ens(g, k.land(k.eq(elem("0"), k.old(elem("0"))), k.eq(elem("1"), k.old(elem("1")))));
    }
    k.trusted(g);
    k.done(g);
}

// Audit M2, issue 1: an `ensures` that restates only the truth value, `(bool)p->id == (bool)cerastes_old(p->id)`, keeps no value
void cm_lend_truth_program(Kit& k, bool wrong)
{
    StructType* S {cm_item(k)};
    Function* g {k.fn("touch", k.vd, {{"p", k.ptr(k.st(S))}})};
    k.req(g, cm_owns(k, g, 0, 0));
    k.ens(g, k.land(cm_owns(k, g, 0, 0),
                    k.eq(k.b.to_bool(k.leaf(k.F(g, 0), 0), k.at()), k.b.to_bool(k.old(k.leaf(k.F(g, 0), 0)), k.at()))));
    g->body = k.blk({k.lstore(k.pv(g, 0), 1, k.num(k.i32, "0"))});
    k.done(g);
    Function* f {k.fn("f", k.vd)};
    Var* s {cm_local(k, f, "s", S)};
    std::vector<const Stmt*> body;
    cm_init(k, body, s, "1", "2");
    Var* i {k.local(f, "i", k.i32)};
    body.push_back(k.decl(i, k.num(k.i32, "0")));
    std::vector<Clause> inv {k.cl(k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "2"))))};
    body.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "2")), std::move(inv), {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))},
                         k.blk({k.es(k.call(g, {k.addr(s)})), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))})));
    if (wrong)
    {
        const Stmt* c {k.chk(k.eq(k.leaf(k.addr(s), 0), k.num(k.i32, "1")))};
        body.push_back(c);
        k.fail("check", c->loc);
    }
    f->body = k.blkc(std::move(body));
    k.done(f);
}

// Audit M2, issue 2: `const struct in *q = &o->k;` with `const struct in k;` holds `q->x` at the const share, though no member of `struct in` is `const`: a heap place keeps no value of
// a field that a call of the loop takes (`q` is declared before `o`: its place comes first)
void cm_lend_member_ptr_program(Kit& k, bool wrong)
{
    StructType* I {k.strukt("in", {{"x", k.i32}})};
    StructType* O {k.strukt("outer", {{"k", k.st(I)}, {"m", k.i32}})};
    O->members[0U].is_const = true;
    const Type pt {k.ptr(k.st(O))};
    Function* mk {k.fn("mk", pt)};
    k.ens(mk, k.lor(k.eq(k.R(mk), k.nul(pt)), k.b.atom(AtomKind::Owns, k.b.text(k.R(mk), "r"), 0, k.at())));
    k.trusted(mk);
    k.done(mk);
    Function* g {k.fn("set", k.vd, {{"p", pt}})};
    k.req(g, cm_owns(k, g, 0, 0));
    k.ens(g, cm_owns(k, g, 0, 0));
    g->body = k.blk({k.lstore(k.pv(g, 0), 1, k.num(k.i32, "0"))});
    k.done(g);
    // a heap program: the places of the loop are those of the pointer variables too
    Function* fr {heap_free_view(k, k.i32)};
    Function* hp {k.fn("hp", k.vd)};
    Function* mal {heap_alloc_view(k, "malloc", k.i32, false)};
    Var* h {k.local(hp, "h", k.ptr(k.i32))};
    hp->body = k.blkc({k.decl(h, k.call(mal, {})), k.es(k.call(fr, {k.pn(h)}))});
    k.done(hp);
    Function* f {k.fn("f", k.vd)};
    Var* q {k.local(f, "q", k.ptr(k.st(I)))};
    Var* o {k.local(f, "o", pt)};
    Var* i {k.local(f, "i", k.i32)};
    std::vector<const Stmt*> then;
    then.push_back(k.asg(q, k.mem(k.pn(o), 0)));
    then.push_back(k.decl(i, k.num(k.i32, "0")));
    std::vector<Clause> inv {k.cl(k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3"))))};
    then.push_back(
        k.whl(k.lt(k.v(i), k.num(k.i32, "3")), std::move(inv), {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
              k.blk({k.es(k.call(g, {k.pn(o)})),
                     k.iff(k.eq(k.leaf(k.pn(q), 0), k.num(k.i32, "7")), k.blk({k.asg(i, k.num(k.i32, "2"))})),
                     k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))})));
    if (wrong)
    {
        const Stmt* c {k.chk(k.eq(k.leaf(k.pn(q), 0), k.num(k.i32, "7")))};
        then.push_back(c);
        k.fail("check", c->loc);
    }
    std::vector<const Stmt*> body {k.decl(q, nullptr), k.decl(o, k.call(mk, {}))};
    body.push_back(k.iff(k.ne(k.pn(o), k.nul(pt)), k.blkc(std::move(then))));
    f->body = k.blkc(std::move(body));
    k.done(f);
}

void define_const_mem_cases()
{
    const auto item = [](const char* name, const char* doc, CmLocal mode)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               cm_item_program(k, mode);
           });
    };
    item("const_mem_local", "a local with a `const` member: frozen in it, written in the other, lent whole",
         CmLocal::Good);
    item("const_mem_local_store", "a store into the `const` member behind the freeze has no `write`", CmLocal::Store);
    item("const_mem_local_forgets", "a lend gives the whole half: the value is known after it only from the `ensures`",
         CmLocal::Forgets);
    item("const_mem_local_vacuity", "`check false` fails", CmLocal::Vacuity);
    item("const_mem_heap", "a heap block's owner keeps the other half across the call, and `free` gets `write`",
         CmLocal::Heap);
    item("const_mem_heap_vacuity", "`check false` behind the `free` fails", CmLocal::HeapVacuity);
    const auto both = [](const char* name, const char* doc, void (*build)(Kit&, bool), bool second)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               build(k, second);
           });
    };
    both("const_mem_param", "a by-value parameter's copy", cm_param_program, false);
    both("const_mem_param_store", "a store into its `const` member", cm_param_program, true);
    both("const_mem_nested", "a `const` member of a nested structure", cm_nested_program, false);
    both("const_mem_nested_store", "a store into it", cm_nested_program, true);
    both("const_mem_array", "a `const` array member, frozen whole", cm_array_program, false);
    both("const_mem_array_store", "a store into an element of it", cm_array_program, true);
    both("const_mem_global", "a structure global in `main`: `program_start` gives the half", cm_global_program, false);
    both("const_mem_global_store", "a store into its `const` member", cm_global_program, true);
    both("const_mem_two", "two `owns` atoms over a type whose every member is `const`", cm_two_program, false);
    both("const_mem_two_same", "one object for both: the call's row", cm_two_program, true);
    both("const_mem_two_array", "the same with an array member: its part is told apart by the `requires` too",
         cm_two_array_program, false);
    both("const_mem_two_array_same", "one object for both: the call's row", cm_two_array_program, true);

    const auto lend = [](const char* name, const char* doc, CmLend mode)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               cm_lend_program(k, mode);
           });
    };
    lend("const_mem_lend_loop", "a loop that lends the object to a callee that says nothing of its `const` member",
         CmLend::Plain);
    lend("const_mem_lend_loop_after", "nothing keeps the value behind the loop", CmLend::PlainAfter);
    lend("const_mem_lend_loop_inv", "an invariant over it is not preserved", CmLend::PlainInv);
    lend("const_mem_lend_loop_kept", "with `p->id == old(p->id)` in the `ensures` the loop keeps the value",
         CmLend::Kept);
    lend("const_mem_lend_nested", "the call in an inner loop: the outer loop keeps no row either", CmLend::Nested);
    lend("const_mem_lend_param", "a parameter held by `owns(*p)` and lent in a loop", CmLend::Param);
    lend("const_mem_lend_param_kept", "and its value is known where both contracts say it", CmLend::ParamKept);
    lend("const_mem_lend_param_unsaid", "where the callee does not say it, the function's postcondition fails",
         CmLend::ParamWrong);
    both("const_mem_lend_reads", "a parameter's read share keeps the value beside a call that takes another object",
         cm_lend_reads_program, false);
    both("const_mem_lend_written", "a written `reads(*q)` over the object that the loop lends", cm_lend_reads_program,
         true);
    both("const_mem_lend_global", "a structure global in `main`, lent with `p->id == old(p->id)`",
         cm_lend_global_program, true);
    both("const_mem_lend_global_unsaid", "without it nothing keeps the value", cm_lend_global_program, false);
    both("const_mem_lend_array", "a `const` array member lent in a loop", cm_lend_array_program, false);
    both("const_mem_lend_array_after", "no value of it is kept behind the loop", cm_lend_array_program, true);
    const auto pair = [](const char* name, const char* doc, bool through, bool reads, bool same)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               cm_pair_program(k, through, reads, same);
           });
    };
    pair("const_mem_reads_owns", "`owns(*p)` beside `reads(*q)` over an all-`const` type", false, true, false);
    pair("const_mem_reads_owns_same", "one object for both: the call's row", false, true, true);
    pair("const_mem_fnptr_two", "two `owns` atoms in a contract type, called through a pointer", true, false, false);
    pair("const_mem_fnptr_two_same", "one object for both: the row of the dispatcher's call", true, false, true);
    pair("const_mem_fnptr_reads", "`reads(*q)` beside `owns(*p)` through a pointer", true, true, false);
    pair("const_mem_fnptr_reads_same", "one object for both: the row of the dispatcher's call", true, true, true);

    const auto loop = [](const char* name, const char* doc, CmLoop mode)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               cm_loop_program(k, mode);
           });
    };
    loop("const_mem_loop_local", "a loop holds the place of a `const` array member at the half", CmLoop::Local);
    loop("const_mem_loop_param", "a parameter held by `owns(*p)`: its `const` array member's place takes the half",
         CmLoop::Param);
    loop("const_mem_loop_param_store", "a store into it in the loop has no `write`", CmLoop::ParamStore);
    loop("const_mem_loop_global", "a structure global in `main`: its `const` array member's place at the half",
         CmLoop::Global);

    both("const_mem_lend_truth", "an `ensures` that says only the truth value of the member keeps no value",
         cm_lend_truth_program, false);
    both("const_mem_lend_truth_after", "nothing says the value behind the loop", cm_lend_truth_program, true);
    both("const_mem_lend_member_ptr",
         "a pointer to a `const` member structure keeps no value of a field the loop's call takes",
         cm_lend_member_ptr_program, false);
    both("const_mem_lend_member_ptr_after", "nothing says the value behind the loop", cm_lend_member_ptr_program, true);

    rc("const_mem_rej_not_frozen", "has a `const` member and is not frozen",
       [](Kit& k)
       {
           StructType* S {cm_item(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {k.scell(f, "s", S)};
           f->body = k.blkc({k.decl(v, nullptr)});
           k.done(f);
       });
    rc("const_mem_rej_param_not_frozen", "has a `const` member and is not frozen",
       [](Kit& k)
       {
           StructType* S {cm_item(k)};
           Function* f {k.fn("f", k.vd, {{"p", k.st(S)}})};
           f->mark_address_taken(f->param_var(0));
           f->body = k.blkc({});
           k.done(f);
       });
    rc("const_mem_rej_param_disagree", "disagree on being frozen",
       [](Kit& k)
       {
           StructType* S {cm_item(k)};
           Function* f {k.fn("f", k.vd, {{"p", k.st(S)}})};
           f->mark_address_taken(f->param_var(0));
           f->mark_frozen(f->param_var(0), true);
           f->params[0U].frozen_members = false;
           f->body = k.blkc({});
           k.done(f);
       });
    rc("const_mem_rej_members_of_no_const", "is no structure with a `const` member",
       [](Kit& k)
       {
           StructType* S {k.strukt("s", {{"a", k.i32}})};
           Function* f {k.fn("f", k.vd)};
           Var* v {cm_local(k, f, "s", S)};
           f->body = k.blkc({k.b.with_freezes(k.decl(v, nullptr), v)});
           k.done(f);
       });
    rc("const_mem_rej_members_without_freeze", "frozen in its members without being frozen",
       [](Kit& k)
       {
           StructType* S {cm_item(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {k.scell(f, "s", S)};
           v->frozen_members = true;
           f->body = k.blkc({k.decl(v, nullptr)});
           k.done(f);
       });
    rc("const_mem_rej_array_of_structs", "holds an array of structures",
       [](Kit& k)
       {
           StructType* E {cm_cube(k)};
           StructType* S {k.strukt("w", {{"v", k.prog.array_of(k.st(E), 2U)}})};
           Function* f {k.fn("f", k.vd)};
           Var* v {cm_local(k, f, "s", S)};
           f->body = k.blkc({k.b.with_freezes(k.decl(v, nullptr), v)});
           k.done(f);
       });
    rc("const_mem_rej_object_owning", "is an object with a `const` member and an `owning`",
       [](Kit& k)
       {
           StructType* S {k.strukt("s", {{"id", k.i32}, {"p", k.ptr(k.i32)}})};
           S->members[0U].is_const = true;
           S->members[1U].owning = true;
           Function* f {k.fn("f", k.vd)};
           Var* v {cm_local(k, f, "s", S)};
           f->body = k.blkc({k.b.with_freezes(k.decl(v, nullptr), v)});
           k.done(f);
       });
    rc("const_mem_rej_member_owning", "is, or holds, an `owning`",
       [](Kit& k)
       {
           StructType* S {k.strukt("s", {{"p", k.ptr(k.i32)}})};
           S->members[0U].is_const = true;
           S->members[0U].owning = true;
           Function* f {k.fn("f", k.vd)};
           f->body = k.blkc({});
           k.done(f);
       });
    rc("const_mem_rej_member_holds_owning", "is, or holds, an `owning`",
       [](Kit& k)
       {
           StructType* T {k.strukt("t", {{"p", k.ptr(k.i32)}})};
           T->members[0U].owning = true;
           StructType* S {k.strukt("s", {{"t", k.st(T)}})};
           S->members[0U].is_const = true;
           Function* f {k.fn("f", k.vd)};
           f->body = k.blkc({});
           k.done(f);
       });
    rc("const_mem_rej_jump_over", "skips a declaration",
       [](Kit& k)
       {
           StructType* S {cm_item(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {cm_local(k, f, "s", S)};
           const int id {k.jid()};
           f->body = k.blkc({k.go(id), k.b.with_freezes(k.decl(v, nullptr), v), k.lab(id)});
           k.done(f);
       });
    rc("const_mem_rej_case_behind", "a case label behind the declaration",
       [](Kit& k)
       {
           StructType* S {cm_item(k)};
           Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
           Var* v {cm_local(k, f, "s", S)};
           const int id {k.jid()};
           f->body = k.blkc({k.sw(k.pv(f, 0),
                                  k.blkc({k.cs(k.num(k.i32, "0")), k.b.with_freezes(k.decl(v, nullptr), v),
                                          k.cs(k.num(k.i32, "1")), k.brk(id)}),
                                  id)});
           k.done(f);
       });
    rc("const_mem_rej_between", "is not of its initialization",
       [](Kit& k)
       {
           StructType* S {cm_item(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {cm_local(k, f, "s", S)};
           const Stmt* d {k.decl(v, nullptr)};
           const Stmt* mid {k.es(k.eq(k.leaf(k.addr(v), 1), k.num(k.i32, "0")))};
           const Stmt* last {cm_set(k, k.addr(v), 0, "1", v)};
           f->body = k.blkc({d, mid, last});
           k.done(f);
       });
    rc("const_mem_rej_twice", "a second statement freezes",
       [](Kit& k)
       {
           StructType* S {cm_item(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {cm_local(k, f, "s", S)};
           const Stmt* d {k.b.with_freezes(k.decl(v, nullptr), v)};
           const Stmt* s {cm_set(k, k.addr(v), 0, "1", v)};
           f->body = k.blkc({d, s});
           k.done(f);
       });
    const auto trusted = [](const char* name, int which)
    {
        rc(name, "other than as `L == cerastes_old(L)`",
           [=](Kit& k)
           {
               cm_trusted(k, which);
           });
    };
    trusted("const_mem_rej_contract_value", 0);
    trusted("const_mem_rej_contract_guarded", 1);
    trusted("const_mem_rej_contract_second_param", 2);
    const auto unsaid = [](const char* name, const char* message, int which)
    {
        rc(name, message,
           [=](Kit& k)
           {
               cm_unsaid(k, which);
           });
    };
    unsaid("const_mem_rej_contract_silent", "a `const` member it holds by `owns` kept its value", 0);
    unsaid("const_mem_rej_contract_no_return", "does not give back an object with a `const` member", 1);
    unsaid("const_mem_rej_contract_stronger_guard", "a `const` member it holds by `owns` kept its value", 2);
    unsaid("const_mem_rej_contract_one_of_two", "a `const` member it holds by `owns` kept its value", 3);
    unsaid("const_mem_rej_contract_array", "a `const` member it holds by `owns` kept its value", 4);
    unsaid("const_mem_rej_contract_truth", "other than as `L == cerastes_old(L)`", 5);
    unsaid("const_mem_rej_contract_cast", "other than as `L == cerastes_old(L)`", 6);
    rc("const_mem_rej_contract_truth_type", "other than as `L == cerastes_old(L)`",
       [](Kit& k)
       {
           StructType* S {cm_item(k)};
           FnType* t {FnSel::type(k, "void (struct item *)", k.vd, {k.ptr(k.st(S))},
                                  [](Kit& kk, Function* f)
                                  {
                                      kk.req(f, cm_owns(kk, f, 0, 0));
                                      kk.ens(f, cm_owns(kk, f, 0, 0));
                                      kk.ens(f, cm_truth_kept(kk, f));
                                  })};
           Function* g {k.fn("g", k.vd, {{"fp", FnSel::ptr(t)}})};
           g->body = k.blk({});
           k.done(g);
           FnSel::body(k, t);
       });
    rc("const_mem_rej_range", "a range permission atom over elements with a `const` member",
       [](Kit& k)
       {
           StructType* S {cm_cube(k)};
           Function* g {k.fn("g", k.vd, {{"p", k.ptr(k.st(S))}, {"n", k.i32}})};
           k.req(g, k.b.range_atom(AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 0, k.at()));
           k.ens(g, k.b.range_atom(AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 0, k.at()));
           k.trusted(g);
           k.done(g);
       });
    rc("const_mem_rej_array_member_atom", "a permission atom over an array of structures",
       [](Kit& k)
       {
           StructType* E {cm_cube(k)};
           StructType* S {k.strukt("w", {{"v", k.prog.array_of(k.st(E), 2U)}})};
           Function* g {k.fn("g", k.vd, {{"p", k.ptr(k.st(S))}})};
           k.req(g, cm_owns(k, g, 0, 0));
           k.ens(g, cm_owns(k, g, 0, 0));
           k.trusted(g);
           k.done(g);
       });
    rc("const_mem_rej_marked", "a marked parameter",
       [](Kit& k)
       {
           StructType* S {cm_item(k)};
           Function* g {k.fn("g", k.vd, {{"p", k.ptr(k.st(S))}})};
           g->params[0U].init = InitMarker::MustInit;
           k.req(g, cm_owns(k, g, 0, 0));
           k.ens(g, cm_owns(k, g, 0, 0));
           k.trusted(g);
           k.done(g);
       });

    // ---- record 0082 items 6 and 10 beside item 10 of 0078: an array member as the argument of a quantifier and of a `pure` application, under a member declared `const` ----
    // `cerastes_forall(all, a, n)` with the body `0 <= i && i < n` implies `a[i] >= 0`
    const auto over = [](Kit& k, const Expr* a, const Expr* count)
    {
        const Expr* i {k.b.bound(0, k.i32.int_type, "i", k.at())};
        const Expr* x {k.b.forall_arg(0, 0, k.ptr(k.i32), "a", k.at())};
        const Expr* n {k.b.forall_arg(0, 1, k.i32, "n", k.at())};
        const Expr* in {k.land(k.ge_c(i, k.i32, "0"), k.lt(i, n))};
        const Expr* body {k.lor(k.lnot(in), k.ge_c(k.deref(k.b.elem_addr(x, i, k.at())), k.i32, "0"))};
        return k.b.forall(0, k.i32.int_type, body, {a, count}, "forall(all)", "all", k.at());
    };
    // `pure int last(const int *a, int n) requires(1 <= n && reads_range(a, n)) { return a[n - 1]; }`
    const auto last_fn = [](Kit& k)
    {
        Function* h {k.fn("last", k.i32, {{"a", k.ptr(k.i32)}, {"n", k.i32}})};
        h->pure = true;
        k.req(h, k.land(k.ge_c(k.F(h, 1), k.i32, "1"),
                        k.b.range_atom(AtomKind::ReadsRange, k.F(h, 0), k.F(h, 1), 0, k.at())));
        h->pure_body = k.deref(k.b.elem_addr(k.F(h, 0), k.sub(k.F(h, 1), k.num(k.i32, "1")), k.at()));
        k.done(h);
        return h;
    };
    // `struct w { const int id; int a[3]; }`, or `{ int id; const int a[3]; }`, or (`nested`) `{ int id; const struct { int a[3]; } t; }`
    enum class CmArr
    {
        Mutable,
        ConstArray,
        ConstStruct
    };
    const auto cm_arr = [](Kit& k, CmArr form)
    {
        if (form == CmArr::ConstStruct)
        {
            StructType* t {k.strukt("t", {{"a", k.prog.array_of(k.i32, 3U)}})};
            StructType* s {k.strukt("w", {{"id", k.i32}, {"t", k.st(t)}})};
            s->members[1U].is_const = true;
            return s;
        }
        StructType* s {k.strukt("w", {{"id", k.i32}, {"a", k.prog.array_of(k.i32, 3U)}})};
        s->members[form == CmArr::Mutable ? 0U : 1U].is_const = true;
        return s;
    };
    // `base->a`, or `base->t.a`
    const auto cm_member = [](Kit& k, const Expr* base, CmArr form)
    {
        const Expr* m {form == CmArr::ConstStruct ? k.mem(k.mem(base, 1), 0) : k.mem(base, 1)};
        return k.b.text(m, "s.a");
    };
    // A local `struct w s = {1, {1, 1, last}};`, frozen in its members; then `check(all(s.a, 3))` (`apply`: `check(last(s.a, 3) == last)`; `loop`: the clause as a loop's invariant too)
    const auto local_program = [=](Kit& k, int last, bool apply, bool loop)
    {
        const StructType* S {cm_arr(k, CmArr::Mutable)};
        const Function* h {apply ? last_fn(k) : nullptr};
        Function* f {k.fn("f", k.vd)};
        Var* s {cm_local(k, f, "s", S)};
        std::vector<const Stmt*> body {k.decl(s, nullptr), cm_set(k, k.addr(s), 0, "1")};
        for (int j {0}; j < 3; ++j)
        {
            const Stmt* w {k.store(k.b.elem_addr(k.mem(k.addr(s), 1), k.num(k.i32, std::to_string(j)), k.at()),
                                   k.num(k.i32, std::to_string(j == 2 ? last : 1)))};
            body.push_back(j == 2 ? k.b.with_freezes(w, s) : w);
        }
        const auto claim = [&]()
        {
            return apply ? k.eq(k.b.apply(h, {cm_member(k, k.addr(s), CmArr::Mutable), k.num(k.i32, "3")},
                                          "last(s.a, 3)", k.at()),
                                k.num(k.i32, "1"))
                         : over(k, cm_member(k, k.addr(s), CmArr::Mutable), k.num(k.i32, "3"));
        };
        if (loop)
        {
            Var* i {k.local(f, "i", k.i32)};
            body.push_back(k.decl(i, k.num(k.i32, "0")));
            const Clause user {k.cl(claim())};
            body.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "3")),
                                 {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.num(k.i32, "3")))), user},
                                 {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blk({k.incS(i)})));
            if (last != 1)
            {
                k.fail("invariant-entry", user.loc);
            }
        }
        else
        {
            const Stmt* c {k.chk(claim())};
            body.push_back(c);
            if (last != 1)
            {
                k.fail("check", c->loc);
            }
        }
        f->body = k.blkc(body);
        k.done(f);
    };
    const auto local_case = [=](const char* name, const char* doc, int last, bool apply, bool loop)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               local_program(k, last, apply, loop);
           });
    };
    local_case("const_mem_forall_local", "check all(s.a, 3) of a local whose `const` member is another one", 1, false,
               false);
    local_case("const_mem_forall_local_wrong", "s.a[2] is -1", -1, false, false);
    local_case("const_mem_forall_local_loop", "the same clause as a loop invariant", 1, false, true);
    local_case("const_mem_forall_local_loop_wrong", "s.a[2] is -1: invariant-entry", -1, false, true);
    local_case("const_mem_apply_local", "check last(s.a, 3) == 1 of such a local", 1, true, false);
    local_case("const_mem_apply_local_wrong", "s.a[2] is 7", 7, true, false);

    // `void f(struct w *p) requires(reads(*p) && all(p->a, 3))`, or (`apply`) `requires(reads(*p) && last(p->a, 3) >= 0)`
    const auto refused = [=](const char* name, CmArr form, bool apply, const char* text)
    {
        rc(name, text,
           [=](Kit& k)
           {
               const StructType* S {cm_arr(k, form)};
               const Function* h {apply ? last_fn(k) : nullptr};
               Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
               const Expr* a {cm_member(k, k.F(f, 0), form)};
               const Expr* q {apply ? k.ge_c(k.b.apply(h, {a, k.num(k.i32, "3")}, "last(p->a, 3)", k.at()), k.i32, "0")
                                    : over(k, a, k.num(k.i32, "3"))};
               k.req(f, k.land(k.b.atom(AtomKind::Reads, k.b.text(k.F(f, 0), "p"), 0, k.at()), q));
               f->body = k.blk({});
               k.done(f);
           });
    };
    const char* const member_text {"an array member as the argument of a quantifier that is not taken here"};
    refused("const_mem_rej_forall_const_array", CmArr::ConstArray, false, member_text);
    refused("const_mem_rej_forall_const_struct", CmArr::ConstStruct, false, member_text);
    refused("const_mem_rej_apply_const_array", CmArr::ConstArray, true,
            "a pointer to an array is the type of a row parameter");
    refused("const_mem_rej_apply_const_struct", CmArr::ConstStruct, true,
            "a pointer to an array is the type of a row parameter");
    // a whole-frozen local is no root (a global structure that is `const` neither: `fqa_rej_const_global`)
    rc("const_mem_rej_forall_frozen_local", member_text,
       [=](Kit& k)
       {
           const StructType* S {k.strukt("w", {{"id", k.i32}, {"a", k.prog.array_of(k.i32, 3U)}})};
           Function* f {k.fn("f", k.vd)};
           Var* s {k.scell(f, "s", S)};
           f->mark_frozen(s);
           const Stmt* d {k.b.with_freezes(k.decl(s, nullptr), s)};
           f->body = k.blkc({d, k.chk(over(k, cm_member(k, k.addr(s), CmArr::Mutable), k.num(k.i32, "3")))});
           k.done(f);
       });
}

} // namespace
