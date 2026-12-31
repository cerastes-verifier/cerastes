// (included by selftest.cpp) M4.6 session 7, question 657 (record 0075 item 9, "Amended in session 7"; the design is build/m4.6/s7/design-l1.md): a loop that carries a held group (a literal's or a read-only
// global's) and a place of a parameter or of the entry's `argv`.  Cases `mb_*` (each verifies, its twin fails at the one row the record names).  The snapshot of the place's liveness (`kl`) and, for a
// parameter's cell place over the field of a carried group's cells, of its value and flag (`kv`, `kd`) is the place's own amount: `perm(..)` less `((lvloc(block_of(P)) == lvloc(G)) ? S : none)` for each
// carried group, in `held_group_rows` order.  Local, heap and global places keep their text (the `mb_beside_*` cases pin it: each `lacks` the subtracted form).
namespace {

void define_mb_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto CP = [](Kit& k)
    {
        return k.ptr(k.i8);
    };
    auto IP = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    auto AV = [](Kit& k)
    {
        return k.ptr(k.ptr(k.i8));
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto RR = [=](Kit& k, Function* f, int p, int n, int amount)
    {
        return k.b.range_atom(AtomKind::ReadsRange, fx(k, f, p), fx(k, f, n), amount, k.at());
    };
    auto RO = [=](Kit& k, Function* f, int p, int n, int amount)
    {
        return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, p), fx(k, f, n), amount, k.at());
    };
    auto has = [](Kit& k, const std::string& needle)
    {
        k.text_checks.push_back(
            [needle](const std::string& vpr)
            {
                if (vpr.find(needle) != std::string::npos)
                {
                    return std::string();
                }
                std::string where;
                for (size_t at {vpr.find(":= perm(")}; at != std::string::npos && where.size() < 900U;
                     at = vpr.find(":= perm(", at + 1U))
                {
                    const size_t from {vpr.rfind('\n', at) + 1U};
                    where += "\n    " + vpr.substr(from, vpr.find('\n', at) - from);
                }
                return "the Viper lacks `" + needle + "`; its snapshots:" + where;
            });
    };
    auto lacks = [](Kit& k, const std::string& needle)
    {
        k.text_checks.push_back(
            [needle](const std::string& vpr)
            {
                return vpr.find(needle) == std::string::npos ? std::string()
                                                             : "the Viper has `" + needle + "` and must not";
            });
    };
    auto IF = [](Kit& k, const Expr* c, std::vector<const Stmt*> then_body)
    {
        return k.iff(c, k.blkc(std::move(then_body)));
    };
    // a positive case and its vacuity twin (the same with check(false) last, which must fail: the groups' and the entry's rows are consistent)
    auto lcv = [](const char* name, const char* doc, const std::function<void(Kit&)>& build)
    {
        lc(name, doc, build);
        lc(std::string(name) + "_vacuity",
           "the same with check(false) after everything: it fails (the rows of the groups and of the place are consistent)",
           [build](Kit& k)
           {
               k.vac_tail = true;
               build(k);
               k.fail("check", k.vac_loc);
           });
    };
    // a read-only global `const int K[n] = {vals...}` (the rest zero)
    auto rog = [](Kit& k, const char* name, unsigned long long n, const std::vector<const char*>& vals) -> Global*
    {
        Global* g {k.prog.add_global(name, k.prog.array_of(k.i32, n), k.at(), nullptr)};
        for (const char* v : vals)
        {
            GlobalLeaf l;
            l.kind = GlobalInit::Value;
            l.value = v;
            l.init = k.num(k.i32, v);
            g->elems.push_back(l);
        }
        g->rest = ArrayRest::Zero;
        g->read_only = true;
        return g;
    };
    // `K[0]` as a read
    auto k0 = [=](Kit& k, const Global* g)
    {
        return k.deref(k.b.elem_addr(k.b.global_addr(g, k.at()), N(k, "0"), k.at()));
    };
    // `s[0]` as a read of a `char *` local
    auto s0 = [=](Kit& k, Var* s)
    {
        return k.deref(k.b.elem_addr(k.pn(s), N(k, "0"), k.at()));
    };

    // ---- the entry: the loop of S61 (e) beside a literal or two, a read-only global, or both ----
    // int main(int argc, char **argv) { [char *s = "x"; char *t = "y"; | the global K = {1, 2}] int count = 0; int i = 0;
    //   while (i < argc) invariant(0 <= i && i <= argc && count == i) decreases(argc - i) { if (argv[i] != NULL) { count++; } [argv[i] = NULL; | s[0] = 'z';] i++; }
    //   check(count == argc); [check(s[0] == 'x'); check(t[0] == 'y'); check(K[0] == 1);] return 0; }
    // `lits`: the literals (0 to 2); `ro`: the read-only global; `variant`: 0 the loop; 1 `argv[i] = NULL` inside the loop (fails: the entry holds a read share of `argv`); 2 `check(count == argc - 1)` (fails);
    // 3 `s[0] = 'z'` inside the loop (fails: no group has `write`).  `at_out` the statement the failure is at
    const auto entry_prog = [=](Kit& k, int lits, bool ro, int variant, const Stmt** at_out)
    {
        Function* m {k.fn("main", k.i32, {{"argc", k.i32}, {"argv", AV(k)}})};
        k.b.give_entry_args(*m, k.at());
        auto argc = [&]()
        {
            return k.pn(m->param_var(0));
        };
        auto argv_cell = [&](const Expr* i)
        {
            return k.b.elem_addr(k.pn(m->param_var(1)), i, k.at());
        };
        Var* s {lits >= 1 ? k.local(m, "s", CP(k)) : nullptr};
        Var* t {lits >= 2 ? k.local(m, "t", CP(k)) : nullptr};
        Var* count {k.local(m, "count", k.i32)};
        Var* i {k.local(m, "i", k.i32)};
        const Global* g {ro ? rog(k, "K", 2, {"1", "2"}) : nullptr};
        std::vector<const Stmt*> st;
        if (lits >= 1)
        {
            st.push_back(k.decl(s, k.b.literal_addr(k.prog.add_literal({120}, k.i8, k.at()), k.at())));
        }
        if (lits >= 2)
        {
            st.push_back(k.decl(t, k.b.literal_addr(k.prog.add_literal({121}, k.i8, k.at()), k.at())));
        }
        st.push_back(k.decl(count, N(k, "0")));
        st.push_back(k.decl(i, N(k, "0")));
        const Stmt* inc {k.asg(count, k.add(k.v(count), N(k, "1")))};
        const Stmt* step {k.asg(i, k.add(k.v(i), N(k, "1")))};
        std::vector<const Stmt*> body {IF(k, k.ne(k.deref(argv_cell(k.v(i))), k.nul(CP(k))), {inc})};
        const Stmt* bad {nullptr};
        if (variant == 1)
        {
            bad = k.store(argv_cell(k.v(i)), k.nul(CP(k)));
            body.push_back(bad);
        }
        if (variant == 3)
        {
            bad = k.store(k.b.elem_addr(k.pn(s), N(k, "0"), k.at()), k.num(k.i8, "122"));
            body.push_back(bad);
        }
        body.push_back(step);
        st.push_back(
            k.whl(k.lt(k.v(i), argc()),
                  {k.cl(k.land(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), argc())), k.eq(k.v(count), k.v(i))))},
                  {k.cl(k.sub(argc(), k.v(i)))}, k.blkc(std::move(body))));
        const Stmt* c {k.chk(k.eq(k.v(count), variant == 2 ? k.sub(argc(), N(k, "1")) : argc()))};
        st.push_back(c);
        if (lits >= 1)
        {
            st.push_back(k.chk(k.eq_c(s0(k, s), k.i8, "120")));
        }
        if (lits >= 2)
        {
            st.push_back(k.chk(k.eq_c(k.deref(k.b.elem_addr(k.pn(t), N(k, "0"), k.at())), k.i8, "121")));
        }
        if (ro)
        {
            st.push_back(k.chk(k.eq_c(k0(k, g), k.i32, "1")));
        }
        if (k.vac_tail)
        {
            const Stmt* v {k.chk(k.no())};
            st.push_back(v);
            k.vac_loc = v->loc;
        }
        st.push_back(k.ret(N(k, "0")));
        m->body = k.blkc(std::move(st));
        k.done(m);
        k.prog.set_entry(m);
        if (at_out != nullptr)
        {
            *at_out = variant == 2 ? c : bad;
        }
    };
    lcv("mb_entry_lit",
        "item 9 (question 657): `main`'s loop over `argv` beside one literal: the loop carries the literal's group and the argv place whose snapshot is its own amount (`perm(..)` less the group's share); the literal's byte and `count == argc` hold after it",
        [=](Kit& k)
        {
            entry_prog(k, 1, false, 0, nullptr);
            has(k,
                "kl_p_argv__1__0 := perm(lvloc(block_of(p_argv__1)).lv) - ((lvloc(block_of(p_argv__1)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)");
        });
    lcv("mb_entry_lit_two",
        "the same beside two literals (each group at `write / 3`): two subtracted terms, in id order",
        [=](Kit& k)
        {
            entry_prog(k, 2, false, 0, nullptr);
            has(k,
                "kl_p_argv__1__0 := (perm(lvloc(block_of(p_argv__1)).lv) - ((lvloc(block_of(p_argv__1)) == lvloc(block_of(LIT_1()))) ? (write / 3) : none)) - ((lvloc(block_of(p_argv__1)) == lvloc(block_of(LIT_2()))) ? (write / 3) : none)");
        });
    lcv("mb_entry_ro",
        "the same beside a `const int K[2]` and no literal: the read-only global's group (`write / 2`) is the subtracted term",
        [=](Kit& k)
        {
            entry_prog(k, 0, true, 0, nullptr);
            has(k, "- ((lvloc(block_of(p_argv__1)) == lvloc(GB_K__");
        });
    lcv("mb_entry_lit_ro",
        "the same beside a `const` global and a literal: the global's term first, then the literal's (the order of the groups' rows; both groups at `write / 2`)",
        [=](Kit& k)
        {
            entry_prog(k, 1, true, 0, nullptr);
            has(k, ") : none)) - ((lvloc(block_of(p_argv__1)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)");
        });
    lc("mb_entry_lit_store_argv",
       "the twin: `argv[i] = NULL` inside the loop beside a literal: the entry holds a read share of `argv`, so the store fails `permission` (the model that aliases the literal's cell never makes it provable)",
       [=](Kit& k)
       {
           const Stmt* w {nullptr};
           entry_prog(k, 1, false, 1, &w);
           k.fail("permission", w->loc);
       });
    lc("mb_entry_lit_wrong",
       "the twin: `check(count == argc - 1)` after the loop beside a literal: the check fails (no vacuity from the subtracted snapshot)",
       [=](Kit& k)
       {
           const Stmt* c {nullptr};
           entry_prog(k, 1, false, 2, &c);
           k.fail("check", c->loc);
       });
    lc("mb_entry_lit_store_literal",
       "the twin: `s[0] = 'z'` through the literal inside the loop: no group has `write`, so the store fails `permission`",
       [=](Kit& k)
       {
           const Stmt* w {nullptr};
           entry_prog(k, 1, false, 3, &w);
           k.fail("permission", w->loc);
       });

    // ---- a function with a range place of `int`, a literal or a read-only global, and a loop that reads the range ----
    // int f(int *p, int n) requires(<reads_range|owns_range>(p, n) && 0 <= n) ensures(<the same>) { [char *s = "x";] int i = 0; while (i < n) invariant(0 <= i && i <= n) decreases(n - i) { int t = p[i]; [BODY] i++; }
    //   check(s[0] == 'x' | K[0] == 1); return 0; }
    // `owns`: owns_range, else reads_range; `ro`: the read-only global K instead of the literal; `variant`: 0 the loop reads `p[i]`; 1 it also writes `p[i] = 0`; 2 it calls `take(p, n)`, a callee that consumes
    // `reads_range(p, n)`; 3 it does not touch `p` (the place is not carried: the text is the one of no place)
    const auto range_prog = [=](Kit& k, bool owns, bool ro, int variant, const Stmt** at_out, SrcLoc* end_out = nullptr)
    {
        Function* take {nullptr};
        if (variant == 2)
        {
            take = k.fn("take", k.vd, {{"p", IP(k)}, {"n", k.i32}});
            k.req(take, k.land(k.ge_c(fx(k, take, 1), k.i32, "0"), RR(k, take, 0, 1, 0)));
            take->body = k.blk({});
            k.done(take);
        }
        Function* f {k.fn("f", k.i32, {{"p", IP(k)}, {"n", k.i32}})};
        k.req(f, k.land(owns ? RO(k, f, 0, 1, 0) : RR(k, f, 0, 1, 0), k.ge_c(fx(k, f, 1), k.i32, "0")));
        k.ens(f, owns ? RO(k, f, 0, 1, 0) : RR(k, f, 0, 1, 0));
        const Global* g {ro ? rog(k, "K", 2, {"1", "2"}) : nullptr};
        Var* s {ro ? nullptr : k.local(f, "s", CP(k))};
        Var* i {k.local(f, "i", k.i32)};
        Var* t {k.local(f, "t", k.i32)};
        auto n = [&]()
        {
            return k.pn(f->param_var(1));
        };
        auto cell = [&](const Expr* e)
        {
            return k.b.elem_addr(k.pn(f->param_var(0)), e, k.at());
        };
        std::vector<const Stmt*> st;
        if (!ro)
        {
            st.push_back(k.decl(s, k.b.literal_addr(k.prog.add_literal({120}, k.i8, k.at()), k.at())));
        }
        st.push_back(k.decl(i, N(k, "0")));
        std::vector<const Stmt*> body;
        const Stmt* bad {nullptr};
        if (variant != 3)
        {
            body.push_back(k.decl(t, k.deref(cell(k.v(i)))));
        }
        if (variant == 1)
        {
            bad = k.store(cell(k.v(i)), N(k, "0"));
            body.push_back(bad);
        }
        if (variant == 2)
        {
            body.push_back(k.es(k.call(take, {k.pn(f->param_var(0)), n()})));
        }
        body.push_back(k.asg(i, k.add(k.v(i), N(k, "1"))));
        const Stmt* loop_body {k.blkc(std::move(body))};
        const Stmt* loop {k.whl(k.lt(k.v(i), n()), {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), n())))},
                                {k.cl(k.sub(n(), k.v(i)))}, loop_body)};
        if (end_out != nullptr)
        {
            *end_out = loop_body->end_loc;
        }
        st.push_back(loop);
        st.push_back(ro ? k.chk(k.eq_c(k0(k, g), k.i32, "1")) : k.chk(k.eq_c(s0(k, s), k.i8, "120")));
        if (k.vac_tail)
        {
            const Stmt* v {k.chk(k.no())};
            st.push_back(v);
            k.vac_loc = v->loc;
        }
        st.push_back(k.ret(N(k, "0")));
        f->body = k.blkc(std::move(st));
        k.done(f);
        if (at_out != nullptr)
        {
            *at_out = variant == 2 ? loop : bad;
        }
    };
    lcv("mb_range_lit",
        "item 9 (question 657): a function with `reads_range(p, n)`, a literal and a loop that reads `p[i]`: the literal's byte still holds after the loop (the place's snapshot is its own amount)",
        [=](Kit& k)
        {
            range_prog(k, false, false, 0, nullptr);
            has(k,
                "kl_p_p__0__0 := perm(lvloc(block_of(p_p__0)).lv) - ((lvloc(block_of(p_p__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)");
        });
    lcv("mb_range_ro",
        "the same with a read-only global `K` instead of the literal (the group at `write / 2` of `GB_K`)",
        [=](Kit& k)
        {
            range_prog(k, false, true, 0, nullptr);
            has(k, "kl_p_p__0__0 := perm(lvloc(block_of(p_p__0)).lv) - ((lvloc(block_of(p_p__0)) == lvloc(GB_K__");
        });
    lcv("mb_owns_range_lit",
        "the same with `owns_range(p, n)` (an amount of `write`: the aliasing model is not pruned by Silicon, so it needs the term too)",
        [=](Kit& k)
        {
            range_prog(k, true, false, 0, nullptr);
            has(k,
                "kl_p_p__0__0 := perm(lvloc(block_of(p_p__0)).lv) - ((lvloc(block_of(p_p__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)");
        });
    lc("mb_range_lit_untouched", "a loop that does not touch `p` carries no place: no snapshot, no subtracted term",
       [=](Kit& k)
       {
           range_prog(k, false, false, 3, nullptr);
           lacks(k, "kl_p_p__0__0");
       });
    lc("mb_range_lit_write",
       "the twin: `p[i] = 0` inside the loop under `reads_range` beside a literal: `permission` at the store",
       [=](Kit& k)
       {
           const Stmt* w {nullptr};
           range_prog(k, false, false, 1, &w);
           k.fail("permission", w->loc);
       });
    lc("mb_range_lit_consume",
       "the twin: a callee that consumes `reads_range(p, n)` inside the loop beside a literal: the iteration ends without the permission it began with (`permission`, at the loop)",
       [=](Kit& k)
       {
           SrcLoc end;
           range_prog(k, false, false, 2, nullptr, &end);
           k.fail_only("permission", end, 3U, 0U, "an iteration of this loop ends without the permission to `p[0..n)`");
           k.fail_only("permission", end, 3U, 1U, "an iteration of this loop ends without the permission to `p[0..n)`");
       });

    // ---- a parameter's CELL place over the field of a carried group's cells: the value and flag snapshots ----
    // int f(char *p) requires(reads(*p)) ensures(reads(*p)) { char *s = "x"; int i = 0; while (i < 3) invariant(0 <= i && i <= 3) decreases(3 - i) { char c = *p; [*p = 'z';] i++; } check(s[0] == 'x'); return 0; }
    // the same over `int *p` and `const int K[2]`.  `variant` 1 (a store `*p = 'z'`) is no case: beside a group of the cell's own field the failed store row's assumption leaves the model where the cell is the
    // group's alive, and the loop's automatic value invariant then fails there too: the user's `permission` error AND an internal check (exit 3), fail closed (`n/cs_store.c` of the report)
    const auto cell_prog = [=](Kit& k, bool chr, int variant, const Stmt** at_out)
    {
        Function* f {k.fn("f", k.i32, {{"p", chr ? CP(k) : IP(k)}})};
        k.req(f, k.b.atom(AtomKind::Reads, fx(k, f, 0), 0, k.at()));
        k.ens(f, k.b.atom(AtomKind::Reads, fx(k, f, 0), 0, k.at()));
        const Global* g {chr ? nullptr : rog(k, "K", 2, {"1", "2"})};
        Var* s {chr ? k.local(f, "s", CP(k)) : nullptr};
        Var* i {k.local(f, "i", k.i32)};
        Var* c {k.local(f, "c", chr ? k.i8 : k.i32)};
        std::vector<const Stmt*> st;
        if (chr)
        {
            st.push_back(k.decl(s, k.b.literal_addr(k.prog.add_literal({120}, k.i8, k.at()), k.at())));
        }
        st.push_back(k.decl(i, N(k, "0")));
        std::vector<const Stmt*> body {k.decl(c, k.deref(k.pn(f->param_var(0))))};
        const Stmt* bad {nullptr};
        if (variant == 1)
        {
            bad = k.store(k.pn(f->param_var(0)), chr ? k.num(k.i8, "122") : N(k, "5"));
            body.push_back(bad);
        }
        body.push_back(k.asg(i, k.add(k.v(i), N(k, "1"))));
        st.push_back(k.whl(k.lt(k.v(i), N(k, "3")),
                           {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "3")))},
                           {k.cl(k.sub(N(k, "3"), k.v(i)))}, k.blkc(std::move(body))));
        st.push_back(chr ? k.chk(k.eq_c(s0(k, s), k.i8, "120")) : k.chk(k.eq_c(k0(k, g), k.i32, "1")));
        if (k.vac_tail)
        {
            const Stmt* v {k.chk(k.no())};
            st.push_back(v);
            k.vac_loc = v->loc;
        }
        st.push_back(k.ret(N(k, "0")));
        f->body = k.blkc(std::move(st));
        k.done(f);
        if (at_out != nullptr)
        {
            *at_out = bad;
        }
    };
    lcv("mb_cell_char_lit",
        "a `char` cell place `reads(*p)` beside a literal (the group's cells have the place's field): the value and flag snapshots are the place's own amount, the cell being one of the literal's or not",
        [=](Kit& k)
        {
            cell_prog(k, true, 0, nullptr);
            has(k,
                "kv_p_p__0__0 := perm(p_p__0.v_schar) - ((((block_of(p_p__0) == block_of(LIT_1())) && (offset_of(LIT_1()) <= offset_of(p_p__0))) && (offset_of(p_p__0) < (offset_of(LIT_1()) + 2))) ? (write / 2) : none)");
            has(k, "kd_p_p__0__0 := perm(p_p__0.d_schar) - (");
        });
    lcv("mb_cell_int_ro",
        "an `int` cell place `reads(*p)` beside a `const int K[2]` (the read-only group's cells, offsets from 0): the same terms over `GB_K`",
        [=](Kit& k)
        {
            cell_prog(k, false, 0, nullptr);
            has(k, "kv_p_p__0__0 := perm(p_p__0.v_int) - ((((block_of(p_p__0) == GB_K__");
        });

    // ---- beside a held group a local cell and a global's place keep their text; a heap place subtracts the group's share (record 0087 item 5, the predicate `place_beside_groups`) ----
    // void f() [requires(reads(g)) ensures(reads(g))] { char *s = "x";  [int x = 7; | int *p = malloc(); if (p != NULL) { *p = 5;] int i = 0; int t = 0;
    //   while (i < 3) invariant(0 <= i && i <= 3) decreases(3 - i) { t = [x | *p | g]; i++; }  [free(p); }] check(s[0] == 'x' | K[0] == 1); }
    // `kind`: 0 a cell `x` (an address-taken local), 1 a heap place (`*p` of a pointer from `malloc`), 2 a global `g` with `reads(g)`; `ro`: the read-only global `K` is the held group instead of the literal.
    // The loop carries the group (it touches memory). The cell's and the global's snapshots stay the plain `perm(..)`: no term subtracts a group's share, so no `? (write` appears.
    // The heap place's liveness snapshot, and its value and flag snapshots where the group's cells have its field, are the plain `perm(..)` less the group's share
    const auto beside_prog = [=](Kit& k, int kind, bool ro)
    {
        Function* ml {kind == 1 ? heap_alloc_view(k, "malloc", k.i32, false) : nullptr};
        Function* fr {kind == 1 ? heap_free_view(k, k.i32) : nullptr};
        Function* f {k.fn("f", k.vd)};
        Global* g {nullptr};
        if (kind == 2)
        {
            g = k.prog.add_global("g", k.i32, k.at(), nullptr);
            g->init = N(k, "3");
            g->value = "3";
            k.req(f, k.b.global_atom(AtomKind::Reads, k.b.global_addr(g, k.at()), 0, k.at()));
            k.ens(f, k.b.global_atom(AtomKind::Reads, k.b.global_addr(g, k.at()), 0, k.at()));
        }
        const Global* ro_g {ro ? rog(k, "K", 2, {"1", "2"}) : nullptr};
        Var* s {ro ? nullptr : k.local(f, "s", CP(k))};
        Var* x {kind == 0 ? k.cell(f, "x", k.i32) : nullptr};
        Var* p {kind == 1 ? k.local(f, "p", IP(k)) : nullptr};
        Var* i {k.local(f, "i", k.i32)};
        Var* t {k.local(f, "t", k.i32)};
        std::vector<const Stmt*> st;
        if (!ro)
        {
            st.push_back(k.decl(s, k.b.literal_addr(k.prog.add_literal({120}, k.i8, k.at()), k.at())));
        }
        std::vector<const Stmt*> scope;
        if (kind == 0)
        {
            st.push_back(k.decl(x, N(k, "7")));
        }
        if (kind == 1)
        {
            st.push_back(k.decl(p, k.call(ml, {})));
            scope.push_back(k.store(k.pn(p), N(k, "5")));
        }
        scope.push_back(k.decl(i, N(k, "0")));
        scope.push_back(k.decl(t, N(k, "0")));
        const Expr* rd {kind == 0 ? k.v(x) : kind == 1 ? k.deref(k.pn(p)) : k.deref(k.b.global_addr(g, k.at()))};
        scope.push_back(
            k.whl(k.lt(k.v(i), N(k, "3")), {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "3")))},
                  {k.cl(k.sub(N(k, "3"), k.v(i)))}, k.blkc({k.asg(t, rd), k.asg(i, k.add(k.v(i), N(k, "1")))})));
        if (kind == 1)
        {
            scope.push_back(k.es(k.call(fr, {k.pn(p)})));
            st.push_back(k.iff(k.ne(k.pn(p), k.nul(IP(k))), k.blkc(std::move(scope))));
        }
        else
        {
            for (const Stmt* sc : scope)
            {
                st.push_back(sc);
            }
        }
        st.push_back(ro ? k.chk(k.eq_c(k0(k, ro_g), k.i32, "1")) : k.chk(k.eq_c(s0(k, s), k.i8, "120")));
        if (k.vac_tail)
        {
            const Stmt* v {k.chk(k.no())};
            st.push_back(v);
            k.vac_loc = v->loc;
        }
        f->body = k.blkc(std::move(st));
        k.done(f);
    };
    // the snapshots are pinned whole, to the end of their lines, so the check cannot pass vacuously on a renamed variable: a cell's and a global's liveness snapshot is the plain `perm(..)` and no
    // subtracted term appears anywhere; a heap place's three permission snapshots are each the text below (beside a literal of `char`s the `int` value and flag have no term)
    const auto beside_check = [=](Kit& k, int kind, bool ro)
    {
        const std::string idx {ro ? "0" : "1"};
        if (kind == 1)
        {
            const std::string p {"v_p__" + idx};
            const std::string live {"lvloc(block_of(" + p + "))"};
            const std::string group {ro ? "lvloc(GB_K__0())" : "lvloc(block_of(LIT_1()))"};
            const std::string cell {ro ? " - ((((block_of(" + p + ") == GB_K__0()) && (0 <= offset_of(" + p +
                                             "))) && (offset_of(" + p + ") < 2)) ? (write / 2) : none)"
                                       : std::string {}};
            has(k, "kl_h" + idx + "__0 := perm(" + live + ".lv) - ((" + live + " == " + group +
                       ") ? (write / 2) : none)\n");
            has(k, "kv_h" + idx + "__0 := perm(" + p + ".v_int)" + cell + "\n");
            has(k, "kd_h" + idx + "__0 := perm(" + p + ".d_int)" + cell + "\n");
            return;
        }
        has(k, kind == 0 ? "kl_v_x__" + idx + "__0 := perm(lvloc(block_of(v_x__" + idx + ")).lv)\n"
                         : "kl_GB_g__0__0 := perm(lvloc(block_of(loc(GB_g__0(), 0))).lv)\n");
        lacks(k, "? (write");
    };
    lcv("mb_beside_cell_lit",
        "a local cell `x` read in a loop of a function that holds a literal: the cell's snapshots are the plain `perm(..)` (the narrow predicate: no group's share is subtracted from a local's place)",
        [=](Kit& k)
        {
            beside_prog(k, 0, false);
            beside_check(k, 0, false);
        });
    lcv("mb_beside_cell_ro", "the same beside a read-only global `K`",
        [=](Kit& k)
        {
            beside_prog(k, 0, true);
            beside_check(k, 0, true);
        });
    lcv("mb_beside_heap_lit",
        "a heap place (`*p` of a pointer from `malloc`) read in a loop beside a literal: its liveness snapshot subtracts the literal's share; its value and flag snapshots are the plain `perm(..)`",
        [=](Kit& k)
        {
            beside_prog(k, 1, false);
            beside_check(k, 1, false);
        });
    lcv("mb_beside_heap_ro",
        "the same beside a read-only global `K`: liveness, value and flag snapshots each subtract `K`'s share",
        [=](Kit& k)
        {
            beside_prog(k, 1, true);
            beside_check(k, 1, true);
        });
    lcv("mb_beside_global_lit",
        "a global `g` with `reads(g)` read in a loop beside a literal: its snapshots are the plain `perm(..)`",
        [=](Kit& k)
        {
            beside_prog(k, 2, false);
            beside_check(k, 2, false);
        });
    lcv("mb_beside_global_ro", "the same beside a read-only global `K`",
        [=](Kit& k)
        {
            beside_prog(k, 2, true);
            beside_check(k, 2, true);
        });
}

} // namespace
