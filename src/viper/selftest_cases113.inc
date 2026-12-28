// (included by selftest.cpp) M4.5e3 session 4, Part F3 (record 0082 items 5 and 7): a named global array that is not `const` as the pointer argument of a quantifier and
// of a `pure` application in a `requires` and an `ensures` (`fqg_*`), and Part F2 (items 6 and 10): the decay of an array member of scalars as that argument, in contracts
// and in code (`fqa_*`).  Each program that verifies has a twin that fails at its own row; `rc` is check_program's refusal.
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
    // `pure int first(const int *a) requires(reads_range(a, 3) && all(a)) { return a[0]; }`, the clause over `a`; `Offset` and `Deref` are refused at the application
    enum class Clause3
    {
        Bare,
        Offset,
        Fixed,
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
                             // `a[i] <= a[n - 1]`, a read the bound variable does not index beside one it does
                             if (form == Clause3::Fixed)
                             {
                                 const Expr* n {kk.b.forall_arg(0, 1, kk.i32, "n", kk.at())};
                                 return kk.le(at_i, kk.deref(kk.b.elem_addr(x, kk.sub(n, N(kk, 1)), kk.at())));
                             }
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

    // the clause `a[i] <= a[n - 1]` at g: a written quantifier takes such a read, so the application does
    const auto last_greatest = [=](Kit& k, bool stated)
    {
        Function* h {first_fn(k, Clause3::Fixed)};
        Global* g {ints(k, "g")};
        const Expr* ap {first_of(k, h, g)};
        const Pred at_most_last {[=](Kit& kk, const Expr* x, const Expr* i) -> const Expr*
                                 {
                                     const Expr* n {kk.b.forall_arg(0, 1, kk.i32, "n", kk.at())};
                                     return kk.le(kk.deref(kk.b.elem_addr(x, i, kk.at())),
                                                  kk.deref(kk.b.elem_addr(x, kk.sub(n, N(kk, 1)), kk.at())));
                                 }};
        fun(k, "f", k.land(reads(k, g, 0), over(k, arr(k, g), 3, stated ? at_most_last : nonneg)),
            k.land(reads(k, g, 0), k.le(ap, k.deref(el(k, arr(k, g), 2)))), {});
        if (!stated)
        {
            k.fail_only("precondition", ap->loc, 5U, 4U);
        }
    };
    lc("fqg_app_quantified_fixed", "no element is greater than the last: first(g) is at most g[2]",
       [=](Kit& k)
       {
           last_greatest(k, true);
       });
    lc("fqg_app_quantified_fixed_fail", "the elements are only known not negative",
       [=](Kit& k)
       {
           last_greatest(k, false);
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

    // ======== Part F2: an array member of scalars as the argument (record 0082 items 6 and 10) ========
    // `struct S { int pad; int a[3]; }`: the member `a` has number 1, as the second parameter of a function has
    const auto s_type = [](Kit& k)
    {
        return k.strukt("S", {{"pad", k.i32}, {"a", k.prog.array_of(k.i32, 3U)}});
    };
    // `base->a`, the member array itself, as the argument
    const auto member_of = [](Kit& k, const Expr* base, int m)
    {
        return k.b.text(k.mem(base, m), "p->a");
    };
    const auto owns_of = [](Kit& k, const Expr* ptr)
    {
        return k.b.atom(AtomKind::Owns, ptr, 0, k.at());
    };
    const auto reads_of = [](Kit& k, const Expr* ptr, int amount)
    {
        return k.b.atom(AtomKind::Reads, ptr, amount, k.at());
    };
    // the element `base->a[j]`
    const auto at_member = [=](Kit& k, const Expr* base, int j)
    {
        return k.b.elem_addr(k.mem(base, 1), N(k, j), k.at());
    };

    // ---- the worst case first: a parameter whose number is the member's (record 0082 item 5: the ghost's root is the root's node, never a number) ----
    const auto member_number = [=](Kit& k, bool claim_member, bool from_member)
    {
        const StructType* S {s_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}, {"q", k.ptr(k.i32)}})};
        const auto atoms = [&]()
        {
            return k.land(reads_of(k, fx(k, f, 0), 0),
                          k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 1), N(k, 3), 1, k.at()));
        };
        const auto q = [&](bool member_arg)
        {
            return over(k, member_arg ? member_of(k, fx(k, f, 0), 1) : fx(k, f, 1), 3, nonneg);
        };
        k.req(f, k.land(atoms(), q(from_member)));
        k.ens(f, k.land(atoms(), q(claim_member)));
        const Stmt* r {k.ret(nullptr)};
        f->body = k.blk({r});
        k.done(f);
        if (claim_member != from_member)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqa_member_of_member_number", "the fact over p->a is claimed again over p->a: verified",
       [=](Kit& k)
       {
           member_number(k, true, true);
       });
    lc("fqa_not_formal_of_member_number_fail",
       "a fact over the parameter 1 does not give the member 1 of the parameter 0 (one ghost per root and root path)",
       [=](Kit& k)
       {
           member_number(k, true, false);
       });
    lc("fqa_formal_beside_member_fail", "a fact over p->a does not give the parameter 1: no fact (c) for a member root",
       [=](Kit& k)
       {
           member_number(k, false, true);
       });

    // ---- two structures ----
    // `q == p + 1` puts both in one block: no fact (c) for member roots, so a fact over p->a gives nothing over q->a
    const auto two_members_of = [=](Kit& k, bool same, bool one_block)
    {
        const StructType* S {s_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}, {"q", k.ptr(k.st(S))}})};
        const auto atoms = [&]()
        {
            const Expr* r {k.land(reads_of(k, fx(k, f, 0), 0), reads_of(k, fx(k, f, 1), 1))};
            return one_block ? k.land(r, k.eq(fx(k, f, 1), k.b.elem_addr(fx(k, f, 0), N(k, 1), k.at(), ElemForm::Add)))
                             : r;
        };
        k.req(f, k.land(atoms(), over(k, member_of(k, fx(k, f, 0), 1), 3, nonneg)));
        k.ens(f, k.land(atoms(), over(k, member_of(k, fx(k, f, same ? 0 : 1), 1), 3, nonneg)));
        const Stmt* r {k.ret(nullptr)};
        f->body = k.blk({r});
        k.done(f);
        if (!same)
        {
            // the second of the two at the `return` where `q == p + 1` is restated before the clause
            k.fail_only("postcondition", r->loc, one_block ? 2U : 1U, one_block ? 1U : 0U);
        }
    };
    lc("fqa_two_structs", "the fact over p->a is claimed again over p->a, q one element behind: verified",
       [=](Kit& k)
       {
           two_members_of(k, true, true);
       });
    lc("fqa_two_structs_fail", "a fact over p->a does not give q->a",
       [=](Kit& k)
       {
           two_members_of(k, false, false);
       });
    lc("fqa_two_structs_one_block_fail", "a fact over p->a does not give q->a in the same block (q == p + 1)",
       [=](Kit& k)
       {
           two_members_of(k, false, true);
       });

    // ---- two member arrays of one structure ----
    const auto two_paths = [=](Kit& k, bool same)
    {
        const StructType* I {k.strukt("I", {{"a", k.prog.array_of(k.i32, 3U)}})};
        const StructType* S {k.strukt("T", {{"t", k.st(I)}, {"a", k.prog.array_of(k.i32, 3U)}})};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
        const auto nested = [&]()
        {
            return member_of(k, k.mem(fx(k, f, 0), 0), 0);
        };
        k.req(f, k.land(reads_of(k, fx(k, f, 0), 0), over(k, member_of(k, fx(k, f, 0), 1), 3, nonneg)));
        k.ens(f,
              k.land(reads_of(k, fx(k, f, 0), 0), over(k, same ? member_of(k, fx(k, f, 0), 1) : nested(), 3, nonneg)));
        const Stmt* r {k.ret(nullptr)};
        f->body = k.blk({r});
        k.done(f);
        if (!same)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqa_two_members", "the fact over p->a is claimed again beside p->t.a: verified",
       [=](Kit& k)
       {
           two_paths(k, true);
       });
    lc("fqa_two_members_fail", "a fact over p->a does not give p->t.a",
       [=](Kit& k)
       {
           two_paths(k, false);
       });

    // ---- framing and keep facts in a contract ----
    // `void f(S *p) requires(<atom> && all(p->a)) ensures(<atom> && all(p->a)) { p->a[1] = value; }`
    const auto written_member = [=](Kit& k, bool owns, int value, bool write)
    {
        const StructType* S {s_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
        const auto atom = [&]()
        {
            return owns ? owns_of(k, fx(k, f, 0)) : reads_of(k, fx(k, f, 0), 0);
        };
        k.req(f, k.land(atom(), over(k, member_of(k, fx(k, f, 0), 1), 3, nonneg)));
        k.ens(f, k.land(atom(), over(k, member_of(k, fx(k, f, 0), 1), 3, nonneg)));
        std::vector<const Stmt*> body;
        if (write)
        {
            body.push_back(k.store(at_member(k, k.pn(f->param_var(0)), 1), N(k, value)));
        }
        const Stmt* r {k.ret(nullptr)};
        body.push_back(r);
        f->body = k.blk(body);
        k.done(f);
        if (value < 0)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqa_keep_reads", "under reads(*p) the fact over p->a holds again at the return",
       [=](Kit& k)
       {
           written_member(k, false, 0, false);
       });
    lc("fqa_written", "owns(*p), a write of 5 into p->a: the fact still holds",
       [=](Kit& k)
       {
           written_member(k, true, 5, true);
       });
    lc("fqa_written_fail", "owns(*p), a write of -1 into p->a: the fact is gone",
       [=](Kit& k)
       {
           written_member(k, true, -1, true);
       });
    // an atom on another member gives no keep fact either
    const auto other_member_read = [=](Kit& k, int value)
    {
        const StructType* S {s_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
        const auto atoms = [&]()
        {
            return k.land(owns_of(k, k.mem(fx(k, f, 0), 1)), reads_of(k, k.mem(fx(k, f, 0), 0), 1));
        };
        k.req(f, k.land(atoms(), over(k, member_of(k, fx(k, f, 0), 1), 3, nonneg)));
        k.ens(f, k.land(atoms(), over(k, member_of(k, fx(k, f, 0), 1), 3, nonneg)));
        const Stmt* w {k.store(at_member(k, k.pn(f->param_var(0)), 0), N(k, value))};
        const Stmt* r {k.ret(nullptr)};
        f->body = k.blk({w, r});
        k.done(f);
        if (value < 0)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqa_other_member_read", "owns(p->a) beside reads(p->pad): a write of 5 keeps the fact",
       [=](Kit& k)
       {
           other_member_read(k, 5);
       });
    lc("fqa_other_member_keeps_nothing_fail", "a write of -1: reads(p->pad) keeps nothing of p->a",
       [=](Kit& k)
       {
           other_member_read(k, -1);
       });
    const auto range_only = [=](Kit& k, bool cell)
    {
        const StructType* S {s_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
        const Expr* atom {cell ? reads_of(k, fx(k, f, 0), 0)
                               : k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), N(k, 1), 0, k.at())};
        const Expr* q {over(k, member_of(k, fx(k, f, 0), 1), 3, nonneg)};
        k.req(f, k.land(atom, q));
        f->body = k.blk({});
        k.done(f);
        if (!cell)
        {
            k.fail("permission", q->loc);
        }
    };
    lc("fqa_cell_frames", "reads(*p) frames a quantifier over p->a",
       [=](Kit& k)
       {
           range_only(k, true);
       });
    lc("fqa_range_only_fail", "reads_range(p, 1) alone does not frame p->a (record 0082, a limit)",
       [=](Kit& k)
       {
           range_only(k, false);
       });
    const auto member_count = [=](Kit& k, int count)
    {
        const StructType* S {s_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
        const Expr* q {over(k, member_of(k, fx(k, f, 0), 1), count, nonneg)};
        k.req(f, k.land(reads_of(k, fx(k, f, 0), 0), q));
        f->body = k.blk({});
        k.done(f);
        if (count > 3)
        {
            k.fail("permission", q->loc);
        }
    };
    lc("fqa_count_three", "a count of 3 over int a[3]",
       [=](Kit& k)
       {
           member_count(k, 3);
       });
    lc("fqa_count_four_fail", "a count of 4 over int a[3] in a contract: the fourth element is not held",
       [=](Kit& k)
       {
           member_count(k, 4);
       });

    // ---- a global structure ----
    const auto struct_global = [=](Kit& k, const StructType* S, const Function* owner)
    {
        Global* g {k.prog.add_global("gs", k.st(S), k.at(), owner)};
        g->leaves.resize(2U);
        return g;
    };
    const auto global_struct = [=](Kit& k, int form)
    {
        const StructType* S {s_type(k)};
        Global* g {struct_global(k, S, nullptr)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
        const auto held = [&]()
        {
            if (form == 2)
            {
                return reads_of(k, fx(k, f, 0), 0);
            }
            const Expr* g_atom {k.b.global_atom(AtomKind::Reads, k.b.global_addr(g, k.at()), 0, k.at())};
            return k.land(g_atom, reads_of(k, fx(k, f, 0), 1));
        };
        const auto gs_a = [&]()
        {
            return member_of(k, k.b.global_addr(g, k.at()), 1);
        };
        const Expr* pre {over(k, gs_a(), 3, nonneg)};
        k.req(f, k.land(held(), pre));
        // without the atom the `ensures` states no clause: its read would be a second error
        const Expr* kept {held()};
        if (form != 2)
        {
            kept = k.land(kept, over(k, form == 1 ? member_of(k, fx(k, f, 0), 1) : gs_a(), 3, nonneg));
        }
        k.ens(f, kept);
        const Stmt* r {k.ret(nullptr)};
        f->body = k.blk({r});
        k.done(f);
        if (form == 1)
        {
            k.fail("postcondition", r->loc);
        }
        if (form == 2)
        {
            k.fail("permission", pre->loc);
        }
    };
    lc("fqa_global_struct", "gs.a under reads(gs) is claimed again: verified",
       [=](Kit& k)
       {
           global_struct(k, 0);
       });
    lc("fqa_global_struct_not_parameter_fail", "a fact over gs.a does not give p->a",
       [=](Kit& k)
       {
           global_struct(k, 1);
       });
    lc("fqa_global_struct_no_atom_fail", "gs.a with no atom on gs",
       [=](Kit& k)
       {
           global_struct(k, 2);
       });

    // ---- a `check`: a local structure, a pointer variable and a global structure ----
    // the elements are written 1, 1, `last` and the `check` reads them; `write` false leaves them unwritten
    const auto check_member = [=](Kit& k, int root, int last, bool write, int count)
    {
        const StructType* S {s_type(k)};
        Global* g {root == 2 ? struct_global(k, S, nullptr) : nullptr};
        Function* f {root == 1 ? k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}}) : k.fn("f", k.vd)};
        std::vector<const Stmt*> body;
        Var* s {root == 0 ? k.scell(f, "s", S) : nullptr};
        if (root == 0)
        {
            body.push_back(k.decl(s, nullptr));
        }
        if (root == 1)
        {
            k.req(f, owns_of(k, fx(k, f, 0)));
            k.ens(f, owns_of(k, fx(k, f, 0)));
        }
        if (root == 2)
        {
            k.req(f, k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 0, k.at()));
            k.ens(f, k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 0, k.at()));
        }
        const auto base = [&]() -> const Expr*
        {
            return root == 0 ? k.addr(s) : root == 1 ? k.pn(f->param_var(0)) : k.b.global_addr(g, k.at());
        };
        if (write)
        {
            for (int j {0}; j < 3; ++j)
            {
                body.push_back(k.store(at_member(k, base(), j), N(k, j == 2 ? last : 1)));
            }
        }
        const Expr* q {over(k, member_of(k, base(), 1), count, nonneg)};
        const Stmt* c {k.chk(q)};
        body.push_back(c);
        f->body = root == 0 ? k.blkc(body) : k.blk(body);
        k.done(f);
        if (count > 3)
        {
            k.fail("out-of-bounds", q->loc);
        }
        else if (!write)
        {
            k.fail("uninitialized", q->loc);
        }
        else if (last < 0)
        {
            k.fail("check", c->loc);
        }
    };
    lc("fqa_check_local", "a check over s.a of a local structure",
       [=](Kit& k)
       {
           check_member(k, 0, 1, true, 3);
       });
    lc("fqa_check_local_fail", "s.a[2] is -1",
       [=](Kit& k)
       {
           check_member(k, 0, -1, true, 3);
       });
    lc("fqa_check_local_unwritten_fail", "s.a is not written",
       [=](Kit& k)
       {
           check_member(k, 0, 1, false, 3);
       });
    lc("fqa_check_local_past_bound_fail", "a count of 4 over s.a in a check",
       [=](Kit& k)
       {
           check_member(k, 0, 1, true, 4);
       });
    lc("fqa_check_pointer", "a check over q->a through a pointer variable",
       [=](Kit& k)
       {
           check_member(k, 1, 1, true, 3);
       });
    lc("fqa_check_pointer_fail", "q->a[2] is -1",
       [=](Kit& k)
       {
           check_member(k, 1, -1, true, 3);
       });
    lc("fqa_check_global", "a check over gs.a",
       [=](Kit& k)
       {
           check_member(k, 2, 1, true, 3);
       });
    lc("fqa_check_global_fail", "gs.a[2] is -1",
       [=](Kit& k)
       {
           check_member(k, 2, -1, true, 3);
       });

    // ---- a loop invariant ----
    // `int i = 0; while (i < 3) invariant(0 <= i && i <= 3) invariant(all(base->a, i)) { base->a[i] = value; i++; } check all(base->a, 3);`
    const auto loop_member = [=](Kit& k, int root, int value)
    {
        const StructType* S {s_type(k)};
        Function* f {root == 1 ? k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}}) : k.fn("f", k.vd)};
        std::vector<const Stmt*> body;
        Var* s {root == 0 ? k.scell(f, "s", S) : nullptr};
        if (root == 0)
        {
            body.push_back(k.decl(s, nullptr));
        }
        else
        {
            k.req(f, owns_of(k, fx(k, f, 0)));
            k.ens(f, owns_of(k, fx(k, f, 0)));
        }
        const auto base = [&]() -> const Expr*
        {
            return root == 0 ? k.addr(s) : k.pn(f->param_var(0));
        };
        Var* i {k.local(f, "i", k.i32)};
        body.push_back(k.decl(i, N(k, 0)));
        const Expr* i_now {k.v(i)};
        const Expr* q {over(k, member_of(k, base(), 1), 3, nonneg)};
        static_cast<void>(q);
        static_cast<void>(i_now);
        const Expr* bv {k.b.bound(0, k.i32.int_type, "i", k.at())};
        const Expr* x {k.b.forall_arg(0, 0, k.ptr(k.i32), "a", k.at())};
        const Expr* n {k.b.forall_arg(0, 1, k.i32, "n", k.at())};
        const Expr* inv {k.b.forall(0, k.i32.int_type, k.lor(k.lnot(in(k, bv, n)), nonneg(k, x, bv)),
                                    {member_of(k, base(), 1), k.v(i)}, "forall(all)", "all", k.at())};
        const Clause user {k.cl(inv)};
        const Stmt* w {k.store(k.b.elem_addr(k.mem(base(), 1), k.v(i), k.at()), N(k, value))};
        const Stmt* lp {k.whl(k.lt(k.v(i), N(k, 3)),
                              {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), N(k, 3)))), user},
                              {k.cl(k.sub(N(k, 3), k.v(i)))}, k.blk({w, k.incS(i)}))};
        body.push_back(lp);
        body.push_back(k.chk(over(k, member_of(k, base(), 1), 3, nonneg)));
        f->body = root == 0 ? k.blkc(body) : k.blk(body);
        k.done(f);
        if (value < 0)
        {
            k.fail("invariant-preserved", user.loc);
        }
    };
    lc("fqa_loop_local", "the fill of s.a under the invariant over s.a",
       [=](Kit& k)
       {
           loop_member(k, 0, 1);
       });
    lc("fqa_loop_local_fail", "the fill writes -1",
       [=](Kit& k)
       {
           loop_member(k, 0, -1);
       });
    lc("fqa_loop_pointer", "the fill of q->a under the invariant over q->a",
       [=](Kit& k)
       {
           loop_member(k, 1, 1);
       });
    lc("fqa_loop_pointer_fail", "the fill writes -1",
       [=](Kit& k)
       {
           loop_member(k, 1, -1);
       });

    // ---- an application of a `pure` function ----
    // `last(p->a, 3) == 7` in the `requires` and the `ensures`; the body writes `value` into p->a[index]
    const auto app_member = [=](Kit& k, int index, int value, bool atom)
    {
        const StructType* S {s_type(k)};
        Function* h {last_fn(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
        const auto ap = [&]()
        {
            return k.b.apply(h, {member_of(k, fx(k, f, 0), 1), N(k, 3)}, "last(p->a, 3)", k.at());
        };
        const Expr* first {ap()};
        const Expr* second {ap()};
        if (atom)
        {
            k.req(f, k.land(owns_of(k, fx(k, f, 0)), k.eq(first, N(k, 7))));
            k.ens(f, k.land(owns_of(k, fx(k, f, 0)), k.eq(second, N(k, 7))));
        }
        else
        {
            k.req(f, k.eq(first, N(k, 7)));
        }
        const Stmt* w {k.store(at_member(k, k.pn(f->param_var(0)), index), N(k, value))};
        const Stmt* r {k.ret(nullptr)};
        f->body = atom ? k.blk({w, r}) : k.blk({});
        k.done(f);
        if (!atom)
        {
            k.fail("permission", first->loc);
        }
        else if (index == 2 && value != 7)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqa_app_ensures", "a write of the second element keeps last(p->a, 3)",
       [=](Kit& k)
       {
           app_member(k, 1, 6, true);
       });
    lc("fqa_app_written_fail", "a write of the last element: the application's value is not kept",
       [=](Kit& k)
       {
           app_member(k, 2, 6, true);
       });
    lc("fqa_app_no_atom_fail", "last(p->a, 3) with no atom on p",
       [=](Kit& k)
       {
           app_member(k, 1, 6, false);
       });
    const auto app_in_code = [=](Kit& k, int root, int value, bool in_loop)
    {
        const StructType* S {s_type(k)};
        Function* h {last_fn(k)};
        Function* f {root == 1 ? k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}}) : k.fn("f", k.vd)};
        std::vector<const Stmt*> body;
        Var* s {root == 0 ? k.scell(f, "s", S) : nullptr};
        if (root == 0)
        {
            body.push_back(k.decl(s, nullptr));
        }
        else
        {
            k.req(f, owns_of(k, fx(k, f, 0)));
            k.ens(f, owns_of(k, fx(k, f, 0)));
        }
        const auto base = [&]() -> const Expr*
        {
            return root == 0 ? k.addr(s) : k.pn(f->param_var(0));
        };
        for (int j {0}; j < 3; ++j)
        {
            body.push_back(k.store(at_member(k, base(), j), N(k, j == 2 ? value : 1)));
        }
        const Expr* claim {k.eq(k.b.apply(h, {member_of(k, base(), 1), N(k, 3)}, "last(s.a, 3)", k.at()), N(k, 7))};
        if (in_loop)
        {
            Var* i {k.local(f, "i", k.i32)};
            body.push_back(k.decl(i, N(k, 0)));
            const Clause user {k.cl(claim)};
            body.push_back(k.whl(k.lt(k.v(i), N(k, 3)),
                                 {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), N(k, 3)))), user},
                                 {k.cl(k.sub(N(k, 3), k.v(i)))}, k.blk({k.incS(i)})));
            if (value != 7)
            {
                k.fail("invariant-entry", user.loc);
            }
        }
        else
        {
            const Stmt* c {k.chk(claim)};
            body.push_back(c);
            if (value != 7)
            {
                k.fail("check", c->loc);
            }
        }
        f->body = root == 0 ? k.blkc(body) : k.blk(body);
        k.done(f);
    };
    lc("fqa_app_check", "check last(s.a, 3) == 7",
       [=](Kit& k)
       {
           app_in_code(k, 0, 7, false);
       });
    lc("fqa_app_check_fail", "s.a[2] is 6",
       [=](Kit& k)
       {
           app_in_code(k, 0, 6, false);
       });
    lc("fqa_app_loop", "an invariant applies last to q->a",
       [=](Kit& k)
       {
           app_in_code(k, 1, 7, true);
       });
    lc("fqa_app_loop_fail", "q->a[2] is 6",
       [=](Kit& k)
       {
           app_in_code(k, 1, 6, true);
       });

    // ---- record 0082 item 10 at a member array ----
    const auto quantified_member = [=](Kit& k, bool stated)
    {
        const StructType* S {s_type(k)};
        Function* h {first_fn(k, Clause3::Bare)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
        const Expr* ap {k.b.apply(h, {member_of(k, fx(k, f, 0), 1)}, "first(p->a)", k.at())};
        const Expr* held {reads_of(k, fx(k, f, 0), 0)};
        if (stated)
        {
            held = k.land(held, over(k, member_of(k, fx(k, f, 0), 1), 3, nonneg));
        }
        k.req(f, k.land(held, k.ge_c(ap, k.i32, "0")));
        f->body = k.blk({});
        k.done(f);
        if (!stated)
        {
            k.fail_only("precondition", ap->loc, 5U, 4U);
        }
    };
    lc("fqa_app_quantified", "the requires over p->a gives the callee's quantified clause",
       [=](Kit& k)
       {
           quantified_member(k, true);
       });
    lc("fqa_app_quantified_no_fact_fail", "first(p->a) in a requires that states nothing about the elements of p->a",
       [=](Kit& k)
       {
           quantified_member(k, false);
       });

    // ---- a member array that no site of the clause holds (audit M finding 1): the user's two errors and no internal one from Silicon's own check of the clause.  The body is false of the default
    // that such a read is ----
    const auto positive = [](Kit& kk, const Expr* x, const Expr* i)
    {
        return kk.ge_c(kk.deref(kk.b.elem_addr(x, i, kk.at())), kk.i32, "1");
    };
    lc("fqa_unheld_ensures_fail",
       "an `ensures` over p->a without the atom that holds it: `permission` and `postcondition` alone",
       [=](Kit& k)
       {
           const StructType* S {s_type(k)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
           k.req(f, reads_of(k, fx(k, f, 0), 0));
           const Expr* q {over(k, member_of(k, fx(k, f, 0), 1), 3, positive)};
           k.ens(f, q);
           const Stmt* r {k.ret(nullptr)};
           f->body = k.blk({r});
           k.done(f);
           k.fail("permission", q->loc);
           k.fail("postcondition", r->loc);
       });
    lc("fqa_unheld_call_fail",
       "a call whose callee's `requires` over p->a holds no atom: `permission` in the callee and `precondition` alone",
       [=](Kit& k)
       {
           const StructType* S {s_type(k)};
           Function* g {k.fn("g", k.vd, {{"p", k.ptr(k.st(S))}})};
           const Expr* q {over(k, member_of(k, fx(k, g, 0), 1), 3, positive)};
           k.req(g, q);
           g->body = k.blk({});
           k.done(g);
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
           k.req(f, reads_of(k, fx(k, f, 0), 0));
           const Expr* call {k.call(g, {k.pv(f, 0)})};
           f->body = k.blk({k.es(call)});
           k.done(f);
           k.fail("permission", q->loc);
           k.fail("precondition", call->loc);
       });

    // ---- check_program's refusals of an array member ----
    const char* const member_text {"an array member as the argument of a quantifier that is not taken here"};
    // `void f(W *p) requires(all(<argument>))`, `struct W { struct S *next; struct S s; int pad; int a[3]; }`
    const auto refused_member = [=](const char* name, const char* text,
                                    const std::function<const Expr*(Kit&, Function*, const StructType*)>& argument,
                                    bool in_ensures)
    {
        rc(name, text,
           [=](Kit& k)
           {
               const StructType* S {s_type(k)};
               const StructType* Wr {k.strukt("W", {{"next", k.ptr(k.st(S))}, {"a", k.prog.array_of(k.i32, 3U)}})};
               Function* f {in_ensures ? k.fn("f", k.ptr(k.st(S)), {{"p", k.ptr(k.st(Wr))}})
                                       : k.fn("f", k.vd, {{"p", k.ptr(k.st(Wr))}})};
               const Expr* q {over(k, argument(k, f, S), 3, nonneg)};
               if (in_ensures)
               {
                   k.ens(f, q);
                   f->body = k.blk({k.ret(k.nul(k.ptr(k.st(S))))});
               }
               else
               {
                   k.req(f, q);
                   f->body = k.blk({});
               }
               k.done(f);
           });
    };
    refused_member(
        "fqa_rej_loaded", member_text,
        [=](Kit& k, Function* f, const StructType*)
        {
            return member_of(k, k.deref(k.mem(fx(k, f, 0), 0)), 1);
        },
        false);
    refused_member(
        "fqa_rej_result", member_text,
        [=](Kit& k, Function* f, const StructType*)
        {
            return member_of(k, k.R(f), 1);
        },
        true);
    refused_member(
        "fqa_rej_element", member_text,
        [=](Kit& k, Function* f, const StructType*)
        {
            return member_of(k, k.b.elem_addr(fx(k, f, 0), N(k, 1), k.at()), 1);
        },
        false);
    refused_member(
        "fqa_rej_offset", "is not a pointer parameter",
        [=](Kit& k, Function* f, const StructType*)
        {
            return k.b.elem_addr(member_of(k, fx(k, f, 0), 1), N(k, 1), k.at(), ElemForm::Add);
        },
        false);
    refused_member(
        "fqa_rej_first_element", "is not a pointer parameter",
        [=](Kit& k, Function* f, const StructType*)
        {
            return k.b.elem_addr(member_of(k, fx(k, f, 0), 1), N(k, 0), k.at());
        },
        false);
    // a member array of structures
    rc("fqa_rej_struct_member_array", member_text,
       [=](Kit& k)
       {
           const StructType* P {pair_type(k)};
           const StructType* S {k.strukt("S", {{"v", k.prog.array_of(k.st(P), 3U)}})};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
           k.req(f, over(k, member_of(k, fx(k, f, 0), 0), 3, member(0)));
           f->body = k.blk({});
           k.done(f);
       });
    // a `pure` function's own contract
    rc("fqa_rej_pure_contract", member_text,
       [=](Kit& k)
       {
           const StructType* S {s_type(k)};
           Function* h {k.fn("h", k.i32, {{"p", k.ptr(k.st(S))}})};
           h->pure = true;
           k.req(h, k.land(reads_of(k, fx(k, h, 0), 0), over(k, member_of(k, fx(k, h, 0), 1), 3, nonneg)));
           h->pure_body = N(k, 0);
           k.done(h);
       });
    // a global structure that is `const`, and a `static` local structure in a contract
    const auto refused_global = [=](const char* name, bool read_only)
    {
        rc(name, member_text,
           [=](Kit& k)
           {
               const StructType* S {s_type(k)};
               Function* f {k.fn("f", k.vd)};
               Global* g {struct_global(k, S, read_only ? nullptr : f)};
               g->read_only = read_only;
               k.req(f, over(k, member_of(k, k.b.global_addr(g, k.at()), 1), 3, nonneg));
               f->body = k.blk({});
               k.done(f);
           });
    };
    refused_global("fqa_rej_const_global", true);
    refused_global("fqa_rej_static_local_contract", false);
    // a pointer variable that is address-taken
    rc("fqa_rej_address_taken_pointer", member_text,
       [=](Kit& k)
       {
           const StructType* S {s_type(k)};
           Function* f {k.fn("f", k.vd)};
           Var* q {k.cell(f, "q", k.ptr(k.st(S)))};
           f->body = k.blkc({k.decl(q, k.nul(k.ptr(k.st(S)))), k.chk(over(k, member_of(k, k.v(q), 1), 3, nonneg))});
           k.done(f);
       });
    // a marked parameter read through its member array
    rc("fqa_rej_marked", "and a contract reads `*p`",
       [=](Kit& k)
       {
           const StructType* S {s_type(k)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
           f->params[0U].init = InitMarker::MustInit;
           k.req(f, k.land(owns_of(k, fx(k, f, 0)), over(k, member_of(k, fx(k, f, 0), 1), 3, nonneg)));
           k.ens(f, owns_of(k, fx(k, f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("fqa_rej_deref", "`*p` in the body of a quantifier of an array argument",
       [=](Kit& k)
       {
           const StructType* S {s_type(k)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
           const Expr* q {over(k, member_of(k, fx(k, f, 0), 1), 3,
                               [](Kit& kk, const Expr* x, const Expr* i)
                               {
                                   return kk.ge(kk.deref(kk.b.elem_addr(x, i, kk.at())), kk.deref(x));
                               })};
           k.req(f, k.land(reads_of(k, fx(k, f, 0), 0), q));
           f->body = k.blk({});
           k.done(f);
       });
    // `cerastes_old(a[k])` in a loop invariant over q->a
    rc("fqa_rej_old_in_invariant", "`cerastes_old` in a loop invariant reads the entry value through",
       [=](Kit& k)
       {
           const StructType* S {s_type(k)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
           k.req(f, owns_of(k, fx(k, f, 0)));
           k.ens(f, owns_of(k, fx(k, f, 0)));
           Var* i {k.local(f, "i", k.i32)};
           const Expr* q {over(k, member_of(k, k.pn(f->param_var(0)), 1), 3,
                               [](Kit& kk, const Expr* x, const Expr* j)
                               {
                                   const Expr* e {kk.deref(kk.b.elem_addr(x, j, kk.at()))};
                                   return kk.eq(e, kk.old(e));
                               })};
           const Stmt* lp {k.whl(k.lt(k.v(i), N(k, 3)),
                                 {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), N(k, 3)))), k.cl(q)},
                                 {k.cl(k.sub(N(k, 3), k.v(i)))}, k.blk({k.incS(i)}))};
           f->body = k.blk({k.decl(i, N(k, 0)), lp});
           k.done(f);
       });
    // the argument in the invariant of a `do ... while (0)`, which the rule about where a quantifier stands refuses before any rule about its argument
    rc("fqa_rej_do_once_invariant", "not in a measure, a `do ... while (0)` invariant",
       [=](Kit& k)
       {
           const StructType* S {s_type(k)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
           k.req(f, owns_of(k, fx(k, f, 0)));
           k.ens(f, owns_of(k, fx(k, f, 0)));
           Var* i {k.local(f, "i", k.i32)};
           const Expr* q {over(k, member_of(k, k.pn(f->param_var(0)), 1), 3, nonneg)};
           const Stmt* lp {k.loop(k.no(), {k.cl(q)}, {k.cl(k.sub(N(k, 3), k.v(i)))}, k.blk({k.incS(i)}), nullptr,
                                  LoopForm::DoOnce, k.jid())};
           f->body = k.blk({k.decl(i, N(k, 0)), lp});
           k.done(f);
       });
    // and in the condition of a `CERASTES_KEEPS` on a kept walk over a user's predicate, where a part that reads memory, as a quantifier over an array does, is refused first
    rc("fqa_rej_keeps", "a part that applies no getter and reads memory",
       [=](Kit& k)
       {
           keeps_walk(k,
                      [=](Kit& kk, const KeepsKit&)
                      {
                          const StructType* S {s_type(kk)};
                          Global* g {struct_global(kk, S, nullptr)};
                          KeepsShape shape;
                          shape.when = over(kk, member_of(kk, kk.b.global_addr(g, kk.at()), 1), 3, nonneg);
                          shape.then = kk.yes();
                          shape.ghosts = {shape.when};
                          return shape;
                      });
       });
    // applications
    const auto refused_member_app = [=](const char* name, const char* text, int form)
    {
        rc(name, text,
           [=](Kit& k)
           {
               const StructType* S {s_type(k)};
               Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
               if (form == 0)
               {
                   // a parameter the callee does not name
                   Function* h {k.fn("pick", k.i32, {{"a", k.ptr(k.i32)}})};
                   h->pure = true;
                   h->pure_body = N(k, 0);
                   k.done(h);
                   const Expr* ap {k.b.apply(h, {member_of(k, fx(k, f, 0), 1)}, "pick(p->a)", k.at())};
                   k.req(f, k.eq(ap, N(k, 0)));
               }
               else
               {
                   Function* h {last_fn(k)};
                   const Expr* base {k.b.elem_addr(fx(k, f, 0), N(k, 1), k.at())};
                   const Expr* ap {k.b.apply(h, {member_of(k, base, 1), N(k, 3)}, "last(p[1].a, 3)", k.at())};
                   k.req(f, k.eq(ap, N(k, 0)));
               }
               f->body = k.blk({});
               k.done(f);
           });
    };
    refused_member_app("fqa_rej_application_unnamed", "the parameter is", 0);
    refused_member_app("fqa_rej_application_element", "is not a parameter of the function", 1);
    // item 10: `*a` in the callee's clause; in a `check` also a read at an index without the bound variable
    const auto refused_member_clause = [=](const char* name, const char* text, Clause3 form, bool in_check)
    {
        rc(name, text,
           [=](Kit& k)
           {
               const StructType* S {s_type(k)};
               Function* h {first_fn(k, form)};
               Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
               const Expr* base {in_check ? k.pn(f->param_var(0)) : fx(k, f, 0)};
               const Expr* ap {k.b.apply(h, {member_of(k, base, 1)}, "first(p->a)", k.at())};
               if (in_check)
               {
                   k.req(f, owns_of(k, fx(k, f, 0)));
                   f->body = k.blk({k.chk(k.eq(ap, N(k, 0)))});
               }
               else
               {
                   k.req(f, k.land(reads_of(k, fx(k, f, 0), 0), k.eq(ap, N(k, 0))));
                   f->body = k.blk({});
               }
               k.done(f);
           });
    };
    refused_member_clause("fqa_rej_application_quantified_deref", "reads it with no index", Clause3::Deref, false);
    refused_member_clause("fqa_rej_application_quantified_check", "at an index that does not name the bound variable",
                          Clause3::Fixed, true);
}

} // namespace
