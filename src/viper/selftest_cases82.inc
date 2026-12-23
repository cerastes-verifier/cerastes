// (included by selftest.cpp) M4.7 session 4, record 0076 item 5, "A string in a contract type's contract": a contract type whose pointer parameters carry `cerastes_string` or
// `cerastes_owns_string`.  Both synthesized methods take the ghost length of each such parameter, the dispatcher's calls pass on the method's own (record 0075 item 6, case (ii), no offset), and
// a caller through the type supplies it as at a direct call.  Cases `fnptr_str_*` (each verifies, its twins fail at the one row they name) and `fnptr_strrej_*` (the rules of
// `check_program`).  Built with `FnSel` of selftest_cases80.inc and the atoms of selftest_cases66.inc.
namespace {

// The pieces of one program with a string
struct StrKit
{
    static Type chars(Kit& k)
    {
        return k.ptr(k.i8);
    }

    static const Expr* fx(Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    }

    // `cerastes_string(p)` (ReadsRange) or `cerastes_owns_string(p)` (OwnsRange) on parameter `p` of `f`, the ghost amount `amount`
    static const Expr* atom(Kit& k, Function* f, AtomKind kind, int p, int amount)
    {
        return k.b.string_atom(kind, fx(k, f, p), k.u64, amount, k.at());
    }

    static const Expr* len(Kit& k, Function* f, int p)
    {
        return k.b.str_len(fx(k, f, p), k.u64, k.at());
    }

    static const Expr* U(Kit& k, const char* v)
    {
        return k.num(k.u64, v);
    }

    // The caller's own string parameter `i` passed for the callee's string parameter `param`
    static StrArg own(Kit& k, Function* f, int param, int i)
    {
        return StrArg {param, StrRoot::OwnParam, fx(k, f, i)};
    }

    // The strings of a call in the dispatcher `f` to `callee`: the dispatcher's own, one for each string parameter of the callee
    static std::vector<StrArg> passed_strings(Kit& k, Function* f, const Function* callee, const SrcLoc& l)
    {
        std::vector<StrArg> out;
        for (const int j : string_params(*callee))
        {
            out.push_back(StrArg {j, StrRoot::OwnParam, k.b.formal(*f, j, l)});
        }
        return out;
    }

    // `tamper(strings, is_the_trusted_call, the_branch)` changes what a case's dispatcher passes (for the refusals)
    using Tamper = std::function<void(Kit&, Function*, std::vector<StrArg>&, bool, size_t)>;

    // `if (fp == f1) return f1(args); ... return fnptr_ext_<k>(args, fp);` with the strings (the shape of `FnSel::body`)
    static void body(Kit& k, FnType* t, const Tamper& tamper = Tamper {})
    {
        Function* f {t->call};
        const int n {static_cast<int>(t->params.size())};
        const bool void_k {t->ret.is_void()};
        std::vector<const Stmt*> out;
        size_t at {0U};
        for (const FnType::Implementer& impl : t->implementers)
        {
            const SrcLoc s {impl.site};
            const Expr* cond {k.b.binary(BinaryOp::Eq, k.b.local(f->param_var(n), s),
                                         k.b.int_const(Type::integer(t->value_type), std::to_string(impl.number), s),
                                         s)};
            std::vector<StrArg> strings {passed_strings(k, f, impl.f, s)};
            if (tamper)
            {
                tamper(k, f, strings, false, at);
            }
            const Expr* c {k.b.call(impl.f, FnSel::passed(k, f, n, s), s, strings)};
            const Stmt* then_body {void_k ? k.b.block({k.b.expr_stmt(c, s), k.b.return_stmt(nullptr, s)}, s)
                                          : k.b.return_stmt(c, s)};
            const Stmt* branch {k.b.if_stmt(cond, then_body, nullptr, s)};
            const_cast<Stmt*>(branch)->fn_impl = impl.f;
            const_cast<Stmt*>(branch)->fn_site = s;
            out.push_back(branch);
            ++at;
        }
        std::vector<const Expr*> args {FnSel::passed(k, f, n, t->loc)};
        args.push_back(k.b.local(f->param_var(n), t->loc));
        std::vector<StrArg> strings {passed_strings(k, f, t->ext, t->loc)};
        if (tamper)
        {
            tamper(k, f, strings, true, at);
        }
        const Expr* last {k.b.call(t->ext, args, t->loc, strings)};
        out.push_back(void_k ? k.b.expr_stmt(last, t->loc) : k.b.return_stmt(last, t->loc));
        f->body = k.b.block(out, t->loc, t->loc);
    }

    // `size_t mylen(char *s) requires(string(s)) ensures(string(s) && result == strlen(s))`
    static Function* mylen(Kit& k)
    {
        Function* f {k.fn("mylen", k.u64, {{"s", chars(k)}})};
        k.req(f, atom(k, f, AtomKind::ReadsRange, 0, 0));
        k.ens(f, k.land(atom(k, f, AtomKind::ReadsRange, 0, 0), k.eq(k.R(f), len(k, f, 0))));
        Var* i {k.local(f, "i", k.u64)};
        const Stmt* step {k.asg(i, k.add(k.v(i), U(k, "1")))};
        const Stmt* loop {k.whl(k.ne(k.deref(k.b.elem_addr(k.pn(f->param_var(0)), k.v(i), k.at())), k.num(k.i8, "0")),
                                {k.cl(k.le(k.v(i), len(k, f, 0)))}, {k.cl(k.sub(len(k, f, 0), k.v(i)))},
                                k.blkc({step}))};
        f->body = k.blk({k.decl(i, U(k, "0")), loop, k.ret(k.v(i))});
        k.done(f);
        return f;
    }

    // K `int (char *, char *)`: `requires(string(a0) && string(a1))`, `ensures(string(a0) && string(a1) && (r == 0 || strlen(a0) == strlen(a1)))` (`one`: a string on `a0` only, and no length)
    static FnType* compare_type(Kit& k, bool one = false)
    {
        return FnSel::type(k, "int (char *, char *)", k.i32, {chars(k), chars(k)},
                           [one](Kit& kk, Function* f)
                           {
                               kk.req(f, atom(kk, f, AtomKind::ReadsRange, 0, 0));
                               kk.ens(f, atom(kk, f, AtomKind::ReadsRange, 0, 0));
                               if (one)
                               {
                                   return;
                               }
                               kk.req(f, atom(kk, f, AtomKind::ReadsRange, 1, 1));
                               kk.ens(f, atom(kk, f, AtomKind::ReadsRange, 1, 1));
                               kk.ens(f, kk.lor(kk.eq_c(kk.R(f), kk.i32, "0"), kk.eq(len(kk, f, 0), len(kk, f, 1))));
                           });
    }

    // `int same(char *x, char *y)`: both strings, `r == (strlen(x) == strlen(y))`; `vac`: 1 `check(false)` first, 2 `check(false)` after the calls of `mylen`
    static Function* same(Kit& k, Function* ml, int vac = 0, SrcLoc* at = nullptr)
    {
        Function* f {k.fn("same", k.i32, {{"x", chars(k)}, {"y", chars(k)}})};
        k.req(f, atom(k, f, AtomKind::ReadsRange, 0, 0));
        k.req(f, atom(k, f, AtomKind::ReadsRange, 1, 1));
        k.ens(f, atom(k, f, AtomKind::ReadsRange, 0, 0));
        k.ens(f, atom(k, f, AtomKind::ReadsRange, 1, 1));
        k.ens(f, k.eq(k.R(f), k.bi(k.i32, k.eq(len(k, f, 0), len(k, f, 1)))));
        const Var* m {k.local(f, "m", k.u64)};
        const Var* n {k.local(f, "n", k.u64)};
        const Expr* cm {k.b.call(ml, {k.pn(f->param_var(0))}, k.at(), {own(k, f, 0, 0)})};
        const Expr* cn {k.b.call(ml, {k.pn(f->param_var(1))}, k.at(), {own(k, f, 0, 1)})};
        std::vector<const Stmt*> body;
        if (vac == 1)
        {
            body.push_back(k.chk(k.no()));
            *at = body.back()->loc;
        }
        body.push_back(k.decl(m, cm));
        body.push_back(k.decl(n, cn));
        if (vac == 2)
        {
            body.push_back(k.chk(k.no()));
            *at = body.back()->loc;
        }
        body.push_back(k.ret(k.bi(k.i32, k.eq(k.v(m), k.v(n)))));
        f->body = k.blk(body);
        k.done(f);
        return f;
    }

    // `int <name>(char *x, char *y) ensures(r == <value>) { return <value>; }`: it needs no string
    static Function* constant(Kit& k, const std::string& name, const char* value, bool vac = false,
                              SrcLoc* at = nullptr)
    {
        Function* f {k.fn(name, k.i32, {{"x", chars(k)}, {"y", chars(k)}})};
        k.ens(f, k.eq_c(k.R(f), k.i32, value));
        std::vector<const Stmt*> body;
        if (vac)
        {
            body.push_back(k.chk(k.no()));
            *at = body.back()->loc;
        }
        body.push_back(k.ret(k.num(k.i32, value)));
        f->body = k.blk(body);
        k.done(f);
        return f;
    }

    // `int use(int (*fp)(char *, char *), char *x, char *y)` over two strings, `return fp(x + off, y);`.
    // `mode`: 0 `ensures(r == 0 || strlen(x) - off == strlen(y))`, 1 `ensures(strlen(x) == strlen(y))` (false), 2 `check(false)` first, 3 `check(false)` after the call
    static void use(Kit& k, FnType* t, int mode = 0, const char* off = nullptr, SrcLoc* at = nullptr)
    {
        Function* f {k.fn("use", k.i32, {{"fp", FnSel::ptr(t)}, {"x", chars(k)}, {"y", chars(k)}})};
        k.req(f, FnSel::nonnull(k, t, k.F(f, 0)));
        k.req(f, atom(k, f, AtomKind::ReadsRange, 1, 0));
        k.req(f, atom(k, f, AtomKind::ReadsRange, 2, 1));
        if (off != nullptr)
        {
            k.req(f, k.le(U(k, "1"), len(k, f, 1)));
        }
        k.ens(f, atom(k, f, AtomKind::ReadsRange, 1, 0));
        k.ens(f, atom(k, f, AtomKind::ReadsRange, 2, 1));
        const Expr* lx {off == nullptr ? len(k, f, 1) : k.sub(len(k, f, 1), U(k, "1"))};
        if (mode == 1)
        {
            k.ens(f, k.eq(len(k, f, 1), len(k, f, 2)));
        }
        else if (off == nullptr || off[0] == '1')
        {
            // with `x + 2` under `1 <= strlen(x)` no length is claimed: `strlen(x) - 2` would be a row of its own
            k.ens(f, k.lor(k.eq_c(k.R(f), k.i32, "0"), k.eq(lx, len(k, f, 2))));
        }
        const Expr* a0 {off == nullptr ? k.pn(f->param_var(1))
                                       : k.b.elem_addr(k.pn(f->param_var(1)), U(k, off), k.at(), ElemForm::Add)};
        const SrcLoc s {k.at()};
        const Var* r {k.local(f, "r", k.i32)};
        const Expr* c {k.b.call(t->call, {a0, k.pn(f->param_var(2)), k.b.text(k.pv(f, 0), "fp")}, s,
                                {own(k, f, 0, 1), own(k, f, 1, 2)})};
        std::vector<const Stmt*> body;
        if (mode == 2)
        {
            body.push_back(k.chk(k.no()));
            *at = body.back()->loc;
        }
        body.push_back(k.decl(r, c));
        if (mode == 3)
        {
            body.push_back(k.chk(k.no()));
            *at = body.back()->loc;
        }
        body.push_back(k.ret(k.v(r)));
        if (mode == 1)
        {
            *at = body.back()->loc;
        }
        f->body = k.blk(body);
        k.done(f);
        if (at != nullptr && mode == 0)
        {
            *at = c->loc;
        }
    }

    // The whole comparison program: `same` and `never`, their conversions, `use`, the dispatcher.  `vac` 1 and 2: in `same` (first, after its calls), 3: first in `never`, 4 and 5: in `use`
    static void compare(Kit& k, int vac, SrcLoc* at)
    {
        FnType* t {compare_type(k)};
        Function* ml {mylen(k)};
        Function* s {same(k, ml, vac == 1 || vac == 2 ? vac : 0, at)};
        Function* n {constant(k, "never", "0", vac == 3, at)};
        std::vector<SrcLoc> sites;
        sel_register(k, t, {s, n}, sites);
        use(k, t, vac == 4 ? 2 : vac == 5 ? 3 : 0, nullptr, vac == 4 || vac == 5 ? at : nullptr);
        body(k, t);
    }

    // K `void (char *)`: `requires(owns_string(a0))`, `ensures(owns_string(a0))`
    static FnType* owned_type(Kit& k)
    {
        return FnSel::type(k, "void (char *)", k.vd, {chars(k)},
                           [](Kit& kk, Function* f)
                           {
                               kk.req(f, atom(kk, f, AtomKind::OwnsRange, 0, 0));
                               kk.ens(f, atom(kk, f, AtomKind::OwnsRange, 0, 0));
                           });
    }

    // `void keep(char *s)` over the owned string: `write`: `if (s[0] != 0) s[0] = 'x';` (the string is written through and keeps its length)
    static Function* keeper(Kit& k, const std::string& name, bool write, bool vac = false, SrcLoc* at = nullptr)
    {
        Function* f {k.fn(name, k.vd, {{"s", chars(k)}})};
        k.req(f, atom(k, f, AtomKind::OwnsRange, 0, 0));
        k.ens(f, atom(k, f, AtomKind::OwnsRange, 0, 0));
        std::vector<const Stmt*> body;
        if (vac)
        {
            body.push_back(k.chk(k.no()));
            *at = body.back()->loc;
        }
        if (write)
        {
            const auto cell = [&]()
            {
                return k.b.elem_addr(k.pn(f->param_var(0)), U(k, "0"), k.at());
            };
            body.push_back(
                k.iff(k.ne(k.deref(cell()), k.num(k.i8, "0")), k.blk({k.store(cell(), k.num(k.i8, "120"))})));
        }
        f->body = k.blk(body);
        k.done(f);
        return f;
    }

    // `void ignore(char *s) {}`: it needs no string
    static Function* ignorer(Kit& k, bool vac = false, SrcLoc* at = nullptr)
    {
        Function* f {k.fn("ignore", k.vd, {{"s", chars(k)}})};
        std::vector<const Stmt*> body;
        if (vac)
        {
            body.push_back(k.chk(k.no()));
            *at = body.back()->loc;
        }
        f->body = k.blk(body);
        k.done(f);
        return f;
    }

    // `void wipe(char *s) requires(owns_range(s, 1)) ensures(owns_range(s, 1) && s[0] == 0) { s[0] = 0; }`: no string atom, and it cuts the string short
    static Function* wiper(Kit& k)
    {
        Function* f {k.fn("wipe", k.vd, {{"s", chars(k)}})};
        k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), U(k, "1"), 0, k.at()));
        k.ens(f, k.land(k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), U(k, "1"), 0, k.at()),
                        k.eq(k.deref(k.b.elem_addr(fx(k, f, 0), U(k, "0"), k.at())), k.num(k.i8, "0"))));
        f->body = k.blk({k.store(k.b.elem_addr(k.pn(f->param_var(0)), U(k, "0"), k.at()), k.num(k.i8, "0"))});
        k.done(f);
        return f;
    }

    // `void over(void (*fp)(char *), char *t) requires(fp != 0 && owns_string(t)) ensures(owns_string(t)) { fp(t); check(t[strlen(t)] == 0); }`; `mode` 1 `check(false)` first, 2 after
    static void over(Kit& k, FnType* t, int mode = 0, SrcLoc* at = nullptr)
    {
        Function* f {k.fn("over", k.vd, {{"fp", FnSel::ptr(t)}, {"t", chars(k)}})};
        k.req(f, FnSel::nonnull(k, t, k.F(f, 0)));
        k.req(f, atom(k, f, AtomKind::OwnsRange, 1, 0));
        k.ens(f, atom(k, f, AtomKind::OwnsRange, 1, 0));
        const Expr* c {
            k.b.call(t->call, {k.pn(f->param_var(1)), k.b.text(k.pv(f, 0), "fp")}, k.at(), {own(k, f, 0, 1)})};
        const Expr* end {k.deref(k.b.elem_addr(k.pn(f->param_var(1)), len(k, f, 1), k.at()))};
        std::vector<const Stmt*> body;
        if (mode == 1)
        {
            body.push_back(k.chk(k.no()));
            *at = body.back()->loc;
        }
        body.push_back(k.es(c));
        if (mode == 2)
        {
            body.push_back(k.chk(k.no()));
            *at = body.back()->loc;
        }
        body.push_back(k.chk(k.eq(end, k.num(k.i8, "0"))));
        f->body = k.blk(body);
        k.done(f);
    }

    // `vac` 1 `keep`, 2 `scrub`, 3 `ignore`, 4 and 5 `over`
    static void owned(Kit& k, int vac, SrcLoc* at)
    {
        FnType* t {owned_type(k)};
        Function* a {keeper(k, "keep", false, vac == 1, at)};
        Function* b {keeper(k, "scrub", true, vac == 2, at)};
        Function* c {ignorer(k, vac == 3, at)};
        std::vector<SrcLoc> sites;
        sel_register(k, t, {a, b, c}, sites);
        over(k, t, vac == 4 ? 1 : vac == 5 ? 2 : 0, at);
        body(k, t);
    }

    // `int lits(int (*fp)(char *, char *)) requires(fp != 0) { int r = fp("ab", <second>); check(r == 0); return r; }`
    static void literals(Kit& k, FnType* t, std::vector<int> second, SrcLoc* at, int vac = 0)
    {
        Function* f {k.fn("lits", k.i32, {{"fp", FnSel::ptr(t)}})};
        k.req(f, FnSel::nonnull(k, t, k.F(f, 0)));
        const Literal* one {k.prog.add_literal({97, 98, 0}, k.i8, k.at())};
        const Literal* two {k.prog.add_literal(std::move(second), k.i8, k.at())};
        const Expr* a {k.b.literal_addr(one, k.at())};
        const Expr* b {k.b.literal_addr(two, k.at())};
        const Var* r {k.local(f, "r", k.i32)};
        const Expr* c {k.b.call(t->call, {a, b, k.b.text(k.pv(f, 0), "fp")}, k.at(),
                                {StrArg {0, StrRoot::LiteralConst, a}, StrArg {1, StrRoot::LiteralConst, b}})};
        const Stmt* check {k.chk(k.eq_c(k.v(r), k.i32, "0"))};
        std::vector<const Stmt*> body {k.decl(r, c), check, k.ret(k.v(r))};
        *at = check->loc;
        if (vac != 0)
        {
            const Stmt* no {k.chk(k.no())};
            body = {k.decl(r, c), k.ret(k.v(r))};
            body.insert(body.begin() + (vac == 1 ? 0 : 1), no);
            *at = no->loc;
        }
        f->body = k.blk(body);
        k.done(f);
    }

    // `int bufs(int (*fp)(char *, char *)) requires(fp != 0) { char a[3]; a = {1, 2, <end>}; char b[2] = {1, 0}; int r = fp(a, b); return r; }`
    static void buffers(Kit& k, FnType* t, const char* end, SrcLoc* at, int vac = 0)
    {
        Function* f {k.fn("bufs", k.i32, {{"fp", FnSel::ptr(t)}})};
        k.req(f, FnSel::nonnull(k, t, k.F(f, 0)));
        Var* a {f->new_local("a", k.prog.array_of(k.i8, 3U), k.at())};
        f->mark_address_taken(a);
        Var* b {f->new_local("b", k.prog.array_of(k.i8, 2U), k.at())};
        f->mark_address_taken(b);
        const auto cell = [&](const Var* x, const char* i)
        {
            return k.b.elem_addr(k.addr(x), U(k, i), k.at());
        };
        const auto put = [&](const Var* x, const char* i, const char* v)
        {
            return k.store(cell(x, i), k.num(k.i8, v));
        };
        const Var* r {k.local(f, "r", k.i32)};
        std::vector<const Stmt*> body {k.decl(a, nullptr), put(a, "0", "1"), put(a, "1", "2"), put(a, "2", end),
                                       k.decl(b, nullptr), put(b, "0", "1"), put(b, "1", "0")};
        const Expr* c {k.b.call(t->call, {cell(a, "0"), cell(b, "0"), k.b.text(k.pv(f, 0), "fp")}, k.at(),
                                {StrArg {0, StrRoot::Array, k.addr(a)}, StrArg {1, StrRoot::Array, k.addr(b)}})};
        *at = c->loc;
        const Stmt* no {vac != 0 ? k.chk(k.no()) : nullptr};
        if (vac != 0)
        {
            *at = no->loc;
        }
        if (vac == 1)
        {
            body.insert(body.begin(), no);
        }
        body.push_back(k.decl(r, c));
        if (vac == 2)
        {
            body.push_back(no);
        }
        body.push_back(k.ret(k.v(r)));
        f->body = k.blkc(std::move(body));
        k.done(f);
    }
};

void define_fnptr_str_cases()
{
    lc("fnptr_str_compare",
       "a type over two strings: an implementer that needs both and one that needs none; a caller passes its own two strings and learns `r == 0 || strlen(x) == strlen(y)`",
       [](Kit& k)
       {
           SrcLoc at;
           StrKit::compare(k, 0, &at);
           k.text_checks.push_back(
               [](const std::string& vpr)
               {
                   return vpr.find("sl_a0__0: Int, sl_a1__1: Int") == std::string::npos
                              ? std::string("the methods of the type lack the ghost lengths after their formals")
                              : std::string();
               });
       });
    const char* where[] {"",
                         "first in `same`",
                         "after the calls in `same`",
                         "first in `never`",
                         "first in `use`",
                         "after the call through the pointer"};
    for (int v {1}; v <= 5; ++v)
    {
        lc("fnptr_str_compare_vacuity" + std::to_string(v),
           std::string("the same with check(false) ") + where[v] + ": it fails",
           [v](Kit& k)
           {
               SrcLoc at;
               StrKit::compare(k, v, &at);
               k.fail("check", at);
           });
    }
    lc("fnptr_str_compare_wrong_claim",
       "a caller that claims the two lengths are equal without the result: its own postcondition fails",
       [](Kit& k)
       {
           FnType* t {StrKit::compare_type(k)};
           Function* n {StrKit::constant(k, "never", "0")};
           std::vector<SrcLoc> sites;
           sel_register(k, t, {n}, sites);
           SrcLoc at;
           StrKit::use(k, t, 1, nullptr, &at);
           StrKit::body(k, t);
           k.fail("postcondition", at);
       });
    lc("fnptr_str_compare_broken",
       "an implementer that says 1 for every pair: the dispatcher's postcondition row of its branch",
       [](Kit& k)
       {
           FnType* t {StrKit::compare_type(k)};
           Function* bad {StrKit::constant(k, "always", "1")};
           std::vector<SrcLoc> sites;
           sel_register(k, t, {bad}, sites);
           StrKit::use(k, t);
           StrKit::body(k, t);
           k.fail("function-type", sites[0U], 1U, "", "[postcondition]");
       });
    lc("fnptr_str_compare_no_implementer",
       "no implementer in the unit: the dispatcher passes all of the type's strings to the trusted method",
       [](Kit& k)
       {
           FnType* t {StrKit::compare_type(k)};
           StrKit::use(k, t);
           StrKit::body(k, t);
       });
    lc("fnptr_str_compare_no_implementer_vacuity", "the same with check(false) after the call: it fails",
       [](Kit& k)
       {
           FnType* t {StrKit::compare_type(k)};
           SrcLoc at;
           StrKit::use(k, t, 3, nullptr, &at);
           StrKit::body(k, t);
           k.fail("check", at);
       });
    lc("fnptr_str_offset", "a caller passes `x + 1` of its string under `1 <= strlen(x)`",
       [](Kit& k)
       {
           FnType* t {StrKit::compare_type(k)};
           StrKit::use(k, t, 0, "1");
           StrKit::body(k, t);
       });
    lc("fnptr_str_offset_past_end", "the same with `x + 2`: the argument may lie past the terminator",
       [](Kit& k)
       {
           FnType* t {StrKit::compare_type(k)};
           SrcLoc at;
           StrKit::use(k, t, 0, "2", &at);
           StrKit::body(k, t);
           // one row for each of the two strings; only the first, `x + 2`, fails
           k.fail_only("out-of-bounds", at, 2U, 0U);
       });
    lc("fnptr_str_literals",
       "two literals of different lengths: the type's ensures gives `r == 0`, so the ghost lengths are the literals' own",
       [](Kit& k)
       {
           FnType* t {StrKit::compare_type(k)};
           SrcLoc at;
           StrKit::literals(k, t, {97, 98, 99, 0}, &at);
           StrKit::body(k, t);
       });
    lc("fnptr_str_literals_equal", "two literals of one length: `r == 0` is not provable",
       [](Kit& k)
       {
           FnType* t {StrKit::compare_type(k)};
           SrcLoc at;
           StrKit::literals(k, t, {99, 100, 0}, &at);
           StrKit::body(k, t);
           k.fail("check", at);
       });
    lc("fnptr_str_buffers", "two local arrays with a terminator passed as strings",
       [](Kit& k)
       {
           FnType* t {StrKit::compare_type(k)};
           SrcLoc at;
           StrKit::buffers(k, t, "0", &at);
           StrKit::body(k, t);
       });
    lc("fnptr_str_buffer_no_zero", "a buffer without a terminator: the call through the pointer fails",
       [](Kit& k)
       {
           FnType* t {StrKit::compare_type(k)};
           SrcLoc at;
           StrKit::buffers(k, t, "3", &at);
           StrKit::body(k, t);
           // one row for each of the two buffers; only the first fails
           k.fail_only("out-of-bounds", at, 2U, 0U);
       });
    for (int v {1}; v <= 2; ++v)
    {
        const std::string where_at {v == 1 ? "first" : "after the call through the pointer"};
        lc("fnptr_str_literals_vacuity" + std::to_string(v),
           "the literals' caller with check(false) " + where_at + ": it fails",
           [v](Kit& k)
           {
               FnType* t {StrKit::compare_type(k)};
               SrcLoc at;
               StrKit::literals(k, t, {97, 98, 99, 0}, &at, v);
               StrKit::body(k, t);
               k.fail("check", at);
           });
        lc("fnptr_str_buffers_vacuity" + std::to_string(v),
           "the buffers' caller with check(false) " + where_at + ": it fails",
           [v](Kit& k)
           {
               FnType* t {StrKit::compare_type(k)};
               SrcLoc at;
               StrKit::buffers(k, t, "0", &at, v);
               StrKit::body(k, t);
               k.fail("check", at);
           });
    }
    lc("fnptr_str_owned",
       "a type over an owned string: one implementer keeps it, one writes through it and one needs no string; the caller reads the terminator after the call",
       [](Kit& k)
       {
           SrcLoc at;
           StrKit::owned(k, 0, &at);
       });
    const char* where_owned[] {"",
                               "first in `keep`",
                               "first in `scrub`",
                               "first in `ignore`",
                               "first in `over`",
                               "after the call through the pointer"};
    for (int v {1}; v <= 5; ++v)
    {
        lc("fnptr_str_owned_vacuity" + std::to_string(v),
           std::string("the same with check(false) ") + where_owned[v] + ": it fails",
           [v](Kit& k)
           {
               SrcLoc at;
               StrKit::owned(k, v, &at);
               k.fail("check", at);
           });
    }
    lc("fnptr_str_owned_cut",
       "an implementer without a string atom that writes a 0 at the start and says so: the type's ensures (no 0 below the terminator) fails in its branch",
       [](Kit& k)
       {
           FnType* t {StrKit::owned_type(k)};
           Function* w {StrKit::wiper(k)};
           std::vector<SrcLoc> sites;
           sel_register(k, t, {w}, sites);
           StrKit::over(k, t);
           StrKit::body(k, t);
           k.fail_only("function-type", sites[0U], 2U, 1U, "[postcondition]");
       });

    // ---- the checks of `check_program` ----
    // the comparison program with one thing wrong in the dispatcher's strings
    const auto tampered = [](const std::string& name, const std::string& why, const StrKit::Tamper& tamper)
    {
        rc(name, why,
           [tamper](Kit& k)
           {
               FnType* t {StrKit::compare_type(k)};
               Function* ml {StrKit::mylen(k)};
               Function* s {StrKit::same(k, ml)};
               std::vector<SrcLoc> sites;
               sel_register(k, t, {s}, sites);
               StrKit::body(k, t, tamper);
           });
    };
    tampered("fnptr_strrej_branch_wrong_string", "passes another string than its own of the same parameter",
             [](Kit& k, Function* f, std::vector<StrArg>& a, bool ext, size_t)
             {
                 if (!ext)
                 {
                     a[0U].root = k.b.formal(*f, 1, a[0U].root->loc);
                 }
             });
    tampered("fnptr_strrej_branch_strings_swapped", "passes another string than its own of the same parameter",
             [](Kit& k, Function* f, std::vector<StrArg>& a, bool ext, size_t)
             {
                 if (!ext)
                 {
                     a[0U].root = k.b.formal(*f, 1, a[0U].root->loc);
                     a[1U].root = k.b.formal(*f, 0, a[1U].root->loc);
                 }
             });
    tampered("fnptr_strrej_branch_other_shape", "passes another string than its own of the same parameter",
             [](Kit&, Function*, std::vector<StrArg>& a, bool ext, size_t)
             {
                 if (!ext)
                 {
                     a[1U].kind = StrRoot::RangeParam;
                 }
             });
    tampered("fnptr_strrej_branch_string_dropped", "does not pass one string for each string parameter",
             [](Kit&, Function*, std::vector<StrArg>& a, bool ext, size_t)
             {
                 if (!ext)
                 {
                     a.pop_back();
                 }
             });
    tampered("fnptr_strrej_tail_wrong_string", "the trusted call of the dispatcher",
             [](Kit& k, Function* f, std::vector<StrArg>& a, bool ext, size_t)
             {
                 if (ext)
                 {
                     a[1U].root = k.b.formal(*f, 0, a[1U].root->loc);
                 }
             });
    tampered("fnptr_strrej_tail_string_dropped", "the trusted call of the dispatcher",
             [](Kit&, Function*, std::vector<StrArg>& a, bool ext, size_t)
             {
                 if (ext)
                 {
                     a.erase(a.begin());
                 }
             });
    rc("fnptr_strrej_implementer_needs_more", "which needs a string on a parameter on which the type gives none",
       [](Kit& k)
       {
           FnType* t {StrKit::compare_type(k, true)};
           Function* ml {StrKit::mylen(k)};
           Function* s {StrKit::same(k, ml)};
           std::vector<SrcLoc> sites;
           sel_register(k, t, {s}, sites);
           StrKit::body(k, t);
       });
    rc("fnptr_strrej_implementer_other_kind", "or another kind of string",
       [](Kit& k)
       {
           FnType* t {StrKit::compare_type(k, true)};
           Function* f {k.fn("takes", k.i32, {{"x", StrKit::chars(k)}, {"y", StrKit::chars(k)}})};
           k.req(f, StrKit::atom(k, f, AtomKind::OwnsRange, 0, 0));
           k.ens(f, StrKit::atom(k, f, AtomKind::OwnsRange, 0, 0));
           f->body = k.blk({k.ret(k.num(k.i32, "0"))});
           k.done(f);
           std::vector<SrcLoc> sites;
           sel_register(k, t, {f}, sites);
           StrKit::body(k, t);
       });
    rc("fnptr_strrej_plain_type_implementer", "which needs a string on a parameter on which the type gives none",
       [](Kit& k)
       {
           FnType* t {FnSel::type(k, "int (char *, char *)", k.i32, {StrKit::chars(k), StrKit::chars(k)})};
           Function* ml {StrKit::mylen(k)};
           Function* s {StrKit::same(k, ml)};
           std::vector<SrcLoc> sites;
           sel_register(k, t, {s}, sites);
           StrKit::body(k, t);
       });
    rc("fnptr_strrej_ext_other_kind", "is not the dispatcher's, clause for clause",
       [](Kit& k)
       {
           FnType* t {FnSel::type(k, "void (char *)", k.vd, {StrKit::chars(k)},
                                  [](Kit& kk, Function* f)
                                  {
                                      const AtomKind kind {f->fn_ext != nullptr ? AtomKind::ReadsRange
                                                                                : AtomKind::OwnsRange};
                                      kk.req(f, StrKit::atom(kk, f, kind, 0, 0));
                                      kk.ens(f, StrKit::atom(kk, f, kind, 0, 0));
                                  })};
           StrKit::body(k, t);
       });
}

} // namespace
