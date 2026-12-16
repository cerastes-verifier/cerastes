// (included by selftest.cpp) M4.6 session 2, Part B (record 0075 items 3 to 7): the string atoms.  Cases `str_*` (lowering: each verifies, its twin fails at the one row the record names) and `strrej_*`
// (the rules of `check_program`, S1 to S10 of build/m4.6/s2/part-b-vir.md); additions only.  `cerastes_string(s)` / `cerastes_owns_string(s)` on a pointer parameter are range atoms `(s, sl + 1)` with
// the ghost formal `sl_s` (`Builder::string_atom`), `cerastes_strlen(s)` the term `StrLen`, a call of a function with a string parameter carries one `StrArg` per such parameter (the shape of the argument:
// the caller's own string parameter, a named array), and the lowering derives the ghost length from the bound argument; nothing about it is assumed (every row of the callee's atom is exhaled with it).
namespace {

void define_str_cases()
{
    auto CP = [](Kit& k, bool uns)
    {
        return k.ptr(uns ? k.u8 : k.i8);
    };
    auto CH = [](Kit& k, bool uns)
    {
        return uns ? k.u8 : k.i8;
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    // `cerastes_string(p)` / `cerastes_owns_string(p)` on parameter `p` of `f`, the ghost amount `amount`
    auto SA = [=](Kit& k, Function* f, AtomKind kind, int p, int amount)
    {
        return k.b.string_atom(kind, fx(k, f, p), k.u64, amount, k.at());
    };
    // `cerastes_strlen(p)`
    auto SL = [=](Kit& k, Function* f, int p)
    {
        return k.b.str_len(fx(k, f, p), k.u64, k.at());
    };
    auto U = [](Kit& k, const char* v)
    {
        return k.num(k.u64, v);
    };
    auto Z = [](Kit& k, bool uns)
    {
        return k.num(uns ? k.u8 : k.i8, "0");
    };
    // `p[idx]` over the parameter's local copy (a read, an address)
    auto bat = [](Kit& k, Function* f, int p, const Expr* idx)
    {
        return k.b.elem_addr(k.pn(f->param_var(p)), idx, k.at());
    };
    auto brd = [=](Kit& k, Function* f, int p, const Expr* idx)
    {
        return k.deref(bat(k, f, p, idx));
    };
    auto bwr = [=](Kit& k, Function* f, int p, const Expr* idx, const Expr* v)
    {
        return k.store(bat(k, f, p, idx), v);
    };
    auto arr = [](Kit& k, Function* f, const char* name, Type element, unsigned long long count)
    {
        Var* x {f->new_local(name, k.prog.array_of(element, count), k.at())};
        f->mark_address_taken(x);
        return x;
    };
    auto aat = [](Kit& k, const Var* a, const Expr* i)
    {
        return k.b.elem_addr(k.addr(a), i, k.at());
    };
    auto awr = [=](Kit& k, const Var* a, const Expr* i, const Expr* v)
    {
        return k.store(aat(k, a, i), v);
    };

    // ---- item 3 and item 4: the read atom, `cerastes_strlen` in an invariant, a measure and an `ensures` ----
    // size_t mylen(char *s) requires(string(s)) ensures(string(s) && result == [strlen(s)|strlen(s) + 1])
    //   { size_t i = 0; while (s[i] != 0) inv i <= strlen(s) decreases strlen(s) - i { i = i + 1; } [check(false);] return i; }
    // `mode`: 0 the function, 1 the wrong result, 2 the vacuity twin
    const auto mylen = [=](Kit& k, bool uns, int mode, const Stmt** at_out) -> Function*
    {
        Function* f {k.fn(uns ? "mylen_u" : "mylen", k.u64, {{"s", CP(k, uns)}})};
        k.req(f, SA(k, f, AtomKind::ReadsRange, 0, 0));
        k.ens(f, k.land(SA(k, f, AtomKind::ReadsRange, 0, 0),
                        k.eq(k.R(f), mode == 1 ? k.add(SL(k, f, 0), U(k, "1")) : SL(k, f, 0))));
        Var* i {k.local(f, "i", k.u64)};
        const Stmt* step {k.asg(i, k.add(k.v(i), U(k, "1")))};
        const Stmt* loop {k.whl(k.ne(brd(k, f, 0, k.v(i)), Z(k, uns)), {k.cl(k.le(k.v(i), SL(k, f, 0)))},
                                {k.cl(k.sub(SL(k, f, 0), k.v(i)))}, k.blkc({step}))};
        const Stmt* c {mode == 2 ? k.chk(k.no()) : nullptr};
        const Stmt* r {k.ret(k.v(i))};
        std::vector<const Stmt*> body {k.decl(i, U(k, "0")), loop};
        if (c != nullptr)
        {
            body.push_back(c);
        }
        body.push_back(r);
        f->body = k.blk(std::move(body));
        k.done(f);
        if (at_out != nullptr)
        {
            *at_out = mode == 2 ? c : r;
        }
        return f;
    };
    lc("str_len_read",
       "item 3, 4, 5: the length loop over `cerastes_string(s)`: the invariant `i <= strlen(s)`, the measure `strlen(s) - i`, `result == strlen(s)`",
       [=](Kit& k)
       {
           mylen(k, false, 0, nullptr);
       });
    lc("str_len_read_uchar", "the same over `unsigned char`: the cell field is `v_uchar`",
       [=](Kit& k)
       {
           mylen(k, true, 0, nullptr);
       });
    lc("str_len_read_wrong", "the same claiming `result == strlen(s) + 1`: the postcondition fails at the return",
       [=](Kit& k)
       {
           const Stmt* at {nullptr};
           mylen(k, false, 1, &at);
           k.fail("postcondition", at->loc);
       });
    lc("str_len_read_vacuity",
       "the same with `check(false)` before the return: it fails (the path through the atom's rows is not empty)",
       [=](Kit& k)
       {
           const Stmt* at {nullptr};
           mylen(k, false, 2, &at);
           k.fail("check", at->loc);
       });

    // ---- item 3, item 5: the owned atom ----
    // void keep(char *s) requires(owns_string(s) && [0 < strlen(s)]) ensures(owns_string(s)) { [] | [s[0] = 0;] | [s[strlen(s)] = 1;] | [check(false);] }
    // `mode`: 0 nothing, 1 a zero stored below the terminator, 2 the terminator overwritten, 3 the vacuity twin
    const auto keep = [=](Kit& k, int mode) -> Function*
    {
        Function* f {k.fn("keep", k.vd, {{"s", CP(k, false)}, {"n", k.u64}})};
        const Expr* atom {SA(k, f, AtomKind::OwnsRange, 0, 0)};
        k.req(f, mode == 1   ? k.land(atom, k.lt(U(k, "0"), SL(k, f, 0)))
                 : mode == 2 ? k.land(atom, k.eq(fx(k, f, 1), SL(k, f, 0)))
                             : atom);
        k.ens(f, SA(k, f, AtomKind::OwnsRange, 0, 0));
        std::vector<const Stmt*> body;
        if (mode == 1)
        {
            body.push_back(bwr(k, f, 0, U(k, "0"), Z(k, false)));
        }
        else if (mode == 2)
        {
            body.push_back(bwr(k, f, 0, k.pv(f, 1), k.num(k.i8, "1")));
        }
        else if (mode == 3)
        {
            body.push_back(k.chk(k.no()));
        }
        f->body = k.blk(std::move(body));
        k.done(f);
        return f;
    };
    lc("str_owned_keep", "item 3: an owned string handed back unchanged: both value rows hold at the return",
       [=](Kit& k)
       {
           keep(k, 0);
       });
    lc("str_owned_zero_below",
       "item 3: a 0 stored below the terminator: `owns_string` promises not to: the postcondition row at the closing brace",
       [=](Kit& k)
       {
           const Function* f {keep(k, 1)};
           k.fail_only("postcondition", f->end_loc, 2U, 1U);
       });
    lc("str_owned_terminator_moved", "item 3: the terminator overwritten: the postcondition row at the closing brace",
       [=](Kit& k)
       {
           const Function* f {keep(k, 2)};
           k.fail_only("postcondition", f->end_loc, 2U, 0U);
       });
    lc("str_owned_vacuity", "the owned atom with `check(false)` first: it fails (the atom's rows are satisfiable)",
       [=](Kit& k)
       {
           const Function* f {keep(k, 3)};
           k.fail("check", f->body->stmts.front()->loc);
       });

    // ---- item 6 (ii): the caller's own string parameter ----
    // size_t outer(char *s) requires(string(s) [&& 1 <= strlen(s)]) ensures(string(s) [&& result == strlen(s) | strlen(s) - 1]) { return mylen([s|s + 1|s + 2]); }
    // `mode`: 0 `s`, 1 `s + 1`, 2 `s + 2` with only 1 <= strlen(s) (the string row fails at the call)
    const auto outer = [=](Kit& k, int mode, const Expr** call_out) -> Function*
    {
        Function* callee {mylen(k, false, 0, nullptr)};
        Function* f {k.fn("outer", k.u64, {{"s", CP(k, false)}})};
        const Expr* atom {SA(k, f, AtomKind::ReadsRange, 0, 0)};
        k.req(f, mode == 0 ? atom : k.land(atom, k.le(U(k, "1"), SL(k, f, 0))));
        k.ens(f, mode == 2 ? SA(k, f, AtomKind::ReadsRange, 0, 0)
                           : k.land(SA(k, f, AtomKind::ReadsRange, 0, 0),
                                    k.eq(k.R(f), mode == 0 ? SL(k, f, 0) : k.sub(SL(k, f, 0), U(k, "1")))));
        const Expr* arg {
            mode == 0 ? k.pn(f->param_var(0))
                      : k.b.elem_addr(k.pn(f->param_var(0)), U(k, mode == 1 ? "1" : "2"), k.at(), ElemForm::Add)};
        const Expr* c {k.b.call(callee, {arg}, k.at(), {StrArg {0, StrRoot::OwnParam, fx(k, f, 0)}})};
        f->body = k.blk({k.ret(c)});
        k.done(f);
        if (call_out != nullptr)
        {
            *call_out = c;
        }
        return f;
    };
    lc("str_call_own",
       "item 6 (ii): `mylen(s)` of the caller's own string parameter: the ghost is `sl_s`, `result == strlen(s)` comes back from the callee's `ensures`",
       [=](Kit& k)
       {
           outer(k, 0, nullptr);
       });
    lc("str_call_own_offset",
       "item 6 (ii): `mylen(s + 1)` under `1 <= strlen(s)`: the ghost is `(offset_of(s) + sl_s) - offset_of(t)`, `result == strlen(s) - 1`",
       [=](Kit& k)
       {
           outer(k, 1, nullptr);
       });
    lc("str_call_own_past_end",
       "item 6 (ii): `mylen(s + 2)` under `1 <= strlen(s)`: the argument may lie past the terminator: the row over the evaluated pointer fails at the call",
       [=](Kit& k)
       {
           const Expr* c {nullptr};
           outer(k, 2, &c);
           k.fail("out-of-bounds", c->loc);
       });

    // ---- item 6 (iii): a named array ----
    // size_t arrcall() { char buf[4]; buf[0] = 1; buf[1] = 2; buf[2] = 0; buf[3] = [0|7]; return mylen(buf); }  (with `ensures result == 2` in the first form)
    // `mode`: 0 the terminator is a ground zero, 1 the array holds no 0 (`str_fz`'s precondition fails at the application)
    const auto arrcall = [=](Kit& k, bool uns, int mode, const Expr** call_out) -> Function*
    {
        Function* callee {mylen(k, uns, 0, nullptr)};
        Function* f {k.fn(uns ? "arrcall_u" : "arrcall", k.u64)};
        if (mode == 0)
        {
            k.ens(f, k.eq(k.R(f), U(k, "2")));
        }
        Var* buf {arr(k, f, "buf", CH(k, uns), 4U)};
        const Type ch {CH(k, uns)};
        std::vector<const Stmt*> body {k.decl(buf, nullptr), awr(k, buf, U(k, "0"), k.num(ch, "1")),
                                       awr(k, buf, U(k, "1"), k.num(ch, "2")),
                                       awr(k, buf, U(k, "2"), k.num(ch, mode == 0 ? "0" : "3")),
                                       awr(k, buf, U(k, "3"), k.num(ch, mode == 0 ? "0" : "7"))};
        const Expr* c {k.b.call(callee, {aat(k, buf, U(k, "0"))}, k.at(), {StrArg {0, StrRoot::Array, k.addr(buf)}})};
        body.push_back(k.ret(c));
        f->body = k.blkc(std::move(body));
        k.done(f);
        if (call_out != nullptr)
        {
            *call_out = c;
        }
        return f;
    };
    lc("str_call_array",
       "item 6 (iii): `mylen(buf)` of a local array filled by stores: `str_fz_schar(block_of(t), offset_of(t), offset_of(buf) + 4)` finds the 0, `result == 2`",
       [=](Kit& k)
       {
           arrcall(k, false, 0, nullptr);
       });
    lc("str_call_array_uchar", "the same over `unsigned char`: `str_fz_uchar` stands in the program",
       [=](Kit& k)
       {
           arrcall(k, true, 0, nullptr);
       });
    lc("str_call_array_no_zero",
       "item 6 (iii): an array of non-zero elements: the buffer is not shown to hold a terminator (`application.precondition`)",
       [=](Kit& k)
       {
           const Expr* c {nullptr};
           arrcall(k, false, 1, &c);
           k.fail("out-of-bounds", c->loc);
       });

    // ---- item 6 (iii): the array handed away; a global array; a range parameter ----
    // void eat(char *p, size_t n) requires(owns_range(p, n)) {}   -- keeps nothing: the caller no longer holds the array
    // size_t away() { char buf[4]; buf[0] = 1; buf[1] = 2; buf[2] = 0; buf[3] = 0; eat(buf, 4); return mylen(buf); }
    lc("str_call_array_handed_away",
       "item 6 (iii): the array was handed to a callee that took it: the wildcard read of `str_fz`'s range is not held: the marked row before the application fails (`permission`)",
       [=](Kit& k)
       {
           Function* callee {mylen(k, false, 0, nullptr)};
           Function* eat {k.fn("eat", k.vd, {{"p", CP(k, false)}, {"n", k.u64}})};
           k.req(eat, k.b.range_atom(AtomKind::OwnsRange, fx(k, eat, 0), fx(k, eat, 1), 0, k.at()));
           eat->body = k.blk({});
           k.done(eat);
           Function* f {k.fn("away", k.u64)};
           Var* buf {arr(k, f, "buf", k.i8, 4U)};
           std::vector<const Stmt*> body {k.decl(buf, nullptr),
                                          awr(k, buf, U(k, "0"), k.num(k.i8, "1")),
                                          awr(k, buf, U(k, "1"), k.num(k.i8, "2")),
                                          awr(k, buf, U(k, "2"), Z(k, false)),
                                          awr(k, buf, U(k, "3"), Z(k, false)),
                                          k.es(k.call(eat, {aat(k, buf, U(k, "0")), U(k, "4")}))};
           const Expr* c {
               k.b.call(callee, {aat(k, buf, U(k, "0"))}, k.at(), {StrArg {0, StrRoot::Array, k.addr(buf)}})};
           body.push_back(k.ret(c));
           f->body = k.blkc(std::move(body));
           k.done(f);
           // the callee's own atom rows stand at the call too (nine of them, each failing for the same cause on a path the first has not ended in the model): the marked row is the first
           k.fail_only("permission", c->loc, 10U, 0U);
       });
    // char g[4]; size_t gcall() requires(owns(g)) ensures(owns(g) && result == 2) { g[0] = 1; g[1] = 2; g[2] = 0; g[3] = 0; return mylen(g); }
    lc("str_call_global_array",
       "item 6 (iii): a global array held by `owns(g)`: the end is the literal 4 (`str_fz_schar(block_of(t), offset_of(t), 4)`)",
       [=](Kit& k)
       {
           Function* callee {mylen(k, false, 0, nullptr)};
           Global* g {k.prog.add_global("g", k.prog.array_of(k.i8, 4U), k.at(), nullptr)};
           Function* f {k.fn("gcall", k.u64)};
           k.req(f, k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 0, k.at()));
           k.ens(f, k.land(k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 0, k.at()),
                           k.eq(k.R(f), U(k, "2"))));
           auto gat = [&](const char* i)
           {
               return k.b.elem_addr(k.b.global_addr(g, k.at()), U(k, i), k.at());
           };
           const Expr* c {
               k.b.call(callee, {gat("0")}, k.at(), {StrArg {0, StrRoot::Array, k.b.global_addr(g, k.at())}})};
           f->body = k.blk({k.store(gat("0"), k.num(k.i8, "1")), k.store(gat("1"), k.num(k.i8, "2")),
                            k.store(gat("2"), Z(k, false)), k.store(gat("3"), Z(k, false)), k.ret(c)});
           k.done(f);
       });
    // size_t rp(char *buf, size_t m) requires(reads_range(buf, m) && 1 <= m && buf[m - 1] == 0) ensures(reads_range(buf, m)) { return mylen(buf); }
    lc("str_call_range_param",
       "item 6 (iii): a range parameter of the caller's contract: the end is `offset_of(buf) + m`, the zero known through the `requires` read `buf[m - 1] == 0`",
       [=](Kit& k)
       {
           Function* callee {mylen(k, false, 0, nullptr)};
           Function* f {k.fn("rp", k.u64, {{"buf", CP(k, false)}, {"m", k.u64}})};
           const Expr* atom {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at())};
           const Expr* last {k.deref(k.b.elem_addr(fx(k, f, 0), k.sub(fx(k, f, 1), U(k, "1")), k.at()))};
           k.req(f, k.land(k.land(atom, k.le(U(k, "1"), fx(k, f, 1))), k.eq(last, Z(k, false))));
           k.ens(f, k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at()));
           const Expr* c {k.b.call(callee, {k.pn(f->param_var(0))}, k.at(), {StrArg {0, StrRoot::RangeParam, atom}})};
           f->body = k.blk({k.ret(c)});
           k.done(f);
       });

    // ---- the checks of `check_program` (rules S1 to S10 of part-b-vir.md) ----
    // `void f(<p>)` with a string atom of `kind` in its `requires`; `extra` builds the rest
    rc("strrej_not_char", "points to `char`, `signed char` or `unsigned char`",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"s", k.ptr(k.i32)}})};
           k.req(f, SA(k, f, AtomKind::ReadsRange, 0, 0));
           f->body = k.blk({});
           k.done(f);
       });
    rc("strrej_guarded", "under a guard",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"s", CP(k, false)}, {"n", k.i32}})};
           k.req(f, k.lor(k.eq(fx(k, f, 1), k.num(k.i32, "0")), SA(k, f, AtomKind::ReadsRange, 0, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("strrej_beside_range", "beside another permission atom",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"s", CP(k, false)}, {"n", k.u64}})};
           k.req(f, k.land(SA(k, f, AtomKind::ReadsRange, 0, 0),
                           k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 1, k.at())));
           f->body = k.blk({});
           k.done(f);
       });
    rc("strrej_assigned", "assigns",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"s", CP(k, false)}})};
           k.req(f, SA(k, f, AtomKind::ReadsRange, 0, 0));
           f->body = k.blk({k.asg(f->param_var(0), k.pn(f->param_var(0)))});
           k.done(f);
       });
    rc("strrej_ensures_other_kind", "of another kind",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"s", CP(k, false)}})};
           k.req(f, SA(k, f, AtomKind::OwnsRange, 0, 0));
           k.ens(f, SA(k, f, AtomKind::ReadsRange, 0, 0));
           f->body = k.blk({});
           k.done(f);
       });
    rc("strrej_strlen_before_atom", "before the string atom",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"s", CP(k, false)}})};
           k.req(f, k.land(k.lt(SL(k, f, 0), U(k, "9")), SA(k, f, AtomKind::ReadsRange, 0, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("strrej_strlen_no_atom", "holds no string atom",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"s", CP(k, false)}})};
           k.ens(f, k.lt(SL(k, f, 0), U(k, "9")));
           f->body = k.blk({});
           k.done(f);
       });
    rc("strrej_strlen_in_code", "in code, a loop condition",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.u64, {{"s", CP(k, false)}})};
           k.req(f, SA(k, f, AtomKind::ReadsRange, 0, 0));
           f->body = k.blk({k.ret(SL(k, f, 0))});
           k.done(f);
       });
    rc("strrej_strlen_count_form", "other than alone or with a constant or a parameter",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"s", CP(k, false)}, {"p", k.ptr(k.i32)}})};
           k.req(f, SA(k, f, AtomKind::ReadsRange, 0, 0));
           k.req(f, k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 1), k.mul(U(k, "2"), SL(k, f, 0)), 1, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("strrej_call_missing_arg", "not one per string parameter",
       [=](Kit& k)
       {
           Function* callee {mylen(k, false, 0, nullptr)};
           Function* f {k.fn("g", k.u64, {{"s", CP(k, false)}})};
           k.req(f, SA(k, f, AtomKind::ReadsRange, 0, 0));
           f->body = k.blk({k.ret(k.call(callee, {k.pn(f->param_var(0))}))});
           k.done(f);
       });
    rc("strrej_call_bad_root", "whose root is not a string parameter",
       [=](Kit& k)
       {
           Function* callee {mylen(k, false, 0, nullptr)};
           Function* f {k.fn("g", k.u64, {{"s", CP(k, false)}, {"t", CP(k, false)}})};
           k.req(f, SA(k, f, AtomKind::ReadsRange, 0, 0));
           const Expr* c {
               k.b.call(callee, {k.pn(f->param_var(1))}, k.at(), {StrArg {0, StrRoot::OwnParam, fx(k, f, 1)}})};
           f->body = k.blk({k.ret(c)});
           k.done(f);
       });
}

} // namespace
