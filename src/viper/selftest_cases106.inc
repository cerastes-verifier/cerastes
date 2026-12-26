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
    rc("rosg1rej_k1_struct", "is a structure: a read-only structure is not accepted yet",
       [=](Kit& k)
       {
           StructType* S {k.strukt("S", {{"x", k.i32}})};
           Global* g {k.prog.add_global("s", k.st(S), k.at(), nullptr)};
           GlobalLeaf l;
           l.value = "1";
           l.init = k.num(k.i32, "1");
           g->leaves.push_back(l);
           g->read_only = true;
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
           Global* pg {k.prog.add_global("pg", IP(k), k.at(), nullptr)};
           pg->init_kind = GlobalInit::Addr;
           pg->target = K;
       });
}

} // namespace
