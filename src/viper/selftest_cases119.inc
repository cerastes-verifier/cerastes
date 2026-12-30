// (included by selftest.cpp) S19, record 0086 Part A (items 1 to 5): the amounts a call lends.  Cases `lend_*`: per item a program that verifies and a twin that fails for one reason, with the
// text the item names pinned where Silicon could not tell the old text from the new.  `lend_cap_after_static` (item 3: the cap is the last step, after the share of a `static` local is taken off) and
// `lend_result_guarded` (item 4: an output temporary is guarded, a path that did not run the call keeps its amount) are the two order traps of table T-A.
namespace {

void define_lend_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto IP = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    auto has = [](Kit& k, const std::string& needle)
    {
        k.text_checks.push_back(
            [needle](const std::string& vpr)
            {
                return vpr.find(needle) != std::string::npos ? std::string() : "the Viper lacks `" + needle + "`";
            });
    };
    auto lacks = [](Kit& k, const std::string& needle)
    {
        k.text_checks.push_back(
            [needle](const std::string& vpr)
            {
                return vpr.find(needle) == std::string::npos ? std::string()
                                                             : "the Viper has `" + needle + "` and must not";
            });
    };
    // `const char *s = "abc";`: the function that runs it holds the literal's group
    auto name_literal = [](Kit& k, Function* f, std::vector<const Stmt*>& body)
    {
        Var* s {k.local(f, "s", k.ptr(k.i8))};
        body.push_back(k.decl(s, k.b.literal_addr(k.prog.add_literal({'a', 'b', 'c'}, k.i8, k.at()), k.at())));
    };
    auto atom = [](Kit& k, AtomKind kind, const Expr* a, int amount = 0)
    {
        return k.b.atom(kind, a, amount, k.at());
    };
    // `void <name>(int *p) requires(owns(*p)) [ensures(owns(*p))];`, declared elsewhere
    auto setter = [=](Kit& k, const char* name, bool gives_back) -> Function*
    {
        Function* g {k.fn(name, k.vd, {{"p", IP(k)}})};
        k.req(g, atom(k, AtomKind::Owns, k.F(g, 0)));
        if (gives_back)
        {
            k.ens(g, atom(k, AtomKind::Owns, k.F(g, 0)));
        }
        k.trusted(g);
        k.done(g);
        return g;
    };
    // ---- item 1: a cell's amount is a local of its own ----
    auto named = [=](Kit& k, bool keeps, bool holds)
    {
        Function* g {setter(k, "set", true)};
        Function* h {setter(k, "keep", false)};
        Function* f {k.fn("f", k.vd, {{"p", IP(k)}})};
        k.req(f, atom(k, AtomKind::Owns, k.F(f, 0)));
        k.ens(f, atom(k, AtomKind::Owns, k.F(f, 0)));
        const Expr* first {k.call(keeps ? h : g, {k.pv(f, 0)})};
        const Expr* second {k.call(g, {k.pv(f, 0)})};
        if (keeps)
        {
            k.fail_only("permission", second->loc, 10U, 3U);
        }
        std::vector<const Stmt*> body;
        if (holds)
        {
            name_literal(k, f, body);
        }
        body.insert(body.end(), {k.es(first), k.es(second)});
        f->body = k.blk(std::move(body));
        k.done(f);
    };
    lc("lend_named",
       "item 1: two lends of one cell: each call's amount is a local `amt__<n>`, assigned before its rows",
       [=](Kit& k)
       {
           named(k, false, false);
           has(k, "amt__1 := ");
           has(k, "amt__2 := ");
       });
    lc("lend_named_kept", "the twin: the first callee keeps the cell: `permission` at the second call",
       [=](Kit& k)
       {
           named(k, true, false);
       });
    // question 2231: two lends unsequenced in one expression.  The second call's rows stand before the first call, so it lends the amount written out, evaluated at the call
    auto unsequenced = [=](Kit& k, bool write)
    {
        Function* g {k.fn("keep", k.i32, {{"p", IP(k)}})};
        k.req(g, atom(k, AtomKind::Reads, k.F(g, 0)));
        k.trusted(g);
        k.done(g);
        Function* f {k.fn("f", k.vd, {{"p", IP(k)}})};
        k.req(f, atom(k, AtomKind::Owns, k.F(f, 0)));
        Var* x {k.local(f, "x", k.i32)};
        const Expr* calls {k.eq(k.call(g, {k.pv(f, 0)}), k.call(g, {k.pv(f, 0)}))};
        const Stmt* last {write ? k.store(k.pv(f, 0), N(k, "1")) : k.decl(x, k.deref(k.pv(f, 0)))};
        if (write)
        {
            k.fail("permission", last->loc);
        }
        f->body = k.blk({k.es(calls), last});
        k.done(f);
    };
    lc("lend_unsequenced",
       "item 1: two calls in one expression keep a share each: the first lends a name, the second, whose rows stand before the first call, the amount written out",
       [=](Kit& k)
       {
           unsequenced(k, false);
           has(k, "amt__1 := ");
           lacks(k, "amt__2");
       });
    lc("lend_unsequenced_write", "the twin: the caller writes the cell of which the callees kept shares: `permission`",
       [=](Kit& k)
       {
           unsequenced(k, true);
       });
    // ---- item 2: a minimum over two cells or more binds every step ----
    auto steps = [=](Kit& k, bool whole)
    {
        StructType* S {k.strukt("pair", {{"a", k.i32}, {"b", k.i32}})};
        const Type SP {k.ptr(k.st(S))};
        Function* g {k.fn("peek", k.vd, {{"p", SP}})};
        k.req(g, atom(k, AtomKind::Reads, k.F(g, 0)));
        k.ens(g, atom(k, AtomKind::Reads, k.F(g, 0)));
        k.trusted(g);
        k.done(g);
        Function* f {k.fn("f", k.vd, {{"p", SP}})};
        const Expr* place {whole ? k.F(f, 0) : k.mem(k.F(f, 0), 0)};
        k.req(f, atom(k, AtomKind::Reads, place));
        k.ens(f, atom(k, AtomKind::Reads, whole ? k.F(f, 0) : k.mem(k.F(f, 0), 0)));
        const Expr* call {k.call(g, {k.pv(f, 0)})};
        if (!whole)
        {
            k.fail_only("permission", call->loc, 17U, 6U);
        }
        f->body = k.blk({k.es(call)});
        k.done(f);
    };
    lc("lend_min_steps",
       "item 2: a structure of two cells lent whole for reading: every step of the minimum is a local",
       [=](Kit& k)
       {
           steps(k, true);
           has(k, "mn__1 := ");
           has(k, "mn__2 := ");
       });
    lc("lend_min_steps_member", "the twin: the caller holds the first member only: `permission` at the call",
       [=](Kit& k)
       {
           steps(k, false);
       });
    // ---- item 3: the amount is capped by the caller's own share of the parameter's place ----
    auto range = [](Kit& k, AtomKind kind, const Expr* base, const Expr* count, int amount)
    {
        return k.b.range_atom(kind, base, count, amount, k.at());
    };
    auto capped = [=](Kit& k, bool rd)
    {
        Function* g {k.fn("g", k.vd, {{"a", IP(k)}, {"n", k.i32}, {"k", IP(k)}})};
        for (std::vector<Clause>* side : {&g->requires_, &g->ensures_})
        {
            side->push_back(k.cl(k.land(k.land(atom(k, AtomKind::Owns, k.F(g, 2), 0), k.ge(k.F(g, 1), N(k, "0"))),
                                        range(k, AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 1))));
        }
        k.trusted(g);
        k.done(g);
        Function* f {k.fn("f", k.vd, {{"a", IP(k)}, {"n", k.i32}})};
        const AtomKind own {rd ? AtomKind::ReadsRange : AtomKind::OwnsRange};
        k.req(f, k.land(k.ge(k.F(f, 1), N(k, "0")), range(k, own, k.F(f, 0), k.F(f, 1), 0)));
        k.ens(f, range(k, own, k.F(f, 0), k.F(f, 1), 0));
        Var* v {k.cell(f, "k", k.i32)};
        const Expr* call {k.call(g, {k.pv(f, 0), k.pv(f, 1), k.addr(v)})};
        if (rd)
        {
            k.fail_only("permission", call->loc, 19U, 14U);
        }
        f->body = k.blkc({k.decl(v, N(k, "0")), k.es(call)});
        k.done(f);
    };
    lc("lend_cap_param",
       "item 3: a parameter's range and the address of a local lent together: the range's amount is capped by `amt_0`",
       [=](Kit& k)
       {
           capped(k, false);
           has(k, " < amt_0) ? ");
       });
    lc("lend_cap_param_borrowed", "the twin: the caller reads the range only and the callee needs to own it",
       [=](Kit& k)
       {
           capped(k, true);
       });
    // `void obj_delete(struct obj *p) requires(owns(*p)) ensures(true);` beside `int counter(void)` with a `static` local: the call lends the parameter's place less the local's share
    auto consume = [=](Kit& k, bool use_after)
    {
        StructType* O {k.strukt("obj", {{"v", k.i32}})};
        const Type OP {k.ptr(k.st(O))};
        Function* counter {k.fn("counter", k.i32)};
        Global* n {k.prog.add_global("n", k.i32, k.at(), counter)};
        // the `static` local's implicit atom, which the reader gives its owner, a function without a body and a function that reaches one
        auto mine = [&](int amount)
        {
            const Expr* a {k.b.global_atom(AtomKind::Owns, k.b.global_addr(n, k.at()), amount, k.at())};
            const_cast<Expr*>(a)->implicit_atom = true;
            return a;
        };
        k.req(counter, mine(0));
        k.ens(counter, mine(0));
        counter->body = k.blk({k.ret(k.deref(k.b.global_addr(n, k.at())))});
        k.done(counter);
        Function* del {k.fn("obj_delete", k.vd, {{"p", OP}})};
        k.req(del, atom(k, AtomKind::Owns, k.F(del, 0)));
        k.req(del, mine(1));
        k.ens(del, mine(1));
        k.trusted(del);
        k.done(del);
        Function* f {k.fn("use", k.vd, {{"p", OP}})};
        k.req(f, atom(k, AtomKind::Owns, k.F(f, 0)));
        k.req(f, mine(1));
        k.ens(f, mine(1));
        const Expr* call {k.call(del, {k.pv(f, 0)})};
        std::vector<const Stmt*> body {k.es(call)};
        if (use_after)
        {
            const Stmt* w {k.store(k.mem(k.pv(f, 0), 0), N(k, "1"))};
            k.fail("permission", w->loc);
            body.push_back(w);
        }
        f->body = k.blk(std::move(body));
        k.done(f);
    };
    lc("lend_cap_after_static",
       "item 3, the order: a parameter's object given for good beside a `static` local's share: the cap comes after the share is taken off",
       [=](Kit& k)
       {
           consume(k, false);
       });
    lc("lend_cap_after_static_used", "the twin: a write after the object is given: `permission`",
       [=](Kit& k)
       {
           consume(k, true);
       });
    // ---- item 4: the amount is capped by what a call returned ----
    // `int *get(void) ensures(r, r != NULL && owns(*r));`
    auto getter = [=](Kit& k) -> Function*
    {
        Function* g {k.fn("get", IP(k))};
        k.ens(g, k.land(k.ne(k.R(g), k.nul(IP(k))), atom(k, AtomKind::Owns, k.R(g))));
        k.trusted(g);
        k.done(g);
        return g;
    };
    // `void f(int c) { int *g = get(); if (c) g = get(); give(g); }`
    auto reassigned = [=](Kit& k, bool consumed, bool holds)
    {
        Function* get {getter(k)};
        Function* give {k.fn("give", k.vd, {{"p", IP(k)}})};
        k.req(give, atom(k, consumed ? AtomKind::Owns : AtomKind::Live, k.F(give, 0)));
        k.ens(give, consumed ? k.yes() : atom(k, AtomKind::Live, k.F(give, 0)));
        k.trusted(give);
        k.done(give);
        Function* f {k.fn("f", k.vd, {{"c", k.i32}})};
        Var* g {k.local(f, "g", IP(k))};
        const Stmt* first {k.decl(g, k.call(get, {}))};
        const Stmt* again {k.iff(k.tb(k.pv(f, 0)), k.asg(g, k.call(get, {})))};
        std::vector<const Stmt*> body;
        if (holds)
        {
            name_literal(k, f, body);
        }
        body.insert(body.end(), {first, again, k.es(k.call(give, {k.v(g)}))});
        if (consumed)
        {
            const Stmt* w {k.store(k.v(g), N(k, "1"))};
            k.fail("permission", w->loc);
            body.push_back(w);
        }
        f->body = k.blk(std::move(body));
        k.done(f);
    };
    lc("lend_result_guarded",
       "item 4, the guard: a pointer got on one of two paths is lent: each call's output amount caps it only where it is positive",
       [=](Kit& k)
       {
           reassigned(k, false, false);
           has(k, "((none < t__1) ? t__1 : write)");
           has(k, "((none < t__3) ? t__3 : write)");
       });
    lc("lend_result_guarded_used", "the twin: the callee keeps the object and the caller writes it: `permission`",
       [=](Kit& k)
       {
           reassigned(k, true, false);
       });
    // ---- item 5: no sum term between two different globals ----
    auto globals = [=](Kit& k, bool both)
    {
        Global* g0 {k.prog.add_global("g0", k.i32, k.at(), nullptr)};
        Global* g1 {k.prog.add_global("g1", k.i32, k.at(), nullptr)};
        auto own = [&](const Global* g, int amount)
        {
            return k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), amount, k.at());
        };
        Function* ext {k.fn("ext", k.vd)};
        k.req(ext, k.land(own(g0, 0), own(g1, 1)));
        k.ens(ext, k.land(own(g0, 0), own(g1, 1)));
        k.trusted(ext);
        k.done(ext);
        Function* f {k.fn("f", k.vd)};
        if (both)
        {
            k.req(f, k.land(own(g0, 0), own(g1, 1)));
            k.ens(f, k.land(own(g0, 0), own(g1, 1)));
        }
        else
        {
            k.req(f, own(g0, 0));
            k.ens(f, own(g0, 0));
        }
        const Expr* call {k.call(ext, {})};
        if (!both)
        {
            k.fail_only("permission", call->loc, 20U, 10U);
        }
        f->body = k.blk({k.es(call)});
        k.done(f);
    };
    lc("lend_two_globals", "item 5: two globals lent together: the sum rows have no term between them",
       [=](Kit& k)
       {
           globals(k, true);
           lacks(k, "lvloc(GB_g0__0()) == lvloc(GB_g1__1())");
           lacks(k, "lvloc(GB_g1__1()) == lvloc(GB_g0__0())");
       });
    lc("lend_two_globals_one_held", "the twin: the caller holds one of the two: `permission` at the call",
       [=](Kit& k)
       {
           globals(k, false);
       });
    // ---- items 3 and 4 in a function that holds a group (question 2234) ----
    lc("lend_held_cap_param",
       "question 2234: beside a string literal a site that takes the place's own amount keeps the cap by `amt_0`",
       [=](Kit& k)
       {
           named(k, false, true);
           has(k, " < amt_0) ? ");
       });
    lc("lend_held_cap_param_kept", "the twin: the first callee keeps the cell: `permission` at the second call",
       [=](Kit& k)
       {
           named(k, true, true);
       });
    lc("lend_held_result_guarded",
       "question 2234: beside a string literal a result lent to a callee that gives it back keeps the cap by its output amounts",
       [=](Kit& k)
       {
           reassigned(k, false, true);
           has(k, "((none < t__");
       });
    lc("lend_held_result_guarded_used", "the twin: the callee keeps the object and the caller writes it: `permission`",
       [=](Kit& k)
       {
           reassigned(k, true, true);
       });
    // `int f(const T *p) requires(reads(*p)) ensures(reads(*p)) { const T *q = <a read-only block>; ..; if (p == q) { g(..); } return 0; }`: `f` holds a fixed share of the block, and `p` may be it.
    // `result`: what is lent is `r = same(p)`, a call's result, in place of `p`.  `g` gives the share back, or keeps it
    enum class Held
    {
        Literal,
        Array,
        Scalar
    };
    auto held = [=](Kit& k, Held block, bool result, bool keeps)
    {
        const Type P {k.ptr(block == Held::Literal ? k.i8 : k.i32)};
        Function* g {k.fn("g", k.vd, {{"p", P}})};
        k.req(g, atom(k, AtomKind::Reads, k.F(g, 0)));
        if (!keeps)
        {
            k.ens(g, atom(k, AtomKind::Reads, k.F(g, 0)));
        }
        k.trusted(g);
        k.done(g);
        Function* same {k.fn("same", P, {{"p", P}})};
        k.req(same, atom(k, AtomKind::Reads, k.F(same, 0)));
        k.ens(same, k.land(atom(k, AtomKind::Reads, k.R(same), 1), k.eq(k.R(same), k.F(same, 0))));
        k.trusted(same);
        k.done(same);
        const Literal* text {block == Held::Literal ? k.prog.add_literal({'a', 'b', 'c'}, k.i8, k.at()) : nullptr};
        Global* K {nullptr};
        if (block == Held::Array)
        {
            // `const int K[2] = {1, 2};`
            K = k.prog.add_global("K", k.prog.array_of(k.i32, 2U), k.at(), nullptr);
            for (const char* v : {"1", "2"})
            {
                GlobalLeaf l;
                l.kind = GlobalInit::Value;
                l.value = v;
                l.init = N(k, v);
                K->elems.push_back(l);
            }
            K->rest = ArrayRest::Zero;
            K->read_only = true;
        }
        else if (block == Held::Scalar)
        {
            // `const int K = 1;`
            K = k.prog.add_global("K", k.i32, k.at(), nullptr);
            K->init_kind = GlobalInit::Value;
            K->value = "1";
            K->init = N(k, "1");
            K->read_only = true;
        }
        Function* f {k.fn("f", k.i32, {{"p", P}})};
        k.req(f, atom(k, AtomKind::Reads, k.F(f, 0)));
        k.ens(f, atom(k, AtomKind::Reads, k.F(f, 0)));
        Var* q {k.local(f, "q", P)};
        const Expr* address {nullptr};
        switch (block)
        {
            case Held::Literal:
                address = k.b.literal_addr(text, k.at());
                break;
            case Held::Array:
                address = k.b.elem_addr(k.b.global_addr(K, k.at()), N(k, "0"), k.at(), ElemForm::Subscript);
                break;
            case Held::Scalar:
                address = k.b.global_addr(K, k.at());
                break;
        }
        std::vector<const Stmt*> body {k.decl(q, address)};
        const Expr* lent {k.pv(f, 0)};
        if (result)
        {
            Var* r {k.local(f, "r", P)};
            body.push_back(k.decl(r, k.call(same, {k.pv(f, 0)})));
            lent = k.v(r);
        }
        body.push_back(k.iff(k.eq(k.pv(f, 0), k.v(q)), k.blk({k.es(k.call(g, {lent}))})));
        const Stmt* last {k.ret(N(k, "0"))};
        body.push_back(last);
        if (keeps)
        {
            // of the nine rows of the `return`: the group's value row, and for a lent result also the value row of the borrowed `*p`
            k.fail_only("permission", last->loc, 9U, 0U);
            if (result)
            {
                k.fail_only("permission", last->loc, 9U, 4U);
            }
        }
        f->body = k.blk(std::move(body));
        k.done(f);
    };
    for (const Held block : {Held::Literal, Held::Array})
    {
        const std::string name {block == Held::Literal ? "lend_no_cap_literal" : "lend_no_cap_const_array"};
        lc(name,
           "question 2234: the lend of a parameter under an alias test keeps the older text, `perm(..)`: no cap by `amt_0`",
           [=](Kit& k)
           {
               held(k, block, false, false);
               has(k, "amt__1 := ");
               lacks(k, " < amt_0) ? ");
           });
        lc(name + "_kept",
           "the twin: the callee keeps the share: `permission` at the return, not Silicon's internal check",
           [=](Kit& k)
           {
               held(k, block, false, true);
           });
    }
    lc("lend_no_cap_result_kept",
       "question 2234: a call's result lent for reading to a callee that keeps it, beside a `const` object: no cap by the output amount, and `permission` at the return",
       [=](Kit& k)
       {
           held(k, Held::Scalar, true, true);
           lacks(k, " < ((none < t__");
       });

    // ---- item 10 (b) and (c) (Part C): the local a call passes where the lent place holds a conditional; a pointer local a loop writes, passed or returned ----
    // `struct S { int n; int m[2]; }; void gs(struct S *w) requires(owns(*w) [&& w->n == 1]) ensures(owns(*w));`, declared elsewhere, and
    // `void f(struct S *v, int c) requires(owns_range(v, 2)) ensures(owns_range(v, 2)) { gs(&v[c != 0 ? 1 : 0]); }`
    auto bound = [=](Kit& k, bool asks)
    {
        const StructType* st {k.strukt("S", {{"n", k.i32}, {"m", k.prog.array_of(k.i32, 2U)}})};
        const Type SP {k.ptr(k.st(st))};
        Function* g {k.fn("gs", k.vd, {{"w", SP}})};
        const auto whole = [&]
        {
            return atom(k, AtomKind::Owns, k.b.text(k.F(g, 0), "w"), 0);
        };
        k.req(g, asks ? k.land(whole(), k.eq(k.leaf(k.F(g, 0), 0), N(k, "1"))) : whole());
        k.ens(g, whole());
        k.trusted(g);
        k.done(g);
        Function* f {k.fn("f", k.vd, {{"v", SP}, {"c", k.i32}})};
        k.req(f, range(k, AtomKind::OwnsRange, k.F(f, 0), N(k, "2"), 0));
        k.ens(f, range(k, AtomKind::OwnsRange, k.F(f, 0), N(k, "2"), 0));
        const Expr* index {k.cond(k.ne(k.pv(f, 1), N(k, "0")), N(k, "1"), N(k, "0"))};
        const Expr* call {k.call(g, {k.b.elem_addr(k.pv(f, 0), index, k.at(), ElemForm::Subscript)})};
        f->body = k.blk({k.es(call)});
        k.done(f);
        if (asks)
        {
            k.fail("precondition", call->loc);
        }
        has(k, "f_gs__0(t__");
    };
    lc("lend_bound_conditional",
       "item 10 (b): the lent place's index holds a conditional: the call passes the local the rows bind it to",
       [=](Kit& k)
       {
           bound(k, false);
       });
    lc("lend_bound_conditional_asks",
       "the twin: the callee asks for a value the element may not have: `precondition` at the call",
       [=](Kit& k)
       {
           bound(k, true);
       });
    // `void sink(int *);` and `q = p; while (i < n) { sink(q); q = &p[i]; i = i + 1; }` (or `return q;` after the loop)
    auto stepped = [=](Kit& k, bool returned, bool says)
    {
        Function* g {k.fn("sink", k.vd, {{"p", IP(k)}})};
        k.trusted(g);
        k.done(g);
        Function* f {k.fn("f", returned ? IP(k) : k.vd, {{"p", IP(k)}, {"n", k.i32}})};
        k.req(f, k.land(range(k, AtomKind::OwnsRange, k.F(f, 0), k.F(f, 1), 0), k.le(N(k, "1"), k.F(f, 1))));
        k.ens(f, range(k, AtomKind::OwnsRange, k.F(f, 0), k.F(f, 1), 0));
        Var* q {k.local(f, "q", IP(k))};
        Var* i {k.local(f, "i", k.i32)};
        const Expr* use {k.v(q)};
        std::vector<Clause> inv {k.cl(k.land(k.ge(k.v(i), N(k, "0")), k.le(k.v(i), k.pv(f, 1))))};
        if (says)
        {
            inv.push_back(k.cl(k.eq(k.v(q), k.pv(f, 0))));
        }
        const Expr* next {says ? k.pv(f, 0) : k.b.elem_addr(k.pv(f, 0), k.v(i), k.at(), ElemForm::Subscript)};
        std::vector<const Stmt*> step {k.asg(q, next), k.incS(i)};
        if (!returned)
        {
            step.insert(step.begin(), k.es(k.call(g, {use})));
        }
        const Stmt* loop {k.whl(k.lt(k.v(i), k.pv(f, 1)), inv, {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, k.blk(step))};
        std::vector<const Stmt*> body {k.decl(q, k.pv(f, 0)), k.decl(i, N(k, "0")), loop};
        if (returned)
        {
            body.push_back(k.ret(use));
        }
        f->body = k.blk(std::move(body));
        k.done(f);
        if (!says)
        {
            k.fail("lifetime", use->loc);
        }
    };
    lc("lend_loop_pointer_passed",
       "item 10 (c): a pointer local a loop writes is passed: its use states `WF`, `lifetime` and no internal row",
       [=](Kit& k)
       {
           stepped(k, false, false);
       });
    lc("lend_loop_pointer_passed_kept", "the way out: the invariant says where the pointer is: verified",
       [=](Kit& k)
       {
           stepped(k, false, true);
       });
    lc("lend_loop_pointer_returned",
       "item 10 (c): a pointer local a loop writes is returned: its use states `WF`, `lifetime` and no internal row",
       [=](Kit& k)
       {
           stepped(k, true, false);
       });
    // question 2240: a copy of such a local. After the loop `int* r = q; sink(r);` (form 0), `r = q; return r;` (1), `r = q; int* s = r; sink(s);` (2), `sink((r = q));` (3);
    // `says` as above.  No row stands at the copy but the use of `q` there (`lifetime` of its own where the invariant says nothing of `q`); the pass or return states `WF`.
    auto copied = [=](Kit& k, int form, bool says)
    {
        Function* g {k.fn("sink", k.vd, {{"p", IP(k)}})};
        k.trusted(g);
        k.done(g);
        Function* f {k.fn("f", form == 1 ? IP(k) : k.vd, {{"p", IP(k)}, {"n", k.i32}})};
        k.req(f, k.land(range(k, AtomKind::OwnsRange, k.F(f, 0), k.F(f, 1), 0), k.le(N(k, "1"), k.F(f, 1))));
        k.ens(f, range(k, AtomKind::OwnsRange, k.F(f, 0), k.F(f, 1), 0));
        Var* q {k.local(f, "q", IP(k))};
        Var* i {k.local(f, "i", k.i32)};
        Var* r {k.local(f, "r", IP(k))};
        Var* s {k.local(f, "s", IP(k))};
        std::vector<Clause> inv {k.cl(k.land(k.ge(k.v(i), N(k, "0")), k.le(k.v(i), k.pv(f, 1))))};
        if (says)
        {
            inv.push_back(k.cl(k.eq(k.v(q), k.pv(f, 0))));
        }
        const Expr* next {says ? k.pv(f, 0) : k.b.elem_addr(k.pv(f, 0), k.v(i), k.at(), ElemForm::Subscript)};
        const Stmt* loop {k.whl(k.lt(k.v(i), k.pv(f, 1)), inv, {k.cl(k.sub(k.pv(f, 1), k.v(i)))},
                                k.blk({k.asg(q, next), k.incS(i)}))};
        std::vector<const Stmt*> body {k.decl(q, k.pv(f, 0)), k.decl(i, N(k, "0")), loop};
        const Expr* from {k.v(q)};
        const Expr* use {nullptr};
        switch (form)
        {
            case 0:
                use = k.v(r);
                body.push_back(k.decl(r, from));
                body.push_back(k.es(k.call(g, {use})));
                break;
            case 1:
                use = k.v(r);
                body.push_back(k.decl(r, k.pv(f, 0)));
                body.push_back(k.asg(r, from));
                body.push_back(k.ret(use));
                break;
            case 2:
                use = k.v(s);
                body.push_back(k.decl(r, k.pv(f, 0)));
                body.push_back(k.asg(r, from));
                body.push_back(k.decl(s, k.v(r)));
                body.push_back(k.es(k.call(g, {use})));
                break;
            default:
                use = k.asgE(r, from);
                body.push_back(k.decl(r, k.pv(f, 0)));
                body.push_back(k.es(k.call(g, {use})));
                break;
        }
        f->body = k.blk(std::move(body));
        k.done(f);
        if (!says)
        {
            k.fail("lifetime", from->loc);
            k.fail("lifetime", use->loc);
        }
    };
    lc("lend_loop_pointer_copied",
       "item 10 (c): a copy (by a declaration) of a pointer a loop writes is passed: the pass states `WF`, `lifetime`",
       [=](Kit& k)
       {
           copied(k, 0, false);
       });
    lc("lend_loop_pointer_copied_kept", "the way out: the invariant says where the pointer is: verified",
       [=](Kit& k)
       {
           copied(k, 0, true);
       });
    lc("lend_loop_pointer_assigned_returned", "item 10 (c): a copy by an assignment is returned: `lifetime`",
       [=](Kit& k)
       {
           copied(k, 1, false);
       });
    lc("lend_loop_pointer_chain", "item 10 (c): a copy of a copy is passed: `lifetime`",
       [=](Kit& k)
       {
           copied(k, 2, false);
       });
    lc("lend_loop_pointer_assign_value",
       "item 10 (c): an assignment used as the value is passed, which `loop_stepped_value` answers for: `lifetime`",
       [=](Kit& k)
       {
           copied(k, 3, false);
       });
    // `sink(q++)` after `q = p; while (i < n) { q = &p[i]; i++; }`: the old value `q` is passed; `says` as above (then `q == p` and `q + 1` is in the range)
    auto incremented = [=](Kit& k, bool says)
    {
        Function* g {k.fn("sink", k.vd, {{"p", IP(k)}})};
        k.trusted(g);
        k.done(g);
        Function* f {k.fn("f", k.vd, {{"p", IP(k)}, {"n", k.i32}})};
        k.req(f, k.land(range(k, AtomKind::OwnsRange, k.F(f, 0), k.F(f, 1), 0), k.le(N(k, "1"), k.F(f, 1))));
        k.ens(f, range(k, AtomKind::OwnsRange, k.F(f, 0), k.F(f, 1), 0));
        Var* q {k.local(f, "q", IP(k))};
        Var* i {k.local(f, "i", k.i32)};
        std::vector<Clause> inv {k.cl(k.land(k.ge(k.v(i), N(k, "0")), k.le(k.v(i), k.pv(f, 1))))};
        if (says)
        {
            inv.push_back(k.cl(k.eq(k.v(q), k.pv(f, 0))));
        }
        const Expr* next {says ? k.pv(f, 0) : k.b.elem_addr(k.pv(f, 0), k.v(i), k.at(), ElemForm::Subscript)};
        const Stmt* loop {k.whl(k.lt(k.v(i), k.pv(f, 1)), inv, {k.cl(k.sub(k.pv(f, 1), k.v(i)))},
                                k.blk({k.asg(q, next), k.incS(i)}))};
        const Expr* use {k.incE(q)};
        f->body = k.blk({k.decl(q, k.pv(f, 0)), k.decl(i, N(k, "0")), loop, k.es(k.call(g, {use}))});
        k.done(f);
        if (!says)
        {
            // the arithmetic's own rows (null, `q` alive, bounds), then the passed old value's `WF` row; `q + 1` alive is assumed after the first
            k.fail("null-dereference", use->loc);
            k.fail("lifetime", use->loc, 1U, "", "uses `q` after");
            k.fail("out-of-bounds", use->loc);
            k.fail("lifetime", use->loc, 1U, "", "uses the pointer after");
        }
    };
    lc("lend_loop_pointer_incremented",
       "item 10 (c): `q++` passed: the old value states `WF`, `lifetime` and no internal row (the arithmetic has its own row)",
       [=](Kit& k)
       {
           incremented(k, false);
       });
    lc("lend_loop_pointer_incremented_kept", "the way out: the invariant says where the pointer is: verified",
       [=](Kit& k)
       {
           incremented(k, true);
       });
    // `int gs(struct S *w) requires(owns(*w) && w != 0 [&& w->n == 1]) ensures(owns(*w));` and `int h1(void); int h2(void);`, declared elsewhere, and two parameters `v`, `u` of two structures.
    // Form 0: `gs(&v[c != 0 ? 1 : 0], h1()) + gs(&u[c != 0 ? 1 : 0], (h2(), 1));`, whose exact sets form no chain, so each row stands where its base set lets it: none before the local it reads.
    // Form 1: `h1() + gs(&v[c != 0 ? 1 : 0], 1);`, where the sibling call stands between the binding and the call: the value reads variables alone, so the call still passes the local.
    auto sibling = [=](Kit& k, int form, bool asks)
    {
        const StructType* st {k.strukt("S", {{"n", k.i32}, {"m", k.prog.array_of(k.i32, 2U)}})};
        const Type SP {k.ptr(k.st(st))};
        Function* h1 {k.fn("h1", k.i32)};
        k.trusted(h1);
        k.done(h1);
        Function* h2 {k.fn("h2", k.i32)};
        k.trusted(h2);
        k.done(h2);
        Function* g {k.fn("gs", k.i32, {{"w", SP}, {"x", k.i32}})};
        const auto whole = [&]
        {
            return atom(k, AtomKind::Owns, k.b.text(k.F(g, 0), "w"), 0);
        };
        const Expr* need {k.land(whole(), k.ne(k.F(g, 0), k.nul(SP)))};
        k.req(g, asks ? k.land(need, k.eq(k.leaf(k.F(g, 0), 0), N(k, "1"))) : need);
        k.ens(g, whole());
        k.trusted(g);
        k.done(g);
        Function* f {k.fn("f", k.vd, {{"v", SP}, {"u", SP}, {"c", k.i32}})};
        for (const int at : {0, 1})
        {
            k.req(f, range(k, AtomKind::OwnsRange, k.F(f, at), N(k, "2"), at));
            k.ens(f, range(k, AtomKind::OwnsRange, k.F(f, at), N(k, "2"), at));
        }
        const auto lent = [&](int at)
        {
            const Expr* index {k.cond(k.ne(k.pv(f, 2), N(k, "0")), N(k, "1"), N(k, "0"))};
            return k.b.elem_addr(k.pv(f, at), index, k.at(), ElemForm::Subscript);
        };
        const Expr* first {form == 0 ? k.call(g, {lent(0), k.call(h1, {})}) : k.call(h1, {})};
        const Expr* second {form == 0 ? k.call(g, {lent(1), k.comma(k.call(h2, {}), N(k, "1"))})
                                      : k.call(g, {lent(0), N(k, "1")})};
        f->body = k.blk({k.es(k.eq(first, second))});
        k.done(f);
        if (asks)
        {
            k.fail("precondition", second->loc);
        }
        has(k, "f_gs__");
    };
    lc("lend_bound_conditional_order",
       "item 10 (b): two calls whose sets form no chain: a row that reads the bound local waits for the binding",
       [=](Kit& k)
       {
           sibling(k, 0, false);
       });
    lc("lend_bound_conditional_sibling",
       "item 10 (b): a sibling call between the binding and the call changes no value that reads variables alone: the call passes the local",
       [=](Kit& k)
       {
           sibling(k, 1, false);
       });
    lc("lend_bound_conditional_sibling_asks",
       "the twin: the callee asks for a value the element may not have: `precondition` at the call",
       [=](Kit& k)
       {
           sibling(k, 1, true);
       });
    // `void sink(struct S *w);` and `q = p; while (i < n) { q = &p[i]; i = i + 1; } sink(q);` under an invariant that only orders `q` (`p <= q && q <= p + n - 1`): the structure's own
    // `permission` row speaks (record 0065 item 11), and no `WF` turns the error into `lifetime`
    lc("lend_loop_pointer_structure",
       "item 10 (c): a pointer to a structure that a loop writes states no `WF`: `permission`, as without item 10 (c)",
       [=](Kit& k)
       {
           const StructType* st {k.strukt("S", {{"n", k.i32}, {"m", k.prog.array_of(k.i32, 2U)}})};
           const Type SP {k.ptr(k.st(st))};
           Function* g {k.fn("sink", k.vd, {{"w", SP}})};
           k.trusted(g);
           k.done(g);
           Function* f {k.fn("f", k.vd, {{"p", SP}, {"n", k.i32}})};
           k.req(f, k.land(range(k, AtomKind::OwnsRange, k.F(f, 0), k.F(f, 1), 0), k.le(N(k, "1"), k.F(f, 1))));
           k.ens(f, range(k, AtomKind::OwnsRange, k.F(f, 0), k.F(f, 1), 0));
           Var* q {k.local(f, "q", SP)};
           Var* i {k.local(f, "i", k.i32)};
           std::vector<Clause> inv {k.cl(k.land(k.ge(k.v(i), N(k, "0")), k.le(k.v(i), k.pv(f, 1)))),
                                    k.cl(k.land(k.ge(k.v(q), k.pv(f, 0)),
                                                k.le(k.v(q), k.b.elem_addr(k.pv(f, 0), k.sub(k.pv(f, 1), N(k, "1")),
                                                                           k.at(), ElemForm::Subscript))))};
           const Stmt* loop {
               k.whl(k.lt(k.v(i), k.pv(f, 1)), inv, {k.cl(k.sub(k.pv(f, 1), k.v(i)))},
                     k.blk({k.asg(q, k.b.elem_addr(k.pv(f, 0), k.v(i), k.at(), ElemForm::Subscript)), k.incS(i)}))};
           const Expr* call {k.call(g, {k.v(q)})};
           f->body = k.blk({k.decl(q, k.pv(f, 0)), k.decl(i, N(k, "0")), loop, k.es(call)});
           k.done(f);
           // the row is the structure's own (`msg`: such a row is matched by its text alone), and the use of `q` states no `WF`
           k.fail("permission", call->loc, 1U, "", "passes a pointer");
           lacks(k, " != null) ==> (!((!(");
       });
}

} // namespace
