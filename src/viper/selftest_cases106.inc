// (included by selftest.cpp) S15 session 2, Part G1 (record 0078 items 4 and 6): the read-only SCALAR block in the lowering, a `const` scalar of static storage whose address is taken (one cell at
// `write / 2`).  `cstl_*` are the lowering's programs: the groups of a holder, its loop, the entry's loops, the two states of a contract, and one twin per row that must fail (a store, a share a
// callee kept at a return and at a call, a lend beside the block's own holder).  The programs over one position of the address each and check_program's refusals are `rosg1*` below.
namespace {

void define_cstl_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto IP = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    // `const int <name> = <v>;` with its address taken: a global, or a `static` local of `owner`
    auto ros = [](Kit& k, const char* name, const char* v, const Function* owner = nullptr) -> Global*
    {
        Global* g {k.prog.add_global(name, k.i32, k.at(), owner)};
        g->init_kind = GlobalInit::Value;
        g->value = v;
        g->init = k.num(k.i32, v);
        g->read_only = true;
        return g;
    };
    auto ga = [](Kit& k, const Global* g)
    {
        return k.b.global_addr(g, k.at());
    };
    auto kv = [=](Kit& k, const Global* g)
    {
        return k.deref(ga(k, g));
    };
    // `void keep(int *p) requires(reads(*p));`: it has no `ensures`, so it keeps the share it is lent
    auto keeper = [](Kit& k) -> const Function*
    {
        Function* d {k.fn("keep", k.vd, {{"p", k.ptr(k.i32)}})};
        k.req(d, k.b.atom(AtomKind::Reads, k.b.text(k.F(d, 0), "p"), 0, k.at()));
        k.trusted(d);
        k.done(d);
        return d;
    };
    // `int i = 0; while (i < 3) invariant(0 <= i && i <= 3) <more> { <body>; i = i + 1; }` in `f`
    auto count3 = [=](Kit& k, Function* f, std::vector<Clause> more,
                      const std::function<void(Var*, std::vector<const Stmt*>&)>& body, std::vector<const Stmt*>& out)
    {
        Var* i {k.local(f, "i", k.i32)};
        std::vector<Clause> inv {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "3")))};
        for (Clause& c : more)
        {
            inv.push_back(std::move(c));
        }
        std::vector<const Stmt*> b;
        body(i, b);
        b.push_back(k.asg(i, k.add(k.v(i), N(k, "1"))));
        out.push_back(k.decl(i, N(k, "0")));
        out.push_back(
            k.whl(k.lt(k.v(i), N(k, "3")), std::move(inv), {k.cl(k.sub(N(k, "3"), k.v(i)))}, k.blkc(std::move(b))));
    };
    // `check(*K == <v>)`, expected to fail when `wrong`
    auto checkv = [=](Kit& k, const Global* g, const char* v, bool wrong)
    {
        const Stmt* c {k.chk(k.eq(kv(k, g), N(k, v)))};
        if (wrong)
        {
            k.fail("check", c->loc);
        }
        return c;
    };

    // ---- the value row and the loop's group: `void f()` whose loop reads `*K` in its invariant and body, the measure included ----
    // mode 0: verifies; 1: the invariant claims 6 (fails on entry); 2: vacuity
    const auto loop_holder = [=](Kit& k, int mode)
    {
        Global* K {ros(k, "K", "5")};
        Function* f {k.fn("f", k.vd)};
        std::vector<const Stmt*> body;
        const Clause c {k.cl(k.eq(kv(k, K), N(k, mode == 1 ? "6" : "5")))};
        count3(
            k, f, {c},
            [&](Var*, std::vector<const Stmt*>& b)
            {
                b.push_back(checkv(k, K, "5", false));
            },
            body);
        if (mode == 1)
        {
            k.fail("invariant-entry", c.loc);
        }
        body.push_back(checkv(k, K, "5", false));
        if (mode == 2)
        {
            const Stmt* v {k.chk(k.no())};
            body.push_back(v);
            k.fail("check", v->loc);
        }
        f->body = k.blkc(std::move(body));
        k.done(f);
    };
    // ---- the entry's loops: a cell place for `K` beside its group would ask the share twice ----
    // `const int K = 5; int G = 1; int main() { while (i < 3) { check(*K == 5); G = i; } check(*K == 5); return 0; }`
    const auto main_loop = [=](Kit& k, int mode)
    {
        Global* K {ros(k, "K", "5")};
        Global* G {k.prog.add_global("G", k.i32, k.at(), nullptr)};
        G->init_kind = GlobalInit::Value;
        G->value = "1";
        G->init = k.num(k.i32, "1");
        Function* m {k.fn("main", k.i32)};
        std::vector<const Stmt*> body;
        count3(
            k, m, {},
            [&](Var* i, std::vector<const Stmt*>& b)
            {
                b.push_back(checkv(k, K, mode == 1 ? "6" : "5", mode == 1));
                b.push_back(k.store(ga(k, G), k.v(i)));
            },
            body);
        body.push_back(checkv(k, K, "5", false));
        if (mode == 2)
        {
            const Stmt* v {k.chk(k.no())};
            body.push_back(v);
            k.fail("check", v->loc);
        }
        body.push_back(k.ret(N(k, "0")));
        m->body = k.blkc(std::move(body));
        k.done(m);
        k.prog.set_entry(m);
    };
    // ---- the two states of a contract agree: `ensures(100 / *K <= 100)` under `requires(*K > 0)` ----
    // without the fact `post == pre` the division of the post-state ghost is unprovably defined in `f__wf`
    const auto states = [=](Kit& k, int mode)
    {
        Global* K {ros(k, "K", "5")};
        Function* f {k.fn("f", k.i32)};
        k.req(f, k.gt(kv(k, K), N(k, "0")));
        const Expr* post {k.ge_c(k.div(N(k, "100"), kv(k, K)), k.i32, "0")};
        k.ens(f, post);
        k.ens(f, k.eq(k.R(f), mode == 1 ? N(k, "6") : kv(k, K)));
        const Stmt* r {k.ret(kv(k, K))};
        f->body = k.blk({r});
        k.done(f);
        if (mode == 1)
        {
            // the two `ensures` at this return: the second, the claim of 6, fails
            k.fail_only("postcondition", r->loc, 2U, 1U);
        }
    };
    // ---- the value and flag permissions: a store through a pointer to the block has no `write` ----
    const auto store = [=](Kit& k, int mode)
    {
        Global* K {ros(k, "K", "5")};
        Function* f {k.fn("f", k.vd)};
        Var* p {k.local(f, "p", IP(k))};
        std::vector<const Stmt*> body {k.decl(p, ga(k, K))};
        if (mode == 1)
        {
            const Stmt* s {k.store(k.v(p), N(k, "1"))};
            body.push_back(s);
            k.fail("permission", s->loc);
        }
        body.push_back(checkv(k, K, "5", false));
        f->body = k.blkc(std::move(body));
        k.done(f);
    };
    // the same in the entry, which holds the block from `program_start`
    const auto main_store = [=](Kit& k)
    {
        Global* K {ros(k, "K", "5")};
        Function* m {k.fn("main", k.i32)};
        Var* p {k.local(m, "p", IP(k))};
        const Stmt* s {k.store(k.v(p), N(k, "1"))};
        m->body = k.blk({k.decl(p, ga(k, K)), s, k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
        k.fail("permission", s->loc);
    };
    // ---- the rows at a return: a callee kept part of the share ----
    const auto kept_return = [=](Kit& k)
    {
        Global* K {ros(k, "K", "5")};
        const Function* keep {keeper(k)};
        Function* f {k.fn("f", k.vd)};
        const Stmt* r {k.ret(nullptr)};
        f->body = k.blk({k.es(k.call(keep, {ga(k, K)})), checkv(k, K, "5", false), r});
        k.done(f);
        // the value's permission row fails first (the flag's and the liveness cell's stand behind it)
        k.fail_only("permission", r->loc, 3U, 0U, "does not give back the share of the `const` object `K`");
    };
    // ---- the rows before a call of a holder: the same, then `inner`, which holds the block ----
    const auto kept_call = [=](Kit& k)
    {
        Global* K {ros(k, "K", "5")};
        const Function* keep {keeper(k)};
        Function* inner {k.fn("inner", k.vd)};
        inner->body = k.blk({checkv(k, K, "5", false)});
        k.done(inner);
        Function* m {k.fn("main", k.i32)};
        const Expr* c {k.call(inner, {})};
        m->body = k.blk({k.es(k.call(keep, {ga(k, K)})), k.es(c), k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
        k.fail_only("permission", c->loc, 3U, 0U, "needs the share of the `const` object `K`");
    };
    // ---- a lend beside the block's own holder: the caller would give the share twice ----
    const auto conflict = [=](Kit& k)
    {
        Global* K {ros(k, "K", "5")};
        Function* both {k.fn("both", k.vd, {{"p", IP(k)}})};
        const auto atom = [&]
        {
            return k.b.atom(AtomKind::Reads, k.b.text(k.F(both, 0), "p"), 0, k.at());
        };
        k.req(both, atom());
        k.ens(both, atom());
        both->body = k.blk({checkv(k, K, "5", false)});
        k.done(both);
        Function* f {k.fn("f", k.vd)};
        const Expr* c {k.call(both, {ga(k, K)})};
        f->body = k.blk({k.es(c)});
        k.done(f);
        k.fail("permission", c->loc, 1U, "", "passes the address of `K` to `both`");
    };
    // ---- a parameter's place beside the block: a loop's snapshots leave the group's share out ----
    // `void f(int *q) requires(reads(*q)) ensures(reads(*q)) { while (i < 3) { check(*K == 5); check(*q == *q); } }` and a caller that lends `*q` out of a local
    const auto beside = [=](Kit& k, int mode)
    {
        Global* K {ros(k, "K", "5")};
        Function* f {k.fn("f", k.vd, {{"q", IP(k)}})};
        const auto atom = [&]
        {
            return k.b.atom(AtomKind::Reads, k.b.text(k.F(f, 0), "q"), 0, k.at());
        };
        k.req(f, atom());
        k.ens(f, atom());
        std::vector<const Stmt*> body;
        count3(
            k, f, {},
            [&](Var*, std::vector<const Stmt*>& b)
            {
                b.push_back(checkv(k, K, mode == 1 ? "6" : "5", mode == 1));
                b.push_back(k.chk(k.eq(k.deref(k.pv(f, 0)), k.deref(k.pv(f, 0)))));
            },
            body);
        if (mode == 2)
        {
            const Stmt* v {k.chk(k.no())};
            body.push_back(v);
            k.fail("check", v->loc);
        }
        f->body = k.blkc(std::move(body));
        k.done(f);
        Function* g {k.fn("g", k.vd)};
        Var* x {k.cell(g, "x", k.i32)};
        g->body = k.blkc({k.decl(x, N(k, "1")), k.es(k.call(f, {k.addr(x)})), checkv(k, K, "5", false)});
        k.done(g);
    };
    // ---- two blocks are two cells: each with its own value ----
    const auto two = [=](Kit& k, int mode)
    {
        Global* K {ros(k, "K", "5")};
        Global* L {ros(k, "L", "6")};
        Function* f {k.fn("f", k.vd)};
        f->body = k.blk({checkv(k, K, "5", false), checkv(k, L, mode == 1 ? "5" : "6", mode == 1)});
        k.done(f);
    };
    const auto three = [](const std::string& name, const std::string& doc, const std::function<void(Kit&, int)>& build)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               build(k, 0);
           });
        lc(name + "_wrong", "the same with a wrong value or a forbidden step: its row fails",
           [=](Kit& k)
           {
               build(k, 1);
           });
        lc(name + "_vacuity", "the same with check(false) after everything: it fails (the rows are consistent)",
           [=](Kit& k)
           {
               build(k, 2);
           });
    };
    three("cstl_loop_holder", "a holder's loop carries the scalar's group: the invariant and the body read it",
          loop_holder);
    three("cstl_main_loop", "the entry's loop beside a mutable global: the block is its group, never a cell place too",
          main_loop);
    lc("cstl_states", "a `const` scalar has one value in the two states of a contract",
       [=](Kit& k)
       {
           states(k, 0);
       });
    lc("cstl_states_wrong", "a wrong result fails the postcondition",
       [=](Kit& k)
       {
           states(k, 1);
       });
    lc("cstl_store_none", "a pointer local to the block, read only",
       [=](Kit& k)
       {
           store(k, 0);
       });
    lc("cstl_store", "a store through a pointer to the block fails `permission` in a holder",
       [=](Kit& k)
       {
           store(k, 1);
       });
    lc("cstl_main_store", "the same in the entry", main_store);
    lc("cstl_kept_return", "a callee keeps a read share: the holder's rows at its return fail", kept_return);
    lc("cstl_kept_call", "a callee keeps a read share: the rows before the call of a holder fail", kept_call);
    lc("cstl_lend_conflict", "the address lent to a function that itself holds the block", conflict);
    three("cstl_beside", "a parameter's `reads` place in a holder's loop", beside);
    lc("cstl_two", "two blocks, two values",
       [=](Kit& k)
       {
           two(k, 0);
       });
    lc("cstl_two_wrong", "one block claimed to hold the other's value",
       [=](Kit& k)
       {
           two(k, 1);
       });
}

} // namespace

// (included by selftest.cpp) S15 session 2, Part G2 (record 0078 item 5): the read-only STRUCTURE, a `const` structure of static storage.  `rosg2_*` are the programs, one per row of the positions
// its address may take (5: a read of a scalar member; 6: a read of an element of an array member; 7: its address, a member's and an element's as a call argument or a pointer local's value;
// 8: the null test; 9: a whole-array copy from an array member) and per kind of leaf, beside twins that fail at their own row; `rosg2rej_*` are check_program's refusals.  Uses `ArrKit` of
// selftest_cases83.inc.
namespace {

void define_rosg2_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto IP = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    // a mutable `int h = 3;`
    auto hg = [](Kit& k) -> Global*
    {
        Global* g {k.prog.add_global("h", k.i32, k.at(), nullptr)};
        g->init_kind = GlobalInit::Value;
        g->value = "3";
        g->init = k.num(k.i32, "3");
        return g;
    };
    auto vl = [](Kit& k, Type t, const char* v)
    {
        GlobalLeaf l;
        l.kind = GlobalInit::Value;
        l.value = v;
        l.init = k.num(t, v);
        l.loc = l.init->loc;
        return l;
    };
    // `struct In { int v; int w[2]; };` and `struct S { _Bool b; int n; enum E e; int (*f)(int); int *p; int *q; signed char name[3]; struct In in; };`
    struct SKit
    {
        StructType* In {nullptr};
        StructType* S {nullptr};
        Type e {Type::void_type()};
        Global* h {nullptr};
        Global* g {nullptr};
        ArrKit a;
    };
    // the leaves of S in struct_object_leaves order: b, n, e, f, p, q, name, in.v, in.w
    auto smake = [=](Kit& k, const Function* owner = nullptr) -> SKit
    {
        SKit s;
        s.a = arr_kit(k);
        s.e = k.en("E", 32, false, "0", "1");
        s.h = hg(k);
        s.In = k.strukt("In", {{"v", k.i32}, {"w", k.prog.array_of(k.i32, 2U)}});
        s.S = k.strukt("S", {{"b", k.bl},
                             {"n", k.i32},
                             {"e", s.e},
                             {"f", FnSel::ptr(s.a.t)},
                             {"p", k.ptr(k.i32)},
                             {"q", k.ptr(k.i32)},
                             {"name", k.prog.array_of(k.i8, 3U)},
                             {"in", k.st(s.In)}});
        Global* g {k.prog.add_global("g", k.st(s.S), k.at(), owner)};
        GlobalLeaf b;
        b.value = "1";
        b.init = k.yes();
        g->leaves.push_back(b);
        g->leaves.push_back(vl(k, k.i32, "5"));
        g->leaves.push_back(vl(k, s.e, "1"));
        g->leaves.push_back(arr_leaf(k, s.a, s.a.inc));
        GlobalLeaf p;
        p.kind = GlobalInit::Null;
        g->leaves.push_back(p);
        GlobalLeaf q;
        q.kind = GlobalInit::Addr;
        q.target = s.h;
        g->leaves.push_back(q);
        GlobalLeaf name;
        name.elems.push_back(vl(k, k.i8, "97"));
        name.elems.push_back(vl(k, k.i8, "98"));
        g->leaves.push_back(name);
        GlobalLeaf v;
        v.value = "0";
        g->leaves.push_back(v);
        GlobalLeaf w;
        w.elems.push_back(vl(k, k.i32, "7"));
        g->leaves.push_back(w);
        g->read_only = true;
        s.g = g;
        return s;
    };
    enum Member
    {
        Mb,
        Mn,
        Me,
        Mf,
        Mp,
        Mq,
        Mname,
        Min
    };
    auto sa = [](Kit& k, const SKit& s)
    {
        return k.b.global_addr(s.g, k.at());
    };
    // `&g.m`, `&g.in.v`, `&g.in.w`
    auto m = [=](Kit& k, const SKit& s, int i)
    {
        return k.mem(sa(k, s), i);
    };
    auto in = [=](Kit& k, const SKit& s, int i)
    {
        return k.mem(m(k, s, Min), i);
    };
    auto ix = [](Kit& k, const Expr* base, const char* i, ElemForm form = ElemForm::Subscript)
    {
        return k.b.elem_addr(base, k.num(k.i32, i), k.at(), form);
    };
    const auto finish = [](Kit& k, Function* f, std::vector<const Stmt*> body, int mode)
    {
        if (mode == 2)
        {
            const Stmt* c {k.chk(k.no())};
            body.push_back(c);
            k.fail("check", c->loc);
        }
        f->body = k.blkc(std::move(body));
        k.done(f);
    };
    const auto expect = [](Kit& k, const Expr* cond, bool wrong, std::vector<const Stmt*>& body)
    {
        const Stmt* c {k.chk(cond)};
        if (wrong)
        {
            k.fail("check", c->loc);
        }
        body.push_back(c);
    };
    // `int get(const int *p) requires(reads(*p)) ensures(reads(*p), result == *p) { return *p; }` over the type `t`
    const auto getter = [](Kit& k, const std::string& name, Type t) -> const Function*
    {
        Function* c {k.fn(name, t, {{"p", k.ptr(t)}})};
        k.req(c, k.b.atom(AtomKind::Reads, k.F(c, 0), 0, k.at()));
        k.ens(c, k.b.atom(AtomKind::Reads, k.F(c, 0), 0, k.at()));
        k.ens(c, k.eq(k.R(c), k.deref(k.F(c, 0))));
        c->body = k.blk({k.ret(k.deref(k.pv(c, 0)))});
        k.done(c);
        return c;
    };

    // row 5: a read of every scalar leaf, in the contract and in the code, a nested structure's member included
    const auto read = [=](Kit& k, int mode)
    {
        const SKit s {smake(k)};
        Function* f {k.fn("f", k.vd)};
        k.req(f, k.eq(k.deref(m(k, s, Mn)), N(k, "5")));
        k.ens(f, k.eq(k.deref(in(k, s, 0)), N(k, "0")));
        std::vector<const Stmt*> body;
        expect(k, k.deref(m(k, s, Mb)), false, body);
        expect(k, k.eq(k.deref(m(k, s, Mn)), N(k, mode == 1 ? "6" : "5")), mode == 1, body);
        expect(k, k.eq(k.deref(m(k, s, Me)), k.num(s.e, "1")), false, body);
        expect(k, k.eq(k.deref(m(k, s, Mp)), k.nul(IP(k))), false, body);
        expect(k, k.eq(k.deref(m(k, s, Mq)), k.b.global_addr(s.h, k.at())), false, body);
        expect(k, k.eq(k.deref(in(k, s, 0)), N(k, "0")), false, body);
        Var* r {k.local(f, "r", k.i32)};
        body.push_back(k.decl(r, arr_call(k, s.a, k.deref(m(k, s, Mf)), "g.f")));
        expect(k, k.ge_c(k.v(r), k.i32, "1"), false, body);
        finish(k, f, std::move(body), mode);
        arr_end(k, s.a);
    };
    // row 6: a read of an element of an array member, by a subscript and by pointer addition; a listed element and one of the zero rest
    const auto elem = [=](Kit& k, int mode)
    {
        const SKit s {smake(k)};
        Function* f {k.fn("f", k.vd)};
        k.req(f, k.eq(k.deref(ix(k, in(k, s, 1), "0")), N(k, "7")));
        std::vector<const Stmt*> body;
        expect(k, k.eq(k.deref(ix(k, m(k, s, Mname), "0")), k.num(k.i8, "97")), false, body);
        expect(k, k.eq(k.deref(ix(k, m(k, s, Mname), "2")), k.num(k.i8, "0")), false, body);
        expect(k, k.eq(k.deref(ix(k, in(k, s, 1), "1", ElemForm::Add)), N(k, mode == 1 ? "7" : "0")), mode == 1, body);
        finish(k, f, std::move(body), mode);
        arr_end(k, s.a);
    };
    // row 7 (a): the block's address, a member's, an array member's decay and an element's as call arguments
    const auto arg = [=](Kit& k, int mode)
    {
        const SKit s {smake(k)};
        const Function* get {getter(k, "get", k.i32)};
        const Function* getc {getter(k, "getc", k.i8)};
        Function* gs {k.fn("get_s", k.i32, {{"p", k.ptr(k.st(s.S))}})};
        // the atom is on the one member: a lend of a whole structure of many leaves is a row exponential in the leaves (an older limit of the amount's `ite` form, not this block's)
        k.req(gs, k.b.atom(AtomKind::Reads, k.mem(k.F(gs, 0), Mn), 0, k.at()));
        k.ens(gs, k.b.atom(AtomKind::Reads, k.mem(k.F(gs, 0), Mn), 0, k.at()));
        k.ens(gs, k.eq(k.R(gs), k.deref(k.mem(k.F(gs, 0), Mn))));
        gs->body = k.blk({k.ret(k.deref(k.mem(k.pv(gs, 0), Mn)))});
        k.done(gs);
        Function* gi {k.fn("get_in", k.i32, {{"p", k.ptr(k.st(s.In))}})};
        k.req(gi, k.b.atom(AtomKind::Reads, k.F(gi, 0), 0, k.at()));
        k.ens(gi, k.b.atom(AtomKind::Reads, k.F(gi, 0), 0, k.at()));
        k.ens(gi, k.eq(k.R(gi), k.deref(k.mem(k.F(gi, 0), 0))));
        gi->body = k.blk({k.ret(k.deref(k.mem(k.pv(gi, 0), 0)))});
        k.done(gi);
        Function* f {k.fn("f", k.vd)};
        Var* r {k.local(f, "r", k.i32)};
        Var* c {k.local(f, "c", k.i8)};
        std::vector<const Stmt*> body;
        body.push_back(k.decl(r, k.call(gs, {sa(k, s)})));
        expect(k, k.eq(k.v(r), N(k, mode == 1 ? "6" : "5")), mode == 1, body);
        body.push_back(k.asg(r, k.call(gi, {m(k, s, Min)})));
        expect(k, k.eq(k.v(r), N(k, "0")), false, body);
        body.push_back(k.asg(r, k.call(get, {m(k, s, Mn)})));
        expect(k, k.eq(k.v(r), N(k, "5")), false, body);
        body.push_back(k.asg(r, k.call(get, {ix(k, in(k, s, 1), "0")})));
        expect(k, k.eq(k.v(r), N(k, "7")), false, body);
        body.push_back(k.asg(r, k.call(get, {ix(k, in(k, s, 1), "1")})));
        expect(k, k.eq(k.v(r), N(k, "0")), false, body);
        body.push_back(k.decl(c, k.call(getc, {ix(k, m(k, s, Mname), "1")})));
        expect(k, k.eq(k.v(c), k.num(k.i8, "98")), false, body);
        finish(k, f, std::move(body), mode);
        arr_end(k, s.a);
    };
    // row 7 (b): the same addresses as a pointer local's initial and assigned value
    const auto local = [=](Kit& k, int mode)
    {
        const SKit s {smake(k)};
        Function* f {k.fn("f", k.vd)};
        Var* p {k.local(f, "p", k.ptr(k.st(s.S)))};
        Var* t {k.local(f, "t", k.ptr(k.st(s.In)))};
        Var* q {k.local(f, "q", IP(k))};
        Var* e {k.local(f, "e", IP(k))};
        std::vector<const Stmt*> body {k.decl(p, sa(k, s)), k.decl(t, m(k, s, Min)), k.decl(q, m(k, s, Mn)),
                                       k.decl(e, ix(k, in(k, s, 1), "0"))};
        expect(k, k.eq(k.deref(k.mem(k.v(p), Mn)), N(k, "5")), false, body);
        expect(k, k.eq(k.deref(k.mem(k.v(t), 0)), N(k, "0")), false, body);
        expect(k, k.eq(k.deref(k.v(q)), N(k, mode == 1 ? "6" : "5")), mode == 1, body);
        expect(k, k.eq(k.deref(k.v(e)), N(k, "7")), false, body);
        body.push_back(k.asg(q, in(k, s, 0)));
        expect(k, k.eq(k.deref(k.v(q)), N(k, "0")), false, body);
        finish(k, f, std::move(body), mode);
        arr_end(k, s.a);
    };
    // row 8: the null test of the block's address and of a member's, both operand orders, an array member's included
    const auto null_test = [=](Kit& k, int mode)
    {
        const SKit s {smake(k)};
        Function* f {k.fn("f", k.vd)};
        const Stmt* a {
            k.chk(mode == 1 ? k.eq(sa(k, s), k.nul(k.ptr(k.st(s.S)))) : k.ne(sa(k, s), k.nul(k.ptr(k.st(s.S)))))};
        if (mode == 1)
        {
            k.fail("check", a->loc);
        }
        const Stmt* b {k.chk(k.ne(k.nul(IP(k)), m(k, s, Mn)))};
        const Stmt* c {k.chk(k.ne(m(k, s, Min), k.nul(k.ptr(k.st(s.In)))))};
        finish(k, f, {a, b, c}, mode);
        arr_end(k, s.a);
    };
    // row 9: a copy of `g.in` into a local: the scalar member read and stored, the array member copied from `g.in.w`
    const auto copy = [=](Kit& k, int mode)
    {
        const SKit s {smake(k)};
        Function* f {k.fn("f", k.vd)};
        Var* c {k.scell(f, "c", s.In)};
        Var* t {k.local(f, "t", k.i32)};
        std::vector<const Stmt*> body {k.decl(c, nullptr), k.decl(t, k.deref(in(k, s, 0))),
                                       k.lstore(k.addr(c), 0, k.v(t)),
                                       k.b.array_copy(k.mem(k.addr(c), 1), in(k, s, 1), k.at())};
        expect(k, k.eq(k.deref(ix(k, k.mem(k.addr(c), 1), "0")), N(k, mode == 1 ? "8" : "7")), mode == 1, body);
        expect(k, k.eq(k.deref(k.mem(k.addr(c), 0)), N(k, "0")), false, body);
        finish(k, f, std::move(body), mode);
        arr_end(k, s.a);
    };
    // a structure value from the block: the by-value argument is an Aggregate of reads (rows 5 and 6)
    const auto value = [=](Kit& k, int mode)
    {
        const SKit s {smake(k)};
        Function* c {k.fn("take", k.i32, {{"x", k.st(s.In)}})};
        c->mark_address_taken(c->param_var(0));
        k.ens(c, k.eq(k.R(c), k.b.field(k.F(c, 0), 0, k.at())));
        c->body = k.blk({k.ret(k.deref(k.mem(k.addr(c->param_var(0)), 0)))});
        k.done(c);
        Function* f {k.fn("f", k.vd)};
        Var* r {k.local(f, "r", k.i32)};
        const Expr* x {k.b.aggregate(
            k.st(s.In), {k.deref(in(k, s, 0)), k.deref(ix(k, in(k, s, 1), "0")), k.deref(ix(k, in(k, s, 1), "1"))},
            k.at())};
        std::vector<const Stmt*> body {k.decl(r, k.call(c, {x}))};
        expect(k, k.eq(k.v(r), N(k, mode == 1 ? "1" : "0")), mode == 1, body);
        finish(k, f, std::move(body), mode);
        arr_end(k, s.a);
    };
    // a `static const struct S` local: the block is its function's, and a caller holds it through the call
    const auto static_local = [=](Kit& k, int mode)
    {
        Function* h {k.fn("h", k.vd)};
        const SKit s {smake(k, h)};
        std::vector<const Stmt*> hb;
        expect(k, k.eq(k.deref(m(k, s, Mn)), N(k, mode == 1 ? "6" : "5")), mode == 1, hb);
        h->body = k.blkc(std::move(hb));
        k.done(h);
        Function* f {k.fn("f", k.vd)};
        finish(k, f, {k.es(k.call(h, {}))}, mode);
        arr_end(k, s.a);
    };
    // a pointer member's value is a plain pointer: `*g.q = 4` needs `h`'s own permission, which `owns(h)` gives and the block does not
    const auto pointee = [=](Kit& k, int mode)
    {
        const SKit s {smake(k)};
        Function* f {k.fn("f", k.vd)};
        if (mode != 1)
        {
            k.req(f, k.b.global_atom(AtomKind::Owns, k.b.global_addr(s.h, k.at()), 0, k.at()));
            k.ens(f, k.b.global_atom(AtomKind::Owns, k.b.global_addr(s.h, k.at()), 0, k.at()));
        }
        const Stmt* w {k.store(k.deref(m(k, s, Mq)), N(k, "4"))};
        if (mode == 1)
        {
            k.fail("permission", w->loc);
        }
        finish(k, f, {w}, mode);
        arr_end(k, s.a);
    };

    const auto three = [](const std::string& name, const std::string& doc, const std::function<void(Kit&, int)>& build)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               build(k, 0);
           });
        lc(name + "_wrong", "the same with a wrong value or without the pointee's atom: its row fails",
           [=](Kit& k)
           {
               build(k, 1);
           });
        lc(name + "_vacuity", "the same with check(false) after everything: it fails",
           [=](Kit& k)
           {
               build(k, 2);
           });
    };
    three("rosg2_read", "a read of every scalar leaf of a read-only structure, in the contract and in the code", read);
    three("rosg2_elem", "a read of an element of an array member, by a subscript and by pointer addition", elem);
    three("rosg2_arg", "the block's, a member's and an element's address as call arguments", arg);
    three("rosg2_local", "the same addresses as a pointer local's initial and assigned value", local);
    three("rosg2_null_test", "the null test of the block's and a member's address", null_test);
    three("rosg2_value", "a structure value read from the block as a by-value argument", value);
    three("rosg2_copy", "a structure copied from a member of the block, its array member by a whole-array copy", copy);
    three("rosg2_static_local", "a `static const` structure local, held by its function and the caller", static_local);
    three("rosg2_pointee", "a write through a pointer member takes the pointee's own permission", pointee);

    // ================= check_program's refusals =================
    const char* const k2 {
        "outside a read of a member or an element, a call argument, a pointer local's value, a null test or a copy of an array member"};
    const char* const k2a {"outside a read, a call argument or a pointer local's value"};
    const char* const k3 {"a write to a read-only block"};
    const char* const k4 {"a permission atom on a read-only block"};
    const char* const k5 {"which owns what it is passed"};
    const char* const k6 {"names a read-only block"};
    const char* const k7 {"under `old`, in a quantifier"};
    // K1: `const struct T t = {...};` with the one member `m` of type `mt` and the leaf `l`
    const auto k1_case = [=](const std::string& name, const std::string& must, const std::function<Type(Kit&)>& mt,
                             const std::function<void(Kit&, Global*, GlobalLeaf&)>& edit)
    {
        rc(name, must,
           [=](Kit& k)
           {
               StructType* T {k.strukt("T", {{"m", mt(k)}})};
               Global* g {k.prog.add_global("t", k.st(T), k.at(), nullptr)};
               GlobalLeaf l;
               edit(k, g, l);
               g->leaves.push_back(l);
               g->read_only = true;
           });
    };
    const auto int_t = [](Kit& k) -> Type
    {
        return k.i32;
    };
    const auto ip_t = [](Kit& k) -> Type
    {
        return k.ptr(k.i32);
    };
    const auto arr_t = [](Kit& k) -> Type
    {
        return k.prog.array_of(k.i32, 2U);
    };
    const auto nothing = [](Kit&, Global*, GlobalLeaf&) {};
    k1_case("rosg2rej_k1_unknown", "has no known value", int_t,
            [](Kit&, Global*, GlobalLeaf& l)
            {
                l.kind = GlobalInit::Unknown;
            });
    k1_case("rosg2rej_k1_unknown_rest", "has no known value", arr_t,
            [](Kit&, Global*, GlobalLeaf& l)
            {
                l.rest = ArrayRest::Unknown;
            });
    // record 0078 item 7 lifted the member shapes of these five (they were refusals of their element kind); each pins that a value that is not known is refused in that shape
    const auto unknown_element = [](Kit&, Global*, GlobalLeaf& l)
    {
        GlobalLeaf x;
        x.kind = GlobalInit::Unknown;
        l.elems.push_back(x);
    };
    // an element (a row or a structure) that lists one value, which is not known
    const auto unknown_inner = [](bool row)
    {
        return [row](Kit&, Global*, GlobalLeaf& l)
        {
            GlobalLeaf x;
            x.kind = GlobalInit::Unknown;
            GlobalLeaf e;
            (row ? e.elems : e.leaves).push_back(x);
            l.elems.push_back(e);
        };
    };
    k1_case(
        "rosg2rej_k1_matrix", "has a cell 0 without a known value",
        [](Kit& k) -> Type
        {
            return k.prog.array_of(k.prog.array_of(k.i32, 2U), 2U);
        },
        unknown_inner(true));
    k1_case(
        "rosg2rej_k1_array_of_struct", "has a member 'x' which has no known value",
        [](Kit& k) -> Type
        {
            return k.prog.array_of(k.st(k.strukt("E", {{"x", k.i32}})), 2U);
        },
        unknown_inner(false));
    k1_case(
        "rosg2rej_k1_array_of_bool", "has an element 0 without a known value",
        [](Kit& k) -> Type
        {
            return k.prog.array_of(k.bl, 2U);
        },
        unknown_element);
    k1_case(
        "rosg2rej_k1_array_of_enum", "has an element 0 without a known value",
        [](Kit& k) -> Type
        {
            return k.prog.array_of(k.en("E", 32, false, "0", "1"), 2U);
        },
        unknown_element);
    k1_case(
        "rosg2rej_k1_array_of_pointers", "has an element 0 without a known value",
        [](Kit& k) -> Type
        {
            return k.prog.array_of(k.ptr(k.i32), 2U);
        },
        unknown_element);
    rc("rosg2rej_k1_array_of_fn", "is an array of pointers to functions",
       [=](Kit& k)
       {
           FnType* ft {sel_int_type(k, true)};
           StructType* T {k.strukt("T", {{"m", k.prog.array_of(FnSel::ptr(ft), 2U)}})};
           Global* g {k.prog.add_global("t", k.st(T), k.at(), nullptr)};
           g->leaves.push_back(GlobalLeaf {});
           g->read_only = true;
           FnSel::body(k, ft);
           sel_no_range(k);
       });
    k1_case("rosg2rej_k1_array_element_range", "has an element 0 with the value", arr_t,
            [](Kit& k, Global*, GlobalLeaf& l)
            {
                GlobalLeaf e;
                e.value = "4294967296";
                e.init = k.num(k.i32, "1");
                l.elems.push_back(e);
            });
    k1_case("rosg2rej_k1_value_range", "outside its type", int_t,
            [](Kit& k, Global*, GlobalLeaf& l)
            {
                l.value = "4294967296";
                l.init = k.num(k.i32, "1");
            });
    k1_case("rosg2rej_k1_pointer_value", "is a pointer that is neither null nor the address of a global", ip_t,
            nothing);
    k1_case("rosg2rej_k1_int_with_target", "has no known value", int_t,
            [=](Kit& k, Global*, GlobalLeaf& l)
            {
                l.kind = GlobalInit::Addr;
                l.target = hg(k);
            });
    k1_case("rosg2rej_k1_marker", "carries a scalar's or an element's initial value, a target or an ownership marker",
            int_t,
            [](Kit&, Global* g, GlobalLeaf&)
            {
                g->owning = true;
            });
    k1_case("rosg2rej_k1_whole_init",
            "carries a scalar's or an element's initial value, a target or an ownership marker", int_t,
            [](Kit& k, Global* g, GlobalLeaf&)
            {
                g->init = k.num(k.i32, "0");
            });
    rc("rosg2rej_k1_no_leaf", "without a member, or without exactly one initial value",
       [=](Kit& k)
       {
           StructType* T {k.strukt("T", {{"m", k.i32}})};
           Global* g {k.prog.add_global("t", k.st(T), k.at(), nullptr)};
           g->read_only = true;
       });
    rc("rosg2rej_k1_owning_member", "carries `owning` or `ref_to_uninit`",
       [=](Kit& k)
       {
           StructType* T {k.strukt("T", {{"m", k.ptr(k.i32)}})};
           T->members[0U].owning = true;
           Global* g {k.prog.add_global("t", k.st(T), k.at(), nullptr)};
           GlobalLeaf l;
           l.kind = GlobalInit::Null;
           g->leaves.push_back(l);
           g->read_only = true;
       });
    rc("rosg2rej_k12_member_target", "is initialized with the address of the read-only block",
       [=](Kit& k)
       {
           Global* c {hg(k)};
           c->read_only = true;
           StructType* T {k.strukt("T", {{"m", k.ptr(k.i32)}})};
           Global* g {k.prog.add_global("t", k.st(T), k.at(), nullptr)};
           GlobalLeaf l;
           l.kind = GlobalInit::Addr;
           l.target = c;
           g->leaves.push_back(l);
           g->read_only = true;
       });
    // K2 to K9: `void f() { <stmts> }` over `g`
    const auto in_f = [=](const std::string& name, const char* must,
                          const std::function<std::vector<const Stmt*>(Kit&, Function*, const SKit&)>& build)
    {
        rc(name, must,
           [=](Kit& k)
           {
               const SKit s {smake(k)};
               Function* f {k.fn("f", k.vd)};
               f->body = k.blkc(build(k, f, s));
               k.done(f);
               arr_end(k, s.a);
           });
    };
    using V = std::vector<const Stmt*>;
    in_f("rosg2rej_k2_elem_of_block", k2,
         [=](Kit& k, Function*, const SKit& s) -> V
         {
             return {k.chk(k.eq(k.deref(k.mem(ix(k, sa(k, s), "0"), Mn)), N(k, "5")))};
         });
    in_f("rosg2rej_k2_elem_of_block_plain", k2,
         [=](Kit& k, Function* f, const SKit& s) -> V
         {
             Var* p {k.local(f, "p", k.ptr(k.st(s.S)))};
             return {k.decl(p, ix(k, sa(k, s), "0"))};
         });
    in_f("rosg2rej_k2_elem_of_scalar_member", k2,
         [=](Kit& k, Function* f, const SKit& s) -> V
         {
             Var* p {k.local(f, "p", IP(k))};
             return {k.decl(p, ix(k, m(k, s, Mn), "0"))};
         });
    in_f("rosg2rej_k2_elem_sub_form", k2,
         [=](Kit& k, Function*, const SKit& s) -> V
         {
             return {k.chk(k.eq(k.deref(ix(k, in(k, s, 1), "1", ElemForm::Sub)), N(k, "7")))};
         });
    in_f("rosg2rej_k2_deref_struct", k2,
         [=](Kit& k, Function* f, const SKit& s) -> V
         {
             Var* c {k.scell(f, "c", s.In)};
             return {k.decl(c, k.deref(m(k, s, Min)))};
         });
    in_f("rosg2rej_k2_deref_block", k2,
         [=](Kit& k, Function* f, const SKit& s) -> V
         {
             Var* c {k.scell(f, "c", s.S)};
             return {k.decl(c, k.deref(sa(k, s)))};
         });
    in_f("rosg2rej_k2_stored", k2,
         [=](Kit& k, Function* f, const SKit& s) -> V
         {
             Var* q {k.cell(f, "q", IP(k))};
             return {k.decl(q, k.nul(IP(k))), k.store(k.addr(q), m(k, s, Mn))};
         });
    in_f("rosg2rej_k2_pointer_cell_local", k2,
         [=](Kit& k, Function* f, const SKit& s) -> V
         {
             Var* q {k.cell(f, "q", IP(k))};
             return {k.decl(q, m(k, s, Mn))};
         });
    rc("rosg2rej_k2_in_structure_value", k2,
       [=](Kit& k)
       {
           const SKit s {smake(k)};
           StructType* P {k.strukt("P", {{"p", k.ptr(k.i32)}})};
           Function* c {k.fn("take", k.vd, {{"x", k.st(P)}})};
           c->mark_address_taken(c->param_var(0));
           c->body = k.blk({});
           k.done(c);
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.es(k.call(c, {k.b.aggregate(k.st(P), {m(k, s, Mn)}, k.at())}))});
           k.done(f);
           arr_end(k, s.a);
       });
    in_f("rosg2rej_k2_compare_local", k2,
         [=](Kit& k, Function* f, const SKit& s) -> V
         {
             Var* p {k.local(f, "p", IP(k))};
             return {k.decl(p, k.nul(IP(k))), k.chk(k.eq(m(k, s, Mn), k.v(p)))};
         });
    in_f("rosg2rej_k2_compare_self", k2,
         [=](Kit& k, Function*, const SKit& s) -> V
         {
             return {k.chk(k.eq(m(k, s, Mn), m(k, s, Mn)))};
         });
    in_f("rosg2rej_k2_cond_arm", k2,
         [=](Kit& k, Function* f, const SKit& s) -> V
         {
             Var* p {k.local(f, "p", IP(k))};
             return {k.decl(p, k.cond(k.yes(), m(k, s, Mn), k.nul(IP(k))))};
         });
    rc("rosg2rej_k2_return", k2,
       [=](Kit& k)
       {
           const SKit s {smake(k)};
           Function* f {k.fn("f", IP(k))};
           f->body = k.blk({k.ret(m(k, s, Mn))});
           k.done(f);
           arr_end(k, s.a);
       });
    rc("rosg2rej_k2_null_test_in_contract", k2,
       [=](Kit& k)
       {
           const SKit s {smake(k)};
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.ne(sa(k, s), k.nul(k.ptr(k.st(s.S)))));
           f->body = k.blk({});
           k.done(f);
           arr_end(k, s.a);
       });
    rc("rosg2rej_k2_string_root", k2,
       [=](Kit& k)
       {
           const SKit s {smake(k)};
           Function* c {k.fn("c", k.vd, {{"s", k.ptr(k.i8)}})};
           k.req(c, k.b.string_atom(AtomKind::ReadsRange, k.b.text(k.F(c, 0), "s"), k.u64, 0, k.at()));
           c->body = k.blk({});
           k.done(c);
           Function* f {k.fn("f", k.vd)};
           const Expr* root {ix(k, m(k, s, Mname), "0")};
           f->body = k.blk({k.es(k.b.call(c, {root}, k.at(), {StrArg {0, StrRoot::Array, root}}))});
           k.done(f);
           arr_end(k, s.a);
       });
    // a whole-array copy from a read-only ARRAY stays refused
    rc("rosg2rej_k2_copy_of_const_array", k2a,
       [=](Kit& k)
       {
           Global* K {k.prog.add_global("K", k.prog.array_of(k.i32, 2U), k.at(), nullptr)};
           K->read_only = true;
           Function* f {k.fn("f", k.vd)};
           Var* c {k.cell(f, "c", k.prog.array_of(k.i32, 2U))};
           f->body = k.blkc({k.decl(c, nullptr), k.b.array_copy(k.addr(c), k.b.global_addr(K, k.at()), k.at())});
           k.done(f);
       });
    // K3
    in_f("rosg2rej_k3_store_member", k3,
         [=](Kit& k, Function*, const SKit& s) -> V
         {
             return {k.store(m(k, s, Mn), N(k, "1"))};
         });
    in_f("rosg2rej_k3_store_element", k3,
         [=](Kit& k, Function*, const SKit& s) -> V
         {
             return {k.store(ix(k, in(k, s, 1), "0"), N(k, "1"))};
         });
    in_f("rosg2rej_k3_copy_destination", k3,
         [=](Kit& k, Function* f, const SKit& s) -> V
         {
             Var* c {k.scell(f, "c", s.In)};
             return {k.decl(c, nullptr), k.b.array_copy(in(k, s, 1), k.mem(k.addr(c), 1), k.at())};
         });
    in_f("rosg2rej_k3_zero", k3,
         [=](Kit& k, Function*, const SKit& s) -> V
         {
             return {k.b.array_zero(in(k, s, 1), k.at())};
         });
    // K4
    rc("rosg2rej_k4_owns_member", k4,
       [=](Kit& k)
       {
           const SKit s {smake(k)};
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.b.atom(AtomKind::Owns, m(k, s, Mn), 0, k.at()));
           f->body = k.blk({});
           k.done(f);
           arr_end(k, s.a);
       });
    rc("rosg2rej_k4_reads_block", k4,
       [=](Kit& k)
       {
           const SKit s {smake(k)};
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.b.global_atom(AtomKind::Reads, sa(k, s), 0, k.at()));
           f->body = k.blk({});
           k.done(f);
           arr_end(k, s.a);
       });
    // K5: an owning parameter given the block's address, a member's or an element's
    const auto k5_case = [=](const std::string& name, const std::function<Type(Kit&, const SKit&)>& pt,
                             const std::function<const Expr*(Kit&, Function*)>& subject,
                             const std::function<const Expr*(Kit&, const SKit&)>& arg_of)
    {
        rc(name, k5,
           [=](Kit& k)
           {
               const SKit s {smake(k)};
               Function* c {k.fn("c", k.vd, {{"p", pt(k, s)}})};
               k.req(c, k.b.atom(AtomKind::Owns, subject(k, c), 0, k.at()));
               k.ens(c, k.b.atom(AtomKind::Owns, subject(k, c), 0, k.at()));
               c->body = k.blk({});
               k.done(c);
               Function* f {k.fn("f", k.vd)};
               f->body = k.blk({k.es(k.call(c, {arg_of(k, s)}))});
               k.done(f);
               arr_end(k, s.a);
           });
    };
    const auto ip_of = [](Kit& k, const SKit&) -> Type
    {
        return k.ptr(k.i32);
    };
    const auto s_of = [](Kit& k, const SKit& s) -> Type
    {
        return k.ptr(k.st(s.S));
    };
    const auto formal = [](Kit& k, Function* c) -> const Expr*
    {
        return k.F(c, 0);
    };
    k5_case("rosg2rej_k5_member_address", ip_of, formal,
            [=](Kit& k, const SKit& s)
            {
                return m(k, s, Mn);
            });
    k5_case("rosg2rej_k5_element_address", ip_of, formal,
            [=](Kit& k, const SKit& s)
            {
                return ix(k, in(k, s, 1), "0");
            });
    k5_case("rosg2rej_k5_block_whole", s_of, formal,
            [=](Kit& k, const SKit& s)
            {
                return sa(k, s);
            });
    k5_case(
        "rosg2rej_k5_block_member_atom", s_of,
        [](Kit& k, Function* c) -> const Expr*
        {
            return k.mem(k.F(c, 0), 1);
        },
        [=](Kit& k, const SKit& s)
        {
            return sa(k, s);
        });
    // K6 to K9
    rc("rosg2rej_k6_pure", k6,
       [=](Kit& k)
       {
           const SKit s {smake(k)};
           Function* f {k.fn("pf", k.i32)};
           f->pure = true;
           f->pure_body = k.deref(m(k, s, Mn));
           k.done(f);
           arr_end(k, s.a);
       });
    rc("rosg2rej_k7_old", k7,
       [=](Kit& k)
       {
           const SKit s {smake(k)};
           Function* f {k.fn("f", k.vd)};
           k.ens(f, k.eq(k.old(k.deref(m(k, s, Mn))), N(k, "5")));
           f->body = k.blk({});
           k.done(f);
           arr_end(k, s.a);
       });
    rc("rosg2rej_k7_quantifier", k7,
       [=](Kit& k)
       {
           const SKit s {smake(k)};
           Function* f {k.fn("f", k.vd)};
           const Expr* i {k.b.bound(0, k.i32.int_type, "i", k.at())};
           const Expr* body {k.lor(k.lnot(k.land(k.ge_c(i, k.i32, "0"), k.lt(i, N(k, "4")))),
                                   k.gt(k.add(k.deref(m(k, s, Mn)), i), N(k, "0")))};
           k.req(f, k.b.forall(0, k.i32.int_type, body, {}, "forall(q)", "q", k.at()));
           f->body = k.blk({});
           k.done(f);
           arr_end(k, s.a);
       });
    rc("rosg2rej_k7_decreases", k7,
       [=](Kit& k)
       {
           const SKit s {smake(k)};
           Function* f {k.fn("f", k.vd)};
           k.dec(f, k.deref(m(k, s, Mn)));
           f->body = k.blk({});
           k.done(f);
           arr_end(k, s.a);
       });
    rc("rosg2rej_k7_apply_argument", k7,
       [=](Kit& k)
       {
           const SKit s {smake(k)};
           Function* id {k.fn("id", k.i32, {{"x", k.i32}})};
           id->pure = true;
           id->pure_body = k.F(id, 0);
           k.done(id);
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.eq(k.b.apply(id, {k.deref(m(k, s, Mn))}, "id(g.n)", k.at()), N(k, "5")));
           f->body = k.blk({});
           k.done(f);
           arr_end(k, s.a);
       });
    rc("rosg2rej_k8_bodyless", "has no body, names a read-only block",
       [=](Kit& k)
       {
           const SKit s {smake(k)};
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.eq(k.deref(m(k, s, Mn)), N(k, "5")));
           k.trusted(f);
           k.done(f);
           arr_end(k, s.a);
       });
    rc("rosg2rej_k9_main_requires", "the entry function, names a read-only block",
       [=](Kit& k)
       {
           const SKit s {smake(k)};
           Function* f {k.fn("main", k.i32)};
           k.req(f, k.eq(k.deref(m(k, s, Mn)), N(k, "5")));
           f->body = k.blk({k.ret(N(k, "0"))});
           k.done(f);
           k.prog.set_entry(f);
           arr_end(k, s.a);
       });
}

} // namespace

// (included by selftest.cpp) S15 session 2, Part G2 (record 0078 items 5 and 6): the read-only STRUCTURE in the lowering.  `cstg_*`: the group per leaf (two cells, an array member, a pointer;
// four leaves and ONE liveness row) in a holder, its loop, the entry and its loops, the two states of a contract, a member and an element read by name in a contract and in a loop annotation,
// a lend of a member, of the array member and of the whole block, a parameter's place beside the block; and one twin per row that must fail.  check_program's refusals are `rosg2rej_*`.
namespace {

void define_cstg_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto IP = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    // `int h = 3; const struct Q { int a; int b; int t[3]; int *p; } K = {1, 2, {7, 8}, &h};`
    struct Q
    {
        StructType* S {nullptr};
        Global* h {nullptr};
        Global* g {nullptr};
    };
    auto leaf = [](Kit& k, const char* v)
    {
        GlobalLeaf l;
        l.value = v;
        l.init = k.num(k.i32, v);
        l.loc = l.init->loc;
        return l;
    };
    auto qm = [=](Kit& k, const Function* owner = nullptr) -> Q
    {
        Q q;
        q.h = k.prog.add_global("h", k.i32, k.at(), nullptr);
        q.h->init_kind = GlobalInit::Value;
        q.h->value = "3";
        q.h->init = k.num(k.i32, "3");
        q.S = k.strukt("Q", {{"a", k.i32}, {"b", k.i32}, {"t", k.prog.array_of(k.i32, 3U)}, {"p", k.ptr(k.i32)}});
        q.g = k.prog.add_global("K", k.st(q.S), k.at(), owner);
        q.g->leaves.push_back(leaf(k, "1"));
        q.g->leaves.push_back(leaf(k, "2"));
        GlobalLeaf t;
        t.elems.push_back(leaf(k, "7"));
        t.elems.push_back(leaf(k, "8"));
        q.g->leaves.push_back(t);
        GlobalLeaf p;
        p.kind = GlobalInit::Addr;
        p.target = q.h;
        q.g->leaves.push_back(p);
        q.g->read_only = true;
        return q;
    };
    auto sa = [](Kit& k, const Q& q)
    {
        return k.b.global_addr(q.g, k.at());
    };
    // `&K.m` and `&K.t[i]`
    auto m = [=](Kit& k, const Q& q, int i)
    {
        return k.mem(sa(k, q), i);
    };
    auto t = [=](Kit& k, const Q& q, const Expr* i)
    {
        return k.b.elem_addr(m(k, q, 2), i, k.at());
    };
    auto ti = [=](Kit& k, const Q& q, const char* i)
    {
        return t(k, q, N(k, i));
    };
    auto expect = [](Kit& k, const Expr* cond, bool wrong, std::vector<const Stmt*>& body)
    {
        const Stmt* c {k.chk(cond)};
        if (wrong)
        {
            k.fail("check", c->loc);
        }
        body.push_back(c);
    };
    auto vac = [](Kit& k, std::vector<const Stmt*>& body)
    {
        const Stmt* c {k.chk(k.no())};
        k.fail("check", c->loc);
        body.push_back(c);
    };
    // `int i = 0; while (i < 3) invariant(0 <= i && i <= 3) <more> { <body>; i = i + 1; }` in `f`
    auto count3 = [=](Kit& k, Function* f, const std::string& name, std::vector<Clause> more,
                      const std::function<void(Var*, std::vector<const Stmt*>&)>& body, std::vector<const Stmt*>& out)
    {
        Var* i {k.local(f, name, k.i32)};
        std::vector<Clause> inv {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "3")))};
        for (Clause& c : more)
        {
            inv.push_back(std::move(c));
        }
        std::vector<const Stmt*> b;
        body(i, b);
        b.push_back(k.asg(i, k.add(k.v(i), N(k, "1"))));
        out.push_back(k.decl(i, N(k, "0")));
        out.push_back(
            k.whl(k.lt(k.v(i), N(k, "3")), std::move(inv), {k.cl(k.sub(N(k, "3"), k.v(i)))}, k.blkc(std::move(b))));
    };
    const auto three = [](const std::string& name, const std::string& doc, const std::function<void(Kit&, int)>& build)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               build(k, 0);
           });
        lc(name + "_wrong", "the same with a wrong value: its row fails",
           [=](Kit& k)
           {
               build(k, 1);
           });
        lc(name + "_vacuity", "the same with check(false) at the end of the holder and of main: both fail",
           [=](Kit& k)
           {
               build(k, 2);
           });
    };

    // ---- four leaves, one liveness row: a holder with a contract and a loop, the entry with a call and a loop beside a mutable global ----
    // mode 0: verifies; 1: the holder's invariant claims a wrong element (fails on entry); 2: vacuity in both
    const auto loop = [=](Kit& k, int mode)
    {
        const Q q {qm(k)};
        Global* G {k.prog.add_global("G", k.i32, k.at(), nullptr)};
        G->init_kind = GlobalInit::Value;
        G->value = "1";
        G->init = k.num(k.i32, "1");
        Function* f {k.fn("f", k.vd)};
        k.req(f, k.eq(k.deref(m(k, q, 0)), N(k, "1")));
        k.ens(f, k.eq(k.deref(m(k, q, 1)), N(k, "2")));
        std::vector<const Stmt*> body;
        const Clause c {k.cl(k.eq(k.deref(ti(k, q, "1")), N(k, mode == 1 ? "7" : "8")))};
        const Clause a {k.cl(k.eq(k.deref(m(k, q, 0)), N(k, "1")))};
        const Clause p {k.cl(k.eq(k.deref(m(k, q, 3)), k.b.global_addr(q.h, k.at())))};
        count3(
            k, f, "i", {a, c, p},
            [&](Var* i, std::vector<const Stmt*>& b)
            {
                expect(k, k.eq(k.deref(m(k, q, 0)), N(k, "1")), false, b);
                expect(k, k.ge_c(k.deref(t(k, q, k.v(i))), k.i32, "0"), false, b);
            },
            body);
        if (mode == 1)
        {
            k.fail("invariant-entry", c.loc);
        }
        expect(k, k.eq(k.deref(ti(k, q, "2")), N(k, "0")), false, body);
        if (mode == 2)
        {
            vac(k, body);
        }
        f->body = k.blkc(std::move(body));
        k.done(f);
        Function* main {k.fn("main", k.i32)};
        std::vector<const Stmt*> mb {k.es(k.call(f, {}))};
        count3(
            k, main, "j", {},
            [&](Var* j, std::vector<const Stmt*>& b)
            {
                expect(k, k.eq(k.deref(m(k, q, 1)), N(k, "2")), false, b);
                b.push_back(k.store(k.b.global_addr(G, k.at()), k.v(j)));
            },
            mb);
        expect(k, k.eq(k.deref(m(k, q, 0)), N(k, "1")), false, mb);
        if (mode == 2)
        {
            vac(k, mb);
        }
        mb.push_back(k.ret(N(k, "0")));
        main->body = k.blkc(std::move(mb));
        k.done(main);
        k.prog.set_entry(main);
    };
    // ---- the two states of a contract agree, for a member and for an element of the array member ----
    // without the facts `post == pre` the divisions of the post-state ghosts are unprovably defined in `f__wf`
    const auto states = [=](Kit& k, int mode)
    {
        const Q q {qm(k)};
        Function* f {k.fn("f", k.i32)};
        k.req(f, k.gt(k.deref(m(k, q, 0)), N(k, "0")));
        k.req(f, k.gt(k.deref(ti(k, q, "0")), N(k, "0")));
        k.ens(f, k.ge_c(k.div(N(k, "100"), k.deref(m(k, q, 0))), k.i32, "0"));
        k.ens(f, k.ge_c(k.div(N(k, "100"), k.deref(ti(k, q, "0"))), k.i32, "0"));
        k.ens(f, k.eq(k.R(f), mode == 1 ? N(k, "6") : k.deref(m(k, q, 0))));
        const Stmt* r {k.ret(k.deref(m(k, q, 0)))};
        f->body = k.blk({r});
        k.done(f);
        if (mode == 1)
        {
            k.fail_only("postcondition", r->loc, 3U, 2U);
        }
    };
    // ---- an element read in a contract outside the member, and in a loop's invariant ----
    const auto contract_oob = [=](Kit& k)
    {
        const Q q {qm(k)};
        Function* f {k.fn("f", k.vd)};
        const Expr* e {k.eq(k.deref(ti(k, q, "3")), N(k, "0"))};
        const Clause c {k.cl(e)};
        f->requires_.push_back(c);
        f->body = k.blk({});
        k.done(f);
        k.fail("out-of-bounds", e->a->loc);
    };
    const auto loop_oob = [=](Kit& k)
    {
        const Q q {qm(k)};
        Function* f {k.fn("f", k.vd)};
        Var* i {k.local(f, "i", k.i32)};
        const Expr* rd {k.deref(t(k, q, k.v(i)))};
        std::vector<Clause> inv {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "3"))),
                                 k.cl(k.ge_c(rd, k.i32, "0"))};
        f->body = k.blkc(
            {k.decl(i, N(k, "0")), k.whl(k.lt(k.v(i), N(k, "3")), std::move(inv), {k.cl(k.sub(N(k, "3"), k.v(i)))},
                                         k.blkc({k.asg(i, k.add(k.v(i), N(k, "1")))}))});
        k.done(f);
        // entry: `i == 0` is inside; preserved: `i == 3` is not
        k.fail_only("out-of-bounds", rd->loc, 2U, 1U);
    };
    // ---- stores through pointers to the block: a member, an element, from the entry ----
    const auto store = [=](Kit& k, int mode)
    {
        const Q q {qm(k)};
        const bool main {mode == 3};
        Function* f {k.fn(main ? "main" : "f", main ? k.i32 : k.vd)};
        Var* p {k.local(f, "p", IP(k))};
        std::vector<const Stmt*> body {k.decl(p, mode == 2 ? ti(k, q, "0") : m(k, q, 1))};
        if (mode != 0)
        {
            const Stmt* s {k.store(k.v(p), N(k, "1"))};
            body.push_back(s);
            k.fail("permission", s->loc);
        }
        else
        {
            expect(k, k.eq(k.deref(k.v(p)), N(k, "2")), false, body);
        }
        if (main)
        {
            body.push_back(k.ret(N(k, "0")));
        }
        f->body = k.blkc(std::move(body));
        k.done(f);
        if (main)
        {
            k.prog.set_entry(f);
        }
    };
    // `void keep(int *p) requires(reads(*p));`: no `ensures`, so it keeps the share it is lent
    auto keeper = [](Kit& k) -> const Function*
    {
        Function* d {k.fn("keep", k.vd, {{"p", k.ptr(k.i32)}})};
        k.req(d, k.b.atom(AtomKind::Reads, k.b.text(k.F(d, 0), "p"), 0, k.at()));
        k.trusted(d);
        k.done(d);
        return d;
    };
    // ---- the rows at a return: a callee kept part of ONE leaf's share (the second member; every leaf is asserted) ----
    const auto kept_return = [=](Kit& k)
    {
        const Q q {qm(k)};
        const Function* keep {keeper(k)};
        Function* f {k.fn("f", k.vd)};
        const Stmt* r {k.ret(nullptr)};
        f->body = k.blk({k.es(k.call(keep, {m(k, q, 1)})), r});
        k.done(f);
        // eight permission rows (two per leaf) and the liveness cell's: `b`'s value row is the third
        k.fail_only("permission", r->loc, 9U, 2U, "does not give back the share of the `const` object `K`");
    };
    // ---- the same before a call of a holder ----
    const auto kept_call = [=](Kit& k)
    {
        const Q q {qm(k)};
        const Function* keep {keeper(k)};
        Function* inner {k.fn("inner", k.vd)};
        inner->body = k.blk({k.chk(k.eq(k.deref(m(k, q, 0)), N(k, "1")))});
        k.done(inner);
        Function* main {k.fn("main", k.i32)};
        const Expr* c {k.call(inner, {})};
        main->body = k.blk({k.es(k.call(keep, {m(k, q, 1)})), k.es(c), k.ret(N(k, "0"))});
        k.done(main);
        k.prog.set_entry(main);
        k.fail_only("permission", c->loc, 9U, 2U, "needs the share of the `const` object `K`");
    };
    // ---- a lend beside the block's own holder: a member and the array member's first element ----
    const auto conflict = [=](Kit& k, bool arr)
    {
        const Q q {qm(k)};
        Function* both {k.fn("both", k.vd, {{"p", IP(k)}})};
        const auto atom = [&]
        {
            return k.b.atom(AtomKind::Reads, k.b.text(k.F(both, 0), "p"), 0, k.at());
        };
        k.req(both, atom());
        k.ens(both, atom());
        both->body = k.blk({k.chk(k.eq(k.deref(m(k, q, 0)), N(k, "1")))});
        k.done(both);
        Function* f {k.fn("f", k.vd)};
        const Expr* c {k.call(both, {arr ? ti(k, q, "0") : m(k, q, 1)})};
        f->body = k.blk({k.es(c)});
        k.done(f);
        k.fail("permission", c->loc, 1U, "", "passes the address of `K` to `both`");
    };
    // ---- a member, the array member and the whole block lent to callees that hold nothing: the holder gets every share back ----
    const auto lend = [=](Kit& k, int mode)
    {
        const Q q {qm(k)};
        Function* get {k.fn("get", k.i32, {{"p", IP(k)}})};
        const auto ga = [&]
        {
            return k.b.atom(AtomKind::Reads, k.b.text(k.F(get, 0), "p"), 0, k.at());
        };
        k.req(get, ga());
        k.ens(get, ga());
        k.ens(get, k.eq(k.R(get), k.deref(k.F(get, 0))));
        get->body = k.blk({k.ret(k.deref(k.pv(get, 0)))});
        k.done(get);
        Function* at {k.fn("at", k.i32, {{"a", IP(k)}, {"n", k.i32}})};
        const auto ra = [&]
        {
            return k.b.range_atom(AtomKind::ReadsRange, k.b.text(k.F(at, 0), "a"), k.F(at, 1), 0, k.at());
        };
        k.req(at, k.gt(k.F(at, 1), N(k, "1")));
        k.req(at, ra());
        k.ens(at, ra());
        k.ens(at, k.eq(k.R(at), k.deref(k.b.elem_addr(k.F(at, 0), N(k, "1"), k.at()))));
        at->body = k.blk({k.ret(k.deref(k.b.elem_addr(k.pv(at, 0), N(k, "1"), k.at())))});
        k.done(at);
        Function* whole {k.fn("whole", k.i32, {{"s", k.ptr(k.st(q.S))}})};
        const auto wa = [&]
        {
            return k.b.atom(AtomKind::Reads, k.b.text(k.F(whole, 0), "s"), 0, k.at());
        };
        k.req(whole, wa());
        k.ens(whole, wa());
        k.ens(whole, k.eq(k.R(whole), k.deref(k.mem(k.F(whole, 0), 1))));
        whole->body = k.blk({k.ret(k.deref(k.mem(k.pv(whole, 0), 1)))});
        k.done(whole);
        Function* f {k.fn("f", k.vd)};
        Var* r {k.local(f, "r", k.i32)};
        std::vector<const Stmt*> body;
        body.push_back(k.decl(r, k.call(get, {m(k, q, 1)})));
        expect(k, k.eq(k.v(r), N(k, mode == 1 ? "3" : "2")), mode == 1, body);
        body.push_back(k.asg(r, k.call(at, {ti(k, q, "0"), N(k, "3")})));
        expect(k, k.eq(k.v(r), N(k, "8")), false, body);
        body.push_back(k.asg(r, k.call(whole, {sa(k, q)})));
        expect(k, k.eq(k.v(r), N(k, "2")), false, body);
        if (mode == 2)
        {
            vac(k, body);
        }
        f->body = k.blkc(std::move(body));
        k.done(f);
        Function* main {k.fn("main", k.i32)};
        std::vector<const Stmt*> mb {k.es(k.call(f, {}))};
        if (mode == 2)
        {
            vac(k, mb);
        }
        mb.push_back(k.ret(N(k, "0")));
        main->body = k.blkc(std::move(mb));
        k.done(main);
        k.prog.set_entry(main);
    };
    // ---- a parameter's `reads` place beside the block in a holder's loop, lent on: the snapshots and the lend leave every leaf's share out, the liveness once ----
    const auto beside = [=](Kit& k, int mode)
    {
        const Q q {qm(k)};
        Function* get {k.fn("get", k.i32, {{"p", IP(k)}})};
        const auto ga = [&]
        {
            return k.b.atom(AtomKind::Reads, k.b.text(k.F(get, 0), "p"), 0, k.at());
        };
        k.req(get, ga());
        k.ens(get, ga());
        get->body = k.blk({k.ret(k.deref(k.pv(get, 0)))});
        k.done(get);
        Function* f {k.fn("f", k.vd, {{"w", IP(k)}})};
        const auto atom = [&]
        {
            return k.b.atom(AtomKind::Reads, k.b.text(k.F(f, 0), "w"), 0, k.at());
        };
        k.req(f, atom());
        k.ens(f, atom());
        Var* r {k.local(f, "r", k.i32)};
        std::vector<const Stmt*> body {k.decl(r, N(k, "0"))};
        count3(
            k, f, "i", {},
            [&](Var*, std::vector<const Stmt*>& b)
            {
                expect(k, k.eq(k.deref(m(k, q, 0)), N(k, mode == 1 ? "2" : "1")), mode == 1, b);
                expect(k, k.eq(k.deref(k.pv(f, 0)), k.deref(k.pv(f, 0))), false, b);
                b.push_back(k.asg(r, k.call(get, {k.pv(f, 0)})));
            },
            body);
        body.push_back(k.asg(r, k.call(get, {k.pv(f, 0)})));
        if (mode == 2)
        {
            vac(k, body);
        }
        f->body = k.blkc(std::move(body));
        k.done(f);
        Function* g {k.fn("g", k.vd)};
        Var* x {k.cell(g, "x", k.i32)};
        std::vector<const Stmt*> gb {k.decl(x, N(k, "1")), k.es(k.call(f, {k.addr(x)}))};
        expect(k, k.eq(k.deref(m(k, q, 1)), N(k, "2")), false, gb);
        if (mode == 2)
        {
            vac(k, gb);
        }
        g->body = k.blkc(std::move(gb));
        k.done(g);
    };

    // ---- a pointer that is one of two read-only cells: Silicon finds the permission only after a case split (the loop's and the result's, as for a local's cell) ----
    // shape 0: a loop's invariant `p == k || p == l` and `*p` after the loop; 1: `*p` read in the body; 2: a result `r == a || r == b` outside the entry.  `leaf`: the cells are two leaves of `K`
    // (`&K.a`, `&K.b`: 1 and 2), else two scalar blocks `k` and `l` (5 and 6).  mode 0: verifies; 1: claims the one value
    const auto split = [=](Kit& k, int shape, int mode, bool leaf)
    {
        const Q q {qm(k)};
        auto ros = [&](const char* name, const char* v)
        {
            Global* g {k.prog.add_global(name, k.i32, k.at(), nullptr)};
            g->init_kind = GlobalInit::Value;
            g->value = v;
            g->init = k.num(k.i32, v);
            g->read_only = true;
            return g;
        };
        const Global* K {leaf ? nullptr : ros("k", "5")};
        const Global* L {leaf ? nullptr : ros("l", "6")};
        auto first = [&]
        {
            return leaf ? m(k, q, 0) : k.b.global_addr(K, k.at());
        };
        auto second = [&]
        {
            return leaf ? m(k, q, 1) : k.b.global_addr(L, k.at());
        };
        const char* const v1 {leaf ? "1" : "5"};
        const char* const v2 {leaf ? "2" : "6"};
        auto one_of = [&](const Expr* r, const Expr* r2)
        {
            return mode == 1 ? k.eq(r, N(k, v1)) : k.lor(k.eq(r, N(k, v1)), k.eq(r2, N(k, v2)));
        };
        const Function* pick {nullptr};
        if (shape == 2)
        {
            Function* c {k.fn("pick", IP(k), {{"a", IP(k)}, {"b", IP(k)}, {"n", k.i32}})};
            const auto atom = [&](int i)
            {
                return k.b.atom(AtomKind::Reads, k.b.text(k.F(c, i), i == 0 ? "a" : "b"), i, k.at());
            };
            k.req(c, atom(0));
            k.req(c, atom(1));
            k.ens(c, atom(0));
            k.ens(c, atom(1));
            k.ens(c, k.lor(k.eq(k.R(c), k.F(c, 0)), k.eq(k.R(c), k.F(c, 1))));
            c->body = k.blk({k.iff(k.gt(k.pv(c, 2), N(k, "0")), k.blk({k.ret(k.pv(c, 0))})), k.ret(k.pv(c, 1))});
            k.done(c);
            pick = c;
        }
        Function* f {k.fn("f", k.vd)};
        Var* a {k.local(f, "a", IP(k))};
        Var* b {k.local(f, "b", IP(k))};
        Var* p {k.local(f, "p", IP(k))};
        std::vector<const Stmt*> body {k.decl(a, first()), k.decl(b, second())};
        if (shape == 2)
        {
            body.push_back(k.decl(p, k.call(pick, {k.v(a), k.v(b), N(k, "3")})));
        }
        else
        {
            body.push_back(k.decl(p, k.v(a)));
            count3(
                k, f, "i", {k.cl(k.lor(k.eq(k.v(p), k.v(a)), k.eq(k.v(p), k.v(b))))},
                [&](Var*, std::vector<const Stmt*>& s)
                {
                    if (shape == 1)
                    {
                        expect(k, one_of(k.deref(k.v(p)), k.deref(k.v(p))), mode == 1, s);
                    }
                    s.push_back(k.asg(p, k.v(b)));
                },
                body);
        }
        if (shape != 1)
        {
            expect(k, one_of(k.deref(k.v(p)), k.deref(k.v(p))), mode == 1, body);
        }
        f->body = k.blkc(std::move(body));
        k.done(f);
    };
    // ---- a contract whose well-formedness needs a leaf's value: the block's own value row, which `__wf` states as the value of its read ----
    // mode 0: `x * K.b` and `100 / K.a` are defined; 1: `K.z` is 0; 2: `x * K.big` leaves `int`
    const auto values = [=](Kit& k, int mode)
    {
        StructType* S {k.strukt("R", {{"z", k.i32}, {"big", k.i32}, {"two", k.i32}})};
        Global* g {k.prog.add_global("K", k.st(S), k.at(), nullptr)};
        g->leaves.push_back(leaf(k, "0"));
        g->leaves.push_back(leaf(k, "1000000000"));
        g->leaves.push_back(leaf(k, "2"));
        g->read_only = true;
        auto rd = [&](int i)
        {
            return k.deref(k.mem(k.b.global_addr(g, k.at()), i));
        };
        Function* f {k.fn("f", k.i32, {{"x", k.i32}})};
        k.req(f, k.land(k.ge_c(k.F(f, 0), k.i32, "0"), k.le_c(k.F(f, 0), k.i32, "99")));
        if (mode == 0)
        {
            k.req(f, k.lt(k.F(f, 0), k.div(N(k, "1000"), rd(2))));
            k.ens(f, k.eq(k.R(f), k.mul(k.F(f, 0), rd(2))));
            f->body = k.blk({k.ret(k.mul(k.pv(f, 0), rd(2)))});
        }
        else
        {
            const Expr* bad {mode == 1 ? k.div(N(k, "100"), rd(0)) : k.mul(k.F(f, 0), rd(1))};
            k.ens(f, k.lor(k.ge_c(bad, k.i32, "0"), k.eq(k.R(f), N(k, "0"))));
            f->body = k.blk({k.ret(N(k, "0"))});
            k.fail(mode == 1 ? "division-by-zero" : "overflow", bad->loc);
        }
        k.done(f);
    };
    three("cstg_loop", "four leaves and one liveness row: a holder's contract and loop, the entry, a call and a loop",
          loop);
    lc("cstg_states", "a member and an element have one value in the two states of a contract",
       [=](Kit& k)
       {
           states(k, 0);
       });
    lc("cstg_states_wrong", "a wrong result fails the postcondition",
       [=](Kit& k)
       {
           states(k, 1);
       });
    lc("cstg_contract_oob", "a contract reads an element outside the array member", contract_oob);
    lc("cstg_loop_oob", "a loop's invariant reads an element outside the array member", loop_oob);
    lc("cstg_store_none", "a pointer local to a member, read only",
       [=](Kit& k)
       {
           store(k, 0);
       });
    lc("cstg_store", "a store through a pointer to a member fails `permission`",
       [=](Kit& k)
       {
           store(k, 1);
       });
    lc("cstg_store_elem", "a store through a pointer to an element of the array member fails `permission`",
       [=](Kit& k)
       {
           store(k, 2);
       });
    lc("cstg_main_store", "the same in the entry",
       [=](Kit& k)
       {
           store(k, 3);
       });
    lc("cstg_kept_return", "a callee keeps a read share of one member: the holder's row for it at its return fails",
       kept_return);
    lc("cstg_kept_call", "a callee keeps a read share of one member: the row for it before a call of a holder fails",
       kept_call);
    lc("cstg_lend_conflict", "a member's address lent to a function that itself holds the block",
       [=](Kit& k)
       {
           conflict(k, false);
       });
    lc("cstg_lend_conflict_array", "the array member's lent to a function that itself holds the block",
       [=](Kit& k)
       {
           conflict(k, true);
       });
    three("cstg_lend", "a member, the array member and the whole block lent to functions that hold nothing", lend);
    three("cstg_beside", "a parameter's `reads` place beside the block in a holder's loop, lent on", beside);

    const char* const shapes[] {"loop", "body", "result"};
    for (int shape {0}; shape < 3; ++shape)
    {
        for (const bool member : {false, true})
        {
            const std::string name {std::string {"cstg_split_"} + shapes[shape] + (member ? "_member" : "")};
            lc(name, "a pointer that is one of two read-only cells is read after the case splits",
               [=](Kit& k)
               {
                   split(k, shape, 0, member);
               });
            lc(name + "_wrong", "the same claiming the one value: its row fails",
               [=](Kit& k)
               {
                   split(k, shape, 1, member);
               });
        }
    }
    lc("cstg_wf_values", "a contract whose well-formedness needs a leaf's value",
       [=](Kit& k)
       {
           values(k, 0);
       });
    lc("cstg_wf_values_zero", "a division by a leaf that is 0 still fails",
       [=](Kit& k)
       {
           values(k, 1);
       });
    lc("cstg_wf_values_overflow", "a product with a leaf that leaves `int` still fails",
       [=](Kit& k)
       {
           values(k, 2);
       });
    // ---- a lend or a loop of the holder's own parameter beside a `const` structure's block (record 0078 items 4 and 5): in Silicon's model the parameter may point into the block, so `perm(..)` of the
    // lent cell counts the block's share too.  `struct R { int a; int b; }`, `const struct W { int a; int b; } W = {3, 4};`.  mode 0: verifies; 1: claims a wrong value; 2: check(false) in the holder
    // ----
    // shape 0: a member lent to a callee that holds the block too (own amount); 1: a pointer from a call lent as `reads` (the split against the held cells); 2: a member lent as `owns` to a callee that
    // holds nothing, then stored again; 3: the same through a pointer from a call (the liveness split); 4: a `live` lend (the liveness split); 5: a loop over a member place (the own snapshot)
    const auto lendp = [=](Kit& k, int shape, int mode)
    {
        StructType* R {k.strukt("R", {{"a", k.i32}, {"b", k.i32}})};
        StructType* S {k.strukt("W", {{"a", k.i32}, {"b", k.i32}})};
        Global* W {k.prog.add_global("W", k.st(S), k.at(), nullptr)};
        W->leaves.push_back(leaf(k, "3"));
        W->leaves.push_back(leaf(k, "4"));
        W->read_only = true;
        const Type rp {k.ptr(k.st(R))};
        auto held = [&](int i)
        {
            return k.deref(k.mem(k.b.global_addr(W, k.at()), i));
        };
        auto rb = [&](const Expr* p)
        {
            return k.deref(k.mem(p, 1));
        };
        auto pb = [&](Function* g, int i)
        {
            return k.mem(k.F(g, i), 1);
        };
        // `int getb(const R* p) reads(p->b) -> r == p->b`, `holds` reads the block too
        auto getter = [&](const char* name, bool holds)
        {
            Function* g {k.fn(name, k.i32, {{"p", rp}})};
            const auto at = [&]
            {
                return k.b.atom(AtomKind::Reads, pb(g, 0), 0, k.at());
            };
            k.req(g, at());
            k.ens(g, at());
            k.ens(g, k.eq(k.R(g), rb(k.F(g, 0))));
            std::vector<const Stmt*> b;
            if (holds)
            {
                Var* u {k.local(g, "u", k.i32)};
                b.push_back(k.decl(u, held(0)));
            }
            b.push_back(k.ret(rb(k.pv(g, 0))));
            g->body = k.blkc(std::move(b));
            k.done(g);
            return g;
        };
        // `void setb(R* p) owns(p->b) -> p->b == 7`
        auto setter = [&]
        {
            Function* g {k.fn("setb", k.vd, {{"p", rp}})};
            const auto at = [&]
            {
                return k.b.atom(AtomKind::Owns, pb(g, 0), 0, k.at());
            };
            k.req(g, at());
            k.ens(g, at());
            k.ens(g, k.eq(rb(k.F(g, 0)), N(k, "7")));
            g->body = k.blk({k.store(k.mem(k.pv(g, 0), 1), N(k, "7"))});
            k.done(g);
            return g;
        };
        // a callee whose result is `p`, under the given atom
        auto same = [&](AtomKind kind)
        {
            Function* g {k.fn("same", rp, {{"p", rp}})};
            const auto at = [&]
            {
                return k.b.atom(kind, pb(g, 0), 0, k.at());
            };
            k.req(g, at());
            k.ens(g, at());
            k.ens(g, k.eq(k.R(g), k.F(g, 0)));
            g->body = k.blk({k.ret(k.pv(g, 0))});
            k.done(g);
            return g;
        };
        auto toucher = [&]
        {
            Function* g {k.fn("touch", k.i32, {{"p", rp}})};
            const auto at = [&]
            {
                return k.b.atom(AtomKind::Live, k.F(g, 0), 0, k.at());
            };
            k.req(g, at());
            k.ens(g, at());
            k.ens(g, k.eq(k.R(g), N(k, "0")));
            g->body = k.blk({k.ret(N(k, "0"))});
            k.done(g);
            return g;
        };
        Function* get {shape == 0 ? getter("getbh", true) : shape == 1 || shape == 5 ? getter("getb", false) : nullptr};
        Function* set {shape == 2 || shape == 3 ? setter() : nullptr};
        Function* id {shape == 1 ? same(AtomKind::Reads) : shape == 3 ? same(AtomKind::Owns) : nullptr};
        Function* touch {shape == 4 ? toucher() : nullptr};
        Function* f {k.fn("f", k.vd, {{"p", rp}})};
        const AtomKind own {shape == 2 || shape == 3 ? AtomKind::Owns : shape == 4 ? AtomKind::Live : AtomKind::Reads};
        const auto mine = [&]
        {
            return k.b.atom(own, shape == 4 ? k.F(f, 0) : pb(f, 0), 0, k.at());
        };
        k.req(f, mine());
        k.ens(f, mine());
        Var* u {k.local(f, "u", k.i32)};
        std::vector<const Stmt*> body {k.decl(u, held(0))};
        const char* const four {mode == 1 ? "5" : "4"};
        if (shape == 0 || shape == 5)
        {
            Var* w {k.local(f, "w", k.i32)};
            body.push_back(k.decl(w, N(k, "0")));
            if (shape == 5)
            {
                count3(
                    k, f, "i", {k.cl(k.b.atom(AtomKind::Reads, k.mem(k.pv(f, 0), 1), 0, k.at()))},
                    [&](Var*, std::vector<const Stmt*>& s)
                    {
                        s.push_back(k.asg(w, k.call(get, {k.pv(f, 0)})));
                        expect(k, k.eq(held(1), N(k, four)), mode == 1, s);
                    },
                    body);
            }
            body.push_back(k.asg(w, k.call(get, {k.pv(f, 0)})));
            expect(k, k.eq(k.v(w), rb(k.pv(f, 0))), false, body);
            if (shape == 0)
            {
                expect(k, k.eq(held(1), N(k, four)), mode == 1, body);
            }
        }
        else if (shape == 1)
        {
            Var* r {k.local(f, "r", rp)};
            body.push_back(k.decl(r, k.call(id, {k.pv(f, 0)})));
            Var* w {k.local(f, "w", k.i32)};
            body.push_back(k.decl(w, k.call(get, {k.v(r)})));
            expect(k, k.eq(k.v(w), rb(k.pv(f, 0))), false, body);
            expect(k, k.eq(held(1), N(k, four)), mode == 1, body);
        }
        else if (shape == 4)
        {
            Var* w {k.local(f, "w", k.i32)};
            body.push_back(k.decl(w, k.call(touch, {k.pv(f, 0)})));
            expect(k, k.eq(held(1), N(k, four)), mode == 1, body);
        }
        else
        {
            if (shape == 3)
            {
                Var* r {k.local(f, "r", rp)};
                body.push_back(k.decl(r, k.call(id, {k.pv(f, 0)})));
                body.push_back(k.es(k.call(set, {k.v(r)})));
            }
            else
            {
                body.push_back(k.es(k.call(set, {k.pv(f, 0)})));
            }
            expect(k, k.eq(rb(k.pv(f, 0)), N(k, mode == 1 ? "8" : "7")), mode == 1, body);
            body.push_back(k.store(k.mem(k.pv(f, 0), 1), N(k, "1")));
        }
        if (mode == 2)
        {
            vac(k, body);
        }
        f->body = k.blkc(std::move(body));
        k.done(f);
        Function* main {k.fn("main", k.i32)};
        main->body = k.blk({k.ret(N(k, "0"))});
        k.done(main);
        k.prog.set_entry(main);
    };
    const char* const lends[][2] {
        {"member", "a member of the holder's parameter lent to a callee that holds the block too"},
        {"call", "a pointer from a call lent as `reads`"},
        {"owns", "a member lent as `owns`, then stored by the holder"},
        {"owns_call", "a pointer from a call lent as `owns`"},
        {"live", "a parameter lent as `live`"},
        {"loop", "a loop over a member place of the holder's parameter"}};
    for (int shape {0}; shape < 6; ++shape)
    {
        three(std::string {"cstg_lendp_"} + lends[shape][0], lends[shape][1],
              [=](Kit& k, int mode)
              {
                  lendp(k, shape, mode);
              });
    }
}

} // namespace

// (included by selftest.cpp) S15 session 2, Part G1 (record 0078 item 4): the read-only SCALAR, a `const` scalar or function pointer of static storage whose address is taken.  `rosg1_*` are the
// programs, one per position of its address (a read through it, a call argument, a pointer local's value, the null test), beside twins that fail at their own row; `rosg1rej_*` are
// check_program's refusals (K1 to K12).  Uses `ArrKit` of selftest_cases83.inc.
namespace {

void define_rosg1_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto IP = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    // `const int <name> = <v>;`, a global or a `static` local of `owner`, with its address taken
    auto ros = [](Kit& k, const char* name, const char* v, const Function* owner = nullptr) -> Global*
    {
        Global* g {k.prog.add_global(name, k.i32, k.at(), owner)};
        g->init_kind = GlobalInit::Value;
        g->value = v;
        g->init = k.num(k.i32, v);
        g->read_only = true;
        return g;
    };
    // `const int <name>[4] = {3, 1, 4, 1};`
    auto roa = [](Kit& k, const char* name) -> Global*
    {
        Global* g {k.prog.add_global(name, k.prog.array_of(k.i32, 4U), k.at(), nullptr)};
        for (const char* v : {"3", "1", "4", "1"})
        {
            GlobalLeaf l;
            l.kind = GlobalInit::Value;
            l.value = v;
            l.init = k.num(k.i32, v);
            g->elems.push_back(l);
        }
        g->rest = ArrayRest::Zero;
        g->read_only = true;
        return g;
    };
    auto ga = [](Kit& k, const Global* g)
    {
        return k.b.global_addr(g, k.at());
    };
    auto kv = [=](Kit& k, const Global* g)
    {
        return k.deref(ga(k, g));
    };
    // `int get(const int *p) requires(reads(*p)) ensures(reads(*p) && result == *p);`, trusted
    auto getter = [](Kit& k) -> const Function*
    {
        Function* d {k.fn("get", k.i32, {{"p", k.ptr(k.i32)}})};
        const auto atom = [&]
        {
            return k.b.atom(AtomKind::Reads, k.b.text(k.F(d, 0), "p"), 0, k.at());
        };
        k.req(d, atom());
        k.ens(d, k.land(atom(), k.eq(k.R(d), k.deref(k.b.text(k.F(d, 0), "p")))));
        k.trusted(d);
        k.done(d);
        return d;
    };
    // the end of a `void` body: `check(false)` for the vacuity mode (it must fail: the rows are consistent)
    auto finish = [](Kit& k, Function* f, std::vector<const Stmt*> body, int mode)
    {
        if (mode == 2)
        {
            const Stmt* c {k.chk(k.no())};
            body.push_back(c);
            k.fail("check", c->loc);
        }
        f->body = k.blkc(std::move(body));
        k.done(f);
    };
    const auto check_value = [](Kit& k, const Expr* e, int mode, std::vector<const Stmt*>& body)
    {
        const Stmt* c {k.chk(k.eq(e, k.num(k.i32, mode == 1 ? "6" : "5")))};
        if (mode == 1)
        {
            k.fail("check", c->loc);
        }
        body.push_back(c);
    };
    // mode 0: verifies; 1: a wrong value fails at its `check`; 2: vacuity
    // row 1: a read through the address, in code and in a contract
    const auto read = [=](Kit& k, int mode)
    {
        Global* K {ros(k, "K", "5")};
        Function* f {k.fn("f", k.vd)};
        k.req(f, k.eq(kv(k, K), N(k, "5")));
        k.ens(f, k.eq(kv(k, K), N(k, "5")));
        std::vector<const Stmt*> body;
        check_value(k, kv(k, K), mode, body);
        finish(k, f, std::move(body), mode);
    };
    // row 2: the address as a call argument
    const auto arg = [=](Kit& k, int mode)
    {
        Global* K {ros(k, "K", "5")};
        const Function* get {getter(k)};
        Function* f {k.fn("f", k.vd)};
        Var* r {k.local(f, "r", k.i32)};
        std::vector<const Stmt*> body {k.decl(r, k.call(get, {ga(k, K)}))};
        check_value(k, k.v(r), mode, body);
        check_value(k, kv(k, K), mode == 1 ? 0 : mode, body);
        finish(k, f, std::move(body), mode);
    };
    // row 3: the initial and the assigned value of a pointer local that is no cell
    const auto local = [=](Kit& k, int mode)
    {
        Global* K {ros(k, "K", "5")};
        Function* f {k.fn("f", k.vd)};
        Var* p {k.local(f, "p", IP(k))};
        Var* q {k.local(f, "q", IP(k))};
        std::vector<const Stmt*> body {k.decl(p, ga(k, K)), k.decl(q, k.nul(IP(k))), k.asg(q, ga(k, K))};
        check_value(k, k.deref(k.v(p)), mode, body);
        check_value(k, k.deref(k.v(q)), mode == 1 ? 0 : mode, body);
        finish(k, f, std::move(body), mode);
    };
    // row 4: the null test, both operand orders
    const auto null_test = [=](Kit& k, int mode)
    {
        Global* K {ros(k, "K", "5")};
        Function* f {k.fn("f", k.vd)};
        const Stmt* a {k.chk(mode == 1 ? k.eq(ga(k, K), k.nul(IP(k))) : k.ne(ga(k, K), k.nul(IP(k))))};
        if (mode == 1)
        {
            k.fail("check", a->loc);
        }
        const Stmt* dead {k.iff(k.eq(k.nul(IP(k)), ga(k, K)), k.blk({k.chk(k.no())}))};
        finish(k, f, {a, dead}, mode);
    };
    // a `static const` local: the block is its function's, and a caller holds it through the call
    const auto static_local = [=](Kit& k, int mode)
    {
        Function* h {k.fn("h", k.vd)};
        Global* K {ros(k, "K", "5", h)};
        std::vector<const Stmt*> hb;
        check_value(k, kv(k, K), mode, hb);
        h->body = k.blkc(std::move(hb));
        k.done(h);
        Function* f {k.fn("f", k.vd)};
        finish(k, f, {k.es(k.call(h, {}))}, mode);
    };
    const auto three = [](const std::string& name, const std::string& doc, const std::function<void(Kit&, int)>& build)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               build(k, 0);
           });
        lc(name + "_wrong", "the same with a wrong value: its row fails",
           [=](Kit& k)
           {
               build(k, 1);
           });
        lc(name + "_vacuity", "the same with check(false) after everything: it fails",
           [=](Kit& k)
           {
               build(k, 2);
           });
    };
    three("rosg1_read", "a read-only scalar read through its address, in the contract and in the code", read);
    three("rosg1_arg", "its address as a call argument for a `reads` parameter", arg);
    three("rosg1_local", "its address as a pointer local's initial and assigned value", local);
    three("rosg1_null_test", "the null test of its address, both operand orders", null_test);
    three("rosg1_static_local", "a `static const` scalar with its address taken, held by its function and the caller",
          static_local);
    // `static int (*const fp)(int) = inc;` read through `&fp` and called
    const auto fp = [=](Kit& k, int mode)
    {
        const ArrKit a {arr_kit(k)};
        const GlobalLeaf l {arr_leaf(k, a, a.inc)};
        Global* g {k.prog.add_global("fp", FnSel::ptr(a.t), k.at(), nullptr)};
        g->init_kind = GlobalInit::Value;
        g->value = l.value;
        g->init = l.init;
        g->read_only = true;
        Function* f {k.fn("f", k.vd)};
        Var* r {k.local(f, "r", k.i32)};
        std::vector<const Stmt*> body {k.decl(r, arr_call(k, a, k.deref(ga(k, g)), "fp"))};
        // the type's contract gives `1 <= r` for the argument 1; the call itself asks a value that is no null pointer
        const Stmt* c {k.chk(k.ge_c(k.v(r), k.i32, mode == 1 ? "2" : "1"))};
        if (mode == 1)
        {
            k.fail("check", c->loc);
        }
        body.push_back(c);
        finish(k, f, std::move(body), mode);
        arr_end(k, a);
    };
    three("rosg1_fn_pointer", "a `const` pointer to a function read through its address and called", fp);

    // ================= check_program's refusals =================
    const char* const k1 {
        "a read-only block that is not a bool, an integer or a pointer to a function with a known value"};
    const char* const k2 {"outside a read, a call argument, a pointer local's value or a null test"};
    const char* const k2a {"outside a read, a call argument or a pointer local's value"};
    const char* const k3 {"a write to a read-only block"};
    const char* const k4 {"a permission atom on a read-only block"};
    const char* const k5 {"which owns what it is passed"};
    const char* const k6 {"names a read-only block"};
    const char* const k7 {"under `old`, in a quantifier"};
    // `void f() { <stmts> }` over `const int K = 5;`
    const auto in_f = [=](Kit& k, const std::function<std::vector<const Stmt*>(Kit&, Function*, Global*)>& build)
    {
        Global* K {ros(k, "K", "5")};
        Function* f {k.fn("f", k.vd)};
        f->body = k.blkc(build(k, f, K));
        k.done(f);
    };
    // ---- K1 ----
    rc("rosg1rej_k1_unknown", k1,
       [=](Kit& k)
       {
           Global* g {ros(k, "K", "5")};
           g->init_kind = GlobalInit::Unknown;
       });
    rc("rosg1rej_k1_data_pointer", k1,
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("K", IP(k), k.at(), nullptr)};
           g->init_kind = GlobalInit::Null;
           g->read_only = true;
       });
    rc("rosg1rej_k1_marker", k1,
       [=](Kit& k)
       {
           Global* g {ros(k, "K", "5")};
           g->owning = true;
       });
    rc("rosg1rej_init_null_value", "has no initializer but a value other than 0",
       [=](Kit& k)
       {
           Global* g {ros(k, "K", "5")};
           g->init = nullptr;
       });
    // ---- K2: where the address may stand ----
    rc("rosg1rej_k2_elem", k2,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function*, Global* K) -> std::vector<const Stmt*>
                {
                    return {kk.chk(kk.eq(kk.deref(kk.b.elem_addr(ga(kk, K), N(kk, "0"), kk.at())), N(kk, "5")))};
                });
       });
    rc("rosg1rej_k2_compare_local", k2,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function* f, Global* K) -> std::vector<const Stmt*>
                {
                    Var* p {kk.local(f, "p", IP(kk))};
                    return {kk.decl(p, kk.nul(IP(kk))), kk.chk(kk.eq(ga(kk, K), kk.v(p)))};
                });
       });
    rc("rosg1rej_k2_compare_self", k2,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function*, Global* K) -> std::vector<const Stmt*>
                {
                    return {kk.chk(kk.eq(ga(kk, K), ga(kk, K)))};
                });
       });
    rc("rosg1rej_k2_cond_arm", k2,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function* f, Global* K) -> std::vector<const Stmt*>
                {
                    Var* p {kk.local(f, "p", IP(kk))};
                    return {kk.decl(p, kk.cond(kk.yes(), ga(kk, K), kk.nul(IP(kk))))};
                });
       });
    rc("rosg1rej_k2_stored", k2,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function* f, Global* K) -> std::vector<const Stmt*>
                {
                    Var* q {kk.cell(f, "q", IP(kk))};
                    return {kk.decl(q, kk.nul(IP(kk))), kk.store(kk.addr(q), ga(kk, K))};
                });
       });
    rc("rosg1rej_k2_pointer_cell_local", k2,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function* f, Global* K) -> std::vector<const Stmt*>
                {
                    Var* q {kk.cell(f, "q", IP(kk))};
                    return {kk.decl(q, ga(kk, K))};
                });
       });
    rc("rosg1rej_k2_return", k2,
       [=](Kit& k)
       {
           Global* K {ros(k, "K", "5")};
           Function* f {k.fn("f", IP(k))};
           f->body = k.blk({k.ret(ga(k, K))});
           k.done(f);
       });
    rc("rosg1rej_k2_null_test_in_contract", k2,
       [=](Kit& k)
       {
           Global* K {ros(k, "K", "5")};
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.ne(ga(k, K), k.nul(IP(k))));
           f->body = k.blk({});
           k.done(f);
       });
    rc("rosg1rej_k2_string_root", k2,
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("c", k.i8, k.at(), nullptr)};
           g->value = "0";
           g->init = k.num(k.i8, "0");
           g->read_only = true;
           Function* c {k.fn("c", k.vd, {{"s", k.ptr(k.i8)}})};
           k.req(c, k.b.string_atom(AtomKind::ReadsRange, k.b.text(k.F(c, 0), "s"), k.u64, 0, k.at()));
           c->body = k.blk({});
           k.done(c);
           Function* f {k.fn("f", k.vd)};
           const Expr* root {ga(k, g)};
           f->body = k.blk({k.es(k.b.call(c, {root}, k.at(), {StrArg {0, StrRoot::Array, root}}))});
           k.done(f);
       });
    // an array's null test stays refused
    rc("rosg1rej_k2_array_null_test", k2a,
       [=](Kit& k)
       {
           Global* K {roa(k, "K")};
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.chk(k.ne(k.b.elem_addr(ga(k, K), N(k, "0"), k.at()), k.nul(IP(k))))});
           k.done(f);
       });
    // ---- K3, K4 ----
    rc("rosg1rej_k3_store", k3,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function*, Global* K) -> std::vector<const Stmt*>
                {
                    return {kk.store(ga(kk, K), N(kk, "1"))};
                });
       });
    rc("rosg1rej_k4_owns", k4,
       [=](Kit& k)
       {
           Global* K {ros(k, "K", "5")};
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.b.global_atom(AtomKind::Owns, ga(k, K), 0, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("rosg1rej_k4_reads", k4,
       [=](Kit& k)
       {
           Global* K {ros(k, "K", "5")};
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.b.global_atom(AtomKind::Reads, ga(k, K), 0, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    // ---- K5: an owning parameter, the pointee's or a member's ----
    rc("rosg1rej_k5_owns_param", k5,
       [=](Kit& k)
       {
           Global* K {ros(k, "K", "5")};
           Function* c {k.fn("c", k.vd, {{"p", IP(k)}})};
           k.req(c, k.b.atom(AtomKind::Owns, k.F(c, 0), 0, k.at()));
           k.ens(c, k.b.atom(AtomKind::Owns, k.F(c, 0), 0, k.at()));
           c->body = k.blk({});
           k.done(c);
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.es(k.call(c, {ga(k, K)}))});
           k.done(f);
       });
    rc("rosg1rej_k5_owns_member", k5,
       [=](Kit& k)
       {
           StructType* S {k.strukt("S", {{"x", k.i32}})};
           Global* g {k.prog.add_global("s", k.st(S), k.at(), nullptr)};
           GlobalLeaf l;
           l.value = "1";
           l.init = k.num(k.i32, "1");
           g->leaves.push_back(l);
           g->read_only = true;
           Function* c {k.fn("c", k.vd, {{"p", k.ptr(k.st(S))}})};
           k.req(c, k.b.atom(AtomKind::Owns, k.mem(k.F(c, 0), 0), 0, k.at()));
           k.ens(c, k.b.atom(AtomKind::Owns, k.mem(k.F(c, 0), 0), 0, k.at()));
           c->body = k.blk({});
           k.done(c);
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.es(k.call(c, {ga(k, g)}))});
           k.done(f);
       });
    // ---- K6 to K9 ----
    rc("rosg1rej_k6_pure", k6,
       [=](Kit& k)
       {
           Global* K {ros(k, "K", "5")};
           Function* f {k.fn("pf", k.i32)};
           f->pure = true;
           f->pure_body = kv(k, K);
           k.done(f);
       });
    rc("rosg1rej_k7_old", k7,
       [=](Kit& k)
       {
           Global* K {ros(k, "K", "5")};
           Function* f {k.fn("f", k.vd)};
           k.ens(f, k.eq(k.old(kv(k, K)), N(k, "5")));
           f->body = k.blk({});
           k.done(f);
       });
    rc("rosg1rej_k7_quantifier", k7,
       [=](Kit& k)
       {
           Global* K {ros(k, "K", "5")};
           Function* f {k.fn("f", k.vd)};
           const Expr* i {k.b.bound(0, k.i32.int_type, "i", k.at())};
           const Expr* body {
               k.lor(k.lnot(k.land(k.ge_c(i, k.i32, "0"), k.lt(i, N(k, "4")))), k.gt(k.add(kv(k, K), i), N(k, "0")))};
           k.req(f, k.b.forall(0, k.i32.int_type, body, {}, "forall(q)", "q", k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("rosg1rej_k8_bodyless", "has no body, names a read-only block",
       [=](Kit& k)
       {
           Global* K {ros(k, "K", "5")};
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.eq(kv(k, K), N(k, "5")));
           k.trusted(f);
           k.done(f);
       });
    rc("rosg1rej_k9_main_requires", "the entry function, names a read-only block",
       [=](Kit& k)
       {
           Global* K {ros(k, "K", "5")};
           Function* m {k.fn("main", k.i32)};
           k.req(m, k.eq(kv(k, K), N(k, "5")));
           m->body = k.blk({k.ret(N(k, "0"))});
           k.done(m);
           k.prog.set_entry(m);
       });
    // ---- K12 ----
    rc("rosg1rej_k12_ptr_global_target", "is initialized with the address of the read-only block",
       [=](Kit& k)
       {
           Global* K {ros(k, "K", "5")};
           Function* f {k.fn("f", k.vd)};
           Global* pg {k.prog.add_global("pg", IP(k), k.at(), f)};
           pg->init_kind = GlobalInit::Addr;
           pg->target = K;
           f->body = k.blk({});
           k.done(f);
       });
    // Part G2: the structure's programs (selftest.cpp calls define_cstl_cases and define_rosg1_cases)
    define_rosg2_cases();
    define_cstg_cases();
}

} // namespace
