// (included by selftest.cpp) M4.5e3 session 3, Part F1b (record 0082 items 1 to 4): a read of a member of the indexed element (`p[i].x`) and the unindexed `p[r].m` and
// `p->m` beside it, in a loop invariant and in a `check`: over a parameter's range, a local array of structures and a global array of structures.  Each program that verifies
// has a twin that fails at its own row; `rc` is check_program's refusal.
namespace {

void define_fqm_code_cases()
{
    const auto N = [](Kit& k, int v)
    {
        return k.num(k.i32, std::to_string(v));
    };
    const auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    // the address `base[idx].m1.m2...`
    const auto at_ = [](Kit& k, const Expr* base, const Expr* idx, const std::vector<int>& path)
    {
        const Expr* a {k.b.elem_addr(base, idx, k.at())};
        for (const int m : path)
        {
            a = k.mem(a, m);
        }
        return a;
    };
    const auto mr = [=](Kit& k, const Expr* base, const Expr* idx, const std::vector<int>& path)
    {
        return k.deref(at_(k, base, idx, path));
    };
    const auto wr = [=](Kit& k, const Expr* base, const Expr* idx, const std::vector<int>& path, const Expr* v)
    {
        return k.store(at_(k, base, idx, path), v);
    };
    const auto in = [=](Kit& k, const Expr* i, const Expr* n)
    {
        return k.land(k.ge_c(i, k.i32, "0"), k.lt(i, n));
    };
    // `cerastes_forall(<name>, args...)`, its body built over the bound variable and the arguments; a named array stands for the pointer to its element
    using Body = std::function<const Expr*(const Expr*, const std::vector<const Expr*>&)>;
    const auto mq = [](Kit& k, int id, const char* name, const std::vector<const Expr*>& args, const Body& body)
    {
        const Expr* i {k.b.bound(id, k.i32.int_type, "i", k.at())};
        std::vector<const Expr*> a;
        for (size_t j {0U}; j < args.size(); ++j)
        {
            const Type& at {args[j]->type};
            a.push_back(k.b.forall_arg(id, static_cast<int>(j),
                                       at.is_ptr() && at.pointee->is_array() ? k.ptr(*at.pointee->element) : at, "x",
                                       k.at()));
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
    // `p[j].m <op> v` for the member path `m`
    const auto member_eq = [=](const std::vector<int>& path, int v) -> Pred
    {
        return [=](Kit& k, const Expr* x, const Expr* j)
        {
            return k.eq(mr(k, x, j, path), N(k, v));
        };
    };
    const auto member_ge = [=](const std::vector<int>& path, int v) -> Pred
    {
        return [=](Kit& k, const Expr* x, const Expr* j)
        {
            return k.ge(mr(k, x, j, path), N(k, v));
        };
    };
    const auto pair_type = [](Kit& k)
    {
        return k.strukt("P", {{"x", k.i32}, {"y", k.i32}});
    };
    const auto rrange = [=](Kit& k, Function* f, int p, int n, int amount)
    {
        return k.b.range_atom(AtomKind::ReadsRange, fx(k, f, p), fx(k, f, n), amount, k.at());
    };
    const auto orange = [=](Kit& k, Function* f, int p, int n, int amount)
    {
        return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, p), fx(k, f, n), amount, k.at());
    };

    // ---- a loop over a parameter's range ----
    // `void f(S *p, int n) requires(owns_range(p, n) && n == 3 && <pre>) ensures(owns_range(p, n) && <post>)
    //    { int i = 0; while (i < n) invariant(0 <= i && i <= n) invariant(<inv>) decreases(n - i) { <body>; i++; } }`
    // `inv` and `post` are built over the parameter's copy (its value in the loop) and the loop counter
    struct Loop
    {
        std::vector<const Expr*> q;
        std::vector<SrcLoc> clause;
    };
    using Pre = std::function<std::vector<const Expr*>(Kit&, Function*)>;
    using Inv = std::function<std::vector<const Expr*>(Kit&, Function*, const Var*)>;
    using Stmts = std::function<std::vector<const Stmt*>(Kit&, Function*, const Var*)>;
    using Post = std::function<std::vector<const Expr*>(Kit&, Function*)>;
    const auto ploop = [=](Kit& k, const StructType* S, bool owns, const Pre& pre, const Inv& inv, const Stmts& body,
                           const Post& post, Loop* info)
    {
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}, {"n", k.i32}})};
        const Expr* atom {owns ? orange(k, f, 0, 1, 0) : rrange(k, f, 0, 1, 0)};
        const Expr* req {k.land(atom, k.eq(fx(k, f, 1), N(k, 3)))};
        if (pre)
        {
            for (const Expr* c : pre(k, f))
            {
                req = k.land(req, c);
            }
        }
        k.req(f, req);
        const Expr* ens {owns ? orange(k, f, 0, 1, 0) : rrange(k, f, 0, 1, 0)};
        if (post)
        {
            for (const Expr* c : post(k, f))
            {
                ens = k.land(ens, c);
            }
        }
        k.ens(f, ens);
        Var* i {k.local(f, "i", k.i32)};
        std::vector<Clause> invs {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pv(f, 1))))};
        for (const Expr* c : inv(k, f, i))
        {
            invs.push_back(k.cl(c));
            if (info != nullptr)
            {
                info->q.push_back(c);
                info->clause.push_back(invs.back().loc);
            }
        }
        std::vector<const Stmt*> st {body ? body(k, f, i) : std::vector<const Stmt*> {}};
        st.push_back(k.incS(i));
        const Stmt* lp {k.whl(k.lt(k.v(i), k.pv(f, 1)), invs, {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, k.blk(st))};
        f->body = k.blk({k.decl(i, N(k, 0)), lp});
        k.done(f);
    };

    // the fill loop: `p[i].x = <value>` under the invariant `forall(p, i): p[j].x == 0`; the ensures says the same of `n` elements
    // mode 0 fill, 1 writes 1, 2 the invariant speaks of all `n` elements (false at entry)
    const auto fill = [=](Kit& k, int mode, Loop* info)
    {
        const StructType* P {pair_type(k)};
        ploop(
            k, P, true, nullptr,
            [&](Kit& kk, Function* f, const Var* i)
            {
                return std::vector<const Expr*> {
                    over(kk, 0, kk.pn(f->param_var(0)), mode == 2 ? kk.pv(f, 1) : kk.v(i), member_eq({0}, 0))};
            },
            [&](Kit& kk, Function* f, const Var* i)
            {
                return std::vector<const Stmt*> {
                    wr(kk, kk.pn(f->param_var(0)), kk.v(i), {0}, N(kk, mode == 1 ? 1 : 0))};
            },
            [&](Kit& kk, Function* f)
            {
                return std::vector<const Expr*> {over(kk, 1, fx(kk, f, 0), fx(kk, f, 1), member_eq({0}, 0))};
            },
            info);
    };
    lc("fqm_loop_fill",
       "p[i].x = 0 over owns_range(p, n): the invariant frames p[j].x by the range, and the ensures follows",
       [=](Kit& k)
       {
           fill(k, 0, nullptr);
       });
    lc("fqm_loop_fill_value", "the body writes 1: not preserved (invariant-preserved at the clause)",
       [=](Kit& k)
       {
           Loop info;
           fill(k, 1, &info);
           k.fail("invariant-preserved", info.clause[0]);
       });
    lc("fqm_loop_fill_entry", "the invariant speaks of all n elements, none written yet: invariant-entry at the clause",
       [=](Kit& k)
       {
           Loop info;
           fill(k, 2, &info);
           k.fail("invariant-entry", info.clause[0]);
       });

    // two leaves under one binder: `p[j].x == 0 && p[j].y == 1`
    const auto two = [=](Kit& k, int y, Loop* info)
    {
        const StructType* P {pair_type(k)};
        ploop(
            k, P, true, nullptr,
            [&](Kit& kk, Function* f, const Var* i)
            {
                return std::vector<const Expr*> {over(kk, 0, kk.pn(f->param_var(0)), kk.v(i),
                                                      [&](Kit& k3, const Expr* x, const Expr* j)
                                                      {
                                                          return k3.land(k3.eq(mr(k3, x, j, {0}), N(k3, 0)),
                                                                         k3.eq(mr(k3, x, j, {1}), N(k3, 1)));
                                                      })};
            },
            [&](Kit& kk, Function* f, const Var* i)
            {
                return std::vector<const Stmt*> {wr(kk, kk.pn(f->param_var(0)), kk.v(i), {0}, N(kk, 0)),
                                                 wr(kk, kk.pn(f->param_var(0)), kk.v(i), {1}, N(kk, y))};
            },
            nullptr, info);
    };
    lc("fqm_loop_two_leaves", "two leaves of one element under one binder, both written",
       [=](Kit& k)
       {
           two(k, 1, nullptr);
       });
    lc("fqm_loop_two_leaves_wrong", "the second leaf written with 2: invariant-preserved",
       [=](Kit& k)
       {
           Loop info;
           two(k, 2, &info);
           k.fail("invariant-preserved", info.clause[0]);
       });

    // a guard that reads a member, a `bool` leaf: `!p[j].used || p[j].x == 0`
    const auto guarded = [=](Kit& k, int x, Loop* info)
    {
        const StructType* B {k.strukt("B", {{"used", k.bl}, {"x", k.i32}})};
        ploop(
            k, B, true, nullptr,
            [&](Kit& kk, Function* f, const Var* i)
            {
                return std::vector<const Expr*> {over(kk, 0, kk.pn(f->param_var(0)), kk.v(i),
                                                      [&](Kit& k3, const Expr* a, const Expr* j)
                                                      {
                                                          return k3.lor(k3.lnot(mr(k3, a, j, {0})),
                                                                        k3.eq(mr(k3, a, j, {1}), N(k3, 0)));
                                                      })};
            },
            [&](Kit& kk, Function* f, const Var* i)
            {
                return std::vector<const Stmt*> {wr(kk, kk.pn(f->param_var(0)), kk.v(i), {0}, kk.yes()),
                                                 wr(kk, kk.pn(f->param_var(0)), kk.v(i), {1}, N(kk, x))};
            },
            nullptr, info);
    };
    lc("fqm_loop_guard_bool", "a guard that reads a bool member, and the member behind it",
       [=](Kit& k)
       {
           guarded(k, 0, nullptr);
       });
    lc("fqm_loop_guard_bool_wrong", "a used element with x == 1: invariant-preserved",
       [=](Kit& k)
       {
           Loop info;
           guarded(k, 1, &info);
           k.fail("invariant-preserved", info.clause[0]);
       });

    // two slot classes with members: `p[j].x <= 5` and `p[j].x <= p[j + 1].x`
    const auto neighbours = [=](Kit& k, int v, Loop* info)
    {
        const StructType* P {pair_type(k)};
        ploop(
            k, P, true, nullptr,
            [&](Kit& kk, Function* f, const Var* i)
            {
                return std::vector<const Expr*> {over(kk, 0, kk.pn(f->param_var(0)), kk.v(i),
                                                      [&](Kit& k3, const Expr* x, const Expr* j)
                                                      {
                                                          return k3.le(mr(k3, x, j, {0}), N(k3, 5));
                                                      }),
                                                 pairs(kk, 1, kk.pn(f->param_var(0)), kk.v(i),
                                                       [&](Kit& k3, const Expr* x, const Expr* j)
                                                       {
                                                           return k3.le(mr(k3, x, j, {0}),
                                                                        mr(k3, x, k3.add(j, N(k3, 1)), {0}));
                                                       })};
            },
            [&](Kit& kk, Function* f, const Var* i)
            {
                return std::vector<const Stmt*> {wr(kk, kk.pn(f->param_var(0)), kk.v(i), {0}, N(kk, v))};
            },
            nullptr, info);
    };
    lc("fqm_loop_pairs", "two slot classes with members: every new neighbour pair is ordered",
       [=](Kit& k)
       {
           neighbours(k, 5, nullptr);
       });
    lc("fqm_loop_pairs_wrong", "x = -1 after elements that are 5 or less: the pairs clause is not preserved",
       [=](Kit& k)
       {
           Loop info;
           neighbours(k, -1, &info);
           k.fail("invariant-preserved", info.clause[1]);
       });

    // nested member steps: `p[j].t.x == 0`; the twin writes the sibling `t.y`
    const auto nested = [=](Kit& k, int written, Loop* info)
    {
        const StructType* Q {k.strukt("Q", {{"x", k.i32}, {"y", k.i32}})};
        const StructType* T {k.strukt("T", {{"t", k.st(Q)}, {"z", k.bl}})};
        ploop(
            k, T, true, nullptr,
            [&](Kit& kk, Function* f, const Var* i)
            {
                return std::vector<const Expr*> {over(kk, 0, kk.pn(f->param_var(0)), kk.v(i), member_eq({0, 0}, 0))};
            },
            [&](Kit& kk, Function* f, const Var* i)
            {
                return std::vector<const Stmt*> {wr(kk, kk.pn(f->param_var(0)), kk.v(i), {0, written}, N(kk, 0))};
            },
            nullptr, info);
    };
    lc("fqm_loop_nested", "nested member steps, p[j].t.x",
       [=](Kit& k)
       {
           nested(k, 0, nullptr);
       });
    lc("fqm_loop_nested_sibling", "the body writes t.y for t.x: invariant-preserved",
       [=](Kit& k)
       {
           Loop info;
           nested(k, 1, &info);
           k.fail("invariant-preserved", info.clause[0]);
       });

    // ---- the unindexed `p[r].x` and `p->x` beside the binder ----
    // the search for the largest member: `while (i < n) invariant(0 <= r && r < i) invariant(forall(p, i): p[j].x <= p[r].x)`, over reads_range
    const auto search = [=](Kit& k, bool strict, Loop* info)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        k.req(f, k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3))));
        k.ens(f, rrange(k, f, 0, 1, 0));
        Var* r {k.local(f, "r", k.i32)};
        Var* i {k.local(f, "i", k.i32)};
        // `r` is an argument of the quantifier's function (the body reads no local)
        const Expr* q {mq(k, 0, "below", {k.pn(f->param_var(0)), k.v(i), k.v(r)},
                          [&](const Expr* j, const std::vector<const Expr*>& x)
                          {
                              const Expr* a {mr(k, x[0], j, {0})};
                              const Expr* b {mr(k, x[0], x[2], {0})};
                              return k.lor(k.lnot(in(k, j, x[1])), strict ? k.lt(a, b) : k.le(a, b));
                          })};
        const Clause ranges {k.cl(k.land(k.land(k.ge_c(k.v(r), k.i32, "0"), k.lt(k.v(r), k.v(i))),
                                         k.land(k.ge_c(k.v(i), k.i32, "1"), k.le(k.v(i), k.pv(f, 1)))))};
        const Clause user {k.cl(q)};
        if (info != nullptr)
        {
            info->q.push_back(q);
            info->clause.push_back(user.loc);
        }
        const Stmt* upd {
            k.iff(k.gt(mr(k, k.pn(f->param_var(0)), k.v(i), {0}), mr(k, k.pn(f->param_var(0)), k.v(r), {0})),
                  k.asg(r, k.v(i)))};
        const Stmt* lp {k.whl(k.lt(k.v(i), k.pv(f, 1)), {ranges, user}, {k.cl(k.sub(k.pv(f, 1), k.v(i)))},
                              k.blk({upd, k.incS(i)}))};
        const Stmt* c {
            k.chk(k.le(mr(k, k.pn(f->param_var(0)), N(k, 0), {0}), mr(k, k.pn(f->param_var(0)), k.v(r), {0})))};
        f->body = k.blk({k.decl(r, N(k, 0)), k.decl(i, N(k, 1)), lp, c});
        k.done(f);
    };
    lc("fqm_loop_search", "the largest member so far, p[r].x beside the binder, and the fact after the loop",
       [=](Kit& k)
       {
           search(k, false, nullptr);
       });
    lc("fqm_loop_search_strict", "strictly less than p[r].x: false of p[r] itself at entry (invariant-entry)",
       [=](Kit& k)
       {
           Loop info;
           search(k, true, &info);
           k.fail("invariant-entry", info.clause[0]);
       });
    // `p->x` beside the binder: `forall(p, i): p[j].x <= p->x`, from the same fact in the requires
    const auto arrow = [=](Kit& k, bool fact, Loop* info)
    {
        const StructType* P {pair_type(k)};
        const Pred below_first {[=](Kit& kk, const Expr* x, const Expr* j)
                                {
                                    return kk.le(mr(kk, x, j, {0}), kk.deref(kk.mem(x, 0)));
                                }};
        ploop(
            k, P, false,
            [&](Kit& kk, Function* f)
            {
                return fact ? std::vector<const Expr*> {over(kk, 1, fx(kk, f, 0), fx(kk, f, 1), below_first)}
                            : std::vector<const Expr*> {};
            },
            [&](Kit& kk, Function* f, const Var* i)
            {
                return std::vector<const Expr*> {over(kk, 0, kk.pn(f->param_var(0)), kk.v(i), below_first)};
            },
            nullptr, nullptr, info);
    };
    lc("fqm_loop_arrow", "p->x beside the binder: the fact of the requires is carried by the loop",
       [=](Kit& k)
       {
           arrow(k, true, nullptr);
       });
    lc("fqm_loop_arrow_nofact", "without the requires fact the clause is not preserved",
       [=](Kit& k)
       {
           Loop info;
           arrow(k, false, &info);
           k.fail("invariant-preserved", info.clause[0]);
       });

    // ---- the flip of `fqm_rej_loop_invariant`: the program as it stood, and with the fact in its requires ----
    const auto flip_loop = [=](Kit& k, bool fact, SrcLoc* clause)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        const Expr* pre {k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3)))};
        if (fact)
        {
            pre = k.land(pre, over(k, 1, fx(k, f, 0), fx(k, f, 1), member_ge({0}, 0)));
        }
        k.req(f, pre);
        k.ens(f, rrange(k, f, 0, 1, 0));
        const Expr* q {over(k, 0, k.pn(f->param_var(0)), k.pv(f, 1), member_ge({0}, 0))};
        Var* i {k.local(f, "i", k.i32)};
        const Clause user {k.cl(q)};
        const Stmt* lp {k.whl(k.lt(k.v(i), N(k, 3)), {user}, {k.cl(k.sub(N(k, 3), k.v(i)))}, k.blk({k.incS(i)}))};
        f->body = k.blk({k.decl(i, N(k, 0)), lp});
        k.done(f);
        *clause = user.loc;
    };
    lc("fqm_loop_invariant_holds", "the program of fqm_rej_loop_invariant, with the fact in its requires: verifies",
       [=](Kit& k)
       {
           SrcLoc clause;
           flip_loop(k, true, &clause);
       });
    lc("fqm_loop_invariant_nofact", "the program of fqm_rej_loop_invariant as it stood: invariant-entry",
       [=](Kit& k)
       {
           SrcLoc clause;
           flip_loop(k, false, &clause);
           k.fail("invariant-entry", clause);
       });

    // ---- the end of the body is framed on its own (a lost framing `assert` there changes the category) ----
    // reads_range(p, 2); `forall(p, i + 1)` with `past`: at entry and after the first turn framed, after the second p[2] is not
    const auto frame_end = [=](Kit& k, bool past, Loop* info)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        k.req(f, k.land(k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 2))),
                        over(k, 1, fx(k, f, 0), fx(k, f, 1), member_ge({0}, 0))));
        k.ens(f, rrange(k, f, 0, 1, 0));
        Var* i {k.local(f, "i", k.i32)};
        const Expr* q {over(k, 0, k.pn(f->param_var(0)), past ? k.add(k.v(i), N(k, 1)) : k.v(i), member_ge({0}, 0))};
        const Clause user {k.cl(q)};
        const Stmt* lp {k.whl(k.lt(k.v(i), k.pv(f, 1)),
                              {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pv(f, 1)))), user},
                              {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, k.blk({k.incS(i)}))};
        f->body = k.blk({k.decl(i, N(k, 0)), lp});
        k.done(f);
        if (info != nullptr)
        {
            info->q.push_back(q);
            info->clause.push_back(user.loc);
        }
    };
    lc("fqm_loop_frame_end", "forall(p, i) over reads_range(p, 2): framed at entry and at each end of the body",
       [=](Kit& k)
       {
           frame_end(k, false, nullptr);
       });
    lc("fqm_loop_frame_end_past", "forall(p, i + 1): p[2] is read at the end of the last turn alone (permission there)",
       [=](Kit& k)
       {
           Loop info;
           frame_end(k, true, &info);
           k.fail_only("permission", info.q[0]->loc, 2U, 1U);
       });

    // ---- an invariant that survives a write to the leaf it reads: each way a body can touch it ----
    // requires(forall(p, n): p[j].x == 0); the loop states it; the body writes, by `way`: 0 the root, 1 another pointer to the slot, 2 a callee, 3 a copy of a whole
    // structure (its leaf stores), 4 the other leaf (the invariant holds)
    const auto touched = [=](Kit& k, int way, Loop* info)
    {
        const StructType* P {pair_type(k)};
        Function* set {nullptr};
        if (way == 2)
        {
            set = k.fn("set", k.vd, {{"s", k.ptr(k.st(P))}});
            k.req(set, k.b.atom(AtomKind::Owns, fx(k, set, 0), 0, k.at()));
            k.ens(set, k.land(k.b.atom(AtomKind::Owns, fx(k, set, 0), 0, k.at()),
                              k.eq(k.deref(k.mem(fx(k, set, 0), 0)), N(k, 1))));
            set->body = k.blk({k.lstore(k.pn(set->param_var(0)), 0, N(k, 1))});
            k.done(set);
        }
        const Pred zero {member_eq({0}, 0)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        k.req(f, k.land(k.land(orange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3))),
                        over(k, 1, fx(k, f, 0), fx(k, f, 1), zero)));
        k.ens(f, orange(k, f, 0, 1, 0));
        Var* i {k.local(f, "i", k.i32)};
        const Expr* q {over(k, 0, k.pn(f->param_var(0)), k.pv(f, 1), zero)};
        const Clause user {k.cl(q)};
        std::vector<const Stmt*> before {k.decl(i, N(k, 0))};
        std::vector<const Stmt*> st;
        const Expr* pn {k.pn(f->param_var(0))};
        if (way == 0 || way == 4)
        {
            st.push_back(wr(k, pn, N(k, 1), {way == 0 ? 0 : 1}, N(k, 1)));
        }
        else if (way == 1)
        {
            Var* s {k.local(f, "s", k.ptr(k.st(P)))};
            st.push_back(k.decl(s, k.b.elem_addr(pn, N(k, 1), k.at())));
            st.push_back(k.lstore(k.pn(s), 0, N(k, 1)));
        }
        else if (way == 2)
        {
            st.push_back(k.es(k.call(set, {k.b.elem_addr(pn, N(k, 1), k.at())})));
        }
        else
        {
            Var* t {k.scell(f, "t", P)};
            before.push_back(k.decl(t, nullptr));
            before.push_back(k.lstore(k.addr(t), 0, N(k, 1)));
            before.push_back(k.lstore(k.addr(t), 1, N(k, 2)));
            st.push_back(wr(k, pn, N(k, 1), {0}, k.deref(k.mem(k.addr(t), 0))));
            st.push_back(wr(k, k.pn(f->param_var(0)), N(k, 1), {1}, k.deref(k.mem(k.addr(t), 1))));
        }
        st.push_back(k.incS(i));
        const Stmt* lp {k.whl(k.lt(k.v(i), N(k, 3)),
                              {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), N(k, 3)))), user},
                              {k.cl(k.sub(N(k, 3), k.v(i)))}, k.blk(st))};
        before.push_back(lp);
        f->body = way == 3 ? k.blkc(before) : k.blk(before);
        k.done(f);
        if (info != nullptr)
        {
            info->q.push_back(q);
            info->clause.push_back(user.loc);
        }
    };
    const auto touch_fail = [=](const char* name, const char* doc, int way)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               Loop info;
               touched(k, way, &info);
               k.fail("invariant-preserved", info.clause[0]);
           });
    };
    touch_fail("fqm_loop_write_root", "p[1].x = 1 in the body: the clause over p[j].x is not preserved", 0);
    touch_fail("fqm_loop_write_alias", "the same through another pointer to the slot", 1);
    touch_fail("fqm_loop_write_call", "the same by a callee that owns the element", 2);
    touch_fail("fqm_loop_write_copy", "the same by the leaf stores of a copy of a whole structure", 3);
    lc("fqm_loop_write_sibling", "a write of the other leaf keeps the clause over p[j].x",
       [=](Kit& k)
       {
           touched(k, 4, nullptr);
       });

    // ---- a local array of structures ----
    // `P a[3]; while (i < 3) invariant(0 <= i && i <= 3) invariant(forall(a, i): a[j].x == j) { <write>; i++; } check(a[1].x == 1);`
    // mode 0 the fill, 1 no write, 2 writes the other leaf, 3 the invariant is stated for i + 1 elements and the body writes a[i + 1] up to the second
    const auto local_fill = [=](Kit& k, int mode, Loop* info)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd)};
        Var* a {f->new_local("a", k.prog.array_of(k.st(P), 3U), k.at())};
        f->mark_address_taken(a);
        Var* i {k.local(f, "i", k.i32)};
        const Expr* q {over(k, 0, k.addr(a), mode == 3 ? k.add(k.v(i), N(k, 1)) : k.v(i),
                            [&](Kit& kk, const Expr* x, const Expr* j)
                            {
                                return kk.eq(mr(kk, x, j, {0}), j);
                            })};
        const Clause user {k.cl(q)};
        std::vector<const Stmt*> st;
        const int top {mode == 3 ? 2 : 3};
        if (mode != 1)
        {
            const Expr* slot {mode == 3 ? k.add(k.v(i), N(k, 1)) : k.v(i)};
            const Expr* value {mode == 3 ? k.add(k.v(i), N(k, 1)) : k.v(i)};
            st.push_back(wr(k, k.addr(a), slot, {mode == 2 ? 1 : 0}, value));
        }
        st.push_back(k.incS(i));
        const Stmt* lp {k.whl(k.lt(k.v(i), N(k, top)),
                              {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), N(k, top)))), user},
                              {k.cl(k.sub(N(k, top), k.v(i)))}, k.blk(st))};
        const Stmt* c {k.chk(k.eq(mr(k, k.addr(a), N(k, 1), {0}), N(k, 1)))};
        f->body = k.blkc({k.decl(a, nullptr), k.decl(i, N(k, 0)), lp, c});
        k.done(f);
        if (info != nullptr)
        {
            info->q.push_back(q);
            info->clause.push_back(user.loc);
        }
    };
    lc("fqm_loop_local", "the fill over a local array of structures, and the fact used after the loop",
       [=](Kit& k)
       {
           local_fill(k, 0, nullptr);
       });
    lc("fqm_loop_local_skip", "no write: the leaf has no value and no stated one at the back edge (question 254)",
       [=](Kit& k)
       {
           Loop info;
           local_fill(k, 1, &info);
           k.fail_only("uninitialized", info.q[0]->loc, 2U, 1U);
           k.fail("invariant-preserved", info.clause[0]);
       });
    lc("fqm_loop_local_other_leaf", "the body writes a[i].y for a[i].x: the same two",
       [=](Kit& k)
       {
           Loop info;
           local_fill(k, 2, &info);
           k.fail_only("uninitialized", info.q[0]->loc, 2U, 1U);
           k.fail("invariant-preserved", info.clause[0]);
       });
    lc("fqm_loop_local_entry_unwritten",
       "stated for i + 1 elements, a[0].x not yet written at entry (uninitialized at entry alone)",
       [=](Kit& k)
       {
           Loop info;
           local_fill(k, 3, &info);
           k.fail_only("uninitialized", info.q[0]->loc, 2U, 0U);
       });
    // `P a[3]` all written; `while (i < 3) invariant(forall(a, m): a[j].x == 0) { [a[1].x = 9;] i++; }`: the clause states `m` elements
    const auto local_kept = [=](Kit& k, int m, bool write, Loop* info)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd)};
        Var* a {f->new_local("a", k.prog.array_of(k.st(P), 3U), k.at())};
        f->mark_address_taken(a);
        Var* i {k.local(f, "i", k.i32)};
        const Expr* q {over(k, 0, k.addr(a), N(k, m), member_eq({0}, 0))};
        const Clause user {k.cl(q)};
        std::vector<const Stmt*> top {k.decl(a, nullptr)};
        for (int j {0}; j < 3; ++j)
        {
            top.push_back(wr(k, k.addr(a), N(k, j), {0}, N(k, 0)));
            top.push_back(wr(k, k.addr(a), N(k, j), {1}, N(k, 0)));
        }
        std::vector<const Stmt*> st;
        if (write)
        {
            st.push_back(wr(k, k.addr(a), N(k, 1), {0}, N(k, 9)));
        }
        st.push_back(k.incS(i));
        const Stmt* lp {k.whl(k.lt(k.v(i), N(k, 3)),
                              {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), N(k, 3)))), user},
                              {k.cl(k.sub(N(k, 3), k.v(i)))}, k.blk(st))};
        top.push_back(k.decl(i, N(k, 0)));
        top.push_back(lp);
        f->body = k.blkc(top);
        k.done(f);
        if (info != nullptr)
        {
            info->q.push_back(q);
            info->clause.push_back(user.loc);
        }
    };
    lc("fqm_loop_local_write", "a[1].x = 9 in the body of a loop that states a[j].x == 0: invariant-preserved",
       [=](Kit& k)
       {
           Loop info;
           local_kept(k, 3, true, &info);
           k.fail("invariant-preserved", info.clause[0]);
       });
    lc("fqm_loop_local_outside", "four elements of a three-element array: the framing and the bound rows",
       [=](Kit& k)
       {
           Loop info;
           local_kept(k, 4, false, &info);
           k.fail("permission", info.q[0]->loc, 2U);
           k.fail("out-of-bounds", info.q[0]->loc, 2U);
       });

    // ---- a global array of structures ----
    const auto global_fill = [=](Kit& k, int v, Loop* info)
    {
        const StructType* P {pair_type(k)};
        Global* g {k.prog.add_global("g", k.prog.array_of(k.st(P), 2U), k.at(), nullptr)};
        Function* f {k.fn("f", k.vd)};
        k.req(f, k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 0, k.at()));
        k.ens(f, k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 0, k.at()));
        Var* i {k.local(f, "i", k.i32)};
        const Expr* q {over(k, 0, k.b.global_addr(g, k.at()), k.v(i), member_eq({0}, 7))};
        const Clause user {k.cl(q)};
        const Stmt* lp {k.whl(k.lt(k.v(i), N(k, 2)),
                              {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), N(k, 2)))), user},
                              {k.cl(k.sub(N(k, 2), k.v(i)))},
                              k.blk({wr(k, k.b.global_addr(g, k.at()), k.v(i), {0}, N(k, v)), k.incS(i)}))};
        const Stmt* c {k.chk(k.eq(mr(k, k.b.global_addr(g, k.at()), N(k, 1), {0}), N(k, 7)))};
        f->body = k.blk({k.decl(i, N(k, 0)), lp, c});
        k.done(f);
        if (info != nullptr)
        {
            info->q.push_back(q);
            info->clause.push_back(user.loc);
        }
    };
    lc("fqm_loop_global", "the fill over a global array of structures, and the fact after the loop",
       [=](Kit& k)
       {
           global_fill(k, 7, nullptr);
       });
    lc("fqm_loop_global_wrong", "the body writes 8: invariant-preserved",
       [=](Kit& k)
       {
           Loop info;
           global_fill(k, 8, &info);
           k.fail("invariant-preserved", info.clause[0]);
       });

    // ---- a leaf held by another loop place frames nothing ----
    // p's range is two slots, q's (of `P`, or of `S`, the same layout) three; the invariant states `forall(p, 3)`
    const auto other_place = [=](Kit& k, bool same_type, Loop* info)
    {
        const StructType* P {pair_type(k)};
        const StructType* S {same_type ? P : k.strukt("S", {{"x", k.i32}, {"y", k.i32}})};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"q", k.ptr(k.st(S))}, {"n", k.i32}, {"m", k.i32}})};
        const Expr* pre {k.land(rrange(k, f, 0, 2, 0), rrange(k, f, 1, 3, 1))};
        pre = k.land(k.land(pre, k.eq(fx(k, f, 2), N(k, 2))), k.eq(fx(k, f, 3), N(k, 3)));
        pre = k.land(pre, over(k, 1, fx(k, f, 0), fx(k, f, 2), member_ge({0}, 0)));
        pre = k.land(pre, over(k, 2, fx(k, f, 1), fx(k, f, 3), member_ge({0}, 0)));
        k.req(f, pre);
        k.ens(f, k.land(rrange(k, f, 0, 2, 0), rrange(k, f, 1, 3, 1)));
        Var* i {k.local(f, "i", k.i32)};
        const Expr* q {over(k, 0, k.pn(f->param_var(0)), N(k, 3), member_ge({0}, 0))};
        const Clause user {k.cl(q)};
        const Stmt* lp {k.whl(k.lt(k.v(i), N(k, 3)),
                              {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), N(k, 3)))), user},
                              {k.cl(k.sub(N(k, 3), k.v(i)))}, k.blk({k.incS(i)}))};
        f->body = k.blk({k.decl(i, N(k, 0)), lp});
        k.done(f);
        if (info != nullptr)
        {
            info->q.push_back(q);
            info->clause.push_back(user.loc);
        }
    };
    lc("fqm_loop_other_place", "p's range is two slots: q's three do not frame p[2].x without the block equality",
       [=](Kit& k)
       {
           Loop info;
           other_place(k, true, &info);
           k.fail("permission", info.q[0]->loc, 2U);
           // the control of `fqm_loop_other_type`'s check: here q's site does frame under the block test
           k.text_checks.push_back(
               [](const std::string& text) -> std::string
               {
                   return text.find("block_of(loc(block_of(v_p__0), q0)) == block_of(p_q__1)") != std::string::npos
                              ? ""
                              : "the read of p is not framed by the site of q";
               });
       });
    lc("fqm_loop_other_type", "a range over a structure of the same layout frames no p[j].x",
       [=](Kit& k)
       {
           Loop info;
           other_place(k, false, &info);
           k.fail("permission", info.q[0]->loc, 2U);
           // the read of p is framed by p's own range alone, never under the block test of q
           k.text_checks.push_back(
               [](const std::string& text) -> std::string
               {
                   return text.find("block_of(loc(block_of(v_p__0), q0)) == block_of(p_q__1)") == std::string::npos
                              ? ""
                              : "the read of p is framed by the site of q";
               });
       });

    // ---- a cell place beside a range: `q == p && owns(*q) && owns_range(p + 1, n - 1)`, slot 0 by the cell, the others by the range ----
    // the twin drops `owns(*q)` (and the fact that reads it): p[0].x is framed by nothing
    const auto beside = [=](Kit& k, bool cell, Loop* info)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"q", k.ptr(k.st(P))}, {"n", k.i32}})};
        const auto atoms = [&]()
        {
            const Expr* rest {k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), k.sub(fx(k, f, 2), N(k, 1)),
                                             cell ? 1 : 0, k.at(), N(k, 1))};
            return cell ? k.land(k.b.atom(AtomKind::Owns, fx(k, f, 1), 0, k.at()), rest) : rest;
        };
        // `n == 3` first: the count `n - 1` of the range is then bounded where it is evaluated
        const Expr* pre {k.eq(fx(k, f, 2), N(k, 3))};
        pre = k.land(pre, k.eq(fx(k, f, 1), fx(k, f, 0)));
        pre = k.land(pre, atoms());
        if (cell)
        {
            pre = k.land(pre, k.ge_c(k.deref(k.mem(fx(k, f, 1), 0)), k.i32, "0"));
        }
        pre = k.land(pre, k.ge_c(mr(k, fx(k, f, 0), N(k, 1), {0}), k.i32, "0"));
        pre = k.land(pre, k.ge_c(mr(k, fx(k, f, 0), N(k, 2), {0}), k.i32, "0"));
        k.req(f, pre);
        k.ens(f, atoms());
        Var* i {k.local(f, "i", k.i32)};
        const Expr* q {over(k, 0, k.pn(f->param_var(0)), k.pv(f, 2), member_ge({0}, 0))};
        const Clause user {k.cl(q)};
        const Stmt* lp {k.whl(k.lt(k.v(i), N(k, 3)),
                              {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), N(k, 3)))), user},
                              {k.cl(k.sub(N(k, 3), k.v(i)))}, k.blk({k.incS(i)}))};
        f->body = k.blk({k.decl(i, N(k, 0)), lp});
        k.done(f);
        if (info != nullptr)
        {
            info->q.push_back(q);
            info->clause.push_back(user.loc);
        }
    };
    lc("fqm_loop_cell_and_range", "slot 0 framed by owns(*q) with q == p, the rest by the range at offset 1",
       [=](Kit& k)
       {
           beside(k, true, nullptr);
       });
    lc("fqm_loop_cell_and_range_no_cell", "without owns(*q) nothing frames p[0].x (permission)",
       [=](Kit& k)
       {
           Loop info;
           beside(k, false, &info);
           k.fail("permission", info.q[0]->loc, 2U);
       });

    // ---- check ----
    // `void f(const P *p, int n) requires(reads_range(p, n) && n == 3 [&& forall(p, n): p[j].x >= 0]) { check(forall(p, n): p[j].x >= 0); }`: without the fact, the program
    // of `fqm_rej_check` as it stood
    const auto flip_check = [=](Kit& k, bool fact) -> const Stmt*
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        const Expr* pre {k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3)))};
        if (fact)
        {
            pre = k.land(pre, over(k, 1, fx(k, f, 0), fx(k, f, 1), member_ge({0}, 0)));
        }
        k.req(f, pre);
        k.ens(f, rrange(k, f, 0, 1, 0));
        const Stmt* c {k.chk(over(k, 0, k.pn(f->param_var(0)), k.pv(f, 1), member_ge({0}, 0)))};
        f->body = k.blk({c});
        k.done(f);
        return c;
    };
    lc("fqm_check_holds", "the program of fqm_rej_check, with the fact in its requires: verifies",
       [=](Kit& k)
       {
           flip_check(k, true);
       });
    lc("fqm_check_nofact", "the program of fqm_rej_check as it stood: the fact fails (check)",
       [=](Kit& k)
       {
           k.fail("check", flip_check(k, false)->loc);
       });
    // a local array `P a[3]`; each element's `x = j`, `y = j + 1` (but the `skip`th element's `y`, not written, or the `low`th, 0); `check(forall(a, m): a[j].x <= a[j].y)`
    struct Check
    {
        const Stmt* stmt {nullptr};
        const Expr* q {nullptr};
    };
    const auto local_check = [=](Kit& k, int m, int skip, int low)
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd)};
        Var* a {f->new_local("a", k.prog.array_of(k.st(P), 3U), k.at())};
        f->mark_address_taken(a);
        std::vector<const Stmt*> st {k.decl(a, nullptr)};
        for (int j {0}; j < 3; ++j)
        {
            st.push_back(wr(k, k.addr(a), N(k, j), {0}, N(k, j)));
            if (j != skip)
            {
                st.push_back(wr(k, k.addr(a), N(k, j), {1}, N(k, j == low ? 0 : j + 1)));
            }
        }
        const Expr* q {over(k, 0, k.addr(a), N(k, m),
                            [&](Kit& kk, const Expr* x, const Expr* j)
                            {
                                return kk.le(mr(kk, x, j, {0}), mr(kk, x, j, {1}));
                            })};
        const Stmt* c {k.chk(q)};
        st.push_back(c);
        f->body = k.blkc(st);
        k.done(f);
        return Check {c, q};
    };
    lc("fqm_check_after_writes", "a check after writes, over two leaves of a local array of structures",
       [=](Kit& k)
       {
           local_check(k, 3, -1, -1);
       });
    lc("fqm_check_after_writes_wrong", "one element has y below x (check)",
       [=](Kit& k)
       {
           k.fail("check", local_check(k, 3, -1, 2).stmt->loc);
       });
    lc("fqm_check_unwritten",
       "a[2].y is never written: the flag row of y, not the one of x (uninitialized at the quantifier)",
       [=](Kit& k)
       {
           k.fail_only("uninitialized", local_check(k, 3, 2, -1).q->loc, 2U, 1U);
       });
    lc("fqm_check_outside",
       "four elements of a three-element array: the bound row of each leaf fails (out-of-bounds at the quantifier)",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", local_check(k, 4, -1, -1).q->loc, 2U);
       });
    lc("fqm_check_unframed", "reads_range(p, 2), a check over three: p[2].x is not held (permission)",
       [=](Kit& k)
       {
           const StructType* P {pair_type(k)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
           k.req(f, k.land(k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 2))),
                           over(k, 1, fx(k, f, 0), fx(k, f, 1), member_ge({0}, 0))));
           k.ens(f, rrange(k, f, 0, 1, 0));
           const Expr* q {over(k, 0, k.pn(f->param_var(0)), N(k, 3), member_ge({0}, 0))};
           f->body = k.blk({k.chk(q)});
           k.done(f);
           k.fail_only("permission", q->loc, 2U, 0U);
       });
    // a global array `P g[2]` under `owns(g)`
    const auto global_check = [=](Kit& k, int second) -> const Stmt*
    {
        const StructType* P {pair_type(k)};
        Global* g {k.prog.add_global("g", k.prog.array_of(k.st(P), 2U), k.at(), nullptr)};
        Function* f {k.fn("f", k.vd)};
        k.req(f, k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 0, k.at()));
        k.ens(f, k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 0, k.at()));
        std::vector<const Stmt*> st {wr(k, k.b.global_addr(g, k.at()), N(k, 0), {0}, N(k, 7)),
                                     wr(k, k.b.global_addr(g, k.at()), N(k, 1), {0}, N(k, second))};
        const Stmt* c {k.chk(over(k, 0, k.b.global_addr(g, k.at()), N(k, 2), member_eq({0}, 7)))};
        st.push_back(c);
        f->body = k.blk(st);
        k.done(f);
        return c;
    };
    lc("fqm_check_global", "a check over a global array of structures",
       [=](Kit& k)
       {
           global_check(k, 7);
       });
    lc("fqm_check_global_wrong", "the second element is 8 (check)",
       [=](Kit& k)
       {
           k.fail("check", global_check(k, 8)->loc);
       });
    // a heap structure read as an array of one element (a counted allocation of structures is M8, so this is the heap array there is)
    const auto heap_check = [=](Kit& k, int y) -> const Stmt*
    {
        const StructType* P {pair_type(k)};
        const Type SP {k.ptr(k.st(P))};
        Function* m {part_d_alloc_view(k, "malloc", k.st(P), false)};
        Function* fr {heap_free_view(k, k.st(P))};
        Function* f {k.fn("f", k.vd)};
        Var* q {k.local(f, "q", SP)};
        const Stmt* c {k.chk(over(k, 0, k.pn(q), N(k, 1),
                                  [&](Kit& kk, const Expr* x, const Expr* j)
                                  {
                                      return kk.le(mr(kk, x, j, {0}), mr(kk, x, j, {1}));
                                  }))};
        const Stmt* in_block {
            k.blk({k.lstore(k.pn(q), 0, N(k, 5)), k.lstore(k.pn(q), 1, N(k, y)), c, k.es(k.call(fr, {k.pn(q)}))})};
        f->body = k.blk({k.decl(q, k.call(m, {})), k.iff(k.ne(k.pn(q), k.nul(SP)), in_block)});
        k.done(f);
        return c;
    };
    lc("fqm_check_heap", "a check over a heap object through its local pointer",
       [=](Kit& k)
       {
           heap_check(k, 6);
       });
    lc("fqm_check_heap_wrong", "y below x (check)",
       [=](Kit& k)
       {
           k.fail("check", heap_check(k, 4)->loc);
       });
    // a local alias `const P *s = p`
    const auto alias_check = [=](Kit& k, bool fact) -> const Stmt*
    {
        const StructType* P {pair_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
        const Expr* pre {k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3)))};
        if (fact)
        {
            pre = k.land(pre, over(k, 1, fx(k, f, 0), fx(k, f, 1), member_ge({0}, 0)));
        }
        k.req(f, pre);
        k.ens(f, rrange(k, f, 0, 1, 0));
        Var* s {k.local(f, "s", k.ptr(k.st(P)))};
        const Stmt* c {k.chk(over(k, 0, k.pn(s), k.pv(f, 1), member_ge({0}, 0)))};
        f->body = k.blk({k.decl(s, k.pn(f->param_var(0))), c});
        k.done(f);
        return c;
    };
    lc("fqm_check_alias", "a check through a local alias of the parameter",
       [=](Kit& k)
       {
           alias_check(k, true);
       });
    lc("fqm_check_alias_nofact", "the same without the fact in the requires (check)",
       [=](Kit& k)
       {
           k.fail("check", alias_check(k, false)->loc);
       });

    // the guard spelt in one disjunction, `!(range) || !a[i].used || a[i].v >= 0`, over a local array of `B {bool used; int v}`: the row of `a[i].v` must keep the range
    // in its reach although the other part of its guard reads memory.  `unwritten` leaves `a[2].v` without a value, with `a[2].used` true
    const auto spelt = [=](Kit& k, bool unwritten)
    {
        const StructType* B {k.strukt("B", {{"used", k.bl}, {"v", k.i32}})};
        Function* f {k.fn("f", k.vd)};
        Var* a {f->new_local("a", k.prog.array_of(k.st(B), 3U), k.at())};
        f->mark_address_taken(a);
        std::vector<const Stmt*> st {k.decl(a, nullptr)};
        for (int j {0}; j < 3; ++j)
        {
            st.push_back(wr(k, k.addr(a), N(k, j), {0}, j == 1 ? k.no() : k.yes()));
            if (!unwritten || j != 2)
            {
                st.push_back(wr(k, k.addr(a), N(k, j), {1}, N(k, j)));
            }
        }
        const Expr* q {mq(k, 0, "used_ok", {k.addr(a), N(k, 3)},
                          [&](const Expr* i, const std::vector<const Expr*>& x)
                          {
                              return k.lor(k.lor(k.lnot(in(k, i, x[1])), k.lnot(mr(k, x[0], i, {0}))),
                                           k.ge_c(mr(k, x[0], i, {1}), k.i32, "0"));
                          })};
        st.push_back(k.chk(q));
        f->body = k.blkc(st);
        k.done(f);
        return q;
    };
    lc("fqm_check_guard_spelt_flat", "!(range) || !a[i].used || a[i].v >= 0: no read is asked outside the range",
       [=](Kit& k)
       {
           spelt(k, false);
       });
    lc("fqm_check_guard_spelt_flat_unwritten", "the same with a[2].v never written (uninitialized at the quantifier)",
       [=](Kit& k)
       {
           k.fail_only("uninitialized", spelt(k, true)->loc, 2U, 1U);
       });

    // ---- what stays refused (no prover) ----
    // `void f(const S *p, int n) requires(reads_range(p, n) && n == 3) { <site> }`, the quantifier in a loop invariant or in a check
    using Site = std::function<const Expr*(Kit&, Function*, const Expr* x, const Expr* j)>;
    const auto refused = [=](const char* name, const char* message, bool loop, const Site& site,
                             const std::function<const StructType*(Kit&)>& type)
    {
        rc(name, message,
           [=](Kit& k)
           {
               const StructType* S {type ? type(k) : pair_type(k)};
               Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}, {"n", k.i32}})};
               k.req(f, k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3))));
               k.ens(f, rrange(k, f, 0, 1, 0));
               const Expr* q {over(k, 0, k.pn(f->param_var(0)), k.pv(f, 1),
                                   [&](Kit& kk, const Expr* x, const Expr* j)
                                   {
                                       return site(kk, f, x, j);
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
    refused(
        "fqm_rej_check_unindexed", "the bound variable does not index, in a quantifier of a `check`", false,
        [=](Kit& k, Function*, const Expr* x, const Expr* j)
        {
            return k.le(mr(k, x, j, {0}), mr(k, x, N(k, 0), {0}));
        },
        nullptr);
    refused(
        "fqm_rej_check_arrow", "the bound variable does not index, in a quantifier of a `check`", false,
        [=](Kit& k, Function*, const Expr* x, const Expr* j)
        {
            return k.le(mr(k, x, j, {0}), k.deref(k.mem(x, 0)));
        },
        nullptr);
    refused(
        "fqm_rej_check_pointer_leaf", "pointer member", false,
        [=](Kit& k, Function*, const Expr* x, const Expr* j)
        {
            return k.ne(mr(k, x, j, {0}), k.nul(k.ptr(k.i32)));
        },
        [](Kit& k)
        {
            return k.strukt("L", {{"q", k.ptr(k.i32)}, {"x", k.i32}});
        });
    refused(
        "fqm_rej_loop_old_member_next", "`old` outside an `ensures`", true,
        [=](Kit& k, Function*, const Expr* x, const Expr* j)
        {
            return k.eq(mr(k, x, j, {0}), k.old(mr(k, x, k.add(j, N(k, 1)), {0})));
        },
        nullptr);
    refused(
        "fqm_rej_check_old_member", "`old` outside an `ensures`", false,
        [=](Kit& k, Function*, const Expr* x, const Expr* j)
        {
            return k.eq(mr(k, x, j, {0}), k.old(mr(k, x, j, {0})));
        },
        nullptr);
    refused(
        "fqm_rej_loop_member_address", "does not admit", true,
        [=](Kit& k, Function*, const Expr* x, const Expr* j)
        {
            return k.land(k.ne(at_(k, x, j, {0}), k.nul(k.ptr(k.i32))), k.ge_c(mr(k, x, j, {0}), k.i32, "0"));
        },
        nullptr);
    refused(
        "fqm_rej_loop_member_array", "members and globals under a binder", true,
        [=](Kit& k, Function*, const Expr* x, const Expr* j)
        {
            return k.ge_c(k.deref(k.b.elem_addr(k.mem(k.b.elem_addr(x, j, k.at()), 0), N(k, 0), k.at())), k.i32, "0");
        },
        [](Kit& k)
        {
            return k.strukt("A", {{"a", k.prog.array_of(k.i32, 2U)}, {"x", k.i32}});
        });
    refused(
        "fqm_rej_check_whole_structure", "a whole structure read as a value", false,
        [=](Kit& k, Function*, const Expr* x, const Expr* j)
        {
            return k.eq(k.deref(k.b.elem_addr(x, j, k.at())), k.deref(k.b.elem_addr(x, j, k.at())));
        },
        nullptr);
    // the pointer in a loop invariant: a local pointer (a local alias, a heap object) and a parameter with no range over structures
    rc("fqm_rej_loop_local_pointer", "a heap array of structures is not framed in a loop",
       [=](Kit& k)
       {
           const StructType* P {pair_type(k)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
           k.req(f, k.land(rrange(k, f, 0, 1, 0), k.eq(fx(k, f, 1), N(k, 3))));
           k.ens(f, rrange(k, f, 0, 1, 0));
           Var* s {k.local(f, "s", k.ptr(k.st(P)))};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* q {over(k, 0, k.pn(s), k.pv(f, 1), member_ge({0}, 0))};
           const Stmt* lp {k.whl(k.lt(k.v(i), N(k, 3)), {k.cl(q)}, {k.cl(k.sub(N(k, 3), k.v(i)))}, k.blk({k.incS(i)}))};
           f->body = k.blk({k.decl(s, k.pn(f->param_var(0))), k.decl(i, N(k, 0)), lp});
           k.done(f);
       });
    rc("fqm_rej_loop_no_range", "a heap array of structures is not framed in a loop",
       [=](Kit& k)
       {
           const StructType* P {pair_type(k)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}})};
           k.req(f, k.b.atom(AtomKind::Reads, fx(k, f, 0), 0, k.at()));
           k.ens(f, k.b.atom(AtomKind::Reads, fx(k, f, 0), 0, k.at()));
           Var* i {k.local(f, "i", k.i32)};
           const Expr* q {over(k, 0, k.pn(f->param_var(0)), N(k, 1), member_ge({0}, 0))};
           const Stmt* lp {k.whl(k.lt(k.v(i), N(k, 3)), {k.cl(q)}, {k.cl(k.sub(N(k, 3), k.v(i)))}, k.blk({k.incS(i)}))};
           f->body = k.blk({k.decl(i, N(k, 0)), lp});
           k.done(f);
       });
}

} // namespace
