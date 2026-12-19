// (included by selftest.cpp) M4.6 session 7, Part M (record 0075 item 17, "main(int argc, char **argv)"; the design is build/m4.6/s7/design-m-vir.md): the entry that takes its arguments.  Cases `ma_*` (lowering: each
// verifies, its twin fails at the one row the record names) and `marej_*` (the rules of `check_program`'s `entry()`), `maru_*` (the lowering's own refusal).  The entry holds `argv[0 .. argc]` as the place of
// the one synthetic `reads_range(argv, argc + 1)` clause `Builder::give_entry_args` gives it (never printed as a `requires`); `program_start(argc, argv)` states the arguments' 13 rows, the last of which is the
// only `ARGV_LIVE` of any `ensures`; the use row of a pointer value in the entry's body carries the disjunct `|| ARGV_LIVE(block_of(p))` (decision D1, wide); the entry's place amount is the local `amt_0`.
namespace {

void define_ma_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto CP = [](Kit& k)
    {
        return k.ptr(k.i8);
    };
    auto AV = [](Kit& k)
    {
        return k.ptr(k.ptr(k.i8));
    };
    // `int main(int argc, char **argv)` with the entry's one synthetic clause
    auto entry = [=](Kit& k) -> Function*
    {
        Function* m {k.fn("main", k.i32, {{"argc", k.i32}, {"argv", AV(k)}})};
        k.b.give_entry_args(*m, k.at());
        return m;
    };
    auto argc = [](Kit& k, Function* m)
    {
        return k.pn(m->param_var(0));
    };
    auto argv = [](Kit& k, Function* m)
    {
        return k.pn(m->param_var(1));
    };
    // `argv[i]` as a read (the loaded pointer) and as an address
    auto cell = [=](Kit& k, Function* m, const Expr* i)
    {
        return k.b.elem_addr(argv(k, m), i, k.at());
    };
    auto load = [=](Kit& k, Function* m, const Expr* i)
    {
        return k.deref(cell(k, m, i));
    };
    // the end of `main`: `return 0;`, or `check(false); return 0;` for a vacuity twin; the body is set, the function is the entry
    auto finish = [=](Kit& k, Function* m, std::vector<const Stmt*> st)
    {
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
    };
    // a positive case and its vacuity twin (the same with check(false) last, which must fail: program_start's rows are consistent)
    auto lcv = [](const char* name, const char* doc, const std::function<void(Kit&)>& build)
    {
        lc(name, doc, build);
        lc(std::string(name) + "_vacuity",
           "the same with check(false) after everything: it fails (the arguments' rows are consistent)",
           [build](Kit& k)
           {
               k.vac_tail = true;
               build(k);
               k.fail("check", k.vac_loc);
           });
    };

    // ---- the entry with no loop and no global ----
    // int main(int argc, char **argv) { check(0 <= argc); check(argv != NULL); check(argv[argc] == NULL); return 0; }
    lcv("ma_plain",
        "item 17: the entry holds argv[0 .. argc]: `0 <= argc`, `argv != NULL` and `argv[argc] == NULL` follow from program_start's rows",
        [=](Kit& k)
        {
            Function* m {entry(k)};
            finish(k, m,
                   {k.chk(k.ge_c(argc(k, m), k.i32, "0")), k.chk(k.ne(argv(k, m), k.nul(AV(k)))),
                    k.chk(k.eq(load(k, m, argc(k, m)), k.nul(CP(k))))});
        });

    // the emitted text contains (or does not contain) `needle`
    auto has = [](Kit& k, const std::string& needle)
    {
        k.text_checks.push_back(
            [needle](const std::string& vpr)
            {
                return vpr.find(needle) != std::string::npos ? std::string() : "the Viper lacks `" + needle + "`";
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

    // ---- the use row of a loaded pointer: `char *s = argv[0]; s != NULL` (decision D1, wide) ----
    // int main(int argc, char **argv) { if (argc > 0) { char *s = argv[0]; check(s != NULL); } return 0; }
    lcv("ma_load",
        "item 17 (D1): `argv[0]` loaded into a local under `argc > 0`: the use row of `s` carries `|| ARGV_LIVE(block_of(s))`, so `s != NULL` and the check pass",
        [=](Kit& k)
        {
            Function* m {entry(k)};
            Var* s {k.local(m, "s", CP(k))};
            finish(k, m,
                   {IF(k, k.gt(argc(k, m), N(k, "0")),
                       {k.decl(s, load(k, m, N(k, "0"))), k.chk(k.ne(k.pn(s), k.nul(CP(k))))})});
            has(k, "ARGV_LIVE(block_of(v_s__");
        });

    // ---- the loop of S61 (e): count the non-null `argv[i]` ----
    // int main(int argc, char **argv) { int count = 0; int i = 0; while (i < argc) invariant(0 <= i && i <= argc && count == i) decreases(argc - i) { if (argv[i] != NULL) { count++; } i++; } check(count == argc); return 0; }
    // `mode`: 0 the loop; 1 `check(count == argc - 1)` (fails)
    const auto loop_prog = [=](Kit& k, int mode, const Stmt** at_out)
    {
        Function* m {entry(k)};
        Var* count {k.local(m, "count", k.i32)};
        Var* i {k.local(m, "i", k.i32)};
        const Stmt* inc {k.asg(count, k.add(k.v(count), N(k, "1")))};
        const Stmt* step {k.asg(i, k.add(k.v(i), N(k, "1")))};
        const Stmt* body {k.blkc({IF(k, k.ne(load(k, m, k.v(i)), k.nul(CP(k))), {inc}), step})};
        const Stmt* loop {k.whl(
            k.lt(k.v(i), argc(k, m)),
            {k.cl(k.land(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), argc(k, m))), k.eq(k.v(count), k.v(i))))},
            {k.cl(k.sub(argc(k, m), k.v(i)))}, body)};
        const Stmt* c {k.chk(k.eq(k.v(count), mode == 1 ? k.sub(argc(k, m), N(k, "1")) : argc(k, m)))};
        finish(k, m, {k.decl(count, N(k, "0")), k.decl(i, N(k, "0")), loop, c});
        if (at_out != nullptr)
        {
            *at_out = c;
        }
    };
    lcv("ma_loop",
        "item 17: S61 (e)'s loop: every argv[i] below argc is non-null, so `count == argc` after the loop; the loop's places name the local `amt_0` and carry no ARGV_LIVE invariant",
        [=](Kit& k)
        {
            loop_prog(k, 0, nullptr);
            has(k, "var amt_0: Perm");
            has(k, "amt_0 := write / 2");
            lacks(
                k,
                "invariant forall k: Int :: { loc(block_of(p_argv__1), k) } ((offset_of(p_argv__1) <= k) && (k < (offset_of(p_argv__1) + p_argc__0))) ==> ARGV_LIVE");
        });
    lc("ma_loop_wrong", "the same with `check(count == argc - 1)` (no overflow: `0 <= argc`): the check fails",
       [=](Kit& k)
       {
           const Stmt* c {nullptr};
           loop_prog(k, 1, &c);
           k.fail("check", c->loc);
       });

    // ---- a global beside the arguments: program_start's rows, then the 13 ----
    // int g = 3;   int main(int argc, char **argv) { check(g == 3); check(argv[argc] == NULL); return 0; }
    lcv("ma_global",
        "item 17: a global `int g = 3` and the arguments: program_start holds both (the global's row first, the 13 argument rows last)",
        [=](Kit& k)
        {
            Global* g {k.prog.add_global("g", k.i32, k.at(), nullptr)};
            g->init = N(k, "3");
            g->value = "3";
            Function* m {entry(k)};
            finish(k, m,
                   {k.chk(k.eq_c(k.deref(k.b.global_addr(g, k.at())), k.i32, "3")),
                    k.chk(k.eq(load(k, m, argc(k, m)), k.nul(CP(k))))});
        });

    // a global pointer of unknown value: `p = argv[0]` under `argc > 0`, then `p != NULL` (the use row of `p` carries the global's disjunct and ARGV_LIVE, in that order)
    // char *p;   int main(int argc, char **argv) { if (argc > 0) { p = argv[0]; check(p != NULL); } return 0; }
    lcv("ma_global_load",
        "item 17 (D1): a global pointer `p` of unknown value is assigned `argv[0]`; the use row of the stored value passes by ARGV_LIVE, and the row carries the globals' disjunct before it",
        [=](Kit& k)
        {
            Global* p {k.prog.add_global("p", CP(k), k.at(), nullptr)};
            p->init_kind = Global::Init::Unknown;
            Function* m {entry(k)};
            const Expr* pa {k.b.global_addr(p, k.at())};
            finish(k, m,
                   {IF(k, k.gt(argc(k, m), N(k, "0")),
                       {k.store(pa, load(k, m, N(k, "0"))),
                        k.chk(k.ne(k.deref(k.b.global_addr(p, k.at())), k.nul(CP(k))))})});
            has(k, "lvloc(GB_p__0()))) || ARGV_LIVE(block_of(");
        });

    // ---- a literal beside the arguments (the aliasing note of the audit: item 10's inequality and `write / 2` on the same cells) ----
    // int main(int argc, char **argv) { char *s = "x"; check(s[0] == 120); check(argv[argc] == NULL); return 0; }
    lcv("ma_lit",
        "item 17 and item 8: a string literal and the arguments in one unit: both groups are held, the literal's `s[0] == 'x'` and `argv[argc] == NULL` hold",
        [=](Kit& k)
        {
            Function* m {entry(k)};
            Var* s {k.local(m, "s", CP(k))};
            const Literal* l {k.prog.add_literal({120}, k.i8, k.at())};
            finish(k, m,
                   {k.decl(s, k.b.literal_addr(l, k.at())),
                    k.chk(k.eq_c(k.deref(k.b.elem_addr(k.pn(s), N(k, "0"), k.at())), k.i8, "120")),
                    k.chk(k.eq(load(k, m, argc(k, m)), k.nul(CP(k))))});
        });

    // ---- a call that lends from the held place ----
    // int h(int n, char **p) requires(0 <= n && n < 100 && reads_range(p, n + 1)) ensures(reads_range(p, n + 1)) { [nothing | if (p[0] != NULL) { t = 1; }] return 0; }
    // int main(int argc, char **argv) { if (argc < 100) { h(argc, argv); } return 0; }
    // `mode`: 0 the helper reads nothing; 1 the helper compares `p[0]` to NULL (its use row has no ARGV_LIVE disjunct: `lifetime` inside the helper)
    const auto call_prog = [=](Kit& k, int mode, const Expr** read_out)
    {
        Function* h {k.fn("h", k.i32, {{"n", k.i32}, {"p", AV(k)}})};
        auto fx = [&](int i)
        {
            return k.b.text(k.F(h, i), h->params[static_cast<size_t>(i)].name);
        };
        auto place = [&](int amount)
        {
            const Expr* count {k.b.text(k.add(fx(0), N(k, "1")), "n + 1")};
            return k.b.range_atom(AtomKind::ReadsRange, fx(1), count, amount, k.at());
        };
        k.req(h, k.land(k.land(k.ge_c(fx(0), k.i32, "0"), k.lt(fx(0), N(k, "100"))), place(0)));
        k.ens(h, place(0));
        std::vector<const Stmt*> hb;
        Var* t {k.local(h, "t", k.i32)};
        hb.push_back(k.decl(t, N(k, "0")));
        if (mode == 1)
        {
            const Expr* r {k.deref(k.b.elem_addr(k.pn(h->param_var(1)), N(k, "0"), k.at()))};
            if (read_out != nullptr)
            {
                *read_out = r;
            }
            hb.push_back(IF(k, k.ne(r, k.nul(CP(k))), {k.asg(t, N(k, "1"))}));
        }
        hb.push_back(k.ret(N(k, "0")));
        h->body = k.blkc(std::move(hb));
        k.done(h);
        Function* m {entry(k)};
        finish(k, m, {IF(k, k.lt(argc(k, m), N(k, "100")), {k.es(k.call(h, {argc(k, m), argv(k, m)}))})});
    };
    lcv("ma_call_range",
        "item 17: `main` lends `argv[0 .. argc]` to a helper that holds `reads_range(p, n + 1)` and reads nothing: the call verifies from the entry's place (`amt_0`)",
        [=](Kit& k)
        {
            call_prog(k, 0, nullptr);
        });
    lc("ma_helper_load_fail",
       "item 17 (D1, section 3.1): the helper compares `p[0]` to NULL: its use row has no ARGV_LIVE disjunct (it is printed in the entry's body only), so it fails `lifetime` inside the helper; the call in `main` verifies",
       [=](Kit& k)
       {
           const Expr* r {nullptr};
           call_prog(k, 1, &r);
           k.fail_only("lifetime", r->loc, 2U, 1U);
       });

    // int o(int n, char **p) requires(0 <= n && n < 100 && owns_range(p, n + 1)) ensures(owns_range(p, n + 1)) { return 0; }
    // int main(int argc, char **argv) { if (argc < 100) { o(argc, argv); } return 0; }       a callee that writes through `p` needs `write`: the entry holds `write / 2` of each cell
    lc("ma_call_owns_fail",
       "item 17: `argv[0 .. argc]` is a read place: a callee that holds `owns_range(p, n + 1)` cannot be given it (the call fails `permission`: no program can write the argument array)",
       [=](Kit& k)
       {
           Function* o {k.fn("o", k.i32, {{"n", k.i32}, {"p", AV(k)}})};
           auto fx = [&](int i)
           {
               return k.b.text(k.F(o, i), o->params[static_cast<size_t>(i)].name);
           };
           auto place = [&](int amount)
           {
               const Expr* count {k.b.text(k.add(fx(0), N(k, "1")), "n + 1")};
               return k.b.range_atom(AtomKind::OwnsRange, fx(1), count, amount, k.at());
           };
           k.req(o, k.land(k.land(k.ge_c(fx(0), k.i32, "0"), k.lt(fx(0), N(k, "100"))), place(0)));
           k.ens(o, place(0));
           o->body = k.blkc({k.ret(N(k, "0"))});
           k.done(o);
           Function* m {entry(k)};
           const Expr* call {k.call(o, {argc(k, m), argv(k, m)})};
           finish(k, m, {IF(k, k.lt(argc(k, m), N(k, "100")), {k.es(call)})});
           k.fail_only("permission", call->loc, 8U, 4U);
       });

    // ---- argv++ ----
    // int main(int argc, char **argv) { if (argc > 1) { argv++; check(argv[0] != NULL); } return 0; }
    lcv("ma_step",
        "item 17: `argv++` under `argc > 1`: `argv[0]` is then the old `argv[1]` of the held range, non-null (it is below argc)",
        [=](Kit& k)
        {
            Function* m {entry(k)};
            const Var* av {m->param_var(1)};
            finish(k, m,
                   {IF(k, k.gt(argc(k, m), N(k, "1")),
                       {k.asg(av, k.b.elem_addr(argv(k, m), N(k, "1"), k.at(), ElemForm::Add)),
                        k.chk(k.ne(load(k, m, N(k, "0")), k.nul(CP(k))))})});
        });

    // ---- the byte-identity witness: a parameterless `main` prints nothing of the arguments ----
    // char *g;   int main(void) { check(g == NULL); return 0; }
    lc("ma_noargs_witness",
       "item 17 (byte-identity): a parameterless `main` in a unit with a global pointer and a pointer compare: no ARGV_LIVE, no formal on program_start, no amt_0",
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("g", CP(k), k.at(), nullptr)};
           g->init_kind = Global::Init::Null;
           Function* m {k.fn("main", k.i32)};
           finish(k, m, {k.chk(k.eq(k.deref(k.b.global_addr(g, k.at())), k.nul(CP(k))))});
           lacks(k, "ARGV_LIVE");
           lacks(k, "amt_0");
           lacks(k, "method program_start(p_");
           has(k, "method program_start()");
       });

    // ---- twins: each fails at the one row (or the two) the record names ----
    // `body(k, m)` the statements under `if (argc > 0)`; the fail rows are the case's
    auto under_argc = [=](Kit& k, const std::function<std::vector<const Stmt*>(Kit&, Function*)>& body)
    {
        Function* m {entry(k)};
        finish(k, m, {IF(k, k.gt(argc(k, m), N(k, "0")), body(k, m))});
    };
    // argv[0] = NULL
    lc("ma_store_fail",
       "item 17: the cells of argv are held at `write / 2`: `argv[0] = NULL` fails `permission` at the store",
       [=](Kit& k)
       {
           const Stmt* st {nullptr};
           under_argc(k,
                      [&](Kit& kk, Function* m) -> std::vector<const Stmt*>
                      {
                          st = kk.store(cell(kk, m, N(kk, "0")), kk.nul(CP(kk)));
                          return {st};
                      });
           k.fail("permission", st->loc);
       });
    // char c = argv[0][0]
    lc("ma_charread_fail",
       "item 17: nothing is said or held about what argv[0] points to: `argv[0][0]` fails `out-of-bounds` and `permission` (and passes its use row: D1)",
       [=](Kit& k)
       {
           const Expr* rd {nullptr};
           under_argc(k,
                      [&](Kit& kk, Function* m) -> std::vector<const Stmt*>
                      {
                          Var* c {kk.local(m, "c", kk.i8)};
                          rd = kk.deref(kk.b.elem_addr(load(kk, m, N(kk, "0")), N(kk, "0"), kk.at()));
                          return {kk.decl(c, rd)};
                      });
           k.fail("out-of-bounds", rd->loc);
           k.fail("permission", rd->loc);
       });
    // argv[0][0] = 'x'
    lc("ma_charwrite_fail", "item 17: `argv[0][0] = 'x'` fails `out-of-bounds` and `permission`",
       [=](Kit& k)
       {
           const Stmt* st {nullptr};
           under_argc(k,
                      [&](Kit& kk, Function* m) -> std::vector<const Stmt*>
                      {
                          st = kk.store(kk.b.elem_addr(load(kk, m, N(kk, "0")), N(kk, "0"), kk.at()),
                                        kk.num(kk.i8, "120"));
                          return {st};
                      });
           k.fail("out-of-bounds", st->loc);
           k.fail("permission", st->loc);
       });
    // char *s = argv[argc + 1]
    lc("ma_oob_fail",
       "item 17: `argv[argc + 1]` is past the held range: `out-of-bounds` and `permission`, and `argc + 1` may overflow",
       [=](Kit& k)
       {
           const Expr* idx {nullptr};
           const Expr* rd {nullptr};
           Function* m {entry(k)};
           Var* s {k.local(m, "s", CP(k))};
           idx = k.add(argc(k, m), N(k, "1"));
           rd = load(k, m, idx);
           finish(k, m, {k.decl(s, rd)});
           k.fail("overflow", idx->loc);
           k.fail("out-of-bounds", rd->loc);
           k.fail("permission", rd->loc);
       });
    // check(0 < argc)
    lc("ma_argc_pos_fail", "item 17: `0 < argc` is not known (`argc` may be 0): the check fails",
       [=](Kit& k)
       {
           Function* m {entry(k)};
           const Stmt* c {k.chk(k.gt(argc(k, m), N(k, "0")))};
           finish(k, m, {c});
           k.fail("check", c->loc);
       });
    // check(argv[0] != NULL) with no `argc > 0`
    lc("ma_nonnull_fail",
       "item 17: `argv[0]` may be the terminating NULL (`argc` may be 0): the check fails; the load itself is in the range",
       [=](Kit& k)
       {
           Function* m {entry(k)};
           const Stmt* c {k.chk(k.ne(load(k, m, N(k, "0")), k.nul(CP(k))))};
           finish(k, m, {c});
           k.fail("check", c->loc);
       });
    // free(argv[0])
    lc("ma_free_fail",
       "item 17: `free(argv[0])`: the argument string's block has no free token (the first of the four `invalid-free` rows fails; Silicon goes on only on the path where the later rows' guard `argv[0] != NULL` is false)",
       [=](Kit& k)
       {
           Function* fr {heap_free_view(k, k.i8)};
           const Expr* call {nullptr};
           under_argc(k,
                      [&](Kit& kk, Function* m) -> std::vector<const Stmt*>
                      {
                          call = kk.call(fr, {load(kk, m, N(kk, "0"))});
                          return {kk.es(call)};
                      });
           k.fail_only("invalid-free", call->loc, 4U, 0U);
       });

    // ---- the soundness argument's premises (record 0075 item 17, "Amended before Part M's code" (b)): the disjunct proves nothing about a block that is not an argument string's ----
    // char x = 1; char *q = &x; if (argc > 0) { int e = (argv[0] == q); }       the compare of `argv[0]` with a pointer of another block: `pointer-comparison` (one of them may be one past its end)
    lc("ma_cmp_other_fail",
       "item 17 (b)(i): `argv[0] == &x`: the pointer-comparison row is not provable (WF gives `offset <= len` for argv[0] and nothing more), so no equality of an argument pointer with another block's reaches the use rows",
       [=](Kit& k)
       {
           Function* m {entry(k)};
           Var* x {k.cell(m, "x", k.i8)};
           Var* q {k.local(m, "q", CP(k))};
           Var* e {k.local(m, "e", k.i32)};
           const Expr* cmp {k.eq(load(k, m, N(k, "0")), k.pn(q))};
           finish(k, m,
                  {k.decl(x, k.num(k.i8, "1")), k.decl(q, k.addr(x)),
                   IF(k, k.gt(argc(k, m), N(k, "0")), {k.decl(e, k.bi(k.i32, cmp))})});
           k.fail("pointer-comparison", cmp->loc);
       });
    // char *q = NULL; { char x = 1; q = &x; } if (argc > 0) { int e = (argv[0] == q); }       `q` points to an object whose block has ended
    lc("ma_cmp_scope_fail",
       "item 17 (b): a pointer to a local after its scope, compared with `argv[0]`: its own use row fails `lifetime` (ARGV_LIVE of its block is not provable), before any equality is available",
       [=](Kit& k)
       {
           Function* m {entry(k)};
           Var* x {k.cell(m, "x", k.i8)};
           Var* q {k.local(m, "q", CP(k))};
           Var* e {k.local(m, "e", k.i32)};
           const Expr* qr {k.pn(q)};
           const Expr* cmp {k.eq(load(k, m, N(k, "0")), qr)};
           finish(k, m,
                  {k.decl(q, k.nul(CP(k))), k.blkc({k.decl(x, k.num(k.i8, "1")), k.asg(q, k.addr(x))}),
                   IF(k, k.gt(argc(k, m), N(k, "0")), {k.decl(e, k.bi(k.i32, cmp))})});
           k.fail("lifetime", qr->loc);
           k.fail("pointer-comparison", cmp->loc);
       });
    // char *q = malloc(1); if (q != NULL) { free(q); if (argc > 0) { int e = (argv[0] == q); } }
    lc("ma_cmp_freed_fail",
       "item 17 (b): a freed heap block's pointer compared with `argv[0]`: its own use row fails `lifetime` (the block's liveness cell is gone and ARGV_LIVE of its block is not provable)",
       [=](Kit& k)
       {
           Function* ml {heap_alloc_counted_view(k, "malloc", k.i8)};
           Function* fr {heap_free_array_view(k, k.i8)};
           Function* m {entry(k)};
           Var* q {k.local(m, "q", CP(k))};
           Var* e {k.local(m, "e", k.i32)};
           const Expr* qr {k.pn(q)};
           const Expr* cmp {k.eq(load(k, m, N(k, "0")), qr)};
           finish(
               k, m,
               {k.decl(q, k.call(ml, {N(k, "1")})),
                IF(k, k.ne(k.pn(q), k.nul(CP(k))),
                   {k.es(k.call(fr, {k.pn(q)})), IF(k, k.gt(argc(k, m), N(k, "0")), {k.decl(e, k.bi(k.i32, cmp))})})});
           k.fail("lifetime", qr->loc);
           k.fail("pointer-comparison", cmp->loc);
       });

    // ---- literals beside the arguments (record 0075 item 10's inequality `L / (L + 1) < write` and the entry's group of `write / 2` on other cells: audit note 3.6) ----
    // char *s = "x"; char *t = "y"; check(0 <= argc); check(argv[argc] == NULL); check(s[0] == 120); check(t[0] == 121);
    // `lits`: the number of literals (1 or 2); `store`: also `argv[0] = NULL` under `argc > 0` (fails).  No loop over argv: a loop in a function that holds a literal and a range place fails an internal check
    // on the base too (the `kl_` snapshot of the place's liveness cell against the literal's group: `build/m4.6/s7/il-analyst-m2/c/litloop.c`), a limit that is not Part M's
    const auto lit_prog = [=](Kit& k, int lits, bool store, const Stmt** at_out)
    {
        Function* m {entry(k)};
        Var* s {k.local(m, "s", CP(k))};
        Var* t {k.local(m, "t", CP(k))};
        const Literal* lx {k.prog.add_literal({120}, k.i8, k.at())};
        const Literal* ly {lits == 2 ? k.prog.add_literal({121}, k.i8, k.at()) : nullptr};
        std::vector<const Stmt*> st {k.decl(s, k.b.literal_addr(lx, k.at())),
                                     k.decl(t, ly != nullptr ? k.b.literal_addr(ly, k.at()) : k.nul(CP(k))),
                                     k.chk(k.ge_c(argc(k, m), k.i32, "0")),
                                     k.chk(k.eq(load(k, m, argc(k, m)), k.nul(CP(k)))),
                                     k.chk(k.eq_c(k.deref(k.b.elem_addr(k.pn(s), N(k, "0"), k.at())), k.i8, "120"))};
        if (ly != nullptr)
        {
            st.push_back(k.chk(k.eq_c(k.deref(k.b.elem_addr(k.pn(t), N(k, "0"), k.at())), k.i8, "121")));
        }
        if (store)
        {
            const Stmt* w {k.store(cell(k, m, N(k, "0")), k.nul(CP(k)))};
            st.push_back(IF(k, k.gt(argc(k, m), N(k, "0")), {w}));
            if (at_out != nullptr)
            {
                *at_out = w;
            }
        }
        finish(k, m, std::move(st));
    };
    lcv("ma_lit_one",
        "item 17 and item 8: one literal `\"x\"` (its group at `write / 2`, L = 1) and the arguments (`write / 2`): `argv[argc] == NULL` and `s[0] == 'x'` hold",
        [=](Kit& k)
        {
            lit_prog(k, 1, false, nullptr);
        });
    lcv("ma_lit_two",
        "item 17 and item 8: two literals (each group at `write / 3`) and the arguments (`write / 2`): the arguments' rows and both literals' bytes verify",
        [=](Kit& k)
        {
            lit_prog(k, 2, false, nullptr);
        });
    lc("ma_lit_store_fail",
       "item 17 and item 8: with a literal in the unit `argv[0] = NULL` still fails `permission` (the model aliasing a literal's cell with an argument cell is never provable, so no store becomes provable)",
       [=](Kit& k)
       {
           const Stmt* w {nullptr};
           lit_prog(k, 1, true, &w);
           k.fail("permission", w->loc);
       });
    lc("ma_lit_two_store_fail",
       "item 17 and item 8: with two literals `argv[0] = NULL` still fails `permission` (`1/2 + 1/3 + 1/3 > write` in an aliasing model prunes it, never proves the store)",
       [=](Kit& k)
       {
           const Stmt* w {nullptr};
           lit_prog(k, 2, true, &w);
           k.fail("permission", w->loc);
       });

    // ---- an `ensures` on the entry: over `argc` and the result (not over `argv`): the wf method skips the synthetic clause ----
    // int main(int argc, char **argv) ensures(0 <= argc && result == [0|1]) { return 0; }
    const auto ens_prog = [=](Kit& k, bool wrong, const Stmt** at_out)
    {
        Function* m {entry(k)};
        k.ens(m, k.land(k.ge_c(k.F(m, 0), k.i32, "0"), k.eq_c(k.R(m), k.i32, wrong ? "1" : "0")));
        const Stmt* r {k.ret(N(k, "0"))};
        m->body = k.blkc({r});
        k.done(m);
        k.prog.set_entry(m);
        if (at_out != nullptr)
        {
            *at_out = r;
        }
    };
    lc("ma_ensures",
       "item 17: an `ensures` of `main` over `argc` and the result stays: it verifies, and its `__wf` method does not state the synthetic clause",
       [=](Kit& k)
       {
           ens_prog(k, false, nullptr);
           has(k, "method f_main__0__wf(");
       });
    lc("ma_ensures_wrong", "the same claiming `result == 1`: the postcondition fails at the return",
       [=](Kit& k)
       {
           const Stmt* r {nullptr};
           ens_prog(k, true, &r);
           k.fail("postcondition", r->loc);
       });
    lc("ma_noensures_nowf",
       "item 17: with no `ensures` of the user's the entry has no `__wf` method (the synthetic clause alone selects none)",
       [=](Kit& k)
       {
           Function* m {entry(k)};
           finish(k, m, {});
           lacks(k, "f_main__0__wf");
       });

    // ---- rejections of check_program's `entry()` (every one an inconsistency of the encoder, which refuses the user's forms at their C lines first) ----
    const std::string form {"the one `reads_range(argv, argc + 1)` clause"};
    // a function named `main` with the given parameter types and no clause; `finish_raw` sets a body and the entry
    auto raw_entry = [=](Kit& k, Type p0, Type p1) -> Function*
    {
        return k.fn("main", k.i32, {{"argc", p0}, {"argv", p1}});
    };
    auto finish_raw = [=](Kit& k, Function* m)
    {
        m->body = k.blkc({k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
    };
    // a clause by hand: `kind`, the count (`argc + 1` when null), `amount`, the field `entry_args`, optionally under a guard (`0 <= argc && atom`)
    auto hand = [=](Kit& k, Function* m, AtomKind kind, const Expr* count, int amount, bool field, bool guard = false)
    {
        const Expr* c {count != nullptr ? count : k.b.text(k.add(k.b.text(k.F(m, 0), "argc"), N(k, "1")), "argc + 1")};
        const Expr* a {k.b.range_atom(kind, k.b.text(k.F(m, 1), "argv"), c, amount, k.at())};
        Clause cl;
        cl.expr = guard ? k.land(k.ge_c(k.F(m, 0), k.i32, "0"), a) : a;
        cl.loc = k.at();
        cl.entry_args = field;
        m->requires_.push_back(cl);
    };
    auto good = [=](Kit& k) -> Function*
    {
        return entry(k);
    };
    rc("marej_none", form,
       [=](Kit& k)
       {
           finish_raw(k, raw_entry(k, k.i32, AV(k)));
       });
    rc("marej_fieldless", form,
       [=](Kit& k)
       {
           Function* m {raw_entry(k, k.i32, AV(k))};
           hand(k, m, AtomKind::ReadsRange, nullptr, 0, false);
           finish_raw(k, m);
       });
    rc("marej_extra_requires", form,
       [=](Kit& k)
       {
           Function* m {good(k)};
           k.req(m, k.ge_c(k.F(m, 0), k.i32, "0"));
           finish_raw(k, m);
       });
    rc("marej_two_clauses", form,
       [=](Kit& k)
       {
           Function* m {good(k)};
           hand(k, m, AtomKind::ReadsRange, nullptr, 0, true);
           finish_raw(k, m);
       });
    rc("marej_amount", form,
       [=](Kit& k)
       {
           Function* m {raw_entry(k, k.i32, AV(k))};
           hand(k, m, AtomKind::ReadsRange, nullptr, 1, true);
           finish_raw(k, m);
       });
    rc("marej_count", form,
       [=](Kit& k)
       {
           Function* m {raw_entry(k, k.i32, AV(k))};
           hand(k, m, AtomKind::ReadsRange, k.b.text(k.F(m, 0), "argc"), 0, true);
           finish_raw(k, m);
       });
    rc("marej_count_two", form,
       [=](Kit& k)
       {
           Function* m {raw_entry(k, k.i32, AV(k))};
           hand(k, m, AtomKind::ReadsRange, k.b.text(k.add(k.b.text(k.F(m, 0), "argc"), N(k, "2")), "argc + 2"), 0,
                true);
           finish_raw(k, m);
       });
    rc("marej_count_swapped", form,
       [=](Kit& k)
       {
           Function* m {raw_entry(k, k.i32, AV(k))};
           hand(k, m, AtomKind::ReadsRange, k.b.text(k.add(N(k, "1"), k.b.text(k.F(m, 0), "argc")), "1 + argc"), 0,
                true);
           finish_raw(k, m);
       });
    rc("marej_owns_range", form,
       [=](Kit& k)
       {
           Function* m {raw_entry(k, k.i32, AV(k))};
           hand(k, m, AtomKind::OwnsRange, nullptr, 0, true);
           finish_raw(k, m);
       });
    rc("marej_guard", form,
       [=](Kit& k)
       {
           Function* m {raw_entry(k, k.i32, AV(k))};
           hand(k, m, AtomKind::ReadsRange, nullptr, 0, true, true);
           finish_raw(k, m);
       });
    rc("marej_base_formal0", form,
       [=](Kit& k)
       {
           // the clause over the first parameter (an `int`): its base is `Formal(0)`
           Function* m {raw_entry(k, k.i32, AV(k))};
           const Expr* c {k.b.text(k.add(k.b.text(k.F(m, 0), "argc"), N(k, "1")), "argc + 1")};
           Clause cl;
           cl.expr = k.b.range_atom(AtomKind::ReadsRange, k.b.text(k.F(m, 0), "argc"), c, 0, k.at());
           cl.loc = k.at();
           cl.entry_args = true;
           m->requires_.push_back(cl);
           finish_raw(k, m);
       });
    // the clause of the real shape but for one field of the atom itself: each of the three is a disjunct of `entry_args_clause` that no shape check behind it covers
    rc("marej_offset", form,
       [=](Kit& k)
       {
           // `reads_range(argv + 1, argc + 1)`: the atom's third operand `c` is set (record 0065 item 8)
           Function* m {raw_entry(k, k.i32, AV(k))};
           const Expr* c {k.b.text(k.add(k.b.text(k.F(m, 0), "argc"), N(k, "1")), "argc + 1")};
           Clause cl;
           cl.expr = k.b.range_atom(AtomKind::ReadsRange, k.b.text(k.F(m, 1), "argv"), c, 0, k.at(), N(k, "1"));
           cl.loc = k.at();
           cl.entry_args = true;
           m->requires_.push_back(cl);
           finish_raw(k, m);
       });
    rc("marej_string_atom", form,
       [=](Kit& k)
       {
           // the real clause with `string_atom` set on its atom (a string atom is the pair (p, strlen(p) + 1), not (argv, argc + 1))
           Function* m {raw_entry(k, k.i32, AV(k))};
           hand(k, m, AtomKind::ReadsRange, nullptr, 0, true);
           const_cast<Expr*>(m->requires_[0U].expr)->string_atom = true;
           finish_raw(k, m);
       });
    rc("marej_implicit_atom", form,
       [=](Kit& k)
       {
           // the real clause with `implicit_atom` set on its atom (an atom the encoder adds, not one the entry's rows give)
           Function* m {raw_entry(k, k.i32, AV(k))};
           hand(k, m, AtomKind::ReadsRange, nullptr, 0, true);
           const_cast<Expr*>(m->requires_[0U].expr)->implicit_atom = true;
           finish_raw(k, m);
       });
    rc("marej_p0_long", form,
       [=](Kit& k)
       {
           Function* m {raw_entry(k, k.i64, AV(k))};
           hand(k, m, AtomKind::ReadsRange, nullptr, 0, true);
           finish_raw(k, m);
       });
    rc("marej_p0_bool", form,
       [=](Kit& k)
       {
           Function* m {raw_entry(k, k.bl, AV(k))};
           hand(k, m, AtomKind::ReadsRange, nullptr, 0, true);
           finish_raw(k, m);
       });
    rc("marej_p0_unsigned", form,
       [=](Kit& k)
       {
           Function* m {raw_entry(k, k.u32, AV(k))};
           hand(k, m, AtomKind::ReadsRange, nullptr, 0, true);
           finish_raw(k, m);
       });
    rc("marej_p1_charptr", form,
       [=](Kit& k)
       {
           Function* m {raw_entry(k, k.i32, CP(k))};
           hand(k, m, AtomKind::ReadsRange, nullptr, 0, true);
           finish_raw(k, m);
       });
    rc("marej_p1_intpp", form,
       [=](Kit& k)
       {
           Function* m {raw_entry(k, k.i32, k.ptr(k.ptr(k.i32)))};
           hand(k, m, AtomKind::ReadsRange, nullptr, 0, true);
           finish_raw(k, m);
       });
    rc("marej_p1_unsigned", form,
       [=](Kit& k)
       {
           Function* m {raw_entry(k, k.i32, k.ptr(k.ptr(k.u8)))};
           hand(k, m, AtomKind::ReadsRange, nullptr, 0, true);
           finish_raw(k, m);
       });
    rc("marej_p1_ppp", form,
       [=](Kit& k)
       {
           Function* m {raw_entry(k, k.i32, k.ptr(k.ptr(CP(k))))};
           hand(k, m, AtomKind::ReadsRange, nullptr, 0, true);
           finish_raw(k, m);
       });
    rc("marej_third_param", form,
       [=](Kit& k)
       {
           Function* m {k.fn("main", k.i32, {{"argc", k.i32}, {"argv", AV(k)}, {"envp", AV(k)}})};
           hand(k, m, AtomKind::ReadsRange, nullptr, 0, true);
           finish_raw(k, m);
       });
    rc("marej_one_param", form,
       [=](Kit& k)
       {
           Function* m {k.fn("main", k.i32, {{"argc", k.i32}})};
           finish_raw(k, m);
       });
    rc("marej_marker", form,
       [=](Kit& k)
       {
           Function* m {good(k)};
           m->params[1U].init = InitMarker::RefToUninit;
           finish_raw(k, m);
       });
    rc("marej_restrict", form,
       [=](Kit& k)
       {
           Function* m {good(k)};
           m->params[1U].is_restrict = true;
           finish_raw(k, m);
       });
    rc("marej_not_invalidating", form,
       [=](Kit& k)
       {
           Function* m {good(k)};
           m->params[1U].not_invalidating = true;
           finish_raw(k, m);
       });
    rc("marej_ensures_atom", form,
       [=](Kit& k)
       {
           Function* m {good(k)};
           k.ens(m, k.b.range_atom(AtomKind::ReadsRange, k.b.text(k.F(m, 1), "argv"),
                                   k.b.text(k.add(k.b.text(k.F(m, 0), "argc"), N(k, "1")), "argc + 1"), 0, k.at()));
           finish_raw(k, m);
       });
    rc("marej_ensures_argv", form,
       [=](Kit& k)
       {
           Function* m {good(k)};
           k.ens(m, k.ne(k.b.text(k.F(m, 1), "argv"), k.nul(AV(k))));
           finish_raw(k, m);
       });
    rc("marej_ensures_old_argv", form,
       [=](Kit& k)
       {
           Function* m {good(k)};
           k.ens(m, k.ne(k.old(k.b.text(k.F(m, 1), "argv")), k.nul(AV(k))));
           finish_raw(k, m);
       });
    rc("marej_decreases", form,
       [=](Kit& k)
       {
           Function* m {good(k)};
           k.dec(m, k.F(m, 0));
           finish_raw(k, m);
       });
    rc("marej_noreturn", form,
       [=](Kit& k)
       {
           Function* m {good(k)};
           m->noreturn = true;
           finish_raw(k, m);
       });
    rc("marej_lemma", form,
       [=](Kit& k)
       {
           Function* m {good(k)};
           m->lemma = true;
           finish_raw(k, m);
       });
    rc("marej_pure", form,
       [=](Kit& k)
       {
           Function* m {good(k)};
           m->pure = true;
           finish_raw(k, m);
       });
    rc("marej_predicate", form,
       [=](Kit& k)
       {
           // a read predicate named `main` with the entry's parameters and clause: `verified()` is false for it, and so is `!m->predicate`
           Function* m {good(k)};
           m->predicate = true;
           finish_raw(k, m);
       });
    rc("marej_trusted", form,
       [=](Kit& k)
       {
           Function* m {good(k)};
           m->trusted_reason = "trusted";
           finish_raw(k, m);
       });
    rc("marej_nobody", form,
       [=](Kit& k)
       {
           Function* m {good(k)};
           k.done(m);
           k.prog.set_entry(m);
       });
    rc("marej_ret_long", form,
       [=](Kit& k)
       {
           Function* m {k.fn("main", k.i64, {{"argc", k.i32}, {"argv", AV(k)}})};
           k.b.give_entry_args(*m, k.at());
           m->body = k.blkc({k.ret(k.num(k.i64, "0"))});
           k.done(m);
           k.prog.set_entry(m);
       });
    // the field on a clause of another function, and on the entry's `ensures`: the field marks the entry's one clause and nothing else
    rc("marej_field_elsewhere", "stands in",
       [=](Kit& k)
       {
           Function* g {k.fn("g", k.i32, {{"n", k.i32}, {"p", AV(k)}})};
           hand(k, g, AtomKind::ReadsRange, nullptr, 0, true);
           g->body = k.blkc({k.ret(N(k, "0"))});
           k.done(g);
           Function* m {k.fn("main", k.i32)};
           finish_raw(k, m);
       });
    rc("marej_field_in_noargs_entry", "stands in",
       [=](Kit& k)
       {
           Function* m {k.fn("main", k.i32)};
           Clause cl;
           cl.expr = k.yes();
           cl.loc = k.at();
           cl.entry_args = true;
           m->ensures_.push_back(cl);
           finish_raw(k, m);
       });
    // the lowering's own refusal of a program the checker refuses (`Raw`): an internal error, no crash
    ru("maru_unchecked", "reached lowering without the one reads_range clause",
       [=](Kit& k)
       {
           finish_raw(k, raw_entry(k, k.i32, AV(k)));
       });
    ru("maru_unchecked_fieldless", "reached lowering without the one reads_range clause",
       [=](Kit& k)
       {
           Function* m {raw_entry(k, k.i32, AV(k))};
           hand(k, m, AtomKind::ReadsRange, nullptr, 0, false);
           finish_raw(k, m);
       });
}

} // namespace
