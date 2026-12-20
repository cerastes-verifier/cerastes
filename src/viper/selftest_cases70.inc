// (included by selftest.cpp) M4.6 session 6, Part H (record 0075 item 16, "A counted block of characters"; the design is build/m4.6/s6/part-h-vir.md): the COUNTED view with a CHARACTER element and calloc's
// zero line.  Cases `hc_*` (lowering: each verifies, its twin fails at the one row the record names) and `hcrej_*` (the rules of `check_program`).  The counted atom is record 0065 item 16's, the
// element an 8-bit integer type (`char` and `signed char` are one VIR type with the cell field `v_schar`, `unsigned char` has `v_uchar`); `calloc`'s view is the same view whose atom carries
// `zero_line` (`Builder::counted_block_atom(.., true)`): the block's `Uninit` lines and ONE quantified line over `[0, n)`, the flag set and the value 0.  A call of a function with a string
// parameter on such a block carries `StrArg { param, StrRoot::HeapBlock, <the pointer local> }` and the lowering reads the string from the bound pointer to `len(block_of(p))` (item 6 (iii)).
namespace {

// calloc's COUNTED view for `n` objects of `pointee`: malloc's counted view whose atom has the zero line; the result is NOT `ref_to_uninit` (the cells are initialized: the block part has no flags, the zero line gives them)
Function* heap_calloc_counted_view(Kit& k, Type pointee, Type count_type)
{
    const Type pt {k.ptr(pointee)};
    Function* f {k.fn("calloc", pt, {{"n", count_type}})};
    k.trusted(
        f,
        std::string(
            "vlibc: calloc returns NULL or the start of a new allocation of nmemb * size bytes, all zero (C23 7.24.3.2); typed view: an array of `") +
            pointee.view_name() + "` of n elements, record 0075 item 16");
    const Expr* n {k.b.text(k.F(f, 0), "n")};
    k.req(f, k.le(k.num(count_type, "0"), n));
    k.ens(f, k.lor(k.eq(k.R(f), k.nul(pt)), k.b.counted_block_atom(k.R(f), k.b.text(k.F(f, 0), "n"), k.at(), true)));
    k.done(f);
    return f;
}

// malloc's counted view with a count of the type `count_type` (the shared `heap_alloc_counted_view` takes an `int`)
Function* heap_malloc_counted_view_t(Kit& k, Type pointee, Type count_type)
{
    const Type pt {k.ptr(pointee)};
    Function* f {k.fn("malloc", pt, {{"n", count_type}})};
    k.trusted(
        f,
        std::string(
            "vlibc: malloc returns NULL or the start of a new allocation of size bytes, its contents indeterminate (C23 7.24.3.6); typed view: an array of `") +
            pointee.str() + "` of n elements, record 0065 item 16");
    f->result_init = InitMarker::RefToUninit;
    const Expr* n {k.b.text(k.F(f, 0), "n")};
    k.req(f, k.le(k.num(count_type, "0"), n));
    k.ens(f, k.lor(k.eq(k.R(f), k.nul(pt)), k.b.counted_block_atom(k.R(f), k.b.text(k.F(f, 0), "n"), k.at())));
    k.done(f);
    return f;
}

void define_hc_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto CHT = [](Kit& k, bool uns)
    {
        return uns ? k.u8 : k.i8;
    };
    auto CP = [](Kit& k, bool uns)
    {
        return k.ptr(uns ? k.u8 : k.i8);
    };
    auto V = [](Kit& k, bool uns, const char* v)
    {
        return k.num(uns ? k.u8 : k.i8, v);
    };
    auto notnull = [](Kit& k, const Var* p, Type t)
    {
        return k.ne(k.pn(p), k.nul(t));
    };
    auto elem = [](Kit& k, const Var* p, const Expr* i)
    {
        return k.b.elem_addr(k.pn(p), i, k.at());
    };
    // `void f(int n) requires(2 <= n)`: `p = <view>(n)`; `if (p != NULL) { ... }` with the mode's statements.  `calloc`: the view is calloc's; else malloc's.
    //    0 p[0] = 7; p[n - 1] = 9; check(p[n - 1] == 9); free(p);        verifies (malloc and calloc)
    //    1 p[n] = 0; free(p);                                            out-of-bounds (the length is n)
    //    2 check(p[0] == 0); check(p[n - 1] == 0); free(p);               verifies for calloc, `uninitialized` for malloc
    //    3 check(p[1] == 1); free(p);                                    calloc: the check fails (the value is 0)
    //    4 free(p); p[1] = 0;                                            permission (free took every slot)
    //    5 p[0] = 1;                                                      leak
    //    6 free(p + 1);                                                  invalid-free at the offset row
    //    7 i = 0; while (i < n) { check(p[i] == 0); i = i + 1; } free(p);    calloc: the loop reads the zero line (invariant `0 <= i <= n`)
    //    8 free(p); free(p);                                             invalid-free at the token row
    struct Where
    {
        SrcLoc stmt; // the statement the mode's failure names (`check`, a store, the call)
        SrcLoc read; // the read node of a check (`uninitialized` names it)
        // mode 2: the second check and its read (`p[n - 1]`); mode 7: the loop's `check`
        SrcLoc stmt2;
        SrcLoc read2;
    };
    const auto blk = [=](Kit& k, bool uns, bool zero, int mode) -> Where
    {
        const Type ct {CHT(k, uns)};
        Function* m {zero ? heap_calloc_counted_view(k, ct, k.i32) : heap_alloc_counted_view(k, "malloc", ct)};
        Function* fr {heap_free_array_view(k, ct)};
        Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
        k.req(f, k.le(N(k, "2"), k.F(f, 0)));
        Var* p {k.local(f, "p", CP(k, uns))};
        Var* i {k.local(f, "i", k.i32)};
        const auto free_p = [&]() -> const Expr*
        {
            return k.call(fr, {k.pn(p)});
        };
        const auto at = [&](const Expr* idx) -> const Expr*
        {
            return elem(k, p, idx);
        };
        const auto rd = [&](const Expr* idx) -> const Expr*
        {
            return k.deref(at(idx));
        };
        Where where;
        std::vector<const Stmt*> in;
        if (mode == 0)
        {
            in = {k.store(at(N(k, "0")), V(k, uns, "7")), k.store(at(k.sub(k.pv(f, 0), N(k, "1"))), V(k, uns, "9")),
                  k.chk(k.eq_c(rd(k.sub(k.pv(f, 0), N(k, "1"))), ct, "9")), k.es(free_p())};
        }
        else if (mode == 1)
        {
            const Stmt* w {k.store(at(k.pv(f, 0)), V(k, uns, "0"))};
            where.stmt = w->loc;
            in = {w, k.es(free_p())};
        }
        else if (mode == 2)
        {
            const Expr* r0 {rd(N(k, "0"))};
            const Stmt* c {k.chk(k.eq_c(r0, ct, "0"))};
            const Expr* r1 {rd(k.sub(k.pv(f, 0), N(k, "1")))};
            const Stmt* c1 {k.chk(k.eq_c(r1, ct, "0"))};
            where.stmt = c->loc;
            where.read = r0->loc;
            where.stmt2 = c1->loc;
            where.read2 = r1->loc;
            in = {c, c1, k.es(free_p())};
        }
        else if (mode == 3)
        {
            const Stmt* c {k.chk(k.eq_c(rd(N(k, "1")), ct, "1"))};
            where.stmt = c->loc;
            in = {c, k.es(free_p())};
        }
        else if (mode == 4)
        {
            const Stmt* w {k.store(at(N(k, "1")), V(k, uns, "0"))};
            where.stmt = w->loc;
            in = {k.es(free_p()), w};
        }
        else if (mode == 5)
        {
            in = {k.store(at(N(k, "0")), V(k, uns, "1"))};
        }
        else if (mode == 6)
        {
            const Expr* fc {k.call(fr, {k.b.elem_addr(k.pn(p), N(k, "1"), k.at(), ElemForm::Add)})};
            where.stmt = fc->loc;
            in = {k.es(fc)};
        }
        else if (mode == 7)
        {
            const Expr* ri {rd(k.v(i))};
            where.read = ri->loc;
            // the loop's `check` is made inside the argument list, in the order it was before `where.stmt` named it
            const Stmt* loop_check {nullptr};
            const Stmt* lp {
                k.whl(k.lt(k.v(i), k.pv(f, 0)), {k.cl(k.land(k.le(N(k, "0"), k.v(i)), k.le(k.v(i), k.pv(f, 0))))},
                      {k.cl(k.sub(k.pv(f, 0), k.v(i)))},
                      k.blkc({loop_check = k.chk(k.eq_c(ri, ct, "0")), k.asg(i, k.add(k.v(i), N(k, "1")))}))};
            where.stmt2 = loop_check->loc;
            in = {k.decl(i, N(k, "0")), lp, k.es(free_p())};
        }
        else
        {
            const Expr* again {free_p()};
            where.stmt = again->loc;
            in = {k.es(free_p()), k.es(again)};
        }
        f->body = k.blkc({k.decl(p, k.call(m, {k.pv(f, 0)})), k.iff(notnull(k, p, CP(k, uns)), k.blk(in))});
        k.done(f);
        if (mode == 5)
        {
            where.stmt = f->end_loc;
        }
        return where;
    };
    lc("hc_malloc_schar_roundtrip",
       "item 16: p = malloc(n) of a `char`: p[0] = 7; p[n - 1] = 9; check; free(p): the counted view with the cell field `v_schar`, `free` takes every slot, nothing leaks",
       [=](Kit& k)
       {
           blk(k, false, false, 0);
           k.text_checks.push_back(
               [=](const std::string& t) -> std::string
               {
                   if (t.find("(len(block_of(res)) == p_n__0)") == std::string::npos ||
                       t.find("(k < p_n__0)) ==> acc(loc(block_of(res), k).v_schar)") == std::string::npos)
                   {
                       return "expected `len(block_of(res)) == n` and the `v_schar` cells over [0, n) in the counted view";
                   }
                   return t.find("v_uchar") == std::string::npos ? std::string {}
                                                                 : "a `v_uchar` field in a `char` block";
               });
       });
    lc("hc_malloc_uchar_roundtrip", "the same over `unsigned char`: the cell field is `v_uchar`",
       [=](Kit& k)
       {
           blk(k, true, false, 0);
       });
    lc("hc_calloc_schar_roundtrip", "the same through calloc's view",
       [=](Kit& k)
       {
           blk(k, false, true, 0);
       });
    lc("hc_calloc_uchar_roundtrip", "the same over `unsigned char` through calloc's view",
       [=](Kit& k)
       {
           blk(k, true, true, 0);
       });
    lc("hc_calloc_zero_read",
       "item 16: p = calloc(n, 1): `check(p[0] == 0)` and `check(p[n - 1] == 0)` read the zero line (no write first), `free(p)`",
       [=](Kit& k)
       {
           blk(k, false, true, 2);
           k.text_checks.push_back(
               [=](const std::string& t) -> std::string
               {
                   const std::string row {
                       "(forall k: Int :: { loc(block_of(res), k) } ((0 <= k) && (k < p_n__0)) ==> (loc(block_of(res), k).d_schar && (loc(block_of(res), k).v_schar == 0)))"};
                   return t.find(row) != std::string::npos
                              ? std::string {}
                              : "expected calloc's zero line as the last conjunct of the view";
               });
       });
    lc("hc_calloc_uchar_zero_read", "the same over `unsigned char`",
       [=](Kit& k)
       {
           blk(k, true, true, 2);
       });
    // Question 160 (a new case's expectation corrected after its first run; M4.6 session 8): the first version named only the `uninitialized` row of the first read.  Silicon
    // also reports the program's other failures, each a true failure of the wrong program: nothing was written, so the value `check(p[0] == 0)` compares is unconstrained
    // (the `check` row of that statement fails), and `p[n - 1]` is read before any write too (its `uninitialized` row and its `check` row fail).
    lc("hc_malloc_read_before_write",
       "twin of hc_calloc_zero_read: through malloc's view the read of `p[0]` has no flag: `uninitialized` at the first check",
       [=](Kit& k)
       {
           const Where w {blk(k, false, false, 2)};
           k.fail_only("uninitialized", w.read, 1U, 0U);
           k.fail("check", w.stmt);
           k.fail("uninitialized", w.read2);
           k.fail("check", w.stmt2);
       });
    lc("hc_calloc_wrong_value", "the twin: `check(p[1] == 1)` over calloc's zeros fails at the check",
       [=](Kit& k)
       {
           const Where w {blk(k, false, true, 3)};
           k.fail("check", w.stmt);
       });
    lc("hc_calloc_loop_zero",
       "item 16, loops: `while (i < n) { check(p[i] == 0); i++ }` over calloc's block: the loop place keeps the zero line (the loop writes nothing)",
       [=](Kit& k)
       {
           blk(k, false, true, 7);
       });
    // Question 160 (M4.6 session 8): Silicon also fails the loop's `check(p[i] == 0)`: the read is of a cell nothing wrote (`uninitialized`), and the value it compares is unconstrained too.
    lc("hc_malloc_loop_no_zero", "the twin: the same loop over malloc's block: the read is `uninitialized`",
       [=](Kit& k)
       {
           const Where w {blk(k, false, false, 7)};
           k.fail("uninitialized", w.read);
           k.fail("check", w.stmt2);
       });
    lc("hc_index_at_n", "p[n] = 0 over a block of n characters: out of bounds (len(block_of(p)) == n)",
       [=](Kit& k)
       {
           const Where w {blk(k, false, false, 1)};
           k.fail("out-of-bounds", w.stmt);
       });
    lc("hc_use_after_free",
       "free(p); p[1] = 0 over a block of characters: `free` took every slot and the block's liveness (`lifetime`, as h1_free_then_write)",
       [=](Kit& k)
       {
           const Where w {blk(k, false, true, 4)};
           k.fail("lifetime", w.stmt);
       });
    lc("hc_leak", "p[0] = 1 and no `free`: a character block that is not freed leaks",
       [=](Kit& k)
       {
           const Where w {blk(k, false, true, 5)};
           k.fail("leak", w.stmt);
       });
    lc("hc_free_interior", "free(p + 1) of a character block: `invalid-free` at the offset row",
       [=](Kit& k)
       {
           const Where w {blk(k, false, true, 6)};
           k.fail("invalid-free", w.stmt, 1U, "", "may not be the start of an allocation");
       });
    lc("hc_double_free", "free(p); free(p) of a character block: `invalid-free` at the token row",
       [=](Kit& k)
       {
           const Where w {blk(k, false, true, 8)};
           k.fail("invalid-free", w.stmt, 1U, "", "may already be freed");
       });

    // ---- item 6 (iii): a counted heap block as the root of a string argument (`StrRoot::HeapBlock`) ----
    // size_t mylen(char *s) requires(string(s)) ensures(string(s) && result == strlen(s)) { size_t i = 0; while (s[i] != 0) inv i <= strlen(s) decreases strlen(s) - i { i = i + 1; } return i; }
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto SA = [=](Kit& k, Function* f, int amount)
    {
        return k.b.string_atom(AtomKind::ReadsRange, fx(k, f, 0), k.u64, amount, k.at());
    };
    auto SL = [=](Kit& k, Function* f)
    {
        return k.b.str_len(fx(k, f, 0), k.u64, k.at());
    };
    auto U = [](Kit& k, const char* v)
    {
        return k.num(k.u64, v);
    };
    const auto mylen = [=](Kit& k, bool uns) -> Function*
    {
        Function* f {k.fn(uns ? "mylen_u" : "mylen", k.u64, {{"s", CP(k, uns)}})};
        k.req(f, SA(k, f, 0));
        k.ens(f, k.land(SA(k, f, 0), k.eq(k.R(f), SL(k, f))));
        Var* i {k.local(f, "i", k.u64)};
        const Expr* rd {k.deref(k.b.elem_addr(k.pn(f->param_var(0)), k.v(i), k.at()))};
        const Stmt* loop {k.whl(k.ne(rd, k.num(CHT(k, uns), "0")), {k.cl(k.le(k.v(i), SL(k, f)))},
                                {k.cl(k.sub(SL(k, f), k.v(i)))}, k.blkc({k.asg(i, k.add(k.v(i), U(k, "1")))}))};
        f->body = k.blk({k.decl(i, U(k, "0")), loop, k.ret(k.v(i))});
        k.done(f);
        return f;
    };
    // `size_t g(size_t n) requires(<pre>) [ensures(result == <claim>)]`: `p = <view>(n); if (p == NULL) return 0; <setup>; r = mylen(<arg>); [check(false);] free(p); return r;`
    //    0  calloc, arg p                          verifies, result == 0
    //    1  calloc, arg p, claim result == 1       postcondition fails
    //    2  malloc, no write, arg p                the block is not shown to hold a terminator (`out-of-bounds`, `application.precondition`)
    //    3  malloc, p[0] = 0, arg p                verifies, result == 0
    //    4  malloc, p[0] = 65, p[1] = 0, arg p     verifies, result == 1  (requires 2 <= n)
    //    5  same as 4, claim result == 2           postcondition fails
    //    6  calloc, p[0] = 1, p[1] = 1, arg p, requires n == 2    no terminator in the block: application.precondition
    //    7  calloc, arg p + 1 (requires 2 <= n)    verifies, result == 0
    //    8  calloc, arg p + n                       the first zero is not below the end: application.precondition
    //    9  calloc, free(p) before the call         the block is gone: the marked row (`permission`)
    //   10  calloc, arg p, check(false) after the call: the vacuity twin (fails at the check)
    //   11  calloc, claim result == 0, uchar          verifies over `unsigned char`
    struct Pos
    {
        SrcLoc call;
        SrcLoc post;
        SrcLoc chk;
    };
    const auto gstr = [=](Kit& k, int mode) -> Pos
    {
        const bool uns {mode == 11};
        const bool zero {mode != 2 && mode != 3 && mode != 4 && mode != 5};
        const Type ct {CHT(k, uns)};
        Function* callee {mylen(k, uns)};
        Function* m {zero ? heap_calloc_counted_view(k, ct, k.u64) : heap_malloc_counted_view_t(k, ct, k.u64)};
        Function* fr {heap_free_array_view(k, ct)};
        Function* g {k.fn("g", k.u64, {{"n", k.u64}})};
        const bool two {mode == 4 || mode == 5 || mode == 7 || mode == 8};
        k.req(g, mode == 6 ? k.eq(k.F(g, 0), U(k, "2")) : k.le(U(k, two ? "2" : "1"), k.F(g, 0)));
        if (mode == 1 || mode == 5)
        {
            k.ens(g, k.eq(k.R(g), U(k, mode == 1 ? "1" : "2")));
        }
        else if (mode == 4)
        {
            k.ens(g, k.eq(k.R(g), U(k, "1")));
        }
        else if (mode == 0 || mode == 3 || mode == 7 || mode == 11)
        {
            k.ens(g, k.eq(k.R(g), U(k, "0")));
        }
        Var* p {k.local(g, "p", CP(k, uns))};
        Var* r {k.local(g, "r", k.u64)};
        const auto at = [&](const Expr* idx) -> const Expr*
        {
            return k.b.elem_addr(k.pn(p), idx, k.at());
        };
        std::vector<const Stmt*> body {k.decl(p, k.call(m, {k.pv(g, 0)})),
                                       k.iff(k.eq(k.pn(p), k.nul(CP(k, uns))), k.ret(U(k, mode == 1 || mode == 4 ? "1"
                                                                                          : mode == 5 ? "2"
                                                                                                      : "0")))};
        if (mode == 3)
        {
            body.push_back(k.store(at(U(k, "0")), V(k, uns, "0")));
        }
        else if (mode == 4 || mode == 5)
        {
            body.push_back(k.store(at(U(k, "0")), V(k, uns, "65")));
            body.push_back(k.store(at(U(k, "1")), V(k, uns, "0")));
        }
        else if (mode == 6)
        {
            body.push_back(k.store(at(U(k, "0")), V(k, uns, "1")));
            body.push_back(k.store(at(U(k, "1")), V(k, uns, "1")));
        }
        else if (mode == 9)
        {
            body.push_back(k.es(k.call(fr, {k.pn(p)})));
        }
        const Expr* arg {mode == 7   ? k.b.elem_addr(k.pn(p), U(k, "1"), k.at(), ElemForm::Add)
                         : mode == 8 ? k.b.elem_addr(k.pn(p), k.pv(g, 0), k.at(), ElemForm::Add)
                                     : k.pn(p)};
        const Expr* c {k.b.call(callee, {arg}, k.at(), {StrArg {0, StrRoot::HeapBlock, k.call(m, {k.pv(g, 0)})}})};
        body.push_back(k.decl(r, c));
        Pos pos;
        pos.call = c->loc;
        if (mode == 10)
        {
            const Stmt* ck {k.chk(k.no())};
            pos.chk = ck->loc;
            body.push_back(ck);
        }
        if (mode != 9)
        {
            body.push_back(k.es(k.call(fr, {k.pn(p)})));
        }
        const Stmt* ret {k.ret(k.v(r))};
        pos.post = ret->loc;
        body.push_back(ret);
        g->body = k.blkc(std::move(body));
        k.done(g);
        return pos;
    };
    lc("hcstr_calloc_strlen",
       "item 6 (iii), 16: `mylen(p)` of `p = calloc(n, 1)`: the first zero is the zero line's (a ground term of cell 0), `result == 0`, then `free(p)` takes the block back",
       [=](Kit& k)
       {
           gstr(k, 0);
       });
    lc("hcstr_calloc_strlen_uchar", "the same over `unsigned char`: `str_fz_uchar` stands in the program",
       [=](Kit& k)
       {
           gstr(k, 11);
       });
    lc("hcstr_calloc_strlen_wrong", "the twin: claiming `result == 1`: the postcondition fails at the return",
       [=](Kit& k)
       {
           const Pos pos {gstr(k, 1)};
           k.fail("postcondition", pos.post);
       });
    lc("hcstr_calloc_strlen_vacuity", "the twin: `check(false)` after the call fails (the path is not empty)",
       [=](Kit& k)
       {
           const Pos pos {gstr(k, 10)};
           k.fail("check", pos.chk);
       });
    // Question 160 (M4.6 session 8): the call's other failing row.  `mylen`'s parameter needs every element of the range to have a value, and nothing was written into the
    // block, so the flag quantifier (the `uninitialized` row of the call) fails besides `str_fz`'s precondition.
    lc("hcstr_malloc_no_terminator",
       "the twin: `p = malloc(n)` with no write: no cell is shown to be 0: `str_fz`'s precondition at the call (`out-of-bounds`)",
       [=](Kit& k)
       {
           const Pos pos {gstr(k, 2)};
           k.fail("out-of-bounds", pos.call);
           k.fail("uninitialized", pos.call);
       });
    lc("hcstr_malloc_terminated",
       "item 16: `p = malloc(n); p[0] = 0; mylen(p)`: the store is the ground term of the zero cell, `result == 0`",
       [=](Kit& k)
       {
           gstr(k, 3);
       });
    lc("hcstr_malloc_built", "`p[0] = 65; p[1] = 0; mylen(p) == 1`: a string built in the buffer",
       [=](Kit& k)
       {
           gstr(k, 4);
       });
    lc("hcstr_malloc_built_wrong", "the twin: the same claiming `result == 2`: the postcondition fails",
       [=](Kit& k)
       {
           const Pos pos {gstr(k, 5)};
           k.fail("postcondition", pos.post);
       });
    lc("hcstr_calloc_overwritten",
       "the twin: `p[0] = 1; p[1] = 1` over a block of two: the block holds no 0 (`out-of-bounds` at the call)",
       [=](Kit& k)
       {
           const Pos pos {gstr(k, 6)};
           k.fail("out-of-bounds", pos.call);
       });
    lc("hcstr_calloc_offset",
       "`mylen(p + 1)` over calloc's block (2 <= n): the first zero at or after 1 is cell 1, `result == 0`",
       [=](Kit& k)
       {
           gstr(k, 7);
       });
    lc("hcstr_calloc_offset_end",
       "the twin: `mylen(p + n)`: the argument is at the block's end: no cell below it: `out-of-bounds` at the call",
       [=](Kit& k)
       {
           const Pos pos {gstr(k, 8)};
           k.fail("out-of-bounds", pos.call);
       });
    lc("hcstr_calloc_freed",
       "the twin: `free(p)` before the call: the block's cells are not held: `permission` (the marked row)",
       [=](Kit& k)
       {
           const Pos pos {gstr(k, 9)};
           k.fail_only("permission", pos.call, 10U, 0U);
       });

    // ---- a unit that holds a counted character block and a one-object `char` block (record 0065 item 17: `char` is array-allocated unit-wide, the one-object view keeps `len == 1`) ----
    //    0 one function: q = malloc1(); p = malloc_n(n); *q = 3; p[0] = 4; check both; free(q); free(p)           verifies
    //    1 the same, free(q) omitted                                                                         leak
    //    2 two functions of one unit: `one` (q = malloc1(); *q = 3; free(q)) and `many` (p = malloc_n(n); p[0] = 4; free(p))   verifies
    //    3 owner: `owning char *v = malloc1(); *v = 3; free(v); v = NULL` beside a counted block in `many`  verifies (the one-object block has `len == 1`)
    //    4 owner twin: `owning char *v = malloc_n(n)` receives the start of an array: `permission`
    const auto mixed = [=](Kit& k, int mode) -> SrcLoc
    {
        const Type ct {CHT(k, false)};
        // both views are `malloc`'s (one-object and counted), as the encoder builds them: the lint pins the routine's name and the tag
        Function* m {heap_alloc_counted_view(k, "malloc", ct)};
        Function* one {heap_alloc_view(k, "malloc", ct, false)};
        Function* fr {heap_free_array_view(k, ct)};
        SrcLoc where;
        const auto many = [&](const char* name) -> Function*
        {
            Function* f {k.fn(name, k.vd, {{"n", k.i32}})};
            k.req(f, k.le(N(k, "1"), k.F(f, 0)));
            Var* p {k.local(f, "p", CP(k, false))};
            f->body = k.blkc(
                {k.decl(p, k.call(m, {k.pv(f, 0)})),
                 k.iff(notnull(k, p, CP(k, false)),
                       k.blk({k.store(elem(k, p, N(k, "0")), V(k, false, "4")),
                              k.chk(k.eq_c(k.deref(elem(k, p, N(k, "0"))), ct, "4")), k.es(k.call(fr, {k.pn(p)}))}))});
            k.done(f);
            return f;
        };
        if (mode == 2 || mode == 3 || mode == 4)
        {
            Function* f1 {k.fn("one", k.vd)};
            Var* q {k.local(f1, "q", CP(k, false))};
            Var* v {nullptr};
            if (mode == 3)
            {
                v = k.local(f1, "v", CP(k, false));
                v->owning = true;
            }
            std::vector<const Stmt*> body {k.decl(q, k.call(one, {}))};
            std::vector<const Stmt*> in {k.store(k.pn(q), V(k, false, "3")), k.chk(k.eq_c(k.deref(k.pn(q)), ct, "3")),
                                         k.es(k.call(fr, {k.pn(q)}))};
            body.push_back(k.iff(notnull(k, q, CP(k, false)), k.blk(in)));
            f1->body = k.blkc(body);
            k.done(f1);
            many("many");
            return where;
        }
        Function* f {k.fn("both", k.vd, {{"n", k.i32}})};
        k.req(f, k.le(N(k, "1"), k.F(f, 0)));
        Var* p {k.local(f, "p", CP(k, false))};
        Var* q {k.local(f, "q", CP(k, false))};
        std::vector<const Stmt*> inner {
            k.store(k.pn(q), V(k, false, "3")), k.store(elem(k, p, N(k, "0")), V(k, false, "4")),
            k.chk(k.eq_c(k.deref(k.pn(q)), ct, "3")), k.chk(k.eq_c(k.deref(elem(k, p, N(k, "0"))), ct, "4"))};
        if (mode == 0)
        {
            inner.push_back(k.es(k.call(fr, {k.pn(q)})));
        }
        inner.push_back(k.es(k.call(fr, {k.pn(p)})));
        f->body = k.blkc({k.decl(q, k.call(one, {})), k.decl(p, k.call(m, {k.pv(f, 0)})),
                          k.iff(k.land(notnull(k, q, CP(k, false)), notnull(k, p, CP(k, false))), k.blk(inner),
                                k.blk({k.es(k.call(fr, {k.pn(q)})), k.es(k.call(fr, {k.pn(p)}))}))});
        k.done(f);
        where = f->end_loc;
        return where;
    };
    lc("hcmix_one_and_n",
       "one function: a one-object `char` block and an n-slot one, each stored, read and freed: both verify (the one-object view keeps `len == 1`)",
       [=](Kit& k)
       {
           mixed(k, 0);
       });
    lc("hcmix_one_and_n_two_functions", "two functions of one unit, one with each: the same",
       [=](Kit& k)
       {
           mixed(k, 2);
       });

    // ---- check_program: the zero line and the heap-block root (hcrej_*) ----
    rc("hcrej_zero_line_with_uninit_result",
       "a counted `owns_block` atom is a zero-filling view (calloc's) whose result is `ref_to_uninit`",
       [=](Kit& k)
       {
           Function* f {heap_calloc_counted_view(k, CHT(k, false), k.i32)};
           f->result_init = InitMarker::RefToUninit;
       });
    rc("hcrej_zero_line_wide_element",
       "a counted `owns_block` atom carries the zero-fill mark on an element that is not a character type",
       [=](Kit& k)
       {
           heap_calloc_counted_view(k, k.i32, k.i32);
       });
    rc("hcrej_zero_line_without_count", "the zero-fill mark on a permission atom that is not a counted `owns_block`",
       [=](Kit& k)
       {
           const Type pt {k.ptr(CHT(k, false))};
           Function* f {k.fn("calloc1", pt)};
           k.trusted(f, "vlibc: calloc1; typed view: one signed char, decision 0047");
           const Expr* atom {k.b.atom(AtomKind::OwnsBlock, k.R(f), -1, k.at())};
           const_cast<Expr*>(atom)->zero_line = true;
           k.ens(f, k.lor(k.eq(k.R(f), k.nul(pt)), atom));
           k.done(f);
       });
    rc("hcrej_zero_line_on_range_atom", "the zero-fill mark on a permission atom that is not a counted `owns_block`",
       [=](Kit& k)
       {
           Function* f {k.fn("g", k.vd, {{"q", CP(k, false)}, {"n", k.i32}})};
           const Expr* atom {k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at())};
           const_cast<Expr*>(atom)->zero_line = true;
           k.req(f, atom);
           k.trusted(f);
           k.done(f);
       });
    // size_t g() { char *p = NULL; return mylen(p); } with the StrArg root given by `mode`
    //    0 a constant   1 the call of a counted view of `unsigned char`   2 the call of a one-object view
    const auto rootcase = [=](Kit& k, int mode)
    {
        Function* callee {mylen(k, false)};
        // mode 1: a counted view of `unsigned char` (not the callee's type); mode 2: a one-object view (not a counted one)
        Function* mview {mode == 2   ? heap_alloc_view(k, "malloc1", CHT(k, false), false)
                         : mode == 1 ? heap_calloc_counted_view(k, CHT(k, true), k.u64)
                                     : nullptr};
        Function* f {k.fn("g", k.u64)};
        Var* p {k.local(f, "p", CP(k, false))};
        const Expr* root {mode == 0   ? k.num(k.i32, "0")
                          : mode == 1 ? k.call(mview, {k.num(k.u64, "1")})
                                      : k.call(mview, {})};
        const Expr* c {k.b.call(callee, {k.pn(p)}, k.at(), {StrArg {0, StrRoot::HeapBlock, root}})};
        f->body = k.blkc({k.decl(p, k.nul(CP(k, false))), k.ret(c)});
        k.done(f);
    };
    rc("hcrej_heapblock_root_not_a_call",
       "a string argument whose root is not the call of a counted allocation view of the callee's character type",
       [=](Kit& k)
       {
           rootcase(k, 0);
       });
    rc("hcrej_heapblock_root_other_type",
       "a string argument whose root is not the call of a counted allocation view of the callee's character type",
       [=](Kit& k)
       {
           rootcase(k, 1);
       });
    rc("hcrej_heapblock_one_object_view",
       "a string argument whose root is not the call of a counted allocation view of the callee's character type",
       [=](Kit& k)
       {
           rootcase(k, 2);
       });

    // ---- D-H2 (the owner's answer 648): a LITERAL count.  `malloc(K)`, `calloc(K, 1)`, `malloc(K * sizeof(T))` with `K >= 2` build the same counted view, called with the constant (the encoder emits
    // `call(view, {K})`); the view is the variable count's, nothing in VIR knows the count is a constant ----
    // void g() { p = <view>(16); if (p != NULL) { <mode> } }
    //    0 malloc: p[0] = 7; p[15] = 9; check(p[15] == 9); free(p)         verifies
    //    1 malloc: p[16] = 0; free(p)                                       out-of-bounds (the length is 16)
    //    2 calloc: check(p[15] == 0); free(p)                                verifies (the zero line, the last cell)
    //    3 calloc: check(p[3] == 1); free(p)                                 the check fails (calloc(16, 1) read as non-zero)
    //    4 calloc: p[0] = 1                                                  leak
    //    5 malloc, K == 2: p[0] = 1; p[1] = 2; free(p)                       verifies (the smallest counted literal)
    //    6 malloc, K == 2: p[2] = 1; free(p)                                 out-of-bounds
    const auto lit_blk = [=](Kit& k, int mode) -> SrcLoc
    {
        const Type ct {CHT(k, false)};
        const bool zero {mode >= 2 && mode <= 4};
        const char* K {mode >= 5 ? "2" : "16"};
        Function* m {zero ? heap_calloc_counted_view(k, ct, k.u64) : heap_malloc_counted_view_t(k, ct, k.u64)};
        Function* fr {heap_free_array_view(k, ct)};
        Function* g {k.fn("g", k.vd)};
        Var* p {k.local(g, "p", CP(k, false))};
        const auto at = [&](const char* idx) -> const Expr*
        {
            return k.b.elem_addr(k.pn(p), U(k, idx), k.at());
        };
        const auto free_p = [&]() -> const Expr*
        {
            return k.call(fr, {k.pn(p)});
        };
        SrcLoc where;
        std::vector<const Stmt*> in;
        if (mode == 0)
        {
            in = {k.store(at("0"), V(k, false, "7")), k.store(at("15"), V(k, false, "9")),
                  k.chk(k.eq_c(k.deref(at("15")), ct, "9")), k.es(free_p())};
        }
        else if (mode == 1 || mode == 6)
        {
            const Stmt* w {k.store(at(mode == 1 ? "16" : "2"), V(k, false, mode == 1 ? "0" : "1"))};
            where = w->loc;
            in = {w, k.es(free_p())};
        }
        else if (mode == 2)
        {
            in = {k.chk(k.eq_c(k.deref(at("15")), ct, "0")), k.es(free_p())};
        }
        else if (mode == 3)
        {
            const Stmt* c {k.chk(k.eq_c(k.deref(at("3")), ct, "1"))};
            where = c->loc;
            in = {c, k.es(free_p())};
        }
        else if (mode == 4)
        {
            in = {k.store(at("0"), V(k, false, "1"))};
        }
        else
        {
            in = {k.store(at("0"), V(k, false, "1")), k.store(at("1"), V(k, false, "2")), k.es(free_p())};
        }
        g->body = k.blkc({k.decl(p, k.call(m, {U(k, K)})), k.iff(notnull(k, p, CP(k, false)), k.blk(in))});
        k.done(g);
        if (mode == 4)
        {
            where = g->end_loc;
        }
        return where;
    };
    lc("hcconst_malloc_16",
       "D-H2: `p = malloc(16)` of `char`: p[0], p[15] written, read back, `free(p)` verifies (the counted view called with a constant)",
       [=](Kit& k)
       {
           lit_blk(k, 0);
       });
    lc("hcconst_malloc_16_at_k", "the twin: p[16] over a block of 16: out-of-bounds",
       [=](Kit& k)
       {
           const SrcLoc w {lit_blk(k, 1)};
           k.fail("out-of-bounds", w);
       });
    lc("hcconst_calloc_16_zero_last",
       "D-H2: `p = calloc(16, 1)`: `check(p[15] == 0)` reads the zero line, `free(p)` verifies",
       [=](Kit& k)
       {
           lit_blk(k, 2);
       });
    lc("hcconst_calloc_16_nonzero", "the twin: `calloc(16, 1)` read as non-zero: `check(p[3] == 1)` fails",
       [=](Kit& k)
       {
           const SrcLoc w {lit_blk(k, 3)};
           k.fail("check", w);
       });
    lc("hcconst_calloc_16_leak", "the twin: a `calloc(16, 1)` block that is not freed leaks",
       [=](Kit& k)
       {
           const SrcLoc w {lit_blk(k, 4)};
           k.fail("leak", w);
       });
    lc("hcconst_malloc_2", "D-H2: the smallest counted literal, `malloc(2)`: p[0], p[1] written, `free(p)` verifies",
       [=](Kit& k)
       {
           lit_blk(k, 5);
       });
    lc("hcconst_malloc_2_at_k", "the twin: p[2] over a block of 2: out-of-bounds",
       [=](Kit& k)
       {
           const SrcLoc w {lit_blk(k, 6)};
           k.fail("out-of-bounds", w);
       });
}

} // namespace
