// (included by selftest.cpp) M4.5e3 session 4, Part F3 (record 0082 items 5 and 7): a named global array that is not `const` as the pointer argument of a quantifier and
// of a `pure` application in a `requires` and an `ensures`.  Each program that verifies has a twin that fails at its own row; `rc` is check_program's refusal.
namespace {

void define_fqg_cases()
{
    const auto N = [](Kit& k, int v)
    {
        return k.num(k.i32, std::to_string(v));
    };
    const auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    const auto in = [=](Kit& k, const Expr* i, const Expr* n)
    {
        return k.land(k.ge_c(i, k.i32, "0"), k.lt(i, n));
    };
    // the array itself, as the argument (its address, of a pointer-to-array type)
    const auto arr = [](Kit& k, Global* g)
    {
        return k.b.text(k.b.global_addr(g, k.at()), g->c_name);
    };
    const auto el = [=](Kit& k, const Expr* base, int j)
    {
        return k.b.elem_addr(base, N(k, j), k.at());
    };
    // `cerastes_forall(all, a, count)` with the body `0 <= i && i < count` implies `pred(a, i)`; the parameter of `all` for `a` is a pointer to the array's element
    using Pred = std::function<const Expr*(Kit&, const Expr* x, const Expr* i)>;
    const auto over = [=](Kit& k, const Expr* a, int count, const Pred& pred)
    {
        const Expr* i {k.b.bound(0, k.i32.int_type, "i", k.at())};
        const Type& t {a->type};
        const Expr* x {
            k.b.forall_arg(0, 0, t.is_ptr() && t.pointee->is_array() ? k.ptr(*t.pointee->element) : t, "a", k.at())};
        const Expr* n {k.b.forall_arg(0, 1, k.i32, "n", k.at())};
        const Expr* body {k.lor(k.lnot(in(k, i, n)), pred(k, x, i))};
        return k.b.forall(0, k.i32.int_type, body, {a, N(k, count)}, "forall(all)", "all", k.at());
    };
    // `a[i] >= 0`
    const Pred nonneg {[](Kit& k, const Expr* x, const Expr* i)
                       {
                           return k.ge_c(k.deref(k.b.elem_addr(x, i, k.at())), k.i32, "0");
                       }};
    // `a[i].m >= 0` for the member `m`
    const auto member = [](int m) -> Pred
    {
        return [=](Kit& k, const Expr* x, const Expr* i)
        {
            return k.ge_c(k.deref(k.mem(k.b.elem_addr(x, i, k.at()), m)), k.i32, "0");
        };
    };
    const auto pair_type = [](Kit& k)
    {
        return k.strukt("P", {{"x", k.i32}, {"y", k.i32}});
    };
    const auto ints = [](Kit& k, const char* name, unsigned long long count = 3U)
    {
        return k.prog.add_global(name, k.prog.array_of(k.i32, count), k.at(), nullptr);
    };
    const auto structs = [=](Kit& k, const char* name, const StructType* S)
    {
        return k.prog.add_global(name, k.prog.array_of(k.st(S), 3U), k.at(), nullptr);
    };
    const auto owns = [=](Kit& k, Global* g, int amount)
    {
        return k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), amount, k.at());
    };
    const auto reads = [=](Kit& k, Global* g, int amount)
    {
        return k.b.global_atom(AtomKind::Reads, k.b.global_addr(g, k.at()), amount, k.at());
    };
    // `void f() requires(pre) ensures(post) { body; return; }`, returning the `return`, where a postcondition is reported
    const auto fun = [](Kit& k, const char* name, const Expr* pre, const Expr* post, std::vector<const Stmt*> body)
    {
        Function* f {k.fn(name, k.vd)};
        k.req(f, pre);
        if (post != nullptr)
        {
            k.ens(f, post);
        }
        const Stmt* r {k.ret(nullptr)};
        body.push_back(r);
        f->body = k.blk(std::move(body));
        k.done(f);
        return r;
    };

    // ---- the worst case first: a formal numbered 0 beside the first global (record 0082 item 5: the ghost's root is the root's node, never a number) ----
    // `void f(const int *p) requires(reads_range(p, 3) && reads(g) && all(p)) ensures(reads_range(p, 3) && reads(g) && all(g))`, and the mirror
    const auto formal = [=](Kit& k, bool claim_global, bool from_global)
    {
        Global* g {ints(k, "g")};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.i32)}})};
        const auto pre_atoms = [&]()
        {
            return k.land(k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), N(k, 3), 0, k.at()), reads(k, g, 1));
        };
        const auto q = [&](bool global)
        {
            return over(k, global ? arr(k, g) : fx(k, f, 0), 3, nonneg);
        };
        k.req(f, k.land(pre_atoms(), q(from_global)));
        k.ens(f, k.land(pre_atoms(), q(claim_global)));
        const Stmt* r {k.ret(nullptr)};
        f->body = k.blk({r});
        k.done(f);
        if (claim_global != from_global)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqg_not_formal_zero", "the fact over the global is claimed from the fact over g: verified",
       [=](Kit& k)
       {
           formal(k, true, true);
       });
    lc("fqg_not_formal_zero_fail", "a fact over the parameter 0 does not give the global (one ghost per root)",
       [=](Kit& k)
       {
           formal(k, true, false);
       });
    lc("fqg_formal_beside_global", "the fact over the parameter is claimed from the fact over the parameter: verified",
       [=](Kit& k)
       {
           formal(k, false, false);
       });
    lc("fqg_formal_beside_global_fail",
       "a fact over the global does not give the parameter: no fact (c) between a global and a formal",
       [=](Kit& k)
       {
           formal(k, false, true);
       });

    // ---- two globals ----
    const auto two = [=](Kit& k, bool same)
    {
        Global* g {ints(k, "g")};
        Global* h {ints(k, "h")};
        const Expr* pre {k.land(k.land(reads(k, g, 0), reads(k, h, 1)), over(k, arr(k, g), 3, nonneg))};
        const Expr* post {k.land(k.land(reads(k, g, 0), reads(k, h, 1)), over(k, arr(k, same ? g : h), 3, nonneg))};
        const Stmt* r {fun(k, "f", pre, post, {})};
        if (!same)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqg_two_globals", "the fact over g is claimed again over g: verified",
       [=](Kit& k)
       {
           two(k, true);
       });
    lc("fqg_two_globals_fail", "a fact over g gives nothing over h",
       [=](Kit& k)
       {
           two(k, false);
       });

    // ---- what `reads(g)` keeps, and what a write does not ----
    lc("fqg_keep_reads", "under reads(g) the fact over g holds again at the return",
       [=](Kit& k)
       {
           Global* g {ints(k, "g")};
           fun(k, "f", k.land(reads(k, g, 0), over(k, arr(k, g), 3, nonneg)),
               k.land(reads(k, g, 0), over(k, arr(k, g), 3, nonneg)), {});
       });
    const auto written = [=](Kit& k, int v)
    {
        Global* g {ints(k, "g")};
        const Stmt* r {fun(k, "f", k.land(owns(k, g, 0), over(k, arr(k, g), 3, nonneg)),
                           k.land(owns(k, g, 0), over(k, arr(k, g), 3, nonneg)),
                           {k.store(el(k, arr(k, g), 1), N(k, v))})};
        if (v < 0)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqg_written", "owns(g), a write of 5: the fact still holds",
       [=](Kit& k)
       {
           written(k, 5);
       });
    lc("fqg_written_fail", "owns(g), a write of -1: the fact is gone",
       [=](Kit& k)
       {
           written(k, -1);
       });
    const auto filled = [=](Kit& k, int last)
    {
        Global* g {ints(k, "g")};
        const Stmt* r {fun(k, "f", owns(k, g, 0), k.land(owns(k, g, 0), over(k, arr(k, g), 3, nonneg)),
                           {k.store(el(k, arr(k, g), 0), N(k, 1)), k.store(el(k, arr(k, g), 1), N(k, 1)),
                            k.store(el(k, arr(k, g), 2), N(k, last))})};
        if (last < 0)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqg_ensures_filled", "the fill of three elements gives the ensures over g",
       [=](Kit& k)
       {
           filled(k, 1);
       });
    lc("fqg_ensures_filled_fail", "the third element is -1",
       [=](Kit& k)
       {
           filled(k, -1);
       });
    // `old(a[i])` under the binder: the entry value of the global
    const auto kept = [=](Kit& k, bool write)
    {
        Global* g {ints(k, "g")};
        const Expr* q {over(k, arr(k, g), 3,
                            [](Kit& kk, const Expr* x, const Expr* i)
                            {
                                const Expr* e {kk.deref(kk.b.elem_addr(x, i, kk.at()))};
                                return kk.eq(e, kk.old(e));
                            })};
        std::vector<const Stmt*> body;
        if (write)
        {
            body.push_back(k.store(el(k, arr(k, g), 1), N(k, 5)));
        }
        const Stmt* r {fun(k, "f", owns(k, g, 0), k.land(owns(k, g, 0), q), body)};
        if (write)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqg_old", "nothing is written: every element keeps its entry value",
       [=](Kit& k)
       {
           kept(k, false);
       });
    lc("fqg_old_fail", "one element is written",
       [=](Kit& k)
       {
           kept(k, true);
       });

    // ---- a caller owes the callee's quantified requires ----
    const auto called = [=](Kit& k, int last)
    {
        Global* g {ints(k, "g")};
        const Expr* pre {k.land(owns(k, g, 0), over(k, arr(k, g), 3, nonneg))};
        Function* f {k.fn("f", k.vd)};
        k.req(f, pre);
        k.ens(f, owns(k, g, 0));
        f->body = k.blk({});
        k.done(f);
        Function* c {k.fn("c", k.vd)};
        k.req(c, owns(k, g, 0));
        k.ens(c, owns(k, g, 0));
        const Expr* call {k.call(f, {})};
        c->body = k.blk({k.store(el(k, arr(k, g), 0), N(k, 1)), k.store(el(k, arr(k, g), 1), N(k, 1)),
                         k.store(el(k, arr(k, g), 2), N(k, last)), k.es(call)});
        k.done(c);
        if (last < 0)
        {
            k.fail("precondition", call->loc);
        }
    };
    lc("fqg_requires_call", "the caller fills g and calls: the requires over g holds",
       [=](Kit& k)
       {
           called(k, 1);
       });
    lc("fqg_requires_call_fail", "the caller leaves a negative element",
       [=](Kit& k)
       {
           called(k, -1);
       });

    // ---- no atom, and past the declared bound ----
    lc("fqg_no_atom_fail", "a quantified requires over g with no owns(g) or reads(g): the elements are not held",
       [=](Kit& k)
       {
           Global* g {ints(k, "g")};
           const Expr* q {over(k, arr(k, g), 3, nonneg)};
           fun(k, "f", q, nullptr, {});
           k.fail("permission", q->loc);
       });
    const auto bound = [=](Kit& k, int count)
    {
        Global* g {ints(k, "g")};
        const Expr* q {over(k, arr(k, g), count, nonneg)};
        fun(k, "f", k.land(reads(k, g, 0), q), nullptr, {});
        if (count > 3)
        {
            k.fail("permission", q->loc);
        }
    };
    lc("fqg_count_three", "a count of 3 over int g[3]",
       [=](Kit& k)
       {
           bound(k, 3);
       });
    lc("fqg_count_four_fail", "a count of 4 over int g[3]: the fourth element is not held",
       [=](Kit& k)
       {
           bound(k, 4);
       });

    // ---- a global array of structures: one ghost for each leaf ----
    const auto leaf = [=](Kit& k, bool other)
    {
        const StructType* P {pair_type(k)};
        Global* g {structs(k, "g", P)};
        const Stmt* r {fun(k, "f", k.land(reads(k, g, 0), over(k, arr(k, g), 3, member(0))),
                           k.land(reads(k, g, 0), over(k, arr(k, g), 3, member(other ? 1 : 0))), {})};
        if (other)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqg_struct_leaf", "the fact over g[i].x is claimed again",
       [=](Kit& k)
       {
           leaf(k, false);
       });
    lc("fqg_struct_leaf_fail", "a fact over g[i].x gives nothing over g[i].y",
       [=](Kit& k)
       {
           leaf(k, true);
       });
    const auto two_structs = [=](Kit& k, bool same)
    {
        const StructType* P {pair_type(k)};
        Global* g {structs(k, "g", P)};
        Global* h {structs(k, "h", P)};
        const Expr* pre {k.land(k.land(reads(k, g, 0), reads(k, h, 1)), over(k, arr(k, g), 3, member(0)))};
        const Expr* post {k.land(k.land(reads(k, g, 0), reads(k, h, 1)), over(k, arr(k, same ? g : h), 3, member(0)))};
        const Stmt* r {fun(k, "f", pre, post, {})};
        if (!same)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqg_struct_two_globals", "the fact over g[i].x is claimed again over g",
       [=](Kit& k)
       {
           two_structs(k, true);
       });
    lc("fqg_struct_two_globals_fail", "a fact over g[i].x gives nothing over h[i].x",
       [=](Kit& k)
       {
           two_structs(k, false);
       });
    const auto struct_fill = [=](Kit& k, int last)
    {
        const StructType* P {pair_type(k)};
        Global* g {structs(k, "g", P)};
        std::vector<const Stmt*> body;
        for (int j {0}; j < 3; ++j)
        {
            body.push_back(k.store(k.mem(el(k, arr(k, g), j), 0), N(k, 1)));
            body.push_back(k.store(k.mem(el(k, arr(k, g), j), 1), N(k, j == 2 ? last : 1)));
        }
        const Stmt* r {fun(
            k, "f", owns(k, g, 0),
            k.land(owns(k, g, 0), k.land(over(k, arr(k, g), 3, member(0)), over(k, arr(k, g), 3, member(1)))), body)};
        if (last < 0)
        {
            // the clause over `.y` is the second of the two at the `return`
            k.fail_only("postcondition", r->loc, 2U, 1U);
        }
    };
    lc("fqg_struct_filled", "the fill of both members gives both clauses",
       [=](Kit& k)
       {
           struct_fill(k, 1);
       });
    lc("fqg_struct_filled_fail", "g[2].y is -1",
       [=](Kit& k)
       {
           struct_fill(k, -1);
       });
    // a member read the binder does not index, beside the class read
    const auto fixed = [=](Kit& k, int claimed)
    {
        const StructType* P {pair_type(k)};
        Global* g {structs(k, "g", P)};
        const auto below = [=](int j) -> Pred
        {
            return [=](Kit& kk, const Expr* x, const Expr* i)
            {
                return kk.le(kk.deref(kk.mem(kk.b.elem_addr(x, i, kk.at()), 0)),
                             kk.deref(kk.mem(kk.b.elem_addr(x, N(kk, j), kk.at()), 0)));
            };
        };
        const Stmt* r {fun(k, "f", k.land(reads(k, g, 0), over(k, arr(k, g), 3, below(2))),
                           k.land(reads(k, g, 0), over(k, arr(k, g), 3, below(claimed))), {})};
        if (claimed != 2)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqg_struct_unindexed", "g[i].x <= g[2].x is claimed again",
       [=](Kit& k)
       {
           fixed(k, 2);
       });
    lc("fqg_struct_unindexed_fail", "g[i].x <= g[2].x does not give g[i].x <= g[0].x",
       [=](Kit& k)
       {
           fixed(k, 0);
       });

    // ---- an application of a `pure` function ----
    // `pure int last(const int *a, int n) requires(1 <= n && reads_range(a, n)) { return a[n - 1]; }`
    const auto last_fn = [=](Kit& k)
    {
        Function* h {k.fn("last", k.i32, {{"a", k.ptr(k.i32)}, {"n", k.i32}})};
        h->pure = true;
        k.req(h, k.land(k.ge_c(fx(k, h, 1), k.i32, "1"),
                        k.b.range_atom(AtomKind::ReadsRange, fx(k, h, 0), fx(k, h, 1), 0, k.at())));
        h->pure_body = k.deref(k.b.elem_addr(k.F(h, 0), k.sub(fx(k, h, 1), N(k, 1)), k.at()));
        k.done(h);
        return h;
    };
    const auto last_of = [=](Kit& k, const Function* h, const Expr* a)
    {
        return k.b.apply(h, {a, N(k, 3)}, "last(g, 3)", k.at());
    };
    const auto app_call = [=](Kit& k, int value)
    {
        Function* h {last_fn(k)};
        Global* g {ints(k, "g")};
        Function* f {k.fn("f", k.vd)};
        k.req(f, k.land(reads(k, g, 0), k.eq(last_of(k, h, arr(k, g)), N(k, 7))));
        k.ens(f, reads(k, g, 0));
        f->body = k.blk({});
        k.done(f);
        Function* c {k.fn("c", k.vd)};
        k.req(c, owns(k, g, 0));
        k.ens(c, owns(k, g, 0));
        const Expr* call {k.call(f, {})};
        c->body = k.blk({k.store(el(k, arr(k, g), 0), N(k, 7)), k.store(el(k, arr(k, g), 1), N(k, 7)),
                         k.store(el(k, arr(k, g), 2), N(k, value)), k.es(call)});
        k.done(c);
        if (value != 7)
        {
            k.fail("precondition", call->loc);
        }
    };
    lc("fqg_app_requires", "last(g, 3) == 7 in a requires, the caller writes 7",
       [=](Kit& k)
       {
           app_call(k, 7);
       });
    lc("fqg_app_requires_fail", "the caller writes 6 at the last element",
       [=](Kit& k)
       {
           app_call(k, 6);
       });
    const auto app_post = [=](Kit& k, int value)
    {
        Function* h {last_fn(k)};
        Global* g {ints(k, "g")};
        const Stmt* r {fun(k, "f", owns(k, g, 0), k.land(owns(k, g, 0), k.eq(last_of(k, h, arr(k, g)), N(k, 7))),
                           {k.store(el(k, arr(k, g), 2), N(k, value))})};
        if (value != 7)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqg_app_ensures", "the last element is written 7 and the ensures applies last to g",
       [=](Kit& k)
       {
           app_post(k, 7);
       });
    lc("fqg_app_ensures_fail", "the last element is written 6",
       [=](Kit& k)
       {
           app_post(k, 6);
       });
    lc("fqg_app_no_atom_fail", "last(g, 3) with no atom on g: the application reads g[0..3) without owning it",
       [=](Kit& k)
       {
           Function* h {last_fn(k)};
           Global* g {ints(k, "g")};
           const Expr* ap {last_of(k, h, arr(k, g))};
           fun(k, "f", k.eq(ap, N(k, 7)), nullptr, {});
           k.fail("permission", ap->loc);
       });

    // ---- record 0082 item 10: a quantified `requires` clause of the callee at the array ----
    // `pure int first(const int *a) requires(reads_range(a, 3) && all(a)) { return a[0]; }`, the clause over `a`; the two other forms are refused at the application
    enum class Clause3
    {
        Bare,
        Offset,
        Deref,
    };
    const auto first_fn = [=](Kit& k, Clause3 form)
    {
        Function* h {k.fn("first", k.i32, {{"a", k.ptr(k.i32)}})};
        h->pure = true;
        const Expr* arg {form == Clause3::Offset ? el(k, fx(k, h, 0), 1) : fx(k, h, 0)};
        const Pred pred {[=](Kit& kk, const Expr* x, const Expr* i) -> const Expr*
                         {
                             const Expr* at_i {kk.deref(kk.b.elem_addr(x, i, kk.at()))};
                             if (form == Clause3::Deref)
                             {
                                 return kk.ge(at_i, kk.deref(x));
                             }
                             return kk.ge_c(at_i, kk.i32, "0");
                         }};
        k.req(h, k.land(k.b.range_atom(AtomKind::ReadsRange, fx(k, h, 0), N(k, 3), 0, k.at()),
                        over(k, arg, form == Clause3::Offset ? 2 : 3, pred)));
        h->pure_body = k.deref(k.b.elem_addr(k.F(h, 0), N(k, 0), k.at()));
        k.done(h);
        return h;
    };
    const auto first_of = [=](Kit& k, const Function* h, Global* g)
    {
        return k.b.apply(h, {arr(k, g)}, "first(g)", k.at());
    };
    lc("fqg_app_quantified", "the requires over g gives the callee's quantified clause, and first(g) is not negative",
       [=](Kit& k)
       {
           Function* h {first_fn(k, Clause3::Bare)};
           Global* g {ints(k, "g")};
           const Expr* ap {first_of(k, h, g)};
           fun(k, "f", k.land(reads(k, g, 0), over(k, arr(k, g), 3, nonneg)),
               k.land(reads(k, g, 0), k.ge_c(ap, k.i32, "0")), {});
       });
    // nothing else is wrong here: with no row for the callee's clause in `f__wf` this contract would verify
    lc("fqg_app_quantified_no_fact_fail", "first(g) in a requires that states nothing about the elements of g",
       [=](Kit& k)
       {
           Function* h {first_fn(k, Clause3::Bare)};
           Global* g {ints(k, "g")};
           const Expr* ap {first_of(k, h, g)};
           fun(k, "f", k.land(reads(k, g, 0), k.ge_c(ap, k.i32, "0")), nullptr, {});
           // the application's rows: its range atom's four, then the quantified clause
           k.fail_only("precondition", ap->loc, 5U, 4U);
       });
    // the same in an `ensures`, after the clause over g in that `ensures`, or without it
    const auto quantified_post = [=](Kit& k, bool stated)
    {
        Function* h {first_fn(k, Clause3::Bare)};
        Global* g {ints(k, "g")};
        const Expr* ap {first_of(k, h, g)};
        const Expr* held {stated ? k.land(owns(k, g, 0), over(k, arr(k, g), 3, nonneg)) : owns(k, g, 0)};
        fun(k, "f", owns(k, g, 0), k.land(held, k.ge_c(ap, k.i32, "0")),
            {k.store(el(k, arr(k, g), 0), N(k, 1)), k.store(el(k, arr(k, g), 1), N(k, 1)),
             k.store(el(k, arr(k, g), 2), N(k, 1))});
        if (!stated)
        {
            k.fail_only("precondition", ap->loc, 5U, 4U);
        }
    };
    lc("fqg_app_quantified_ensures", "the ensures states the clause over g and then applies first to g",
       [=](Kit& k)
       {
           quantified_post(k, true);
       });
    // the body is right: only the row for the callee's clause in `f__wf` fails
    lc("fqg_app_quantified_ensures_fail", "first(g) in an ensures that states nothing about the elements of g",
       [=](Kit& k)
       {
           quantified_post(k, false);
       });

    // ---- check_program's refusals ----
    const char* const quantifier_text {
        "a global array as the argument of a quantifier in a contract that is not taken here"};
    const char* const application_text {"is not a parameter of the function"};
    // the clause in the `requires` of a `pure` function
    rc("fqg_rej_pure_requires", quantifier_text,
       [=](Kit& k)
       {
           Global* g {ints(k, "g")};
           Function* h {k.fn("h", k.i32)};
           h->pure = true;
           k.req(h, over(k, arr(k, g), 3, nonneg));
           h->pure_body = N(k, 0);
           k.done(h);
       });
    rc("fqg_rej_pure_requires_application", application_text,
       [=](Kit& k)
       {
           Function* l {last_fn(k)};
           Global* g {ints(k, "g")};
           Function* h {k.fn("h", k.i32)};
           h->pure = true;
           k.req(h, k.eq(last_of(k, l, arr(k, g)), N(k, 0)));
           h->pure_body = N(k, 0);
           k.done(h);
       });
    rc("fqg_rej_pure_body_application", application_text,
       [=](Kit& k)
       {
           Function* l {last_fn(k)};
           Global* g {ints(k, "g")};
           Function* h {k.fn("h", k.i32)};
           h->pure = true;
           h->pure_body = last_of(k, l, arr(k, g));
           k.done(h);
       });
    // the roots that `array_argument` does not name
    const auto refused_argument =
        [=](const char* name, const char* text, const std::function<const Expr*(Kit&, Function*)>& argument, int count)
    {
        rc(name, text,
           [=](Kit& k)
           {
               Function* f {k.fn("f", k.vd)};
               k.req(f, over(k, argument(k, f), count, nonneg));
               f->body = k.blk({});
               k.done(f);
           });
    };
    refused_argument(
        "fqg_rej_read_only", quantifier_text,
        [=](Kit& k, Function*)
        {
            Global* g {ints(k, "g")};
            g->read_only = true;
            return arr(k, g);
        },
        3);
    refused_argument(
        "fqg_rej_static_local", quantifier_text,
        [=](Kit& k, Function* f)
        {
            Global* g {k.prog.add_global("s", k.prog.array_of(k.i32, 3U), k.at(), f)};
            return arr(k, g);
        },
        3);
    refused_argument(
        "fqg_rej_offset", quantifier_text,
        [=](Kit& k, Function*)
        {
            return el(k, arr(k, ints(k, "g")), 1);
        },
        2);
    // `&g[0]` is not `g`: only the decay of the array is the array
    refused_argument(
        "fqg_rej_first_element", quantifier_text,
        [=](Kit& k, Function*)
        {
            return el(k, arr(k, ints(k, "g")), 0);
        },
        3);
    rc("fqg_rej_deref", "`*p` in the body of a quantifier of an array argument",
       [=](Kit& k)
       {
           Global* g {ints(k, "g")};
           Function* f {k.fn("f", k.vd)};
           const Expr* q {over(k, arr(k, g), 3,
                               [](Kit& kk, const Expr* x, const Expr* i)
                               {
                                   return kk.ge(kk.deref(kk.b.elem_addr(x, i, kk.at())), kk.deref(x));
                               })};
           k.req(f, k.land(reads(k, g, 0), q));
           f->body = k.blk({});
           k.done(f);
       });
    const auto refused_application = [=](const char* name, const char* text,
                                         const std::function<const Expr*(Kit&, Global*)>& argument, bool read_only)
    {
        rc(name, text,
           [=](Kit& k)
           {
               Function* l {last_fn(k)};
               Global* g {ints(k, "g")};
               g->read_only = read_only;
               Function* f {k.fn("f", k.vd)};
               k.req(f, k.eq(last_of(k, l, argument(k, g)), N(k, 0)));
               f->body = k.blk({});
               k.done(f);
           });
    };
    refused_application(
        "fqg_rej_application_first_element", application_text,
        [=](Kit& k, Global* g)
        {
            return el(k, arr(k, g), 0);
        },
        false);
    refused_application(
        "fqg_rej_application_read_only", application_text,
        [=](Kit& k, Global* g)
        {
            return arr(k, g);
        },
        true);
    // record 0082 item 10: a clause of the callee that does not take the parameter by itself, or reads it at an index without the bound variable
    const auto refused_clause = [=](const char* name, const char* text, Clause3 form)
    {
        rc(name, text,
           [=](Kit& k)
           {
               Function* h {first_fn(k, form)};
               Global* g {ints(k, "g")};
               const Expr* ap {first_of(k, h, g)};
               fun(k, "f", k.land(reads(k, g, 0), k.eq(ap, N(k, 0))), nullptr, {});
           });
    };
    refused_clause("fqg_rej_application_quantified_offset", "takes that parameter otherwise than by itself",
                   Clause3::Offset);
    refused_clause("fqg_rej_application_quantified_deref", "a quantified clause of the callee reads it",
                   Clause3::Deref);
    // a getter takes no whole array
    rc("fqg_rej_application_getter", application_text,
       [=](Kit& k)
       {
           const Type ip {k.ptr(k.i32)};
           Global* g {ints(k, "g")};
           Function* P {pred_make(k, "cell", ip)};
           Function* h {k.fn("get", k.i32, {{"h", ip}})};
           h->pure = true;
           k.req(h, pred_inst(k, P, k.F(h, 0)));
           h->pure_body = k.b.unfolding(pred_inst(k, P, k.F(h, 0)), N(k, 1), "get(h)", k.at());
           k.done(h);
           Function* f {k.fn("f", k.vd)};
           const Expr* ap {k.b.apply(h, {arr(k, g)}, "get(g)", k.at())};
           k.req(f, k.eq(ap, N(k, 1)));
           f->body = k.blk({});
           k.done(f);
       });
}

} // namespace
