// (included by selftest.cpp) S16, question 727 (record 0055 item 3, "Amended by S16"): the block clause of an output atom that an implicit atom can cover is dropped only where the covering atom
// carries the block by an `ensures` block site of its own at the matching place, in the closure's shape.  The cases are named `s16a_*`: the uncarried and the carried side without a body and
// with one, a mixed cover, two implicit atoms of which one carries, a clause of another shape (no carrier) and a function with no cover.  Each verified case has a twin that fails for one reason.
// The text checks pin the guard of the postcondition and of the return rows (`s11a_line_holds`, selftest_cases75.inc).
namespace {

std::function<std::string(const std::string&)> s16a_no_line_holds(const std::string& what,
                                                                  std::vector<std::string> parts)
{
    return [=](const std::string& t) -> std::string
    {
        if (s11a_line_holds(what, parts)(t).empty())
        {
            return "a line holds " + what;
        }
        return std::string {};
    };
}

void define_s16a_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.b.text(k.num(k.i32, v), v);
    };
    // `x == NULL || owns_block(x)`: the closure's clause over the pointer expression `make` builds afresh
    const auto closure = [](Kit& k, const std::function<const Expr*()>& make, Type pt) -> const Expr*
    {
        return k.lor(k.eq(make(), k.nul(pt)), k.b.atom(AtomKind::OwnsBlock, make(), -1, k.at()));
    };
    // the implicit atom of an `owning` parameter, `p == NULL || owns(*p)` (amount `amount`), as the encoder marks it where the function has an output atom
    const auto implicit_param = [](Kit& k, Function* f, int param, Type pt, int amount) -> const Expr*
    {
        const Expr* a {k.b.atom(AtomKind::Owns, k.b.text(k.F(f, param), "p"), amount, k.at())};
        const_cast<Expr*>(a)->implicit_atom = true;
        return k.lor(k.eq(k.b.text(k.F(f, param), "p"), k.nul(pt)), a);
    };
    // the initial values of a static structure's leaves, one per letter: `p` a null pointer, `i` the int 0
    const auto static_leaves = [N](Kit& k, Global* g, const char* kinds)
    {
        for (const char* c {kinds}; *c != '\0'; ++c)
        {
            GlobalLeaf l;
            if (*c == 'p')
            {
                l.kind = Global::Init::Null;
            }
            else
            {
                l.kind = Global::Init::Value;
                l.init = N(k, "0");
                l.value = "0";
            }
            l.loc = k.at();
            g->leaves.push_back(l);
        }
    };

    // int **make(owning int **p) ensures(r, r != NULL && owns(*r)) ensures(*r == NULL || owns_block(*r)), no body (question 727's shape): the cell `*p` carries no block, so the clause is the
    // caller's as written.  use: `int *c = NULL; int **q = make(&c); [free(*q);]`
    const auto uncarried = [=](Kit& k, bool drop) -> SrcLoc
    {
        Function* fr {heap_free_view(k, k.i32)};
        const Type pi {k.ptr(k.i32)};
        const Type ppi {k.ptr(pi)};
        Function* mk {k.fn("make", ppi, {{"p", ppi}})};
        k.trusted(mk);
        k.req(mk, implicit_param(k, mk, 0, ppi, 0));
        k.ens(mk, implicit_param(k, mk, 0, ppi, 0));
        k.ens(mk, k.land(k.ne(k.R(mk), k.nul(ppi)), k.b.atom(AtomKind::Owns, k.b.text(k.R(mk), "r"), 1, k.at())));
        k.ens(mk, closure(
                      k,
                      [&]()
                      {
                          return k.b.text(k.deref(k.R(mk)), "*r");
                      },
                      pi));
        k.done(mk);
        Function* use {k.fn("use", k.vd)};
        Var* c {k.cell(use, "c", pi)};
        Var* q {k.local(use, "q", ppi)};
        std::vector<const Stmt*> body {k.decl(c, k.nul(pi)), k.decl(q, k.call(mk, {k.addr(c)}))};
        if (!drop)
        {
            body.push_back(k.es(k.call(fr, {k.deref(k.pn(q))})));
        }
        use->body = k.blkc(body);
        k.done(use);
        return use->end_loc;
    };
    lc("s16a_nobody_uncarried_free",
       "a bodiless `make` with an `owning int **` parameter hands the block of *r to its caller, which frees it",
       [=](Kit& k)
       {
           uncarried(k, false);
           k.text_checks.push_back(s11a_line_holds("the clause of *r as written in the postcondition",
                                                   {"ensures (!(res.v_ptr_int == null)) ==> ((((", ".tok"}));
       });
    lc("s16a_nobody_uncarried_leak", "the same caller without the free: the block it dropped is reported (leak)",
       [=](Kit& k)
       {
           k.fail("leak", uncarried(k, true), 1U, "", "may return while it still owns");
       });

    // struct S { int *q (owning); int n; };  struct S *make(owning struct S *p) requires(p == NULL) ensures(r, r != NULL && owns(*r)) ensures(r, r->q == NULL || owns_block(r->q)), no body:
    // p's closure carries r->q only where p == r, so the clause stands under `!(p != NULL && p == r)`
    const auto carried_nobody = [=](Kit& k, bool drop) -> SrcLoc
    {
        StructType* S {k.strukt("S", {{"q", k.ptr(k.i32)}, {"n", k.i32}})};
        S->members[0U].owning = true;
        Function* fr {heap_free_view(k, k.i32)};
        const Type ps {k.ptr(k.st(S))};
        const Type pi {k.ptr(k.i32)};
        Function* mk {k.fn("make", ps, {{"p", ps}})};
        k.trusted(mk);
        const auto p_closure = [&]()
        {
            return k.lor(k.eq(k.b.text(k.F(mk, 0), "p"), k.nul(ps)), closure(
                                                                         k,
                                                                         [&]()
                                                                         {
                                                                             return k.b.text(k.leaf(k.F(mk, 0), 0),
                                                                                             "p->q");
                                                                         },
                                                                         pi));
        };
        k.req(mk, implicit_param(k, mk, 0, ps, 0));
        k.req(mk, p_closure());
        k.req(mk, k.eq(k.F(mk, 0), k.nul(ps)));
        k.ens(mk, implicit_param(k, mk, 0, ps, 0));
        k.ens(mk, p_closure());
        k.ens(mk, k.land(k.ne(k.R(mk), k.nul(ps)), k.b.atom(AtomKind::Owns, k.b.text(k.R(mk), "r"), 1, k.at())));
        k.ens(mk, closure(
                      k,
                      [&]()
                      {
                          return k.b.text(k.leaf(k.R(mk), 0), "r->q");
                      },
                      pi));
        k.done(mk);
        Function* use {k.fn("use", k.vd)};
        Var* r {k.local(use, "r", ps)};
        std::vector<const Stmt*> body {k.decl(r, k.call(mk, {k.nul(ps)}))};
        if (!drop)
        {
            body.push_back(k.es(k.call(fr, {k.leaf(k.pn(r), 0)})));
        }
        use->body = k.blkc(body);
        k.done(use);
        return use->end_loc;
    };
    lc("s16a_nobody_carried_free",
       "a bodiless `make` whose `owning` parameter carries r->q where p == r: the caller passes NULL, so it receives the block and frees it",
       [=](Kit& k)
       {
           carried_nobody(k, false);
           k.text_checks.push_back(
               s11a_line_holds("the carried clause under `!C` in the postcondition",
                               {"ensures", "==> ((!((!(p_p__0 == null)) && (p_p__0 == res))) ==> (", ".tok"}));
       });
    lc("s16a_nobody_carried_drop", "the same caller without the free: the block it dropped is reported (leak)",
       [=](Kit& k)
       {
           k.fail("leak", carried_nobody(k, true), 1U, "", "may return while it still owns");
       });

    // struct buf { int *data; int n; };  struct buf *where(void) ensures(r, owns(*r)) ensures(r, r->data == NULL || owns_block(r->data)) over `static struct buf s` with implicit owns(s) alone:
    // nothing carries, so the body hands the block over: mode 0 `s.data = malloc(); return &s;` verifies (the clause is the postcondition, exempt in the leak row); mode 1 `s.data = &g;`
    // does not hold the block (permission at the return)
    const auto uncarried_body = [=](Kit& k, int mode) -> SrcLoc
    {
        StructType* S {k.strukt("buf", {{"data", k.ptr(k.i32)}, {"n", k.i32}})};
        const Type ps {k.ptr(k.st(S))};
        const Type pi {k.ptr(k.i32)};
        Function* m {heap_alloc_view(k, "calloc", k.i32, true)};
        Global* gi {k.prog.add_global("g", k.i32, k.at())};
        Function* f {k.fn("where", ps)};
        Global* s {k.prog.add_global("s", k.st(S), k.at(), f)};
        static_leaves(k, s, "pi");
        const auto sa = [&]()
        {
            return k.b.global_addr(s, k.at());
        };
        k.req(f, k.b.global_atom(AtomKind::Owns, sa(), 0, k.at(), true));
        k.ens(f, k.b.global_atom(AtomKind::Owns, sa(), 0, k.at(), true));
        k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.R(f), "r"), 1, k.at()));
        k.ens(f, closure(
                     k,
                     [&]()
                     {
                         return k.b.text(k.leaf(k.R(f), 0), "r->data");
                     },
                     pi));
        const Stmt* st {mode == 0 ? k.lstore(sa(), 0, k.call(m, {})) : k.lstore(sa(), 0, k.b.global_addr(gi, k.at()))};
        const Stmt* rs {k.ret(sa())};
        f->body = k.blkc({st, rs});
        k.done(f);
        return rs->loc;
    };
    lc("s16a_body_uncarried_held",
       "a body returning &s of a static whose field is not owning, holding the field's block: it hands the block to its caller",
       [=](Kit& k)
       {
           uncarried_body(k, 0);
           k.text_checks.push_back(
               s11a_line_holds("the clause as written in the postcondition",
                               {"ensures (!(loc(member(res, 0), 0).v_ptr_int == null)) ==> ((((", ".tok"}));
           k.text_checks.push_back(
               s11a_line_holds("the return row under the site's guard alone",
                               {"assert (!(loc(member(res, 0), 0).v_ptr_int == null)) ==> ", ".tok"}));
           k.text_checks.push_back(s11a_line_holds(
               "the exemption of the site under its guard alone",
               {"forperm",
                "(!(loc(member(res, 0), 0).v_ptr_int == null)) && ((offset_of(loc(member(res, 0), 0).v_ptr_int)"}));
           k.text_checks.push_back(s16a_no_line_holds("a dead return row", {"assert", "false ==>"}));
       });
    lc("s16a_body_uncarried_unheld",
       "the same returning `&s` without the block (`s.data = &g`): the body must hand it over (permission)",
       [=](Kit& k)
       {
           // the rows of the block at the return: the first fails
           k.fail_only("permission", uncarried_body(k, 1), 5U, 1U, "whole allocation `r->data`");
       });

    // the same program with `static struct buf s` whose implicit `owns(s)` does close `s.data == NULL || owns_block(s.data)`, so every term carries: the conjunct stays `true`, the return rows
    // of the output atom's clause stand under `!C`, and the leak row exempts nothing
    const auto carried_body = [=](Kit& k)
    {
        StructType* S {k.strukt("buf", {{"data", k.ptr(k.i32)}, {"n", k.i32}})};
        S->members[0U].owning = true;
        const Type ps {k.ptr(k.st(S))};
        const Type pi {k.ptr(k.i32)};
        Function* f {k.fn("where", ps)};
        Global* s {k.prog.add_global("s", k.st(S), k.at(), f)};
        static_leaves(k, s, "pi");
        const auto sa = [&]()
        {
            return k.b.global_addr(s, k.at());
        };
        const auto s_closure = [&]()
        {
            return closure(
                k,
                [&]()
                {
                    return k.b.text(k.leaf(sa(), 0), "s.data");
                },
                pi);
        };
        k.req(f, k.b.global_atom(AtomKind::Owns, sa(), 0, k.at(), true));
        k.req(f, s_closure());
        k.ens(f, k.b.global_atom(AtomKind::Owns, sa(), 0, k.at(), true));
        k.ens(f, s_closure());
        k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.R(f), "r"), 1, k.at()));
        k.ens(f, closure(
                     k,
                     [&]()
                     {
                         return k.b.text(k.leaf(k.R(f), 0), "r->data");
                     },
                     pi));
        f->body = k.blkc({k.ret(sa())});
        k.done(f);
    };
    lc("s16a_body_carried",
       "a body returning &s whose implicit owns(s) carries the block: the conjunct stays `true`, the rows stand under `!C`",
       [=](Kit& k)
       {
           carried_body(k);
           k.text_checks.push_back(s11a_line_holds("the dropped conjunct",
                                                   {"ensures (!(loc(member(res, 0), 0).v_ptr_int == null)) ==> true"}));
           k.text_checks.push_back(
               s11a_line_holds("a return row under `<guard> && !C`",
                               {"assert ((!(loc(member(res, 0), 0).v_ptr_int == null)) && (!(loc(GB_where__s__",
                                "== res))) ==> ", ".tok"}));
           k.text_checks.push_back(s16a_no_line_holds("an exemption of the output atom's site",
                                                      {"forperm", "offset_of(loc(member(res, 0), 0).v_ptr_int)"}));
       });

    // struct pair { int *a (owning); int *b; };  int **pick(int c) ensures(r, owns(*r)) ensures(r, *r == NULL || owns_block(*r)) over `static struct pair s` whose implicit owns(s) closes
    // `s.a` only: the leaf cover `r == &s.a || r == &s.b` has one carrying term and one that does not, so C = `r == &s.a`
    const auto mixed = [=](Kit& k, bool held) -> std::pair<SrcLoc, SrcLoc>
    {
        const Type pi {k.ptr(k.i32)};
        const Type ppi {k.ptr(pi)};
        StructType* S {k.strukt("pair", {{"a", pi}, {"b", pi}})};
        S->members[0U].owning = true;
        Function* m {heap_alloc_view(k, "calloc", k.i32, true)};
        Global* gi {k.prog.add_global("g", k.i32, k.at())};
        Function* f {k.fn("pick", ppi, {{"c", k.i32}})};
        Global* s {k.prog.add_global("s", k.st(S), k.at(), f)};
        static_leaves(k, s, "pp");
        const auto sa = [&]()
        {
            return k.b.global_addr(s, k.at());
        };
        const auto s_closure = [&]()
        {
            return closure(
                k,
                [&]()
                {
                    return k.b.text(k.leaf(sa(), 0), "s.a");
                },
                pi);
        };
        k.req(f, k.b.global_atom(AtomKind::Owns, sa(), 0, k.at(), true));
        k.req(f, s_closure());
        k.ens(f, k.b.global_atom(AtomKind::Owns, sa(), 0, k.at(), true));
        k.ens(f, s_closure());
        k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.R(f), "r"), 1, k.at()));
        k.ens(f, closure(
                     k,
                     [&]()
                     {
                         return k.b.text(k.deref(k.R(f)), "*r");
                     },
                     pi));
        const Stmt* ra {k.ret(k.mem(sa(), 0))};
        const Stmt* st {held ? k.lstore(sa(), 1, k.call(m, {})) : k.lstore(sa(), 1, k.b.global_addr(gi, k.at()))};
        const Stmt* rb {k.ret(k.mem(sa(), 1))};
        f->body = k.blkc({k.iff(k.ne(k.pv(f, 0), N(k, "0")), k.blk({ra})), st, rb});
        k.done(f);
        return {ra->loc, rb->loc};
    };
    lc("s16a_body_mixed",
       "a leaf cover over one owning and one plain leaf: `&s.a` keeps its block, `&s.b` hands the block of `s.b` to the caller",
       [=](Kit& k)
       {
           mixed(k, true);
           k.text_checks.push_back(s11a_line_holds("the clause under `!C` in the postcondition",
                                                   {"ensures", "==> ((!(res == loc(member(loc(GB_pick__s__", ".tok"}));
           k.text_checks.push_back(s16a_no_line_holds("the dropped conjunct", {"ensures", "== null)) ==> true"}));
           k.text_checks.push_back(s11a_line_holds(
               "a return row under `<guard> && !C`",
               {"assert ((!(res.v_ptr_int == null)) && (!(res == loc(member(loc(GB_pick__s__", ".tok"}));
           k.text_checks.push_back(
               s11a_line_holds("the exemption under `!C`", {"forperm", "(!(res == loc(member(loc(GB_pick__s__"}));
       });
    lc("s16a_body_mixed_unheld",
       "the same with `s.b = &g`: the return of `&s.b` does not hold the block it hands over (permission)",
       [=](Kit& k)
       {
           // the rows of `*r`'s block (the output atom's clause, under `!C`): the first fails
           const SrcLoc rb {mixed(k, false).second};
           k.fail_only("permission", rb, 5U, 1U, "whole allocation `*r`");
           // `&g` is not known apart from the block of `s.a`
           k.fail("permission", rb, 1U, "", "as owned allocations");
       });

    // two static structures, `s` of `struct one { int *a (owning); }` with its closure and `t` of `struct two { int *b; }`: `pick` returns `&s.a` or `&t.b`, so the output atom has two terms
    // from two implicit atoms, of which one carries (C = `r == &s.a`); the return of `&t.b` holds the block of t.b and hands it over
    const auto two = [=](Kit& k)
    {
        const Type pi {k.ptr(k.i32)};
        const Type ppi {k.ptr(pi)};
        StructType* S {k.strukt("one", {{"a", pi}})};
        S->members[0U].owning = true;
        StructType* T {k.strukt("two", {{"b", pi}})};
        Function* m {heap_alloc_view(k, "calloc", k.i32, true)};
        Function* f {k.fn("pick", ppi, {{"c", k.i32}})};
        Global* s {k.prog.add_global("s", k.st(S), k.at(), f)};
        static_leaves(k, s, "p");
        Global* t {k.prog.add_global("t", k.st(T), k.at(), f)};
        static_leaves(k, t, "p");
        const auto sa = [&]()
        {
            return k.b.global_addr(s, k.at());
        };
        const auto ta = [&]()
        {
            return k.b.global_addr(t, k.at());
        };
        const auto s_closure = [&]()
        {
            return closure(
                k,
                [&]()
                {
                    return k.b.text(k.leaf(sa(), 0), "s.a");
                },
                pi);
        };
        k.req(f, k.b.global_atom(AtomKind::Owns, sa(), 0, k.at(), true));
        k.req(f, s_closure());
        k.req(f, k.b.global_atom(AtomKind::Owns, ta(), 1, k.at(), true));
        k.ens(f, k.b.global_atom(AtomKind::Owns, sa(), 0, k.at(), true));
        k.ens(f, s_closure());
        k.ens(f, k.b.global_atom(AtomKind::Owns, ta(), 1, k.at(), true));
        k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.R(f), "r"), 2, k.at()));
        k.ens(f, closure(
                     k,
                     [&]()
                     {
                         return k.b.text(k.deref(k.R(f)), "*r");
                     },
                     pi));
        const Stmt* rsa {k.ret(k.mem(sa(), 0))};
        f->body = k.blkc({k.iff(k.ne(k.pv(f, 0), N(k, "0")), k.blk({rsa})), k.lstore(ta(), 0, k.call(m, {})),
                          k.ret(k.mem(ta(), 0))});
        k.done(f);
    };
    lc("s16a_body_two_atoms",
       "two implicit atoms of which one carries: `&s.a` keeps its block, `&t.b` hands the block of `t.b` over",
       [=](Kit& k)
       {
           two(k);
           k.text_checks.push_back(s11a_line_holds("the clause under `!C` of the carrying atom in the postcondition",
                                                   {"ensures", "==> ((!(res == loc(member(loc(GB_pick__s__", ".tok"}));
           k.text_checks.push_back(s16a_no_line_holds("the atom that carries nothing in C",
                                                      {"ensures", "==> ((!(res == loc(member(loc(GB_pick__t__"}));
       });

    // a user's clause on the covering place in another shape (under an extra guard `k != 0`) is no carrier: both clauses stand, and the body that returns `&s` holding the block is reported
    // at its return (the two are the same object)
    const auto other_shape = [=](Kit& k) -> SrcLoc
    {
        StructType* S {k.strukt("buf", {{"data", k.ptr(k.i32)}, {"n", k.i32}})};
        S->members[0U].owning = true;
        const Type ps {k.ptr(k.st(S))};
        const Type pi {k.ptr(k.i32)};
        Function* f {k.fn("where", ps, {{"k", k.i32}})};
        Global* s {k.prog.add_global("s", k.st(S), k.at(), f)};
        static_leaves(k, s, "pi");
        const auto sa = [&]()
        {
            return k.b.global_addr(s, k.at());
        };
        const auto s_closure = [&]()
        {
            return closure(
                k,
                [&]()
                {
                    return k.b.text(k.leaf(sa(), 0), "s.data");
                },
                pi);
        };
        k.req(f, k.b.global_atom(AtomKind::Owns, sa(), 0, k.at(), true));
        k.req(f, s_closure());
        k.ens(f, k.b.global_atom(AtomKind::Owns, sa(), 0, k.at(), true));
        k.ens(f, k.cond(k.ne(k.F(f, 0), N(k, "0")), s_closure(), k.yes()));
        k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.R(f), "r"), 1, k.at()));
        k.ens(f, closure(
                     k,
                     [&]()
                     {
                         return k.b.text(k.leaf(k.R(f), 0), "r->data");
                     },
                     pi));
        const Stmt* rs {k.ret(sa())};
        f->body = k.blkc({rs});
        k.done(f);
        return rs->loc;
    };
    lc("s16a_body_other_shape",
       "a block clause of the covering place under an extra guard carries nothing: the clause and the output atom's both stand (permission)",
       [=](Kit& k)
       {
           k.fail("permission", other_shape(k), 1U, "", "as owned allocations");
           k.text_checks.push_back(
               s11a_line_holds("the clause as written in the postcondition",
                               {"ensures (!(loc(member(res, 0), 0).v_ptr_int == null)) ==> ((((", ".tok"}));
       });

    // no implicit atom can cover: the site is an ordinary block site, the clause stands as written and the caller that drops it is reported
    const auto no_cover = [=](Kit& k) -> SrcLoc
    {
        const Type pi {k.ptr(k.i32)};
        const Type ppi {k.ptr(pi)};
        Function* gt {k.fn("get", ppi)};
        k.trusted(gt);
        k.ens(gt, k.land(k.ne(k.R(gt), k.nul(ppi)), k.b.atom(AtomKind::Owns, k.b.text(k.R(gt), "r"), 0, k.at())));
        k.ens(gt, closure(
                      k,
                      [&]()
                      {
                          return k.b.text(k.deref(k.R(gt)), "*r");
                      },
                      pi));
        k.done(gt);
        Function* use {k.fn("use", k.vd)};
        Var* q {k.local(use, "q", ppi)};
        use->body = k.blkc({k.decl(q, k.call(gt, {}))});
        k.done(use);
        return use->end_loc;
    };
    lc("s16a_no_cover_leak",
       "no implicit atom covers: the clause of *r stands as written, and the caller that drops the block is reported (leak)",
       [=](Kit& k)
       {
           k.fail("leak", no_cover(k), 1U, "", "may return while it still owns");
           k.text_checks.push_back(s11a_line_holds("the clause as written in the postcondition",
                                                   {"ensures (!(res.v_ptr_int == null)) ==> ((((", ".tok"}));
       });

    // ---- the read of a covered place (record 0055 item 3, "The read of a covered place"; audit A of S16, finding 1) ----
    // A read of `*r` after an output atom that a structure's leaves can cover is routed under the leaf terms' own condition, never under the whole cover: a cell (an `owning` parameter,
    // a `static` cell) beside the structure covers where the leaves do not, and there the read is the direct one.

    // int **make(owning int **p, owning struct cell *s) requires(s != NULL) ensures(r, r != NULL && owns(*r)) ensures(*r == NULL || owns_block(*r)), no body, `struct cell { int *m; int *k; }`
    // with no owning member: nothing carries, the clause of *r is the caller's and names `*r` itself.  use: `c = NULL; v = {NULL, NULL}; q = make(&c, &v); [free(*q);]`
    const auto route_clause = [=](Kit& k, bool drop) -> SrcLoc
    {
        const Type pi {k.ptr(k.i32)};
        const Type ppi {k.ptr(pi)};
        StructType* S {k.strukt("cell", {{"m", pi}, {"k", pi}})};
        const Type ps {k.ptr(k.st(S))};
        Function* fr {heap_free_view(k, k.i32)};
        Function* mk {k.fn("make", ppi, {{"p", ppi}, {"s", ps}})};
        k.trusted(mk);
        k.req(mk, implicit_param(k, mk, 0, ppi, 0));
        k.req(mk, implicit_param(k, mk, 1, ps, 1));
        k.req(mk, k.ne(k.F(mk, 1), k.nul(ps)));
        k.ens(mk, implicit_param(k, mk, 0, ppi, 0));
        k.ens(mk, implicit_param(k, mk, 1, ps, 1));
        k.ens(mk, k.land(k.ne(k.R(mk), k.nul(ppi)), k.b.atom(AtomKind::Owns, k.b.text(k.R(mk), "r"), 2, k.at())));
        k.ens(mk, closure(
                      k,
                      [&]()
                      {
                          return k.b.text(k.deref(k.R(mk)), "*r");
                      },
                      pi));
        k.done(mk);
        Function* use {k.fn("use", k.vd)};
        Var* c {k.cell(use, "c", pi)};
        Var* v {k.scell(use, "v", S)};
        Var* q {k.local(use, "q", ppi)};
        std::vector<const Stmt*> body {k.decl(c, k.nul(pi)), k.decl(v, nullptr), k.lstore(k.addr(v), 0, k.nul(pi)),
                                       k.lstore(k.addr(v), 1, k.nul(pi)),
                                       k.decl(q, k.call(mk, {k.addr(c), k.addr(v)}))};
        if (!drop)
        {
            body.push_back(k.es(k.call(fr, {k.deref(k.pn(q))})));
        }
        use->body = k.blkc(body);
        k.done(use);
        return use->end_loc;
    };
    // the routing's condition is the structure's leaf terms alone: the old condition, the whole cover, began with the cell's term
    const std::string old_routing {
        "|| ((!(p_s__1 == null)) && ((res == loc(member(p_s__1, 0), 0)) || (res == loc(member(p_s__1, 1), 0))))) ? "
        "((res =="};
    const std::string new_routing {
        "((!(p_s__1 == null)) && ((res == loc(member(p_s__1, 0), 0)) || (res == loc(member(p_s__1, 1), 0)))) ? "
        "((res == loc(member(p_s__1, 0), 0)) ? "};
    lc("s16a_route_nobody_free",
       "a cell beside a two-leaf structure without a body: the clause of *r names *r, and the caller frees it",
       [=](Kit& k)
       {
           route_clause(k, false);
           k.text_checks.push_back(
               s11a_line_holds("the routing under the leaf terms alone in the clause", {"ensures", new_routing}));
           k.text_checks.push_back(s16a_no_line_holds("the routing under the whole cover", {"ensures", old_routing}));
       });
    lc("s16a_route_nobody_leak", "the same caller without the free: the block it dropped is reported (leak)",
       [=](Kit& k)
       {
           k.fail("leak", route_clause(k, true), 1U, "", "may return while it still owns");
       });

    // int *make(owning int *p, owning struct two *s) requires(p != NULL && s != NULL) ensures(r, r != NULL && owns(*r) && *r == 5), no body, `struct two { int a; int b; }`: the value fact
    // is `*r`'s.  use: `c = 0; v = {0, 0}; q = make(&c, &v); if (q == &c) { check(...); }`: mode 0 `*q == 5` (the contract's own fact), mode 1 `v.b == 5` (not given: the old routing
    // stated it where `q == &c`)
    const auto route_value = [=](Kit& k, int mode) -> SrcLoc
    {
        const Type pi {k.ptr(k.i32)};
        StructType* S {k.strukt("two", {{"a", k.i32}, {"b", k.i32}})};
        const Type ps {k.ptr(k.st(S))};
        Function* mk {k.fn("make", pi, {{"p", pi}, {"s", ps}})};
        k.trusted(mk);
        k.req(mk, implicit_param(k, mk, 0, pi, 0));
        k.req(mk, implicit_param(k, mk, 1, ps, 1));
        k.req(mk, k.land(k.ne(k.F(mk, 0), k.nul(pi)), k.ne(k.F(mk, 1), k.nul(ps))));
        k.ens(mk, implicit_param(k, mk, 0, pi, 0));
        k.ens(mk, implicit_param(k, mk, 1, ps, 1));
        k.ens(mk, k.land(k.land(k.ne(k.R(mk), k.nul(pi)), k.b.atom(AtomKind::Owns, k.b.text(k.R(mk), "r"), 2, k.at())),
                         k.eq(k.deref(k.R(mk)), N(k, "5"))));
        k.done(mk);
        Function* use {k.fn("use", k.vd)};
        Var* c {k.cell(use, "c", k.i32)};
        Var* v {k.scell(use, "v", S)};
        Var* q {k.local(use, "q", pi)};
        const Expr* fact {mode == 0 ? k.eq(k.deref(k.pn(q)), N(k, "5")) : k.eq(k.leaf(k.addr(v), 1), N(k, "5"))};
        const Stmt* chk {k.chk(fact)};
        use->body = k.blkc({k.decl(c, N(k, "0")), k.decl(v, nullptr), k.lstore(k.addr(v), 0, N(k, "0")),
                            k.lstore(k.addr(v), 1, N(k, "0")), k.decl(q, k.call(mk, {k.addr(c), k.addr(v)})),
                            k.iff(k.eq(k.pn(q), k.addr(c)), k.blk({chk}))});
        k.done(use);
        return chk->loc;
    };
    lc("s16a_route_nobody_value",
       "the same shape with a value fact `*r == 5`: the caller learns it of the cell it was given back",
       [=](Kit& k)
       {
           route_value(k, 0);
           k.text_checks.push_back(
               s11a_line_holds("the routing under the leaf terms alone in the value fact", {"ensures", new_routing}));
           k.text_checks.push_back(s16a_no_line_holds("the routing under the whole cover", {"ensures", old_routing}));
       });
    lc("s16a_route_nobody_value_other",
       "the same caller cannot learn that the structure's last leaf is 5 where `*r` is its cell (check)",
       [=](Kit& k)
       {
           k.fail("check", route_value(k, 1));
       });

    // int **where(void) ensures(r, r != NULL && owns(*r)) ensures(*r == NULL || owns_block(*r)) over `static struct cell s` (no owning member) and `static int *g`, both implicit `owns`: the
    // cover is `r == &g || r == &s.m || r == &s.k`.  The body returns `&g` with a fresh block (mode 0), or with `g = &gi` (mode 1, not a block it holds)
    const auto route_body = [=](Kit& k, int mode) -> SrcLoc
    {
        const Type pi {k.ptr(k.i32)};
        const Type ppi {k.ptr(pi)};
        StructType* S {k.strukt("cell", {{"m", pi}, {"k", pi}})};
        Function* m {heap_alloc_view(k, "calloc", k.i32, true)};
        Global* gi {k.prog.add_global("gi", k.i32, k.at())};
        Function* f {k.fn("where", ppi)};
        Global* s {k.prog.add_global("s", k.st(S), k.at(), f)};
        static_leaves(k, s, "pp");
        Global* g {k.prog.add_global("g", pi, k.at(), f)};
        g->init_kind = Global::Init::Null;
        const auto sa = [&]()
        {
            return k.b.global_addr(s, k.at());
        };
        const auto ga = [&]()
        {
            return k.b.global_addr(g, k.at());
        };
        k.req(f, k.b.global_atom(AtomKind::Owns, sa(), 0, k.at(), true));
        k.req(f, k.b.global_atom(AtomKind::Owns, ga(), 1, k.at(), true));
        k.ens(f, k.b.global_atom(AtomKind::Owns, sa(), 0, k.at(), true));
        k.ens(f, k.b.global_atom(AtomKind::Owns, ga(), 1, k.at(), true));
        k.ens(f, k.land(k.ne(k.R(f), k.nul(ppi)), k.b.atom(AtomKind::Owns, k.b.text(k.R(f), "r"), 2, k.at())));
        k.ens(f, closure(
                     k,
                     [&]()
                     {
                         return k.b.text(k.deref(k.R(f)), "*r");
                     },
                     pi));
        const Stmt* st {mode == 0 ? k.store(ga(), k.call(m, {})) : k.store(ga(), k.b.global_addr(gi, k.at()))};
        const Stmt* rs {k.ret(ga())};
        f->body = k.blkc({st, rs});
        k.done(f);
        return rs->loc;
    };
    lc("s16a_route_body_held",
       "a body returning &g of a static cell beside a two-leaf static structure, holding g's block: the clause of *r names *r",
       [=](Kit& k)
       {
           route_body(k, 0);
           k.text_checks.push_back(s11a_line_holds("the clause as written in the postcondition",
                                                   {"ensures (!(", ".tok", "loc(member(loc(GB_where__s__"}));
           k.text_checks.push_back(s16a_no_line_holds("the routing under the whole cover",
                                                      {"ensures", "|| (res == loc(GB_where__g__", "))) ? ((res =="}));
       });
    lc("s16a_route_body_unheld", "the same with `g = &gi`: the body does not hold the block it hands over (permission)",
       [=](Kit& k)
       {
           k.fail_only("permission", route_body(k, 1), 5U, 1U, "whole allocation `*r`");
       });

    // a cover of leaf terms only (one structure, two leaves, no cell) keeps its routing: the condition is the whole cover, which is the leaf terms
    const auto route_leaves = [=](Kit& k)
    {
        const Type pi {k.ptr(k.i32)};
        StructType* S {k.strukt("two", {{"a", k.i32}, {"b", k.i32}})};
        const Type ps {k.ptr(k.st(S))};
        Function* mk {k.fn("make", pi, {{"s", ps}})};
        k.trusted(mk);
        k.req(mk, implicit_param(k, mk, 0, ps, 0));
        k.req(mk, k.ne(k.F(mk, 0), k.nul(ps)));
        k.ens(mk, implicit_param(k, mk, 0, ps, 0));
        k.ens(mk, k.land(k.land(k.ne(k.R(mk), k.nul(pi)), k.b.atom(AtomKind::Owns, k.b.text(k.R(mk), "r"), 1, k.at())),
                         k.eq(k.deref(k.R(mk)), N(k, "5"))));
        k.done(mk);
        Function* use {k.fn("use", k.vd)};
        Var* v {k.scell(use, "v", S)};
        Var* q {k.local(use, "q", pi)};
        use->body = k.blkc({k.decl(v, nullptr), k.lstore(k.addr(v), 0, N(k, "0")), k.lstore(k.addr(v), 1, N(k, "0")),
                            k.decl(q, k.call(mk, {k.addr(v)})), k.chk(k.eq(k.deref(k.pn(q)), N(k, "5")))});
        k.done(use);
    };
    lc("s16a_route_leaves_only", "a cover of leaf terms only keeps its routing: `*r == 5` through the leaf r names",
       [=](Kit& k)
       {
           route_leaves(k);
           k.text_checks.push_back(s11a_line_holds(
               "the routing under the two leaf equalities",
               {"ensures",
                "(((!(p_s__0 == null)) && ((res == loc(member(p_s__0, 0), 0)) || (res == loc(member(p_s__0, 1), 0)))) "
                "? ((res == loc(member(p_s__0, 0), 0)) ? "}));
       });
}

} // namespace
