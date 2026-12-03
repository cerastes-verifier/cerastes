// (included by selftest.cpp) M4.5e2 session 2 (record 0065 item 11, Part X, question 343, the owner's answer 448): the explicit `permission` row for a structure pointer a call
// passes and a `return` returns.  The cases are named `e2x_*`.  Sub-step X1 (the uniform form: every call and every return of a structure pointer).
namespace {

void define_e2x_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    // struct P { int x; int y; }
    auto mk_p = [](Kit& k)
    {
        return k.strukt("P", {{"x", k.i32}, {"y", k.i32}});
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto RO = [=](Kit& k, Function* f)
    {
        return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at());
    };
    auto OW = [=](Kit& k, Function* f)
    {
        return k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at());
    };
    // void g(struct P *q) { }   no contract: no atom on q
    auto callee = [=](Kit& k, StructType* P) -> Function*
    {
        Function* g {k.fn("g", k.vd, {{"q", k.ptr(k.st(P))}})};
        g->body = k.blkc({});
        k.done(g);
        return g;
    };
    const char* const outside {", which may point outside the structures this function holds"};
    const char* const passes {"passes `&p[n]`, which may point outside the structures this function holds"};
    const char* const returns {"returns `&p[n]`, which may point outside the structures this function holds"};
    // void f(struct P *p, int n) requires(owns_range(p, n) && n >= 1) ensures(owns_range(p, n)) { g(<arg>); }
    const auto pass = [=](Kit& k, int which) -> const Expr*
    {
        StructType* P {mk_p(k)};
        Function* g {callee(k, P)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}, {"c", k.i32}})};
        k.req(f, k.land(RO(k, f), k.ge(fx(k, f, 1), N(k, "1"))));
        k.ens(f, RO(k, f));
        const Var* p {f->param_var(0)};
        const Var* n {f->param_var(1)};
        const Var* c {f->param_var(2)};
        const Expr* past {k.b.elem_addr(k.pn(p), k.pn(n), k.at())};
        const Expr* arg {nullptr};
        switch (which)
        {
            case 0: // &p[n]: one past the range, which no atom of f's states
                arg = past;
                break;
            case 1: // &p[0]
                arg = k.b.elem_addr(k.pn(p), N(k, "0"), k.at());
                break;
            case 2: // c ? &p[n] : p
                arg = k.cond(k.ne(k.pn(c), N(k, "0")), past, k.pn(p));
                break;
            case 3: // c ? p : NULL
                arg = k.cond(k.ne(k.pn(c), N(k, "0")), k.pn(p), k.nul(k.ptr(k.st(P))));
                break;
            default:
                break;
        }
        const Expr* cl {k.call(g, {arg})};
        f->body = k.blkc({k.es(cl)});
        k.done(f);
        return cl;
    };
    lc("e2x_pass_past_range_fail",
       "g(&p[n]) under owns_range(p, n), g with no atom on its parameter: the permission row at the call, in place of Silicon's own check (no internal error)",
       [=](Kit& k)
       {
           k.fail("permission", pass(k, 0)->loc, 1U, "", passes);
       });
    lc("e2x_pass_first_element_ok", "g(&p[0]) under owns_range(p, n) && n >= 1: the row holds",
       [=](Kit& k)
       {
           pass(k, 1);
       });
    lc("e2x_pass_cond_past_range_fail",
       "g(c ? &p[n] : p): the row is over the value of the conditional, one permission error",
       [=](Kit& k)
       {
           k.fail("permission", pass(k, 2)->loc, 1U, "", outside);
       });
    lc("e2x_pass_cond_null_ok", "g(c ? p : NULL): a null argument is well-formed, the row holds",
       [=](Kit& k)
       {
           pass(k, 3);
       });
    // void f(void) { g(NULL); }
    lc("e2x_pass_null_ok", "g(NULL), g with no atom on its parameter: NULL is well-formed, as before",
       [=](Kit& k)
       {
           StructType* P {mk_p(k)};
           Function* g {callee(k, P)};
           Function* f {k.fn("f", k.vd)};
           f->body = k.blkc({k.es(k.call(g, {k.nul(k.ptr(k.st(P)))}))});
           k.done(f);
       });
    // void f(struct P *p) requires(owns(*p)) ensures(owns(*p)) { g(p); }
    lc("e2x_pass_parameter_ok",
       "g(p) of a parameter that owns *p, g with no atom on its parameter: the shape the function's own requires states, as before",
       [=](Kit& k)
       {
           StructType* P {mk_p(k)};
           Function* g {callee(k, P)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}})};
           k.req(f, OW(k, f));
           k.ens(f, OW(k, f));
           f->body = k.blkc({k.es(k.call(g, {k.pn(f->param_var(0))}))});
           k.done(f);
       });
    // A structure with a matrix member: struct_lens holds a quantifier, so the row is over a local the argument is assigned to (an expression with `+ 0` is no trigger)
    // struct W { int n; int m[2][2]; };  void g(struct W *q) { }
    // void f(void) { struct W v[2] = {0}; g(&v[0]); g(&v[1]); }
    lc("e2x_pass_matrix_member_ok",
       "g(&v[0]) and g(&v[1]) over struct W v[2], W holding a matrix member (a quantified shape): the argument is bound to a local, the rows hold",
       [=](Kit& k)
       {
           StructType* W {k.strukt("W", {{"n", k.i32}, {"m", e1e2f_wmatrix(k, k.i32)}})};
           Function* g {k.fn("g", k.vd, {{"q", k.ptr(k.st(W))}})};
           g->body = k.blkc({});
           k.done(g);
           Function* f {k.fn("f", k.vd)};
           Var* v {f->new_local("v", k.prog.array_of(k.st(W), 2U), k.at())};
           f->mark_address_taken(v);
           v->zero_filled = true;
           f->body = k.blkc({k.decl(v, nullptr), k.es(k.call(g, {k.b.elem_addr(k.addr(v), N(k, "0"), k.at())})),
                             k.es(k.call(g, {k.b.elem_addr(k.addr(v), N(k, "1"), k.at())}))});
           k.done(f);
       });
    // void f(struct W *p) { g(&p[1]); }   no twin that fails at the row can be written for a quantified shape: the element of a pointer to such a structure is refused
    // by check_program (record 0064 items 2 and 13), so the row's failing path is not reachable today; the refusal is pinned
    rc("e2x_pass_matrix_member_element_refused",
       "the element of a pointer to a structure with an array member that is not an array of scalars",
       [=](Kit& k)
       {
           StructType* W {k.strukt("W", {{"n", k.i32}, {"m", e1e2f_wmatrix(k, k.i32)}})};
           Function* g {k.fn("g", k.vd, {{"q", k.ptr(k.st(W))}})};
           g->body = k.blkc({});
           k.done(g);
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(W))}})};
           const Expr* cl {k.call(g, {k.b.elem_addr(k.pn(f->param_var(0)), N(k, "1"), k.at())})};
           f->body = k.blkc({k.es(cl)});
           k.done(f);
       });
    // struct P *h(struct P *p, int n, int c) requires(owns_range(p, n) && n >= 1) ensures(owns_range(p, n)) { return <value>; }
    const auto give = [=](Kit& k, int which) -> const Stmt*
    {
        StructType* P {mk_p(k)};
        Function* f {k.fn("h", k.ptr(k.st(P)), {{"p", k.ptr(k.st(P))}, {"n", k.i32}, {"c", k.i32}})};
        k.req(f, k.land(RO(k, f), k.ge(fx(k, f, 1), N(k, "1"))));
        k.ens(f, RO(k, f));
        const Var* p {f->param_var(0)};
        const Var* n {f->param_var(1)};
        const Var* c {f->param_var(2)};
        const Expr* past {k.b.elem_addr(k.pn(p), k.pn(n), k.at())};
        const Expr* val {nullptr};
        switch (which)
        {
            case 0:
                val = past;
                break;
            case 1:
                val = k.b.elem_addr(k.pn(p), N(k, "0"), k.at());
                break;
            case 2:
                val = k.cond(k.ne(k.pn(c), N(k, "0")), past, k.pn(p));
                break;
            case 3:
                val = k.cond(k.ne(k.pn(c), N(k, "0")), k.pn(p), k.nul(k.ptr(k.st(P))));
                break;
            default:
                val = k.nul(k.ptr(k.st(P)));
                break;
        }
        const Stmt* r {k.ret(val)};
        f->body = k.blkc({r});
        k.done(f);
        return r;
    };
    lc("e2x_return_past_range_fail",
       "return &p[n] under owns_range(p, n): the permission row at the return, in place of the internal check of the postcondition",
       [=](Kit& k)
       {
           k.fail("permission", give(k, 0)->loc, 1U, "", returns);
       });
    lc("e2x_return_first_element_ok", "return &p[0] under owns_range(p, n) && n >= 1: the row holds",
       [=](Kit& k)
       {
           give(k, 1);
       });
    lc("e2x_return_cond_past_range_fail",
       "return c ? &p[n] : p: the row is over the returned value, one permission error",
       [=](Kit& k)
       {
           k.fail("permission", give(k, 2)->loc, 1U, "", outside);
       });
    lc("e2x_return_cond_null_ok", "return c ? p : NULL: a result that may be NULL is well-formed, the row holds",
       [=](Kit& k)
       {
           give(k, 3);
       });
    lc("e2x_return_null_ok", "return NULL from a function returning a structure pointer: as before",
       [=](Kit& k)
       {
           give(k, 4);
       });
    // struct P *h(struct P *p) requires(owns(*p)) ensures(owns(*p)) { return p; }
    lc("e2x_return_parameter_ok", "return p of a parameter that owns *p: the row holds",
       [=](Kit& k)
       {
           StructType* P {mk_p(k)};
           Function* f {k.fn("h", k.ptr(k.st(P)), {{"p", k.ptr(k.st(P))}})};
           k.req(f, OW(k, f));
           k.ens(f, OW(k, f));
           f->body = k.blkc({k.ret(k.pn(f->param_var(0)))});
           k.done(f);
       });
}

} // namespace
