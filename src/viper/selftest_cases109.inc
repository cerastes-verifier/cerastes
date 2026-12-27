// (included by selftest.cpp) M4.5e3 session 1, Part K (record 0082 items 3 and 5): the refusals that keep the read classes and the ghosts of a quantifier apart.
// `rc` is check_program's refusal; `ru` lowers a program check_program refuses, where the lowering's own backstop must report an internal error.
namespace {

void define_fqk_cases()
{
    // `cerastes_forall(q, a)`: for every `i`, `!(0 <= i && i < bound) || e >= 0`, `e` built over `i` and the argument
    using Read = std::function<const Expr*(Kit&, const Expr* i, const Expr* a)>;
    const auto quant = [](Kit& k, const Expr* arg, int bound, const Read& read) -> const Expr*
    {
        const Expr* i {k.b.bound(0, k.i32.int_type, "i", k.at())};
        const Expr* a {k.b.forall_arg(
            0, 0, arg->type.is_ptr() && arg->type.pointee->is_array() ? k.ptr(*arg->type.pointee->element) : arg->type,
            "a", k.at())};
        const Expr* in {k.land(k.ge_c(i, k.i32, "0"), k.lt(i, k.num(k.i32, std::to_string(bound))))};
        const Expr* body {k.lor(k.lnot(in), k.ge_c(read(k, i, a), k.i32, "0"))};
        return k.b.forall(0, k.i32.int_type, body, {arg}, "forall(q)", "q", k.at());
    };

    // A getter whose `requires` holds a quantified clause over its instance's pointer, applied to the result: the clause would be lowered over the result, and a
    // ghost's root is a formal or a global (the lowering once named the ghost of formal 0)
    const auto getter_at_result = [=](Kit& k)
    {
        const Type ip {k.ptr(k.i32)};
        Function* P {pred_make(k, "cell", ip)};
        Function* g {k.fn("get", k.i32, {{"h", ip}})};
        g->pure = true;
        const Expr* q {quant(k, k.F(g, 0), 0,
                             [](Kit& kk, const Expr* i, const Expr* a)
                             {
                                 return kk.deref(kk.b.elem_addr(a, i, kk.at()));
                             })};
        k.req(g, k.land(pred_inst(k, P, k.F(g, 0)), q));
        g->pure_body = k.b.unfolding(pred_inst(k, P, k.F(g, 0)), k.num(k.i32, "1"), "get(h)", k.at());
        k.done(g);
        Function* f {k.fn("f", ip, {{"z", ip}, {"p", ip}})};
        k.req(f, pred_inst(k, P, k.F(f, 1)));
        const Expr* applied {k.b.apply(g, {k.R(f)}, "get(r)", k.at())};
        k.ens(f, k.land(pred_inst(k, P, k.R(f)), k.eq(applied, k.num(k.i32, "1"))));
        f->body = k.blk({k.ret(k.pn(f->param_var(1)))});
        k.done(f);
    };
    rc("fqk_rej_getter_result_at_a_quantified_parameter",
       "is the result, and is a trailing argument of a quantified clause of the callee", getter_at_result);
    // The same program lowered past the checker: the class at the result files no ghost function in `f__wf`, and `forall_expr` ends there, not in the exception
    // of a quantifier with no trigger set
    ru("fqk_lower_getter_result_at_a_quantified_parameter", "the root of a quantified read's ghost function",
       getter_at_result);

    // `*(a - i)` under the quantifier of a `check`: the element is `a[-i]`, no read of the class of `a[i]` (`BadIndex`)
    rc("fqk_rej_check_subtracted_element", "an index that names the bound variable in another form",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {f->new_local("a", k.prog.array_of(k.i32, 4U), k.at())};
           f->mark_address_taken(a);
           std::vector<const Stmt*> st {k.decl(a, nullptr)};
           for (const char* j : {"0", "1", "2", "3"})
           {
               st.push_back(k.store(k.b.elem_addr(k.addr(a), k.num(k.i32, j), k.at()), k.num(k.i32, "1")));
           }
           st.push_back(k.chk(quant(k, k.addr(a), 2,
                                    [](Kit& kk, const Expr* i, const Expr* x)
                                    {
                                        return kk.deref(kk.b.elem_addr(x, i, kk.at(), ElemForm::Sub));
                                    })));
           f->body = k.blkc(std::move(st));
           k.done(f);
       });

    // `p[i][i]`: the bound variable twice, behind a load (`Unmatched`).  check_program refuses the read; the lowering's class walker must not take it for a read the
    // binder does not index
    ru("fqk_guard_read_names_the_bound_variable_twice", "is no class read reached lowering",
       [=](Kit& k)
       {
           const Type pp {k.ptr(k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {{"p", pp}})};
           k.req(f, k.b.range_atom(AtomKind::ReadsRange, k.F(f, 0), k.num(k.i32, "2"), 0, k.at()));
           const Expr* q {quant(k, k.F(f, 0), 2,
                                [](Kit& kk, const Expr* i, const Expr* a)
                                {
                                    const Expr* row {kk.deref(kk.b.elem_addr(a, i, kk.at()))};
                                    return kk.deref(kk.b.elem_addr(row, i, kk.at()));
                                })};
           k.req(f, q);
           f->body = k.blk({});
           k.done(f);
       });
}

} // namespace

// M4.5e3 session 2, Part F1a (record 0082 items 1 to 5): a read of a member of the indexed element (`p[i].x`, `p[i - 1].t.x`) and the unindexed `p[r].m` and `p->m`
// beside it, in the `requires` and `ensures` of a function.  Each program that verifies has a twin that fails at its own row; `rc` is check_program's refusal.
namespace {

void define_fqm_cases()
{
    const auto N = [](Kit& k, int v)
    {
        return k.num(k.i32, std::to_string(v));
    };
    // a formal read in a contract, with its source spelling (messages and a quantifier's argument)
    const auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    // `base[idx].m1.m2...` read
    const auto mr = [](Kit& k, const Expr* base, const Expr* idx, const std::vector<int>& path)
    {
        const Expr* a {k.b.elem_addr(base, idx, k.at())};
        for (const int m : path)
        {
            a = k.mem(a, m);
        }
        return k.deref(a);
    };
    // `0 <= i && i < n`
    const auto in = [=](Kit& k, const Expr* i, const Expr* n)
    {
        return k.land(k.ge_c(i, k.i32, "0"), k.lt(i, n));
    };
    // `cerastes_forall(<name>, args...)`, its body built over the bound variable and the arguments
    using Body = std::function<const Expr*(const Expr*, const std::vector<const Expr*>&)>;
    const auto mq = [](Kit& k, int id, const char* name, const std::vector<const Expr*>& args, const Body& body)
    {
        const Expr* i {k.b.bound(id, k.i32.int_type, "i", k.at())};
        std::vector<const Expr*> a;
        for (size_t j {0U}; j < args.size(); ++j)
        {
            a.push_back(k.b.forall_arg(id, static_cast<int>(j), args[j]->type, "x", k.at()));
        }
        const Expr* b {body(i, a)};
        return k.b.forall(id, k.i32.int_type, b, args, std::string("forall(") + name + ")", name, k.at());
    };
    // the clause `for every i in [0, n): pred(x, i)` over the arguments (p, n)
    using Pred = std::function<const Expr*(Kit&, const Expr* x, const Expr* i)>;
    const auto over = [=](Kit& k, int id, const Expr* p, const Expr* n, const Pred& pred)
    {
        return mq(k, id, "all", {p, n},
                  [&](const Expr* i, const std::vector<const Expr*>& x)
                  {
                      return k.lor(k.lnot(in(k, i, x[1])), pred(k, x[0], i));
                  });
    };
    // the clause `for every i in [0, n - 1): pred(x, i)` over (p, n)
    const auto pairs = [=](Kit& k, int id, const Expr* p, const Expr* n, const Pred& pred)
    {
        return mq(k, id, "pairs", {p, n},
                  [&](const Expr* i, const std::vector<const Expr*>& x)
                  {
                      return k.lor(k.lnot(in(k, i, k.sub(x[1], N(k, 1)))), pred(k, x[0], i));
                  });
    };
    const auto rrange = [=](Kit& k, Function* f, int p, int n, int amount)
    {
        return k.b.range_atom(AtomKind::ReadsRange, fx(k, f, p), fx(k, f, n), amount, k.at());
    };
    const auto orange = [=](Kit& k, Function* f, int p, int n, int amount)
    {
        return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, p), fx(k, f, n), amount, k.at());
    };
    const auto pair_type = [](Kit& k)
    {
        return k.strukt("P", {{"x", k.i32}, {"y", k.i32}});
    };
    // `p[j].m` in code, `p` the parameter `k`
    const auto code_at = [=](Kit& k, Function* f, int p, int j, const std::vector<int>& path)
    {
        return mr(k, k.pn(f->param_var(p)), N(k, j), path);
    };
    // `void f(const S *p, int n) requires(reads_range(p, n) && n == 3 && <clauses>) ensures(reads_range(p, n)) { check(...) ... }`
    using Clauses = std::function<std::vector<const Expr*>(Kit&, Function*)>;
    using Checks = std::function<std::vector<const Expr*>(Kit&, Function*)>;
    const auto reader = [=](Kit& k, const StructType* s, const Clauses& clauses, const Checks& checks, int fail_check,
                            const char* category)
    {
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(s))}, {"n", k.i32}})};
        const Expr* pre {k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3)))};
        for (const Expr* c : clauses(k, f))
        {
            pre = k.land(pre, c);
        }
        k.req(f, pre);
        k.ens(f, rrange(k, f, 0, 1, 0));
        std::vector<const Stmt*> st;
        for (const Expr* c : checks(k, f))
        {
            st.push_back(k.chk(c));
        }
        if (fail_check >= 0)
        {
            k.fail(category, st[static_cast<size_t>(fail_check)]->loc);
        }
        f->body = k.blk(st);
        k.done(f);
    };

    // ---- two leaves under one binder ----
    // `int f(const P *p, int n) requires(... n == 3 && forall ordered(p, n)) ensures(result >= 0) { return p[2].y; }`
    const auto ordered = [=](Kit& k, bool linked)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.i32, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        const Expr* q {over(k, 0, fx(k, f, 0), fx(k, f, 1),
                            [&](Kit& kk, const Expr* x, const Expr* i)
                            {
                                const Expr* c {kk.land(kk.ge_c(mr(kk, x, i, {0}), kk.i32, "0"),
                                                       kk.le_c(mr(kk, x, i, {1}), kk.i32, "100"))};
                                return linked ? kk.land(c, kk.le(mr(kk, x, i, {0}), mr(kk, x, i, {1}))) : c;
                            })};
        k.req(f, k.land(k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3))), q));
        k.ens(f, k.land(rrange(k, f, 0, 1, 0), k.ge_c(k.R(f), k.i32, "0")));
        const Stmt* r {k.ret(code_at(k, f, 0, 2, {1}))};
        f->body = k.blk({r});
        k.done(f);
        if (!linked)
        {
            k.fail("postcondition", r->loc);
        }
        return f;
    };
    lc("fqm_two_leaves_use", "0 <= p[i].x <= p[i].y <= 100 under one binder: the return of p[2].y is not negative",
       [=](Kit& k)
       {
           ordered(k, true);
       });
    lc("fqm_two_leaves_use_fail", "the same without p[i].x <= p[i].y: p[2].y may be negative (postcondition)",
       [=](Kit& k)
       {
           ordered(k, false);
       });

    // ---- a guard that reads a member ----
    // `int f(...) requires(forall p[i].x == 0 || p[i].y >= 0) ensures(result >= 0) { if (p[1].x != 0) return p[1|0].y; return 0; }`
    const auto guarded = [=](Kit& k, int element)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.i32, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        const Expr* q {over(k, 0, fx(k, f, 0), fx(k, f, 1),
                            [&](Kit& kk, const Expr* x, const Expr* i)
                            {
                                return kk.lor(kk.eq(mr(kk, x, i, {0}), N(kk, 0)),
                                              kk.ge_c(mr(kk, x, i, {1}), kk.i32, "0"));
                            })};
        k.req(f, k.land(k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3))), q));
        k.ens(f, k.land(rrange(k, f, 0, 1, 0), k.ge_c(k.R(f), k.i32, "0")));
        const Expr* g {k.ne(code_at(k, f, 0, 1, {0}), N(k, 0))};
        const Stmt* r {k.ret(code_at(k, f, 0, element, {1}))};
        const Stmt* last {k.ret(N(k, 0))};
        f->body = k.blk({k.iff(g, r), last});
        k.done(f);
        if (element != 1)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqm_guard_reads_member",
       "a guard that reads p[i].x before p[i].y under one binder: p[1].y is not negative where p[1].x != 0",
       [=](Kit& k)
       {
           guarded(k, 1);
       });
    lc("fqm_guard_reads_member_fail", "the same returning p[0].y, whose guard was not tested (postcondition)",
       [=](Kit& k)
       {
           guarded(k, 0);
       });

    // ---- arithmetic over two members ----
    const auto summed = [=](Kit& k, bool bounded)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.i32, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        const Expr* q {over(
            k, 0, fx(k, f, 0), fx(k, f, 1),
            [&](Kit& kk, const Expr* x, const Expr* i)
            {
                const Expr* c {kk.land(
                    kk.land(kk.ge_c(mr(kk, x, i, {0}), kk.i32, "0"), kk.le_c(mr(kk, x, i, {0}), kk.i32, "100")),
                    kk.land(kk.ge_c(mr(kk, x, i, {1}), kk.i32, "0"), kk.le_c(mr(kk, x, i, {1}), kk.i32, "100")))};
                return bounded ? kk.land(c, kk.le_c(kk.add(mr(kk, x, i, {0}), mr(kk, x, i, {1})), kk.i32, "150")) : c;
            })};
        k.req(f, k.land(k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3))), q));
        k.ens(f, k.land(rrange(k, f, 0, 1, 0), k.le_c(k.R(f), k.i32, "150")));
        const Stmt* r {k.ret(k.add(code_at(k, f, 0, 1, {0}), code_at(k, f, 0, 1, {1})))};
        f->body = k.blk({r});
        k.done(f);
        if (!bounded)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqm_sum_leaves", "p[i].x + p[i].y <= 150 under one binder: the sum of the two members of p[1]",
       [=](Kit& k)
       {
           summed(k, true);
       });
    lc("fqm_sum_leaves_fail", "the same without the bound of the sum: each member up to 100 gives 200 (postcondition)",
       [=](Kit& k)
       {
           summed(k, false);
       });

    // ---- two slot classes with members ----
    // `sorted`: p[i].x <= p[i + 1].x
    const auto sorted = [=](Kit& k, bool wrong)
    {
        const StructType* P {pair_type(k)};
        reader(
            k, P,
            [&](Kit& kk, Function* f)
            {
                return std::vector<const Expr*> {pairs(kk, 0, fx(kk, f, 0), fx(kk, f, 1),
                                                       [&](Kit& k3, const Expr* x, const Expr* i)
                                                       {
                                                           return k3.le(mr(k3, x, i, {0}),
                                                                        mr(k3, x, k3.add(i, N(k3, 1)), {0}));
                                                       })};
            },
            [&](Kit& kk, Function* f)
            {
                return std::vector<const Expr*> {wrong ? kk.le(code_at(kk, f, 0, 1, {0}), code_at(kk, f, 0, 0, {0}))
                                                       : kk.le(code_at(kk, f, 0, 0, {0}), code_at(kk, f, 0, 1, {0})),
                                                 kk.le(code_at(kk, f, 0, 1, {0}), code_at(kk, f, 0, 2, {0}))};
            },
            wrong ? 0 : -1, "check");
    };
    lc("fqm_two_classes", "p[i].x <= p[i + 1].x, two slot classes of one member each: two neighbours' checks",
       [=](Kit& k)
       {
           sorted(k, false);
       });
    lc("fqm_two_classes_fail", "the same clause and check(p[1].x <= p[0].x): the converse does not follow",
       [=](Kit& k)
       {
           sorted(k, true);
       });
    // two leaves on each side.  Under several read classes a `&&` whose left operand reads memory is refused (record 0061 item 7), so the clause is one comparison:
    // (p[i].x <= p[i + 1].y) == (p[i].y <= p[i + 1].x), four trigger sets
    const auto crossed = [=](Kit& k, bool wrong)
    {
        const StructType* P {pair_type(k)};
        reader(
            k, P,
            [&](Kit& kk, Function* f)
            {
                return std::vector<const Expr*> {
                    pairs(kk, 0, fx(kk, f, 0), fx(kk, f, 1),
                          [&](Kit& k3, const Expr* x, const Expr* i)
                          {
                              const Expr* a {k3.le(mr(k3, x, i, {0}), mr(k3, x, k3.add(i, N(k3, 1)), {1}))};
                              return k3.eq(a, k3.le(mr(k3, x, i, {1}), mr(k3, x, k3.add(i, N(k3, 1)), {0})));
                          })};
            },
            [&](Kit& kk, Function* f)
            {
                const Expr* a {kk.le(code_at(kk, f, 0, 0, {0}), code_at(kk, f, 0, 1, {1}))};
                if (wrong)
                {
                    return std::vector<const Expr*> {a};
                }
                return std::vector<const Expr*> {kk.eq(a, kk.le(code_at(kk, f, 0, 0, {1}), code_at(kk, f, 0, 1, {0})))};
            },
            wrong ? 0 : -1, "check");
    };
    lc("fqm_cross_leaves",
       "two slot classes of two members each, four trigger sets: one comparison over all four reads",
       [=](Kit& k)
       {
           crossed(k, false);
       });
    lc("fqm_cross_leaves_fail", "the same clause and check(p[0].x <= p[1].y): one side of the equality alone",
       [=](Kit& k)
       {
           crossed(k, true);
       });
    // eight trigger sets, the most (record 0082 item 3): two slot classes of two and four members
    const auto members = [](Kit& k, const char* tag, int count)
    {
        static const char* const names[] {"m0", "m1", "m2", "m3", "m4", "m5", "m6", "m7", "m8"};
        std::vector<Kit::P> ms;
        for (int m {0}; m < count; ++m)
        {
            ms.push_back({names[m], k.i32});
        }
        return k.strukt(tag, ms);
    };
    // `0 <= p[i].m && p[i].m <= 100` for the first `count` members, one class
    const auto bounds = [=](Kit& k, int id, const Expr* p, const Expr* n, int count)
    {
        return over(k, id, p, n,
                    [&](Kit& kk, const Expr* x, const Expr* i)
                    {
                        const Expr* c {nullptr};
                        for (int m {0}; m < count; ++m)
                        {
                            const Expr* one {kk.land(kk.ge_c(mr(kk, x, i, {m}), kk.i32, "0"),
                                                     kk.le_c(mr(kk, x, i, {m}), kk.i32, "100"))};
                            c = c == nullptr ? one : kk.land(c, one);
                        }
                        return c;
                    });
    };
    // the sum of the members [first, last) of element `j` of the parameter, in code
    const auto code_sum = [=](Kit& k, Function* f, int j, int first, int last)
    {
        const Expr* c {code_at(k, f, 0, j, {first})};
        for (int m {first + 1}; m < last; ++m)
        {
            c = k.add(c, code_at(k, f, 0, j, {m}));
        }
        return c;
    };
    // `p[i].m0 + p[i].m1 <= p[i + 1].m0 + ... + p[i + 1].m3`
    const auto eight = [=](Kit& k, bool wrong)
    {
        const StructType* S {members(k, "S", 4)};
        reader(
            k, S,
            [&](Kit& kk, Function* f)
            {
                const Expr* b {bounds(kk, 0, fx(kk, f, 0), fx(kk, f, 1), 4)};
                const Expr* q {pairs(kk, 1, fx(kk, f, 0), fx(kk, f, 1),
                                     [&](Kit& k3, const Expr* x, const Expr* i)
                                     {
                                         const auto next = [&](int m)
                                         {
                                             return mr(k3, x, k3.add(i, N(k3, 1)), {m});
                                         };
                                         const Expr* left {k3.add(mr(k3, x, i, {0}), mr(k3, x, i, {1}))};
                                         const Expr* right {k3.add(k3.add(next(0), next(1)), k3.add(next(2), next(3)))};
                                         return k3.le(left, right);
                                     })};
                return std::vector<const Expr*> {b, q};
            },
            [&](Kit& kk, Function* f)
            {
                const int from {wrong ? 1 : 0};
                const Expr* left {code_sum(kk, f, from, 0, 2)};
                return std::vector<const Expr*> {kk.le(left, code_sum(kk, f, 1 - from, 0, 4))};
            },
            wrong ? 0 : -1, "check");
    };
    lc("fqm_eight_sets", "two slot classes of two and four members: eight trigger sets, the limit",
       [=](Kit& k)
       {
           eight(k, false);
       });
    lc("fqm_eight_sets_fail", "the same clause and the converse sums of the two elements (check)",
       [=](Kit& k)
       {
           eight(k, true);
       });
    // ---- nested member steps ----
    const auto nested = [=](Kit& k, bool wrong)
    {
        const StructType* Q {k.strukt("Q", {{"x", k.i32}, {"y", k.i32}})};
        const StructType* T {k.strukt("T", {{"k", k.i32}, {"t", k.st(Q)}})};
        reader(
            k, T,
            [&](Kit& kk, Function* f)
            {
                return std::vector<const Expr*> {over(kk, 0, fx(kk, f, 0), fx(kk, f, 1),
                                                      [&](Kit& k3, const Expr* x, const Expr* i)
                                                      {
                                                          return k3.le(mr(k3, x, i, {1, 0}), mr(k3, x, i, {1, 1}));
                                                      })};
            },
            [&](Kit& kk, Function* f)
            {
                return std::vector<const Expr*> {
                    wrong ? kk.le(code_at(kk, f, 0, 1, {1, 0}), code_at(kk, f, 0, 1, {0}))
                          : kk.le(code_at(kk, f, 0, 1, {1, 0}), code_at(kk, f, 0, 1, {1, 1}))};
            },
            wrong ? 0 : -1, "check");
    };
    lc("fqm_nested_steps", "p[i].t.x <= p[i].t.y: two member steps",
       [=](Kit& k)
       {
           nested(k, false);
       });
    lc("fqm_nested_steps_fail", "the same clause and check(p[1].t.x <= p[1].k): another member",
       [=](Kit& k)
       {
           nested(k, true);
       });

    // ---- a bool leaf and a pointer leaf ----
    // `requires(.. forall (!p[i].used || (p[i].next != NULL && p[i].v >= 0))) ensures(.. forall (!p[i].used || p[i].next != NULL)) { if (p[1].used) check(p[1].v >= 0); }`
    enum class Kinds
    {
        Holds,
        UnguardedCheck,
        UnguardedEnsures
    };
    const auto kinds = [=](Kit& k, Kinds mode)
    {
        StructType* B {k.prog.add_struct("B", "struct B", k.at())};
        k.prog.add_member(B, "used", k.bl, k.at());
        k.prog.add_member(B, "v", k.i32, k.at());
        k.prog.add_member(B, "next", k.ptr(k.st(B)), k.at());
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(B))}, {"n", k.i32}})};
        const Expr* q {over(k, 0, fx(k, f, 0), fx(k, f, 1),
                            [&](Kit& kk, const Expr* x, const Expr* i)
                            {
                                const Expr* c {kk.land(kk.ne(mr(kk, x, i, {2}), kk.nul(kk.ptr(kk.st(B)))),
                                                       kk.ge_c(mr(kk, x, i, {1}), kk.i32, "0"))};
                                return kk.lor(kk.lnot(mr(kk, x, i, {0})), c);
                            })};
        k.req(f, k.land(k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3))), q));
        const Expr* out {rrange(k, f, 0, 1, 0)};
        const Expr* q2 {over(k, 1, fx(k, f, 0), fx(k, f, 1),
                             [&](Kit& kk, const Expr* x, const Expr* i)
                             {
                                 const Expr* linked {kk.ne(mr(kk, x, i, {2}), kk.nul(kk.ptr(kk.st(B))))};
                                 return mode == Kinds::UnguardedEnsures ? linked
                                                                        : kk.lor(kk.lnot(mr(kk, x, i, {0})), linked);
                             })};
        k.ens(f, k.land(out, q2));
        const Expr* used {code_at(k, f, 0, 1, {0})};
        const Stmt* a {k.chk(k.ge_c(code_at(k, f, 0, 1, {1}), k.i32, "0"))};
        const Stmt* r {k.ret(nullptr)};
        f->body = mode == Kinds::UnguardedCheck ? k.blk({a, r}) : k.blk({k.iff(used, a), r});
        k.done(f);
        if (mode == Kinds::UnguardedCheck)
        {
            k.fail("check", a->loc);
        }
        else if (mode == Kinds::UnguardedEnsures)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqm_bool_pointer_leaves", "!p[i].used || (p[i].next != NULL && p[i].v >= 0): a bool leaf and a pointer leaf",
       [=](Kit& k)
       {
           kinds(k, Kinds::Holds);
       });
    lc("fqm_bool_pointer_leaves_fail", "the same clause and check(p[1].v >= 0) without the guard",
       [=](Kit& k)
       {
           kinds(k, Kinds::UnguardedCheck);
       });
    lc("fqm_pointer_leaf_ensures_fail",
       "the same with an ensures that says next != NULL of every element (postcondition)",
       [=](Kit& k)
       {
           kinds(k, Kinds::UnguardedEnsures);
       });

    // ---- `old` of a member read in an `ensures` ----
    // `void f(P *p, int n) requires(owns_range(p, n) && n == 3) ensures(owns_range(p, n) && forall p[i].x == old(p[i].x)) { p[1].y|x = 5; return; }`
    const auto kept = [=](Kit& k, int written)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        k.req(f, k.land(orange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3))));
        const Expr* atom {orange(k, f, 0, 1, 0)};
        const Expr* q {over(k, 0, fx(k, f, 0), fx(k, f, 1),
                            [&](Kit& kk, const Expr* x, const Expr* i)
                            {
                                return kk.eq(mr(kk, x, i, {0}), kk.old(mr(kk, x, i, {0})));
                            })};
        k.ens(f, k.land(atom, q));
        const Stmt* w {k.store(k.mem(k.b.elem_addr(k.pn(f->param_var(0)), N(k, 1), k.at()), written), N(k, 5))};
        const Stmt* r {k.ret(nullptr)};
        f->body = k.blk({w, r});
        k.done(f);
        if (written == 0)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqm_old_other_member_written", "p[i].x == old(p[i].x) for every i after a write of p[1].y",
       [=](Kit& k)
       {
           kept(k, 1);
       });
    lc("fqm_old_member_written_fail", "the same after a write of p[1].x (postcondition)",
       [=](Kit& k)
       {
           kept(k, 0);
       });

    // ---- the unindexed member reads ----
    // `p->x` beside the class reads: p[i].x <= p->x
    const auto below_first = [=](Kit& k, bool wrong)
    {
        const StructType* P {pair_type(k)};
        reader(
            k, P,
            [&](Kit& kk, Function* f)
            {
                return std::vector<const Expr*> {over(kk, 0, fx(kk, f, 0), fx(kk, f, 1),
                                                      [&](Kit& k3, const Expr* x, const Expr* i)
                                                      {
                                                          return k3.le(mr(k3, x, i, {0}), k3.leaf(x, 0));
                                                      })};
            },
            [&](Kit& kk, Function* f)
            {
                return std::vector<const Expr*> {wrong ? kk.le(code_at(kk, f, 0, 0, {0}), code_at(kk, f, 0, 2, {0}))
                                                       : kk.le(code_at(kk, f, 0, 2, {0}), code_at(kk, f, 0, 0, {0}))};
            },
            wrong ? 0 : -1, "check");
    };
    lc("fqm_unindexed_arrow", "p[i].x <= p->x: the member of the first element, read without the binder",
       [=](Kit& k)
       {
           below_first(k, false);
       });
    lc("fqm_unindexed_arrow_fail", "the same clause and check(p[0].x <= p[2].x)",
       [=](Kit& k)
       {
           below_first(k, true);
       });
    // `p[r].x` over the result: `ensures(0 <= result && result < 2 && forall p[i].x <= p[result].x)`
    const auto pick = [=](Kit& k, bool wrong)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.i32, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        k.req(f, k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 2))));
        const Expr* atom {rrange(k, f, 0, 1, 0)};
        const Expr* bounds {k.land(k.ge_c(k.R(f), k.i32, "0"), k.lt(k.R(f), N(k, 2)))};
        const Expr* q {mq(k, 0, "le_at", {fx(k, f, 0), fx(k, f, 1), k.R(f)},
                          [&](const Expr* i, const std::vector<const Expr*>& x)
                          {
                              return k.lor(k.lnot(in(k, i, x[1])), k.le(mr(k, x[0], i, {0}), mr(k, x[0], x[2], {0})));
                          })};
        k.ens(f, k.land(atom, k.land(bounds, q)));
        const Expr* first {k.ge(code_at(k, f, 0, 0, {0}), code_at(k, f, 0, 1, {0}))};
        const Stmt* zero {k.ret(N(k, 0))};
        const Stmt* one {k.ret(N(k, wrong ? 0 : 1))};
        f->body = k.blk({k.iff(first, zero), one});
        k.done(f);
        if (wrong)
        {
            // the rows of the return in order: the two bounds of the result, the quantified clause
            k.fail_only("postcondition", one->loc, 3U, 2U);
        }
    };
    lc("fqm_unindexed_result", "p[i].x <= p[result].x in an `ensures`: the larger of two",
       [=](Kit& k)
       {
           pick(k, false);
       });
    lc("fqm_unindexed_result_fail", "the same returning 0 on both paths (postcondition)",
       [=](Kit& k)
       {
           pick(k, true);
       });

    // ---- fact (b): a scalar read of a member is tied to the ghost of its own leaf at its own slot ----
    // `requires(... n == 3 && p[at].<m> != 0 && forall (i != 0 || 100 / p[i].x >= -100))`: the division of `f__wf` at i == 0 needs p[0].x != 0
    const auto tie = [=](Kit& k, int at, int member, bool arrow, bool ok)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        const Expr* pre {k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3)))};
        const Expr* nz {k.ne(arrow ? k.leaf(fx(k, f, 0), member) : mr(k, fx(k, f, 0), N(k, at), {member}), N(k, 0))};
        const Expr* q {over(k, 0, fx(k, f, 0), fx(k, f, 1),
                            [&](Kit& kk, const Expr* x, const Expr* i)
                            {
                                const Expr* div {kk.div(N(kk, 100), mr(kk, x, i, {0}))};
                                return kk.lor(kk.ne(i, N(kk, 0)), kk.ge_c(div, kk.i32, "-100"));
                            })};
        k.req(f, k.land(k.land(pre, nz), q));
        k.ens(f, rrange(k, f, 0, 1, 0));
        f->body = k.blk({});
        k.done(f);
        if (!ok)
        {
            k.fail("division-by-zero", q->loc);
        }
    };
    lc("fqm_tie_member_of_element", "p[0].x != 0 read by name, then 100 / p[i].x at i == 0 under the binder",
       [=](Kit& k)
       {
           tie(k, 0, 0, false, true);
       });
    lc("fqm_tie_other_slot_fail", "p[1].x != 0 says nothing of p[0].x (division-by-zero)",
       [=](Kit& k)
       {
           tie(k, 1, 0, false, false);
       });
    lc("fqm_tie_other_leaf_fail", "p[0].y != 0 says nothing of p[0].x (division-by-zero)",
       [=](Kit& k)
       {
           tie(k, 0, 1, false, false);
       });
    lc("fqm_tie_arrow", "p->x != 0, then 100 / p[i].x at i == 0 under the binder",
       [=](Kit& k)
       {
           tie(k, 0, 0, true, true);
       });
    lc("fqm_tie_arrow_other_leaf_fail", "p->y != 0 says nothing of p->x (division-by-zero)",
       [=](Kit& k)
       {
           tie(k, 0, 1, true, false);
       });

    // ---- the ghosts of two leaves are two ----
    // `forall (p[i].x >= 1)`, then `forall (100 / p[i].<m> >= 0)`: the second clause's division in `f__wf` is safe by the first only for the same leaf
    const auto two_ghosts = [=](Kit& k, int member)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        const Expr* pre {k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3)))};
        const Expr* first {over(k, 0, fx(k, f, 0), fx(k, f, 1),
                                [&](Kit& kk, const Expr* x, const Expr* i)
                                {
                                    return kk.ge_c(mr(kk, x, i, {0}), kk.i32, "1");
                                })};
        const Expr* second {over(k, 1, fx(k, f, 0), fx(k, f, 1),
                                 [&](Kit& kk, const Expr* x, const Expr* i)
                                 {
                                     const Expr* div {kk.div(N(kk, 100), mr(kk, x, i, {member}))};
                                     return kk.ge_c(div, kk.i32, "-100");
                                 })};
        k.req(f, k.land(k.land(pre, first), second));
        k.ens(f, rrange(k, f, 0, 1, 0));
        f->body = k.blk({});
        k.done(f);
        if (member != 0)
        {
            k.fail("division-by-zero", second->loc);
        }
    };
    lc("fqm_leaf_ghost_same", "p[i].x >= 1, then 100 / p[i].x under a second quantifier",
       [=](Kit& k)
       {
           two_ghosts(k, 0);
       });
    lc("fqm_leaf_ghost_other_fail", "the same with 100 / p[i].y: two leaves are two ghosts (division-by-zero)",
       [=](Kit& k)
       {
           two_ghosts(k, 1);
       });

    // the first line of the method's text that relates a ghost of `p` with a ghost of `q` (a fact over the ghosts' slots), or ""
    const auto relating = [](const std::string& text) -> std::string
    {
        std::istringstream lines {text};
        for (std::string line; std::getline(lines, line);)
        {
            // the two formals' Viper names are `p_p__0` and `p_q__1`; a ghost's name ends its root with them
            if (line.find("forall s: Int :: { hvq_") != std::string::npos &&
                line.find("__p_p__0_") != std::string::npos && line.find("__p_q__1_") != std::string::npos)
            {
                return line;
            }
        }
        return "";
    };

    // ---- fact (c): two formals in one block, per leaf ----
    // `requires(reads_range(p, n) && reads_range(q, n) && n == 3 && forall p[i].x >= 1 && forall q[i].y >= 0 && [q == p &&] 100 / q[0].<m> >= 0)`
    const auto alias = [=](Kit& k, int member, bool aliased)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"q", k.ptr(k.st(P))}, {"n", k.i32}})};
        const Expr* pre {k.land(k.land(rrange(k, f, 0, 2, 0), rrange(k, f, 1, 2, 1)), k.eq(fx(k, f, 2), N(k, 3)))};
        const Expr* first {over(k, 0, fx(k, f, 0), fx(k, f, 2),
                                [&](Kit& kk, const Expr* x, const Expr* i)
                                {
                                    return kk.ge_c(mr(kk, x, i, {0}), kk.i32, "1");
                                })};
        const Expr* second {over(k, 1, fx(k, f, 1), fx(k, f, 2),
                                 [&](Kit& kk, const Expr* x, const Expr* i)
                                 {
                                     return kk.land(kk.ge_c(mr(kk, x, i, {0}), kk.i32, "0"),
                                                    kk.ge_c(mr(kk, x, i, {1}), kk.i32, "0"));
                                 })};
        pre = k.land(k.land(pre, first), second);
        if (aliased)
        {
            pre = k.land(pre, k.eq(fx(k, f, 1), fx(k, f, 0)));
        }
        const Expr* div {k.div(N(k, 100), mr(k, fx(k, f, 1), N(k, 0), {member}))};
        k.req(f, k.land(pre, k.ge_c(div, k.i32, "0")));
        k.ens(f, k.land(rrange(k, f, 0, 2, 0), rrange(k, f, 1, 2, 1)));
        f->body = k.blk({});
        k.done(f);
        if (member != 0 || !aliased)
        {
            k.fail("division-by-zero", div->loc);
        }
        k.text_checks.push_back(
            [=](const std::string& text) -> std::string
            {
                return relating(text).empty() ? "no fact relates the ghosts of p and q" : "";
            });
    };
    lc("fqm_alias_leaf", "q == p: 100 / q[0].x is safe by p's clause through the fact between the two ghosts of x",
       [=](Kit& k)
       {
           alias(k, 0, true);
       });
    lc("fqm_alias_other_leaf_fail", "100 / q[0].y: no fact relates x and y (division-by-zero)",
       [=](Kit& k)
       {
           alias(k, 1, true);
       });
    lc("fqm_alias_without_equality_fail", "without q == p the clause of p says nothing of q (division-by-zero)",
       [=](Kit& k)
       {
           alias(k, 0, false);
       });
    // two structure types of one layout: no fact between their ghosts (record 0082 item 5 (c))
    lc("fqm_two_types_no_fact", "p and q point to two structure types of one layout: no fact relates their ghosts",
       [=](Kit& k)
       {
           const StructType* P {pair_type(k)};
           const StructType* R {k.strukt("R", {{"x", k.i32}, {"y", k.i32}})};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"q", k.ptr(k.st(R))}, {"n", k.i32}})};
           const Expr* pre {k.land(k.land(rrange(k, f, 0, 2, 0), rrange(k, f, 1, 2, 1)), k.eq(fx(k, f, 2), N(k, 3)))};
           const Pred nn {[&](Kit& kk, const Expr* x, const Expr* i)
                          {
                              return kk.ge_c(mr(kk, x, i, {0}), kk.i32, "0");
                          }};
           const Expr* first {over(k, 0, fx(k, f, 0), fx(k, f, 2), nn)};
           const Expr* second {over(k, 1, fx(k, f, 1), fx(k, f, 2), nn)};
           k.req(f, k.land(k.land(pre, first), second));
           k.ens(f, k.land(rrange(k, f, 0, 2, 0), rrange(k, f, 1, 2, 1)));
           f->body = k.blk({});
           k.done(f);
           k.text_checks.push_back(
               [=](const std::string& text) -> std::string
               {
                   const std::string line {relating(text)};
                   return line.empty() ? "" : "a fact between the ghosts of two structure types: " + line;
               });
       });

    // ---- fact (d): the keep facts, per leaf ----
    // A post-state read is tied to the `requires` through a ghost of the post-state, which a quantifier of the `ensures` over that leaf makes (a read outside a
    // quantifier alone has none, for scalars too): `requires(.. && forall (p[i].x >= 1 && p[i].y >= y)) ensures(.. && forall 100 / p[i].<m> >= -100)`.  The row that
    // needs fact (d) is the division of `f__wf`
    const auto post_divides = [=](Kit& k, Function* f, int member) -> const Expr*
    {
        return over(k, 1, fx(k, f, 0), fx(k, f, 1),
                    [&](Kit& kk, const Expr* x, const Expr* i)
                    {
                        return kk.ge_c(kk.div(N(kk, 100), mr(kk, x, i, {member})), kk.i32, "-100");
                    });
    };
    const auto pre_bounds = [=](Kit& k, Function* f, const char* y_low)
    {
        return over(k, 0, fx(k, f, 0), fx(k, f, 1),
                    [&](Kit& kk, const Expr* x, const Expr* i)
                    {
                        return kk.land(kk.ge_c(mr(kk, x, i, {0}), kk.i32, "1"),
                                       kk.ge_c(mr(kk, x, i, {1}), kk.i32, y_low));
                    });
    };
    const auto keep = [=](Kit& k, int member, bool read_only)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        const Expr* atom {read_only ? rrange(k, f, 0, 1, 0) : orange(k, f, 0, 1, 0)};
        const Expr* q {pre_bounds(k, f, "0")};
        k.req(f, k.land(k.land(atom, k.eq(fx(k, f, 1), N(k, 3))), q));
        const Expr* out {read_only ? rrange(k, f, 0, 1, 0) : orange(k, f, 0, 1, 0)};
        const Expr* q2 {post_divides(k, f, member)};
        k.ens(f, k.land(out, q2));
        f->body = k.blk({});
        k.done(f);
        if (member != 0 || !read_only)
        {
            k.fail("division-by-zero", q2->loc);
        }
    };
    lc("fqm_keep_leaf", "reads_range keeps p[i].x to the post-state: the ensures divides by it",
       [=](Kit& k)
       {
           keep(k, 0, true);
       });
    lc("fqm_keep_other_leaf_fail", "the same dividing by p[i].y, which is only non-negative (division-by-zero)",
       [=](Kit& k)
       {
           keep(k, 1, true);
       });
    lc("fqm_keep_owned_fail", "owns_range keeps no value to the post-state (division-by-zero)",
       [=](Kit& k)
       {
           keep(k, 0, false);
       });
    // cell atoms: `reads(p->x)` keeps x alone.  `requires(reads(p->x) && owns(p->y) && n == 1 && forall (p[i].x >= 1 && p[i].y >= 1)) ensures(the same atoms &&
    // forall 100 / p[i].<m> >= -100)`
    const auto cell_keep = [=](Kit& k, int member)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        const Expr* ax {k.b.atom(AtomKind::Reads, k.mem(fx(k, f, 0), 0), 0, k.at())};
        const Expr* ay {k.b.atom(AtomKind::Owns, k.mem(fx(k, f, 0), 1), 1, k.at())};
        const Expr* q {pre_bounds(k, f, "1")};
        k.req(f, k.land(k.land(k.land(ax, ay), k.eq(fx(k, f, 1), N(k, 1))), q));
        const Expr* bx {k.b.atom(AtomKind::Reads, k.mem(fx(k, f, 0), 0), 0, k.at())};
        const Expr* by {k.b.atom(AtomKind::Owns, k.mem(fx(k, f, 0), 1), 1, k.at())};
        const Expr* q2 {post_divides(k, f, member)};
        k.ens(f, k.land(k.land(bx, by), q2));
        f->body = k.blk({});
        k.done(f);
        if (member != 0)
        {
            k.fail("division-by-zero", q2->loc);
        }
    };
    lc("fqm_cell_keeps_leaf", "reads(p->x) keeps p[i].x over one element: the ensures divides by it",
       [=](Kit& k)
       {
           cell_keep(k, 0);
       });
    lc("fqm_cell_keeps_no_owned_leaf_fail", "the same dividing by p[i].y: owns(p->y) keeps nothing (division-by-zero)",
       [=](Kit& k)
       {
           cell_keep(k, 1);
       });

    // ---- the framing: a site of another leaf frames nothing ----
    const auto cell_frame = [=](Kit& k, int member)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        const Expr* ax {k.b.atom(AtomKind::Reads, k.mem(fx(k, f, 0), 0), 0, k.at())};
        const Expr* q {over(k, 0, fx(k, f, 0), fx(k, f, 1),
                            [&](Kit& kk, const Expr* x, const Expr* i)
                            {
                                return kk.ge_c(mr(kk, x, i, {member}), kk.i32, "0");
                            })};
        k.req(f, k.land(k.land(ax, k.eq(fx(k, f, 1), N(k, 1))), q));
        k.ens(f, k.b.atom(AtomKind::Reads, k.mem(fx(k, f, 0), 0), 0, k.at()));
        f->body = k.blk({});
        k.done(f);
        if (member != 0)
        {
            k.fail("permission", q->loc);
        }
    };
    lc("fqm_cell_frames_leaf", "reads(p->x) frames p[i].x over one element",
       [=](Kit& k)
       {
           cell_frame(k, 0);
       });
    lc("fqm_cell_other_leaf_fail", "reads(p->x) frames no p[i].y (permission)",
       [=](Kit& k)
       {
           cell_frame(k, 1);
       });

    // `owns_block(p)` frames the leaves of its one object: `forall p[i].y >= 1` over one element, and over two
    const auto block = [=](Kit& k, int count)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        const Expr* ax {k.b.atom(AtomKind::OwnsBlock, fx(k, f, 0), -1, k.at())};
        const Expr* q {over(k, 0, fx(k, f, 0), fx(k, f, 1),
                            [&](Kit& kk, const Expr* x, const Expr* i)
                            {
                                return kk.ge_c(mr(kk, x, i, {1}), kk.i32, "1");
                            })};
        k.req(f, k.land(k.land(ax, k.eq(fx(k, f, 1), N(k, count))), q));
        k.ens(f, k.b.atom(AtomKind::OwnsBlock, fx(k, f, 0), -1, k.at()));
        const Stmt* c {k.chk(k.ge_c(code_at(k, f, 0, 0, {1}), k.i32, "1"))};
        f->body = k.blk({c});
        k.done(f);
        if (count != 1)
        {
            k.fail("permission", q->loc);
        }
    };
    lc("fqm_block_frames_leaf", "owns_block(p) frames p[0].y",
       [=](Kit& k)
       {
           block(k, 1);
       });
    lc("fqm_block_past_fail", "and not p[1].y (permission)",
       [=](Kit& k)
       {
           block(k, 2);
       });

    // a site of another structure type of the same layout frames nothing: `reads_range(q, 3)` over `R`, the read is of `p` over `P`
    lc("fqm_other_type_site_fail", "reads_range over a structure type of the same layout frames no p[i].x (permission)",
       [=](Kit& k)
       {
           const StructType* P {pair_type(k)};
           const StructType* R {k.strukt("R", {{"x", k.i32}, {"y", k.i32}})};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"q", k.ptr(k.st(R))}, {"n", k.i32}})};
           const Expr* atom {rrange(k, f, 1, 2, 0)};
           const Expr* q {over(k, 0, fx(k, f, 0), fx(k, f, 2),
                               [&](Kit& kk, const Expr* x, const Expr* i)
                               {
                                   return kk.ge_c(mr(kk, x, i, {0}), kk.i32, "0");
                               })};
           k.req(f, k.land(k.land(atom, k.eq(fx(k, f, 2), N(k, 3))), q));
           k.ens(f, rrange(k, f, 1, 2, 0));
           f->body = k.blk({});
           k.done(f);
           k.fail("permission", q->loc);
           k.text_checks.push_back(
               [](const std::string& text) -> std::string
               {
                   return text.find("block_of(loc(block_of(p_p__0), q0)) == block_of(p_q__1)") == std::string::npos
                              ? ""
                              : "the read of p is framed by the site of q";
               });
       });

    // ---- an argument at an offset ----
    // `forall (0 <= i < 2 ==> x[i].x >= 0)` over `p + 1`: the elements p[1] and p[2]
    const auto shifted = [=](Kit& k, int element)
    {
        const StructType* P {pair_type(k)};
        reader(
            k, P,
            [&](Kit& kk, Function* f)
            {
                const Expr* arg {kk.b.text(kk.b.elem_addr(fx(kk, f, 0), N(kk, 1), kk.at(), ElemForm::Add), "p + 1")};
                return std::vector<const Expr*> {over(kk, 0, arg, kk.sub(fx(kk, f, 1), N(kk, 1)),
                                                      [&](Kit& k3, const Expr* x, const Expr* i)
                                                      {
                                                          return k3.ge_c(mr(k3, x, i, {0}), k3.i32, "0");
                                                      })};
            },
            [&](Kit& kk, Function* f)
            {
                return std::vector<const Expr*> {kk.ge_c(code_at(kk, f, 0, element, {0}), kk.i32, "0")};
            },
            element == 0 ? 0 : -1, "check");
    };
    lc("fqm_offset_argument", "p[i].x >= 0 over p + 1 with count n - 1: p[2].x",
       [=](Kit& k)
       {
           shifted(k, 2);
       });
    lc("fqm_offset_argument_fail", "the same clause and check(p[0].x >= 0): below the argument (check)",
       [=](Kit& k)
       {
           shifted(k, 0);
       });

    // ---- a write through another parameter ----
    // `void f(P *p, P *q, int n) requires(owns_range(p, n) && owns_range(q, n) && n == 3) ensures(... && forall q[i].x == old(q[i].x)) { p|q[1].x = 5; return; }`
    const auto other_write = [=](Kit& k, int target)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"q", k.ptr(k.st(P))}, {"n", k.i32}})};
        const Expr* ap {orange(k, f, 0, 2, 0)};
        const Expr* aq {orange(k, f, 1, 2, 1)};
        k.req(f, k.land(k.land(ap, aq), k.eq(fx(k, f, 2), N(k, 3))));
        const Expr* bp {orange(k, f, 0, 2, 0)};
        const Expr* bq {orange(k, f, 1, 2, 1)};
        const Expr* q {over(k, 0, fx(k, f, 1), fx(k, f, 2),
                            [&](Kit& kk, const Expr* x, const Expr* i)
                            {
                                return kk.eq(mr(kk, x, i, {0}), kk.old(mr(kk, x, i, {0})));
                            })};
        k.ens(f, k.land(k.land(bp, bq), q));
        const Stmt* w {k.store(k.mem(k.b.elem_addr(k.pn(f->param_var(target)), N(k, 1), k.at()), 0), N(k, 5))};
        const Stmt* r {k.ret(nullptr)};
        f->body = k.blk({w, r});
        k.done(f);
        if (target == 1)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("fqm_old_write_through_other", "q[i].x == old(q[i].x) after a write of p[1].x, p and q owned apart",
       [=](Kit& k)
       {
           other_write(k, 0);
       });
    lc("fqm_old_write_through_same_fail", "the same after a write of q[1].x (postcondition)",
       [=](Kit& k)
       {
           other_write(k, 1);
       });

    // ---- calls ----
    // a caller establishes the clause over a local array of structures
    const auto establish = [=](Kit& k, bool bad)
    {
        Function* callee {ordered(k, true)};
        const StructType* P {callee->params[0U].type.pointee->struct_type};
        Function* f {k.fn("c", k.vd)};
        Var* v {f->new_local("v", k.prog.array_of(k.st(P), 3U), k.at())};
        f->mark_address_taken(v);
        std::vector<const Stmt*> st {k.decl(v, nullptr)};
        for (int i {0}; i < 3; ++i)
        {
            const Expr* e0 {k.b.elem_addr(k.addr(v), N(k, i), k.at())};
            st.push_back(k.store(k.mem(e0, 0), N(k, bad && i == 1 ? 7 : i)));
            const Expr* e1 {k.b.elem_addr(k.addr(v), N(k, i), k.at())};
            st.push_back(k.store(k.mem(e1, 1), N(k, i + 1)));
        }
        const Expr* call {k.call(callee, {k.b.elem_addr(k.addr(v), N(k, 0), k.at()), N(k, 3)})};
        st.push_back(k.es(call));
        f->body = k.blkc(std::move(st));
        k.done(f);
        if (bad)
        {
            // the rows of the call in order: `n == 3`, the quantified clause
            k.fail_only("precondition", call->loc, 2U, 1U);
        }
    };
    lc("fqm_call_establishes",
       "a local array of three structures meets the callee's quantified clause over two members",
       [=](Kit& k)
       {
           establish(k, false);
       });
    lc("fqm_call_establishes_fail", "the same with v[1].x above v[1].y (precondition)",
       [=](Kit& k)
       {
           establish(k, true);
       });
    // a caller uses a callee's quantified `ensures` through one member
    const auto use = [=](Kit& k, int member)
    {
        const StructType* P {pair_type(k)};
        Function* g {k.fn("fill", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        k.req(g, k.land(orange(k, g, 0, 1, 0), k.eq(fx(k, g, 1), N(k, 3))));
        const Expr* out {orange(k, g, 0, 1, 0)};
        const Expr* q {over(k, 0, fx(k, g, 0), fx(k, g, 1),
                            [&](Kit& kk, const Expr* x, const Expr* i)
                            {
                                return kk.ge_c(mr(kk, x, i, {0}), kk.i32, "0");
                            })};
        k.ens(g, k.land(out, q));
        k.trusted(g);
        Function* f {k.fn("c", k.vd)};
        Var* v {f->new_local("v", k.prog.array_of(k.st(P), 3U), k.at())};
        f->mark_address_taken(v);
        std::vector<const Stmt*> st {k.decl(v, nullptr)};
        for (int i {0}; i < 3; ++i)
        {
            const Expr* e0 {k.b.elem_addr(k.addr(v), N(k, i), k.at())};
            st.push_back(k.store(k.mem(e0, 0), N(k, 1)));
            const Expr* e1 {k.b.elem_addr(k.addr(v), N(k, i), k.at())};
            st.push_back(k.store(k.mem(e1, 1), N(k, 1)));
        }
        st.push_back(k.es(k.call(g, {k.b.elem_addr(k.addr(v), N(k, 0), k.at()), N(k, 3)})));
        const Stmt* c {k.chk(k.ge_c(mr(k, k.addr(v), N(k, 1), {member}), k.i32, "0"))};
        st.push_back(c);
        f->body = k.blkc(std::move(st));
        k.done(f);
        if (member != 0)
        {
            k.fail("check", c->loc);
        }
    };
    lc("fqm_call_use_member", "the callee's ensures says every p[i].x is not negative: the caller reads v[1].x",
       [=](Kit& k)
       {
           use(k, 0);
       });
    lc("fqm_call_use_other_member_fail", "the same ensures says nothing of v[1].y (check)",
       [=](Kit& k)
       {
           use(k, 1);
       });

    // ---- refused by check_program alone (the encoder refuses most of them first) ----
    // `requires(reads_range(p, n) && forall body)` over `struct B {int x; int y; B *next;}`
    const auto refused =
        [=](const char* name, const char* text,
            const std::function<const Expr*(Kit&, const Expr* x, const Expr* i, const StructType*)>& mk)
    {
        rc(name, text,
           [=](Kit& k)
           {
               StructType* B {k.prog.add_struct("B", "struct B", k.at())};
               k.prog.add_member(B, "x", k.i32, k.at());
               k.prog.add_member(B, "a", k.prog.array_of(k.i32, 2U), k.at());
               k.prog.add_member(B, "next", k.ptr(k.st(B)), k.at());
               Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(B))}, {"n", k.i32}})};
               const Expr* atom {rrange(k, f, 0, 1, 0)};
               const Expr* q {over(k, 0, fx(k, f, 0), fx(k, f, 1),
                                   [&](Kit& kk, const Expr* x, const Expr* i)
                                   {
                                       return mk(kk, x, i, B);
                                   })};
               k.req(f, k.land(atom, q));
               f->body = k.blk({});
               k.done(f);
           });
    };
    refused("fqm_rej_element_address_value", "used as a value over a base that is not a pointer parameter",
            [=](Kit& k, const Expr* x, const Expr* i, const StructType*)
            {
                return k.ne(mr(k, x, i, {2}), k.b.elem_addr(x, i, k.at()));
            });
    refused("fqm_rej_member_address_value",
            "a construct in the body of a quantifier that the quantifier does not admit",
            [=](Kit& k, const Expr* x, const Expr* i, const StructType*)
            {
                const Expr* a {k.mem(k.b.elem_addr(x, i, k.at()), 0)};
                return k.land(k.ge_c(mr(k, x, i, {0}), k.i32, "0"), k.ne(a, k.nul(k.ptr(k.i32))));
            });
    refused("fqm_rej_pointer_plus_bound", "used as a value over a base that is not a pointer parameter",
            [=](Kit& k, const Expr* x, const Expr* i, const StructType*)
            {
                return k.land(k.ge_c(mr(k, x, i, {0}), k.i32, "0"),
                              k.ne(mr(k, x, i, {2}), k.b.elem_addr(x, i, k.at(), ElemForm::Add)));
            });
    refused("fqm_rej_second_index", "members and globals under a binder",
            [=](Kit& k, const Expr* x, const Expr* i, const StructType*)
            {
                const Expr* a {k.mem(k.b.elem_addr(x, i, k.at()), 1)};
                return k.ge_c(k.deref(k.b.elem_addr(a, N(k, 0), k.at())), k.i32, "0");
            });
    refused("fqm_rej_load_in_chain", "members and globals under a binder",
            [=](Kit& k, const Expr* x, const Expr* i, const StructType*)
            {
                return k.ge_c(k.leaf(mr(k, x, i, {2}), 0), k.i32, "0");
            });
    refused("fqm_rej_whole_structure", "a whole structure read as a value in the body of a quantifier",
            [=](Kit& k, const Expr* x, const Expr* i, const StructType*)
            {
                const Expr* a {k.deref(k.b.elem_addr(x, i, k.at()))};
                const Expr* b {k.deref(k.b.elem_addr(x, i, k.at()))};
                return k.eq(a, b);
            });
    // a member of a structure that the range atom itself refuses: an `owning` member
    rc("fqm_rej_owning_member_structure", "members and globals under a binder",
       [=](Kit& k)
       {
           StructType* O {k.prog.add_struct("O", "struct O", k.at())};
           k.prog.add_member(O, "x", k.i32, k.at());
           k.prog.add_member(O, "q", k.ptr(k.i32), k.at());
           O->members[1U].owning = true;
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(O))}, {"n", k.i32}})};
           const Expr* q {over(k, 0, fx(k, f, 0), fx(k, f, 1),
                               [&](Kit& kk, const Expr* x, const Expr* i)
                               {
                                   return kk.ge_c(mr(kk, x, i, {0}), kk.i32, "0");
                               })};
           k.req(f, q);
           f->body = k.blk({});
           k.done(f);
       });
    // loop invariants and `check`s over a member read keep their refusal
    const auto at_site = [=](const char* name, bool loop)
    {
        rc(name, "members and globals under a binder",
           [=](Kit& k)
           {
               const StructType* P {pair_type(k)};
               Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
               k.req(f, k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3))));
               k.ens(f, rrange(k, f, 0, 1, 0));
               const Expr* q {over(k, 0, k.pn(f->param_var(0)), k.pv(f, 1),
                                   [&](Kit& kk, const Expr* x, const Expr* i)
                                   {
                                       return kk.ge_c(mr(kk, x, i, {0}), kk.i32, "0");
                                   })};
               if (loop)
               {
                   Var* i {k.local(f, "i", k.i32)};
                   const Stmt* lp {
                       k.whl(k.lt(k.v(i), N(k, 3)), {k.cl(q)}, {k.cl(k.sub(N(k, 3), k.v(i)))}, k.blk({k.incS(i)}))};
                   f->body = k.blk({k.decl(i, N(k, 0)), lp});
               }
               else
               {
                   f->body = k.blk({k.chk(q)});
               }
               k.done(f);
           });
    };
    at_site("fqm_rej_loop_invariant", true);
    at_site("fqm_rej_check", false);
    rc("fqm_rej_pure_own_requires", "members and globals under a binder",
       [=](Kit& k)
       {
           const StructType* P {pair_type(k)};
           Function* g {k.fn("g", k.i32, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
           g->pure = true;
           const Expr* q {over(k, 0, fx(k, g, 0), fx(k, g, 1),
                               [&](Kit& kk, const Expr* x, const Expr* i)
                               {
                                   return kk.ge_c(mr(kk, x, i, {0}), kk.i32, "0");
                               })};
           k.req(g, q);
           g->pure_body = N(k, 0);
           k.done(g);
       });
    // nine trigger sets: two slot classes of three members each, and one class of nine
    rc("fqm_rej_nine_trigger_sets", "more than 8 trigger sets",
       [=](Kit& k)
       {
           const StructType* S {members(k, "S", 3)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}, {"n", k.i32}})};
           const Expr* pre {k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3)))};
           const Expr* q {pairs(k, 0, fx(k, f, 0), fx(k, f, 1),
                                [&](Kit& kk, const Expr* x, const Expr* i)
                                {
                                    const auto sum = [&](const Expr* at)
                                    {
                                        return kk.add(kk.add(mr(kk, x, at, {0}), mr(kk, x, at, {1})),
                                                      mr(kk, x, at, {2}));
                                    };
                                    return kk.le(sum(i), sum(kk.add(i, N(kk, 1))));
                                })};
           k.req(f, k.land(pre, q));
           f->body = k.blk({});
           k.done(f);
       });
    rc("fqm_rej_nine_members", "more than 8 trigger sets",
       [=](Kit& k)
       {
           const StructType* S {members(k, "S", 9)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}, {"n", k.i32}})};
           k.req(f, k.land(rrange(k, f, 0, 1, 0), bounds(k, 0, fx(k, f, 0), fx(k, f, 1), 9)));
           f->body = k.blk({});
           k.done(f);
       });
    // a marked parameter behind a member step is a marked read (record 0082 item 4, question 1963), an offset argument included
    const auto marked = [=](const char* name, bool offset)
    {
        rc(name, "and a contract reads `*p`",
           [=](Kit& k)
           {
               const StructType* P {pair_type(k)};
               Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
               f->params[0U].init = InitMarker::MustInit;
               const Expr* in_atom {orange(k, f, 0, 1, 0)};
               const Expr* arg {offset ? k.b.text(k.b.elem_addr(fx(k, f, 0), N(k, 1), k.at(), ElemForm::Add), "p + 1")
                                       : fx(k, f, 0)};
               const Expr* count {k.sub(fx(k, f, 1), N(k, 1))};
               const Expr* q {over(k, 0, arg, count,
                                   [&](Kit& kk, const Expr* x, const Expr* i)
                                   {
                                       return kk.ge_c(mr(kk, x, i, {0}), kk.i32, "0");
                                   })};
               k.req(f, k.land(k.land(in_atom, k.eq(fx(k, f, 1), N(k, 3))), q));
               k.ens(f, orange(k, f, 0, 1, 0));
               f->body = k.blk({});
               k.done(f);
           });
    };
    // a root that is no formal, past the checker: a global array of structures as the pointer argument, whose member reads F1a neither frames nor keys
    ru("fqm_lower_global_array_argument", "whose pointer argument is no parameter that points to a structure",
       [=](Kit& k)
       {
           const StructType* P {pair_type(k)};
           Global* g {k.prog.add_global("g", k.prog.array_of(k.st(P), 4U), k.at(), nullptr)};
           Function* f {k.fn("f", k.vd)};
           const Expr* i {k.b.bound(0, k.i32.int_type, "i", k.at())};
           const Expr* x {k.b.forall_arg(0, 0, k.ptr(k.st(P)), "x", k.at())};
           const Expr* body {k.lor(k.lnot(in(k, i, N(k, 4))), k.ge_c(mr(k, x, i, {0}), k.i32, "0"))};
           k.req(f, k.b.forall(0, k.i32.int_type, body, {k.b.global_addr(g, k.at())}, "forall(all)", "all", k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    marked("fqm_rej_marked_member_read", false);
    marked("fqm_rej_marked_member_read_at_an_offset", true);
}

} // namespace
