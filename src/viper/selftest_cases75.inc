// (included by selftest.cpp) M4.7 session 2, record 0076 items 2 to 7: function pointers in VIR, their typing rule and the two synthesized functions of a function type
// (`check.cpp`'s `FnRules`), and their lowering (`fnptr_call_<k>`, `fnptr_ext_<k>`, the `function-type` rows of a branch, the `null-dereference` row of a call).  Cases
// `fnptr_*`: each verifies or fails at exactly the rows it names; a rejection names its diagnostic.
namespace {

// The builder of one function type: the shells of its trusted method and its dispatcher (the encoder makes them at the first conversion or call), and the dispatcher's
// body (at the completion point), in the exact shape `FnRules` requires.
struct FnSel
{
    using Contract = std::function<void(Kit&, Function*)>;

    // K with the parameters `ps` and, for a contract type, the clauses `contract` adds to both synthesized functions (the same calls, so the same clauses)
    static FnType* type(Kit& k, const std::string& c_name, Type ret, const std::vector<Type>& ps,
                        const Contract& contract = Contract {})
    {
        std::vector<Param> params;
        for (const Type& t : ps)
        {
            Param p;
            p.type = t;
            p.loc = k.at();
            params.push_back(p);
        }
        FnType* t {k.prog.add_fn_type(c_name, ret, params, k.at())};
        t->contracted = static_cast<bool>(contract);
        auto make = [&]()
        {
            Function* f {k.prog.add_function(c_name, ret, t->loc, t->loc)};
            for (size_t i {0U}; i < ps.size(); ++i)
            {
                f->add_param("a" + std::to_string(i), ps[i], t->loc);
                if (ps[i].is_struct())
                {
                    f->mark_address_taken(f->param_var(static_cast<int>(i)));
                }
            }
            f->add_param("fp", Type::integer(t->value_type), t->loc);
            return f;
        };
        t->ext = make();
        t->ext->fn_ext = t;
        t->ext->trusted_reason = "a function this unit did not convert to `" + c_name + "`: another unit's proof";
        t->call = make();
        t->call->fn_dispatch = t;
        if (contract)
        {
            contract(k, t->ext);
            contract(k, t->call);
        }
        Clause c {k.b.binary(BinaryOp::Ne, k.b.text(k.b.formal(*t->call, static_cast<int>(ps.size()), t->loc), "fp"),
                             k.b.fn_null(t, t->loc), t->loc),
                  t->loc};
        c.fn_nonnull = true;
        t->call->requires_.push_back(c);
        return t;
    }

    // The argument that passes parameter `i` of the dispatcher on: the variable, or for a structure the aggregate of the reads of its copy's members
    static const Expr* pass(Kit& k, Function* f, int i, const SrcLoc& l)
    {
        const Type& t {f->params[static_cast<size_t>(i)].type};
        if (!t.is_struct())
        {
            return k.b.local(f->param_var(i), l);
        }
        std::vector<const Expr*> leaves;
        for (size_t m {0U}; m < t.struct_type->members.size(); ++m)
        {
            leaves.push_back(k.b.deref(k.b.member_addr(k.b.addr_of(f->param_var(i), l), static_cast<int>(m), l), l));
        }
        return k.b.aggregate(t, leaves, l);
    }

    static std::vector<const Expr*> passed(Kit& k, Function* f, int n, const SrcLoc& l)
    {
        std::vector<const Expr*> args;
        for (int i {0}; i < n; ++i)
        {
            args.push_back(pass(k, f, i, l));
        }
        return args;
    }

    // `if (fp == f1) return f1(args); ... return fnptr_ext_<k>(args, fp);`
    static void body(Kit& k, FnType* t)
    {
        Function* f {t->call};
        const int n {static_cast<int>(t->params.size())};
        const bool void_k {t->ret.is_void()};
        std::vector<const Stmt*> out;
        for (const FnType::Implementer& impl : t->implementers)
        {
            const SrcLoc s {impl.site};
            const Expr* cond {k.b.binary(BinaryOp::Eq, k.b.local(f->param_var(n), s),
                                         k.b.int_const(Type::integer(t->value_type), std::to_string(impl.number), s),
                                         s)};
            const Expr* c {k.b.call(impl.f, passed(k, f, n, s), s)};
            const Stmt* then_body {void_k ? k.b.block({k.b.expr_stmt(c, s), k.b.return_stmt(nullptr, s)}, s)
                                          : k.b.return_stmt(c, s)};
            const Stmt* branch {k.b.if_stmt(cond, then_body, nullptr, s)};
            const_cast<Stmt*>(branch)->fn_impl = impl.f;
            const_cast<Stmt*>(branch)->fn_site = s;
            out.push_back(branch);
        }
        std::vector<const Expr*> args {passed(k, f, n, t->loc)};
        args.push_back(k.b.local(f->param_var(n), t->loc));
        const Expr* last {k.b.call(t->ext, args, t->loc)};
        out.push_back(void_k ? k.b.expr_stmt(last, t->loc) : k.b.return_stmt(last, t->loc));
        f->body = k.b.block(out, t->loc, t->loc);
    }

    // The value of `f` as a `K` at a fresh conversion site, `*site` (the position of the branch's rows)
    static const Expr* value(Kit& k, FnType* t, const Function* f, SrcLoc* site = nullptr)
    {
        const SrcLoc s {k.at()};
        if (site != nullptr)
        {
            *site = s;
        }
        return k.b.fn_value(t, f, s);
    }

    static Type ptr(const FnType* t)
    {
        return Type::integer(t->value_type);
    }

    static const Expr* nonnull(Kit& k, const FnType* t, const Expr* p)
    {
        return k.ne(p, k.b.fn_null(t, k.at()));
    }
};

// `int (int)` with `requires 0 <= x <= 100`, `ensures x <= r <= 200` (a contract type), or the plain type (empty contract)
FnType* sel_int_type(Kit& k, bool contracted)
{
    FnSel::Contract c;
    if (contracted)
    {
        c = [](Kit& kk, Function* f)
        {
            kk.req(f, kk.land(kk.ge_c(kk.F(f, 0), kk.i32, "0"), kk.le_c(kk.F(f, 0), kk.i32, "100")));
            kk.ens(f, kk.land(kk.le(kk.F(f, 0), kk.R(f)), kk.le_c(kk.R(f), kk.i32, "200")));
        };
    }
    return FnSel::type(k, "int (int)", k.i32, {k.i32}, c);
}

// `int <name>(int x) requires 0 <= x <= hi ensures r == x + 1` (`weak`: ensures r >= x)
Function* sel_inc(Kit& k, const std::string& name, const std::string& hi, bool weak = false)
{
    Function* f {k.fn(name, k.i32, {{"x", k.i32}})};
    k.req(f, k.land(k.ge_c(k.F(f, 0), k.i32, "0"), k.le_c(k.F(f, 0), k.i32, hi)));
    if (weak)
    {
        k.ens(f, k.ge(k.R(f), k.F(f, 0)));
    }
    else
    {
        k.ens(f, k.eq(k.R(f), k.add(k.F(f, 0), k.num(k.i32, "1"))));
    }
    f->body = k.blk({k.ret(k.add(k.pv(f, 0), k.num(k.i32, "1")))});
    k.done(f);
    return f;
}

// `int <name>(T fp, int x) requires fp != 0 && 0 <= x <= 100 ensures x <= r <= 200 { return fp(x); }` (`nn` false leaves `fp != 0` out); `*at` the call
Function* sel_caller(Kit& k, FnType* t, bool nn, SrcLoc* at = nullptr, bool vacuous = false, SrcLoc* vac = nullptr)
{
    Function* f {k.fn("caller", k.i32, {{"fp", FnSel::ptr(t)}, {"x", k.i32}})};
    if (nn)
    {
        k.req(f, FnSel::nonnull(k, t, k.F(f, 0)));
    }
    k.req(f, k.land(k.ge_c(k.F(f, 1), k.i32, "0"), k.le_c(k.F(f, 1), k.i32, "100")));
    k.ens(f, k.land(k.le(k.F(f, 1), k.R(f)), k.le_c(k.R(f), k.i32, "200")));
    const SrcLoc s {k.at()};
    if (at != nullptr)
    {
        *at = s;
    }
    const Var* r {k.local(f, "r", k.i32)};
    const Expr* c {k.b.call(t->call, {k.pv(f, 1), k.b.text(k.pv(f, 0), "fp")}, s)};
    std::vector<const Stmt*> body {k.decl(r, c)};
    if (vacuous)
    {
        const SrcLoc v {k.at()};
        *vac = v;
        body.push_back(k.b.check(k.no(), v));
    }
    body.push_back(k.ret(k.v(r)));
    f->body = k.blk(body);
    k.done(f);
    return f;
}

// `void reg() { T p = f; T q = g; }`: conversions of the two functions, the sites in `sites`
void sel_register(Kit& k, FnType* t, const std::vector<const Function*>& fs, std::vector<SrcLoc>& sites)
{
    Function* reg {k.fn("reg", k.vd)};
    std::vector<const Stmt*> body;
    int i {0};
    for (const Function* f : fs)
    {
        const Var* p {k.local(reg, "p" + std::to_string(i++), FnSel::ptr(t))};
        SrcLoc s;
        const Expr* v {FnSel::value(k, t, f, &s)};
        sites.push_back(s);
        body.push_back(k.decl(p, v));
    }
    reg->body = k.blk(body);
    k.done(reg);
}

// `void (int *)`: K1 `owns(*p)` in and out, K2 `reads(*p)` in and out
FnType* sel_ptr_type(Kit& k, AtomKind kind)
{
    const Type ip {k.ptr(k.i32)};
    return FnSel::type(k, "void (int *)", k.vd, {ip},
                       [kind](Kit& kk, Function* f)
                       {
                           kk.req(f, kk.b.atom(kind, kk.b.text(kk.F(f, 0), "p"), 0, kk.at()));
                           kk.ens(f, kk.b.atom(kind, kk.b.text(kk.F(f, 0), "p"), 0, kk.at()));
                       });
}

// `void <name>(int *p)` holding `kind` in its `requires` and, when `back`, giving it back; `write`: `*p = 1;`
Function* sel_cell_fn(Kit& k, const std::string& name, AtomKind kind, bool back, bool write)
{
    const Type ip {k.ptr(k.i32)};
    Function* f {k.fn(name, k.vd, {{"p", ip}})};
    k.req(f, k.b.atom(kind, k.b.text(k.F(f, 0), "p"), 0, k.at()));
    if (back)
    {
        k.ens(f, k.b.atom(kind, k.b.text(k.F(f, 0), "p"), 0, k.at()));
    }
    std::vector<const Stmt*> body;
    if (write)
    {
        body.push_back(k.store(k.pn(f->param_var(0)), k.num(k.i32, "1")));
    }
    else
    {
        const Var* x {k.local(f, "x", k.i32)};
        body.push_back(k.decl(x, k.deref(k.pn(f->param_var(0)))));
    }
    f->body = k.blk(body);
    k.done(f);
    return f;
}

// `void cbuse(T fp, int *p) requires(fp != 0) requires(<kind>(*p)) ensures(<kind>(*p)) { fp(p); }`
void sel_ptr_caller(Kit& k, FnType* t, AtomKind kind)
{
    const Type ip {k.ptr(k.i32)};
    Function* f {k.fn("cbuse", k.vd, {{"fp", FnSel::ptr(t)}, {"p", ip}})};
    k.req(f, FnSel::nonnull(k, t, k.F(f, 0)));
    k.req(f, k.b.atom(kind, k.b.text(k.F(f, 1), "p"), 0, k.at()));
    k.ens(f, k.b.atom(kind, k.b.text(k.F(f, 1), "p"), 0, k.at()));
    f->body = k.blk({k.es(k.call(t->call, {k.pn(f->param_var(1)), k.b.text(k.pv(f, 0), "fp")}))});
    k.done(f);
}

// A `static` local `n` of `count` and its implicit atom on `f`
Global* sel_static(Kit& k, const Function* owner)
{
    Global* g {k.prog.add_global("n", k.i32, k.at(), owner)};
    g->init_kind = GlobalInit::Value;
    g->value = "0";
    return g;
}

void sel_implicit(Kit& k, Function* f, const Global* g, int amount)
{
    const SrcLoc l {f->loc};
    f->requires_.push_back(Clause {k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, l), amount, l, true), l});
    f->ensures_.push_back(Clause {k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, l), amount, l, true), l});
}

// An `owning` `static` pointer local of `owner` (null at the start), the deep atom that follows every implicit atom of one, and the two together on `f` (decision 0054 item 5)
Global* sel_owning_static(Kit& k, const Function* owner)
{
    Global* g {k.prog.add_global("p", k.ptr(k.i32), k.at(), owner)};
    g->init_kind = Global::Init::Null;
    g->owning = true;
    return g;
}

const Expr* sel_deep(Kit& k, const Global* g, const SrcLoc& l)
{
    const Expr* v1 {k.b.deref(k.b.global_addr(g, l), l)};
    const Expr* eq {k.b.binary(BinaryOp::Eq, v1, k.b.null_const(g->type, l), l)};
    const Expr* site {k.b.atom(AtomKind::OwnsBlock, k.b.deref(k.b.global_addr(g, l), l), -1, l)};
    return k.b.binary(BinaryOp::LOr, eq, site, l);
}

void sel_owned(Kit& k, Function* f, const Global* g, int amount)
{
    const SrcLoc l {f->loc};
    f->requires_.push_back(Clause {k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, l), amount, l, true), l});
    f->requires_.push_back(Clause {sel_deep(k, g, l), l});
    f->ensures_.push_back(Clause {k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, l), amount, l, true), l});
    f->ensures_.push_back(Clause {sel_deep(k, g, l), l});
}

// A `static` local array `int a[2] = {0, 0}` of `owner`: `Builder::global_atom` writes its implicit atom as `owns_range` over the whole array (decision 0063 item 7)
Global* sel_static_array(Kit& k, const Function* owner)
{
    Global* g {k.prog.add_global("a", k.prog.array_of(k.i32, 2U), k.at(), owner)};
    for (int i {0}; i < 2; ++i)
    {
        GlobalLeaf l;
        l.kind = GlobalInit::Value;
        l.value = "0";
        l.init = k.num(k.i32, "0");
        g->elems.push_back(l);
    }
    g->rest = ArrayRest::Zero;
    return g;
}

// Record 0076 item 8: `int cb(int x, int (*f)(int)) { static int n; n = x; f(x); check(n == x); return 0; }`, `cb` of external linkage and converted nowhere.  With `escaped`
// the trusted method, the dispatcher and `cb` (a caller through the type) carry `n`'s atom and the `check` fails; without (the `static` function's twin) it verifies
void sel_escaped(Kit& k, bool escaped, bool array = false)
{
    FnType* t {sel_int_type(k, false)};
    Function* cb {k.fn("cb", k.i32, {{"x", k.i32}, {"fp", FnSel::ptr(t)}})};
    Global* n {array ? sel_static_array(k, cb) : sel_static(k, cb)};
    // `n`, or the array's element `a[0]`
    const auto cell = [&]()
    {
        const Expr* g {k.b.global_addr(n, k.at())};
        return array ? k.b.elem_addr(g, k.num(k.i32, "0"), k.at()) : g;
    };
    k.req(cb, FnSel::nonnull(k, t, k.F(cb, 1)));
    sel_implicit(k, cb, n, 0);
    const Expr* call {k.call(t->call, {k.pv(cb, 0), k.b.text(k.pv(cb, 1), "fp")})};
    const SrcLoc at {k.at()};
    cb->body = k.blk({k.store(cell(), k.pv(cb, 0)), k.es(call), k.b.check(k.eq(k.deref(cell()), k.pv(cb, 0)), at),
                      k.ret(k.num(k.i32, "0"))});
    k.done(cb);
    if (escaped)
    {
        sel_implicit(k, t->ext, n, 0);
        sel_implicit(k, t->call, n, 0);
        k.fail("check", at);
    }
    FnSel::body(k, t);
}

void define_fnptr_cases()
{
    lc("fnptr_int",
       "a contract type over integers, two implementers: the dispatcher proves each satisfies the type and a caller learns the type's ensures",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, true)};
           Function* inc {sel_inc(k, "inc", "1000")};
           Function* dbl {sel_inc(k, "inc2", "100")};
           std::vector<SrcLoc> sites;
           sel_register(k, t, {inc, dbl}, sites);
           sel_caller(k, t, true);
           FnSel::body(k, t);
           k.require_map("internal", "control may reach the end of `int (int)`");
       });
    lc("fnptr_int_vacuity", "the same with check(false) after the call: it fails",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, true)};
           Function* inc {sel_inc(k, "inc", "1000")};
           std::vector<SrcLoc> sites;
           sel_register(k, t, {inc}, sites);
           SrcLoc vac;
           sel_caller(k, t, true, nullptr, true, &vac);
           FnSel::body(k, t);
           k.fail("check", vac);
       });
    lc("fnptr_int_weak_ensures",
       "an implementer that promises less than the type: the dispatcher's postcondition row of that branch, category function-type at the conversion",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, true)};
           Function* inc {sel_inc(k, "inc", "1000", true)};
           std::vector<SrcLoc> sites;
           sel_register(k, t, {inc}, sites);
           sel_caller(k, t, true);
           FnSel::body(k, t);
           k.fail("function-type", sites[0U], 1U, "", "[postcondition]");
       });
    lc("fnptr_int_strong_requires",
       "an implementer that requires more than the type gives: its precondition row in the branch, category function-type",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, true)};
           Function* inc {sel_inc(k, "inc", "1000")};
           Function* strong {sel_inc(k, "strong", "50")};
           std::vector<SrcLoc> sites;
           sel_register(k, t, {inc, strong}, sites);
           sel_caller(k, t, true);
           FnSel::body(k, t);
           k.fail("function-type", sites[1U], 1U, "", "[precondition]");
       });
    lc("fnptr_int_plain_strong_requires",
       "a plain type has the empty contract: an implementer with a precondition does not satisfy it",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, false)};
           // one conjunct: a failed `a && b` would be reported once for each
           Function* inc {k.fn("inc", k.i32, {{"x", k.i32}})};
           k.req(inc, k.le_c(k.F(inc, 0), k.i32, "1000"));
           inc->body = k.blk({k.ret(k.add(k.pv(inc, 0), k.num(k.i32, "1")))});
           k.done(inc);
           std::vector<SrcLoc> sites;
           sel_register(k, t, {inc}, sites);
           Function* use {k.fn("use", k.vd, {{"fp", FnSel::ptr(t)}})};
           k.req(use, FnSel::nonnull(k, t, k.F(use, 0)));
           use->body = k.blk({k.es(k.call(t->call, {k.num(k.i32, "1"), k.pv(use, 0)}))});
           k.done(use);
           FnSel::body(k, t);
           k.fail("function-type", sites[0U], 1U, "", "[precondition]");
       });
    lc("fnptr_int_call_null",
       "a call through a pointer not known to be non-null: null-dereference at the call, with a note",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, true)};
           Function* inc {sel_inc(k, "inc", "1000")};
           std::vector<SrcLoc> sites;
           sel_register(k, t, {inc}, sites);
           SrcLoc at;
           sel_caller(k, t, false, &at);
           FnSel::body(k, t);
           k.fail_with_note("null-dereference", at, at.line);
       });
    lc("fnptr_two_types",
       "one function converted to two types of one signature has one number and a branch in each dispatcher",
       [](Kit& k)
       {
           FnType* t1 {sel_int_type(k, true)};
           FnType* t2 {
               FnSel::type(k, "int (int)", k.i32, {k.i32},
                           [](Kit& kk, Function* f)
                           {
                               kk.req(f, kk.land(kk.ge_c(kk.F(f, 0), kk.i32, "0"), kk.le_c(kk.F(f, 0), kk.i32, "10")));
                           })};
           Function* inc {sel_inc(k, "inc", "1000")};
           std::vector<SrcLoc> sites;
           sel_register(k, t1, {inc}, sites);
           Function* reg2 {k.fn("reg2", k.vd)};
           const Var* p {k.local(reg2, "p", FnSel::ptr(t2))};
           reg2->body = k.blk({k.decl(p, FnSel::value(k, t2, inc))});
           k.done(reg2);
           FnSel::body(k, t1);
           FnSel::body(k, t2);
           k.text_checks.push_back(
               [](const std::string& vpr)
               {
                   const size_t a {vpr.find("== 1) {")};
                   return a != std::string::npos && vpr.find("== 1) {", a + 1U) != std::string::npos
                              ? std::string()
                              : std::string("the two dispatchers do not both branch on the number 1");
               });
       });
    lc("fnptr_no_implementer",
       "a type with a call and no implementer in the unit: the dispatcher is the trusted call alone",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, true)};
           sel_caller(k, t, true);
           FnSel::body(k, t);
       });
    lc("fnptr_void_type", "a type with no parameters and no result: the branch's call and return",
       [](Kit& k)
       {
           FnType* t {FnSel::type(k, "void (void)", k.vd, {})};
           Function* note {k.fn("note", k.vd)};
           note->body = k.blk({});
           k.done(note);
           std::vector<SrcLoc> sites;
           sel_register(k, t, {note}, sites);
           Function* use {k.fn("use", k.vd, {{"fp", FnSel::ptr(t)}})};
           k.req(use, FnSel::nonnull(k, t, k.F(use, 0)));
           use->body = k.blk({k.es(k.call(t->call, {k.pv(use, 0)}))});
           k.done(use);
           FnSel::body(k, t);
       });
    lc("fnptr_plain_pointer_parameter",
       "a plain type over a pointer: the dispatcher passes it on with no liveness row of its own (the caller through the type draws it)",
       [](Kit& k)
       {
           const Type ip {k.ptr(k.i32)};
           FnType* t {FnSel::type(k, "int (int *)", k.i32, {ip})};
           Function* seven {k.fn("seven", k.i32, {{"p", ip}})};
           seven->body = k.blk({k.ret(k.num(k.i32, "7"))});
           k.done(seven);
           std::vector<SrcLoc> sites;
           sel_register(k, t, {seven}, sites);
           Function* use {k.fn("use", k.i32, {{"fp", FnSel::ptr(t)}})};
           k.req(use, FnSel::nonnull(k, t, k.F(use, 0)));
           use->body = k.blk({k.ret(k.call(t->call, {k.nul(ip), k.pv(use, 0)}))});
           k.done(use);
           FnSel::body(k, t);
           k.text_checks.push_back(
               [](const std::string& vpr)
               {
                   return vpr.find("perm(lvloc(") == std::string::npos
                              ? std::string()
                              : std::string("a liveness term where no pointer has one");
               });
       });
    lc("fnptr_cell_owns", "a type that owns a cell through a pointer parameter: the atoms pass through the dispatcher",
       [](Kit& k)
       {
           FnType* t {sel_ptr_type(k, AtomKind::Owns)};
           Function* set {sel_cell_fn(k, "set", AtomKind::Owns, true, true)};
           Function* get {sel_cell_fn(k, "get", AtomKind::Reads, true, false)};
           std::vector<SrcLoc> sites;
           sel_register(k, t, {set, get}, sites);
           sel_ptr_caller(k, t, AtomKind::Owns);
           FnSel::body(k, t);
       });
    lc("fnptr_cell_not_given_back",
       "an implementer that does not give the cell back: the dispatcher's return row of that branch",
       [](Kit& k)
       {
           FnType* t {sel_ptr_type(k, AtomKind::Owns)};
           Function* drop {sel_cell_fn(k, "drop", AtomKind::Owns, false, true)};
           std::vector<SrcLoc> sites;
           sel_register(k, t, {drop}, sites);
           sel_ptr_caller(k, t, AtomKind::Owns);
           FnSel::body(k, t);
           // the branch's return rows: the second of the six is the one that fails
           k.fail_only("function-type", sites[0U], 6U, 1U, "returns without owning");
       });
    lc("fnptr_cell_needs_permission",
       "an implementer that owns where the type only reads: its permission row in the branch",
       [](Kit& k)
       {
           FnType* t {sel_ptr_type(k, AtomKind::Reads)};
           Function* set {sel_cell_fn(k, "set", AtomKind::Owns, true, true)};
           std::vector<SrcLoc> sites;
           sel_register(k, t, {set}, sites);
           sel_ptr_caller(k, t, AtomKind::Reads);
           FnSel::body(k, t);
           // the branch's call rows: the fourth of the ten permission rows is the one that fails
           k.fail_only("function-type", sites[0U], 10U, 3U, "calls `set`, which needs to own");
       });
    for (const bool two : {false, true})
    {
        lc(two ? "fnptr_old_broken" : "fnptr_old",
           two ? "the implementer adds two where the type adds one (its own contract over old says so): the branch's postcondition row"
               : "a type whose ensures reads the entry value: `*p == old(*p) + 1`",
           [two](Kit& k)
           {
               const Type ip {k.ptr(k.i32)};
               // `owns(*p) && *p < 100` in, `owns(*p) && *p == old(*p) + step` out
               const auto contract = [](const char* step)
               {
                   return [step](Kit& kk, Function* f)
                   {
                       kk.req(f, kk.land(kk.b.atom(AtomKind::Owns, kk.b.text(kk.F(f, 0), "p"), 0, kk.at()),
                                         kk.lt(kk.deref(kk.b.text(kk.F(f, 0), "p")), kk.num(kk.i32, "100"))));
                       kk.ens(f, kk.land(kk.b.atom(AtomKind::Owns, kk.b.text(kk.F(f, 0), "p"), 0, kk.at()),
                                         kk.eq(kk.deref(kk.b.text(kk.F(f, 0), "p")),
                                               kk.add(kk.old(kk.deref(kk.b.text(kk.F(f, 0), "p"))),
                                                      kk.num(kk.i32, step)))));
                   };
               };
               FnType* t {FnSel::type(k, "void (int *)", k.vd, {ip}, contract("1"))};
               Function* bump {k.fn("bump", k.vd, {{"p", ip}})};
               contract(two ? "2" : "1")(k, bump);
               bump->body = k.blk({k.store(k.pn(bump->param_var(0)),
                                           k.add(k.deref(k.pn(bump->param_var(0))), k.num(k.i32, two ? "2" : "1")))});
               k.done(bump);
               std::vector<SrcLoc> sites;
               sel_register(k, t, {bump}, sites);
               Function* use {k.fn("cbuse", k.vd, {{"fp", FnSel::ptr(t)}, {"p", ip}})};
               k.req(use, FnSel::nonnull(k, t, k.F(use, 0)));
               const auto P = [&k, use]()
               {
                   return k.b.text(k.F(use, 1), "p");
               };
               k.req(use, k.land(k.b.atom(AtomKind::Owns, P(), 0, k.at()), k.lt(k.deref(P()), k.num(k.i32, "100"))));
               k.ens(use, k.land(k.b.atom(AtomKind::Owns, P(), 0, k.at()),
                                 k.eq(k.deref(P()), k.add(k.old(k.deref(P())), k.num(k.i32, "1")))));
               use->body = k.blk({k.es(k.call(t->call, {k.pn(use->param_var(1)), k.b.text(k.pv(use, 0), "fp")}))});
               k.done(use);
               FnSel::body(k, t);
               if (two)
               {
                   k.fail("function-type", sites[0U], 1U, "", "[postcondition]");
               }
           });
    }
    lc("fnptr_block_kept",
       "a function that hands a new block to its caller, converted to a type that does not: the block is left over in its branch",
       [](Kit& k)
       {
           const Type ip {k.ptr(k.i32)};
           FnType* t {FnSel::type(k, "int *(void)", ip, {})};
           Function* a {heap_alloc_view(k, "malloc", k.i32, false)};
           Function* make {k.fn("make", ip)};
           make->result_init = InitMarker::RefToUninit;
           k.ens(make, k.lor(k.eq(k.R(make), k.nul(ip)), k.b.atom(AtomKind::OwnsBlock, k.R(make), -1, k.at())));
           make->body = k.blk({k.ret(k.call(a, {}))});
           k.done(make);
           std::vector<SrcLoc> sites;
           sel_register(k, t, {make}, sites);
           FnSel::body(k, t);
           k.fail("function-type", sites[0U], 1U, "", "[leak]");
       });
    lc("fnptr_static_local_atoms",
       "the trusted method and the dispatcher hold the implementer's implicit atom of a `static` local and give it back",
       [](Kit& k)
       {
           FnType* t {FnSel::type(k, "void (void)", k.vd, {})};
           Function* count {k.fn("count", k.vd)};
           Global* n {sel_static(k, count)};
           sel_implicit(k, count, n, 0);
           count->body = k.blk({k.store(k.b.global_addr(n, k.at()), k.num(k.i32, "1"))});
           k.done(count);
           std::vector<SrcLoc> sites;
           sel_register(k, t, {count}, sites);
           sel_implicit(k, t->ext, n, 0);
           sel_implicit(k, t->call, n, 0);
           Function* use {k.fn("use", k.vd, {{"fp", FnSel::ptr(t)}})};
           k.req(use, FnSel::nonnull(k, t, k.F(use, 0)));
           sel_implicit(k, use, n, 0);
           use->body = k.blk({k.es(k.call(t->call, {k.pv(use, 0)}))});
           k.done(use);
           FnSel::body(k, t);
       });
    lc("fnptr_ext_escaped_static",
       "record 0076 item 8: the trusted method carries an escaped function's `static` local, so a call through a pointer does not leave its value known",
       [](Kit& k)
       {
           sel_escaped(k, true);
       });
    lc("fnptr_ext_static_not_escaped",
       "the same function with internal linkage and converted nowhere: no atom on the trusted method, and the `check` holds",
       [](Kit& k)
       {
           sel_escaped(k, false);
       });
    lc("fnptr_ext_escaped_static_array",
       "record 0076 item 8 over a `static` array: the trusted method carries `owns_range` of it, so an element read after the call is unknown",
       [](Kit& k)
       {
           sel_escaped(k, true, true);
       });
    lc("fnptr_ext_static_array_not_escaped",
       "the same function with internal linkage and converted nowhere: the element keeps its value",
       [](Kit& k)
       {
           sel_escaped(k, false, true);
       });
    lc("fnptr_ext_static_atoms",
       "two `static` locals on the trusted method, an implementer's and an escaped function's: a caller through the type carries both",
       [](Kit& k)
       {
           FnType* t {FnSel::type(k, "void (void)", k.vd, {})};
           Function* count {k.fn("count", k.vd)};
           Global* n {sel_static(k, count)};
           sel_implicit(k, count, n, 0);
           count->body = k.blk({k.store(k.b.global_addr(n, k.at()), k.num(k.i32, "1"))});
           k.done(count);
           Function* other {k.fn("other", k.vd)};
           Global* m {sel_static(k, other)};
           sel_implicit(k, other, m, 0);
           other->body = k.blk({k.store(k.b.global_addr(m, k.at()), k.num(k.i32, "2"))});
           k.done(other);
           std::vector<SrcLoc> sites;
           sel_register(k, t, {count}, sites);
           Function* use {k.fn("use", k.vd, {{"fp", FnSel::ptr(t)}})};
           k.req(use, FnSel::nonnull(k, t, k.F(use, 0)));
           for (Function* f : {t->ext, t->call, use})
           {
               sel_implicit(k, f, n, 0);
               sel_implicit(k, f, m, 1);
           }
           use->body = k.blk({k.es(k.call(t->call, {k.pv(use, 0)}))});
           k.done(use);
           FnSel::body(k, t);
       });
    lc("fnptr_ext_owning_static",
       "an escaped function's `owning` `static` local on the trusted method: the atom and its block site are accepted, and the tie row of a contract without a body refuses it (fails closed)",
       [](Kit& k)
       {
           FnType* t {FnSel::type(k, "void (void)", k.vd, {})};
           Function* keep {k.fn("keep", k.vd)};
           Global* g {sel_owning_static(k, keep)};
           sel_owned(k, keep, g, 0);
           keep->body = k.blk({});
           k.done(keep);
           Function* use {k.fn("use", k.vd, {{"fp", FnSel::ptr(t)}})};
           k.req(use, FnSel::nonnull(k, t, k.F(use, 0)));
           for (Function* f : {t->ext, t->call, use})
           {
               sel_owned(k, f, g, 0);
           }
           use->body = k.blk({k.es(k.call(t->call, {k.pv(use, 0)}))});
           k.done(use);
           FnSel::body(k, t);
           k.fail_only("permission", t->loc, 2U, 0U);
       });
    lc("fnptr_struct_parameter", "a structure passed by value: the dispatcher passes the aggregate of its copy's reads",
       [](Kit& k)
       {
           StructType* s {k.strukt("pair", {{"a", k.i32}, {"b", k.i32}})};
           FnType* t {FnSel::type(k, "int (struct pair)", k.i32, {k.st(s)})};
           Function* first {k.fn("first", k.i32, {{"q", k.st(s)}})};
           first->mark_address_taken(first->param_var(0));
           first->body = k.blk({k.ret(k.leaf(k.addr(first->param_var(0)), 0))});
           k.done(first);
           std::vector<SrcLoc> sites;
           sel_register(k, t, {first}, sites);
           FnSel::body(k, t);
       });
    lc("fnptr_local_and_operators",
       "a local without an initializer, `?:` of two conversions, `==`, `!=`, a condition, a loop that reassigns the pointer and a call of it",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, true)};
           Function* inc {sel_inc(k, "inc", "1000")};
           Function* dbl {sel_inc(k, "inc2", "1000")};
           Function* f {k.fn("pick", k.i32, {{"c", k.i32}, {"n", k.i32}})};
           k.req(f, k.land(k.ge_c(k.F(f, 1), k.i32, "0"), k.le_c(k.F(f, 1), k.i32, "10")));
           const Var* g {k.local(f, "g", FnSel::ptr(t))};
           const Var* h {k.local(f, "h", FnSel::ptr(t))};
           const Var* i {k.local(f, "i", k.i32)};
           const Stmt* pick {k.asg(g, k.cond(k.tb(k.pv(f, 0)), FnSel::value(k, t, inc), FnSel::value(k, t, dbl)))};
           const Stmt* c1 {k.chk(k.lor(k.eq(k.v(g), FnSel::value(k, t, inc)), k.eq(k.v(g), FnSel::value(k, t, dbl))))};
           const Stmt* c2 {k.chk(k.tb(k.v(g)))};
           const SrcLoc bad {k.at()};
           const Stmt* c3 {k.b.check(k.eq(k.v(g), FnSel::value(k, t, inc)), bad)};
           const Stmt* dh {k.decl(h, k.v(g))};
           const Stmt* di {k.decl(i, k.num(k.i32, "0"))};
           const Stmt* body {
               k.blk({k.asg(h, k.cond(k.tb(k.v(i)), k.v(g), k.v(h))), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))})};
           const Stmt* loop {k.whl(
               k.lt(k.v(i), k.pv(f, 1)),
               {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pv(f, 1)))), k.cl(FnSel::nonnull(k, t, k.v(h)))},
               {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, body)};
           f->body = k.blk({k.decl(g, nullptr), pick, c1, c2, c3, dh, di, loop,
                            k.ret(k.call(t->call, {k.num(k.i32, "1"), k.v(h)}))});
           k.done(f);
           FnSel::body(k, t);
           k.fail("check", bad);
       });
    lc("fnptr_uninitialized", "a call through a local pointer that may hold no value: uninitialized at the read",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, true)};
           Function* f {k.fn("u", k.vd)};
           const Var* g {k.local(f, "g", FnSel::ptr(t))};
           const Stmt* d {k.decl(g, nullptr)};
           const SrcLoc s {k.at()};
           const Expr* read {k.b.local(g, s)};
           f->body = k.blk({d, k.es(k.call(t->call, {k.num(k.i32, "1"), read}))});
           k.done(f);
           FnSel::body(k, t);
           k.fail("uninitialized", s);
       });

    // ---- the typing rule (record 0076 items 2 and 3) ----
    const auto two_types = [](Kit& k)
    {
        FnType* t1 {sel_int_type(k, false)};
        FnType* t2 {FnSel::type(k, "int (int)", k.i32, {k.i32})};
        return std::make_pair(t1, t2);
    };
    const auto one_impl = [](Kit& k, FnType* t)
    {
        Function* f {k.fn("zero", k.i32, {{"x", k.i32}})};
        f->body = k.blk({k.ret(k.num(k.i32, "0"))});
        k.done(f);
        std::vector<SrcLoc> sites;
        sel_register(k, t, {f}, sites);
        return f;
    };
    // `void v(K1 a, K2 b) { <stmt> }` with one implementer of each
    const auto two_values = [=](Kit& k, const std::function<const Stmt*(Kit&, Function*, FnType*, FnType*)>& s)
    {
        const auto [t1, t2] = two_types(k);
        one_impl(k, t1);
        Function* g {k.fn("one", k.i32, {{"x", k.i32}})};
        g->body = k.blk({k.ret(k.num(k.i32, "1"))});
        k.done(g);
        Function* reg {k.fn("reg_two", k.vd)};
        const Var* p {k.local(reg, "p", FnSel::ptr(t2))};
        reg->body = k.blk({k.decl(p, FnSel::value(k, t2, g))});
        k.done(reg);
        Function* f {k.fn("v", k.vd, {{"a", FnSel::ptr(t1)}, {"b", FnSel::ptr(t2)}})};
        f->body = k.blk({s(k, f, t1, t2)});
        k.done(f);
        FnSel::body(k, t1);
        FnSel::body(k, t2);
    };
    rc("fnptr_rej_wrong_number", "which no function converted to that type has",
       [=](Kit& k)
       {
           two_values(k,
                      [](Kit& kk, Function* f, FnType* t1, FnType*)
                      {
                          return kk.chk(kk.eq(kk.pv(f, 0), kk.num(FnSel::ptr(t1), "7")));
                      });
       });
    rc("fnptr_rej_number_of_another_type", "which no function converted to that type has",
       [=](Kit& k)
       {
           two_values(k,
                      [](Kit& kk, Function* f, FnType* t1, FnType*)
                      {
                          return kk.chk(kk.eq(kk.pv(f, 0), kk.num(FnSel::ptr(t1), "2")));
                      });
       });
    rc("fnptr_rej_argument_of_another_type", "an operation on a pointer to a function",
       [=](Kit& k)
       {
           two_values(k,
                      [](Kit& kk, Function* f, FnType*, FnType* t2)
                      {
                          return kk.es(kk.call(t2->call, {kk.num(kk.i32, "0"), kk.pv(f, 0)}));
                      });
       });
    rc("fnptr_rej_assign_another_type", "the initializer of 'x' has type pointer to",
       [=](Kit& k)
       {
           two_values(k,
                      [](Kit& kk, Function* f, FnType* t1, FnType*)
                      {
                          const Var* x {kk.local(f, "x", FnSel::ptr(t1))};
                          return kk.decl(x, kk.pv(f, 1));
                      });
       });
    rc("fnptr_rej_equality_of_two_types", "an operation on a pointer to a function",
       [=](Kit& k)
       {
           two_values(k,
                      [](Kit& kk, Function* f, FnType*, FnType*)
                      {
                          return kk.chk(kk.eq(kk.pv(f, 0), kk.pv(f, 1)));
                      });
       });
    rc("fnptr_rej_ordering", "an operation on a pointer to a function",
       [=](Kit& k)
       {
           two_values(k,
                      [](Kit& kk, Function* f, FnType*, FnType*)
                      {
                          return kk.chk(kk.lt(kk.pv(f, 0), kk.pv(f, 0)));
                      });
       });
    rc("fnptr_rej_arithmetic", "an operation on a pointer to a function",
       [=](Kit& k)
       {
           two_values(k,
                      [](Kit& kk, Function* f, FnType*, FnType*)
                      {
                          return kk.es(kk.add(kk.pv(f, 0), kk.pv(f, 0)));
                      });
       });
    rc("fnptr_rej_conversion", "an operation on a pointer to a function",
       [=](Kit& k)
       {
           two_values(k,
                      [](Kit& kk, Function* f, FnType*, FnType*)
                      {
                          return kk.es(kk.cv(kk.i64, kk.pv(f, 0)));
                      });
       });
    rc("fnptr_rej_measure", "in a measure",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, false)};
           Function* f {k.fn("m", k.vd, {{"fp", FnSel::ptr(t)}})};
           k.dec(f, k.cond(k.tb(k.F(f, 0)), k.num(k.i32, "1"), k.num(k.i32, "0")));
           f->body = k.blk({});
           k.done(f);
           FnSel::body(k, t);
       });

    // ---- the positions this version refuses ----
    rc("fnptr_rej_member", "the member 'cb' of struct box is a pointer to a function",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, false)};
           k.strukt("box", {{"cb", FnSel::ptr(t)}});
           FnSel::body(k, t);
       });
    rc("fnptr_rej_global", "the global 'g' is a pointer to a function",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, false)};
           Global* g {k.prog.add_global("g", FnSel::ptr(t), k.at())};
           g->init_kind = GlobalInit::Value;
           g->value = "0";
           FnSel::body(k, t);
       });
    rc("fnptr_rej_address_taken", "is taken",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, false)};
           Function* f {k.fn("a", k.vd)};
           k.cell(f, "g", FnSel::ptr(t));
           f->body = k.blkc({});
           k.done(f);
           FnSel::body(k, t);
       });
    rc("fnptr_rej_pointer_to", "pointers to functions",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, false)};
           Function* f {k.fn("a", k.vd, {{"pp", k.ptr(FnSel::ptr(t))}})};
           f->body = k.blk({});
           k.done(f);
           FnSel::body(k, t);
       });
    rc("fnptr_rej_result", "the result of 'r' is a pointer to a function",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, false)};
           Function* f {k.fn("r", FnSel::ptr(t))};
           f->body = k.blk({k.ret(k.b.fn_null(t, k.at()))});
           k.done(f);
           FnSel::body(k, t);
       });
    rc("fnptr_rej_declared_only", "has no body here and takes a pointer to a function",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, false)};
           Function* f {k.fn("ext_take", k.vd, {{"fp", FnSel::ptr(t)}})};
           k.trusted(f);
           k.done(f);
           FnSel::body(k, t);
       });
    rc("fnptr_rej_pure_parameter", "specification function",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, false)};
           Function* f {k.fn("p", k.bl, {{"fp", FnSel::ptr(t)}})};
           f->pure = true;
           f->pure_body = k.yes();
           k.done(f);
           FnSel::body(k, t);
       });
    rc("fnptr_rej_switch", "a `switch` on a pointer to a function",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, false)};
           Function* f {k.fn("s", k.vd, {{"fp", FnSel::ptr(t)}})};
           const int id {k.jid()};
           f->body = k.blk({k.sw(k.pv(f, 0), k.blk({k.dflt(), k.brk(id)}), id)});
           k.done(f);
           FnSel::body(k, t);
       });

    // ---- the two synthesized functions (record 0076 item 5) ----
    const auto with_two = [](Kit& k, const std::function<void(Kit&, FnType*)>& tamper)
    {
        FnType* t {sel_int_type(k, true)};
        Function* inc {sel_inc(k, "inc", "1000")};
        Function* inc2 {sel_inc(k, "inc2", "100")};
        std::vector<SrcLoc> sites;
        sel_register(k, t, {inc, inc2}, sites);
        FnSel::body(k, t);
        tamper(k, t);
    };
    const auto stmts_of = [](FnType* t) -> std::vector<const Stmt*>&
    {
        return const_cast<Stmt*>(t->call->body)->stmts;
    };
    rc("fnptr_rej_duplicate_branch", "a branch of the dispatcher of `int (int)`",
       [=](Kit& k)
       {
           with_two(k,
                    [=](Kit&, FnType* t)
                    {
                        stmts_of(t)[1U] = stmts_of(t)[0U];
                    });
       });
    rc("fnptr_rej_missing_branch", "does not have one branch for each function converted",
       [=](Kit& k)
       {
           with_two(k,
                    [=](Kit&, FnType* t)
                    {
                        stmts_of(t).erase(stmts_of(t).begin() + 1);
                    });
       });
    rc("fnptr_rej_branch_of_no_implementer", "does not have one branch for each function converted",
       [=](Kit& k)
       {
           with_two(k,
                    [=](Kit&, FnType* t)
                    {
                        stmts_of(t).insert(stmts_of(t).begin(), stmts_of(t)[0U]);
                    });
       });
    rc("fnptr_rej_branch_wrong_function", "a branch of the dispatcher of `int (int)`",
       [=](Kit& k)
       {
           with_two(k,
                    [=](Kit&, FnType* t)
                    {
                        const_cast<Stmt*>(stmts_of(t)[0U])->fn_impl = t->implementers[1U].f;
                    });
       });
    rc("fnptr_rej_branch_argument", "a branch of the dispatcher of `int (int)`",
       [=](Kit& k)
       {
           with_two(k,
                    [=](Kit& kk, FnType* t)
                    {
                        const Stmt* r {stmts_of(t)[0U]->then_body};
                        Expr* c {const_cast<Expr*>(r->expr)};
                        c->args[0U] = kk.num(kk.i32, "0");
                    });
       });
    rc("fnptr_rej_tail_missing", "does not end with the call of its trusted method",
       [=](Kit& k)
       {
           with_two(k,
                    [=](Kit& kk, FnType* t)
                    {
                        stmts_of(t).back() = kk.ret(kk.num(kk.i32, "0"));
                    });
       });
    rc("fnptr_rej_ext_has_body", "has a body or another reason",
       [=](Kit& k)
       {
           with_two(k,
                    [=](Kit& kk, FnType* t)
                    {
                        t->ext->body = kk.blk({kk.ret(kk.num(kk.i32, "0"))});
                    });
       });
    rc("fnptr_rej_ext_reason", "has a body or another reason",
       [=](Kit& k)
       {
           with_two(k,
                    [](Kit&, FnType* t)
                    {
                        t->ext->trusted_reason = "declared here, defined in another unit";
                    });
       });
    rc("fnptr_rej_ext_extra_ensures", "is not the dispatcher's, clause for clause",
       [=](Kit& k)
       {
           with_two(k,
                    [](Kit& kk, FnType* t)
                    {
                        kk.ens(t->ext, kk.eq(kk.R(t->ext), kk.num(kk.i32, "0")));
                    });
       });
    rc("fnptr_rej_ext_changed_ensures", "is not the dispatcher's, clause for clause",
       [=](Kit& k)
       {
           with_two(k,
                    [](Kit& kk, FnType* t)
                    {
                        t->ext->ensures_[0U].expr = kk.eq(kk.R(t->ext), kk.num(kk.i32, "0"));
                    });
       });
    rc("fnptr_rej_plain_type_with_a_clause", "a plain type, whose contract is empty",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, false)};
           sel_caller(k, t, true);
           k.ens(t->ext, k.eq(k.R(t->ext), k.num(k.i32, "0")));
           k.ens(t->call, k.eq(k.R(t->call), k.num(k.i32, "0")));
           FnSel::body(k, t);
       });
    rc("fnptr_rej_nonnull_missing", "does not end with `fp != NULL`",
       [=](Kit& k)
       {
           with_two(k,
                    [](Kit&, FnType* t)
                    {
                        t->call->requires_.pop_back();
                    });
       });
    rc("fnptr_rej_nonnull_outside", "the non-null clause outside a dispatcher",
       [=](Kit& k)
       {
           with_two(k,
                    [](Kit& kk, FnType*)
                    {
                        Function* f {kk.fn("o", kk.vd)};
                        Clause c {kk.cl(kk.yes())};
                        c.fn_nonnull = true;
                        f->requires_.push_back(c);
                        f->body = kk.blk({});
                        kk.done(f);
                    });
       });
    rc("fnptr_rej_branch_outside", "a dispatcher branch outside a dispatcher",
       [=](Kit& k)
       {
           with_two(k,
                    [](Kit& kk, FnType* t)
                    {
                        Function* f {kk.fn("o", kk.vd)};
                        const Stmt* s {kk.iff(kk.yes(), kk.blk({}))};
                        const_cast<Stmt*>(s)->fn_impl = t->implementers[0U].f;
                        f->body = kk.blk({s});
                        kk.done(f);
                    });
       });
    rc("fnptr_rej_call_of_ext", "outside its dispatcher",
       [=](Kit& k)
       {
           with_two(k,
                    [](Kit& kk, FnType* t)
                    {
                        Function* f {kk.fn("o", kk.vd)};
                        f->body = kk.blk({kk.es(kk.call(t->ext, {kk.num(kk.i32, "0"), kk.b.fn_null(t, kk.at())}))});
                        kk.done(f);
                    });
       });
    rc("fnptr_rej_implementer_signature", "its parameters and result are not that type's",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, false)};
           Function* wide {k.fn("wide", k.i64, {{"x", k.i64}})};
           wide->body = k.blk({k.ret(k.pv(wide, 0))});
           k.done(wide);
           std::vector<SrcLoc> sites;
           sel_register(k, t, {wide}, sites);
           FnSel::body(k, t);
       });
    const auto statics = [](Kit& k, const std::function<void(Kit&, FnType*, const Global*)>& add)
    {
        FnType* t {FnSel::type(k, "void (void)", k.vd, {})};
        Function* count {k.fn("count", k.vd)};
        Global* n {sel_static(k, count)};
        sel_implicit(k, count, n, 0);
        count->body = k.blk({k.store(k.b.global_addr(n, k.at()), k.num(k.i32, "1"))});
        k.done(count);
        std::vector<SrcLoc> sites;
        sel_register(k, t, {count}, sites);
        add(k, t, n);
        FnSel::body(k, t);
    };
    rc("fnptr_rej_implicit_twice", "its implicit atoms are a set",
       [=](Kit& k)
       {
           statics(k,
                   [](Kit& kk, FnType* t, const Global* n)
                   {
                       sel_implicit(kk, t->call, n, 0);
                       sel_implicit(kk, t->call, n, 1);
                   });
       });
    rc("fnptr_rej_implicit_missing_on_ext", "are not the dispatcher's",
       [=](Kit& k)
       {
           statics(k,
                   [](Kit& kk, FnType* t, const Global* n)
                   {
                       sel_implicit(kk, t->call, n, 0);
                   });
       });
    rc("fnptr_rej_implicit_extra_on_ext", "are not the dispatcher's",
       [=](Kit& k)
       {
           statics(k,
                   [](Kit& kk, FnType* t, const Global* n)
                   {
                       sel_implicit(kk, t->ext, n, 0);
                   });
       });
    rc("fnptr_rej_implicit_twice_on_ext", "its implicit atoms are a set",
       [=](Kit& k)
       {
           statics(k,
                   [](Kit& kk, FnType* t, const Global* n)
                   {
                       sel_implicit(kk, t->call, n, 0);
                       sel_implicit(kk, t->ext, n, 0);
                       sel_implicit(kk, t->ext, n, 1);
                   });
       });
    rc("fnptr_rej_implicit_read_only_group", "an atom of a string literal or a read-only object",
       [=](Kit& k)
       {
           statics(k,
                   [](Kit& kk, FnType* t, const Global*)
                   {
                       Global* r {kk.prog.add_global("tab", kk.prog.array_of(kk.i32, 1U), kk.at(), nullptr)};
                       GlobalLeaf l;
                       l.kind = GlobalInit::Value;
                       l.value = "1";
                       l.init = kk.num(kk.i32, "1");
                       r->elems.push_back(l);
                       r->read_only = true;
                       sel_implicit(kk, t->ext, r, 0);
                   });
       });
    // only the clauses the encoder writes after an implicit atom go with it: a fact of the local's value, assumed on the trusted method, is refused
    rc("fnptr_rej_implicit_companion", "a plain type, whose contract is empty",
       [=](Kit& k)
       {
           statics(k,
                   [](Kit& kk, FnType* t, const Global* n)
                   {
                       for (Function* f : {t->ext, t->call})
                       {
                           sel_implicit(kk, f, n, 0);
                           f->ensures_.push_back(
                               Clause {kk.eq(kk.deref(kk.b.global_addr(n, f->loc)), kk.num(kk.i32, "5")), f->loc});
                       }
                   });
       });
    const auto arrays = [](Kit& k, const std::function<void(Kit&, FnType*, const Global*)>& add)
    {
        FnType* t {FnSel::type(k, "void (void)", k.vd, {})};
        Function* count {k.fn("count", k.vd)};
        Global* n {sel_static_array(k, count)};
        sel_implicit(k, count, n, 0);
        count->body = k.blk({});
        k.done(count);
        std::vector<SrcLoc> sites;
        sel_register(k, t, {count}, sites);
        add(k, t, n);
        FnSel::body(k, t);
    };
    rc("fnptr_rej_implicit_array_missing_on_ext", "are not the dispatcher's",
       [=](Kit& k)
       {
           arrays(k,
                  [](Kit& kk, FnType* t, const Global* n)
                  {
                      sel_implicit(kk, t->call, n, 0);
                  });
       });
    rc("fnptr_rej_implicit_array_extra_on_ext", "are not the dispatcher's",
       [=](Kit& k)
       {
           arrays(k,
                  [](Kit& kk, FnType* t, const Global* n)
                  {
                      sel_implicit(kk, t->ext, n, 0);
                  });
       });
    rc("fnptr_rej_implicit_array_twice", "its implicit atoms are a set",
       [=](Kit& k)
       {
           arrays(k,
                  [](Kit& kk, FnType* t, const Global* n)
                  {
                      sel_implicit(kk, t->ext, n, 0);
                      sel_implicit(kk, t->ext, n, 1);
                      sel_implicit(kk, t->call, n, 0);
                  });
       });
    rc("fnptr_rej_implicit_array_wrong_count", "a plain type, whose contract is empty",
       [=](Kit& k)
       {
           arrays(k,
                  [](Kit& kk, FnType* t, const Global* n)
                  {
                      // one element of the two: not the whole array, so no implicit atom
                      const Expr* a {kk.b.global_atom(AtomKind::Owns, kk.b.global_addr(n, t->loc), 0, t->loc, true)};
                      const_cast<Expr*>(a)->b = kk.num(kk.i64, "1");
                      t->ext->ensures_.push_back(Clause {a, t->loc});
                  });
       });
    rc("fnptr_rej_implicit_block_twice", "one block of a `static` local twice",
       [=](Kit& k)
       {
           FnType* t {FnSel::type(k, "void (void)", k.vd, {})};
           Function* count {k.fn("count", k.vd)};
           Global* g {sel_owning_static(k, count)};
           sel_owned(k, count, g, 0);
           count->body = k.blk({});
           k.done(count);
           std::vector<SrcLoc> sites;
           sel_register(k, t, {count}, sites);
           for (Function* f : {t->ext, t->call})
           {
               sel_owned(k, f, g, 0);
               f->ensures_.push_back(Clause {sel_deep(k, g, f->loc), f->loc});
           }
           FnSel::body(k, t);
       });

    // ---- lowering's own refusal (record 0076 item 7: the encoder refuses a recursion through a pointer) ----
    rh("fnptr_recursion_reaches_lowering", "a recursion through a function pointer reached lowering",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, false)};
           Function* rec {k.fn("rec", k.i32, {{"x", k.i32}})};
           k.dec(rec, k.F(rec, 0));
           std::vector<SrcLoc> sites;
           const Expr* self {FnSel::value(k, t, rec)};
           rec->body = k.blk({k.ret(k.call(t->call, {k.pv(rec, 0), self}))});
           k.done(rec);
           FnSel::body(k, t);
       });
}

} // namespace
