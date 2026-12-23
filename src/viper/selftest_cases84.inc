// (included by selftest.cpp) M4.7 session 5, question 749 (record 0076 item 10): the address of a `const` table of pointers to functions is lent, to a callee's read
// range and to a pointer local, on the path of record 0075 item 11 (c).  Cases `fnptr_kc_*`: each verifies, its twins fail at the rows they name; `fnptr_kcrej_*` are the
// rules of `check_program`.  Built with `ArrKit` of selftest_cases83.inc.
namespace {

// `static const T table[2] = {inc, other};`
Global* kc_table(Kit& k, const ArrKit& a)
{
    Global* g {k.prog.add_global("table", arr_of(k, a, 2U), k.at())};
    g->elems = {arr_leaf(k, a, a.inc), arr_leaf(k, a, a.other)};
    g->rest = ArrayRest::Zero;
    g->read_only = true;
    return g;
}

const Expr* kc_first(Kit& k, const Global* g)
{
    return k.b.elem_addr(k.b.global_addr(g, k.at()), k.num(k.i32, "0"), k.at());
}

// `int at(T *t, int i, int n) requires reads_range(t, n) && 0 <= i < n ensures reads_range(t, n)` (arr_range_read's) and `int use()` that passes the table.  Mode 0: verifies;
// 1: three elements asked of two (permission); 2: the callee calls without a test (null-dereference)
void kc_range(Kit& k, int mode)
{
    const ArrKit a {arr_kit(k)};
    const Type pt {k.ptr(FnSel::ptr(a.t))};
    Function* f {k.fn("at", k.i32, {{"t", pt}, {"i", k.i32}, {"n", k.i32}})};
    k.req(f, arr_range(k, f, AtomKind::ReadsRange, 0, k.F(f, 2), 0));
    k.req(f, k.land(k.ge_c(k.F(f, 1), k.i32, "0"), k.lt(k.F(f, 1), k.F(f, 2))));
    k.ens(f, arr_range(k, f, AtomKind::ReadsRange, 0, k.F(f, 2), 0));
    const auto el = [&]()
    {
        return k.b.elem_addr(k.pv(f, 0), k.pv(f, 1), k.at());
    };
    SrcLoc call_at;
    const Stmt* call {k.ret(arr_call(k, a, k.deref(el()), "t[i]", &call_at))};
    if (mode == 2)
    {
        arr_done(k, f, {call});
    }
    else
    {
        arr_done(k, f, {k.iff(k.ne(k.deref(el()), arr_null(k, a)), k.blk({call})), k.ret(k.num(k.i32, "0"))});
    }
    Global* g {kc_table(k, a)};
    Function* u {k.fn("use", k.i32)};
    const Var* r {k.local(u, "r", k.i32)};
    const Expr* passed {k.call(f, {kc_first(k, g), k.num(k.i32, "1"), k.num(k.i32, mode == 1 ? "3" : "2")})};
    arr_done(k, u, {k.decl(r, passed), k.ret(k.v(r))});
    arr_end(k, a);
    if (mode == 1)
    {
        // the first of the call's rows: the third cell is not held
        k.fail_only("permission", passed->loc, 8U, 0U);
    }
    if (mode == 2)
    {
        k.fail("null-dereference", call_at);
    }
}

// `int use(int i) requires 0 <= i < 2 { T *p = table; check(p[1] == other); return p[i](1); }`.  Mode 0: verifies; 1: `check(p[1] == inc)` fails; 2: `i <= 2`
// (out-of-bounds)
void kc_local(Kit& k, int mode)
{
    const ArrKit a {arr_kit(k)};
    Global* g {kc_table(k, a)};
    Function* f {k.fn("use", k.i32, {{"i", k.i32}})};
    k.req(f, k.land(k.ge_c(k.F(f, 0), k.i32, "0"), k.le_c(k.F(f, 0), k.i32, mode == 2 ? "2" : "1")));
    const Var* p {k.local(f, "p", k.ptr(FnSel::ptr(a.t)))};
    const auto el = [&](const Expr* i)
    {
        return k.b.elem_addr(k.pn(p), i, k.at());
    };
    const Expr* one {k.deref(el(k.num(k.i32, "1")))};
    const Stmt* chk {k.chk(k.eq(one, FnSel::value(k, a.t, mode == 1 ? a.inc : a.other)))};
    const Expr* rd {k.deref(el(k.pv(f, 0)))};
    arr_done(k, f, {k.decl(p, kc_first(k, g)), chk, k.ret(arr_call(k, a, rd, "p[i]"))});
    arr_end(k, a);
    if (mode == 1)
    {
        k.fail("check", chk->loc);
    }
    if (mode == 2)
    {
        k.fail("out-of-bounds", rd->loc);
    }
}

// A callee that names the table and receives it: the held share cannot be both lent and held
void kc_holds(Kit& k)
{
    const ArrKit a {arr_kit(k)};
    Global* g {kc_table(k, a)};
    const Type pt {k.ptr(FnSel::ptr(a.t))};
    Function* f {k.fn("both", k.i32, {{"t", pt}})};
    k.req(f, arr_range(k, f, AtomKind::ReadsRange, 0, k.num(k.i32, "2"), 0));
    k.ens(f, arr_range(k, f, AtomKind::ReadsRange, 0, k.num(k.i32, "2"), 0));
    const Expr* own {k.deref(k.b.elem_addr(k.b.global_addr(g, k.at()), k.num(k.i32, "0"), k.at()))};
    arr_done(k, f, {k.iff(k.ne(own, arr_null(k, a)), k.blk({k.ret(k.num(k.i32, "1"))})), k.ret(k.num(k.i32, "0"))});
    Function* u {k.fn("use", k.i32)};
    const Var* r {k.local(u, "r", k.i32)};
    const Expr* passed {k.call(f, {kc_first(k, g)})};
    arr_done(k, u, {k.decl(r, passed), k.ret(k.v(r))});
    arr_end(k, a);
    k.fail("permission", passed->loc, 1U, "", "cannot lend and hold one read-only array");
}

// `int use() { _Bool r = at(table, 0, 2) == at(table, 1, 2); T *p = table; check(p[1] == other); return 0; }`: the table is lent twice in one full expression, and its
// values are still known (record 0076 item 10's read row: without it the group of `table` in `use`'s `ensures` fails).  Mode 0: verifies; 1: `check(p[1] == inc)` fails
void kc_two_lends(Kit& k, int mode)
{
    const ArrKit a {arr_kit(k)};
    const Type pt {k.ptr(FnSel::ptr(a.t))};
    Function* f {k.fn("at", k.i32, {{"t", pt}, {"i", k.i32}, {"n", k.i32}})};
    k.req(f, arr_range(k, f, AtomKind::ReadsRange, 0, k.F(f, 2), 0));
    k.req(f, k.land(k.ge_c(k.F(f, 1), k.i32, "0"), k.lt(k.F(f, 1), k.F(f, 2))));
    k.ens(f, arr_range(k, f, AtomKind::ReadsRange, 0, k.F(f, 2), 0));
    arr_done(k, f, {k.ret(k.num(k.i32, "0"))});
    Global* g {kc_table(k, a)};
    Function* u {k.fn("use", k.i32)};
    const Var* r {k.local(u, "r", k.bl)};
    const Expr* first {k.call(f, {kc_first(k, g), k.num(k.i32, "0"), k.num(k.i32, "2")})};
    const Expr* second {k.call(f, {kc_first(k, g), k.num(k.i32, "1"), k.num(k.i32, "2")})};
    const Var* p {k.local(u, "p", pt)};
    const Expr* one {k.deref(k.b.elem_addr(k.pn(p), k.num(k.i32, "1"), k.at()))};
    const Stmt* chk {k.chk(k.eq(one, FnSel::value(k, a.t, mode == 1 ? a.inc : a.other)))};
    arr_done(k, u, {k.decl(r, k.eq(first, second)), k.decl(p, kc_first(k, g)), chk, k.ret(k.num(k.i32, "0"))});
    arr_end(k, a);
    if (mode == 1)
    {
        k.fail("check", chk->loc);
    }
}

// A table of `K1` decayed with another `K`'s type, which only check_program catches (the argument and the result below agree with their own types).  Mode 0: `&table[0]`
// typed `K2 *` and passed to a `K2 *` parameter; 1: a function that returns `K2` returns the loaded element `table[0]`
void kc_other_type(Kit& k, int mode)
{
    const ArrKit a {arr_kit(k)};
    FnType* other {FnSel::type(k, "int (int)", k.i32, {k.i32})};
    Global* g {kc_table(k, a)};
    if (mode == 0)
    {
        const Type pt {k.ptr(FnSel::ptr(other))};
        Function* r {k.fn("r", k.vd, {{"t", pt}})};
        arr_done(k, r, {});
        Function* f {k.fn("f", k.vd)};
        const Expr* first {kc_first(k, g)};
        const_cast<Expr*>(first)->type = pt;
        arr_done(k, f, {k.es(k.call(r, {first}))});
    }
    else
    {
        Function* f {k.fn("f", FnSel::ptr(other))};
        arr_done(k, f, {k.ret(k.deref(kc_first(k, g)))});
    }
    FnSel::body(k, other);
    arr_end(k, a);
}

void define_fnptr_kconst_cases()
{
    rc("fnptr_kcrej_element_of_another_type",
       "the address of an element does not have a pointer to the array's element type",
       [](Kit& k)
       {
           kc_other_type(k, 0);
       });
    rc("fnptr_kcrej_return_element_of_another_type", "returns a value that is not of the function's own",
       [](Kit& k)
       {
           kc_other_type(k, 1);
       });
    lc("fnptr_kc_two_lends", "a `const` table lent twice in one full expression: its values stay known",
       [](Kit& k)
       {
           kc_two_lends(k, 0);
       });
    lc("fnptr_kc_two_lends_wrong", "a wrong value of an element after the two lends",
       [](Kit& k)
       {
           kc_two_lends(k, 1);
       });
    lc("fnptr_kc_range", "a `const` table lent to a callee's read range",
       [](Kit& k)
       {
           kc_range(k, 0);
       });
    lc("fnptr_kc_range_long", "three elements asked of a table of two",
       [](Kit& k)
       {
           kc_range(k, 1);
       });
    lc("fnptr_kc_range_untested", "an element behind the pointer is called without a test",
       [](Kit& k)
       {
           kc_range(k, 2);
       });
    lc("fnptr_kc_local", "a `const` table in a pointer local: the elements stay known",
       [](Kit& k)
       {
           kc_local(k, 0);
       });
    lc("fnptr_kc_local_wrong", "a wrong value of an element read through the local",
       [](Kit& k)
       {
           kc_local(k, 1);
       });
    lc("fnptr_kc_local_bound", "past the table's end through the local",
       [](Kit& k)
       {
           kc_local(k, 2);
       });
    lc("fnptr_kc_holds", "a callee that names the table and receives it", kc_holds);
    rc("fnptr_kcrej_table_owned", "which owns what it is passed",
       [](Kit& k)
       {
           const ArrKit a {arr_kit(k)};
           Global* g {kc_table(k, a)};
           Function* r {k.fn("r", k.vd, {{"t", k.ptr(FnSel::ptr(a.t))}})};
           k.req(r, arr_range(k, r, AtomKind::OwnsRange, 0, k.num(k.i32, "2"), 0));
           arr_done(k, r, {});
           Function* f {k.fn("f", k.vd)};
           arr_done(k, f, {k.es(k.call(r, {kc_first(k, g)}))});
           arr_end(k, a);
       });
}

} // namespace
