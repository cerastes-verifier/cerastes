// (included by selftest.cpp) S15 session 4, record 0078 item 12 (Part S): `cerastes_string(r)` on a result that points into a string argument.  Cases `str_result_*`: the accepted shapes (each
// verifies), the row of each rule and the twin that notices its loss, the tied call's rows and its vacuity twin; `str_result_rej_*`: the rules of `check_program` (`result_string_rules`).
namespace {

// The spellings of one `ensures` of `const char *find(const char *s)`
enum class StrResult
{
    Guarded,    // `string(s) && (r == NULL || (s <= r && r <= s + strlen(s) && string(r) && strlen(r) <= strlen(s)))`
    Plain,      // no guard, the spellings `r >= s`, `s + strlen(s) > r`
    Zero,       // the guarded chain with `strlen(r) == 0` in place of the last conjunct
    NoOrder,    // the guarded chain without the two orderings
    Behind,     // the orderings behind the atom
    OtherGuard, // `r != NULL` in front of the chain's `||` (no null test)
    TwoStrings, // the result ordered into two parameters' strings
    NoPartner,  // the `ensures` without the atom on `s`
    RestAsBool, // `cerastes_strlen(r)` under `!`
    RestBefore, // `cerastes_strlen(r)` before the atom
    Twice,      // the atom twice
    Pure,       // in a `pure` function
    InRequires  // in a `requires`
};

struct StrResultKit
{
    static Type chars(Kit& k)
    {
        return k.ptr(k.i8);
    }
    static const Expr* param(Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    }
    static const Expr* result(Kit& k, Function* f)
    {
        return k.b.text(k.R(f), "r");
    }
    static const Expr* len(Kit& k, Function* f, int i)
    {
        return k.b.str_len(param(k, f, i), k.u64, k.at());
    }
    static const Expr* atom(Kit& k, Function* f, int i, int amount)
    {
        return k.b.string_atom(AtomKind::ReadsRange, param(k, f, i), k.u64, amount, k.at());
    }

    // `const char *find(const char *s)`, declared elsewhere, its `ensures` in the spelling `mode`
    static Function* find(Kit& k, StrResult mode)
    {
        const Type cp {chars(k)};
        std::vector<Kit::P> ps {{"s", cp}};
        if (mode == StrResult::TwoStrings)
        {
            ps.push_back({"t", cp});
        }
        Function* f {k.fn("find", cp, ps)};
        auto at_end = [&](int i)
        {
            return k.b.elem_addr(param(k, f, i), len(k, f, i), k.at(), ElemForm::Add);
        };
        const bool two {mode == StrResult::TwoStrings};
        k.req(f, two ? k.land(atom(k, f, 0, 0), atom(k, f, 1, 1)) : atom(k, f, 0, 0));
        const Expr* sr {k.le(param(k, f, 0), result(k, f))};
        const Expr* re {k.le(result(k, f), at_end(0))};
        if (mode == StrResult::Plain)
        {
            sr = k.ge(result(k, f), param(k, f, 0));
            re = k.gt(at_end(0), result(k, f));
        }
        const Expr* res {k.b.str_result(result(k, f), param(k, f, 0), k.at())};
        const Expr* rest {k.b.str_rest(result(k, f), param(k, f, 0), k.u64, k.at())};
        const Expr* fact {mode == StrResult::Zero ? k.eq(rest, k.num(k.u64, "0")) : k.le(rest, len(k, f, 0))};
        const Expr* chain {k.land(k.land(sr, re), k.land(res, fact))};
        if (mode == StrResult::NoOrder)
        {
            chain = k.land(res, fact);
        }
        if (mode == StrResult::Behind)
        {
            chain = k.land(res, k.land(sr, re));
        }
        if (mode == StrResult::RestAsBool)
        {
            chain = k.land(k.land(sr, re),
                           k.land(res, k.lnot(k.tb(k.b.str_rest(result(k, f), param(k, f, 0), k.u64, k.at())))));
        }
        if (mode == StrResult::RestBefore)
        {
            chain = k.land(k.land(sr, re), k.land(fact, res));
        }
        if (mode == StrResult::Twice)
        {
            chain = k.land(chain, k.b.str_result(result(k, f), param(k, f, 0), k.at()));
        }
        if (two)
        {
            chain = k.land(
                k.land(k.land(sr, re), k.land(k.le(param(k, f, 1), result(k, f)), k.le(result(k, f), at_end(1)))), res);
        }
        const Expr* guard {mode == StrResult::OtherGuard ? k.ne(result(k, f), k.nul(cp))
                                                         : k.eq(result(k, f), k.nul(cp))};
        const Expr* body {mode == StrResult::Plain ? chain : k.lor(guard, chain)};
        if (mode == StrResult::InRequires)
        {
            k.req(f, k.b.str_result(result(k, f), param(k, f, 0), k.at()));
            k.done(f);
            return f;
        }
        if (mode != StrResult::NoPartner)
        {
            k.ens(f, two ? k.land(k.land(atom(k, f, 0, 0), atom(k, f, 1, 1)), body) : k.land(atom(k, f, 0, 0), body));
        }
        else
        {
            k.ens(f, body);
        }
        if (mode == StrResult::Pure)
        {
            f->pure = true;
            f->pure_body = k.nul(cp);
        }
        else
        {
            k.trusted(f);
        }
        k.done(f);
        return f;
    }

    // `const char *self(const char *s)`, with a body `return s;`: `s <= r && r <= s + strlen(s) && string(r) && strlen(r) + <add> == strlen(s)`
    static void self(Kit& k, const char* add, SrcLoc* at)
    {
        const Type cp {chars(k)};
        Function* f {k.fn("self", cp, {{"s", cp}})};
        k.req(f, atom(k, f, 0, 0));
        const Expr* end {k.b.elem_addr(param(k, f, 0), len(k, f, 0), k.at(), ElemForm::Add)};
        const Expr* rest {k.b.str_rest(result(k, f), param(k, f, 0), k.u64, k.at())};
        k.ens(f, k.land(atom(k, f, 0, 0), k.land(k.land(k.le(param(k, f, 0), result(k, f)), k.le(result(k, f), end)),
                                                 k.land(k.b.str_result(result(k, f), param(k, f, 0), k.at()),
                                                        k.eq(k.add(rest, k.num(k.u64, add)), len(k, f, 0))))));
        const Stmt* ret {k.ret(k.pv(f, 0))};
        *at = ret->loc;
        f->body = k.blk({ret});
        k.done(f);
    }

    // `void use(const char *s) requires string(s) ensures string(s) { const char *r = find(s); if (r != NULL) { check(*r == 0); } }` with `find` in the spelling `mode`
    static void use(Kit& k, StrResult mode, SrcLoc* at)
    {
        const Type cp {chars(k)};
        Function* g {find(k, mode)};
        Function* f {k.fn("use", k.vd, {{"s", cp}})};
        k.req(f, atom(k, f, 0, 0));
        k.ens(f, atom(k, f, 0, 0));
        const Var* r {k.local(f, "r", cp)};
        const Expr* c {k.b.call(g, {k.pv(f, 0)}, k.at(), {StrArg {0, StrRoot::OwnParam, param(k, f, 0)}})};
        const Stmt* chk {k.chk(k.eq(k.deref(k.pn(r)), k.num(k.i8, "0")))};
        *at = chk->loc;
        f->body = k.blk({k.decl(r, c), k.iff(k.ne(k.pn(r), k.nul(cp)), k.blk({chk}))});
        k.done(f);
    }

    // `size_t len(const char *p) requires string(p) ensures r == strlen(p) && string(p)`, declared elsewhere, then
    // `void use(const char *s) requires string(s) { r = find(s); if (r != NULL) { n = len(r); check(n == <value>); } }`: the tie (`r`'s root is `s`'s) with `find` ensuring `strlen(r) == 0`;
    // `vacuous`: a `check(false)` after the tied call
    static void tied(Kit& k, const char* value, bool vacuous, SrcLoc* at)
    {
        const Type cp {chars(k)};
        Function* l {k.fn("len", k.u64, {{"p", cp}})};
        k.req(l, atom(k, l, 0, 0));
        k.ens(l, k.land(atom(k, l, 0, 0), k.eq(k.R(l), len(k, l, 0))));
        k.trusted(l);
        k.done(l);
        Function* g {find(k, StrResult::Zero)};
        Function* f {k.fn("use", k.vd, {{"s", cp}})};
        k.req(f, atom(k, f, 0, 0));
        k.ens(f, atom(k, f, 0, 0));
        const Var* r {k.local(f, "r", cp)};
        const Var* n {k.local(f, "n", k.u64)};
        const Expr* c {k.b.call(g, {k.pv(f, 0)}, k.at(), {StrArg {0, StrRoot::OwnParam, param(k, f, 0)}})};
        const Expr* tied_call {k.b.call(l, {k.pn(r)}, k.at(), {StrArg {0, StrRoot::OwnParam, param(k, f, 0)}})};
        const Stmt* last {vacuous ? k.chk(k.no()) : k.chk(k.eq(k.v(n), k.num(k.u64, value)))};
        *at = last->loc;
        f->body = k.blk({k.decl(r, c), k.iff(k.ne(k.pn(r), k.nul(cp)), k.blk({k.decl(n, tied_call), last}))});
        k.done(f);
    }
};

void define_s15s4_str_cases()
{
    lc("str_result_guarded", "record 0078 item 12: `cerastes_string(r)` under `r == NULL ||`: a claim of nothing",
       [](Kit& k)
       {
           StrResultKit::find(k, StrResult::Guarded);
       });
    lc("str_result_plain_spellings", "item 12: no guard, the orderings as `r >= s` and `s + strlen(s) > r`",
       [](Kit& k)
       {
           StrResultKit::find(k, StrResult::Plain);
       });
    lc("str_result_body", "item 12: a body returns the string itself: `strlen(r)` is `strlen(s)`",
       [](Kit& k)
       {
           SrcLoc at;
           StrResultKit::self(k, "0", &at);
           pb_has(k, "(sl_s__0 - (offset_of(res) - offset_of(p_s__0)))", 1U, 100U);
       });
    lc("str_result_body_wrong_length", "the twin: `strlen(r) + 1 == strlen(s)` of the string itself",
       [](Kit& k)
       {
           SrcLoc at;
           StrResultKit::self(k, "1", &at);
           k.fail("postcondition", at);
       });
    lc("str_result_use", "item 12: at a call, `strlen(r) == 0` places the result on the terminator",
       [](Kit& k)
       {
           SrcLoc at;
           StrResultKit::use(k, StrResult::Zero, &at);
       });
    lc("str_result_use_no_zero", "the twin: `strlen(r) <= strlen(s)` does not place the result on the terminator",
       [](Kit& k)
       {
           SrcLoc at;
           StrResultKit::use(k, StrResult::Guarded, &at);
           k.fail("check", at);
       });
    lc("str_result_tied", "item 12: the result as a string argument of the caller, its root `s`'s",
       [](Kit& k)
       {
           SrcLoc at;
           StrResultKit::tied(k, "0", false, &at);
           pb_has(k, "t__6 := v_r__1", 1U, 1U);
       });
    lc("str_result_tied_wrong", "the twin: the length of a result on the terminator is not 1",
       [](Kit& k)
       {
           SrcLoc at;
           StrResultKit::tied(k, "1", false, &at);
           k.fail("check", at);
       });
    lc("str_result_tied_vacuity", "`check(false)` after the tied call fails: the call assumes nothing false",
       [](Kit& k)
       {
           SrcLoc at;
           StrResultKit::tied(k, "0", true, &at);
           k.fail("check", at);
       });

    auto reject = [](const char* name, const char* must, StrResult mode)
    {
        rc(name, must,
           [mode](Kit& k)
           {
               StrResultKit::find(k, mode);
           });
    };
    reject("str_result_rej_no_order", "without `s <= r`", StrResult::NoOrder);
    reject("str_result_rej_order_behind", "without `s <= r`", StrResult::Behind);
    reject("str_result_rej_other_guard", "outside the positions", StrResult::OtherGuard);
    reject("str_result_rej_two_strings", "ordered into two strings", StrResult::TwoStrings);
    reject("str_result_rej_no_partner", "does not stand in the `requires`", StrResult::NoPartner);
    reject("str_result_rej_rest_as_bool", "outside the positions", StrResult::RestAsBool);
    reject("str_result_rej_rest_before", "outside the positions", StrResult::RestBefore);
    reject("str_result_rej_twice", "a second result's string", StrResult::Twice);
    reject("str_result_rej_pure", "in a `pure` function", StrResult::Pure);
    reject("str_result_rej_in_requires", "outside the positions", StrResult::InRequires);
    // a node no contract holds: in a `check` of a body
    rc("str_result_rej_in_check", "outside a contract",
       [](Kit& k)
       {
           const Type cp {StrResultKit::chars(k)};
           Function* f {k.fn("f", cp, {{"s", cp}})};
           f->body = k.blk({k.chk(k.b.str_result(k.R(f), k.F(f, 0), k.at())), k.ret(k.nul(cp))});
           k.done(f);
       });
}

// ---- Part P, record 0078 item 11: the address of a read-only block as a pointer global's initial value, the designation `gp == K`, and the lends through `gp`.  `const_ptr_init_*`: `program_start`'s
// value row, the holders, the designation and the lend rows, each with the twin that notices its loss; `const_ptr_init_rej_*`: `check_program`'s rules.  (`const int A[3] = {1, 2, 3};` and
// `const int *gp = A;` unless a case says otherwise; `int x = 9;` is the mutable object a case assigns to `gp`)
struct ConstPtrKit
{
    Kit& k;
    Global* A {nullptr};
    Global* K {nullptr};
    Global* gp {nullptr};
    Global* x {nullptr};

    explicit ConstPtrKit(Kit& kit) : k {kit} {}

    Global* scalar(const char* name)
    {
        Global* g {k.prog.add_global(name, k.i32, k.at(), nullptr)};
        g->init_kind = GlobalInit::Value;
        g->value = "5";
        g->init = k.num(k.i32, "5");
        g->read_only = true;
        return g;
    }
    Global* array(const char* name)
    {
        Global* g {k.prog.add_global(name, k.prog.array_of(k.i32, 3U), k.at(), nullptr)};
        for (const char* v : {"1", "2", "3"})
        {
            GlobalLeaf l;
            l.kind = GlobalInit::Value;
            l.value = v;
            l.init = k.num(k.i32, v);
            g->elems.push_back(l);
        }
        g->read_only = true;
        return g;
    }
    Global* pointer_to(const char* name, const Global* t, Type pointee, const Function* owner = nullptr)
    {
        Global* g {k.prog.add_global(name, k.ptr(pointee), k.at(), owner)};
        g->init_kind = GlobalInit::Addr;
        g->target = t;
        return g;
    }
    Global* pointer_to(const char* name, const Global* t)
    {
        return pointer_to(name, t, k.i32);
    }
    // `const int A[3] = {1, 2, 3}; const int *gp = A; int x = 9;`
    void table()
    {
        A = array("A");
        gp = pointer_to("gp", A);
        x = k.prog.add_global("x", k.i32, k.at(), nullptr);
        x->init_kind = GlobalInit::Value;
        x->value = "9";
        x->init = k.num(k.i32, "9");
    }
    const Expr* ga(const Global* g)
    {
        return k.b.global_addr(g, k.at());
    }
    const Expr* pointer(const Global* g)
    {
        return k.deref(ga(g));
    }
    const Expr* first(const Global* g, const char* i = "0")
    {
        return k.b.elem_addr(ga(g), k.num(k.i32, i), k.at());
    }
    const Expr* at_gp(const char* i)
    {
        return k.b.elem_addr(pointer(gp), k.num(k.i32, i), k.at());
    }
    const Stmt* move_gp()
    {
        return k.store(ga(gp), ga(x));
    }
    Function* main_fn()
    {
        Function* m {k.fn("main", k.i32)};
        k.prog.set_entry(m);
        return m;
    }
    void finish_main(Function* m, std::vector<const Stmt*> body)
    {
        body.push_back(k.ret(k.num(k.i32, "0")));
        m->body = k.blk(body);
        k.done(m);
    }
    const Expr* reads_gp(const Global* g, int amount)
    {
        return k.b.global_atom(AtomKind::Reads, ga(g), amount, k.at());
    }
    // `void f() requires(reads(gp) && gp == <address>) ensures(reads(gp)) { <body> }`
    Function* holder(const std::string& name, const Expr* address, std::vector<const Stmt*> body)
    {
        Function* f {k.fn(name, k.vd)};
        k.req(f, reads_gp(gp, 0));
        k.req(f, k.eq(pointer(gp), address));
        k.ens(f, reads_gp(gp, 0));
        f->body = k.blk(std::move(body));
        k.done(f);
        return f;
    }
    // `int rd(const int *p) requires(reads(*p)) ensures(reads(*p) && result == 0)`: it names `A` when `holds` (so it holds `A`'s group)
    Function* reader(const std::string& name, bool holds)
    {
        Function* d {k.fn(name, k.i32, {{"p", k.ptr(k.i32)}})};
        k.req(d, k.b.atom(AtomKind::Reads, k.b.text(k.F(d, 0), "p"), 0, k.at()));
        k.ens(d, k.b.atom(AtomKind::Reads, k.b.text(k.F(d, 0), "p"), 0, k.at()));
        std::vector<const Stmt*> body;
        if (holds)
        {
            body.push_back(k.chk(k.eq(k.deref(first(A)), k.num(k.i32, "1"))));
        }
        body.push_back(k.ret(k.num(k.i32, "0")));
        d->body = k.blk(body);
        k.done(d);
        return d;
    }
    // `int rr(const int *p, int n) requires(n >= 0 && reads_range(p, n)) ensures(reads_range(p, n))`, holding `A`
    Function* range_reader(const std::string& name)
    {
        Function* d {k.fn(name, k.i32, {{"p", k.ptr(k.i32)}, {"n", k.i32}})};
        k.req(d, k.ge(k.F(d, 1), k.num(k.i32, "0")));
        k.req(d, k.b.range_atom(AtomKind::ReadsRange, k.b.text(k.F(d, 0), "p"), k.F(d, 1), 0, k.at()));
        k.ens(d, k.b.range_atom(AtomKind::ReadsRange, k.b.text(k.F(d, 0), "p"), k.F(d, 1), 0, k.at()));
        d->body = k.blk({k.chk(k.eq(k.deref(first(A)), k.num(k.i32, "1"))), k.ret(k.num(k.i32, "0"))});
        k.done(d);
        return d;
    }
    // `int h() requires(reads(gp) && reads(*gp)) ensures(reads(gp) && reads(*gp))`: the callee's own place, `h` holds `A`
    Function* star(const std::string& name)
    {
        Function* d {k.fn(name, k.i32)};
        k.req(d, reads_gp(gp, 0));
        k.req(d, k.b.atom(AtomKind::Reads, pointer(gp), 1, k.at()));
        k.ens(d, reads_gp(gp, 0));
        k.ens(d, k.b.atom(AtomKind::Reads, pointer(gp), 1, k.at()));
        d->body = k.blk({k.ret(k.deref(pointer(gp)))});
        k.done(d);
        return d;
    }
};

void define_s15s4_ptr_cases()
{
    // ---- program_start's value row, and the share ----
    // mode 0: `check(*gp == 1 && gp[1] == 2)`; 1: a wrong value; 2: vacuity; 3: a store through `gp` (the share is below `write`)
    const auto main_reads = [](Kit& k, int mode)
    {
        ConstPtrKit t {k};
        t.table();
        Function* m {t.main_fn()};
        const Stmt* s {mode == 3   ? k.store(t.pointer(t.gp), k.num(k.i32, "1"))
                       : mode == 2 ? k.chk(k.no())
                                   : k.chk(k.land(k.eq(k.deref(t.pointer(t.gp)), k.num(k.i32, mode == 1 ? "2" : "1")),
                                                  k.eq(k.deref(t.at_gp("1")), k.num(k.i32, "2"))))};
        t.finish_main(m, {s});
        if (mode == 1)
        {
            k.fail("check", s->loc);
        }
        if (mode == 2)
        {
            k.fail("check", s->loc);
        }
        if (mode == 3)
        {
            k.fail("permission", s->loc);
        }
        pb_has(k, "loc(GB_gp__1(), 0).v_ptr_int == loc(GB_A__0(), 0)", 1U, 1U);
    };
    lc("const_ptr_init_main", "record 0078 item 11: `program_start` states `gp == A`, so `main` reads through `gp`",
       [=](Kit& k)
       {
           main_reads(k, 0);
       });
    lc("const_ptr_init_main_wrong", "the twin: a wrong element",
       [=](Kit& k)
       {
           main_reads(k, 1);
       });
    lc("const_ptr_init_main_vacuity", "`check(false)` at the end of a `main` with a `gp` fails",
       [=](Kit& k)
       {
           main_reads(k, 2);
       });
    lc("const_ptr_init_store", "the share twin: `*(int *)gp = 1` has no `write`",
       [=](Kit& k)
       {
           main_reads(k, 3);
       });

    // ---- the designation `gp == A` and the holders ----
    // mode 0: verifies; 1: `gp` moved before the call (the precondition fails); 2: vacuity in the holder
    const auto designation = [](Kit& k, int mode)
    {
        ConstPtrKit t {k};
        t.table();
        const Stmt* chk {mode == 2 ? k.chk(k.no()) : k.chk(k.eq(k.deref(t.at_gp("1")), k.num(k.i32, "2")))};
        Function* f {t.holder("f", t.first(t.A), {chk})};
        Function* m {t.main_fn()};
        const Expr* c {k.call(f, {})};
        std::vector<const Stmt*> body;
        if (mode == 1)
        {
            body.push_back(t.move_gp());
        }
        body.push_back(k.es(c));
        t.finish_main(m, body);
        if (mode == 1)
        {
            k.fail("precondition", c->loc);
        }
        if (mode == 2)
        {
            k.fail("check", chk->loc);
        }
    };
    lc("const_ptr_init_designation", "`requires(gp == A)` in a holder: its group and its element",
       [=](Kit& k)
       {
           designation(k, 0);
       });
    lc("const_ptr_init_designation_moved", "the twin: `gp` assigned before the call fails the designation",
       [=](Kit& k)
       {
           designation(k, 1);
       });
    lc("const_ptr_init_designation_vacuity", "`check(false)` in the holder fails",
       [=](Kit& k)
       {
           designation(k, 2);
       });

    // ---- one group per block: a function naming both `A` and `gp`, and two `gp` of one block ----
    const auto one_group = [](Kit& k, int two)
    {
        ConstPtrKit t {k};
        t.table();
        Global* gq {two != 0 ? t.pointer_to("gq", t.A) : nullptr};
        Function* f {k.fn("f", k.vd)};
        k.req(f, t.reads_gp(t.gp, 0));
        k.req(f, k.eq(t.pointer(t.gp), t.first(t.A)));
        if (two != 0)
        {
            k.req(f, t.reads_gp(gq, 1));
            k.req(f, k.eq(t.pointer(gq), t.first(t.A)));
        }
        std::vector<const Stmt*> body;
        if (two == 0)
        {
            body.push_back(k.chk(k.eq(k.deref(t.first(t.A)), k.num(k.i32, "1"))));
        }
        const Stmt* s {k.store(t.pointer(t.gp), k.num(k.i32, "1"))};
        body.push_back(s);
        f->body = k.blk(body);
        k.done(f);
        Function* m {t.main_fn()};
        t.finish_main(m, {k.es(k.call(f, {}))});
        k.fail("permission", s->loc);
    };
    lc("const_ptr_init_one_group_name_and_pointer",
       "a function that names `A` and `gp` holds one group: a store through `gp` fails",
       [=](Kit& k)
       {
           one_group(k, 0);
       });
    lc("const_ptr_init_one_group_two_pointers", "two `gp` of one block hold one group: a store through one fails",
       [=](Kit& k)
       {
           one_group(k, 1);
       });

    // ---- a scalar block ----
    const auto scalar = [](Kit& k, const char* v)
    {
        ConstPtrKit t {k};
        t.K = t.scalar("K");
        t.gp = t.pointer_to("gp", t.K);
        const Stmt* chk {k.chk(k.eq(k.deref(t.pointer(t.gp)), k.num(k.i32, v)))};
        Function* f {t.holder("f", t.ga(t.K), {chk})};
        Function* m {t.main_fn()};
        t.finish_main(m, {k.es(k.call(f, {}))});
        if (std::string(v) != "5")
        {
            k.fail("check", chk->loc);
        }
    };
    lc("const_ptr_init_scalar", "`const int K = 5; const int *gp = &K;`, `requires(gp == &K)`",
       [=](Kit& k)
       {
           scalar(k, "5");
       });
    lc("const_ptr_init_scalar_wrong", "the twin: a wrong value of `K`",
       [=](Kit& k)
       {
           scalar(k, "6");
       });

    // ---- a lend through `gp`: the callee's own place `*gp` and the argument; a callee that holds `A`, one that does not ----
    // `moved`: `gp = &x` before the call.  A call into a block the callee holds is `permission`
    const auto own_place = [](Kit& k, bool moved)
    {
        ConstPtrKit t {k};
        t.table();
        Function* h {t.star("h")};
        Function* m {t.main_fn()};
        const Expr* c {k.call(h, {})};
        std::vector<const Stmt*> body;
        if (moved)
        {
            body.push_back(t.move_gp());
        }
        body.push_back(k.es(c));
        t.finish_main(m, body);
        // the row of the lent cell's own amount, `none < amount`, is the 8th of the 12 rows of that message
        if (!moved)
        {
            k.fail_only("permission", c->loc, 12U, 7U, "needs to read `*gp`");
        }
    };
    lc("const_ptr_init_lend_own_place", "a callee that holds `A` and reads `*gp`, `gp` at `A`: nothing to lend",
       [=](Kit& k)
       {
           own_place(k, false);
       });
    lc("const_ptr_init_lend_own_place_moved", "the twin: `gp` moved off `A`, the lend is the whole cell",
       [=](Kit& k)
       {
           own_place(k, true);
       });
    // `what`: 0 an argument for a callee that holds `A`; 1 the same with `gp` moved; 2 a callee that holds no block (`gp` at `A`)
    const auto argument = [](Kit& k, int what)
    {
        ConstPtrKit t {k};
        t.table();
        Function* d {t.reader("rd", what != 2)};
        Function* m {t.main_fn()};
        const Expr* c {k.call(d, {t.pointer(t.gp)})};
        std::vector<const Stmt*> body;
        if (what == 1)
        {
            body.push_back(t.move_gp());
        }
        body.push_back(k.es(c));
        t.finish_main(m, body);
        // the same row for the argument
        if (what == 0)
        {
            k.fail_only("permission", c->loc, 12U, 7U, "needs to read `*gp`");
        }
    };
    lc("const_ptr_init_lend_argument", "`rd(gp)` to a callee that holds `A`: `permission`",
       [=](Kit& k)
       {
           argument(k, 0);
       });
    lc("const_ptr_init_lend_argument_moved", "the twin: the same with `gp` at a mutable object",
       [=](Kit& k)
       {
           argument(k, 1);
       });
    lc("const_ptr_init_lend_argument_no_holder", "to a callee that holds no block it is a lend of the held share",
       [=](Kit& k)
       {
           argument(k, 2);
       });
    // `what`: 0 a range of 3 cells; 1 the same with `gp` moved to a mutable array; 2 an empty range
    const auto range = [](Kit& k, int what)
    {
        ConstPtrKit t {k};
        t.table();
        Global* M {k.prog.add_global("M", k.prog.array_of(k.i32, 3U), k.at(), nullptr)};
        for (const char* v : {"4", "5", "6"})
        {
            GlobalLeaf l;
            l.kind = GlobalInit::Value;
            l.value = v;
            l.init = k.num(k.i32, v);
            M->elems.push_back(l);
        }
        M->init_kind = GlobalInit::Value;
        Function* d {t.range_reader("rr")};
        Function* m {t.main_fn()};
        const Expr* c {k.call(d, {t.pointer(t.gp), k.num(k.i32, what == 2 ? "0" : "3")})};
        std::vector<const Stmt*> body;
        if (what == 1)
        {
            body.push_back(k.store(t.ga(t.gp), t.first(M)));
        }
        body.push_back(k.es(c));
        t.finish_main(m, body);
        // a range of cells: the mapped row of the lend; an empty range: `none < amount` of the liveness cell it still lends, the 4th of the 9 rows of that message
        if (what == 0)
        {
            k.fail("permission", c->loc, 1U, "",
                   "lends `gp`'s object to `rr`, which also holds the `const` object `A`");
        }
        if (what == 2)
        {
            k.fail_only("permission", c->loc, 9U, 3U, "needs to read the range");
        }
    };
    lc("const_ptr_init_lend_range", "a range lent through `gp` to a callee that holds `A`: `permission`",
       [=](Kit& k)
       {
           range(k, 0);
       });
    lc("const_ptr_init_lend_range_moved", "the twin: `gp` at a mutable array",
       [=](Kit& k)
       {
           range(k, 1);
       });
    lc("const_ptr_init_lend_range_empty",
       "an empty range lends the liveness cell alone: `permission`, not Silicon's check",
       [=](Kit& k)
       {
           range(k, 2);
       });

    // ---- the designation reversed, and with `!=` ----
    // `what`: 0 `requires(A == gp)`; 1 `requires(gp != A)` after `gp = &x`; 2 `requires(gp != A)` with `gp` still at `A`
    const auto reversed = [](Kit& k, int what)
    {
        ConstPtrKit t {k};
        t.table();
        Function* f {k.fn("f", k.vd)};
        k.req(f, t.reads_gp(t.gp, 0));
        k.req(f, what == 0 ? k.eq(t.first(t.A), t.pointer(t.gp)) : k.ne(t.pointer(t.gp), t.first(t.A)));
        k.ens(f, t.reads_gp(t.gp, 0));
        f->body = k.blk({});
        k.done(f);
        Function* m {t.main_fn()};
        const Expr* c {k.call(f, {})};
        std::vector<const Stmt*> body;
        if (what == 1)
        {
            body.push_back(t.move_gp());
        }
        body.push_back(k.es(c));
        t.finish_main(m, body);
        if (what == 2)
        {
            k.fail("precondition", c->loc);
        }
    };
    lc("const_ptr_init_designation_reversed", "`requires(A == gp)`: the block's name on the left",
       [=](Kit& k)
       {
           reversed(k, 0);
       });
    lc("const_ptr_init_designation_ne", "`requires(gp != A)` after `gp` is assigned",
       [=](Kit& k)
       {
           reversed(k, 1);
       });
    lc("const_ptr_init_designation_ne_wrong", "the twin: `gp != A` while `gp` is at `A`",
       [=](Kit& k)
       {
           reversed(k, 2);
       });

    // ---- a member lend through `gp`: `const struct T W = {3, 4};`, `const struct T *gp = &W;`, and `h()` reads `gp->x` and holds `W` ----
    const auto member = [](Kit& k, bool moved)
    {
        ConstPtrKit t {k};
        StructType* T {k.strukt("T", {{"x", k.i32}, {"y", k.i32}})};
        const auto object = [&](const char* name, bool read_only)
        {
            Global* g {k.prog.add_global(name, k.st(T), k.at(), nullptr)};
            for (const char* v : {"3", "4"})
            {
                GlobalLeaf l;
                l.kind = GlobalInit::Value;
                l.value = v;
                l.init = k.num(k.i32, v);
                g->leaves.push_back(l);
            }
            g->init_kind = GlobalInit::Value;
            g->read_only = read_only;
            return g;
        };
        Global* W {object("W", true)};
        Global* other {object("other", false)};
        t.gp = t.pointer_to("gp", W, k.st(T));
        const auto reads_x = [&](int amount)
        {
            return k.b.atom(AtomKind::Reads, k.mem(t.pointer(t.gp), 0), amount, k.at());
        };
        Function* h {k.fn("h", k.i32)};
        k.req(h, t.reads_gp(t.gp, 0));
        k.req(h, reads_x(1));
        k.ens(h, t.reads_gp(t.gp, 0));
        k.ens(h, reads_x(1));
        h->body = k.blk({k.ret(k.leaf(t.pointer(t.gp), 0))});
        k.done(h);
        Function* m {t.main_fn()};
        const Expr* c {k.call(h, {})};
        std::vector<const Stmt*> body;
        if (moved)
        {
            body.push_back(k.store(t.ga(t.gp), t.ga(other)));
        }
        body.push_back(k.es(c));
        t.finish_main(m, body);
        return c;
    };
    lc("const_ptr_init_lend_member", "a member lend through `gp` to a callee that holds the object: `permission`",
       [=](Kit& k)
       {
           const Expr* c {member(k, false)};
           k.fail_only("permission", c->loc, 12U, 7U, "needs to read `gp->x`");
       });
    lc("const_ptr_init_lend_member_moved", "the twin: `gp` at a mutable structure",
       [=](Kit& k)
       {
           member(k, true);
       });

    // ---- check_program's rules ----
    auto holder_rej = [](Kit& k, int what)
    {
        ConstPtrKit t {k};
        t.table();
        t.K = t.scalar("K");
        const Global* J {what == 0 || what == 4 ? t.scalar("J") : nullptr};
        Global* gp {what == 2 ? k.prog.add_global("gu", k.ptr(k.i32), k.at(), nullptr)
                              : t.pointer_to("gs", what == 0 ? t.K : t.A)};
        if (what == 2)
        {
            gp->init_kind = GlobalInit::Unknown;
        }
        const Expr* address {what == 0   ? t.ga(J)
                             : what == 1 ? t.first(t.A, "1")
                             : what == 2 ? t.ga(t.K)
                                         : k.b.elem_addr(t.ga(t.A), k.num(k.i32, "0"), k.at(), ElemForm::Add)};
        Function* f {k.fn("f", k.vd)};
        k.req(f, t.reads_gp(gp, 0));
        k.req(f, k.eq(t.pointer(gp), address));
        k.ens(f, t.reads_gp(gp, 0));
        f->body = k.blk({});
        k.done(f);
    };
    rc("const_ptr_init_rej_other_block", "read-only block",
       [=](Kit& k)
       {
           holder_rej(k, 0);
       });
    rc("const_ptr_init_rej_element_one", "over a base that is not a pointer parameter",
       [=](Kit& k)
       {
           holder_rej(k, 1);
       });
    rc("const_ptr_init_rej_unknown_designation", "read-only block",
       [=](Kit& k)
       {
           holder_rej(k, 2);
       });
    rc("const_ptr_init_rej_element_after_add", "read-only block",
       [=](Kit& k)
       {
           holder_rej(k, 3);
       });
    rc("const_ptr_init_rej_static_local_pointer", "is initialized with the address of the read-only block",
       [](Kit& k)
       {
           ConstPtrKit t {k};
           t.K = t.scalar("K");
           Function* f {k.fn("f", k.vd)};
           t.pointer_to("p", t.K, k.i32, f);
           f->body = k.blk({});
           k.done(f);
       });
    rc("const_ptr_init_rej_leaf_of_array", "is initialized with the address of the read-only block",
       [](Kit& k)
       {
           ConstPtrKit t {k};
           t.K = t.scalar("K");
           Global* tab {k.prog.add_global("tab", k.prog.array_of(k.ptr(k.i32), 1U), k.at(), nullptr)};
           GlobalLeaf l;
           l.kind = GlobalInit::Addr;
           l.target = t.K;
           tab->elems.push_back(l);
       });
    rc("const_ptr_init_rej_bodiless_contract", "which has no body, names a read-only block",
       [](Kit& k)
       {
           ConstPtrKit t {k};
           t.K = t.scalar("K");
           t.gp = t.pointer_to("gp", t.K);
           Function* f {k.fn("f", k.vd)};
           k.req(f, t.reads_gp(t.gp, 0));
           k.req(f, k.eq(t.pointer(t.gp), t.ga(t.K)));
           k.ens(f, t.reads_gp(t.gp, 0));
           k.trusted(f);
           k.done(f);
       });
    rc("const_ptr_init_rej_ordering", "read-only block",
       [](Kit& k)
       {
           ConstPtrKit t {k};
           t.table();
           Function* f {k.fn("f", k.vd)};
           k.req(f, t.reads_gp(t.gp, 0));
           k.req(f, k.le(t.first(t.A), t.pointer(t.gp)));
           k.ens(f, t.reads_gp(t.gp, 0));
           f->body = k.blk({});
           k.done(f);
       });
    // `gp = A;` by the block's name in code stays refused (item 9)
    rc("const_ptr_init_rej_store_of_name", "read-only block",
       [](Kit& k)
       {
           ConstPtrKit t {k};
           t.table();
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.b.global_atom(AtomKind::Owns, t.ga(t.gp), 0, k.at()));
           k.ens(f, k.b.global_atom(AtomKind::Owns, t.ga(t.gp), 0, k.at()));
           f->body = k.blk({k.store(t.ga(t.gp), t.first(t.A))});
           k.done(f);
       });
}

} // namespace
