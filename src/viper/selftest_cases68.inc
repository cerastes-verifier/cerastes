// (included by selftest.cpp) M4.6 session 5, Part C1 (record 0075 items 8 to 10, "Amended before C1's code"; the design is build/m4.6/s5/part-c-vir.md): string literals as read-only static storage.
// Cases `lit_*` (lowering: each verifies, its twin fails at the one row the record names) and `litrej_*` (the rules L1 to L5 of `check_program`); additions only.  A literal is one `Literal` per
// occurrence (`Program::add_literal`) and one `LiteralAddr` node per use; every function that names a literal or calls one that does holds it (the lowering's `literal_holders`), the entry from
// `program_start`; a group is the fixed share `write / (L + 1)` of each cell and the liveness cell with one value row per byte.
namespace {

void define_lit_cases()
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
    auto S = [](const char* s)
    {
        std::vector<int> v;
        for (; *s != 0; ++s)
        {
            v.push_back(static_cast<unsigned char>(*s));
        }
        return v;
    };
    // a new literal (one occurrence) and the node that names it
    auto mk = [](Kit& k, std::vector<int> bytes) -> const Literal*
    {
        return k.prog.add_literal(std::move(bytes), k.i8, k.at());
    };
    auto lit = [=](Kit& k, std::vector<int> bytes)
    {
        return k.b.literal_addr(mk(k, std::move(bytes)), k.at());
    };
    auto CP = [](Kit& k)
    {
        return k.ptr(k.i8);
    };
    // `base[idx]`, as a read
    auto rd = [](Kit& k, const Expr* base, const Expr* idx)
    {
        return k.deref(k.b.elem_addr(base, idx, k.at()));
    };

    // ---- the block, its facts, its group, program_start and the holders ----
    // int g() ensures(result == [98|99]) { char *p = "abc"; return p[1]; }   int f() ensures(...) { return g(); }   int main() { int r = f(); check(r == 98); return 0; }
    // `mode`: 0 the function; 1 the claim is 99 (the postcondition of g fails at its return)
    const auto chain = [=](Kit& k, int mode, const Stmt** at_out) -> void
    {
        Function* g {k.fn("g", k.i32)};
        k.ens(g, k.eq_c(k.R(g), k.i32, mode == 1 ? "99" : "98"));
        Var* p {k.local(g, "p", CP(k))};
        const Stmt* r {k.ret(k.cv(k.i32, rd(k, k.pn(p), N(k, "1"))))};
        g->body = k.blk({k.decl(p, lit(k, S("abc"))), r});
        k.done(g);
        Function* f {k.fn("f", k.i32)};
        k.ens(f, k.eq_c(k.R(f), k.i32, mode == 1 ? "99" : "98"));
        f->body = k.blk({k.ret(k.call(g, {}))});
        k.done(f);
        std::vector<const Stmt*> body;
        Function* m {k.fn("main", k.i32)};
        Var* x {k.local(m, "x", k.i32)};
        body.push_back(k.decl(x, k.call(f, {})));
        body.push_back(k.chk(k.eq_c(k.v(x), k.i32, mode == 1 ? "99" : "98")));
        body.push_back(k.ret(N(k, "0")));
        m->body = k.blkc(std::move(body));
        k.done(m);
        k.prog.set_entry(m);
        if (at_out != nullptr)
        {
            *at_out = r;
        }
    };
    lc("lit_chain",
       "items 8 to 10: main -> f -> g over one literal: f holds it only by its call of g; the byte row, the facts, the group and program_start give `p[1] == 98` through two contracts",
       [=](Kit& k)
       {
           chain(k, 0, nullptr);
       });
    lc("lit_chain_wrong", "the same claiming `result == 99`: the postcondition of `g` fails at its return",
       [=](Kit& k)
       {
           const Stmt* at {nullptr};
           chain(k, 1, &at);
           k.fail("postcondition", at->loc, 1U);
       });

    // `p = <literal>` as a pointer local, the declaration
    auto plocal = [=](Kit& k, Function* f, const char* name, const Expr* init)
    {
        Var* p {k.local(f, name, CP(k))};
        return std::make_pair(p, k.decl(p, init));
    };
    auto plus = [](Kit& k, const Expr* p, const char* n)
    {
        return k.b.elem_addr(p, k.num(k.i32, n), k.at(), ElemForm::Add);
    };

    // ---- a variable index, the bound row ----
    // int h(int i) requires(0 <= i && i < [3|4|5]) ensures(result [> 0 | >= 0]) { char *p = "abc"; return p[i]; }   int main() { int r = h(1); check(r > 0); return 0; }
    // `bound`: the exclusive limit of `i`; `ge`: the claim `result >= 0` instead of `> 0`
    const auto index_fn = [=](Kit& k, int bound, bool ge, const Stmt** at_out, const Expr** read_out = nullptr) -> void
    {
        Function* f {k.fn("h", k.i32, {{"i", k.i32}})};
        k.req(f, k.land(k.ge_c(k.F(f, 0), k.i32, "0"), k.lt(k.F(f, 0), N(k, std::to_string(bound).c_str()))));
        k.ens(f, ge ? k.ge_c(k.R(f), k.i32, "0") : k.bin(BinaryOp::Gt, k.R(f), N(k, "0")));
        auto [p, d] {plocal(k, f, "p", lit(k, S("abc")))};
        const Expr* rx {rd(k, k.pn(p), k.pv(f, 0))};
        const Stmt* r {k.ret(k.cv(k.i32, rx))};
        f->body = k.blkc({d, r});
        k.done(f);
        if (at_out != nullptr)
        {
            *at_out = r;
        }
        if (read_out != nullptr)
        {
            *read_out = rx;
        }
        Function* m {k.fn("main", k.i32)};
        Var* x {k.local(m, "x", k.i32)};
        m->body = k.blkc({k.decl(x, k.call(f, {N(k, "1")})), k.chk(k.ge_c(k.v(x), k.i32, "0")), k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
    };
    lc("lit_index",
       "a variable index `0 <= i < 3` into \"abc\": the bound row holds and every byte is positive: `result > 0` (the byte rows decide the cases of i)",
       [=](Kit& k)
       {
           index_fn(k, 3, false, nullptr);
       });
    lc("lit_index_loose",
       "`i < 4` reads the terminator: the bound row holds (the block has `size` cells) but `result > 0` fails at the return",
       [=](Kit& k)
       {
           const Stmt* at {nullptr};
           index_fn(k, 4, false, &at);
           k.fail("postcondition", at->loc);
       });
    lc("lit_index_past",
       "`i < 5` reads one past the terminator: the bound row of the element fails, and so does the cell's permission row (no group covers a cell past the literal's extent)",
       [=](Kit& k)
       {
           const Expr* at {nullptr};
           index_fn(k, 5, true, nullptr, &at);
           k.fail("out-of-bounds", at->loc);
           k.fail("permission", at->loc); // the cell's own permission row, which no group gives past the extent
       });

    // ---- a loop over a literal, and a loop that only calls a holder ----
    // int h() ensures(result == 3) { char *p = "abc"; int j = 0; while (p[j] != 0) inv(0 <= j && j <= 3) dec(3 - j) { j = j + 1; } return j; }
    const auto loop_read = [=](Kit& k, bool wrong, const Stmt** at_out) -> const Stmt*
    {
        Function* f {k.fn("h", k.i32)};
        k.ens(f, k.eq_c(k.R(f), k.i32, wrong ? "2" : "3"));
        auto [p, d] {plocal(k, f, "p", lit(k, S("abc")))};
        Var* j {k.local(f, "j", k.i32)};
        const Stmt* step {k.asg(j, k.add(k.v(j), N(k, "1")))};
        const Stmt* loop {k.whl(k.ne(rd(k, k.pn(p), k.v(j)), CH(k, "0")),
                                {k.cl(k.land(k.ge_c(k.v(j), k.i32, "0"), k.le_c(k.v(j), k.i32, "3")))},
                                {k.cl(k.sub(N(k, "3"), k.v(j)))}, k.blkc({step}))};
        const Stmt* r {k.ret(k.v(j))};
        f->body = k.blkc({d, k.decl(j, N(k, "0")), loop, r});
        k.done(f);
        if (at_out != nullptr)
        {
            *at_out = r;
        }
        return r;
    };
    lc("lit_loop_read", "`while (p[j] != 0)` over \"abc\": the loop carries the literal's group; `result == 3`",
       [=](Kit& k)
       {
           loop_read(k, false, nullptr);
       });
    lc("lit_loop_read_wrong", "the same claiming `result == 2`: the postcondition fails",
       [=](Kit& k)
       {
           k.fail("postcondition", loop_read(k, true, nullptr)->loc);
       });
    // int g() ensures(result == 98) { char *p = "abc"; return p[1]; }   int h() ensures(result == [196|197]) { int s = 0, j = 0; while (j < 2) inv(0 <= j && j <= 2 && s == 98 * j) dec(2 - j) { s = s + g(); j = j + 1; } return s; }
    const auto loop_call = [=](Kit& k, bool wrong) -> const Stmt*
    {
        Function* g {k.fn("g", k.i32)};
        k.ens(g, k.eq_c(k.R(g), k.i32, "98"));
        auto [p, d] {plocal(k, g, "p", lit(k, S("abc")))};
        g->body = k.blkc({d, k.ret(k.cv(k.i32, rd(k, k.pn(p), N(k, "1"))))});
        k.done(g);
        Function* f {k.fn("h", k.i32)};
        k.ens(f, k.eq_c(k.R(f), k.i32, wrong ? "197" : "196"));
        Var* s {k.local(f, "s", k.i32)};
        Var* j {k.local(f, "j", k.i32)};
        const Stmt* s1 {k.asg(s, k.add(k.v(s), k.call(g, {})))};
        const Stmt* s2 {k.asg(j, k.add(k.v(j), N(k, "1")))};
        const Expr* inv {k.land(k.land(k.ge_c(k.v(j), k.i32, "0"), k.le_c(k.v(j), k.i32, "2")),
                                k.eq(k.v(s), k.mul(N(k, "98"), k.v(j))))};
        const Stmt* loop {
            k.whl(k.lt(k.v(j), N(k, "2")), {k.cl(inv)}, {k.cl(k.sub(N(k, "2"), k.v(j)))}, k.blkc({s1, s2}))};
        const Stmt* r {k.ret(k.v(s))};
        f->body = k.blkc({k.decl(s, N(k, "0")), k.decl(j, N(k, "0")), loop, r});
        k.done(f);
        return r;
    };
    lc("lit_loop_call", "a loop that only calls a holder (`s = s + g()`) carries the groups: `result == 196`",
       [=](Kit& k)
       {
           (void)loop_call(k, false);
       });
    lc("lit_loop_call_wrong", "the same claiming 197: the postcondition fails",
       [=](Kit& k)
       {
           k.fail("postcondition", loop_call(k, true)->loc);
       });

    // ---- overlap and per-occurrence blocks: nothing about two literals' addresses beyond their contents ----
    // void h() { char *p = "abc"; char *q = "bc"; check(p[1] == 98 && q[0] == 98); [check(p + 1 == q) | check(p + 1 != q)]; }
    // `mode`: 0 reads only, 1 `p + 1 == q`, 2 `p + 1 != q`; `second`: the second literal's bytes ("bc" overlaps "abc", "abc" is equal to it)
    const auto two = [=](Kit& k, const char* second, int mode, bool second_is_equal, const Stmt** at_out) -> void
    {
        Function* f {k.fn("h", k.vd)};
        auto [p, d1] {plocal(k, f, "p", lit(k, S("abc")))};
        auto [q, d2] {plocal(k, f, "q", lit(k, S(second)))};
        std::vector<const Stmt*> body {d1, d2};
        const Expr* reads {
            k.land(k.eq_c(k.deref(k.b.elem_addr(k.pn(p), N(k, "1"), k.at())), k.i8, "98"),
                   k.eq_c(k.deref(k.b.elem_addr(k.pn(q), N(k, "0"), k.at())), k.i8, second_is_equal ? "97" : "98"))};
        body.push_back(k.chk(reads));
        if (mode == 1 || mode == 2)
        {
            const Expr* l {second_is_equal ? k.pn(p) : plus(k, k.pn(p), "1")};
            const Stmt* c {k.chk(mode == 1 ? k.eq(l, k.pn(q)) : k.ne(l, k.pn(q)))};
            body.push_back(c);
            if (at_out != nullptr)
            {
                *at_out = c;
            }
        }
        f->body = k.blkc(std::move(body));
        k.done(f);
        Function* m {k.fn("main", k.i32)};
        m->body = k.blkc({k.es(k.call(f, {})), k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
    };
    lc("lit_overlap",
       "\"abc\" beside \"bc\": both read (the cells they may share hold equal bytes), the shares under the overlap stay below `write`",
       [=](Kit& k)
       {
           two(k, "bc", 0, false, nullptr);
       });
    lc("lit_overlap_eq", "`p + 1 == q` for \"abc\" and \"bc\" is not provable",
       [=](Kit& k)
       {
           const Stmt* at {nullptr};
           two(k, "bc", 1, false, &at);
           k.fail("check", at->loc);
       });
    lc("lit_overlap_ne", "`p + 1 != q` for \"abc\" and \"bc\" is not provable either",
       [=](Kit& k)
       {
           const Stmt* at {nullptr};
           two(k, "bc", 2, false, &at);
           k.fail("check", at->loc);
       });
    lc("lit_same", "two occurrences of \"abc\": both read (two blocks, `L = 2`)",
       [=](Kit& k)
       {
           two(k, "abc", 0, true, nullptr);
       });
    lc("lit_same_eq", "two occurrences of \"abc\": `p == q` is not provable (C23 6.4.5p7: unspecified)",
       [=](Kit& k)
       {
           const Stmt* at {nullptr};
           two(k, "abc", 1, true, &at);
           k.fail("check", at->loc);
       });
    lc("lit_same_ne", "two occurrences of \"abc\": `p != q` is not provable either",
       [=](Kit& k)
       {
           const Stmt* at {nullptr};
           two(k, "abc", 2, true, &at);
           k.fail("check", at->loc);
       });

    // ---- a write through a pointer into a literal ----
    // void h() { char *p = "abc"; p[0] = 'x'; }  |  void h() { *"abc" = 'x'; }  (the store's address root is the literal)
    lc("lit_write",
       "`p[0] = 'x'` through a pointer local that holds a literal: no group has `write`: the store's permission row fails",
       [=](Kit& k)
       {
           Function* f {k.fn("h", k.vd)};
           auto [p, d] {plocal(k, f, "p", lit(k, S("abc")))};
           const Stmt* st {k.store(k.b.elem_addr(k.pn(p), N(k, "0"), k.at()), CH(k, "120"))};
           f->body = k.blkc({d, st});
           k.done(f);
           k.fail("permission", st->loc, 1U, "", "string literal");
       });
    lc("lit_write_direct",
       "`\"abc\"[0] = 'x'`: the address root is the literal itself: the text says so (record 0075 item 8)",
       [=](Kit& k)
       {
           Function* f {k.fn("h", k.vd)};
           const Stmt* st {k.store(k.b.elem_addr(lit(k, S("abc")), N(k, "0"), k.at()), CH(k, "120"))};
           f->body = k.blkc({st});
           k.done(f);
           k.fail("permission", st->loc, 1U, "", "writes to a string literal");
       });

    // ---- the value of a literal: bytes >= 128, a null test ----
    // void h() { char *p = "\xc8"; check(p[0] == -56); [check((int)p[0] == 200)]; }
    const auto high = [=](Kit& k, bool wrong, const Stmt** at_out) -> void
    {
        Function* f {k.fn("h", k.vd)};
        auto [p, d] {plocal(k, f, "p", lit(k, {200}))};
        const Expr* rdp {k.deref(k.b.elem_addr(k.pn(p), N(k, "0"), k.at()))};
        const Stmt* c {wrong ? k.chk(k.eq_c(k.cv(k.i32, rdp), k.i32, "200")) : k.chk(k.eq_c(rdp, k.i8, "-56"))};
        f->body = k.blkc({d, c});
        k.done(f);
        if (at_out != nullptr)
        {
            *at_out = c;
        }
    };
    lc("lit_high_byte", "the byte 200 of plain `char` reads as -56 (the signed cell: `b - 256`)",
       [=](Kit& k)
       {
           high(k, false, nullptr);
       });
    lc("lit_high_byte_unsigned_reading", "the same read as the unsigned 200: false in the model, the check fails",
       [=](Kit& k)
       {
           const Stmt* at {nullptr};
           high(k, true, &at);
           k.fail("check", at->loc);
       });
    // void h() { char *p = "abc"; check(p != NULL); [check(p == NULL)]; }
    const auto nulls = [=](Kit& k, bool eq, const Stmt** at_out) -> void
    {
        Function* f {k.fn("h", k.vd)};
        auto [p, d] {plocal(k, f, "p", lit(k, S("abc")))};
        const Stmt* c {k.chk(eq ? k.eq(k.pn(p), k.nul(CP(k))) : k.ne(k.pn(p), k.nul(CP(k))))};
        f->body = k.blkc({d, c});
        k.done(f);
        if (at_out != nullptr)
        {
            *at_out = c;
        }
    };
    lc("lit_null_ne", "a literal is never null: `p != NULL` verifies (the facts row and `loc_nonnull`)",
       [=](Kit& k)
       {
           nulls(k, false, nullptr);
       });
    lc("lit_null_eq", "`p == NULL` fails",
       [=](Kit& k)
       {
           const Stmt* at {nullptr};
           nulls(k, true, &at);
           k.fail("check", at->loc);
       });

    // ---- program_start: not vacuous ----
    lc("lit_start_vacuity",
       "`check(false)` first in main fails: program_start's rows are satisfiable (three literals, the overlap)",
       [=](Kit& k)
       {
           Function* m {k.fn("main", k.i32)};
           auto [a, da] {plocal(k, m, "a", lit(k, S("abc")))};
           auto [b, db] {plocal(k, m, "b", lit(k, S("bc")))};
           auto [c, dc] {plocal(k, m, "c", lit(k, S("c")))};
           (void)a;
           (void)b;
           (void)c;
           const Stmt* bad {k.chk(k.no())};
           m->body = k.blkc({da, db, dc, bad, k.ret(N(k, "0"))});
           k.done(m);
           k.prog.set_entry(m);
           k.fail("check", bad->loc);
       });

    // ---- a string argument: the callee `mylen(char *s) requires(string(s)) ensures(string(s) && result == strlen(s))` (Part B's) ----
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto SA = [=](Kit& k, Function* f, AtomKind kind, int p, int amount)
    {
        return k.b.string_atom(kind, fx(k, f, p), k.u64, amount, k.at());
    };
    auto SL = [=](Kit& k, Function* f, int p)
    {
        return k.b.str_len(fx(k, f, p), k.u64, k.at());
    };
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
    // size_t h() ensures(result == v) { return mylen(<arg>); }   int main() { size_t r = h(); check(r == v); return 0; }
    // `form`: 0 the literal, 1 `lit + c`, 2 `&lit[c]`; `claim`: what h promises (main checks the same)
    const auto strlen_const = [=](Kit& k, std::vector<int> bytes, int form, int c, const char* claim,
                                  const Stmt** at_out) -> void
    {
        Function* callee {mylen(k)};
        Function* f {k.fn("h", k.u64)};
        k.ens(f, k.eq(k.R(f), U(k, claim)));
        const Expr* root {lit(k, std::move(bytes))};
        const std::string cs {std::to_string(c)};
        const Expr* arg {form == 0   ? root
                         : form == 1 ? k.b.elem_addr(root, U(k, cs.c_str()), k.at(), ElemForm::Add)
                                     : k.b.elem_addr(root, U(k, cs.c_str()), k.at(), ElemForm::Subscript)};
        const Stmt* r {k.ret(k.b.call(callee, {arg}, k.at(), {StrArg {0, StrRoot::LiteralConst, root}}))};
        f->body = k.blkc({r});
        k.done(f);
        if (at_out != nullptr)
        {
            *at_out = r;
        }
        Function* m {k.fn("main", k.i32)};
        Var* x {k.local(m, "r", k.u64)};
        m->body = k.blkc({k.decl(x, k.call(f, {})), k.chk(k.eq(k.v(x), U(k, claim))), k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
    };
    lc("lit_strlen_const",
       "item 6 (i): `mylen(\"abc\")`: the ghost is the constant 3; `result == 3` through the callee's `ensures`",
       [=](Kit& k)
       {
           strlen_const(k, S("abc"), 0, 0, "3", nullptr);
       });
    lc("lit_strlen_const_add", "`mylen(\"abc\" + 1)`: the constant 2",
       [=](Kit& k)
       {
           strlen_const(k, S("abc"), 1, 1, "2", nullptr);
       });
    lc("lit_strlen_const_subscript", "`mylen(&\"abc\"[1])`: the constant 2 (the same value, the other spelling)",
       [=](Kit& k)
       {
           strlen_const(k, S("abc"), 2, 1, "2", nullptr);
       });
    lc("lit_strlen_const_terminator", "`mylen(\"abc\" + 3)`: the terminator's own index: the empty string, 0",
       [=](Kit& k)
       {
           strlen_const(k, S("abc"), 1, 3, "0", nullptr);
       });
    lc("lit_strlen_const_wrong", "`mylen(\"abc\")` claimed 4: the postcondition fails at the return",
       [=](Kit& k)
       {
           const Stmt* at {nullptr};
           strlen_const(k, S("abc"), 0, 0, "4", &at);
           k.fail("postcondition", at->loc);
       });
    lc("lit_strlen_embedded_zero", "\"ab\\0cd\": the length from 0 is 2 (the embedded zero ends it) and from 3 is 2",
       [=](Kit& k)
       {
           strlen_const(k, {97, 98, 0, 99, 100}, 0, 0, "2", nullptr);
       });
    lc("lit_strlen_embedded_zero_after", "\"ab\\0cd\" + 3: the length is 2 (`cd`)",
       [=](Kit& k)
       {
           strlen_const(k, {97, 98, 0, 99, 100}, 1, 3, "2", nullptr);
       });
    lc("lit_strlen_embedded_zero_wrong", "\"ab\\0cd\" claimed 5 (the whole): the postcondition fails",
       [=](Kit& k)
       {
           const Stmt* at {nullptr};
           strlen_const(k, {97, 98, 0, 99, 100}, 0, 0, "5", &at);
           k.fail("postcondition", at->loc);
       });
    // size_t h() ensures(result == v) { char *p = "abc"; [p = p + 1;] return mylen(p); }   (item 6 (iv): the pointer local tied to the literal)
    // `wrong_root`: the root says another literal, "x"
    const auto strlen_block = [=](Kit& k, bool step, bool wrong_root, const Expr** call_out) -> void
    {
        Function* callee {mylen(k)};
        Function* f {k.fn("h", k.u64)};
        k.ens(f, k.eq(k.R(f), U(k, step ? "2" : "3")));
        const Literal* l {mk(k, S("abc"))};
        auto [p, d] {plocal(k, f, "p", k.b.literal_addr(l, k.at()))};
        std::vector<const Stmt*> body {d};
        if (step)
        {
            body.push_back(k.asg(p, plus(k, k.pn(p), "1")));
        }
        const Literal* root_l {wrong_root ? mk(k, S("x")) : l};
        const Expr* c {
            k.b.call(callee, {k.pn(p)}, k.at(), {StrArg {0, StrRoot::LiteralBlock, k.b.literal_addr(root_l, k.at())}})};
        body.push_back(k.ret(c));
        f->body = k.blkc(std::move(body));
        k.done(f);
        if (call_out != nullptr)
        {
            *call_out = c;
        }
    };
    lc("lit_strlen_block",
       "item 6 (iv): `p = \"abc\"; mylen(p)`: the buffer is the literal's extent, `str_fz` finds the terminator: 3",
       [=](Kit& k)
       {
           strlen_block(k, false, false, nullptr);
       });
    lc("lit_strlen_block_step", "`p = \"abc\"; p = p + 1; mylen(p)`: 2",
       [=](Kit& k)
       {
           strlen_block(k, true, false, nullptr);
       });
    lc("lit_strlen_block_wrongroot",
       "the root names another literal (\"x\"): the wildcard read of `[offset_of(p), offset_of(LIT_2) + 2)` is not held: the marked `permission` row fails at the call",
       [=](Kit& k)
       {
           const Expr* c {nullptr};
           strlen_block(k, false, true, &c);
           k.fail_only("permission", c->loc, 10U,
                       0U); // the callee's own atom rows stand at the call too: the marked row is the first
       });

    // ---- a returned literal, a literal for a pointer parameter, recursion ----
    // char *r() { return "abc"; }   void h() { char *q = r(); }
    lc("lit_return",
       "`return \"abc\"`: a constant Ref whose holder knows nothing more; the function itself verifies (its holder's group and the result's well-formedness row), and a caller that uses the pointer in any way fails (below)",
       [=](Kit& k)
       {
           Function* r {k.fn("r", CP(k))};
           r->body = k.blkc({k.ret(lit(k, S("abc")))});
           k.done(r);
       });
    lc("lit_return_read",
       "reading through the returned pointer: the caller cannot show the object alive, non-null or in bounds: the rows fail (fail closed, M8)",
       [=](Kit& k)
       {
           Function* r {k.fn("r", CP(k))};
           r->body = k.blkc({k.ret(lit(k, S("abc")))});
           k.done(r);
           Function* h {k.fn("h", k.i32)};
           Var* q {k.local(h, "q", CP(k))};
           const Expr* rx {k.deref(k.b.elem_addr(k.pn(q), N(k, "0"), k.at()))};
           const Expr* c {k.call(r, {})};
           h->body = k.blkc({k.decl(q, c), k.ret(k.cv(k.i32, rx))});
           k.done(h);
           k.fail("lifetime", c->loc); // storing the returned pointer: nothing shows its object alive
           k.fail("null-dereference", rx->loc);
           k.fail("out-of-bounds", rx->loc);
           k.fail("permission", rx->loc);
       });
    // void use(char *s) {}   void h() { use("abc"); }   |   void own(char *s) requires(owns(*s)) ensures(owns(*s)) {}   void h() { char *q = "abc"; own(q); }
    lc("lit_param_no_atom",
       "a literal for a pointer parameter that holds no atom: a constant Ref, nothing more known: verifies",
       [=](Kit& k)
       {
           Function* u {k.fn("use", k.vd, {{"s", CP(k)}})};
           u->body = k.blkc({});
           k.done(u);
           Function* h {k.fn("h", k.vd)};
           h->body = k.blkc({k.es(k.call(u, {lit(k, S("abc"))}))});
           k.done(h);
       });
    lc("lit_param_owned_fail",
       "a pointer local tied to a literal passed for a parameter with `owns(*s)`: the caller owns nothing of it (the groups are shares of `write / (L + 1)`): the call's permission rows fail",
       [=](Kit& k)
       {
           Function* o {k.fn("own", k.vd, {{"s", CP(k)}})};
           k.req(o, k.b.atom(AtomKind::Owns, fx(k, o, 0), 0, k.at()));
           k.ens(o, k.b.atom(AtomKind::Owns, fx(k, o, 0), 0, k.at()));
           o->body = k.blkc({});
           k.done(o);
           Function* h {k.fn("h", k.vd)};
           auto [q, d] {plocal(k, h, "q", lit(k, S("abc")))};
           const Expr* c {k.call(o, {k.pn(q)})};
           h->body = k.blkc({d, k.es(c)});
           k.done(h);
           k.fail_only("permission", c->loc, 10U,
                       3U); // the write row of the value cell (the third of the callee's own rows)
       });
    // int f(int n) requires(0 <= n) decreases(n) ensures(result == 97) { char *p = "abc"; if (n == 0) { return p[0]; } return f(n - 1); }
    lc("lit_recursion", "a recursive holder: the call hands its own group over and gets it back: `result == 97`",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"n", k.i32}})};
           k.req(f, k.ge_c(k.F(f, 0), k.i32, "0"));
           k.ens(f, k.eq_c(k.R(f), k.i32, "97"));
           k.dec(f, k.F(f, 0));
           auto [p, d] {plocal(k, f, "p", lit(k, S("abc")))};
           const Stmt* base {
               k.iff(k.eq_c(k.pv(f, 0), k.i32, "0"), k.blkc({k.ret(k.cv(k.i32, rd(k, k.pn(p), N(k, "0"))))}))};
           f->body = k.blkc({d, base, k.ret(k.call(f, {k.sub(k.pv(f, 0), N(k, "1"))}))});
           k.done(f);
           Function* m {k.fn("main", k.i32)};
           Var* x {k.local(m, "x", k.i32)};
           m->body = k.blkc({k.decl(x, k.call(f, {N(k, "2")})), k.chk(k.eq_c(k.v(x), k.i32, "97")), k.ret(N(k, "0"))});
           k.done(m);
           k.prog.set_entry(m);
       });
    // int cnt = 0; int f() requires(owns(cnt)) ensures(owns(cnt) && result == 98) { cnt = 1; char *p = "abc"; return p[1]; }   int main() { int r = f(); check(r == 98 && cnt == 1); }
    lc("lit_global_mix",
       "a global with an `owns` atom and a literal together: `program_start` hands both, main reads both",
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("cnt", k.i32, k.at(), nullptr)};
           g->init = N(k, "0");
           g->value = "0";
           auto ga = [&]()
           {
               return k.b.global_addr(g, k.at());
           };
           Function* f {k.fn("f", k.i32)};
           k.req(f, k.b.global_atom(AtomKind::Owns, ga(), 0, k.at()));
           k.ens(f, k.land(k.land(k.b.global_atom(AtomKind::Owns, ga(), 0, k.at()), k.eq_c(k.R(f), k.i32, "98")),
                           k.eq_c(k.deref(ga()), k.i32, "1")));
           auto [p, d] {plocal(k, f, "p", lit(k, S("abc")))};
           f->body = k.blkc({k.store(ga(), N(k, "1")), d, k.ret(k.cv(k.i32, rd(k, k.pn(p), N(k, "1"))))});
           k.done(f);
           Function* m {k.fn("main", k.i32)};
           Var* x {k.local(m, "x", k.i32)};
           m->body = k.blkc({k.decl(x, k.call(f, {})),
                             k.chk(k.land(k.eq_c(k.v(x), k.i32, "98"), k.eq_c(k.deref(ga()), k.i32, "1"))),
                             k.ret(N(k, "0"))});
           k.done(m);
           k.prog.set_entry(m);
       });

    // ---- the rules of `check_program` (L1 to L5, part-c-vir.md section 3) ----
    const char* outside {"a string literal outside the code of an ordinary function"};
    rc("litrej_in_requires", outside,
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.ne(lit(k, S("a")), k.nul(CP(k))));
           f->body = k.blkc({});
           k.done(f);
       });
    rc("litrej_in_ensures", outside,
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           k.ens(f, k.ne(lit(k, S("a")), k.nul(CP(k))));
           f->body = k.blkc({});
           k.done(f);
       });
    rc("litrej_in_invariant", outside,
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Stmt* loop {k.whl(k.no(), {k.cl(k.ne(lit(k, S("a")), k.nul(CP(k))))}, {k.cl(N(k, "0"))}, k.blkc({}))};
           f->body = k.blkc({loop});
           k.done(f);
       });
    rc("litrej_in_check", outside,
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blkc({k.chk(k.ne(lit(k, S("a")), k.nul(CP(k))))});
           k.done(f);
       });
    rc("litrej_in_pure", outside,
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.bl)};
           f->pure = true;
           f->pure_body = k.ne(lit(k, S("a")), k.nul(CP(k)));
           k.done(f);
       });
    rc("litrej_lemma_calls_holder", "calls 'g', which names or reaches a string literal",
       [=](Kit& k)
       {
           Function* g {k.fn("g", k.vd)};
           g->body = k.blkc({k.es(k.ne(lit(k, S("a")), k.nul(CP(k))))});
           k.done(g);
           Function* lem {lemma_fn(k, "lem", {})};
           lem->body = k.blk({lemma_call_stmt(k, g, {})});
           k.done(lem);
       });
    rc("litrej_foreign_literal", "a string literal that is not in the program",
       [=](Kit& k)
       {
           Program other;
           const Literal* l {other.add_literal(S("a"), k.i8, k.at())};
           Function* f {k.fn("f", k.vd)};
           f->body = k.blkc({k.es(k.ne(k.b.literal_addr(l, k.at()), k.nul(CP(k))))});
           k.done(f);
       });
    rc("litrej_bad_ids", "ids are not 1, 2, 3",
       [=](Kit& k)
       {
           const Literal* l {mk(k, S("a"))};
           const_cast<Literal*>(l)->id = 5;
       });
    rc("litrej_byte_256", "outside 0 .. 255",
       [=](Kit& k)
       {
           mk(k, {256});
       });
    rc("litrej_byte_negative", "outside 0 .. 255",
       [=](Kit& k)
       {
           mk(k, {97, -1});
       });
    rc("litrej_unsigned_element", "8-bit signed `char`",
       [=](Kit& k)
       {
           k.prog.add_literal(S("a"), k.u8, k.at());
       });
    rc("litrej_wide_element", "8-bit signed `char`",
       [=](Kit& k)
       {
           k.prog.add_literal(S("a"), k.i32, k.at());
       });
    rc("litrej_type_mismatch", "has the wrong type",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Expr* node {lit(k, S("a"))};
           const_cast<Expr*>(node)->type = k.ptr(k.i32);
           f->body = k.blkc({k.es(node)});
           k.done(f);
       });
    // size_t h() { return mylen(<arg>); } with the StrArg `kind` and `root`
    const auto strarg_program = [=](Kit& k, StrRoot kind, std::vector<int> bytes,
                                    const std::function<const Expr*(Kit&, const Expr*)>& arg_of,
                                    const Expr* explicit_root = nullptr)
    {
        Function* callee {mylen(k)};
        Function* f {k.fn("h", k.u64)};
        const Expr* root {lit(k, std::move(bytes))};
        const Expr* arg {arg_of(k, root)};
        f->body = k.blkc({k.ret(
            k.b.call(callee, {arg}, k.at(), {StrArg {0, kind, explicit_root != nullptr ? explicit_root : root}}))});
        k.done(f);
    };
    rc("litrej_strarg_const_shape", "neither the literal nor `literal + c`",
       [=](Kit& k)
       {
           strarg_program(k, StrRoot::LiteralConst, S("abc"),
                          [=](Kit& kk, const Expr* root)
                          {
                              return kk.b.elem_addr(root, kk.add(U(kk, "1"), U(kk, "1")), kk.at(), ElemForm::Add);
                          });
       });
    rc("litrej_strarg_const_other_node", "neither the literal nor `literal + c`",
       [=](Kit& k)
       {
           // a second node of the same literal is not the root node
           Function* callee {mylen(k)};
           Function* f {k.fn("h", k.u64)};
           const Literal* l {mk(k, S("abc"))};
           const Expr* root {k.b.literal_addr(l, k.at())};
           const Expr* other {k.b.literal_addr(l, k.at())};
           f->body = k.blkc({k.ret(k.b.call(callee, {other}, k.at(), {StrArg {0, StrRoot::LiteralConst, root}}))});
           k.done(f);
       });
    rc("litrej_strarg_const_offset_past_terminator", "past the literal's terminator",
       [=](Kit& k)
       {
           strarg_program(k, StrRoot::LiteralConst, S("abc"),
                          [=](Kit& kk, const Expr* root)
                          {
                              return kk.b.elem_addr(root, U(kk, "4"), kk.at(), ElemForm::Add);
                          });
       });
    rc("litrej_strarg_const_sub_form", "neither the literal nor `literal + c`",
       [=](Kit& k)
       {
           strarg_program(k, StrRoot::LiteralConst, S("abc"),
                          [=](Kit& kk, const Expr* root)
                          {
                              return kk.b.elem_addr(root, U(kk, "1"), kk.at(), ElemForm::Sub);
                          });
       });
    rc("litrej_strarg_block_root_not_literal", "root is not a string literal",
       [=](Kit& k)
       {
           Function* callee {mylen(k)};
           Function* f {k.fn("h", k.u64)};
           auto [p, d] {plocal(k, f, "p", lit(k, S("abc")))};
           f->body =
               k.blkc({d, k.ret(k.b.call(callee, {k.pn(p)}, k.at(), {StrArg {0, StrRoot::LiteralBlock, k.pn(p)}}))});
           k.done(f);
       });
    rc("litrej_strarg_const_wrong_pointee", "does not point to `char`",
       [=](Kit& k)
       {
           Function* callee {k.fn("g", k.u64, {{"s", k.ptr(k.u8)}})};
           k.req(callee, k.b.string_atom(AtomKind::ReadsRange, k.b.text(k.F(callee, 0), "s"), k.u64, 0, k.at()));
           callee->body = k.blkc({k.ret(U(k, "0"))});
           k.done(callee);
           Function* f {k.fn("h", k.u64)};
           const Expr* root {lit(k, S("abc"))};
           const_cast<Expr*>(root)->type = k.ptr(k.u8);
           f->body = k.blkc({k.ret(k.b.call(callee, {root}, k.at(), {StrArg {0, StrRoot::LiteralConst, root}}))});
           k.done(f);
       });
    // the lowering's backstops: a program check_program refuses, lowered anyway, reports an internal error (never a verdict)
    ru("litraw_strarg_const_shape", "neither the literal nor a constant offset into it",
       [=](Kit& k)
       {
           strarg_program(k, StrRoot::LiteralConst, S("abc"),
                          [=](Kit& kk, const Expr* root)
                          {
                              return kk.b.elem_addr(root, kk.add(U(kk, "1"), U(kk, "1")), kk.at(), ElemForm::Add);
                          });
       });
    ru("litraw_strarg_const_past_terminator", "neither the literal nor a constant offset into it",
       [=](Kit& k)
       {
           strarg_program(k, StrRoot::LiteralConst, S("abc"),
                          [=](Kit& kk, const Expr* root)
                          {
                              return kk.b.elem_addr(root, U(kk, "9"), kk.at(), ElemForm::Add);
                          });
       });
    ru("litraw_strarg_block_root", "no string literal reached lowering",
       [=](Kit& k)
       {
           Function* callee {mylen(k)};
           Function* f {k.fn("h", k.u64)};
           auto [p, d] {plocal(k, f, "p", lit(k, S("abc")))};
           f->body =
               k.blkc({d, k.ret(k.b.call(callee, {k.pn(p)}, k.at(), {StrArg {0, StrRoot::LiteralBlock, k.pn(p)}}))});
           k.done(f);
       });

    // ---- more loops and positions ----
    // int h() ensures(result == 7) { char *p = "abc"; int j = 0; while (j < 5) inv(0 <= j && j <= 5) dec(5 - j) { if (j == 2) { return 7; } j = j + 1; } return 7; }
    // the loop touches no memory but leaves by a `return`: it still carries the groups (else the postcondition at the return inside it could not be met)
    lc("lit_loop_return",
       "a loop that touches no memory but returns from inside it, in a holder: the groups are carried (the postcondition holds at the inner return)",
       [=](Kit& k)
       {
           Function* f {k.fn("h", k.i32)};
           k.ens(f, k.eq_c(k.R(f), k.i32, "7"));
           auto [p, d] {plocal(k, f, "p", lit(k, S("abc")))};
           Var* j {k.local(f, "j", k.i32)};
           const Stmt* inner {k.iff(k.eq_c(k.v(j), k.i32, "2"), k.blkc({k.ret(N(k, "7"))}))};
           const Stmt* step {k.asg(j, k.add(k.v(j), N(k, "1")))};
           const Expr* inv {k.land(k.ge_c(k.v(j), k.i32, "0"), k.le_c(k.v(j), k.i32, "5"))};
           const Stmt* loop {
               k.whl(k.lt(k.v(j), N(k, "5")), {k.cl(inv)}, {k.cl(k.sub(N(k, "5"), k.v(j)))}, k.blkc({inner, step}))};
           f->body = k.blkc({d, k.decl(j, N(k, "0")), loop, k.ret(N(k, "7"))});
           k.done(f);
       });
    // int main() { int j = 0; while ("abc"[j] != 0) inv(0 <= j && j <= 3) dec(3 - j) { j = j + 1; } check(j == 3); return 0; }
    lc("lit_main_loop_cond",
       "the loop condition itself names the literal (`while (\"abc\"[j] != 0)`), in the entry: the entry carries every literal's group through the loop; `j == 3`",
       [=](Kit& k)
       {
           Function* m {k.fn("main", k.i32)};
           Var* j {k.local(m, "j", k.i32)};
           const Expr* inv {k.land(k.ge_c(k.v(j), k.i32, "0"), k.le_c(k.v(j), k.i32, "3"))};
           const Stmt* step {k.asg(j, k.add(k.v(j), N(k, "1")))};
           const Stmt* loop {k.whl(k.ne(rd(k, lit(k, S("abc")), k.v(j)), CH(k, "0")), {k.cl(inv)},
                                   {k.cl(k.sub(N(k, "3"), k.v(j)))}, k.blkc({step}))};
           m->body = k.blkc({k.decl(j, N(k, "0")), loop, k.chk(k.eq_c(k.v(j), k.i32, "3")), k.ret(N(k, "0"))});
           k.done(m);
           k.prog.set_entry(m);
       });
    // void h() { assert("abc" != NULL); }  (C's `assert`: code)
    lc("lit_assert", "a literal in C's `assert`: never null (a position the record allows; the facts row decides it)",
       [=](Kit& k)
       {
           Function* f {k.fn("h", k.vd)};
           f->body = k.blkc({k.asrt(k.ne(lit(k, S("abc")), k.nul(CP(k))))});
           k.done(f);
       });
    // a long literal with a variable index: 64 bytes of 'a' and an `i < 64` read: `result == 97`
    lc("lit_long_64", "a 64-byte literal read at a variable index: no size limit, the byte rows decide `result == 97`",
       [=](Kit& k)
       {
           Function* f {k.fn("h", k.i32, {{"i", k.i32}})};
           k.req(f, k.land(k.ge_c(k.F(f, 0), k.i32, "0"), k.lt(k.F(f, 0), N(k, "64"))));
           k.ens(f, k.eq_c(k.R(f), k.i32, "97"));
           auto [p, d] {plocal(k, f, "p", lit(k, std::vector<int>(64U, 97)))};
           f->body = k.blkc({d, k.ret(k.cv(k.i32, rd(k, k.pn(p), k.pv(f, 0))))});
           k.done(f);
       });

    // ---- Audit C1 (record 0075 item 10 (i)): the amount a call lends from a literal is capped by one group's share; the groups' return is a mapped row ----
    // size_t h() ensures(result == [6 | 7]) { return mylen("ab") + mylen("ab") + mylen("ab"); }   (three equal occurrences held together: their blocks may alias)
    const auto lend3 = [=](Kit& k, bool wrong, const Stmt** at_out) -> void
    {
        Function* callee {mylen(k)};
        Function* f {k.fn("h", k.u64)};
        k.ens(f, k.eq(k.R(f), U(k, wrong ? "7" : "6")));
        const Expr* sum {nullptr};
        for (int i {0}; i < 3; ++i)
        {
            const Expr* root {lit(k, S("ab"))};
            const Expr* c {k.b.call(callee, {root}, k.at(), {StrArg {0, StrRoot::LiteralConst, root}})};
            sum = sum != nullptr ? k.add(sum, c) : c;
        }
        const Stmt* r {k.ret(sum)};
        f->body = k.blkc({r});
        k.done(f);
        if (at_out != nullptr)
        {
            *at_out = r;
        }
    };
    lc("lit_lend_equal3",
       "three occurrences of \"ab\" held together, each lent to `mylen`: the amount is capped by one group's share, so it never exceeds the liveness chunk of the literal lent (blocks that may alias); `result == 6`",
       [=](Kit& k)
       {
           lend3(k, false, nullptr);
       });
    lc("lit_lend_equal3_wrong", "the same claiming 7: the postcondition fails at the return (not vacuous)",
       [=](Kit& k)
       {
           const Stmt* at {nullptr};
           lend3(k, true, &at);
           k.fail("postcondition", at->loc);
       });
    // void rd(char *p) requires(reads_range(p, 2)) ensures(reads_range(p, 2));   void h() { rd("ab"); rd("ab"); char *x = "ab"; rd(x); }
    lc("lit_lend_range_equal",
       "a read range lent from literals as written and through a pointer local, with equal literals held beside them: verifies",
       [=](Kit& k)
       {
           Function* g {k.fn("rd", k.vd, {{"p", CP(k)}})};
           k.req(g, k.b.range_atom(AtomKind::ReadsRange, fx(k, g, 0), U(k, "2"), 0, k.at()));
           k.ens(g, k.b.range_atom(AtomKind::ReadsRange, fx(k, g, 0), U(k, "2"), 0, k.at()));
           g->body = k.blkc({});
           k.done(g);
           Function* h {k.fn("h", k.vd)};
           auto [x, d] {plocal(k, h, "x", lit(k, S("ab")))};
           h->body = k.blkc(
               {k.es(k.call(g, {lit(k, S("ab"))})), k.es(k.call(g, {lit(k, S("ab"))})), d, k.es(k.call(g, {k.pn(x)}))});
           k.done(h);
       });
    // void two(char *a, char *b) requires(reads_range(a, 2) && reads_range(b, 2)) ensures(...);   void h() { char *p = "abc"; char *q = "abc"; two(p, p + 1); int c = q[0]; }
    lc("lit_lend_two_ranges",
       "two ranges lent from one literal in one call (cells they share are lent twice), with an equal literal held beside it: each amount is at most a third of the group's share: verifies",
       [=](Kit& k)
       {
           Function* g {k.fn("two", k.vd, {{"a", CP(k)}, {"b", CP(k)}})};
           auto atoms = [&](int i)
           {
               return k.b.range_atom(AtomKind::ReadsRange, fx(k, g, i), U(k, "2"), i, k.at());
           };
           k.req(g, k.land(atoms(0), atoms(1)));
           k.ens(g, k.land(atoms(0), atoms(1)));
           g->body = k.blkc({});
           k.done(g);
           Function* h {k.fn("h", k.i32)};
           auto [p, dp] {plocal(k, h, "p", lit(k, S("abc")))};
           auto [q, dq] {plocal(k, h, "q", lit(k, S("abc")))};
           h->body = k.blkc({dp, dq, k.es(k.call(g, {k.pn(p), plus(k, k.pn(p), "1")})),
                             k.ret(k.cv(k.i32, rd(k, k.pn(q), N(k, "0"))))});
           k.done(h);
       });
    // void eat(char *s) requires(string(s));   (keeps the string atom: nothing comes back)
    const auto eat = [=](Kit& k) -> Function*
    {
        Function* e {k.fn("eat", k.vd, {{"s", CP(k)}})};
        k.req(e, SA(k, e, AtomKind::ReadsRange, 0, 0));
        e->body = k.blkc({});
        k.done(e);
        return e;
    };
    // void h() { eat("abc"); }
    lc("lit_holder_keeps_fail",
       "a holder lends its literal to a callee that keeps the string atom: it cannot give its group back at its end: one mapped `permission` row at the end of the body (the share it holds is less than its group)",
       [=](Kit& k)
       {
           Function* e {eat(k)};
           Function* h {k.fn("h", k.vd)};
           const Expr* root {lit(k, S("abc"))};
           h->body = k.blkc({k.es(k.b.call(e, {root}, k.at(), {StrArg {0, StrRoot::LiteralConst, root}}))});
           k.done(h);
           k.fail_only(
               "permission", h->end_loc, 3U,
               0U); // the group has three permission rows; the first (the value cells) fails and a failed marked row ends its path
       });
    // void h() { eat("abc"); eat("abc"); }   int main() { h(); }   -- the entry holds all and gives nothing back: nothing to check at its end
    lc("lit_entry_keeps",
       "the entry lends two literals to a keeping callee: it holds them from `program_start` and has no group to give back: verifies",
       [=](Kit& k)
       {
           Function* e {eat(k)};
           Function* m {k.fn("main", k.i32)};
           const Expr* r1 {lit(k, S("abc"))};
           const Expr* r2 {lit(k, S("abc"))};
           m->body =
               k.blkc({k.es(k.b.call(e, {r1}, k.at(), {StrArg {0, StrRoot::LiteralConst, r1}})),
                       k.es(k.b.call(e, {r2}, k.at(), {StrArg {0, StrRoot::LiteralConst, r2}})), k.ret(N(k, "0"))});
           k.done(m);
           k.prog.set_entry(m);
       });

    // a predicate loop (a loop that folds and unfolds) in the entry function of a program with a string literal: the literal's group would be one more carrier beside the instance
    // (record 0070 item 11, record 0075 item 9: M8).  The must-verify partner, the same loop in a program with no literal, is `pl_loop_in_main_without_globals` (its output is unchanged).
    rc("litrej_predicate_loop_in_entry", "holds a string literal",
       [=](Kit& k)
       {
           main_loop_program(k, false);
           mk(k, S("abc"));
       });
}

} // namespace
