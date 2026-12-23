// (included by selftest.cpp) M4.7 session 5, record 0076 items 10 and 11: arrays of function pointers in every storage, `const` tables, ranges and quantifiers over them, and
// function-pointer results.  Cases `fnptr_arr_*` and `fnptr_res_*`: each verifies, its twins fail at the rows they name; `fnptr_arrrej_*` and `fnptr_resrej_*` are the rules of
// `check_program`.  Built with `FnSel` of selftest_cases80.inc.  The element of an array of K is an `Int` with no fact from its type (item 2): every case checks the text for one.
namespace {

struct ArrKit
{
    FnType* t {nullptr};
    Function* inc {nullptr};
    Function* other {nullptr};
};

// `int (*)(int)` with a contract, and two functions of it
ArrKit arr_kit(Kit& k)
{
    ArrKit a;
    a.t = sel_int_type(k, true);
    a.inc = sel_inc(k, "inc", "1000");
    a.other = sel_inc(k, "other", "1000");
    return a;
}

Type arr_of(Kit& k, const ArrKit& a, unsigned long long n)
{
    return k.prog.array_of(FnSel::ptr(a.t), n);
}

// The initial value of one element or member of static storage: `f` converted to K, the null constant (`f` null), or unknown (with what is written)
GlobalLeaf arr_leaf(Kit& k, const ArrKit& a, const Function* f, GlobalInit kind = GlobalInit::Value)
{
    GlobalLeaf l;
    l.kind = kind;
    l.init = f != nullptr ? k.b.fn_value(a.t, f, k.at()) : k.b.fn_null(a.t, k.at());
    l.value = l.init->value;
    l.loc = l.init->loc;
    return l;
}

// The body and the closing brace of `f`
void arr_done(Kit& k, Function* f, std::vector<const Stmt*> body)
{
    f->body = k.blkc(std::move(body));
    k.done(f);
}

// `fp(1)` through the loaded value `fp`, with `text` the called expression as written
const Expr* arr_call(Kit& k, const ArrKit& a, const Expr* fp, const std::string& text, SrcLoc* at = nullptr)
{
    const SrcLoc s {k.at()};
    if (at != nullptr)
    {
        *at = s;
    }
    return k.b.call(a.t->call, {k.num(k.i32, "1"), k.b.text(fp, text)}, s);
}

const Expr* arr_null(Kit& k, const ArrKit& a)
{
    return k.b.fn_null(a.t, k.at());
}

// The end of every case: the dispatcher's body and the check that no ordering comparison is written on a value of K
void arr_end(Kit& k, const ArrKit& a)
{
    FnSel::body(k, a.t);
    sel_no_range(k);
}

// `int run(int i) requires 0 <= i <= 2 { T t[3] = {0}; t[0] = inc; t[2] = other; if (t[i] != NULL) { int r = t[i](1); check(1 <= r <= 200); } check(t[1] == NULL); return 0; }`
// Mode 1: the call without the test (null-dereference); 2: `i <= 3` (out-of-bounds); 3: no zero fill, `t[1]` never written (uninitialized); 4: `check(t[1] != NULL)` fails
void arr_local(Kit& k, int mode)
{
    const ArrKit a {arr_kit(k)};
    Function* f {k.fn("run", k.i32, {{"i", k.i32}})};
    k.req(f, k.land(k.ge_c(k.F(f, 0), k.i32, "0"), k.le_c(k.F(f, 0), k.i32, mode == 2 ? "3" : "2")));
    Var* t {k.local(f, "t", arr_of(k, a, 3U))};
    f->mark_address_taken(t);
    t->zero_filled = mode != 3;
    const auto el = [&](const Expr* i)
    {
        return k.b.elem_addr(k.addr(t), i, k.at());
    };
    const Expr* rd {k.deref(el(k.pv(f, 0)))};
    std::vector<const Stmt*> body {k.decl(t, nullptr), k.store(el(k.num(k.i32, "0")), FnSel::value(k, a.t, a.inc)),
                                   k.store(el(k.num(k.i32, "2")), FnSel::value(k, a.t, a.other))};
    SrcLoc call_at;
    const Var* r {k.local(f, "r", k.i32)};
    const Expr* called {k.deref(el(k.pv(f, 0)))};
    const Stmt* call {k.blk({k.decl(r, arr_call(k, a, called, "t[i]", &call_at)),
                             k.chk(k.land(k.ge_c(k.v(r), k.i32, "1"), k.le_c(k.v(r), k.i32, "200")))})};
    if (mode == 1)
    {
        body.push_back(call);
    }
    else
    {
        body.push_back(k.iff(k.ne(rd, arr_null(k, a)), call));
    }
    const Expr* one {k.deref(el(k.num(k.i32, "1")))};
    const Stmt* chk {k.chk(mode == 4 ? k.ne(one, arr_null(k, a)) : k.eq(one, arr_null(k, a)))};
    if (mode != 1)
    {
        body.push_back(chk);
    }
    body.push_back(k.ret(k.num(k.i32, "0")));
    arr_done(k, f, body);
    arr_end(k, a);
    sel_has(k, "field v_fn_1_int_x20_x28int_x29: Int");
    if (mode == 1)
    {
        k.fail("null-dereference", call_at);
    }
    if (mode == 2)
    {
        k.fail("out-of-bounds", rd->loc);
    }
    if (mode == 3)
    {
        // `t[1]` and, at `i == 1`, `t[i]`
        k.fail("uninitialized", rd->loc);
        k.fail("uninitialized", one->loc);
    }
    if (mode == 4)
    {
        k.fail("check", chk->loc);
    }
}

// `T g[3] = {inc};` and `int main() { check(g[0] == inc); check(g[1] == NULL); g[0](1); return 0; }`.  Mode 1: `check(g[1] != NULL)`; 2: an unknown array (`extern`), where nothing is
// known and the call needs the test
void arr_global(Kit& k, int mode)
{
    const ArrKit a {arr_kit(k)};
    sel_reg(k, a.t, a.other);
    Global* g {k.prog.add_global("g", arr_of(k, a, 3U), k.at())};
    const bool unknown {mode == 2};
    g->elems = {arr_leaf(k, a, a.inc, unknown ? GlobalInit::Unknown : GlobalInit::Value)};
    g->rest = unknown ? ArrayRest::Unknown : ArrayRest::Zero;
    const auto el = [&](const std::string& i)
    {
        return k.b.elem_addr(k.b.global_addr(g, k.at()), k.num(k.i32, i), k.at());
    };
    Function* m {k.fn("main", k.i32)};
    const Stmt* first {k.chk(k.eq(k.deref(el("0")), FnSel::value(k, a.t, a.inc)))};
    const Expr* one {k.deref(el("1"))};
    const Stmt* second {k.chk(mode == 1 ? k.ne(one, arr_null(k, a)) : k.eq(one, arr_null(k, a)))};
    std::vector<const Stmt*> body;
    SrcLoc call_at;
    if (unknown)
    {
        body.push_back(k.es(arr_call(k, a, k.deref(el("0")), "g[0]", &call_at)));
    }
    else
    {
        body = {first, second, k.es(arr_call(k, a, k.deref(el("0")), "g[0]"))};
    }
    body.push_back(k.ret(k.num(k.i32, "0")));
    m->body = k.blk(body);
    k.done(m);
    k.prog.set_entry(m);
    arr_end(k, a);
    if (mode == 1)
    {
        k.fail("check", second->loc);
    }
    if (mode == 2)
    {
        k.fail("null-dereference", call_at);
    }
}

// `T g[2][2] = {{inc}, {NULL, other}};` and `int main() { check(g[0][1] == NULL | != NULL); g[0][0](1); g[1][1](1); return 0; }`
void arr_global_matrix(Kit& k, bool wrong)
{
    const ArrKit a {arr_kit(k)};
    Global* g {k.prog.add_global("g", k.prog.array_of(arr_of(k, a, 2U), 2U), k.at())};
    GlobalLeaf r0;
    r0.elems = {arr_leaf(k, a, a.inc)};
    r0.loc = k.at();
    GlobalLeaf r1;
    r1.elems = {arr_leaf(k, a, nullptr), arr_leaf(k, a, a.other)};
    r1.loc = k.at();
    g->elems = {r0, r1};
    g->rest = ArrayRest::Zero;
    const auto el = [&](const std::string& i, const std::string& j)
    {
        return k.b.elem_addr(k.b.elem_addr(k.b.global_addr(g, k.at()), k.num(k.i32, i), k.at()), k.num(k.i32, j),
                             k.at());
    };
    Function* m {k.fn("main", k.i32)};
    const Expr* hole {k.deref(el("0", "1"))};
    const Stmt* chk {k.chk(wrong ? k.ne(hole, arr_null(k, a)) : k.eq(hole, arr_null(k, a)))};
    m->body = k.blk({chk, k.es(arr_call(k, a, k.deref(el("0", "0")), "g[0][0]")),
                     k.es(arr_call(k, a, k.deref(el("1", "1")), "g[1][1]")), k.ret(k.num(k.i32, "0"))});
    k.done(m);
    k.prog.set_entry(m);
    arr_end(k, a);
    if (wrong)
    {
        k.fail("check", chk->loc);
    }
}

// `int run(int i, int j) requires 0 <= i < 2 && 0 <= j < 3 { T m[2][3] = {0}; m[1][2] = inc; if (m[i][j] != NULL) m[i][j](1); check(m[0][0] == NULL); check(m[1][2] != NULL); }`
void arr_local_matrix(Kit& k, bool wrong)
{
    const ArrKit a {arr_kit(k)};
    Function* f {k.fn("run", k.i32, {{"i", k.i32}, {"j", k.i32}})};
    k.req(f, k.land(k.ge_c(k.F(f, 0), k.i32, "0"), k.le_c(k.F(f, 0), k.i32, "1")));
    k.req(f, k.land(k.ge_c(k.F(f, 1), k.i32, "0"), k.le_c(k.F(f, 1), k.i32, "2")));
    Var* m {k.local(f, "m", k.prog.array_of(arr_of(k, a, 3U), 2U))};
    f->mark_address_taken(m);
    m->zero_filled = true;
    const auto el = [&](const Expr* i, const Expr* j)
    {
        return k.b.elem_addr(k.b.elem_addr(k.addr(m), i, k.at()), j, k.at());
    };
    const auto at = [&](const std::string& i, const std::string& j)
    {
        return el(k.num(k.i32, i), k.num(k.i32, j));
    };
    const Expr* last {k.deref(at("1", "2"))};
    const Stmt* chk {k.chk(wrong ? k.eq(last, arr_null(k, a)) : k.ne(last, arr_null(k, a)))};
    arr_done(k, f,
             {k.decl(m, nullptr), k.store(at("1", "2"), FnSel::value(k, a.t, a.inc)),
              k.iff(k.ne(k.deref(el(k.pv(f, 0), k.pv(f, 1))), arr_null(k, a)),
                    k.es(arr_call(k, a, k.deref(el(k.pv(f, 0), k.pv(f, 1))), "m[i][j]"))),
              k.chk(k.eq(k.deref(at("0", "0")), arr_null(k, a))), chk, k.ret(k.num(k.i32, "0"))});
    arr_end(k, a);
    if (wrong)
    {
        k.fail("check", chk->loc);
    }
}

// `int run() { static T t[2]; t[0] = inc; t[0](1); check(t[0] == inc | NULL); return 0; }` (the `static` local's atom as the encoder adds it)
void arr_static_local(Kit& k, bool wrong)
{
    const ArrKit a {arr_kit(k)};
    Function* f {k.fn("run", k.i32)};
    Global* g {k.prog.add_global("t", arr_of(k, a, 2U), k.at(), f)};
    g->rest = ArrayRest::Zero;
    sel_implicit(k, f, g, 0);
    const auto el = [&]()
    {
        return k.b.elem_addr(k.b.global_addr(g, k.at()), k.num(k.i32, "0"), k.at());
    };
    const Expr* read {k.deref(el())};
    const Stmt* chk {k.chk(k.eq(read, wrong ? arr_null(k, a) : FnSel::value(k, a.t, a.inc)))};
    arr_done(k, f,
             {k.store(el(), FnSel::value(k, a.t, a.inc)), k.es(arr_call(k, a, k.deref(el()), "t[0]")), chk,
              k.ret(k.num(k.i32, "0"))});
    arr_end(k, a);
    if (wrong)
    {
        k.fail("check", chk->loc);
    }
}

// `calloc`'s view of one `struct box { T tab[2]; int n; }`: NULL, or the block with each element null and `n` zero
Function* arr_calloc_view(Kit& k, const ArrKit& a, const StructType* box)
{
    const Type pt {k.ptr(k.st(box))};
    Function* f {k.fn("calloc", pt)};
    f->allocator = Allocator::Platform;
    k.trusted(f, "vlibc: calloc returns NULL or one new block; typed view: one struct box, decision 0047");
    const Expr* rhs {k.b.atom(AtomKind::OwnsBlock, k.R(f), -1, k.at())};
    for (const char* i : {"0", "1"})
    {
        const Expr* el {k.b.elem_addr(k.mem(k.R(f), 0), k.num(k.i32, i), k.at())};
        rhs = k.land(rhs, k.eq(k.deref(el), arr_null(k, a)));
    }
    rhs = k.land(rhs, k.eq(k.deref(k.mem(k.R(f), 1)), k.num(k.i32, "0")));
    k.ens(f, k.lor(k.eq(k.R(f), k.nul(pt)), rhs));
    k.done(f);
    return f;
}

// `struct box { T tab[2]; int n; }; void run() { struct box *p = calloc(1, sizeof *p); if (p) { check(p->tab[1] == NULL | != NULL); p->tab[0] = inc; p->tab[0](1); [p->tab[1](1);] free(p); } }`
// Mode 1: `calloc`'s zero is null (the check fails); 2: a call of the zero element (null-dereference)
void arr_member_heap(Kit& k, int mode)
{
    const ArrKit a {arr_kit(k)};
    StructType* box {k.strukt("box", {{"tab", arr_of(k, a, 2U)}, {"n", k.i32}})};
    const Type sp {k.ptr(k.st(box))};
    Function* mk {arr_calloc_view(k, a, box)};
    Function* fr {heap_free_view(k, k.st(box))};
    Function* f {k.fn("run", k.vd)};
    const Var* p {k.local(f, "p", sp)};
    const auto el = [&](const std::string& i)
    {
        return k.b.elem_addr(k.mem(k.pn(p), 0), k.num(k.i32, i), k.at());
    };
    const Expr* one {k.deref(el("1"))};
    const Stmt* chk {k.chk(mode == 1 ? k.ne(one, arr_null(k, a)) : k.eq(one, arr_null(k, a)))};
    SrcLoc call_at;
    std::vector<const Stmt*> in {chk, k.store(el("0"), FnSel::value(k, a.t, a.inc)),
                                 k.es(arr_call(k, a, k.deref(el("0")), "p->tab[0]"))};
    if (mode == 2)
    {
        in.push_back(k.es(arr_call(k, a, k.deref(el("1")), "p->tab[1]", &call_at)));
    }
    in.push_back(k.es(k.call(fr, {k.pn(p)})));
    arr_done(k, f, {k.decl(p, k.call(mk, {})), k.iff(k.ne(k.pn(p), k.nul(sp)), k.blk(in))});
    arr_end(k, a);
    if (mode == 1)
    {
        k.fail("check", chk->loc);
    }
    if (mode == 2)
    {
        k.fail("null-dereference", call_at);
    }
}

// `int f(struct box *s, int i) requires owns(*s) && 0 <= i < 2 ensures owns(*s) { [if (s->tab[i] != NULL)] return s->tab[i](1); return 0; }`; twin: no test (null-dereference)
void arr_member_param(Kit& k, bool tested)
{
    const ArrKit a {arr_kit(k)};
    StructType* box {k.strukt("box", {{"tab", arr_of(k, a, 2U)}, {"n", k.i32}})};
    const Type sp {k.ptr(k.st(box))};
    Function* f {k.fn("f", k.i32, {{"s", sp}, {"i", k.i32}})};
    k.req(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "s"), 0, k.at()));
    k.req(f, k.land(k.ge_c(k.F(f, 1), k.i32, "0"), k.le_c(k.F(f, 1), k.i32, "1")));
    k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "s"), 0, k.at()));
    const auto el = [&]()
    {
        return k.b.elem_addr(k.mem(k.pv(f, 0), 0), k.pv(f, 1), k.at());
    };
    SrcLoc call_at;
    const Stmt* call {k.ret(arr_call(k, a, k.deref(el()), "s->tab[i]", &call_at))};
    std::vector<const Stmt*> body;
    if (tested)
    {
        body = {k.iff(k.ne(k.deref(el()), arr_null(k, a)), k.blk({call})), k.ret(k.num(k.i32, "0"))};
    }
    else
    {
        body = {call};
    }
    arr_done(k, f, body);
    sel_reg(k, a.t, a.inc);
    arr_end(k, a);
    if (!tested)
    {
        k.fail("null-dereference", call_at);
    }
}

// `struct item { T cb; int n; }; int run(int i) requires 0 <= i < 2 { struct item s[2] = {0}; s[1].cb = inc; if (s[i].cb != NULL) s[i].cb(1); check(s[0].cb == NULL | != NULL); }`
void arr_of_structs(Kit& k, bool wrong)
{
    const ArrKit a {arr_kit(k)};
    StructType* item {k.strukt("item", {{"cb", FnSel::ptr(a.t)}, {"n", k.i32}})};
    Function* f {k.fn("run", k.i32, {{"i", k.i32}})};
    k.req(f, k.land(k.ge_c(k.F(f, 0), k.i32, "0"), k.le_c(k.F(f, 0), k.i32, "1")));
    Var* s {k.local(f, "s", k.prog.array_of(k.st(item), 2U))};
    f->mark_address_taken(s);
    s->zero_filled = true;
    const auto cb = [&](const Expr* i)
    {
        return k.mem(k.b.elem_addr(k.addr(s), i, k.at()), 0);
    };
    const Expr* zero {k.deref(cb(k.num(k.i32, "0")))};
    const Stmt* chk {k.chk(wrong ? k.ne(zero, arr_null(k, a)) : k.eq(zero, arr_null(k, a)))};
    arr_done(
        k, f,
        {k.decl(s, nullptr), k.store(cb(k.num(k.i32, "1")), FnSel::value(k, a.t, a.inc)),
         k.iff(k.ne(k.deref(cb(k.pv(f, 0))), arr_null(k, a)), k.es(arr_call(k, a, k.deref(cb(k.pv(f, 0))), "s[i].cb"))),
         chk, k.ret(k.num(k.i32, "0"))});
    arr_end(k, a);
    if (wrong)
    {
        k.fail("check", chk->loc);
    }
}

// `void run() { T x = inc; T *p[2] = {&x, NULL}; (*p[0])(1); check(p[1] == NULL | != NULL); }`: an array of pointers to a pointer to a function
void arr_of_pointers(Kit& k, bool wrong)
{
    const ArrKit a {arr_kit(k)};
    Function* f {k.fn("run", k.vd)};
    Var* x {k.cell(f, "x", FnSel::ptr(a.t))};
    const Type pp {k.ptr(FnSel::ptr(a.t))};
    Var* p {k.local(f, "p", k.prog.array_of(pp, 2U))};
    f->mark_address_taken(p);
    p->zero_filled = true;
    const auto el = [&](const std::string& i)
    {
        return k.b.elem_addr(k.addr(p), k.num(k.i32, i), k.at());
    };
    const Expr* one {k.deref(el("1"))};
    const Stmt* chk {k.chk(wrong ? k.ne(one, k.nul(pp)) : k.eq(one, k.nul(pp)))};
    arr_done(k, f,
             {k.decl(x, FnSel::value(k, a.t, a.inc)), k.decl(p, nullptr), k.store(el("0"), k.addr(x)),
              k.es(arr_call(k, a, k.deref(k.deref(el("0"))), "*p[0]")), chk});
    arr_end(k, a);
    if (wrong)
    {
        k.fail("check", chk->loc);
    }
}

// `bool nn(int i, T *t, int n) { return !(0 <= i && i < n) || t[i] != NULL; }`, inlined: `forall(nn, t, n)` over the site's `t` and `n`
const Expr* arr_forall_nonnull(Kit& k, const ArrKit& a, int id, const Expr* t, const Expr* n)
{
    const Type pt {k.ptr(FnSel::ptr(a.t))};
    const auto i = [&]()
    {
        return k.b.bound(id, k.i32.int_type, "i", k.at());
    };
    const Expr* ft {k.b.forall_arg(id, 0, pt, "t", k.at())};
    const Expr* fn {k.b.forall_arg(id, 1, k.i32, "n", k.at())};
    const Expr* in {k.land(k.ge_c(i(), k.i32, "0"), k.lt(i(), fn))};
    const Expr* e {k.deref(k.b.elem_addr(ft, i(), k.at()))};
    return k.b.forall(id, k.i32.int_type, k.lor(k.lnot(in), k.ne(e, arr_null(k, a))), {t, n}, "forall(nn, t, n)", "nn",
                      k.at());
}

// `bool same(int i, T *x, T *y, int n) { return !(0 <= i && i < n) || x[i] == y[i]; }`
const Expr* arr_forall_same(Kit& k, const ArrKit& a, int id, const Expr* x, const Expr* y, const Expr* n)
{
    const Type pt {k.ptr(FnSel::ptr(a.t))};
    const auto i = [&]()
    {
        return k.b.bound(id, k.i32.int_type, "i", k.at());
    };
    const Expr* fx {k.b.forall_arg(id, 0, pt, "x", k.at())};
    const Expr* fy {k.b.forall_arg(id, 1, pt, "y", k.at())};
    const Expr* fn {k.b.forall_arg(id, 2, k.i32, "n", k.at())};
    const Expr* in {k.land(k.ge_c(i(), k.i32, "0"), k.lt(i(), fn))};
    const Expr* ex {k.deref(k.b.elem_addr(fx, i(), k.at()))};
    const Expr* ey {k.deref(k.b.elem_addr(fy, i(), k.at()))};
    return k.b.forall(id, k.i32.int_type, k.lor(k.lnot(in), k.eq(ex, ey)), {x, y, n}, "forall(same, x, y, n)", "same",
                      k.at());
}

// A range atom over `T *` of `n` elements starting at parameter `p` of `f`
const Expr* arr_range(Kit& k, Function* f, AtomKind kind, int p, const Expr* n, int amount)
{
    return k.b.range_atom(kind, k.b.text(k.F(f, p), f->params[static_cast<size_t>(p)].name), n, amount, k.at());
}

// `int at(T *t, int i, int n) requires reads_range(t, n) && 0 <= i < n ensures reads_range(t, n) { if (t[i] != NULL) return t[i](1); return 0; }` and a caller that passes a local
// array.  Twin: no test (null-dereference)
void arr_range_read(Kit& k, bool tested)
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
    if (tested)
    {
        arr_done(k, f, {k.iff(k.ne(k.deref(el()), arr_null(k, a)), k.blk({call})), k.ret(k.num(k.i32, "0"))});
    }
    else
    {
        arr_done(k, f, {call});
    }
    Function* g {k.fn("use", k.i32)};
    Var* v {k.local(g, "v", arr_of(k, a, 2U))};
    g->mark_address_taken(v);
    v->zero_filled = true;
    const auto first = [&]()
    {
        return k.b.elem_addr(k.addr(v), k.num(k.i32, "0"), k.at());
    };
    const Var* r {k.local(g, "r", k.i32)};
    arr_done(k, g,
             {k.decl(v, nullptr), k.store(first(), FnSel::value(k, a.t, a.inc)),
              k.decl(r, k.call(f, {first(), k.num(k.i32, "1"), k.num(k.i32, "2")})), k.ret(k.v(r))});
    arr_end(k, a);
    if (!tested)
    {
        k.fail("null-dereference", call_at);
    }
}

// `void fill(T *p, int n) requires owns_range(p, n) && 0 <= n <= 100 ensures owns_range(p, n) && forall(nn, p, n) { int i = 0; while (i < n) invariant(0 <= i <= n)
// invariant(forall(nn, p, i)) { p[i] = inc | (i == 1 ? NULL : inc); i++; } check(forall(nn, p, n)); }`: a quantifier in a loop invariant, a `check` and a contract over a table
void arr_fill(Kit& k, bool wrong)
{
    const ArrKit a {arr_kit(k)};
    const Type pt {k.ptr(FnSel::ptr(a.t))};
    Function* f {k.fn("fill", k.vd, {{"p", pt}, {"n", k.i32}})};
    k.req(f, arr_range(k, f, AtomKind::OwnsRange, 0, k.F(f, 1), 0));
    k.req(f, k.land(k.ge_c(k.F(f, 1), k.i32, "0"), k.le_c(k.F(f, 1), k.i32, "100")));
    k.ens(f, arr_range(k, f, AtomKind::OwnsRange, 0, k.F(f, 1), 0));
    k.ens(f, arr_forall_nonnull(k, a, 0, k.F(f, 0), k.F(f, 1)));
    Var* i {k.local(f, "i", k.i32)};
    const auto el = [&]()
    {
        return k.b.elem_addr(k.pv(f, 0), k.v(i), k.at());
    };
    const Expr* value {wrong ? k.cond(k.eq(k.v(i), k.num(k.i32, "1")), arr_null(k, a), FnSel::value(k, a.t, a.inc))
                             : FnSel::value(k, a.t, a.inc)};
    const Stmt* body {k.blk({k.store(el(), value), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))})};
    const Clause keep {k.cl(arr_forall_nonnull(k, a, 0, k.pv(f, 0), k.v(i)))};
    const Stmt* loop {k.whl(k.lt(k.v(i), k.pv(f, 1)),
                            {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pv(f, 1)))), keep},
                            {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, body)};
    const Stmt* chk {k.chk(arr_forall_nonnull(k, a, 0, k.pv(f, 0), k.pv(f, 1)))};
    arr_done(k, f, {k.decl(i, k.num(k.i32, "0")), loop, chk});
    sel_reg(k, a.t, a.other);
    arr_end(k, a);
    if (wrong)
    {
        k.fail("invariant-preserved", keep.loc);
    }
}

// `void copy(T *x, T *y, int n) requires reads_range(x, n) && owns_range(y, n) && 0 <= n <= 100 ensures ... && forall(same, y, x, n)`: two elements of one K under a quantifier
void arr_copy(Kit& k, bool wrong)
{
    const ArrKit a {arr_kit(k)};
    const Type pt {k.ptr(FnSel::ptr(a.t))};
    Function* f {k.fn("copy", k.vd, {{"x", pt}, {"y", pt}, {"n", k.i32}})};
    k.req(f, arr_range(k, f, AtomKind::ReadsRange, 0, k.F(f, 2), 0));
    k.req(f, arr_range(k, f, AtomKind::OwnsRange, 1, k.F(f, 2), 1));
    k.req(f, k.land(k.ge_c(k.F(f, 2), k.i32, "0"), k.le_c(k.F(f, 2), k.i32, "100")));
    k.ens(f, arr_range(k, f, AtomKind::ReadsRange, 0, k.F(f, 2), 0));
    k.ens(f, arr_range(k, f, AtomKind::OwnsRange, 1, k.F(f, 2), 1));
    k.ens(f, arr_forall_same(k, a, 0, k.F(f, 1), k.F(f, 0), k.F(f, 2)));
    Var* i {k.local(f, "i", k.i32)};
    const auto el = [&](int p)
    {
        return k.b.elem_addr(k.pv(f, p), k.v(i), k.at());
    };
    const Stmt* body {k.blk({k.store(el(1), wrong ? FnSel::value(k, a.t, a.inc) : k.deref(el(0))),
                             k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))})};
    const Clause keep {k.cl(arr_forall_same(k, a, 0, k.pv(f, 1), k.pv(f, 0), k.v(i)))};
    const Stmt* loop {k.whl(k.lt(k.v(i), k.pv(f, 2)),
                            {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pv(f, 2)))), keep},
                            {k.cl(k.sub(k.pv(f, 2), k.v(i)))}, body)};
    arr_done(k, f, {k.decl(i, k.num(k.i32, "0")), loop});
    arr_end(k, a);
    if (wrong)
    {
        k.fail("invariant-preserved", keep.loc);
    }
}

// `int call_at(T *t, int i, int n) requires reads_range(t, n) && 0 <= i < n && forall(nn, t, n) ensures reads_range(t, n) { return t[i](1); }` and a caller with a local array; twin:
// one element of the caller's array is null (the precondition fails)
void arr_quantified_call(Kit& k, bool hole)
{
    const ArrKit a {arr_kit(k)};
    const Type pt {k.ptr(FnSel::ptr(a.t))};
    Function* f {k.fn("call_at", k.i32, {{"t", pt}, {"i", k.i32}, {"n", k.i32}})};
    k.req(f, arr_range(k, f, AtomKind::ReadsRange, 0, k.F(f, 2), 0));
    k.req(f, k.land(k.ge_c(k.F(f, 1), k.i32, "0"), k.lt(k.F(f, 1), k.F(f, 2))));
    k.req(f, arr_forall_nonnull(k, a, 0, k.F(f, 0), k.F(f, 2)));
    k.ens(f, arr_range(k, f, AtomKind::ReadsRange, 0, k.F(f, 2), 0));
    arr_done(k, f, {k.ret(arr_call(k, a, k.deref(k.b.elem_addr(k.pv(f, 0), k.pv(f, 1), k.at())), "t[i]"))});
    Function* g {k.fn("use", k.i32)};
    Var* v {k.local(g, "v", arr_of(k, a, 2U))};
    g->mark_address_taken(v);
    v->zero_filled = true;
    const auto el = [&](const std::string& i)
    {
        return k.b.elem_addr(k.addr(v), k.num(k.i32, i), k.at());
    };
    const Var* r {k.local(g, "r", k.i32)};
    const Expr* call {k.call(f, {el("0"), k.num(k.i32, "1"), k.num(k.i32, "2")})};
    std::vector<const Stmt*> body {k.decl(v, nullptr), k.store(el("0"), FnSel::value(k, a.t, a.inc))};
    if (!hole)
    {
        body.push_back(k.store(el("1"), FnSel::value(k, a.t, a.other)));
    }
    body.push_back(k.decl(r, call));
    body.push_back(k.ret(k.v(r)));
    arr_done(k, g, body);
    sel_reg(k, a.t, a.other);
    arr_end(k, a);
    if (hole)
    {
        // the call's two preconditions of this line are the index bound and the quantifier: the second fails
        k.fail_only("precondition", call->loc, 2U, 1U);
    }
}

// `T g[2] = {inc}; int f() requires reads(g) && g[0] != NULL ensures reads(g) { return g[0](1); }` called by `main`: the whole-array atom over a global table.  Twin: no
// `g[0] != NULL` (null-dereference)
void arr_whole_global(Kit& k, bool stated)
{
    const ArrKit a {arr_kit(k)};
    Global* g {k.prog.add_global("g", arr_of(k, a, 2U), k.at())};
    g->elems = {arr_leaf(k, a, a.inc)};
    g->rest = ArrayRest::Zero;
    const auto first = [&]()
    {
        return k.b.elem_addr(k.b.global_addr(g, k.at()), k.num(k.i32, "0"), k.at());
    };
    Function* f {k.fn("f", k.i32)};
    k.req(f, k.b.global_atom(AtomKind::Reads, k.b.global_addr(g, k.at()), 0, k.at()));
    if (stated)
    {
        k.req(f, k.ne(k.deref(first()), arr_null(k, a)));
    }
    k.ens(f, k.b.global_atom(AtomKind::Reads, k.b.global_addr(g, k.at()), 0, k.at()));
    SrcLoc call_at;
    arr_done(k, f, {k.ret(arr_call(k, a, k.deref(first()), "g[0]", &call_at))});
    Function* m {k.fn("main", k.i32)};
    m->body = k.blk({k.es(k.call(f, {})), k.ret(k.num(k.i32, "0"))});
    k.done(m);
    k.prog.set_entry(m);
    arr_end(k, a);
    if (!stated)
    {
        k.fail("null-dereference", call_at);
    }
}

// `struct box { T tab[2]; }; int f(struct box *s) requires reads(s->tab) && s->tab[1] != NULL ensures reads(s->tab) { return s->tab[1](1); }`: the whole-array atom over a member
void arr_whole_member(Kit& k, bool stated)
{
    const ArrKit a {arr_kit(k)};
    StructType* box {k.strukt("box", {{"tab", arr_of(k, a, 2U)}, {"n", k.i32}})};
    const Type sp {k.ptr(k.st(box))};
    Function* f {k.fn("f", k.i32, {{"s", sp}})};
    const auto one = [&](const Expr* s)
    {
        return k.b.elem_addr(k.mem(s, 0), k.num(k.i32, "1"), k.at());
    };
    k.req(f, k.b.atom(AtomKind::Reads, k.mem(k.F(f, 0), 0), 0, k.at()));
    if (stated)
    {
        k.req(f, k.ne(k.deref(one(k.F(f, 0))), arr_null(k, a)));
    }
    k.ens(f, k.b.atom(AtomKind::Reads, k.mem(k.F(f, 0), 0), 0, k.at()));
    SrcLoc call_at;
    arr_done(k, f, {k.ret(arr_call(k, a, k.deref(one(k.pv(f, 0))), "s->tab[1]", &call_at))});
    sel_reg(k, a.t, a.inc);
    arr_end(k, a);
    if (!stated)
    {
        k.fail("null-dereference", call_at);
    }
}

// `static const T table[3] = {inc, other};` (mode 4: a `static` local of `use`) read at a symbolic index; `int use(int i) requires 0 <= i < 2 { return table[i](1); }` and `main`
// checks `table[0] == inc`.  Mode 1: `i < 3`, the hole (null-dereference); 2: `i <= 3` (out-of-bounds); 3: `check(table[0] == other)` fails
void arr_const_table(Kit& k, int mode)
{
    const ArrKit a {arr_kit(k)};
    Function* f {k.fn("use", k.i32, {{"i", k.i32}})};
    k.req(f, k.land(k.ge_c(k.F(f, 0), k.i32, "0"), k.le_c(k.F(f, 0), k.i32, mode == 1 ? "2" : mode == 2 ? "3" : "1")));
    Global* g {k.prog.add_global("table", arr_of(k, a, 3U), k.at(), mode == 4 ? f : nullptr)};
    g->elems = {arr_leaf(k, a, a.inc), arr_leaf(k, a, a.other)};
    g->rest = ArrayRest::Zero;
    g->read_only = true;
    const auto el = [&](const Expr* i)
    {
        return k.b.elem_addr(k.b.global_addr(g, k.at()), i, k.at());
    };
    SrcLoc call_at;
    const Expr* rd {k.deref(el(k.pv(f, 0)))};
    arr_done(k, f, {k.ret(arr_call(k, a, rd, "table[i]", &call_at))});
    Function* m {k.fn("main", k.i32)};
    const Expr* first {k.deref(el(k.num(k.i32, "0")))};
    const Stmt* chk {k.chk(k.eq(first, FnSel::value(k, a.t, mode == 3 ? a.other : a.inc)))};
    // `main` of a program with a `static` local table names nothing: the function's own group holds it
    std::vector<const Stmt*> body {k.es(k.call(f, {k.num(k.i32, "0")})), k.ret(k.num(k.i32, "0"))};
    if (mode != 4)
    {
        body.insert(body.begin(), chk);
    }
    m->body = k.blk(body);
    k.done(m);
    k.prog.set_entry(m);
    arr_end(k, a);
    if (mode == 1)
    {
        k.fail("null-dereference", call_at);
    }
    if (mode == 2)
    {
        // past the end, and the hole at `i == 2` on the way
        k.fail("out-of-bounds", rd->loc);
        k.fail("null-dereference", call_at);
    }
    if (mode == 3)
    {
        k.fail("check", chk->loc);
    }
}

// `T pick(int w) ensures r != NULL && (r == inc || r == other) { return w == 0 ? inc : other | NULL; }` and `int run(int w) { T p = pick(w); int r = p(1); [check(p == inc);] }`.
// Mode 1: a path returns null (the postcondition); 2: which function is unknown (the check fails)
void res_pick(Kit& k, int mode)
{
    const ArrKit a {arr_kit(k)};
    Function* pick {k.fn("pick", FnSel::ptr(a.t), {{"w", k.i32}})};
    const Expr* nonnull {k.ne(k.R(pick), arr_null(k, a))};
    k.ens(pick, nonnull);
    k.ens(pick, k.lor(k.eq(k.R(pick), FnSel::value(k, a.t, a.inc)), k.eq(k.R(pick), FnSel::value(k, a.t, a.other))));
    const Expr* out {k.cond(k.eq(k.pv(pick, 0), k.num(k.i32, "0")), FnSel::value(k, a.t, a.inc),
                            mode == 1 ? arr_null(k, a) : FnSel::value(k, a.t, a.other))};
    const Stmt* ret {k.ret(out)};
    pick->body = k.blk({ret});
    k.done(pick);
    Function* run {k.fn("run", k.i32, {{"w", k.i32}})};
    const Var* p {k.local(run, "p", FnSel::ptr(a.t))};
    const Var* r {k.local(run, "r", k.i32)};
    const Stmt* chk {k.chk(k.eq(k.v(p), FnSel::value(k, a.t, a.inc)))};
    std::vector<const Stmt*> body {k.decl(p, k.call(pick, {k.pv(run, 0)})), k.decl(r, arr_call(k, a, k.v(p), "p")),
                                   k.chk(k.land(k.ge_c(k.v(r), k.i32, "1"), k.le_c(k.v(r), k.i32, "200")))};
    if (mode == 2)
    {
        body.push_back(chk);
    }
    body.push_back(k.ret(k.v(r)));
    arr_done(k, run, body);
    arr_end(k, a);
    if (mode == 1)
    {
        // the first `ensures` (`r != NULL`) fails on the null path, at the `return`; the second is not reached
        k.fail_only("postcondition", ret->loc, 2U, 0U);
    }
    if (mode == 2)
    {
        k.fail("check", chk->loc);
    }
}

// `T get(struct box *s, int i) requires reads(*s) && 0 <= i < 2 ensures reads(*s) && r == s->tab[i] { return s->tab[i]; }`: an element as a result; twin `ensures r == NULL`
void res_element(Kit& k, bool wrong)
{
    const ArrKit a {arr_kit(k)};
    StructType* box {k.strukt("box", {{"tab", arr_of(k, a, 2U)}, {"n", k.i32}})};
    const Type sp {k.ptr(k.st(box))};
    Function* f {k.fn("get", FnSel::ptr(a.t), {{"s", sp}, {"i", k.i32}})};
    k.req(f, k.b.atom(AtomKind::Reads, k.b.text(k.F(f, 0), "s"), 0, k.at()));
    k.req(f, k.land(k.ge_c(k.F(f, 1), k.i32, "0"), k.le_c(k.F(f, 1), k.i32, "1")));
    k.ens(f, k.b.atom(AtomKind::Reads, k.b.text(k.F(f, 0), "s"), 0, k.at()));
    k.ens(f, k.eq(k.R(f), wrong ? arr_null(k, a) : k.deref(k.b.elem_addr(k.mem(k.F(f, 0), 0), k.F(f, 1), k.at()))));
    const Stmt* ret {k.ret(k.deref(k.b.elem_addr(k.mem(k.pv(f, 0), 0), k.pv(f, 1), k.at())))};
    arr_done(k, f, {ret});
    sel_reg(k, a.t, a.inc);
    arr_end(k, a);
    if (wrong)
    {
        k.fail("postcondition", ret->loc);
    }
}

void define_fnptr_array_cases()
{
    lc("fnptr_arr_local",
       "an array of pointers to functions, automatic: zero is null, stores, a call at a symbolic index",
       [](Kit& k)
       {
           arr_local(k, 0);
       });
    lc("fnptr_arr_local_untested", "the element is not tested: null-dereference",
       [](Kit& k)
       {
           arr_local(k, 1);
       });
    lc("fnptr_arr_local_bound", "an index past the end: out-of-bounds",
       [](Kit& k)
       {
           arr_local(k, 2);
       });
    lc("fnptr_arr_local_uninit", "an element never written: uninitialized",
       [](Kit& k)
       {
           arr_local(k, 3);
       });
    lc("fnptr_arr_local_wrong", "the zero-filled element is not non-null",
       [](Kit& k)
       {
           arr_local(k, 4);
       });
    lc("fnptr_arr_global", "a global array: `program_start` states each element's number and null for the rest",
       [](Kit& k)
       {
           arr_global(k, 0);
       });
    lc("fnptr_arr_global_wrong", "the element past the list is null",
       [](Kit& k)
       {
           arr_global(k, 1);
       });
    lc("fnptr_arr_global_unknown", "an unknown array: nothing is stated of an element, the call needs its test",
       [](Kit& k)
       {
           arr_global(k, 2);
       });
    lc("fnptr_arr_global_matrix", "a global matrix of pointers to functions",
       [](Kit& k)
       {
           arr_global_matrix(k, false);
       });
    lc("fnptr_arr_global_matrix_wrong", "its hole is null",
       [](Kit& k)
       {
           arr_global_matrix(k, true);
       });
    lc("fnptr_arr_matrix", "an automatic matrix read at two symbolic indices",
       [](Kit& k)
       {
           arr_local_matrix(k, false);
       });
    lc("fnptr_arr_matrix_wrong", "the stored element is not null",
       [](Kit& k)
       {
           arr_local_matrix(k, true);
       });
    lc("fnptr_arr_static", "a `static` local array",
       [](Kit& k)
       {
           arr_static_local(k, false);
       });
    lc("fnptr_arr_static_wrong", "the stored element is not null",
       [](Kit& k)
       {
           arr_static_local(k, true);
       });
    lc("fnptr_arr_member_heap", "a member array of a `calloc`ed structure: zero is null",
       [](Kit& k)
       {
           arr_member_heap(k, 0);
       });
    lc("fnptr_arr_member_heap_wrong", "the zero element is not non-null",
       [](Kit& k)
       {
           arr_member_heap(k, 1);
       });
    lc("fnptr_arr_member_heap_untested", "a call of the zero element: null-dereference",
       [](Kit& k)
       {
           arr_member_heap(k, 2);
       });
    lc("fnptr_arr_member_param", "a member array through a parameter `owns(*s)`",
       [](Kit& k)
       {
           arr_member_param(k, true);
       });
    lc("fnptr_arr_member_param_untested", "with nothing known of an element the call needs its test",
       [](Kit& k)
       {
           arr_member_param(k, false);
       });
    lc("fnptr_arr_of_structures", "an array of structures that hold a pointer to a function",
       [](Kit& k)
       {
           arr_of_structs(k, false);
       });
    lc("fnptr_arr_of_structures_wrong", "the zero-filled member is null",
       [](Kit& k)
       {
           arr_of_structs(k, true);
       });
    lc("fnptr_arr_of_pointers", "an array of pointers to cells of a pointer to a function",
       [](Kit& k)
       {
           arr_of_pointers(k, false);
       });
    lc("fnptr_arr_of_pointers_wrong", "the zero-filled element is null",
       [](Kit& k)
       {
           arr_of_pointers(k, true);
       });
    lc("fnptr_arr_range", "a range atom over a table: the callee reads and calls, the caller passes a local array",
       [](Kit& k)
       {
           arr_range_read(k, true);
       });
    lc("fnptr_arr_range_untested", "without the test the call may be of null",
       [](Kit& k)
       {
           arr_range_read(k, false);
       });
    lc("fnptr_arr_fill", "a table filled in a loop: the quantifier in a contract, an invariant and a `check`",
       [](Kit& k)
       {
           arr_fill(k, false);
       });
    lc("fnptr_arr_fill_wrong", "a null stored at one index breaks the invariant",
       [](Kit& k)
       {
           arr_fill(k, true);
       });
    lc("fnptr_arr_copy", "a copy loop: two elements of one K compared under a quantifier",
       [](Kit& k)
       {
           arr_copy(k, false);
       });
    lc("fnptr_arr_copy_wrong", "a copy that stores something else breaks it",
       [](Kit& k)
       {
           arr_copy(k, true);
       });
    lc("fnptr_arr_quantified_call", "non-null stated by a quantifier: the callee calls at any index",
       [](Kit& k)
       {
           arr_quantified_call(k, false);
       });
    lc("fnptr_arr_quantified_call_hole", "a caller's table with a hole fails the precondition",
       [](Kit& k)
       {
           arr_quantified_call(k, true);
       });
    lc("fnptr_arr_whole_global", "`reads(g)` of a global table: a fact of an element is stated beside it",
       [](Kit& k)
       {
           arr_whole_global(k, true);
       });
    lc("fnptr_arr_whole_global_unstated", "without it the call may be of null",
       [](Kit& k)
       {
           arr_whole_global(k, false);
       });
    lc("fnptr_arr_whole_member", "`reads(s->tab)` of a member table",
       [](Kit& k)
       {
           arr_whole_member(k, true);
       });
    lc("fnptr_arr_whole_member_unstated", "without the fact the call may be of null",
       [](Kit& k)
       {
           arr_whole_member(k, false);
       });
    lc("fnptr_arr_const", "a `const` table: known values, a call at a symbolic index",
       [](Kit& k)
       {
           arr_const_table(k, 0);
       });
    lc("fnptr_arr_const_hole", "the `const` table's hole must be excluded",
       [](Kit& k)
       {
           arr_const_table(k, 1);
       });
    lc("fnptr_arr_const_bound", "past the table's end: out-of-bounds",
       [](Kit& k)
       {
           arr_const_table(k, 2);
       });
    lc("fnptr_arr_const_wrong", "a wrong value of an element fails",
       [](Kit& k)
       {
           arr_const_table(k, 3);
       });
    lc("fnptr_arr_const_static", "a `static` local `const` table",
       [](Kit& k)
       {
           arr_const_table(k, 4);
       });
    lc("fnptr_res_pick", "a function with a body returns a pointer to a function; the caller calls it",
       [](Kit& k)
       {
           res_pick(k, 0);
       });
    lc("fnptr_res_pick_null", "a path that returns null breaks the `ensures`",
       [](Kit& k)
       {
           res_pick(k, 1);
       });
    lc("fnptr_res_pick_wrong", "which function it returns is unknown",
       [](Kit& k)
       {
           res_pick(k, 2);
       });
    lc("fnptr_res_element", "an element of a member array returned and compared by the `ensures`",
       [](Kit& k)
       {
           res_element(k, false);
       });
    lc("fnptr_res_element_wrong", "it is not null",
       [](Kit& k)
       {
           res_element(k, true);
       });

    // ---- what stays refused (record 0076 items 3, 8, 10 and "Not built") ----
    rc("fnptr_resrej_pure", "which a specification function or a function type cannot return",
       [](Kit& k)
       {
           const ArrKit a {arr_kit(k)};
           Function* f {k.fn("p", FnSel::ptr(a.t))};
           f->pure = true;
           f->pure_body = arr_null(k, a);
           k.done(f);
           arr_end(k, a);
       });
    rc("fnptr_resrej_return_another_type", "returns a value that is not of the function's own",
       [](Kit& k)
       {
           const ArrKit a {arr_kit(k)};
           FnType* other {FnSel::type(k, "int (int)", k.i32, {k.i32})};
           Function* f {k.fn("p", FnSel::ptr(a.t))};
           f->body = k.blk({k.ret(k.b.fn_null(other, k.at()))});
           k.done(f);
           arr_end(k, a);
           FnSel::body(k, other);
       });
    // `g(T *t, int n) requires reads_range(t, n) && forall(p, t)` with the body `body(i, t)` of `p`
    const auto quantified =
        [](Kit& k, const ArrKit& a, const std::function<const Expr*(const Expr*, const Expr*)>& body)
    {
        const Type pt {k.ptr(FnSel::ptr(a.t))};
        Function* f {k.fn("g", k.vd, {{"t", pt}, {"n", k.i32}})};
        const Expr* i {k.b.bound(0, k.i32.int_type, "i", k.at())};
        const Expr* ft {k.b.forall_arg(0, 0, pt, "t", k.at())};
        const Expr* e {body(i, ft)};
        k.req(f, arr_range(k, f, AtomKind::ReadsRange, 0, k.F(f, 1), 0));
        k.req(f, k.b.forall(0, k.i32.int_type, e, {k.F(f, 0)}, "forall(p, t)", "p", k.at()));
        arr_done(k, f, {});
        arr_end(k, a);
    };
    rc("fnptr_arrrej_quantifier_designator", "in a quantifier that is no element read",
       [=](Kit& k)
       {
           const ArrKit a {arr_kit(k)};
           quantified(k, a,
                      [&](const Expr* i, const Expr* t)
                      {
                          const Expr* e {k.deref(k.b.elem_addr(t, i, k.at()))};
                          return k.ne(e, FnSel::value(k, a.t, a.inc));
                      });
       });
    rc("fnptr_arrrej_quantifier_conditional", "in a quantifier that is no element read",
       [=](Kit& k)
       {
           const ArrKit a {arr_kit(k)};
           quantified(k, a,
                      [&](const Expr* i, const Expr* t)
                      {
                          const Expr* x {k.deref(k.b.elem_addr(t, i, k.at()))};
                          const Expr* y {k.deref(k.b.elem_addr(t, k.num(k.i32, "0"), k.at()))};
                          return k.ne(k.cond(k.eq(i, k.num(k.i32, "0")), x, y), arr_null(k, a));
                      });
       });
    rc("fnptr_arrrej_counted_block_of_pointers", "a counted block of pointers to functions, or of structures",
       [](Kit& k)
       {
           const ArrKit a {arr_kit(k)};
           Function* f {k.fn("g", k.vd, {{"p", k.ptr(k.ptr(FnSel::ptr(a.t)))}})};
           k.req(f, k.b.counted_block_atom(k.F(f, 0), k.num(k.i32, "2"), k.at()));
           arr_done(k, f, {});
           arr_end(k, a);
       });
    rc("fnptr_arrrej_initial_of_another_type", "is no function converted to its own function type",
       [](Kit& k)
       {
           const ArrKit a {arr_kit(k)};
           FnType* other {FnSel::type(k, "int (int)", k.i32, {k.i32})};
           Global* g {k.prog.add_global("g", arr_of(k, a, 2U), k.at())};
           GlobalLeaf l;
           l.init = k.b.fn_null(other, k.at());
           l.value = "0";
           g->elems = {l};
           g->rest = ArrayRest::Zero;
           arr_end(k, a);
           FnSel::body(k, other);
       });
    rc("fnptr_arrrej_member_initial_of_another_type", "is no function converted to its own function type",
       [](Kit& k)
       {
           const ArrKit a {arr_kit(k)};
           FnType* other {FnSel::type(k, "int (int)", k.i32, {k.i32})};
           StructType* box {k.strukt("box", {{"tab", arr_of(k, a, 2U)}})};
           Global* g {k.prog.add_global("g", k.st(box), k.at())};
           GlobalLeaf l;
           l.init = k.b.fn_null(other, k.at());
           l.value = "0";
           GlobalLeaf tab;
           tab.elems = {l};
           g->leaves = {tab};
           arr_end(k, a);
           FnSel::body(k, other);
       });
    rc("fnptr_arrrej_initial_value", "is not its initializer's",
       [](Kit& k)
       {
           const ArrKit a {arr_kit(k)};
           Global* g {k.prog.add_global("g", arr_of(k, a, 2U), k.at())};
           GlobalLeaf l {arr_leaf(k, a, a.inc)};
           l.value = "0";
           g->elems = {l};
           g->rest = ArrayRest::Zero;
           arr_end(k, a);
       });
    // a `const` table is only read: its address is lent to no one (`K *const *` is question 749's own commit)
    const auto table = [](Kit& k, const ArrKit& a)
    {
        Global* g {k.prog.add_global("table", arr_of(k, a, 2U), k.at())};
        g->elems = {arr_leaf(k, a, a.inc), arr_leaf(k, a, nullptr)};
        g->rest = ArrayRest::Zero;
        g->read_only = true;
        return g;
    };
    rc("fnptr_arrrej_table_lent", "the address of a read-only block outside a read",
       [=](Kit& k)
       {
           const ArrKit a {arr_kit(k)};
           Global* g {table(k, a)};
           Function* r {k.fn("r", k.vd, {{"t", k.ptr(FnSel::ptr(a.t))}})};
           k.req(r, arr_range(k, r, AtomKind::ReadsRange, 0, k.num(k.i32, "2"), 0));
           arr_done(k, r, {});
           Function* f {k.fn("f", k.vd)};
           arr_done(k, f, {k.es(k.call(r, {k.b.elem_addr(k.b.global_addr(g, k.at()), k.num(k.i32, "0"), k.at())}))});
           arr_end(k, a);
       });
    rc("fnptr_arrrej_table_pointer_local", "the address of a read-only block outside a read",
       [=](Kit& k)
       {
           const ArrKit a {arr_kit(k)};
           Global* g {table(k, a)};
           Function* f {k.fn("f", k.vd)};
           const Var* p {k.local(f, "p", k.ptr(FnSel::ptr(a.t)))};
           arr_done(k, f, {k.decl(p, k.b.elem_addr(k.b.global_addr(g, k.at()), k.num(k.i32, "0"), k.at()))});
           arr_end(k, a);
       });
    // record 0076 item 8 (C): a `static` structure with a table, handed out, is refused where a declared-only function's output could be an element: no cover lists an element
    rc("fnptr_arrrej_static_table_handed_out", "no cover lists",
       [](Kit& k)
       {
           const ArrKit a {arr_kit(k)};
           StructType* box {k.strukt("box", {{"cb", FnSel::ptr(a.t)}, {"tab", arr_of(k, a, 2U)}})};
           Function* give {sel_hander(k, k.st(box), SelHand::Owns)};
           Global* s {k.prog.add_global("s", k.st(box), k.at(), give)};
           GlobalLeaf cb {arr_leaf(k, a, nullptr)};
           GlobalLeaf tab;
           tab.rest = ArrayRest::Zero;
           tab.loc = k.at();
           s->leaves = {cb, tab};
           sel_hand(k, give, s, SelHand::Owns);
           sel_far(k, s, FnSel::ptr(a.t));
           arr_end(k, a);
       });
}

} // namespace
