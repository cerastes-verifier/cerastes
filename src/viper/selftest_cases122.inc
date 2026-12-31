// (included by selftest.cpp) S20 session 1, record 0085 item 6: the elements of a named array of structures below a growing index keep their values through a loop.  `loop_below_*`
// are the programs: a case that verifies, the two wrong twins, the shapes the rule does not take (each fails at its `check` and nowhere else) and the nested loops.
namespace {

// `struct P { int x; int y; }`
StructType* lb_pair(Kit& k)
{
    return k.strukt("P", {{"x", k.i32}, {"y", k.i32}});
}

struct LoopBelow
{
    Function* f {nullptr};
    Var* v {nullptr};
    std::vector<const Stmt*> body;
};

// `struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};`
LoopBelow lb_start(Kit& k)
{
    StructType* S {lb_pair(k)};
    LoopBelow b;
    b.f = k.fn("tail", k.vd);
    b.v = b.f->new_local("v", k.prog.array_of(k.st(S), 3U), k.at());
    b.f->mark_address_taken(b.v);
    b.body.push_back(k.decl(b.v, nullptr));
    const char* const ys[] {"2", "4", "6"};
    for (int e {0}; e < 3; ++e)
    {
        const Expr* at {k.b.elem_addr(k.addr(b.v), k.num(k.i32, std::to_string(e)), k.at())};
        b.body.push_back(k.lstore(at, 0, k.num(k.i32, "0")));
        b.body.push_back(k.lstore(at, 1, k.num(k.i32, ys[e])));
    }
    return b;
}
// `v[i].x = n;`
const Stmt* lb_set(Kit& k, const LoopBelow& b, const Expr* i, const char* n)
{
    return k.lstore(k.b.elem_addr(k.addr(b.v), i, k.at()), 0, k.num(k.i32, n));
}
// `check(v[e].x == n);`, which fails where `fails`
void lb_check(Kit& k, LoopBelow& b, const char* e, const char* n, bool fails)
{
    const Stmt* c {k.chk(k.eq(k.leaf(k.b.elem_addr(k.addr(b.v), k.num(k.i32, e), k.at()), 0), k.num(k.i32, n)))};
    if (fails)
    {
        k.fail("check", c->loc);
    }
    b.body.push_back(c);
}
void lb_end(Kit& k, LoopBelow& b)
{
    b.body.push_back(k.ret(nullptr));
    b.f->body = k.blkc(std::move(b.body));
    k.done(b.f);
}
// `lo <= i && i <= hi`
Clause lb_bounds(Kit& k, const Var* i, const char* lo, const char* hi)
{
    return k.cl(k.range(k.v(i), i->type, lo, hi));
}
// `int i = n;`
Var* lb_int(Kit& k, LoopBelow& b, const char* name, Type t, const char* n)
{
    Var* i {k.local(b.f, name, t)};
    b.body.push_back(k.decl(i, k.num(t, n)));
    return i;
}
// The text holds no `li_` ghost: the rule gave the loop nothing
void lb_no_ghost(Kit& k)
{
    k.text_checks.push_back(
        [](const std::string& t) -> std::string
        {
            return t.find("li_") == std::string::npos ? "" : "a loop of a shape item 6 does not take has the ghost";
        });
}

// `int i = first; while (i < 3) { v[i].x = 5; i++; } check(v[at].x == n);`
void lb_simple(Kit& k, Type t, const char* first, const char* at, const char* n, bool fails)
{
    LoopBelow b {lb_start(k)};
    Var* i {lb_int(k, b, "i", t, first)};
    b.body.push_back(k.loop(k.lt(k.v(i), k.num(t, "3")), {lb_bounds(k, i, first, "3")},
                            {k.cl(k.sub(k.num(t, "3"), k.v(i)))}, k.blk({lb_set(k, b, k.v(i), "5"), k.incS(i)}),
                            nullptr, LoopForm::While, k.jid()));
    lb_check(k, b, at, n, fails);
    lb_end(k, b);
}

// A right program whose loop takes no rule-D conjunct: `v[0].x` is never written, and the `check` fails
void lb_refused(Kit& k, int shape)
{
    LoopBelow b {lb_start(k)};
    Var* n {lb_int(k, b, "n", k.i32, "0")};
    Var* i {shape == 2 ? nullptr : lb_int(k, b, "i", k.i32, "1")};
    Var* q {nullptr};
    if (shape == 3)
    {
        b.f->mark_address_taken(i);
        q = k.local(b.f, "q", k.ptr(k.i32));
        b.body.push_back(k.decl(q, k.addr(i)));
    }
    std::vector<const Stmt*> loop;
    std::vector<Clause> inv {lb_bounds(k, n, "0", "2")};
    switch (shape)
    {
        case 0: // assigned twice: `if (i == 1) v[i].x = 5; i = 0;`
            inv.push_back(lb_bounds(k, i, "0", "1"));
            loop.push_back(k.iff(k.eq(k.v(i), k.num(k.i32, "1")), k.blk({lb_set(k, b, k.v(i), "5")})));
            loop.push_back(k.asg(i, k.num(k.i32, "0")));
            break;
        case 1: // decreasing: `if (i > 0) { v[i].x = 5; i = i - 1; }`
            inv.push_back(lb_bounds(k, i, "0", "1"));
            loop.push_back(k.iff(k.gt(k.v(i), k.num(k.i32, "0")),
                                 k.blk({lb_set(k, b, k.v(i), "5"), k.asg(i, k.sub(k.v(i), k.num(k.i32, "1")))})));
            break;
        case 2: // declared in the loop: `int i = 1 + n; v[i].x = 5;`
            i = k.local(b.f, "i", k.i32);
            loop.push_back(k.decl(i, k.add(k.num(k.i32, "1"), k.v(n))));
            loop.push_back(lb_set(k, b, k.v(i), "5"));
            break;
        case 3: // address-taken: `if (i == 1) v[i].x = 5;`
            inv.push_back(k.cl(k.eq(k.v(i), k.num(k.i32, "1"))));
            loop.push_back(k.iff(k.eq(k.v(i), k.num(k.i32, "1")), k.blk({lb_set(k, b, k.v(i), "5")})));
            break;
        case 4: // a second store at another index: `v[i].x = 5; v[j].x = 7;` with `j == 1`
        {
            Var* j {lb_int(k, b, "j", k.i32, "1")};
            inv.push_back(lb_bounds(k, i, "1", "3"));
            inv.push_back(lb_bounds(k, j, "1", "1"));
            loop.push_back(k.iff(k.lt(k.v(i), k.num(k.i32, "3")),
                                 k.blk({lb_set(k, b, k.v(i), "5"), lb_set(k, b, k.v(j), "7"), k.incS(i)})));
            break;
        }
        default: // a call that owns the leaf: `set7(&v[1].x);`
        {
            Function* g {k.fn("set7", k.vd, {{"p", k.ptr(k.i32)}})};
            k.req(g, k.b.atom(AtomKind::Owns, k.F(g, 0), 0, k.at()));
            k.ens(g, k.b.atom(AtomKind::Owns, k.F(g, 0), 0, k.at()));
            k.trusted(g);
            k.done(g);
            inv.push_back(lb_bounds(k, i, "1", "3"));
            loop.push_back(
                k.iff(k.lt(k.v(i), k.num(k.i32, "3")),
                      k.blk({lb_set(k, b, k.v(i), "5"),
                             k.es(k.call(g, {k.mem(k.b.elem_addr(k.addr(b.v), k.num(k.i32, "1"), k.at()), 0)})),
                             k.incS(i)})));
            break;
        }
    }
    loop.push_back(k.incS(n));
    b.body.push_back(k.loop(k.lt(k.v(n), k.num(k.i32, "2")), inv, {k.cl(k.sub(k.num(k.i32, "2"), k.v(n)))},
                            k.blk(std::move(loop)), nullptr, LoopForm::While, k.jid()));
    lb_check(k, b, "0", "0", true);
    lb_end(k, b);
    lb_no_ghost(k);
}

// `int i = 1; while (i < 2) { v[i].x = 5; v[e] = (struct P){7, 8}; i++; } check(v[0].x == 0);`, `e` being `i` or, where `other`, the constant 2
void lb_whole(Kit& k, bool other)
{
    LoopBelow b {lb_start(k)};
    const StructType* S {b.v->type.element->struct_type};
    Var* i {lb_int(k, b, "i", k.i32, "1")};
    const Expr* e {other ? k.num(k.i32, "2") : k.v(i)};
    const Stmt* whole {k.store(k.b.elem_addr(k.addr(b.v), e, k.at()),
                               k.b.aggregate(k.st(S), {k.num(k.i32, "7"), k.num(k.i32, "8")}, k.at()))};
    b.body.push_back(k.loop(k.lt(k.v(i), k.num(k.i32, "2")), {lb_bounds(k, i, "1", "2")},
                            {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))},
                            k.blk({lb_set(k, b, k.v(i), "5"), whole, k.incS(i)}), nullptr, LoopForm::While, k.jid()));
    lb_check(k, b, "0", "0", other);
    lb_end(k, b);
    if (other)
    {
        lb_no_ghost(k);
    }
}

// Nested loops, `v[0].x` never written.  Shape 0: the inner loop assigns `i` and does not touch `v`.  Shape 1: the inner loop stores `v[i].x` and does not assign `i`.  Shape 2: the inner
// loop does both.
void lb_nested(Kit& k, int shape)
{
    LoopBelow b {lb_start(k)};
    Var* i {lb_int(k, b, "i", k.i32, "1")};
    Var* n {lb_int(k, b, "n", k.i32, "0")};
    Var* j {lb_int(k, b, "j", k.i32, "0")};
    std::vector<const Stmt*> outer;
    const Expr* small {k.lt(k.v(i), k.num(k.i32, "3"))};
    if (shape == 0 || shape == 3)
    {
        outer.push_back(k.iff(small, k.blk({lb_set(k, b, k.v(i), "5")})));
    }
    outer.push_back(k.asg(j, k.num(k.i32, "0")));
    std::vector<const Stmt*> inner;
    if (shape == 0 || shape == 3)
    {
        inner.push_back(k.iff(k.lt(k.v(i), k.num(k.i32, "3")), k.blk({k.incS(i)})));
    }
    else
    {
        inner.push_back(k.iff(k.lt(k.v(i), k.num(k.i32, "3")),
                              k.blk(shape == 1 ? std::vector<const Stmt*> {lb_set(k, b, k.v(i), "5")}
                                               : std::vector<const Stmt*> {lb_set(k, b, k.v(i), "5"), k.incS(i)})));
    }
    inner.push_back(k.incS(j));
    // shape 3: a third loop holds the increment of shape 0, so that the loop between only holds a loop
    if (shape == 3)
    {
        Var* m {lb_int(k, b, "m", k.i32, "0")};
        std::vector<const Stmt*> third {k.iff(k.lt(k.v(i), k.num(k.i32, "3")), k.blk({k.incS(i)})), k.incS(m)};
        inner = {k.asg(m, k.num(k.i32, "0")),
                 k.loop(k.lt(k.v(m), k.num(k.i32, "1")), {lb_bounds(k, m, "0", "1"), lb_bounds(k, i, "1", "3")},
                        {k.cl(k.sub(k.num(k.i32, "1"), k.v(m)))}, k.blk(std::move(third)), nullptr, LoopForm::While,
                        k.jid()),
                 k.incS(j)};
    }
    outer.push_back(k.loop(k.lt(k.v(j), k.num(k.i32, "2")), {lb_bounds(k, j, "0", "2"), lb_bounds(k, i, "1", "3")},
                           {k.cl(k.sub(k.num(k.i32, "2"), k.v(j)))}, k.blk(std::move(inner)), nullptr, LoopForm::While,
                           k.jid()));
    if (shape == 1)
    {
        outer.push_back(k.iff(k.lt(k.v(i), k.num(k.i32, "3")), k.blk({k.incS(i)})));
    }
    outer.push_back(k.incS(n));
    b.body.push_back(k.loop(k.lt(k.v(n), k.num(k.i32, "2")), {lb_bounds(k, n, "0", "2"), lb_bounds(k, i, "1", "3")},
                            {k.cl(k.sub(k.num(k.i32, "2"), k.v(n)))}, k.blk(std::move(outer)), nullptr, LoopForm::While,
                            k.jid()));
    lb_check(k, b, "0", "0", false);
    lb_end(k, b);
}

// `check(v[e].y == n);`, the leaf that no store of these loops reaches unless stated
void lb_check_y(Kit& k, LoopBelow& b, const char* e, const char* n)
{
    b.body.push_back(k.chk(k.eq(k.leaf(k.b.elem_addr(k.addr(b.v), k.num(k.i32, e), k.at()), 1), k.num(k.i32, n))));
}

// `int j = 1, n = 0, i = 0; while (n < 2) { if (j < 3) v[j].y = 9; i = 0; while (i < 2) { v[i].x = 5; if (j < 3) j++; i++; } n++; } check(v[0].y == 2);`
void lb_inner_zero(Kit& k)
{
    LoopBelow b {lb_start(k)};
    Var* j {lb_int(k, b, "j", k.i32, "1")};
    Var* n {lb_int(k, b, "n", k.i32, "0")};
    Var* i {lb_int(k, b, "i", k.i32, "0")};
    const auto below3 = [&k](const Var* x)
    {
        return k.lt(k.v(x), k.num(k.i32, "3"));
    };
    const Stmt* set_y {k.lstore(k.b.elem_addr(k.addr(b.v), k.v(j), k.at()), 1, k.num(k.i32, "9"))};
    std::vector<const Stmt*> inner {lb_set(k, b, k.v(i), "5"), k.iff(below3(j), k.blk({k.incS(j)})), k.incS(i)};
    std::vector<const Stmt*> outer {
        k.iff(below3(j), k.blk({set_y})), k.asg(i, k.num(k.i32, "0")),
        k.loop(k.lt(k.v(i), k.num(k.i32, "2")), {lb_bounds(k, i, "0", "2"), lb_bounds(k, j, "1", "3")},
               {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))}, k.blk(std::move(inner)), nullptr, LoopForm::While, k.jid()),
        k.incS(n)};
    b.body.push_back(k.loop(k.lt(k.v(n), k.num(k.i32, "2")), {lb_bounds(k, n, "0", "2"), lb_bounds(k, j, "1", "3")},
                            {k.cl(k.sub(k.num(k.i32, "2"), k.v(n)))}, k.blk(std::move(outer)), nullptr, LoopForm::While,
                            k.jid()));
    lb_check_y(k, b, "0", "2");
    lb_end(k, b);
    k.text_checks.push_back(
        [](const std::string& t) -> std::string
        {
            if (t.find("li_v_j__") == std::string::npos)
            {
                return "the outer loop's ghost is missing";
            }
            return t.find("li_v_i__") == std::string::npos ? "" : "a loop from a written 0 has a ghost";
        });
}

// `int i = 1, n = 0; while (i < 3) { v[i].x = 7; n = 0; while (n < 2) { v[n].x = 5; n++; } i++; } check(v[0].x == 0);`
void lb_inner_below(Kit& k)
{
    LoopBelow b {lb_start(k)};
    Var* i {lb_int(k, b, "i", k.i32, "1")};
    Var* n {lb_int(k, b, "n", k.i32, "0")};
    std::vector<const Stmt*> inner {lb_set(k, b, k.v(n), "5"), k.incS(n)};
    std::vector<const Stmt*> outer {
        lb_set(k, b, k.v(i), "7"), k.asg(n, k.num(k.i32, "0")),
        k.loop(k.lt(k.v(n), k.num(k.i32, "2")), {lb_bounds(k, n, "0", "2"), lb_bounds(k, i, "1", "2")},
               {k.cl(k.sub(k.num(k.i32, "2"), k.v(n)))}, k.blk(std::move(inner)), nullptr, LoopForm::While, k.jid()),
        k.incS(i)};
    b.body.push_back(k.loop(k.lt(k.v(i), k.num(k.i32, "3")), {lb_bounds(k, i, "1", "3")},
                            {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blk(std::move(outer)), nullptr, LoopForm::While,
                            k.jid()));
    lb_check(k, b, "0", "0", true);
    lb_end(k, b);
}

// `int z = 0; int i = z; while (i < 3) { v[i].x = 5; i++; } check(v[0].y == 2);`
void lb_zero_not_written(Kit& k)
{
    LoopBelow b {lb_start(k)};
    Var* z {lb_int(k, b, "z", k.i32, "0")};
    Var* i {k.local(b.f, "i", k.i32)};
    b.body.push_back(k.decl(i, k.v(z)));
    b.body.push_back(k.loop(k.lt(k.v(i), k.num(k.i32, "3")), {lb_bounds(k, i, "0", "3")},
                            {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blk({lb_set(k, b, k.v(i), "5"), k.incS(i)}),
                            nullptr, LoopForm::While, k.jid()));
    lb_check_y(k, b, "0", "2");
    lb_end(k, b);
    k.text_checks.push_back(
        [](const std::string& t) -> std::string
        {
            return t.find("li_v_i__") != std::string::npos ? "" : "a start that is not written as 0 lost the ghost";
        });
}

// `struct Q { int a; int b; int c; int d; long e; }; struct Q v[2] = {{0, 2, 4, 6, 8}, {0, 2, 4, 6, 8}};`
LoopBelow lb_quad(Kit& k)
{
    StructType* S {k.strukt("Q", {{"a", k.i32}, {"b", k.i32}, {"c", k.i32}, {"d", k.i32}, {"e", k.i64}})};
    LoopBelow b;
    b.f = k.fn("tail", k.vd);
    b.v = b.f->new_local("v", k.prog.array_of(k.st(S), 2U), k.at());
    b.f->mark_address_taken(b.v);
    b.body.push_back(k.decl(b.v, nullptr));
    const char* const init[] {"0", "2", "4", "6", "8"};
    for (int e {0}; e < 2; ++e)
    {
        const Expr* at {k.b.elem_addr(k.addr(b.v), k.num(k.i32, std::to_string(e)), k.at())};
        for (int m {0}; m < 5; ++m)
        {
            b.body.push_back(k.lstore(at, m, k.num(m == 4 ? k.i64 : k.i32, init[m])));
        }
    }
    return b;
}
// `v[i].a = 5; v[i].b = 5; ..`, the first `ints` of the `int` leaves, and `v[i].e = 5;` where `with_long`
std::vector<const Stmt*> lb_leaf_stores(Kit& k, const LoopBelow& b, const Var* i, int ints, bool with_long)
{
    std::vector<const Stmt*> out;
    const Expr* at {k.b.elem_addr(k.addr(b.v), k.v(i), k.at())};
    for (int m {0}; m < ints; ++m)
    {
        out.push_back(k.lstore(at, m, k.num(k.i32, "5")));
    }
    if (with_long)
    {
        out.push_back(k.lstore(at, 4, k.num(k.i64, "5")));
    }
    return out;
}
// `check(v[0].<m> == n);`, which fails where `fails`
void lb_check_leaf(Kit& k, LoopBelow& b, int m, const char* n, bool fails)
{
    const Stmt* c {k.chk(
        k.eq(k.leaf(k.b.elem_addr(k.addr(b.v), k.num(k.i32, "0"), k.at()), m), k.num(m == 4 ? k.i64 : k.i32, n)))};
    if (fails)
    {
        k.fail("check", c->loc);
    }
    b.body.push_back(c);
}
// The text holds `rows` element lines (`k < li_..`), each of the field `field` where one is named
void lb_rows(Kit& k, size_t rows, const char* field)
{
    k.text_checks.push_back(
        [rows, field](const std::string& t) -> std::string
        {
            size_t found {0U};
            for (size_t at {t.find("(k < li_")}; at != std::string::npos; at = t.find("(k < li_", at + 1U))
            {
                ++found;
                const std::string line {t.substr(at, t.find('\n', at) - at)};
                if (field != nullptr && line.find(field) == std::string::npos)
                {
                    return "an element line of another field";
                }
            }
            return found == rows ? "" : "the loop has " + std::to_string(found) + " element lines";
        });
}

// `int i = 1; while (i < 2) { v[i].a = 5; ..; i++; }` and the checks of `v[0].e` and `v[0].a`: record 0085 item 6, the cap of question 2267
void lb_capped(Kit& k, int ints, bool with_long)
{
    LoopBelow b {lb_quad(k)};
    Var* i {lb_int(k, b, "i", k.i32, "1")};
    std::vector<const Stmt*> body {lb_leaf_stores(k, b, i, ints, with_long)};
    body.push_back(k.incS(i));
    b.body.push_back(k.loop(k.lt(k.v(i), k.num(k.i32, "2")), {lb_bounds(k, i, "1", "2")},
                            {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))}, k.blk(std::move(body)), nullptr, LoopForm::While,
                            k.jid()));
    if (with_long)
    {
        lb_check_leaf(k, b, 4, "8", false);
    }
    lb_check_leaf(k, b, 0, "0", ints > 3);
    lb_end(k, b);
}

// `int i = 1, n = 0; while (n < 1) { v[0].d = 9; while (i < 2) { four `int` leaves at i; i++; } n++; } check(v[0].a == 0);`: the outer loop stores `d` at `i` through the inner one, so
// neither has a row (were the outer loop's rows of `a`, `b` and `c` kept, the inner loop, which would have none, could not preserve them)
void lb_capped_nest(Kit& k)
{
    LoopBelow b {lb_quad(k)};
    Var* i {lb_int(k, b, "i", k.i32, "1")};
    Var* n {lb_int(k, b, "n", k.i32, "0")};
    std::vector<const Stmt*> inner {lb_leaf_stores(k, b, i, 4, false)};
    inner.push_back(k.incS(i));
    std::vector<const Stmt*> outer {
        k.lstore(k.b.elem_addr(k.addr(b.v), k.num(k.i32, "0"), k.at()), 3, k.num(k.i32, "9")),
        k.loop(k.lt(k.v(i), k.num(k.i32, "2")), {lb_bounds(k, i, "1", "2"), lb_bounds(k, n, "0", "0")},
               {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))}, k.blk(std::move(inner)), nullptr, LoopForm::While, k.jid()),
        k.incS(n)};
    b.body.push_back(k.loop(k.lt(k.v(n), k.num(k.i32, "1")), {lb_bounds(k, n, "0", "1"), lb_bounds(k, i, "1", "2")},
                            {k.cl(k.sub(k.num(k.i32, "1"), k.v(n)))}, k.blk(std::move(outer)), nullptr, LoopForm::While,
                            k.jid()));
    lb_check_leaf(k, b, 0, "0", true);
    lb_end(k, b);
    lb_no_ghost(k);
}

// Two arrays at one index, two `int` leaves each: four leaves of one field, two to an array, and every row stays
void lb_two_arrays(Kit& k)
{
    LoopBelow b {lb_start(k)};
    Var* w {b.f->new_local("w", b.v->type, k.at())};
    b.f->mark_address_taken(w);
    b.body.push_back(k.decl(w, nullptr));
    for (int e {0}; e < 3; ++e)
    {
        const Expr* at {k.b.elem_addr(k.addr(w), k.num(k.i32, std::to_string(e)), k.at())};
        b.body.push_back(k.lstore(at, 0, k.num(k.i32, "0")));
        b.body.push_back(k.lstore(at, 1, k.num(k.i32, "1")));
    }
    Var* i {lb_int(k, b, "i", k.i32, "2")};
    const Expr* in_w {k.b.elem_addr(k.addr(w), k.v(i), k.at())};
    b.body.push_back(k.loop(
        k.lt(k.v(i), k.num(k.i32, "3")), {lb_bounds(k, i, "2", "3")}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
        k.blk({lb_set(k, b, k.v(i), "5"), k.lstore(k.b.elem_addr(k.addr(b.v), k.v(i), k.at()), 1, k.num(k.i32, "5")),
               k.lstore(in_w, 0, k.num(k.i32, "5")), k.lstore(in_w, 1, k.num(k.i32, "5")), k.incS(i)}),
        nullptr, LoopForm::While, k.jid()));
    lb_check(k, b, "0", "0", false);
    b.body.push_back(k.chk(k.eq(k.leaf(k.b.elem_addr(k.addr(w), k.num(k.i32, "0"), k.at()), 1), k.num(k.i32, "1"))));
    lb_end(k, b);
    lb_rows(k, 4U, nullptr);
}

void define_loop_below_cases()
{
    lc("loop_below_pin", "a loop from `i == 1` that stores `v[i].x` keeps `v[0].x` (record 0085 item 6)",
       [](Kit& k)
       {
           lb_simple(k, k.i32, "1", "0", "0", false);
       });
    lc("loop_below_from_zero",
       "the same loop from `i == 0`: nothing is below, no ghost (question 2266), and `v[0].x == 0` fails",
       [](Kit& k)
       {
           lb_simple(k, k.i32, "0", "0", "0", true);
           lb_no_ghost(k);
       });
    lc("loop_below_inner_from_zero",
       "an inner loop from a written 0 has no pair of its own; the outer pair and its line in the inner loop stay",
       [](Kit& k)
       {
           lb_inner_zero(k);
       });
    lc("loop_below_inner_writes_below", "an inner loop writes below the start of the outer index: no conjunct there",
       [](Kit& k)
       {
           lb_inner_below(k);
       });
    lc("loop_below_zero_not_written",
       "a start of 0 that the text does not show (`int z = 0; int i = z;`) keeps the pair",
       [](Kit& k)
       {
           lb_zero_not_written(k);
       });
    lc("loop_below_at_start", "the element at the entry value of `i` is not kept",
       [](Kit& k)
       {
           lb_simple(k, k.i32, "1", "1", "4", true);
       });
    lc("loop_below_unsigned", "an unsigned index (a wrap is an error of its own, record 0022)",
       [](Kit& k)
       {
           lb_simple(k, k.u32, "1", "0", "0", false);
       });
    const auto refused = [](const char* name, const char* doc, int shape)
    {
        lc(name, doc,
           [shape](Kit& k)
           {
               lb_refused(k, shape);
           });
    };
    refused("loop_below_assigned_twice", "an index reassigned in the loop", 0);
    refused("loop_below_decreasing", "a decreasing index", 1);
    refused("loop_below_declared", "an index declared in the loop", 2);
    refused("loop_below_address", "an address-taken index", 3);
    refused("loop_below_two_indexes", "a second store of the leaf at another index", 4);
    refused("loop_below_call", "a call that owns the leaf", 5);
    const auto nested = [](const char* name, const char* doc, int shape)
    {
        lc(name, doc,
           [shape](Kit& k)
           {
               lb_nested(k, shape);
           });
    };
    nested("loop_below_nested_assigns", "a nested loop that assigns the index and does not touch the array", 0);
    nested("loop_below_nested_stores", "a nested loop that stores at the index and does not assign it", 1);
    nested("loop_below_nested_both", "a nested loop that stores at the index and assigns it", 2);
    nested("loop_below_nested_three", "three loops: the index moves in the third, the second holds only the third", 3);
    lc("loop_below_whole_element", "a whole element stored at the index of the leaf's store (record 0085 item 6)",
       [](Kit& k)
       {
           lb_whole(k, false);
       });
    lc("loop_below_whole_other", "a whole element stored at another index: no conjunct",
       [](Kit& k)
       {
           lb_whole(k, true);
       });
    lc("loop_below_four_leaves",
       "four `int` leaves of one element stored at the index: no row, no ghost (question 2267), and `v[0].a == 0` fails",
       [](Kit& k)
       {
           lb_capped(k, 4, false);
           lb_no_ghost(k);
       });
    lc("loop_below_three_leaves", "three `int` leaves stored at the index: their rows stay",
       [](Kit& k)
       {
           lb_capped(k, 3, false);
           lb_rows(k, 3U, "v_int");
       });
    lc("loop_below_cap_by_field", "four `int` leaves and a `long` one: the `long` leaf alone has a row",
       [](Kit& k)
       {
           lb_capped(k, 4, true);
           lb_rows(k, 1U, "v_long");
       });
    lc("loop_below_capped_nest", "the cap counts the stores, so an outer loop has no row that an inner loop lacks",
       [](Kit& k)
       {
           lb_capped_nest(k);
       });
    lc("loop_below_two_arrays", "two arrays at one index are counted apart",
       [](Kit& k)
       {
           lb_two_arrays(k);
       });
}

} // namespace
