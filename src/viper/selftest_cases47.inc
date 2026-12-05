// (included by selftest.cpp) M4.5e2 session 5, Part H1 step C (record 0065 item 19, "Loops"): the range place of a pointer local of an array-allocated type, `[0, len(block_of(p)))` at the
// amounts held at the loop's entry, on only where the function holds the block's token, apart by block from every other place.  The cases are named `h1c_*`; each verify case has a twin that
// fails for one reason, and the two loop-row sites that only a loop reaches (S6, S8 of internal/pending/m4.5e2/s5/h1-design-il.md) have theirs.  `int *malloc_n(int n)` is the counted view
// (`heap_alloc_counted_view`), `free(T *)` the length-generic free (`heap_free_array_view`).
namespace {

void define_h1c_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.b.text(k.num(k.i32, v), v);
    };
    auto PI = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    auto inc = [](Kit& k, Var* i)
    {
        return k.asg(i, k.add(k.v(i), k.num(k.i32, "1")));
    };
    auto elem = [](Kit& k, const Var* p, const Expr* i)
    {
        return k.b.elem_addr(k.pn(p), i, k.at());
    };
    auto notnull = [](Kit& k, const Var* p, Type t)
    {
        return k.ne(k.pn(p), k.nul(t));
    };
    // forall is_idx(p, m): every j in [0, m) has p[j] == j
    auto mkq = [=](Kit& k, int id, const Expr* a, const Expr* m)
    {
        const Expr* i {k.b.bound(id, k.i32.int_type, "i", k.at())};
        const std::vector<const Expr*> args {a, m};
        const std::vector<Type> ptypes {PI(k), k.i32};
        std::vector<const Expr*> x;
        for (size_t j {0U}; j < args.size(); ++j)
        {
            x.push_back(k.b.forall_arg(id, static_cast<int>(j), ptypes[j],
                                       args[j]->c_text.empty() ? "x" : args[j]->c_text, k.at()));
        }
        const Expr* in {k.land(k.ge_c(i, k.i32, "0"), k.lt(i, x[1]))};
        const Expr* body {k.lor(k.lnot(in), k.eq(k.deref(k.b.elem_addr(x[0], i, k.at())), i))};
        return k.b.forall(id, k.i32.int_type, body, args, "forall(is_idx)", "is_idx", k.at());
    };

    // `void f(int n) requires(1 <= n && n <= 100)` over the counted view of int and the length-generic free; `p = malloc_n(n); if (p != NULL) { ... free(p); }`, `i`, `j` ints.  `mode`:
    //    0 i = 0; while (i < n) { p[i] = i; i++; }                                                        verifies (no value is kept)
    //    1 the fill loop under `forall is_idx(p, i)`, a read loop `while (j < n)` under `forall is_idx(p, n)` that checks p[j] == j, then check(p[0] == 0)    verifies
    //    2 the same, then check(false): the places' facts are not inconsistent (a vacuity twin of 1)
    //    3 while (i <= n) { p[i] = i; i++; }                                                                 out-of-bounds at the write (the length is n)
    //    4 mode 1's read loop reads while (j <= n)                                                           out-of-bounds at the read
    //    5 the fill loop, no free                                                                            leak at the end of the function
    //    6 while (i < n) { free(p); i++; }                                                                    permission at the back edge: the iteration gave the block away
    //    7 the fill loop, then free(p), then p[0] = 1                                                         permission/lifetime at the write after the free
    //    8 mode 1, and the read loop's invariant is `forall is_idx(p, n + 1)`                                 the invariant reads p[n]: out-of-bounds
    const auto fillread = [=](Kit& k, int mode) -> SrcLoc
    {
        Function* m {heap_alloc_counted_view(k, "malloc", k.i32)};
        Function* fr {heap_free_array_view(k, k.i32)};
        Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
        k.req(f, k.le(N(k, "1"), k.F(f, 0)));
        k.req(f, k.le(k.F(f, 0), N(k, "100")));
        Var* p {k.local(f, "p", PI(k))};
        Var* i {k.local(f, "i", k.i32)};
        Var* j {k.local(f, "j", k.i32)};
        const bool quant {mode == 1 || mode == 2 || mode == 4 || mode == 8};
        SrcLoc where;
        std::vector<const Stmt*> in;
        // the fill loop
        std::vector<Clause> inv {k.cl(k.range(k.v(i), k.i32, "0", mode == 3 ? "101" : "100")),
                                 k.cl(k.le(k.v(i), mode == 3 ? k.add(k.pv(f, 0), N(k, "1")) : k.pv(f, 0)))};
        if (quant)
        {
            inv.push_back(k.cl(mkq(k, 0, k.pn(p), k.v(i))));
        }
        const Stmt* w {k.store(elem(k, p, k.v(i)), k.v(i))};
        const Stmt* body {mode == 6 ? k.blkc({k.es(k.call(fr, {k.pn(p)})), inc(k, i)}) : k.blkc({w, inc(k, i)})};
        const Expr* cnd {mode == 3 ? k.le(k.v(i), k.pv(f, 0)) : k.lt(k.v(i), k.pv(f, 0))};
        in.push_back(k.decl(i, N(k, "0")));
        in.push_back(k.whl(cnd, inv, {k.cl(k.sub(k.add(k.pv(f, 0), N(k, "1")), k.v(i)))}, body));
        if (mode == 3)
        {
            where = w->loc;
        }
        if (mode == 6)
        {
            where = body->end_loc;
        }
        if (quant)
        {
            // the read loop: `check(p[j] == j)` under `forall is_idx(p, n)`
            const Expr* rd {k.deref(elem(k, p, k.v(j)))};
            const Stmt* ck {k.chk(k.eq(rd, k.v(j)))};
            const Expr* q2 {mkq(k, 1, k.pn(p), mode == 8 ? k.add(k.pv(f, 0), N(k, "1")) : k.pv(f, 0))};
            std::vector<Clause> inv2 {k.cl(k.range(k.v(j), k.i32, "0", mode == 4 ? "101" : "100")),
                                      k.cl(k.le(k.v(j), mode == 4 ? k.add(k.pv(f, 0), N(k, "1")) : k.pv(f, 0))),
                                      k.cl(q2)};
            if (mode == 8)
            {
                where = q2->loc;
            }
            in.push_back(k.decl(j, N(k, "0")));
            in.push_back(k.whl(mode == 4 ? k.le(k.v(j), k.pv(f, 0)) : k.lt(k.v(j), k.pv(f, 0)), inv2,
                               {k.cl(k.sub(k.add(k.pv(f, 0), N(k, "1")), k.v(j)))}, k.blkc({ck, inc(k, j)})));
            if (mode == 4)
            {
                where = rd->loc;
            }
            in.push_back(k.chk(k.eq(k.deref(elem(k, p, N(k, "0"))), N(k, "0"))));
        }
        if (mode == 7)
        {
            const Stmt* after {k.store(elem(k, p, N(k, "0")), N(k, "1"))};
            where = after->loc;
            in.push_back(k.es(k.call(fr, {k.pn(p)})));
            in.push_back(after);
        }
        else if (mode != 5 && mode != 6)
        {
            in.push_back(k.es(k.call(fr, {k.pn(p)})));
        }
        if (mode == 6)
        {
            // the loop gave the block away: free it for real afterwards is not the case's business; the case ends at the failed back edge
        }
        if (mode == 2)
        {
            const Stmt* vac {k.chk(k.no())};
            in.push_back(vac);
            where = vac->loc;
        }
        f->body = k.blkc({k.decl(p, k.call(m, {k.pv(f, 0)})), k.iff(notnull(k, p, PI(k)), k.blk(in))});
        k.done(f);
        return mode == 5 ? f->end_loc : where;
    };
    lc("h1c_fill_loop",
       "p = malloc_n(n); while (i < n) p[i] = i; free(p): the range place carries the block through the loop",
       [=](Kit& k)
       {
           fillread(k, 0);
       });
    lc("h1c_fill_read_quantified",
       "fill under forall is_idx(p, i), then a read loop under forall is_idx(p, n) checks p[j] == j, check(p[0] == 0), free(p)",
       [=](Kit& k)
       {
           fillread(k, 1);
       });
    lc("h1c_fill_read_vacuity",
       "the same with check(false) before the free: it fails (the loops' facts are not inconsistent)",
       [=](Kit& k)
       {
           k.fail("check", fillread(k, 2));
       });
    lc("h1c_fill_write_past", "while (i <= n) p[i] = i: the write at i == n is past the n slots (out-of-bounds)",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", fillread(k, 3));
       });
    lc("h1c_read_past", "the read loop reads p[n] (out-of-bounds)",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", fillread(k, 4));
       });
    lc("h1c_fill_leak", "the fill loop and no free: the block is held at the end of the function (leak)",
       [=](Kit& k)
       {
           k.fail("leak", fillread(k, 5));
       });
    lc("h1c_free_in_the_loop",
       "while (i < n) { free(p); i++; }: an iteration ends without the block it began with (permission)",
       [=](Kit& k)
       {
           // Silicon ends the path at the first failed marked row (the `v_` row); the exit of the loop with the block still held is the leak the loop's body would leave if it ran no more
           const SrcLoc back {fillread(k, 6)};
           k.fail_only("permission", back, 3U, 0U,
                       "an iteration of this loop ends without the permission to `*p` that it began with");
           k.fail("leak", k.prog.functions().back().end_loc);
       });
    lc("h1c_use_after_free_after_loop", "the fill loop, free(p), p[0] = 1 (lifetime)",
       [=](Kit& k)
       {
           k.fail("lifetime", fillread(k, 7));
       });
    lc("h1c_invariant_reads_past",
       "the read loop's invariant is forall is_idx(p, n + 1): it reads p[n], which the loop does not hold (permission)",
       [=](Kit& k)
       {
           // the entry row and the back-edge row of the one invariant line: the entry row is the first, and ends its path
           k.fail_only("permission", fillread(k, 8), 2U, 0U, "this loop invariant reads");
       });

    // `void f(int *a, int n) requires(owns_range(a, n) && 1 <= n && n <= 100) ensures(owns_range(a, n))`: a range parameter and a heap block in one loop.  `p = malloc_n(n)`, then
    // `if (p != NULL) { [int *q = a;] i = 0; while (i < n) { BODY i++; } free(p); }`.  `mode`:
    //    0 BODY p[i] = a[i];                                   verifies: the range place of `p` (token held) and the range place of `a`, side by side
    //    1 BODY p[i] = a[i + 1];                               out-of-bounds at the read (i + 1 == n is past the range of `a`)
    //    2 int *q = a; BODY p[i] = i; q[i] = p[i];             verifies: `q` points into the range parameter's block, whose token the function does not hold: `q`'s place is off
    //    3 int *q = a; BODY p[i] = i; q[i + 1] = p[i];         out-of-bounds at the write through `q`
    const auto rangeparam = [=](Kit& k, int mode, bool vac = false) -> SrcLoc
    {
        Function* m {heap_alloc_counted_view(k, "malloc", k.i32)};
        Function* fr {heap_free_array_view(k, k.i32)};
        Function* f {k.fn("f", k.vd, {{"a", PI(k)}, {"n", k.i32}})};
        const auto ro = [&]()
        {
            return k.b.range_atom(AtomKind::OwnsRange, k.b.text(k.F(f, 0), "a"), k.b.text(k.F(f, 1), "n"), 0, k.at());
        };
        k.req(f, ro());
        k.req(f, k.le(N(k, "1"), k.F(f, 1)));
        k.req(f, k.le(k.F(f, 1), N(k, "100")));
        k.ens(f, ro());
        Var* p {k.local(f, "p", PI(k))};
        Var* q {k.local(f, "q", PI(k))};
        Var* i {k.local(f, "i", k.i32)};
        SrcLoc where;
        std::vector<const Stmt*> in;
        if (mode >= 2)
        {
            in.push_back(k.decl(q, k.pn(f->param_var(0))));
        }
        std::vector<const Stmt*> body;
        if (mode == 0 || mode == 1)
        {
            const Expr* rd {
                k.deref(k.b.elem_addr(k.pn(f->param_var(0)), mode == 1 ? k.add(k.v(i), N(k, "1")) : k.v(i), k.at()))};
            body.push_back(k.store(elem(k, p, k.v(i)), rd));
            if (mode == 1)
            {
                where = rd->loc;
            }
        }
        else
        {
            body.push_back(k.store(elem(k, p, k.v(i)), k.v(i)));
            const Stmt* wq {
                k.store(elem(k, q, mode == 3 ? k.add(k.v(i), N(k, "1")) : k.v(i)), k.deref(elem(k, p, k.v(i))))};
            body.push_back(wq);
            if (mode == 3)
            {
                where = wq->loc;
            }
        }
        body.push_back(inc(k, i));
        in.push_back(k.decl(i, N(k, "0")));
        in.push_back(k.whl(k.lt(k.v(i), k.pv(f, 1)),
                           {k.cl(k.range(k.v(i), k.i32, "0", "100")), k.cl(k.le(k.v(i), k.pv(f, 1)))},
                           {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, k.blkc(body)));
        in.push_back(k.es(k.call(fr, {k.pn(p)})));
        if (vac)
        {
            // check(false) after the loop and the free: where the places' facts contradict each other it would verify
            const Stmt* v {k.chk(k.no())};
            where = v->loc;
            in.push_back(v);
        }
        f->body = k.blkc({k.decl(p, k.call(m, {k.pv(f, 1)})), k.iff(notnull(k, p, PI(k)), k.blk(in))});
        k.done(f);
        return where;
    };
    lc("h1c_copy_from_range_param",
       "p[i] = a[i] with a heap block p and the range parameter a in one loop: two places, side by side",
       [=](Kit& k)
       {
           rangeparam(k, 0);
       });
    lc("h1c_copy_from_range_param_vacuity",
       "the same with check(false) after the free: it fails (two places, no contradiction)",
       [=](Kit& k)
       {
           k.fail("check", rangeparam(k, 0, true));
       });
    lc("h1c_copy_from_range_param_past",
       "p[i] = a[i + 1]: the read at i == n - 1 is past the range of `a`: the block may end there (out-of-bounds) and the function does not own the slot (permission)",
       [=](Kit& k)
       {
           const SrcLoc at {rangeparam(k, 1)};
           k.fail("out-of-bounds", at);
           k.fail("permission", at);
       });
    lc("h1c_pointer_into_range_param",
       "int *q = a over a range parameter, beside a heap block: q's range place is off (no token), the range place of `a` carries the slots",
       [=](Kit& k)
       {
           rangeparam(k, 2);
       });
    lc("h1c_pointer_into_range_param_vacuity",
       "the same with check(false) after the free: it fails (q's place is off, not a second hold of the slots of `a`)",
       [=](Kit& k)
       {
           k.fail("check", rangeparam(k, 2, true));
       });
    lc("h1c_pointer_into_range_param_past",
       "q[i + 1] = ... through q = a: past the range of `a`: the block may end there (out-of-bounds) and the function does not own the slot (permission)",
       [=](Kit& k)
       {
           const SrcLoc at {rangeparam(k, 3)};
           k.fail("out-of-bounds", at);
           k.fail("permission", at);
       });

    // `void f(int n)`: two pointers of the type and the loops over them.  `mode`:
    //    0 p = malloc_n(n); q = malloc_n(n);  fill p; copy q[i] = p[i]; free both                          verifies (during the fill `q` is a holder, then both places are on)
    //    1 the same, the fill skipped                                                                       uninitialized at the read p[i] of the copy loop
    //    2 p = malloc_n(n); q = p;  loop p[i] = i;  free(p)                                                   verifies (`q` is a holder of the same block)
    //    3 p = malloc_n(n); q = p;  loop p[i] = i; q[i] = p[i];  free(p)                                      verifies (`q`'s place is off: the same block as `p`'s)
    //    4 the same as 3, then check(false)                                                                   fails (a vacuity twin)
    //    5 p = malloc_n(n); q = p;  loop q[i] = i; (p unused)  free(p)                                        verifies (`p` is a holder of the block `q`'s place carries)
    const auto twoptr = [=](Kit& k, int mode) -> SrcLoc
    {
        Function* m {heap_alloc_counted_view(k, "malloc", k.i32)};
        Function* fr {heap_free_array_view(k, k.i32)};
        Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
        k.req(f, k.le(N(k, "1"), k.F(f, 0)));
        k.req(f, k.le(k.F(f, 0), N(k, "100")));
        Var* p {k.local(f, "p", PI(k))};
        Var* q {k.local(f, "q", PI(k))};
        Var* i {k.local(f, "i", k.i32)};
        Var* j {k.local(f, "j", k.i32)};
        const Expr* n {k.pv(f, 0)};
        const auto loop = [&](Var* ix, const std::vector<const Stmt*>& stmts)
        {
            std::vector<const Stmt*> b {stmts};
            b.push_back(inc(k, ix));
            return k.whl(k.lt(k.v(ix), n), {k.cl(k.range(k.v(ix), k.i32, "0", "100")), k.cl(k.le(k.v(ix), n))},
                         {k.cl(k.sub(n, k.v(ix)))}, k.blkc(b));
        };
        SrcLoc where;
        std::vector<const Stmt*> body;
        if (mode == 0 || mode == 1)
        {
            body.push_back(k.decl(i, N(k, "0")));
            // the fill loop says what it filled (`forall is_idx(p, i)`): the copy loop reads those slots, which need their flags
            std::vector<Clause> fill_inv {k.cl(k.range(k.v(i), k.i32, "0", "100")), k.cl(k.le(k.v(i), n)),
                                          k.cl(mkq(k, 0, k.pn(p), k.v(i)))};
            body.push_back(mode == 0 ? k.whl(k.lt(k.v(i), n), fill_inv, {k.cl(k.sub(n, k.v(i)))},
                                             k.blkc({k.store(elem(k, p, k.v(i)), k.v(i)), inc(k, i)}))
                                     : k.es(N(k, "0")));
            body.push_back(k.decl(j, N(k, "0")));
            const Expr* rd {k.deref(elem(k, p, k.v(j)))};
            where = rd->loc;
            body.push_back(loop(j, {k.store(elem(k, q, k.v(j)), rd)}));
            body.push_back(k.es(k.call(fr, {k.pn(q)})));
            body.push_back(k.es(k.call(fr, {k.pn(p)})));
            // p and q may each be null: the case's program is the one with both blocks, the others are the same program's other paths
            f->body =
                k.blkc({k.decl(p, k.call(m, {n})), k.decl(q, k.call(m, {n})),
                        k.iff(notnull(k, p, PI(k)),
                              k.blk({k.iff(notnull(k, q, PI(k)), k.blk(body), k.blk({k.es(k.call(fr, {k.pn(p)}))}))}),
                              k.iff(notnull(k, q, PI(k)), k.blk({k.es(k.call(fr, {k.pn(q)}))})))});
        }
        else
        {
            body.push_back(k.decl(i, N(k, "0")));
            std::vector<const Stmt*> lb {mode == 5 ? k.store(elem(k, q, k.v(i)), k.v(i))
                                                   : k.store(elem(k, p, k.v(i)), k.v(i))};
            if (mode == 3 || mode == 4)
            {
                lb.push_back(k.store(elem(k, q, k.v(i)), k.deref(elem(k, p, k.v(i)))));
            }
            body.push_back(loop(i, lb));
            body.push_back(k.es(k.call(fr, {k.pn(p)})));
            if (mode == 4)
            {
                const Stmt* vac {k.chk(k.no())};
                where = vac->loc;
                body.push_back(vac);
            }
            f->body = k.blkc({k.decl(p, k.call(m, {n})), k.decl(q, k.pn(p)), k.iff(notnull(k, p, PI(k)), k.blk(body))});
        }
        k.done(f);
        return where;
    };
    lc("h1c_two_blocks", "two malloc_n blocks: fill p (q a holder), then copy q[i] = p[i] (two places), free both",
       [=](Kit& k)
       {
           twoptr(k, 0);
       });
    lc("h1c_two_blocks_unfilled", "the copy loop reads p[i] before p was filled: uninitialized",
       [=](Kit& k)
       {
           k.fail("uninitialized", twoptr(k, 1));
       });
    lc("h1c_alias_holder", "q = p, the loop writes p[i]: q is a holder of the block p's place carries",
       [=](Kit& k)
       {
           twoptr(k, 2);
       });
    lc("h1c_alias_both_used", "q = p, the loop writes p[i] and q[i]: q's place is off (one block, one place)",
       [=](Kit& k)
       {
           twoptr(k, 3);
       });
    lc("h1c_alias_both_used_vacuity",
       "the same with check(false) before the free: it fails (the places' facts are not inconsistent)",
       [=](Kit& k)
       {
           k.fail("check", twoptr(k, 4));
       });
    lc("h1c_alias_unused_original", "q = p, the loop writes q[i] only: p is a holder of the block q's place carries",
       [=](Kit& k)
       {
           twoptr(k, 5);
       });

    // The two loop-row sites only a loop reaches.  `int *p = malloc_n(n)` / `malloc1()`; `mode`:
    //    0 while (...) invariant(owns_block(p)) over the n-slot p     S6: the written site takes `p` as one object, but it may be an array (permission, at the entry row first)
    //    1 the same over p = malloc1()                                 verifies (len == 1 is the uncounted view's)
    //    2 owning int *v = malloc1(); q = malloc_n(n); the loop writes *v and q[i]                        verifies: an owner the loop carries beside the range place of `q`
    //    3 the same, the loop calls `noop()` and writes q[i] only (`v` is carried, unmentioned)           verifies (S8: `flag_follows` for an owner beside the range place)
    //    4 owning int *v = malloc_n(n); the loop calls noop() and names no owner; free(v); v = NULL            S5 at the declaration, and S6's row of the owner the loop carries unmentioned
    const auto s6 = [=](Kit& k, int mode, SrcLoc* back = nullptr) -> SrcLoc
    {
        Function* m {heap_alloc_counted_view(k, "malloc", k.i32)};
        Function* fr {heap_free_array_view(k, k.i32)};
        Function* one {mode >= 1 && mode != 4 ? heap_alloc_view(k, "malloc", k.i32, false) : nullptr};
        Function* noop {nullptr};
        if (mode == 3 || mode == 4)
        {
            noop = k.fn("noop", k.vd);
            k.trusted(noop);
            k.done(noop);
        }
        Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
        k.req(f, k.le(N(k, "1"), k.F(f, 0)));
        k.req(f, k.le(k.F(f, 0), N(k, "100")));
        const Expr* n {k.pv(f, 0)};
        Var* p {k.local(f, "p", PI(k))};
        Var* v {k.local(f, "v", PI(k))};
        Var* q {k.local(f, "q", PI(k))};
        Var* i {k.local(f, "i", k.i32)};
        SrcLoc where;
        if (mode <= 1)
        {
            const Expr* site {k.b.atom(AtomKind::OwnsBlock, k.pn(p), -1, k.at())};
            std::vector<Clause> inv {k.cl(k.range(k.v(i), k.i32, "0", "100")), k.cl(k.le(k.v(i), n)), k.cl(site)};
            std::vector<const Stmt*> lb {inc(k, i)};
            if (mode == 1)
            {
                lb.insert(lb.begin(), k.store(k.pn(p), k.v(i)));
            }
            const Stmt* bd {k.blkc(lb)};
            const Stmt* lp {k.whl(k.lt(k.v(i), n), inv, {k.cl(k.sub(n, k.v(i)))}, bd)};
            where = site->loc;
            if (back != nullptr)
            {
                *back = bd->end_loc;
            }
            // `*p` has a value before the loop: the written site `owns_block(p)` needs it at the entry, and the case is about the one row
            f->body = k.blkc({k.decl(p, mode == 0 ? k.call(m, {n}) : k.call(one, {})),
                              k.iff(notnull(k, p, PI(k)), k.blk({k.store(k.pn(p), N(k, "0")), k.decl(i, N(k, "0")), lp,
                                                                 k.es(k.call(fr, {k.pn(p)}))}))});
        }
        else if (mode == 4)
        {
            v->owning = true;
            const Stmt* dv {k.decl(v, k.call(m, {n}))};
            where = dv->loc;
            const Stmt* bd {k.blkc({k.es(k.call(noop, {})), inc(k, i)})};
            const Stmt* lp {k.whl(k.lt(k.v(i), n), {k.cl(k.range(k.v(i), k.i32, "0", "100")), k.cl(k.le(k.v(i), n))},
                                  {k.cl(k.sub(n, k.v(i)))}, bd)};
            if (back != nullptr)
            {
                *back = lp->loc;
            }
            f->body =
                k.blkc({dv, k.decl(i, N(k, "0")), k.iff(notnull(k, v, PI(k)), k.blk({lp})),
                        k.iff(notnull(k, v, PI(k)), k.blk({k.es(k.call(fr, {k.pn(v)})), k.asg(v, k.nul(PI(k)))}))});
        }
        else
        {
            v->owning = true;
            std::vector<const Stmt*> lb;
            lb.push_back(mode == 2 ? k.store(k.pn(v), k.v(i)) : k.es(k.call(noop, {})));
            lb.push_back(k.store(elem(k, q, k.v(i)), k.v(i)));
            lb.push_back(inc(k, i));
            const Stmt* lp {k.whl(k.lt(k.v(i), n), {k.cl(k.range(k.v(i), k.i32, "0", "100")), k.cl(k.le(k.v(i), n))},
                                  {k.cl(k.sub(n, k.v(i)))}, k.blkc(lb))};
            f->body =
                k.blkc({k.decl(v, k.call(one, {})), k.decl(q, k.call(m, {n})), k.decl(i, N(k, "0")),
                        k.iff(k.land(notnull(k, v, PI(k)), notnull(k, q, PI(k))), k.blk({lp})),
                        k.iff(notnull(k, q, PI(k)), k.blk({k.es(k.call(fr, {k.pn(q)}))})),
                        k.iff(notnull(k, v, PI(k)), k.blk({k.es(k.call(fr, {k.pn(v)})), k.asg(v, k.nul(PI(k)))}))});
        }
        k.done(f);
        return where;
    };
    lc("h1c_written_site_over_array",
       "invariant(owns_block(p)) over an n-slot p: the loop's invariant takes p as one object, but it may be an array (permission)",
       [=](Kit& k)
       {
           // the entry row stands at the written site.  The back-edge row (at the end of the body) holds: the invariant that the iteration begins with already has `len(block_of(p)) == 1`
           // (the block is not changed by the body), so Silicon reports the entry row only
           SrcLoc back;
           const SrcLoc entry {s6(k, 0, &back)};
           k.fail("permission", entry, 1U, "", "this loop's invariant takes");
       });
    lc("h1c_written_site_one_object",
       "invariant(owns_block(p)) over p = malloc1() in a unit with a counted view of int: one object, accepted",
       [=](Kit& k)
       {
           s6(k, 1);
       });
    lc("h1c_owner_beside_range_place",
       "owning int *v = malloc1() and q = malloc_n(n): the loop writes *v and q[i]; the owner's clauses and q's range place are apart",
       [=](Kit& k)
       {
           s6(k, 2);
       });
    lc("h1c_owner_array_in_loop",
       "owning int *v = malloc_n(n) and a loop that carries v unmentioned: the declaration reports the array (S5) and its failing branch ends there, so S6's owner row in the loop is never reached with an n-slot block",
       [=](Kit& k)
       {
           // The loop's owner row (`this loop's invariant takes v as one object`, `owner_rows`) is a backstop behind the value row: Silicon ends the branch of a failed `assert false`, and the rest of
           // the program is verified where `len(block_of(v)) == 1`.  The row is built (a position-map row at the loop, checked here) and cannot fail through a program the value rows let by
           const SrcLoc decl {s6(k, 4)};
           k.fail("permission", decl, 1U, "", "receives the start of an array");
           k.require_map("permission", "this loop's invariant takes `v` as one object, but it may be an array");
       });
    lc("h1c_owner_unmentioned_beside_range_place",
       "the same, the loop names only q: the owner is carried unmentioned (flag_follows turns off for the array-allocated type)",
       [=](Kit& k)
       {
           s6(k, 3);
       });

    // `void f(int *q, int n) requires(owns(*q) && 1 <= n && n <= 100) ensures(owns(*q))` in a unit with a counted view of int (so `int *` is array-allocated):
    // `int *r = q; i = 0; while (i < n) { *r = i; i++; }`.  The cell of the one-cell parameter place and `r`'s range place are one block: the function holds no token of it, so `r`'s range place is
    // off and the parameter's place stays on (a place that is off by the token must not turn the other off)
    lc("h1c_pointer_alias_of_cell_param",
       "int *r = q over requires(owns(*q)), in a unit with a counted view of int: the loop writes *r through the parameter's one-cell place",
       [=](Kit& k)
       {
           Function* m {heap_alloc_counted_view(k, "malloc", k.i32)};
           (void)m;
           Function* f {k.fn("f", k.vd, {{"q", PI(k)}, {"n", k.i32}})};
           k.req(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "q"), 0, k.at()));
           k.req(f, k.le(N(k, "1"), k.F(f, 1)));
           k.req(f, k.le(k.F(f, 1), N(k, "100")));
           k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "q"), 0, k.at()));
           Var* r {k.local(f, "r", PI(k))};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* n {k.pv(f, 1)};
           const Stmt* lp {k.whl(k.lt(k.v(i), n), {k.cl(k.range(k.v(i), k.i32, "0", "100")), k.cl(k.le(k.v(i), n))},
                                 {k.cl(k.sub(n, k.v(i)))}, k.blkc({k.store(k.pn(r), k.v(i)), inc(k, i)}))};
           f->body = k.blkc({k.decl(r, k.pn(f->param_var(0))), k.decl(i, N(k, "0")), lp});
           k.done(f);
       });

    // (audit H1, issue 1) a correct fill loop beside a root that may be null at the loop's entry.  `mode`:
    //    0 `int *a = NULL;` before `q = malloc_n(n)`; the loop writes q[i] and, under `a != NULL`, *a                                 verifies
    //    1 the same, then check(false) after the loop                                                                                fails (a vacuity twin)
    //    2 owning global `int *gp`, `void f(int n) requires(owns(gp) && 1 <= n && n <= 100) ensures(owns(gp))` (the cell and the deep atom `gp == NULL || owns_block(gp)`: a block site through a LOAD,
    //      the derived root `eb_1` with a token place that is off where `gp` is null), q = malloc_n(n); the loop writes q[i]                                        verifies
    //    3 the same, then check(false) after the loop                                                                                                           fails (a vacuity twin)
    const auto nullroot = [=](Kit& k, int mode) -> SrcLoc
    {
        Function* m {heap_alloc_counted_view(k, "malloc", k.i32)};
        Function* fr {heap_free_array_view(k, k.i32)};
        const bool param {mode >= 2};
        Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
        const int ni {0};
        const Expr* n {k.pv(f, ni)};
        k.req(f, k.le(N(k, "1"), k.F(f, ni)));
        k.req(f, k.le(k.F(f, ni), N(k, "100")));
        if (param)
        {
            Global* gp {k.prog.add_global("gp", PI(k), k.at())};
            gp->init_kind = Global::Init::Null;
            gp->owning = true;
            const auto gcell = [&]()
            {
                return k.b.atom(AtomKind::Owns, k.b.global_addr(gp, k.at()), 0, k.at());
            };
            const auto gblock = [&]()
            {
                return k.lor(k.eq(k.deref(k.b.global_addr(gp, k.at())), k.nul(PI(k))),
                             k.b.atom(AtomKind::OwnsBlock, k.deref(k.b.global_addr(gp, k.at())), -1, k.at()));
            };
            k.req(f, k.land(gcell(), gblock()));
            k.ens(f, k.land(gcell(), gblock()));
        }
        Var* a {param ? nullptr : k.local(f, "a", PI(k))};
        Var* q {k.local(f, "q", PI(k))};
        Var* i {k.local(f, "i", k.i32)};
        std::vector<Clause> inv {k.cl(k.range(k.v(i), k.i32, "0", "100")), k.cl(k.le(k.v(i), n))};
        std::vector<const Stmt*> lb;
        if (!param)
        {
            inv.push_back(k.cl(k.eq(k.pn(a), k.nul(PI(k)))));
            lb.push_back(k.iff(notnull(k, a, PI(k)), k.blk({k.store(k.pn(a), N(k, "1"))})));
        }
        lb.push_back(k.store(elem(k, q, k.v(i)), N(k, "1")));
        lb.push_back(inc(k, i));
        std::vector<const Stmt*> in {k.decl(i, N(k, "0")),
                                     k.whl(k.lt(k.v(i), n), inv, {k.cl(k.sub(n, k.v(i)))}, k.blkc(lb))};
        SrcLoc where;
        if (mode == 1 || mode == 3)
        {
            const Stmt* vac {k.chk(k.no())};
            where = vac->loc;
            in.push_back(vac);
        }
        in.push_back(k.es(k.call(fr, {k.pn(q)})));
        std::vector<const Stmt*> body;
        if (!param)
        {
            body.push_back(k.decl(a, k.nul(PI(k))));
        }
        body.push_back(k.decl(q, k.call(m, {n})));
        body.push_back(k.iff(notnull(k, q, PI(k)), k.blk(in)));
        f->body = k.blkc(body);
        k.done(f);
        if (param)
        {
            // the range place of q is apart from the derived root `eb_1` (the global's block, a site through a load, whose token place is off where gp is null) only WHERE `eb_1` is not null:
            // the null-tested conjunct `(eb_1 != null) ==> (block_of(q) != block_of(eb_1))` is in the place's guard (audit H1, issue 1), and the bare `q != null && block_of(q) != block_of(eb_1)` is not
            k.text_checks.push_back(
                [=](const std::string& t) -> std::string
                {
                    const std::string tested {"((eb_1 != null) ==> (block_of(v_q__1) != block_of(eb_1)))"};
                    if (t.find("(v_q__1 != null) && " + tested + ") && tk_h1__0) ==> (forall k: Int") ==
                        std::string::npos)
                    {
                        return "expected the null-tested conjunct " + tested + " in the guard of q's range place";
                    }
                    return t.find("(v_q__1 != null) && (block_of(v_q__1) != block_of(eb_1))") == std::string::npos
                               ? std::string {}
                               : "the guard of q's range place compares the blocks without the null test of eb_1";
                });
        }
        return where;
    };
    lc("h1c_earlier_null_local",
       "int *a = NULL; q = malloc_n(n); the loop writes q[i] (and *a under a != NULL): the place of q is not turned off by the null a",
       [=](Kit& k)
       {
           nullroot(k, 0);
       });
    lc("h1c_earlier_null_local_vacuity",
       "the same with check(false) after the loop: it fails (the place's facts are not inconsistent)",
       [=](Kit& k)
       {
           k.fail("check", nullroot(k, 1));
       });
    lc("h1c_earlier_null_param",
       "owning global gp in the contract (owns(gp): its block is a site through a load, a token place off where gp is null), q = malloc_n(n); the loop writes q[i]: the place of q beside a root that may be null",
       [=](Kit& k)
       {
           nullroot(k, 2);
       });
    lc("h1c_earlier_null_param_vacuity", "the same with check(false) after the loop: it fails",
       [=](Kit& k)
       {
           k.fail("check", nullroot(k, 3));
       });
}

} // namespace
