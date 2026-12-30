// (included by selftest.cpp) S20, record 0085: what a loop keeps, by the target of its stores.  `lk_*_kept` is a place no store of the loop can write (rules A, B and C),
// beside `lk_*_fail`, the same program with the place really written (by a pointer, by the same member, by a callee); then the shapes item 4 never spares, the loops that
// spare nothing (a `fold` or an `unfold`, a call of a function with an instance in its contract), and the trigger of a values-kept row that only rules A to C
// give.  `cell_kit`, `pred_inst` and `pb_has` are the earlier files'.
namespace {

// `int i = 0; while (i < 3) inv(0 <= i <= 3) dec(3 - i) { <body>; i = i + 1; }`, the statements added to `top`
void lk_loop(Kit& k, Function* f, std::vector<const Stmt*>& top, std::vector<const Stmt*> body,
             const Expr* extra = nullptr)
{
    Var* i {k.local(f, "i", k.i32)};
    const Expr* bounds {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
    body.push_back(k.incS(i));
    std::vector<Clause> inv {k.cl(bounds)};
    if (extra != nullptr)
    {
        inv.push_back(k.cl(extra));
    }
    top.push_back(k.decl(i, k.num(k.i32, "0")));
    top.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "3")), std::move(inv), {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                        k.blkc(std::move(body))));
}

// `struct G s; s.x = a; s.y = b;` in a cell
Var* lk_local(Kit& k, Function* f, std::vector<const Stmt*>& top, const char* name, const StructType* s, const Expr* a,
              const Expr* b)
{
    Var* v {k.scell(f, name, s)};
    top.push_back(k.decl(v, nullptr));
    top.push_back(k.lstore(k.addr(v), 0, a));
    top.push_back(k.lstore(k.addr(v), 1, b));
    return v;
}

void define_loop_keep_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto G = [](Kit& k)
    {
        return k.strukt("G", {{"x", k.i32}, {"y", k.i32}});
    };
    // `check(s.<m> == want)` after the loop; `fails`: it may not hold
    auto claim = [](Kit& k, std::vector<const Stmt*>& top, const Expr* place, const Expr* want, bool fails)
    {
        const Stmt* c {k.chk(k.eq(place, want))};
        top.push_back(c);
        if (fails)
        {
            k.fail("check", c->loc);
        }
    };
    // ---- rule A: two named objects ----
    // void f(void) { struct G s = {0, 0}, t = {7, 7}; int *q = &t.x; loop { s.x = i; [*q = i;] } check(t.x == 7); }
    const auto objects = [=](Kit& k, bool alias)
    {
        const StructType* S {G(k)};
        Function* f {k.fn("f", k.vd)};
        std::vector<const Stmt*> top;
        Var* s {lk_local(k, f, top, "s", S, N(k, "0"), N(k, "0"))};
        Var* t {lk_local(k, f, top, "t", S, N(k, "7"), N(k, "7"))};
        Var* q {k.local(f, "q", k.ptr(k.i32))};
        top.push_back(k.decl(q, k.mem(k.addr(t), 0)));
        Var* j {k.local(f, "j", k.i32)};
        top.push_back(k.decl(j, N(k, "1")));
        std::vector<const Stmt*> body {k.lstore(k.addr(s), 0, k.v(j))};
        if (alias)
        {
            body.push_back(k.store(k.pn(q), k.v(j)));
        }
        lk_loop(k, f, top, body);
        claim(k, top, k.leaf(k.addr(t), 0), N(k, "7"), alias);
        f->body = k.blkc(top);
        k.done(f);
    };
    lc("lk_objects_kept", "record 0085 rule A: a store to s.x keeps t.x of another local of the same type",
       [=](Kit& k)
       {
           objects(k, false);
       });
    lc("lk_objects_alias_fail", "the same, and the loop writes t.x through a pointer: it is lost (check)",
       [=](Kit& k)
       {
           objects(k, true);
       });
    // ---- rule B: two members of one structure type ----
    // void f(void) { struct G s = {7, 7}; struct G *p = &s; loop { p-><m> = i; } check(s.y == 7); }
    const auto members = [=](Kit& k, int m)
    {
        const StructType* S {G(k)};
        Function* f {k.fn("f", k.vd)};
        std::vector<const Stmt*> top;
        Var* s {lk_local(k, f, top, "s", S, N(k, "7"), N(k, "7"))};
        Var* p {k.local(f, "p", k.ptr(k.st(S)))};
        top.push_back(k.decl(p, k.addr(s)));
        Var* j {k.local(f, "j", k.i32)};
        top.push_back(k.decl(j, N(k, "1")));
        lk_loop(k, f, top, {k.lstore(k.pn(p), m, k.v(j))});
        claim(k, top, k.leaf(k.addr(s), 1), N(k, "7"), m == 1);
        f->body = k.blkc(top);
        k.done(f);
    };
    lc("lk_members_kept", "record 0085 rule B: a store to p->x through a pointer keeps s.y",
       [=](Kit& k)
       {
           members(k, 0);
       });
    lc("lk_members_same_fail", "the same storing p->y with p == &s: s.y is lost (check)",
       [=](Kit& k)
       {
           members(k, 1);
       });
    // ---- rule C: a call's argument inside a named local ----
    // void g(struct G *p) requires(owns(p->x)) ensures(owns(p->x));
    // void f(void) { struct G s = {0, 0}, t = {7, 7}; loop { g(&<which>); } check(t.x == 7); }
    const auto calls = [=](Kit& k, bool on_t)
    {
        const StructType* S {G(k)};
        Function* g {k.fn("g", k.vd, {{"p", k.ptr(k.st(S))}})};
        k.req(g, k.b.atom(AtomKind::Owns, k.mem(k.F(g, 0), 0), 0, k.at()));
        k.ens(g, k.b.atom(AtomKind::Owns, k.mem(k.F(g, 0), 0), 0, k.at()));
        k.trusted(g);
        k.done(g);
        Function* f {k.fn("f", k.vd)};
        std::vector<const Stmt*> top;
        Var* s {lk_local(k, f, top, "s", S, N(k, "0"), N(k, "0"))};
        Var* t {lk_local(k, f, top, "t", S, N(k, "7"), N(k, "7"))};
        lk_loop(k, f, top, {k.es(k.call(g, {k.addr(on_t ? t : s)}))});
        claim(k, top, k.leaf(k.addr(t), 0), N(k, "7"), on_t);
        f->body = k.blkc(top);
        k.done(f);
    };
    lc("lk_call_kept", "record 0085 rule C: g(&s) in the loop keeps t.x",
       [=](Kit& k)
       {
           calls(k, false);
       });
    lc("lk_call_written_fail", "the same calling g(&t): t.x is lost (check)",
       [=](Kit& k)
       {
           calls(k, true);
       });
    // ---- item 4: what is never spared ----
    // void f(int *q) requires(owns(*q) && *q == 7) ensures(owns(*q)) { struct G s = {0, 0}; loop { s.x = i; } check(*q == 7); }
    lc("lk_bare_place_fail",
       "a parameter's *q is reached by every store of its field, also one to a named local (a false alarm, question 2261)",
       [=](Kit& k)
       {
           const StructType* S {G(k)};
           Function* f {k.fn("f", k.vd, {{"q", k.ptr(k.i32)}})};
           k.req(f, k.land(k.b.atom(AtomKind::Owns, k.F(f, 0), 0, k.at()), k.eq(k.deref(k.F(f, 0)), N(k, "7"))));
           k.ens(f, k.b.atom(AtomKind::Owns, k.F(f, 0), 0, k.at()));
           std::vector<const Stmt*> top;
           Var* s {lk_local(k, f, top, "s", S, N(k, "0"), N(k, "0"))};
           Var* j {k.local(f, "j", k.i32)};
           top.push_back(k.decl(j, N(k, "1")));
           lk_loop(k, f, top, {k.lstore(k.addr(s), 0, k.v(j))});
           claim(k, top, k.deref(k.pv(f, 0)), N(k, "7"), true);
           f->body = k.blkc(top);
           k.done(f);
       });
    // void f(void) { struct G s = {7, 7}; int *q = &s.x; loop { *q = i; } check(s.y == 7); }
    lc("lk_bare_store_fail",
       "a store through a bare pointer value reaches every place of its type: s.y is lost (a false alarm)",
       [=](Kit& k)
       {
           const StructType* S {G(k)};
           Function* f {k.fn("f", k.vd)};
           std::vector<const Stmt*> top;
           Var* s {lk_local(k, f, top, "s", S, N(k, "7"), N(k, "7"))};
           Var* q {k.local(f, "q", k.ptr(k.i32))};
           top.push_back(k.decl(q, k.mem(k.addr(s), 0)));
           Var* j {k.local(f, "j", k.i32)};
           top.push_back(k.decl(j, N(k, "1")));
           lk_loop(k, f, top, {k.store(k.pn(q), k.v(j))});
           claim(k, top, k.leaf(k.addr(s), 1), N(k, "7"), true);
           f->body = k.blkc(top);
           k.done(f);
       });
    // ---- a loop that spares nothing: a call of a function with an instance in its contract (item 5) ----
    // A loop with a `fold`, an `unfold` or an instance in its invariant carries no place a sparing rule could reach (record 0070 item 11 refuses there an atom, a cell
    // local, another pointer variable and a global of `main`), so the loop that can show it calls functions whose contracts hold the instance
    // struct L { long x; long y; }: no store of the predicate's cell writes the field of y
    auto M = [](Kit& k, const char* v)
    {
        return k.num(k.i64, v);
    };
    // int f: struct L s = {0, 7}; loop { <a cell is made and freed>; s.x = 1; } check(s.y == 7);  `instance`: by
    //   struct cell *mk() ensures(result, cell(result));  void drop(struct cell *t) requires(cell(t));  otherwise by malloc and free
    const auto makes = [=](Kit& k, bool instance)
    {
        const CellKit c {cell_kit(k)};
        const StructType* S {k.strukt("L", {{"x", k.i64}, {"y", k.i64}})};
        const auto allocate = [&](std::vector<const Stmt*>& body, const Var* v)
        {
            body.push_back(k.decl(v, k.call(c.ma, {})));
            body.push_back(k.iff(k.eq(k.pn(v), k.nul(c.SP)), k.blk({k.es(k.call(c.ab, {}))})));
            body.push_back(k.lstore(k.pn(v), 0, N(k, "0")));
        };
        Function* mk {nullptr};
        Function* drop {nullptr};
        if (instance)
        {
            mk = k.fn("mk", c.SP);
            k.ens(mk, pred_inst(k, c.P, k.R(mk)));
            Var* h {k.local(mk, "h", c.SP)};
            std::vector<const Stmt*> body;
            allocate(body, h);
            body.push_back(k.b.fold_stmt(pred_inst(k, c.P, k.pn(h)), k.at()));
            body.push_back(k.ret(k.pn(h)));
            mk->body = k.blk(body);
            k.done(mk);
            drop = k.fn("drop", k.vd, {{"h", c.SP}});
            k.req(drop, pred_inst(k, c.P, k.F(drop, 0)));
            drop->body = k.blk({k.b.unfold_stmt(pred_inst(k, c.P, k.pn(drop->param_var(0))), k.at()),
                                k.es(k.call(c.fr, {k.pn(drop->param_var(0))}))});
            k.done(drop);
        }
        Function* f {k.fn("f", k.vd)};
        std::vector<const Stmt*> top;
        Var* s {lk_local(k, f, top, "s", S, M(k, "0"), M(k, "7"))};
        Var* t {k.local(f, "t", c.SP)};
        std::vector<const Stmt*> body;
        if (instance)
        {
            body.push_back(k.decl(t, k.call(mk, {})));
            body.push_back(k.es(k.call(drop, {k.pn(t)})));
        }
        else
        {
            allocate(body, t);
            body.push_back(k.es(k.call(c.fr, {k.pn(t)})));
        }
        body.push_back(k.lstore(k.addr(s), 0, M(k, "1")));
        lk_loop(k, f, top, body);
        claim(k, top, k.leaf(k.addr(s), 1), M(k, "7"), instance);
        f->body = k.blkc(top);
        k.done(f);
    };
    lc("lk_opaque_control_kept", "a loop that allocates and frees a cell: s.y is kept beside the store to s.x",
       [=](Kit& k)
       {
           makes(k, false);
       });
    lc("lk_opaque_instance_call_fail",
       "the same through functions whose contracts hold an instance: nothing is spared, s.y is lost (check)",
       [=](Kit& k)
       {
           makes(k, true);
       });
    // ---- the values-kept row that only rules A to C give is triggered by the value read (a row the base emits keeps the slot) ----
    // void f(struct G *p, int n) requires(owns_range(p, n) && n > 0 && p[0].x == 7) ensures(owns_range(p, n))
    //   { int i = 0; while (i < n) inv(0 <= i <= n) dec(n - i) { p[i].y = 0; i = i + 1; } check(p[0].x == 7); }
    lc("lk_range_added_row",
       "record 0085 rule B over a range: p[i].y is written, p[k].x keeps its value, by a row triggered by the value read",
       [=](Kit& k)
       {
           const StructType* S {G(k)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}, {"n", k.i32}})};
           const auto fx = [&](int i)
           {
               return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
           };
           const auto atom = [&]()
           {
               return k.b.range_atom(AtomKind::OwnsRange, fx(0), fx(1), 0, k.at());
           };
           const auto elem = [&](const Expr* base, const Expr* idx, int m)
           {
               return k.b.member_addr(k.b.elem_addr(base, idx, k.at()), m, k.at());
           };
           k.req(f,
                 k.land(k.land(atom(), k.gt(fx(1), N(k, "0"))), k.eq(k.deref(elem(fx(0), N(k, "0"), 0)), N(k, "7"))));
           k.ens(f, atom());
           Var* i {k.local(f, "i", k.i32)};
           const Stmt* lp {k.whl(k.lt(k.v(i), k.pv(f, 1)),
                                 {k.cl(k.land(k.le(N(k, "0"), k.v(i)), k.le(k.v(i), k.pv(f, 1))))},
                                 {k.cl(k.sub(k.pv(f, 1), k.v(i)))},
                                 k.blkc({k.store(elem(k.pn(f->param_var(0)), k.v(i), 1), N(k, "0")), k.incS(i)}))};
           const Stmt* c {k.chk(k.eq(k.deref(elem(k.pn(f->param_var(0)), N(k, "0"), 0)), N(k, "7")))};
           f->body = k.blk({k.decl(i, N(k, "0")), lp, c});
           k.done(f);
           const std::string slot {"loc(member(loc(block_of(p_p__0), k), 0), 0)"};
           pb_has(k, ":: { " + slot + ".v_int }", 1U, 1U);
       });
}

} // namespace
