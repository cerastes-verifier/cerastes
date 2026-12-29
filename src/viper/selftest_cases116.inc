// (included by selftest.cpp) M4.5e1f session 2, Part P (record 0081 item 6): a loop after a keeping call.  Cases `looplst_*`: each admitted shape, its places taking the least of each field
// (two statements a leaf) with its smoke twin `<name>_smoke` (the same program with `check(false)` after the loop, which must be reported: the statement cuts no path), and the shapes the time
// rule and a function without a keeping call leave with the base's text.
namespace {

// `int i = 0; while (i < <n>) invariant(0 <= i && i <= <n>) decreases(<n> - i) { <body>; i++; }`
std::vector<const Stmt*> looplst_loop(Kit& k, const Var* i, const std::function<const Expr*()>& n,
                                      std::vector<const Stmt*> body, const Stmt** loop = nullptr)
{
    body.push_back(k.incS(i));
    const Stmt* w {k.whl(k.lt(k.v(i), n()), {k.cl(k.land(k.le(least_n(k, "0"), k.v(i)), k.le(k.v(i), n())))},
                         {k.cl(k.sub(n(), k.v(i)))}, k.blkc(std::move(body)))};
    if (loop != nullptr)
    {
        *loop = w;
    }
    return {k.decl(i, least_n(k, "0")), w};
}

void looplst_append(std::vector<const Stmt*>& into, const std::vector<const Stmt*>& more)
{
    into.insert(into.end(), more.begin(), more.end());
}

// `n` of the parameter `p` of `f`
std::function<const Expr*()> looplst_param(Kit& k, Function* f, int p)
{
    return [&k, f, p]()
    {
        return k.pv(f, p);
    };
}

std::function<const Expr*()> looplst_lit(Kit& k, const char* v)
{
    return [&k, v]()
    {
        return least_n(k, v);
    };
}

// `x = <value>;` into a fresh local of the value's type
const Stmt* looplst_read(Kit& k, Function* f, const Var** x, const Expr* value)
{
    Var* v {k.local(f, "x", value->type)};
    *x = v;
    return k.decl(v, value);
}

// a loop over `reads_range(p, n)` after `keep_slot(&p[1])`: f(p, n) requires(reads_range(p, n) && n > 1); `wrong` adds a false check behind the loop
void looplst_scalars(Kit& k, bool keeping, bool wrong)
{
    least_count(k, keeping ? 2U : 0U);
    const Type ip {k.ptr(k.i32)};
    Function* keep {least_keep(k, ip)};
    Function* f {k.fn("f", k.vd, {{"p", ip}, {"n", k.i32}})};
    k.req(f, k.land(least_rr(k, f, 0, 1, 0), k.gt(least_fx(k, f, 1), least_n(k, "1"))));
    Var* i {k.local(f, "i", k.i32)};
    const Var* x {nullptr};
    std::vector<const Stmt*> st;
    if (keeping)
    {
        st.push_back(k.es(k.call(keep, {least_at(k, f, 0, "1")})));
    }
    const std::vector<const Stmt*> body {
        looplst_read(k, f, &x, k.deref(k.b.elem_addr(k.pn(f->param_var(0)), k.v(i), k.at())))};
    looplst_append(st, looplst_loop(k, i, looplst_param(k, f, 1), body));
    const Stmt* c {wrong ? k.chk(k.eq(k.v(i), least_n(k, "0"))) : nullptr};
    if (c != nullptr)
    {
        st.push_back(c);
        k.fail("check", c->loc);
    }
    least_smoke_tail(k, st);
    f->body = k.blk(std::move(st));
    k.done(f);
}

// `struct <name> { int x; [int y;] [int z;] }`; `n` members
const StructType* looplst_ints(Kit& k, int n)
{
    std::vector<Kit::P> m {{"x", k.i32}, {"y", k.i32}, {"z", k.i32}};
    m.erase(m.begin() + n, m.end());
    return k.strukt("P", m);
}

// a loop over `reads_range(s, n)` of a structure of `members` ints after `keep_slot(&s[1].x)` (admitted with two members, two statements each; three members keep the base's text)
void looplst_struct(Kit& k, int members)
{
    const StructType* P {looplst_ints(k, members)};
    const Type ps {k.ptr(k.st(P))};
    least_count(k, members == 2 ? 4U : 0U);
    // the callee keeps a share of a cell of another field where the range's own is left alone (three members)
    const Type kp {k.ptr(members == 2 ? k.i32 : k.i8)};
    Function* keep {least_keep(k, kp)};
    Function* f {k.fn("f", k.vd, {{"s", ps}, {"n", k.i32}, {"q", kp}})};
    const Expr* rr {least_rr(k, f, 0, 1, 0)};
    const Expr* rest {k.gt(least_fx(k, f, 1), least_n(k, "1"))};
    if (members != 2)
    {
        rest = k.land(rest, k.b.atom(AtomKind::Reads, least_fx(k, f, 2), 1, k.at()));
    }
    k.req(f, k.land(rr, rest));
    Var* i {k.local(f, "i", k.i32)};
    const Var* x {nullptr};
    std::vector<const Stmt*> st {
        k.es(k.call(keep, {members == 2 ? k.mem(least_at(k, f, 0, "1"), 0) : k.pn(f->param_var(2))}))};
    const std::vector<const Stmt*> body {
        looplst_read(k, f, &x, k.leaf(k.b.elem_addr(k.pn(f->param_var(0)), k.v(i), k.at()), 0))};
    looplst_append(st, looplst_loop(k, i, looplst_param(k, f, 1), body));
    least_smoke_tail(k, st);
    f->body = k.blk(std::move(st));
    k.done(f);
}

// a range over `n` of rows (`int (*a)[3]`) or of matrices (`int (*a)[2][3]`) after a keeping call of one cell
void looplst_deep(Kit& k, bool matrix)
{
    least_count(k, 2U);
    const Type pt {k.ptr(matrix ? e1e2f_mp_matrix(k) : e1e2e_row(k))};
    Function* keep {least_keep(k, k.ptr(k.i32))};
    Function* f {k.fn("f", k.vd, {{"a", pt}, {"n", k.i32}})};
    k.req(f, k.land(least_rr(k, f, 0, 1, 0), k.gt(least_fx(k, f, 1), least_n(k, "1"))));
    Var* i {k.local(f, "i", k.i32)};
    const Var* x {nullptr};
    const auto cell = [&](const Expr* row)
    {
        const Expr* r {matrix ? k.b.elem_addr(row, least_n(k, "1"), k.at()) : row};
        return k.b.elem_addr(r, least_n(k, "2"), k.at());
    };
    std::vector<const Stmt*> st {k.es(k.call(keep, {cell(least_at(k, f, 0, "1"))}))};
    const std::vector<const Stmt*> body {
        looplst_read(k, f, &x, k.deref(cell(k.b.elem_addr(k.pn(f->param_var(0)), k.v(i), k.at()))))};
    looplst_append(st, looplst_loop(k, i, looplst_param(k, f, 1), body));
    least_smoke_tail(k, st);
    f->body = k.blk(std::move(st));
    k.done(f);
}

// `calloc` of one structure `SA { int a[3]; }` into a local pointer, freed at the end; `give`: a callee consumes a slot of the array member first, `uneven` only: a share of a parameter's
// cell is kept (another field where `q_char`)
void looplst_heap(Kit& k, bool give, bool q_char, bool with_range, bool with_parts = false, bool two_blocks = false)
{
    const StructType* SA {k.strukt("SA", {{"a", k.prog.array_of(k.i32, 3U)}})};
    const Type sp {k.ptr(k.st(SA))};
    const Type qp {k.ptr(q_char ? k.i8 : k.i32)};
    Function* m {part_d_alloc_view(k, "calloc", k.st(SA), true)};
    Function* fr {k.fn("free", k.vd, {{"ptr", sp}})};
    fr->params[0U].init = InitMarker::RefToUninit;
    k.trusted(fr,
              std::string("vlibc: free ends the allocation; typed view: one ") + k.st(SA).str() + ", decision 0047");
    k.req(fr,
          k.lor(k.eq(least_fx(k, fr, 0), k.nul(sp)), k.b.atom(AtomKind::OwnsBlock, least_fx(k, fr, 0), -1, k.at())));
    fr->deallocates = true;
    k.done(fr);
    Function* keep {least_keep(k, qp)};
    Function* take {k.fn("take", k.vd, {{"x", k.ptr(k.i32)}})};
    k.req(take, k.b.atom(AtomKind::Owns, least_fx(k, take, 0), 0, k.at()));
    take->body = k.blk({});
    k.done(take);
    std::vector<Kit::P> params {{"q", qp}};
    if (with_range)
    {
        params.push_back({"r", k.ptr(k.i32)});
        params.push_back({"m", k.i32});
    }
    if (with_parts)
    {
        params.push_back({"r", sp});
    }
    Function* f {k.fn("f", k.vd, params)};
    const Expr* pre {k.b.atom(AtomKind::Reads, least_fx(k, f, 0), 0, k.at())};
    if (with_range)
    {
        pre = k.land(pre, k.land(least_rr(k, f, 1, 2, 1), k.gt(least_fx(k, f, 2), least_n(k, "1"))));
    }
    if (with_parts)
    {
        pre = k.land(pre, k.b.atom(AtomKind::Reads, least_fx(k, f, 1), 1, k.at()));
    }
    k.req(f, pre);
    Var* p {k.local(f, "p", sp)};
    Var* i {k.local(f, "i", k.i32)};
    // a second block of the same type, whose array part the loop reads too
    Var* p2 {two_blocks ? k.local(f, "p2", sp) : nullptr};
    const Var* x {nullptr};
    const auto elem = [&](const Expr* index)
    {
        return k.b.elem_addr(k.mem(k.pn(p), 0), index, k.at());
    };
    std::vector<const Stmt*> in {k.es(k.call(keep, {k.pn(f->param_var(0))}))};
    if (give)
    {
        in.push_back(k.es(k.call(take, {elem(least_n(k, "2"))})));
    }
    std::vector<const Stmt*> body {looplst_read(k, f, &x, k.deref(elem(k.v(i))))};
    if (with_range)
    {
        const Var* y {nullptr};
        body.push_back(looplst_read(k, f, &y, k.deref(k.b.elem_addr(k.pn(f->param_var(1)), k.v(i), k.at()))));
    }
    if (with_parts)
    {
        const Var* y {nullptr};
        body.push_back(looplst_read(k, f, &y, k.deref(k.b.elem_addr(k.mem(k.pn(f->param_var(1)), 0), k.v(i), k.at()))));
    }
    if (two_blocks)
    {
        const Var* y {nullptr};
        body.push_back(looplst_read(k, f, &y, k.deref(k.b.elem_addr(k.mem(k.pn(p2), 0), k.v(i), k.at()))));
    }
    const Stmt* loop {nullptr};
    looplst_append(in, looplst_loop(k, i, looplst_lit(k, "2"), body, &loop));
    in.push_back(k.es(k.call(fr, {k.pn(p)})));
    if (two_blocks)
    {
        in.push_back(k.es(k.call(fr, {k.pn(p2)})));
    }
    least_smoke_tail(k, in);
    if (two_blocks)
    {
        // where the second allocation fails, the first block is freed
        const Stmt* second {k.iff(k.ne(k.pn(p2), k.nul(sp)), k.blk(in), k.blk({k.es(k.call(fr, {k.pn(p)}))}))};
        f->body = k.blk(
            {k.decl(p, k.call(m, {})), k.iff(k.ne(k.pn(p), k.nul(sp)), k.blk({k.decl(p2, k.call(m, {})), second}))});
    }
    else
    {
        f->body = k.blk({k.decl(p, k.call(m, {})), k.iff(k.ne(k.pn(p), k.nul(sp)), k.blk(in))});
    }
    k.done(f);
    if (give)
    {
        // the slot given away whole: the part keeps the first slot's amount, and the loop's entry row of that amount fails as on the base
        k.fail_only("permission", loop->loc, 2U, 0U, "this loop begins without the permission to `p->a`");
    }
}

// a counted `malloc` of three ints, the whole-block part (its count is `len(block_of(q))`, no literal): it keeps the first slot
void looplst_whole_block(Kit& k)
{
    least_count(k, 0U);
    const Type ip {k.ptr(k.i32)};
    const Type cp {k.ptr(k.i8)};
    Function* m {heap_alloc_counted_view(k, "malloc", k.i32)};
    Function* fr {heap_free_array_view(k, k.i32)};
    Function* keep {least_keep(k, cp)};
    Function* f {k.fn("f", k.vd, {{"c", cp}})};
    k.req(f, k.b.atom(AtomKind::Reads, least_fx(k, f, 0), 0, k.at()));
    Var* q {k.local(f, "q", ip)};
    Var* i {k.local(f, "i", k.i32)};
    const Var* x {nullptr};
    const auto at = [&](const Expr* index)
    {
        return k.b.elem_addr(k.pn(q), index, k.at());
    };
    std::vector<const Stmt*> in {
        k.es(k.call(keep, {k.pn(f->param_var(0))})), k.store(at(least_n(k, "0")), least_n(k, "1")),
        k.store(at(least_n(k, "1")), least_n(k, "2")), k.store(at(least_n(k, "2")), least_n(k, "3"))};
    looplst_append(in, looplst_loop(k, i, looplst_lit(k, "3"), {looplst_read(k, f, &x, k.deref(at(k.v(i))))}));
    in.push_back(k.es(k.call(fr, {k.pn(q)})));
    least_smoke_tail(k, in);
    f->body = k.blk({k.decl(q, k.call(m, {least_n(k, "3")})), k.iff(k.ne(k.pn(q), k.nul(ip)), k.blk(in))});
    k.done(f);
}

// int f(int *p, int n, char *c) requires(reads_range(p, n) && reads(*c) && n > 1) ensures(reads_range(p, n)) { for: if (p[i] == 7) return 1; ... keep_slot(c); return 0; }
void looplst_before_call(Kit& k)
{
    least_count(k, 2U);
    const Type ip {k.ptr(k.i32)};
    const Type cp {k.ptr(k.i8)};
    Function* keep {least_keep(k, cp)};
    Function* f {k.fn("f", k.i32, {{"p", ip}, {"n", k.i32}, {"c", cp}})};
    k.req(f, k.land(least_rr(k, f, 0, 1, 0), k.land(k.b.atom(AtomKind::Reads, least_fx(k, f, 2), 1, k.at()),
                                                    k.gt(least_fx(k, f, 1), least_n(k, "1")))));
    k.ens(f, least_rr(k, f, 0, 1, 0));
    Var* i {k.local(f, "i", k.i32)};
    const Expr* element {k.deref(k.b.elem_addr(k.pn(f->param_var(0)), k.v(i), k.at()))};
    std::vector<const Stmt*> body {k.iff(k.eq(element, least_n(k, "7")), k.blk({k.ret(least_n(k, "1"))}))};
    std::vector<const Stmt*> st {looplst_loop(k, i, looplst_param(k, f, 1), body)};
    st.push_back(k.es(k.call(keep, {k.pn(f->param_var(2))})));
    least_smoke_tail(k, st);
    st.push_back(k.ret(least_n(k, "0")));
    f->body = k.blk(std::move(st));
    k.done(f);
}

// the time rule's shapes keep the base's text: `two_ranges` holds two read ranges of the field, `cell` one range beside a `reads` cell of it, `table` a `const` global array of it
void looplst_time_rule(Kit& k, bool two_ranges, bool cell, bool table)
{
    least_count(k, 0U);
    const Type ip {k.ptr(k.i32)};
    const Type cp {k.ptr(k.i8)};
    Function* keep {least_keep(k, cp)};
    Global* g {nullptr};
    if (table)
    {
        g = k.prog.add_global("K", k.prog.array_of(k.i32, 4U), k.at(), nullptr);
        for (const char* v : {"1", "2"})
        {
            GlobalLeaf l;
            l.kind = GlobalInit::Value;
            l.value = v;
            l.init = k.num(k.i32, v);
            g->elems.push_back(l);
        }
        g->rest = ArrayRest::Zero;
        g->read_only = true;
    }
    Function* f {k.fn("f", k.vd, {{"p", ip}, {"n", k.i32}, {"c", cp}, {"q", ip}, {"m", k.i32}})};
    const Expr* pre {k.land(least_rr(k, f, 0, 1, 0), k.land(k.b.atom(AtomKind::Reads, least_fx(k, f, 2), 1, k.at()),
                                                            k.gt(least_fx(k, f, 1), least_n(k, "1"))))};
    if (two_ranges)
    {
        pre = k.land(pre, least_rr(k, f, 3, 4, 2));
    }
    if (cell)
    {
        pre = k.land(pre, k.b.atom(AtomKind::Reads, least_fx(k, f, 3), 2, k.at()));
    }
    k.req(f, pre);
    Var* i {k.local(f, "i", k.i32)};
    const Var* x {nullptr};
    std::vector<const Stmt*> st {k.es(k.call(keep, {k.pn(f->param_var(2))}))};
    std::vector<const Stmt*> body {
        looplst_read(k, f, &x, k.deref(k.b.elem_addr(k.pn(f->param_var(0)), k.v(i), k.at())))};
    if (table)
    {
        const Var* y {nullptr};
        body.push_back(
            looplst_read(k, f, &y, k.deref(k.b.elem_addr(k.b.global_addr(g, k.at()), least_n(k, "1"), k.at()))));
    }
    looplst_append(st, looplst_loop(k, i, looplst_param(k, f, 1), body));
    least_smoke_tail(k, st);
    f->body = k.blk(std::move(st));
    k.done(f);
}

// `f(p, n) requires(reads_range(p, n) && n > 3)`: a keeping call on each of the first three slots, then three loops over the range
void looplst_keeps_and_loops(Kit& k)
{
    least_count(k, 0U);
    const Type ip {k.ptr(k.i32)};
    Function* keep {least_keep(k, ip)};
    Function* f {k.fn("f", k.vd, {{"p", ip}, {"n", k.i32}})};
    k.req(f, k.land(least_rr(k, f, 0, 1, 0), k.gt(least_fx(k, f, 1), least_n(k, "3"))));
    std::vector<const Stmt*> st;
    for (const char* slot : {"0", "1", "2"})
    {
        st.push_back(k.es(k.call(keep, {least_at(k, f, 0, slot)})));
    }
    const Stmt* first {nullptr};
    for (const char* name : {"i", "j", "m"})
    {
        Var* i {k.local(f, name, k.i32)};
        const Var* x {nullptr};
        const std::vector<const Stmt*> body {
            looplst_read(k, f, &x, k.deref(k.b.elem_addr(k.pn(f->param_var(0)), k.v(i), k.at())))};
        const Stmt* loop {nullptr};
        looplst_append(st, looplst_loop(k, i, looplst_param(k, f, 1), body, &loop));
        first = first == nullptr ? loop : first;
    }
    f->body = k.blk(std::move(st));
    k.done(f);
    // without the statement the first loop's entry row asks for the whole amount at every slot and fails as on the base
    k.fail_only("permission", first->loc, 2U, 0U,
                "this loop begins without the permission to every element of `p[0..n)`");
}

// `f(p, n, q, c) requires(reads_range(p, n) && owns_range(q, n) && reads(*c) && n > 1)`: `keep_slot(c)` (a `char`), then a loop that writes `q[i] = p[i]`
void looplst_owned_beside(Kit& k)
{
    least_count(k, 0U);
    const Type ip {k.ptr(k.i32)};
    const Type cp {k.ptr(k.i8)};
    Function* keep {least_keep(k, cp)};
    Function* f {k.fn("f", k.vd, {{"p", ip}, {"n", k.i32}, {"q", ip}, {"c", cp}})};
    k.req(f, k.land(k.land(least_rr(k, f, 0, 1, 0),
                           k.b.range_atom(AtomKind::OwnsRange, least_fx(k, f, 2), least_fx(k, f, 1), 1, k.at())),
                    k.land(k.b.atom(AtomKind::Reads, least_fx(k, f, 3), 2, k.at()),
                           k.gt(least_fx(k, f, 1), least_n(k, "1")))));
    Var* i {k.local(f, "i", k.i32)};
    const Var* x {nullptr};
    const std::vector<const Stmt*> body {
        looplst_read(k, f, &x, k.deref(k.b.elem_addr(k.pn(f->param_var(0)), k.v(i), k.at()))),
        k.store(k.b.elem_addr(k.pn(f->param_var(2)), k.v(i), k.at()), k.v(x))};
    std::vector<const Stmt*> st {k.es(k.call(keep, {k.pn(f->param_var(3))}))};
    looplst_append(st, looplst_loop(k, i, looplst_param(k, f, 1), body));
    f->body = k.blk(std::move(st));
    k.done(f);
}

void define_looplst_cases()
{
    least_case(
        "looplst_scalars",
        "a loop over reads_range(p, n) after keep_slot(&p[1]): the place takes the least of each field (two statements) as kr_0__0, and it verifies",
        [](Kit& k)
        {
            looplst_scalars(k, true, false);
        });
    lc("looplst_scalars_wrong_check_fail", "the same with check(i == 0) behind the loop: the check fails",
       [](Kit& k)
       {
           looplst_scalars(k, true, true);
       });
    lc("looplst_no_keeping_call", "the same without the keeping call: the base's text, no statement",
       [](Kit& k)
       {
           looplst_scalars(k, false, false);
       });
    least_case(
        "looplst_offset_compound",
        "reads_range(p + j, n - 1): the offset is the formal and the compound count is bound to a local `kb__<n>` for the statement",
        [](Kit& k)
        {
            least_count(k, 2U);
            k.text_checks.push_back(
                [](const std::string& t) -> std::string
                {
                    return t.find("kb__0 := ") != std::string::npos ? std::string {}
                                                                    : std::string {"no `kb__0` binding"};
                });
            const Type ip {k.ptr(k.i32)};
            Function* keep {least_keep(k, ip)};
            Function* f {k.fn("f", k.vd, {{"p", ip}, {"n", k.i32}, {"j", k.i32}})};
            const Expr* rr {k.b.range_atom(AtomKind::ReadsRange, least_fx(k, f, 0),
                                           k.sub(least_fx(k, f, 1), least_n(k, "1")), 0, k.at(), least_fx(k, f, 2))};
            k.req(f, k.land(k.land(k.range(least_fx(k, f, 1), k.i32, "3", "100"),
                                   k.range(least_fx(k, f, 2), k.i32, "0", "100")),
                            rr));
            Var* i {k.local(f, "i", k.i32)};
            const Var* x {nullptr};
            std::vector<const Stmt*> st {
                k.es(k.call(keep, {k.b.elem_addr(k.pn(f->param_var(0)), k.add(k.pv(f, 2), least_n(k, "1")), k.at())}))};
            const std::vector<const Stmt*> body {looplst_read(
                k, f, &x, k.deref(k.b.elem_addr(k.pn(f->param_var(0)), k.add(k.pv(f, 2), k.v(i)), k.at())))};
            looplst_append(st, looplst_loop(
                                   k, i,
                                   [&k, f]()
                                   {
                                       return k.sub(k.pv(f, 1), least_n(k, "1"));
                                   },
                                   body));
            least_smoke_tail(k, st);
            f->body = k.blk(std::move(st));
            k.done(f);
        });
    least_case("looplst_struct", "a range over a structure of two ints: a place and two statements for each leaf",
               [](Kit& k)
               {
                   looplst_struct(k, 2);
               });
    lc("looplst_struct_three_members_today",
       "a range over a structure of three ints has three chunks of the field: the base's text, no statement",
       [](Kit& k)
       {
           looplst_struct(k, 3);
       });
    least_case("looplst_rows", "a range over rows: the statement has an inner binder",
               [](Kit& k)
               {
                   looplst_deep(k, false);
               });
    least_case("looplst_matrix", "a range over matrices: the statement has two inner binders",
               [](Kit& k)
               {
                   looplst_deep(k, true);
               });
    least_case(
        "looplst_guarded",
        "n == 0 || reads_range(p, n): the statement stands before the guard's `if`, `kr` is `amt` where the guard is false",
        [](Kit& k)
        {
            least_count(k, 2U);
            const Type ip {k.ptr(k.i32)};
            Function* keep {least_keep(k, ip)};
            Function* f {k.fn("f", k.vd, {{"p", ip}, {"n", k.i32}})};
            k.req(f, k.land(k.lor(k.eq(least_fx(k, f, 1), least_n(k, "0")), least_rr(k, f, 0, 1, 0)),
                            k.gt(least_fx(k, f, 1), least_n(k, "1"))));
            Var* i {k.local(f, "i", k.i32)};
            const Var* x {nullptr};
            std::vector<const Stmt*> st {k.es(k.call(keep, {least_at(k, f, 0, "1")}))};
            const std::vector<const Stmt*> body {
                looplst_read(k, f, &x, k.deref(k.b.elem_addr(k.pn(f->param_var(0)), k.v(i), k.at())))};
            looplst_append(st, looplst_loop(k, i, looplst_param(k, f, 1), body));
            least_smoke_tail(k, st);
            f->body = k.blk(std::move(st));
            k.done(f);
        });
    least_case(
        "looplst_string",
        "a string atom with strlen(s) > 1: the count of the statement is the ghost length plus one, bound to a `kb__<n>`",
        [](Kit& k)
        {
            least_count(k, 2U);
            const Type cp {k.ptr(k.i8)};
            Function* keep {least_keep(k, cp)};
            Function* f {k.fn("f", k.vd, {{"s", cp}})};
            k.req(f, k.land(k.b.string_atom(AtomKind::ReadsRange, least_fx(k, f, 0), k.u64, 0, k.at()),
                            k.gt(k.b.str_len(least_fx(k, f, 0), k.u64, k.at()), k.num(k.u64, "1"))));
            Var* i {k.local(f, "i", k.i32)};
            const Var* x {nullptr};
            std::vector<const Stmt*> st {k.es(k.call(keep, {least_at(k, f, 0, "1")}))};
            const std::vector<const Stmt*> body {
                looplst_read(k, f, &x, k.deref(k.b.elem_addr(k.pn(f->param_var(0)), k.v(i), k.at())))};
            looplst_append(st, looplst_loop(k, i, looplst_lit(k, "2"), body));
            least_smoke_tail(k, st);
            f->body = k.blk(std::move(st));
            k.done(f);
        });
    least_case(
        "looplst_array_parts",
        "struct B { int a[3]; int b[3]; } under reads(*s): the two array parts take their own kr, and each part's marked rows add the other's (the sum form, no divisor)",
        [](Kit& k)
        {
            least_count(k, 4U);
            k.text_checks.push_back(
                [](const std::string& t) -> std::string
                {
                    std::istringstream in(t);
                    std::string l;
                    while (std::getline(in, l))
                    {
                        if (l.find("assert forall") != std::string::npos && l.find("kr_0__0") != std::string::npos &&
                            l.find("kr_1__0") != std::string::npos)
                        {
                            return std::string {};
                        }
                    }
                    return "no marked row adds the other part's kr";
                });
            StructType* B {k.strukt("B", {{"a", k.prog.array_of(k.i32, 3U)}, {"b", k.prog.array_of(k.i32, 3U)}})};
            const Type pb {k.ptr(k.st(B))};
            Function* keep {least_keep(k, k.ptr(k.i32))};
            Function* f {k.fn("f", k.vd, {{"s", pb}})};
            k.req(f, k.b.atom(AtomKind::Reads, least_fx(k, f, 0), 0, k.at()));
            Var* i {k.local(f, "i", k.i32)};
            const Var* x {nullptr};
            const Var* y {nullptr};
            const auto elem = [&](int m, const Expr* index)
            {
                return k.b.elem_addr(k.mem(k.pn(f->param_var(0)), m), index, k.at());
            };
            std::vector<const Stmt*> st {k.es(k.call(keep, {elem(0, least_n(k, "1"))}))};
            const std::vector<const Stmt*> body {looplst_read(k, f, &x, k.deref(elem(0, k.v(i)))),
                                                 looplst_read(k, f, &y, k.deref(elem(1, k.v(i))))};
            looplst_append(st, looplst_loop(k, i, looplst_lit(k, "3"), body));
            least_smoke_tail(k, st);
            f->body = k.blk(std::move(st));
            k.done(f);
        });
    least_case("looplst_nested",
               "an inner loop after a keeping call inside an outer one: each loop has its own statements and names",
               [](Kit& k)
               {
                   least_count(k, 4U);
                   const Type ip {k.ptr(k.i32)};
                   Function* keep {least_keep(k, ip)};
                   Function* f {k.fn("f", k.vd, {{"p", ip}, {"n", k.i32}})};
                   k.req(f, k.land(least_rr(k, f, 0, 1, 0), k.gt(least_fx(k, f, 1), least_n(k, "1"))));
                   Var* i {k.local(f, "i", k.i32)};
                   Var* j {k.local(f, "j", k.i32)};
                   const Var* x {nullptr};
                   std::vector<const Stmt*> st {k.es(k.call(keep, {least_at(k, f, 0, "1")}))};
                   const std::vector<const Stmt*> inner {looplst_loop(
                       k, j, looplst_param(k, f, 1),
                       {looplst_read(k, f, &x, k.deref(k.b.elem_addr(k.pn(f->param_var(0)), k.v(j), k.at())))})};
                   looplst_append(st, looplst_loop(k, i, looplst_param(k, f, 1), inner));
                   least_smoke_tail(k, st);
                   f->body = k.blk(std::move(st));
                   k.done(f);
               });
    least_case("looplst_before_call",
               "a loop with a `return` inside before the keeping call (of a `char`): it verifies, as on the base",
               [](Kit& k)
               {
                   looplst_before_call(k);
               });
    least_case(
        "looplst_heap_part",
        "an array member of a block from calloc, a share of another cell kept: the part takes the least over its three slots, `kv` and `kd` each one binding",
        [](Kit& k)
        {
            least_count(k, 2U);
            looplst_heap(k, false, false, false);
        });
    lc("looplst_heap_part_given_fail",
       "a slot of the part given away whole: the least is none, the part keeps the first slot's amount and the loop fails with `permission` as on the base",
       [](Kit& k)
       {
           looplst_heap(k, true, false, false);
       });
    lc("looplst_heap_part_beside_range_today",
       "a heap array part beside a read range of its field: the base's text for both, no statement",
       [](Kit& k)
       {
           least_count(k, 0U);
           looplst_heap(k, false, true, true);
       });
    lc("looplst_heap_part_beside_parts_today",
       "a heap array part beside the array part of a `reads` structure of its field (a read range): the base's text for both, no statement",
       [](Kit& k)
       {
           least_count(k, 0U);
           looplst_heap(k, false, true, false, true);
       });
    lc("looplst_heap_two_blocks_today",
       "heap array parts of one field from two blocks: the base's text for both, no statement",
       [](Kit& k)
       {
           least_count(k, 0U);
           looplst_heap(k, false, true, false, false, true);
       });
    least_case("looplst_whole_block", "the whole block of a counted allocation: no literal count, the first slot stays",
               [](Kit& k)
               {
                   looplst_whole_block(k);
               });
    lc("looplst_two_ranges_today", "two read ranges of the field: the base's text, no statement",
       [](Kit& k)
       {
           looplst_time_rule(k, true, false, false);
       });
    lc("looplst_range_cell_today", "a read range beside one reads cell of the field: the base's text, no statement",
       [](Kit& k)
       {
           looplst_time_rule(k, false, true, false);
       });
    lc("looplst_three_keeps_three_loops_today",
       "three keeping calls and three loops over one range, the product over its bound: the base's text, no statement, and the first loop fails with `permission` as on the base",
       [](Kit& k)
       {
           looplst_keeps_and_loops(k);
       });
    lc("looplst_beside_owned_range_today",
       "a read range beside an owned range of its field, which the loop writes: the base's text, no statement",
       [](Kit& k)
       {
           looplst_owned_beside(k);
       });
    lc("looplst_const_table_today",
       "a const global array of the field beside the range, which the function holds: the base's text, no statement",
       [](Kit& k)
       {
           looplst_time_rule(k, false, false, true);
       });
}

} // namespace
