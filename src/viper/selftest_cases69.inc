// (included by selftest.cpp) M4.6 session 5, Part C2 (record 0075 item 11, "Amended before C2's code"; the design is build/m4.6/s5/part-c2-vir.md): `const` arrays as READ-ONLY BLOCKS.
// Cases `ro_*` (lowering: each verifies, its twin fails at the one row the record names), `rorej_*` (the rules K1 to K12 of `check_program`) and `roraw_*` (the lowering's backstop); additions
// only.  A read-only global (`Global::read_only`) is a `GB_` block held at `write / 2` from `program_start`; every function that names it, in its body or its contract, or calls one that
// does, holds the group (rows byte for byte program_start's) in its `requires` and `ensures` and in the loops it carries; the entry holds every one.
namespace {

void define_ro_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto CH = [](Kit& k, const char* v)
    {
        return k.num(k.i8, v);
    };
    auto U = [](Kit& k, const char* v)
    {
        return k.num(k.u64, v);
    };
    auto CP = [](Kit& k)
    {
        return k.ptr(k.i8);
    };
    auto IP = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    // a read-only global `const <et> <name>[n] = {vals...}` (the rest zero), optionally a `static` local of `owner`
    auto rog = [](Kit& k, const char* name, Type et, unsigned long long n, const std::vector<const char*>& vals,
                  const Function* owner = nullptr) -> Global*
    {
        Global* g {k.prog.add_global(name, k.prog.array_of(et, n), k.at(), owner)};
        for (const char* v : vals)
        {
            GlobalLeaf l;
            l.kind = GlobalInit::Value;
            l.value = v;
            l.init = k.num(et, v);
            g->elems.push_back(l);
        }
        g->rest = ArrayRest::Zero;
        g->read_only = true;
        return g;
    };
    // a mutable `int <name>[n] = {vals...}`
    auto mug = [](Kit& k, const char* name, unsigned long long n, const std::vector<const char*>& vals) -> Global*
    {
        Global* g {k.prog.add_global(name, k.prog.array_of(k.i32, n), k.at(), nullptr)};
        for (const char* v : vals)
        {
            GlobalLeaf l;
            l.value = v;
            l.init = k.num(k.i32, v);
            g->elems.push_back(l);
        }
        return g;
    };
    auto ga = [](Kit& k, const Global* g)
    {
        return k.b.global_addr(g, k.at());
    };
    // `K[i]`: the address of the element, a read
    auto gat = [=](Kit& k, const Global* g, const Expr* i, ElemForm form = ElemForm::Subscript)
    {
        return k.b.elem_addr(ga(k, g), i, k.at(), form);
    };
    auto rd = [=](Kit& k, const Global* g, const Expr* i)
    {
        return k.deref(gat(k, g, i));
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto RR = [=](Kit& k, Function* f, int p, int n, int amount)
    {
        return k.b.range_atom(AtomKind::ReadsRange, fx(k, f, p), fx(k, f, n), amount, k.at());
    };
    auto SA = [=](Kit& k, Function* f, AtomKind kind, int p, int amount)
    {
        return k.b.string_atom(kind, fx(k, f, p), k.u64, amount, k.at());
    };
    auto SL = [=](Kit& k, Function* f, int p)
    {
        return k.b.str_len(fx(k, f, p), k.u64, k.at());
    };
    // the end of `main`: `return 0;`, or `check(false); return 0;` for a vacuity twin
    auto main_end = [=](Kit& k, std::vector<const Stmt*>& body)
    {
        if (k.vac_tail)
        {
            const Stmt* v {k.chk(k.no())};
            body.push_back(v);
            k.vac_loc = v->loc;
        }
        body.push_back(k.ret(N(k, "0")));
    };
    // a positive case and its vacuity twin (the same with check(false) last, which must fail: program_start's rows are not inconsistent)
    auto lcv = [](const char* name, const char* doc, const std::function<void(Kit&)>& build)
    {
        lc(name, doc, build);
        lc(std::string(name) + "_vacuity",
           "the same with check(false) after everything: it fails (the read-only block's rows are consistent)",
           [build](Kit& k)
           {
               k.vac_tail = true;
               build(k);
               k.fail("check", k.vac_loc);
           });
    };

    // ---- the table: a lookup at a variable index, a summing loop in a holder, main's loop calling the holder, a direct read ----
    // const int T[8] = {3, 1, 4, 1, 5, 9, 2, 6};
    // int lookup(int i) requires(0 <= i && i < 8) ensures(1 <= result && result <= 9) { return T[i]; }
    // int sum() ensures(0 <= result && result <= 72) { int s = 0; int i = 0; while (i < 8) invariant(...) { s += T[i]; i++; } return s; }
    // int main() { int s = 0; int i = 0; while (i < 8) invariant(..) { s += lookup(i); i++; } check(T[2] == [4|5]); check(sum() <= 72); return 0; }
    // `mode`: 0 the program; 1 `check(T[2] == 5)` (fails)
    const auto table = [=](Kit& k, int mode) -> void
    {
        Global* T {rog(k, "T", k.i32, 8, {"3", "1", "4", "1", "5", "9", "2", "6"})};
        Function* lk {k.fn("lookup", k.i32, {{"i", k.i32}})};
        k.req(lk, k.land(k.ge_c(k.F(lk, 0), k.i32, "0"), k.lt(k.F(lk, 0), N(k, "8"))));
        k.ens(lk, k.land(k.ge_c(k.R(lk), k.i32, "1"), k.le_c(k.R(lk), k.i32, "9")));
        lk->body = k.blk({k.ret(rd(k, T, k.pv(lk, 0)))});
        k.done(lk);
        Function* sm {k.fn("sum", k.i32)};
        k.ens(sm, k.land(k.ge_c(k.R(sm), k.i32, "0"), k.le_c(k.R(sm), k.i32, "72")));
        {
            Var* s {k.local(sm, "s", k.i32)};
            Var* i {k.local(sm, "i", k.i32)};
            const Stmt* step {k.asg(i, k.add(k.v(i), N(k, "1")))};
            const Stmt* add {k.asg(s, k.add(k.v(s), rd(k, T, k.v(i))))};
            const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "8")),
                                    {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "8"))),
                                     k.cl(k.ge_c(k.v(s), k.i32, "0")), k.cl(k.le(k.v(s), k.mul(N(k, "9"), k.v(i))))},
                                    {k.cl(k.sub(N(k, "8"), k.v(i)))}, k.blkc({add, step}))};
            sm->body = k.blkc({k.decl(s, N(k, "0")), k.decl(i, N(k, "0")), loop, k.ret(k.v(s))});
            k.done(sm);
        }
        Function* m {k.fn("main", k.i32)};
        Var* s {k.local(m, "s", k.i32)};
        Var* i {k.local(m, "i", k.i32)};
        Var* t {k.local(m, "t", k.i32)};
        const Stmt* step {k.asg(i, k.add(k.v(i), N(k, "1")))};
        const Stmt* call {k.decl(t, k.call(lk, {k.v(i)}))};
        const Stmt* add {k.asg(s, k.add(k.v(s), k.v(t)))};
        const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "8")),
                                {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "8"))),
                                 k.cl(k.ge_c(k.v(s), k.i32, "0")), k.cl(k.le(k.v(s), k.mul(N(k, "9"), k.v(i))))},
                                {k.cl(k.sub(N(k, "8"), k.v(i)))}, k.blkc({call, add, step}))};
        const Stmt* c1 {k.chk(k.eq_c(rd(k, T, N(k, "2")), k.i32, mode == 1 ? "5" : "4"))};
        Var* u {k.local(m, "u", k.i32)};
        std::vector<const Stmt*> body {k.decl(s, N(k, "0")),
                                       k.decl(i, N(k, "0")),
                                       loop,
                                       c1,
                                       k.decl(u, k.call(sm, {})),
                                       k.chk(k.le_c(k.v(u), k.i32, "72"))};
        main_end(k, body);
        m->body = k.blkc(std::move(body));
        k.done(m);
        k.prog.set_entry(m);
        if (mode == 1)
        {
            k.fail("check", c1->loc);
        }
    };
    lcv("ro_table",
        "item 11 (b): a read-only table T[8]: `lookup` (a variable index) and `sum` (a loop) hold it, `main` holds it from program_start and calls both in a loop; `T[2] == 4` from the value rows",
        [=](Kit& k)
        {
            table(k, 0);
        });
    lc("ro_table_wrongval", "the same with `check(T[2] == 5)`: it fails",
       [=](Kit& k)
       {
           table(k, 1);
       });

    // ---- a loop whose only memory is a call of a holder; a chain of holders; a `static const` local in a recursive function ----
    // const int T[4] = {3, 1, 4, 1};   int f() ensures(result == [1|2]) { return T[1]; }
    // int main() { int i = 0; int t = 0; while (i < 3) invariant(0 <= i && i <= 3) decreases(3 - i) { t = f(); i++; } return 0; }
    const auto loop_call = [=](Kit& k, bool wrong) -> void
    {
        Global* T {rog(k, "T", k.i32, 4, {"3", "1", "4", "1"})};
        Function* f {k.fn("f", k.i32)};
        k.ens(f, k.eq_c(k.R(f), k.i32, wrong ? "2" : "1"));
        const Stmt* r {k.ret(rd(k, T, N(k, "1")))};
        f->body = k.blk({r});
        k.done(f);
        Function* m {k.fn("main", k.i32)};
        Var* i {k.local(m, "i", k.i32)};
        Var* t {k.local(m, "t", k.i32)};
        const Stmt* step {k.asg(i, k.add(k.v(i), N(k, "1")))};
        const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "3")),
                                {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "3")))},
                                {k.cl(k.sub(N(k, "3"), k.v(i)))}, k.blkc({k.asg(t, k.call(f, {})), step}))};
        m->body = k.blkc({k.decl(i, N(k, "0")), k.decl(t, N(k, "0")), loop, k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
        if (wrong)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("ro_loop_call",
       "a loop of `main` whose only memory is the call of a holder carries every read-only group (the call's precondition needs it)",
       [=](Kit& k)
       {
           loop_call(k, false);
       });
    lc("ro_loop_call_wrong", "the same, `f` claiming `result == 2`: the postcondition fails at its return",
       [=](Kit& k)
       {
           loop_call(k, true);
       });
    // int g() ensures(result == [7|8]) { return K[0]; }   int f() ensures(result == [7|8]) { return g(); }   int main() { int r = f(); check(r == 7); return 0; }
    const auto chain = [=](Kit& k, bool wrong) -> void
    {
        Global* K {rog(k, "K", k.i32, 2, {"7", "9"})};
        Function* g {k.fn("g", k.i32)};
        k.ens(g, k.eq_c(k.R(g), k.i32, wrong ? "8" : "7"));
        const Stmt* r {k.ret(rd(k, K, N(k, "0")))};
        g->body = k.blk({r});
        k.done(g);
        Function* f {k.fn("f", k.i32)};
        k.ens(f, k.eq_c(k.R(f), k.i32, wrong ? "8" : "7"));
        f->body = k.blk({k.ret(k.call(g, {}))});
        k.done(f);
        Function* m {k.fn("main", k.i32)};
        Var* x {k.local(m, "r", k.i32)};
        m->body = k.blkc({k.decl(x, k.call(f, {})), k.chk(k.eq_c(k.v(x), k.i32, wrong ? "8" : "7")), k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
        if (wrong)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("ro_chain", "main -> f -> g: `g` names K, `f` holds it only by its call of `g`: `r == 7` through two contracts",
       [=](Kit& k)
       {
           chain(k, false);
       });
    lc("ro_chain_wrong", "the same with `g` claiming 8: the postcondition of `g` fails at its return",
       [=](Kit& k)
       {
           chain(k, true);
       });
    // int f(int n) requires(0 <= n && n < 4) ensures(result == 10 * (n + 1)) decreases(n) { static const int T[4] = {10, 20, 30, 40}; if (n == 0) return T[0]; int k = f(n - 1); return T[n]; }
    // int main() { int r = f(3); check(r >= 10); return 0; }
    const auto static_rec = [=](Kit& k, bool wrong) -> void
    {
        Function* f {k.fn("f", k.i32, {{"n", k.i32}})};
        Global* T {rog(k, "T", k.i32, 4, {"10", "20", "30", "40"}, f)};
        k.req(f, k.land(k.ge_c(k.F(f, 0), k.i32, "0"), k.lt(k.F(f, 0), N(k, "4"))));
        k.ens(f, k.eq(k.R(f), k.mul(N(k, "10"), k.add(k.F(f, 0), N(k, wrong ? "2" : "1")))));
        k.dec(f, k.F(f, 0));
        Var* kv {k.local(f, "k", k.i32)};
        const Stmt* r0 {k.ret(rd(k, T, N(k, "0")))};
        const Stmt* r1 {k.ret(rd(k, T, k.pv(f, 0)))};
        f->body = k.blkc(
            {k.iff(k.eq_c(k.pv(f, 0), k.i32, "0"), r0), k.decl(kv, k.call(f, {k.sub(k.pv(f, 0), N(k, "1"))})), r1});
        k.done(f);
        Function* m {k.fn("main", k.i32)};
        Var* x {k.local(m, "r", k.i32)};
        m->body = k.blkc({k.decl(x, k.call(f, {N(k, "3")})), k.chk(k.ge_c(k.v(x), k.i32, "10")), k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
        if (wrong)
        {
            k.fail("postcondition", r0->loc);
            k.fail("postcondition", r1->loc);
        }
    };
    lc("ro_static_rec",
       "a `static const` local in a recursive function: the group is exhaled and returned at each recursive call; `result == 10 * (n + 1)` from the value rows",
       [=](Kit& k)
       {
           static_rec(k, false);
       });
    lc("ro_static_rec_wrong", "the same claiming `10 * (n + 2)`: one error per `return`",
       [=](Kit& k)
       {
           static_rec(k, true);
       });

    // ---- a read of K in a contract, in a loop invariant ----
    // const int T[4] = {3, 1, 4, 1};
    // int get(int i) requires(0 <= i && i < 4 && T[i] > 0) ensures(result == T[i] [&& result > 3]) { return T[i]; }
    // int main() { int j = 0; int r = 0; while (j < 4) invariant(0 <= j && j <= 4 && T[0] == 3) decreases(4 - j) { r = get(j); j++; } return 0; }
    const auto contract_read = [=](Kit& k, bool wrong) -> void
    {
        Global* T {rog(k, "T", k.i32, 4, {"3", "1", "4", "1"})};
        Function* f {k.fn("get", k.i32, {{"i", k.i32}})};
        k.req(f, k.land(k.land(k.ge_c(k.F(f, 0), k.i32, "0"), k.lt(k.F(f, 0), N(k, "4"))),
                        k.gt(rd(k, T, k.F(f, 0)), N(k, "0"))));
        const Expr* rr {rd(k, T, k.F(f, 0))};
        k.ens(f, k.eq(k.R(f), rr));
        if (wrong)
        {
            k.ens(f, k.gt(k.R(f), N(k, "3")));
        }
        const Stmt* r {k.ret(rd(k, T, k.pv(f, 0)))};
        f->body = k.blk({r});
        k.done(f);
        Function* m {k.fn("main", k.i32)};
        Var* j {k.local(m, "j", k.i32)};
        Var* x {k.local(m, "r", k.i32)};
        const Stmt* step {k.asg(j, k.add(k.v(j), N(k, "1")))};
        const Stmt* loop {k.whl(k.lt(k.v(j), N(k, "4")),
                                {k.cl(k.land(k.land(k.ge_c(k.v(j), k.i32, "0"), k.le_c(k.v(j), k.i32, "4")),
                                             k.eq_c(rd(k, T, N(k, "0")), k.i32, "3")))},
                                {k.cl(k.sub(N(k, "4"), k.v(j)))}, k.blkc({k.asg(x, k.call(f, {k.v(j)})), step}))};
        m->body = k.blkc({k.decl(j, N(k, "0")), k.decl(x, N(k, "0")), loop, k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
        if (wrong)
        {
            k.fail_only("postcondition", r->loc, 2U, 1U); // `result == T[i]` holds, the second clause fails
        }
    };
    lc("ro_contract_read",
       "`get` reads T[i] in its `requires` and its `ensures` (the contract read's framing disjunct: the index inside T); `main`'s loop holds `T[0] == 3` in its invariant and calls it",
       [=](Kit& k)
       {
           contract_read(k, false);
       });
    lc("ro_contract_read_wrong",
       "the same with a second clause `result > 3`: the postcondition fails at the return (T[1] == 1)",
       [=](Kit& k)
       {
           contract_read(k, true);
       });
    // Question 160 (M4.6 session 8): the framing row asserts `block == T && 0 <= offset && offset < 4` as one conjunction, and for an unbounded `i` both bounds fail: Silicon reports
    // one error for each (`0 <= offset` for a negative `i`, `offset < 4` for `i >= 4`), both at the row's line.
    lc("ro_contract_oob",
       "`requires(T[i] > 0)` with no bound on `i`: `__wf`'s framing row is an `out-of-bounds` row (the index may be outside T), at the clause's read",
       [=](Kit& k)
       {
           Global* T {rog(k, "T", k.i32, 4, {"3", "1", "4", "1"})};
           Function* f {k.fn("get", k.i32, {{"i", k.i32}})};
           const Expr* r {rd(k, T, k.F(f, 0))};
           k.req(f, k.gt(r, N(k, "0")));
           f->body = k.blk({k.ret(N(k, "0"))});
           k.done(f);
           k.fail_each_conjunct("out-of-bounds", r->loc, 2U);
       });
    // int main() { int j = 0; while (j < 3) invariant(0 <= j && j <= 3 && T[j] [> 0 | > 1]) decreases(3 - j) { j++; } return 0; }
    const auto inv_read = [=](Kit& k, bool wrong) -> void
    {
        Global* T {rog(k, "T", k.i32, 4, {"3", "1", "4", "1"})};
        Function* m {k.fn("main", k.i32)};
        Var* j {k.local(m, "j", k.i32)};
        const Expr* r {rd(k, T, k.v(j))};
        const Stmt* step {k.asg(j, k.add(k.v(j), N(k, "1")))};
        const Clause inv {k.cl(
            k.land(k.land(k.ge_c(k.v(j), k.i32, "0"), k.le_c(k.v(j), k.i32, "3")), k.gt(r, N(k, wrong ? "1" : "0"))))};
        const Stmt* loop {k.whl(k.lt(k.v(j), N(k, "3")), {inv}, {k.cl(k.sub(N(k, "3"), k.v(j)))}, k.blkc({step}))};
        m->body = k.blkc({k.decl(j, N(k, "0")), loop, k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
        if (wrong)
        {
            k.fail("invariant-preserved", inv.loc);
        }
    };
    lc("ro_inv_read",
       "a loop invariant reading `T[j]` at a variable index (the index bound and the flag are rows of the read)",
       [=](Kit& k)
       {
           inv_read(k, false);
       });
    lc("ro_inv_read_wrong", "the same with `T[j] > 1`: it fails (T[1] == 1) where the loop maintains it",
       [=](Kit& k)
       {
           inv_read(k, true);
       });

    // ---- a string or a range rooted at K ----
    // size_t mylen(const char *s) requires(string(s)) ensures(string(s) && result == strlen(s))  (Part B's)
    const auto mylen = [=](Kit& k) -> Function*
    {
        Function* f {k.fn("mylen", k.u64, {{"s", CP(k)}})};
        k.req(f, SA(k, f, AtomKind::ReadsRange, 0, 0));
        k.ens(f, k.land(SA(k, f, AtomKind::ReadsRange, 0, 0), k.eq(k.R(f), SL(k, f, 0))));
        Var* i {k.local(f, "i", k.u64)};
        const Stmt* step {k.asg(i, k.add(k.v(i), U(k, "1")))};
        const Expr* cell {k.deref(k.b.elem_addr(k.pn(f->param_var(0)), k.v(i), k.at()))};
        const Stmt* loop {k.whl(k.ne(cell, CH(k, "0")), {k.cl(k.le(k.v(i), SL(k, f, 0)))},
                                {k.cl(k.sub(SL(k, f, 0), k.v(i)))}, k.blkc({step}))};
        f->body = k.blkc({k.decl(i, U(k, "0")), loop, k.ret(k.v(i))});
        k.done(f);
        return f;
    };
    // const char K[8] = "hello";   size_t h() ensures(result == v) { return mylen(K [+ c]); }   int main() { size_t r = h(); check(r == v); return 0; }
    // `c`: the offset (0: the decay `&K[0]`, else `K + c`); `via_local`: `const char *p = K; return mylen(p);`; `claim`: what `h` promises (main checks the same)
    const auto strlen_array = [=](Kit& k, int c, bool via_local, const char* claim, const Stmt** at_out) -> void
    {
        Global* K {rog(k, "K", k.i8, 8, {"104", "101", "108", "108", "111", "0"})};
        Function* callee {mylen(k)};
        Function* h {k.fn("h", k.u64)};
        k.ens(h, k.eq(k.R(h), U(k, claim)));
        const Expr* root {ga(k, K)};
        const std::string cs {std::to_string(c)};
        const Expr* arg {k.b.elem_addr(root, N(k, cs.c_str()), k.at(), c == 0 ? ElemForm::Subscript : ElemForm::Add)};
        std::vector<const Stmt*> body;
        const Expr* pass {arg};
        if (via_local)
        {
            Var* p {k.local(h, "p", CP(k))};
            body.push_back(k.decl(p, arg));
            pass = k.pn(p);
        }
        const Stmt* r {k.ret(k.b.call(callee, {pass}, k.at(), {StrArg {0, StrRoot::Array, root}}))};
        body.push_back(r);
        h->body = k.blkc(std::move(body));
        k.done(h);
        if (at_out != nullptr)
        {
            *at_out = r;
        }
        Function* m {k.fn("main", k.i32)};
        Var* x {k.local(m, "r", k.u64)};
        m->body = k.blkc({k.decl(x, k.call(h, {})), k.chk(k.eq(k.v(x), U(k, claim))), k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
    };
    lc("ro_strlen_array",
       "item 6 (iii) over a read-only block: `mylen(K)` of `const char K[8] = \"hello\"`: `str_fz` over the held share (half of it lent), the terminator listed: 5",
       [=](Kit& k)
       {
           strlen_array(k, 0, false, "5", nullptr);
       });
    lc("ro_strlen_array_offset", "`mylen(K + 2)`: 3",
       [=](Kit& k)
       {
           strlen_array(k, 2, false, "3", nullptr);
       });
    lc("ro_strlen_array_wrong", "`mylen(K)` claimed 4: the postcondition fails at the return",
       [=](Kit& k)
       {
           const Stmt* at {nullptr};
           strlen_array(k, 0, false, "4", &at);
           k.fail("postcondition", at->loc);
       });
    lc("ro_strlen_local", "item 6 (iv)'s tie over a read-only block: `const char *p = K; mylen(p)`: 5",
       [=](Kit& k)
       {
           strlen_array(k, 0, true, "5", nullptr);
       });
    lc("ro_strlen_local_wrong", "the same claimed 4",
       [=](Kit& k)
       {
           const Stmt* at {nullptr};
           strlen_array(k, 0, true, "4", &at);
           k.fail("postcondition", at->loc);
       });
    lc("ro_strlen_nozero",
       "`const char K[2] = {'a', 'b'}` has no zero cell: `str_fz`'s precondition fails at the call (`out-of-bounds`)",
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i8, 2, {"97", "98"})};
           Function* callee {mylen(k)};
           Function* h {k.fn("h", k.u64)};
           const Expr* root {ga(k, K)};
           const Expr* c {
               k.b.call(callee, {k.b.elem_addr(root, N(k, "0"), k.at())}, k.at(), {StrArg {0, StrRoot::Array, root}})};
           h->body = k.blkc({k.ret(c)});
           k.done(h);
           k.fail("out-of-bounds", c->loc);
       });
    // int first(int *p, int n) requires(reads_range(p, n) && n >= 1) ensures(reads_range(p, n) && result == p[0]) { return p[0]; }
    const auto first_fn = [=](Kit& k) -> Function*
    {
        Function* f {k.fn("first", k.i32, {{"p", IP(k)}, {"n", k.i32}})};
        k.req(f, k.land(RR(k, f, 0, 1, 0), k.ge_c(k.F(f, 1), k.i32, "1")));
        k.ens(f, k.land(RR(k, f, 0, 1, 0), k.eq(k.R(f), k.deref(k.b.elem_addr(fx(k, f, 0), N(k, "0"), k.at())))));
        f->body = k.blk({k.ret(k.deref(k.b.elem_addr(k.pn(f->param_var(0)), N(k, "0"), k.at())))});
        k.done(f);
        return f;
    };
    // const int T[4] = {3, 1, 4, 1};   int h() ensures(result == v) { return first(<arg>, n); }   int main() { int r = h(); check(r == v); return 0; }
    // `from`: the first element passed (0: `K`, else `&K[from]`), `n` the count, `claim` what `h` promises
    const auto range_arg = [=](Kit& k, int from, int n, const char* claim, const Expr** call_out) -> void
    {
        Global* T {rog(k, "T", k.i32, 4, {"3", "1", "4", "1"})};
        Function* first {first_fn(k)};
        Function* h {k.fn("h", k.i32)};
        k.ens(h, k.eq_c(k.R(h), k.i32, claim));
        const std::string fs {std::to_string(from)};
        const std::string ns {std::to_string(n)};
        const Expr* c {k.call(first, {gat(k, T, N(k, fs.c_str())), N(k, ns.c_str())})};
        h->body = k.blk({k.ret(c)});
        k.done(h);
        if (call_out != nullptr)
        {
            *call_out = c;
        }
        Function* m {k.fn("main", k.i32)};
        Var* x {k.local(m, "r", k.i32)};
        m->body = k.blkc({k.decl(x, k.call(h, {})), k.chk(k.eq_c(k.v(x), k.i32, claim)), k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
    };
    lc("ro_range_arg",
       "a read range rooted at K: `first(K, 4)` returns `T[0] == 3` through the callee's `reads_range` and its contract read",
       [=](Kit& k)
       {
           range_arg(k, 0, 4, "3", nullptr);
       });
    lc("ro_range_arg_offset", "`first(&K[1], 2)`: `T[1] == 1`",
       [=](Kit& k)
       {
           range_arg(k, 1, 2, "1", nullptr);
       });
    lc("ro_range_arg_wrong", "`first(K, 4)` claimed 4: the postcondition fails at the return",
       [=](Kit& k)
       {
           range_arg(k, 0, 4, "4", nullptr);
           // the failing row is `h`'s postcondition at its return
           k.expects.clear();
           Function* h {nullptr};
           for (const Function& f : k.prog.functions())
           {
               if (f.c_name == "h")
               {
                   h = const_cast<Function*>(&f);
               }
           }
           k.fail("postcondition", h->body->stmts[0U]->loc);
       });
    lc("ro_range_arg_count_past", "`first(K, 5)` of a 4-element block: the call's range shape row (`permission`) fails",
       [=](Kit& k)
       {
           const Expr* c {nullptr};
           range_arg(k, 0, 5, "3", &c);
           k.fail_only("permission", c->loc, 9U,
                       0U); // the range shape row (the count past the block) is the first of the call's rows
       });
    // int cmp2(int *a, int *b, int n) requires(reads_range(a, n) && reads_range(b, n) && n >= 1) ensures(reads_range(a, n) && reads_range(b, n) && result == a[0]) { return a[0]; }
    // int h() ensures(result == v) { return cmp2(K, K, 4); }   (two sites rooted at one block: the lend divides by 3)
    const auto two_sites = [=](Kit& k, const char* claim, const Stmt** at_out) -> void
    {
        Global* T {rog(k, "T", k.i32, 4, {"3", "1", "4", "1"})};
        Function* f {k.fn("cmp2", k.i32, {{"a", IP(k)}, {"b", IP(k)}, {"n", k.i32}})};
        k.req(f, k.land(k.land(RR(k, f, 0, 2, 0), RR(k, f, 1, 2, 1)), k.ge_c(k.F(f, 2), k.i32, "1")));
        k.ens(f, k.land(k.land(RR(k, f, 0, 2, 0), RR(k, f, 1, 2, 1)),
                        k.eq(k.R(f), k.deref(k.b.elem_addr(fx(k, f, 0), N(k, "0"), k.at())))));
        f->body = k.blk({k.ret(k.deref(k.b.elem_addr(k.pn(f->param_var(0)), N(k, "0"), k.at())))});
        k.done(f);
        Function* h {k.fn("h", k.i32)};
        k.ens(h, k.eq_c(k.R(h), k.i32, claim));
        const Stmt* r {k.ret(k.call(f, {gat(k, T, N(k, "0")), gat(k, T, N(k, "0")), N(k, "4")}))};
        h->body = k.blk({r});
        k.done(h);
        if (at_out != nullptr)
        {
            *at_out = r;
        }
        Function* m {k.fn("main", k.i32)};
        Var* x {k.local(m, "r", k.i32)};
        m->body = k.blkc({k.decl(x, k.call(h, {})), k.chk(k.eq_c(k.v(x), k.i32, claim)), k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
    };
    lc("ro_two_sites",
       "two range sites rooted at one block in one call, `cmp2(K, K, 4)`: each lend is a third of the held share: `result == 3`",
       [=](Kit& k)
       {
           two_sites(k, "3", nullptr);
       });
    lc("ro_two_sites_wrong", "the same claiming 4",
       [=](Kit& k)
       {
           const Stmt* at {nullptr};
           two_sites(k, "4", &at);
           k.fail("postcondition", at->loc);
       });
    // const int A[2] = {5, 6}; const int B[2] = {7, 8};   int sum2() ensures(result == [12|13]) { return A[0] + B[0]; }   int main() { int r = sum2(); check(r == [12|13]); return 0; }
    const auto two_blocks = [=](Kit& k, bool wrong) -> void
    {
        Global* A {rog(k, "A", k.i32, 2, {"5", "6"})};
        Global* B {rog(k, "B", k.i32, 2, {"7", "8"})};
        Function* f {k.fn("sum2", k.i32)};
        k.ens(f, k.eq_c(k.R(f), k.i32, wrong ? "13" : "12"));
        const Stmt* r {k.ret(k.add(rd(k, A, N(k, "0")), rd(k, B, N(k, "0"))))};
        f->body = k.blk({r});
        k.done(f);
        Function* m {k.fn("main", k.i32)};
        Var* x {k.local(m, "r", k.i32)};
        m->body =
            k.blkc({k.decl(x, k.call(f, {})), k.chk(k.eq_c(k.v(x), k.i32, wrong ? "13" : "12")), k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
        if (wrong)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("ro_two_blocks", "two read-only blocks read in one function: two groups, `A[0] + B[0] == 12`",
       [=](Kit& k)
       {
           two_blocks(k, false);
       });
    lc("ro_two_blocks_wrong", "the same claiming 13",
       [=](Kit& k)
       {
           two_blocks(k, true);
       });

    // ---- beside a mutable array, a literal; the values ----
    // int g[2] = {1, 2}; const int T[3] = {4, 5, 6};
    // int main() { int i = 0; while (i < 3) invariant(0 <= i && i <= 3 && g[0] == 1) decreases(3 - i) { g[1] = T[2]; i++; } check(g[0] == [1|2] && T[2] == 6); return 0; }
    const auto mix_mutable = [=](Kit& k, bool wrong) -> void
    {
        Global* g {mug(k, "g", 2, {"1", "2"})};
        Global* T {rog(k, "T", k.i32, 3, {"4", "5", "6"})};
        Function* m {k.fn("main", k.i32)};
        Var* i {k.local(m, "i", k.i32)};
        const Stmt* wr {k.store(gat(k, g, N(k, "1")), rd(k, T, N(k, "2")))};
        const Stmt* step {k.asg(i, k.add(k.v(i), N(k, "1")))};
        const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "3")),
                                {k.cl(k.land(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "3")),
                                             k.eq_c(rd(k, g, N(k, "0")), k.i32, "1")))},
                                {k.cl(k.sub(N(k, "3"), k.v(i)))}, k.blkc({wr, step}))};
        const Stmt* c {k.chk(
            k.land(k.eq_c(rd(k, g, N(k, "0")), k.i32, wrong ? "2" : "1"), k.eq_c(rd(k, T, N(k, "2")), k.i32, "6")))};
        m->body = k.blkc({k.decl(i, N(k, "0")), loop, c, k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
        if (wrong)
        {
            k.fail("check", c->loc);
        }
    };
    lc("ro_mix_mutable",
       "a mutable global array's place (`kl_`, `old[lh]` rows) and a read-only block's group side by side in `main`'s loop",
       [=](Kit& k)
       {
           mix_mutable(k, false);
       });
    lc("ro_mix_mutable_wrong", "the same checking `g[0] == 2`: it fails",
       [=](Kit& k)
       {
           mix_mutable(k, true);
       });
    // const int T[2] = {3, 4};   int main() { char *p = "abc"; check(p[1] == 98); check(T[0] == 3); [p[0] = 'x';] return 0; }
    const auto lit_mix = [=](Kit& k, bool write, int nlit = 1) -> void
    {
        Global* T {rog(k, "T", k.i32, 2, {"3", "4"})};
        Function* m {k.fn("main", k.i32)};
        Var* p {k.local(m, "p", CP(k))};
        const Literal* l {k.prog.add_literal({97, 98, 99}, k.i8, k.at())};
        std::vector<const Stmt*> body {k.decl(p, k.b.literal_addr(l, k.at()))};
        if (nlit == 2)
        {
            // a second literal, never used beyond its declaration: program_start holds both groups, so `write / 3` each beside K's `write / 2`
            Var* q {k.local(m, "q", CP(k))};
            body.push_back(k.decl(q, k.b.literal_addr(k.prog.add_literal({97, 98, 99}, k.i8, k.at()), k.at())));
        }
        const Stmt* st {nullptr};
        if (write)
        {
            st = k.store(k.b.elem_addr(k.pn(p), N(k, "0"), k.at()), CH(k, "120"));
            body.push_back(st);
        }
        body.push_back(k.chk(k.eq_c(k.deref(k.b.elem_addr(k.pn(p), N(k, "1"), k.at())), k.i8, "98")));
        body.push_back(k.chk(k.eq_c(rd(k, T, N(k, "0")), k.i32, "3")));
        main_end(k, body);
        m->body = k.blkc(std::move(body));
        k.done(m);
        k.prog.set_entry(m);
        if (write)
        {
            k.fail("permission", st->loc, 1U, "", "string literal");
        }
    };
    lcv("ro_lit_mix",
        "K at `write / 2` and one string literal at `write / 2` (L = 1): reads of both; `check(false)` last fails (program_start is satisfiable)",
        [=](Kit& k)
        {
            lit_mix(k, false);
        });
    lc("ro_lit_write", "a store through the literal's pointer beside K: no group has `write`: the permission row fails",
       [=](Kit& k)
       {
           lit_mix(k, true);
       });
    lcv("ro_lit_mix2",
        "K and two string literals (L = 2, `write / 3` each, K at `write / 2`): the sum at an aliased cell would exceed `write`, so program_start still holds (Silicon takes the blocks to be distinct)",
        [=](Kit& k)
        {
            lit_mix(k, false, 2);
        });
    lc("ro_lit_write2", "the same with a store through a literal's pointer: the permission row fails",
       [=](Kit& k)
       {
           lit_mix(k, true, 2);
       });
    // const int T[4] = {3, 1, 4, 1};   void c(int *p, int n) requires(owns_range(p, n)) ensures(owns_range(p, n)) {}   void h() { const int *p = T; c(p, 4); }
    // (a pointer local tied to T handed to a callee that owns what it is passed: the call's atom row `perm == write` fails; K5 refuses the visible shapes first)
    lc("ro_local_own",
       "a pointer local tied to K handed to an owning callee: no write permission to give, the call's marked `permission` row fails (never verifies a write)",
       [=](Kit& k)
       {
           Global* T {rog(k, "T", k.i32, 4, {"3", "1", "4", "1"})};
           Function* c {k.fn("c", k.vd, {{"p", IP(k)}, {"n", k.i32}})};
           k.req(c, k.b.range_atom(AtomKind::OwnsRange, fx(k, c, 0), fx(k, c, 1), 0, k.at()));
           k.ens(c, k.b.range_atom(AtomKind::OwnsRange, fx(k, c, 0), fx(k, c, 1), 0, k.at()));
           c->body = k.blk({});
           k.done(c);
           Function* h {k.fn("h", k.vd)};
           Var* p {k.local(h, "p", IP(k))};
           const Expr* call {k.call(c, {k.pn(p), N(k, "4")})};
           h->body = k.blkc({k.decl(p, gat(k, T, N(k, "0"))), k.es(call)});
           k.done(h);
           k.fail_only(
               "permission", call->loc, 8U,
               4U); // the quantified permission row of the callee's `owns_range` (insufficient permission: only a lent share is held)
       });
    // const int K[8] = {1, 2};   int main() { check(K[1] == 2 && K[5] == [0|1]); return 0; }
    const auto zero_rest = [=](Kit& k, bool wrong) -> void
    {
        Global* K {rog(k, "K", k.i32, 8, {"1", "2"})};
        Function* m {k.fn("main", k.i32)};
        const Stmt* c {k.chk(
            k.land(k.eq_c(rd(k, K, N(k, "1")), k.i32, "2"), k.eq_c(rd(k, K, N(k, "5")), k.i32, wrong ? "1" : "0")))};
        std::vector<const Stmt*> body {c};
        main_end(k, body);
        m->body = k.blkc(std::move(body));
        k.done(m);
        k.prog.set_entry(m);
        if (wrong)
        {
            k.fail("check", c->loc);
        }
    };
    lcv("ro_zero_rest", "`const int K[8] = {1, 2}`: the elements past the list are zero (0063 item 9)",
        [=](Kit& k)
        {
            zero_rest(k, false);
        });
    lc("ro_zero_rest_wrong", "`K[5] == 1` fails",
       [=](Kit& k)
       {
           zero_rest(k, true);
       });
    // const unsigned char U[3] = {200, 255}; const signed char C[2] = {-5, 127};   int main() { check(U[0] == 200 && U[1] == 255 && U[2] == 0 && C[0] == -5 && C[1] == 127); return 0; }
    const auto char_high = [=](Kit& k, bool wrong) -> void
    {
        Global* Uc {rog(k, "U", k.u8, 3, {"200", "255"})};
        Global* Cc {rog(k, "C", k.i8, 2, {"-5", "127"})};
        Function* m {k.fn("main", k.i32)};
        const Expr* e {
            k.land(k.land(k.eq_c(rd(k, Uc, N(k, "0")), k.u8, wrong ? "201" : "200"),
                          k.eq_c(rd(k, Uc, N(k, "1")), k.u8, "255")),
                   k.land(k.eq_c(rd(k, Uc, N(k, "2")), k.u8, "0"), k.land(k.eq_c(rd(k, Cc, N(k, "0")), k.i8, "-5"),
                                                                          k.eq_c(rd(k, Cc, N(k, "1")), k.i8, "127"))))};
        const Stmt* c {k.chk(e)};
        std::vector<const Stmt*> body {c};
        main_end(k, body);
        m->body = k.blkc(std::move(body));
        k.done(m);
        k.prog.set_entry(m);
        if (wrong)
        {
            k.fail("check", c->loc);
        }
    };
    lcv("ro_char_high",
        "a byte >= 128 of an `unsigned char` block and a negative `signed char` value (the signed reading of `schar`)",
        [=](Kit& k)
        {
            char_high(k, false);
        });
    lc("ro_char_high_wrong", "`U[0] == 201` fails",
       [=](Kit& k)
       {
           char_high(k, true);
       });
    // const int T[2] = {3, 4};   int get() ensures(result == [3|4]) { return T[0]; }   (no entry: program_start is emitted, the holder verifies)
    const auto no_main = [=](Kit& k, bool wrong) -> void
    {
        Global* T {rog(k, "T", k.i32, 2, {"3", "4"})};
        Function* f {k.fn("get", k.i32)};
        k.ens(f, k.eq_c(k.R(f), k.i32, wrong ? "4" : "3"));
        const Stmt* r {k.ret(rd(k, T, N(k, "0")))};
        f->body = k.blk({r});
        k.done(f);
        if (wrong)
        {
            k.fail("postcondition", r->loc);
        }
    };
    lc("ro_no_main",
       "a unit with a read-only block and no entry: `program_start` is emitted, the holder verifies from its own `requires`",
       [=](Kit& k)
       {
           no_main(k, false);
       });
    lc("ro_no_main_wrong", "the same claiming 4",
       [=](Kit& k)
       {
           no_main(k, true);
       });
    // size_t c2(const char *s) requires(string(s)) ensures(string(s)) { int x = K[0]; return 0; }   size_t h() { return c2(K); }   (the callee holds K and receives it: the 2.10 row)
    lc("ro_lend_conflict",
       "the callee holds K (it reads K[0]) and receives K for a string parameter: the held share cannot be both lent and held: the mapped row (`permission`) at the call",
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i8, 4, {"97", "98", "0"})};
           Function* c2 {k.fn("c2", k.u64, {{"s", CP(k)}})};
           k.req(c2, SA(k, c2, AtomKind::ReadsRange, 0, 0));
           k.ens(c2, SA(k, c2, AtomKind::ReadsRange, 0, 0));
           Var* x {k.local(c2, "x", k.i32)};
           c2->body = k.blkc({k.decl(x, k.cv(k.i32, rd(k, K, N(k, "0")))), k.ret(U(k, "0"))});
           k.done(c2);
           Function* h {k.fn("h", k.u64)};
           const Expr* root {ga(k, K)};
           const Expr* c {
               k.b.call(c2, {k.b.elem_addr(root, N(k, "0"), k.at())}, k.at(), {StrArg {0, StrRoot::Array, root}})};
           h->body = k.blkc({k.ret(c)});
           k.done(h);
           k.fail("permission", c->loc, 1U, "", "cannot lend and hold");
       });

    // ---- a string literal handed to a callee that holds the same literal: the held share cannot be both lent and held (record 0075 item 9; the mapped row of 2.10 for a literal) ----
    // size_t f(const char *s, size_t n) requires(string(s)) ensures(string(s)) decreases(n) { if (n == 0) return 0; return f("abc", n - 1); }   (the callee names "abc" itself)
    // the partner: `c(const char *s)` holds a DIFFERENT literal ("x"), the caller passes "abc": nothing is lent and held at once
    const auto lit_lend = [=](Kit& k, bool same) -> void
    {
        const auto lit = [=](Kit& kk, std::vector<int> bytes)
        {
            return kk.b.literal_addr(kk.prog.add_literal(std::move(bytes), kk.i8, kk.at()), kk.at());
        };
        if (same)
        {
            Function* f {k.fn("f", k.u64, {{"s", CP(k)}, {"n", k.u64}})};
            k.req(f, SA(k, f, AtomKind::ReadsRange, 0, 0));
            k.ens(f, SA(k, f, AtomKind::ReadsRange, 0, 0));
            k.dec(f, k.F(f, 1));
            const Expr* root {lit(k, {97, 98, 99})};
            const Expr* c {
                k.b.call(f, {root, k.sub(k.pv(f, 1), U(k, "1"))}, k.at(), {StrArg {0, StrRoot::LiteralConst, root}})};
            f->body = k.blkc({k.iff(k.eq(k.pv(f, 1), U(k, "0")), k.ret(U(k, "0"))), k.ret(c)});
            k.done(f);
            k.fail("permission", c->loc, 1U, "", "cannot lend and hold");
            return;
        }
        Function* c2 {k.fn("c", k.u64, {{"s", CP(k)}})};
        k.req(c2, SA(k, c2, AtomKind::ReadsRange, 0, 0));
        k.ens(c2, SA(k, c2, AtomKind::ReadsRange, 0, 0));
        Var* q {k.local(c2, "q", CP(k))};
        Var* x {k.local(c2, "x", k.i8)};
        c2->body = k.blkc({k.decl(q, lit(k, {120})), k.decl(x, k.deref(k.b.elem_addr(k.pn(q), N(k, "0"), k.at()))),
                           k.ret(U(k, "0"))});
        k.done(c2);
        Function* h {k.fn("h", k.u64)};
        const Expr* root {lit(k, {97, 98, 99})};
        h->body = k.blkc({k.ret(k.b.call(c2, {root}, k.at(), {StrArg {0, StrRoot::LiteralConst, root}}))});
        k.done(h);
    };
    lc("ro_lit_lend_distinct",
       "a callee that holds the literal \"x\" receives the literal \"abc\" for a string parameter: two blocks, nothing is lent and held at once: verifies",
       [=](Kit& k)
       {
           lit_lend(k, false);
       });
    lc("ro_lit_lend_conflict",
       "a recursive `f(s, n)` that names \"abc\" and calls `f(\"abc\", n - 1)`: the callee holds the literal it receives: the mapped row (`permission`) at the call, not Silicon's own precondition check",
       [=](Kit& k)
       {
           lit_lend(k, true);
       });

    // ---- Audit C2 issue 3 (record 0075 items 9 and 11): a callee that takes a range of K and keeps it, then a holder; and a holder that returns without its share ----
    // int peek(const int *p, int n) requires(reads_range(p, n) && n >= 1) [ensures(reads_range(p, n))] { return p[0]; }
    const auto peek_fn = [=](Kit& k, bool gives_back) -> Function*
    {
        Function* f {k.fn("peek", k.i32, {{"p", IP(k)}, {"n", k.i32}})};
        k.req(f, k.land(RR(k, f, 0, 1, 0), k.ge_c(k.F(f, 1), k.i32, "1")));
        if (gives_back)
        {
            k.ens(f, RR(k, f, 0, 1, 0));
        }
        f->body = k.blk({k.ret(k.deref(k.b.elem_addr(k.pn(f->param_var(0)), N(k, "0"), k.at())))});
        k.done(f);
        return f;
    };
    // const int K[4] = {1, 2, 3, 4};   int second() { return K[1]; }   int main() { peek(K, 4); second(); return 0; }
    // the call of the holder `second` after a callee that kept its range of K (`gives_back` false): the caller's group is short at the call
    const auto after_keep = [=](Kit& k, bool gives_back) -> void
    {
        Global* K {rog(k, "K", k.i32, 4, {"1", "2", "3", "4"})};
        Function* peek {peek_fn(k, gives_back)};
        Function* second {k.fn("second", k.i32)};
        second->body = k.blk({k.ret(rd(k, K, N(k, "1")))});
        k.done(second);
        Function* m {k.fn("main", k.i32)};
        Var* a {k.local(m, "a", k.i32)};
        const Expr* c {k.call(second, {})};
        Var* b {k.local(m, "b", k.i32)};
        m->body = k.blkc({k.decl(a, k.call(peek, {gat(k, K, N(k, "0")), N(k, "4")})), k.decl(b, c), k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
        if (!gives_back)
        {
            k.fail_only("permission", c->loc, 3U, 0U, "may have kept part of it");
        }
    };
    lc("ro_call_after_keep",
       "a callee that takes a range of K and does not give it back, then a call of a holder (`second` reads K[1]): the caller's group is short at the call: the mapped row (`permission`), not Silicon's own check of `second`'s precondition",
       [=](Kit& k)
       {
           after_keep(k, false);
       });
    lc("ro_call_after_keep_given", "the same with a callee that gives the range back: verifies",
       [=](Kit& k)
       {
           after_keep(k, true);
       });
    // int f() { return peek(K, 4); }   int main() { f(); return 0; }   (`f` holds K by its argument; `peek` keeps its range, so `f` returns short)
    const auto holder_returns = [=](Kit& k, bool gives_back) -> void
    {
        Global* K {rog(k, "K", k.i32, 4, {"1", "2", "3", "4"})};
        Function* peek {peek_fn(k, gives_back)};
        Function* f {k.fn("f", k.i32)};
        const Stmt* r {k.ret(k.call(peek, {gat(k, K, N(k, "0")), N(k, "4")}))};
        f->body = k.blk({r});
        k.done(f);
        Function* m {k.fn("main", k.i32)};
        Var* a {k.local(m, "a", k.i32)};
        m->body = k.blkc({k.decl(a, k.call(f, {})), k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
        if (!gives_back)
        {
            k.fail_only("permission", r->loc, 3U, 0U, "does not give back the share of the read-only array");
        }
    };
    lc("ro_holder_keeps",
       "a holder (it passes K to `peek`, which keeps its range) returns without its share of K: the mapped row (`permission`) at its return, not Silicon's own check of the `ensures`",
       [=](Kit& k)
       {
           holder_returns(k, false);
       });
    lc("ro_holder_keeps_given", "the same with a callee that gives the range back: verifies",
       [=](Kit& k)
       {
           holder_returns(k, true);
       });

    // ================= the rejections: K1 to K12 of `check_program` (design part-c2-vir.md section 1.2) =================
    const char* const k1 {"a read-only block that is not a one-dimensional array"};
    const char* const k2 {"outside a read, a call argument or a pointer local's value"};
    const char* const k3 {"a write to a read-only block"};
    const char* const k4 {"a permission atom on a read-only block"};
    const char* const k5 {"which owns what it is passed"};
    const char* const k6 {"names a read-only block"};
    const char* const k7 {"under `old`, in a quantifier"};
    // `void f() { <stmts> }` over a read-only `int K[4]`; `build` makes the statements
    const auto in_f = [=](Kit& k, const std::function<std::vector<const Stmt*>(Kit&, Function*, Global*)>& build)
    {
        Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
        Function* f {k.fn("f", k.vd)};
        f->body = k.blkc(build(k, f, K));
        k.done(f);
    };
    // ---- K1: what a read-only block is ----
    // record 0078 item 7 lifted the shapes of these five (they were refusals of their element kind); each pins that a value that is not known is refused in that shape
    rc("rorej_k1_bool", k1,
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("K", k.prog.array_of(k.bl, 2U), k.at(), nullptr)};
           GlobalLeaf l;
           l.kind = GlobalInit::Unknown;
           g->elems.push_back(l);
           g->read_only = true;
       });
    rc("rorej_k1_enum", k1,
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("K", k.prog.array_of(k.en("E", 32, true, "0", "2"), 2U), k.at(), nullptr)};
           GlobalLeaf l;
           l.kind = GlobalInit::Unknown;
           g->elems.push_back(l);
           g->read_only = true;
       });
    rc("rorej_k1_pointer_elem", k1,
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("K", k.prog.array_of(k.ptr(k.i32), 2U), k.at(), nullptr)};
           GlobalLeaf l;
           l.kind = GlobalInit::Unknown;
           g->elems.push_back(l);
           g->read_only = true;
       });
    rc("rorej_k1_struct_elem", k1,
       [=](Kit& k)
       {
           StructType* S {k.strukt("S", {{"x", k.i32}})};
           Global* g {k.prog.add_global("K", k.prog.array_of(k.st(S), 2U), k.at(), nullptr)};
           GlobalLeaf x;
           x.kind = GlobalInit::Unknown;
           GlobalLeaf l;
           l.leaves.push_back(x);
           g->elems.push_back(l);
           g->read_only = true;
       });
    rc("rorej_k1_row", k1,
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("K", k.prog.array_of(k.prog.array_of(k.i32, 2U), 2U), k.at(), nullptr)};
           GlobalLeaf c;
           c.kind = GlobalInit::Unknown;
           GlobalLeaf l;
           l.elems.push_back(c);
           g->elems.push_back(l);
           g->read_only = true;
       });
    rc("rorej_k1_unknown_value", k1,
       [=](Kit& k)
       {
           Global* g {rog(k, "K", k.i32, 2, {"1"})};
           g->elems[0].kind = GlobalInit::Unknown;
       });
    rc("rorej_k1_rest_unknown", k1,
       [=](Kit& k)
       {
           Global* g {rog(k, "K", k.i32, 2, {"1"})};
           g->rest = ArrayRest::Unknown;
       });
    rc("rorej_k1_addr_leaf", k1,
       [=](Kit& k)
       {
           Global* other {mug(k, "o", 2, {"1"})};
           Global* g {rog(k, "K", k.i32, 2, {"1"})};
           g->elems[0].kind = GlobalInit::Addr;
           g->elems[0].target = other;
       });
    rc("rorej_k1_owning", k1,
       [=](Kit& k)
       {
           Global* g {rog(k, "K", k.i32, 2, {"1"})};
           g->owning = true;
       });
    rc("rorej_k1_value_out_of_range", k1,
       [=](Kit& k)
       {
           rog(k, "K", k.i8, 2, {"300"});
       });
    rc("rorej_k1_zero_count", k1,
       [=](Kit& k)
       {
           rog(k, "K", k.i32, 0, {});
       });
    // ---- K2: where the address may stand ----
    rc("rorej_k2_return", k2,
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* f {k.fn("f", IP(k))};
           f->body = k.blk({k.ret(gat(k, K, N(k, "0")))});
           k.done(f);
       });
    rc("rorej_k2_store_value", k2,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function* f, Global* K) -> std::vector<const Stmt*>
                {
                    Var* q {kk.cell(f, "q", IP(kk))};
                    return {kk.decl(q, kk.nul(IP(kk))), kk.store(kk.addr(q), gat(kk, K, N(kk, "0")))};
                });
       });
    rc("rorej_k2_global_init", k2,
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Global* pg {k.prog.add_global("pg", IP(k), k.at(), nullptr)};
           pg->init = gat(k, K, N(k, "0"));
       });
    rc("rorej_k2_compare", k2,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function* f, Global* K) -> std::vector<const Stmt*>
                {
                    Var* p {kk.local(f, "p", IP(kk))};
                    return {kk.decl(p, kk.nul(IP(kk))), kk.chk(kk.eq(gat(kk, K, N(kk, "0")), kk.pn(p)))};
                });
       });
    rc("rorej_k2_cond_arm", k2,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function* f, Global* K) -> std::vector<const Stmt*>
                {
                    Var* p {kk.local(f, "p", IP(kk))};
                    return {kk.decl(p, kk.cond(kk.yes(), gat(kk, K, N(kk, "0")), kk.nul(IP(kk))))};
                });
       });
    rc("rorej_k2_elem_sub_form", k2,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function* f, Global* K) -> std::vector<const Stmt*>
                {
                    Var* p {kk.local(f, "p", IP(kk))};
                    return {kk.decl(p, gat(kk, K, N(kk, "1"), ElemForm::Sub))};
                });
       });
    rc("rorej_k2_bare_deref", k2,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function*, Global* K) -> std::vector<const Stmt*>
                {
                    return {kk.es(kk.deref(ga(kk, K)))};
                });
       });
    rc("rorej_k2_pointer_cell_local", k2,
       [=](Kit& k)
       {
           // `int *q = K` where `q` is a cell (its address is taken): the value stands in memory
           in_f(k,
                [=](Kit& kk, Function* f, Global* K) -> std::vector<const Stmt*>
                {
                    Var* q {kk.cell(f, "q", IP(kk))};
                    return {kk.decl(q, gat(kk, K, N(kk, "0")))};
                });
       });
    // ---- K3: no write ----
    rc("rorej_k3_store", k3,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function*, Global* K) -> std::vector<const Stmt*>
                {
                    return {kk.store(gat(kk, K, N(kk, "0")), N(kk, "1"))};
                });
       });
    rc("rorej_k3_compound", k3,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function*, Global* K) -> std::vector<const Stmt*>
                {
                    return {kk.cstore(gat(kk, K, N(kk, "0")), BinaryOp::Add, N(kk, "1"))};
                });
       });
    rc("rorej_k3_postinc", k3,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function*, Global* K) -> std::vector<const Stmt*>
                {
                    return {kk.idstore(gat(kk, K, N(kk, "0")), true)};
                });
       });
    rc("rorej_k3_store_expr", k3,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function*, Global* K) -> std::vector<const Stmt*>
                {
                    return {kk.es(kk.b.store_expr(gat(kk, K, N(kk, "0")), N(kk, "1"), kk.at()))};
                });
       });
    rc("rorej_k3_array_zero", k3,
       [=](Kit& k)
       {
           in_f(k,
                [=](Kit& kk, Function*, Global* K) -> std::vector<const Stmt*>
                {
                    return {kk.b.array_zero(ga(kk, K), kk.at())};
                });
       });
    rc("rorej_k3_array_copy", k3,
       [=](Kit& k)
       {
           Global* o {mug(k, "o", 4, {"1"})};
           in_f(k,
                [=](Kit& kk, Function*, Global* K) -> std::vector<const Stmt*>
                {
                    return {kk.b.array_copy(ga(kk, K), ga(kk, o), kk.at())};
                });
       });
    // ---- K4: no atom ----
    rc("rorej_k4_owns", k4,
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.b.global_atom(AtomKind::Owns, ga(k, K), 0, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("rorej_k4_reads", k4,
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.b.global_atom(AtomKind::Reads, ga(k, K), 0, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("rorej_k4_ownsrange", k4,
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, gat(k, K, N(k, "0")), N(k, "4"), 0, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("rorej_k4_implicit", k4,
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"}, f)};
           k.req(f, k.b.global_atom(AtomKind::Owns, ga(k, K), 0, k.at(), true));
           f->body = k.blk({});
           k.done(f);
       });
    // ---- K5: no owner at a call ----
    rc("rorej_k5_owns_param", k5,
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* c {k.fn("c", k.vd, {{"p", IP(k)}})};
           k.req(c, k.b.atom(AtomKind::Owns, k.F(c, 0), 0, k.at()));
           k.ens(c, k.b.atom(AtomKind::Owns, k.F(c, 0), 0, k.at()));
           c->body = k.blk({});
           k.done(c);
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.es(k.call(c, {gat(k, K, N(k, "0"))}))});
           k.done(f);
       });
    rc("rorej_k5_ownsrange_param", k5,
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* c {k.fn("c", k.vd, {{"p", IP(k)}, {"n", k.i32}})};
           k.req(c, RR(k, c, 0, 1, 0));
           k.ens(c, RR(k, c, 0, 1, 0));
           // an owning range: the same builder with `OwnsRange`
           c->requires_.clear();
           c->ensures_.clear();
           k.req(c, k.b.range_atom(AtomKind::OwnsRange, fx(k, c, 0), fx(k, c, 1), 0, k.at()));
           k.ens(c, k.b.range_atom(AtomKind::OwnsRange, fx(k, c, 0), fx(k, c, 1), 0, k.at()));
           c->body = k.blk({});
           k.done(c);
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.es(k.call(c, {gat(k, K, N(k, "0")), N(k, "4")}))});
           k.done(f);
       });
    rc("rorej_k5_owned_string", k5,
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i8, 4, {"97", "0"})};
           Function* c {k.fn("c", k.vd, {{"s", CP(k)}})};
           k.req(c, SA(k, c, AtomKind::OwnsRange, 0, 0));
           k.ens(c, SA(k, c, AtomKind::OwnsRange, 0, 0));
           c->body = k.blk({});
           k.done(c);
           Function* f {k.fn("f", k.vd)};
           const Expr* root {ga(k, K)};
           f->body = k.blk({k.es(
               k.b.call(c, {k.b.elem_addr(root, N(k, "0"), k.at())}, k.at(), {StrArg {0, StrRoot::Array, root}}))});
           k.done(f);
       });
    // ---- K6: a `pure` function, a predicate and a lemma hold no read-only block ----
    rc("rorej_k6_pure", k6,
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* f {k.fn("pf", k.i32)};
           f->pure = true;
           f->pure_body = rd(k, K, N(k, "0"));
           k.done(f);
       });
    rc("rorej_k6_predicate", k6,
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* p {k.fn("pr", Type::bool_type(), {{"p", IP(k)}})};
           p->predicate = true;
           k.req(p, k.gt(rd(k, K, N(k, "0")), N(k, "0")));
           k.done(p);
       });
    rc("rorej_k6_lemma", k6,
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* l {k.fn("lm", k.vd)};
           l->lemma = true;
           k.req(l, k.gt(rd(k, K, N(k, "0")), N(k, "0")));
           l->body = k.blk({});
           k.done(l);
       });
    rc("rorej_k6_lemma_calls_holder", "reaches a read-only block",
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* h {k.fn("h", k.vd)};
           h->body = k.blk({k.chk(k.gt(rd(k, K, N(k, "0")), N(k, "0")))});
           k.done(h);
           Function* l {k.fn("lm", k.vd)};
           l->lemma = true;
           l->body = k.blk({k.b.ghost_call(k.call(h, {}), k.at())});
           k.done(l);
       });
    // ---- K7: annotations that stay M8 ----
    rc("rorej_k7_old", k7,
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* f {k.fn("f", k.vd)};
           k.ens(f, k.gt(k.old(rd(k, K, N(k, "0"))), N(k, "0")));
           f->body = k.blk({});
           k.done(f);
       });
    rc("rorej_k7_quantifier", k7,
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* f {k.fn("f", k.vd)};
           const Expr* i {k.b.bound(0, k.i32.int_type, "i", k.at())};
           const Expr* body {k.lor(k.lnot(k.land(k.ge_c(i, k.i32, "0"), k.lt(i, N(k, "4")))),
                                   k.gt(k.deref(k.b.elem_addr(ga(k, K), i, k.at())), N(k, "0")))};
           k.req(f, k.b.forall(0, k.i32.int_type, body, {}, "forall(q)", "q", k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("rorej_k7_apply_arg", k7,
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* pf {k.fn("idf", k.i32, {{"x", k.i32}})};
           pf->pure = true;
           pf->pure_body = k.F(pf, 0);
           k.done(pf);
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.gt(k.b.apply(pf, {rd(k, K, N(k, "0"))}, "idf(K[0])", k.at()), N(k, "0")));
           f->body = k.blk({});
           k.done(f);
       });
    rc("rorej_k7_decreases", k7,
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* f {k.fn("f", k.vd)};
           k.dec(f, rd(k, K, N(k, "0")));
           f->body = k.blk({});
           k.done(f);
       });
    // ---- K8, K9: a contract that cannot hold the block ----
    rc("rorej_k8_bodyless", "has no body, names a read-only block",
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.gt(rd(k, K, N(k, "0")), N(k, "0")));
           k.trusted(f);
           k.done(f);
       });
    rc("rorej_k9_main_ensures", "the entry function, names a read-only block",
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* m {k.fn("main", k.i32)};
           k.ens(m, k.gt(rd(k, K, N(k, "0")), N(k, "0")));
           m->body = k.blk({k.ret(N(k, "0"))});
           k.done(m);
           k.prog.set_entry(m);
       });
    rc("rorej_k9_main_requires", "the entry function, names a read-only block",
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Function* m {k.fn("main", k.i32)};
           k.req(m, k.gt(rd(k, K, N(k, "0")), N(k, "0")));
           m->body = k.blk({k.ret(N(k, "0"))});
           k.done(m);
           k.prog.set_entry(m);
       });
    // ---- K10: a predicate loop in the entry function of a program with a read-only block (the entry holds every one) ----
    rc("rorej_k10_predicate_loop_in_entry", "in the entry function of a program with the global variable",
       [=](Kit& k)
       {
           main_loop_program(k, false);
           rog(k, "K", k.i32, 4, {"3", "1", "4", "1"});
       });
    // ---- K11: a read-only `static` local is named only by its function's body ----
    rc("rorej_k11_static_other_function", "used in 'g'",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"}, f)};
           f->body = k.blk({});
           k.done(f);
           Function* g {k.fn("g", k.vd)};
           g->body = k.blk({k.chk(k.gt(rd(k, K, N(k, "0")), N(k, "0")))});
           k.done(g);
       });
    rc("rorej_k11_static_in_contract", "its name is not in scope there",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"}, f)};
           k.req(f, k.gt(rd(k, K, N(k, "0")), N(k, "0")));
           f->body = k.blk({});
           k.done(f);
       });
    // ---- K12: no global is initialized with the address of a read-only block ----
    rc("rorej_k12_ptr_global_target", "is initialized with the address of the read-only block",
       [=](Kit& k)
       {
           Global* K {rog(k, "K", k.i32, 4, {"3", "1", "4", "1"})};
           Global* pg {k.prog.add_global("pg", k.ptr(K->type), k.at(), nullptr)};
           pg->init_kind = GlobalInit::Addr;
           pg->target = K;
       });
    // ---- the lowering's backstop: a read-only block whose values are not known reaches program_start ----
    ru("roraw_unknown_value", "a read-only global without known values reached program_start",
       [=](Kit& k)
       {
           Global* g {rog(k, "K", k.i32, 2, {"1"})};
           g->elems[0].kind = GlobalInit::Unknown;
           Function* m {k.fn("main", k.i32)};
           m->body = k.blk({k.ret(N(k, "0"))});
           k.done(m);
           k.prog.set_entry(m);
       });
}

} // namespace
