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
        FnType* t {shell(k, c_name, ret, ps)};
        routines(k, t, ps, contract);
        return t;
    }

    // K alone: its value type, and no function (a node predicate stands before every routine: record 0071 item 2)
    static FnType* shell(Kit& k, const std::string& c_name, Type ret, const std::vector<Type>& ps)
    {
        std::vector<Param> params;
        for (const Type& t : ps)
        {
            Param p;
            p.type = t;
            p.loc = k.at();
            params.push_back(p);
        }
        return k.prog.add_fn_type(c_name, ret, params, k.at());
    }

    // K's two synthesized functions, `ps` as given to `shell`
    static void routines(Kit& k, FnType* t, const std::vector<Type>& ps, const Contract& contract)
    {
        t->contracted = static_cast<bool>(contract);
        auto make = [&]()
        {
            Function* f {k.prog.add_function(t->c_name, t->ret, t->loc, t->loc)};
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
        t->ext->trusted_reason = "a function this unit did not convert to `" + t->c_name + "`: another unit's proof";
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

// The clauses of `int (int)` with `requires 0 <= x <= 100`, `ensures x <= r <= 200` (a contract type), or none (the plain type)
FnSel::Contract sel_int_contract(bool contracted)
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
    return c;
}

FnType* sel_int_type(Kit& k, bool contracted)
{
    return FnSel::type(k, "int (int)", k.i32, {k.i32}, sel_int_contract(contracted));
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

// A function declared here and defined in another unit (record 0076 item 8 and answer 715)
Function* sel_declared(Kit& k, const std::string& name, Type ret, const std::vector<Kit::P>& ps = {})
{
    Function* f {k.fn(name, ret, ps)};
    k.trusted(f);
    k.done(f);
    return f;
}

// Record 0076 item 8: `void cb(int x) { static int n; n = x; fire(); check(n == x); }`, `fire` declared only.  With `carried`, `fire` carries `n`'s atom (`cb` has external
// linkage, so `fire` may call it back) and the `check` fails; without (the `static` function's twin) it verifies
void sel_declared_static(Kit& k, bool carried)
{
    Function* fire {sel_declared(k, "fire", k.vd)};
    Function* cb {k.fn("cb", k.vd, {{"x", k.i32}})};
    Global* n {sel_static(k, cb)};
    sel_implicit(k, cb, n, 0);
    if (carried)
    {
        sel_implicit(k, fire, n, 0);
    }
    const SrcLoc at {k.at()};
    cb->body = k.blk({k.store(k.b.global_addr(n, k.at()), k.pv(cb, 0)), k.es(k.call(fire, {})),
                      k.b.check(k.eq(k.deref(k.b.global_addr(n, k.at())), k.pv(cb, 0)), at)});
    k.done(cb);
    if (carried)
    {
        k.fail("check", at);
    }
}

// `keep` with an `owning` `static` `p` and `fire` declared only, both holding the atom and its block: `void keep() { [int* x = p; fire(); free(x) | p = NULL | ;] }`.
// Mode 0: `fire();` verifies; 1: `x` is freed after the call (the block `p` held before it may be gone: invalid-free); 2: `p = NULL` after the call drops the block (leak)
void sel_declared_owning(Kit& k, int mode)
{
    Function* fr {heap_free_view(k, k.i32)};
    Function* fire {sel_declared(k, "fire", k.vd)};
    Function* keep {k.fn("keep", k.vd)};
    Global* g {sel_owning_static(k, keep)};
    sel_owned(k, keep, g, 0);
    sel_owned(k, fire, g, 0);
    const auto value = [&]()
    {
        return k.deref(k.b.global_addr(g, k.at()));
    };
    std::vector<const Stmt*> body;
    const Var* x {nullptr};
    if (mode == 1)
    {
        x = k.local(keep, "x", g->type);
        body.push_back(k.decl(x, value()));
    }
    body.push_back(k.es(k.call(fire, {})));
    SrcLoc where;
    if (mode == 1)
    {
        const Expr* c {k.call(fr, {k.v(x)})};
        where = c->loc;
        body.push_back(k.es(c));
    }
    if (mode == 2)
    {
        const Stmt* st {k.store(k.b.global_addr(g, k.at()), k.nul(g->type))};
        where = st->loc;
        body.push_back(st);
    }
    keep->body = k.blkc(body);
    k.done(keep);
    if (mode == 1)
    {
        k.fail_only("invalid-free", where, 4U, 0U);
        // Silicon goes on with `x` taken as freed, which may be `p`'s block: the return does not show that `p` still holds it
        k.fail_only("permission", keep->end_loc, 12U, 7U);
    }
    if (mode == 2)
    {
        k.fail("leak", where);
    }
}

// The output atom `owns(*r)` (ghost amount `amount`) of an `int **` result of `make` and, with `block`, a written `owns_block(*r)` under it
void sel_covered_make(Kit& k, Function* make, int amount, bool block)
{
    const Type ipp {k.ptr(k.ptr(k.i32))};
    const Expr* cell {k.b.atom(AtomKind::Owns, k.R(make), amount, k.at())};
    const Expr* e {k.land(k.ne(k.R(make), k.nul(ipp)), cell)};
    if (block)
    {
        e = k.land(e, k.lor(k.eq(k.deref(k.R(make)), k.nul(k.ptr(k.i32))),
                            k.b.atom(AtomKind::OwnsBlock, k.deref(k.R(make)), -1, k.at())));
    }
    k.ens(make, e);
}

// Record 0076 item 8: how the owner of a `static` local hands it out, by the atom of its output: `T* give() ensures(r, r != NULL && owns(*r)) { return &g; }` (`Owns`, `Reads`,
// `Live`), `void put(T* p) ensures(owns(*p)) { stop(); }` (`Formal`: an output on a parameter, which the body never returns), or not at all (`None`: `void keep()`)
enum class SelHand
{
    None,
    Owns,
    Reads,
    Live,
    Formal
};
// The owner of a `static` local of type `t`, with the signature `how` asks for (add the local, then `sel_hand`)
Function* sel_hander(Kit& k, Type t, SelHand how)
{
    const Type pt {k.ptr(t)};
    if (how == SelHand::Formal)
    {
        return k.fn("put", k.vd, {{"p", pt}});
    }
    return how == SelHand::None ? k.fn("keep", k.vd) : k.fn("give", pt);
}
// Finishes the owner `f` of `g`: its implicit atom, the output atom, and the body: `before`, then `return &g;` (or, `Formal`, then `stop();`)
void sel_hand(Kit& k, Function* f, const Global* g, SelHand how, std::vector<const Stmt*> before = {})
{
    const Type pt {k.ptr(g->type)};
    if (g->owning)
    {
        sel_owned(k, f, g, 0);
    }
    else
    {
        sel_implicit(k, f, g, 0);
    }
    const AtomKind kind {how == SelHand::Reads  ? AtomKind::Reads
                         : how == SelHand::Live ? AtomKind::Live
                                                : AtomKind::Owns};
    if (how == SelHand::Formal)
    {
        Function* stop {k.fn("stop", k.vd)};
        stop->noreturn = true;
        k.trusted(stop);
        k.done(stop);
        // every function without a body carries the atom (a `noreturn` one in its `requires` alone)
        const SrcLoc l {stop->loc};
        stop->requires_.push_back(Clause {k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, l), 0, l, true), l});
        k.ens(f, k.b.atom(kind, k.b.text(k.F(f, 0), "p"), 1, k.at()));
        before.push_back(k.es(k.call(stop, {})));
    }
    else if (how != SelHand::None)
    {
        k.ens(f, k.land(k.ne(k.R(f), k.nul(pt)), k.b.atom(kind, k.R(f), 1, k.at())));
        before.push_back(k.ret(k.b.global_addr(g, k.at())));
    }
    f->body = k.blkc(before);
    k.done(f);
}

// Record 0076 item 8: `int* last` (a `static` of the owner), `int** make()` declared only with `ensures(r, r != NULL && owns(*r))`, which carries `last`'s atom; the owner calls
// it and checks that the result is not `&last`.  Where the owner also hands `last` out, `make`'s output is covered by `last`'s atom and the `check` fails; with no hand-out it
// verifies, since the two permissions are apart
void sel_handed_check(Kit& k, SelHand how)
{
    Function* make {sel_declared(k, "make", k.ptr(k.ptr(k.i32)))};
    Function* f {sel_hander(k, k.ptr(k.i32), how)};
    Global* n {k.prog.add_global("last", k.ptr(k.i32), k.at(), f)};
    n->init_kind = Global::Init::Null;
    // the implicit `ensures` atoms come before the output ones (decision 0052 item 2)
    sel_implicit(k, make, n, 0);
    sel_covered_make(k, make, 1, false);
    const Var* r {k.local(f, "r", k.ptr(k.ptr(k.i32)))};
    const SrcLoc at {k.at()};
    sel_hand(k, f, n, how, {k.decl(r, k.call(make, {})), k.b.check(k.ne(k.v(r), k.b.global_addr(n, k.at())), at)});
    if (how != SelHand::None)
    {
        k.fail("check", at);
    }
}

// `struct P { int x; int y; }` (with `array`, `{ int x; int a[2]; }`; with `nested`, `{ int x; struct In y; }`), a `static` `s` of `give`, which hands it out whole
struct SelPair
{
    Function* owner;
    Global* s;
    StructType* type;
};
SelPair sel_pair(Kit& k, bool array, bool nested = false)
{
    StructType* In {nullptr};
    if (nested)
    {
        In = k.prog.add_struct("In", "struct In", k.at());
        k.prog.add_member(In, "y", k.i32, k.at());
    }
    StructType* P {k.prog.add_struct("P", "struct P", k.at())};
    k.prog.add_member(P, "x", k.i32, k.at());
    if (array)
    {
        k.prog.add_member(P, "a", k.prog.array_of(k.i32, 2U), k.at());
    }
    else
    {
        k.prog.add_member(P, "y", nested ? k.st(In) : k.i32, k.at());
    }
    Function* f {sel_hander(k, k.st(P), SelHand::Owns)};
    Global* s {k.prog.add_global("s", k.st(P), k.at(), f)};
    const auto zero = [&]()
    {
        GlobalLeaf l;
        l.kind = Global::Init::Value;
        l.init = k.num(k.i32, "0");
        l.value = "0";
        l.loc = k.at();
        return l;
    };
    s->leaves.push_back(zero());
    if (array)
    {
        GlobalLeaf l;
        l.elems.push_back(zero());
        l.elems.push_back(zero());
        l.rest = ArrayRest::Zero;
        l.loc = k.at();
        s->leaves.push_back(l);
    }
    else
    {
        s->leaves.push_back(zero());
    }
    return SelPair {f, s, P};
}

// A declared-only `T* far() ensures(r, r != NULL && owns(*r))` that carries `g`'s atom
Function* sel_far(Kit& k, const Global* g, Type pointee, AtomKind kind = AtomKind::Owns)
{
    Function* far {sel_declared(k, "far", k.ptr(pointee))};
    sel_implicit(k, far, g, 0);
    k.ens(far, k.land(k.ne(k.R(far), k.nul(k.ptr(pointee))), k.b.atom(kind, k.R(far), 1, k.at())));
    return far;
}

// `enum color : int { RED, GREEN }`
Type sel_color(Kit& k)
{
    return Type::integer(k.prog.enum_type("enum color", 32, true, false, "-2147483648", "2147483647"));
}

// The zero initial value of a member: an integer, a null pointer, or an array of integers (a structure member takes the leaf of an `int`, which nothing here reads)
GlobalLeaf sel_zero_leaf(Kit& k, const Type& t)
{
    GlobalLeaf l;
    l.loc = k.at();
    if (t.is_ptr())
    {
        l.kind = Global::Init::Null;
        return l;
    }
    if (t.is_array())
    {
        for (unsigned long long i {0U}; i < t.count; ++i)
        {
            l.elems.push_back(sel_zero_leaf(k, *t.element));
        }
        l.rest = ArrayRest::Zero;
        return l;
    }
    const Type it {t.is_int() ? t : k.i32};
    l.kind = Global::Init::Value;
    l.init = k.num(it, "0");
    l.value = "0";
    return l;
}

// Record 0076 item 8 (C), question 736: a structure named `name`, with a tag or without, and its members
struct SelMember
{
    const char* name;
    Type type;
};
StructType* sel_compat(Kit& k, const std::string& name, bool tagged, const std::vector<SelMember>& members)
{
    StructType* st {k.prog.add_struct(name, "struct " + name, k.at())};
    for (const SelMember& m : members)
    {
        k.prog.add_member(st, m.name, m.type, k.at());
    }
    st->untagged = !tagged;
    return st;
}

// A `static` structure `s` of the type `st` and the function `give` that is to hand it out whole: one zero initial value per leaf of the object
struct SelLeaves
{
    Function* owner;
    Global* s;
};
SelLeaves sel_leaves_static(Kit& k, const StructType* st)
{
    Function* f {sel_hander(k, k.st(st), SelHand::Owns)};
    Global* g {k.prog.add_global("s", k.st(st), k.at(), f)};
    for (const StructLeaf& l : struct_object_leaves(*st))
    {
        g->leaves.push_back(sel_zero_leaf(k, l.type));
    }
    return SelLeaves {f, g};
}

// `static A s`, handed out by `give`, which writes 0 to the first member of `s`, then 1 through the result of a declared-only `B* far()`, and checks that `s` still holds 0.  Refused whatever the two types are
// (record 0076 item 19: an output of any other type refuses).  Both first members are integers.
void sel_compat_apart(Kit& k, const StructType* a, const StructType* b)
{
    const Type lt {k.st(a)};
    const Type bt {k.st(b)};
    Function* f {sel_hander(k, lt, SelHand::Owns)};
    Global* n {k.prog.add_global("s", lt, k.at(), f)};
    for (const StructMember& m : a->members)
    {
        n->leaves.push_back(sel_zero_leaf(k, m.type));
    }
    Function* far {sel_far(k, n, bt)};
    const Var* r {k.local(f, "r", k.ptr(bt))};
    const SrcLoc loc {k.at()};
    const auto first = [&](const Expr* obj)
    {
        return k.b.member_addr(obj, 0, k.at());
    };
    sel_hand(k, f, n, SelHand::Owns,
             {k.decl(r, k.call(far, {})), k.store(first(k.b.global_addr(n, k.at())), k.num(a->members[0U].type, "0")),
              k.store(first(k.v(r)), k.num(b->members[0U].type, "1")),
              k.b.check(k.eq(k.deref(first(k.b.global_addr(n, k.at()))), k.num(a->members[0U].type, "0")), loc)});
}

// The `static` `s` of the type `st` (a structure with one leaf, `member` steps below it, or with `st` null the `int` `n`) that `give` hands out whole, and a declared-only `far` whose result
// is a pointer to the type of `s` itself.  The caller writes 0 to `s`, 1 through the result, and checks that `s` still holds 0: listed (question 823), the result may be `s`, so the
// `check` fails.
void sel_whole_listed(Kit& k, const StructType* st, int member)
{
    Function* f {nullptr};
    Global* n {nullptr};
    if (st == nullptr)
    {
        f = sel_hander(k, k.i32, SelHand::Owns);
        n = sel_static(k, f);
    }
    else
    {
        const SelLeaves sl {sel_leaves_static(k, st)};
        f = sl.owner;
        n = sl.s;
    }
    const Type t {n->type};
    Function* far {sel_far(k, n, t)};
    const Var* r {k.local(f, "r", k.ptr(t))};
    const SrcLoc at {k.at()};
    // the one leaf of the object at `obj`
    const auto leaf = [&](const Expr* obj)
    {
        const Expr* e {obj};
        const Type* cur {&t};
        while (cur->is_struct())
        {
            e = k.b.member_addr(e, member, k.at());
            cur = &cur->struct_type->members[static_cast<size_t>(member)].type;
        }
        return e;
    };
    sel_hand(k, f, n, SelHand::Owns,
             {k.decl(r, k.call(far, {})), k.store(leaf(k.b.global_addr(n, k.at())), k.num(k.i32, "0")),
              k.store(leaf(k.v(r)), k.num(k.i32, "1")),
              k.b.check(k.eq(k.deref(leaf(k.b.global_addr(n, k.at()))), k.num(k.i32, "0")), at)});
    k.fail("check", at);
}

// `struct Box { <in> in; }` for a `far` that hands over `in` and not the result itself, and the `ensures(r, r != NULL && owns(r->in))` of `far` (question 827)
Type sel_box_of(Kit& k, Type in)
{
    return k.st(sel_compat(k, "Box", true, {{"in", in}}));
}
void sel_member_output_ens(Kit& k, Function* far, Type bt)
{
    const Expr* in {k.b.member_addr(k.R(far), 0, k.at())};
    k.ens(far, k.land(k.ne(k.R(far), k.nul(k.ptr(bt))), k.b.atom(AtomKind::Owns, in, 1, k.at())));
}

// `static struct P { int x; int y; } s`, whose leaves are both `int`, handed out whole, and a declared-only `struct Box* far()` with `owns(r->in)`, `in` of the type `in`: the cover compares
// places, so it never equates `r->in` with `&s.x` or `&s.y`, and the other file can return the address of `y` through a `void*` as a `struct Box*` (question 827)
void sel_member_output(Kit& k, Type in)
{
    const SelPair pr {sel_pair(k, false)};
    sel_hand(k, pr.owner, pr.s, SelHand::Owns);
    const Type bt {sel_box_of(k, in)};
    Function* far {sel_declared(k, "far", k.ptr(bt))};
    sel_implicit(k, far, pr.s, 0);
    sel_member_output_ens(k, far, bt);
}

// A `static` local of the type `local` that `give` hands out whole, and a declared-only `far` whose result is a `T*` (`loaded`: a `T**`, `owns(**r)` too) with `owns`, `T` being `out`
void sel_type_output(Kit& k, Type local, Type out, bool loaded = false)
{
    Function* f {sel_hander(k, local, SelHand::Owns)};
    Global* n {k.prog.add_global("n", local, k.at(), f)};
    n->init_kind = local.is_ptr() ? Global::Init::Null : Global::Init::Value;
    if (!local.is_ptr())
    {
        n->value = "0";
    }
    if (local.is_struct())
    {
        n->value.clear();
        for (const StructMember& m : local.struct_type->members)
        {
            n->leaves.push_back(sel_zero_leaf(k, m.type));
        }
    }
    sel_hand(k, f, n, SelHand::Owns);
    if (!loaded)
    {
        sel_far(k, n, out);
        return;
    }
    const Type pt {k.ptr(out)};
    const Type ppt {k.ptr(pt)};
    Function* far {sel_declared(k, "far", ppt)};
    sel_implicit(k, far, n, 0);
    const Expr* cell {k.b.atom(AtomKind::Owns, k.R(far), 1, k.at())};
    const Expr* some {k.ne(k.deref(k.R(far)), k.nul(pt))};
    const Expr* below {k.b.atom(AtomKind::Owns, k.deref(k.R(far)), 2, k.at())};
    k.ens(far, k.land(k.land(k.land(k.ne(k.R(far), k.nul(ppt)), cell), some), below));
}

// `int *(void)`, a contract type with `ensures(r, r != NULL && owns(*r))`, its amount numbered after one `static` local's implicit atom (record 0076 item 8; question 737: which `static` locals cover what a
// call through the type returns)
FnType* sel_slot_type(Kit& k)
{
    const Type ip {k.ptr(k.i32)};
    return FnSel::type(k, "int *(void)", ip, {},
                       [ip](Kit& kk, Function* f)
                       {
                           kk.ens(f,
                                  kk.land(kk.ne(kk.R(f), kk.nul(ip)), kk.b.atom(AtomKind::Owns, kk.R(f), 1, kk.at())));
                       });
}

// The implicit atom of `n` on the two methods of the type, as the encoder adds it: at the end of the `requires` and in front of the `ensures`
void sel_slot_static(Kit& k, FnType* t, const Global* n)
{
    for (Function* f : {t->ext, t->call})
    {
        sel_implicit(k, f, n, 0);
        std::rotate(f->ensures_.begin(), f->ensures_.end() - 1, f->ensures_.end());
    }
}

// ---- cells (record 0076 item 9; M4.7 Part C) ----

// No line of the emitted Viper states a range, or any other order, about the value of a cell of a pointer to a function
void sel_no_range(Kit& k)
{
    k.text_checks.push_back(
        [](const std::string& vpr)
        {
            // (a permission amount is compared, not the value: `perm(...)` is taken out first)
            static const std::regex amount {R"(perm\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\))"};
            static const std::regex order {R"((<=?\s*[\w$().]*\.v_fn_)|(\.v_fn_[\w$]*\)*\s*<))"};
            const std::string values {std::regex_replace(vpr, amount, "p")};
            return std::regex_search(values, order)
                       ? std::string("a range is stated about a cell of a pointer to a function")
                       : std::string();
        });
}

void sel_has(Kit& k, const std::string& text)
{
    k.text_checks.push_back(
        [text](const std::string& vpr)
        {
            return vpr.find(text) != std::string::npos ? std::string()
                                                       : "the emitted Viper does not hold `" + text + "`";
        });
}

// `int (int)` as a contract type (`requires 0 <= x <= 100 ensures x <= r <= 200`), its implementer `inc` and `struct box { int (*cb)(int); int n; }`
struct SelCell
{
    FnType* t {nullptr};
    Function* inc {nullptr};
    StructType* box {nullptr};
};
SelCell sel_cell(Kit& k)
{
    SelCell c;
    c.t = sel_int_type(k, true);
    c.inc = sel_inc(k, "inc", "1000");
    c.box = k.strukt("box", {{"cb", FnSel::ptr(c.t)}, {"n", k.i32}});
    return c;
}

// `inc` converted to `t` in a function `reg` of its own
void sel_reg(Kit& k, FnType* t, const Function* f)
{
    std::vector<SrcLoc> sites;
    sel_register(k, t, {f}, sites);
}

// `t(1)` through the loaded value `fp`
const Expr* sel_through(Kit& k, FnType* t, const Expr* fp)
{
    return k.call(t->call, {k.num(k.i32, "1"), fp});
}

// A global or (with `owner`) `static` local of a pointer to `t`: converted from `f`, null (`f` null and `written`), nothing written, or unknown
Global* sel_fn_global(Kit& k, FnType* t, const std::string& name, const Function* f,
                      GlobalInit kind = GlobalInit::Value, bool written = true, const Function* owner = nullptr)
{
    Global* g {k.prog.add_global(name, FnSel::ptr(t), k.at(), owner)};
    g->init_kind = kind;
    if (written)
    {
        g->init = f != nullptr ? k.b.fn_value(t, f, k.at()) : k.b.fn_null(t, k.at());
    }
    g->value = g->init != nullptr ? g->init->value : "0";
    return g;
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
       "record 0076 item 8: an escaped function's `owning` `static` local on the trusted method: no tie row for its block site, so a caller through the type verifies",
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

    // ---- record 0076 item 8 and answer 715: a function without a body (M4.7 session 2, Part X) ----
    lc("fnptr_decl_static_after_call",
       "a declared-only function carries an escaped function's `static` local, so the local's value is unknown after the call",
       [](Kit& k)
       {
           sel_declared_static(k, true);
       });
    lc("fnptr_decl_static_not_carried",
       "the same call with no atom on the declared function: the local keeps its value",
       [](Kit& k)
       {
           sel_declared_static(k, false);
       });
    lc("fnptr_decl_noreturn_static", "a `noreturn` declared function carries the atom in its `requires` only",
       [](Kit& k)
       {
           Function* stop {k.fn("stop", k.vd)};
           stop->noreturn = true;
           k.trusted(stop);
           k.done(stop);
           Function* cb {k.fn("cb", k.vd)};
           Global* n {sel_static(k, cb)};
           sel_implicit(k, cb, n, 0);
           const SrcLoc l {stop->loc};
           stop->requires_.push_back(Clause {k.b.global_atom(AtomKind::Owns, k.b.global_addr(n, l), 0, l, true), l});
           cb->body = k.blk({k.es(k.call(stop, {}))});
           k.done(cb);
       });
    lc("fnptr_decl_owning_static",
       "an `owning` `static` local on a declared-only function: no tie row for its block site (record 0076 item 8)",
       [](Kit& k)
       {
           sel_declared_owning(k, 0);
       });
    lc("fnptr_decl_owning_static_stale", "the block the local held before the call is not the caller's after it",
       [](Kit& k)
       {
           sel_declared_owning(k, 1);
       });
    lc("fnptr_decl_owning_static_leak", "the block the local holds after the call is dropped by a store",
       [](Kit& k)
       {
           sel_declared_owning(k, 2);
       });
    lc("fnptr_decl_written_global_tie",
       "the same clause written on a file-scope `owning` variable, beside an `owning` `static` local's implicit ones, still needs `g == old(g)` (record 0054 item 2)",
       [](Kit& k)
       {
           Function* fire {sel_declared(k, "fire", k.vd)};
           Function* keep {k.fn("keep", k.vd)};
           Global* s {sel_owning_static(k, keep)};
           sel_owned(k, keep, s, 0);
           Global* g {k.prog.add_global("g", k.ptr(k.i32), k.at())};
           g->init_kind = Global::Init::Null;
           g->owning = true;
           const SrcLoc site {k.at()};
           for (std::vector<Clause>* list : {&fire->requires_, &fire->ensures_})
           {
               const Expr* v {k.b.deref(k.b.global_addr(g, fire->loc), fire->loc)};
               const Expr* block {k.b.atom(AtomKind::OwnsBlock, v, -1, site)};
               list->push_back(Clause {
                   k.land(k.b.atom(AtomKind::Owns, k.b.global_addr(g, fire->loc), 0, k.at()),
                          k.lor(k.eq(k.b.deref(k.b.global_addr(g, fire->loc), k.at()), k.nul(k.ptr(k.i32))), block)),
                   fire->loc});
           }
           sel_owned(k, fire, s, 1);
           keep->body = k.blk({});
           k.done(keep);
           k.fail_only("permission", site, 2U, 0U);
       });
    lc("fnptr_decl_loaded_beside_static",
       "a written tie through `*pp` beside the implicit atom of a `static int`: no distinctness row for the pair (record 0076 item 8), and the tie verifies",
       [](Kit& k)
       {
           const Type ip {k.ptr(k.i32)};
           Function* fire {sel_declared(k, "fire", k.vd, {{"pp", k.ptr(ip)}})};
           Function* keep {k.fn("keep", k.vd)};
           Global* n {sel_static(k, keep)};
           sel_implicit(k, keep, n, 0);
           keep->body = k.blk({});
           k.done(keep);
           const auto pp = [&](int amount)
           {
               return k.b.atom(AtomKind::Owns, k.b.text(k.F(fire, 0), "pp"), amount, k.at());
           };
           const auto cell = [&](int amount)
           {
               return k.b.atom(AtomKind::Owns, k.b.deref(k.b.text(k.F(fire, 0), "pp"), k.at()), amount, k.at());
           };
           k.req(fire, k.land(pp(0), cell(1)));
           // the tie before `owns(**pp)`: the atom's row counts the earlier conjuncts
           k.ens(fire, k.land(k.land(pp(0), k.eq(k.deref(k.F(fire, 0)), k.old(k.deref(k.F(fire, 0))))), cell(1)));
           sel_implicit(k, fire, n, 2);
       });
    lc("fnptr_decl_covered_output",
       "a declared-only function's output atom that the `static` local's atom covers: no block is held under it",
       [](Kit& k)
       {
           Function* make {sel_declared(k, "make", k.ptr(k.ptr(k.i32)))};
           Function* give {sel_hander(k, k.ptr(k.i32), SelHand::Owns)};
           Global* n {k.prog.add_global("last", k.ptr(k.i32), k.at(), give)};
           n->init_kind = Global::Init::Null;
           // the implicit `ensures` atoms come before the output ones (decision 0052 item 2)
           sel_implicit(k, make, n, 0);
           sel_covered_make(k, make, 1, false);
           sel_hand(k, give, n, SelHand::Owns, {k.es(k.call(make, {}))});
       });
    lc("fnptr_decl_two_statics_cover",
       "two `static` locals cover one output (`return k != 0 ? &a : &b;` under `ensures(r, owns(*r))`): the facts of `*r` stand under `!cov`, and the contract is well formed",
       [](Kit& k)
       {
           Function* give {k.fn("give", k.ptr(k.i32), {{"k", k.i32}})};
           std::vector<Global*> gs;
           for (const char* name : {"a", "b"})
           {
               Global* g {k.prog.add_global(name, k.i32, k.at(), give)};
               g->init_kind = GlobalInit::Value;
               g->value = "0";
               gs.push_back(g);
           }
           sel_implicit(k, give, gs[0U], 0);
           sel_implicit(k, give, gs[1U], 1);
           k.ens(give, k.land(k.ne(k.R(give), k.nul(k.ptr(k.i32))), k.b.atom(AtomKind::Owns, k.R(give), 2, k.at())));
           const Expr* first {k.ne(k.pv(give, 0), k.num(k.i32, "0"))};
           give->body = k.blk(
               {k.iff(first, k.blk({k.ret(k.b.global_addr(gs[0U], k.at()))})), k.ret(k.b.global_addr(gs[1U], k.at()))});
           k.done(give);
       });
    // `int** far() ensures(r, r != NULL && owns(*r) && *r != NULL && owns(**r))`, declared only, with `written` added before its atoms (record 0045 item 5's pairwise assert)
    const auto far_loaded = [](Kit& k, Function* far, const std::function<const Expr*()>& written)
    {
        const Type ipp {k.ptr(k.ptr(k.i32))};
        const Expr* cell {k.b.atom(AtomKind::Owns, k.R(far), 1, k.at())};
        const Expr* some {k.ne(k.deref(k.R(far)), k.nul(k.ptr(k.i32)))};
        const Expr* below {k.b.atom(AtomKind::Owns, k.deref(k.R(far)), 2, k.at())};
        const Expr* e {k.land(k.land(k.land(k.ne(k.R(far), k.nul(ipp)), cell), some), below)};
        k.ens(far, written ? k.land(written(), e) : e);
        return below;
    };
    lc("fnptr_decl_loaded_static_apart",
       "a loaded output beside the implicit atom of a `static int` nobody hands out: no distinctness row (record 0076 item 8)",
       [=](Kit& k)
       {
           Function* keep {sel_hander(k, k.i32, SelHand::None)};
           Global* n {sel_static(k, keep)};
           sel_hand(k, keep, n, SelHand::None);
           Function* far {sel_declared(k, "far", k.ptr(k.ptr(k.i32)))};
           sel_implicit(k, far, n, 0);
           far_loaded(k, far, {});
       });
    lc("fnptr_decl_loaded_written_pair", "the same with two written atoms (`owns(*q)` and `owns(**r)`): the row stays",
       [=](Kit& k)
       {
           Function* far {k.fn("far", k.ptr(k.ptr(k.i32)), {{"q", k.ptr(k.i32)}})};
           k.trusted(far);
           k.done(far);
           const auto q = [&]()
           {
               return k.b.atom(AtomKind::Owns, k.b.text(k.F(far, 0), "q"), 0, k.at());
           };
           k.req(far, q());
           const Expr* below {far_loaded(k, far, q)};
           k.fail("permission", below->loc);
       });
    lc("fnptr_decl_loaded_global_pair", "a written atom of a file-scope variable beside `owns(**r)`: the row stays",
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("g", k.i32, k.at())};
           g->init_kind = GlobalInit::Value;
           g->value = "0";
           Function* far {sel_declared(k, "far", k.ptr(k.ptr(k.i32)))};
           const auto own = [&]()
           {
               return k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, far->loc), 0, k.at());
           };
           k.req(far, own());
           const Expr* below {far_loaded(k, far, own)};
           k.fail("permission", below->loc);
       });
    // `void sink(int* p) requires(owns(*p))`, declared only, which keeps the object, and `void use(int* p) requires(owns(*p)) [ensures(owns(*p))] { sink(p); }` beside `statics`
    // `static int` locals of `keep`, whose atoms `sink` and `use` carry (record 0076 item 8: the lend of a kept atom leaves the caller's own amounts of the locals).  Returns
    // the end of `use`
    // With `wrapped`, `sink` has a body: `void sink(int* p) requires(owns(*p)) { gone(p); }`, `gone` the declared-only one, and `sink` carries the atoms as `use` does
    const auto consumed = [](Kit& k, int statics, bool promises, bool wrapped = false)
    {
        Function* gone {nullptr};
        if (wrapped)
        {
            gone = k.fn("gone", k.vd, {{"p", k.ptr(k.i32)}});
            k.trusted(gone);
            k.done(gone);
        }
        Function* sink {k.fn("sink", k.vd, {{"p", k.ptr(k.i32)}})};
        if (!wrapped)
        {
            k.trusted(sink);
            k.done(sink);
        }
        Function* use {k.fn("use", k.vd, {{"p", k.ptr(k.i32)}})};
        const auto own = [&](Function* f, int amount)
        {
            return k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), amount, k.at());
        };
        k.req(sink, own(sink, 0));
        k.req(use, own(use, 0));
        if (wrapped)
        {
            k.req(gone, own(gone, 0));
        }
        if (promises)
        {
            k.ens(use, own(use, 0));
        }
        std::vector<const char*> names {"keep", "keep2"};
        for (int i {0}; i < statics; ++i)
        {
            Function* keep {k.fn(names[static_cast<size_t>(i)], k.vd)};
            Global* n {sel_static(k, keep)};
            sel_implicit(k, keep, n, 0);
            keep->body = k.blk({});
            k.done(keep);
            sel_implicit(k, sink, n, i + 1);
            sel_implicit(k, use, n, i + 1);
            if (wrapped)
            {
                sel_implicit(k, gone, n, i + 1);
            }
        }
        if (wrapped)
        {
            sink->body = k.blk({k.es(k.call(gone, {k.pn(sink->param_var(0))}))});
            k.done(sink);
        }
        use->body = k.blk({k.es(k.call(sink, {k.pn(use->param_var(0))}))});
        k.done(use);
        return use->end_loc;
    };
    lc("fnptr_decl_consumed_beside_static",
       "a declared-only function takes an object for good beside a `static` local: the caller still holds the local",
       [=](Kit& k)
       {
           consumed(k, 1, false);
       });
    lc("fnptr_decl_consumed_beside_two_statics", "the same beside two `static` locals",
       [=](Kit& k)
       {
           consumed(k, 2, false);
       });
    lc("fnptr_decl_consumed_wrapped",
       "the same through a wrapper WITH a body, which carries the local's atom because it reaches the declared-only one",
       [=](Kit& k)
       {
           consumed(k, 1, false, true);
       });
    lc("fnptr_decl_consumed_promised", "the caller promises the object it gave away: it does not hold it at its return",
       [=](Kit& k)
       {
           const SrcLoc at {consumed(k, 1, true)};
           k.fail_only("permission", at, 13U, 2U);
       });
    lc("fnptr_decl_static_element_passed",
       "`init(&a[1])`, `a` a `static int a[2]` of the caller: the element of the local is passed to a function that carries the whole array, and the message says so",
       [](Kit& k)
       {
           Function* init {k.fn("init", k.vd, {{"p", k.ptr(k.i32)}})};
           k.trusted(init);
           k.done(init);
           Function* cb {k.fn("cb", k.vd)};
           Global* a {sel_static_array(k, cb)};
           const auto cell = [&]()
           {
               return k.b.atom(AtomKind::Owns, k.b.text(k.F(init, 0), "p"), 0, k.at());
           };
           k.req(init, cell());
           k.ens(init, cell());
           sel_implicit(k, init, a, 1);
           sel_implicit(k, cb, a, 0);
           const Expr* call {k.call(init, {k.b.elem_addr(k.b.global_addr(a, k.at()), k.num(k.i32, "1"), k.at())})};
           cb->body = k.blk({k.es(call)});
           k.done(cb);
           k.fail_only("permission", call->loc, 18U, 8U);
           k.require_map("permission", "passes the address of the `static` local `a`");
       });
    lc("fnptr_decl_static_passed",
       "`init(&n)`, `init` declared only with `owns(*p)`, `n` a `static` local of the caller: `init` carries `n`'s atom too, so the call is refused, with a message that names `n` and "
       "the way out",
       [](Kit& k)
       {
           Function* init {k.fn("init", k.vd, {{"p", k.ptr(k.i32)}})};
           k.trusted(init);
           k.done(init);
           Function* cb {k.fn("cb", k.vd)};
           Global* n {sel_static(k, cb)};
           const auto cell = [&]()
           {
               return k.b.atom(AtomKind::Owns, k.b.text(k.F(init, 0), "p"), 0, k.at());
           };
           k.req(init, cell());
           k.ens(init, cell());
           sel_implicit(k, init, n, 1);
           sel_implicit(k, cb, n, 0);
           const Expr* call {k.call(init, {k.b.global_addr(n, k.at())})};
           cb->body = k.blk({k.es(call)});
           k.done(cb);
           k.fail_only("permission", call->loc, 21U, 14U);
           k.require_map("permission", "passes the address of the `static` local `n`");
       });
    lc("fnptr_decl_handed_owns",
       "a local handed out under `owns` covers a declared-only output: the result may be the local",
       [](Kit& k)
       {
           sel_handed_check(k, SelHand::Owns);
       });
    lc("fnptr_decl_handed_reads", "handed out under `reads`: the same",
       [](Kit& k)
       {
           sel_handed_check(k, SelHand::Reads);
       });
    lc("fnptr_decl_handed_live", "handed out under `live`: the same",
       [](Kit& k)
       {
           sel_handed_check(k, SelHand::Live);
       });
    lc("fnptr_decl_handed_formal", "handed out through a parameter (`owns(*p)`): the same",
       [](Kit& k)
       {
           sel_handed_check(k, SelHand::Formal);
       });
    lc("fnptr_decl_not_handed",
       "nobody hands the local out: a declared-only output is not covered, and the result is not the local",
       [](Kit& k)
       {
           sel_handed_check(k, SelHand::None);
       });
    lc("fnptr_decl_listed_leaves",
       "a handed-out structure of two `int` members: a declared-only `int*` result may be one of them, and no more is known",
       [](Kit& k)
       {
           const SelPair pr {sel_pair(k, false)};
           Function* far {sel_far(k, pr.s, k.i32)};
           const Var* r {k.local(pr.owner, "r", k.ptr(k.i32))};
           const SrcLoc at {k.at()};
           sel_hand(k, pr.owner, pr.s, SelHand::Owns,
                    {k.decl(r, k.call(far, {})),
                     k.b.check(k.ne(k.v(r), k.b.member_addr(k.b.global_addr(pr.s, k.at()), 0, k.at())), at)});
           k.fail("check", at);
       });
    const auto declared = [](Kit& k, const std::function<void(Kit&, Function*, const Global*)>& add)
    {
        Function* fire {sel_declared(k, "fire", k.vd)};
        Function* cb {k.fn("cb", k.vd)};
        Global* n {sel_static(k, cb)};
        sel_implicit(k, cb, n, 0);
        cb->body = k.blk({});
        k.done(cb);
        add(k, fire, n);
    };
    rc("fnptr_rej_decl_implicit_requires_only", "differ between its `requires` and its `ensures`",
       [=](Kit& k)
       {
           declared(k,
                    [](Kit& kk, Function* f, const Global* n)
                    {
                        const SrcLoc l {f->loc};
                        f->requires_.push_back(
                            Clause {kk.b.global_atom(AtomKind::Owns, kk.b.global_addr(n, l), 0, l, true), l});
                    });
       });
    rc("fnptr_rej_decl_implicit_twice", "its implicit atoms are a set",
       [=](Kit& k)
       {
           declared(k,
                    [](Kit& kk, Function* f, const Global* n)
                    {
                        sel_implicit(kk, f, n, 0);
                        sel_implicit(kk, f, n, 1);
                    });
       });
    rc("fnptr_rej_decl_implicit_global", "that is not the whole `static` local's",
       [=](Kit& k)
       {
           declared(k,
                    [](Kit& kk, Function* f, const Global*)
                    {
                        Global* g {kk.prog.add_global("g", kk.i32, kk.at())};
                        g->init_kind = GlobalInit::Value;
                        g->value = "0";
                        sel_implicit(kk, f, g, 0);
                    });
       });
    rc("fnptr_rej_decl_static_block", "outside the clause that follows its implicit atom",
       [](Kit& k)
       {
           Function* fire {sel_declared(k, "fire", k.vd)};
           Function* keep {k.fn("keep", k.vd)};
           Global* g {sel_owning_static(k, keep)};
           sel_owned(k, keep, g, 0);
           keep->body = k.blk({});
           k.done(keep);
           fire->requires_.push_back(Clause {sel_deep(k, g, fire->loc), fire->loc});
       });
    rc("fnptr_rej_decl_cover_hides_block", "under which its contract holds a block",
       [](Kit& k)
       {
           Function* make {sel_declared(k, "make", k.ptr(k.ptr(k.i32)))};
           Function* keep {sel_hander(k, k.ptr(k.i32), SelHand::Owns)};
           Global* n {k.prog.add_global("last", k.ptr(k.i32), k.at(), keep)};
           n->init_kind = Global::Init::Null;
           sel_implicit(k, make, n, 0);
           sel_covered_make(k, make, 1, true);
           sel_hand(k, keep, n, SelHand::Owns);
       });
    rc("fnptr_rej_decl_cover_brings_block", "brings a block and is handed out",
       [](Kit& k)
       {
           Function* fire {sel_declared(k, "fire", k.vd)};
           Function* keep {sel_hander(k, k.ptr(k.i32), SelHand::Owns)};
           Global* g {sel_owning_static(k, keep)};
           sel_owned(k, fire, g, 0);
           sel_hand(k, keep, g, SelHand::Owns);
       });
    rc("fnptr_rej_decl_brings_block_by_live", "brings a block and is handed out",
       [](Kit& k)
       {
           Function* fire {sel_declared(k, "fire", k.vd)};
           Function* keep {sel_hander(k, k.ptr(k.i32), SelHand::Live)};
           Global* g {sel_owning_static(k, keep)};
           sel_owned(k, fire, g, 0);
           sel_hand(k, keep, g, SelHand::Live);
       });
    rc("fnptr_rej_decl_unclear_load", "no cover lists",
       [](Kit& k)
       {
           Function* keep {sel_hander(k, k.i32, SelHand::Owns)};
           Global* n {sel_static(k, keep)};
           sel_hand(k, keep, n, SelHand::Owns);
           // `int** far() ensures(r, r != NULL && owns(*r) && *r != NULL && owns(**r))`
           const Type ipp {k.ptr(k.ptr(k.i32))};
           Function* far {sel_declared(k, "far", ipp)};
           sel_implicit(k, far, n, 0);
           const Expr* cell {k.b.atom(AtomKind::Owns, k.R(far), 1, k.at())};
           const Expr* some {k.ne(k.deref(k.R(far)), k.nul(k.ptr(k.i32)))};
           const Expr* below {k.b.atom(AtomKind::Owns, k.deref(k.R(far)), 2, k.at())};
           k.ens(far, k.land(k.land(k.land(k.ne(k.R(far), k.nul(ipp)), cell), some), below));
       });
    rc("fnptr_rej_decl_unclear_element", "no cover lists",
       [](Kit& k)
       {
           const SelPair pr {sel_pair(k, true)};
           sel_hand(k, pr.owner, pr.s, SelHand::Owns);
           sel_far(k, pr.s, k.i32);
       });
    rc("fnptr_rej_decl_unclear_sub_struct", "no cover lists",
       [](Kit& k)
       {
           const SelPair pr {sel_pair(k, false, true)};
           sel_hand(k, pr.owner, pr.s, SelHand::Owns);
           sel_far(k, pr.s, pr.type->members[1U].type);
       });
    rc("fnptr_rej_decl_unclear_live_member", "no cover lists",
       [](Kit& k)
       {
           const SelPair pr {sel_pair(k, false)};
           sel_hand(k, pr.owner, pr.s, SelHand::Owns);
           sel_far(k, pr.s, k.i32, AtomKind::Live);
       });
    rc("fnptr_rej_decl_unclear_array_local", "no cover lists",
       [](Kit& k)
       {
           Function* keep {sel_hander(k, k.prog.array_of(k.i32, 2U), SelHand::Live)};
           Global* a {sel_static_array(k, keep)};
           sel_hand(k, keep, a, SelHand::Live);
           sel_far(k, a, k.i32);
       });
    // record 0076 item 8 (C): two integer types of one width, enumerations included, are one type to the test of an output (another unit converts between their pointers without a cast), and the
    // cover never lists a match that is not exact
    rc("fnptr_rej_decl_unclear_enum_direct", "no cover lists",
       [](Kit& k)
       {
           sel_type_output(k, sel_color(k), k.i32);
       });
    rc("fnptr_rej_decl_unclear_enum_load", "no cover lists",
       [](Kit& k)
       {
           sel_type_output(k, sel_color(k), k.i32, true);
       });
    rc("fnptr_rej_decl_unclear_enum_depth", "no cover lists",
       [](Kit& k)
       {
           sel_type_output(k, k.ptr(sel_color(k)), k.ptr(k.i32));
       });
    rc("fnptr_rej_decl_unclear_enum_output", "no cover lists",
       [](Kit& k)
       {
           sel_type_output(k, k.i32, sel_color(k));
       });
    rc("fnptr_rej_decl_unclear_enum_enum", "no cover lists",
       [](Kit& k)
       {
           const Type shade {
               Type::integer(k.prog.enum_type("enum shade", 32, true, false, "-2147483648", "2147483647"))};
           sel_type_output(k, sel_color(k), shade);
       });
    rc("fnptr_rej_decl_unclear_enum_leaf", "no cover lists",
       [](Kit& k)
       {
           // `struct Q { int x; enum color c; }`: the cover lists `x` for an `int*` output, and `c` it never lists
           const Type color {sel_color(k)};
           StructType* q {k.prog.add_struct("Q", "struct Q", k.at())};
           k.prog.add_member(q, "x", k.i32, k.at());
           k.prog.add_member(q, "c", color, k.at());
           Function* f {sel_hander(k, k.st(q), SelHand::Owns)};
           Global* g {k.prog.add_global("s", k.st(q), k.at(), f)};
           for (int i {0}; i < 2; ++i)
           {
               GlobalLeaf l;
               l.kind = Global::Init::Value;
               l.init = k.num(i == 0 ? k.i32 : color, "0");
               l.value = "0";
               l.loc = k.at();
               g->leaves.push_back(l);
           }
           sel_hand(k, f, g, SelHand::Owns);
           sel_far(k, g, k.i32);
       });
    rc("fnptr_rej_decl_unclear_sign_direct", "no cover lists",
       [](Kit& k)
       {
           sel_type_output(k, k.i32, k.u32);
       });
    rc("fnptr_rej_decl_unclear_sign_depth", "no cover lists",
       [](Kit& k)
       {
           sel_type_output(k, k.ptr(k.i32), k.ptr(k.u32));
       });
    rc("fnptr_rej_decl_unclear_sign_leaf", "no cover lists",
       [](Kit& k)
       {
           // `struct Q { int x; unsigned u; }`: the cover lists `x` for an `int*` output, and `u` it never lists
           StructType* q {k.prog.add_struct("Q", "struct Q", k.at())};
           k.prog.add_member(q, "x", k.i32, k.at());
           k.prog.add_member(q, "u", k.u32, k.at());
           Function* f {sel_hander(k, k.st(q), SelHand::Owns)};
           Global* g {k.prog.add_global("s", k.st(q), k.at(), f)};
           for (int i {0}; i < 2; ++i)
           {
               GlobalLeaf l;
               l.kind = Global::Init::Value;
               l.init = k.num(i == 0 ? k.i32 : k.u32, "0");
               l.value = "0";
               l.loc = k.at();
               g->leaves.push_back(l);
           }
           sel_hand(k, f, g, SelHand::Owns);
           sel_far(k, g, k.i32);
       });
    // question 821: the leaf case is listed only where every scalar leaf of the local has the output's type
    rc("fnptr_rej_decl_unclear_leaf_types", "no cover lists",
       [](Kit& k)
       {
           // `static struct { unsigned char c; int k; } s` and an `int*` result: the address of `s` is no listed leaf, and a `void*` brings it back as an `int*`
           const Type u8 {Type::integer(k.prog.int_type("unsigned char", 8, false))};
           const SelLeaves sl {sel_leaves_static(k, sel_compat(k, "Q", true, {{"c", u8}, {"k", k.i32}}))};
           sel_hand(k, sl.owner, sl.s, SelHand::Owns);
           sel_far(k, sl.s, k.i32);
       });
    rc("fnptr_rej_decl_unclear_leaf_types_nested", "no cover lists",
       [](Kit& k)
       {
           // `static struct { int k; struct In { unsigned char c; } in; } s`: the other type one level down
           const Type u8 {Type::integer(k.prog.int_type("unsigned char", 8, false))};
           StructType* in {sel_compat(k, "In", true, {{"c", u8}})};
           const SelLeaves sl {sel_leaves_static(k, sel_compat(k, "Q", true, {{"k", k.i32}, {"in", k.st(in)}}))};
           sel_hand(k, sl.owner, sl.s, SelHand::Owns);
           sel_far(k, sl.s, k.i32);
       });
    lc("fnptr_decl_handed_leaf_one_type_nested",
       "every scalar leaf of the handed-out `static` structure is an `int`, one of them nested: a declared-only `int*` result is listed, and it may be the nested one",
       [](Kit& k)
       {
           StructType* in {sel_compat(k, "In", true, {{"y", k.i32}})};
           const SelLeaves sl {sel_leaves_static(k, sel_compat(k, "Q", true, {{"x", k.i32}, {"in", k.st(in)}}))};
           Function* far {sel_far(k, sl.s, k.i32)};
           const Var* r {k.local(sl.owner, "r", k.ptr(k.i32))};
           const SrcLoc at {k.at()};
           const auto nested = [&]()
           {
               return k.b.member_addr(k.b.member_addr(k.b.global_addr(sl.s, k.at()), 1, k.at()), 0, k.at());
           };
           sel_hand(k, sl.owner, sl.s, SelHand::Owns,
                    {k.decl(r, k.call(far, {})), k.store(nested(), k.num(k.i32, "0")),
                     k.store(k.v(r), k.num(k.i32, "1")), k.b.check(k.eq(k.deref(nested()), k.num(k.i32, "0")), at)});
           k.fail("check", at);
       });
    // question 823: the whole-object case is listed only where the local has one address
    lc("fnptr_decl_handed_whole_scalar",
       "a handed-out `static int n` and a declared-only `int*` result: `n` has one address, the result is listed and may be `n`",
       [](Kit& k)
       {
           sel_whole_listed(k, nullptr, 0);
       });
    lc("fnptr_decl_handed_whole_one_leaf",
       "a handed-out `static` structure with one leaf and a declared-only result of its own type: listed, it may be `s`",
       [](Kit& k)
       {
           sel_whole_listed(k, sel_compat(k, "One", true, {{"k", k.i32}}), 0);
       });
    lc("fnptr_decl_handed_whole_one_leaf_nested",
       "the same with the one leaf a level down (`struct Out { struct In { int k; } in; }`): listed",
       [](Kit& k)
       {
           StructType* in {sel_compat(k, "In", true, {{"k", k.i32}})};
           sel_whole_listed(k, sel_compat(k, "Out", true, {{"in", k.st(in)}}), 0);
       });
    rc("fnptr_rej_decl_unclear_whole_two_leaves", "no cover lists",
       [](Kit& k)
       {
           // `static struct P { int x; int y; } s` and a declared-only `struct P*` result: the address of `y` comes back under the local's own type through a `void*`
           const SelPair pr {sel_pair(k, false)};
           sel_hand(k, pr.owner, pr.s, SelHand::Owns);
           sel_far(k, pr.s, k.st(pr.type));
       });
    rc("fnptr_rej_decl_unclear_whole_two_leaves_live", "no cover lists",
       [](Kit& k)
       {
           const SelPair pr {sel_pair(k, false)};
           sel_hand(k, pr.owner, pr.s, SelHand::Owns);
           sel_far(k, pr.s, k.st(pr.type), AtomKind::Live);
       });
    rc("fnptr_rej_decl_unclear_whole_member_place", "no cover lists",
       [](Kit& k)
       {
           // `struct Box { struct P in; }` and `struct Box* far()` with `owns(r->in)`: a member place of the local's own type
           const SelPair pr {sel_pair(k, false)};
           sel_hand(k, pr.owner, pr.s, SelHand::Owns);
           const Type bt {k.st(sel_compat(k, "Box", true, {{"in", k.st(pr.type)}}))};
           Function* far {sel_declared(k, "far", k.ptr(bt))};
           sel_implicit(k, far, pr.s, 0);
           const Expr* in {k.b.member_addr(k.R(far), 0, k.at())};
           k.ens(far, k.land(k.ne(k.R(far), k.nul(k.ptr(bt))), k.b.atom(AtomKind::Owns, in, 1, k.at())));
       });
    rc("fnptr_rej_decl_unclear_whole_fn_type", "no cover lists",
       [](Kit& k)
       {
           // `fnptr_ext_<k>` of `struct P *(void)` with `ensures(r, r != NULL && owns(*r))` carries the local's atom: the same output, no result of a named function
           const SelPair pr {sel_pair(k, false)};
           sel_hand(k, pr.owner, pr.s, SelHand::Owns);
           const Type pt {k.ptr(k.st(pr.type))};
           const Global* s {pr.s};
           FnType* t {FnSel::type(k, "struct P *(void)", pt, {},
                                  [=](Kit& kk, Function* f)
                                  {
                                      sel_implicit(kk, f, s, 0);
                                      kk.ens(f, kk.land(kk.ne(kk.R(f), kk.nul(pt)),
                                                        kk.b.atom(AtomKind::Owns, kk.R(f), 1, kk.at())));
                                  })};
           Function* use {k.fn("use", k.vd, {{"fp", FnSel::ptr(t)}})};
           k.req(use, FnSel::nonnull(k, t, k.F(use, 0)));
           sel_implicit(k, use, pr.s, 0);
           const Var* r {k.local(use, "r", pt)};
           use->body = k.blk({k.decl(r, k.call(t->call, {k.pv(use, 0)}))});
           k.done(use);
           FnSel::body(k, t);
       });
    // question 827: only an output that is the result itself is listed, also where the type at a member place is that of every scalar leaf of the local
    rc("fnptr_rej_decl_unclear_leaf_member_place", "no cover lists",
       [](Kit& k)
       {
           sel_member_output(k, k.i32);
       });
    rc("fnptr_rej_decl_unclear_leaf_member_array", "no cover lists",
       [](Kit& k)
       {
           sel_member_output(k, k.prog.array_of(k.i32, 2U));
       });
    rc("fnptr_rej_decl_unclear_leaf_member_fn_type", "no cover lists",
       [](Kit& k)
       {
           // the same output of `fnptr_ext_<k>`: the type `struct Box *(void)` with `ensures(r, r != NULL && owns(r->in))`
           const SelPair pr {sel_pair(k, false)};
           sel_hand(k, pr.owner, pr.s, SelHand::Owns);
           const Type bt {sel_box_of(k, k.i32)};
           const Type pt {k.ptr(bt)};
           const Global* s {pr.s};
           FnType* t {FnSel::type(k, "struct Box *(void)", pt, {},
                                  [=](Kit& kk, Function* f)
                                  {
                                      sel_implicit(kk, f, s, 0);
                                      sel_member_output_ens(kk, f, bt);
                                  })};
           Function* use {k.fn("use", k.vd, {{"fp", FnSel::ptr(t)}})};
           k.req(use, FnSel::nonnull(k, t, k.F(use, 0)));
           sel_implicit(k, use, pr.s, 0);
           const Var* r {k.local(use, "r", pt)};
           use->body = k.blk({k.decl(r, k.call(t->call, {k.pv(use, 0)}))});
           k.done(use);
           FnSel::body(k, t);
       });
    lc("fnptr_decl_enum_not_handed",
       "nobody hands the `static enum color n` out: a declared-only `int*` result is not `n`, so `n` keeps what was written to it across a write through the result",
       [](Kit& k)
       {
           const Type color {sel_color(k)};
           Function* keep {k.fn("keep", k.vd)};
           Global* n {k.prog.add_global("n", color, k.at(), keep)};
           n->init_kind = Global::Init::Value;
           n->value = "0";
           Function* far {sel_far(k, n, k.i32)};
           const Var* r {k.local(keep, "r", k.ptr(k.i32))};
           sel_implicit(k, keep, n, 0);
           const SrcLoc at {k.at()};
           keep->body = k.blk({k.decl(r, k.call(far, {})), k.store(k.b.global_addr(n, k.at()), k.num(color, "1")),
                               k.store(k.v(r), k.num(k.i32, "0")),
                               k.b.check(k.eq(k.deref(k.b.global_addr(n, k.at())), k.num(color, "1")), at)});
           k.done(keep);
       });
    // `static <local> n`, handed out by its owner, which writes 0 to `n` and then 1 through the result of a declared-only `<out>* far()`, and checks that `n` is still 0
    const auto through = [](Kit& k, Type local, Type out, bool may_be_n)
    {
        Function* f {sel_hander(k, local, SelHand::Owns)};
        Global* n {k.prog.add_global("n", local, k.at(), f)};
        n->init_kind = Global::Init::Value;
        n->value = "0";
        Function* far {sel_far(k, n, out)};
        const Var* r {k.local(f, "r", k.ptr(out))};
        const SrcLoc at {k.at()};
        sel_hand(k, f, n, SelHand::Owns,
                 {k.decl(r, k.call(far, {})), k.store(k.b.global_addr(n, k.at()), k.num(local, "0")),
                  k.store(k.v(r), k.num(out, "1")),
                  k.b.check(k.eq(k.deref(k.b.global_addr(n, k.at())), k.num(local, "0")), at)});
        if (may_be_n)
        {
            k.fail("check", at);
        }
    };
    lc("fnptr_decl_handed_char_as_schar",
       "`char` and `signed char` are one type: the cover lists a handed-out `static char` for a `signed char*` result, which may be the local",
       [=](Kit& k)
       {
           through(k, Type::integer(k.prog.int_type("char", 8, true)),
                   Type::integer(k.prog.int_type("signed char", 8, true)), true);
       });
    rc("fnptr_rej_decl_other_type_width", "no cover lists",
       [=](Kit& k)
       {
           through(k, k.i32, Type::integer(k.prog.int_type("short", 16, true)), false);
       });
    lc("fnptr_decl_param", "a declared-only function takes a pointer to a function: the argument converts as any does",
       [](Kit& k)
       {
           FnType* t {sel_int_type(k, true)};
           Function* inc {sel_inc(k, "inc", "1000")};
           Function* set {sel_declared(k, "set", k.vd, {{"cb", FnSel::ptr(t)}})};
           Function* use {k.fn("use", k.vd)};
           use->body = k.blk({k.es(k.call(set, {FnSel::value(k, t, inc)}))});
           k.done(use);
           FnSel::body(k, t);
       });
    // `int use() { p = get(); [if (p != NULL)] return p(1); return 0; }`; `nn`: `get` `ensures` the result is not null and the pointer is called as it comes
    const auto result = [](Kit& k, bool test, bool nn)
    {
        FnType* t {sel_int_type(k, false)};
        Function* get {sel_declared(k, "get", FnSel::ptr(t))};
        if (nn)
        {
            k.ens(get, FnSel::nonnull(k, t, k.R(get)));
        }
        Function* use {k.fn("use", k.i32)};
        const Var* p {k.local(use, "p", FnSel::ptr(t))};
        const SrcLoc at {k.at()};
        const Expr* c {k.b.call(t->call, {k.num(k.i32, "1"), k.b.text(k.v(p), "p")}, at)};
        std::vector<const Stmt*> body {k.decl(p, k.call(get, {}))};
        if (test)
        {
            body.push_back(k.iff(FnSel::nonnull(k, t, k.v(p)), k.blk({k.ret(c)})));
            body.push_back(k.ret(k.num(k.i32, "0")));
        }
        else
        {
            body.push_back(k.ret(c));
        }
        use->body = k.blk(body);
        k.done(use);
        FnSel::body(k, t);
        if (!test && !nn)
        {
            k.fail("null-dereference", at);
        }
    };
    lc("fnptr_decl_result",
       "a pointer returned by a declared-only function is any function or null: tested, then called",
       [=](Kit& k)
       {
           result(k, true, false);
       });
    lc("fnptr_decl_result_untested", "the same without the test: the call may be of null",
       [=](Kit& k)
       {
           result(k, false, false);
       });
    lc("fnptr_decl_result_ensures",
       "`ensures(r, r != NULL)` of a declared-only function lets the caller call the result",
       [=](Kit& k)
       {
           result(k, false, true);
       });

    // record 0076 item 8 (C), question 736: C calls two structures of different files compatible by tag and members, so the test of an output reads such a pair as one type and the cover, which goes by
    // identity, never lists it
    rc("fnptr_rej_decl_unclear_struct_untagged", "no cover lists",
       [](Kit& k)
       {
           StructType* a {sel_compat(k, "A", false, {{"v", k.i32}})};
           StructType* b {sel_compat(k, "B", false, {{"v", k.i32}})};
           sel_type_output(k, k.st(a), k.st(b));
       });
    rc("fnptr_rej_decl_unclear_struct_same_tag", "no cover lists",
       [](Kit& k)
       {
           StructType* a {sel_compat(k, "P", true, {{"v", k.i32}})};
           StructType* b {sel_compat(k, "P", true, {{"v", k.i32}})};
           sel_type_output(k, k.st(a), k.st(b));
       });
    rc("fnptr_rej_decl_unclear_struct_sign", "no cover lists",
       [](Kit& k)
       {
           // members that the test itself reads as one: `int` against `unsigned`, alone and as elements
           StructType* a {sel_compat(k, "A", false, {{"v", k.i32}, {"w", k.prog.array_of(k.i32, 2U)}})};
           StructType* b {sel_compat(k, "B", false, {{"v", k.u32}, {"w", k.prog.array_of(k.u32, 2U)}})};
           sel_type_output(k, k.st(a), k.st(b));
       });
    rc("fnptr_rej_decl_unclear_struct_depth", "no cover lists",
       [](Kit& k)
       {
           // a `static A* n` and a `B**` result
           StructType* a {sel_compat(k, "A", false, {{"v", k.i32}})};
           StructType* b {sel_compat(k, "B", false, {{"v", k.i32}})};
           sel_type_output(k, k.ptr(k.st(a)), k.ptr(k.st(b)));
       });
    rc("fnptr_rej_decl_unclear_struct_load", "no cover lists",
       [](Kit& k)
       {
           // `owns(**r)`: a pointer the other unit stored
           StructType* a {sel_compat(k, "A", false, {{"v", k.i32}})};
           StructType* b {sel_compat(k, "B", false, {{"v", k.i32}})};
           sel_type_output(k, k.st(a), k.st(b), true);
       });
    rc("fnptr_rej_decl_unclear_struct_pointer_member", "no cover lists",
       [](Kit& k)
       {
           StructType* a {sel_compat(k, "A", false, {{"v", k.i32}})};
           StructType* b {sel_compat(k, "B", false, {{"v", k.i32}})};
           StructType* oa {sel_compat(k, "OA", true, {{"p", k.ptr(k.st(a))}})};
           StructType* ob {sel_compat(k, "OA", true, {{"p", k.ptr(k.st(b))}})};
           sel_type_output(k, k.st(oa), k.st(ob));
       });
    rc("fnptr_rej_decl_unclear_struct_cycle", "no cover lists",
       [](Kit& k)
       {
           // `struct { int v; A* next; }` against the same over `B`: the cycle through the pointer counts as equal
           StructType* a {sel_compat(k, "A", false, {{"v", k.i32}})};
           StructType* b {sel_compat(k, "B", false, {{"v", k.i32}})};
           k.prog.add_member(a, "next", k.ptr(k.st(a)), k.at());
           k.prog.add_member(b, "next", k.ptr(k.st(b)), k.at());
           sel_type_output(k, k.st(a), k.st(b));
       });
    rc("fnptr_rej_decl_unclear_struct_sub_object", "no cover lists",
       [](Kit& k)
       {
           StructType* a {sel_compat(k, "A", false, {{"v", k.i32}})};
           StructType* b {sel_compat(k, "B", false, {{"v", k.i32}})};
           StructType* o {sel_compat(k, "O", true, {{"x", k.i32}, {"in", k.st(a)}})};
           sel_type_output(k, k.st(o), k.st(b));
       });
    rc("fnptr_rej_decl_unclear_struct_element", "no cover lists",
       [](Kit& k)
       {
           StructType* a {sel_compat(k, "A", false, {{"v", k.i32}})};
           StructType* b {sel_compat(k, "B", false, {{"v", k.i32}})};
           StructType* o {sel_compat(k, "O", true, {{"e", k.prog.array_of(k.st(a), 2U)}})};
           sel_type_output(k, k.st(o), k.st(b));
       });
    rc("fnptr_rej_decl_unclear_struct_array_count", "no cover lists",
       [](Kit& k)
       {
           // a flexible array member of the other file is compatible with both counts
           StructType* a {sel_compat(k, "A", false, {{"v", k.i32}, {"w", k.prog.array_of(k.i32, 2U)}})};
           StructType* b {sel_compat(k, "B", false, {{"v", k.i32}, {"w", k.prog.array_of(k.i32, 1U)}})};
           sel_type_output(k, k.st(a), k.st(b));
       });
    rc("fnptr_rej_decl_unclear_struct_twin_leaf", "no cover lists",
       [](Kit& k)
       {
           // `static struct { A* a; B* b; } s` and a `B**` result: the leaf `b` is listed but for `a`, which C may read as a `B*`
           StructType* a {sel_compat(k, "A", false, {{"v", k.i32}})};
           StructType* b {sel_compat(k, "B", false, {{"v", k.i32}})};
           StructType* q {sel_compat(k, "Q", true, {{"a", k.ptr(k.st(a))}, {"b", k.ptr(k.st(b))}})};
           sel_type_output(k, k.st(q), k.ptr(k.st(b)));
       });
    rc("fnptr_rej_decl_other_type_struct_one_tagged", "no cover lists",
       [](Kit& k)
       {
           sel_compat_apart(k, sel_compat(k, "A", false, {{"v", k.i32}}), sel_compat(k, "A", true, {{"v", k.i32}}));
       });
    rc("fnptr_rej_decl_other_type_struct_two_tags", "no cover lists",
       [](Kit& k)
       {
           sel_compat_apart(k, sel_compat(k, "P", true, {{"v", k.i32}}), sel_compat(k, "Q", true, {{"v", k.i32}}));
       });
    rc("fnptr_rej_decl_other_type_struct_member_name", "no cover lists",
       [](Kit& k)
       {
           sel_compat_apart(k, sel_compat(k, "A", false, {{"v", k.i32}}), sel_compat(k, "B", false, {{"w", k.i32}}));
       });
    rc("fnptr_rej_decl_other_type_struct_member_count", "no cover lists",
       [](Kit& k)
       {
           sel_compat_apart(k, sel_compat(k, "A", false, {{"v", k.i32}}),
                            sel_compat(k, "B", false, {{"v", k.i32}, {"w", k.i32}}));
       });
    rc("fnptr_rej_decl_other_type_struct_member_width", "no cover lists",
       [](Kit& k)
       {
           const Type i16 {Type::integer(k.prog.int_type("short", 16, true))};
           sel_compat_apart(k, sel_compat(k, "A", false, {{"v", k.i32}}), sel_compat(k, "B", false, {{"v", i16}}));
       });
    rc("fnptr_rej_decl_other_type_struct_array_count_name", "no cover lists",
       [](Kit& k)
       {
           sel_compat_apart(k, sel_compat(k, "A", false, {{"v", k.i32}, {"w", k.prog.array_of(k.i32, 2U)}}),
                            sel_compat(k, "B", false, {{"v", k.i32}, {"x", k.prog.array_of(k.i32, 3U)}}));
       });
    rc("fnptr_rej_decl_other_type_struct_cycle", "no cover lists",
       [](Kit& k)
       {
           StructType* a {sel_compat(k, "A", false, {{"v", k.i32}})};
           StructType* b {sel_compat(k, "B", false, {{"v", k.i32}})};
           k.prog.add_member(a, "next", k.ptr(k.st(a)), k.at());
           k.prog.add_member(b, "next", k.ptr(k.st(b)), k.at());
           k.prog.add_member(a, "last", k.i32, k.at());
           k.prog.add_member(b, "tail", k.i32, k.at());
           sel_compat_apart(k, a, b);
       });

    lc("fnptr_ct_static_apart",
       "a `static` local nobody hands out does not cover what a call through a contract type returns: the result is not the local, and it can be handed on",
       [](Kit& k)
       {
           // `void put(int *p) requires(owns(*p))`, declared only; `int probe(make_fn *f) { static int s; int *p = f(); *p = 1; check(p != &s); put(p); return 0; }`
           const Type ip {k.ptr(k.i32)};
           FnType* t {sel_slot_type(k)};
           Function* put {sel_declared(k, "put", k.vd, {{"p", ip}})};
           Function* probe {k.fn("probe", k.i32, {{"f", FnSel::ptr(t)}})};
           Global* n {sel_static(k, probe)};
           sel_slot_static(k, t, n);
           sel_implicit(k, put, n, 0);
           put->requires_.push_back(Clause {k.b.atom(AtomKind::Owns, k.b.text(k.F(put, 0), "p"), 1, k.at()), put->loc});
           k.req(probe, FnSel::nonnull(k, t, k.F(probe, 0)));
           sel_implicit(k, probe, n, 0);
           const Var* p {k.local(probe, "p", ip)};
           const SrcLoc at {k.at()};
           probe->body =
               k.blk({k.decl(p, k.b.call(t->call, {k.b.text(k.pv(probe, 0), "f")}, k.at())),
                      k.store(k.v(p), k.num(k.i32, "1")), k.b.check(k.ne(k.v(p), k.b.global_addr(n, k.at())), at),
                      k.es(k.call(put, {k.v(p)})), k.ret(k.num(k.i32, "0"))});
           k.done(probe);
           FnSel::body(k, t);
       });
    lc("fnptr_ct_static_handed",
       "a `static` local that an implementer hands out covers what a call through the type returns: the result may be the local",
       [](Kit& k)
       {
           // `int *give(void) ensures(r, r != NULL && owns(*r)) { static int s; return &s; }` converted to the type; `int probe(make_fn *f) { int *x = give(); int *p = f(); check(x != p); return 0; }`
           const Type ip {k.ptr(k.i32)};
           Function* give {sel_hander(k, k.i32, SelHand::Owns)};
           Global* n {sel_static(k, give)};
           sel_hand(k, give, n, SelHand::Owns);
           FnType* t {sel_slot_type(k)};
           sel_slot_static(k, t, n);
           std::vector<SrcLoc> sites;
           sel_register(k, t, {give}, sites);
           Function* probe {k.fn("probe", k.i32, {{"f", FnSel::ptr(t)}})};
           k.req(probe, FnSel::nonnull(k, t, k.F(probe, 0)));
           sel_implicit(k, probe, n, 0);
           const Var* x {k.local(probe, "x", ip)};
           const Var* p {k.local(probe, "p", ip)};
           const SrcLoc at {k.at()};
           probe->body = k.blk({k.decl(x, k.call(give, {})),
                                k.decl(p, k.b.call(t->call, {k.b.text(k.pv(probe, 0), "f")}, k.at())),
                                k.b.check(k.ne(k.v(x), k.v(p)), at), k.ret(k.num(k.i32, "0"))});
           k.done(probe);
           FnSel::body(k, t);
           k.fail("check", at);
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

    // ---- cells (record 0076 item 9; M4.7 Part C) ----
    // `int run() { struct box b; [b.cb = inc;] b.n = 1; int r = b.cb(b.n); check(1 <= r && r <= 200); check(b.cb == inc | NULL); return 0; }`
    const auto member_life = [](Kit& k, int mode)
    {
        const SelCell c {sel_cell(k)};
        Function* f {k.fn("run", k.i32)};
        Var* b {k.scell(f, "b", c.box)};
        std::vector<const Stmt*> body {k.decl(b, nullptr)};
        if (mode != 2)
        {
            body.push_back(k.lstore(k.addr(b), 0, FnSel::value(k, c.t, c.inc)));
        }
        body.push_back(k.lstore(k.addr(b), 1, k.num(k.i32, "1")));
        const Expr* fp {k.leaf(k.addr(b), 0)};
        const Var* r {k.local(f, "r", k.i32)};
        body.push_back(k.decl(r, k.call(c.t->call, {k.leaf(k.addr(b), 1), fp})));
        body.push_back(k.chk(k.land(k.ge_c(k.v(r), k.i32, "1"), k.le_c(k.v(r), k.i32, "200"))));
        const Stmt* chk {
            k.chk(k.eq(k.leaf(k.addr(b), 0), mode == 1 ? k.b.fn_null(c.t, k.at()) : FnSel::value(k, c.t, c.inc)))};
        body.push_back(chk);
        body.push_back(k.ret(k.num(k.i32, "0")));
        f->body = k.blkc(body);
        k.done(f);
        FnSel::body(k, c.t);
        sel_no_range(k);
        sel_has(k, "field v_fn_1_int_x20_x28int_x29: Int");
        if (mode == 1)
        {
            k.fail("check", chk->loc);
        }
        if (mode == 2)
        {
            k.fail("uninitialized", fp->loc);
        }
    };
    lc("fnptr_cell_member", "a structure member holds a pointer to a function: stored, loaded, called and compared",
       [=](Kit& k)
       {
           member_life(k, 0);
       });
    lc("fnptr_cell_member_wrong", "the member that was given `inc` is not null",
       [=](Kit& k)
       {
           member_life(k, 1);
       });
    lc("fnptr_cell_member_uninit", "a call through a member that was never written",
       [=](Kit& k)
       {
           member_life(k, 2);
       });

    // `int run(struct box *s) requires(owns(s->cb) [&& s->cb != NULL]) ensures(owns(s->cb) && s->cb == old(s->cb)) { [s->cb = inc;] return s->cb(1); }`
    const auto member_param = [](Kit& k, int mode)
    {
        const SelCell c {sel_cell(k)};
        sel_reg(k, c.t, c.inc);
        Function* f {k.fn("run", k.i32, {{"s", k.ptr(k.st(c.box))}})};
        const auto formal = [&]()
        {
            return k.mem(k.F(f, 0), 0);
        };
        k.req(f, k.b.atom(AtomKind::Owns, formal(), 0, k.at()));
        if (mode != 1)
        {
            k.req(f, k.ne(k.deref(formal()), k.b.fn_null(c.t, k.at())));
        }
        k.ens(f, k.b.atom(AtomKind::Owns, formal(), 0, k.at()));
        const Clause same {k.cl(k.eq(k.deref(formal()), k.old(k.deref(formal()))))};
        f->ensures_.push_back(same);
        std::vector<const Stmt*> body;
        if (mode == 2)
        {
            body.push_back(k.lstore(k.pv(f, 0), 0, FnSel::value(k, c.t, c.inc)));
        }
        const Expr* call {sel_through(k, c.t, k.leaf(k.pv(f, 0), 0))};
        const Stmt* ret {k.ret(call)};
        body.push_back(ret);
        f->body = k.blk(body);
        k.done(f);
        FnSel::body(k, c.t);
        sel_no_range(k);
        if (mode == 1)
        {
            k.fail("null-dereference", call->loc);
        }
        if (mode == 2)
        {
            k.fail_with_note("postcondition", ret->loc, same.loc.line);
        }
    };
    lc("fnptr_cell_member_contract",
       "`owns(s->cb)` with `s->cb != NULL`: the callee is loaded, called, and the member is as before",
       [=](Kit& k)
       {
           member_param(k, 0);
       });
    lc("fnptr_cell_member_contract_null", "without `s->cb != NULL` the call may be through a null pointer",
       [=](Kit& k)
       {
           member_param(k, 1);
       });
    lc("fnptr_cell_member_contract_written", "after `s->cb = inc` the member need not be what it was",
       [=](Kit& k)
       {
           member_param(k, 2);
       });

    // `int (*g)(int) = inc; int main() { check(g == inc); g(1); g = NULL; check(g == NULL); return 0; }`.  Modes: 1 `check(g == NULL)` first; 2 nothing written (zero) and `g(1)`;
    // 3 an unknown global: `check(g == inc)` and `check(g == NULL)` both fail
    const auto global_life = [](Kit& k, int mode)
    {
        const SelCell c {sel_cell(k)};
        sel_reg(k, c.t, c.inc);
        Global* g {sel_fn_global(k, c.t, "g", mode == 2 ? nullptr : c.inc,
                                 mode == 3 ? GlobalInit::Unknown : GlobalInit::Value, mode != 2)};
        const auto gp = [&]()
        {
            return k.b.global_addr(g, k.at());
        };
        Function* m {k.fn("main", k.i32)};
        std::vector<const Stmt*> body;
        if (mode == 2)
        {
            const Expr* call {sel_through(k, c.t, k.deref(gp()))};
            body.push_back(k.es(call));
            k.fail("null-dereference", call->loc);
        }
        else
        {
            const Stmt* first {
                k.chk(k.eq(k.deref(gp()), mode == 1 ? k.b.fn_null(c.t, k.at()) : FnSel::value(k, c.t, c.inc)))};
            body.push_back(first);
            if (mode != 0)
            {
                k.fail("check", first->loc);
            }
            if (mode == 3)
            {
                const Stmt* second {k.chk(k.eq(k.deref(gp()), k.b.fn_null(c.t, k.at())))};
                body.push_back(second);
                k.fail("check", second->loc);
            }
            if (mode == 0)
            {
                body.push_back(k.es(sel_through(k, c.t, k.deref(gp()))));
                body.push_back(k.store(gp(), k.b.fn_null(c.t, k.at())));
                body.push_back(k.chk(k.eq(k.deref(gp()), k.b.fn_null(c.t, k.at()))));
            }
        }
        body.push_back(k.ret(k.num(k.i32, "0")));
        m->body = k.blk(body);
        k.done(m);
        k.prog.set_entry(m);
        FnSel::body(k, c.t);
        sel_no_range(k);
    };
    lc("fnptr_cell_global", "a global initialized with a function: `program_start` states its number",
       [=](Kit& k)
       {
           global_life(k, 0);
       });
    lc("fnptr_cell_global_wrong", "the global initialized with `inc` is not null",
       [=](Kit& k)
       {
           global_life(k, 1);
       });
    lc("fnptr_cell_global_zero", "a global with no initializer is null",
       [=](Kit& k)
       {
           global_life(k, 2);
       });
    lc("fnptr_cell_global_unknown", "an unknown global holds an unknown value: nothing is stated of it",
       [=](Kit& k)
       {
           global_life(k, 3);
       });

    // A conversion no body holds: the initializer alone makes `inc` an implementer, so the dispatcher has its branch and proves it (`weak`: at the declaration)
    const auto initializer_only = [](Kit& k, bool weak)
    {
        FnType* t {sel_int_type(k, true)};
        Function* inc {sel_inc(k, "inc", "1000", weak)};
        Global* g {sel_fn_global(k, t, "g", inc)};
        Function* m {k.fn("main", k.i32)};
        m->body = k.blk({k.es(sel_through(k, t, k.deref(k.b.global_addr(g, k.at())))), k.ret(k.num(k.i32, "0"))});
        k.done(m);
        k.prog.set_entry(m);
        FnSel::body(k, t);
        sel_no_range(k);
        if (weak)
        {
            k.fail("function-type", g->init->loc, 1U, "", "[postcondition]");
        }
    };
    lc("fnptr_cell_initializer_only", "a function converted only by a global's initializer is proved against the type",
       [=](Kit& k)
       {
           initializer_only(k, false);
       });
    lc("fnptr_cell_initializer_only_weak", "one that promises less fails at the declaration",
       [=](Kit& k)
       {
           initializer_only(k, true);
       });

    // `struct box s = {inc, 0}; int main() { check(s.cb == inc | NULL); s.cb(1); return 0; }` (an unknown leaf: the check fails)
    const auto struct_global = [](Kit& k, int mode)
    {
        const SelCell c {sel_cell(k)};
        sel_reg(k, c.t, c.inc);
        Global* g {k.prog.add_global("s", k.st(c.box), k.at())};
        GlobalLeaf cb;
        cb.kind = mode == 2 ? GlobalInit::Unknown : GlobalInit::Value;
        cb.init = k.b.fn_value(c.t, c.inc, k.at());
        cb.value = cb.init->value;
        cb.loc = cb.init->loc;
        g->leaves = {cb, sel_zero_leaf(k, k.i32)};
        const auto member = [&]()
        {
            return k.deref(k.mem(k.b.global_addr(g, k.at()), 0));
        };
        Function* m {k.fn("main", k.i32)};
        const Stmt* chk {k.chk(k.eq(member(), mode == 1 ? k.b.fn_null(c.t, k.at()) : FnSel::value(k, c.t, c.inc)))};
        std::vector<const Stmt*> body {chk};
        if (mode == 0)
        {
            body.push_back(k.es(sel_through(k, c.t, member())));
        }
        else
        {
            k.fail("check", chk->loc);
        }
        body.push_back(k.ret(k.num(k.i32, "0")));
        m->body = k.blk(body);
        k.done(m);
        k.prog.set_entry(m);
        FnSel::body(k, c.t);
        sel_no_range(k);
    };
    lc("fnptr_cell_struct_global", "a member of a structure global holds the function its initializer names",
       [=](Kit& k)
       {
           struct_global(k, 0);
       });
    lc("fnptr_cell_struct_global_wrong", "it is not null",
       [=](Kit& k)
       {
           struct_global(k, 1);
       });
    lc("fnptr_cell_struct_global_unknown", "an unknown leaf of a structure global: the check fails",
       [=](Kit& k)
       {
           struct_global(k, 2);
       });

    // `void f() { static int (*n)(int); [n = inc;] check(n == inc); n(1); check(n == inc); }` (the implicit atom on `f`; without the store the value is unknown at entry)
    const auto static_local = [](Kit& k, bool stored)
    {
        const SelCell c {sel_cell(k)};
        sel_reg(k, c.t, c.inc);
        Function* f {k.fn("f", k.vd)};
        Global* n {sel_fn_global(k, c.t, "n", nullptr, GlobalInit::Value, false, f)};
        sel_implicit(k, f, n, 0);
        const auto np = [&]()
        {
            return k.b.global_addr(n, k.at());
        };
        std::vector<const Stmt*> body;
        if (stored)
        {
            body.push_back(k.store(np(), FnSel::value(k, c.t, c.inc)));
        }
        const Expr* call {sel_through(k, c.t, k.deref(np()))};
        body.push_back(k.es(call));
        if (stored)
        {
            body.push_back(k.chk(k.eq(k.deref(np()), FnSel::value(k, c.t, c.inc))));
        }
        else
        {
            k.fail("null-dereference", call->loc);
        }
        f->body = k.blk(body);
        k.done(f);
        FnSel::body(k, c.t);
        sel_no_range(k);
    };
    lc("fnptr_cell_static_local", "a `static` local holds the function it was given, across a call through it",
       [=](Kit& k)
       {
           static_local(k, true);
       });
    lc("fnptr_cell_static_local_unknown", "at the owner's entry its value is unknown: it may be null",
       [=](Kit& k)
       {
           static_local(k, false);
       });

    // `void f() { int (*g)(int) = inc; int (**pp)(int) = &g; (*pp)(1); *pp = NULL; check(g == NULL | g != NULL); }`
    const auto local_cell = [](Kit& k, bool wrong)
    {
        const SelCell c {sel_cell(k)};
        sel_reg(k, c.t, c.inc);
        Function* f {k.fn("f", k.vd)};
        Var* g {k.cell(f, "g", FnSel::ptr(c.t))};
        const Var* pp {k.local(f, "pp", k.ptr(FnSel::ptr(c.t)))};
        const Stmt* d {k.decl(g, FnSel::value(k, c.t, c.inc))};
        const Stmt* dp {k.decl(pp, k.addr(g))};
        const Stmt* call {k.es(sel_through(k, c.t, k.deref(k.pn(pp))))};
        const Stmt* store {k.store(k.pn(pp), k.b.fn_null(c.t, k.at()))};
        const Expr* null {k.b.fn_null(c.t, k.at())};
        const Stmt* chk {k.chk(wrong ? k.ne(k.v(g), null) : k.eq(k.v(g), null))};
        f->body = k.blkc({d, dp, call, store, chk});
        k.done(f);
        FnSel::body(k, c.t);
        sel_no_range(k);
        sel_has(k, "field v_fn_1_int_x20_x28int_x29: Int");
        if (wrong)
        {
            k.fail("check", chk->loc);
        }
    };
    lc("fnptr_cell_address_taken",
       "a local whose address is taken is a cell: called and written through the pointer to it",
       [=](Kit& k)
       {
           local_cell(k, false);
       });
    lc("fnptr_cell_address_taken_wrong", "after `*pp = NULL` the variable is null",
       [=](Kit& k)
       {
           local_cell(k, true);
       });

    // `int run(int (*f)(int)) requires(f != NULL) { int (**pp)(int) = &f; return (*pp)(1); }`
    const auto param_cell = [](Kit& k, bool nn)
    {
        const SelCell c {sel_cell(k)};
        sel_reg(k, c.t, c.inc);
        Function* f {k.fn("run", k.i32, {{"f", FnSel::ptr(c.t)}})};
        f->mark_address_taken(f->param_var(0));
        const Var* pp {k.local(f, "pp", k.ptr(FnSel::ptr(c.t)))};
        if (nn)
        {
            k.req(f, FnSel::nonnull(k, c.t, k.F(f, 0)));
        }
        const Stmt* dp {k.decl(pp, k.addr(f->param_var(0)))};
        const Expr* call {sel_through(k, c.t, k.deref(k.pn(pp)))};
        f->body = k.blkc({dp, k.ret(call)});
        k.done(f);
        FnSel::body(k, c.t);
        sel_no_range(k);
        if (!nn)
        {
            k.fail("null-dereference", call->loc);
        }
    };
    lc("fnptr_cell_address_of_parameter", "a parameter whose address is taken holds the value it was passed",
       [=](Kit& k)
       {
           param_cell(k, true);
       });
    lc("fnptr_cell_address_of_parameter_null", "which may be null",
       [=](Kit& k)
       {
           param_cell(k, false);
       });

    // `int run(int (**pp)(int)) requires(owns(*pp) | reads(*pp)) requires(*pp != NULL) ensures(same) { [*pp = NULL;] return (*pp)(1); }`.  Modes: 0 `owns`, 1 `reads`; 2 `reads` and a
    // write (permission); 3 no `*pp != NULL`
    const auto pointee = [](Kit& k, int mode)
    {
        const SelCell c {sel_cell(k)};
        sel_reg(k, c.t, c.inc);
        Function* f {k.fn("run", k.i32, {{"pp", k.ptr(FnSel::ptr(c.t))}})};
        const AtomKind kind {mode == 0 ? AtomKind::Owns : AtomKind::Reads};
        k.req(f, k.b.atom(kind, k.F(f, 0), 0, k.at()));
        if (mode != 3)
        {
            k.req(f, k.ne(k.deref(k.F(f, 0)), k.b.fn_null(c.t, k.at())));
        }
        k.ens(f, k.b.atom(kind, k.F(f, 0), 0, k.at()));
        std::vector<const Stmt*> body;
        SrcLoc write;
        if (mode == 2)
        {
            const Stmt* st {k.store(k.pv(f, 0), FnSel::value(k, c.t, c.inc))};
            write = st->loc;
            body.push_back(st);
        }
        const Expr* call {sel_through(k, c.t, k.deref(k.pv(f, 0)))};
        body.push_back(k.ret(call));
        f->body = k.blk(body);
        k.done(f);
        FnSel::body(k, c.t);
        sel_no_range(k);
        if (mode == 2)
        {
            k.fail("permission", write);
        }
        if (mode == 3)
        {
            k.fail("null-dereference", call->loc);
        }
    };
    lc("fnptr_cell_owns_pointee", "`owns(*pp)` of a pointer to a pointer to a function",
       [=](Kit& k)
       {
           pointee(k, 0);
       });
    lc("fnptr_cell_reads_pointee", "`reads(*pp)`: the value is loaded and called",
       [=](Kit& k)
       {
           pointee(k, 1);
       });
    lc("fnptr_cell_reads_pointee_write", "a write under `reads(*pp)`",
       [=](Kit& k)
       {
           pointee(k, 2);
       });
    lc("fnptr_cell_owns_pointee_null", "without `*pp != NULL`",
       [=](Kit& k)
       {
           pointee(k, 3);
       });

    // `struct box *s = calloc | malloc; if (s != NULL) { check(s->cb == NULL | != NULL); free(s); }`.  Modes: 0 calloc, 1 calloc and `!= NULL`, 2 malloc and a read, 3 malloc,
    // `s->cb = inc`, the call
    const auto heap = [](Kit& k, int mode)
    {
        const SelCell c {sel_cell(k)};
        sel_reg(k, c.t, c.inc);
        const Type sp {k.ptr(k.st(c.box))};
        Function* m {heap_alloc_view(k, mode < 2 ? "calloc" : "malloc", k.st(c.box), mode < 2)};
        Function* fr {heap_free_view(k, k.st(c.box))};
        Function* f {k.fn("f", k.vd)};
        Var* p {k.local(f, "s", sp)};
        std::vector<const Stmt*> in;
        if (mode == 3)
        {
            in.push_back(k.lstore(k.pn(p), 0, FnSel::value(k, c.t, c.inc)));
            in.push_back(k.es(sel_through(k, c.t, k.leaf(k.pn(p), 0))));
        }
        else if (mode == 2)
        {
            // the value is read into a variable nothing checks: the one error is the read of a member with no value
            const Var* g {k.local(f, "g", FnSel::ptr(c.t))};
            const Expr* rd {k.leaf(k.pn(p), 0)};
            in.push_back(k.decl(g, rd));
            k.fail("uninitialized", rd->loc);
        }
        else
        {
            const Expr* rd {k.leaf(k.pn(p), 0)};
            const Expr* null {k.b.fn_null(c.t, k.at())};
            const Stmt* chk {k.chk(mode == 1 ? k.ne(rd, null) : k.eq(rd, null))};
            in.push_back(chk);
            if (mode == 1)
            {
                k.fail("check", chk->loc);
            }
        }
        in.push_back(k.es(k.call(fr, {k.pn(p)})));
        f->body = k.blk({k.decl(p, k.call(m, {})), k.iff(k.ne(k.pn(p), k.nul(sp)), k.blk(in))});
        k.done(f);
        FnSel::body(k, c.t);
        sel_no_range(k);
    };
    lc("fnptr_cell_calloc", "`calloc` gives a null pointer to a function (record 0047 item 2's platform assumption)",
       [=](Kit& k)
       {
           heap(k, 0);
       });
    lc("fnptr_cell_calloc_wrong", "it is not non-null",
       [=](Kit& k)
       {
           heap(k, 1);
       });
    lc("fnptr_cell_malloc_uninit", "`malloc` gives a member with no value",
       [=](Kit& k)
       {
           heap(k, 2);
       });
    lc("fnptr_cell_malloc", "a heap member is stored, called and freed with its block",
       [=](Kit& k)
       {
           heap(k, 3);
       });

    // By value: `struct box make() ensures(r.cb == inc)`, `int use(struct box b) requires(b.cb != NULL) { return b.cb(1); }`, `void f() { struct box s = make(); use(s | {NULL, 0}); }`
    const auto by_value = [](Kit& k, bool wrong)
    {
        const SelCell c {sel_cell(k)};
        Function* make {k.fn("make", k.st(c.box))};
        k.ens(make, k.eq(k.b.field(k.R(make), 0, k.at()), FnSel::value(k, c.t, c.inc)));
        make->body =
            k.blk({k.ret(k.b.aggregate(k.st(c.box), {FnSel::value(k, c.t, c.inc), k.num(k.i32, "0")}, k.at()))});
        k.done(make);
        Function* use {k.fn("use", k.i32, {{"b", k.st(c.box)}})};
        use->mark_address_taken(use->param_var(0));
        k.req(use, FnSel::nonnull(k, c.t, k.b.field(k.F(use, 0), 0, k.at())));
        use->body = k.blk({k.ret(sel_through(k, c.t, k.leaf(k.addr(use->param_var(0)), 0)))});
        k.done(use);
        Function* f {k.fn("f", k.vd)};
        Var* s {k.scell(f, "s", c.box)};
        const Stmt* d {k.decl(s, nullptr)};
        const Stmt* copy {k.store(k.addr(s), k.call(make, {}))};
        const Expr* arg {wrong ? k.b.aggregate(k.st(c.box), {k.b.fn_null(c.t, k.at()), k.num(k.i32, "0")}, k.at())
                               : k.b.aggregate(k.st(c.box), {k.leaf(k.addr(s), 0), k.leaf(k.addr(s), 1)}, k.at())};
        const Expr* call {k.call(use, {arg})};
        f->body = k.blkc({d, copy, k.es(call)});
        k.done(f);
        FnSel::body(k, c.t);
        sel_no_range(k);
        if (wrong)
        {
            k.fail("precondition", call->loc);
        }
    };
    lc("fnptr_cell_by_value", "a structure with such a member is returned, copied and passed by value",
       [=](Kit& k)
       {
           by_value(k, false);
       });
    lc("fnptr_cell_by_value_wrong", "a null member passed where the callee requires non-null",
       [=](Kit& k)
       {
           by_value(k, true);
       });

    // `void run(struct box *s, int n) requires(owns(s->cb) && s->cb != NULL && 0 <= n <= 10) ensures(owns(s->cb))
    //  { for (int i = 0; i < n; ) { s->cb(1); s->cb = inc | NULL; i++; } }` with `s->cb != NULL` as the loop's invariant
    const auto loop = [](Kit& k, bool wrong)
    {
        const SelCell c {sel_cell(k)};
        sel_reg(k, c.t, c.inc);
        Function* f {k.fn("run", k.vd, {{"s", k.ptr(k.st(c.box))}, {"n", k.i32}})};
        k.req(f, k.b.atom(AtomKind::Owns, k.mem(k.F(f, 0), 0), 0, k.at()));
        k.req(f, k.ne(k.deref(k.mem(k.F(f, 0), 0)), k.b.fn_null(c.t, k.at())));
        k.req(f, k.range(k.F(f, 1), k.i32, "0", "10"));
        k.ens(f, k.b.atom(AtomKind::Owns, k.mem(k.F(f, 0), 0), 0, k.at()));
        const Var* i {k.local(f, "i", k.i32)};
        const Stmt* di {k.decl(i, k.num(k.i32, "0"))};
        const Stmt* body {
            k.blk({k.es(sel_through(k, c.t, k.leaf(k.pv(f, 0), 0))),
                   k.lstore(k.pv(f, 0), 0, wrong ? k.b.fn_null(c.t, k.at()) : FnSel::value(k, c.t, c.inc)),
                   k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))})};
        const Clause keep {k.cl(k.ne(k.leaf(k.pv(f, 0), 0), k.b.fn_null(c.t, k.at())))};
        const Stmt* w {k.whl(k.lt(k.v(i), k.pv(f, 1)),
                             {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pv(f, 1)))), keep},
                             {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, body)};
        f->body = k.blk({di, w});
        k.done(f);
        FnSel::body(k, c.t);
        sel_no_range(k);
        if (wrong)
        {
            k.fail("invariant-preserved", keep.loc);
        }
    };
    lc("fnptr_cell_loop", "a loop that calls through a member and writes it",
       [=](Kit& k)
       {
           loop(k, false);
       });
    lc("fnptr_cell_loop_wrong", "writing null breaks the invariant",
       [=](Kit& k)
       {
           loop(k, true);
       });

    // Record 0076 item 8 (C), question 743: two function types are one to the test of an output where their results are one by it, whatever their parameters
    const auto rule_c = [](Kit& k, Type ret_a, std::vector<Type> ps_a, Type ret_b, std::vector<Type> ps_b, bool loaded)
    {
        // two types nothing converts to and nothing calls through: no dispatcher and no trusted method
        const auto type = [&](const std::string& name, const Type& ret, const std::vector<Type>& ps)
        {
            std::vector<Param> params;
            for (const Type& t : ps)
            {
                Param p;
                p.type = t;
                p.loc = k.at();
                params.push_back(p);
            }
            return k.prog.add_fn_type(name, ret, params, k.at());
        };
        FnType* a {type("A", ret_a, ps_a)};
        FnType* b {type("B", ret_b, ps_b)};
        sel_type_output(k, FnSel::ptr(a), FnSel::ptr(b), loaded);
    };
    rc("fnptr_rej_decl_unclear_fn_parameters", "no cover lists",
       [=](Kit& k)
       {
           rule_c(k, k.i32, {k.i32}, k.i32, {k.i32, k.i32}, false);
       });
    rc("fnptr_rej_decl_unclear_fn_parameters_load", "no cover lists",
       [=](Kit& k)
       {
           rule_c(k, k.i32, {k.i32}, k.i32, {}, true);
       });
    rc("fnptr_rej_decl_unclear_fn_result_width", "no cover lists",
       [=](Kit& k)
       {
           rule_c(k, k.i32, {}, k.u32, {k.i32}, false);
       });
    rc("fnptr_rej_decl_unclear_fn_result_void", "no cover lists",
       [=](Kit& k)
       {
           rule_c(k, k.vd, {}, k.vd, {k.i32}, false);
       });
    rc("fnptr_rej_decl_other_type_fn_result", "no cover lists",
       [=](Kit& k)
       {
           rule_c(k, k.i32, {k.i32}, k.i64, {k.i32}, false);
       });

    // a lemma may take a pointer to a structure with such a member: `void same(struct box *s, int x) requires(x == 4) ensures(x == 4 | 5) {}`, called by a ghost statement
    const auto lemma_holds = [](Kit& k, bool wrong)
    {
        const SelCell c {sel_cell(k)};
        Function* lem {k.fn("same", k.vd, {{"s", k.ptr(k.st(c.box))}, {"x", k.i32}})};
        lem->lemma = true;
        k.req(lem, k.eq_c(k.F(lem, 1), k.i32, "4"));
        const Clause post {k.cl(k.eq_c(k.F(lem, 1), k.i32, wrong ? "5" : "4"))};
        lem->ensures_.push_back(post);
        lem->body = k.blk({});
        k.done(lem);
        Function* f {k.fn("run", k.vd)};
        Var* b {k.scell(f, "b", c.box)};
        const Stmt* d {k.decl(b, nullptr)};
        const Var* q {k.local(f, "q", k.ptr(k.st(c.box)))};
        const Stmt* dq {k.decl(q, k.addr(b))};
        const Stmt* use {k.b.ghost_call(k.call(lem, {k.pn(q), k.num(k.i32, "4")}), k.at())};
        f->body = k.blkc({d, dq, use});
        k.done(f);
        FnSel::body(k, c.t);
        sel_no_range(k);
        if (wrong)
        {
            k.fail_with_note("postcondition", lem->end_loc, post.loc.line);
        }
    };
    lc("fnptr_cell_lemma_takes_the_structure", "a lemma takes a pointer to a structure with such a member",
       [=](Kit& k)
       {
           lemma_holds(k, false);
       });
    lc("fnptr_cell_lemma_takes_the_structure_wrong", "and its `ensures` is proved",
       [=](Kit& k)
       {
           lemma_holds(k, true);
       });

    // Beside a pointer into an array-allocated type (record 0065 item 19's one-cell place): `s = malloc(); q = malloc(); p = malloc_n(n);` then, all non-null,
    // `r = &s->cb; *r = inc; *q = inc; while (i < n) invariant(0 <= i <= n && *r != NULL && *q != NULL) { p[i] = 0; (*r)(1); (*q)(1); *r = inc | NULL; i++; }`, then `check(*r != NULL)`
    // and, in the vacuity twin, `check(false)`.  `q` is a pointer to a pointer to a function of a block of its own.
    const auto loop_beside_array = [](Kit& k, int mode)
    {
        const SelCell c {sel_cell(k)};
        sel_reg(k, c.t, c.inc);
        const Type cell {FnSel::ptr(c.t)};
        const Type sp {k.ptr(k.st(c.box))};
        const Type qp {k.ptr(cell)};
        const Type ip {k.ptr(k.i32)};
        Function* ms {heap_alloc_view(k, "malloc", k.st(c.box), false)};
        Function* fs {heap_free_view(k, k.st(c.box))};
        Function* mq {heap_alloc_view(k, "malloc", cell, false)};
        Function* fq {heap_free_view(k, cell)};
        Function* m {heap_alloc_counted_view(k, "malloc", k.i32)};
        Function* fr {heap_free_array_view(k, k.i32)};
        Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
        k.req(f, k.range(k.F(f, 0), k.i32, "1", "100"));
        Var* sv {k.local(f, "s", sp)};
        Var* q {k.local(f, "q", qp)};
        Var* pv {k.local(f, "p", ip)};
        Var* r {k.local(f, "r", qp)};
        Var* i {k.local(f, "i", k.i32)};
        const auto nn = [&](const Var* x, Type t)
        {
            return k.ne(k.pn(x), k.nul(t));
        };
        const auto null = [&]()
        {
            return k.b.fn_null(c.t, k.at());
        };
        const auto inc = [&]()
        {
            return FnSel::value(k, c.t, c.inc);
        };
        const Stmt* body {
            k.blk({k.store(k.b.elem_addr(k.pn(pv), k.v(i), k.at()), k.num(k.i32, "0")),
                   k.es(sel_through(k, c.t, k.deref(k.pn(r)))), k.es(sel_through(k, c.t, k.deref(k.pn(q)))),
                   k.store(k.pn(r), mode == 1 ? null() : inc()), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))})};
        const Clause keep {k.cl(k.ne(k.deref(k.pn(r)), null()))};
        const Stmt* loop {k.whl(k.lt(k.v(i), k.pv(f, 0)),
                                {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pv(f, 0)))), keep,
                                 k.cl(k.ne(k.deref(k.pn(q)), null()))},
                                {k.cl(k.sub(k.pv(f, 0), k.v(i)))}, body)};
        std::vector<const Stmt*> in {k.decl(r, k.mem(k.pn(sv), 0)),
                                     k.store(k.pn(r), inc()),
                                     k.store(k.pn(q), inc()),
                                     k.decl(i, k.num(k.i32, "0")),
                                     loop,
                                     k.chk(k.ne(k.deref(k.pn(r)), null()))};
        if (mode == 2)
        {
            const Stmt* vac {k.chk(k.no())};
            in.push_back(vac);
            k.fail("check", vac->loc);
        }
        in.push_back(k.es(k.call(fs, {k.pn(sv)})));
        in.push_back(k.es(k.call(fq, {k.pn(q)})));
        in.push_back(k.es(k.call(fr, {k.pn(pv)})));
        f->body = k.blk(
            {k.decl(sv, k.call(ms, {})),
             k.iff(nn(sv, sp),
                   k.blk({k.decl(q, k.call(mq, {})),
                          k.iff(nn(q, qp),
                                k.blk({k.decl(pv, k.call(m, {k.pv(f, 0)})),
                                       k.iff(nn(pv, ip), k.blk(in),
                                             k.blk({k.es(k.call(fs, {k.pn(sv)})), k.es(k.call(fq, {k.pn(q)}))}))}),
                                k.es(k.call(fs, {k.pn(sv)})))}))});
        k.done(f);
        FnSel::body(k, c.t);
        sel_no_range(k);
        sel_has(k, "field v_fn_1_int_x20_x28int_x29: Int");
        if (mode == 1)
        {
            k.fail("invariant-preserved", keep.loc);
        }
    };
    lc("fnptr_cell_loop_beside_array",
       "a loop holds a member and a block of one pointer to a function beside a pointer into an array-allocated type",
       [=](Kit& k)
       {
           loop_beside_array(k, 0);
       });
    lc("fnptr_cell_loop_beside_array_wrong", "writing null through the pointer breaks the invariant",
       [=](Kit& k)
       {
           loop_beside_array(k, 1);
       });
    lc("fnptr_cell_loop_beside_array_vacuity", "check(false) after the loop fails",
       [=](Kit& k)
       {
           loop_beside_array(k, 2);
       });

    // ---- what stays refused (record 0076 "Not built") ----
    const auto plain = [](Kit& k)
    {
        return sel_int_type(k, false);
    };
    const auto empty = [](Kit& k, FnType* t, const std::string& name, Type pt)
    {
        Function* f {k.fn(name, k.vd, {{"p", pt}})};
        f->body = k.blk({});
        k.done(f);
        FnSel::body(k, t);
        return f;
    };
    rc("fnptr_rej_counted_block", "a counted block of pointers to functions, or of structures that hold one",
       [=](Kit& k)
       {
           FnType* t {plain(k)};
           StructType* b {k.strukt("box", {{"cb", FnSel::ptr(t)}})};
           Function* f {empty(k, t, "a", k.ptr(k.st(b)))};
           k.req(f, k.b.counted_block_atom(k.F(f, 0), k.num(k.i32, "2"), k.at()));
       });
    rc("fnptr_rej_pure_reads_member", "in a specification function",
       [=](Kit& k)
       {
           FnType* t {plain(k)};
           StructType* b {k.strukt("box", {{"cb", FnSel::ptr(t)}})};
           Function* f {k.fn("p", k.bl, {{"s", k.ptr(k.st(b))}})};
           f->pure = true;
           k.req(f, k.b.atom(AtomKind::Reads, k.mem(k.F(f, 0), 0), 0, k.at()));
           f->pure_body = k.ne(k.leaf(k.F(f, 0), 0), k.b.fn_null(t, k.at()));
           k.done(f);
           FnSel::body(k, t);
       });
    rc("fnptr_rej_lemma_reads_member",
       "in a measure, a constant, an initializer of static storage or a specification function",
       [=](Kit& k)
       {
           FnType* t {plain(k)};
           StructType* b {k.strukt("box", {{"cb", FnSel::ptr(t)}})};
           Function* f {k.fn("l", k.vd, {{"s", k.ptr(k.st(b))}})};
           f->lemma = true;
           f->body = k.blk({k.chk(k.ne(k.leaf(k.pv(f, 0), 0), k.b.fn_null(t, k.at())))});
           k.done(f);
           FnSel::body(k, t);
       });
    rc("fnptr_rej_predicate_over_a_cell", "is over a pointer to a function",
       [=](Kit& k)
       {
           FnType* t {plain(k)};
           Function* f {k.fn("p", k.bl, {{"s", k.ptr(FnSel::ptr(t))}})};
           f->predicate = true;
           k.done(f);
           FnSel::body(k, t);
       });
    rc("fnptr_rej_arithmetic_on_a_cell", "an operation on a pointer to a function",
       [=](Kit& k)
       {
           FnType* t {plain(k)};
           Function* f {k.fn("a", k.vd, {{"pp", k.ptr(FnSel::ptr(t))}})};
           f->body = k.blk({k.es(k.add(k.deref(k.pv(f, 0)), k.deref(k.pv(f, 0))))});
           k.done(f);
           FnSel::body(k, t);
       });
    rc("fnptr_rej_store_another_type", "a store of a pointer to",
       [=](Kit& k)
       {
           const auto [t1, t2] = two_types(k);
           StructType* b {k.strukt("box", {{"cb", FnSel::ptr(t1)}})};
           Function* f {k.fn("a", k.vd, {{"s", k.ptr(k.st(b))}, {"g", FnSel::ptr(t2)}})};
           f->body = k.blk({k.lstore(k.pv(f, 0), 0, k.pv(f, 1))});
           k.done(f);
           FnSel::body(k, t1);
           FnSel::body(k, t2);
       });
    rc("fnptr_rej_argument_pointer_of_another_type", "pointer to",
       [=](Kit& k)
       {
           const auto [t1, t2] = two_types(k);
           Function* g {empty(k, t1, "g", k.ptr(FnSel::ptr(t1)))};
           Function* f {k.fn("a", k.vd, {{"pp", k.ptr(FnSel::ptr(t2))}})};
           f->body = k.blk({k.es(k.call(g, {k.pv(f, 0)}))});
           k.done(f);
           FnSel::body(k, t2);
       });
    const auto bad_global = [=](Kit& k, int mode)
    {
        const auto [t1, t2] = two_types(k);
        Function* inc {one_impl(k, t1)};
        Function* other {k.fn("other", k.i32, {{"x", k.i32}})};
        other->body = k.blk({k.ret(k.num(k.i32, "1"))});
        k.done(other);
        Global* g {sel_fn_global(k, t1, "g", inc)};
        switch (mode)
        {
            case 0:
                g->init = k.b.fn_value(t2, other, k.at());
                g->value = g->init->value;
                break;
            case 1:
                g->init_kind = Global::Init::Null;
                g->init = nullptr;
                break;
            case 2:
                g->init = nullptr;
                g->value = "1";
                break;
            default:
                g->value = "0";
                break;
        }
        FnSel::body(k, t1);
        FnSel::body(k, t2);
    };
    rc("fnptr_rej_global_of_another_type", "no function converted to its own function type",
       [=](Kit& k)
       {
           bad_global(k, 0);
       });
    rc("fnptr_rej_global_null_kind", "neither a function, null nor unknown",
       [=](Kit& k)
       {
           bad_global(k, 1);
       });
    rc("fnptr_rej_global_value_without_initializer", "no initializer but a value other than 0",
       [=](Kit& k)
       {
           bad_global(k, 2);
       });
    rc("fnptr_rej_global_value_not_the_initializer", "is not its initializer's",
       [=](Kit& k)
       {
           bad_global(k, 3);
       });
    rc("fnptr_rej_leaf_null_kind", "neither a function, null nor unknown",
       [=](Kit& k)
       {
           FnType* t {plain(k)};
           StructType* b {k.strukt("box", {{"cb", FnSel::ptr(t)}})};
           Global* g {k.prog.add_global("s", k.st(b), k.at())};
           GlobalLeaf cb;
           cb.kind = GlobalInit::Null;
           g->leaves = {cb};
           FnSel::body(k, t);
       });
}

} // namespace
