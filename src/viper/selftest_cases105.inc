// (included by selftest.cpp) S15 Part L (record 0078 items 2 and 13): `const` locals and parameter copies that are cells are FROZEN: held whole until their initialization ends, at `write / 2` from there to
// their scope exit.  `cof_*` are the programs (a case that verifies beside a twin that fails at its own row), `cof_rej_*` check_program's refusals (`frozen_rules`, `goto_problems`), `cof_raw_*` the
// backstops of lowering behind them.
namespace {

// A frozen local: a cell that `check_program` holds to record 0078 item 2
Var* cof_cell(Kit& k, Function* f, const std::string& name, Type t)
{
    Var* x {k.cell(f, name, t)};
    f->mark_frozen(x);
    return x;
}
// The statement that ends the initialization of `x`
const Stmt* cof_fz(Kit& k, const Stmt* s, const Var* x)
{
    return k.b.with_freezes(s, x);
}
// The parameter `i`'s copy as a frozen cell
void cof_param(Function* f, int i)
{
    f->mark_address_taken(f->param_var(i));
    f->mark_frozen(f->param_var(i));
}
const Expr* cof_elem(Kit& k, const Var* a, int i)
{
    return k.b.elem_addr(k.addr(a), k.num(k.i32, std::to_string(i)), k.at());
}
void cof_count(Kit& k, const std::string& text, size_t n);
void cof_has(Kit& k, const std::string& text)
{
    k.text_checks.push_back(
        [text](const std::string& vpr)
        {
            return vpr.find(text) != std::string::npos ? std::string()
                                                       : "the emitted Viper does not hold `" + text + "`";
        });
}

// `int get(const int *p) requires(reads(*p)) ensures(reads(*p) && r == *p);`, `void keep(const int *p) requires(reads(*p));` (the lent share never comes back) and `void set(int *p)
// requires(owns(*p)) ensures(owns(*p));`, all trusted
const Function* cof_callee(Kit& k, const std::string& name, AtomKind kind, bool returns_it)
{
    Function* d {k.fn(name, name == "get" ? k.i32 : k.vd, {{"p", k.ptr(k.i32)}})};
    const auto atom = [&]
    {
        return k.b.atom(kind, k.b.text(k.F(d, 0), "p"), 0, k.at());
    };
    k.req(d, atom());
    if (name == "get")
    {
        k.ens(d, k.land(atom(), k.eq(k.R(d), k.deref(k.b.text(k.F(d, 0), "p")))));
    }
    else if (returns_it)
    {
        k.ens(d, atom());
    }
    k.trusted(d);
    k.done(d);
    return d;
}
const Function* cof_get(Kit& k)
{
    return cof_callee(k, "get", AtomKind::Reads, true);
}

// ---- a scalar -----------------------------------------------------------------------------------------------------

enum class CofScalar
{
    Good,      // `const int k = 7;`, read by name and through a callee's `reads`: verifies
    Wrong,     // `check(k == 8)` fails (the freeze leaves the value known)
    Vacuity,   // `check false` after the freeze fails
    Store,     // `*(int *)&k = 2;`
    Compound,  // `*(int *)&k += 1;`
    Increment, // `++*(int *)&k;`
    AsValue,   // `int v = (*(int *)&k = 2);`
    Owns,      // `set(&k)` asks `write`
    Kept,      // `keep(&k)`: a share is still out at the closing brace
    Unset      // C: `const int k;` then `check(k == 0)`: `uninitialized`
};
void cof_scalar(Kit& k, CofScalar mode)
{
    const Function* get {cof_get(k)};
    const Function* keep {cof_callee(k, "keep", AtomKind::Reads, false)};
    const Function* set {cof_callee(k, "set", AtomKind::Owns, true)};
    Function* f {k.fn("f", k.vd)};
    Var* c {cof_cell(k, f, "k", k.i32)};
    Var* a {k.local(f, "a", k.i32)};
    std::vector<const Stmt*> s {cof_fz(k, k.decl(c, mode == CofScalar::Unset ? nullptr : k.num(k.i32, "7")), c)};
    if (mode == CofScalar::Unset)
    {
        const Expr* read {k.v(c)};
        k.fail("uninitialized", read->loc);
        s.push_back(k.chk(k.eq_c(read, k.i32, "0")));
    }
    else
    {
        s.push_back(k.decl(a, k.call(get, {k.addr(c)})));
        s.push_back(k.chk(k.eq_c(k.v(a), k.i32, "7")));
    }
    if (mode == CofScalar::Wrong || mode == CofScalar::Vacuity)
    {
        const Stmt* chk {k.chk(mode == CofScalar::Wrong ? k.eq_c(k.v(c), k.i32, "8") : k.no())};
        k.fail("check", chk->loc);
        s.push_back(chk);
    }
    const std::string msg {"but `k` is a `const` object"};
    if (mode == CofScalar::Store)
    {
        const Stmt* w {k.store(k.addr(c), k.num(k.i32, "2"))};
        k.fail("permission", w->loc, 1U, "", msg);
        s.push_back(w);
    }
    if (mode == CofScalar::Compound)
    {
        const Stmt* w {k.cstore(k.addr(c), BinaryOp::Add, k.num(k.i32, "1"))};
        k.fail("permission", w->loc, 1U, "", msg);
        s.push_back(w);
    }
    if (mode == CofScalar::Increment)
    {
        const Stmt* w {k.idstore(k.addr(c), true)};
        k.fail("permission", w->loc, 1U, "", msg);
        s.push_back(w);
    }
    if (mode == CofScalar::AsValue)
    {
        Var* v {k.local(f, "v", k.i32)};
        const Expr* w {k.b.store_expr(k.addr(c), k.num(k.i32, "2"), k.at())};
        k.fail("permission", w->loc, 1U, "", msg);
        s.push_back(k.decl(v, w));
    }
    if (mode == CofScalar::Owns || mode == CofScalar::Kept)
    {
        const Expr* call {k.call(mode == CofScalar::Owns ? set : keep, {k.addr(c)})};
        s.push_back(k.es(call));
        if (mode == CofScalar::Owns)
        {
            k.fail_only("permission", call->loc, 10U, 3U, "but `k` is a `const` object");
        }
    }
    const SrcLoc open {k.at()};
    const SrcLoc close {k.at()};
    if (mode == CofScalar::Kept)
    {
        k.fail("lifetime", close);
    }
    f->body = k.b.block(std::move(s), open, close);
    k.done(f);
    // the freeze, and the exit at the const share
    cof_has(k, "exhale acc(v_k__0.v_int, write / 2) && acc(v_k__0.d_int, write / 2)\n");
    cof_count(k, "fz_arr_", 0U);
    cof_has(k, "assert !(((perm(v_k__0.v_int) != (write / 2)) || (perm(v_k__0.d_int) != (write / 2))) || "
               "(perm(lvloc(block_of(v_k__0)).lv) != write))");
    cof_has(k,
            "exhale (acc(v_k__0.v_int, write / 2) && acc(v_k__0.d_int, write / 2)) && acc(lvloc(block_of(v_k__0)).lv)");
}

// ---- a pointer and a function pointer ---------------------------------------------------------------------------

// `int x = 1; int *const p = &x; *p = 5; check(x == 5);` (the pointee is no `const` object); with `store`, `*(int **)&p = &x` fails
void cof_pointer(Kit& k, bool store)
{
    Function* f {k.fn("f", k.vd)};
    Var* x {k.cell(f, "x", k.i32)};
    Var* p {cof_cell(k, f, "p", k.ptr(k.i32))};
    std::vector<const Stmt*> s {k.decl(x, k.num(k.i32, "1")), cof_fz(k, k.decl(p, k.addr(x)), p),
                                k.store(k.v(p), k.num(k.i32, "5")), k.chk(k.eq_c(k.v(x), k.i32, "5")),
                                k.chk(k.eq(k.deref(k.addr(p)), k.addr(x)))};
    if (store)
    {
        const Stmt* w {k.store(k.addr(p), k.addr(x))};
        k.fail("permission", w->loc, 1U, "", "but `p` is a `const` object");
        s.push_back(w);
    }
    f->body = k.blkc(std::move(s));
    k.done(f);
}

// `int (*const fp)(int) = inc; int r = fp(1); check(1 <= r);`
void cof_fnptr(Kit& k)
{
    const SelCell c {sel_cell(k)};
    sel_reg(k, c.t, c.inc);
    Function* f {k.fn("f", k.vd)};
    Var* fp {cof_cell(k, f, "fp", FnSel::ptr(c.t))};
    Var* r {k.local(f, "r", k.i32)};
    f->body = k.blkc({cof_fz(k, k.decl(fp, FnSel::value(k, c.t, c.inc)), fp), k.decl(r, sel_through(k, c.t, k.v(fp))),
                      k.chk(k.le(k.num(k.i32, "1"), k.v(r)))});
    k.done(f);
    FnSel::body(k, c.t);
}

// ---- an array ---------------------------------------------------------------------------------------------------

enum class CofArray
{
    Good,       // `const int a[3] = {1, 2, 3};`, read by element, through a callee and in a loop: verifies
    Vacuity,    // `check false` after the loop fails
    Store,      // `((int *)a)[1] = 9;`
    StoreLast,  // `((int *)a)[2] = 9;`: the last element, the one a freeze of too few elements would leave whole
    AsValue,    // `int v = (((int *)a)[1] = 9);`
    Kept,       // `keep(&a[0])`: a share is still out at the closing brace
    ZeroFilled, // `const int a[3] = {0};`-like: the fill is the declaration
    Unset       // C: `const int a[3];` then a read: `uninitialized`
};
void cof_array(Kit& k, CofArray mode)
{
    const Function* get {cof_get(k)};
    const Function* keep {cof_callee(k, "keep", AtomKind::Reads, false)};
    Function* f {k.fn("f", k.vd)};
    Var* a {cof_cell(k, f, "a", k.prog.array_of(k.i32, 3U))};
    Var* i {k.local(f, "i", k.i32)};
    Var* e {k.local(f, "e", k.i32)};
    std::vector<const Stmt*> s;
    if (mode == CofArray::ZeroFilled)
    {
        a->zero_filled = true;
        s.push_back(cof_fz(k, k.decl(a, nullptr), a));
    }
    else if (mode == CofArray::Unset)
    {
        s.push_back(cof_fz(k, k.decl(a, nullptr), a));
    }
    else
    {
        s.push_back(k.decl(a, nullptr));
        s.push_back(k.store(cof_elem(k, a, 0), k.num(k.i32, "1")));
        s.push_back(k.store(cof_elem(k, a, 1), k.num(k.i32, "2")));
        s.push_back(cof_fz(k, k.store(cof_elem(k, a, 2), k.num(k.i32, "3")), a));
    }
    if (mode == CofArray::ZeroFilled)
    {
        s.push_back(k.chk(k.eq_c(k.deref(cof_elem(k, a, 2)), k.i32, "0")));
    }
    else if (mode == CofArray::Unset)
    {
        const Expr* read {k.deref(cof_elem(k, a, 0))};
        k.fail("uninitialized", read->loc);
        s.push_back(k.chk(k.eq_c(read, k.i32, "0")));
    }
    else
    {
        Var* g {k.local(f, "g", k.i32)};
        s.push_back(k.decl(g, k.call(get, {cof_elem(k, a, 1)})));
        s.push_back(k.chk(k.eq_c(k.v(g), k.i32, "2")));
        s.push_back(k.decl(i, k.num(k.i32, "0")));
        s.push_back(
            k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.range(k.v(i), k.i32, "0", "3"))},
                  {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                  k.blkc({k.decl(e, k.deref(k.b.elem_addr(k.addr(a), k.v(i), k.at()))),
                          k.chk(k.le(k.num(k.i32, "1"), k.v(e))), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))})));
        s.push_back(k.chk(k.eq_c(k.deref(cof_elem(k, a, 0)), k.i32, "1")));
    }
    const std::string msg {"but `a` is a `const` object"};
    if (mode == CofArray::Vacuity)
    {
        const Stmt* chk {k.chk(k.no())};
        k.fail("check", chk->loc);
        s.push_back(chk);
    }
    if (mode == CofArray::Store)
    {
        const Stmt* w {k.store(cof_elem(k, a, 1), k.num(k.i32, "9"))};
        k.fail("permission", w->loc, 1U, "", msg);
        s.push_back(w);
    }
    if (mode == CofArray::StoreLast)
    {
        const Stmt* w {k.store(cof_elem(k, a, 2), k.num(k.i32, "9"))};
        k.fail("permission", w->loc, 1U, "", msg);
        s.push_back(w);
    }
    if (mode == CofArray::AsValue)
    {
        Var* v {k.local(f, "v", k.i32)};
        const Expr* w {k.b.store_expr(cof_elem(k, a, 1), k.num(k.i32, "9"), k.at())};
        k.fail("permission", w->loc, 1U, "", msg);
        s.push_back(k.decl(v, w));
    }
    if (mode == CofArray::Kept)
    {
        s.push_back(k.es(k.call(keep, {cof_elem(k, a, 0)})));
    }
    const SrcLoc open {k.at()};
    const SrcLoc close {k.at()};
    if (mode == CofArray::Kept)
    {
        // the values' marked row, the flags', the liveness row; the first ends the path
        k.fail_only("lifetime", close, 3U, 0U);
    }
    f->body = k.b.block(std::move(s), open, close);
    k.done(f);
    cof_has(k, "==> acc(loc(block_of(v_a__0), k).v_int, write / 2)\n");
    cof_has(k, "assert perm(loc(block_of(v_a__0), 0).v_int) == (write / 2)\n");
    cof_has(k, "  fz_arr_int(v_a__0, 3)\n");
    // the one exit's two `exhale`s (values, flags): the freeze has none
    cof_count(k, "exhale forall", 2U);
    const std::string q {"forall k: Int :: { loc(block_of(r), k) } ((0 <= k) && (k < n)) ==> "};
    const std::string c {"loc(block_of(r), k)"};
    const auto part = [&](const std::string& field, const std::string& share)
    {
        return q + "acc(" + c + field + share + ")";
    };
    const auto same = [&](const std::string& field)
    {
        return q + "(" + c + field + " == old(" + c + field + "))";
    };
    const std::vector<std::string> rows {"requires " + part(".v_int", ""),
                                         "requires " + part(".d_int", ""),
                                         "ensures " + part(".v_int", ", write / 2"),
                                         "ensures " + part(".d_int", ", write / 2"),
                                         "ensures " + same(".v_int"),
                                         "ensures " + same(".d_int")};
    // a blank line above the head: no `cerastes:trusted-contract` line (the method has its body, so Silicon proves it)
    std::string method {"\n\nmethod fz_arr_int(r: Ref, n: Int)"};
    for (const std::string& row : rows)
    {
        method += "\n  " + row;
    }
    cof_has(k, method + "\n  decreases\n{\n}\n");
    cof_count(k, "method fz_arr_", 1U);
}

// A loop BEFORE the declaration holds the array's place whole (the block allocates it at its entry); a loop after it at the share
void cof_loop_before(Kit& k)
{
    Function* f {k.fn("f", k.vd)};
    Var* a {cof_cell(k, f, "a", k.prog.array_of(k.i32, 2U))};
    Var* c {cof_cell(k, f, "c", k.i32)};
    Var* i {k.local(f, "i", k.i32)};
    Var* j {k.local(f, "j", k.i32)};
    Var* x {k.cell(f, "x", k.i32)};
    Var* e {k.local(f, "e", k.i32)};
    // each loop reads a cell, so that it carries the places of the block's cells (a store of an `int` in it would reach the array's cells by their field, and their values would be lost, as for any array)
    const auto spin = [&](const Var* v)
    {
        return k.whl(k.lt(k.v(v), k.num(k.i32, "2")), {k.cl(k.range(k.v(v), k.i32, "0", "2"))},
                     {k.cl(k.sub(k.num(k.i32, "2"), k.v(v)))},
                     k.blk({k.asg(e, k.deref(k.addr(x))), k.asg(v, k.add(k.v(v), k.num(k.i32, "1")))}));
    };
    f->body = k.blkc({k.decl(x, k.num(k.i32, "0")), k.decl(e, k.num(k.i32, "0")), k.decl(i, k.num(k.i32, "0")), spin(i),
                      k.decl(a, nullptr), k.store(cof_elem(k, a, 0), k.num(k.i32, "1")),
                      cof_fz(k, k.store(cof_elem(k, a, 1), k.num(k.i32, "2")), a),
                      cof_fz(k, k.decl(c, k.num(k.i32, "5")), c), k.decl(j, k.num(k.i32, "0")), spin(j),
                      k.chk(k.eq_c(k.deref(cof_elem(k, a, 1)), k.i32, "2")), k.chk(k.eq_c(k.v(c), k.i32, "5"))});
    k.done(f);
    cof_has(k, "invariant forall k: Int :: { loc(block_of(v_a__0), k) } ((0 <= k) && (k < 2)) ==> "
               "acc(loc(block_of(v_a__0), k).v_int)\n");
    cof_has(k, "invariant forall k: Int :: { loc(block_of(v_a__0), k) } ((0 <= k) && (k < 2)) ==> "
               "acc(loc(block_of(v_a__0), k).v_int, write / 2)");
}

// ---- a structure ------------------------------------------------------------------------------------------------

enum class CofStruct
{
    Good,       // `const struct S s = {1, {2}, {3, 4}};`
    Vacuity,    // `check false` after the freeze fails
    StoreLeaf,  // `((struct S *)&s)->x = 5;`
    StoreArray, // `((int *)s.v)[1] = 5;`
    Fill,       // the array member copied over: an array copy into `s.v`
    Kept        // `keep(&s.t.q)`: a share is still out at the closing brace
};
void cof_struct(Kit& k, CofStruct mode)
{
    StructType* T {k.strukt("T", {{"q", k.i32}})};
    StructType* S {k.strukt("S", {{"x", k.i32}, {"t", k.st(T)}, {"v", k.prog.array_of(k.i32, 2U)}})};
    const Function* get {cof_get(k)};
    const Function* keep {cof_callee(k, "keep", AtomKind::Reads, false)};
    Function* f {k.fn("f", k.vd)};
    Var* s {cof_cell(k, f, "s", k.st(S))};
    Var* g {k.local(f, "g", k.i32)};
    const auto elem = [&](const Var* v, int i)
    {
        return k.b.elem_addr(k.mem(k.addr(v), 2), k.num(k.i32, std::to_string(i)), k.at());
    };
    std::vector<const Stmt*> b {k.decl(s, nullptr),
                                k.lstore(k.addr(s), 0, k.num(k.i32, "1")),
                                k.store(k.mem(k.mem(k.addr(s), 1), 0), k.num(k.i32, "2")),
                                k.store(elem(s, 0), k.num(k.i32, "3")),
                                cof_fz(k, k.store(elem(s, 1), k.num(k.i32, "4")), s),
                                k.decl(g, k.call(get, {k.mem(k.mem(k.addr(s), 1), 0)})),
                                k.chk(k.eq_c(k.v(g), k.i32, "2")),
                                k.chk(k.eq_c(k.leaf(k.addr(s), 0), k.i32, "1")),
                                k.chk(k.eq_c(k.deref(elem(s, 1)), k.i32, "4"))};
    const std::string msg {"but `s` is a `const` object"};
    if (mode == CofStruct::Vacuity)
    {
        const Stmt* chk {k.chk(k.no())};
        k.fail("check", chk->loc);
        b.push_back(chk);
    }
    if (mode == CofStruct::StoreLeaf)
    {
        const Stmt* w {k.lstore(k.addr(s), 0, k.num(k.i32, "5"))};
        k.fail("permission", w->loc, 1U, "", msg);
        b.push_back(w);
    }
    if (mode == CofStruct::StoreArray)
    {
        const Stmt* w {k.store(elem(s, 1), k.num(k.i32, "5"))};
        k.fail("permission", w->loc, 1U, "", msg);
        b.push_back(w);
    }
    if (mode == CofStruct::Fill)
    {
        Var* d {k.scell(f, "d", S)};
        b.push_back(k.decl(d, nullptr));
        b.push_back(k.store(elem(d, 0), k.num(k.i32, "0")));
        b.push_back(k.store(elem(d, 1), k.num(k.i32, "0")));
        const Stmt* w {k.b.array_copy(k.mem(k.addr(s), 2), k.mem(k.addr(d), 2), k.at())};
        // the destination's two rows (values, flags); the first fails
        k.fail_only("permission", w->loc, 2U, 0U, msg);
        b.push_back(w);
    }
    if (mode == CofStruct::Kept)
    {
        b.push_back(k.es(k.call(keep, {k.mem(k.mem(k.addr(s), 1), 0)})));
    }
    const SrcLoc open {k.at()};
    const SrcLoc close {k.at()};
    if (mode == CofStruct::Kept)
    {
        // `s.x`, `s.t.q`, the array's two marked rows, the liveness row: the lent cell is `s.t.q`
        k.fail_only("lifetime", close, 5U, 1U);
    }
    f->body = k.b.block(std::move(b), open, close);
    k.done(f);
    cof_has(k, "  fz_arr_int(fz__0, 2)\n");
    cof_count(k, "method fz_arr_", 1U);
}

// A structure without an array, by leaf stores and copied over: `struct P { int a; int b; }; const struct P c = {1, 2}; ... *(struct P *)&c = d;`
enum class CofPlain
{
    Good,
    Copy // the whole object stored
};
void cof_plain(Kit& k, CofPlain mode)
{
    StructType* P {k.strukt("P", {{"a", k.i32}, {"b", k.i32}})};
    Function* f {k.fn("f", k.vd)};
    Var* c {cof_cell(k, f, "c", k.st(P))};
    Var* d {k.scell(f, "d", P)};
    // a structure's value is the aggregate of its leaf reads (the encoder's shape)
    const auto value = [&](const Var* v)
    {
        return k.b.aggregate(k.st(P), {k.leaf(k.addr(v), 0), k.leaf(k.addr(v), 1)}, k.at());
    };
    std::vector<const Stmt*> b {k.decl(c, nullptr),
                                k.lstore(k.addr(c), 0, k.num(k.i32, "1")),
                                cof_fz(k, k.lstore(k.addr(c), 1, k.num(k.i32, "2")), c),
                                k.decl(d, nullptr),
                                k.store(k.addr(d), value(c)),
                                k.chk(k.eq_c(k.leaf(k.addr(d), 1), k.i32, "2"))};
    const std::string msg {"but `c` is a `const` object"};
    if (mode == CofPlain::Copy)
    {
        const Stmt* w {k.store(k.addr(c), value(d))};
        k.fail_only("permission", w->loc, 2U, 0U, msg);
        b.push_back(w);
    }
    f->body = k.blkc(std::move(b));
    k.done(f);
}

// ---- a parameter's copy -----------------------------------------------------------------------------------------

// `int f(const int n) { int a = get(&n); check(a == n); return a; }`, `ensures(r == n)`; with `store`, `*(int *)&n = 1;`
void cof_param_scalar(Kit& k, bool store)
{
    const Function* get {cof_get(k)};
    Function* f {k.fn("f", k.i32, {{"n", k.i32}})};
    cof_param(f, 0);
    k.ens(f, k.eq(k.R(f), k.F(f, 0)));
    Var* a {k.local(f, "a", k.i32)};
    std::vector<const Stmt*> b {k.decl(a, k.call(get, {k.addr(f->param_var(0))})), k.chk(k.eq(k.v(a), k.pv(f, 0)))};
    if (store)
    {
        const Stmt* w {k.store(k.addr(f->param_var(0)), k.num(k.i32, "1"))};
        k.fail("permission", w->loc, 1U, "", "but `n` is a `const` object");
        b.push_back(w);
    }
    b.push_back(k.ret(k.v(a)));
    f->body = k.blk(std::move(b));
    k.done(f);
}

// `int f(const struct P p) { return p.a; }` with `&p` taken; with `store`, a member stored
void cof_param_struct(Kit& k, bool store)
{
    StructType* P {k.strukt("P", {{"a", k.i32}, {"v", k.prog.array_of(k.i32, 2U)}})};
    Function* f {k.fn("f", k.vd, {{"p", k.st(P)}})};
    cof_param(f, 0);
    const Var* p {f->param_var(0)};
    std::vector<const Stmt*> b;
    if (store)
    {
        const Stmt* w {k.lstore(k.addr(p), 0, k.num(k.i32, "1"))};
        k.fail("permission", w->loc, 1U, "", "but `p` is a `const` object");
        b.push_back(w);
    }
    f->body = k.blk(std::move(b));
    k.done(f);
}

// ---- jumps: every way out, before the freeze (whole) and after it (the share) --------------------------------------

// `int f(int n) requires(0 <= n && n <= 3) { for (i = 0; i < n; i++) { if (i == 5) return 0; const int k = 7; int a = get(&k); if (a != 7) return 1; if (i == 1) continue; if (i == 2) break; } return 2; }`
void cof_loop_jumps(Kit& k)
{
    const Function* get {cof_get(k)};
    Function* f {k.fn("f", k.i32, {{"n", k.i32}})};
    k.req(f, k.range(k.F(f, 0), k.i32, "0", "3"));
    Var* i {k.local(f, "i", k.i32)};
    Var* c {cof_cell(k, f, "k", k.i32)};
    Var* a {k.local(f, "a", k.i32)};
    const int l {k.jid()};
    const Stmt* body {k.blkc({k.iff(k.eq_c(k.v(i), k.i32, "5"), k.blk({k.ret(k.num(k.i32, "0"))})),
                              cof_fz(k, k.decl(c, k.num(k.i32, "7")), c), k.decl(a, k.call(get, {k.addr(c)})),
                              k.iff(k.ne(k.v(a), k.num(k.i32, "7")), k.blk({k.ret(k.num(k.i32, "1"))})),
                              k.iff(k.eq_c(k.v(i), k.i32, "1"), k.blk({k.cnt(l)})),
                              k.iff(k.eq_c(k.v(i), k.i32, "2"), k.blk({k.brk(l)}))})};
    f->body = k.blk({k.decl(i, k.num(k.i32, "0")),
                     k.loop(k.lt(k.v(i), k.pv(f, 0)),
                            {k.cl(k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3"))))},
                            {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, body, k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))),
                            LoopForm::While, l),
                     k.ret(k.num(k.i32, "2"))});
    k.done(f);
}

// `void f(int n) { { if (n == 0) goto out; if (n == 9) return; const int k = 1; if (n == 1) goto out; if (n == 2) return; check(k == 1); } out: ; }`
void cof_goto(Kit& k)
{
    Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
    Var* c {cof_cell(k, f, "k", k.i32)};
    const int out {k.jid()};
    const auto when = [&](const char* v, const Stmt* s)
    {
        return k.iff(k.eq_c(k.pv(f, 0), k.i32, v), k.blk({s}));
    };
    f->body =
        k.blk({k.blkc({when("0", k.go(out)), when("9", k.ret(nullptr)), cof_fz(k, k.decl(c, k.num(k.i32, "1")), c),
                       when("1", k.go(out)), when("2", k.ret(nullptr)), k.chk(k.eq_c(k.v(c), k.i32, "1"))}),
               k.lab(out, "out")});
    k.done(f);
    cof_has(k, "assert !(((perm(v_k__1.v_int) != write) || (perm(v_k__1.d_int) != write)) || ");
    cof_has(k, "assert !(((perm(v_k__1.v_int) != (write / 2)) || (perm(v_k__1.d_int) != (write / 2))) || ");
}

// A `const` local of a block that a loop re-enters is a fresh object each time; a second one in the sibling branch
void cof_branches(Kit& k, bool vacuity)
{
    const Function* get {cof_get(k)};
    Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
    Var* c {cof_cell(k, f, "k", k.i32)};
    Var* d {cof_cell(k, f, "d", k.i32)};
    Var* a {k.local(f, "a", k.i32)};
    Var* b {k.local(f, "b", k.i32)};
    const Stmt* then_ {k.blkc({cof_fz(k, k.decl(c, k.num(k.i32, "1")), c), k.decl(a, k.call(get, {k.addr(c)}))})};
    const Stmt* else_ {k.blkc({cof_fz(k, k.decl(d, k.num(k.i32, "2")), d), k.decl(b, k.call(get, {k.addr(d)}))})};
    std::vector<const Stmt*> s {k.iff(k.eq_c(k.pv(f, 0), k.i32, "0"), then_, else_)};
    if (vacuity)
    {
        const Stmt* chk {k.chk(k.no())};
        k.fail("check", chk->loc);
        s.push_back(chk);
    }
    f->body = k.blk(std::move(s));
    k.done(f);
}

// How often `text` stands in the emitted Viper
void cof_count(Kit& k, const std::string& text, size_t n)
{
    k.text_checks.push_back(
        [text, n](const std::string& vpr)
        {
            size_t found {0U};
            for (size_t p {vpr.find(text)}; p != std::string::npos; p = vpr.find(text, p + text.size()))
            {
                ++found;
            }
            return found == n ? std::string()
                              : "the emitted Viper holds `" + text + "` " + std::to_string(found) + " times, not " +
                                    std::to_string(n);
        });
}

// ---- a `switch` body (item 2) -----------------------------------------------------------------------------------

// `void f(int n, int m) requires(0 <= n && n <= 3 && 0 <= m && m <= 6) { for (i = 0; i < 2; i++) { switch (n) { case 0: break; case 1: [default:] if (m == 1) continue; if (m == 2) return; if (m == 6) break;
// const int k = 5; (or `const int a[2] = {5, 6};`) if (m == 3) continue; if (m == 4) return; if (m == 5) break; get(&k); } } }`: every way out of the body, before the freeze and behind it.
// Without a `default` the dispatch of an unmatched `n` passes the freeze by
void cof_switch(Kit& k, bool array, bool with_default, bool vacuity)
{
    const Function* get {cof_get(k)};
    Function* f {k.fn("f", k.vd, {{"n", k.i32}, {"m", k.i32}})};
    k.req(f, k.land(k.range(k.F(f, 0), k.i32, "0", "3"), k.range(k.F(f, 1), k.i32, "0", "6")));
    Var* i {k.local(f, "i", k.i32)};
    Var* c {cof_cell(k, f, "k", array ? k.prog.array_of(k.i32, 2U) : k.i32)};
    Var* g {k.local(f, "g", k.i32)};
    const int l {k.jid()};
    const int w {k.jid()};
    const auto when = [&](const char* v, const Stmt* s)
    {
        return k.iff(k.eq_c(k.pv(f, 1), k.i32, v), k.blk({s}));
    };
    std::vector<const Stmt*> body {k.cs(k.num(k.i32, "0")), k.brk(w), k.cs(k.num(k.i32, "1"))};
    if (with_default)
    {
        body.push_back(k.dflt());
    }
    body.push_back(when("1", k.cnt(l)));
    body.push_back(when("2", k.ret(nullptr)));
    body.push_back(when("6", k.brk(w)));
    if (array)
    {
        body.push_back(k.decl(c, nullptr));
        body.push_back(k.store(cof_elem(k, c, 0), k.num(k.i32, "5")));
        body.push_back(cof_fz(k, k.store(cof_elem(k, c, 1), k.num(k.i32, "6")), c));
    }
    else
    {
        body.push_back(cof_fz(k, k.decl(c, k.num(k.i32, "5")), c));
    }
    body.push_back(when("3", k.cnt(l)));
    body.push_back(when("4", k.ret(nullptr)));
    body.push_back(when("5", k.brk(w)));
    body.push_back(k.decl(g, k.call(get, {array ? cof_elem(k, c, 0) : k.addr(c)})));
    body.push_back(k.chk(k.eq_c(k.v(g), k.i32, "5")));
    std::vector<const Stmt*> round {k.sw(k.pv(f, 0), k.blkc(std::move(body)), w)};
    if (vacuity)
    {
        const Stmt* chk {k.chk(k.no())};
        k.fail("check", chk->loc);
        round.push_back(chk);
    }
    f->body = k.blk({k.decl(i, k.num(k.i32, "0")),
                     k.loop(k.lt(k.v(i), k.num(k.i32, "2")),
                            {k.cl(k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "2"))))},
                            {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))}, k.blk(std::move(round)),
                            k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))), LoopForm::While, l)});
    k.done(f);
    // the freeze: at the declaration, before the two `break`s that have not passed it, and before the dispatch's jump without a `default`
    const std::string freeze {array ? "fz_arr_int(v_k__3, 2)\n"
                                    : "exhale acc(v_k__3.v_int, write / 2) && acc(v_k__3.d_int, write / 2)\n"};
    const size_t edges {with_default ? 3U : 4U};
    cof_count(k, freeze, edges);
    cof_count(k, "method fz_arr_", array ? 1U : 0U);
}

// A switch in a switch, each body with a frozen local: `switch (n) { case 0: break; case 1: ; const int k = 1; switch (m) { case 0: break; default: if (n == 1) break; ; const int d = 2; get(&d); } get(&k); }`
void cof_switch_nested(Kit& k)
{
    const Function* get {cof_get(k)};
    Function* f {k.fn("f", k.vd, {{"n", k.i32}, {"m", k.i32}})};
    Var* c {cof_cell(k, f, "k", k.i32)};
    Var* d {cof_cell(k, f, "d", k.i32)};
    Var* a {k.local(f, "a", k.i32)};
    Var* b {k.local(f, "b", k.i32)};
    const int outer {k.jid()};
    const int inner {k.jid()};
    const Stmt* in_body {k.blkc({k.cs(k.num(k.i32, "0")), k.brk(inner), k.dflt(),
                                 k.iff(k.eq_c(k.pv(f, 1), k.i32, "1"), k.blk({k.brk(inner)})),
                                 cof_fz(k, k.decl(d, k.num(k.i32, "2")), d), k.decl(b, k.call(get, {k.addr(d)}))})};
    const Stmt* out_body {k.blkc({k.cs(k.num(k.i32, "0")), k.brk(outer), k.cs(k.num(k.i32, "1")),
                                  cof_fz(k, k.decl(c, k.num(k.i32, "1")), c), k.sw(k.pv(f, 1), in_body, inner),
                                  k.decl(a, k.call(get, {k.addr(c)}))})};
    f->body = k.blk({k.sw(k.pv(f, 0), out_body, outer)});
    k.done(f);
    cof_count(k, "exhale acc(v_k__2.v_int, write / 2) && acc(v_k__2.d_int, write / 2)\n", 3U);
    cof_count(k, "exhale acc(v_d__3.v_int, write / 2) && acc(v_d__3.d_int, write / 2)\n", 3U);
}

// ---- lends ------------------------------------------------------------------------------------------------------

// `const int k = 3; int a = two(&k, &k);` with `int two(const int *p, const int *q) requires(reads(*p) && reads(*q))`
void cof_lent_twice(Kit& k)
{
    Function* two {k.fn("two", k.i32, {{"p", k.ptr(k.i32)}, {"q", k.ptr(k.i32)}})};
    const auto atom = [&](int i)
    {
        return k.b.atom(AtomKind::Reads, k.b.text(k.F(two, i), i == 0 ? "p" : "q"), i, k.at());
    };
    const auto star = [&](int i)
    {
        return k.deref(k.b.text(k.F(two, i), i == 0 ? "p" : "q"));
    };
    k.req(two, k.land(atom(0), atom(1)));
    k.ens(two, k.land(k.land(atom(0), atom(1)), k.eq(star(0), star(1))));
    k.trusted(two);
    k.done(two);
    Function* f {k.fn("f", k.vd)};
    Var* c {cof_cell(k, f, "k", k.i32)};
    Var* a {k.local(f, "a", k.i32)};
    f->body = k.blkc({cof_fz(k, k.decl(c, k.num(k.i32, "3")), c), k.decl(a, k.call(two, {k.addr(c), k.addr(c)})),
                      k.chk(k.eq_c(k.v(c), k.i32, "3"))});
    k.done(f);
}

// `void r(const int *p, int d) requires(reads(*p) && 0 <= d && d <= 3) ensures(reads(*p)) decreases(d) { const int k = *p; int a = get(p); if (d > 0) r(&k, d - 1); check(k == a); }`: each frame has its
// own frozen local and passes its address down; `void g() { const int k = 7; r(&k, 2); check(k == 7); }`
void cof_recursion(Kit& k)
{
    const Function* get {cof_get(k)};
    Function* r {k.fn("r", k.vd, {{"p", k.ptr(k.i32)}, {"d", k.i32}})};
    const auto atom = [&]
    {
        return k.b.atom(AtomKind::Reads, k.b.text(k.F(r, 0), "p"), 0, k.at());
    };
    k.req(r, k.land(atom(), k.range(k.F(r, 1), k.i32, "0", "3")));
    k.ens(r, atom());
    k.dec(r, k.F(r, 1));
    Var* c {cof_cell(k, r, "k", k.i32)};
    Var* a {k.local(r, "a", k.i32)};
    r->body = k.blkc({cof_fz(k, k.decl(c, k.deref(k.pv(r, 0))), c), k.decl(a, k.call(get, {k.pv(r, 0)})),
                      k.iff(k.gt(k.pv(r, 1), k.num(k.i32, "0")),
                            k.blk({k.es(k.call(r, {k.addr(c), k.sub(k.pv(r, 1), k.num(k.i32, "1"))}))})),
                      k.chk(k.eq(k.v(c), k.v(a)))});
    k.done(r);
    Function* g {k.fn("g", k.vd)};
    Var* e {cof_cell(k, g, "k", k.i32)};
    g->body = k.blkc({cof_fz(k, k.decl(e, k.num(k.i32, "7")), e), k.es(k.call(r, {k.addr(e), k.num(k.i32, "2")})),
                      k.chk(k.eq_c(k.v(e), k.i32, "7"))});
    k.done(g);
}

// `const int a[2] = {1, 2}; const int b[3] = {3, 4, 5}; const unsigned char c[2] = {6, 7};` read behind their freezes: one method for each element type, one call for each array
void cof_array_types(Kit& k)
{
    Function* f {k.fn("f", k.vd)};
    std::vector<const Stmt*> s;
    int next {1};
    const auto array = [&](const std::string& name, Type element, int n)
    {
        Var* a {cof_cell(k, f, name, k.prog.array_of(element, static_cast<unsigned long long>(n)))};
        s.push_back(k.decl(a, nullptr));
        for (int i {0}; i < n; ++i)
        {
            const Stmt* w {k.store(cof_elem(k, a, i), k.num(element, std::to_string(next++)))};
            s.push_back(i + 1 == n ? cof_fz(k, w, a) : w);
        }
        return a;
    };
    Var* a {array("a", k.i32, 2)};
    Var* b {array("b", k.i32, 3)};
    Var* c {array("c", k.u8, 2)};
    s.push_back(k.chk(k.eq_c(k.deref(cof_elem(k, a, 1)), k.i32, "2")));
    s.push_back(k.chk(k.eq_c(k.deref(cof_elem(k, b, 2)), k.i32, "5")));
    s.push_back(k.chk(k.eq_c(k.deref(cof_elem(k, c, 0)), k.u8, "6")));
    f->body = k.blkc(std::move(s));
    k.done(f);
    cof_count(k, "method fz_arr_", 2U);
    cof_count(k, "fz_arr_int(", 3U);
}

// `void r(int d) requires(0 <= d && d <= 3) decreases(d) { const int a[2] = {d, 2}; if (d > 0) r(d - 1); check(a[0] == d); }`: the method that freezes is called from a function with a measure
void cof_array_measured(Kit& k)
{
    Function* r {k.fn("r", k.vd, {{"d", k.i32}})};
    k.req(r, k.range(k.F(r, 0), k.i32, "0", "3"));
    k.dec(r, k.F(r, 0));
    Var* a {cof_cell(k, r, "a", k.prog.array_of(k.i32, 2U))};
    r->body = k.blkc(
        {k.decl(a, nullptr), k.store(cof_elem(k, a, 0), k.pv(r, 0)),
         cof_fz(k, k.store(cof_elem(k, a, 1), k.num(k.i32, "2")), a),
         k.iff(k.gt(k.pv(r, 0), k.num(k.i32, "0")), k.blk({k.es(k.call(r, {k.sub(k.pv(r, 0), k.num(k.i32, "1"))}))})),
         k.chk(k.eq(k.deref(cof_elem(k, a, 0)), k.pv(r, 0)))});
    k.done(r);
    cof_has(k, "  fz_arr_int(v_a__");
}

// ---- a `const` `owning` pointer (item 2: "a pointer whose address is taken"; the freeze gives up half of the pointer's own cell, never anything of the block it owns) -----

// `[[cerastes::owning]] int *const p = malloc(sizeof *p); int *const *pp = &p; if (p != NULL) *p = 1;` (the last so that the block has a value where it is lent or returned)
struct CofOwner
{
    Function* f {nullptr};
    Var* p {nullptr};
    Var* pp {nullptr};
    std::vector<const Stmt*> decls;
};
CofOwner cof_owner(Kit& k, Function* f)
{
    CofOwner o;
    o.f = f;
    Function* m {heap_alloc_view(k, "malloc", k.i32, false)};
    o.p = cof_cell(k, f, "p", k.ptr(k.i32));
    o.p->owning = true;
    o.pp = k.local(f, "pp", k.ptr(k.ptr(k.i32)));
    o.decls = {cof_fz(k, k.decl(o.p, k.call(m, {})), o.p), k.decl(o.pp, k.addr(o.p)),
               k.iff(k.ne(k.pn(o.p), k.nul(k.ptr(k.i32))), k.blk({k.store(k.pn(o.p), k.num(k.i32, "1"))}))};
    return o;
}

enum class CofOwned
{
    Freed,       // `check(*pp == p); free(p);` verifies
    Vacuity,     // `check false` behind the free fails
    Leak,        // not freed: `p` still holds its block at the closing brace
    Twice,       // freed twice
    StoreName,   // `*(int **)&p = NULL;`
    StoreThrough // `*(int **)pp = NULL;` while `p` holds its block: the write's row is the first
};
void cof_owned(Kit& k, CofOwned mode)
{
    Function* fr {heap_free_view(k, k.i32)};
    Function* f {k.fn("f", k.vd)};
    CofOwner o {cof_owner(k, f)};
    std::vector<const Stmt*> s {o.decls};
    s.push_back(k.chk(k.eq(k.deref(k.pn(o.pp)), k.pn(o.p))));
    if (mode == CofOwned::StoreName || mode == CofOwned::StoreThrough)
    {
        const Stmt* w {k.store(mode == CofOwned::StoreName ? k.addr(o.p) : k.pn(o.pp), k.nul(k.ptr(k.i32)))};
        // (by name the message says which object is `const`; through a pointer the root is not known)
        k.fail("permission", w->loc, 1U, "",
               mode == CofOwned::StoreName ? "but `p` is a `const` object" : "without owning it");
        s.push_back(w);
    }
    if (mode != CofOwned::Leak)
    {
        s.push_back(k.es(k.call(fr, {k.pn(o.p)})));
    }
    if (mode == CofOwned::Twice)
    {
        const Expr* again {k.call(fr, {k.pn(o.p)})};
        // (the token is row 0 of the four rows of a free of an int)
        k.fail_only("invalid-free", again->loc, 4U, 0U);
        s.push_back(k.es(again));
    }
    if (mode == CofOwned::Vacuity)
    {
        const Stmt* chk {k.chk(k.no())};
        k.fail("check", chk->loc);
        s.push_back(chk);
    }
    const Stmt* body {k.blkc(s)};
    if (mode == CofOwned::Leak)
    {
        k.fail("leak", body->end_loc);
    }
    f->body = body;
    k.done(f);
}

// `int *mk() ensures(r == NULL || owns_block(r)) { owning int *const p = malloc(); int *const *pp = &p; return p; }`; with `other`, `return NULL;` drops the block
void cof_owned_returned(Kit& k, bool other)
{
    Function* f {k.fn("mk", k.ptr(k.i32))};
    k.ens(f, k.lor(k.eq(k.b.text(k.R(f), "r"), k.nul(k.ptr(k.i32))),
                   k.b.atom(AtomKind::OwnsBlock, k.b.text(k.R(f), "r"), -1, k.at())));
    CofOwner o {cof_owner(k, f)};
    const Stmt* r {k.ret(other ? k.nul(k.ptr(k.i32)) : k.pn(o.p))};
    std::vector<const Stmt*> s {o.decls};
    s.push_back(r);
    f->body = k.blkc(s);
    k.done(f);
    if (other)
    {
        k.fail("leak", r->loc);
    }
}

// `void take(int *p [[cerastes::owning]])` (its contract, `p == NULL || owns(*p)` in both lists) or a callee that keeps the block, `requires(p == NULL || owns_block(p))`
const Function* cof_taker(Kit& k, bool keeps)
{
    Function* d {k.fn(keeps ? "keep_block" : "take", k.vd, {{"q", k.ptr(k.i32)}})};
    const auto clause = [&]
    {
        return k.lor(
            k.eq(k.b.text(k.F(d, 0), "q"), k.nul(k.ptr(k.i32))),
            k.b.atom(keeps ? AtomKind::OwnsBlock : AtomKind::Owns, k.b.text(k.F(d, 0), "q"), keeps ? -1 : 0, k.at()));
    };
    k.req(d, clause());
    if (!keeps)
    {
        k.ens(d, clause());
    }
    k.trusted(d);
    k.done(d);
    return d;
}
enum class CofHanded
{
    Borrowed,     // `take(p); free(p);`
    BorrowedLeak, // `take(p);` alone: `p` still holds its block
    Given,        // `keep_block(p);` alone
    GivenFreed    // `keep_block(p); free(p);`
};
void cof_owned_handed(Kit& k, CofHanded mode)
{
    const bool keeps {mode == CofHanded::Given || mode == CofHanded::GivenFreed};
    const Function* take {cof_taker(k, keeps)};
    Function* fr {heap_free_view(k, k.i32)};
    Function* f {k.fn("f", k.vd)};
    CofOwner o {cof_owner(k, f)};
    std::vector<const Stmt*> s {o.decls};
    s.push_back(k.es(k.call(take, {k.pn(o.p)})));
    if (mode == CofHanded::Borrowed || mode == CofHanded::GivenFreed)
    {
        const Expr* call {k.call(fr, {k.pn(o.p)})};
        if (mode == CofHanded::GivenFreed)
        {
            k.fail_only("invalid-free", call->loc, 4U, 0U);
        }
        s.push_back(k.es(call));
    }
    const Stmt* body {k.blkc(s)};
    if (mode == CofHanded::BorrowedLeak)
    {
        k.fail("leak", body->end_loc);
    }
    f->body = body;
    k.done(f);
}

// `void f(int n) { owning int *const p = malloc(); int *const *pp = &p; if (n > 0) { free(p); return; } [free(p);] }`
void cof_owned_branch(Kit& k, bool other_freed)
{
    Function* fr {heap_free_view(k, k.i32)};
    Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
    CofOwner o {cof_owner(k, f)};
    std::vector<const Stmt*> s {o.decls};
    s.push_back(k.iff(k.gt(k.pv(f, 0), k.num(k.i32, "0")), k.blk({k.es(k.call(fr, {k.pn(o.p)})), k.ret(nullptr)})));
    if (other_freed)
    {
        s.push_back(k.es(k.call(fr, {k.pn(o.p)})));
    }
    const Stmt* body {k.blkc(s)};
    if (!other_freed)
    {
        k.fail("leak", body->end_loc);
    }
    f->body = body;
    k.done(f);
}

// `for (i = 0; i < 3; i++) { owning int *const p = malloc(); int *const *pp = &p; [free(p);] }`
void cof_owned_loop_body(Kit& k, bool freed)
{
    Function* fr {heap_free_view(k, k.i32)};
    Function* f {k.fn("f", k.vd)};
    Var* i {k.local(f, "i", k.i32)};
    CofOwner o {cof_owner(k, f)};
    std::vector<const Stmt*> in {o.decls};
    if (freed)
    {
        in.push_back(k.es(k.call(fr, {k.pn(o.p)})));
    }
    in.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
    const Stmt* round {k.blkc(in)};
    if (!freed)
    {
        // (the owner's ending row, then the loop's row for a block it does not carry)
        k.fail_only("leak", round->end_loc, 2U, 0U);
    }
    f->body = k.blkc(
        {k.decl(i, k.num(k.i32, "0")), k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.range(k.v(i), k.i32, "0", "3"))},
                                             {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, round)});
    k.done(f);
}

// The owner declared before a loop that uses it: `for (i = 0; i < 3; i++) { if (p != NULL) *p = i; [free(p);] } free(p);`.  The loop carries the block at `p`'s value and the
// cell at the share; freed inside the loop, `p` keeps its value (it is `const`), and the back edge says so
void cof_owned_loop_use(Kit& k, bool freed_inside)
{
    Function* fr {heap_free_view(k, k.i32)};
    Function* f {k.fn("f", k.vd)};
    Var* i {k.local(f, "i", k.i32)};
    CofOwner o {cof_owner(k, f)};
    std::vector<const Stmt*> in {k.iff(k.ne(k.pn(o.p), k.nul(k.ptr(k.i32))), k.blk({k.store(k.pn(o.p), k.v(i))}))};
    if (freed_inside)
    {
        in.push_back(k.es(k.call(fr, {k.pn(o.p)})));
    }
    in.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
    const Stmt* round {k.blkc(in)};
    if (freed_inside)
    {
        // (at the back edge the whole block's rows fail first: the second, its token, since `free` took it)
        k.fail_only("permission", round->end_loc, 5U, 1U, "to own the whole allocation `p` points to");
    }
    std::vector<const Stmt*> s {k.decl(i, k.num(k.i32, "0"))};
    s.insert(s.end(), o.decls.begin(), o.decls.end());
    s.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.range(k.v(i), k.i32, "0", "3"))},
                      {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, round));
    s.push_back(k.es(k.call(fr, {k.pn(o.p)})));
    f->body = k.blkc(s);
    k.done(f);
}

// `void f(int n) { switch (n) { default: if (n == 1) break; ; owning int *const p = malloc(); int *const *pp = &p; ..; [free(p);] break; } }`: the first `break` passes the freeze by.
// (No `case` label: a label reached by the dispatch passes the owner's ghost `held_p := false` by, a false `leak` that is not of `const` objects)
void cof_owned_switch(Kit& k, bool freed)
{
    Function* fr {heap_free_view(k, k.i32)};
    Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
    CofOwner o {cof_owner(k, f)};
    const int w {k.jid()};
    std::vector<const Stmt*> in {k.dflt(), k.iff(k.eq_c(k.pv(f, 0), k.i32, "1"), k.blk({k.brk(w)}))};
    in.insert(in.end(), o.decls.begin(), o.decls.end());
    if (freed)
    {
        in.push_back(k.es(k.call(fr, {k.pn(o.p)})));
    }
    in.push_back(k.brk(w));
    const Stmt* round {k.blkc(in)};
    if (!freed)
    {
        k.fail("leak", round->end_loc);
    }
    f->body = k.blk({k.sw(k.pv(f, 0), round, w)});
    k.done(f);
    cof_count(k, "exhale acc(v_p__1.v_ptr_int, write / 2) && acc(v_p__1.d_ptr_int, write / 2)\n", 2U);
}

// `int *peek(int *const *q) requires(reads(*q)) ensures(reads(*q) && r == *q)`: `int *a = peek(&p); check(a == p); free(a);`
void cof_owned_lent(Kit& k)
{
    Function* d {k.fn("peek", k.ptr(k.i32), {{"q", k.ptr(k.ptr(k.i32))}})};
    const auto atom = [&]
    {
        return k.b.atom(AtomKind::Reads, k.b.text(k.F(d, 0), "q"), 0, k.at());
    };
    k.req(d, atom());
    k.ens(d, k.land(atom(), k.eq(k.R(d), k.deref(k.b.text(k.F(d, 0), "q")))));
    k.trusted(d);
    k.done(d);
    Function* fr {heap_free_view(k, k.i32)};
    Function* f {k.fn("f", k.vd)};
    CofOwner o {cof_owner(k, f)};
    Var* a {k.local(f, "a", k.ptr(k.i32))};
    std::vector<const Stmt*> s {o.decls};
    s.push_back(k.decl(a, k.call(d, {k.pn(o.pp)})));
    s.push_back(k.chk(k.eq(k.pn(a), k.pn(o.p))));
    s.push_back(k.es(k.call(fr, {k.pn(a)})));
    f->body = k.blkc(s);
    k.done(f);
}

// A store through another pointer of the owner's type: `int *x; int **w = &x; *w = NULL; *q = NULL;` with `q` a parameter under `owns(*q)`: neither can be `p`'s cell
void cof_owned_other_store(Kit& k)
{
    Function* fr {heap_free_view(k, k.i32)};
    Function* f {k.fn("f", k.vd, {{"q", k.ptr(k.ptr(k.i32))}})};
    const auto atom = [&]
    {
        return k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "q"), 0, k.at());
    };
    k.req(f, atom());
    k.ens(f, atom());
    CofOwner o {cof_owner(k, f)};
    Var* x {k.cell(f, "x", k.ptr(k.i32))};
    Var* w {k.local(f, "w", k.ptr(k.ptr(k.i32)))};
    std::vector<const Stmt*> s {o.decls};
    s.push_back(k.decl(x, k.nul(k.ptr(k.i32))));
    s.push_back(k.decl(w, k.addr(x)));
    s.push_back(k.store(k.pn(w), k.nul(k.ptr(k.i32))));
    s.push_back(k.store(k.pv(f, 0), k.nul(k.ptr(k.i32))));
    s.push_back(k.es(k.call(fr, {k.pn(o.p)})));
    f->body = k.blkc(s);
    k.done(f);
}

// `void set(int **q) requires(owns(*q)) ensures(owns(*q))`: `set(&p)` asks `write`.  `void release(int *const *q) requires(reads(*q) && (*q == NULL || owns_block(*q))) ensures(reads(*q))`
// takes the block through `&p`: then `free(p)` has nothing to free
enum class CofThrough
{
    Owns,      // `set(&p)`
    Released,  // `release(&p);` alone
    FreedAfter // `release(&p); free(p);`
};
void cof_owned_through(Kit& k, CofThrough mode)
{
    const bool owns {mode == CofThrough::Owns};
    Function* d {k.fn(owns ? "set" : "release", k.vd, {{"q", k.ptr(k.ptr(k.i32))}})};
    const auto atom = [&]
    {
        return k.b.atom(owns ? AtomKind::Owns : AtomKind::Reads, k.b.text(k.F(d, 0), "q"), 0, k.at());
    };
    const auto star = [&]
    {
        return k.deref(k.b.text(k.F(d, 0), "q"));
    };
    if (owns)
    {
        k.req(d, atom());
    }
    else
    {
        k.req(d, k.land(atom(),
                        k.lor(k.eq(star(), k.nul(k.ptr(k.i32))), k.b.atom(AtomKind::OwnsBlock, star(), -1, k.at()))));
    }
    k.ens(d, atom());
    k.trusted(d);
    k.done(d);
    Function* fr {heap_free_view(k, k.i32)};
    Function* f {k.fn("f", k.vd)};
    CofOwner o {cof_owner(k, f)};
    std::vector<const Stmt*> s {o.decls};
    const Expr* call {k.call(d, {owns ? k.addr(o.p) : k.pn(o.pp)})};
    if (owns)
    {
        // (the rows of `owns(*q)` over a pointer cell; the first that fails is the fourth, the value cell held at `write`)
        k.fail_only("permission", call->loc, 10U, 3U, "but `p` is a `const` object");
    }
    s.push_back(k.es(call));
    if (mode != CofThrough::Released)
    {
        const Expr* again {k.call(fr, {k.pn(o.p)})};
        if (mode == CofThrough::FreedAfter)
        {
            k.fail_only("invalid-free", again->loc, 4U, 0U);
        }
        s.push_back(k.es(again));
    }
    f->body = k.blkc(s);
    k.done(f);
}

// ---- a written atom whose pointer moves onto a frozen cell (in a loop that carries one, a `reads` amount taken at the entry is at most the const share) ------------------

enum class CofMoved
{
    FromCell, // `int x = 1; const int k = 2; const int *c = &x; while (i < n) invariant(reads(*c)) { c = &k; i++; }` verifies
    FromParam,   // the same from a parameter under `reads`
    FromFrozen,  // from a frozen cell onto a plain one
    OntoMember,  // onto a member of a `const` structure
    Lost,        // onto a parameter the function may not read: the back edge fails
    Owns,        // `owns(*c)` moved onto the frozen cell: the back edge fails
    OwnsAtEntry, // `owns(*c)` with `c = &k` at the loop's entry
    Vacuity      // `check false` behind the loop fails
};
void cof_moved(Kit& k, CofMoved mode)
{
    const bool param {mode == CofMoved::FromParam || mode == CofMoved::Lost};
    const bool member {mode == CofMoved::OntoMember};
    const bool owns {mode == CofMoved::Owns || mode == CofMoved::OwnsAtEntry};
    const Type pi {k.ptr(k.i32)};
    StructType* S {member ? k.strukt("S", {{"x", k.i32}}) : nullptr};
    Function* f {k.fn("f", k.vd, {{"n", k.i32}, {"p", pi}, {"q", pi}})};
    const auto preads = [&]
    {
        return k.b.atom(AtomKind::Reads, k.b.text(k.F(f, 1), "p"), 0, k.at());
    };
    const Expr* pure {k.range(k.F(f, 0), k.i32, "0", "3")};
    if (param)
    {
        const Expr* live {k.b.atom(AtomKind::Live, k.b.text(k.F(f, 2), "q"), 1, k.at())};
        k.req(f, k.land(pure, k.land(preads(), live)));
        k.ens(f, preads());
    }
    else
    {
        k.req(f, pure);
    }
    Var* x {k.cell(f, "x", k.i32)};
    Var* c {k.local(f, "c", pi)};
    Var* i {k.local(f, "i", k.i32)};
    Var* z {cof_cell(k, f, "k", member ? k.st(S) : k.i32)};
    const auto frozen_addr = [&]
    {
        return member ? k.mem(k.addr(z), 0) : k.addr(z);
    };
    std::vector<const Stmt*> top {k.decl(x, k.num(k.i32, "1"))};
    if (member)
    {
        top.push_back(k.decl(z, nullptr));
        top.push_back(cof_fz(k, k.lstore(k.addr(z), 0, k.num(k.i32, "2")), z));
    }
    else
    {
        top.push_back(cof_fz(k, k.decl(z, k.num(k.i32, "2")), z));
    }
    const Expr* first {param                                                           ? k.pv(f, 1)
                       : mode == CofMoved::FromFrozen || mode == CofMoved::OwnsAtEntry ? frozen_addr()
                                                                                       : k.addr(x)};
    top.push_back(k.decl(c, first));
    top.push_back(k.decl(i, k.num(k.i32, "0")));
    const SrcLoc where {k.at()};
    const Expr* atom {k.b.atom(owns ? AtomKind::Owns : AtomKind::Reads, k.pn(c), 0, where)};
    const Expr* inv {k.land(k.le_c(k.v(i), k.i32, "3"), atom)};
    const Expr* next {mode == CofMoved::Lost          ? k.pv(f, 2)
                      : mode == CofMoved::FromFrozen  ? k.addr(x)
                      : mode == CofMoved::OwnsAtEntry ? frozen_addr()
                                                      : frozen_addr()};
    const Stmt* body {k.blkc({k.asg(c, next), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))})};
    top.push_back(k.whl(k.lt(k.v(i), k.pv(f, 0)), {k.cl(k.range(k.v(i), k.i32, "0", "3")), Clause {inv, where}},
                        {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, body));
    if (mode == CofMoved::Vacuity)
    {
        const Stmt* chk {k.chk(k.no())};
        k.fail("check", chk->loc);
        top.push_back(chk);
    }
    f->body = k.blkc(top);
    k.done(f);
    if (mode == CofMoved::FromCell)
    {
        // (no write of the loop reaches the value: the amount is at most the const share wherever `c` is, and the back edge's two rows are those of any loop)
        cof_has(k, "aw_v0__0 := ((write / 2) < perm(v_c__4.v_int)) ? (write / 2) : perm(v_c__4.v_int)\n");
        cof_has(k, "assert perm(v_c__4.v_int) >= aw_v0__0\n");
        cof_has(k, "assert perm(v_c__4.d_int) >= aw_d0__0\n");
    }
    // (of the atom's ten rows the fourth is the value cell's amount; `q` is live only, so the row for the range of the pointer and the liveness amount fail beside it)
    if (mode == CofMoved::Lost)
    {
        for (const size_t row : {2U, 3U, 8U})
        {
            k.fail_only("permission", body->end_loc, 10U, row, "without the permission to read `*c`");
        }
    }
    if (mode == CofMoved::Owns)
    {
        k.fail_only("permission", body->end_loc, 10U, 3U, "without owning `*c`");
    }
    if (mode == CofMoved::OwnsAtEntry)
    {
        k.fail_only("permission", where, 10U, 3U, "without owning `*c`");
    }
}

// ---- check_program's refusals (interface-notes section 7) ---------------------------------------------------------

// `f` with a frozen scalar `k` declared `= 1` and frozen there, then `more`
void cof_after(Kit& k, const std::function<const Stmt*(Function*, Var*)>& more)
{
    Function* f {k.fn("f", k.vd)};
    Var* c {cof_cell(k, f, "k", k.i32)};
    const Stmt* d {cof_fz(k, k.decl(c, k.num(k.i32, "1")), c)};
    const Stmt* m {more(f, c)};
    f->body = k.blkc({d, m});
    k.done(f);
}
// `f` with a frozen array of two, `between` standing between its declaration and the store that freezes it
void cof_between(Kit& k, const std::function<const Stmt*(Function*, Var*)>& between, bool value_reads_it = false)
{
    Function* f {k.fn("f", k.vd)};
    Var* a {cof_cell(k, f, "a", k.prog.array_of(k.i32, 2U))};
    const Stmt* d {k.decl(a, nullptr)};
    std::vector<const Stmt*> s {d};
    if (between)
    {
        s.push_back(between(f, a));
    }
    s.push_back(
        cof_fz(k, k.store(cof_elem(k, a, 1), value_reads_it ? k.deref(cof_elem(k, a, 0)) : k.num(k.i32, "1")), a));
    f->body = k.blkc(std::move(s));
    k.done(f);
}
// A switch whose body declares a frozen array: before the first label, or between two labels
void cof_case(Kit& k, bool before_first)
{
    Function* f {k.fn("f", k.vd)};
    Var* a {cof_cell(k, f, "a", k.prog.array_of(k.i32, 2U))};
    const int j {k.jid()};
    const Stmt* d {cof_fz(k, k.decl(a, nullptr), a)};
    const Stmt* body {before_first ? k.blkc({d, k.dflt(), k.brk(j)})
                                   : k.blkc({k.dflt(), d, k.cs(k.num(k.i32, "1")), k.brk(j)})};
    f->body = k.blk({k.sw(k.num(k.i32, "0"), body, j)});
    k.done(f);
}
void cof_goto_past(Kit& k, bool frozen)
{
    Function* f {k.fn("f", k.vd)};
    Var* a {k.cell(f, "a", k.prog.array_of(k.i32, 2U))};
    if (frozen)
    {
        f->mark_frozen(a);
    }
    const int in {k.jid()};
    const Stmt* g {k.go(in)};
    const Stmt* d {frozen ? cof_fz(k, k.decl(a, nullptr), a) : k.decl(a, nullptr)};
    f->body = k.blkc({g, d, k.lab(in, "in")});
    k.done(f);
}

// ---- nested loops, and what a clamped amount leaves in the frame ---------------------------------------------------------------------------------------------------

enum class CofNest
{
    Cell,  // `c = &x`; only the inner loop moves it onto the `const` cell (and back onto `x`): verifies
    Param, // the same from a parameter under `reads`
    Two,   // two pointers, a `reads` atom each
    Lost   // the inner loop moves `c` onto a parameter the function may not read: its back edge fails
};
// `void f(int n, int *p, int *q) requires(0 <= n && n <= 3 [&& reads(*p) && live(q)]) { int x = 1; const int k = 2; const int *c = &x (or p); for (i = 0; i < n; i++) invariant(reads(*c)) { for (j = 0; j < 2; j++)
// invariant(reads(*c)) { .. c = &k; .. } } x = 4; }`
void cof_nest(Kit& k, CofNest mode)
{
    const bool param {mode == CofNest::Param || mode == CofNest::Lost};
    const bool two {mode == CofNest::Two};
    const Type pi {k.ptr(k.i32)};
    Function* f {k.fn("f", k.vd, {{"n", k.i32}, {"p", pi}, {"q", pi}})};
    const auto preads = [&]
    {
        return k.b.atom(AtomKind::Reads, k.b.text(k.F(f, 1), "p"), 0, k.at());
    };
    const Expr* pure {k.range(k.F(f, 0), k.i32, "0", "3")};
    if (param)
    {
        // `q` is `live` only in the twin that moves onto it: a second share of liveness that may be `p`'s fails the outer back edge's liveness row, with a `const` local or without
        const Expr* asked {preads()};
        if (mode == CofNest::Lost)
        {
            asked = k.land(asked, k.b.atom(AtomKind::Live, k.b.text(k.F(f, 2), "q"), 1, k.at()));
        }
        k.req(f, k.land(pure, asked));
        k.ens(f, preads());
    }
    else
    {
        k.req(f, pure);
    }
    Var* x {k.cell(f, "x", k.i32)};
    Var* c {k.local(f, "c", pi)};
    Var* d {k.local(f, "d", pi)};
    Var* i {k.local(f, "i", k.i32)};
    Var* j {k.local(f, "j", k.i32)};
    Var* z {cof_cell(k, f, "k", k.i32)};
    std::vector<const Stmt*> top {k.decl(x, k.num(k.i32, "1")), cof_fz(k, k.decl(z, k.num(k.i32, "2")), z),
                                  k.decl(c, param ? k.pv(f, 1) : k.addr(x))};
    if (two)
    {
        top.push_back(k.decl(d, k.addr(x)));
    }
    top.push_back(k.decl(i, k.num(k.i32, "0")));
    const SrcLoc outer {k.at()};
    const SrcLoc inner {k.at()};
    const auto unit = [&](const Var* counter, const SrcLoc& where)
    {
        const Expr* r {k.land(k.range(k.v(counter), k.i32, "0", "3"), k.b.atom(AtomKind::Reads, k.pn(c), 0, where))};
        if (two)
        {
            r = k.land(r, k.b.atom(AtomKind::Reads, k.pn(d), 1, where));
        }
        return Clause {r, where};
    };
    const auto move = [&](const char* when, const Stmt* s)
    {
        return k.iff(k.eq_c(k.v(j), k.i32, when), k.blk({s}));
    };
    std::vector<const Stmt*> round;
    if (mode == CofNest::Lost)
    {
        round.push_back(k.asg(c, k.pv(f, 2)));
    }
    else if (param)
    {
        round.push_back(k.asg(c, k.addr(z)));
    }
    else
    {
        round.push_back(move("0", k.asg(c, k.addr(x))));
        round.push_back(move("1", k.asg(c, k.addr(z))));
    }
    if (two)
    {
        round.push_back(move("1", k.asg(d, k.addr(z))));
    }
    round.push_back(k.asg(j, k.add(k.v(j), k.num(k.i32, "1"))));
    const Stmt* in_body {k.blkc(std::move(round))};
    const Stmt* out_body {k.blkc(
        {k.decl(j, k.num(k.i32, "0")),
         k.whl(k.lt(k.v(j), k.num(k.i32, "2")), {unit(j, inner)}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(j)))}, in_body),
         k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))})};
    top.push_back(
        k.whl(k.lt(k.v(i), k.pv(f, 0)), {unit(i, outer)}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, out_body));
    top.push_back(k.asg(x, k.num(k.i32, "4")));
    f->body = k.blkc(top);
    k.done(f);
    if (mode == CofNest::Lost)
    {
        for (const size_t row : {2U, 3U, 8U})
        {
            k.fail_only("permission", in_body->end_loc, 10U, row, "without the permission to read `*c`");
        }
        // and the outer loop's liveness amount, which `q`'s share is not
        k.fail_only("permission", out_body->end_loc, 10U, 8U, "without the permission to read `*c`");
    }
}

enum class CofKept
{
    Survives, // the value of a cell held whole survives a loop that takes the const share of it, and the cell is writable behind the loop
    Written,  // the body writes `*c` through the pointer under `reads`: the amount stays what is held
    Moved     // no write of the loop reaches the value: the pointer moves from the whole cell onto the `const` one
};
// `void f(int *p, int *q, int n) requires(owns(*p) && owns(*q) && 0 <= n && n <= 3) { const int k = 2; int *c = p; *c = 7; p = q; while (i < n) invariant(reads(*c)) { .. } .. }`: `p` is assigned, so the
// object `c` points to is on no automatic place: what a `reads` atom does not take of it stays with the function
void cof_kept(Kit& k, CofKept mode)
{
    const Type pi {k.ptr(k.i32)};
    Function* f {k.fn("f", k.vd, {{"p", pi}, {"q", pi}, {"n", k.i32}})};
    const auto owns = [&](int i)
    {
        return k.b.atom(AtomKind::Owns, k.b.text(k.F(f, i), i == 0 ? "p" : "q"), i, k.at());
    };
    k.req(f, k.land(owns(0), k.land(owns(1), k.range(k.F(f, 2), k.i32, "0", "3"))));
    Var* z {cof_cell(k, f, "k", k.i32)};
    Var* c {k.local(f, "c", pi)};
    Var* i {k.local(f, "i", k.i32)};
    const SrcLoc where {k.at()};
    const Expr* inv {k.land(k.range(k.v(i), k.i32, "0", "3"), k.b.atom(AtomKind::Reads, k.pn(c), 0, where))};
    std::vector<const Stmt*> round;
    if (mode == CofKept::Written)
    {
        round.push_back(k.store(k.pn(c), k.v(i)));
    }
    if (mode == CofKept::Moved)
    {
        round.push_back(k.asg(c, k.addr(z)));
    }
    round.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
    std::vector<const Stmt*> top {cof_fz(k, k.decl(z, k.num(k.i32, "2")), z),
                                  k.decl(c, k.pv(f, 0)),
                                  k.store(k.pn(c), k.num(k.i32, "7")),
                                  k.asg(f->param_var(0), k.pv(f, 1)),
                                  k.decl(i, k.num(k.i32, "0")),
                                  k.whl(k.lt(k.v(i), k.pv(f, 2)), {Clause {inv, where}},
                                        {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blkc(std::move(round)))};
    if (mode == CofKept::Survives)
    {
        top.push_back(k.chk(k.eq_c(k.deref(k.pn(c)), k.i32, "7")));
        top.push_back(k.store(k.pn(c), k.num(k.i32, "1")));
        top.push_back(k.chk(k.eq_c(k.deref(k.pn(c)), k.i32, "1")));
    }
    f->body = k.blkc(top);
    k.done(f);
    if (mode == CofKept::Written)
    {
        // the body may write through `c`: the clamp is asked only where `c` is on an automatic place
        cof_has(k, "aw_v0__0 := ((!(");
    }
}

void define_cof_refusals()
{
    rc("cof_rej_no_cell", "is no cell",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* c {k.local(f, "k", k.i32)};
           f->mark_frozen(c);
           f->body = k.blk({cof_fz(k, k.decl(c, k.num(k.i32, "1")), c)});
           k.done(f);
       });
    rc("cof_rej_compound_literal", "is a ghost or a compound literal",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* c {cof_cell(k, f, "k", k.i32)};
           c->compound_literal = true;
           f->body = k.blkc({cof_fz(k, k.decl(c, k.num(k.i32, "1")), c)});
           k.done(f);
       });
    rc("cof_rej_ghost", "is a ghost or a compound literal",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* c {cof_cell(k, f, "k", k.i32)};
           c->ghost = true;
           f->body = k.blkc({cof_fz(k, k.decl(c, k.num(k.i32, "1")), c)});
           k.done(f);
       });
    rc("cof_rej_array_of_structures", "is an array of structures with a matrix member",
       [](Kit& k)
       {
           StructType* S {k.strukt("S", {{"m", k.prog.array_of(k.prog.array_of(k.i32, 2U), 2U)}})};
           Function* f {k.fn("f", k.vd)};
           Var* v {cof_cell(k, f, "v", k.prog.array_of(k.st(S), 2U))};
           f->body = k.blkc({cof_fz(k, k.decl(v, nullptr), v)});
           k.done(f);
       });
    rc("cof_rej_matrix_member", "is an array of three or more dimensions",
       [](Kit& k)
       {
           StructType* S {k.strukt("S", {{"c", k.prog.array_of(k.prog.array_of(k.prog.array_of(k.i32, 2U), 2U), 2U)}})};
           Function* f {k.fn("f", k.vd)};
           Var* v {cof_cell(k, f, "s", k.st(S))};
           f->body = k.blkc({cof_fz(k, k.decl(v, nullptr), v)});
           k.done(f);
       });
    rc("cof_rej_owning_leaf", "has a type whose const share is not given up",
       [](Kit& k)
       {
           StructType* S {k.strukt("S", {{"p", k.ptr(k.i32)}})};
           S->members[0U].owning = true;
           Function* f {k.fn("f", k.vd)};
           Var* v {cof_cell(k, f, "s", k.st(S))};
           f->body = k.blkc({cof_fz(k, k.decl(v, nullptr), v)});
           k.done(f);
       });
    rc("cof_rej_marked_leaf", "has a type whose const share is not given up",
       [](Kit& k)
       {
           StructType* T {k.strukt("T", {{"p", k.ptr(k.i32)}})};
           T->members[0U].ref_to_uninit = true;
           StructType* S {k.strukt("S", {{"t", k.st(T)}})};
           Function* f {k.fn("f", k.vd)};
           Var* v {cof_cell(k, f, "s", k.st(S))};
           f->body = k.blkc({cof_fz(k, k.decl(v, nullptr), v)});
           k.done(f);
       });
    rc("cof_rej_parameter_and_copy", "disagree on being frozen",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
           f->mark_address_taken(f->param_var(0));
           f->params[0].frozen = true;
           f->body = k.blk({});
           k.done(f);
       });
    rc("cof_rej_no_body", "of a function without a body",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
           cof_param(f, 0);
           k.trusted(f);
           k.done(f);
       });
    rc("cof_rej_freeze_of_an_unfrozen_local", "which is no frozen local declared before it",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* c {k.cell(f, "k", k.i32)};
           f->body = k.blkc({cof_fz(k, k.decl(c, k.num(k.i32, "1")), c)});
           k.done(f);
       });
    rc("cof_rej_freeze_in_a_nested_block", "which is no frozen local declared before it",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {cof_cell(k, f, "a", k.prog.array_of(k.i32, 1U))};
           const Stmt* d {k.decl(a, nullptr)};
           const Stmt* s {cof_fz(k, k.store(cof_elem(k, a, 0), k.num(k.i32, "1")), a)};
           f->body = k.blkc({d, k.blk({s})});
           k.done(f);
       });
    rc("cof_rej_freeze_of_a_parameter", "which is no frozen local declared before it",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
           cof_param(f, 0);
           const Var* n {f->param_var(0)};
           f->body = k.blk({cof_fz(k, k.store(k.addr(n), k.num(k.i32, "1")), n)});
           k.done(f);
       });
    rc("cof_rej_two_freezes", "a second statement freezes",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {cof_cell(k, f, "a", k.prog.array_of(k.i32, 2U))};
           const Stmt* d {cof_fz(k, k.decl(a, nullptr), a)};
           const Stmt* s {cof_fz(k, k.store(cof_elem(k, a, 0), k.num(k.i32, "1")), a)};
           f->body = k.blkc({d, s});
           k.done(f);
       });
    rc("cof_rej_never_frozen", "is declared and never frozen",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* c {cof_cell(k, f, "k", k.i32)};
           f->body = k.blkc({k.decl(c, k.num(k.i32, "1"))});
           k.done(f);
       });
    rc("cof_rej_freeze_on_another_statement", "is neither its declaration nor a write into it",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* c {cof_cell(k, f, "k", k.i32)};
           const Stmt* d {k.decl(c, k.num(k.i32, "1"))};
           f->body = k.blkc({d, cof_fz(k, k.es(k.num(k.i32, "0")), c)});
           k.done(f);
       });
    rc("cof_rej_address_handed_out_before", "is not of its initialization",
       [](Kit& k)
       {
           cof_between(k,
                       [&](Function* f, Var* a)
                       {
                           Var* p {k.local(f, "p", k.ptr(k.i32))};
                           return k.decl(p, cof_elem(k, a, 0));
                       });
       });
    rc("cof_rej_return_before", "is not of its initialization",
       [](Kit& k)
       {
           cof_between(k,
                       [&](Function*, Var*)
                       {
                           return k.ret(nullptr);
                       });
       });
    rc("cof_rej_value_reads_the_object", "is not of its initialization",
       [](Kit& k)
       {
           cof_between(k, nullptr, true);
       });
    rc("cof_rej_assigned_by_name", "a write by name to the frozen local",
       [](Kit& k)
       {
           cof_after(k,
                     [&](Function*, Var* c)
                     {
                         return k.asg(c, k.num(k.i32, "2"));
                     });
       });
    rc("cof_rej_assign_expr_in_a_nested_block", "a write by name to the frozen local",
       [](Kit& k)
       {
           cof_after(k,
                     [&](Function*, Var* c)
                     {
                         return k.blk({k.es(k.asgE(c, k.num(k.i32, "2")))});
                     });
       });
    rc("cof_rej_parameter_assigned", "a write by name to the frozen local",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
           cof_param(f, 0);
           f->body = k.blk({k.asg(f->param_var(0), k.num(k.i32, "2"))});
           k.done(f);
       });
    rc("cof_rej_case_behind_the_declaration", "a case label behind the declaration of the frozen local",
       [](Kit& k)
       {
           cof_case(k, false);
       });
    rc("cof_rej_declared_before_the_first_case", "a case label behind the declaration of the frozen local",
       [](Kit& k)
       {
           cof_case(k, true);
       });
    rc("cof_rej_goto_past_a_frozen_local", "skips a declaration to reach",
       [](Kit& k)
       {
           cof_goto_past(k, true);
       });
    lc("cof_goto_past_an_unfrozen_local", "the twin: the same `goto` over an array that is not `const` stays accepted",
       [](Kit& k)
       {
           cof_goto_past(k, false);
       });
    // the guards of lowering behind `frozen_rules`
    ru("cof_raw_array_of_structures", "an array of structures or of arrays, reached lowering",
       [](Kit& k)
       {
           StructType* S {k.strukt("S", {{"m", k.prog.array_of(k.prog.array_of(k.i32, 2U), 2U)}})};
           Function* f {k.fn("f", k.vd)};
           Var* v {cof_cell(k, f, "v", k.prog.array_of(k.st(S), 2U))};
           f->body = k.blkc({cof_fz(k, k.decl(v, nullptr), v)});
           k.done(f);
       });
    ru("cof_raw_matrix_member", "which holds an array of structures or of arrays, reached lowering",
       [](Kit& k)
       {
           StructType* S {k.strukt("S", {{"c", k.prog.array_of(k.prog.array_of(k.prog.array_of(k.i32, 2U), 2U), 2U)}})};
           Function* f {k.fn("f", k.vd)};
           Var* v {cof_cell(k, f, "s", k.st(S))};
           f->body = k.blkc({cof_fz(k, k.decl(v, nullptr), v)});
           k.done(f);
       });
    ru("cof_raw_freeze_of_an_unfrozen_local", "which is no frozen cell, reached lowering",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* c {k.cell(f, "k", k.i32)};
           f->body = k.blkc({cof_fz(k, k.decl(c, k.num(k.i32, "1")), c)});
           k.done(f);
       });
    ru("cof_raw_two_freezes", "a second freeze of",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {cof_cell(k, f, "a", k.prog.array_of(k.i32, 2U))};
           const Stmt* d {cof_fz(k, k.decl(a, nullptr), a)};
           const Stmt* s {cof_fz(k, k.store(cof_elem(k, a, 0), k.num(k.i32, "1")), a)};
           f->body = k.blkc({d, s});
           k.done(f);
       });
}

void define_cof_cases()
{
    const auto scalar = [](const std::string& name, const std::string& what, CofScalar mode)
    {
        lc(name, what,
           [=](Kit& k)
           {
               cof_scalar(k, mode);
           });
    };
    scalar("cof_scalar", "a `const int` cell: given up to the half, read by name and lent to a `reads` callee",
           CofScalar::Good);
    scalar("cof_scalar_wrong", "its value is still 7", CofScalar::Wrong);
    scalar("cof_scalar_vacuity", "`check false` after the freeze fails", CofScalar::Vacuity);
    scalar("cof_scalar_store", "a store through its address has no `write`", CofScalar::Store);
    scalar("cof_scalar_compound_store", "nor a compound store", CofScalar::Compound);
    scalar("cof_scalar_increment", "nor an increment", CofScalar::Increment);
    scalar("cof_scalar_store_as_value", "nor a store inside an expression", CofScalar::AsValue);
    scalar("cof_scalar_owns", "`owns(*p)` asks `write`, which it does not give", CofScalar::Owns);
    scalar("cof_scalar_share_kept", "a share a callee keeps is missed at the closing brace", CofScalar::Kept);
    scalar("cof_scalar_no_initializer", "C: without an initializer it is frozen with no value", CofScalar::Unset);
    lc("cof_pointer", "a `const` pointer is frozen; what it points to is written through it",
       [](Kit& k)
       {
           cof_pointer(k, false);
       });
    lc("cof_pointer_store", "a store into the pointer itself fails",
       [](Kit& k)
       {
           cof_pointer(k, true);
       });
    lc("cof_fnptr", "a `const` function pointer: frozen, and called through",
       [](Kit& k)
       {
           cof_fnptr(k);
       });
    const auto array = [](const std::string& name, const std::string& what, CofArray mode)
    {
        lc(name, what,
           [=](Kit& k)
           {
               cof_array(k, mode);
           });
    };
    array("cof_array", "a `const int[3]`: frozen after its last element, read in a loop that keeps its values",
          CofArray::Good);
    array("cof_array_vacuity", "`check false` after the loop fails", CofArray::Vacuity);
    array("cof_array_store", "a store into an element has no `write`", CofArray::Store);
    array("cof_array_store_last", "nor a store into the last element", CofArray::StoreLast);
    array("cof_array_store_as_value", "nor a store inside an expression", CofArray::AsValue);
    array("cof_array_share_kept", "a share of one element kept by a callee is missed at the closing brace",
          CofArray::Kept);
    array("cof_array_zero_filled", "the zero fill, then the freeze at the declaration", CofArray::ZeroFilled);
    array("cof_array_no_initializer", "C: without an initializer it is frozen with no values", CofArray::Unset);
    lc("cof_loop_before_the_declaration",
       "a loop before the declaration holds the array's place whole, one behind it at the half",
       [](Kit& k)
       {
           cof_loop_before(k);
       });
    const auto strukt = [](const std::string& name, const std::string& what, CofStruct mode)
    {
        lc(name, what,
           [=](Kit& k)
           {
               cof_struct(k, mode);
           });
    };
    strukt("cof_struct", "a `const` structure with a nested one and an array member", CofStruct::Good);
    strukt("cof_struct_vacuity", "`check false` after its freeze fails", CofStruct::Vacuity);
    strukt("cof_struct_store_member", "a store into a member has no `write`", CofStruct::StoreLeaf);
    strukt("cof_struct_store_element", "nor into an element of its array member", CofStruct::StoreArray);
    strukt("cof_struct_array_copy", "nor a copy into its array member", CofStruct::Fill);
    strukt("cof_struct_share_kept", "a share of a nested member kept by a callee is missed at the closing brace",
           CofStruct::Kept);
    lc("cof_plain_struct", "a `const` structure of two members is copied out",
       [](Kit& k)
       {
           cof_plain(k, CofPlain::Good);
       });
    lc("cof_plain_struct_copy_over", "the whole object stored over fails",
       [](Kit& k)
       {
           cof_plain(k, CofPlain::Copy);
       });
    lc("cof_param", "a `const` parameter's copy whose address is taken: frozen after the copy-in",
       [](Kit& k)
       {
           cof_param_scalar(k, false);
       });
    lc("cof_param_store", "a store into it fails",
       [](Kit& k)
       {
           cof_param_scalar(k, true);
       });
    lc("cof_param_struct", "a `const` structure parameter with an array member",
       [](Kit& k)
       {
           cof_param_struct(k, false);
       });
    lc("cof_param_struct_store", "a store into a member of it fails",
       [](Kit& k)
       {
           cof_param_struct(k, true);
       });
    lc("cof_loop_jumps",
       "`return` before and after the declaration inside a loop (landings), `continue` and `break` behind it",
       [](Kit& k)
       {
           cof_loop_jumps(k);
       });
    lc("cof_goto_and_return", "`goto` and `return` out of the block, before the declaration and behind it",
       [](Kit& k)
       {
           cof_goto(k);
       });
    lc("cof_branches", "a `const` local in each branch of an `if`",
       [](Kit& k)
       {
           cof_branches(k, false);
       });
    lc("cof_branches_vacuity", "`check false` behind both fails",
       [](Kit& k)
       {
           cof_branches(k, true);
       });
    const auto sw = [](const std::string& name, const std::string& what, bool array, bool with_default, bool vacuity)
    {
        lc(name, what,
           [=](Kit& k)
           {
               cof_switch(k, array, with_default, vacuity);
           });
    };
    sw("cof_switch_scalar", "a `const int` directly in a `switch` body without a `default`: every way out", false,
       false, false);
    sw("cof_switch_scalar_default", "the same with a `default`", false, true, false);
    sw("cof_switch_scalar_vacuity", "`check false` behind the switch fails", false, false, true);
    sw("cof_switch_array", "a `const int[2]` directly in a `switch` body without a `default`", true, false, false);
    sw("cof_switch_array_default", "the same with a `default`", true, true, false);
    sw("cof_switch_array_vacuity", "`check false` behind the switch fails", true, false, true);
    lc("cof_switch_nested", "a switch in a switch, each body with a `const` local",
       [](Kit& k)
       {
           cof_switch_nested(k);
       });
    lc("cof_lent_twice", "the same `const` cell lent twice in one call",
       [](Kit& k)
       {
           cof_lent_twice(k);
       });
    lc("cof_array_types", "arrays of two element types: one method that ends an initialization for each type",
       [](Kit& k)
       {
           cof_array_types(k);
       });
    lc("cof_array_measured", "a recursive function with a measure and a `const` array",
       [](Kit& k)
       {
           cof_array_measured(k);
       });
    lc("cof_recursion", "a recursive function passes the address of its `const` local down",
       [](Kit& k)
       {
           cof_recursion(k);
       });
    const auto owned = [](const std::string& name, const std::string& what, CofOwned mode)
    {
        lc(name, what,
           [=](Kit& k)
           {
               cof_owned(k, mode);
           });
    };
    owned("cof_owned_freed", "a `const` `owning` pointer whose address is taken, freed: verifies", CofOwned::Freed);
    owned("cof_owned_vacuity", "`check false` behind the free fails", CofOwned::Vacuity);
    owned("cof_owned_leak", "not freed: it still holds its block at the closing brace", CofOwned::Leak);
    owned("cof_owned_freed_twice", "freed twice: the second `free` fails", CofOwned::Twice);
    owned("cof_owned_store_name", "a store into the `const` owner by name fails at its write", CofOwned::StoreName);
    owned("cof_owned_store_through", "a store through its address fails at its write", CofOwned::StoreThrough);
    const auto flag = [](const std::string& name, const std::string& what, void (*build)(Kit&, bool), bool b)
    {
        lc(name, what,
           [=](Kit& k)
           {
               build(k, b);
           });
    };
    flag("cof_owned_returned", "a `const` `owning` pointer returned by a function whose result is the block",
         cof_owned_returned, false);
    flag("cof_owned_returned_other", "`return NULL` drops the block it holds", cof_owned_returned, true);
    flag("cof_owned_branch", "freed in one branch that returns, and behind it", cof_owned_branch, true);
    flag("cof_owned_branch_leak", "freed in that branch only", cof_owned_branch, false);
    flag("cof_owned_loop_body", "declared in a loop body and freed there", cof_owned_loop_body, true);
    flag("cof_owned_loop_body_leak", "the same without the free", cof_owned_loop_body, false);
    flag("cof_owned_loop_use", "a loop uses an owner declared before it", cof_owned_loop_use, false);
    flag("cof_owned_loop_use_freed", "the loop frees it: the back edge says `p` holds no block", cof_owned_loop_use,
         true);
    flag("cof_owned_switch", "declared directly in a `switch` body and freed there", cof_owned_switch, true);
    flag("cof_owned_switch_leak", "the same without the free", cof_owned_switch, false);
    const auto handed = [](const std::string& name, const std::string& what, CofHanded mode)
    {
        lc(name, what,
           [=](Kit& k)
           {
               cof_owned_handed(k, mode);
           });
    };
    handed("cof_owned_param", "handed to an `owning` parameter, then freed", CofHanded::Borrowed);
    handed("cof_owned_param_leak", "handed to an `owning` parameter and not freed", CofHanded::BorrowedLeak);
    handed("cof_owned_given", "handed to a callee that keeps the block", CofHanded::Given);
    handed("cof_owned_given_freed", "freed after a callee kept the block", CofHanded::GivenFreed);
    lc("cof_owned_lent", "its address lent to a reader",
       [](Kit& k)
       {
           cof_owned_lent(k);
       });
    lc("cof_owned_other_store", "stores through other pointers of its type are not stores into it",
       [](Kit& k)
       {
           cof_owned_other_store(k);
       });
    const auto through = [](const std::string& name, const std::string& what, CofThrough mode)
    {
        lc(name, what,
           [=](Kit& k)
           {
               cof_owned_through(k, mode);
           });
    };
    through("cof_owned_owns_lend", "a callee that asks `owns` of the `const` owner", CofThrough::Owns);
    through("cof_owned_released", "a callee given its address takes the block", CofThrough::Released);
    through("cof_owned_released_freed", "`free` after it fails", CofThrough::FreedAfter);
    const auto moved = [](const std::string& name, const std::string& what, CofMoved mode)
    {
        lc(name, what,
           [=](Kit& k)
           {
               cof_moved(k, mode);
           });
    };
    moved("cof_moved_from_cell", "a `reads` invariant whose pointer moves from a plain cell onto a `const` one",
          CofMoved::FromCell);
    moved("cof_moved_from_param", "the same from a parameter under `reads`", CofMoved::FromParam);
    moved("cof_moved_from_frozen", "from a `const` cell onto a plain one", CofMoved::FromFrozen);
    moved("cof_moved_onto_member", "onto a member of a `const` structure", CofMoved::OntoMember);
    moved("cof_moved_lost", "onto a parameter the function may not read: the back edge fails", CofMoved::Lost);
    moved("cof_moved_owns", "`owns(*c)` moved onto the `const` cell fails", CofMoved::Owns);
    moved("cof_moved_owns_entry", "`owns(*c)` of the `const` cell at the entry fails", CofMoved::OwnsAtEntry);
    moved("cof_moved_vacuity", "`check false` behind the loop fails", CofMoved::Vacuity);
    const auto nest = [](const std::string& name, const std::string& what, CofNest mode)
    {
        lc(name, what,
           [=](Kit& k)
           {
               cof_nest(k, mode);
           });
    };
    nest("cof_nest_cell", "nested loops: only the inner one moves the pointer onto a `const` cell", CofNest::Cell);
    nest("cof_nest_param", "the same from a parameter under `reads`", CofNest::Param);
    nest("cof_nest_two", "two pointers, a `reads` atom each", CofNest::Two);
    nest("cof_nest_lost", "the inner loop moves onto a parameter the function may not read", CofNest::Lost);
    const auto kept = [](const std::string& name, const std::string& what, CofKept mode)
    {
        lc(name, what,
           [=](Kit& k)
           {
               cof_kept(k, mode);
           });
    };
    kept("cof_kept_survives", "a value held whole survives a loop that takes the const share of it", CofKept::Survives);
    kept("cof_kept_written", "the body writes through the pointer: the amount stays what is held", CofKept::Written);
    kept("cof_kept_moved", "a pointer on no automatic place moves onto the `const` cell", CofKept::Moved);
    define_cof_refusals();
}

} // namespace
