// (included by selftest.cpp) M4.5e2 session 5, Part H1 (record 0065 items 16 to 21, "Decided before the code (session 5)"): the COUNTED `owns_block` atom (`Expr::b` the count) and the rows of
// an array-allocated type.  No C program reaches a counted view until the encoder opens the size check (step D), so these cases are the evidence of steps A and B.  Two kinds:
//   `h1a_check_*` (rc): check_program refuses a counted atom outside the one place the rule allows (counted_block_rule, check.cpp), each with its own text (step A);
//   `h1_*` (lc): the rows of step B, each a verify case or a case that fails at one row of one category (S1 to S5, S8 of internal/pending/m4.5e2/s5/h1-design-il.md, section 2).
// The loop place of a pointer local of such a type (S7, item 19) and the two loop-row sites S6 and S8 that only a loop reaches are step C's: selftest_cases47.inc.

namespace {

void define_h1a_cases()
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
    auto block = [](Kit& k, const Expr* ptr)
    {
        return k.b.atom(AtomKind::OwnsBlock, ptr, -1, k.at());
    };
    auto notnull = [](Kit& k, const Var* p, Type t)
    {
        return k.ne(k.pn(p), k.nul(t));
    };
    auto owns_p = [](Kit& k, Function* f)
    {
        return k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at());
    };

    // ---- check_program: where a counted atom may stand (counted_block_rule, check.cpp) ----
    // `T *malloc_n(int n)` with the counted atom `owns_block(r, COUNT)` in its one `ensures`, built with ONE deviation from the accepted shape:
    //    0 none (accepted: the `rh` cases above)   1 a constant count `3`   2 a second parameter   3 a pointer parameter instead of the count   4 vlibc's allocator
    //    5 no `ref_to_uninit` on the result       6 a body                  7 a second `ensures` clause   8 `deallocates`
    const auto cview = [=](Kit& k, Type pointee, int dev)
    {
        const Type pt {k.ptr(pointee)};
        std::vector<Kit::P> params {{"n", dev == 3 ? PI(k) : k.i32}};
        if (dev == 2)
        {
            params.push_back({"m", k.i32});
        }
        Function* f {k.fn("malloc", pt, params)};
        if (dev == 4)
        {
            f->allocator = Allocator::Vlibc;
        }
        if (dev != 6)
        {
            k.trusted(f, "libc: malloc_n returns NULL or one new block of n objects, record 0065 item 16");
        }
        if (dev != 5)
        {
            f->result_init = InitMarker::RefToUninit;
        }
        if (dev == 8)
        {
            f->deallocates = true;
        }
        const Expr* count {dev == 1 ? N(k, "3") : k.b.text(k.F(f, 0), "n")};
        k.ens(f, k.lor(k.eq(k.R(f), k.nul(pt)), k.b.counted_block_atom(k.R(f), count, k.at())));
        if (dev == 7)
        {
            k.ens(f, k.yes());
        }
        if (dev == 6)
        {
            f->body = k.blkc({k.ret(k.nul(pt))});
        }
        k.done(f);
        return f;
    };
    rc("h1a_check_constant_count", "a counted `owns_block` atom has a count that is not the view's integer parameter",
       [=](Kit& k)
       {
           cview(k, k.i32, 1);
       });
    rc("h1a_check_two_parameters",
       "a counted `owns_block` atom is in a view that does not take exactly one integer parameter",
       [=](Kit& k)
       {
           cview(k, k.i32, 2);
       });
    rc("h1a_check_pointer_count_parameter",
       "a counted `owns_block` atom is in a view that does not take exactly one integer parameter",
       [=](Kit& k)
       {
           cview(k, k.i32, 3);
       });
    rc("h1a_check_vlibc", "a counted `owns_block` atom is in a view of vlibc's allocator",
       [=](Kit& k)
       {
           cview(k, k.i32, 4);
       });
    rc("h1a_check_result_not_uninit", "a counted `owns_block` atom is in a view whose result is not `ref_to_uninit`",
       [=](Kit& k)
       {
           cview(k, k.i32, 5);
       });
    rc("h1a_check_with_body", "a counted `owns_block` atom is in a function that is not a bodiless, trusted view",
       [=](Kit& k)
       {
           cview(k, k.i32, 6);
       });
    rc("h1a_check_second_clause",
       "a counted `owns_block` atom is not the one `ensures` clause and the one permission atom of its view",
       [=](Kit& k)
       {
           cview(k, k.i32, 7);
       });
    rc("h1a_check_deallocation_view", "a counted `owns_block` atom is in a function that is not an allocation view",
       [=](Kit& k)
       {
           cview(k, k.i32, 8);
       });
    // the element types: a character (M4.6), bool, an enumeration, a 128-bit integer, a structure (M8)
    // record 0075 item 16 (M4.6 Part H): a character is a counted element now; the case flips to an accepted program (the checker's own acceptance: a bodiless view lowers and verifies)
    lc("h1a_check_char_element",
       "a counted `owns_block` atom of a pointer to `unsigned char` is accepted (record 0075 item 16)",
       [=](Kit& k)
       {
           // the counted view in the shape the encoder builds (the lint's pinned text), not `cview`'s shortened reason text
           heap_alloc_counted_view(k, "malloc", k.u8);
       });
    lc("h1a_check_signed_char_element",
       "a counted `owns_block` atom of a pointer to `signed char` (`char`) is accepted (record 0075 item 16)",
       [=](Kit& k)
       {
           // the counted view in the shape the encoder builds (the lint's pinned text), not `cview`'s shortened reason text
           heap_alloc_counted_view(k, "malloc", k.i8);
       });
    rc("h1a_check_bool_element",
       "a counted `owns_block` atom is of a pointer to something other than `short`, `int`, `long`",
       [=](Kit& k)
       {
           cview(k, Type::bool_type(), 0);
       });
    rc("h1a_check_enum_element",
       "a counted `owns_block` atom is of a pointer to something other than `short`, `int`, `long`",
       [=](Kit& k)
       {
           cview(k, k.en("E", 32, true, "0", "3"), 0);
       });
    rc("h1a_check_int128_element",
       "a counted `owns_block` atom is of a pointer to something other than `short`, `int`, `long`",
       [=](Kit& k)
       {
           cview(k, k.i128, 0);
       });
    rc("h1a_check_struct_element",
       "a counted `owns_block` atom is of a pointer to something other than `short`, `int`, `long`",
       [=](Kit& k)
       {
           cview(k, k.st(k.strukt("S", {{"x", k.i32}})), 0);
       });
    // a counted atom of a parameter, in a `requires`, in a loop invariant, on a function with a body: outside the allocation view
    rc("h1a_check_on_a_requires", "a counted `owns_block` atom outside the `ensures` of an allocation view",
       [=](Kit& k)
       {
           Function* g {k.fn("g", k.vd, {{"q", PI(k)}, {"n", k.i32}})};
           k.trusted(g);
           k.req(g, k.lor(k.eq(k.b.text(k.F(g, 0), "q"), k.nul(PI(k))),
                          k.b.counted_block_atom(k.b.text(k.F(g, 0), "q"), k.b.text(k.F(g, 1), "n"), k.at())));
           k.done(g);
       });
    rc("h1a_check_on_a_parameter_in_an_ensures", "a counted `owns_block` atom names something other than the result",
       [=](Kit& k)
       {
           Function* g {k.fn("g", k.vd, {{"q", PI(k)}, {"n", k.i32}})};
           k.trusted(g);
           k.ens(g, k.lor(k.eq(k.b.text(k.F(g, 0), "q"), k.nul(PI(k))),
                          k.b.counted_block_atom(k.b.text(k.F(g, 0), "q"), k.b.text(k.F(g, 1), "n"), k.at())));
           k.done(g);
       });
    rc("h1a_check_in_a_loop_invariant", "a counted `owns_block` atom outside the `ensures` of an allocation view",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
           Var* p {k.local(f, "p", PI(k))};
           Var* i {k.local(f, "i", k.i32)};
           const Stmt* lp {k.whl(k.lt(k.v(i), N(k, "3")), {k.cl(k.b.counted_block_atom(k.pn(p), k.pv(f, 0), k.at()))},
                                 {k.cl(k.sub(N(k, "3"), k.v(i)))}, k.blkc({inc(k, i)}))};
           f->body = k.blkc({k.decl(p, k.nul(PI(k))), k.decl(i, N(k, "0")), lp});
           k.done(f);
       });

    // ======== step B: the counted view, the rows of `free`, the user rows (record 0065 items 16, 17, 18) ========
    // `void f(int n) requires(LO <= n)` over `int *malloc_n(int n)` (the counted view), `free` of an `int *` and, where a mode needs it, a callee; `p = malloc_n(n)` (`malloc_n(0)` in mode 7),
    // then `if (p != NULL) { ... }` with the mode's statements.  `where` is the node the failing row names.
    //    0 p[0] = 7; p[n - 1] = 9; check(p[n - 1] == 9); free(p);                     verifies: the counted view's text, the rows of the free, the quantified free contract
    //    1 p[n] = 0; free(p);                                                        out-of-bounds (the length is n, not 1: `len(block_of(p)) == n`)
    //    2 int x = p[1]; free(p);                                                     uninitialized (the counted view gives no flags: `Uninit`)
    //    3 free(p); p[1] = 0;                                                         permission (trap T1: free took every slot)
    //    4 free(p + 1);                                                              invalid-free at the offset row (trap T6)
    //    5 p[0] = 1;                                                                  leak
    //    6 free(p); free(p);                                                          invalid-free at the token row
    //    7 p = malloc_n(0); free(p);                                                  verifies: a block of length 0 with a token
    //    8 take(p); free(p);   with  take(int *q) requires(owns_range(q, 2)), trusted   invalid-free "without owning all of it" (the first marked range row)
    //    9 int s = (free(p), 0) + p[1]; with p[1] written first                       unsequenced (trap T2: the free is a range access)
    //   10 int s = (free(q), 0) + p[1]; free(p); with q another block of malloc_n(n)  verifies: nothing shared
    const auto arr = [=](Kit& k, int mode) -> SrcLoc
    {
        Function* m {heap_alloc_counted_view(k, "malloc", k.i32)};
        Function* fr {heap_free_array_view(k, k.i32)};
        Function* take {nullptr};
        if (mode == 8)
        {
            take = k.fn("take", k.vd, {{"q", PI(k)}});
            k.req(take, k.b.range_atom(AtomKind::OwnsRange, k.b.text(k.F(take, 0), "q"), N(k, "2"), 0, k.at()));
            k.trusted(take);
            k.done(take);
        }
        Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
        const bool two {mode == 2 || mode == 3 || mode == 8 || mode == 9 || mode == 10};
        k.req(f, k.le(N(k, two ? "2" : "1"), k.F(f, 0)));
        Var* p {k.local(f, "p", PI(k))};
        Var* q {k.local(f, "q", PI(k))};
        const Expr* count {mode == 7 ? N(k, "0") : k.pv(f, 0)};
        const auto free_p = [&]() -> const Expr*
        {
            return k.call(fr, {k.pn(p)});
        };
        const auto store_at = [&](const char* idx, const char* v) -> const Stmt*
        {
            return k.store(elem(k, p, N(k, idx)), N(k, v));
        };
        SrcLoc where;
        std::vector<const Stmt*> in;
        if (mode == 0)
        {
            const Expr* last {elem(k, p, k.sub(k.pv(f, 0), N(k, "1")))};
            in = {store_at("0", "7"), k.store(last, N(k, "9")),
                  k.chk(k.eq_c(k.deref(elem(k, p, k.sub(k.pv(f, 0), N(k, "1")))), k.i32, "9")), k.es(free_p())};
        }
        else if (mode == 1)
        {
            const Stmt* w {k.store(elem(k, p, k.pv(f, 0)), N(k, "0"))};
            where = w->loc;
            in = {w, k.es(free_p())};
        }
        else if (mode == 2)
        {
            Var* x {k.local(f, "x", k.i32)};
            const Expr* rd {k.deref(elem(k, p, N(k, "1")))};
            where = rd->loc;
            in = {k.decl(x, rd), k.es(free_p())};
        }
        else if (mode == 3)
        {
            const Stmt* w {store_at("1", "0")};
            where = w->loc;
            in = {k.es(free_p()), w};
        }
        else if (mode == 4)
        {
            const Expr* fc {k.call(fr, {k.b.elem_addr(k.pn(p), N(k, "1"), k.at(), ElemForm::Add)})};
            where = fc->loc;
            in = {k.es(fc)};
        }
        else if (mode == 5)
        {
            where = f->end_loc;
            in = {store_at("0", "1")};
        }
        else if (mode == 6)
        {
            const Expr* again {free_p()};
            where = again->loc;
            in = {k.es(free_p()), k.es(again)};
        }
        else if (mode == 7)
        {
            in = {k.es(free_p())};
        }
        else if (mode == 8)
        {
            // the range `owns_range(q, 2)` needs its two slots to have values: the block is written first
            const Expr* fc {free_p()};
            where = fc->loc;
            in = {store_at("0", "1"), store_at("1", "2"), k.es(k.call(take, {k.pn(p)})), k.es(fc)};
        }
        else
        {
            Var* s {k.local(f, "s", k.i32)};
            const Expr* freed {mode == 9 ? k.comma(free_p(), N(k, "0")) : k.comma(k.call(fr, {k.pn(q)}), N(k, "0"))};
            const Expr* other {k.deref(elem(k, p, N(k, "1")))};
            where = other->loc;
            in = {store_at("1", "5"), k.decl(s, k.add(freed, other))};
            if (mode == 10)
            {
                in.push_back(k.es(free_p()));
            }
        }
        std::vector<const Stmt*> body {k.decl(p, k.call(m, {count}))};
        if (mode == 10)
        {
            body.push_back(k.decl(q, k.call(m, {k.pv(f, 0)})));
            // every path frees what it holds: both blocks, `p` alone, `q` alone
            body.push_back(k.iff(notnull(k, p, PI(k)),
                                 k.blk({k.iff(notnull(k, q, PI(k)), k.blk(in), k.blk({k.es(free_p())}))}),
                                 k.iff(notnull(k, q, PI(k)), k.blk({k.es(k.call(fr, {k.pn(q)}))}))));
        }
        else
        {
            body.push_back(k.iff(notnull(k, p, PI(k)), k.blk(in)));
        }
        f->body = k.blkc(body);
        k.done(f);
        return mode == 5 ? f->end_loc : where;
    };
    lc("h1_counted_view_roundtrip",
       "p = malloc_n(n); if (p != NULL) { p[0] = 7; p[n - 1] = 9; check(p[n - 1] == 9); free(p); }: the counted view gives n slots, free takes them all, nothing leaks",
       [=](Kit& k)
       {
           arr(k, 0);
           // the counted view states the length and the cells over `[0, n)`, and not the one-object `len == 1`
           k.text_checks.push_back(
               [=](const std::string& t) -> std::string
               {
                   if (t.find("(len(block_of(res)) == p_n__0)") == std::string::npos ||
                       t.find("(k < p_n__0)) ==> acc(loc(block_of(res), k).v_int)") == std::string::npos)
                   {
                       return "expected `len(block_of(res)) == n` and the cells over [0, n) in the counted view";
                   }
                   return t.find("len(block_of(res)) == 1") == std::string::npos ? std::string {}
                                                                                 : "the counted view states `len == 1`";
               });
       });
    lc("h1_index_at_n", "p[n] = 0 over a block of n slots: out of bounds (len(block_of(p)) == n)",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", arr(k, 1));
       });
    lc("h1_read_before_write", "int x = p[1] before any write: the counted view's cells have no value (uninitialized)",
       [=](Kit& k)
       {
           k.fail("uninitialized", arr(k, 2));
       });
    lc("h1_free_then_write",
       "free(p); p[1] = 0: free took every slot of the block, not slot 0 only (permission, trap T1)",
       [=](Kit& k)
       {
           // the use of `p` after the free fails first, at the liveness row (every access goes through it): the block's slots are all gone with it, and the case cannot tell slot 0 from slot 1
           // by which row Silicon reports (the rows of free are pinned by `h1_free_partial_range` and the mutation checks)
           k.fail("lifetime", arr(k, 3));
       });
    lc("h1_free_interior", "free(p + 1): the offset row speaks first (invalid-free, trap T6)",
       [=](Kit& k)
       {
           k.fail("invalid-free", arr(k, 4), 1U, "", "may not be the start of an allocation");
       });
    lc("h1_leak", "p = malloc_n(n) and no free: the block is held at the end of the function (leak)",
       [=](Kit& k)
       {
           k.fail("leak", arr(k, 5));
       });
    lc("h1_double_free", "free(p); free(p): the second finds no token (invalid-free)",
       [=](Kit& k)
       {
           k.fail("invalid-free", arr(k, 6), 1U, "", "may already be freed");
       });
    lc("h1_zero_count", "p = malloc_n(0); free(p): a block of length 0 with a token is freed like any other",
       [=](Kit& k)
       {
           arr(k, 7);
       });
    lc("h1_free_partial_range",
       "take(p) with requires(owns_range(q, 2)) keeps two slots and half the block's liveness; free(p) then frees a block it does not own whole (invalid-free, the liveness row speaks first)",
       [=](Kit& k)
       {
           // A callee that keeps slots keeps a fraction of the liveness cell too (record 0060: `ensures live(q)` cannot be written beside a range atom of the same parameter, M4.8), so
           // `free`'s liveness row (`perm(lv) == write`, "while a pointer to it may still be in use elsewhere") fails before the marked range rows (`without owning all of it`) are reached.
           // Those rows, which are what trap T1 needs where the liveness is whole, are pinned by the position map (`require_map`) and the self-test's mutation check
           k.fail("invalid-free", arr(k, 8), 1U, "", "while a pointer to it may still be in use elsewhere");
           k.require_map("invalid-free", "without owning all of it");
       });
    lc("h1_unsequenced_free",
       "(free(p), 0) + p[1]: the free is a range access over every slot of p's block (unsequenced, trap T2)",
       [=](Kit& k)
       {
           // two rows at the read: the pointer's use (`p` is used where its object may end) and the cell's access; Silicon reports the first and ends the path.  The second exists only
           // because the free is a range access (trap T2): the map must hold it
           k.fail_only("unsequenced", arr(k, 9), 2U, 0U);
           k.require_map("unsequenced", "accesses `p[1]`, which the call to `free` may change");
           // the row's condition is the RANGE of the free (`offset_of(p) + len(block_of(p))`), not a cell: the one-cell registration would write `t != p`
           k.text_checks.push_back(
               [=](const std::string& t) -> std::string
               {
                   return t.find("(offset_of(v_p__1) + len(block_of(v_p__1)))") != std::string::npos
                              ? std::string {}
                              : "expected the unsequenced row of the free to range over len(block_of(p))";
               });
       });
    lc("h1_sequenced_free_twin", "(free(q), 0) + p[1] with q another block: nothing shared, nothing unsequenced",
       [=](Kit& k)
       {
           arr(k, 10);
       });

    // The user rows: an owner, a call of an uncounted `owns_block` callee, a return under an uncounted `ensures` (item 17, trap 8).  `mode`:
    //    0 owning int *v = malloc_n(n);                      permission, "receives the start of an array"        1 the twin: owning int *v = malloc1(); free(v); v = NULL;   verifies
    //    2 int *p = malloc_n(n); owning int *v = p + 1;     permission, "not the start of a block" (the offset conjunct, before the length)
    //    3 gp = malloc_n(n)  with owning int *gp (a global)  permission                                          4 s.q = malloc_n(n) (owning leaf of a local struct)    permission
    //    5 put(&s) with put's body p->q = malloc_n(n)        permission (an owning field through a pointer)       6 g(p) with g requiring owns_block(q), p = malloc_n(n)  permission, "passes"
    //    7 the twin of 6: p = malloc1()                       verifies                                              8 int *h(int n) { p = malloc_n(n); return p; } ensures(r == NULL || owns_block(r))   permission, "returns"
    //    9 the twin of 8: p = malloc1()                       verifies
    const auto users = [=](Kit& k, int mode) -> SrcLoc
    {
        Function* m {heap_alloc_counted_view(k, "malloc", k.i32)};
        Function* fr {heap_free_array_view(k, k.i32)};
        Function* one {nullptr};
        if (mode == 1 || mode == 7 || mode == 9)
        {
            one = heap_alloc_view(k, "malloc", k.i32, false);
        }
        StructType* S {nullptr};
        if (mode == 4 || mode == 5)
        {
            S = k.strukt("S", {{"q", PI(k)}, {"n", k.i32}});
            S->members[0U].owning = true;
        }
        Function* g {nullptr};
        if (mode == 6 || mode == 7)
        {
            g = k.fn("g", k.vd, {{"q", PI(k)}});
            k.trusted(g);
            k.req(g, k.lor(k.eq(k.b.text(k.F(g, 0), "q"), k.nul(PI(k))), block(k, k.b.text(k.F(g, 0), "q"))));
            k.done(g);
        }
        Function* h {nullptr};
        if (mode == 8 || mode == 9)
        {
            h = k.fn("h", PI(k), {{"n", k.i32}});
            k.req(h, k.le(N(k, mode == 9 ? "1" : "2"), k.F(h, 0)));
            k.ens(h, k.lor(k.eq(k.R(h), k.nul(PI(k))), block(k, k.R(h))));
            Var* p {k.local(h, "p", PI(k))};
            const Expr* made {mode == 8 ? k.call(m, {k.pv(h, 0)}) : k.call(one, {})};
            const Stmt* r {k.ret(k.pn(p))};
            // the one object of the twin has a value (`owns_block` is an initialized object)
            h->body = k.blkc({k.decl(p, made), k.iff(notnull(k, p, PI(k)), k.store(k.pn(p), N(k, "0"))), r});
            k.done(h);
            return r->loc;
        }
        Function* put {nullptr};
        const Stmt* put_store {nullptr};
        if (mode == 5)
        {
            put = k.fn("put", k.vd, {{"p", k.ptr(k.st(S))}, {"n", k.i32}});
            k.req(put, owns_p(k, put));
            k.ens(put, owns_p(k, put));
            k.req(put, k.le(N(k, "2"), k.F(put, 1)));
            put_store = k.lstore(k.pn(put->param_var(0)), 0, k.call(m, {k.pv(put, 1)}));
            put->body = k.blkc({put_store});
            k.done(put);
            return put_store->loc;
        }
        Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
        // a failing mode has `2 <= n`: the branch of the row where `len(block_of(p)) == 1` is then infeasible, and the one failing row is the only error (a failed row ends its path)
        const bool twin {mode == 1 || mode == 7 || mode == 9};
        k.req(f, k.le(N(k, twin ? "1" : "2"), k.F(f, 0)));
        std::vector<const Stmt*> body;
        SrcLoc where;
        if (mode == 0 || mode == 1)
        {
            Var* v {k.local(f, "v", PI(k))};
            v->owning = true;
            const Stmt* d {k.decl(v, mode == 0 ? k.call(m, {k.pv(f, 0)}) : k.call(one, {}))};
            where = d->loc;
            body.push_back(d);
            if (mode == 1)
            {
                body.push_back(
                    k.iff(notnull(k, v, PI(k)), k.blk({k.es(k.call(fr, {k.pn(v)})), k.asg(v, k.nul(PI(k)))})));
            }
        }
        else if (mode == 2)
        {
            Var* p {k.local(f, "p", PI(k))};
            Var* v {k.local(f, "v", PI(k))};
            v->owning = true;
            body.push_back(k.decl(p, k.call(m, {k.pv(f, 0)})));
            const Stmt* d {k.decl(v, k.b.elem_addr(k.pn(p), N(k, "1"), k.at(), ElemForm::Add))};
            where = d->loc;
            // (an interior pointer of a null `p` is another row's business: the case is `p != NULL`)
            // (blkc: the block that declares `v` has a closing brace, where the scope-end leak row is reported)
            body.push_back(k.iff(notnull(k, p, PI(k)), k.blkc({d})));
        }
        else if (mode == 3)
        {
            Global* gp {k.prog.add_global("gp", PI(k), k.at())};
            gp->init_kind = Global::Init::Null;
            gp->owning = true;
            // f holds the global's cell and finds it null (a store of an owning global drops the old block otherwise)
            k.req(f, k.b.atom(AtomKind::Owns, k.b.global_addr(gp, k.at()), 0, k.at()));
            k.req(f, k.eq(k.deref(k.b.global_addr(gp, k.at())), k.nul(PI(k))));
            const Stmt* st {k.store(k.b.global_addr(gp, k.at()), k.call(m, {k.pv(f, 0)}))};
            where = st->loc;
            body.push_back(st);
        }
        else if (mode == 4)
        {
            Var* s {k.scell(f, "s", S)};
            body.push_back(k.decl(s, nullptr));
            const Stmt* st {k.lstore(k.addr(s), 0, k.call(m, {k.pv(f, 0)}))};
            where = st->loc;
            body.push_back(st);
        }
        else
        {
            Var* p {k.local(f, "p", PI(k))};
            body.push_back(k.decl(p, mode == 6 ? k.call(m, {k.pv(f, 0)}) : k.call(one, {})));
            if (mode == 7)
            {
                // the one object has a value: `owns_block(q)` is an initialized object
                body.push_back(k.iff(notnull(k, p, PI(k)), k.store(k.pn(p), N(k, "0"))));
            }
            const Expr* c {k.call(g, {k.pn(p)})};
            where = c->loc;
            body.push_back(k.es(c));
        }
        f->body = k.blkc(body);
        k.done(f);
        return where;
    };
    lc("h1_owner_receives_array",
       "owning int *v = malloc_n(n): an owner holds one object, so the start of an array is reported (permission, trap T5)",
       [=](Kit& k)
       {
           k.fail("permission", users(k, 0), 1U, "", "receives the start of an array");
       });
    lc("h1_owner_one_object_twin",
       "owning int *v = malloc1(); free(v); v = NULL: a one-object block in an owner, in a unit that has a counted view of int",
       [=](Kit& k)
       {
           users(k, 1);
       });
    lc("h1_owner_interior", "owning int *v = p + 1 over an n-slot block: the offset conjunct reports it (permission)",
       [=](Kit& k)
       {
           k.fail("permission", users(k, 2), 1U, "", "not the start of a block");
       });
    lc("h1_owner_global_receives_array", "gp = malloc_n(n) with an owning global gp (permission, trap T5)",
       [=](Kit& k)
       {
           k.fail("permission", users(k, 3), 1U, "", "receives the start of an array");
       });
    lc("h1_owner_leaf_receives_array",
       "s.q = malloc_n(n) with an owning member q of a local structure (permission, trap T5)",
       [=](Kit& k)
       {
           k.fail("permission", users(k, 4), 1U, "", "receives the start of an array");
       });
    lc("h1_owner_field_via_pointer_receives_array",
       "p->q = malloc_n(n) in a function over an owning structure (permission, trap T5)",
       [=](Kit& k)
       {
           k.fail("permission", users(k, 5), 1U, "", "receives the start of an array");
       });
    lc("h1_uncounted_callee_array",
       "g(p) where g requires owns_block(q) (one object) and p = malloc_n(n): the call passes an array (permission, trap 8)",
       [=](Kit& k)
       {
           k.fail("permission", users(k, 6), 1U, "", "which may be an array of objects, where one object is owned");
       });
    lc("h1_uncounted_callee_one_object_twin",
       "g(p) where g requires owns_block(q) and p = malloc1(): one object, accepted",
       [=](Kit& k)
       {
           users(k, 7);
       });
    lc("h1_return_array_under_uncounted_ensures",
       "int *h(int n) ensures(r == NULL || owns_block(r)) { p = malloc_n(n); return p; }: the contract promises one object (permission, trap 8)",
       [=](Kit& k)
       {
           k.fail("permission", users(k, 8), 1U, "", "where its contract promises one object");
       });
    lc("h1_return_one_object_twin", "the same with p = malloc1(): accepted",
       [=](Kit& k)
       {
           users(k, 9);
       });

    // Item 17's "per type": one unit, two kinds of block of one type, and a block of another type
    lc("h1_one_object_beside_array",
       "one unit holds malloc_n(n) and malloc1() of int: the one-object block is freed by the length-generic free (uncounted stays one object)",
       [=](Kit& k)
       {
           Function* m {heap_alloc_counted_view(k, "malloc", k.i32)};
           Function* one {heap_alloc_view(k, "malloc", k.i32, false)};
           Function* fr {heap_free_array_view(k, k.i32)};
           Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
           k.req(f, k.le(N(k, "1"), k.F(f, 0)));
           Var* a {k.local(f, "a", PI(k))};
           Var* b {k.local(f, "b", PI(k))};
           f->body =
               k.blkc({k.decl(a, k.call(one, {})), k.decl(b, k.call(m, {k.pv(f, 0)})),
                       k.iff(notnull(k, a, PI(k)), k.blk({k.store(k.pn(a), N(k, "1")), k.es(k.call(fr, {k.pn(a)}))})),
                       k.iff(notnull(k, b, PI(k)),
                             k.blk({k.store(elem(k, b, N(k, "0")), N(k, "2")), k.es(k.call(fr, {k.pn(b)}))}))});
           k.done(f);
       });
    lc("h1_other_type_unchanged",
       "a counted view of int and a one-object malloc/free of long in one unit: the long free's text keeps `len == 1` and its two cells (form 1, per type)",
       [=](Kit& k)
       {
           Function* m {heap_alloc_counted_view(k, "malloc", k.i32)};
           Function* fi {heap_free_array_view(k, k.i32)};
           Function* ml {heap_alloc_view(k, "malloc", k.i64, false)};
           Function* fl {heap_free_view(k, k.i64)};
           Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
           k.req(f, k.le(N(k, "1"), k.F(f, 0)));
           Var* a {k.local(f, "a", PI(k))};
           Var* b {k.local(f, "b", k.ptr(k.i64))};
           f->body = k.blkc({k.decl(a, k.call(m, {k.pv(f, 0)})), k.decl(b, k.call(ml, {})),
                             k.iff(notnull(k, a, PI(k)), k.blk({k.es(k.call(fi, {k.pn(a)}))})),
                             k.iff(notnull(k, b, k.ptr(k.i64)), k.blk({k.es(k.call(fl, {k.pn(b)}))}))});
           k.done(f);
           // exactly one free view states `len == 1`, and it is long's (cells at `p`, no quantifier); int's is length-generic
           k.text_checks.push_back(
               [=](const std::string& t) -> std::string
               {
                   const std::string one {"len(block_of(p_ptr__0)) == 1"};
                   size_t n {0U};
                   size_t last {std::string::npos};
                   for (size_t at {t.find(one)}; at != std::string::npos; at = t.find(one, at + 1U))
                   {
                       ++n;
                       last = at;
                   }
                   if (n != 1U)
                   {
                       return "expected `len == 1` in exactly one free view (long's), found " + std::to_string(n);
                   }
                   const size_t ls {t.rfind('\n', last) + 1U};
                   const std::string line {t.substr(ls, t.find('\n', last) - ls)};
                   if (line.find("v_long") == std::string::npos || line.find("forall") != std::string::npos)
                   {
                       return "the free view with `len == 1` is not long's one-object view";
                   }
                   return t.find("acc(loc(block_of(p_ptr__0), k).v_int)") != std::string::npos
                              ? std::string {}
                              : "expected int's free view to quantify its cells";
               });
       });
    lc("h1_long_and_long_long",
       "a counted view of long and a one-object malloc/free of long long: one VIR integer type, so one key (record 0032): both are freed by the length-generic free",
       [=](Kit& k)
       {
           const Type ll {Type::integer(k.prog.int_type("long long", 64, true))};
           Function* m {heap_alloc_counted_view(k, "malloc", k.i64)};
           Function* fl {heap_free_array_view(k, ll)};
           Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
           k.req(f, k.le(N(k, "1"), k.F(f, 0)));
           Var* a {k.local(f, "a", k.ptr(k.i64))};
           f->body = k.blkc({k.decl(a, k.call(m, {k.pv(f, 0)})),
                             k.iff(k.ne(k.pn(a), k.nul(k.ptr(k.i64))), k.blk({k.es(k.call(fl, {k.pn(a)}))}))});
           k.done(f);
           // `long long` is the type `long` (one IntType, so one key): the free view of a `long long *` is length-generic as long's counted view makes it
           k.text_checks.push_back(
               [=](const std::string& t) -> std::string
               {
                   if (t.find("len(block_of(p_ptr__0)) == 1") != std::string::npos)
                   {
                       return "the free view of `long long` states `len == 1`";
                   }
                   return t.find("acc(loc(block_of(p_ptr__0), k).v_long)") != std::string::npos
                              ? std::string {}
                              : "expected the free view of `long long` to quantify its cells";
               });
       });
}

} // namespace
