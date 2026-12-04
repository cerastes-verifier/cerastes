// (included by selftest.cpp) M4.5e2 session 4 (record 0065 item 11, "Flips X2", the owner's answer to question 499): the explicit `permission` row for each structure-pointer LEAF of a structure a
// call passes by value and a `return` returns by value, at any depth (an array member's elements are leaves of their own).  The cases are named `e2x2_*`.  A structure written in place (an
// `Aggregate`) has its row spelled "a pointer"; the expectations name that message.
namespace {

void define_e2x2_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto RO = [=](Kit& k, Function* f)
    {
        return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at());
    };
    const char* const passes {"passes a pointer, which may point outside the structures this function holds"};
    const char* const returns {"returns a pointer, which may point outside the structures this function holds"};
    // The structure under test: shape 0 `struct H { struct P *q; int k; }` (leaves q, k), 1 `struct O { int a; struct H in; }` (leaves a, in.q, in.k), 2 `struct A { struct P *a[2]; }`
    // (leaves a[0], a[1]).
    auto make = [=](Kit& k, StructType* P, int shape) -> StructType*
    {
        const Type pp {k.ptr(k.st(P))};
        if (shape == 0)
        {
            return k.strukt("H", {{"q", pp}, {"k", k.i32}});
        }
        if (shape == 1)
        {
            StructType* H {k.strukt("H", {{"q", pp}, {"k", k.i32}})};
            return k.strukt("O", {{"a", k.i32}, {"in", k.st(H)}});
        }
        return k.strukt("A", {{"a", k.prog.array_of(pp, 2U)}});
    };
    // the value `(struct T){...}`: `first` is its first pointer leaf, `second` the second (shape 2 only); the other leaves are 1 and 0
    auto value = [=](Kit& k, StructType* T, int shape, const Expr* first, const Expr* second) -> const Expr*
    {
        if (shape == 0)
        {
            return k.b.aggregate(k.st(T), {first, N(k, "0")}, k.at());
        }
        if (shape == 1)
        {
            return k.b.aggregate(k.st(T), {N(k, "1"), first, N(k, "0")}, k.at());
        }
        return k.b.aggregate(k.st(T), {first, second}, k.at());
    };
    // the pointers a case chooses: 0 &p[n] (past the range), 1 &p[0], 2 p, 3 NULL
    auto pick = [=](Kit& k, StructType* P, const Var* p, const Var* n, int which) -> const Expr*
    {
        switch (which)
        {
            case 0:
                return k.b.elem_addr(k.pn(p), k.pn(n), k.at());
            case 1:
                return k.b.elem_addr(k.pn(p), N(k, "0"), k.at());
            case 2:
                return k.pn(p);
            default:
                return k.nul(k.ptr(k.st(P)));
        }
    };
    // void g(struct T h) { }   (the parameter is a by-value structure: its copy is a cell)
    // void f(struct P *p, int n) requires(owns_range(p, n) && n >= 1) ensures(owns_range(p, n)) { g(<value of the pointers `a` and `b`>); }
    const auto pass = [=](Kit& k, int shape, int a, int b) -> const Expr*
    {
        StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
        StructType* T {make(k, P, shape)};
        Function* g {k.fn("g", k.vd, {{"h", k.st(T)}})};
        g->mark_address_taken(g->param_var(0));
        g->body = k.blkc({});
        k.done(g);
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        k.req(f, k.land(RO(k, f), k.ge(fx(k, f, 1), N(k, "1"))));
        k.ens(f, RO(k, f));
        const Var* p {f->param_var(0)};
        const Var* n {f->param_var(1)};
        const Expr* cl {k.call(g, {value(k, T, shape, pick(k, P, p, n, a), pick(k, P, p, n, b))})};
        f->body = k.blkc({k.es(cl)});
        k.done(f);
        return cl;
    };
    // struct T h(struct P *p, int n) requires(owns_range(p, n) && n >= 1) ensures(owns_range(p, n)) { return <value of the pointers `a` and `b`>; }
    const auto give = [=](Kit& k, int shape, int a, int b) -> const Stmt*
    {
        StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
        StructType* T {make(k, P, shape)};
        Function* f {k.fn("h", k.st(T), {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        k.req(f, k.land(RO(k, f), k.ge(fx(k, f, 1), N(k, "1"))));
        k.ens(f, RO(k, f));
        const Var* p {f->param_var(0)};
        const Var* n {f->param_var(1)};
        const Stmt* r {k.ret(value(k, T, shape, pick(k, P, p, n, a), pick(k, P, p, n, b)))};
        f->body = k.blkc({r});
        k.done(f);
        return r;
    };
    lc("e2x2_pass_leaf_past_range_fail",
       "g((struct H){&p[n], 0}) under owns_range(p, n): the permission row at the call, in place of Silicon's own check (no internal error)",
       [=](Kit& k)
       {
           k.fail("permission", pass(k, 0, 0, 3)->loc, 1U, "", passes);
       });
    lc("e2x2_pass_leaf_in_range_ok", "g((struct H){&p[0], 0}) under owns_range(p, n) && n >= 1: the row holds",
       [=](Kit& k)
       {
           pass(k, 0, 1, 3);
       });
    lc("e2x2_pass_leaf_parameter_ok", "g((struct H){p, 0}): the parameter's own shape, the row holds",
       [=](Kit& k)
       {
           pass(k, 0, 2, 3);
       });
    lc("e2x2_pass_leaf_null_ok", "g((struct H){NULL, 0}): a null leaf is well-formed, the row holds",
       [=](Kit& k)
       {
           pass(k, 0, 3, 3);
       });
    lc("e2x2_pass_nested_leaf_past_range_fail",
       "g((struct O){1, {&p[n], 0}}): the pointer leaf of a nested structure, one permission row at the call",
       [=](Kit& k)
       {
           k.fail("permission", pass(k, 1, 0, 3)->loc, 1U, "", passes);
       });
    lc("e2x2_pass_nested_leaf_in_range_ok", "g((struct O){1, {&p[0], 0}}): the nested leaf's row holds",
       [=](Kit& k)
       {
           pass(k, 1, 1, 3);
       });
    lc("e2x2_pass_array_leaf_past_range_fail",
       "g((struct A){{p, &p[n]}}): the second element of an array member is a leaf of its own: two permission rows at the call, one per element, of which the second element's fails",
       [=](Kit& k)
       {
           // two rows at the call, one per element of the array; only the second element's fails
           k.fail_only("permission", pass(k, 2, 2, 0)->loc, 2U, 1U, passes);
       });
    lc("e2x2_pass_array_leaf_in_range_ok", "g((struct A){{p, &p[0]}}): both elements' rows hold",
       [=](Kit& k)
       {
           pass(k, 2, 2, 1);
       });
    lc("e2x2_return_leaf_past_range_fail",
       "return (struct H){&p[n], 0} under owns_range(p, n): the permission row at the return, in place of the internal check of the postcondition",
       [=](Kit& k)
       {
           k.fail("permission", give(k, 0, 0, 3)->loc, 1U, "", returns);
       });
    lc("e2x2_return_leaf_in_range_ok", "return (struct H){&p[0], 0} under owns_range(p, n) && n >= 1: the row holds",
       [=](Kit& k)
       {
           give(k, 0, 1, 3);
       });
    lc("e2x2_return_leaf_null_ok", "return (struct H){NULL, 0}: a null leaf is well-formed, the row holds",
       [=](Kit& k)
       {
           give(k, 0, 3, 3);
       });
    lc("e2x2_return_nested_leaf_past_range_fail",
       "return (struct O){1, {&p[n], 0}}: the pointer leaf of a nested structure, one permission row at the return",
       [=](Kit& k)
       {
           k.fail("permission", give(k, 1, 0, 3)->loc, 1U, "", returns);
       });
    lc("e2x2_return_nested_leaf_in_range_ok", "return (struct O){1, {&p[0], 0}}: the nested leaf's row holds",
       [=](Kit& k)
       {
           give(k, 1, 1, 3);
       });
    lc("e2x2_return_array_leaf_past_range_fail",
       "return (struct A){{p, &p[n]}}: the second element of an array member is a leaf of its own: two permission rows at the return, one per element, of which the second element's fails",
       [=](Kit& k)
       {
           // two rows at the return, one per element of the array; only the second element's fails
           k.fail_only("permission", give(k, 2, 2, 0)->loc, 2U, 1U, returns);
       });
    lc("e2x2_return_array_leaf_in_range_ok", "return (struct A){{p, &p[0]}}: both elements' rows hold",
       [=](Kit& k)
       {
           give(k, 2, 2, 1);
       });
    // A structure whose pointee's shape quantifies (a matrix member): the row is over a local the leaf is assigned to (an address expression is no trigger)
    // struct W { int n; int m[2][2]; };  struct HW { struct W *q; };  void g(struct HW h) { }
    // void f(void) { struct W v[2] = {0}; g((struct HW){&v[0]}); g((struct HW){&v[1]}); }
    lc("e2x2_pass_matrix_leaf_ok",
       "g((struct HW){&v[0]}) and g((struct HW){&v[1]}) over struct W v[2], W holding a matrix member (a quantified shape): the leaf is bound to a local, the rows hold",
       [=](Kit& k)
       {
           StructType* W {k.strukt("W", {{"n", k.i32}, {"m", e1e2f_wmatrix(k, k.i32)}})};
           StructType* HW {k.strukt("HW", {{"q", k.ptr(k.st(W))}})};
           Function* g {k.fn("g", k.vd, {{"h", k.st(HW)}})};
           g->mark_address_taken(g->param_var(0));
           g->body = k.blkc({});
           k.done(g);
           Function* f {k.fn("f", k.vd)};
           Var* v {f->new_local("v", k.prog.array_of(k.st(W), 2U), k.at())};
           f->mark_address_taken(v);
           v->zero_filled = true;
           auto leaf = [&](const char* i)
           {
               return k.b.aggregate(k.st(HW), {k.b.elem_addr(k.addr(v), N(k, i), k.at())}, k.at());
           };
           f->body = k.blkc({k.decl(v, nullptr), k.es(k.call(g, {leaf("0")})), k.es(k.call(g, {leaf("1")}))});
           k.done(f);
       });
}

} // namespace
