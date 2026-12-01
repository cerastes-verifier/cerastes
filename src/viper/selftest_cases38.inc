// (included by selftest.cpp) M4.5e1e2 continuation, the fourth session: three dimensions (record 0064 item 13, "Three dimensions"; items 2 to 6).  Slice 1 of the lowering: the automatic local
// array of matrices of scalars (`int c[2][3][4]`) in code.  The names of the cases start with `e1e2f_`.
namespace {

// T[4]
Type e1e2f_row(Kit& k, const Type& cell)
{
    return k.prog.array_of(cell, 4U);
}
// T[3][4]
Type e1e2f_matrix(Kit& k, const Type& cell)
{
    return k.prog.array_of(e1e2f_row(k, cell), 3U);
}
// T[2][3][4]
Type e1e2f_cube(Kit& k, const Type& cell)
{
    return k.prog.array_of(e1e2f_matrix(k, cell), 2U);
}

// ---- the automatic local array of matrices in code (slice 1b) ----
void define_three_dim_local_cube_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    // int c[2][3][4];  (zero: its initializer leaves cells out, C's zero fill)
    auto cube = [](Kit& k, Function* f, bool zero)
    {
        Var* c {f->new_local("c", e1e2f_cube(k, k.i32), k.at())};
        f->mark_address_taken(c);
        c->zero_filled = zero;
        return c;
    };
    auto mat = [](Kit& k, Var* c, const Expr* i)
    {
        return k.b.elem_addr(k.addr(c), i, k.at());
    };
    auto row = [=](Kit& k, Var* c, const Expr* i, const Expr* j)
    {
        return k.b.elem_addr(mat(k, c, i), j, k.at());
    };
    // the address of c[i][j][l]; as a place and as a read
    auto place = [=](Kit& k, Var* c, const Expr* i, const Expr* j, const Expr* l)
    {
        return k.b.elem_addr(row(k, c, i, j), l, k.at());
    };
    auto read = [=](Kit& k, Var* c, const Expr* i, const Expr* j, const Expr* l)
    {
        return k.deref(place(k, c, i, j, l));
    };

    // int f(int i, int j, int l) requires(0 <= i <= hi_i && 0 <= j <= hi_j && 0 <= l <= hi_l) ensures(r == 7) { int c[2][3][4]; c[i][j][l] = 3; return c[i][j][l] + 4; }
    const auto rw = [=](Kit& k, const char* hi_i, const char* hi_j, const char* hi_l) -> const Stmt*
    {
        Function* f {k.fn("f", k.i32, {{"i", k.i32}, {"j", k.i32}, {"l", k.i32}})};
        k.req(f, k.land(k.land(k.range(k.F(f, 0), k.i32, "0", hi_i), k.range(k.F(f, 1), k.i32, "0", hi_j)),
                        k.range(k.F(f, 2), k.i32, "0", hi_l)));
        Var* c {cube(k, f, false)};
        const Stmt* w {k.store(place(k, c, k.pv(f, 0), k.pv(f, 1), k.pv(f, 2)), N(k, "3"))};
        f->body =
            k.blkc({k.decl(c, nullptr), w, k.ret(k.add(read(k, c, k.pv(f, 0), k.pv(f, 1), k.pv(f, 2)), N(k, "4")))});
        k.ens(f, k.eq(k.R(f), N(k, "7")));
        k.done(f);
        return w;
    };
    // the text of the trusted methods of an array of matrices `int c[n][3][4]`: the allocation (the nested length facts, one quantifier per field over three bound variables: nine quantifiers over
    // the cell with the fill's, three without) and, when the fill is used, `zero_arr_mat_int_3_4`
    const auto trusted_text = [](bool with_zero)
    {
        return [=](const std::string& vpr) -> std::string
        {
            const std::string cell {"{ loc(member(loc(member(loc(block_of(r), k), 0), j), 0), l) }"};
            size_t cells {0U};
            for (size_t at {vpr.find(cell)}; at != std::string::npos; at = vpr.find(cell, at + 1U))
            {
                ++cells;
            }
            // the allocation: acc v, acc d, !d; the fill: requires acc v, acc d; ensures acc v, acc d, == 0, d
            if (cells != (with_zero ? 9U : 3U))
            {
                return "expected " + std::string(with_zero ? "nine" : "three") +
                       " quantifiers over the cell of the matrix element in the trusted methods, found " +
                       std::to_string(cells);
            }
            std::vector<const char*> wanted {
                "method alloc_arr_mat_int_3_4(n: Int) returns (r: Ref)",
                "forall k1: Int :: { loc(member(loc(block_of(r), k), 0), k1) } ((0 <= k1) && (k1 < 3)) ==> (len(member(loc(member(loc(block_of(r), k), 0), k1), 0)) == 4)"};
            if (with_zero)
            {
                wanted.push_back("method zero_arr_mat_int_3_4(r: Ref, n: Int)");
            }
            for (const char* want : wanted)
            {
                if (vpr.find(want) == std::string::npos)
                {
                    return std::string("the emitted Viper lacks `") + want + "`";
                }
            }
            return "";
        };
    };
    lc("e1e2f_cube_rw",
       "c[i][j][l] written and read for symbolic indexes of a local int c[2][3][4]: the three bound rows, then the cell's rows",
       [=](Kit& k)
       {
           rw(k, "1", "2", "3");
           k.text_checks.push_back(trusted_text(false));
       });
    lc("e1e2f_cube_first_index_high_fail",
       "c[i][j][l] with i == 2: out-of-bounds at the store, the first index, before the other bound rows and the cell's",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", rw(k, "2", "2", "3")->loc, 1U, "", "whose first index may be outside");
       });
    lc("e1e2f_cube_second_index_high_fail",
       "c[i][j][l] with j == 3: out-of-bounds at the store, the second index against the matrix's own length",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", rw(k, "1", "3", "3")->loc, 1U, "", "whose second index may be outside");
       });
    lc("e1e2f_cube_third_index_high_fail",
       "c[i][j][l] with l == 4: out-of-bounds at the store, the third index against the row's own length",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", rw(k, "1", "2", "4")->loc, 1U, "", "whose third index may be outside");
       });
    // int f(void) { int c[2][3][4] = {0}; check(c[1][2][3] == want); return 0; }
    const auto zero = [=](Kit& k, const char* want) -> SrcLoc
    {
        Function* f {k.fn("f", k.i32)};
        Var* c {cube(k, f, true)};
        const Stmt* s {k.chk(k.eq(read(k, c, N(k, "1"), N(k, "2"), N(k, "3")), N(k, want)))};
        f->body = k.blkc({k.decl(c, nullptr), s, k.ret(N(k, "0"))});
        k.done(f);
        return s->loc;
    };
    lc("e1e2f_cube_zero_fill", "a cube with the zero fill: every cell of every row of every matrix is zero and set",
       [=](Kit& k)
       {
           zero(k, "0");
           k.text_checks.push_back(trusted_text(true));
       });
    lc("e1e2f_cube_zero_fill_wrong_fail", "the zero fill: the check that c[1][2][3] is 1 fails",
       [=](Kit& k)
       {
           k.fail("check", zero(k, "1"));
       });
    // int f(void) { int c[2][3][4] = {{{1}}, {{0}, {0}, {0, 0, 0, 7}}, ...}; ... } as the stores the encoder emits after the zero fill: c[0][0][0] = 1; c[1][2][3] = 7; c[0][1][2] = 5;  check(c[<i>][<j>][<l>] == want)
    const auto init = [=](Kit& k, const char* ri, const char* rj, const char* rl, const char* want) -> SrcLoc
    {
        Function* f {k.fn("f", k.i32)};
        Var* c {cube(k, f, true)};
        const Stmt* s {k.chk(k.eq(read(k, c, N(k, ri), N(k, rj), N(k, rl)), N(k, want)))};
        f->body = k.blkc({k.decl(c, nullptr), k.store(place(k, c, N(k, "0"), N(k, "0"), N(k, "0")), N(k, "1")),
                          k.store(place(k, c, N(k, "1"), N(k, "2"), N(k, "3")), N(k, "7")),
                          k.store(place(k, c, N(k, "0"), N(k, "1"), N(k, "2")), N(k, "5")), s, k.ret(N(k, "0"))});
        k.done(f);
        return s->loc;
    };
    lc("e1e2f_cube_initializer_cells_are_distinct",
       "the cells the list writes hold their values and the rest is zero: c[0][0][0] is 1, c[1][2][3] is 7, c[0][1][2] is 5, and the cells that share two of the three indexes with them are zero",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.i32)};
           Var* c {cube(k, f, true)};
           std::vector<const Stmt*> body {k.decl(c, nullptr),
                                          k.store(place(k, c, N(k, "0"), N(k, "0"), N(k, "0")), N(k, "1")),
                                          k.store(place(k, c, N(k, "1"), N(k, "2"), N(k, "3")), N(k, "7")),
                                          k.store(place(k, c, N(k, "0"), N(k, "1"), N(k, "2")), N(k, "5"))};
           const auto is = [&](const char* i, const char* j, const char* l, const char* v)
           {
               return k.eq(read(k, c, N(k, i), N(k, j), N(k, l)), N(k, v));
           };
           body.push_back(k.chk(k.land(k.land(k.land(is("0", "0", "0", "1"), is("1", "2", "3", "7")),
                                              k.land(is("0", "1", "2", "5"), is("1", "0", "0", "0"))),
                                       k.land(k.land(is("0", "2", "3", "0"), is("1", "2", "2", "0")),
                                              k.land(is("0", "1", "3", "0"), is("1", "1", "2", "0"))))));
           body.push_back(k.ret(N(k, "0")));
           f->body = k.blkc(body);
           k.done(f);
       });
    lc("e1e2f_cube_initializer_wrong_cell_fail",
       "the same list: the check that c[1][2][2] is 7 (the value of c[1][2][3]: the third index is not the same cell) fails",
       [=](Kit& k)
       {
           k.fail("check", init(k, "1", "2", "2", "7"));
       });
    lc("e1e2f_cube_initializer_wrong_row_fail",
       "the same list: the check that c[1][1][3] is 7 (the second index is not the same cell) fails",
       [=](Kit& k)
       {
           k.fail("check", init(k, "1", "1", "3", "7"));
       });
    lc("e1e2f_cube_initializer_wrong_matrix_fail",
       "the same list: the check that c[0][2][3] is 7 (the first index is not the same cell) fails",
       [=](Kit& k)
       {
           k.fail("check", init(k, "0", "2", "3", "7"));
       });
    lc("e1e2f_cube_uninitialized_read_fail",
       "int c[2][3][4]; c[0][1][2] = 5; return c[1][1][2]: the cell c[1][1][2] has no value: uninitialized at the read",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.i32)};
           Var* c {cube(k, f, false)};
           const Expr* rd {read(k, c, N(k, "1"), N(k, "1"), N(k, "2"))};
           f->body = k.blkc(
               {k.decl(c, nullptr), k.store(place(k, c, N(k, "0"), N(k, "1"), N(k, "2")), N(k, "5")), k.ret(rd)});
           k.done(f);
           k.fail("uninitialized", rd->loc);
       });
    // &c[i][j][l] as a value: the first two indexes strictly inside (the matrix's and the row's slots must exist), the third one past the end at most.  int f(void) { int c[2][3][4]; int *q = &c[<i>][<j>][<l>]; return 0; }
    const auto formed = [=](Kit& k, const char* i, const char* j, const char* l) -> SrcLoc
    {
        Function* f {k.fn("f", k.i32)};
        Var* c {cube(k, f, true)};
        Var* q {k.local(f, "q", k.ptr(k.i32))};
        const Expr* addr {place(k, c, N(k, i), N(k, j), N(k, l))};
        f->body = k.blkc({k.decl(c, nullptr), k.decl(q, addr), k.ret(N(k, "0"))});
        k.done(f);
        return addr->loc;
    };
    lc("e1e2f_cube_address_one_past_the_row",
       "&c[1][2][4] is formed: one past the end of the row is allowed at the last index",
       [=](Kit& k)
       {
           formed(k, "1", "2", "4");
       });
    lc("e1e2f_cube_address_past_the_row_fail",
       "&c[1][2][5] is beyond one past the end of c[1][2]: out-of-bounds where it is formed, at the third index",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", formed(k, "1", "2", "5"), 1U, "", "beyond one past the end");
       });
    lc("e1e2f_cube_address_past_the_matrix_fail",
       "&c[1][3][0] needs the row slot 3 of the matrix to exist: the second index is strictly inside (out-of-bounds where it is formed)",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", formed(k, "1", "3", "0"), 1U, "", "whose second index may be outside");
       });
    lc("e1e2f_cube_address_past_the_cube_fail",
       "&c[2][0][0] needs the matrix slot 2 to exist: the first index is strictly inside (out-of-bounds where it is formed)",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", formed(k, "2", "0", "0"), 1U, "", "whose first index may be outside");
       });
    // the contracts are satisfiable (a vacuity twin per trusted method): the state after the allocation and after the zero fill is reachable, so `check(false)` there FAILS
    lc("e1e2f_cube_alloc_vacuity_fail",
       "int c[2][3][4]; c[1][2][3] = 1; check(false): the allocation's contract is satisfiable (the check is reached and fails)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* c {cube(k, f, false)};
           const Stmt* s {k.chk(k.no())};
           f->body = k.blkc({k.decl(c, nullptr), k.store(place(k, c, N(k, "1"), N(k, "2"), N(k, "3")), N(k, "1")), s});
           k.done(f);
           k.fail("check", s->loc);
       });
    lc("e1e2f_cube_zero_vacuity_fail",
       "int c[2][3][4] = {0}; check(c[1][2][3] == 0); check(false): the fill's contract is satisfiable (the last check is reached and fails)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* c {cube(k, f, true)};
           const Stmt* s {k.chk(k.no())};
           f->body =
               k.blkc({k.decl(c, nullptr), k.chk(k.eq(read(k, c, N(k, "1"), N(k, "2"), N(k, "3")), N(k, "0"))), s});
           k.done(f);
           k.fail("check", s->loc);
       });
    // void keep(int *p, int n) requires(owns_range(p, n));  void f(void) { int c[2][3][4] = {0}; keep(c[1][2], 4); }: the callee keeps the row's cells, so the scope exit is a lifetime error
    lc("e1e2f_cube_row_kept_fail",
       "the row c[1][2] given to a callee that keeps its cells: lifetime at the first marked scope-exit row",
       [=](Kit& k)
       {
           Function* g {k.fn("keep", k.vd, {{"p", k.ptr(k.i32)}, {"n", k.i32}})};
           k.req(g, k.b.range_atom(AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 0, k.at()));
           k.trusted(g);
           Function* f {k.fn("f", k.vd)};
           Var* c {cube(k, f, true)};
           const Stmt* bs {k.blkc(
               {k.decl(c, nullptr), k.es(k.call(g, {place(k, c, N(k, "1"), N(k, "2"), N(k, "0")), N(k, "4")}))})};
           f->body = bs;
           k.done(f);
           k.fail_only("lifetime", bs->end_loc, 3U, 0U);
       });
}

// ---- a row and a matrix of an array of matrices as arguments, and the pointer families of record 0064 item 13 ("To probe in every slice"), slice 1c ----
void define_three_dim_local_cube_call_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto cube = [](Kit& k, Function* f, bool zero)
    {
        Var* c {f->new_local("c", e1e2f_cube(k, k.i32), k.at())};
        f->mark_address_taken(c);
        c->zero_filled = zero;
        return c;
    };
    auto mat = [](Kit& k, Var* c, const char* i)
    {
        return k.b.elem_addr(k.addr(c), k.num(k.i32, i), k.at());
    };
    auto cell = [=](Kit& k, Var* c, const char* i, const char* j, const char* l)
    {
        return k.b.elem_addr(k.b.elem_addr(mat(k, c, i), k.num(k.i32, j), k.at()), k.num(k.i32, l), k.at());
    };
    // void fill(int *p, int n) requires(owns_range(p, n)) ensures(owns_range(p, n));  (declared, defined elsewhere)
    // int f(void) { int c[2][3][4] = {0}; fill(c[1][2], <n>); check(c[0][0][0] == 0); return c[1][2][3] - c[1][2][3]; }
    const auto row_call = [=](Kit& k, const char* n) -> const Expr*
    {
        Function* g {k.fn("fill", k.vd, {{"p", k.ptr(k.i32)}, {"n", k.i32}})};
        k.req(g, k.b.range_atom(AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 0, k.at()));
        k.ens(g, k.b.range_atom(AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 0, k.at()));
        k.trusted(g);
        Function* f {k.fn("f", k.i32)};
        Var* c {cube(k, f, true)};
        const Expr* callx {k.call(g, {cell(k, c, "1", "2", "0"), N(k, n)})};
        f->body = k.blkc({k.decl(c, nullptr), k.es(callx), k.chk(k.eq(k.deref(cell(k, c, "0", "0", "0")), N(k, "0"))),
                          k.ret(k.sub(k.deref(cell(k, c, "1", "2", "3")), k.deref(cell(k, c, "1", "2", "3"))))});
        k.done(f);
        return callx;
    };
    lc("e1e2f_cube_row_to_a_range_callee",
       "the row c[1][2] (its decay &c[1][2][0]) given to a callee that owns p[0..4) and gives it back: the permission is taken out of the cube's chunk and returned, the other rows are unchanged",
       [=](Kit& k)
       {
           row_call(k, "4");
       });
    lc("e1e2f_cube_row_range_past_the_row_fail",
       "the row c[1][2] given to a callee that owns p[0..5): the row has four cells, so the call is a permission error",
       [=](Kit& k)
       {
           k.fail_only("permission", row_call(k, "5")->loc, 8U, 0U);
       });
    // void rd(int (*a)[4], int n) requires(reads_range(a, n)) ensures(reads_range(a, n));  (declared, defined elsewhere)
    // int f(void) { int c[2][3][4] = {0}; rd(c[1], <n>); check(c[1][2][3] == <want>); return 0; }
    const auto matrix_call = [=](Kit& k, const char* count, const char* want) -> std::pair<const Expr*, const Stmt*>
    {
        Function* g {k.fn("rd", k.vd, {{"a", k.ptr(e1e2f_row(k, k.i32))}, {"n", k.i32}})};
        k.req(g, k.b.range_atom(AtomKind::ReadsRange, fx(k, g, 0), fx(k, g, 1), 0, k.at()));
        k.ens(g, k.b.range_atom(AtomKind::ReadsRange, fx(k, g, 0), fx(k, g, 1), 0, k.at()));
        k.trusted(g);
        Function* f {k.fn("f", k.i32)};
        Var* c {cube(k, f, true)};
        // the matrix c[1] given whole to the row parameter: the address of its row 0, `el(c[1], 0)`
        const Expr* callx {k.call(g, {k.b.elem_addr(mat(k, c, "1"), N(k, "0"), k.at()), N(k, count)})};
        const Stmt* chk {k.chk(k.eq(k.deref(cell(k, c, "1", "2", "3")), N(k, want)))};
        f->body = k.blkc({k.decl(c, nullptr), k.es(callx), chk, k.ret(N(k, "0"))});
        k.done(f);
        return {callx, chk};
    };
    lc("e1e2f_cube_matrix_to_a_reads_callee",
       "int c[2][3][4] = {0}; rd(c[1], 3); check(c[1][2][3] == 0): the matrix c[1]'s row 0 address is the whole argument, its three rows are borrowed and returned, the value is kept",
       [=](Kit& k)
       {
           matrix_call(k, "3", "0");
       });
    lc("e1e2f_cube_matrix_to_a_reads_callee_wrong_value_fail", "the same checking c[1][2][3] == 1: the check fails",
       [=](Kit& k)
       {
           k.fail("check", matrix_call(k, "3", "1").second->loc);
       });
    lc("e1e2f_cube_matrix_too_many_rows_fail",
       "the same giving the callee 4 rows of a matrix of 3: the shape row (permission) at the call",
       [=](Kit& k)
       {
           k.fail_only("permission", matrix_call(k, "4", "0").first->loc, 10U, 0U);
       });
    // ---- the pointer families (question 392): an unatomed pointer to the cell's type beside the object, and a result split against the cube's cells ----
    // void f(int *q) { int c[2][3][4]; c[0][0][0] = 1; *q = 2; }   (q has no atom: the store through it is held by nothing)
    lc("e1e2f_cube_unatomed_q_write_fail",
       "f(q) with no atom on q, beside a local cube, writing *q: permission at the store (q may point anywhere; the cube's cells are not it)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"q", k.ptr(k.i32)}})};
           Var* c {cube(k, f, false)};
           const Stmt* w {k.store(k.pv(f, 0), N(k, "2"))};
           f->body = k.blkc({k.decl(c, nullptr), k.store(cell(k, c, "0", "0", "0"), N(k, "1")), w});
           k.done(f);
           k.fail("null-dereference", w->loc);
           k.fail("permission", w->loc);
       });
    // int *pick(int *a, int *b, int c) requires(owns(*a) && owns(*b)) ensures(owns(*a) && owns(*b) && r == (c != 0 ? a : b)) trusted;
    // void f(int c) { int u[2][3][4], w[2][3][4]; u[1][1][1] = 1; w[1][1][1] = 1; int *r = pick(&u[1][1][1], &w[1][1][1], c); *r = 5; check(u[1][1][1] == 5 [|| w[1][1][1] == 5]); }
    const auto local_pick = [=](Kit& k, bool wrong) -> const Stmt*
    {
        auto atom = [&](Function* g, int param)
        {
            return k.b.atom(AtomKind::Owns, k.b.text(k.F(g, param), g->params[static_cast<size_t>(param)].name), param,
                            k.at());
        };
        Function* g {k.fn("pick", k.ptr(k.i32), {{"a", k.ptr(k.i32)}, {"b", k.ptr(k.i32)}, {"c", k.i32}})};
        k.req(g, k.land(atom(g, 0), atom(g, 1)));
        k.ens(g, k.land(k.land(atom(g, 0), atom(g, 1)),
                        k.eq(k.R(g), k.cond(k.ne(k.F(g, 2), N(k, "0")), k.F(g, 0), k.F(g, 1)))));
        k.trusted(g);
        Function* f {k.fn("f", k.vd, {{"c", k.i32}})};
        Var* u {cube(k, f, false)};
        Var* w {f->new_local("w", e1e2f_cube(k, k.i32), k.at())};
        f->mark_address_taken(w);
        Var* r {k.local(f, "r", k.ptr(k.i32))};
        std::vector<const Stmt*> body {k.decl(u, nullptr), k.decl(w, nullptr)};
        for (Var* x : {u, w})
        {
            body.push_back(k.store(cell(k, x, "1", "1", "1"), N(k, "1")));
        }
        body.push_back(k.decl(r, k.call(g, {cell(k, u, "1", "1", "1"), cell(k, w, "1", "1", "1"), k.pv(f, 0)})));
        body.push_back(k.store(k.v(r), N(k, "5")));
        const Expr* is_u {k.eq(k.deref(cell(k, u, "1", "1", "1")), N(k, "5"))};
        const Stmt* chk {k.chk(wrong ? is_u : k.lor(is_u, k.eq(k.deref(cell(k, w, "1", "1", "1")), N(k, "5"))))};
        body.push_back(chk);
        f->body = k.blkc(body);
        k.done(f);
        k.text_checks.push_back(
            [](const std::string& vpr) -> std::string
            {
                // the result is split against the first cell of each cube, `if (t__n == loc(member(loc(member(v_u__m, 0), 0), 0), 0)) { }`: the first cell of the first row of the first matrix
                // (two distinct splits), and never against the first matrix's first ROW slot `loc(member(v_u__m, 0), 0)` or the first matrix's slot, which are no cells of the field
                static const std::regex cells {
                    R"(if \(t__[0-9]+ == (loc\(member\(loc\(member\(v_[a-z]+__[0-9]+, 0\), 0\), 0\), 0\))\) \{ \})"};
                static const std::regex slots {
                    R"(if \(t__[0-9]+ == (loc\(member\(v_[a-z]+__[0-9]+, 0\), 0\))\) \{ \})"};
                const auto distinct = [&](const std::regex& re)
                {
                    std::set<std::string> seen;
                    for (std::sregex_iterator it {vpr.begin(), vpr.end(), re}, end; it != end; ++it)
                    {
                        seen.insert((*it)[1].str());
                    }
                    return seen.size();
                };
                const size_t c {distinct(cells)};
                const size_t sl {distinct(slots)};
                return c == 2U && sl == 0U
                           ? ""
                           : "expected two case splits of the result against the first cell of each cube and none against a slot of a block, found " +
                                 std::to_string(c) + " and " + std::to_string(sl);
            });
        return chk;
    };
    lc("e1e2f_cube_local_pick",
       "r = pick(&u[1][1][1], &w[1][1][1], c) beside two local cubes; *r = 5; one of them holds 5 (the result is split against each cube's first cell: a no-op branch, the write verifies)",
       [=](Kit& k)
       {
           local_pick(k, false);
       });
    lc("e1e2f_cube_local_pick_wrong_fail",
       "the same checking u[1][1][1] == 5 alone (r may be w's cell): the check fails",
       [=](Kit& k)
       {
           k.fail("check", local_pick(k, true)->loc);
       });
}

// ---- loops over a local array of matrices (slice 1d): the one array place whose cells are over three bound variables ----
void define_three_dim_local_cube_loop_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto inc = [](Kit& k, Var* i)
    {
        return k.asg(i, k.add(k.v(i), k.num(k.i32, "1")));
    };
    auto cube = [](Kit& k, Function* f, bool zero)
    {
        Var* c {f->new_local("c", e1e2f_cube(k, k.i32), k.at())};
        f->mark_address_taken(c);
        c->zero_filled = zero;
        return c;
    };
    auto cplace = [](Kit& k, Var* c, const Expr* i, const Expr* j, const Expr* l)
    {
        return k.b.elem_addr(k.b.elem_addr(k.b.elem_addr(k.addr(c), i, k.at()), j, k.at()), l, k.at());
    };
    auto cread = [=](Kit& k, Var* c, const Expr* i, const Expr* j, const Expr* l)
    {
        return k.deref(cplace(k, c, i, j, l));
    };
    auto between = [](Kit& k, Var* x, const char* hi)
    {
        return k.cl(k.land(k.ge(k.v(x), k.num(k.i32, "0")), k.le(k.v(x), k.num(k.i32, hi))));
    };
    // int f(void) { int c[2][3][4] = {0}; c[1][2][3] = 7; int i = 0, j = 0, l = 0, s = 0;
    //   while (i < 2) inv 0 <= i <= 2 decreases 2 - i { j = 0; while (j < 3) inv 0 <= j <= 3 decreases 3 - j { l = 0; while (l < <lhi>) inv 0 <= l <= 4 decreases 4 - l { s = c[i][j][l]; l++; } j++; } i++; }
    //   check(<claim>); return 0; }
    // mode 0: check(c[1][2][3] == 7) (the loops only read: the values are kept); 1: == 8 (wrong); 2: check(false) after the loops; 3: check(false) at the end of the innermost body
    const auto nest = [=](Kit& k, int mode, const char* lhi) -> std::pair<const Stmt*, const Expr*>
    {
        Function* f {k.fn("f", k.i32)};
        Var* c {cube(k, f, true)};
        Var* i {k.local(f, "i", k.i32)};
        Var* j {k.local(f, "j", k.i32)};
        Var* l {k.local(f, "l", k.i32)};
        Var* sv {k.local(f, "s", k.i32)};
        const Expr* rdx {cread(k, c, k.v(i), k.v(j), k.v(l))};
        std::vector<const Stmt*> ib {k.asg(sv, rdx)};
        const Stmt* c3 {mode == 3 ? k.chk(k.no()) : nullptr};
        if (c3 != nullptr)
        {
            ib.push_back(c3);
        }
        ib.push_back(inc(k, l));
        const Stmt* inner {
            k.whl(k.lt(k.v(l), N(k, lhi)), {between(k, l, "4")}, {k.cl(k.sub(N(k, "4"), k.v(l)))}, k.blkc(ib))};
        const Stmt* mid {k.whl(k.lt(k.v(j), N(k, "3")), {between(k, j, "3")}, {k.cl(k.sub(N(k, "3"), k.v(j)))},
                               k.blkc({k.asg(l, N(k, "0")), inner, inc(k, j)}))};
        const Stmt* outer {k.whl(k.lt(k.v(i), N(k, "2")), {between(k, i, "2")}, {k.cl(k.sub(N(k, "2"), k.v(i)))},
                                 k.blkc({k.asg(j, N(k, "0")), mid, inc(k, i)}))};
        const Stmt* c1 {k.chk(k.eq(cread(k, c, N(k, "1"), N(k, "2"), N(k, "3")), N(k, mode == 1 ? "8" : "7")))};
        const Stmt* c2 {mode == 2 ? k.chk(k.no()) : nullptr};
        std::vector<const Stmt*> body {k.decl(c, nullptr),
                                       k.store(cplace(k, c, N(k, "1"), N(k, "2"), N(k, "3")), N(k, "7")),
                                       k.decl(i, N(k, "0")),
                                       k.decl(j, N(k, "0")),
                                       k.decl(l, N(k, "0")),
                                       k.decl(sv, N(k, "0")),
                                       outer,
                                       c1};
        if (c2 != nullptr)
        {
            body.push_back(c2);
        }
        body.push_back(k.ret(N(k, "0")));
        f->body = k.blkc(std::move(body));
        k.done(f);
        return {mode == 2 ? c2 : (mode == 3 ? c3 : c1), rdx};
    };
    lc("e1e2f_cube_loop_nested_reads",
       "three nested loops over int c[2][3][4] = {0}; c[1][2][3] = 7 that only read: one array place for the cube (its cells over three bound variables), the value is kept, check(c[1][2][3] == 7) holds",
       [=](Kit& k)
       {
           nest(k, 0, "4");
       });
    lc("e1e2f_cube_loop_nested_wrong_fail", "the same loops, then check(c[1][2][3] == 8): fails at the check",
       [=](Kit& k)
       {
           k.fail("check", nest(k, 1, "4").first->loc);
       });
    lc("e1e2f_cube_loop_nested_vacuity", "the same loops with check(false) after them: it fails",
       [=](Kit& k)
       {
           k.fail("check", nest(k, 2, "4").first->loc);
       });
    lc("e1e2f_cube_loop_nested_body_vacuity",
       "the same loops with check(false) at the end of the innermost body: it fails",
       [=](Kit& k)
       {
           k.fail("check", nest(k, 3, "4").first->loc);
       });
    lc("e1e2f_cube_loop_third_index_high_fail",
       "the innermost loop reads c[i][j][l] up to l == 4 (l < 5): the third index against the row's own length fails at the read (out-of-bounds, the third of the three rows)",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", nest(k, 0, "5").second->loc, 1U, "", "whose third index may be outside");
       });
    // int f(void) { int c[2][3][4] = {0}; c[1][2][3] = 7; int i = 0; while (i < 3) inv 0 <= i <= 3 decreases 3 - i { c[1][i][0] = 1; i++; } check(<claim>); return <ret>; }
    const auto lwrite = [=](Kit& k, int mode) -> const Stmt*
    {
        Function* f {k.fn("f", k.i32)};
        Var* c {cube(k, f, true)};
        Var* i {k.local(f, "i", k.i32)};
        const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "3")), {between(k, i, "3")}, {k.cl(k.sub(N(k, "3"), k.v(i)))},
                                k.blkc({k.store(cplace(k, c, N(k, "1"), k.v(i), N(k, "0")), N(k, "1")), inc(k, i)}))};
        const Stmt* chk {mode == 1 ? k.chk(k.eq(cread(k, c, N(k, "1"), N(k, "2"), N(k, "3")), N(k, "7"))) : nullptr};
        std::vector<const Stmt*> body {k.decl(c, nullptr),
                                       k.store(cplace(k, c, N(k, "1"), N(k, "2"), N(k, "3")), N(k, "7")),
                                       k.decl(i, N(k, "0")), loop};
        if (chk != nullptr)
        {
            body.push_back(chk);
        }
        const Expr* tail {cread(k, c, N(k, "1"), N(k, "2"), N(k, "3"))};
        body.push_back(k.ret(k.sub(tail, tail)));
        f->body = k.blkc(std::move(body));
        k.done(f);
        return chk;
    };
    lc("e1e2f_cube_loop_write_keeps_flags",
       "the loop writes c[1][i][0]: the cube's flags are kept (every cell was initialized by the zero fill), so the read after it is held and initialized (the value is not claimed)",
       [=](Kit& k)
       {
           lwrite(k, 0);
       });
    lc("e1e2f_cube_loop_write_loses_values_fail",
       "the same loop, then check(c[1][2][3] == 7): a store by name reaches the cube's place, so the value is not kept (the check fails; a listed limit: no invariant reads the cube yet)",
       [=](Kit& k)
       {
           k.fail("check", lwrite(k, 1)->loc);
       });
    // int f(void) { int c[2][3][4]; int i = 0; while (i < 3) inv 0 <= i <= 3 decreases 3 - i { c[0][i][0] = 1; i++; } return c[1][1][1]; }   (no zero fill: c[1][1][1] was never initialized)
    lc("e1e2f_cube_loop_uninitialized_read_fail",
       "a cube with no initializer and a loop that writes c[0][i][0]: the cells the loop did not write were uninitialized at the entry, so the flags are not kept: uninitialized at the read after it",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.i32)};
           Var* c {cube(k, f, false)};
           Var* i {k.local(f, "i", k.i32)};
           const Stmt* loop {
               k.whl(k.lt(k.v(i), N(k, "3")), {between(k, i, "3")}, {k.cl(k.sub(N(k, "3"), k.v(i)))},
                     k.blkc({k.store(cplace(k, c, N(k, "0"), k.v(i), N(k, "0")), N(k, "1")), inc(k, i)}))};
           const Expr* rd {cread(k, c, N(k, "1"), N(k, "1"), N(k, "1"))};
           f->body = k.blkc({k.decl(c, nullptr), k.decl(i, N(k, "0")), loop, k.ret(rd)});
           k.done(f);
           k.fail("uninitialized", rd->loc);
       });
    // void keep(int *p, int n) requires(owns_range(p, n));  int f(void) { int c[2][3][4] = {0}; keep(c[1][2], 4); int i = 0; while (i < 1) inv 0 <= i <= 1 decreases 1 - i { i++; } return 0; }
    lc("e1e2f_cube_loop_entry_row_kept_fail",
       "a callee keeps the row c[1][2]; the loop that follows begins without the permission to every cell of every row of every matrix of c: permission at the loop's entry rows",
       [=](Kit& k)
       {
           Function* g {k.fn("keep", k.vd, {{"p", k.ptr(k.i32)}, {"n", k.i32}})};
           k.req(g, k.b.range_atom(AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 0, k.at()));
           k.trusted(g);
           Function* f {k.fn("f", k.i32)};
           Var* c {cube(k, f, true)};
           Var* i {k.local(f, "i", k.i32)};
           Var* sv {k.local(f, "s", k.i32)};
           const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "1")), {between(k, i, "1")}, {k.cl(k.sub(N(k, "1"), k.v(i)))},
                                   k.blkc({k.asg(sv, cread(k, c, N(k, "0"), N(k, "0"), N(k, "0"))), inc(k, i)}))};
           f->body =
               k.blkc({k.decl(c, nullptr), k.es(k.call(g, {cplace(k, c, N(k, "1"), N(k, "2"), N(k, "0")), N(k, "4")})),
                       k.decl(i, N(k, "0")), k.decl(sv, N(k, "0")), loop, k.ret(N(k, "0"))});
           k.done(f);
           k.fail_only("permission", loop->loc, 2U, 0U);
       });
}

// ---- sequencing: every index is in the key of a cell (record 0064 item 11), slice 1e ----
void define_three_dim_local_cube_sequencing_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto cube = [](Kit& k, Function* f)
    {
        Var* c {f->new_local("c", e1e2f_cube(k, k.i32), k.at())};
        f->mark_address_taken(c);
        c->zero_filled = true;
        return c;
    };
    auto place = [](Kit& k, Var* c, const Expr* i, const Expr* j, const Expr* l)
    {
        return k.b.elem_addr(k.b.elem_addr(k.b.elem_addr(k.addr(c), i, k.at()), j, k.at()), l, k.at());
    };
    // void f(int i, int j, int l, int p, int q, int r) requires(...ranges) { int c[2][3][4] = {0}; c[<a>][<b>][<c>] = c[<d>][<e>][<f>]++; }   (a name i, j, l, p, q, r is a parameter, anything else a constant)
    const auto seq = [=](Kit& k, const char* a, const char* b, const char* cc, const char* d, const char* e,
                         const char* g) -> const Expr*
    {
        Function* f {
            k.fn("f", k.vd, {{"i", k.i32}, {"j", k.i32}, {"l", k.i32}, {"p", k.i32}, {"q", k.i32}, {"r", k.i32}})};
        k.req(f, k.land(k.land(k.land(k.range(k.F(f, 0), k.i32, "0", "1"), k.range(k.F(f, 1), k.i32, "0", "2")),
                               k.land(k.range(k.F(f, 2), k.i32, "0", "3"), k.range(k.F(f, 3), k.i32, "0", "1"))),
                        k.land(k.range(k.F(f, 4), k.i32, "0", "2"), k.range(k.F(f, 5), k.i32, "0", "3"))));
        Var* c {cube(k, f)};
        auto ix = [&](const char* t) -> const Expr*
        {
            const std::string x {t};
            const char* names[] {"i", "j", "l", "p", "q", "r"};
            for (int n {0}; n < 6; ++n)
            {
                if (x == names[n])
                {
                    return k.pv(f, n);
                }
            }
            return N(k, t);
        };
        const Expr* lhs {place(k, c, ix(a), ix(b), ix(cc))};
        const Expr* rhs {place(k, c, ix(d), ix(e), ix(g))};
        const Expr* inner {k.b.inc_dec_store_expr(rhs, true, true, k.at())};
        const Expr* outer {k.b.store_expr(lhs, inner, k.at())};
        f->body = k.blkc({k.decl(c, nullptr), k.es(outer)});
        k.done(f);
        return outer;
    };
    lc("e1e2f_cube_seq_other_third_index", "c[0][1][2] = c[0][1][3]++: two cells of one row are two objects",
       [=](Kit& k)
       {
           seq(k, "0", "1", "2", "0", "1", "3");
       });
    lc("e1e2f_cube_seq_other_second_index",
       "c[0][1][2] = c[0][2][2]++: two cells of one column of one matrix are two objects (a key that dropped the second index would reject it)",
       [=](Kit& k)
       {
           seq(k, "0", "1", "2", "0", "2", "2");
       });
    lc("e1e2f_cube_seq_other_first_index",
       "c[0][1][2] = c[1][1][2]++: two cells with the same row and column of two matrices are two objects (a key that dropped the first index would reject it)",
       [=](Kit& k)
       {
           seq(k, "0", "1", "2", "1", "1", "2");
       });
    rc("e1e2f_rej_cube_seq_same_cell", "unsequenced modification of",
       [=](Kit& k)
       {
           seq(k, "1", "2", "3", "1", "2", "3");
       });
    lc("e1e2f_cube_seq_unknown_indexes_fail",
       "c[i][j][l] = c[p][q][r]++ with the indexes unknown: the two cells may be one: unsequenced at the later access",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", seq(k, "i", "j", "l", "p", "q", "r")->loc, 1U, 0U);
       });
    lc("e1e2f_cube_seq_only_the_third_index_known_fail",
       "c[i][1][2] = c[p][1][2]++ with the first indexes unknown: the cells may be one: unsequenced",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", seq(k, "i", "1", "2", "p", "1", "2")->loc, 1U, 0U);
       });
}

// ---- shape (ii): an automatic local ARRAY OF STRUCTURES whose element has a MATRIX member (`struct W { int n; int m[2][3]; } v[2]`, `v[i].m[j][l]`), slice 1f ----
// T[3] and T[2][3]
Type e1e2f_wrow(Kit& k, const Type& cell)
{
    return k.prog.array_of(cell, 3U);
}
Type e1e2f_wmatrix(Kit& k, const Type& cell)
{
    return k.prog.array_of(e1e2f_wrow(k, cell), 2U);
}

void define_three_dim_local_wmat_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    // struct W { int n; int m[2][3]; }  (the matrix is member 1) or, with `first`, struct W { int m[2][3]; int n; } (the matrix is member 0: the matrix leaf is the FIRST leaf and carries the liveness)
    struct Shape
    {
        bool first;
        int midx() const
        {
            return first ? 0 : 1;
        }
        int nidx() const
        {
            return first ? 1 : 0;
        }
    };
    auto mk_w = [](Kit& k, bool first)
    {
        if (first)
        {
            return k.strukt("W", {{"m", e1e2f_wmatrix(k, k.i32)}, {"n", k.i32}});
        }
        return k.strukt("W", {{"n", k.i32}, {"m", e1e2f_wmatrix(k, k.i32)}});
    };
    // struct W v[2];  (zero: its initializer leaves members out, C's zero fill)
    auto arr = [](Kit& k, Function* f, StructType* W, bool zero)
    {
        Var* v {f->new_local("v", k.prog.array_of(k.st(W), 2U), k.at())};
        f->mark_address_taken(v);
        v->zero_filled = zero;
        return v;
    };
    auto elem = [](Kit& k, Var* v, const Expr* i)
    {
        return k.b.elem_addr(k.addr(v), i, k.at());
    };
    // the address of v[i].m[j][l], as a place and as a read; and of v[i].n
    auto place = [=](Kit& k, Shape sh, Var* v, const Expr* i, const Expr* j, const Expr* l)
    {
        return k.b.elem_addr(k.b.elem_addr(k.b.member_addr(elem(k, v, i), sh.midx(), k.at()), j, k.at()), l, k.at());
    };
    auto read = [=](Kit& k, Shape sh, Var* v, const Expr* i, const Expr* j, const Expr* l)
    {
        return k.deref(place(k, sh, v, i, j, l));
    };
    auto nplace = [=](Kit& k, Shape sh, Var* v, const Expr* i)
    {
        return k.b.member_addr(elem(k, v, i), sh.nidx(), k.at());
    };
    // the text of the trusted methods: the matrix leaf's quantifiers over three bound variables (the cell, at member index `midx`, as the trigger: three in the allocation, three more in the fill's
    // `requires` and four in its `ensures`), the nested length facts, and the method headers
    const auto trusted_text = [](int midx, bool with_zero)
    {
        return [=](const std::string& vpr) -> std::string
        {
            const std::string cell {"{ loc(member(loc(member(loc(block_of(r), k), " + std::to_string(midx) +
                                    "), j), 0), l) }"};
            size_t cells {0U};
            for (size_t at {vpr.find(cell)}; at != std::string::npos; at = vpr.find(cell, at + 1U))
            {
                ++cells;
            }
            if (cells != (with_zero ? 9U : 3U))
            {
                return "expected " + std::string(with_zero ? "nine" : "three") +
                       " quantifiers over the cell of the matrix member in the trusted methods, found " +
                       std::to_string(cells);
            }
            std::vector<std::string> wanted {"method alloc_arr_struct_0_W(n: Int) returns (r: Ref)",
                                             "forall k1: Int :: { loc(member(loc(block_of(r), k), " +
                                                 std::to_string(midx) + "), k1) } ((0 <= k1) && (k1 < 2))"};
            if (with_zero)
            {
                wanted.push_back("method zero_arr_struct_0_W(r: Ref, n: Int)");
            }
            for (const std::string& want : wanted)
            {
                if (vpr.find(want) == std::string::npos)
                {
                    return "the emitted Viper lacks `" + want + "`";
                }
            }
            return "";
        };
    };
    // int f(int i, int j, int l) requires(0 <= i <= hi_i && 0 <= j <= hi_j && 0 <= l <= hi_l) ensures(r == 7) { struct W v[2]; v[i].m[j][l] = 3; return v[i].m[j][l] + 4; }
    const auto rw = [=](Kit& k, bool first, const char* hi_i, const char* hi_j, const char* hi_l) -> const Stmt*
    {
        const Shape sh {first};
        StructType* W {mk_w(k, first)};
        Function* f {k.fn("f", k.i32, {{"i", k.i32}, {"j", k.i32}, {"l", k.i32}})};
        k.req(f, k.land(k.land(k.range(k.F(f, 0), k.i32, "0", hi_i), k.range(k.F(f, 1), k.i32, "0", hi_j)),
                        k.range(k.F(f, 2), k.i32, "0", hi_l)));
        Var* v {arr(k, f, W, false)};
        const Stmt* w {k.store(place(k, sh, v, k.pv(f, 0), k.pv(f, 1), k.pv(f, 2)), N(k, "3"))};
        f->body = k.blkc(
            {k.decl(v, nullptr), w, k.ret(k.add(read(k, sh, v, k.pv(f, 0), k.pv(f, 1), k.pv(f, 2)), N(k, "4")))});
        k.ens(f, k.eq(k.R(f), N(k, "7")));
        k.done(f);
        return w;
    };
    lc("e1e2f_wmat_rw",
       "v[i].m[j][l] written and read for symbolic indexes of a local struct W v[2] with a matrix member: the three bound rows, then the cell's rows",
       [=](Kit& k)
       {
           rw(k, false, "1", "1", "2");
           k.text_checks.push_back(trusted_text(1, false));
       });
    lc("e1e2f_wmat_first_rw",
       "the same with the matrix as the FIRST member of W (member 0): the matrix leaf is the first leaf and carries the liveness; the cell's receiver names member 0",
       [=](Kit& k)
       {
           rw(k, true, "1", "1", "2");
           k.text_checks.push_back(trusted_text(0, false));
       });
    // v[i].m[j][l] with one index too large each: out-of-bounds at the store, only the row of that index fails (the three bound rows come first, in the order of the indexes)
    lc("e1e2f_wmat_element_index_high_fail",
       "v[i].m[j][l] with i == 2: out-of-bounds at the store, the element index against the array",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", rw(k, false, "2", "1", "2")->loc, 3U, 0U);
       });
    lc("e1e2f_wmat_row_index_high_fail",
       "v[i].m[j][l] with j == 2: out-of-bounds at the store, the matrix member's row index against its own length",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", rw(k, false, "1", "2", "2")->loc, 3U, 1U);
       });
    lc("e1e2f_wmat_cell_index_high_fail",
       "v[i].m[j][l] with l == 3: out-of-bounds at the store, the cell index against the row's own length",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", rw(k, false, "1", "1", "3")->loc, 3U, 2U);
       });
    lc("e1e2f_wmat_first_cell_index_high_fail",
       "the same with the matrix as the first member: l == 3 fails at the cell index row",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", rw(k, true, "1", "1", "3")->loc, 3U, 2U);
       });
    // struct W v[2] = {0}; check(v[1].m[1][2] == want && v[0].n == 0);
    const auto zero = [=](Kit& k, bool first, const char* want) -> SrcLoc
    {
        const Shape sh {first};
        StructType* W {mk_w(k, first)};
        Function* f {k.fn("f", k.vd)};
        Var* v {arr(k, f, W, true)};
        const Stmt* c {k.chk(k.land(k.eq(read(k, sh, v, N(k, "1"), N(k, "1"), N(k, "2")), N(k, want)),
                                    k.eq(k.deref(nplace(k, sh, v, N(k, "0"))), N(k, "0"))))};
        f->body = k.blkc({k.decl(v, nullptr), c});
        k.done(f);
        k.text_checks.push_back(trusted_text(sh.midx(), true));
        return c->loc;
    };
    lc("e1e2f_wmat_zero_fill",
       "the zero fill of an array of structures with a matrix member: every cell of every row of every element's matrix is zero and set, and so is n",
       [=](Kit& k)
       {
           zero(k, false, "0");
       });
    lc("e1e2f_wmat_first_zero_fill", "the same with the matrix as the first member",
       [=](Kit& k)
       {
           zero(k, true, "0");
       });
    lc("e1e2f_wmat_zero_fill_wrong_fail", "the zero fill: the check that v[1].m[1][2] is 1 fails",
       [=](Kit& k)
       {
           k.fail("check", zero(k, false, "1"));
       });
    // struct W v[2] = {{0, {{1}}}, ...} as the stores the encoder emits after the zero fill: v[0].m[0][0] = 1; v[1].m[1][2] = 7; v[0].m[1][1] = 5; check(v[<i>].m[<j>][<l>] == want)
    const auto init = [=](Kit& k, bool first, const char* ri, const char* rj, const char* rl,
                          const char* want) -> SrcLoc
    {
        const Shape sh {first};
        StructType* W {mk_w(k, first)};
        Function* f {k.fn("f", k.vd)};
        Var* v {arr(k, f, W, true)};
        const Stmt* s {k.chk(k.eq(read(k, sh, v, N(k, ri), N(k, rj), N(k, rl)), N(k, want)))};
        f->body = k.blkc({k.decl(v, nullptr), k.store(place(k, sh, v, N(k, "0"), N(k, "0"), N(k, "0")), N(k, "1")),
                          k.store(place(k, sh, v, N(k, "1"), N(k, "1"), N(k, "2")), N(k, "7")),
                          k.store(place(k, sh, v, N(k, "0"), N(k, "1"), N(k, "1")), N(k, "5")), s});
        k.done(f);
        return s->loc;
    };
    lc("e1e2f_wmat_initializer_cells_are_distinct",
       "the cells the list writes hold their values and the rest is zero: v[0].m[0][0] is 1, v[1].m[1][2] is 7, v[0].m[1][1] is 5, and the cells that share two of the three indexes with them are zero",
       [=](Kit& k)
       {
           const Shape sh {false};
           StructType* W {mk_w(k, false)};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W, true)};
           std::vector<const Stmt*> body {k.decl(v, nullptr),
                                          k.store(place(k, sh, v, N(k, "0"), N(k, "0"), N(k, "0")), N(k, "1")),
                                          k.store(place(k, sh, v, N(k, "1"), N(k, "1"), N(k, "2")), N(k, "7")),
                                          k.store(place(k, sh, v, N(k, "0"), N(k, "1"), N(k, "1")), N(k, "5"))};
           const auto is = [&](const char* i, const char* j, const char* l, const char* want)
           {
               return k.eq(read(k, sh, v, N(k, i), N(k, j), N(k, l)), N(k, want));
           };
           body.push_back(k.chk(k.land(k.land(k.land(is("0", "0", "0", "1"), is("1", "1", "2", "7")),
                                              k.land(is("0", "1", "1", "5"), is("1", "0", "0", "0"))),
                                       k.land(k.land(is("0", "1", "2", "0"), is("1", "1", "1", "0")),
                                              k.land(is("0", "0", "1", "0"), is("1", "0", "2", "0"))))));
           f->body = k.blkc(body);
           k.done(f);
       });
    lc("e1e2f_wmat_initializer_wrong_cell_fail",
       "the same list: the check that v[1].m[1][1] is 7 (the value of v[1].m[1][2]: the cell index is not the same cell) fails",
       [=](Kit& k)
       {
           k.fail("check", init(k, false, "1", "1", "1", "7"));
       });
    lc("e1e2f_wmat_initializer_wrong_row_fail",
       "the same list: the check that v[1].m[0][2] is 7 (the row index is not the same cell) fails",
       [=](Kit& k)
       {
           k.fail("check", init(k, false, "1", "0", "2", "7"));
       });
    lc("e1e2f_wmat_initializer_wrong_element_fail",
       "the same list: the check that v[0].m[1][2] is 7 (the element index is not the same cell) fails",
       [=](Kit& k)
       {
           k.fail("check", init(k, false, "0", "1", "2", "7"));
       });
    lc("e1e2f_wmat_uninitialized_read_fail",
       "struct W v[2]; v[0].m[1][1] = 5; return v[1].m[1][1]: the cell has no value: uninitialized at the read",
       [=](Kit& k)
       {
           const Shape sh {false};
           StructType* W {mk_w(k, false)};
           Function* f {k.fn("f", k.i32)};
           Var* v {arr(k, f, W, false)};
           const Expr* rd {read(k, sh, v, N(k, "1"), N(k, "1"), N(k, "1"))};
           f->body = k.blkc(
               {k.decl(v, nullptr), k.store(place(k, sh, v, N(k, "0"), N(k, "1"), N(k, "1")), N(k, "5")), k.ret(rd)});
           k.done(f);
           k.fail("uninitialized", rd->loc);
       });
    lc("e1e2f_wmat_alloc_vacuity_fail",
       "struct W v[2]; v[1].m[1][2] = 1; check(false): the allocation's contract is satisfiable (the check is reached and fails)",
       [=](Kit& k)
       {
           const Shape sh {false};
           StructType* W {mk_w(k, false)};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W, false)};
           const Stmt* s {k.chk(k.no())};
           f->body =
               k.blkc({k.decl(v, nullptr), k.store(place(k, sh, v, N(k, "1"), N(k, "1"), N(k, "2")), N(k, "1")), s});
           k.done(f);
           k.fail("check", s->loc);
       });
    lc("e1e2f_wmat_zero_vacuity_fail",
       "struct W v[2] = {0}; check(v[1].m[1][2] == 0); check(false): the fill's contract is satisfiable (the last check is reached and fails)",
       [=](Kit& k)
       {
           const Shape sh {false};
           StructType* W {mk_w(k, false)};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W, true)};
           const Stmt* s {k.chk(k.no())};
           f->body =
               k.blkc({k.decl(v, nullptr), k.chk(k.eq(read(k, sh, v, N(k, "1"), N(k, "1"), N(k, "2")), N(k, "0"))), s});
           k.done(f);
           k.fail("check", s->loc);
       });
    // void keep(int *p, int n) requires(owns_range(p, n));  void f(void) { struct W v[2] = {0}; keep(v[1].m[1], 3); }: the callee keeps the row's cells, so the scope exit is a lifetime error
    lc("e1e2f_wmat_row_kept_fail",
       "the row v[1].m[1] given to a callee that keeps its cells: lifetime at the matrix leaf's marked scope-exit row (the first one: n is the second leaf's)",
       [=](Kit& k)
       {
           const Shape sh {false};
           Function* g {k.fn("keep", k.vd, {{"p", k.ptr(k.i32)}, {"n", k.i32}})};
           k.req(g, k.b.range_atom(AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 0, k.at()));
           k.trusted(g);
           StructType* W {mk_w(k, false)};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W, true)};
           const Stmt* bs {k.blkc(
               {k.decl(v, nullptr), k.es(k.call(g, {place(k, sh, v, N(k, "1"), N(k, "1"), N(k, "0")), N(k, "3")}))})};
           f->body = bs;
           k.done(f);
           // the scope exit's rows in the allocation's order: n's value and flag permissions (2), the matrix leaf's (2), the liveness (1): the matrix leaf's value permission was taken by the
           // callee and is the third marked row
           k.fail_only("lifetime", bs->end_loc, 5U, 2U);
       });
}

// ---- the edges of shape (ii): what stays refused beside the admitted local array of structures with a matrix member (slice 1f) ----
void define_three_dim_wmat_refusals()
{
    auto mat = [](Kit& k)
    {
        return k.prog.array_of(k.prog.array_of(k.i32, 3U), 2U);
    };
    // struct W { int n; <member>; } v[2]; as a local: the element type is refused unless its only array members are arrays of scalars or matrices of scalars standing directly in it
    const auto local_of = [](Kit& k, StructType* W)
    {
        Function* f {k.fn("f", k.vd)};
        Var* v {k.cell(f, "v", k.prog.array_of(k.st(W), 2U))};
        f->body = k.blkc({k.decl(v, nullptr)});
        k.done(f);
    };
    rc("e1e2f_rej_wmat_cube_member_local", "variable 'v' is an array of",
       [=](Kit& k)
       {
           // struct W { int c[2][2][2]; } v[2]: a cube member (leaf path of four index steps)
           local_of(k, k.strukt("W", {{"c", k.prog.array_of(k.prog.array_of(k.prog.array_of(k.i32, 2U), 2U), 2U)}}));
       });
    rc("e1e2f_rej_wmat_cube_member_beside_a_matrix_member_local", "variable 'v' is an array of",
       [=](Kit& k)
       {
           // struct W { int m[2][3]; int c[2][2][2]; } v[2]: the matrix member is admitted, the cube member is not
           local_of(k, k.strukt("W", {{"m", mat(k)},
                                      {"c", k.prog.array_of(k.prog.array_of(k.prog.array_of(k.i32, 2U), 2U), 2U)}}));
       });
    rc("e1e2f_rej_wmat_member_array_of_structures_local", "variable 'v' is an array of",
       [=](Kit& k)
       {
           // struct P { int x; }; struct W { int m[2][3]; struct P q[2]; } v[2]: a member array of structures beside the matrix member
           StructType* P {k.strukt("P", {{"x", k.i32}})};
           local_of(k, k.strukt("W", {{"m", mat(k)}, {"q", k.prog.array_of(k.st(P), 2U)}}));
       });
    rc("e1e2f_rej_wmat_matrix_of_structures_member_local", "variable 'v' is an array of",
       [=](Kit& k)
       {
           // struct P { int x; }; struct W { struct P q[2][2]; } v[2]: a matrix of structures (question 363)
           StructType* P {k.strukt("P", {{"x", k.i32}})};
           local_of(k, k.strukt("W", {{"q", k.prog.array_of(k.prog.array_of(k.st(P), 2U), 2U)}}));
       });
    rc("e1e2f_rej_wmat_nested_by_value_structure_local", "variable 'v' is an array of",
       [=](Kit& k)
       {
           // struct N { int m[2][3]; }; struct W { struct N n; } v[2]: the matrix is inside a by-value nested structure, not standing directly in the element
           StructType* Nn {k.strukt("N", {{"m", mat(k)}})};
           local_of(k, k.strukt("W", {{"n", k.st(Nn)}}));
       });
    rc("e1e2f_rej_wmat_owning_member_local", "variable 'v' is an array of",
       [=](Kit& k)
       {
           // struct W { int *p [[owning]]; int m[2][3]; } v[2]: an `owning` member beside the matrix member (M4.8)
           StructType* W {k.strukt("W", {{"p", k.ptr(k.i32)}, {"m", mat(k)}})};
           W->members[0].owning = true;
           local_of(k, W);
       });
    rc("e1e2f_rej_wmat_global", "the global 'g' is an array of",
       [=](Kit& k)
       {
           // struct W { int n; int m[2][3]; } g[2]; as a global (not built yet)
           StructType* W {k.strukt("W", {{"n", k.i32}, {"m", mat(k)}})};
           k.prog.add_global("g", k.prog.array_of(k.st(W), 2U), k.at());
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({});
           k.done(f);
       });
    rc("e1e2f_rej_wmat_member_array_of_such_structures", "is an array of",
       [=](Kit& k)
       {
           // struct W { int n; int m[2][3]; }; struct K { struct W v[2]; } t; as a local (not built yet)
           StructType* W {k.strukt("W", {{"n", k.i32}, {"m", mat(k)}})};
           StructType* K {k.strukt("K", {{"v", k.prog.array_of(k.st(W), 2U)}})};
           Function* f {k.fn("f", k.vd)};
           Var* t {k.scell(f, "t", K)};
           f->body = k.blkc({k.decl(t, nullptr)});
           k.done(f);
       });
    rc("e1e2f_rej_wmat_pointer_to_structures_element", "the element of a pointer to a structure with an array member",
       [=](Kit& k)
       {
           // void f(struct W *p, int i) { p[i].m[0][0] = 1; }  (a row of structures through a pointer in code: not built yet)
           StructType* W {k.strukt("W", {{"n", k.i32}, {"m", mat(k)}})};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(W))}, {"i", k.i32}})};
           const Expr* cell {
               k.b.elem_addr(k.b.elem_addr(k.b.member_addr(k.b.elem_addr(k.pv(f, 0), k.pv(f, 1), k.at()), 1, k.at()),
                                           k.num(k.i32, "0"), k.at()),
                             k.num(k.i32, "0"), k.at())};
           f->body = k.blk({k.store(cell, k.num(k.i32, "1"))});
           k.done(f);
       });
    rc("e1e2f_rej_wmat_contract_read_through_a_pointer",
       "an element read in a contract of an array member whose structure is not a pointer parameter",
       [=](Kit& k)
       {
           // int f(struct W *p) requires(p[0].m[0][0] == 1): the contract read of a matrix member's cell of an element of a pointer parameter's range (a form that is not built yet)
           StructType* W {k.strukt("W", {{"n", k.i32}, {"m", mat(k)}})};
           Function* f {k.fn("f", k.i32, {{"p", k.ptr(k.st(W))}})};
           const Expr* cell {k.b.elem_addr(
               k.b.elem_addr(k.b.member_addr(k.b.elem_addr(k.F(f, 0), k.num(k.i32, "0"), k.at()), 1, k.at()),
                             k.num(k.i32, "0"), k.at()),
               k.num(k.i32, "0"), k.at())};
           k.req(f, k.eq_c(k.b.deref(cell, k.at()), k.i32, "1"));
           f->body = k.blk({k.ret(k.num(k.i32, "0"))});
           k.done(f);
       });
}

// ---- shape (ii), slice 1f-2: a row and a matrix member of an element as arguments, the address of a cell, a pointer to an element, and question 392's family ----
void define_three_dim_local_wmat_call_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    // struct W { int n; int m[2][3]; }  (the matrix is member 1)
    auto mk_w = [](Kit& k)
    {
        return k.strukt("W", {{"n", k.i32}, {"m", e1e2f_wmatrix(k, k.i32)}});
    };
    auto arr = [](Kit& k, Function* f, StructType* W, const char* name, bool zero)
    {
        Var* v {f->new_local(name, k.prog.array_of(k.st(W), 2U), k.at())};
        f->mark_address_taken(v);
        v->zero_filled = zero;
        return v;
    };
    auto elem = [](Kit& k, Var* v, const char* i)
    {
        return k.b.elem_addr(k.addr(v), k.num(k.i32, i), k.at());
    };
    // the matrix member of the structure at `base` (a pointer to it): `&base->m`
    auto mrow = [](Kit& k, const Expr* base, const char* j)
    {
        return k.b.elem_addr(k.b.member_addr(base, 1, k.at()), k.num(k.i32, j), k.at());
    };
    auto mcell = [=](Kit& k, const Expr* base, const char* j, const char* l)
    {
        return k.b.elem_addr(mrow(k, base, j), k.num(k.i32, l), k.at());
    };
    auto cell = [=](Kit& k, Var* v, const char* i, const char* j, const char* l)
    {
        return mcell(k, elem(k, v, i), j, l);
    };
    // void fill(int *p, int n) requires(owns_range(p, n)) ensures(owns_range(p, n));  (declared, defined elsewhere)
    // int f(void) { struct W v[2] = {0}; fill(v[1].m[1], <n>); check(v[0].m[0][0] == 0); return v[1].m[1][2] - v[1].m[1][2]; }
    const auto row_call = [=](Kit& k, const char* n) -> const Expr*
    {
        Function* g {k.fn("fill", k.vd, {{"p", k.ptr(k.i32)}, {"n", k.i32}})};
        k.req(g, k.b.range_atom(AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 0, k.at()));
        k.ens(g, k.b.range_atom(AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 0, k.at()));
        k.trusted(g);
        StructType* W {mk_w(k)};
        Function* f {k.fn("f", k.i32)};
        Var* v {arr(k, f, W, "v", true)};
        // the row v[1].m[1] decays to the address of its first cell
        const Expr* callx {k.call(g, {k.b.elem_addr(mrow(k, elem(k, v, "1"), "1"), N(k, "0"), k.at()), N(k, n)})};
        f->body = k.blkc({k.decl(v, nullptr), k.es(callx), k.chk(k.eq(k.deref(cell(k, v, "0", "0", "0")), N(k, "0"))),
                          k.ret(k.sub(k.deref(cell(k, v, "1", "1", "2")), k.deref(cell(k, v, "1", "1", "2"))))});
        k.done(f);
        return callx;
    };
    lc("e1e2f_wmat_row_to_a_range_callee",
       "the row v[1].m[1] (its decay &v[1].m[1][0]) given to a callee that owns p[0..3) and gives it back: the permission is taken out of the matrix leaf's chunk and returned, the other rows are unchanged",
       [=](Kit& k)
       {
           row_call(k, "3");
       });
    lc("e1e2f_wmat_row_range_past_the_row_fail",
       "the row v[1].m[1] given to a callee that owns p[0..4): the row has three cells, so the call is a permission error",
       [=](Kit& k)
       {
           k.fail_only("permission", row_call(k, "4")->loc, 8U, 0U);
       });
    // void rd(int (*a)[3], int n) requires(reads_range(a, n)) ensures(reads_range(a, n));  (declared, defined elsewhere)
    // int f(void) { struct W v[2] = {0}; rd(v[1].m, <n>); check(v[1].m[1][2] == <want>); return 0; }
    const auto matrix_call = [=](Kit& k, const char* count, const char* want) -> std::pair<const Expr*, const Stmt*>
    {
        Function* g {k.fn("rd", k.vd, {{"a", k.ptr(e1e2f_wrow(k, k.i32))}, {"n", k.i32}})};
        k.req(g, k.b.range_atom(AtomKind::ReadsRange, fx(k, g, 0), fx(k, g, 1), 0, k.at()));
        k.ens(g, k.b.range_atom(AtomKind::ReadsRange, fx(k, g, 0), fx(k, g, 1), 0, k.at()));
        k.trusted(g);
        StructType* W {mk_w(k)};
        Function* f {k.fn("f", k.i32)};
        Var* v {arr(k, f, W, "v", true)};
        // the matrix member v[1].m given whole to the row parameter: the address of its row 0
        const Expr* callx {k.call(g, {mrow(k, elem(k, v, "1"), "0"), N(k, count)})};
        const Stmt* chk {k.chk(k.eq(k.deref(cell(k, v, "1", "1", "2")), N(k, want)))};
        f->body = k.blkc({k.decl(v, nullptr), k.es(callx), chk, k.ret(N(k, "0"))});
        k.done(f);
        return {callx, chk};
    };
    lc("e1e2f_wmat_matrix_to_a_reads_callee",
       "struct W v[2] = {0}; rd(v[1].m, 2); check(v[1].m[1][2] == 0): the matrix member's row 0 address is the whole argument, its two rows are borrowed and returned, the value is kept",
       [=](Kit& k)
       {
           matrix_call(k, "2", "0");
       });
    lc("e1e2f_wmat_matrix_to_a_reads_callee_wrong_value_fail", "the same checking v[1].m[1][2] == 1: the check fails",
       [=](Kit& k)
       {
           k.fail("check", matrix_call(k, "2", "1").second->loc);
       });
    lc("e1e2f_wmat_matrix_too_many_rows_fail",
       "the same giving the callee 3 rows of a matrix member of 2: the shape row (permission) at the call",
       [=](Kit& k)
       {
           k.fail_only("permission", matrix_call(k, "3", "0").first->loc, 10U, 0U);
       });
    // int f(void) { struct W v[2]; int *q = &v[<i>].m[<j>][<l>]; return 0; }: the first index of the matrix and the element index strictly inside, the cell index one past the end at most
    const auto formed = [=](Kit& k, const char* i, const char* j, const char* l) -> std::pair<SrcLoc, SrcLoc>
    {
        StructType* W {mk_w(k)};
        Function* f {k.fn("f", k.i32)};
        Var* v {arr(k, f, W, "v", true)};
        Var* q {k.local(f, "q", k.ptr(k.i32))};
        const Expr* mb {k.b.member_addr(elem(k, v, i), 1, k.at())};
        const Expr* addr {k.b.elem_addr(k.b.elem_addr(mb, N(k, j), k.at()), N(k, l), k.at())};
        f->body = k.blkc({k.decl(v, nullptr), k.decl(q, addr), k.ret(N(k, "0"))});
        k.done(f);
        // the element index's row is reported at the member's address (the node the element is the base of)
        return {addr->loc, mb->loc};
    };
    lc("e1e2f_wmat_address_one_past_the_row",
       "&v[1].m[1][3] is formed: one past the end of the row is allowed at the last index",
       [=](Kit& k)
       {
           formed(k, "1", "1", "3");
       });
    lc("e1e2f_wmat_address_past_the_row_fail",
       "&v[1].m[1][4] is beyond one past the end of the row: out-of-bounds where it is formed",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", formed(k, "1", "1", "4").first, 1U, "", "beyond one past the end of `v[1].m[1]`");
       });
    lc("e1e2f_wmat_address_past_the_matrix_fail",
       "&v[1].m[2][0] needs the row slot 2 of the matrix member to exist: its row index is strictly inside",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", formed(k, "1", "2", "0").first, 1U, "", "whose first index may be outside `v[1].m`");
       });
    lc("e1e2f_wmat_address_past_the_array_fail",
       "&v[2].m[0][0] needs the element slot 2 to exist: the element index is strictly inside",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", formed(k, "2", "0", "0").second, 1U, "",
                  "forms `&v[2]`, whose index may be outside `v`");
       });
    // ---- a pointer to an element: the matrix member through the pointer (slice 1f's ruling: the place `*p` has no index step) ----
    // void f(void) { struct W v[2] = {0}; struct W *p = &v[1]; p->m[1][2] = 5; check(<claim>); }
    const auto through_p = [=](Kit& k, int claim) -> const Stmt*
    {
        StructType* W {mk_w(k)};
        Function* f {k.fn("f", k.vd)};
        Var* v {arr(k, f, W, "v", true)};
        Var* p {k.local(f, "p", k.ptr(k.st(W)))};
        const Expr* rd1 {k.deref(cell(k, v, "1", "1", "2"))};
        const Expr* rd0 {k.deref(cell(k, v, "0", "1", "2"))};
        const Expr* rdn {k.deref(cell(k, v, "1", "1", "1"))};
        const Expr* claim_e {claim == 0   ? k.eq(rd1, N(k, "5"))
                             : claim == 1 ? k.land(k.eq(rd0, N(k, "0")), k.eq(rdn, N(k, "0")))
                                          : k.eq(rd0, N(k, "5"))};
        const Stmt* c {k.chk(claim_e)};
        f->body =
            k.blkc({k.decl(v, nullptr), k.decl(p, elem(k, v, "1")), k.store(mcell(k, k.v(p), "1", "2"), N(k, "5")), c});
        k.done(f);
        return c;
    };
    lc("e1e2f_wmat_pointer_to_an_element",
       "struct W *p = &v[1]; p->m[1][2] = 5; check(v[1].m[1][2] == 5): the cells through p are the array's",
       [=](Kit& k)
       {
           through_p(k, 0);
       });
    lc("e1e2f_wmat_pointer_to_an_element_others_kept",
       "the same: v[0].m[1][2] and v[1].m[1][1] are still zero (p's write is one cell)",
       [=](Kit& k)
       {
           through_p(k, 1);
       });
    lc("e1e2f_wmat_pointer_to_an_element_wrong_fail",
       "the same checking v[0].m[1][2] == 5 (the other element): the check fails",
       [=](Kit& k)
       {
           k.fail("check", through_p(k, 2)->loc);
       });
    // void f(void) { struct W v[2] = {0}; v[1].m[1][2] = 7; struct W *p = &v[1]; struct W t; t.n = p->n; t.m[0][0] = p->m[0][0]; ... (every cell, as the copy `t = *p` is written); check(t.m[1][2] == <want>); }
    const auto copy_through_p = [=](Kit& k, const char* want) -> const Stmt*
    {
        StructType* W {mk_w(k)};
        Function* f {k.fn("f", k.vd)};
        Var* v {arr(k, f, W, "v", true)};
        Var* p {k.local(f, "p", k.ptr(k.st(W)))};
        Var* t {k.scell(f, "t", W)};
        std::vector<const Stmt*> body {k.decl(v, nullptr), k.store(cell(k, v, "1", "1", "2"), N(k, "7")),
                                       k.decl(p, elem(k, v, "1")), k.decl(t, nullptr),
                                       k.store(k.mem(k.addr(t), 0), k.deref(k.mem(k.v(p), 0)))};
        for (const char* j : {"0", "1"})
        {
            for (const char* l : {"0", "1", "2"})
            {
                body.push_back(k.store(mcell(k, k.addr(t), j, l), k.deref(mcell(k, k.v(p), j, l))));
            }
        }
        const Stmt* c {k.chk(k.eq(k.deref(mcell(k, k.addr(t), "1", "2")), N(k, want)))};
        body.push_back(c);
        f->body = k.blkc(body);
        k.done(f);
        return c;
    };
    lc("e1e2f_wmat_copy_through_a_pointer",
       "t = *p for p = &v[1], written cell by cell through p: t.m[1][2] is v[1].m[1][2] == 7",
       [=](Kit& k)
       {
           copy_through_p(k, "7");
       });
    lc("e1e2f_wmat_copy_through_a_pointer_wrong_fail", "the same checking t.m[1][2] == 8: the check fails",
       [=](Kit& k)
       {
           k.fail("check", copy_through_p(k, "8")->loc);
       });
}

// ---- shape (ii): a structure VALUE over a place rooted at an element of such an array (question 396): what check.cpp does by type and path ----
void define_three_dim_wmat_value_refusals()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto mk_w = [](Kit& k)
    {
        return k.strukt("W", {{"n", k.i32}, {"m", e1e2f_wmatrix(k, k.i32)}});
    };
    auto arr = [](Kit& k, Function* f, StructType* W)
    {
        Var* v {f->new_local("v", k.prog.array_of(k.st(W), 2U), k.at())};
        f->mark_address_taken(v);
        v->zero_filled = true;
        return v;
    };
    auto elem = [](Kit& k, Var* v, const char* i)
    {
        return k.b.elem_addr(k.addr(v), k.num(k.i32, i), k.at());
    };
    // struct W t; t = v[1];  as a struct Store whose source is the struct-valued read of an element
    rc("e1e2f_rej_wmat_value_load_of_an_element", "in a position decision 0044 item 2 does not allow",
       [=](Kit& k)
       {
           StructType* W {mk_w(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W)};
           Var* t {k.scell(f, "t", W)};
           f->body = k.blkc({k.decl(v, nullptr), k.decl(t, nullptr), k.store(k.addr(t), k.deref(elem(k, v, "1")))});
           k.done(f);
       });
    // struct W t; v[1] = t;  as a struct Store whose DESTINATION is an element
    rc("e1e2f_rej_wmat_value_store_to_an_element_from_a_load", "in a position decision 0044 item 2 does not allow",
       [=](Kit& k)
       {
           StructType* W {mk_w(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W)};
           Var* t {k.scell(f, "t", W)};
           f->body = k.blkc({k.decl(v, nullptr), k.decl(t, nullptr), k.store(elem(k, v, "1"), k.deref(k.addr(t)))});
           k.done(f);
       });
    // v[1] = (struct W){...};  as a struct Store of a LEGAL source (an Aggregate of the seven cells) into an element: the destination is the question
    rc("e1e2f_rej_wmat_value_store_to_an_element_from_an_aggregate", "into an element of an array of structures",
       [=](Kit& k)
       {
           StructType* W {mk_w(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W)};
           std::vector<const Expr*> cells;
           for (int i {0}; i < 7; ++i)
           {
               cells.push_back(N(k, "0"));
           }
           f->body = k.blkc({k.decl(v, nullptr), k.store(elem(k, v, "1"), k.b.aggregate(k.st(W), cells, k.at()))});
           k.done(f);
       });
    // v[1] = (struct W){...}; with the destination wrapped in a ReportAt node, as the encoder wraps a macro's text: place_through_index looks through it (audit A2, finding 8 (a))
    rc("e1e2f_rej_wmat_value_store_to_a_reported_element_from_an_aggregate",
       "into an element of an array of structures",
       [=](Kit& k)
       {
           StructType* W {mk_w(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W)};
           std::vector<const Expr*> cells;
           for (int i {0}; i < 7; ++i)
           {
               cells.push_back(N(k, "0"));
           }
           f->body = k.blkc({k.decl(v, nullptr),
                             k.store(k.b.report_at(elem(k, v, "1"), k.at()), k.b.aggregate(k.st(W), cells, k.at()))});
           k.done(f);
       });
    // (struct W[2]){...}: the hidden object of an array compound literal of structures with a matrix member (audit A2, finding 8 (b))
    rc("e1e2f_rej_wmat_compound_literal",
       "the hidden object of an array compound literal of structures with a matrix member",
       [=](Kit& k)
       {
           StructType* W {mk_w(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {f->new_local("(struct W[2]){}", k.prog.array_of(k.st(W), 2U), k.at())};
           f->mark_address_taken(v);
           v->compound_literal = true;
           f->body = k.blkc({k.decl(v, nullptr)});
           k.done(f);
       });
    // struct P { int x; }; struct W { int m[2][3]; struct P q[2]; } v[2]: the reason names what is refused (an array member of structures), not a slice (audit A2, finding 9)
    rc("e1e2f_rej_wmat_reason_names_the_refused_member",
       "an array member that is neither an array of scalars nor a matrix of scalars standing directly in the element",
       [=](Kit& k)
       {
           StructType* P {k.strukt("P", {{"x", k.i32}})};
           StructType* W {k.strukt(
               "W", {{"m", k.prog.array_of(k.prog.array_of(k.i32, 3U), 2U)}, {"q", k.prog.array_of(k.st(P), 2U)}})};
           Function* f {k.fn("f", k.vd)};
           Var* v {k.cell(f, "v", k.prog.array_of(k.st(W), 2U))};
           f->body = k.blkc({k.decl(v, nullptr)});
           k.done(f);
       });
    // void take(struct W w); void f(void) { struct W v[2]; take(v[1]); }
    rc("e1e2f_rej_wmat_value_argument_from_an_element", "a struct value that is not a call, an aggregate or a member",
       [=](Kit& k)
       {
           StructType* W {mk_w(k)};
           Function* g {k.fn("take", k.vd, {{"w", k.st(W)}})};
           g->mark_address_taken(g->param_var(0));
           k.trusted(g);
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W)};
           f->body = k.blkc({k.decl(v, nullptr), k.es(k.call(g, {k.deref(elem(k, v, "1"))}))});
           k.done(f);
       });
    // struct W *p = &v[1]; struct W t; t = *p;  the struct-valued read `*p` of a structure with a matrix member is refused by the same position rule as at depth 2, whatever the place: the cells are read
    // one by one through p (e1e2f_wmat_copy_through_a_pointer); only the AGGREGATE store above is refused by the place's path
    rc("e1e2f_rej_wmat_value_load_through_a_pointer", "in a position decision 0044 item 2 does not allow",
       [=](Kit& k)
       {
           StructType* W {mk_w(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W)};
           Var* p {k.local(f, "p", k.ptr(k.st(W)))};
           Var* t {k.scell(f, "t", W)};
           f->body = k.blkc({k.decl(v, nullptr), k.decl(p, elem(k, v, "1")), k.decl(t, nullptr),
                             k.store(k.addr(t), k.deref(k.v(p)))});
           k.done(f);
       });
    // struct W *p = &v[1]; *p = (struct W){0, {{1, 2, 3}, {4, 5, 6}}}; check(<claim>);  the Aggregate store through a pointer to an element: the place `*p` has no index step above it, so the path
    // rule does not apply and depth 2's rules do; the cells land in the array's chunks
    const auto aggregate_through_p = [=](Kit& k, int claim) -> const Stmt*
    {
        StructType* W {mk_w(k)};
        Function* f {k.fn("f", k.vd)};
        Var* v {arr(k, f, W)};
        Var* p {k.local(f, "p", k.ptr(k.st(W)))};
        std::vector<const Expr*> cells;
        for (int i {0}; i < 7; ++i)
        {
            cells.push_back(N(k, std::to_string(i).c_str()));
        }
        const auto at = [&](const char* ei, const char* j, const char* l)
        {
            return k.deref(k.b.elem_addr(k.b.elem_addr(k.b.member_addr(elem(k, v, ei), 1, k.at()), N(k, j), k.at()),
                                         N(k, l), k.at()));
        };
        // claim 0: v[1].m[1][2] == 6 && v[1].m[0][1] == 2 && v[1].n == 0; claim 1: v[1].m[1][2] == 5; claim 2: v[0].m[1][2] == 6
        const Expr* want {claim == 0   ? k.land(k.eq(at("1", "1", "2"), N(k, "6")), k.eq(at("1", "0", "1"), N(k, "2")))
                          : claim == 1 ? k.eq(at("1", "1", "2"), N(k, "5"))
                                       : k.eq(at("0", "1", "2"), N(k, "6"))};
        const Stmt* c {k.chk(want)};
        f->body = k.blkc({k.decl(v, nullptr), k.decl(p, elem(k, v, "1")),
                          k.store(k.v(p), k.b.aggregate(k.st(W), cells, k.at())), c});
        k.done(f);
        return c;
    };
    lc("e1e2f_wmat_aggregate_store_through_a_pointer_is_the_depth_two_rule",
       "struct W *p = &v[1]; *p = (struct W){0, {{1, 2, 3}, {4, 5, 6}}}; (the whole value written through a pointer to an element): accepted as at depth 2, since the place `*p` has no index step above it; v[1].m[1][2] is 6 and v[1].m[0][1] is 2",
       [=](Kit& k)
       {
           aggregate_through_p(k, 0);
       });
    lc("e1e2f_wmat_aggregate_store_through_a_pointer_wrong_cell_fail",
       "the same checking v[1].m[1][2] == 5: the check fails",
       [=](Kit& k)
       {
           k.fail("check", aggregate_through_p(k, 1)->loc);
       });
    lc("e1e2f_wmat_aggregate_store_through_a_pointer_wrong_element_fail",
       "the same checking v[0].m[1][2] == 6 (the other element): the check fails",
       [=](Kit& k)
       {
           k.fail("check", aggregate_through_p(k, 2)->loc);
       });
}

// ---- shape (ii), slice 1f-3: loops carry a local array of structures with a matrix member: one array place per leaf (the matrix leaf's cells over three bound variables) ----
void define_three_dim_local_wmat_loop_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto inc = [](Kit& k, Var* i)
    {
        return k.asg(i, k.add(k.v(i), k.num(k.i32, "1")));
    };
    // struct W { int n; int m[2][3]; } or, with `first`, struct W { int m[2][3]; int n; }
    auto mk_w = [](Kit& k, bool first)
    {
        if (first)
        {
            return k.strukt("W", {{"m", e1e2f_wmatrix(k, k.i32)}, {"n", k.i32}});
        }
        return k.strukt("W", {{"n", k.i32}, {"m", e1e2f_wmatrix(k, k.i32)}});
    };
    auto arr = [](Kit& k, Function* f, StructType* W, bool zero)
    {
        Var* v {f->new_local("v", k.prog.array_of(k.st(W), 2U), k.at())};
        f->mark_address_taken(v);
        v->zero_filled = zero;
        return v;
    };
    auto cplace = [](Kit& k, bool first, Var* v, const Expr* i, const Expr* j, const Expr* l)
    {
        return k.b.elem_addr(
            k.b.elem_addr(k.b.member_addr(k.b.elem_addr(k.addr(v), i, k.at()), first ? 0 : 1, k.at()), j, k.at()), l,
            k.at());
    };
    auto cread = [=](Kit& k, bool first, Var* v, const Expr* i, const Expr* j, const Expr* l)
    {
        return k.deref(cplace(k, first, v, i, j, l));
    };
    auto between = [](Kit& k, Var* x, const char* hi)
    {
        return k.cl(k.land(k.ge(k.v(x), k.num(k.i32, "0")), k.le(k.v(x), k.num(k.i32, hi))));
    };
    // int f(void) { struct W v[2] = {0}; v[1].m[1][2] = 7; int i = 0, j = 0, l = 0, s = 0;
    //   while (i < 2) inv 0 <= i <= 2 decreases 2 - i { j = 0; while (j < 2) inv 0 <= j <= 2 decreases 2 - j { l = 0; while (l < <lhi>) inv 0 <= l <= 3 decreases 3 - l { s = v[i].m[j][l]; l++; } j++; } i++; }
    //   check(<claim>); return 0; }
    // mode 0: check(v[1].m[1][2] == 7) (the loops only read: the values are kept); 1: == 8 (wrong); 2: check(false) after the loops; 3: check(false) at the end of the innermost body
    const auto nest = [=](Kit& k, bool first, int mode, const char* lhi) -> std::pair<const Stmt*, const Expr*>
    {
        StructType* W {mk_w(k, first)};
        Function* f {k.fn("f", k.i32)};
        Var* v {arr(k, f, W, true)};
        Var* i {k.local(f, "i", k.i32)};
        Var* j {k.local(f, "j", k.i32)};
        Var* l {k.local(f, "l", k.i32)};
        Var* sv {k.local(f, "s", k.i32)};
        const Expr* rdx {cread(k, first, v, k.v(i), k.v(j), k.v(l))};
        std::vector<const Stmt*> ib {k.asg(sv, rdx)};
        const Stmt* c3 {mode == 3 ? k.chk(k.no()) : nullptr};
        if (c3 != nullptr)
        {
            ib.push_back(c3);
        }
        ib.push_back(inc(k, l));
        const Stmt* inner {
            k.whl(k.lt(k.v(l), N(k, lhi)), {between(k, l, "3")}, {k.cl(k.sub(N(k, "3"), k.v(l)))}, k.blkc(ib))};
        const Stmt* mid {k.whl(k.lt(k.v(j), N(k, "2")), {between(k, j, "2")}, {k.cl(k.sub(N(k, "2"), k.v(j)))},
                               k.blkc({k.asg(l, N(k, "0")), inner, inc(k, j)}))};
        const Stmt* outer {k.whl(k.lt(k.v(i), N(k, "2")), {between(k, i, "2")}, {k.cl(k.sub(N(k, "2"), k.v(i)))},
                                 k.blkc({k.asg(j, N(k, "0")), mid, inc(k, i)}))};
        const Stmt* c1 {k.chk(k.eq(cread(k, first, v, N(k, "1"), N(k, "1"), N(k, "2")), N(k, mode == 1 ? "8" : "7")))};
        const Stmt* c2 {mode == 2 ? k.chk(k.no()) : nullptr};
        std::vector<const Stmt*> body {k.decl(v, nullptr),
                                       k.store(cplace(k, first, v, N(k, "1"), N(k, "1"), N(k, "2")), N(k, "7")),
                                       k.decl(i, N(k, "0")),
                                       k.decl(j, N(k, "0")),
                                       k.decl(l, N(k, "0")),
                                       k.decl(sv, N(k, "0")),
                                       outer,
                                       c1};
        if (c2 != nullptr)
        {
            body.push_back(c2);
        }
        body.push_back(k.ret(N(k, "0")));
        f->body = k.blkc(std::move(body));
        k.done(f);
        return {mode == 2 ? c2 : (mode == 3 ? c3 : c1), rdx};
    };
    lc("e1e2f_wmat_loop_nested_reads",
       "three nested loops over struct W v[2] = {0}; v[1].m[1][2] = 7 that only read: one array place per leaf (n's, and the matrix's cells over three bound variables), the value is kept, check(v[1].m[1][2] == 7) holds",
       [=](Kit& k)
       {
           nest(k, false, 0, "3");
       });
    lc("e1e2f_wmat_first_loop_nested_reads",
       "the same with the matrix as the first member: its place is the first and carries the liveness",
       [=](Kit& k)
       {
           nest(k, true, 0, "3");
       });
    lc("e1e2f_wmat_loop_nested_wrong_fail", "the same loops, then check(v[1].m[1][2] == 8): fails at the check",
       [=](Kit& k)
       {
           k.fail("check", nest(k, false, 1, "3").first->loc);
       });
    lc("e1e2f_wmat_first_loop_nested_wrong_fail", "the same with the matrix first: check(v[1].m[1][2] == 8) fails",
       [=](Kit& k)
       {
           k.fail("check", nest(k, true, 1, "3").first->loc);
       });
    lc("e1e2f_wmat_loop_nested_vacuity", "the same loops with check(false) after them: it fails",
       [=](Kit& k)
       {
           k.fail("check", nest(k, false, 2, "3").first->loc);
       });
    lc("e1e2f_wmat_first_loop_nested_vacuity", "the same with the matrix first: check(false) after the loops fails",
       [=](Kit& k)
       {
           k.fail("check", nest(k, true, 2, "3").first->loc);
       });
    lc("e1e2f_wmat_loop_nested_body_vacuity",
       "the same loops with check(false) at the end of the innermost body: it fails",
       [=](Kit& k)
       {
           k.fail("check", nest(k, false, 3, "3").first->loc);
       });
    lc("e1e2f_wmat_loop_cell_index_high_fail",
       "the innermost loop reads v[i].m[j][l] up to l == 3 (l < 4): the cell index against the row's own length fails at the read (out-of-bounds, the third of the three rows)",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", nest(k, false, 0, "4").second->loc, 3U, 2U);
       });
    // int f(void) { struct W v[2] = {0}; v[1].m[1][2] = 7; int i = 0; while (i < 2) inv 0 <= i <= 2 decreases 2 - i { v[1].m[i][0] = 1; i++; } check(<claim>); return <ret>; }
    const auto lwrite = [=](Kit& k, bool first, int mode) -> const Stmt*
    {
        StructType* W {mk_w(k, first)};
        Function* f {k.fn("f", k.i32)};
        Var* v {arr(k, f, W, true)};
        Var* i {k.local(f, "i", k.i32)};
        const Stmt* loop {
            k.whl(k.lt(k.v(i), N(k, "2")), {between(k, i, "2")}, {k.cl(k.sub(N(k, "2"), k.v(i)))},
                  k.blkc({k.store(cplace(k, first, v, N(k, "1"), k.v(i), N(k, "0")), N(k, "1")), inc(k, i)}))};
        const Stmt* chk {mode == 1 ? k.chk(k.eq(cread(k, first, v, N(k, "1"), N(k, "1"), N(k, "2")), N(k, "7")))
                                   : nullptr};
        std::vector<const Stmt*> body {k.decl(v, nullptr),
                                       k.store(cplace(k, first, v, N(k, "1"), N(k, "1"), N(k, "2")), N(k, "7")),
                                       k.decl(i, N(k, "0")), loop};
        if (chk != nullptr)
        {
            body.push_back(chk);
        }
        const Expr* tail {cread(k, first, v, N(k, "1"), N(k, "1"), N(k, "2"))};
        body.push_back(k.ret(k.sub(tail, tail)));
        f->body = k.blkc(std::move(body));
        k.done(f);
        return chk;
    };
    lc("e1e2f_wmat_loop_write_keeps_flags",
       "the loop writes v[1].m[i][0]: the matrix leaf's flags are kept (every cell was initialized by the zero fill), so the read after it is held and initialized (the value is not claimed)",
       [=](Kit& k)
       {
           lwrite(k, false, 0);
       });
    lc("e1e2f_wmat_first_loop_write_keeps_flags", "the same with the matrix as the first member",
       [=](Kit& k)
       {
           lwrite(k, true, 0);
       });
    lc("e1e2f_wmat_loop_write_loses_values_fail",
       "the same loop, then check(v[1].m[1][2] == 7): a store by name reaches the matrix leaf's place, so the value is not kept (the check fails; a listed limit until an invariant can read the matrix)",
       [=](Kit& k)
       {
           k.fail("check", lwrite(k, false, 1)->loc);
       });
    // int f(void) { struct W v[2]; int i = 0; while (i < 2) inv 0 <= i <= 2 decreases 2 - i { v[0].m[i][0] = 1; i++; } return v[1].m[1][1]; }   (no zero fill: v[1].m[1][1] was never initialized)
    lc("e1e2f_wmat_loop_uninitialized_read_fail",
       "an array with no initializer and a loop that writes v[0].m[i][0]: the cells the loop did not write were uninitialized at the entry, so the flags are not kept: uninitialized at the read after it",
       [=](Kit& k)
       {
           StructType* W {mk_w(k, false)};
           Function* f {k.fn("f", k.i32)};
           Var* v {arr(k, f, W, false)};
           Var* i {k.local(f, "i", k.i32)};
           const Stmt* loop {
               k.whl(k.lt(k.v(i), N(k, "2")), {between(k, i, "2")}, {k.cl(k.sub(N(k, "2"), k.v(i)))},
                     k.blkc({k.store(cplace(k, false, v, N(k, "0"), k.v(i), N(k, "0")), N(k, "1")), inc(k, i)}))};
           const Expr* rd {cread(k, false, v, N(k, "1"), N(k, "1"), N(k, "1"))};
           f->body = k.blkc({k.decl(v, nullptr), k.decl(i, N(k, "0")), loop, k.ret(rd)});
           k.done(f);
           k.fail("uninitialized", rd->loc);
       });
    // void keep(int *p, int n) requires(owns_range(p, n));  int f(void) { struct W v[2] = {0}; keep(v[1].m[1], 3); int i = 0; while (i < 1) inv 0 <= i <= 1 decreases 1 - i { i++; } return 0; }
    lc("e1e2f_wmat_loop_entry_row_kept_fail",
       "a callee keeps the row v[1].m[1]; the loop that follows begins without the permission to every cell of every row of every matrix of v: permission at the loop's entry rows",
       [=](Kit& k)
       {
           Function* g {k.fn("keep", k.vd, {{"p", k.ptr(k.i32)}, {"n", k.i32}})};
           k.req(g, k.b.range_atom(AtomKind::OwnsRange, k.F(g, 0), k.F(g, 1), 0, k.at()));
           k.trusted(g);
           StructType* W {mk_w(k, false)};
           Function* f {k.fn("f", k.i32)};
           Var* v {arr(k, f, W, true)};
           Var* i {k.local(f, "i", k.i32)};
           Var* sv {k.local(f, "s", k.i32)};
           const Stmt* loop {
               k.whl(k.lt(k.v(i), N(k, "1")), {between(k, i, "1")}, {k.cl(k.sub(N(k, "1"), k.v(i)))},
                     k.blkc({k.asg(sv, cread(k, false, v, N(k, "0"), N(k, "0"), N(k, "0"))), inc(k, i)}))};
           f->body = k.blkc({k.decl(v, nullptr),
                             k.es(k.call(g, {cplace(k, false, v, N(k, "1"), N(k, "1"), N(k, "0")), N(k, "3")})),
                             k.decl(i, N(k, "0")), k.decl(sv, N(k, "0")), loop, k.ret(N(k, "0"))});
           k.done(f);
           k.fail_only("permission", loop->loc, 4U, 2U);
       });
}

// ---- slice 1g: a cell of an array of matrices (`c[e][e2][e3]`) and of a matrix member of an element (`v[e].m[e2][e3]`) read in a loop invariant or a measure ----
void define_three_dim_cell_in_loop_invariant_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto inc = [](Kit& k, Var* i)
    {
        return k.asg(i, k.add(k.v(i), k.num(k.i32, "1")));
    };
    auto between = [](Kit& k, Var* x, const char* hi)
    {
        return k.cl(k.land(k.ge(k.v(x), k.num(k.i32, "0")), k.le(k.v(x), k.num(k.i32, hi))));
    };
    // shape (i): int c[2][3][4]
    auto cube = [](Kit& k, Function* f, bool zero)
    {
        Var* c {f->new_local("c", e1e2f_cube(k, k.i32), k.at())};
        f->mark_address_taken(c);
        c->zero_filled = zero;
        return c;
    };
    auto cplace = [=](Kit& k, Var* c, const char* i, const Expr* j, const char* l)
    {
        return k.b.elem_addr(k.b.elem_addr(k.b.elem_addr(k.addr(c), N(k, i), k.at()), j, k.at()), N(k, l), k.at());
    };
    // int f(void) { int c[2][3][4] = {0}; c[1][2][3] = 7; int i = 0; while (i < 3) inv 0 <= i <= 3 && <claim> decreases <measure> { c[0][i][0] = 1; i++; } check(c[1][2][3] == 7); return 0; }
    // claim kinds: 0 `c[1][2][3] == 7` (a cell the loop does not write); 1 `c[1][2][3] == 8` (wrong at the entry); 2 `c[0][0][0] == 0` (the loop writes it: not preserved); 3 `c[1][3][0] == 0` (second index
    // outside); 4 `c[2][0][0] == 0` (first); 5 `c[1][2][4] == 0` (third); 6 as 0 with the measure `3 - i + (c[1][2][3] - 7)`
    struct Built
    {
        SrcLoc clause;
        SrcLoc read;    // the cell read in the clause (its bound and `uninitialized` rows are reported there)
        SrcLoc element; // shape (ii): the member address of the element (the element index's row is reported there)
        const Stmt* after;
    };
    const auto loop_with = [=](Kit& k, int claim, bool zero) -> Built
    {
        Function* f {k.fn("f", k.i32)};
        Var* c {cube(k, f, zero)};
        Var* i {k.local(f, "i", k.i32)};
        SrcLoc last;
        const auto rd = [&](const char* a, const char* b, const char* l)
        {
            const Expr* x {k.deref(cplace(k, c, a, N(k, b), l))};
            last = x->loc;
            return x;
        };
        const Expr* want {claim == 0   ? k.eq(rd("1", "2", "3"), N(k, "7"))
                          : claim == 1 ? k.eq(rd("1", "2", "3"), N(k, "8"))
                          : claim == 2 ? k.eq(rd("0", "0", "0"), N(k, "0"))
                          : claim == 3 ? k.eq(rd("1", "3", "0"), N(k, "0"))
                          : claim == 4 ? k.eq(rd("2", "0", "0"), N(k, "0"))
                          : claim == 5 ? k.eq(rd("1", "2", "4"), N(k, "0"))
                                       : k.eq(rd("1", "2", "3"), N(k, "7"))};
        const SrcLoc read_loc {last};
        const Clause cl {k.cl(want)};
        const Expr* measure {claim == 6 ? k.add(k.sub(N(k, "3"), k.v(i)), k.sub(rd("1", "2", "3"), N(k, "7")))
                                        : k.sub(N(k, "3"), k.v(i))};
        const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "3")), {between(k, i, "3"), cl}, {k.cl(measure)},
                                k.blkc({k.store(cplace(k, c, "0", k.v(i), "0"), N(k, "1")), inc(k, i)}))};
        const Stmt* after {claim == 0 || claim == 6 ? k.chk(k.eq(rd("1", "2", "3"), N(k, "7"))) : k.chk(k.yes())};
        f->body = k.blkc({k.decl(c, nullptr), k.store(cplace(k, c, "1", N(k, "2"), "3"), N(k, "7")),
                          k.decl(i, N(k, "0")), loop, after, k.ret(N(k, "0"))});
        k.done(f);
        return {cl.loc, read_loc, SrcLoc {}, after};
    };
    lc("e1e2f_cube_invariant_keeps_a_cell",
       "while (i < 3) inv c[1][2][3] == 7 { c[0][i][0] = 1; i++; } check(c[1][2][3] == 7): the loop does not write that cell, the invariant holds on entry and is preserved, and carries the value out",
       [=](Kit& k)
       {
           loop_with(k, 0, true);
       });
    lc("e1e2f_cube_measure_reads_a_cell",
       "the same loop with the measure 3 - i + (c[1][2][3] - 7): the measure reads a cell, the invariant gives its value, the measure decreases",
       [=](Kit& k)
       {
           loop_with(k, 6, true);
       });
    lc("e1e2f_cube_invariant_wrong_value_at_entry_fail",
       "the same with inv c[1][2][3] == 8: the invariant does not hold on entry",
       [=](Kit& k)
       {
           k.fail("invariant-entry", loop_with(k, 1, true).clause);
       });
    lc("e1e2f_cube_invariant_not_preserved_fail",
       "inv c[0][0][0] == 0 with a body that writes c[0][i][0] = 1 (i == 0 first): the invariant is not preserved by an iteration",
       [=](Kit& k)
       {
           k.fail("invariant-preserved", loop_with(k, 2, true).clause);
       });
    lc("e1e2f_cube_invariant_second_index_high_fail",
       "inv c[1][3][0] == 0: the second index is outside the matrix c[1] (out-of-bounds at the clause)",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", loop_with(k, 3, true).read, 2U, 0U, "whose second index may be outside");
       });
    lc("e1e2f_cube_invariant_first_index_high_fail",
       "inv c[2][0][0] == 0: the first index is outside the cube (out-of-bounds at the clause)",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", loop_with(k, 4, true).read, 2U, 0U, "whose first index may be outside");
       });
    lc("e1e2f_cube_invariant_third_index_high_fail",
       "inv c[1][2][4] == 0: the third index is outside the row c[1][2] (out-of-bounds at the clause)",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", loop_with(k, 5, true).read, 2U, 0U, "whose third index may be outside");
       });
    lc("e1e2f_cube_invariant_uninitialized_read_fail",
       "int c[2][3][4]; c[1][2][3] = 7; while (...) inv c[0][0][0] == 0 {...}: the cell c[0][0][0] was never written: uninitialized at the clause",
       [=](Kit& k)
       {
           k.fail_only("uninitialized", loop_with(k, 2, false).read, 2U, 0U);
       });
    // shape (ii): struct W { int n; int m[2][3]; } v[2] (or the matrix first)
    auto mk_w = [](Kit& k, bool first)
    {
        if (first)
        {
            return k.strukt("W", {{"m", e1e2f_wmatrix(k, k.i32)}, {"n", k.i32}});
        }
        return k.strukt("W", {{"n", k.i32}, {"m", e1e2f_wmatrix(k, k.i32)}});
    };
    // (a static: the case lambdas outlive this function)
    static SrcLoc member_loc;
    auto vplace = [N](Kit& k, bool first, Var* v, const char* i, const Expr* j, const char* l)
    {
        const Expr* mb {k.b.member_addr(k.b.elem_addr(k.addr(v), N(k, i), k.at()), first ? 0 : 1, k.at())};
        member_loc = mb->loc;
        return k.b.elem_addr(k.b.elem_addr(mb, j, k.at()), N(k, l), k.at());
    };
    // int f(void) { struct W v[2] = {0}; v[1].m[1][2] = 7; int i = 0; while (i < 2) inv 0 <= i <= 2 && <claim> decreases <measure> { v[0].m[i][0] = 1; i++; } check(v[1].m[1][2] == 7); return 0; }
    // claim kinds as above: 0 `v[1].m[1][2] == 7`; 1 `== 8`; 2 `v[0].m[0][0] == 0`; 3 `v[1].m[2][0] == 0` (the matrix's row index outside); 4 `v[2].m[0][0] == 0` (the element index);
    // 5 `v[1].m[1][3] == 0` (the cell index); 6 as 0 with a measure that reads the cell
    const auto wloop_with = [=](Kit& k, bool first, int claim, bool zero) -> Built
    {
        StructType* W {mk_w(k, first)};
        Function* f {k.fn("f", k.i32)};
        Var* v {f->new_local("v", k.prog.array_of(k.st(W), 2U), k.at())};
        f->mark_address_taken(v);
        v->zero_filled = zero;
        Var* i {k.local(f, "i", k.i32)};
        SrcLoc last;
        SrcLoc last_member;
        const auto rd = [&](const char* e, const char* j, const char* l)
        {
            const Expr* x {k.deref(vplace(k, first, v, e, N(k, j), l))};
            last = x->loc;
            last_member = member_loc;
            return x;
        };
        const Expr* want {claim == 0   ? k.eq(rd("1", "1", "2"), N(k, "7"))
                          : claim == 1 ? k.eq(rd("1", "1", "2"), N(k, "8"))
                          : claim == 2 ? k.eq(rd("0", "0", "0"), N(k, "0"))
                          : claim == 3 ? k.eq(rd("1", "2", "0"), N(k, "0"))
                          : claim == 4 ? k.eq(rd("2", "0", "0"), N(k, "0"))
                          : claim == 5 ? k.eq(rd("1", "1", "3"), N(k, "0"))
                                       : k.eq(rd("1", "1", "2"), N(k, "7"))};
        const SrcLoc read_loc {last};
        const SrcLoc elem_loc {last_member};
        const Clause cl {k.cl(want)};
        const Expr* measure {claim == 6 ? k.add(k.sub(N(k, "2"), k.v(i)), k.sub(rd("1", "1", "2"), N(k, "7")))
                                        : k.sub(N(k, "2"), k.v(i))};
        const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "2")), {between(k, i, "2"), cl}, {k.cl(measure)},
                                k.blkc({k.store(vplace(k, first, v, "0", k.v(i), "0"), N(k, "1")), inc(k, i)}))};
        const Stmt* after {claim == 0 || claim == 6 ? k.chk(k.eq(rd("1", "1", "2"), N(k, "7"))) : k.chk(k.yes())};
        f->body = k.blkc({k.decl(v, nullptr), k.store(vplace(k, first, v, "1", N(k, "1"), "2"), N(k, "7")),
                          k.decl(i, N(k, "0")), loop, after, k.ret(N(k, "0"))});
        k.done(f);
        return {cl.loc, read_loc, elem_loc, after};
    };
    lc("e1e2f_wmat_invariant_keeps_a_cell",
       "while (i < 2) inv v[1].m[1][2] == 7 { v[0].m[i][0] = 1; i++; } check(v[1].m[1][2] == 7): the loop does not write that cell, the invariant holds on entry and is preserved, and carries the value out",
       [=](Kit& k)
       {
           wloop_with(k, false, 0, true);
       });
    lc("e1e2f_wmat_first_invariant_keeps_a_cell", "the same with the matrix as the first member of W",
       [=](Kit& k)
       {
           wloop_with(k, true, 0, true);
       });
    lc("e1e2f_wmat_measure_reads_a_cell", "the same loop with a measure that reads v[1].m[1][2]",
       [=](Kit& k)
       {
           wloop_with(k, false, 6, true);
       });
    lc("e1e2f_wmat_invariant_wrong_value_at_entry_fail",
       "the same with inv v[1].m[1][2] == 8: the invariant does not hold on entry",
       [=](Kit& k)
       {
           k.fail("invariant-entry", wloop_with(k, false, 1, true).clause);
       });
    lc("e1e2f_wmat_first_invariant_wrong_value_at_entry_fail",
       "the same with the matrix first: inv == 8 does not hold on entry",
       [=](Kit& k)
       {
           k.fail("invariant-entry", wloop_with(k, true, 1, true).clause);
       });
    lc("e1e2f_wmat_invariant_not_preserved_fail",
       "inv v[0].m[0][0] == 0 with a body that writes v[0].m[i][0] = 1 (i == 0 first): the invariant is not preserved by an iteration",
       [=](Kit& k)
       {
           k.fail("invariant-preserved", wloop_with(k, false, 2, true).clause);
       });
    lc("e1e2f_wmat_invariant_row_index_high_fail",
       "inv v[1].m[2][0] == 0: the matrix member's row index is outside it (out-of-bounds at the clause)",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", wloop_with(k, false, 3, true).read, 2U, 0U, "whose first index may be outside");
       });
    lc("e1e2f_wmat_invariant_element_index_high_fail",
       "inv v[2].m[0][0] == 0: the element index is outside the array (out-of-bounds at the clause)",
       [=](Kit& k)
       {
           const Built b {wloop_with(k, false, 4, true)};
           // the element row fails on entry, and the loop's framing asserts (the cell v[2].m[0][0] is held by no place) fail too: a permission row before the loop and one at the back edge
           k.fail_only("out-of-bounds", b.element, 2U, 0U, "forms `&v[2]`");
           k.fail_only("permission", b.read, 2U, 0U, "which this loop does not hold");
       });
    lc("e1e2f_wmat_invariant_cell_index_high_fail",
       "inv v[1].m[1][3] == 0: the cell index is outside the row (out-of-bounds at the clause)",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", wloop_with(k, false, 5, true).read, 2U, 0U,
                       "whose second index may be outside");
       });
    lc("e1e2f_wmat_invariant_uninitialized_read_fail",
       "struct W v[2]; v[1].m[1][2] = 7; while (...) inv v[0].m[0][0] == 0 {...}: the cell v[0].m[0][0] was never written: uninitialized at the clause",
       [=](Kit& k)
       {
           k.fail_only("uninitialized", wloop_with(k, false, 2, false).read, 2U, 0U);
       });
    // ---- a pointer to a cell and the address of a cell in an invariant: the loop's array place frames `*q` (the leaf's cell receiver) and `&c[..]` is a value ----
    // int f(void) { int c[2][3][4] = {0}; c[1][2][3] = 7; int *q = &c[1][2][3]; int i = 0; while (i < 2) inv 0 <= i <= 2 && <claim> decreases 2 - i { c[0][i][0] = 1; i++; } check(*q == 7); return 0; }
    // claim 0: *q == 7 (q is a cell the loop does not write); 1: *q == 8 (wrong at the entry); 2: q == &c[1][2][3]; 3: q == &c[1][2][2] (wrong at the entry); 4: *q == 7 with the loop writing the cell q points to
    const auto through_q = [=](Kit& k, int claim) -> Built
    {
        Function* f {k.fn("f", k.i32)};
        Var* c {cube(k, f, true)};
        Var* q {k.local(f, "q", k.ptr(k.i32))};
        Var* i {k.local(f, "i", k.i32)};
        const Expr* qread {k.deref(k.v(q))};
        const Expr* want {claim == 0 || claim == 4 ? k.eq(qread, N(k, "7"))
                          : claim == 1             ? k.eq(qread, N(k, "8"))
                          : claim == 2             ? k.eq(k.v(q), cplace(k, c, "1", N(k, "2"), "3"))
                                                   : k.eq(k.v(q), cplace(k, c, "1", N(k, "2"), "2"))};
        const Clause cl {k.cl(want)};
        const Expr* target {claim == 4 ? cplace(k, c, "1", N(k, "2"), "3") : cplace(k, c, "0", k.v(i), "0")};
        const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "2")), {between(k, i, "2"), cl}, {k.cl(k.sub(N(k, "2"), k.v(i)))},
                                k.blkc({k.store(target, N(k, claim == 4 ? "9" : "1")), inc(k, i)}))};
        const Stmt* after {claim == 0   ? k.chk(k.eq(k.deref(k.v(q)), N(k, "7")))
                           : claim == 2 ? k.chk(k.eq(k.v(q), cplace(k, c, "1", N(k, "2"), "3")))
                                        : k.chk(k.yes())};
        f->body =
            k.blkc({k.decl(c, nullptr), k.store(cplace(k, c, "1", N(k, "2"), "3"), N(k, "7")),
                    k.decl(q, cplace(k, c, "1", N(k, "2"), "3")), k.decl(i, N(k, "0")), loop, after, k.ret(N(k, "0"))});
        k.done(f);
        return {cl.loc, SrcLoc {}, SrcLoc {}, after};
    };
    lc("e1e2f_cube_invariant_reads_through_a_pointer",
       "int *q = &c[1][2][3]; while (i < 2) inv *q == 7 { c[0][i][0] = 1; i++; } check(*q == 7): the array place frames the cell q points to, the loop does not write it, the value is carried out",
       [=](Kit& k)
       {
           through_q(k, 0);
       });
    lc("e1e2f_cube_invariant_pointer_wrong_value_at_entry_fail", "the same with inv *q == 8: does not hold on entry",
       [=](Kit& k)
       {
           k.fail("invariant-entry", through_q(k, 1).clause);
       });
    lc("e1e2f_cube_invariant_cell_address",
       "the same with inv q == &c[1][2][3]: the address of a cell is a value in an invariant, and holds",
       [=](Kit& k)
       {
           through_q(k, 2);
       });
    lc("e1e2f_cube_invariant_wrong_cell_address_fail",
       "the same with inv q == &c[1][2][2] (the neighbouring cell): does not hold on entry",
       [=](Kit& k)
       {
           k.fail("invariant-entry", through_q(k, 3).clause);
       });
    lc("e1e2f_cube_invariant_pointer_cell_written_fail",
       "inv *q == 7 with a body that writes c[1][2][3] = 9 (the cell q points to): the invariant is not preserved by an iteration",
       [=](Kit& k)
       {
           k.fail("invariant-preserved", through_q(k, 4).clause);
       });
    // the same through a pointer to a cell of an element's matrix member: int *q = &v[1].m[1][2];
    const auto wthrough_q = [=](Kit& k, int claim) -> Built
    {
        StructType* W {mk_w(k, false)};
        Function* f {k.fn("f", k.i32)};
        Var* v {f->new_local("v", k.prog.array_of(k.st(W), 2U), k.at())};
        f->mark_address_taken(v);
        v->zero_filled = true;
        Var* q {k.local(f, "q", k.ptr(k.i32))};
        Var* i {k.local(f, "i", k.i32)};
        const Expr* qread {k.deref(k.v(q))};
        const Expr* want {claim == 0 || claim == 4 ? k.eq(qread, N(k, "7")) : k.eq(qread, N(k, "8"))};
        const Clause cl {k.cl(want)};
        const Expr* target {claim == 4 ? vplace(k, false, v, "1", N(k, "1"), "2")
                                       : vplace(k, false, v, "0", k.v(i), "0")};
        const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "2")), {between(k, i, "2"), cl}, {k.cl(k.sub(N(k, "2"), k.v(i)))},
                                k.blkc({k.store(target, N(k, claim == 4 ? "9" : "1")), inc(k, i)}))};
        const Stmt* after {claim == 0 ? k.chk(k.eq(k.deref(k.v(q)), N(k, "7"))) : k.chk(k.yes())};
        f->body = k.blkc({k.decl(v, nullptr), k.store(vplace(k, false, v, "1", N(k, "1"), "2"), N(k, "7")),
                          k.decl(q, vplace(k, false, v, "1", N(k, "1"), "2")), k.decl(i, N(k, "0")), loop, after,
                          k.ret(N(k, "0"))});
        k.done(f);
        return {cl.loc, SrcLoc {}, SrcLoc {}, after};
    };
    lc("e1e2f_wmat_invariant_reads_through_a_pointer",
       "int *q = &v[1].m[1][2]; while (i < 2) inv *q == 7 { v[0].m[i][0] = 1; i++; } check(*q == 7): the array place of the matrix leaf frames the cell q points to, the loop does not write it",
       [=](Kit& k)
       {
           wthrough_q(k, 0);
       });
    lc("e1e2f_wmat_invariant_pointer_wrong_value_at_entry_fail", "the same with inv *q == 8: does not hold on entry",
       [=](Kit& k)
       {
           k.fail("invariant-entry", wthrough_q(k, 1).clause);
       });
    lc("e1e2f_wmat_invariant_pointer_cell_written_fail",
       "inv *q == 7 with a body that writes v[1].m[1][2] = 9 (the cell q points to): the invariant is not preserved by an iteration",
       [=](Kit& k)
       {
           k.fail("invariant-preserved", wthrough_q(k, 4).clause);
       });
}

// ---- slice 1h: the other cell types of a cube (each has its own `alloc_arr_mat_<t>_3_4` and `zero_arr_mat_<t>_3_4`) and of a matrix member: bool, an enumeration and a pointer ----
void define_three_dim_cell_type_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    // <cell> c[2][3][4] = {0}; check(<test>)  (<test> reads c[1][2][3]); with `vacuous` a check(false) follows the first check
    const auto typed = [=](Kit& k, const Type& cell, int test, bool vacuous) -> SrcLoc
    {
        Function* f {k.fn("f", k.vd)};
        Var* c {f->new_local("c", e1e2f_cube(k, cell), k.at())};
        f->mark_address_taken(c);
        c->zero_filled = true;
        const Expr* r {k.deref(k.b.elem_addr(
            k.b.elem_addr(k.b.elem_addr(k.addr(c), N(k, "1"), k.at()), N(k, "2"), k.at()), N(k, "3"), k.at()))};
        const Expr* cond {nullptr};
        if (cell.is_bool())
        {
            cond = test == 0 ? k.lnot(r) : r; // 0: the zero is false; 1: wrongly true
        }
        else if (cell.is_ptr())
        {
            cond = test == 0 ? k.eq(r, k.nul(cell)) : k.ne(r, k.nul(cell));
        }
        else
        {
            cond = k.eq(r, k.num(cell, test == 0 ? "0" : "1"));
        }
        const Stmt* c1 {k.chk(vacuous ? k.no() : cond)};
        f->body = vacuous ? k.blkc({k.decl(c, nullptr), k.chk(cond), c1}) : k.blkc({k.decl(c, nullptr), c1});
        k.done(f);
        return c1->loc;
    };
    lc("e1e2f_cube_bool_zero_fill", "bool c[2][3][4] = {0}: c[1][2][3] is false (the zero of a bool cell)",
       [=](Kit& k)
       {
           typed(k, k.bl, 0, false);
       });
    lc("e1e2f_cube_bool_zero_fill_wrong_fail", "bool c[2][3][4] = {0}: the check that c[1][2][3] is true fails",
       [=](Kit& k)
       {
           k.fail("check", typed(k, k.bl, 1, false));
       });
    lc("e1e2f_cube_bool_vacuity_fail",
       "bool c[2][3][4] = {0}: the contracts of alloc_arr_mat_bool_3_4 and zero_arr_mat_bool_3_4 are satisfiable",
       [=](Kit& k)
       {
           k.fail("check", typed(k, k.bl, 0, true));
       });
    lc("e1e2f_cube_pointer_zero_fill", "int *c[2][3][4] = {0}: c[1][2][3] is null (the zero of a pointer cell)",
       [=](Kit& k)
       {
           typed(k, k.ptr(k.i32), 0, false);
       });
    lc("e1e2f_cube_pointer_zero_fill_wrong_fail", "int *c[2][3][4] = {0}: the check that c[1][2][3] is not null fails",
       [=](Kit& k)
       {
           k.fail("check", typed(k, k.ptr(k.i32), 1, false));
       });
    lc("e1e2f_cube_pointer_vacuity_fail",
       "int *c[2][3][4] = {0}: the contracts of the pointer cell's trusted methods are satisfiable",
       [=](Kit& k)
       {
           k.fail("check", typed(k, k.ptr(k.i32), 0, true));
       });
    lc("e1e2f_cube_enum_zero_fill", "enum E c[2][3][4] = {0} (E { A = 0, B = 1 }): c[1][2][3] is 0",
       [=](Kit& k)
       {
           typed(k, k.en("E", 32, false, "0", "1"), 0, false);
       });
    lc("e1e2f_cube_enum_zero_fill_wrong_fail", "enum E c[2][3][4] = {0}: the check that c[1][2][3] is 1 fails",
       [=](Kit& k)
       {
           k.fail("check", typed(k, k.en("E", 32, false, "0", "1"), 1, false));
       });
    lc("e1e2f_cube_enum_vacuity_fail",
       "enum E c[2][3][4] = {0}: the contracts of the enumeration cell's trusted methods are satisfiable",
       [=](Kit& k)
       {
           k.fail("check", typed(k, k.en("E", 32, false, "0", "1"), 0, true));
       });
    // struct W { int n; <cell> m[2][3]; } v[2] = {0}; check(<test>)  (<test> reads v[1].m[1][2])
    const auto wtyped = [=](Kit& k, const Type& cell, int test) -> SrcLoc
    {
        StructType* W {k.strukt("W", {{"n", k.i32}, {"m", k.prog.array_of(k.prog.array_of(cell, 3U), 2U)}})};
        Function* f {k.fn("f", k.vd)};
        Var* v {f->new_local("v", k.prog.array_of(k.st(W), 2U), k.at())};
        f->mark_address_taken(v);
        v->zero_filled = true;
        const Expr* r {k.deref(k.b.elem_addr(
            k.b.elem_addr(k.b.member_addr(k.b.elem_addr(k.addr(v), N(k, "1"), k.at()), 1, k.at()), N(k, "1"), k.at()),
            N(k, "2"), k.at()))};
        const Expr* cond {nullptr};
        if (cell.is_bool())
        {
            cond = test == 0 ? k.lnot(r) : r;
        }
        else if (cell.is_ptr())
        {
            cond = test == 0 ? k.eq(r, k.nul(cell)) : k.ne(r, k.nul(cell));
        }
        else
        {
            cond = k.eq(r, k.num(cell, test == 0 ? "0" : "1"));
        }
        const Stmt* c1 {k.chk(cond)};
        f->body = k.blkc({k.decl(v, nullptr), c1});
        k.done(f);
        return c1->loc;
    };
    lc("e1e2f_wmat_bool_zero_fill", "struct W { int n; bool m[2][3]; } v[2] = {0}: v[1].m[1][2] is false",
       [=](Kit& k)
       {
           wtyped(k, k.bl, 0);
       });
    lc("e1e2f_wmat_bool_zero_fill_wrong_fail", "the same: the check that v[1].m[1][2] is true fails",
       [=](Kit& k)
       {
           k.fail("check", wtyped(k, k.bl, 1));
       });
    lc("e1e2f_wmat_pointer_zero_fill", "struct W { int n; int *m[2][3]; } v[2] = {0}: v[1].m[1][2] is null",
       [=](Kit& k)
       {
           wtyped(k, k.ptr(k.i32), 0);
       });
    lc("e1e2f_wmat_pointer_zero_fill_wrong_fail", "the same: the check that v[1].m[1][2] is not null fails",
       [=](Kit& k)
       {
           k.fail("check", wtyped(k, k.ptr(k.i32), 1));
       });
    lc("e1e2f_wmat_enum_zero_fill", "struct W { int n; enum E m[2][3]; } v[2] = {0}: v[1].m[1][2] is 0",
       [=](Kit& k)
       {
           wtyped(k, k.en("E", 32, false, "0", "1"), 0);
       });
    lc("e1e2f_wmat_enum_zero_fill_wrong_fail", "the same: the check that v[1].m[1][2] is 1 fails",
       [=](Kit& k)
       {
           k.fail("check", wtyped(k, k.en("E", 32, false, "0", "1"), 1));
       });
}

// ---- shape (ii), slice 1f-4: question 392's family for an array of structures with a matrix member: the matrix as the FIRST member, an unatomed pointer to the cell's type beside the object, the
// result of a call split against the cells, two atoms of each kind over two pointers to elements, a call with two `reads` atoms, a pointer member ----
void define_three_dim_wmat_family_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    // struct W { int n; int m[2][3]; } (the matrix is member 1) or, with `first`, struct W { int m[2][3]; int n; } (member 0)
    auto mk_w = [](Kit& k, bool first)
    {
        if (first)
        {
            return k.strukt("W", {{"m", e1e2f_wmatrix(k, k.i32)}, {"n", k.i32}});
        }
        return k.strukt("W", {{"n", k.i32}, {"m", e1e2f_wmatrix(k, k.i32)}});
    };
    auto arr = [](Kit& k, Function* f, StructType* W, const char* name, bool zero)
    {
        Var* v {f->new_local(name, k.prog.array_of(k.st(W), 2U), k.at())};
        f->mark_address_taken(v);
        v->zero_filled = zero;
        return v;
    };
    auto elem = [](Kit& k, Var* v, const char* i)
    {
        return k.b.elem_addr(k.addr(v), k.num(k.i32, i), k.at());
    };
    auto cell = [](Kit& k, bool first, Var* v, const char* i, const char* j, const char* l)
    {
        return k.b.elem_addr(
            k.b.elem_addr(k.b.member_addr(k.b.elem_addr(k.addr(v), k.num(k.i32, i), k.at()), first ? 0 : 1, k.at()),
                          k.num(k.i32, j), k.at()),
            k.num(k.i32, l), k.at());
    };
    // void f(int *q) { struct W v[2]; v[0].m[0][0] = 1; *q = 2; }   (q has no atom: the store through it is held by nothing)
    for (const bool first : {false, true})
    {
        lc(first ? "e1e2f_wmat_first_unatomed_q_write_fail" : "e1e2f_wmat_unatomed_q_write_fail",
           "f(q) with no atom on q, beside a local array of structures with a matrix member, writing *q: permission at the store (q may point anywhere; the array's cells are not it)",
           [=](Kit& k)
           {
               Function* f {k.fn("f", k.vd, {{"q", k.ptr(k.i32)}})};
               Var* v {arr(k, f, mk_w(k, first), "v", false)};
               const Stmt* w {k.store(k.pv(f, 0), N(k, "2"))};
               f->body = k.blkc({k.decl(v, nullptr), k.store(cell(k, first, v, "0", "0", "0"), N(k, "1")), w});
               k.done(f);
               k.fail("null-dereference", w->loc);
               k.fail("permission", w->loc);
           });
    }
    // int *pick(int *a, int *b, int c) requires(owns(*a) && owns(*b)) ensures(owns(*a) && owns(*b) && r == (c != 0 ? a : b)) trusted;
    // void f(int c) { struct W u[2], w[2]; u[1].m[1][1] = 1; w[1].m[1][1] = 1; int *r = pick(&u[1].m[1][1], &w[1].m[1][1], c); *r = 5; check(u[1].m[1][1] == 5 [|| w[1].m[1][1] == 5]); }
    const auto local_pick = [=](Kit& k, bool first, bool wrong) -> const Stmt*
    {
        auto atom = [&](Function* g, int param)
        {
            return k.b.atom(AtomKind::Owns, k.b.text(k.F(g, param), g->params[static_cast<size_t>(param)].name), param,
                            k.at());
        };
        Function* g {k.fn("pick", k.ptr(k.i32), {{"a", k.ptr(k.i32)}, {"b", k.ptr(k.i32)}, {"c", k.i32}})};
        k.req(g, k.land(atom(g, 0), atom(g, 1)));
        k.ens(g, k.land(k.land(atom(g, 0), atom(g, 1)),
                        k.eq(k.R(g), k.cond(k.ne(k.F(g, 2), N(k, "0")), k.F(g, 0), k.F(g, 1)))));
        k.trusted(g);
        StructType* W {mk_w(k, first)};
        Function* f {k.fn("f", k.vd, {{"c", k.i32}})};
        Var* u {arr(k, f, W, "u", false)};
        Var* w {arr(k, f, W, "w", false)};
        Var* r {k.local(f, "r", k.ptr(k.i32))};
        std::vector<const Stmt*> body {k.decl(u, nullptr), k.decl(w, nullptr)};
        for (Var* x : {u, w})
        {
            body.push_back(k.store(cell(k, first, x, "1", "1", "1"), N(k, "1")));
        }
        body.push_back(
            k.decl(r, k.call(g, {cell(k, first, u, "1", "1", "1"), cell(k, first, w, "1", "1", "1"), k.pv(f, 0)})));
        body.push_back(k.store(k.v(r), N(k, "5")));
        const Expr* is_u {k.eq(k.deref(cell(k, first, u, "1", "1", "1")), N(k, "5"))};
        const Stmt* chk {k.chk(wrong ? is_u : k.lor(is_u, k.eq(k.deref(cell(k, first, w, "1", "1", "1")), N(k, "5"))))};
        body.push_back(chk);
        f->body = k.blkc(body);
        k.done(f);
        // the result is split against the first CELL of each array's matrix and the scalar member's cell, never against the row slot `loc(member(v_X, <matrix>), 0)` (the first element's matrix
        // member's first row slot, a slot of a block that no cell field lives on)
        const int midx {first ? 0 : 1};
        const int nidx {first ? 1 : 0};
        k.text_checks.push_back(
            [midx, nidx](const std::string& vpr) -> std::string
            {
                // the distinct targets of the no-op splits `if (t__N == <form>) { }`, `X` standing for the array's variable (`v_u__3`): the form is matched whole
                const auto distinct = [&](const std::string& form)
                {
                    std::string re {"if \\(t__[0-9]+ == ("};
                    for (const char ch : form)
                    {
                        if (ch == 'X')
                        {
                            re += "v_[a-z]+__[0-9]+";
                        }
                        else if (ch == '(' || ch == ')')
                        {
                            re += std::string("\\") + ch;
                        }
                        else
                        {
                            re += ch;
                        }
                    }
                    re += ")\\) \\{ \\}";
                    const std::regex rx {re};
                    std::set<std::string> seen;
                    for (std::sregex_iterator it {vpr.begin(), vpr.end(), rx}, end; it != end; ++it)
                    {
                        seen.insert((*it)[1].str());
                    }
                    return seen.size();
                };
                const std::string m {std::to_string(midx)};
                const std::string n {std::to_string(nidx)};
                const size_t scalar {distinct("loc(member(X, " + n + "), 0)")};
                const size_t matrix {distinct("loc(member(loc(member(X, " + m + "), 0), 0), 0)")};
                const size_t slot {distinct("loc(member(X, " + m + "), 0)")};
                return scalar == 2U && matrix == 2U && slot == 0U
                           ? ""
                           : "expected two case splits against each array's scalar member (member " + n +
                                 "), two against the first cell of each matrix (member " + m +
                                 ") and none against a matrix row's slot, found " + std::to_string(scalar) + ", " +
                                 std::to_string(matrix) + " and " + std::to_string(slot);
            });
        return chk;
    };
    lc("e1e2f_wmat_local_pick",
       "r = pick(&u[1].m[1][1], &w[1].m[1][1], c) beside two local arrays of structures with a matrix member; *r = 5; one of them holds 5 (the result is split against each array's cells: a no-op branch, the write verifies)",
       [=](Kit& k)
       {
           local_pick(k, false, false);
       });
    lc("e1e2f_wmat_first_local_pick", "the same with the matrix as the first member of W",
       [=](Kit& k)
       {
           local_pick(k, true, false);
       });
    lc("e1e2f_wmat_local_pick_wrong_fail",
       "the same checking u[1].m[1][1] == 5 alone (r may be w's cell): the check fails",
       [=](Kit& k)
       {
           k.fail("check", local_pick(k, false, true)->loc);
       });
    lc("e1e2f_wmat_first_local_pick_wrong_fail", "the same with the matrix first: the check fails",
       [=](Kit& k)
       {
           k.fail("check", local_pick(k, true, true)->loc);
       });
    // ---- atoms over structure pointers: two atoms of each kind over two pointers to elements, a call with two `reads` atoms ----
    // int g(struct W *p, struct W *q) requires(reads(*p) && reads(*q)) ensures(reads(*p) && reads(*q) && result == p->m[1][2]);  declared, defined elsewhere
    // void f(void) { struct W v[2] = {0}; v[1].m[1][2] = 5; int r = g(&v[0], <&v[0] | &v[1]>); check(r == <0 | 5>); [v[1].m[1][2] = 1; check(v[1].m[1][2] == 1);] }
    const auto reads_call = [=](Kit& k, bool same, bool wrong, bool write_after) -> const Stmt*
    {
        StructType* W {mk_w(k, false)};
        Function* g {k.fn("g", k.i32, {{"p", k.ptr(k.st(W))}, {"q", k.ptr(k.st(W))}})};
        auto atom = [&](int which)
        {
            return k.b.atom(AtomKind::Reads, k.b.text(k.F(g, which), which == 0 ? "p" : "q"), which, k.at());
        };
        k.req(g, k.land(atom(0), atom(1)));
        const Expr* pm {k.deref(
            k.b.elem_addr(k.b.elem_addr(k.b.member_addr(k.b.text(k.F(g, 0), "p"), 1, k.at()), N(k, "1"), k.at()),
                          N(k, "2"), k.at()))};
        k.ens(g, k.land(k.land(atom(0), atom(1)), k.eq(k.R(g), pm)));
        k.trusted(g);
        Function* f {k.fn("f", k.vd)};
        Var* v {arr(k, f, W, "v", true)};
        Var* r {k.local(f, "r", k.i32)};
        std::vector<const Stmt*> body {k.decl(v, nullptr), k.store(cell(k, false, v, "0", "1", "2"), N(k, "5"))};
        body.push_back(k.decl(r, k.call(g, {elem(k, v, "0"), same ? elem(k, v, "0") : elem(k, v, "1")})));
        const Stmt* c {k.chk(k.eq(k.v(r), N(k, wrong ? "6" : "5")))};
        body.push_back(c);
        if (write_after)
        {
            // the borrow came back whole: the caller writes the cell the callee read, and reads its own write
            body.push_back(k.store(cell(k, false, v, "0", "1", "2"), N(k, "1")));
            body.push_back(k.chk(k.eq(k.deref(cell(k, false, v, "0", "1", "2")), N(k, "1"))));
        }
        f->body = k.blkc(body);
        k.done(f);
        return c;
    };
    lc("e1e2f_wmat_reads_reads_call",
       "g(&v[0], &v[0]) with two reads atoms over structures that have a matrix member, on the same element: the two fractions are borrowed and returned, the caller writes the cell afterwards",
       [=](Kit& k)
       {
           reads_call(k, true, false, true);
       });
    lc("e1e2f_wmat_reads_reads_call_two_elements",
       "g(&v[0], &v[1]) with two reads atoms over two elements: both borrowed and returned",
       [=](Kit& k)
       {
           reads_call(k, false, false, true);
       });
    lc("e1e2f_wmat_reads_reads_call_wrong_fail", "the same checking r == 6: the check fails",
       [=](Kit& k)
       {
           k.fail("check", reads_call(k, true, true, false)->loc);
       });
    // void h(struct W *p, struct W *q) requires(owns(*p) && owns(*q)) ensures(owns(*p) && owns(*q));  declared, defined elsewhere
    // void f(void) { struct W v[2] = {0}; h(&v[0], <&v[0] | &v[1]>); v[0].m[1][2] = 1; }
    const auto owns_call = [=](Kit& k, bool same) -> const Expr*
    {
        StructType* W {mk_w(k, false)};
        Function* g {k.fn("h", k.vd, {{"p", k.ptr(k.st(W))}, {"q", k.ptr(k.st(W))}})};
        auto atom = [&](int which)
        {
            return k.b.atom(AtomKind::Owns, k.b.text(k.F(g, which), which == 0 ? "p" : "q"), which, k.at());
        };
        k.req(g, k.land(atom(0), atom(1)));
        k.ens(g, k.land(atom(0), atom(1)));
        k.trusted(g);
        Function* f {k.fn("f", k.vd)};
        Var* v {arr(k, f, W, "v", true)};
        const Expr* callx {k.call(g, {elem(k, v, "0"), same ? elem(k, v, "0") : elem(k, v, "1")})};
        f->body = k.blkc({k.decl(v, nullptr), k.es(callx), k.store(cell(k, false, v, "0", "1", "2"), N(k, "1"))});
        k.done(f);
        return callx;
    };
    lc("e1e2f_wmat_owns_owns_call_two_elements",
       "h(&v[0], &v[1]) with two owns atoms over two elements: both given and returned, the caller writes afterwards",
       [=](Kit& k)
       {
           owns_call(k, false);
       });
    lc("e1e2f_wmat_owns_owns_call_same_element_fail",
       "h(&v[0], &v[0]) with two owns atoms over one element: the pairing row (the two places may be one object, once to own it) fails at the call",
       [=](Kit& k)
       {
           k.fail_only("permission", owns_call(k, true)->loc, 1U, 0U,
                       "twice, but one of the two places is to be owned");
       });
    // ---- a pointer member in the structure: struct W { int *p; int m[2][3]; } v[2] = {0} ----
    lc("e1e2f_wmat_pointer_member_zero_fill",
       "struct W { int *p; int m[2][3]; } v[2] = {0}: v[1].p is null and the matrix member's cells are zero (the pointer leaf and the matrix leaf side by side)",
       [=](Kit& k)
       {
           StructType* W {k.strukt("W", {{"p", k.ptr(k.i32)}, {"m", e1e2f_wmatrix(k, k.i32)}})};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W, "v", true)};
           const Expr* pr {k.deref(k.b.member_addr(elem(k, v, "1"), 0, k.at()))};
           f->body = k.blkc(
               {k.decl(v, nullptr),
                k.chk(k.land(k.eq(pr, k.nul(k.ptr(k.i32))),
                             k.eq(k.deref(k.b.elem_addr(
                                      k.b.elem_addr(k.b.member_addr(elem(k, v, "1"), 1, k.at()), N(k, "1"), k.at()),
                                      N(k, "2"), k.at())),
                                  N(k, "0"))))});
           k.done(f);
       });
    lc("e1e2f_wmat_pointer_member_wrong_fail", "the same: the check that v[1].p is not null fails",
       [=](Kit& k)
       {
           StructType* W {k.strukt("W", {{"p", k.ptr(k.i32)}, {"m", e1e2f_wmatrix(k, k.i32)}})};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W, "v", true)};
           const Stmt* c {k.chk(k.ne(k.deref(k.b.member_addr(elem(k, v, "1"), 0, k.at())), k.nul(k.ptr(k.i32))))};
           f->body = k.blkc({k.decl(v, nullptr), c});
           k.done(f);
           k.fail("check", c->loc);
       });
}

// ---- shape (ii), sequencing: every index and the member step are in the key of a cell of `v[e].m[e2][e3]` (record 0064 item 11) ----
void define_three_dim_wmat_sequencing_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto mk_w = [](Kit& k)
    {
        return k.strukt("W", {{"n", k.i32}, {"m", e1e2f_wmatrix(k, k.i32)}});
    };
    auto place = [](Kit& k, Var* v, const Expr* e, const Expr* j, const Expr* l)
    {
        return k.b.elem_addr(k.b.elem_addr(k.b.member_addr(k.b.elem_addr(k.addr(v), e, k.at()), 1, k.at()), j, k.at()),
                             l, k.at());
    };
    // void f(int i, int j, int l, int p, int q, int r) requires(...ranges) { struct W v[2] = {0}; v[<a>].m[<b>][<c>] = v[<d>].m[<e>][<f>]++; }   (a name i, j, l, p, q, r is a parameter, anything else a
    // constant); i and p range over [0, 1], j and q over [0, 1], l and r over [0, 2]
    const auto seq = [=](Kit& k, const char* a, const char* b, const char* cc, const char* d, const char* e,
                         const char* g) -> const Expr*
    {
        StructType* W {mk_w(k)};
        Function* f {
            k.fn("f", k.vd, {{"i", k.i32}, {"j", k.i32}, {"l", k.i32}, {"p", k.i32}, {"q", k.i32}, {"r", k.i32}})};
        k.req(f, k.land(k.land(k.land(k.range(k.F(f, 0), k.i32, "0", "1"), k.range(k.F(f, 1), k.i32, "0", "1")),
                               k.land(k.range(k.F(f, 2), k.i32, "0", "2"), k.range(k.F(f, 3), k.i32, "0", "1"))),
                        k.land(k.range(k.F(f, 4), k.i32, "0", "1"), k.range(k.F(f, 5), k.i32, "0", "2"))));
        Var* v {f->new_local("v", k.prog.array_of(k.st(W), 2U), k.at())};
        f->mark_address_taken(v);
        v->zero_filled = true;
        auto ix = [&](const char* t) -> const Expr*
        {
            const std::string x {t};
            const char* names[] {"i", "j", "l", "p", "q", "r"};
            for (int n {0}; n < 6; ++n)
            {
                if (x == names[n])
                {
                    return k.pv(f, n);
                }
            }
            return N(k, t);
        };
        const Expr* lhs {place(k, v, ix(a), ix(b), ix(cc))};
        const Expr* rhs {place(k, v, ix(d), ix(e), ix(g))};
        const Expr* inner {k.b.inc_dec_store_expr(rhs, true, true, k.at())};
        const Expr* outer {k.b.store_expr(lhs, inner, k.at())};
        f->body = k.blkc({k.decl(v, nullptr), k.es(outer)});
        k.done(f);
        return outer;
    };
    lc("e1e2f_wmat_seq_other_cell_index", "v[0].m[1][1] = v[0].m[1][2]++: two cells of one row are two objects",
       [=](Kit& k)
       {
           seq(k, "0", "1", "1", "0", "1", "2");
       });
    lc("e1e2f_wmat_seq_other_row_index",
       "v[0].m[0][1] = v[0].m[1][1]++: two cells of one column of one matrix member are two objects (a key that dropped the row index would reject it)",
       [=](Kit& k)
       {
           seq(k, "0", "0", "1", "0", "1", "1");
       });
    lc("e1e2f_wmat_seq_other_element",
       "v[0].m[1][1] = v[1].m[1][1]++: the same cell of two elements are two objects (a key that dropped the element index would reject it)",
       [=](Kit& k)
       {
           seq(k, "0", "1", "1", "1", "1", "1");
       });
    rc("e1e2f_wmat_rej_seq_same_cell", "unsequenced modification of",
       [=](Kit& k)
       {
           seq(k, "1", "1", "2", "1", "1", "2");
       });
    lc("e1e2f_wmat_seq_unknown_indexes_fail",
       "v[i].m[j][l] = v[p].m[q][r]++ with the indexes unknown: the two cells may be one: unsequenced at the later access",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", seq(k, "i", "j", "l", "p", "q", "r")->loc, 1U, 0U);
       });
    lc("e1e2f_wmat_seq_only_the_cell_index_known_fail",
       "v[i].m[j][2] = v[p].m[q][2]++ with the element and row indexes unknown: the cells may be one: unsequenced",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", seq(k, "i", "j", "2", "p", "q", "2")->loc, 1U, 0U);
       });
    lc("e1e2f_wmat_seq_n_and_a_cell",
       "v[0].n = v[0].m[1][1]++: the element's scalar member and a cell of its matrix member are two objects",
       [=](Kit& k)
       {
           StructType* W {mk_w(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {f->new_local("v", k.prog.array_of(k.st(W), 2U), k.at())};
           f->mark_address_taken(v);
           v->zero_filled = true;
           const Expr* inner {k.b.inc_dec_store_expr(place(k, v, N(k, "0"), N(k, "1"), N(k, "1")), true, true, k.at())};
           const Expr* outer {
               k.b.store_expr(k.b.member_addr(k.b.elem_addr(k.addr(v), N(k, "0"), k.at()), 0, k.at()), inner, k.at())};
           f->body = k.blkc({k.decl(v, nullptr), k.es(outer)});
           k.done(f);
       });
}

// ---- shape (ii): the forms that stay refused beside the admitted ones (the address of a row or of a matrix member as a value; a row parameter of another row type) ----
void define_three_dim_wmat_use_refusals()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto mk_w = [](Kit& k)
    {
        return k.strukt("W", {{"n", k.i32}, {"m", e1e2f_wmatrix(k, k.i32)}});
    };
    auto arr = [](Kit& k, Function* f, StructType* W)
    {
        Var* v {f->new_local("v", k.prog.array_of(k.st(W), 2U), k.at())};
        f->mark_address_taken(v);
        v->zero_filled = true;
        return v;
    };
    auto mrow = [=](Kit& k, Var* v, const char* i, const char* j)
    {
        return k.b.elem_addr(k.b.member_addr(k.b.elem_addr(k.addr(v), N(k, i), k.at()), 1, k.at()), N(k, j), k.at());
    };
    // int (*q)[3] = &v[1].m[1];  the address of a row as a value stored in a local (a pointer to an array type: M8)
    rc("e1e2f_rej_wmat_row_address_in_a_local",
       "a pointer to an array is the type of a row parameter and of nothing else",
       [=](Kit& k)
       {
           StructType* W {mk_w(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W)};
           Var* q {k.local(f, "q", k.ptr(e1e2f_wrow(k, k.i32)))};
           f->body = k.blkc({k.decl(v, nullptr), k.decl(q, mrow(k, v, "1", "1"))});
           k.done(f);
       });
    // void rd(int (*a)[4], int n);  rd(v[1].m, 2);  a matrix member of rows of 3 given to a parameter whose row has 4 cells
    rc("e1e2f_rej_wmat_matrix_to_a_row_parameter_of_another_row_type",
       "a pointer to an array is the type of a row parameter and of nothing else",
       [=](Kit& k)
       {
           StructType* W {mk_w(k)};
           Function* g {k.fn("rd", k.vd, {{"a", k.ptr(k.prog.array_of(k.i32, 4U))}, {"n", k.i32}})};
           k.req(g, k.b.range_atom(AtomKind::ReadsRange, k.b.text(k.F(g, 0), "a"), k.F(g, 1), 0, k.at()));
           k.trusted(g);
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W)};
           f->body = k.blkc({k.decl(v, nullptr), k.es(k.call(g, {mrow(k, v, "1", "0"), N(k, "2")}))});
           k.done(f);
       });
    // int *q = v[1].m[1];  the row decays only through its own element address; the row's address itself is no `int *`
    rc("e1e2f_rej_wmat_row_address_as_an_int_pointer",
       "a pointer to an array is the type of a row parameter and of nothing else",
       [=](Kit& k)
       {
           StructType* W {mk_w(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W)};
           Var* q {k.local(f, "q", k.ptr(k.i32))};
           f->body = k.blkc({k.decl(v, nullptr), k.decl(q, mrow(k, v, "1", "1"))});
           k.done(f);
       });
}

// ---- decision 0064 item 13, "Three dimensions" (slice 2a): a MATRIX-ROW PARAMETER in code ----
// int[3] and int[2][3]: the row and the matrix a matrix-row parameter `int (*a)[2][3]` points to
Type e1e2f_mp_row(Kit& k)
{
    return k.prog.array_of(k.i32, 3U);
}
Type e1e2f_mp_matrix(Kit& k)
{
    return k.prog.array_of(e1e2f_mp_row(k), 2U);
}
void define_three_dim_matrix_parameter_code_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto mptr = [](Kit& k)
    {
        return k.ptr(e1e2f_mp_matrix(k));
    };
    // the address of a[i][j][l] of the parameter `a` (its own copy)
    auto place = [=](Kit& k, Function* f, const Expr* i, const Expr* j, const Expr* l)
    {
        const Expr* m {k.b.elem_addr(k.pv(f, 0), i, k.at())};
        const Expr* r {k.b.elem_addr(m, j, k.at())};
        return k.b.elem_addr(r, l, k.at());
    };
    // void g(int (*b)[2][3]);  (declared, no contract)
    auto callee = [=](Kit& k)
    {
        Function* g {k.fn("g", k.vd, {{"b", mptr(k)}})};
        k.trusted(g);
        return g;
    };
    lc("e1e2f_mp_unused", "void f(int (*a)[2][3]) {}: the parameter is accepted",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}})};
           f->body = k.blk({});
           k.done(f);
       });
    lc("e1e2f_mp_forwarded_whole",
       "void f(int (*a)[2][3]) { g(a); }: a matrix-row parameter given whole to a parameter of the same type; nothing is held through `a`, so the use fails its liveness row",
       [=](Kit& k)
       {
           Function* g {callee(k)};
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}})};
           const Expr* arg {k.pv(f, 0)};
           f->body = k.blk({k.es(k.call(g, {arg}))});
           k.done(f);
           k.fail("lifetime", arg->loc);
       });
    lc("e1e2f_mp_cube_passed",
       "int c[2][2][3]; g(c): the address of the cube's matrix 0 is the whole argument; the call needs nothing of it",
       [=](Kit& k)
       {
           Function* g {callee(k)};
           Function* f {k.fn("f", k.vd)};
           Var* c {f->new_local("c", k.prog.array_of(e1e2f_mp_matrix(k), 2U), k.at())};
           f->mark_address_taken(c);
           c->zero_filled = true;
           f->body = k.blkc({k.decl(c, nullptr), k.es(k.call(g, {k.b.elem_addr(k.addr(c), N(k, "0"), k.at())}))});
           k.done(f);
       });
    lc("e1e2f_mp_write_without_atom_fail",
       "void f(int (*a)[2][3]) { a[1][1][2] = 3; } with no atom on `a`: null-dereference, lifetime, the three bounds, the cell's permission",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}})};
           const Stmt* w {k.store(place(k, f, N(k, "1"), N(k, "1"), N(k, "2")), N(k, "3"))};
           f->body = k.blk({w});
           k.done(f);
           k.fail("null-dereference", w->loc);
           k.fail("lifetime", w->loc);
           k.rows("out-of-bounds", w->loc, 3U);
           k.rows("permission", w->loc, 1U);
       });
    lc("e1e2f_mp_read_without_atom_fail",
       "int f(int (*a)[2][3], int i, int j, int l) { return a[i][j][l]; } with no atom on `a`: null-dereference, lifetime, the three bounds, the cell's permission",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", mptr(k)}, {"i", k.i32}, {"j", k.i32}, {"l", k.i32}})};
           const Expr* rd {k.deref(place(k, f, k.pv(f, 1), k.pv(f, 2), k.pv(f, 3)))};
           f->body = k.blk({k.ret(rd)});
           k.done(f);
           k.fail("null-dereference", rd->loc);
           k.fail("lifetime", rd->loc);
           k.rows("out-of-bounds", rd->loc, 3U);
           k.rows("permission", rd->loc, 1U);
           k.rows("uninitialized", rd->loc, 1U);
       });
    lc("e1e2f_mp_address_formed_fail",
       "int *q = &a[1][1][2]; with no atom on `a`: the pointer may be null, its block ended, the matrix slot 1 outside the block, the matrix's and the row's lengths unknown",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}})};
           Var* q {k.local(f, "q", k.ptr(k.i32))};
           // the rows of `a` (null, lifetime, the first bound) are the first element node's, at its own position
           const Expr* m {k.b.elem_addr(k.pv(f, 0), N(k, "1"), k.at())};
           const Expr* r {k.b.elem_addr(m, N(k, "1"), k.at())};
           const Expr* ad {k.b.elem_addr(r, N(k, "2"), k.at())};
           f->body = k.blkc({k.decl(q, ad)});
           k.done(f);
           k.fail("null-dereference", m->loc);
           k.fail("lifetime", m->loc);
           k.rows("out-of-bounds", ad->loc, 3U);
       });
    rc("e1e2f_rej_mp_cube_to_a_row_parameter", "argument 1 of 'g'",
       [=](Kit& k)
       {
           // void g(int (*b)[3]);  int c[2][2][3]; g(c): the cube decays to a pointer to a MATRIX, not to a row
           Function* g {k.fn("g", k.vd, {{"b", k.ptr(e1e2f_mp_row(k))}})};
           k.trusted(g);
           Function* f {k.fn("f", k.vd)};
           Var* c {f->new_local("c", k.prog.array_of(e1e2f_mp_matrix(k), 2U), k.at())};
           f->mark_address_taken(c);
           f->body = k.blkc({k.decl(c, nullptr), k.es(k.call(g, {k.b.elem_addr(k.addr(c), N(k, "0"), k.at())}))});
           k.done(f);
       });
    rc("e1e2f_rej_mp_pure_parameter", "is a pointer to a row (decision 0064 item 14",
       [=](Kit& k)
       {
           // a `pure` function with a matrix-row parameter
           Function* f {k.fn("f", k.i32, {{"a", mptr(k)}})};
           f->pure = true;
           f->pure_body = N(k, "0");
           f->body = k.blk({k.ret(N(k, "0"))});
           k.done(f);
       });
    rc("e1e2f_rej_mp_pointer_to_matrix_local", "a pointer to int[3][2]",
       [=](Kit& k)
       {
           // int (*q)[2][3]; as a local: a pointer to an array is the type of a row parameter and of nothing else
           Function* f {k.fn("f", k.vd)};
           Var* q {k.local(f, "q", mptr(k))};
           f->body = k.blkc({k.decl(q, nullptr)});
           k.done(f);
       });
}

// ---- decision 0064 item 13, "Three dimensions" (slice 2b): the contract read `a[e][e2][e3]` of a matrix-row parameter ----
void define_three_dim_matrix_parameter_contract_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto mptr = [](Kit& k)
    {
        return k.ptr(e1e2f_mp_matrix(k));
    };
    // the read `a[i][j][l]` of the formal `a` in a contract
    auto cread = [=](Kit& k, Function* f, const char* i, const char* j, const char* l)
    {
        const Expr* m {k.b.elem_addr(k.F(f, 0), N(k, i), k.at())};
        const Expr* r {k.b.elem_addr(m, N(k, j), k.at())};
        return k.deref(k.b.elem_addr(r, N(k, l), k.at()));
    };
    // the distinct ghost names `hv_e<n>_pre` of the well-formedness method's formals
    auto ghosts = [](const std::string& vpr)
    {
        std::set<std::string> out;
        for (size_t at {vpr.find("hv_e")}; at != std::string::npos; at = vpr.find("hv_e", at + 1U))
        {
            size_t end {at + 4U};
            while (end < vpr.size() && std::isdigit(static_cast<unsigned char>(vpr[end])) != 0)
            {
                ++end;
            }
            out.insert(vpr.substr(at, end - at));
        }
        return out.size();
    };
    // void f(int (*a)[2][3]) requires(a[0][0][0] == 3 && a[1][0][0] == 4 && a[0][1][0] == 5 && a[0][0][1] == 6 && a[0][0][0] == 3) { }: four distinct cells, each differing from a[0][0][0] in
    // exactly one index, and the first read twice
    lc("e1e2f_mp_contract_reads_keys",
       "requires a[0][0][0] == 3 && a[1][0][0] == 4 && a[0][1][0] == 5 && a[0][0][1] == 6 && a[0][0][0] == 3 with no atom: four cells that differ in one index each are four keys (the first and the second index are part of the row's key, the third is the element's), the repeat is the first one's key: four ghosts; the first unframed read is the permission error",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}})};
           const Expr* r0 {cread(k, f, "0", "0", "0")};
           const Expr* r1 {cread(k, f, "1", "0", "0")};
           const Expr* r2 {cread(k, f, "0", "1", "0")};
           const Expr* r3 {cread(k, f, "0", "0", "1")};
           const Expr* r4 {cread(k, f, "0", "0", "0")};
           k.req(f, k.land(k.land(k.land(k.eq(r0, N(k, "3")), k.eq(r1, N(k, "4"))),
                                  k.land(k.eq(r2, N(k, "5")), k.eq(r3, N(k, "6")))),
                           k.eq(r4, N(k, "3"))));
           f->body = k.blk({});
           k.done(f);
           k.fail("permission", r0->loc);
           k.rows("permission", r1->loc, 1U);
           k.rows("permission", r2->loc, 1U);
           k.rows("permission", r3->loc, 1U);
           k.rows("permission", r4->loc, 1U);
           k.text_checks.push_back(
               [=](const std::string& vpr) -> std::string
               {
                   const size_t n {ghosts(vpr)};
                   return n == 4U
                              ? ""
                              : "the ghosts of the five reads: expected 4 (one per cell), found " + std::to_string(n);
               });
       });
    lc("e1e2f_mp_contract_reads_ensures_old_decreases",
       "a[1][1][2] in a requires, an ensures, under old and in a decreases: each is a contract read, each its own row",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", mptr(k)}})};
           const Expr* q {cread(k, f, "1", "1", "2")};
           const Expr* e {cread(k, f, "1", "1", "2")};
           const Expr* o {k.old(cread(k, f, "1", "1", "2"))};
           const Expr* d {cread(k, f, "1", "1", "2")};
           k.req(f, k.ge(q, N(k, "0")));
           k.ens(f, k.land(k.eq(k.R(f), e), k.eq(o, N(k, "0"))));
           k.dec(f, d);
           f->body = k.blk({k.ret(N(k, "0"))});
           k.done(f);
           k.fail("permission", q->loc);
       });
    rc("e1e2f_rej_mp_contract_row_read", "an array has no value",
       [=](Kit& k)
       {
           // void f(int (*a)[2][3]) requires(a[0][1] == a[0][1]): the read of a ROW (an array) in a contract
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}})};
           const Expr* m {k.b.elem_addr(k.F(f, 0), N(k, "0"), k.at())};
           k.req(f, k.eq(k.deref(k.b.elem_addr(m, N(k, "1"), k.at())), k.deref(k.b.elem_addr(m, N(k, "1"), k.at()))));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e1e2f_rej_mp_contract_matrix_read", "an array has no value",
       [=](Kit& k)
       {
           // void f(int (*a)[2][3]) requires(a[0] == a[0]): the read of a MATRIX in a contract
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}})};
           k.req(f, k.eq(k.deref(k.b.elem_addr(k.F(f, 0), N(k, "0"), k.at())),
                         k.deref(k.b.elem_addr(k.F(f, 0), N(k, "0"), k.at()))));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e1e2f_rej_mp_contract_row_address",
       "the address of an array element in a contract is a read only as the operand",
       [=](Kit& k)
       {
           // void f(int (*a)[2][3]) requires(&a[1][0][2] != 0): an element address as a value in a contract
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}})};
           const Expr* m {k.b.elem_addr(k.F(f, 0), N(k, "1"), k.at())};
           const Expr* r {k.b.elem_addr(m, N(k, "0"), k.at())};
           k.req(f, k.ne(k.b.elem_addr(r, N(k, "2"), k.at()), k.nul(k.ptr(k.i32))));
           f->body = k.blk({});
           k.done(f);
       });
}

// ---- decision 0064 item 13, "Three dimensions" (slice 2c): `owns_range(a, n)` and `reads_range(a, n)` over the MATRICES of a matrix-row parameter ----
void define_three_dim_matrix_parameter_range_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto mptr = [](Kit& k)
    {
        return k.ptr(e1e2f_mp_matrix(k));
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto RO = [=](Kit& k, Function* f, int amount)
    {
        return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), amount, k.at());
    };
    auto RR = [=](Kit& k, Function* f, int amount)
    {
        return k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), amount, k.at());
    };
    // the cell a[i][j][l] of the parameter's own copy (code)
    auto code_cell = [=](Kit& k, Function* f, const Expr* i, const Expr* j, const Expr* l)
    {
        const Expr* m {k.b.elem_addr(k.pv(f, 0), i, k.at())};
        const Expr* r {k.b.elem_addr(m, j, k.at())};
        return k.b.elem_addr(r, l, k.at());
    };
    // int f(int (*a)[2][3], int n) requires(owns_range(a, n) && n > <rows>) ensures(owns_range(a, n) && r == <want>) { a[<i>][<j>][<l>] = 7; return a[<i>][<j>][<l>]; }
    struct WR
    {
        const Stmt* store {nullptr};
        const Stmt* ret {nullptr};
    };
    const auto write_read = [=](Kit& k, const char* i, const char* j, const char* l, const char* rows, const char* want,
                                bool reads) -> WR
    {
        Function* f {k.fn("f", k.i32, {{"a", mptr(k)}, {"n", k.i32}})};
        k.req(f, k.land(reads ? RR(k, f, 0) : RO(k, f, 0), k.gt(fx(k, f, 1), N(k, rows))));
        k.ens(f, k.land(reads ? RR(k, f, 0) : RO(k, f, 0), k.eq(k.R(f), N(k, want))));
        WR out;
        out.store = k.store(code_cell(k, f, N(k, i), N(k, j), N(k, l)), N(k, "7"));
        out.ret = k.ret(k.deref(code_cell(k, f, N(k, i), N(k, j), N(k, l))));
        f->body = k.blkc({out.store, out.ret});
        k.done(f);
        return out;
    };
    lc("e1e2f_mprange_write_read",
       "int f(int (*a)[2][3], int n) requires(owns_range(a, n) && n > 1) ensures(owns_range(a, n) && r == 7) { a[1][1][2] = 7; return a[1][1][2]; }: the cell is held, written, read, and returned with the range",
       [=](Kit& k)
       {
           write_read(k, "1", "1", "2", "1", "7", false);
       });
    lc("e1e2f_mprange_wrong_postcondition_fail", "the same ensuring r == 8: the postcondition at the return",
       [=](Kit& k)
       {
           const WR w {write_read(k, "1", "1", "2", "1", "8", false)};
           k.fail("postcondition", w.ret->loc);
       });
    // int rd2(int (*b)[2][3], int m) requires(<kind>(b, m)) ensures(<kind>(b, m)); int f(void) { int c[2][2][3] = {0}; return rd2(c, 2) + rd2(c, 2); }  (the callee's atom read or owned)
    const auto two_calls = [=](Kit& k, bool owns) -> SrcLoc
    {
        Function* g {k.fn("rd2", k.i32, {{"b", mptr(k)}, {"m", k.i32}})};
        k.req(g, owns ? RO(k, g, 0) : RR(k, g, 0));
        k.ens(g, owns ? RO(k, g, 0) : RR(k, g, 0));
        k.trusted(g);
        Function* f {k.fn("f", k.i32)};
        Var* c {f->new_local("c", k.prog.array_of(e1e2f_mp_matrix(k), 2U), k.at())};
        f->mark_address_taken(c);
        c->zero_filled = true;
        const Expr* c1 {k.call(g, {k.b.elem_addr(k.addr(c), N(k, "0"), k.at()), N(k, "2")})};
        const Expr* c2 {k.call(g, {k.b.elem_addr(k.addr(c), N(k, "0"), k.at()), N(k, "2")})};
        const Expr* sum {k.add(k.cv(k.i64, c1), k.cv(k.i64, c2))};
        const Stmt* st {k.es(sum)};
        f->body = k.blkc({k.decl(c, nullptr), st, k.ret(N(k, "0"))});
        k.done(f);
        return c2->loc;
    };
    lc("e1e2f_mprange_two_reads_calls_in_one_expression",
       "rd2(c, 2) + rd2(c, 2) with a callee that only reads the two matrices: two reads of one range may meet, nothing is unsequenced",
       [=](Kit& k)
       {
           two_calls(k, false);
       });
    lc("e1e2f_mprange_two_owns_calls_in_one_expression_fail",
       "wr2(c, 2) + wr2(c, 2) with a callee that owns the two matrices: both calls write the same cells in one expression (unsequenced, the slot row of the two ranges over matrices)",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", two_calls(k, true), 1U, 0U);
       });

    // ---- what slice 2c does not build, refused by check.cpp (rejection cases), and question 392's family where it is built ----
    rc("e1e2f_rej_mprange_marker", "carries `ref_to_uninit`, `must_init` or `not_invalidating`",
       [=](Kit& k)
       {
           // a marker on a matrix-row parameter
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}})};
           f->params[0].init = InitMarker::RefToUninit;
           k.req(f, RO(k, f, 0));
           k.ens(f, RO(k, f, 0));
           f->body = k.blk({});
           k.done(f);
       });
    // question 397: a range atom under a guard over the matrices of a row parameter, or over structures with a matrix member (the encoder rejects it first as unsupported_annotation: check.cpp's backstop, by type)
    rc("e1e2f_rej_mprange_guarded",
       "a range permission atom under a guard (`||` or `?:`) over the matrices of a row parameter",
       [=](Kit& k)
       {
           // void f(int (*a)[2][3], int n) requires(n == 0 || owns_range(a, n)) ensures(n == 0 || owns_range(a, n))
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}})};
           k.req(f, k.lor(k.eq(k.F(f, 1), N(k, "0")), RO(k, f, 0)));
           k.ens(f, k.lor(k.eq(k.F(f, 1), N(k, "0")), RO(k, f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e1e2f_rej_mprange_guarded_reads_range",
       "a range permission atom under a guard (`||` or `?:`) over the matrices of a row parameter",
       [=](Kit& k)
       {
           // void f(int (*a)[2][3], int n) requires(n == 0 || reads_range(a, n)) ensures(n == 0 || reads_range(a, n))
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}})};
           k.req(f, k.lor(k.eq(k.F(f, 1), N(k, "0")), RR(k, f, 0)));
           k.ens(f, k.lor(k.eq(k.F(f, 1), N(k, "0")), RR(k, f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e1e2f_rej_mprange_guarded_in_an_arm_of_a_conditional",
       "a range permission atom under a guard (`||` or `?:`) over the matrices of a row parameter",
       [=](Kit& k)
       {
           // void f(int (*a)[2][3], int n) requires(n == 0 ? true : owns_range(a, n)) ensures(n == 0 ? true : owns_range(a, n))
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}})};
           k.req(f, k.cond(k.eq(k.F(f, 1), N(k, "0")), k.yes(), RO(k, f, 0)));
           k.ens(f, k.cond(k.eq(k.F(f, 1), N(k, "0")), k.yes(), RO(k, f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e1e2f_rej_mprange_guarded_over_structures_with_a_matrix_member",
       "a range permission atom under a guard (`||` or `?:`) over the matrices of a row parameter or over structures with a matrix member",
       [=](Kit& k)
       {
           // struct W { int n; int m[2][3]; }; void f(struct W *p, int z, int n) requires(z == 0 || owns_range(p, n))
           StructType* W {k.strukt("W", {{"n", k.i32}, {"m", k.prog.array_of(k.prog.array_of(k.i32, 3U), 2U)}})};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(W))}, {"n", k.i32}, {"z", k.i32}})};
           const Expr* atom {k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at())};
           k.req(f, k.lor(k.eq(k.F(f, 2), N(k, "0")), atom));
           f->body = k.blk({});
           k.done(f);
       });
    // question 392's family: an unatomed pointer beside the range (no atom names it, so no pair is formed): `q` is no cell of the matrices, and a write through it needs a permission nothing gives (the null row and the permission row both fail)
    lc("e1e2f_mprange_unatomed_q_write_fail",
       "void f(int (*a)[2][3], int n, int *q) requires(owns_range(a, n)) ensures(owns_range(a, n)) { *q = 1; }: q is held by no atom: the write fails (null-dereference and permission), whatever q may point at",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}, {"q", k.ptr(k.i32)}})};
           k.req(f, RO(k, f, 0));
           k.ens(f, RO(k, f, 0));
           const Stmt* w {k.store(k.pv(f, 2), N(k, "1"))};
           f->body = k.blk({w});
           k.done(f);
           k.fail("null-dereference", w->loc);
           k.fail("permission", w->loc);
       });
    lc("e1e2f_mprange_unatomed_q_beside_the_range_unused",
       "the same with `q` unused beside a write to a cell of the range: the range's cells are held, nothing else is touched",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}, {"q", k.ptr(k.i32)}})};
           k.req(f, k.land(RO(k, f, 0), k.gt(fx(k, f, 1), N(k, "1"))));
           k.ens(f, RO(k, f, 0));
           f->body = k.blk({k.store(code_cell(k, f, N(k, "1"), N(k, "1"), N(k, "2")), N(k, "7"))});
           k.done(f);
       });
    // ---- slice 2f (question 367): the tie of a matrix-row parameter's contract element across the two states, every index in the key ----
    // int f(int (*a)[2][3], int n) requires(<kind>(a, n) && n > 1 && a[<r>] != 0) ensures(<kind>(a, n) && r == 10 / a[<e>]) { return 10 / a[<r>]; } with <r> and <e> three constant indexes
    const auto ltie = [=](Kit& k, bool owns, const std::array<const char*, 3>& rd,
                          const std::array<const char*, 3>& en) -> const Expr*
    {
        Function* f {k.fn("f", k.i32, {{"a", mptr(k)}, {"n", k.i32}})};
        const AtomKind kind {owns ? AtomKind::OwnsRange : AtomKind::ReadsRange};
        auto crd = [&](const std::array<const char*, 3>& ix)
        {
            const Expr* m {k.b.elem_addr(fx(k, f, 0), N(k, ix[0]), k.at())};
            const Expr* r {k.b.elem_addr(m, N(k, ix[1]), k.at())};
            return k.deref(k.b.elem_addr(r, N(k, ix[2]), k.at()));
        };
        k.req(f, k.land(k.land(k.b.range_atom(kind, fx(k, f, 0), fx(k, f, 1), 0, k.at()), k.gt(fx(k, f, 1), N(k, "1"))),
                        k.ne(crd(rd), N(k, "0"))));
        const bool same {std::string(rd[0]) == en[0] && std::string(rd[1]) == en[1] && std::string(rd[2]) == en[2]};
        const Expr* d {k.div(N(k, "10"), crd(en))};
        const Expr* post {same ? k.eq(k.R(f), d) : k.land(k.eq(k.R(f), k.div(N(k, "10"), crd(rd))), k.eq(d, d))};
        k.ens(f, k.land(k.b.range_atom(kind, fx(k, f, 0), fx(k, f, 1), 0, k.at()), post));
        f->body = k.blk({k.ret(k.div(N(k, "10"), k.deref(code_cell(k, f, N(k, rd[0]), N(k, rd[1]), N(k, rd[2])))))});
        k.done(f);
        return d;
    };
    lc("e1e2f_mprange_wf_tie_reads",
       "requires reads_range(a, n) && a[0][1][2] != 0, ensures r == 10 / a[0][1][2]: the exit ghost equals its entry ghost under the reads site (the tie), so the division is by a nonzero",
       [=](Kit& k)
       {
           ltie(k, false, {"0", "1", "2"}, {"0", "1", "2"});
       });
    lc("e1e2f_mprange_wf_tie_owns_fail",
       "the same under owns_range: the function may write the cell, no tie, the ensures' division is not proved (division-by-zero at the ensures)",
       [=](Kit& k)
       {
           k.fail("division-by-zero", ltie(k, true, {"0", "1", "2"}, {"0", "1", "2"})->loc);
       });
    lc("e1e2f_mprange_wf_tie_other_first_index_fail",
       "requires a[0][1][2] != 0 and ensures dividing by a[1][1][2] under reads_range: only the first index differs, the ghosts are not tied (division-by-zero at the ensures)",
       [=](Kit& k)
       {
           k.fail_only("division-by-zero", ltie(k, false, {"0", "1", "2"}, {"1", "1", "2"})->loc, 2U, 0U);
       });
    lc("e1e2f_mprange_wf_tie_other_second_index_fail",
       "requires a[0][1][2] != 0 and ensures dividing by a[0][0][2]: only the second index differs (division-by-zero at the ensures)",
       [=](Kit& k)
       {
           k.fail_only("division-by-zero", ltie(k, false, {"0", "1", "2"}, {"0", "0", "2"})->loc, 2U, 0U);
       });
    lc("e1e2f_mprange_wf_tie_other_third_index_fail",
       "requires a[0][1][2] != 0 and ensures dividing by a[0][1][1]: only the third index differs (division-by-zero at the ensures)",
       [=](Kit& k)
       {
           k.fail_only("division-by-zero", ltie(k, false, {"0", "1", "2"}, {"0", "1", "1"})->loc, 2U, 0U);
       });
    // ---- the contract read framed by the range, and old and decreases ----
    // int f(int (*a)[2][3], int n) requires(owns_range(a, n) && n > 1 && a[1][1][<col>] == 5) ensures(owns_range(a, n) && old(a[1][1][2]) == <old_want> && r == 5) decreases(a[1][1][2]) { return a[1][1][2]; }
    const auto cr = [=](Kit& k, Function* f, const char* col)
    {
        const Expr* m {k.b.elem_addr(k.F(f, 0), N(k, "1"), k.at())};
        const Expr* r {k.b.elem_addr(m, N(k, "1"), k.at())};
        return k.deref(k.b.elem_addr(r, N(k, col), k.at()));
    };
    const auto old_dec = [=](Kit& k, const char* old_want) -> const Stmt*
    {
        Function* f {k.fn("f", k.i32, {{"a", mptr(k)}, {"n", k.i32}})};
        k.req(f, k.land(k.land(RO(k, f, 0), k.gt(fx(k, f, 1), N(k, "1"))), k.eq(cr(k, f, "2"), N(k, "5"))));
        k.ens(f, k.land(k.land(RO(k, f, 0), k.eq(k.old(cr(k, f, "2")), N(k, old_want))), k.eq(k.R(f), N(k, "5"))));
        k.dec(f, cr(k, f, "2"));
        const Stmt* ret {k.ret(k.deref(code_cell(k, f, N(k, "1"), N(k, "1"), N(k, "2"))))};
        f->body = k.blk({ret});
        k.done(f);
        return ret;
    };
    lc("e1e2f_mprange_contract_read_old_and_decreases",
       "a[1][1][2] == 5 in the requires: old(a[1][1][2]) == 5 in the ensures and a[1][1][2] as the decreases measure are framed by the range and verify",
       [=](Kit& k)
       {
           old_dec(k, "5");
       });
    lc("e1e2f_mprange_contract_read_old_wrong_fail",
       "the same claiming old(a[1][1][2]) == 6: the postcondition fails at the return",
       [=](Kit& k)
       {
           k.fail("postcondition", old_dec(k, "6")->loc);
       });
    lc("e1e2f_mprange_contract_read_third_index_fail",
       "requires owns_range(a, n) && n > 1 && a[1][1][3] == 5: column 3 is outside the row of 3 cells, so the range frames no such cell: unowned (permission)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}})};
           const Expr* rq {cr(k, f, "3")};
           k.req(f, k.land(k.land(RO(k, f, 0), k.gt(fx(k, f, 1), N(k, "1"))), k.eq(rq, N(k, "5"))));
           k.ens(f, RO(k, f, 0));
           f->body = k.blk({});
           k.done(f);
           k.fail("permission", rq->loc);
       });
    // ---- calls: void wr(int (*b)[2][3], int m) requires(owns_range(b, m)) ensures(owns_range(b, m)); (declared) ----
    auto callee = [=](Kit& k, bool reads, bool own_it) -> Function*
    {
        Function* g {k.fn(reads ? "rd" : "wr", k.vd, {{"b", mptr(k)}, {"m", k.i32}})};
        k.req(g, own_it ? RO(k, g, 0) : RR(k, g, 0));
        k.ens(g, own_it ? RO(k, g, 0) : RR(k, g, 0));
        k.trusted(g);
        return g;
    };
    const auto forward = [=](Kit& k, bool reads, const char* count_text) -> const Expr*
    {
        Function* g {callee(k, reads, !reads)};
        Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}})};
        k.req(f, k.land(reads ? RR(k, f, 0) : RO(k, f, 0), k.gt(fx(k, f, 1), N(k, "1"))));
        k.ens(f, reads ? RR(k, f, 0) : RO(k, f, 0));
        const Expr* cnt {count_text == nullptr ? k.pv(f, 1) : N(k, count_text)};
        const Expr* callx {k.call(g, {k.pv(f, 0), cnt})};
        f->body = k.blk({k.es(callx)});
        k.done(f);
        return callx;
    };
    lc("e1e2f_mprange_call_forward_owns",
       "a matrix-row parameter and its count given whole to a callee that owns the range and gives it back",
       [=](Kit& k)
       {
           forward(k, false, nullptr);
       });
    lc("e1e2f_mprange_call_forward_reads", "the same for reads_range: the callee borrows the matrices and returns them",
       [=](Kit& k)
       {
           forward(k, true, nullptr);
       });
    lc("e1e2f_mprange_call_forward_past_fail",
       "the caller's n matrices forwarded as n + 1: the callee's shape row, the nested length facts of the matrix n and the permission of its cells fail at the call (permission)",
       [=](Kit& k)
       {
           Function* g {callee(k, false, true)};
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}})};
           k.req(f, k.land(RO(k, f, 0), k.land(k.gt(fx(k, f, 1), N(k, "1")), k.lt(fx(k, f, 1), N(k, "100")))));
           k.ens(f, RO(k, f, 0));
           const Expr* callx {k.call(g, {k.pv(f, 0), k.add(k.pv(f, 1), N(k, "1"))})};
           f->body = k.blk({k.es(callx)});
           k.done(f);
           k.fail_only("permission", callx->loc, 9U, 0U);
           k.fail_only("permission", callx->loc, 9U, 4U);
           k.fail_only("permission", callx->loc, 9U, 5U);
       });
    lc("e1e2f_mprange_call_reads_given_owns_needed_fail",
       "a caller that only reads the matrices gives them to a callee that owns them: the marked rows at the call (permission)",
       [=](Kit& k)
       {
           Function* g {callee(k, false, true)};
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}})};
           k.req(f, k.land(RR(k, f, 0), k.gt(fx(k, f, 1), N(k, "1"))));
           k.ens(f, RR(k, f, 0));
           const Expr* callx {k.call(g, {k.pv(f, 0), k.pv(f, 1)})};
           f->body = k.blk({k.es(callx)});
           k.done(f);
           k.fail_only("permission", callx->loc, 9U, 5U);
       });
    // int f(void) { int c[<n>][2][3] = {0}; rd(c, <count>); check(c[1][1][2] == <want>); return 0; }  with rd reading the range: the values it borrowed are kept
    const auto cube_call = [=](Kit& k, bool reads, bool zero, const char* count,
                               const char* want) -> std::pair<const Expr*, const Stmt*>
    {
        Function* g {callee(k, reads, !reads)};
        Function* f {k.fn("f", k.i32)};
        Var* c {f->new_local("c", k.prog.array_of(e1e2f_mp_matrix(k), 2U), k.at())};
        f->mark_address_taken(c);
        c->zero_filled = zero;
        const Expr* callx {k.call(g, {k.b.elem_addr(k.addr(c), N(k, "0"), k.at()), N(k, count)})};
        const Expr* m {k.b.elem_addr(k.addr(c), N(k, "1"), k.at())};
        const Expr* r {k.b.elem_addr(m, N(k, "1"), k.at())};
        const Stmt* chk {k.chk(k.eq(k.deref(k.b.elem_addr(r, N(k, "2"), k.at())), N(k, want)))};
        f->body = k.blkc({k.decl(c, nullptr), k.es(callx), chk, k.ret(N(k, "0"))});
        k.done(f);
        return {callx, chk};
    };
    lc("e1e2f_mprange_cube_to_a_reads_callee",
       "int c[2][2][3] = {0}; rd(c, 2); check(c[1][1][2] == 0): the cube's matrix 0 address is the whole argument, both matrices are borrowed and returned, the value is kept",
       [=](Kit& k)
       {
           cube_call(k, true, true, "2", "0");
       });
    lc("e1e2f_mprange_cube_to_a_reads_callee_wrong_value_fail", "the same checking c[1][1][2] == 1: the check fails",
       [=](Kit& k)
       {
           k.fail("check", cube_call(k, true, true, "2", "1").second->loc);
       });
    lc("e1e2f_mprange_cube_to_an_owns_callee_loses_the_values_fail",
       "int c[2][2][3] = {0}; wr(c, 2); check(c[1][1][2] == 0): the callee may have written the cells it owned, so the value is lost (check)",
       [=](Kit& k)
       {
           k.fail("check", cube_call(k, false, true, "2", "0").second->loc);
       });
    lc("e1e2f_mprange_cube_too_many_matrices_fail",
       "the same giving the callee 3 matrices of a cube of 2: the shape row (permission) at the call",
       [=](Kit& k)
       {
           k.fail_only("permission", cube_call(k, true, true, "3", "0").first->loc, 10U, 0U);
       });
    lc("e1e2f_mprange_cube_uninitialized_to_a_reads_callee_fail",
       "int c[2][2][3]; rd(c, 2): the callee needs every cell to have a value and none has (uninitialized)",
       [=](Kit& k)
       {
           k.fail("uninitialized", cube_call(k, true, false, "2", "0").first->loc);
       });
}

// ---- decision 0064 item 13, "Three dimensions" (slice 2g): LOOPS in a function that holds a range over the MATRICES of a matrix-row parameter ----
void define_three_dim_matrix_parameter_loop_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto mptr = [](Kit& k)
    {
        return k.ptr(e1e2f_mp_matrix(k));
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto inc = [](Kit& k, Var* i)
    {
        return k.asg(i, k.add(k.v(i), k.num(k.i32, "1")));
    };
    auto atom = [=](Kit& k, Function* f, bool owns)
    {
        return k.b.range_atom(owns ? AtomKind::OwnsRange : AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at());
    };
    // the cell a[i][j][l] of the parameter's own copy, as a place (code) and as a read
    auto cplace = [=](Kit& k, Function* f, const Expr* i, const Expr* j, const Expr* l)
    {
        const Expr* m {k.b.elem_addr(k.pv(f, 0), i, k.at())};
        const Expr* r {k.b.elem_addr(m, j, k.at())};
        return k.b.elem_addr(r, l, k.at());
    };
    auto cget = [=](Kit& k, Function* f, const Expr* i, const Expr* j, const Expr* l)
    {
        return k.deref(cplace(k, f, i, j, l));
    };
    // the read `a[i][j][l]` of the formal in a contract
    auto fget = [=](Kit& k, Function* f, const char* i, const char* j, const char* l)
    {
        const Expr* m {k.b.elem_addr(k.F(f, 0), N(k, i), k.at())};
        const Expr* r {k.b.elem_addr(m, N(k, j), k.at())};
        return k.deref(k.b.elem_addr(r, N(k, l), k.at()));
    };
    auto between = [](Kit& k, Var* i, const Expr* hi)
    {
        return k.cl(k.land(k.ge(k.v(i), k.num(k.i32, "0")), k.le(k.v(i), hi)));
    };
    struct Lp
    {
        Clause extra;
        const Expr* rd {nullptr};
        const Stmt* c1 {nullptr};
        const Stmt* c2 {nullptr};
        const Stmt* c3 {nullptr};
        const Stmt* body_end {nullptr};
    };
    using Idx = std::array<const char*, 3>;
    // int f(int (*a)[2][3], int n) requires(<kind>(a, n) && n > <nmin> && n < 100 && a[0][0][0] == 7) ensures(<kind>(a, n) && r == 7)
    //   { int i = 0; int j = 0; int l = 0; int t = 0;
    //     while (i < n) inv 0 <= i <= n && a[0][0][0] == 7 [&& a[iv] == 7] decreases n - i [+ (a[iv] - 7)]
    //     { j = 0; while (j < 2) inv 0 <= j <= 2 && a[0][0][0] == 7 decreases 2 - j
    //       { l = 0; while (l < 3) inv 0 <= l <= 3 && (l >= 3 || a[i][j][l] == a[i][j][l]) && a[0][0][0] == 7 decreases 3 - l { t = a[i][j][l]; l++; } j++; } i++; }
    //     check(a[0][0][0] == <7|8>); [check(false);] return a[0][0][0]; }
    // `mode`: 0 the reads, 1 want 8, 2 check(false) after, 3 check(false) at the end of the innermost body; `iv`: the cell the outer loop's invariant also reads (null: none);
    // `measure`: the outer loop's measure reads it too
    const auto lsum3 = [=](Kit& k, bool owns, int mode, const Idx* iv, bool measure, const char* nmin) -> Lp
    {
        Lp out;
        Function* f {k.fn("f", k.i32, {{"a", mptr(k)}, {"n", k.i32}})};
        k.req(f, k.land(k.land(atom(k, f, owns), k.land(k.gt(fx(k, f, 1), N(k, nmin)), k.lt(fx(k, f, 1), N(k, "100")))),
                        k.eq(fget(k, f, "0", "0", "0"), N(k, "7"))));
        k.ens(f, k.land(atom(k, f, owns), k.eq(k.R(f), N(k, "7"))));
        Var* i {k.local(f, "i", k.i32)};
        Var* j {k.local(f, "j", k.i32)};
        Var* l {k.local(f, "l", k.i32)};
        Var* t {k.local(f, "t", k.i32)};
        auto keep = [&]()
        {
            return k.cl(k.eq(cget(k, f, N(k, "0"), N(k, "0"), N(k, "0")), N(k, "7")));
        };
        out.c3 = mode == 3 ? k.chk(k.no()) : nullptr;
        std::vector<const Stmt*> ib {k.asg(t, cget(k, f, k.v(i), k.v(j), k.v(l)))};
        if (out.c3 != nullptr)
        {
            ib.push_back(out.c3);
        }
        ib.push_back(inc(k, l));
        const Expr* same {k.eq(cget(k, f, k.v(i), k.v(j), k.v(l)), cget(k, f, k.v(i), k.v(j), k.v(l)))};
        const Stmt* innermost {k.whl(k.lt(k.v(l), N(k, "3")),
                                     {between(k, l, N(k, "3")), k.cl(k.lor(k.ge(k.v(l), N(k, "3")), same)), keep()},
                                     {k.cl(k.sub(N(k, "3"), k.v(l)))}, k.blkc(ib))};
        const Stmt* middle {k.whl(k.lt(k.v(j), N(k, "2")), {between(k, j, N(k, "2")), keep()},
                                  {k.cl(k.sub(N(k, "2"), k.v(j)))},
                                  k.blkc({k.asg(l, N(k, "0")), innermost, inc(k, j)}))};
        std::vector<Clause> oinv {between(k, i, k.pv(f, 1)), keep()};
        const Expr* mread {nullptr};
        if (iv != nullptr)
        {
            out.rd = cget(k, f, N(k, (*iv)[0]), N(k, (*iv)[1]), N(k, (*iv)[2]));
            out.extra = k.cl(k.eq(out.rd, N(k, "7")));
            oinv.push_back(out.extra);
        }
        if (measure)
        {
            mread = cget(k, f, N(k, "0"), N(k, "0"), N(k, "0"));
        }
        const Expr* omeasure {mread != nullptr ? k.add(k.sub(k.pv(f, 1), k.v(i)), k.sub(mread, N(k, "7")))
                                               : k.sub(k.pv(f, 1), k.v(i))};
        const Stmt* outer {
            k.whl(k.lt(k.v(i), k.pv(f, 1)), oinv, {k.cl(omeasure)}, k.blkc({k.asg(j, N(k, "0")), middle, inc(k, i)}))};
        out.c2 = mode == 2 ? k.chk(k.no()) : nullptr;
        out.c1 = k.chk(k.eq(cget(k, f, N(k, "0"), N(k, "0"), N(k, "0")), N(k, mode == 1 ? "8" : "7")));
        std::vector<const Stmt*> body {
            k.decl(i, N(k, "0")), k.decl(j, N(k, "0")), k.decl(l, N(k, "0")), k.decl(t, N(k, "0")), outer, out.c1};
        if (out.c2 != nullptr)
        {
            body.push_back(out.c2);
        }
        body.push_back(k.ret(cget(k, f, N(k, "0"), N(k, "0"), N(k, "0"))));
        f->body = k.blkc(std::move(body));
        k.done(f);
        return out;
    };
    lc("e1e2f_mploop_reads_nested",
       "three nested loops over reads_range(a, n) of matrices that only read a[i][j][l]: one range place for the matrices (three bound variables, the atom's amount), the invariants read a[0][0][0] and a[i][j][l] framed by it, the value 7 is kept",
       [=](Kit& k)
       {
           lsum3(k, false, 0, nullptr, false, "0");
       });
    lc("e1e2f_mploop_owns_nested", "the same over owns_range(a, n): the loops write nothing, so the values are kept",
       [=](Kit& k)
       {
           lsum3(k, true, 0, nullptr, false, "0");
       });
    lc("e1e2f_mploop_nested_wrong_fail", "the same loops, then check(a[0][0][0] == 8): fails at the check",
       [=](Kit& k)
       {
           k.fail("check", lsum3(k, false, 1, nullptr, false, "0").c1->loc);
       });
    lc("e1e2f_mploop_nested_vacuity", "the same loops with check(false) after them: it fails",
       [=](Kit& k)
       {
           k.fail("check", lsum3(k, false, 2, nullptr, false, "0").c2->loc);
       });
    lc("e1e2f_mploop_nested_body_vacuity",
       "the same loops with check(false) at the end of the innermost body: it fails",
       [=](Kit& k)
       {
           k.fail("check", lsum3(k, false, 3, nullptr, false, "0").c3->loc);
       });
    lc("e1e2f_mploop_measure_reads_a_cell", "the same with an outer measure that reads a[0][0][0]",
       [=](Kit& k)
       {
           lsum3(k, false, 0, nullptr, true, "0");
       });
    // the outer loop's invariant also reads a cell that differs from the pinned a[0][0][0] in exactly one index: the claim a[..] == 7 is a fact the contract does not give, it fails on entry
    // (a read taken as the pinned cell, whatever index it drops, would verify)
    lc("e1e2f_mploop_invariant_other_first_index_fail",
       "the outer invariant also states a[1][0][0] == 7 (n > 1: the cell is held): the contract gives only a[0][0][0] == 7, so the clause fails on entry",
       [=](Kit& k)
       {
           const Idx iv {"1", "0", "0"};
           k.fail("invariant-entry", lsum3(k, false, 0, &iv, false, "1").extra.loc);
       });
    lc("e1e2f_mploop_invariant_other_second_index_fail", "the same with a[0][1][0] == 7: fails on entry",
       [=](Kit& k)
       {
           const Idx iv {"0", "1", "0"};
           k.fail("invariant-entry", lsum3(k, false, 0, &iv, false, "1").extra.loc);
       });
    lc("e1e2f_mploop_invariant_other_third_index_fail", "the same with a[0][0][1] == 7: fails on entry",
       [=](Kit& k)
       {
           const Idx iv {"0", "0", "1"};
           k.fail("invariant-entry", lsum3(k, false, 0, &iv, false, "1").extra.loc);
       });
    lc("e1e2f_mploop_invariant_second_index_high_fail",
       "the same with a[0][2][0] == 7: row 2 of a matrix of 2 rows is held by no place (permission at the read in the clause)",
       [=](Kit& k)
       {
           const Idx iv {"0", "2", "0"};
           k.fail_only("permission", lsum3(k, false, 0, &iv, false, "1").rd->loc, 2U, 0U, "this loop invariant reads");
       });
    lc("e1e2f_mploop_invariant_third_index_high_fail",
       "the same with a[0][0][3] == 7: cell 3 of a row of 3 cells is held by no place (permission at the read in the clause)",
       [=](Kit& k)
       {
           const Idx iv {"0", "0", "3"};
           k.fail_only("permission", lsum3(k, false, 0, &iv, false, "1").rd->loc, 2U, 0U, "this loop invariant reads");
       });
    lc("e1e2f_mploop_invariant_first_index_high_fail",
       "the same with a[n][0][0] == 7: matrix n of the n matrices is held by no place (permission at the read in the clause)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}})};
           k.req(f, k.land(atom(k, f, false), k.gt(fx(k, f, 1), N(k, "0"))));
           k.ens(f, atom(k, f, false));
           Var* i {k.local(f, "i", k.i32)};
           const Expr* rd {cget(k, f, k.pv(f, 1), N(k, "0"), N(k, "0"))};
           const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "1")), {between(k, i, N(k, "1")), k.cl(k.eq(rd, N(k, "7")))},
                                   {k.cl(k.sub(N(k, "1"), k.v(i)))}, k.blkc({inc(k, i)}))};
           f->body = k.blkc({k.decl(i, N(k, "0")), loop});
           k.done(f);
           k.fail_only("permission", rd->loc, 2U, 0U, "this loop invariant reads");
       });
    // void f(int (*a)[2][3]) { int i = 0; while (i < 1) inv 0 <= i <= 1 && a[0][0][0] == 0 decreases 1 - i { i++; } }  with no atom on `a`
    lc("e1e2f_mploop_invariant_unframed_fail",
       "a matrix-row parameter with no atom: its cell in a loop invariant is held by no place (permission at the read in the clause)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}})};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* rd {cget(k, f, N(k, "0"), N(k, "0"), N(k, "0"))};
           const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "1")), {between(k, i, N(k, "1")), k.cl(k.eq(rd, N(k, "0")))},
                                   {k.cl(k.sub(N(k, "1"), k.v(i)))}, k.blkc({inc(k, i)}))};
           f->body = k.blkc({k.decl(i, N(k, "0")), loop});
           k.done(f);
           k.fail_only("permission", rd->loc, 2U, 0U, "this loop invariant reads");
       });

    // void zero(int (*a)[2][3], int n) requires(owns_range(a, n) && n > 0 && n < 100) ensures(owns_range(a, n))
    //   { int i = 0; int j = 0; int l = 0;
    //     while (i <[=] n) inv 0 <= i <= n decreases n - i { j = 0; while (j <[=] 2) inv 0 <= j <= 2 decreases 2 - j { l = 0; while (l <[=] 3) inv 0 <= l <= 3 decreases 3 - l { a[i][j][l] = 0; l++; } j++; } i++; } }
    // `mode`: 0 the fill, 1 i <= n, 2 check(false) after, 3 check(false) at the end of the innermost body, 4 j <= 2, 5 l <= 3
    struct Fill
    {
        const Stmt* store {nullptr};
        const Stmt* chk {nullptr};
        SrcLoc inv_i;
        SrcLoc inv_j;
        SrcLoc inv_l;
    };
    const auto lfill3 = [=](Kit& k, int mode) -> Fill
    {
        Fill out;
        Function* f {k.fn("zero", k.vd, {{"a", mptr(k)}, {"n", k.i32}})};
        k.req(f, k.land(atom(k, f, true), k.land(k.gt(fx(k, f, 1), N(k, "0")), k.lt(fx(k, f, 1), N(k, "100")))));
        k.ens(f, atom(k, f, true));
        Var* i {k.local(f, "i", k.i32)};
        Var* j {k.local(f, "j", k.i32)};
        Var* l {k.local(f, "l", k.i32)};
        out.store = k.store(cplace(k, f, k.v(i), k.v(j), k.v(l)), N(k, "0"));
        const Stmt* c3 {mode == 3 ? k.chk(k.no()) : nullptr};
        std::vector<const Stmt*> ib {out.store};
        if (c3 != nullptr)
        {
            ib.push_back(c3);
        }
        ib.push_back(inc(k, l));
        const Clause cl_l {between(k, l, N(k, "3"))};
        out.inv_l = cl_l.loc;
        const Stmt* innermost {k.whl(mode == 5 ? k.le(k.v(l), N(k, "3")) : k.lt(k.v(l), N(k, "3")), {cl_l},
                                     {k.cl(k.sub(N(k, "3"), k.v(l)))}, k.blkc(ib))};
        const Clause cl_j {between(k, j, N(k, "2"))};
        out.inv_j = cl_j.loc;
        const Stmt* middle {k.whl(mode == 4 ? k.le(k.v(j), N(k, "2")) : k.lt(k.v(j), N(k, "2")), {cl_j},
                                  {k.cl(k.sub(N(k, "2"), k.v(j)))},
                                  k.blkc({k.asg(l, N(k, "0")), innermost, inc(k, j)}))};
        const Clause cl_i {between(k, i, k.pv(f, 1))};
        out.inv_i = cl_i.loc;
        const Stmt* outer {k.whl(mode == 1 ? k.le(k.v(i), k.pv(f, 1)) : k.lt(k.v(i), k.pv(f, 1)), {cl_i},
                                 {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, k.blkc({k.asg(j, N(k, "0")), middle, inc(k, i)}))};
        const Stmt* c2 {mode == 2 ? k.chk(k.no()) : nullptr};
        std::vector<const Stmt*> body {k.decl(i, N(k, "0")), k.decl(j, N(k, "0")), k.decl(l, N(k, "0")), outer};
        if (c2 != nullptr)
        {
            body.push_back(c2);
        }
        f->body = k.blkc(std::move(body));
        k.done(f);
        out.chk = mode == 2 ? c2 : c3;
        return out;
    };
    lc("e1e2f_mploop_fill",
       "three nested loops write a[i][j][l] = 0 over owns_range(a, n) of matrices: the range place carries the permissions, the flags and the type's range through the three loops, so the ensures owns_range holds",
       [=](Kit& k)
       {
           lfill3(k, 0);
       });
    lc("e1e2f_mploop_fill_vacuity", "the fill with check(false) after the loops: it fails",
       [=](Kit& k)
       {
           k.fail("check", lfill3(k, 2).chk->loc);
       });
    lc("e1e2f_mploop_fill_body_vacuity", "the fill with check(false) at the end of the innermost body: it fails",
       [=](Kit& k)
       {
           k.fail("check", lfill3(k, 3).chk->loc);
       });
    lc("e1e2f_mploop_fill_first_index_high",
       "the outer loop runs to i <= n: a[n][j][l] fails its three bound rows (the lengths of the matrix, row and cell blocks are unknown there) and its write-permission row at the store, and the invariant i <= n is not preserved",
       [=](Kit& k)
       {
           const Fill f {lfill3(k, 1)};
           k.fail("out-of-bounds", f.store->loc, 3U);
           k.fail("permission", f.store->loc);
           k.fail("invariant-preserved", f.inv_i);
       });
    lc("e1e2f_mploop_fill_second_index_high",
       "the middle loop runs to j <= 2: a[i][2][l] fails the second bound row against the matrix's two rows at the store, and the invariant j <= 2 is not preserved",
       [=](Kit& k)
       {
           const Fill f {lfill3(k, 4)};
           k.fail_only("out-of-bounds", f.store->loc, 3U, 1U);
           k.fail("invariant-preserved", f.inv_j);
       });
    lc("e1e2f_mploop_fill_third_index_high",
       "the innermost loop runs to l <= 3: a[i][j][3] fails the third bound row against the row's three cells at the store",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", lfill3(k, 5).store->loc, 3U, 2U);
       });
    // void keep_slot(int *x) requires(reads(*x)) ensures(live(x)) {}   (it keeps the fraction of the cell it takes)
    // void f(int (*a)[2][3], int n) requires(reads_range(a, n) && n > 1 && n < 100) ensures(reads_range(a, n))
    //   { [keep_slot(&a[1][1][2]);] int i = 0; int x = 0; while (i < n) inv 0 <= i <= n decreases n - i { x = a[i][0][0]; [keep_slot(&a[1][1][2]);] i++; } }
    // `mode`: 0 the loop, 1 a callee keeps a fraction of a cell of the range before the loop (the entry rows), 2 it does so in the body (the back-edge rows)
    const auto lkeep = [=](Kit& k, int mode, SrcLoc* loop_at, SrcLoc* body_end) -> void
    {
        Function* kf {nullptr};
        if (mode != 0)
        {
            kf = k.fn("keep_slot", k.vd, {{"x", k.ptr(k.i32)}});
            k.req(kf, k.b.atom(AtomKind::Reads, fx(k, kf, 0), 0, k.at()));
            k.ens(kf, k.b.atom(AtomKind::Live, fx(k, kf, 0), 1, k.at()));
            kf->body = k.blk({});
            k.done(kf);
        }
        Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}})};
        k.req(f, k.land(atom(k, f, false), k.land(k.gt(fx(k, f, 1), N(k, "1")), k.lt(fx(k, f, 1), N(k, "100")))));
        k.ens(f, atom(k, f, false));
        Var* i {k.local(f, "i", k.i32)};
        Var* x {k.local(f, "x", k.i32)};
        std::vector<const Stmt*> bs {k.asg(x, cget(k, f, k.v(i), N(k, "0"), N(k, "0")))};
        if (mode == 2)
        {
            bs.push_back(k.es(k.call(kf, {cplace(k, f, N(k, "1"), N(k, "1"), N(k, "2"))})));
        }
        bs.push_back(inc(k, i));
        const Stmt* body {k.blkc(bs)};
        const Stmt* loop {
            k.whl(k.lt(k.v(i), k.pv(f, 1)), {between(k, i, k.pv(f, 1))}, {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, body)};
        std::vector<const Stmt*> st;
        if (mode == 1)
        {
            st.push_back(k.es(k.call(kf, {cplace(k, f, N(k, "1"), N(k, "1"), N(k, "2"))})));
        }
        st.push_back(k.decl(i, N(k, "0")));
        st.push_back(k.decl(x, N(k, "0")));
        st.push_back(loop);
        f->body = k.blk(std::move(st));
        k.done(f);
        if (loop_at != nullptr)
        {
            *loop_at = loop->loc;
        }
        if (body_end != nullptr)
        {
            *body_end = body->end_loc;
        }
    };
    lc("e1e2f_mploop_keep_nothing",
       "a loop over reads_range(a, n) that reads a[i][0][0] and keeps nothing: it verifies",
       [=](Kit& k)
       {
           lkeep(k, 0, nullptr, nullptr);
       });
    lc("e1e2f_mploop_keep_entry",
       "keep_slot(&a[1][1][2]) keeps a fraction of one cell of the range before the loop (the callee takes the fraction and returns only the liveness): the loop begins without the permission to every cell of every row of every matrix of a[0..n): the first marked entry row fails at the loop (permission)",
       [=](Kit& k)
       {
           SrcLoc at;
           lkeep(k, 1, &at, nullptr);
           k.fail_only(
               "permission", at, 2U, 0U,
               "this loop begins without the permission to every cell of every row of every matrix of `a[0..n)`");
       });
    lc("e1e2f_mploop_keep_body",
       "keep_slot(&a[1][1][2]) in the body keeps a fraction of a cell and the liveness fraction it takes does not come back: the end of the body fails twice, the parameter's liveness row and then the first marked back-edge row, both permission with the range's message",
       [=](Kit& k)
       {
           SrcLoc end;
           lkeep(k, 2, nullptr, &end);
           k.fail_only("permission", end, 3U, 0U, "an iteration of this loop ends without the permission to `a[0..n)`");
           k.fail_only("permission", end, 3U, 1U, "an iteration of this loop ends without the permission to `a[0..n)`");
       });
    // int f(int (*a)[2][3], int n) requires(owns_range(a, n) && n > 0 && n < 100) ensures(owns_range(a, n)) { int x = 0; int i = 0; while (i < n) inv 0 <= i <= n && x == 0 decreases n - i { a[i][0][0] = 1; i++; } check(x == 0); }
    // with an address-taken `x`: a cell of the field `int` that the range's writes could reach (the case split on whether the range's first cell is the local)
    const auto lbeside = [=](Kit& k, bool vac) -> const Stmt*
    {
        Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}})};
        k.req(f, k.land(atom(k, f, true), k.land(k.gt(fx(k, f, 1), N(k, "0")), k.lt(fx(k, f, 1), N(k, "100")))));
        k.ens(f, atom(k, f, true));
        Var* x {f->new_local("x", k.i32, k.at())};
        f->mark_address_taken(x);
        Var* i {k.local(f, "i", k.i32)};
        const Stmt* loop {k.whl(k.lt(k.v(i), k.pv(f, 1)), {between(k, i, k.pv(f, 1)), k.cl(k.eq(k.v(x), N(k, "0")))},
                                {k.cl(k.sub(k.pv(f, 1), k.v(i)))},
                                k.blkc({k.store(cplace(k, f, k.v(i), N(k, "0"), N(k, "0")), N(k, "1")), inc(k, i)}))};
        const Stmt* c {vac ? k.chk(k.no()) : k.chk(k.eq(k.v(x), N(k, "0")))};
        f->body = k.blkc({k.decl(x, N(k, "0")), k.decl(i, N(k, "0")), loop, c});
        k.done(f);
        return c;
    };
    lc("e1e2f_mploop_beside_a_local_cell",
       "an address-taken local int beside the range, the loop writes cells of the range: x == 0 is kept",
       [=](Kit& k)
       {
           lbeside(k, false);
       });
    lc("e1e2f_mploop_beside_a_local_cell_vacuity", "the same with check(false) after the loop: it fails",
       [=](Kit& k)
       {
           k.fail("check", lbeside(k, true)->loc);
       });
    // callees over matrices called inside a loop: a callee's write through a range over matrices reaches the cells' field
    // void w(int (*b)[2][3], int n) requires(<kind>(b, n) && n > 0) ensures(<kind>(b, n))   (no body)
    auto mkw = [=](Kit& k, bool owns) -> Function*
    {
        Function* w {k.fn("w", k.vd, {{"b", mptr(k)}, {"n", k.i32}})};
        k.req(w, k.land(atom(k, w, owns), k.gt(fx(k, w, 1), N(k, "0"))));
        k.ens(w, atom(k, w, owns));
        k.trusted(w);
        return w;
    };
    // int f(void) { int c[2][2][3] = {0}; int i = 0; while (i < 2) inv 0 <= i <= 2 && c[1][1][2] == 0 decreases 2 - i { w(c, 2); i++; } return 0; }
    const auto lcall_c = [=](Kit& k, bool owns) -> Clause
    {
        Function* w {mkw(k, owns)};
        Function* f {k.fn("f", k.i32)};
        Var* c {f->new_local("c", k.prog.array_of(e1e2f_mp_matrix(k), 2U), k.at())};
        f->mark_address_taken(c);
        c->zero_filled = true;
        Var* i {k.local(f, "i", k.i32)};
        const Expr* m {k.b.elem_addr(k.addr(c), N(k, "1"), k.at())};
        const Expr* r {k.b.elem_addr(m, N(k, "1"), k.at())};
        const Clause keep {k.cl(k.eq(k.deref(k.b.elem_addr(r, N(k, "2"), k.at())), N(k, "0")))};
        const Expr* arg {k.b.elem_addr(k.addr(c), N(k, "0"), k.at())};
        const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "2")), {between(k, i, N(k, "2")), keep},
                                {k.cl(k.sub(N(k, "2"), k.v(i)))},
                                k.blkc({k.es(k.call(w, {arg, N(k, "2")})), inc(k, i)}))};
        f->body = k.blkc({k.decl(c, nullptr), k.decl(i, N(k, "0")), loop, k.ret(N(k, "0"))});
        k.done(f);
        return keep;
    };
    lc("e1e2f_mploop_cube_calls_a_reading_callee",
       "the loop calls w(c, 2) with reads_range over matrices: the callee writes nothing, c[1][1][2] == 0 is kept",
       [=](Kit& k)
       {
           lcall_c(k, false);
       });
    lc("e1e2f_mploop_cube_calls_an_owning_callee_fail",
       "the loop calls w(c, 2) with owns_range over matrices: the callee may write the cube's cells, so c[1][1][2] == 0 is not kept (invariant fails at the back edge, once)",
       [=](Kit& k)
       {
           k.fail("invariant-preserved", lcall_c(k, true).loc);
       });
    // int f(int (*a)[2][3], int n) requires(owns_range(a, n) && n > 0 && a[0][0][0] == 7) ensures(owns_range(a, n)) { int i = 0; while (i < 1) inv 0 <= i <= 1 && a[0][0][0] == 7 decreases 1 - i { w(a, n); i++; } }
    const auto lcall_p = [=](Kit& k, bool owns) -> Clause
    {
        Function* w {mkw(k, owns)};
        Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}})};
        k.req(f, k.land(k.land(atom(k, f, true), k.gt(fx(k, f, 1), N(k, "0"))),
                        k.eq(fget(k, f, "0", "0", "0"), N(k, "7"))));
        k.ens(f, atom(k, f, true));
        Var* i {k.local(f, "i", k.i32)};
        const Clause keep {k.cl(k.eq(cget(k, f, N(k, "0"), N(k, "0"), N(k, "0")), N(k, "7")))};
        const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "1")), {between(k, i, N(k, "1")), keep},
                                {k.cl(k.sub(N(k, "1"), k.v(i)))},
                                k.blkc({k.es(k.call(w, {k.pv(f, 0), k.pv(f, 1)})), inc(k, i)}))};
        f->body = k.blkc({k.decl(i, N(k, "0")), loop});
        k.done(f);
        return keep;
    };
    lc("e1e2f_mploop_forward_calls_a_reading_callee",
       "the loop forwards (a, n) to w with reads_range over matrices: a[0][0][0] == 7 is kept",
       [=](Kit& k)
       {
           lcall_p(k, false);
       });
    lc("e1e2f_mploop_forward_calls_an_owning_callee_fail",
       "the loop forwards (a, n) to w with owns_range over matrices: a[0][0][0] == 7 is not kept (invariant fails at the back edge, once)",
       [=](Kit& k)
       {
           k.fail("invariant-preserved", lcall_p(k, true).loc);
       });
}

// ---- audit round A2, finding 3: the shapes of element structure in which a matrix leaf read with another leaf's path or count would show (every older positive element is `{n, m}`, `{m, n}` or
// `{p, m}`): two matrices of different shapes, a matrix beside an array member of scalars, and a by-value nested structure beside a matrix.  Zero-filled arrays only (audit A2, finding 4) ----
void define_three_dim_wmat_other_shape_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto mt = [](Kit& k, unsigned long long rows, unsigned long long cols)
    {
        return k.prog.array_of(k.prog.array_of(k.i32, cols), rows);
    };
    // struct WD { int m1[2][3]; int k; int m2[3][2]; }  (the second matrix is member 2: its leaf path is {2})
    auto mk_wd = [=](Kit& k)
    {
        return k.strukt("WD", {{"m1", mt(k, 2U, 3U)}, {"k", k.i32}, {"m2", mt(k, 3U, 2U)}});
    };
    // struct WM { int n; int a[6]; int m[2][3]; }  (a matrix beside an array member of scalars: the matrix is member 2)
    auto mk_wm = [=](Kit& k)
    {
        return k.strukt("WM", {{"n", k.i32}, {"a", k.prog.array_of(k.i32, 6U)}, {"m", mt(k, 2U, 3U)}});
    };
    // struct N { int p; int q; }; struct WN { struct N s; int m[2][3]; }  (a nested by-value structure beside a matrix: leaf paths {0, 0}, {0, 1} and {1})
    auto mk_wn = [=](Kit& k)
    {
        StructType* Ns {k.strukt("N", {{"p", k.i32}, {"q", k.i32}})};
        return k.strukt("WN", {{"s", k.st(Ns)}, {"m", mt(k, 2U, 3U)}});
    };
    auto arr = [](Kit& k, Function* f, StructType* W)
    {
        Var* v {f->new_local("v", k.prog.array_of(k.st(W), 2U), k.at())};
        f->mark_address_taken(v);
        v->zero_filled = true;
        return v;
    };
    auto elem = [](Kit& k, Var* v, const Expr* i)
    {
        return k.b.elem_addr(k.addr(v), i, k.at());
    };
    // the address of v[i].<member idx>[j][l] (a matrix member), of v[i].<member idx>[j] (an array member of scalars) and of the leaf of a nested structure member
    auto mat_place = [=](Kit& k, Var* v, const Expr* i, int idx, const Expr* j, const Expr* l)
    {
        return k.b.elem_addr(k.b.elem_addr(k.b.member_addr(elem(k, v, i), idx, k.at()), j, k.at()), l, k.at());
    };
    auto arr_place = [=](Kit& k, Var* v, const Expr* i, int idx, const Expr* j)
    {
        return k.b.elem_addr(k.b.member_addr(elem(k, v, i), idx, k.at()), j, k.at());
    };
    auto nest_place = [=](Kit& k, Var* v, const Expr* i, int idx, int sub)
    {
        return k.b.member_addr(k.b.member_addr(elem(k, v, i), idx, k.at()), sub, k.at());
    };
    // int f(int i, int j, int l) requires(0 <= i <= hi_i && 0 <= j <= hi_j && 0 <= l <= hi_l) ensures(r == 7) { struct W v[2] = {0}; v[i].<m>[j][l] = 3; return v[i].<m>[j][l] + 4; }
    const auto rw = [=](Kit& k, StructType* W, int idx, const char* hi_i, const char* hi_j,
                        const char* hi_l) -> const Stmt*
    {
        Function* f {k.fn("f", k.i32, {{"i", k.i32}, {"j", k.i32}, {"l", k.i32}})};
        k.req(f, k.land(k.land(k.range(k.F(f, 0), k.i32, "0", hi_i), k.range(k.F(f, 1), k.i32, "0", hi_j)),
                        k.range(k.F(f, 2), k.i32, "0", hi_l)));
        Var* v {arr(k, f, W)};
        const Stmt* w {k.store(mat_place(k, v, k.pv(f, 0), idx, k.pv(f, 1), k.pv(f, 2)), N(k, "3"))};
        f->body = k.blkc({k.decl(v, nullptr), w,
                          k.ret(k.add(k.deref(mat_place(k, v, k.pv(f, 0), idx, k.pv(f, 1), k.pv(f, 2))), N(k, "4")))});
        k.ens(f, k.eq(k.R(f), N(k, "7")));
        k.done(f);
        return w;
    };
    // ---- two matrices of different shapes ----
    lc("e1e2f_wd_m1_rw",
       "struct WD { int m1[2][3]; int k; int m2[3][2]; } v[2]: v[i].m1[j][l] for i <= 1, j <= 1, l <= 2 is written and read",
       [=](Kit& k)
       {
           rw(k, mk_wd(k), 0, "1", "1", "2");
       });
    lc("e1e2f_wd_m2_rw",
       "the same for v[i].m2[j][l] with j <= 2, l <= 1: the second matrix's own bounds (3 rows of 2 cells)",
       [=](Kit& k)
       {
           rw(k, mk_wd(k), 2, "1", "2", "1");
       });
    lc("e1e2f_wd_m1_row_index_valid_in_m2_only_fail",
       "v[i].m1[j][l] with j == 2 (a valid row of m2, not of m1's two rows): out-of-bounds at the store, the second bound row, against m1's own block",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", rw(k, mk_wd(k), 0, "1", "2", "2")->loc, 3U, 1U);
       });
    lc("e1e2f_wd_m2_cell_index_valid_in_m1_only_fail",
       "v[i].m2[j][l] with l == 2 (a valid cell of m1's rows of 3, not of m2's rows of 2): out-of-bounds at the store, the third bound row, against m2's own row block",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", rw(k, mk_wd(k), 2, "1", "2", "2")->loc, 3U, 2U);
       });
    lc("e1e2f_wd_m2_row_index_high_fail", "v[i].m2[j][l] with j == 3: out-of-bounds at the second bound row",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", rw(k, mk_wd(k), 2, "1", "3", "1")->loc, 3U, 1U);
       });
    lc("e1e2f_wd_m1_cell_index_high_fail", "v[i].m1[j][l] with l == 3: out-of-bounds at the third bound row",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", rw(k, mk_wd(k), 0, "1", "1", "3")->loc, 3U, 2U);
       });
    // void f(void) { struct WD v[2] = {0}; check(v[1].m1[1][2] == 0 && v[1].m2[2][1] == 0 && v[0].k == 0 [&& <extra>]); }  `want` is the value the check claims of m2's last cell
    const auto wd_zero = [=](Kit& k, const char* want) -> SrcLoc
    {
        StructType* W {mk_wd(k)};
        Function* f {k.fn("f", k.vd)};
        Var* v {arr(k, f, W)};
        const Expr* a {k.eq(k.deref(mat_place(k, v, N(k, "1"), 0, N(k, "1"), N(k, "2"))), N(k, "0"))};
        const Expr* b {k.eq(k.deref(mat_place(k, v, N(k, "1"), 2, N(k, "2"), N(k, "1"))), N(k, want))};
        const Expr* c {k.eq(k.deref(k.b.member_addr(elem(k, v, N(k, "0")), 1, k.at())), N(k, "0"))};
        const Stmt* s {k.chk(k.land(k.land(a, b), c))};
        f->body = k.blkc({k.decl(v, nullptr), s});
        k.done(f);
        return s->loc;
    };
    lc("e1e2f_wd_zero_fill", "the zero fill of an array of WD: every cell of both matrices and k are zero and set",
       [=](Kit& k)
       {
           wd_zero(k, "0");
       });
    lc("e1e2f_wd_zero_fill_wrong_fail", "the same checking v[1].m2[2][1] == 1: fails",
       [=](Kit& k)
       {
           k.fail("check", wd_zero(k, "1"));
       });
    // struct W v[2] = {0}; <a> = 7; <b> = 5; i = 0; while (i < 2) inv 0 <= i <= 2 && *<a> == 7 && *<b> == <claim> decreases 2 - i { <w>(i) = 1 | <b>(i) = 1; i++; } check(*<a> == 7 && *<b> == 5);
    // `pa`/`pb`: the address of a cell of the element i; `wp`: the cell the loop writes (v[0]'s, by the loop index); `mode`: 0 the loop writes v[0]'s cell, 1 claims *pb == 6, 2 the loop writes pb(i)
    using Place = std::function<const Expr*(Kit&, Var*, const Expr*)>;
    struct LoopOut
    {
        Clause claim;
        const Stmt* check_after {nullptr};
    };
    const auto cell_loop = [=](Kit& k, StructType* W, const Place& pa, const Place& pb, const Place& wp,
                               int mode) -> LoopOut
    {
        Function* f {k.fn("f", k.vd)};
        Var* v {arr(k, f, W)};
        Var* i {k.local(f, "i", k.i32)};
        LoopOut out;
        out.claim = k.cl(k.eq(k.deref(pb(k, v, N(k, "1"))), N(k, mode == 1 ? "6" : "5")));
        const Expr* target {mode == 2 ? pb(k, v, k.v(i)) : wp(k, v, k.v(i))};
        const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "2")),
                                {k.cl(k.land(k.ge(k.v(i), N(k, "0")), k.le(k.v(i), N(k, "2")))),
                                 k.cl(k.eq(k.deref(pa(k, v, N(k, "1"))), N(k, "7"))), out.claim},
                                {k.cl(k.sub(N(k, "2"), k.v(i)))},
                                k.blkc({k.store(target, N(k, "1")), k.asg(i, k.add(k.v(i), N(k, "1")))}))};
        out.check_after = mode == 0 ? k.chk(k.land(k.eq(k.deref(pa(k, v, N(k, "1"))), N(k, "7")),
                                                   k.eq(k.deref(pb(k, v, N(k, "1"))), N(k, "5"))))
                                    : k.chk(k.yes());
        f->body = k.blkc({k.decl(v, nullptr), k.store(pa(k, v, N(k, "1")), N(k, "7")),
                          k.store(pb(k, v, N(k, "1")), N(k, "5")), k.decl(i, N(k, "0")), loop, out.check_after});
        k.done(f);
        return out;
    };
    const Place wd_a {[=](Kit& k, Var* v, const Expr* i)
                      {
                          return mat_place(k, v, i, 0, N(k, "1"), N(k, "2"));
                      }};
    const Place wd_b {[=](Kit& k, Var* v, const Expr* i)
                      {
                          return mat_place(k, v, i, 2, N(k, "2"), N(k, "1"));
                      }};
    const Place wd_w {[=](Kit& k, Var* v, const Expr* i)
                      {
                          return mat_place(k, v, N(k, "0"), 2, i, N(k, "0"));
                      }};
    lc("e1e2f_wd_loop_invariant_reads_both_matrices",
       "v[1].m1[1][2] = 7; v[1].m2[2][1] = 5; while (i < 2) inv v[1].m1[1][2] == 7 && v[1].m2[2][1] == 5 { v[0].m2[i][0] = 1; i++; }: both matrices' cells are read in the invariant, framed by their own leaf's place, and kept",
       [=](Kit& k)
       {
           cell_loop(k, mk_wd(k), wd_a, wd_b, wd_w, 0);
       });
    lc("e1e2f_wd_loop_invariant_wrong_claim_fail", "the same claiming v[1].m2[2][1] == 6: the invariant fails on entry",
       [=](Kit& k)
       {
           k.fail("invariant-entry", cell_loop(k, mk_wd(k), wd_a, wd_b, wd_w, 1).claim.loc);
       });
    lc("e1e2f_wd_loop_writes_the_claimed_cell_fail",
       "the same with the loop writing v[i].m2[2][1] = 1: the claimed cell is written when i == 1: the invariant is not preserved",
       [=](Kit& k)
       {
           k.fail("invariant-preserved", cell_loop(k, mk_wd(k), wd_a, wd_b, wd_w, 2).claim.loc);
       });
    // ---- a matrix beside an array member of scalars ----
    lc("e1e2f_wm_m_rw",
       "struct WM { int n; int a[6]; int m[2][3]; } v[2]: v[i].m[j][l] for i <= 1, j <= 1, l <= 2 is written and read",
       [=](Kit& k)
       {
           rw(k, mk_wm(k), 2, "1", "1", "2");
       });
    lc("e1e2f_wm_m_row_index_valid_in_a_only_fail",
       "v[i].m[j][l] with j == 5 (a valid index of the array member a, not of m's two rows): out-of-bounds at the second bound row, against m's own block",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", rw(k, mk_wm(k), 2, "1", "5", "2")->loc, 3U, 1U);
       });
    lc("e1e2f_wm_m_cell_index_high_fail", "v[i].m[j][l] with l == 3: out-of-bounds at the third bound row",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", rw(k, mk_wm(k), 2, "1", "1", "3")->loc, 3U, 2U);
       });
    // int f(int i, int j) requires(0 <= i <= 1 && 0 <= j <= hi_j) ensures(r == 7) { struct WM v[2] = {0}; v[i].a[j] = 3; return v[i].a[j] + 4; }
    const auto a_rw = [=](Kit& k, const char* hi_j) -> const Stmt*
    {
        StructType* W {mk_wm(k)};
        Function* f {k.fn("f", k.i32, {{"i", k.i32}, {"j", k.i32}})};
        k.req(f, k.land(k.range(k.F(f, 0), k.i32, "0", "1"), k.range(k.F(f, 1), k.i32, "0", hi_j)));
        Var* v {arr(k, f, W)};
        const Stmt* w {k.store(arr_place(k, v, k.pv(f, 0), 1, k.pv(f, 1)), N(k, "3"))};
        f->body = k.blkc(
            {k.decl(v, nullptr), w, k.ret(k.add(k.deref(arr_place(k, v, k.pv(f, 0), 1, k.pv(f, 1))), N(k, "4")))});
        k.ens(f, k.eq(k.R(f), N(k, "7")));
        k.done(f);
        return w;
    };
    lc("e1e2f_wm_a_rw", "v[i].a[j] for j <= 5 (the array member's six cells, beside the matrix) is written and read",
       [=](Kit& k)
       {
           a_rw(k, "5");
       });
    lc("e1e2f_wm_a_index_high_fail", "v[i].a[j] with j == 6: out-of-bounds, against the array member's own six cells",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", a_rw(k, "6")->loc, 2U, 1U);
       });
    const Place wm_a {[=](Kit& k, Var* v, const Expr* i)
                      {
                          return mat_place(k, v, i, 2, N(k, "1"), N(k, "2"));
                      }};
    const Place wm_b {[=](Kit& k, Var* v, const Expr* i)
                      {
                          return arr_place(k, v, i, 1, N(k, "5"));
                      }};
    const Place wm_w {[=](Kit& k, Var* v, const Expr* i)
                      {
                          return mat_place(k, v, N(k, "0"), 2, N(k, "0"), i);
                      }};
    lc("e1e2f_wm_loop_invariant_reads_the_matrix_and_the_array",
       "v[1].m[1][2] = 7; v[1].a[5] = 5; while (i < 2) inv v[1].m[1][2] == 7 && v[1].a[5] == 5 { v[0].m[0][i] = 1; i++; }: the matrix's cell and the array member's cell are read in the invariant, each framed by its own leaf's place, and kept",
       [=](Kit& k)
       {
           cell_loop(k, mk_wm(k), wm_a, wm_b, wm_w, 0);
       });
    lc("e1e2f_wm_loop_invariant_wrong_claim_fail", "the same claiming v[1].a[5] == 6: the invariant fails on entry",
       [=](Kit& k)
       {
           k.fail("invariant-entry", cell_loop(k, mk_wm(k), wm_a, wm_b, wm_w, 1).claim.loc);
       });
    lc("e1e2f_wm_loop_writes_the_claimed_cell_fail",
       "the same with the loop writing v[i].a[5] = 1: the claimed cell is written when i == 1: the invariant is not preserved",
       [=](Kit& k)
       {
           k.fail("invariant-preserved", cell_loop(k, mk_wm(k), wm_a, wm_b, wm_w, 2).claim.loc);
       });
    lc("e1e2f_wm_zero_fill", "the zero fill of an array of WM: n, every cell of a and every cell of m are zero and set",
       [=](Kit& k)
       {
           StructType* W {mk_wm(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W)};
           const Expr* a {k.eq(k.deref(mat_place(k, v, N(k, "1"), 2, N(k, "1"), N(k, "2"))), N(k, "0"))};
           const Expr* b {k.eq(k.deref(arr_place(k, v, N(k, "1"), 1, N(k, "5"))), N(k, "0"))};
           const Expr* c {k.eq(k.deref(k.b.member_addr(elem(k, v, N(k, "0")), 0, k.at())), N(k, "0"))};
           f->body = k.blkc({k.decl(v, nullptr), k.chk(k.land(k.land(a, b), c))});
           k.done(f);
       });
    lc("e1e2f_wm_zero_fill_wrong_fail", "the same checking v[1].a[5] == 1: fails",
       [=](Kit& k)
       {
           StructType* W {mk_wm(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W)};
           const Stmt* s {k.chk(k.eq(k.deref(arr_place(k, v, N(k, "1"), 1, N(k, "5"))), N(k, "1")))};
           f->body = k.blkc({k.decl(v, nullptr), s});
           k.done(f);
           k.fail("check", s->loc);
       });
    // ---- a by-value nested structure beside a matrix ----
    lc("e1e2f_wn_m_rw",
       "struct WN { struct N s; int m[2][3]; } v[2]: v[i].m[j][l] for i <= 1, j <= 1, l <= 2 is written and read",
       [=](Kit& k)
       {
           rw(k, mk_wn(k), 1, "1", "1", "2");
       });
    lc("e1e2f_wn_m_cell_index_high_fail", "v[i].m[j][l] with l == 3: out-of-bounds at the third bound row",
       [=](Kit& k)
       {
           k.fail_only("out-of-bounds", rw(k, mk_wn(k), 1, "1", "1", "3")->loc, 3U, 2U);
       });
    const Place wn_a {[=](Kit& k, Var* v, const Expr* i)
                      {
                          return mat_place(k, v, i, 1, N(k, "1"), N(k, "2"));
                      }};
    const Place wn_b {[=](Kit& k, Var* v, const Expr* i)
                      {
                          return nest_place(k, v, i, 0, 1);
                      }};
    const Place wn_w {[=](Kit& k, Var* v, const Expr* i)
                      {
                          return mat_place(k, v, N(k, "0"), 1, N(k, "0"), i);
                      }};
    lc("e1e2f_wn_loop_invariant_reads_the_matrix_and_the_nested_member",
       "v[1].m[1][2] = 7; v[1].s.q = 5; while (i < 2) inv v[1].m[1][2] == 7 && v[1].s.q == 5 { v[0].m[0][i] = 1; i++; }: the matrix's cell and the nested structure's member are read in the invariant, each framed by its own leaf's place, and kept",
       [=](Kit& k)
       {
           cell_loop(k, mk_wn(k), wn_a, wn_b, wn_w, 0);
       });
    lc("e1e2f_wn_loop_invariant_wrong_claim_fail", "the same claiming v[1].s.q == 6: the invariant fails on entry",
       [=](Kit& k)
       {
           k.fail("invariant-entry", cell_loop(k, mk_wn(k), wn_a, wn_b, wn_w, 1).claim.loc);
       });
    lc("e1e2f_wn_zero_fill", "the zero fill of an array of WN: s.p, s.q and every cell of m are zero and set",
       [=](Kit& k)
       {
           StructType* W {mk_wn(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W)};
           const Expr* a {k.eq(k.deref(mat_place(k, v, N(k, "1"), 1, N(k, "1"), N(k, "2"))), N(k, "0"))};
           const Expr* b {k.eq(k.deref(nest_place(k, v, N(k, "1"), 0, 1)), N(k, "0"))};
           const Expr* c {k.eq(k.deref(nest_place(k, v, N(k, "0"), 0, 0)), N(k, "0"))};
           f->body = k.blkc({k.decl(v, nullptr), k.chk(k.land(k.land(a, b), c))});
           k.done(f);
       });
    lc("e1e2f_wn_zero_fill_wrong_fail", "the same checking v[1].s.q == 1: fails",
       [=](Kit& k)
       {
           StructType* W {mk_wn(k)};
           Function* f {k.fn("f", k.vd)};
           Var* v {arr(k, f, W)};
           const Stmt* s {k.chk(k.eq(k.deref(nest_place(k, v, N(k, "1"), 0, 1)), N(k, "1")))};
           f->body = k.blkc({k.decl(v, nullptr), s});
           k.done(f);
           k.fail("check", s->loc);
       });
}

// ---- decision 0064 item 13, "Three dimensions" (slice 2h): TWO PLACES IN ONE CONTRACT with a range over the MATRICES of a matrix-row parameter among them: beside a cell atom, a range of scalars, a structure atom and a second range over matrices ----
void define_three_dim_matrix_parameter_pairing_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto mptr = [](Kit& k)
    {
        return k.ptr(e1e2f_mp_matrix(k));
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto cplace = [=](Kit& k, Function* f, int pi, const Expr* i, const Expr* j, const Expr* l)
    {
        const Expr* m {k.b.elem_addr(k.pv(f, pi), i, k.at())};
        const Expr* r {k.b.elem_addr(m, j, k.at())};
        return k.b.elem_addr(r, l, k.at());
    };
    auto cget = [=](Kit& k, Function* f, int pi, const char* i, const char* j, const char* l)
    {
        return k.deref(cplace(k, f, pi, N(k, i), N(k, j), N(k, l)));
    };
    // the atom of kind `kind` on parameter `pi` (a range over matrices when `count` >= 0: its count is parameter `count`, else a cell atom)
    auto rng = [=](Kit& k, Function* f, AtomKind kind, int pi, int count, int amount)
    {
        return k.b.range_atom(kind, fx(k, f, pi), fx(k, f, count), amount, k.at());
    };
    auto cel = [=](Kit& k, Function* f, AtomKind kind, int pi, int amount)
    {
        return k.b.atom(kind, fx(k, f, pi), amount, k.at());
    };
    // ---- the definition: a matrix range beside a cell atom, a range of scalars, a second range over matrices ----
    // void f(int (*a)[2][3], int n, <second place>) requires(owns_range(a, n) && n > 1 && <second>) ensures(owns_range(a, n) && <second>) { <writes>; check(<claims>) }
    enum Second
    {
        Cell,
        Scalars,
        Matrices
    };
    const auto defn = [=](Kit& k, Second second, int claim) -> const Stmt*
    {
        Function* f {nullptr};
        const Stmt* chk {nullptr};
        if (second == Cell)
        {
            f = k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}, {"q", k.ptr(k.i32)}});
            k.req(f, k.land(k.land(rng(k, f, AtomKind::OwnsRange, 0, 1, 0), k.gt(fx(k, f, 1), N(k, "1"))),
                            cel(k, f, AtomKind::Owns, 2, 1)));
            k.ens(f, k.land(rng(k, f, AtomKind::OwnsRange, 0, 1, 0), cel(k, f, AtomKind::Owns, 2, 1)));
            const Expr* other {k.deref(k.pv(f, 2))};
            chk =
                k.chk(k.land(k.eq(other, N(k, "1")), k.eq(cget(k, f, 0, "1", "1", "2"), N(k, claim == 0 ? "7" : "8"))));
            f->body = k.blkc({k.store(k.pv(f, 2), N(k, "1")),
                              k.store(cplace(k, f, 0, N(k, "1"), N(k, "1"), N(k, "2")), N(k, "7")), chk});
        }
        else if (second == Scalars)
        {
            f = k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}, {"p", k.ptr(k.i32)}, {"m", k.i32}});
            k.req(f, k.land(k.land(k.land(rng(k, f, AtomKind::OwnsRange, 0, 1, 0), k.gt(fx(k, f, 1), N(k, "1"))),
                                   k.land(rng(k, f, AtomKind::OwnsRange, 2, 3, 1), k.gt(fx(k, f, 3), N(k, "1")))),
                            k.lt(fx(k, f, 3), N(k, "100"))));
            k.ens(f, k.land(rng(k, f, AtomKind::OwnsRange, 0, 1, 0), rng(k, f, AtomKind::OwnsRange, 2, 3, 1)));
            const Expr* other {k.deref(k.b.elem_addr(k.pv(f, 2), N(k, "1"), k.at()))};
            chk =
                k.chk(k.land(k.eq(other, N(k, "1")), k.eq(cget(k, f, 0, "1", "1", "2"), N(k, claim == 0 ? "7" : "8"))));
            f->body = k.blkc({k.store(k.b.elem_addr(k.pv(f, 2), N(k, "1"), k.at()), N(k, "1")),
                              k.store(cplace(k, f, 0, N(k, "1"), N(k, "1"), N(k, "2")), N(k, "7")), chk});
        }
        else
        {
            f = k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}, {"b", mptr(k)}, {"m", k.i32}});
            k.req(f, k.land(k.land(k.land(rng(k, f, AtomKind::OwnsRange, 0, 1, 0), k.gt(fx(k, f, 1), N(k, "1"))),
                                   k.land(rng(k, f, AtomKind::OwnsRange, 2, 3, 1), k.gt(fx(k, f, 3), N(k, "1")))),
                            k.lt(fx(k, f, 3), N(k, "100"))));
            k.ens(f, k.land(rng(k, f, AtomKind::OwnsRange, 0, 1, 0), rng(k, f, AtomKind::OwnsRange, 2, 3, 1)));
            const Expr* other {cget(k, f, 2, "1", "1", "2")};
            chk =
                k.chk(k.land(k.eq(other, N(k, "1")), k.eq(cget(k, f, 0, "1", "1", "2"), N(k, claim == 0 ? "7" : "8"))));
            f->body = k.blkc({k.store(cplace(k, f, 2, N(k, "1"), N(k, "1"), N(k, "2")), N(k, "1")),
                              k.store(cplace(k, f, 0, N(k, "1"), N(k, "1"), N(k, "2")), N(k, "7")), chk});
        }
        k.done(f);
        return chk;
    };
    lc("e1e2f_mpair_cell_beside_the_range",
       "void f(int (*a)[2][3], int n, int *q) requires(owns_range(a, n) && n > 1 && owns(*q)) ensures(the same) { *q = 1; a[1][1][2] = 7; check(*q == 1 && a[1][1][2] == 7); }: the cell and the matrices' cell are two objects",
       [=](Kit& k)
       {
           defn(k, Cell, 0);
       });
    lc("e1e2f_mpair_cell_beside_the_range_wrong_fail", "the same checking a[1][1][2] == 8: fails",
       [=](Kit& k)
       {
           k.fail("check", defn(k, Cell, 1)->loc);
       });
    lc("e1e2f_mpair_scalars_beside_the_range",
       "a range of scalars p[0..m) beside the matrices: p[1] and a[1][1][2] are two objects",
       [=](Kit& k)
       {
           defn(k, Scalars, 0);
       });
    lc("e1e2f_mpair_scalars_beside_the_range_wrong_fail", "the same checking a[1][1][2] == 8: fails",
       [=](Kit& k)
       {
           k.fail("check", defn(k, Scalars, 1)->loc);
       });
    lc("e1e2f_mpair_two_matrix_ranges", "two ranges over matrices: b[1][1][2] and a[1][1][2] are two objects",
       [=](Kit& k)
       {
           defn(k, Matrices, 0);
       });
    lc("e1e2f_mpair_two_matrix_ranges_wrong_fail", "the same checking a[1][1][2] == 8: fails",
       [=](Kit& k)
       {
           k.fail("check", defn(k, Matrices, 1)->loc);
       });
    // ---- calls: a callee with two places, one of them a range over matrices, called with distinct objects, with objects that share cells, and through a forwarding function ----
    // g(int (*b)[2][3], int m, <second>) requires(<kind>_range(b, m) && m > 0 && <second>) ensures(the same)   (no body); `second`: a cell atom on `int *q`, a range of scalars on `int *p, int c`, a range over matrices on `int (*d)[2][3], int e`
    const auto mkg = [=](Kit& k, Second second, bool owns) -> Function*
    {
        const AtomKind kr {owns ? AtomKind::OwnsRange : AtomKind::ReadsRange};
        const AtomKind kc {owns ? AtomKind::Owns : AtomKind::Reads};
        Function* g {nullptr};
        if (second == Cell)
        {
            g = k.fn("g", k.vd, {{"b", mptr(k)}, {"m", k.i32}, {"q", k.ptr(k.i32)}});
            k.req(g, k.land(k.land(rng(k, g, kr, 0, 1, 0), k.gt(fx(k, g, 1), N(k, "0"))), cel(k, g, kc, 2, 1)));
            k.ens(g, k.land(rng(k, g, kr, 0, 1, 0), cel(k, g, kc, 2, 1)));
        }
        else if (second == Scalars)
        {
            g = k.fn("g", k.vd, {{"b", mptr(k)}, {"m", k.i32}, {"p", k.ptr(k.i32)}, {"c", k.i32}});
            k.req(g, k.land(k.land(rng(k, g, kr, 0, 1, 0), k.gt(fx(k, g, 1), N(k, "0"))), rng(k, g, kr, 2, 3, 1)));
            k.ens(g, k.land(rng(k, g, kr, 0, 1, 0), rng(k, g, kr, 2, 3, 1)));
        }
        else
        {
            g = k.fn("g", k.vd, {{"b", mptr(k)}, {"m", k.i32}, {"d", mptr(k)}, {"e", k.i32}});
            k.req(g, k.land(k.land(rng(k, g, kr, 0, 1, 0), k.gt(fx(k, g, 1), N(k, "0"))), rng(k, g, kr, 2, 3, 1)));
            k.ens(g, k.land(rng(k, g, kr, 0, 1, 0), rng(k, g, kr, 2, 3, 1)));
        }
        k.trusted(g);
        return g;
    };
    struct CallOut
    {
        const Expr* call {nullptr};
        const Stmt* chk {nullptr};
    };
    // int f(void) { int c[2][2][3] = {0}; int x = 0; int p[4] = {0}; int d[2][2][3] = {0}; g(<args>); [check(<claim>);] return 0; }
    // `arg2`/`arg3`: the call's remaining arguments as builders of (cube, x, p); `claim`: 0 none, 1 c[1][1][2] == 0 && x == 0, 2 check(false)
    using ArgFn = std::function<std::vector<const Expr*>(Kit&, Var*, Var*, Var*, Var*)>;
    const auto call_in_main = [=](Kit& k, Second second, bool owns, const ArgFn& args, int claim) -> CallOut
    {
        Function* g {mkg(k, second, owns)};
        Function* f {k.fn("f", k.i32)};
        Var* c {f->new_local("c", k.prog.array_of(e1e2f_mp_matrix(k), 2U), k.at())};
        f->mark_address_taken(c);
        c->zero_filled = true;
        Var* x {f->new_local("x", k.i32, k.at())};
        f->mark_address_taken(x);
        Var* p {f->new_local("p", k.prog.array_of(k.i32, 4U), k.at())};
        f->mark_address_taken(p);
        p->zero_filled = true;
        Var* d {f->new_local("d", k.prog.array_of(e1e2f_mp_matrix(k), 2U), k.at())};
        f->mark_address_taken(d);
        d->zero_filled = true;
        CallOut out;
        out.call = k.call(g, args(k, c, x, p, d));
        std::vector<const Stmt*> body {k.decl(c, nullptr), k.decl(x, N(k, "0")), k.decl(p, nullptr), k.decl(d, nullptr),
                                       k.es(out.call)};
        if (claim == 1)
        {
            const Expr* r {k.b.elem_addr(k.b.elem_addr(k.addr(c), N(k, "1"), k.at()), N(k, "1"), k.at())};
            out.chk =
                k.chk(k.land(k.eq(k.deref(k.b.elem_addr(r, N(k, "2"), k.at())), N(k, "0")), k.eq(k.v(x), N(k, "0"))));
            body.push_back(out.chk);
        }
        else if (claim == 3)
        {
            out.chk = k.chk(k.eq(k.v(x), N(k, "0")));
            body.push_back(out.chk);
        }
        else if (claim == 2)
        {
            out.chk = k.chk(k.no());
            body.push_back(out.chk);
        }
        body.push_back(k.ret(N(k, "0")));
        f->body = k.blkc(std::move(body));
        k.done(f);
        return out;
    };
    auto mat0 = [=](Kit& k, Var* c)
    {
        return k.b.elem_addr(k.addr(c), N(k, "0"), k.at());
    };
    auto cube_cell = [=](Kit& k, Var* c, const char* i, const char* j, const char* l)
    {
        const Expr* m {k.b.elem_addr(k.addr(c), N(k, i), k.at())};
        const Expr* r {k.b.elem_addr(m, N(k, j), k.at())};
        return k.b.elem_addr(r, N(k, l), k.at());
    };
    const ArgFn cell_x {[=](Kit& k, Var* c, Var* x, Var*, Var*) -> std::vector<const Expr*>
                        {
                            return {mat0(k, c), N(k, "2"), k.addr(x)};
                        }};
    const ArgFn cell_inside {[=](Kit& k, Var* c, Var*, Var*, Var*) -> std::vector<const Expr*>
                             {
                                 return {mat0(k, c), N(k, "2"), cube_cell(k, c, "1", "1", "2")};
                             }};
    const ArgFn scalars_p {[=](Kit& k, Var* c, Var*, Var* p, Var*) -> std::vector<const Expr*>
                           {
                               return {mat0(k, c), N(k, "2"), k.b.elem_addr(k.addr(p), N(k, "0"), k.at()), N(k, "4")};
                           }};
    const ArgFn scalars_row {[=](Kit& k, Var* c, Var*, Var*, Var*) -> std::vector<const Expr*>
                             {
                                 return {mat0(k, c), N(k, "2"), cube_cell(k, c, "1", "1", "0"), N(k, "3")};
                             }};
    const ArgFn mats_disjoint {[=](Kit& k, Var* c, Var*, Var*, Var* d) -> std::vector<const Expr*>
                               {
                                   return {mat0(k, c), N(k, "2"), mat0(k, d), N(k, "2")};
                               }};
    const ArgFn mats_same {[=](Kit& k, Var* c, Var*, Var*, Var*) -> std::vector<const Expr*>
                           {
                               return {mat0(k, c), N(k, "2"), mat0(k, c), N(k, "2")};
                           }};
    const ArgFn mats_overlap {[=](Kit& k, Var* c, Var*, Var*, Var*) -> std::vector<const Expr*>
                              {
                                  return {mat0(k, c), N(k, "2"), mat0(k, c), N(k, "1")};
                              }};
    lc("e1e2f_mpair_call_cell_reads",
       "g(c, 2, &x) with reads_range over the matrices and reads(*q): both are borrowed and returned, c[1][1][2] == 0 && x == 0 is kept",
       [=](Kit& k)
       {
           call_in_main(k, Cell, false, cell_x, 1);
       });
    lc("e1e2f_mpair_call_cell_owns_loses_the_values_fail",
       "the same with a callee that owns both: the value of x is lost (check x == 0)",
       [=](Kit& k)
       {
           k.fail("check", call_in_main(k, Cell, true, cell_x, 3).chk->loc);
       });
    lc("e1e2f_mpair_call_cell_owns_vacuity_fail",
       "g(c, 2, &x) with a callee that owns both, then check(false): the call passes and the check is reached",
       [=](Kit& k)
       {
           k.fail("check", call_in_main(k, Cell, true, cell_x, 2).chk->loc);
       });
    lc("e1e2f_mpair_call_cell_inside_the_matrices_fail",
       "g(c, 2, &c[1][1][2]) with a callee that owns both: the cell is one of the matrices' cells, the call fails",
       [=](Kit& k)
       {
           k.fail_only("permission", call_in_main(k, Cell, true, cell_inside, 0).call->loc, 1U, 0U,
                       "which may be one object");
       });
    lc("e1e2f_mpair_call_scalars_owns_vacuity_fail",
       "g(c, 2, p, 4) with a callee that owns both a range over matrices and a range of scalars of another object, then check(false): the call passes",
       [=](Kit& k)
       {
           k.fail("check", call_in_main(k, Scalars, true, scalars_p, 2).chk->loc);
       });
    lc("e1e2f_mpair_call_scalars_reads", "the same reading both: c[1][1][2] == 0 && x == 0 is kept",
       [=](Kit& k)
       {
           call_in_main(k, Scalars, false, scalars_p, 1);
       });
    lc("e1e2f_mpair_call_scalars_in_a_row_fail",
       "g(c, 2, &c[1][1][0], 3) with a callee that owns both: the range of scalars is a row of the matrices, the call fails",
       [=](Kit& k)
       {
           k.fail_only("permission", call_in_main(k, Scalars, true, scalars_row, 0).call->loc, 1U, 0U,
                       "which may be one object");
       });
    lc("e1e2f_mpair_call_matrices_disjoint_owns_vacuity_fail",
       "g(c, 2, d, 2) with a callee that owns both ranges, then check(false): two cubes are two objects, the call passes",
       [=](Kit& k)
       {
           k.fail("check", call_in_main(k, Matrices, true, mats_disjoint, 2).chk->loc);
       });
    lc("e1e2f_mpair_call_matrices_disjoint_reads", "the same reading both: c[1][1][2] == 0 is kept",
       [=](Kit& k)
       {
           call_in_main(k, Matrices, false, mats_disjoint, 1);
       });
    lc("e1e2f_mpair_call_matrices_same_fail",
       "g(c, 2, c, 2) with a callee that owns both ranges: one object twice, the call fails",
       [=](Kit& k)
       {
           k.fail_only("permission", call_in_main(k, Matrices, true, mats_same, 0).call->loc, 1U, 0U,
                       "which may be one object");
       });
    lc("e1e2f_mpair_call_matrices_overlap_fail",
       "g(c, 2, c, 1) with a callee that owns both ranges: matrix 0 is in both, the call fails",
       [=](Kit& k)
       {
           k.fail_only("permission", call_in_main(k, Matrices, true, mats_overlap, 0).call->loc, 1U, 0U,
                       "which may be one object");
       });
    // ---- forwarding: a function that holds both places forwards them to a callee with two places ----
    // void f(int (*a)[2][3], int n, int *q) requires(owns_range(a, n) && n > 1 && owns(*q)) ensures(the same) { g(a, n, q); [check(false);] }
    const auto fwd_cell = [=](Kit& k, int vac) -> const Stmt*
    {
        Function* g {mkg(k, Cell, true)};
        Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}, {"q", k.ptr(k.i32)}})};
        k.req(f, k.land(k.land(rng(k, f, AtomKind::OwnsRange, 0, 1, 0), k.gt(fx(k, f, 1), N(k, "1"))),
                        cel(k, f, AtomKind::Owns, 2, 1)));
        k.ens(f, k.land(rng(k, f, AtomKind::OwnsRange, 0, 1, 0), cel(k, f, AtomKind::Owns, 2, 1)));
        const Stmt* c {vac != 0 ? k.chk(k.no()) : nullptr};
        std::vector<const Stmt*> body {k.es(k.call(g, {k.pv(f, 0), k.pv(f, 1), k.pv(f, 2)}))};
        if (c != nullptr)
        {
            body.push_back(c);
        }
        f->body = k.blkc(std::move(body));
        k.done(f);
        return c;
    };
    lc("e1e2f_mpair_forward_cell",
       "f(a, n, q) forwards its range and its cell to a callee that owns both and returns them",
       [=](Kit& k)
       {
           fwd_cell(k, 0);
       });
    lc("e1e2f_mpair_forward_cell_vacuity", "the same with check(false) after the call: it fails",
       [=](Kit& k)
       {
           k.fail("check", fwd_cell(k, 1)->loc);
       });
    // void f(int (*a)[2][3], int n) requires(owns_range(a, n) && n > 1) ensures(owns_range(a, n)) { g(a, n, a, n); }   with g owning two ranges over matrices
    lc("e1e2f_mpair_forward_one_range_twice_fail",
       "f(a, n) gives its one range to a callee as both of its ranges: the pairing row fails at the call (permission)",
       [=](Kit& k)
       {
           Function* g {mkg(k, Matrices, true)};
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}})};
           k.req(f, k.land(rng(k, f, AtomKind::OwnsRange, 0, 1, 0), k.gt(fx(k, f, 1), N(k, "1"))));
           k.ens(f, rng(k, f, AtomKind::OwnsRange, 0, 1, 0));
           const Expr* callx {k.call(g, {k.pv(f, 0), k.pv(f, 1), k.pv(f, 0), k.pv(f, 1)})};
           f->body = k.blk({k.es(callx)});
           k.done(f);
           k.fail_only("permission", callx->loc, 1U, 0U, "which may be one object");
       });
    lc("e1e2f_mpair_forward_two_ranges",
       "f(a, n, b, m) holding two ranges over matrices forwards (a, n, b, m): the callee's two ranges are f's two (the same pairing as f's own atoms)",
       [=](Kit& k)
       {
           Function* g {mkg(k, Matrices, true)};
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}, {"b", mptr(k)}, {"m", k.i32}})};
           k.req(f, k.land(k.land(rng(k, f, AtomKind::OwnsRange, 0, 1, 0), k.gt(fx(k, f, 1), N(k, "1"))),
                           rng(k, f, AtomKind::OwnsRange, 2, 3, 1)));
           k.ens(f, k.land(rng(k, f, AtomKind::OwnsRange, 0, 1, 0), rng(k, f, AtomKind::OwnsRange, 2, 3, 1)));
           f->body = k.blk({k.es(k.call(g, {k.pv(f, 0), k.pv(f, 1), k.pv(f, 2), k.pv(f, 3)}))});
           k.done(f);
       });
    // ---- a structure atom beside the range: struct S { int x; }; void g(int (*b)[2][3], int m, struct S *s) requires(owns_range(b, m) && owns(*s)) ensures(the same) ----
    const auto struct_case = [=](Kit& k, bool call_it, bool vac) -> const Stmt*
    {
        StructType* S {k.strukt("S", {{"x", k.i32}})};
        Function* g {k.fn("g", k.vd, {{"b", mptr(k)}, {"m", k.i32}, {"s", k.ptr(k.st(S))}})};
        k.req(g, k.land(k.land(rng(k, g, AtomKind::OwnsRange, 0, 1, 0), k.gt(fx(k, g, 1), N(k, "0"))),
                        cel(k, g, AtomKind::Owns, 2, 1)));
        k.ens(g, k.land(rng(k, g, AtomKind::OwnsRange, 0, 1, 0), cel(k, g, AtomKind::Owns, 2, 1)));
        const Expr* xs {k.b.member_addr(k.pv(g, 2), 0, k.at())};
        if (!call_it)
        {
            g->body = k.blk(
                {k.store(xs, N(k, "1")),
                 k.store(k.b.elem_addr(k.b.elem_addr(k.b.elem_addr(k.pv(g, 0), N(k, "0"), k.at()), N(k, "1"), k.at()),
                                       N(k, "2"), k.at()),
                         N(k, "7"))});
            k.done(g);
            return nullptr;
        }
        k.trusted(g);
        Function* f {k.fn("f", k.vd)};
        Var* c {f->new_local("c", k.prog.array_of(e1e2f_mp_matrix(k), 2U), k.at())};
        f->mark_address_taken(c);
        c->zero_filled = true;
        Var* s {k.scell(f, "s", S)};
        const Stmt* ck {vac ? k.chk(k.no()) : nullptr};
        std::vector<const Stmt*> body {
            k.decl(c, nullptr), k.decl(s, nullptr), k.store(k.b.member_addr(k.addr(s), 0, k.at()), N(k, "0")),
            k.es(k.call(g, {k.b.elem_addr(k.addr(c), N(k, "0"), k.at()), N(k, "2"), k.addr(s)}))};
        if (ck != nullptr)
        {
            body.push_back(ck);
        }
        f->body = k.blkc(std::move(body));
        k.done(f);
        return ck;
    };
    lc("e1e2f_mpair_struct_beside_the_range_body",
       "void g(int (*b)[2][3], int m, struct S *s) requires(owns_range(b, m) && m > 0 && owns(*s)): the body writes s->x and b[0][1][2]",
       [=](Kit& k)
       {
           struct_case(k, false, false);
       });
    lc("e1e2f_mpair_struct_beside_the_range_call_vacuity_fail",
       "g(c, 2, &s) with a local cube and a local structure, then check(false): the call passes and the check is reached",
       [=](Kit& k)
       {
           k.fail("check", struct_case(k, true, true)->loc);
       });
    // ---- two calls in ONE expression: a callee over matrices beside a callee over scalars (the sequencing pairs) ----
    // int wm(int (*b)[2][3], int m) requires(owns_range(b, m)); int ws(int *p, int c) requires(owns_range(p, c)); int f(void) { int c[2][2][3] = {0}; int p[4] = {0}; return wm(c, 2) + ws(<arg>, <n>); }
    const auto two_calls_mixed = [=](Kit& k, bool in_row) -> const Expr*
    {
        Function* wm {k.fn("wm", k.i32, {{"b", mptr(k)}, {"m", k.i32}})};
        k.req(wm, rng(k, wm, AtomKind::OwnsRange, 0, 1, 0));
        k.ens(wm, rng(k, wm, AtomKind::OwnsRange, 0, 1, 0));
        k.trusted(wm);
        Function* ws {k.fn("ws", k.i32, {{"p", k.ptr(k.i32)}, {"c", k.i32}})};
        k.req(ws, rng(k, ws, AtomKind::OwnsRange, 0, 1, 0));
        k.ens(ws, rng(k, ws, AtomKind::OwnsRange, 0, 1, 0));
        k.trusted(ws);
        Function* f {k.fn("f", k.i32)};
        Var* c {f->new_local("c", k.prog.array_of(e1e2f_mp_matrix(k), 2U), k.at())};
        f->mark_address_taken(c);
        c->zero_filled = true;
        Var* p {f->new_local("p", k.prog.array_of(k.i32, 4U), k.at())};
        f->mark_address_taken(p);
        p->zero_filled = true;
        const Expr* c1 {k.call(wm, {k.b.elem_addr(k.addr(c), N(k, "0"), k.at()), N(k, "2")})};
        const Expr* arg {
            in_row ? k.b.elem_addr(k.b.elem_addr(k.b.elem_addr(k.addr(c), N(k, "1"), k.at()), N(k, "1"), k.at()),
                                   N(k, "0"), k.at())
                   : k.b.elem_addr(k.addr(p), N(k, "0"), k.at())};
        const Expr* c2 {k.call(ws, {arg, N(k, in_row ? "3" : "4")})};
        f->body = k.blkc(
            {k.decl(c, nullptr), k.decl(p, nullptr), k.es(k.add(k.cv(k.i64, c1), k.cv(k.i64, c2))), k.ret(N(k, "0"))});
        k.done(f);
        return c2;
    };
    lc("e1e2f_mpair_two_calls_matrices_and_scalars_in_one_expression",
       "wm(c, 2) + ws(p, 4): a range over matrices and a range of scalars of another object, both owned, in one expression: nothing is unsequenced",
       [=](Kit& k)
       {
           two_calls_mixed(k, false);
       });
    lc("e1e2f_mpair_two_calls_matrices_and_a_row_in_one_expression_fail",
       "wm(c, 2) + ws(&c[1][1][0], 3): the scalars are a row of the matrices, both owned, in one expression: unsequenced",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", two_calls_mixed(k, true)->loc, 1U, 0U);
       });
    // ---- loops in a function that holds a range over matrices beside a cell ----
    // void f(int (*a)[2][3], int n, int *q) requires(owns_range(a, n) && n > 0 && n < 100 && owns(*q)) ensures(the same)
    //   { int i = 0; *q = 5; while (i < n) inv 0 <= i <= n && *q == <5|6> decreases n - i { a[i][0][0] = 1; [*q = 7;] i++; } check(*q == 5); }
    // `mode`: 0 the loop, 1 claims *q == 6, 2 the body writes *q
    const auto loop_cell = [=](Kit& k, int mode) -> Clause
    {
        Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}, {"q", k.ptr(k.i32)}})};
        k.req(f, k.land(k.land(k.land(rng(k, f, AtomKind::OwnsRange, 0, 1, 0), k.gt(fx(k, f, 1), N(k, "0"))),
                               k.lt(fx(k, f, 1), N(k, "100"))),
                        cel(k, f, AtomKind::Owns, 2, 1)));
        k.ens(f, k.land(rng(k, f, AtomKind::OwnsRange, 0, 1, 0), cel(k, f, AtomKind::Owns, 2, 1)));
        Var* i {f->new_local("i", k.i32, k.at())};
        const Clause claim {k.cl(k.eq(k.deref(k.pv(f, 2)), N(k, mode == 1 ? "6" : "5")))};
        std::vector<const Stmt*> bs {k.store(cplace(k, f, 0, k.v(i), N(k, "0"), N(k, "0")), N(k, "1"))};
        if (mode == 2)
        {
            bs.push_back(k.store(k.pv(f, 2), N(k, "7")));
        }
        bs.push_back(k.asg(i, k.add(k.v(i), N(k, "1"))));
        const Stmt* loop {k.whl(k.lt(k.v(i), k.pv(f, 1)),
                                {k.cl(k.land(k.ge(k.v(i), N(k, "0")), k.le(k.v(i), k.pv(f, 1)))), claim},
                                {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, k.blkc(bs))};
        f->body = k.blkc({k.decl(i, N(k, "0")), k.store(k.pv(f, 2), N(k, "5")), loop,
                          k.chk(mode == 0 ? k.eq(k.deref(k.pv(f, 2)), N(k, "5")) : k.yes())});
        k.done(f);
        return claim;
    };
    lc("e1e2f_mpair_loop_cell_kept",
       "a loop writing cells of the matrices keeps *q == 5 of the cell beside the range: the two places are two objects, the case split on the cell against the range's first cell decides it",
       [=](Kit& k)
       {
           loop_cell(k, 0);
       });
    lc("e1e2f_mpair_loop_cell_wrong_claim_fail", "the same claiming *q == 6: the invariant fails on entry",
       [=](Kit& k)
       {
           k.fail("invariant-entry", loop_cell(k, 1).loc);
       });
    lc("e1e2f_mpair_loop_cell_written_fail", "the same with the body writing *q = 7: *q == 5 is not preserved",
       [=](Kit& k)
       {
           k.fail("invariant-preserved", loop_cell(k, 2).loc);
       });
    // void f(int (*a)[2][3], int n) requires(owns_range(a, n) && n > 1) ensures(owns_range(a, n)) { g(a, n, &a[1][1][2]); }  with g owning a range over matrices and a cell
    lc("e1e2f_mpair_forward_cell_inside_fail",
       "f(a, n) gives a callee its range and one cell of it as the callee's two places: the pairing row fails at the call (permission)",
       [=](Kit& k)
       {
           Function* g {mkg(k, Cell, true)};
           Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}})};
           k.req(f, k.land(rng(k, f, AtomKind::OwnsRange, 0, 1, 0), k.gt(fx(k, f, 1), N(k, "1"))));
           k.ens(f, rng(k, f, AtomKind::OwnsRange, 0, 1, 0));
           const Expr* callx {k.call(g, {k.pv(f, 0), k.pv(f, 1), cplace(k, f, 0, N(k, "1"), N(k, "1"), N(k, "2"))})};
           f->body = k.blk({k.es(callx)});
           k.done(f);
           k.fail_only("permission", callx->loc, 1U, 0U, "which may be one object");
       });
    // ---- loops in a function that holds a range over matrices beside a range of scalars ----
    // void f(int (*a)[2][3], int n, int *p, int c) requires(<kind>_range(a, n) && n > 0 && n < 100 && <kind>_range(p, c) && c > 0 && a[0][0][0] == 7 && p[0] == 3) ensures(the same)
    //   { int i = 0; while (i < n) inv 0 <= i <= n && a[0][0][0] == 7 && p[0] == <3|4> decreases n - i { t = a[i][0][0]; [a[i][0][0] = 7;] [p[0] = 4;] i++; } check(p[0] == 3); }
    // `mode`: 0 the loop reads (reads_range both), 1 claims p[0] == 4, 2 owns both and the body writes a[i][0][0] = 7 (the values kept), 3 owns both and the body writes p[0] = 4
    const auto loop_scalars = [=](Kit& k, int mode) -> Clause
    {
        const bool owns {mode >= 2};
        const AtomKind kind {owns ? AtomKind::OwnsRange : AtomKind::ReadsRange};
        Function* f {k.fn("f", k.vd, {{"a", mptr(k)}, {"n", k.i32}, {"p", k.ptr(k.i32)}, {"c", k.i32}})};
        const Expr* p0 {k.b.elem_addr(k.F(f, 2), N(k, "0"), k.at())};
        const Expr* a000 {k.deref(k.b.elem_addr(
            k.b.elem_addr(k.b.elem_addr(k.F(f, 0), N(k, "0"), k.at()), N(k, "0"), k.at()), N(k, "0"), k.at()))};
        k.req(f, k.land(k.land(k.land(rng(k, f, kind, 0, 1, 0), rng(k, f, kind, 2, 3, 1)),
                               k.land(k.gt(fx(k, f, 1), N(k, "0")), k.lt(fx(k, f, 1), N(k, "100")))),
                        k.land(k.land(k.gt(fx(k, f, 3), N(k, "0")), k.eq(a000, N(k, "7"))),
                               k.eq(k.deref(p0), N(k, "3")))));
        k.ens(f, k.land(rng(k, f, kind, 0, 1, 0), rng(k, f, kind, 2, 3, 1)));
        Var* i {f->new_local("i", k.i32, k.at())};
        Var* t {f->new_local("t", k.i32, k.at())};
        const Expr* pl {k.deref(k.b.elem_addr(k.pv(f, 2), N(k, "0"), k.at()))};
        const Clause claim {k.cl(k.eq(pl, N(k, mode == 1 ? "4" : "3")))};
        std::vector<const Stmt*> bs {k.asg(t, k.deref(cplace(k, f, 0, k.v(i), N(k, "0"), N(k, "0"))))};
        if (mode == 2)
        {
            bs.push_back(k.store(cplace(k, f, 0, k.v(i), N(k, "0"), N(k, "0")), N(k, "7")));
        }
        if (mode == 3)
        {
            bs.push_back(k.store(k.b.elem_addr(k.pv(f, 2), N(k, "0"), k.at()), N(k, "4")));
        }
        bs.push_back(k.asg(i, k.add(k.v(i), N(k, "1"))));
        const Expr* ra000 {k.deref(cplace(k, f, 0, N(k, "0"), N(k, "0"), N(k, "0")))};
        const Stmt* loop {k.whl(
            k.lt(k.v(i), k.pv(f, 1)),
            {k.cl(k.land(k.ge(k.v(i), N(k, "0")), k.le(k.v(i), k.pv(f, 1)))), k.cl(k.eq(ra000, N(k, "7"))), claim},
            {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, k.blkc(bs))};
        f->body = k.blkc({k.decl(i, N(k, "0")), k.decl(t, N(k, "0")), loop});
        k.done(f);
        return claim;
    };
    lc("e1e2f_mpair_loop_scalars_reads",
       "a loop reading a[i][0][0] over reads_range(a, n) beside reads_range(p, c): a[0][0][0] == 7 and p[0] == 3 are kept (the two read places share the field, each place's amount sum covers the cells the other holds)",
       [=](Kit& k)
       {
           loop_scalars(k, 0);
       });
    lc("e1e2f_mpair_loop_scalars_reads_wrong_claim_fail", "the same claiming p[0] == 4: the invariant fails on entry",
       [=](Kit& k)
       {
           k.fail("invariant-entry", loop_scalars(k, 1).loc);
       });
    lc("e1e2f_mpair_loop_scalars_owns_kept",
       "the same over owns_range both, the body writing a[i][0][0] = 7: p[0] == 3 and a[0][0][0] == 7 are kept (the cells are two objects)",
       [=](Kit& k)
       {
           loop_scalars(k, 2);
       });
    lc("e1e2f_mpair_loop_scalars_owns_written_fail",
       "the same with the body writing p[0] = 4: p[0] == 3 is not preserved",
       [=](Kit& k)
       {
           k.fail("invariant-preserved", loop_scalars(k, 3).loc);
       });
    // ---- a range over structures beside the range over matrices (the structure's leaf x is an int cell, the field of the matrices' cells) ----
    // struct S { int x; }; void g(int (*b)[2][3], int m, struct S *s, int c) requires(owns_range(b, m) && owns_range(s, c)) ensures(the same)
    // int f(void) { int c[2][2][3] = {0}; struct S v[2] = {0}; g(c, 2, v, 2); check(false); }  with v[<alias>]: the structures' range is c's matrices' cell (not expressible: the cube's cells are ints)
    lc("e1e2f_mpair_call_structures_owns_vacuity_fail",
       "g(c, 2, v, 2) with a callee that owns a range over matrices and a range over structures with an int member, then check(false): two objects of one cell field, the pairing rows pass and the check is reached",
       [=](Kit& k)
       {
           StructType* S {k.strukt("S", {{"x", k.i32}})};
           Function* g {k.fn("g", k.vd, {{"b", mptr(k)}, {"m", k.i32}, {"s", k.ptr(k.st(S))}, {"c", k.i32}})};
           k.req(g, k.land(k.land(rng(k, g, AtomKind::OwnsRange, 0, 1, 0), k.gt(fx(k, g, 1), N(k, "0"))),
                           rng(k, g, AtomKind::OwnsRange, 2, 3, 1)));
           k.ens(g, k.land(rng(k, g, AtomKind::OwnsRange, 0, 1, 0), rng(k, g, AtomKind::OwnsRange, 2, 3, 1)));
           k.trusted(g);
           Function* f {k.fn("f", k.vd)};
           Var* c {f->new_local("c", k.prog.array_of(e1e2f_mp_matrix(k), 2U), k.at())};
           f->mark_address_taken(c);
           c->zero_filled = true;
           Var* v {f->new_local("v", k.prog.array_of(k.st(S), 2U), k.at())};
           f->mark_address_taken(v);
           v->zero_filled = true;
           const Stmt* ck {k.chk(k.no())};
           f->body = k.blkc({k.decl(c, nullptr), k.decl(v, nullptr),
                             k.es(k.call(g, {k.b.elem_addr(k.addr(c), N(k, "0"), k.at()), N(k, "2"),
                                             k.b.elem_addr(k.addr(v), N(k, "0"), k.at()), N(k, "2")})),
                             ck});
           k.done(f);
           k.fail("check", ck->loc);
       });
}

// ---- audit A3, finding 2: a range over the MATRICES of a cube against a range over ROWS (`int b[][3]`) that is a matrix `c[i]` of the same cube: the general branch of leaf_ranges_disjoint ----
void define_three_dim_matrices_against_rows_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto rng = [=](Kit& k, Function* f, AtomKind kind, int pi, int count, int amount = 0)
    {
        return k.b.range_atom(kind, fx(k, f, pi), fx(k, f, count), amount, k.at());
    };
    // the matrices of a cube as a range (a decay: `c` is el(c, 0), a pointer to the first matrix) and the rows of the matrix c[i] as a range (`c[i]` decays to el(c[i], 0), a pointer to its first row)
    const auto all_matrices = [=](Kit& k, Var* c)
    {
        return k.b.elem_addr(k.addr(c), N(k, "0"), k.at());
    };
    const auto rows_of = [=](Kit& k, Var* c, const Expr* i)
    {
        return k.b.elem_addr(k.b.elem_addr(k.addr(c), i, k.at()), N(k, "0"), k.at());
    };
    // int wm|rm(int (*a)[2][3], int n) requires(owns_range|reads_range(a, n)) ensures(the same); int wr|rr(int (*b)[3], int n): the same over rows (trusted: declared, not defined)
    const auto callee = [=](Kit& k, const char* name, bool matrices, bool owns) -> Function*
    {
        Function* g {
            k.fn(name, k.i32, {{"a", matrices ? k.ptr(e1e2f_mp_matrix(k)) : k.ptr(e1e2f_mp_row(k))}, {"n", k.i32}})};
        const AtomKind kind {owns ? AtomKind::OwnsRange : AtomKind::ReadsRange};
        k.req(g, rng(k, g, kind, 0, 1));
        k.ens(g, rng(k, g, kind, 0, 1));
        k.trusted(g);
        return g;
    };
    // int f(void) { int c[2][2][3] = {0}; return <first call> + <second call>; }   `mat_first`: the matrices' call is the first operand; the failing row is at the SECOND call
    const auto sequenced = [=](Kit& k, bool mat_own, bool row_own, bool mat_first, const char* mn, const char* ri,
                               const char* rn) -> SrcLoc
    {
        Function* wm {callee(k, "wm", true, mat_own)};
        Function* wr {callee(k, "wr", false, row_own)};
        Function* f {k.fn("f", k.i32)};
        Var* c {f->new_local("c", k.prog.array_of(e1e2f_mp_matrix(k), 2U), k.at())};
        f->mark_address_taken(c);
        c->zero_filled = true;
        const Expr* cm {k.call(wm, {all_matrices(k, c), N(k, mn)})};
        const Expr* cr {k.call(wr, {rows_of(k, c, N(k, ri)), N(k, rn)})};
        const Expr* a {mat_first ? cm : cr};
        const Expr* b {mat_first ? cr : cm};
        f->body = k.blkc({k.decl(c, nullptr), k.es(k.add(k.cv(k.i64, a), k.cv(k.i64, b))), k.ret(N(k, "0"))});
        k.done(f);
        return b->loc;
    };
    lc("e1e2f_mrows_seq_own_own_fail",
       "wm(c, 2) + wr(c[1], 2): the matrices of c owned and the rows of c[1] owned in one expression: the rows are cells of the matrices (unsequenced)",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", sequenced(k, true, true, true, "2", "1", "2"), 1U, 0U);
       });
    lc("e1e2f_mrows_seq_own_own_rows_first_fail", "wr(c[1], 2) + wm(c, 2): the same, the rows first",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", sequenced(k, true, true, false, "2", "1", "2"), 1U, 0U);
       });
    lc("e1e2f_mrows_seq_own_own_first_matrix_fail",
       "wm(c, 1) + wr(c[0], 1): the first matrix owned and the rows of that matrix owned: the same cells",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", sequenced(k, true, true, true, "1", "0", "1"), 1U, 0U);
       });
    lc("e1e2f_mrows_seq_own_read_fail",
       "wm(c, 2) + rr(c[1], 2): the matrices owned, the rows read: a write and a read of one cell",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", sequenced(k, true, false, true, "2", "1", "2"), 1U, 0U);
       });
    lc("e1e2f_mrows_seq_read_own_fail",
       "rm(c, 2) + wr(c[1], 1): the matrices read, the rows owned: a read and a write of one cell",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", sequenced(k, false, true, true, "2", "1", "1"), 1U, 0U);
       });
    lc("e1e2f_mrows_seq_disjoint_neighbour",
       "wm(c, 1) + wr(c[1], 2): the first matrix owned and the rows of the SECOND matrix owned: two objects, nothing is unsequenced",
       [=](Kit& k)
       {
           sequenced(k, true, true, true, "1", "1", "2");
       });
    lc("e1e2f_mrows_seq_read_read",
       "rm(c, 2) + rr(c[1], 2): two reads of the same cells may meet: nothing is unsequenced",
       [=](Kit& k)
       {
           sequenced(k, false, false, true, "2", "1", "2");
       });
    // void g_mr(int (*a)[2][3], int n, int (*b)[3], int m) requires(owns_range(a, n) && owns_range(b, m)) ensures(the same);
    // int f(<params>) { int c[2][2][3] = {0}; g_mr(c, <n>, c[<i>], <m>); [check(false)] return 0; }
    const auto at_call = [=](Kit& k, bool symbolic, const char* n, const char* i, const char* m, bool vacuity) -> SrcLoc
    {
        Function* g {
            k.fn("g_mr", k.vd,
                 {{"a", k.ptr(e1e2f_mp_matrix(k))}, {"n", k.i32}, {"b", k.ptr(e1e2f_mp_row(k))}, {"m", k.i32}})};
        k.req(g, k.land(rng(k, g, AtomKind::OwnsRange, 0, 1), rng(k, g, AtomKind::OwnsRange, 2, 3, 1)));
        k.ens(g, k.land(rng(k, g, AtomKind::OwnsRange, 0, 1), rng(k, g, AtomKind::OwnsRange, 2, 3, 1)));
        k.trusted(g);
        Function* f {symbolic ? k.fn("f", k.i32, {{"n", k.i32}, {"i", k.i32}}) : k.fn("f", k.i32)};
        if (symbolic)
        {
            k.req(f,
                  k.land(k.land(k.ge(k.F(f, 1), N(k, "0")), k.lt(k.F(f, 1), k.F(f, 0))), k.le(k.F(f, 0), N(k, "2"))));
        }
        Var* c {f->new_local("c", k.prog.array_of(e1e2f_mp_matrix(k), 2U), k.at())};
        f->mark_address_taken(c);
        c->zero_filled = true;
        const Expr* nn {symbolic ? k.pv(f, 0) : N(k, n)};
        const Expr* ii {symbolic ? k.pv(f, 1) : N(k, i)};
        const Expr* cl {k.call(g, {all_matrices(k, c), nn, rows_of(k, c, ii), N(k, m)})};
        const Stmt* ck {k.chk(k.no())};
        std::vector<const Stmt*> body {k.decl(c, nullptr), k.es(cl)};
        if (vacuity)
        {
            body.push_back(ck);
        }
        body.push_back(k.ret(N(k, "0")));
        f->body = k.blkc(body);
        k.done(f);
        return vacuity ? ck->loc : cl->loc;
    };
    lc("e1e2f_mrows_call_all_matrices_and_rows_of_the_second_fail",
       "g_mr(c, 2, c[1], 2): both matrices and the rows of the second one, both owned: the call fails at the pairing row",
       [=](Kit& k)
       {
           k.fail_only("permission", at_call(k, false, "2", "1", "2", false), 1U, 0U, "which may be one object");
       });
    lc("e1e2f_mrows_call_first_matrix_and_its_rows_fail", "g_mr(c, 1, c[0], 1): the first matrix and its first row",
       [=](Kit& k)
       {
           k.fail_only("permission", at_call(k, false, "1", "0", "1", false), 1U, 0U, "which may be one object");
       });
    lc("e1e2f_mrows_call_both_matrices_and_one_row_fail",
       "g_mr(c, 2, c[1], 1): both matrices and the first row of the second",
       [=](Kit& k)
       {
           k.fail_only("permission", at_call(k, false, "2", "1", "1", false), 1U, 0U, "which may be one object");
       });
    lc("e1e2f_mrows_call_symbolic_fail",
       "g_mr(c, n, c[i], 2) with 0 <= i < n <= 2: the rows of c[i] may be among the first n matrices",
       [=](Kit& k)
       {
           k.fail_only("permission", at_call(k, true, "", "", "2", false), 1U, 0U, "which may be one object");
       });
    lc("e1e2f_mrows_call_disjoint",
       "g_mr(c, 1, c[1], 2): the first matrix and the rows of the second: two objects, the call passes",
       [=](Kit& k)
       {
           at_call(k, false, "1", "1", "2", false);
       });
    lc("e1e2f_mrows_call_disjoint_vacuity_fail",
       "the same, then check(false): the call passes and the check is reached",
       [=](Kit& k)
       {
           k.fail("check", at_call(k, false, "1", "1", "2", true));
       });
}

} // namespace
