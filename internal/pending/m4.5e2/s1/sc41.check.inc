// (included by selftest.cpp) M4.5e2 (record 0065 item 6), Part B: pointer updates in code.  The cases are named `e2b_*`.
// Sub-step B0 (the traps: every update an Assign, an AssignE, a Store or a StoreE; a new pointer value formed after its bound row; an owner's value rows at every write path), B1 (the
// pointer arm of the eight Builders), B2 (check_program) and B3 (lowering: nothing new expected).
namespace {

void define_e2b_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto PI = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    // an automatic array local of `count` ints, zero filled
    auto arr = [](Kit& k, Function* f, const char* name, unsigned long long count)
    {
        Var* x {f->new_local(name, k.prog.array_of(k.i32, count), k.at())};
        f->mark_address_taken(x);
        x->zero_filled = true;
        return x;
    };
    auto subscript = [](Kit& k, const Expr* base, const Expr* i)
    {
        return k.b.elem_addr(base, i, k.at());
    };
    // check(<pointer var> == &a[i])
    auto at_elem = [=](Kit& k, const Expr* p, Var* a, const char* i)
    {
        return k.chk(k.eq(p, subscript(k, k.addr(a), N(k, i))));
    };
    // ---- B1: each of the eight Builders on a pointer local, a cell, and a parameter; the value of the node ----
    // int a[4] = {0}; int *p = a; p++; p++; check(p == &a[2]); p--; check(p == &a[1]); p += 1; check(p == &a[2]); p -= 2; check(p == &a[0]); p += 4; check(p == &a[4]);
    lc("e2b_local_statements",
       "p++, p--, p += 1, p -= 2, p += 4 on a pointer local over int a[4]: the value is p + 1, p - 1, p + i, p - i; one past the end is formed",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 4U)};
           Var* p {k.local(f, "p", PI(k))};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, k.b.elem_addr(k.addr(a), N(k, "0"), k.at())),
                             k.b.inc_dec(p, true, k.at()), k.b.inc_dec(p, true, k.at()), at_elem(k, k.pn(p), a, "2"),
                             k.b.inc_dec(p, false, k.at()), at_elem(k, k.pn(p), a, "1"),
                             k.b.compound_assign(p, BinaryOp::Add, N(k, "1"), k.at()), at_elem(k, k.pn(p), a, "2"),
                             k.b.compound_assign(p, BinaryOp::Sub, N(k, "2"), k.at()), at_elem(k, k.pn(p), a, "0"),
                             k.b.compound_assign(p, BinaryOp::Add, N(k, "4"), k.at()), at_elem(k, k.pn(p), a, "4")});
           k.done(f);
       });
    // int *q = p++; int *r = ++p; int *s = p--; int *t = --p; int *u = (p += 2); int *w = (p -= 1);   the value of the node: the old pointer for a postfix form, the new one otherwise
    lc("e2b_local_values",
       "q = p++ (the old pointer), r = ++p (the new), s = p-- (the old), t = --p (the new), u = (p += 2), w = (p -= 1): the values of the six expression forms",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 4U)};
           Var* p {k.local(f, "p", PI(k))};
           Var* q {k.local(f, "q", PI(k))};
           Var* r {k.local(f, "r", PI(k))};
           Var* s {k.local(f, "s", PI(k))};
           Var* t {k.local(f, "t", PI(k))};
           Var* u {k.local(f, "u", PI(k))};
           Var* w {k.local(f, "w", PI(k))};
           f->body = k.blkc({k.decl(a, nullptr),
                             k.decl(p, k.b.elem_addr(k.addr(a), N(k, "0"), k.at())),
                             k.decl(q, k.b.inc_dec_expr(p, true, true, k.at())),
                             at_elem(k, k.pn(q), a, "0"),
                             at_elem(k, k.pn(p), a, "1"),
                             k.decl(r, k.b.inc_dec_expr(p, true, false, k.at())),
                             at_elem(k, k.pn(r), a, "2"),
                             at_elem(k, k.pn(p), a, "2"),
                             k.decl(s, k.b.inc_dec_expr(p, false, true, k.at())),
                             at_elem(k, k.pn(s), a, "2"),
                             at_elem(k, k.pn(p), a, "1"),
                             k.decl(t, k.b.inc_dec_expr(p, false, false, k.at())),
                             at_elem(k, k.pn(t), a, "0"),
                             at_elem(k, k.pn(p), a, "0"),
                             k.decl(u, k.b.compound_assign_expr(p, BinaryOp::Add, N(k, "2"), k.at())),
                             at_elem(k, k.pn(u), a, "2"),
                             at_elem(k, k.pn(p), a, "2"),
                             k.decl(w, k.b.compound_assign_expr(p, BinaryOp::Sub, N(k, "1"), k.at())),
                             at_elem(k, k.pn(w), a, "1"),
                             at_elem(k, k.pn(p), a, "1")});
           k.done(f);
       });
    lc("e2b_local_values_wrong_fail", "the same claiming that q = p++ is the new pointer: the check fails",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 4U)};
           Var* p {k.local(f, "p", PI(k))};
           Var* q {k.local(f, "q", PI(k))};
           const Stmt* c {at_elem(k, k.pn(q), a, "1")};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, k.b.elem_addr(k.addr(a), N(k, "0"), k.at())),
                             k.decl(q, k.b.inc_dec_expr(p, true, true, k.at())), c});
           k.done(f);
           k.fail("check", c->loc);
       });
    // ---- B1: a cell (an address-taken pointer), a parameter ----
    // int a[4] = {0}; int *c = &a[0]; (&c)++ ...: the four store forms on the cell, then the cell's value is read through its address
    lc("e2b_cell_forms",
       "the four store forms of the Builders on an address-taken pointer c: (*&c)++, (*&c) += 2, the postfix value (*&c)++ is the old pointer, (*&c) -= 1 as a value is the new one",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 4U)};
           Var* c {k.cell(f, "c", PI(k))};
           Var* q {k.local(f, "q", PI(k))};
           Var* r {k.local(f, "r", PI(k))};
           const auto cv = [&]()
           {
               return k.deref(k.addr(c));
           };
           f->body = k.blkc({k.decl(a, nullptr), k.decl(c, k.b.elem_addr(k.addr(a), N(k, "0"), k.at())),
                             k.b.inc_dec_store(k.addr(c), true, k.at()), at_elem(k, cv(), a, "1"),
                             k.b.compound_store(k.addr(c), BinaryOp::Add, N(k, "2"), k.at()), at_elem(k, cv(), a, "3"),
                             k.decl(q, k.b.inc_dec_store_expr(k.addr(c), true, true, k.at())),
                             at_elem(k, k.pn(q), a, "3"), at_elem(k, cv(), a, "4"),
                             k.decl(r, k.b.compound_store_expr(k.addr(c), BinaryOp::Sub, N(k, "1"), k.at())),
                             at_elem(k, k.pn(r), a, "3"), at_elem(k, cv(), a, "3")});
           k.done(f);
       });
    // void f(int *p) requires(owns(*p)) ensures(owns(*p)) { p++; p--; p += 1; }   a parameter's copy, one past the end formed
    lc("e2b_param_one_past",
       "p++, p--, p += 1 on a parameter that owns *p: the copy is stepped, one past the end is formed, the entry atom is unchanged",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           k.req(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
           k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
           const Var* p {f->param_var(0)};
           f->body = k.blk({k.b.inc_dec(p, true, k.at()), k.b.inc_dec(p, false, k.at()),
                            k.b.compound_assign(p, BinaryOp::Add, N(k, "1"), k.at())});
           k.done(f);
       });
    // void f(int *p) requires(owns(*p)) ensures(owns(*p)) { p += 2; }   beyond one past the end: out-of-bounds, at the update
    lc("e2b_param_beyond_fail", "p += 2 on a parameter that owns *p: beyond one past the end, reported at the update",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           k.req(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
           k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
           const Stmt* st {k.b.compound_assign(f->param_var(0), BinaryOp::Add, N(k, "2"), k.at())};
           f->body = k.blk({st});
           k.done(f);
           k.fail("out-of-bounds", st->loc, 1U, "",
                  "forms `p + 2` before the start or beyond one past the end of the object `p` points into");
       });
    lc("e2b_param_before_fail", "p-- on a parameter that owns *p: before the start, reported at the update",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           k.req(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
           k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
           const Stmt* st {k.b.inc_dec(f->param_var(0), false, k.at())};
           f->body = k.blk({st});
           k.done(f);
           k.fail("out-of-bounds", st->loc, 1U, "",
                  "forms `p - 1` before the start or beyond one past the end of the object `p` points into");
       });
    // int a[4]; int *p = a; p += 5;   a named array's bound row: beyond one past the end
    lc("e2b_local_beyond_fail", "p += 5 over int a[4] from a: beyond one past the end, reported at the update",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 4U)};
           Var* p {k.local(f, "p", PI(k))};
           const Stmt* st {k.b.compound_assign(p, BinaryOp::Add, N(k, "5"), k.at())};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, k.b.elem_addr(k.addr(a), N(k, "0"), k.at())), st});
           k.done(f);
           k.fail("out-of-bounds", st->loc);
       });
    // int *p = NULL; p++;   the null row, in the words of the sum
    lc("e2b_null_fail",
       "p++ of a pointer local holding NULL: the null row, `adds to p, which may be null` (Silicon assumes the failed row, and the local is NULL: no row follows)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* p {k.local(f, "p", PI(k))};
           const Stmt* st {k.b.inc_dec(p, true, k.at())};
           f->body = k.blk({k.decl(p, k.nul(PI(k))), st});
           k.done(f);
           k.fail("null-dereference", st->loc, 1U, "", "adds to `p`, which may be null");
       });
    // int *p; { int a[3]; p = a; } p++;   the object ended: lifetime
    lc("e2b_dead_fail",
       "p++ after the array p pointed into went out of scope: the use of p is a lifetime error at the update",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* p {k.local(f, "p", PI(k))};
           Var* a {arr(k, f, "a", 3U)};
           const Stmt* st {k.b.inc_dec(p, true, k.at())};
           f->body = k.blkc({k.decl(p, k.nul(PI(k))),
                             k.blkc({k.decl(a, nullptr), k.asg(p, k.b.elem_addr(k.addr(a), N(k, "0"), k.at()))}), st});
           k.done(f);
           k.fail_only("lifetime", st->loc, 2U, 0U);
       });
    // ---- B2: sequencing, as the integer forms ----
    // int a[3] = {0}; int *p = a; *p++ = 5; check(a[0] == 5 && p == &a[1]);   the address is the old value
    lc("e2b_star_postfix_store",
       "*p++ = 5: the store goes to the old p, then p is a + 1 (accepted: the address is the old value)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 3U)};
           Var* p {k.local(f, "p", PI(k))};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, k.b.elem_addr(k.addr(a), N(k, "0"), k.at())),
                             k.store(k.b.inc_dec_expr(p, true, true, k.at()), N(k, "5")), at_elem(k, k.pn(p), a, "1"),
                             k.chk(k.eq_c(k.deref(subscript(k, k.addr(a), N(k, "0"))), k.i32, "5"))});
           k.done(f);
       });
    lc("e2b_star_postfix_store_wrong_fail", "the same checking a[1] == 5: the store went to a[0]",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 3U)};
           Var* p {k.local(f, "p", PI(k))};
           const Stmt* c {k.chk(k.eq_c(k.deref(subscript(k, k.addr(a), N(k, "1"))), k.i32, "5"))};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, k.b.elem_addr(k.addr(a), N(k, "0"), k.at())),
                             k.store(k.b.inc_dec_expr(p, true, true, k.at()), N(k, "5")), c});
           k.done(f);
           k.fail("check", c->loc);
       });
    // int a[3] = {1, 2, 3}?  int a[3], b[3]; int *p = a, *q = b; *q++ = *p++;   two pointers, two modifications
    lc("e2b_copy_two_pointers",
       "*q++ = *p++ over two arrays: two different pointers are modified, each read once: accepted, and b[0] is a[0]",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 3U)};
           Var* b {arr(k, f, "b", 3U)};
           Var* p {k.local(f, "p", PI(k))};
           Var* q {k.local(f, "q", PI(k))};
           f->body = k.blkc(
               {k.decl(a, nullptr), k.decl(b, nullptr), k.decl(p, k.b.elem_addr(k.addr(a), N(k, "0"), k.at())),
                k.decl(q, k.b.elem_addr(k.addr(b), N(k, "0"), k.at())),
                k.store(k.b.inc_dec_expr(q, true, true, k.at()), k.deref(k.b.inc_dec_expr(p, true, true, k.at()))),
                at_elem(k, k.pn(p), a, "1"), at_elem(k, k.pn(q), b, "1")});
           k.done(f);
       });
    // *p++ = *p;  p = p++;  x = *q++ + *q;   the unsequenced shapes, refused by check_program as their integer analogues are
    rc("e2b_unsequenced_star_postfix_eq_star", "unsequenced modification of",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 3U)};
           Var* p {k.local(f, "p", PI(k))};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, k.b.elem_addr(k.addr(a), N(k, "0"), k.at())),
                             k.store(k.b.inc_dec_expr(p, true, true, k.at()), k.deref(k.pn(p)))});
           k.done(f);
       });
    rc("e2b_unsequenced_assign_postfix_self", "unsequenced modification of",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 3U)};
           Var* p {k.local(f, "p", PI(k))};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, k.b.elem_addr(k.addr(a), N(k, "0"), k.at())),
                             k.asg(p, k.b.inc_dec_expr(p, true, true, k.at()))});
           k.done(f);
       });
    rc("e2b_unsequenced_postfix_plus_read", "unsequenced modification of",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 3U)};
           Var* q {k.local(f, "q", PI(k))};
           Var* x {k.local(f, "x", k.i32)};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(q, k.b.elem_addr(k.addr(a), N(k, "0"), k.at())),
                             k.decl(x, k.add(k.deref(k.b.inc_dec_expr(q, true, true, k.at())), k.deref(k.pn(q))))});
           k.done(f);
       });
    // ---- B0, trap 6: the loop over a stepped parameter (the lowering's `assigned_params` leaves the parameter's entry place out of the loop's automatic invariant) ----
    // void f(int *p, int n) requires(owns(*p) && 0 <= n && n <= <hi>) ensures(owns(*p)) { int i = 0; while (i < n) invariant(0 <= i && i <= n) decreases(n - i) { *p = 0; p++; i++; } }
    const auto stepped_param_loop = [=](Kit& k, const char* hi, SrcLoc* store_at) -> void
    {
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        k.req(f, k.land(k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()),
                        k.range(k.F(f, 1), k.i32, "0", hi)));
        k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
        Var* i {k.local(f, "i", k.i32)};
        const Var* p {f->param_var(0)};
        const Stmt* w {k.store(k.pn(p), N(k, "0"))};
        if (store_at != nullptr)
        {
            *store_at = w->loc;
        }
        f->body = k.blk(
            {k.decl(i, N(k, "0")),
             k.whl(k.lt(k.v(i), k.pv(f, 1)), {k.cl(k.range(k.v(i), k.i32, "0", hi)), k.cl(k.le(k.v(i), k.pv(f, 1)))},
                   {k.cl(k.sub(k.pv(f, 1), k.v(i)))},
                   k.blkc({w, k.b.inc_dec(p, true, k.at()), k.asg(i, k.add(k.v(i), N(k, "1")))}))});
        k.done(f);
    };
    lc("e2b_trap6_stepped_param_loop_one_iteration",
       "a loop that writes through a stepped parameter: the parameter is assigned (an Assign by the Builder), so the loop frames none of its entry place: the write fails (null-dereference, permission) at the store, and nothing else",
       [=](Kit& k)
       {
           SrcLoc at;
           stepped_param_loop(k, "1", &at);
           k.fail("null-dereference", at, 1U, "", "dereferences `p`, which may be null");
           k.fail("permission", at, 1U, "", "writes `*p` without owning it");
       });
    // mem_atom_guard_flip with the step `p += 0` in place of `a = p; p = a`:
    // int flip(int *p, int n) requires(owns(*p) && range) ensures(owns(*p) && (r == 0 || r == n))
    // { p += 0; q = NULL; i = 0; while (i < n) inv i <= n && live(p) && (q == NULL || owns(*q)) { q = p; i += 1; } return q == NULL ? 0 : n; }
    lc("e2b_trap6_guard_flip_by_step",
       "mem_atom_guard_flip's reassignment of the parameter written as `p += 0` (an Assign built by compound_assign): the loop keeps nothing of p's entry place, and the same row fails as there",
       [=](Kit& k)
       {
           Function* f {k.fn("flip", k.i32, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, k.land(k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()),
                           k.range(k.F(f, 1), k.i32, "0", "10")));
           k.ens(f, k.land(k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()),
                           k.lor(k.eq_c(k.R(f), k.i32, "0"), k.eq(k.R(f), k.F(f, 1)))));
           Var* q {k.local(f, "q", PI(k))};
           Var* i {k.local(f, "i", k.i32)};
           const Var* p {f->param_var(0)};
           const Expr* la {k.b.atom(AtomKind::Live, k.pn(p), 0, k.at())};
           const Expr* oa {k.b.atom(AtomKind::Owns, k.pn(q), 1, k.at())};
           const Expr* inv {k.land(k.land(k.le(k.v(i), k.pv(f, 1)), la), k.lor(k.eq(k.pn(q), k.nul(PI(k))), oa))};
           const Stmt* body {k.blkc({k.asg(q, k.pn(p)), k.asg(i, k.add(k.v(i), N(k, "1")))})};
           f->body = k.blk({k.b.compound_assign(p, BinaryOp::Add, N(k, "0"), k.at()), k.decl(q, k.nul(PI(k))),
                            k.decl(i, N(k, "0")),
                            k.whl(k.lt(k.v(i), k.pv(f, 1)), {k.cl(k.range(k.v(i), k.i32, "0", "10")), k.cl(inv)},
                                  {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, body),
                            k.ret(k.cond(k.eq(k.pn(q), k.nul(PI(k))), N(k, "0"), k.pv(f, 1)))});
           k.done(f);
           k.fail_only("permission", body->end_loc, 14U, 7U);
       });
    // ---- B0, trap 9: a new pointer value is formed after its bound row, never before ----
    // int a[3] = {0}; int *p = &a[0]; int i = 0; while (i < <bound>) invariant(0 <= i && i <= <bound> && p == &a[i]) decreases(<bound> - i) { *p = 7?; p++; i++; }  check(p == &a[<bound>]);
    // The loop assigns a pointer, so the lowering's "a pointer the loop assigns stays well formed" rests on the update having formed its value after the bound row: with a bound of 3 the
    // last step forms &a[3] (one past the end: allowed); with a bound of 4 the step at i == 3 forms &a[4]: out-of-bounds at the update.
    const auto walk = [=](Kit& k, const char* bound, SrcLoc* step_at) -> void
    {
        Function* f {k.fn("f", k.vd)};
        Var* a {arr(k, f, "a", 3U)};
        Var* p {k.local(f, "p", PI(k))};
        Var* i {k.local(f, "i", k.i32)};
        const Stmt* step {k.b.inc_dec(p, true, k.at())};
        if (step_at != nullptr)
        {
            *step_at = step->loc;
        }
        const Expr* inv {k.land(k.range(k.v(i), k.i32, "0", bound), k.eq(k.pn(p), subscript(k, k.addr(a), k.v(i))))};
        f->body =
            k.blkc({k.decl(a, nullptr), k.decl(p, k.b.elem_addr(k.addr(a), N(k, "0"), k.at())), k.decl(i, N(k, "0")),
                    k.whl(k.lt(k.v(i), N(k, bound)), {k.cl(inv)}, {k.cl(k.sub(N(k, bound), k.v(i)))},
                          k.blkc({step, k.asg(i, k.add(k.v(i), N(k, "1")))})),
                    k.chk(k.eq(k.pn(p), subscript(k, k.addr(a), N(k, bound))))});
        k.done(f);
    };
    lc("e2b_trap9_walk_the_array",
       "while (i < 3) { p++; i++; } over int a[3] with p == &a[i] in the invariant: the last step forms &a[3] (one past the end), and p == &a[3] afterwards",
       [=](Kit& k)
       {
           walk(k, "3", nullptr);
       });
    lc("e2b_trap9_walk_one_too_far_fail",
       "the same with a bound of 4: the step at i == 3 forms &a[4], beyond one past the end: out-of-bounds at the update",
       [=](Kit& k)
       {
           SrcLoc at;
           walk(k, "4", &at);
           k.fail("out-of-bounds", at);
       });
    // ---- B0, trap 10: an owner's value rows at every write path that Part B adds (record 0065 item 18): an owner stepped receives `p + 1`, which is not the start of a block ----
    // `owning int *v = malloc(); if (v == NULL) { return; }` (a one-slot block, the null path returned), then the step of one kind on one target; the SrcLoc is the update's
    const auto owner_step = [=](Kit& k, int mode) -> SrcLoc
    {
        Function* m {heap_alloc_view(k, "malloc", k.i32, false)};
        Function* f {k.fn("f", k.vd)};
        Var* v {k.local(f, "v", PI(k))};
        v->owning = true;
        Var* w {k.local(f, "w", PI(k))};
        const Stmt* st {nullptr};
        const Expr* ex {nullptr};
        switch (mode)
        {
            case 0: // v++;
                st = k.b.inc_dec(v, true, k.at());
                break;
            case 1: // v += 1;
                st = k.b.compound_assign(v, BinaryOp::Add, N(k, "1"), k.at());
                break;
            case 2: // int *w = v++;   (inside an expression: an AssignE)
                ex = k.b.inc_dec_expr(v, true, true, k.at());
                st = k.decl(w, ex);
                break;
            default: // int *w = (v += 1);
                ex = k.b.compound_assign_expr(v, BinaryOp::Add, N(k, "1"), k.at());
                st = k.decl(w, ex);
                break;
        }
        f->body = k.blkc({k.decl(v, k.call(m, {})), k.iff(k.eq(k.pn(v), k.nul(PI(k))), k.blk({k.ret(nullptr)})), st});
        k.done(f);
        return ex != nullptr ? ex->loc : st->loc;
    };
    lc("e2b_trap10_owning_local_postfix",
       "owning int *v: v++ replaces the block v holds by v + 1: leak at the update (the first of two ending rows; the value row `permission` behind it is shadowed: one fault, one report)",
       [=](Kit& k)
       {
           k.fail("leak", owner_step(k, 0), 1U, "", "assigning to owning `v` still holds its block");
       });
    lc("e2b_trap10_owning_local_compound", "owning int *v: v += 1: the same row",
       [=](Kit& k)
       {
           k.fail("leak", owner_step(k, 1), 1U, "", "assigning to owning `v` still holds its block");
       });
    lc("e2b_trap10_owning_local_postfix_in_expression", "owning int *v: int *w = v++ (an AssignE): the same row",
       [=](Kit& k)
       {
           k.fail("leak", owner_step(k, 2), 1U, "", "assigning to owning `v` still holds its block");
       });
    lc("e2b_trap10_owning_local_compound_in_expression", "owning int *v: int *w = (v += 1): the same row",
       [=](Kit& k)
       {
           k.fail("leak", owner_step(k, 3), 1U, "", "assigning to owning `v` still holds its block");
       });
    // an owning cell: owning int *v (address-taken); (*&v)++ and the expression form (*&v) += 1
    const auto owner_cell_step = [=](Kit& k, bool expression) -> SrcLoc
    {
        Function* m {heap_alloc_view(k, "malloc", k.i32, false)};
        Function* f {k.fn("f", k.vd)};
        Var* v {k.cell(f, "v", PI(k))};
        v->owning = true;
        const Expr* ex {expression ? k.b.compound_store_expr(k.addr(v), BinaryOp::Add, N(k, "1"), k.at()) : nullptr};
        const Stmt* st {expression ? k.es(ex) : k.b.inc_dec_store(k.addr(v), true, k.at())};
        f->body = k.blkc(
            {k.decl(v, k.call(m, {})), k.iff(k.eq(k.deref(k.addr(v)), k.nul(PI(k))), k.blk({k.ret(nullptr)})), st});
        k.done(f);
        return ex != nullptr ? ex->loc : st->loc;
    };
    lc("e2b_trap10_owning_cell_postfix",
       "an owning address-taken local stepped by a Store ((*&v)++): the owner's rows run at the Store",
       [=](Kit& k)
       {
           k.fail("leak", owner_cell_step(k, false), 1U, "", "still holds its block");
       });
    lc("e2b_trap10_owning_cell_compound_in_expression", "the same by a StoreE ((*&v) += 1 as an expression statement)",
       [=](Kit& k)
       {
           k.fail("leak", owner_cell_step(k, true), 1U, "", "still holds its block");
       });
    // an owning global: gp = malloc(); if (gp == NULL) { return 1; } gp++; return 0;   (main)
    const auto owner_global_step = [=](Kit& k, bool expression) -> SrcLoc
    {
        Function* m {heap_alloc_view(k, "malloc", k.i32, false)};
        Function* f {k.fn("main", k.i32)};
        k.prog.set_entry(f);
        Global* g {k.prog.add_global("gp", PI(k), k.at())};
        g->init_kind = Global::Init::Null;
        g->owning = true;
        const Expr* ex {expression ? k.b.inc_dec_store_expr(k.b.global_addr(g, k.at()), true, true, k.at()) : nullptr};
        const Stmt* st {expression ? k.es(ex) : k.b.inc_dec_store(k.b.global_addr(g, k.at()), true, k.at())};
        f->body = k.blkc({k.store(k.b.global_addr(g, k.at()), k.call(m, {})),
                          k.iff(k.eq(k.deref(k.b.global_addr(g, k.at())), k.nul(PI(k))), k.blk({k.ret(N(k, "1"))})), st,
                          k.ret(N(k, "0"))});
        k.done(f);
        return ex != nullptr ? ex->loc : st->loc;
    };
    lc("e2b_trap10_owning_global_postfix",
       "an owning global stepped by a Store (gp++): the global owner's rows run at the Store",
       [=](Kit& k)
       {
           k.fail("leak", owner_global_step(k, false), 1U, "", "still holds its block");
       });
    lc("e2b_trap10_owning_global_postfix_in_expression",
       "the same by a StoreE (the postfix value of gp++, as an expression statement)",
       [=](Kit& k)
       {
           k.fail("leak", owner_global_step(k, true), 1U, "", "still holds its block");
       });
    // struct S { int *q (owning); int n; } s;  s.q = malloc(); if (s.q == NULL) { return; } s.q++;   (an owning member of a named structure)
    const auto owner_member_step = [=](Kit& k) -> SrcLoc
    {
        StructType* S {k.strukt("S", {{"q", PI(k)}, {"n", k.i32}})};
        S->members[0U].owning = true;
        Function* m {heap_alloc_view(k, "malloc", k.i32, false)};
        Function* f {k.fn("f", k.vd)};
        Var* s {k.scell(f, "s", S)};
        const Stmt* st {k.b.inc_dec_store(k.mem(k.addr(s), 0), true, k.at())};
        f->body = k.blkc({k.decl(s, nullptr), k.lstore(k.addr(s), 0, k.nul(PI(k))), k.lstore(k.addr(s), 1, N(k, "0")),
                          k.lstore(k.addr(s), 0, k.call(m, {})),
                          k.iff(k.eq(k.leaf(k.addr(s), 0), k.nul(PI(k))), k.blk({k.ret(nullptr)})), st});
        k.done(f);
        return st->loc;
    };
    lc("e2b_trap10_owning_member_postfix",
       "an owning member of a structure local stepped by a Store (s.q++): the leaf owner's rows run at the Store",
       [=](Kit& k)
       {
           k.fail("leak", owner_member_step(k), 1U, "", "still holds its block");
       });
    // ---- B2: what check_program refuses of an update (the encoder rejects each at its C line; these are the backstops) ----
    // void f(int (*m)[3]) { m++; }   a row parameter's pointer stepped: no arithmetic on a row pointer (question 479)
    rc("e2b_row_parameter_step_refused", "of a row of an array of arrays is not accepted",
       [=](Kit& k)
       {
           const Type row {k.ptr(k.prog.array_of(k.i32, 3U))};
           Function* f {k.fn("f", k.vd, {{"m", row}})};
           f->body = k.blk({k.b.inc_dec(f->param_var(0), true, k.at())});
           k.done(f);
       });
    // void f(int *p) { p += (bool)1; }   an operand that is no integer stays the ill-typed Binary
    rc("e2b_step_by_a_boolean_refused", "arithmetic on a pointer operand",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           f->body = k.blk({k.b.compound_assign(f->param_var(0), BinaryOp::Add, k.b.bool_const(true, k.at()), k.at())});
           k.done(f);
       });
    // struct P { int x; int y; } v[3]; struct P *p = v; p++; check(p == &v[1]); check(p->y == 0);   a structure pointer is stepped by whole structures
    lc("e2b_structure_pointer_walk",
       "p = v; p++ over struct P v[3] (zero filled): p is &v[1], and p->y reads the element's member",
       [=](Kit& k)
       {
           StructType* S {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
           Function* f {k.fn("f", k.vd)};
           Var* v {f->new_local("v", k.prog.array_of(k.st(S), 3U), k.at())};
           f->mark_address_taken(v);
           v->zero_filled = true;
           Var* p {k.local(f, "p", k.ptr(k.st(S)))};
           f->body =
               k.blkc({k.decl(v, nullptr), k.decl(p, k.b.elem_addr(k.addr(v), N(k, "0"), k.at())),
                       k.b.inc_dec(p, true, k.at()), k.chk(k.eq(k.pn(p), k.b.elem_addr(k.addr(v), N(k, "1"), k.at()))),
                       k.chk(k.eq_c(k.leaf(k.pn(p), 1), k.i32, "0"))});
           k.done(f);
       });
}

} // namespace

// B0, trap 6 (record 0065 item 6; plan section 5.1): every pointer update the Builders make is an Assign, an AssignE, a Store or a StoreE, so `assigned_params` (which the lowering and
// the encoder's `settle_strict_init` read) sees a stepped parameter.  The four forms on the parameter's own copy are seen; a store through another pointer's cell is not the parameter's.
int check_pointer_update_assigned_params()
{
    int bad {0};
    Kit k;
    const auto one = [&](const char* what, bool want, const std::function<const Stmt*(Kit&, const Var*, Var*)>& make)
    {
        Function* f {k.fn(std::string("u_") + what, k.vd, {{"p", k.ptr(k.i32)}})};
        Var* c {f->new_local("c", k.ptr(k.i32), k.at())};
        f->mark_address_taken(c);
        f->body = k.blk({make(k, f->param_var(0), c)});
        const std::set<int> got {assigned_params(*f)};
        if ((got.count(0) != 0U) != want)
        {
            std::fprintf(stderr, "FAIL (assigned_params) %s: the parameter %s in the set\n", what,
                         want ? "is not" : "is");
            ++bad;
        }
    };
    const auto one_expr = [](Kit& k2, const Expr* e)
    {
        return k2.es(e);
    };
    one("postfix_increment_statement", true,
        [](Kit& k2, const Var* p, Var*)
        {
            return k2.b.inc_dec(p, true, k2.at());
        });
    one("compound_assign_statement", true,
        [](Kit& k2, const Var* p, Var*)
        {
            return k2.b.compound_assign(p, BinaryOp::Sub, k2.num(k2.i32, "2"), k2.at());
        });
    one("postfix_expression", true,
        [&](Kit& k2, const Var* p, Var*)
        {
            return one_expr(k2, k2.b.inc_dec_expr(p, true, true, k2.at()));
        });
    one("prefix_expression", true,
        [&](Kit& k2, const Var* p, Var*)
        {
            return one_expr(k2, k2.b.inc_dec_expr(p, false, false, k2.at()));
        });
    one("compound_assign_expression", true,
        [&](Kit& k2, const Var* p, Var*)
        {
            return one_expr(k2, k2.b.compound_assign_expr(p, BinaryOp::Add, k2.num(k2.i32, "1"), k2.at()));
        });
    one("under_a_dereference_in_a_declaration", true,
        [](Kit& k2, const Var* p, Var*)
        {
            Var* x {k2.prog.functions().back().new_local("x", k2.i32, k2.at())};
            return k2.b.decl(x, k2.deref(k2.b.inc_dec_expr(p, true, true, k2.at())), k2.at());
        });
    one("under_the_address_of_a_store", true,
        [](Kit& k2, const Var* p, Var*)
        {
            return k2.store(k2.b.inc_dec_expr(p, true, true, k2.at()), k2.num(k2.i32, "1"));
        });
    one("a_store_through_another_cell_is_not_the_parameter", false,
        [](Kit& k2, const Var*, Var* c)
        {
            return k2.b.inc_dec_store(k2.addr(c), true, k2.at());
        });
    one("no_update_at_all", false,
        [](Kit& k2, const Var* p, Var*)
        {
            return k2.es(k2.b.elem_addr(k2.pn(p), k2.num(k2.i32, "1"), k2.at(), ElemForm::Add));
        });
    return bad;
}
