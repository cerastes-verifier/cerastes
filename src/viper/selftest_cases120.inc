// (included by selftest.cpp) Quantifier positions, S19 Part B (record 0086 item 8): `forall` under `||` (on either side) and in a `?:` arm of a loop invariant and a
// `check`, on the left of `||`, and in the invariant of a `do { } while (0)`, lowered as a contract's clause is.  Each position has a program that verifies and a wrong
// twin that fails; `rc` is what stays refused.  The last cases are record 0086 item 4's last paragraph (`lend_literal_two_places`).
namespace {

void define_quantifier_position_cases()
{
    const auto N = [](Kit& k, int v)
    {
        return k.b.text(k.num(k.i32, std::to_string(v)), std::to_string(v));
    };
    // forall(nonneg, a, n): for every j, !(0 <= j && j < n) || a[j] >= 0
    const auto nonneg = [](Kit& k, const Expr* a, const Expr* n)
    {
        const Expr* j {k.b.bound(0, k.i32.int_type, "i", k.at())};
        const Expr* x {k.b.forall_arg(0, 0, k.ptr(k.i32), "a", k.at())};
        const Expr* m {k.b.forall_arg(0, 1, k.i32, "n", k.at())};
        const Expr* body {k.lor(k.lnot(k.land(k.ge_c(j, k.i32, "0"), k.lt(j, m))),
                                k.ge_c(k.deref(k.b.elem_addr(x, j, k.at())), k.i32, "0"))};
        return k.b.forall(0, k.i32.int_type, body, {a, n}, "forall(nonneg)", "nonneg", k.at());
    };
    const auto array3 = [](Kit& k, Function* f)
    {
        Var* a {f->new_local("a", k.prog.array_of(k.i32, 3U), k.at())};
        f->mark_address_taken(a);
        return a;
    };
    // `int a[3] = {1, 2, third};` as statements
    const auto filled = [=](Kit& k, const Var* a, int third)
    {
        std::vector<const Stmt*> st {k.decl(a, nullptr)};
        const int values[] {1, 2, third};
        for (int j {0}; j < 3; ++j)
        {
            st.push_back(k.store(k.b.elem_addr(k.addr(a), N(k, j), k.at()), N(k, values[j])));
        }
        return st;
    };
    using Clause1 = std::function<const Expr*(Kit&, const Expr* g, const Expr* q)>;
    // void f(bool g) { int a[3] = {1, 2, third}; check(clause); }
    const auto checked = [=](Kit& k, int third, const Clause1& clause)
    {
        Function* f {k.fn("f", k.vd, {{"g", k.bl}})};
        Var* a {array3(k, f)};
        std::vector<const Stmt*> st {filled(k, a, third)};
        const Stmt* c {k.chk(clause(k, k.pv(f, 0), nonneg(k, k.addr(a), N(k, 3))))};
        st.push_back(c);
        f->body = k.blkc(std::move(st));
        k.done(f);
        return c->loc;
    };
    // void f(bool g) { int a[3] = {1, 2, third}; int i = 0; while (i < 3) inv 0 <= i <= 3 && clause(g, forall(a, i)) decreases 3 - i { i++; } }
    const auto looped = [=](Kit& k, int third, const Clause1& clause)
    {
        Function* f {k.fn("f", k.vd, {{"g", k.bl}})};
        Var* a {array3(k, f)};
        Var* i {k.local(f, "i", k.i32)};
        std::vector<const Stmt*> st {filled(k, a, third)};
        st.push_back(k.decl(i, N(k, 0)));
        const Clause range {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), N(k, 3))))};
        const Clause inv {k.cl(clause(k, k.pv(f, 0), nonneg(k, k.addr(a), k.v(i))))};
        st.push_back(k.loop(k.lt(k.v(i), N(k, 3)), {range, inv}, {k.cl(k.sub(N(k, 3), k.v(i)))}, k.blkc({k.incS(i)}),
                            nullptr, LoopForm::While, k.jid()));
        f->body = k.blkc(std::move(st));
        k.done(f);
        return inv.loc;
    };
    // void f(bool g) { int a[3] = {1, 2, third}; do { } while (0) inv clause(g, forall(a, 3)); }
    const auto once = [=](Kit& k, int third, const Clause1& clause)
    {
        Function* f {k.fn("f", k.vd, {{"g", k.bl}})};
        Var* a {array3(k, f)};
        std::vector<const Stmt*> st {filled(k, a, third)};
        const Clause inv {k.cl(clause(k, k.pv(f, 0), nonneg(k, k.addr(a), N(k, 3))))};
        st.push_back(k.loop(k.no(), {inv}, {}, k.blkc({}), nullptr, LoopForm::DoOnce, k.jid()));
        f->body = k.blkc(std::move(st));
        k.done(f);
        return inv.loc;
    };

    const Clause1 right {[](Kit& k, const Expr* g, const Expr* q)
                         {
                             return k.lor(g, q);
                         }};
    const Clause1 left {[](Kit& k, const Expr* g, const Expr* q)
                        {
                            return k.lor(q, g);
                        }};
    const Clause1 arm {[](Kit& k, const Expr* g, const Expr* q)
                       {
                           return k.cond(g, q, k.yes());
                       }};
    const Clause1 other_arm {[](Kit& k, const Expr* g, const Expr* q)
                             {
                                 return k.cond(g, k.yes(), q);
                             }};

    struct Position
    {
        const char* name;
        const char* what;
        Clause1 clause;
    };
    const Position positions[] {{"right_of_or", "`g || forall`", right},
                                {"left_of_or", "`forall || g`", left},
                                {"arm", "`g ? forall : true`", arm},
                                {"other_arm", "`g ? true : forall`", other_arm}};
    for (const Position& p : positions)
    {
        const std::string n {p.name};
        const Clause1 clause {p.clause};
        lc("fqp_check_" + n, std::string("a `check` of ") + p.what + " over an array whose elements are not negative",
           [=](Kit& k)
           {
               checked(k, 3, clause);
           });
        lc("fqp_check_" + n + "_wrong", "the same with a negative element: the check fails (`g` is not known)",
           [=](Kit& k)
           {
               k.fail("check", checked(k, -1, clause));
           });
        lc("fqp_inv_" + n, std::string("a loop invariant of ") + p.what + " over the elements below the counter",
           [=](Kit& k)
           {
               looped(k, 3, clause);
           });
        lc("fqp_inv_" + n + "_wrong", "the same with a negative last element: the last iteration does not preserve it",
           [=](Kit& k)
           {
               k.fail("invariant-preserved", looped(k, -1, clause));
           });
        lc("fqp_once_" + n, std::string("the invariant of a `do { } while (0)`: ") + p.what,
           [=](Kit& k)
           {
               once(k, 3, clause);
           });
        lc("fqp_once_" + n + "_wrong", "the same with a negative element: not established",
           [=](Kit& k)
           {
               k.fail("invariant-entry", once(k, -1, clause));
           });
    }
    const Clause1 alone {[](Kit&, const Expr*, const Expr* q)
                         {
                             return q;
                         }};
    lc("fqp_once_conjunct", "a quantifier as the whole invariant of a `do { } while (0)`",
       [=](Kit& k)
       {
           once(k, 3, alone);
       });
    lc("fqp_once_conjunct_wrong", "the same with a negative element: not established",
       [=](Kit& k)
       {
           k.fail("invariant-entry", once(k, -1, alone));
       });
    // a left operand that reads memory: it stays out of the marked rows' reach, and the other rows stand under it
    // void f(int *p) requires owns(*p) ensures owns(*p) { int a[3] = {1, 2, third}; check(*p > 0 || forall(a, 3)); }
    const auto heap_guard = [=](Kit& k, int third)
    {
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.i32)}})};
        const auto owns = [&]()
        {
            return k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at());
        };
        k.req(f, owns());
        k.ens(f, owns());
        Var* a {array3(k, f)};
        std::vector<const Stmt*> st {filled(k, a, third)};
        const Expr* positive {k.gt(k.deref(k.pv(f, 0)), N(k, 0))};
        const Stmt* c {k.chk(k.lor(positive, nonneg(k, k.addr(a), N(k, 3))))};
        st.push_back(c);
        f->body = k.blkc(std::move(st));
        k.done(f);
        return c->loc;
    };
    lc("fqp_check_heap_guard", "`*p > 0 || forall`: the guard reads memory",
       [=](Kit& k)
       {
           heap_guard(k, 3);
       });
    lc("fqp_check_heap_guard_wrong", "the same with a negative element: the check fails",
       [=](Kit& k)
       {
           k.fail("check", heap_guard(k, -1));
       });

    // ---- what stays refused: no negation is admitted anywhere ----
    const auto refused = [=](const char* name, const char* text, const Clause1& clause)
    {
        rc(name, text,
           [=](Kit& k)
           {
               checked(k, 3, clause);
           });
    };
    refused("fqp_rej_left_with_quantifier", "a quantifier on the left of `||`",
            [=](Kit& k, const Expr*, const Expr* q)
            {
                return k.lor(q, q);
            });
    refused("fqp_rej_left_negated", "a quantifier on the left of `||`",
            [](Kit& k, const Expr* g, const Expr* q)
            {
                return k.lor(k.lnot(q), g);
            });
    refused("fqp_rej_in_cond_condition",
            "a quantifier in a loop invariant or a `check` that is not a top-level conjunct",
            [](Kit& k, const Expr* g, const Expr* q)
            {
                return k.cond(q, g, k.yes());
            });
    refused("fqp_rej_negated_in_arm", "a quantifier in a loop invariant or a `check` that is not a top-level conjunct",
            [](Kit& k, const Expr* g, const Expr* q)
            {
                return k.cond(g, k.lnot(q), k.yes());
            });

    // ---- what a source program meets at the encoder first, repeated by check_program ----
    // an atom or an instance on the right of a quantifier on the left of `||`: no `!forall` guards a resource
    // void f(const int *a, int n, const int *p) requires(reads_range(a, n) && (forall(nonneg, a, n) || atom))
    const auto left_of_resource = [=](Kit& k, bool instance)
    {
        Function* pred {instance ? pred_make(k, "cell", k.ptr(k.i32)) : nullptr};
        Function* f {k.fn("f", k.vd, {{"a", k.ptr(k.i32)}, {"n", k.i32}, {"p", k.ptr(k.i32)}})};
        const Expr* q {nonneg(k, k.b.text(k.F(f, 0), "a"), k.b.text(k.F(f, 1), "n"))};
        const Expr* other {instance ? pred_inst(k, pred, k.F(f, 2))
                                    : k.b.atom(AtomKind::Reads, k.deref(k.F(f, 2)), 0, k.at())};
        k.req(f, k.land(k.b.range_atom(AtomKind::ReadsRange, k.b.text(k.F(f, 0), "a"), k.b.text(k.F(f, 1), "n"), 0,
                                       k.at()),
                        k.lor(q, other)));
        f->body = k.blk({});
        k.done(f);
    };
    rc("fqp_rej_left_atom", "a quantifier on the left of `||`",
       [=](Kit& k)
       {
           left_of_resource(k, false);
       });
    rc("fqp_rej_left_instance", "a quantifier on the left of `||`",
       [=](Kit& k)
       {
           left_of_resource(k, true);
       });

    // `pure int name(const int *a, int n) requires(reads_range(a, n) && 1 <= n && extra(a, n)) { return a[0]; }`
    using Extra = std::function<const Expr*(Kit&, const Expr* a, const Expr* n)>;
    const auto pure_fn = [=](Kit& k, const char* name, const Extra& extra)
    {
        Function* h {k.fn(name, k.i32, {{"a", k.ptr(k.i32)}, {"n", k.i32}})};
        h->pure = true;
        const Expr* a {k.b.text(k.F(h, 0), "a")};
        const Expr* n {k.b.text(k.F(h, 1), "n")};
        k.req(h, k.land(k.land(k.b.range_atom(AtomKind::ReadsRange, a, n, 0, k.at()), k.ge_c(n, k.i32, "1")),
                        extra(k, a, n)));
        h->pure_body = k.deref(k.b.elem_addr(k.F(h, 0), N(k, 0), k.at()));
        k.done(h);
        return h;
    };
    // a quantifier of the `requires` of a `pure` function is a top-level conjunct
    const auto pure_requires = [=](const char* name, const Clause1& clause)
    {
        rc(name, "a quantifier in the `requires` of a `pure` function other than as a top-level `&&` conjunct",
           [=](Kit& k)
           {
               pure_fn(k, "first",
                       [=](Kit& kk, const Expr* a, const Expr* n)
                       {
                           return clause(kk, kk.ge_c(n, kk.i32, "2"), nonneg(kk, a, n));
                       });
           });
    };
    pure_requires("fqp_rej_pure_requires_right_of_or", right);
    pure_requires("fqp_rej_pure_requires_left_of_or", left);
    pure_requires("fqp_rej_pure_requires_arm", arm);

    // record 0086 item 7: a quantified clause of the callee that reads its pointer at no index of the quantified variable, at an application in a `check`, a ghost value or
    // the invariant of a `do { } while (0)`.  `deref`: the body is `a[i] >= *a`, else `a[i] >= a[n - 1]`
    const auto unindexed = [=](bool deref) -> Extra
    {
        return [=](Kit& k, const Expr* a, const Expr* n)
        {
            const Expr* j {k.b.bound(0, k.i32.int_type, "i", k.at())};
            const Expr* x {k.b.forall_arg(0, 0, k.ptr(k.i32), "a", k.at())};
            const Expr* m {k.b.forall_arg(0, 1, k.i32, "n", k.at())};
            const Expr* other {deref ? k.deref(x) : k.deref(k.b.elem_addr(x, k.sub(m, N(k, 1)), k.at()))};
            const Expr* body {k.lor(k.lnot(k.land(k.ge_c(j, k.i32, "0"), k.lt(j, m))),
                                    k.ge(k.deref(k.b.elem_addr(x, j, k.at())), other))};
            return k.b.forall(0, k.i32.int_type, body, {a, n}, "forall(all)", "all", k.at());
        };
    };
    enum class At
    {
        Check,
        Ghost,
        Once,
    };
    // void f(const int *p) requires(reads_range(p, 3) && all(p, 3)) with `h(p, 3)` in the statement
    const auto applied = [=](Kit& k, At at, bool deref)
    {
        Function* h {pure_fn(k, "first", unindexed(deref))};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.i32)}})};
        const Expr* p {k.b.text(k.F(f, 0), "p")};
        k.req(f, k.land(k.b.range_atom(AtomKind::ReadsRange, p, N(k, 3), 0, k.at()), unindexed(deref)(k, p, N(k, 3))));
        const Expr* app {k.b.apply(h, {k.pv(f, 0), N(k, 3)}, "first(p, 3)", k.at())};
        const Expr* claim {k.ge_c(app, k.i32, "0")};
        std::vector<const Stmt*> st;
        if (at == At::Check)
        {
            st.push_back(k.chk(claim));
        }
        else if (at == At::Ghost)
        {
            st.push_back(k.b.ghost_decl(f->new_ghost_local("g", k.i32, k.at()), app, k.at()));
        }
        else
        {
            st.push_back(k.loop(k.no(), {k.cl(claim)}, {}, k.blkc({}), nullptr, LoopForm::DoOnce, k.jid()));
        }
        f->body = k.blkc(std::move(st));
        k.done(f);
    };
    for (const bool deref : {false, true})
    {
        const std::string how {deref ? "_deref" : "_last"};
        const std::string text {"in a `check`, a ghost value or the invariant of a `do ... while (0)`"};
        rc("fqp_rej_check_unindexed" + how, text,
           [=](Kit& k)
           {
               applied(k, At::Check, deref);
           });
        rc("fqp_rej_ghost_unindexed" + how, text,
           [=](Kit& k)
           {
               applied(k, At::Ghost, deref);
           });
        rc("fqp_rej_once_unindexed" + how, text,
           [=](Kit& k)
           {
               applied(k, At::Once, deref);
           });
    }

    // record 0086 item 6: the callee's `requires` applies a `pure` function whose own `requires` is quantified; the array the call passes is bound to a local, which the
    // call's rows for that clause subscript under its binder (written out, the trigger is no Viper trigger).  A deeper chain has no program: a value clause of a
    // `pure` function's `requires` that reads memory is the encoder's refusal, and a function that applies itself there is check_program's (record 0062 item 10)
    // `g` states no quantifier of its own (it would bind `a` itself): its elements' facts give the application its precondition.
    // void g(const int *a) requires(reads_range(a, 3) && a[0] >= 0 && a[1] >= 0 && a[2] >= 0 && first(a, 3) >= 0); void f() { int arr[3] = {1, 2, third}; g(arr); }
    const auto through_pure = [=](Kit& k, int third)
    {
        Function* h {pure_fn(k, "first",
                             [=](Kit& kk, const Expr* a, const Expr* n)
                             {
                                 return nonneg(kk, a, n);
                             })};
        Function* g {k.fn("g", k.vd, {{"a", k.ptr(k.i32)}})};
        const Expr* a {k.b.text(k.F(g, 0), "a")};
        const auto atom = [&]()
        {
            return k.b.range_atom(AtomKind::ReadsRange, a, N(k, 3), 0, k.at());
        };
        const auto element = [&](int j)
        {
            return k.ge_c(k.deref(k.b.elem_addr(k.F(g, 0), N(k, j), k.at())), k.i32, "0");
        };
        k.req(g, k.land(k.land(atom(), k.land(k.land(element(0), element(1)), element(2))),
                        k.ge_c(k.b.apply(h, {a, N(k, 3)}, "first(a, 3)", k.at()), k.i32, "0")));
        k.ens(g, atom());
        g->body = k.blk({});
        k.done(g);
        Function* f {k.fn("f", k.vd)};
        Var* arr {array3(k, f)};
        std::vector<const Stmt*> st {filled(k, arr, third)};
        const Expr* call {k.call(g, {k.b.elem_addr(k.addr(arr), N(k, 0), k.at())})};
        st.push_back(k.es(call));
        f->body = k.blkc(std::move(st));
        k.done(f);
        return call->loc;
    };
    lc("fqp_call_through_pure",
       "`g(arr)` where g's `requires` applies a `pure` function whose `requires` is quantified",
       [=](Kit& k)
       {
           through_pure(k, 3);
       });
    lc("fqp_call_through_pure_wrong", "the same with a negative element: the precondition fails",
       [=](Kit& k)
       {
           k.fail("precondition", through_pure(k, -1));
       });

    // ---- record 0086 item 8 (c): the invariant of a `do { } while (0)` has the refusals of a `check` ----
    // nonnull(a, n): for every j, !(0 <= j && j < n) || a[j] != NULL, `a` a pointer to pointers
    const auto nonnull = [](Kit& k, const Expr* a, const Expr* n, const Type& element)
    {
        const Expr* j {k.b.bound(0, k.i32.int_type, "i", k.at())};
        const Expr* x {k.b.forall_arg(0, 0, k.ptr(element), "a", k.at())};
        const Expr* m {k.b.forall_arg(0, 1, k.i32, "n", k.at())};
        const Expr* read {k.deref(k.b.elem_addr(x, j, k.at()))};
        const Expr* body {k.lor(k.lnot(k.land(k.ge_c(j, k.i32, "0"), k.lt(j, m))),
                                k.ne(read, element.is_ptr() ? k.nul(element) : k.num(element, "0")))};
        return k.b.forall(0, k.i32.int_type, body, {a, n}, "forall(nonnull)", "nonnull", k.at());
    };
    enum class Elements
    {
        Objects,
        Functions,
    };
    enum class In
    {
        Check,
        Invariant,
        Once,
    };
    // void f(bool g) { int x = 0; int *b[3] = {&x, &x, &x}; <statement of clause(g, forall(nonnull, b, 3))> }; with `Functions`, `b` is an array of function pointers
    const auto pointers = [=](Kit& k, In in, Elements what, const Clause1& clause)
    {
        Type element {k.ptr(k.i32)};
        if (what == Elements::Functions)
        {
            element = Type::integer(k.prog.add_fn_type("void (*)(void)", k.vd, {}, k.at())->value_type);
        }
        Function* f {k.fn("f", k.vd, {{"g", k.bl}})};
        Var* x {k.local(f, "x", k.i32)};
        f->mark_address_taken(x);
        Var* b {f->new_local("b", k.prog.array_of(element, 3U), k.at())};
        f->mark_address_taken(b);
        std::vector<const Stmt*> st {k.decl(x, N(k, 0)), k.decl(b, nullptr)};
        for (int j {0}; j < 3; ++j)
        {
            st.push_back(k.store(k.b.elem_addr(k.addr(b), N(k, j), k.at()),
                                 what == Elements::Functions ? k.num(element, "0") : k.addr(x)));
        }
        const Expr* c {clause(k, k.pv(f, 0), nonnull(k, k.addr(b), N(k, 3), element))};
        if (in == In::Check)
        {
            st.push_back(k.chk(c));
        }
        else if (in == In::Invariant)
        {
            Var* i {k.local(f, "i", k.i32)};
            st.push_back(k.decl(i, N(k, 0)));
            const Clause range {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), N(k, 3))))};
            st.push_back(k.loop(k.lt(k.v(i), N(k, 3)), {range, k.cl(c)}, {k.cl(k.sub(N(k, 3), k.v(i)))},
                                k.blkc({k.incS(i)}), nullptr, LoopForm::While, k.jid()));
        }
        else
        {
            st.push_back(k.loop(k.no(), {k.cl(c)}, {}, k.blkc({}), nullptr, LoopForm::DoOnce, k.jid()));
        }
        f->body = k.blkc(std::move(st));
        k.done(f);
    };
    const std::string elements_text {
        "a quantifier over pointer elements under `||`, in a `?:` arm or in the invariant of a `do ... while (0)`"};
    const auto rejected = [=](const char* name, const std::string& text, In in, Elements what, const Clause1& clause)
    {
        rc(name, text,
           [=](Kit& k)
           {
               pointers(k, in, what, clause);
           });
    };
    // question 2235 (c): each position that the item opens refuses a quantifier that reads a pointer
    rejected("fqp_rej_elements_check_right_of_or", elements_text, In::Check, Elements::Objects, right);
    rejected("fqp_rej_elements_check_left_of_or", elements_text, In::Check, Elements::Objects, left);
    rejected("fqp_rej_elements_check_arm", elements_text, In::Check, Elements::Objects, arm);
    rejected("fqp_rej_elements_check_other_arm", elements_text, In::Check, Elements::Objects, other_arm);
    rejected("fqp_rej_elements_invariant_right_of_or", elements_text, In::Invariant, Elements::Objects, right);
    rejected("fqp_rej_elements_invariant_left_of_or", elements_text, In::Invariant, Elements::Objects, left);
    rejected("fqp_rej_elements_invariant_arm", elements_text, In::Invariant, Elements::Objects, arm);
    rejected("fqp_rej_elements_invariant_other_arm", elements_text, In::Invariant, Elements::Objects, other_arm);
    rejected("fqp_rej_elements_once", elements_text, In::Once, Elements::Objects, alone);
    rejected("fqp_rej_elements_once_right_of_or", elements_text, In::Once, Elements::Objects, right);
    rejected("fqp_rej_function_elements_check_right_of_or", elements_text, In::Check, Elements::Functions, right);
    rejected("fqp_rej_function_elements_once", elements_text, In::Once, Elements::Functions, alone);
    // today's position keeps what it accepts: a loop invariant over pointer elements as a conjunct
    lc("fqp_inv_elements_conjunct", "a loop invariant over an array of pointers as a conjunct (today's position)",
       [=](Kit& k)
       {
           pointers(k, In::Invariant, Elements::Objects, alone);
       });

    enum class Side
    {
        Requires,
        Ensures,
        PureEnsures,
    };
    // `void f(int **pp, bool g)` with the range in `requires` and `ensures` and clause(g, forall(nonnull, pp, 3)) on the side named; `PureEnsures`: `pure int f(..)`
    const auto contract = [=](Kit& k, Side side, const Clause1& clause)
    {
        Function* f {k.fn("f", side == Side::PureEnsures ? k.i32 : k.vd, {{"pp", k.ptr(k.ptr(k.i32))}, {"g", k.bl}})};
        f->pure = side == Side::PureEnsures;
        const Expr* pp {k.b.text(k.F(f, 0), "pp")};
        const auto range = [&]()
        {
            return k.b.range_atom(AtomKind::ReadsRange, pp, N(k, 3), 0, k.at());
        };
        const Expr* c {clause(k, k.F(f, 1), nonnull(k, pp, N(k, 3), k.ptr(k.i32)))};
        k.req(f, side == Side::Requires ? k.land(range(), c) : range());
        if (side == Side::Ensures)
        {
            k.req(f, c);
            k.ens(f, k.land(range(), c));
        }
        else if (side == Side::PureEnsures)
        {
            k.ens(f, k.lor(c, k.ge_c(k.R(f), k.i32, "0")));
            f->pure_body = N(k, 0);
        }
        else
        {
            k.ens(f, range());
        }
        if (side != Side::PureEnsures)
        {
            f->body = k.blk({});
        }
        k.done(f);
    };
    const std::string contract_text {"a quantifier over pointer elements on the left of `||`"};
    rc("fqp_rej_elements_requires_left_of_or", contract_text,
       [=](Kit& k)
       {
           contract(k, Side::Requires, left);
       });
    rc("fqp_rej_elements_ensures_left_of_or", contract_text,
       [=](Kit& k)
       {
           contract(k, Side::Ensures, left);
       });
    rc("fqp_rej_elements_pure_ensures_left_of_or", contract_text,
       [=](Kit& k)
       {
           contract(k, Side::PureEnsures, alone);
       });
    lc("fqp_req_elements_right_of_or", "`g || forall` over pointer elements in a `requires` and an `ensures` (today's)",
       [=](Kit& k)
       {
           contract(k, Side::Ensures, right);
       });

    // ---- question 2239: nor does an opened position compare a pointer by a pointer argument, in the quantifier's body or in an argument of it ----
    // apart(a, n, q): for every j, !(0 <= j && j < n) || (q != NULL && a[j] >= 0)
    const auto apart = [](Kit& k, const Expr* a, const Expr* n, const Expr* q)
    {
        const Expr* j {k.b.bound(0, k.i32.int_type, "i", k.at())};
        const Expr* x {k.b.forall_arg(0, 0, k.ptr(k.i32), "a", k.at())};
        const Expr* m {k.b.forall_arg(0, 1, k.i32, "n", k.at())};
        const Expr* y {k.b.forall_arg(0, 2, k.ptr(k.i32), "q", k.at())};
        const Expr* body {
            k.lor(k.lnot(k.land(k.ge_c(j, k.i32, "0"), k.lt(j, m))),
                  k.land(k.ne(y, k.nul(k.ptr(k.i32))), k.ge_c(k.deref(k.b.elem_addr(x, j, k.at())), k.i32, "0")))};
        return k.b.forall(0, k.i32.int_type, body, {a, n, q}, "forall(apart)", "apart", k.at());
    };
    // flagged(a, n, f): for every j, !(0 <= j && j < n) || f || a[j] >= 0
    const auto flagged = [](Kit& k, const Expr* a, const Expr* n, const Expr* f)
    {
        const Expr* j {k.b.bound(0, k.i32.int_type, "i", k.at())};
        const Expr* x {k.b.forall_arg(0, 0, k.ptr(k.i32), "a", k.at())};
        const Expr* m {k.b.forall_arg(0, 1, k.i32, "n", k.at())};
        const Expr* h {k.b.forall_arg(0, 2, k.bl, "f", k.at())};
        const Expr* body {k.lor(k.lor(k.lnot(k.land(k.ge_c(j, k.i32, "0"), k.lt(j, m))), h),
                                k.ge_c(k.deref(k.b.elem_addr(x, j, k.at())), k.i32, "0"))};
        return k.b.forall(0, k.i32.int_type, body, {a, n, f}, "forall(flagged)", "flagged", k.at());
    };
    enum class Flag
    {
        Compares, // `p != NULL`
        Loads,    // `*p > 0`
    };
    // void f(bool g, int *p) requires(owns(*p)) ensures(owns(*p)) { int a[3] = {1, 2, 3}; <statement of clause(g, forall(flagged, a, 3, flag of p))> }
    const auto by_argument = [=](Kit& k, In in, Flag flag, const Clause1& clause)
    {
        Function* f {k.fn("f", k.vd, {{"g", k.bl}, {"p", k.ptr(k.i32)}})};
        const auto owns = [&]()
        {
            return k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 1), "p"), 0, k.at());
        };
        k.req(f, owns());
        k.ens(f, owns());
        Var* a {array3(k, f)};
        std::vector<const Stmt*> st {filled(k, a, 3)};
        const Expr* h {flag == Flag::Compares ? k.ne(k.pv(f, 1), k.nul(k.ptr(k.i32)))
                                              : k.gt(k.deref(k.pv(f, 1)), N(k, 0))};
        const Expr* c {clause(k, k.pv(f, 0), flagged(k, k.addr(a), N(k, 3), h))};
        if (in == In::Check)
        {
            st.push_back(k.chk(c));
        }
        else if (in == In::Invariant)
        {
            Var* i {k.local(f, "i", k.i32)};
            st.push_back(k.decl(i, N(k, 0)));
            const Clause range {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), N(k, 3))))};
            st.push_back(k.loop(k.lt(k.v(i), N(k, 3)), {range, k.cl(c)}, {k.cl(k.sub(N(k, 3), k.v(i)))},
                                k.blkc({k.incS(i)}), nullptr, LoopForm::While, k.jid()));
        }
        else
        {
            st.push_back(k.loop(k.no(), {k.cl(c)}, {}, k.blkc({}), nullptr, LoopForm::DoOnce, k.jid()));
        }
        f->body = k.blkc(std::move(st));
        k.done(f);
    };
    const std::string argument_text {"with an argument that compares or converts a pointer"};
    const auto by_argument_rejected = [=](const char* name, In in, const Clause1& clause)
    {
        rc(name, argument_text,
           [=](Kit& k)
           {
               by_argument(k, in, Flag::Compares, clause);
           });
    };
    by_argument_rejected("fqp_rej_argument_check_right_of_or", In::Check, right);
    by_argument_rejected("fqp_rej_argument_check_arm", In::Check, arm);
    by_argument_rejected("fqp_rej_argument_invariant_left_of_or", In::Invariant, left);
    by_argument_rejected("fqp_rej_argument_invariant_right_of_or", In::Invariant, right);
    by_argument_rejected("fqp_rej_argument_once", In::Once, alone);
    // today's position keeps what it accepts, and an argument that only loads through a pointer is no comparison
    lc("fqp_inv_argument_conjunct",
       "a loop invariant whose quantifier takes `p != NULL`, as a conjunct (today's position)",
       [=](Kit& k)
       {
           by_argument(k, In::Invariant, Flag::Compares, alone);
       });
    lc("fqp_check_argument_loads", "`g || forall` in a `check` whose quantifier takes `*p > 0`",
       [=](Kit& k)
       {
           by_argument(k, In::Check, Flag::Loads, right);
       });

    // `void f(const int *a, const int *q, bool g)` with the range in `requires` and `ensures` and clause(g, forall(..)) on the side named; `argument`: the quantifier
    // is flagged(a, 3, q != NULL), else apart(a, 3, q)
    const auto by_pointer = [=](Kit& k, Side side, bool argument, const Clause1& clause)
    {
        Function* f {k.fn("f", k.vd, {{"a", k.ptr(k.i32)}, {"q", k.ptr(k.i32)}, {"g", k.bl}})};
        const Expr* a {k.b.text(k.F(f, 0), "a")};
        const auto range = [&]()
        {
            return k.b.range_atom(AtomKind::ReadsRange, a, N(k, 3), 0, k.at());
        };
        const Expr* q {k.b.text(k.F(f, 1), "q")};
        const Expr* quantifier {argument ? flagged(k, a, N(k, 3), k.ne(q, k.nul(k.ptr(k.i32))))
                                         : apart(k, a, N(k, 3), q)};
        const Expr* c {clause(k, k.F(f, 2), quantifier)};
        k.req(f, side == Side::Requires ? k.land(range(), c) : range());
        k.ens(f, side == Side::Requires ? range() : k.land(range(), c));
        f->body = k.blk({});
        k.done(f);
    };
    const std::string value_text {"whose body uses a pointer argument's value or an element's address"};
    rc("fqp_rej_value_requires_left_of_or", value_text,
       [=](Kit& k)
       {
           by_pointer(k, Side::Requires, false, left);
       });
    rc("fqp_rej_value_ensures_left_of_or", value_text,
       [=](Kit& k)
       {
           by_pointer(k, Side::Ensures, false, left);
       });
    rc("fqp_rej_argument_requires_left_of_or", argument_text,
       [=](Kit& k)
       {
           by_pointer(k, Side::Requires, true, left);
       });
    rc("fqp_rej_argument_ensures_left_of_or", argument_text,
       [=](Kit& k)
       {
           by_pointer(k, Side::Ensures, true, left);
       });
    lc("fqp_req_value_right_of_or", "`g || forall` whose body compares a pointer argument, in a `requires` (today's)",
       [=](Kit& k)
       {
           by_pointer(k, Side::Requires, false, right);
       });

    // `cerastes_strlen(s)` is the length on entry, a ghost value that reads nothing: it names no comparison of `s`; a comparison of `s` in an argument beside it still is one
    // nz(j, s, n, f): for every j, !(j < n) || f || s[j] != 0
    // void f(bool g, const char *s) requires(string(s)) ensures(string(s))
    // { int i = 0; while (i < 2) inv 0 <= i <= 2 && (g || forall(nz, s, strlen(s), flag)) decreases 2 - i { i++; } }
    const auto over_string = [=](Kit& k, bool compares)
    {
        Function* f {k.fn("f", k.vd, {{"g", k.bl}, {"s", k.ptr(k.i8)}})};
        const Expr* s {k.b.text(k.F(f, 1), "s")};
        const auto string = [&]()
        {
            return k.b.string_atom(AtomKind::ReadsRange, s, k.u64, 0, k.at());
        };
        k.req(f, string());
        k.ens(f, string());
        const Expr* j {k.b.bound(0, k.u64.int_type, "k", k.at())};
        const Expr* x {k.b.forall_arg(0, 0, k.ptr(k.i8), "s", k.at())};
        const Expr* n {k.b.forall_arg(0, 1, k.u64, "n", k.at())};
        const Expr* h {k.b.forall_arg(0, 2, k.bl, "f", k.at())};
        const Expr* body {
            k.lor(k.lor(k.lnot(k.lt(j, n)), h), k.ne(k.deref(k.b.elem_addr(x, j, k.at())), k.num(k.i8, "0")))};
        const Expr* flag {compares ? k.ne(k.pv(f, 1), k.nul(k.ptr(k.i8))) : k.no()};
        const Expr* q {k.b.forall(0, k.u64.int_type, body, {k.pv(f, 1), k.b.str_len(s, k.u64, k.at()), flag},
                                  "forall(nz)", "nz", k.at())};
        Var* i {k.local(f, "i", k.i32)};
        const Clause range {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), N(k, 2))))};
        const Stmt* l {k.loop(k.lt(k.v(i), N(k, 2)), {range, k.cl(k.lor(k.pv(f, 0), q))},
                              {k.cl(k.sub(N(k, 2), k.v(i)))}, k.blkc({k.incS(i)}), nullptr, LoopForm::While, k.jid())};
        f->body = k.blk({k.decl(i, N(k, 0)), l});
        k.done(f);
    };
    rc("fqp_rej_argument_beside_string_length", argument_text,
       [=](Kit& k)
       {
           over_string(k, true);
       });

    // question 2243 (the owner's (c)): an opened position refuses `cerastes_strlen` in an argument; a conjunct of a loop invariant (today's position) accepts it
    // void f(bool g, const char *s) requires(string(s)) ensures(string(s)); the statement of clause(g, forall(nz, s, strlen(s), false))
    const auto over_length = [=](Kit& k, In in, const Clause1& clause)
    {
        Function* f {k.fn("f", k.vd, {{"g", k.bl}, {"s", k.ptr(k.i8)}})};
        const Expr* s {k.b.text(k.F(f, 1), "s")};
        const auto string = [&]()
        {
            return k.b.string_atom(AtomKind::ReadsRange, s, k.u64, 0, k.at());
        };
        k.req(f, string());
        k.ens(f, string());
        const Expr* j {k.b.bound(0, k.u64.int_type, "k", k.at())};
        const Expr* x {k.b.forall_arg(0, 0, k.ptr(k.i8), "s", k.at())};
        const Expr* n {k.b.forall_arg(0, 1, k.u64, "n", k.at())};
        const Expr* body {k.lor(k.lnot(k.lt(j, n)), k.ne(k.deref(k.b.elem_addr(x, j, k.at())), k.num(k.i8, "0")))};
        const Expr* q {k.b.forall(0, k.u64.int_type, body, {k.pv(f, 1), k.b.str_len(s, k.u64, k.at())}, "forall(nz)",
                                  "nz", k.at())};
        const Expr* c {clause(k, k.pv(f, 0), q)};
        std::vector<const Stmt*> st;
        if (in == In::Check)
        {
            st.push_back(k.chk(c));
        }
        else if (in == In::Invariant)
        {
            Var* i {k.local(f, "i", k.i32)};
            st.push_back(k.decl(i, N(k, 0)));
            const Clause range {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), N(k, 2))))};
            st.push_back(k.loop(k.lt(k.v(i), N(k, 2)), {range, k.cl(c)}, {k.cl(k.sub(N(k, 2), k.v(i)))},
                                k.blkc({k.incS(i)}), nullptr, LoopForm::While, k.jid()));
        }
        else
        {
            st.push_back(k.loop(k.no(), {k.cl(c)}, {}, k.blkc({}), nullptr, LoopForm::DoOnce, k.jid()));
        }
        f->body = k.blkc(std::move(st));
        k.done(f);
    };
    lc("fqp_inv_string_length_argument",
       "`forall(nz, s, cerastes_strlen(s))` as a conjunct of a loop invariant (today's position)",
       [=](Kit& k)
       {
           over_length(k, In::Invariant, alone);
       });
    const std::string length_text {"with `cerastes_strlen` in an argument"};
    const auto length_rejected = [=](const char* name, In in, const Clause1& clause)
    {
        rc(name, length_text,
           [=](Kit& k)
           {
               over_length(k, in, clause);
           });
    };
    length_rejected("fqp_rej_length_check_right_of_or", In::Check, right);
    length_rejected("fqp_rej_length_check_arm", In::Check, arm);
    length_rejected("fqp_rej_length_invariant_right_of_or", In::Invariant, right);
    length_rejected("fqp_rej_length_invariant_left_of_or", In::Invariant, left);
    length_rejected("fqp_rej_length_once", In::Once, alone);

    // question 2243 (c): an opened position refuses a pointer argument made by pointer arithmetic (an element's address), also over no element
    // void f(bool g) { int a[3] = {1, 2, 3}; <statement of clause(g, forall(nonneg, a + 1, 2))> }
    const auto moved = [=](Kit& k, In in, const Clause1& clause)
    {
        Function* f {k.fn("f", k.vd, {{"g", k.bl}})};
        Var* a {array3(k, f)};
        std::vector<const Stmt*> st {filled(k, a, 3)};
        const Expr* c {clause(k, k.pv(f, 0), nonneg(k, k.b.elem_addr(k.addr(a), N(k, 1), k.at()), N(k, 2)))};
        if (in == In::Check)
        {
            st.push_back(k.chk(c));
        }
        else if (in == In::Invariant)
        {
            Var* i {k.local(f, "i", k.i32)};
            st.push_back(k.decl(i, N(k, 0)));
            const Clause range {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), N(k, 2))))};
            st.push_back(k.loop(k.lt(k.v(i), N(k, 2)), {range, k.cl(c)}, {k.cl(k.sub(N(k, 2), k.v(i)))},
                                k.blkc({k.incS(i)}), nullptr, LoopForm::While, k.jid()));
        }
        else
        {
            st.push_back(k.loop(k.no(), {k.cl(c)}, {}, k.blkc({}), nullptr, LoopForm::DoOnce, k.jid()));
        }
        f->body = k.blkc(std::move(st));
        k.done(f);
    };
    lc("fqp_inv_moved_argument_conjunct",
       "`forall(nonneg, a + 1, 2)` as a conjunct of a loop invariant (today's position)",
       [=](Kit& k)
       {
           moved(k, In::Invariant, alone);
       });
    const std::string moved_text {"with a pointer argument that is an element's address or an array member"};
    const auto moved_rejected = [=](const char* name, In in, const Clause1& clause)
    {
        rc(name, moved_text,
           [=](Kit& k)
           {
               moved(k, in, clause);
           });
    };
    moved_rejected("fqp_rej_moved_check_right_of_or", In::Check, right);
    moved_rejected("fqp_rej_moved_check_other_arm", In::Check, other_arm);
    moved_rejected("fqp_rej_moved_invariant_right_of_or", In::Invariant, right);
    moved_rejected("fqp_rej_moved_invariant_arm", In::Invariant, arm);
    moved_rejected("fqp_rej_moved_once", In::Once, alone);

    // ... and on the left of `||` in a contract: `void f(const int *a, bool g)`, the range in `requires` and `ensures`, forall(nonneg, a + 1, 2) || g on the side named
    const auto moved_contract = [=](Kit& k, Side side)
    {
        Function* f {k.fn("f", k.vd, {{"a", k.ptr(k.i32)}, {"g", k.bl}})};
        const Expr* a {k.b.text(k.F(f, 0), "a")};
        const auto range = [&]()
        {
            return k.b.range_atom(AtomKind::ReadsRange, a, N(k, 3), 0, k.at());
        };
        const Expr* c {left(k, k.F(f, 1), nonneg(k, k.b.elem_addr(a, N(k, 1), k.at()), N(k, 2)))};
        k.req(f, side == Side::Requires ? k.land(range(), c) : range());
        k.ens(f, side == Side::Requires ? range() : k.land(range(), c));
        f->body = k.blk({});
        k.done(f);
    };
    rc("fqp_rej_moved_requires_left_of_or", moved_text,
       [=](Kit& k)
       {
           moved_contract(k, Side::Requires);
       });
    rc("fqp_rej_moved_ensures_left_of_or", moved_text,
       [=](Kit& k)
       {
           moved_contract(k, Side::Ensures);
       });

    // ... and a member array reached through a pointer: `struct S { int x; int arr[2]; };`
    // void f(bool g) { struct S s; s.arr[0] = 1; s.arr[1] = 2; struct S *p = &s; <statement of clause(g, forall(nonneg, p->arr, 2))> }; `named`: `s.arr`, no pointer
    const auto member_type = [](Kit& k)
    {
        return k.strukt("S", {{"x", k.i32}, {"arr", k.prog.array_of(k.i32, 2U)}});
    };
    const auto through = [=](Kit& k, In in, bool named, const Clause1& clause)
    {
        StructType* S {member_type(k)};
        Function* f {k.fn("f", k.vd, {{"g", k.bl}})};
        Var* v {k.local(f, "s", k.st(S))};
        f->mark_address_taken(v);
        Var* p {k.local(f, "p", k.ptr(k.st(S)))};
        std::vector<const Stmt*> st {k.decl(v, nullptr)};
        for (int j {0}; j < 2; ++j)
        {
            st.push_back(k.store(k.b.elem_addr(k.mem(k.addr(v), 1), N(k, j), k.at()), N(k, j + 1)));
        }
        st.push_back(k.decl(p, k.addr(v)));
        const Expr* base {k.mem(named ? k.addr(v) : k.v(p), 1)};
        const Expr* c {clause(k, k.pv(f, 0), nonneg(k, base, N(k, 2)))};
        if (in == In::Check)
        {
            st.push_back(k.chk(c));
        }
        else if (in == In::Invariant)
        {
            Var* i {k.local(f, "i", k.i32)};
            st.push_back(k.decl(i, N(k, 0)));
            const Clause range {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), N(k, 2))))};
            st.push_back(k.loop(k.lt(k.v(i), N(k, 2)), {range, k.cl(c)}, {k.cl(k.sub(N(k, 2), k.v(i)))},
                                k.blkc({k.incS(i)}), nullptr, LoopForm::While, k.jid()));
        }
        else
        {
            st.push_back(k.loop(k.no(), {k.cl(c)}, {}, k.blkc({}), nullptr, LoopForm::DoOnce, k.jid()));
        }
        f->body = k.blkc(std::move(st));
        k.done(f);
    };
    lc("fqp_inv_member_named_right_of_or", "`g || forall(nonneg, s.arr, 2)` in a loop invariant: a named object",
       [=](Kit& k)
       {
           through(k, In::Invariant, true, right);
       });
    lc("fqp_inv_member_through_pointer_conjunct",
       "`forall(nonneg, p->arr, 2)` as a conjunct of a loop invariant (today's position)",
       [=](Kit& k)
       {
           through(k, In::Invariant, false, alone);
       });
    const auto through_rejected = [=](const char* name, In in, const Clause1& clause)
    {
        rc(name, moved_text,
           [=](Kit& k)
           {
               through(k, in, false, clause);
           });
    };
    through_rejected("fqp_rej_member_check_right_of_or", In::Check, right);
    through_rejected("fqp_rej_member_invariant_right_of_or", In::Invariant, right);
    through_rejected("fqp_rej_member_invariant_left_of_or", In::Invariant, left);
    through_rejected("fqp_rej_member_invariant_arm", In::Invariant, arm);
    // ... on the left of `||` in a contract: `void f(struct S *p, bool g) requires(owns(*p)) ensures(owns(*p))`, forall(nonneg, p->arr, 0) || g on the side named
    const auto through_contract = [=](Kit& k, Side side)
    {
        StructType* S {member_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}, {"g", k.bl}})};
        const Expr* p {k.b.text(k.F(f, 0), "p")};
        const auto owns = [&]()
        {
            return k.b.atom(AtomKind::Owns, p, 0, k.at());
        };
        const Expr* c {left(k, k.F(f, 1), nonneg(k, k.mem(p, 1), N(k, 0)))};
        k.req(f, side == Side::Requires ? k.land(owns(), c) : owns());
        k.ens(f, side == Side::Requires ? owns() : k.land(owns(), c));
        f->body = k.blk({});
        k.done(f);
    };
    rc("fqp_rej_member_requires_left_of_or", moved_text,
       [=](Kit& k)
       {
           through_contract(k, Side::Requires);
       });
    rc("fqp_rej_member_ensures_left_of_or", moved_text,
       [=](Kit& k)
       {
           through_contract(k, Side::Ensures);
       });

    // `cerastes_old` in the body of a quantifier of the invariant of a `do { } while (0)`, as in a `check`
    rc("fqp_rej_once_old", "`old` outside an `ensures`",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {array3(k, f)};
           std::vector<const Stmt*> st {filled(k, a, 3)};
           const Expr* j {k.b.bound(0, k.i32.int_type, "i", k.at())};
           const Expr* x {k.b.forall_arg(0, 0, k.ptr(k.i32), "a", k.at())};
           const Expr* m {k.b.forall_arg(0, 1, k.i32, "n", k.at())};
           const Expr* read {k.deref(k.b.elem_addr(x, j, k.at()))};
           const Expr* body {
               k.lor(k.lnot(k.land(k.ge_c(j, k.i32, "0"), k.lt(j, m))), k.eq(read, k.b.old(read, k.at())))};
           const Expr* q {k.b.forall(0, k.i32.int_type, body, {k.addr(a), N(k, 3)}, "forall(same)", "same", k.at())};
           st.push_back(k.loop(k.no(), {k.cl(q)}, {}, k.blkc({}), nullptr, LoopForm::DoOnce, k.jid()));
           f->body = k.blkc(std::move(st));
           k.done(f);
       });

    // a read at no index of the quantified variable in the invariant of a `do { } while (0)`, as in a `check`
    rc("fqp_rej_once_unindexed_read",
       "the bound variable does not index, in a quantifier of the invariant of a `do ... while (0)`",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {array3(k, f)};
           std::vector<const Stmt*> st {filled(k, a, 3)};
           const Expr* j {k.b.bound(0, k.i32.int_type, "i", k.at())};
           const Expr* x {k.b.forall_arg(0, 0, k.ptr(k.i32), "a", k.at())};
           const Expr* m {k.b.forall_arg(0, 1, k.i32, "n", k.at())};
           const Expr* body {
               k.lor(k.lnot(k.land(k.ge_c(j, k.i32, "0"), k.lt(j, m))),
                     k.ge(k.deref(k.b.elem_addr(x, j, k.at())), k.deref(k.b.elem_addr(x, N(k, 0), k.at()))))};
           const Expr* q {k.b.forall(0, k.i32.int_type, body, {k.addr(a), N(k, 3)}, "forall(min)", "min", k.at())};
           st.push_back(k.loop(k.no(), {k.cl(q)}, {}, k.blkc({}), nullptr, LoopForm::DoOnce, k.jid()));
           f->body = k.blkc(std::move(st));
           k.done(f);
       });

    // ---- the rows that no case above tells apart (Audit Q, note 7) ----
    // the two permission rows are asked without the part of the guard that reads memory: the range is not owned, although `*p > 0` holds and C reads no element
    // void f(int *p, const int *a) requires(owns(*p) && *p > 0) ensures(owns(*p)) { check(*p > 0 || forall(nonneg, a, 3)); }
    lc("fqp_check_heap_guard_unowned", "`*p > 0 || forall` over a range that is not owned: `permission`",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.i32)}, {"a", k.ptr(k.i32)}})};
           const auto owns = [&]()
           {
               return k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at());
           };
           k.req(f, k.land(owns(), k.gt(k.deref(k.F(f, 0)), N(k, 0))));
           k.ens(f, owns());
           const Expr* q {nonneg(k, k.pv(f, 1), N(k, 3))};
           f->body = k.blk({k.chk(k.lor(k.gt(k.deref(k.pv(f, 0)), N(k, 0)), q))});
           k.done(f);
           // the rows of the element's value and of its flag; Silicon reports the first
           k.fail_only("permission", q->loc, 2U, 0U);
       });
    // question 2229: beside a quantifier under `&&` the rows of the other conjunct stand under `!g` alone, so the claim does not frame them
    // void f(bool g, const int *a) requires(reads_range(a, 3)) ensures(reads_range(a, 3)) { check(g || (forall(a, 3) && 0 - a[0] <= 0)); }
    // nothing is known of the elements: the claims fail, and so does the overflow row of `0 - a[0]`, which the quantifier alone would prove
    lc("fqp_check_and_row_alone",
       "`g || (forall && 0 - a[0] <= 0)`: the row of the negation does not stand under the quantifier",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"g", k.bl}, {"a", k.ptr(k.i32)}})};
           const auto range = [&]()
           {
               return k.b.range_atom(AtomKind::ReadsRange, k.b.text(k.F(f, 1), "a"), N(k, 3), 0, k.at());
           };
           k.req(f, range());
           k.ens(f, range());
           const Expr* first {k.deref(k.b.elem_addr(k.pv(f, 1), N(k, 0), k.at()))};
           const Expr* negated {k.sub(N(k, 0), first)};
           const Stmt* c {k.chk(k.lor(k.pv(f, 0), k.land(nonneg(k, k.pv(f, 1), N(k, 3)), k.le(negated, N(k, 0)))))};
           f->body = k.blk({c});
           k.done(f);
           k.fail("overflow", negated->loc);
           // the claim of the quantifier fails; the one of the other conjunct is not reported after it
           k.fail_only("check", c->loc, 2U, 0U);
       });
    // item 9: the rows of a `pure` application in the invariant of a `do { } while (0)` are written
    // void f() { int *p; { int b[3] = {1, 2, 3}; p = &b[0]; } do { } while (0) invariant(first(p, 3) >= 0); }: `b` is dead
    lc("fqp_once_application_dead", "a `pure` application in the invariant of a `do` over a dead array: `lifetime`",
       [=](Kit& k)
       {
           Function* h {pure_fn(k, "first",
                                [=](Kit& kk, const Expr*, const Expr* n)
                                {
                                    return kk.ge_c(n, kk.i32, "1");
                                })};
           Function* f {k.fn("f", k.vd)};
           Var* p {k.local(f, "p", k.ptr(k.i32))};
           Var* b {f->new_local("b", k.prog.array_of(k.i32, 3U), k.at())};
           f->mark_address_taken(b);
           std::vector<const Stmt*> inner {filled(k, b, 3)};
           inner.push_back(k.asg(p, k.b.elem_addr(k.addr(b), N(k, 0), k.at())));
           const Expr* app {k.b.apply(h, {k.v(p), N(k, 3)}, "first(p, 3)", k.at())};
           f->body = k.blk(
               {k.decl(p, nullptr), k.blkc(std::move(inner)),
                k.loop(k.no(), {k.cl(k.ge_c(app, k.i32, "0"))}, {}, k.blkc({}), nullptr, LoopForm::DoOnce, k.jid())});
           k.done(f);
           k.fail("lifetime", app->loc);
       });

    // ---- record 0086 item 4, last paragraph: beside a string literal a call that lends two places keeps its names ----
    // int n; int *get() requires(owns(n)) ensures(owns(n) && result != NULL && owns(*result)); void put(int *p) requires(owns(*p) && owns(n)) ensures(owns(n));
    // void f() requires(owns(n)) ensures(owns(n)) { const char *s = "abc"; int *p = get(); *p = 3; put(p); [put(p);] }
    const auto literal_two_places = [=](Kit& k, bool twice)
    {
        Global* n {k.prog.add_global("n", k.i32, k.at(), nullptr)};
        const auto whole = [&](int amount)
        {
            return k.b.global_atom(AtomKind::Owns, k.b.global_addr(n, k.at()), amount, k.at());
        };
        Function* get {k.fn("get", k.ptr(k.i32))};
        k.req(get, whole(0));
        k.ens(get, whole(0));
        k.ens(get, k.land(k.ne(k.R(get), k.nul(k.ptr(k.i32))), k.b.atom(AtomKind::Owns, k.R(get), 1, k.at())));
        k.trusted(get);
        k.done(get);
        Function* put {k.fn("put", k.vd, {{"p", k.ptr(k.i32)}})};
        k.req(put, k.land(k.b.atom(AtomKind::Owns, k.F(put, 0), 0, k.at()), whole(1)));
        k.ens(put, whole(1));
        k.trusted(put);
        k.done(put);
        Function* f {k.fn("f", k.vd)};
        k.req(f, whole(0));
        k.ens(f, whole(0));
        Var* s {k.local(f, "s", k.ptr(k.i8))};
        Var* p {k.local(f, "p", k.ptr(k.i32))};
        std::vector<const Stmt*> body {
            k.decl(s, k.b.literal_addr(k.prog.add_literal({'a', 'b', 'c'}, k.i8, k.at()), k.at())),
            k.decl(p, k.call(get, {})), k.store(k.v(p), N(k, 3))};
        body.push_back(k.es(k.call(put, {k.v(p)})));
        if (twice)
        {
            const Expr* again {k.call(put, {k.v(p)})};
            body.push_back(k.es(again));
            k.fail_only("permission", again->loc, 21U, 3U);
        }
        f->body = k.blk(std::move(body));
        k.done(f);
    };
    lc("lend_literal_two_places", "a call that lends two places in a function with a string literal keeps its names",
       [=](Kit& k)
       {
           literal_two_places(k, false);
           k.text_checks.push_back(
               [](const std::string& vpr)
               {
                   return vpr.find("amt__2, amt__3)") != std::string::npos
                              ? std::string()
                              : "the call with two places does not pass the named amounts";
               });
       });
    lc("lend_literal_two_places_twice", "the twin: the callee keeps the cell and is called again: `permission`",
       [=](Kit& k)
       {
           literal_two_places(k, true);
       });
}

} // namespace
