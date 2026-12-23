// (included by selftest.cpp) S11 Part A (record 0065 item 19, "Amended by S11", 19a): the one-cell place of a pointer local of an array-allocated type beside its range place, under
// `B != null && !tk_<tag>` and the apart conjuncts.  The cases are named `s11a_*`; each verify case has a twin that fails for one reason, and each pins a guard or a line of the place in the
// emitted Viper.  The unit is array-allocated for `int` by the counted view (`heap_alloc_counted_view`).
namespace {

// The guard of the one-cell place of the pointer local `name`: the text of its first permission invariant before ` ==> (acc(`; "" when there is none
std::string s11a_cell_guard(const std::string& t, const std::string& name)
{
    size_t at {0U};
    while ((at = t.find("invariant ", at)) != std::string::npos)
    {
        const std::string line {t.substr(at + 10U, t.find('\n', at) - at - 10U)};
        at += 10U;
        const bool mine {line.find("(acc(v_" + name + "__") != std::string::npos ||
                         line.find("(acc(hb_v_" + name + "__") != std::string::npos};
        const size_t arrow {line.find(" ==> (acc(")};
        if (mine && arrow != std::string::npos && line.find(", kv_h") != std::string::npos)
        {
            return line.substr(0U, arrow);
        }
    }
    return std::string {};
}

// `""` when the guard of `name`'s one-cell place holds every one of `parts` and none of `absent`
std::function<std::string(const std::string&)> s11a_guard_holds(const std::string& name, std::vector<std::string> parts,
                                                                std::vector<std::string> absent = {})
{
    return [=](const std::string& t) -> std::string
    {
        const std::string g {s11a_cell_guard(t, name)};
        if (g.empty())
        {
            return "no one-cell place of " + name;
        }
        for (const std::string& p : parts)
        {
            if (g.find(p) == std::string::npos)
            {
                return "the guard of the one-cell place of " + name + " lacks `" + p + "`: " + g;
            }
        }
        for (const std::string& a : absent)
        {
            if (g.find(a) != std::string::npos)
            {
                return "the guard of the one-cell place of " + name + " holds `" + a + "`: " + g;
            }
        }
        return std::string {};
    };
}

// `""` when some line of the emitted text holds every one of `parts`, in any order
std::function<std::string(const std::string&)> s11a_line_holds(const std::string& what, std::vector<std::string> parts)
{
    return [=](const std::string& t) -> std::string
    {
        for (size_t at {0U}; at < t.size();)
        {
            const size_t end {std::min(t.find('\n', at), t.size())};
            const std::string line {t.substr(at, end - at)};
            at = end + 1U;
            bool all {true};
            for (const std::string& p : parts)
            {
                all = all && line.find(p) != std::string::npos;
            }
            if (all)
            {
                return std::string {};
            }
        }
        return "no line holds " + what;
    };
}

enum class S11aShape
{
    Member,
    TokenHeld,
    ArrayAndMember,
    Either,
    RangeParam,
    ArrayPart,
    CellParamAlias,
    Stepped,
    InvariantReads,
    InvariantReadsWrong,
    WrittenSite
};

void define_s11a_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.b.text(k.num(k.i32, v), v);
    };
    auto PI = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    auto notnull = [](Kit& k, const Var* p, Type t)
    {
        return k.ne(k.pn(p), k.nul(t));
    };

    // `void f(..., int c, int n) requires(1 <= n && n <= 100)`: `s = malloc()` of `struct pair { int a; int b; }`, then under `s != NULL` the shape's pointer and a loop `while (i < n)` of it,
    // then `check(false)` when `vac` (its position is returned).  Every shape keeps `r = &s->b` (a cell the function holds without a token of its own) but TokenHeld:
    //    Member           the loop writes *r
    //    TokenHeld        p = malloc_n(n); the loop writes *p (p holds its block's token: its one-cell place is off)
    //    ArrayAndMember   p = malloc_n(n); the loop writes p[i] and *r
    //    Either           p = malloc_n(n); if (c != 0) r = p; the loop writes *r
    //    RangeParam       `int *a` with owns_range(a, n); the loop writes *r = a[i]
    //    ArrayPart        t = malloc() of `struct q { int m; int a[3]; }`; the loop writes t->m and *r
    //    CellParamAlias   `int *x` with owns(*x); r = x; the loop writes *r
    //    Stepped          r0 = r; the loop assigns r = r (its base is the entry ghost) under the invariant r == r0, and writes *r
    //    InvariantReads   *r = 0 before the loop, invariant *r == 0, the loop writes *r = 0 (Wrong: the invariant *r == 1)
    //    WrittenSite      `struct box *t` with owns_block(t); u = t; invariant owns_block(u); the loop writes *r and u->v
    const auto shape = [=](Kit& k, S11aShape sh, bool vac) -> SrcLoc
    {
        const bool has_arr {sh == S11aShape::TokenHeld || sh == S11aShape::ArrayAndMember || sh == S11aShape::Either};
        const bool wsite {sh == S11aShape::WrittenSite};
        const bool inv_reads {sh == S11aShape::InvariantReads || sh == S11aShape::InvariantReadsWrong};
        StructType* S {k.strukt("pair", {{"a", k.i32}, {"b", k.i32}})};
        const Type ps {k.ptr(k.st(S))};
        Function* ms {heap_alloc_view(k, "malloc", k.st(S), false)};
        Function* fs {heap_free_view(k, k.st(S))};
        // the counted view makes `int` array-allocated in the unit, whether or not the function allocates an array
        Function* m {heap_alloc_counted_view(k, "malloc", k.i32)};
        Function* fr {heap_free_array_view(k, k.i32)};
        StructType* Q {nullptr};
        Function* mq {nullptr};
        Function* fq {nullptr};
        if (sh == S11aShape::ArrayPart)
        {
            Q = k.strukt("parts", {{"m", k.i32}, {"a", k.prog.array_of(k.i32, 3U)}});
            mq = heap_alloc_view(k, "malloc", k.st(Q), false);
            fq = heap_free_view(k, k.st(Q));
        }
        StructType* B {wsite ? k.strukt("box", {{"v", k.i32}}) : nullptr};
        std::vector<Kit::P> params;
        if (sh == S11aShape::RangeParam)
        {
            params.push_back({"a", PI(k)});
        }
        if (sh == S11aShape::CellParamAlias)
        {
            params.push_back({"x", PI(k)});
        }
        if (wsite)
        {
            params.push_back({"t", k.ptr(k.st(B))});
        }
        params.push_back({"c", k.i32});
        params.push_back({"n", k.i32});
        Function* f {k.fn("f", k.vd, params)};
        const int ci {static_cast<int>(params.size()) - 2};
        const int ni {static_cast<int>(params.size()) - 1};
        auto ext = [&](int i)
        {
            return k.b.text(k.F(f, i), params[static_cast<size_t>(i)].name);
        };
        if (sh == S11aShape::RangeParam)
        {
            const auto ro = [&]()
            {
                return k.b.range_atom(AtomKind::OwnsRange, ext(0), ext(ni), 0, k.at());
            };
            k.req(f, ro());
            k.ens(f, ro());
        }
        if (sh == S11aShape::CellParamAlias)
        {
            k.req(f, k.b.atom(AtomKind::Owns, ext(0), 0, k.at()));
            k.ens(f, k.b.atom(AtomKind::Owns, ext(0), 0, k.at()));
        }
        if (wsite)
        {
            k.req(f, k.b.atom(AtomKind::OwnsBlock, ext(0), -1, k.at()));
            k.ens(f, k.b.atom(AtomKind::OwnsBlock, ext(0), -1, k.at()));
        }
        k.req(f, k.le(N(k, "1"), k.F(f, ni)));
        k.req(f, k.le(k.F(f, ni), N(k, "100")));
        Var* s {k.local(f, "s", ps)};
        Var* p {k.local(f, "p", PI(k))};
        // (`t` before `r`: the part of `t` is then the first of the loop's parts, and the split of r's one-cell place against it must stand after the holders' splits)
        Var* t {Q != nullptr ? k.local(f, "t", k.ptr(k.st(Q))) : nullptr};
        Var* r {k.local(f, "r", PI(k))};
        Var* u {wsite ? k.local(f, "u", k.ptr(k.st(B))) : nullptr};
        Var* i {k.local(f, "i", k.i32)};
        // (declared after `r`: its place is then the one that is off where the two name one cell)
        Var* r0 {sh == S11aShape::Stepped ? k.local(f, "r0", PI(k)) : nullptr};

        std::vector<const Stmt*> in; // under s != NULL (and, with an array, p != NULL)
        in.push_back(k.lstore(k.pn(s), 0, k.num(k.i32, "0")));
        in.push_back(k.lstore(k.pn(s), 1, k.num(k.i32, "0")));
        if (sh == S11aShape::CellParamAlias)
        {
            in.push_back(k.decl(r, k.pn(f->param_var(0))));
        }
        else if (sh != S11aShape::TokenHeld)
        {
            in.push_back(k.decl(r, k.mem(k.pn(s), 1)));
        }
        if (sh == S11aShape::Either)
        {
            in.push_back(k.iff(k.ne(k.pv(f, ci), k.num(k.i32, "0")), k.blk({k.asg(r, k.pn(p))})));
        }
        if (r0 != nullptr)
        {
            in.push_back(k.decl(r0, k.pn(r)));
        }
        if (inv_reads)
        {
            in.push_back(k.store(k.pn(r), k.num(k.i32, "0")));
        }
        if (wsite)
        {
            in.push_back(k.decl(u, k.pn(f->param_var(0))));
        }
        std::vector<Clause> inv {k.cl(k.range(k.v(i), k.i32, "0", "100")), k.cl(k.le(k.v(i), k.pv(f, ni)))};
        std::vector<const Stmt*> body;
        if (sh == S11aShape::Stepped)
        {
            inv.push_back(k.cl(k.eq(k.pn(r), k.pn(r0))));
            body.push_back(k.asg(r, k.pn(r)));
        }
        if (sh == S11aShape::TokenHeld)
        {
            body.push_back(k.store(k.pn(p), k.v(i)));
        }
        else if (sh == S11aShape::ArrayAndMember)
        {
            body.push_back(k.store(k.b.elem_addr(k.pn(p), k.v(i), k.at()), k.v(i)));
            body.push_back(k.store(k.pn(r), k.v(i)));
        }
        else if (sh == S11aShape::RangeParam)
        {
            body.push_back(k.store(k.pn(r), k.deref(k.b.elem_addr(k.pn(f->param_var(0)), k.v(i), k.at()))));
        }
        else if (inv_reads)
        {
            const Expr* rd {k.eq(k.deref(k.pn(r)), k.num(k.i32, sh == S11aShape::InvariantReadsWrong ? "1" : "0"))};
            inv.push_back(k.cl(rd));
            body.push_back(k.store(k.pn(r), k.num(k.i32, "0")));
        }
        else
        {
            if (sh == S11aShape::ArrayPart)
            {
                body.push_back(k.lstore(k.pn(t), 0, k.v(i)));
            }
            if (wsite)
            {
                inv.push_back(k.cl(k.b.atom(AtomKind::OwnsBlock, k.pn(u), -1, k.at())));
                body.push_back(k.lstore(k.pn(u), 0, k.num(k.i32, "3")));
            }
            body.push_back(k.store(k.pn(r), k.v(i)));
        }
        body.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
        in.push_back(k.decl(i, N(k, "0")));
        const Stmt* lp {k.whl(k.lt(k.v(i), k.pv(f, ni)), inv, {k.cl(k.sub(k.pv(f, ni), k.v(i)))}, k.blkc(body))};
        in.push_back(lp);
        SrcLoc where {lp->loc};
        if (sh == S11aShape::InvariantReadsWrong)
        {
            where = inv.back().loc;
        }
        if (vac)
        {
            const Stmt* v {k.chk(k.no())};
            where = v->loc;
            in.push_back(v);
        }
        std::vector<const Stmt*> inner {in};
        if (has_arr)
        {
            inner.push_back(k.es(k.call(fr, {k.pn(p)})));
            inner = {k.decl(p, k.call(m, {k.pv(f, ni)})), k.iff(notnull(k, p, PI(k)), k.blk(inner))};
        }
        if (Q != nullptr)
        {
            inner.push_back(k.es(k.call(fq, {k.pn(t)})));
            inner = {k.decl(t, k.call(mq, {})), k.iff(notnull(k, t, k.ptr(k.st(Q))), k.blk(inner))};
        }
        inner.push_back(k.es(k.call(fs, {k.pn(s)})));
        f->body = k.blkc({k.decl(s, k.call(ms, {})), k.iff(notnull(k, s, ps), k.blk(inner))});
        k.done(f);
        return where;
    };

    // `void f()`: `w = malloc()` of one int in a unit with the counted view; `*w = 0; owning int *v = NULL;` then the loop of tests/memory/owning_loop_handoff_read.c: `v = w` in one iteration, and
    // `*w` read in every one (the owner's flag clause, record 0054 item 3 (e), is what keeps it initialized once the owner holds the block), then `free(v)`
    const auto handoff = [=](Kit& k, bool vac) -> SrcLoc
    {
        Function* one {heap_alloc_view(k, "malloc", k.i32, false)};
        Function* m {heap_alloc_counted_view(k, "malloc", k.i32)};
        (void)m;
        Function* fr {heap_free_array_view(k, k.i32)};
        Function* ab {k.abort_fn()};
        Function* f {k.fn("f", k.vd)};
        Var* w {k.local(f, "w", PI(k))};
        Var* v {k.local(f, "v", PI(k))};
        v->owning = true;
        Var* i {k.local(f, "i", k.i32)};
        const Expr* null {k.nul(PI(k))};
        std::vector<const Stmt*> body {
            k.iff(k.land(k.eq(k.v(i), N(k, "2")), k.eq(k.pn(v), null)), k.blk({k.asg(v, k.pn(w))})),
            k.iff(k.ne(k.deref(k.pn(w)), N(k, "0")), k.blk({k.es(k.call(ab, {}))})),
            k.asg(i, k.add(k.v(i), N(k, "1")))};
        const Stmt* lp {k.whl(
            k.lt(k.v(i), N(k, "4")),
            {k.cl(k.range(k.v(i), k.i32, "0", "4")), k.cl(k.lor(k.lt(k.v(i), N(k, "3")), k.ne(k.pn(v), k.nul(PI(k)))))},
            {k.cl(k.sub(N(k, "4"), k.v(i)))}, k.blkc(body))};
        std::vector<const Stmt*> top {
            k.decl(w, k.call(one, {})),  k.iff(k.eq(k.pn(w), k.nul(PI(k))), k.blk({k.ret(nullptr)})),
            k.store(k.pn(w), N(k, "0")), k.decl(v, k.nul(PI(k))),
            k.decl(i, N(k, "0")),        lp};
        SrcLoc where {lp->loc};
        if (vac)
        {
            const Stmt* c {k.chk(k.no())};
            where = c->loc;
            top.push_back(c);
        }
        top.push_back(k.es(k.call(fr, {k.pn(v)})));
        f->body = k.blkc(top);
        k.done(f);
        return where;
    };
    // `void f()`: `p = malloc_n(n)` of int and `c = malloc_n(n)` of signed char, both used by one loop: two whole places of two types, whose base split `p == c` stays
    const auto two_types = [=](Kit& k, bool vac) -> SrcLoc
    {
        Function* mi {heap_alloc_counted_view(k, "malloc", k.i32)};
        Function* mc {heap_alloc_counted_view(k, "malloc", k.i8)};
        Function* fi {heap_free_array_view(k, k.i32)};
        Function* fc {heap_free_array_view(k, k.i8)};
        Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
        k.req(f, k.le(N(k, "1"), k.F(f, 0)));
        k.req(f, k.le(k.F(f, 0), N(k, "100")));
        Var* p {k.local(f, "p", PI(k))};
        Var* c {k.local(f, "c", k.ptr(k.i8))};
        Var* i {k.local(f, "i", k.i32)};
        std::vector<const Stmt*> body {k.store(k.pn(p), k.v(i)), k.store(k.pn(c), k.num(k.i8, "1")),
                                       k.asg(i, k.add(k.v(i), N(k, "1")))};
        const Stmt* lp {k.whl(k.lt(k.v(i), k.pv(f, 0)),
                              {k.cl(k.range(k.v(i), k.i32, "0", "100")), k.cl(k.le(k.v(i), k.pv(f, 0)))},
                              {k.cl(k.sub(k.pv(f, 0), k.v(i)))}, k.blkc(body))};
        std::vector<const Stmt*> in {k.decl(i, N(k, "0")), lp};
        SrcLoc where {lp->loc};
        if (vac)
        {
            const Stmt* v {k.chk(k.no())};
            where = v->loc;
            in.push_back(v);
        }
        in.push_back(k.es(k.call(fc, {k.pn(c)})));
        std::vector<const Stmt*> held {k.decl(c, k.call(mc, {k.pv(f, 0)})),
                                       k.iff(notnull(k, c, k.ptr(k.i8)), k.blk(in)), k.es(k.call(fi, {k.pn(p)}))};
        f->body = k.blkc({k.decl(p, k.call(mi, {k.pv(f, 0)})), k.iff(notnull(k, p, PI(k)), k.blk(held))});
        k.done(f);
        return where;
    };

    const auto verifies = [=](const char* name, const char* doc, S11aShape sh,
                              std::vector<std::function<std::string(const std::string&)>> checks)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               shape(k, sh, false);
               for (const auto& c : checks)
               {
                   k.text_checks.push_back(c);
               }
           });
    };
    const auto vacuity = [=](const char* name, const char* doc, S11aShape sh)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               k.fail("check", shape(k, sh, true));
           });
    };

    verifies("s11a_cell_member",
             "r = &s->b of a heap structure the loop does not name, beside an int view: r's one-cell place holds it",
             S11aShape::Member, {s11a_guard_holds("r", {"(v_r__", " != null) && (!tk_h"}, {" != v_p__", "block_of("})});
    vacuity("s11a_cell_member_vacuity", "the same with check(false) after the loop: it fails", S11aShape::Member);
    verifies(
        "s11a_cell_token_held",
        "a loop writes *p of the block p holds the token of: p's one-cell place is off, its range place carries",
        S11aShape::TokenHeld,
        {s11a_guard_holds("p", {"(v_p__", " != null) && (!tk_h"}),
         s11a_line_holds("the range place of p on where the token is held", {" && tk_h", "acc(loc(block_of(v_p__"})});
    vacuity("s11a_cell_token_held_vacuity", "the same with check(false) after the loop: it fails",
            S11aShape::TokenHeld);
    verifies("s11a_array_and_member",
             "p[i] and *r = &s->b in one loop: the range place of p and the one-cell place of r",
             S11aShape::ArrayAndMember,
             {s11a_guard_holds("r", {"(!tk_h", " != v_p__", "==> (block_of(v_r__"}),
              s11a_guard_holds("p", {"(!tk_h", "==> (block_of(v_p__"})});
    vacuity("s11a_array_and_member_vacuity", "the same with check(false) after the loop: it fails",
            S11aShape::ArrayAndMember);
    verifies("s11a_either", "r is &s->b or p by a parameter: one of r's two places is on", S11aShape::Either,
             {s11a_guard_holds("r", {"(!tk_h"}), s11a_line_holds("the range place of r on where the token is held",
                                                                 {" && tk_h", "acc(loc(block_of(v_r__"})});
    vacuity("s11a_either_vacuity", "the same with check(false) after the loop: it fails", S11aShape::Either);
    verifies("s11a_beside_range_param",
             "*r = a[i] with a range parameter a: r's one-cell place stands outside the range of a",
             S11aShape::RangeParam, {s11a_guard_holds("r", {"(!tk_h", "(!(((block_of(v_r__", "offset_of(p_a__0)"})});
    vacuity("s11a_beside_range_param_vacuity", "the same with check(false) after the loop: it fails",
            S11aShape::RangeParam);
    verifies(
        "s11a_beside_array_part",
        "t->m and *r with a heap structure that has an array member: r's place is apart from the part's block",
        S11aShape::ArrayPart,
        {s11a_guard_holds("r", {"(!tk_h", "(block_of(v_r__", ") != block_of(t__"}),
         [](const std::string& t) -> std::string
         {
             const size_t mine {t.find("if (block_of(v_r__")};
             const size_t part {mine == std::string::npos ? mine : t.find(") == block_of(t__", mine)};
             const size_t held {t.find("if (block_of(loc(member(v_s__")};
             const size_t holder {held == std::string::npos ? held : t.find(") == block_of(t__", held)};
             return part != std::string::npos && holder != std::string::npos && holder < part
                        ? std::string {}
                        : "expected the split of r's one-cell place against the part of t after the holders' splits";
         }});
    vacuity("s11a_beside_array_part_vacuity", "the same with check(false) after the loop: it fails",
            S11aShape::ArrayPart);
    verifies("s11a_cell_param_alias",
             "r = x of a parameter with owns(*x): x's place holds the cell, r's one-cell place is apart from it",
             S11aShape::CellParamAlias, {s11a_guard_holds("r", {"(!tk_h", " != p_x__0"})});
    vacuity("s11a_cell_param_alias_vacuity", "the same with check(false) after the loop: it fails",
            S11aShape::CellParamAlias);
    verifies("s11a_stepped", "the loop assigns r = r: r's one-cell place is on its entry ghost", S11aShape::Stepped,
             {s11a_guard_holds("r", {"(hb_v_r__", " != null) && (!tk_h"})});
    vacuity("s11a_stepped_vacuity", "the same with check(false) after the loop: it fails", S11aShape::Stepped);
    verifies("s11a_invariant_reads", "the invariant *r == 0 reads the cell through r's one-cell place, under !tk",
             S11aShape::InvariantReads,
             {s11a_line_holds("the read arm of r's one-cell place under !tk",
                              {"invariant ", "(!tk_h", " == v_r__", "(kv_h", "? v_r__"})});
    lc("s11a_invariant_reads_wrong", "the invariant *r == 1 fails at the loop's entry",
       [=](Kit& k)
       {
           k.fail("invariant-entry", shape(k, S11aShape::InvariantReadsWrong, false));
       });
    verifies("s11a_written_site",
             "a written owns_block(u) in the invariant beside r = &s->b: the site's cells are apart from r's place",
             S11aShape::WrittenSite,
             {s11a_line_holds("the separation of the written site's cell from r's one-cell place",
                              {"invariant (v_u__", "(!tk_h", " != v_r__"})});
    vacuity("s11a_written_site_vacuity", "the same with check(false) after the loop: it fails", S11aShape::WrittenSite);
    lc("s11a_owner_flag",
       "v = w hands w's block to an owner inside the loop: the owner's flag follows the block in an int-view unit",
       [=](Kit& k)
       {
           handoff(k, false);
           k.text_checks.push_back(s11a_line_holds("the owner's flag clause from the one-cell place of w",
                                                   {"invariant ", "&& ds_h", "==> v_v__", ".d_int"}));
       });
    lc("s11a_owner_flag_vacuity", "the same with check(false) after the loop: it fails",
       [=](Kit& k)
       {
           k.fail("check", handoff(k, true));
       });
    lc("s11a_int_and_char", "p of int and c of signed char, both of counted views, in one loop: the split p == c stays",
       [=](Kit& k)
       {
           two_types(k, false);
           k.text_checks.push_back(s11a_line_holds("the split of the two places", {"if (v_p__", " == v_c__"}));
           k.text_checks.push_back(s11a_guard_holds("p", {"(!tk_h"}));
           k.text_checks.push_back(s11a_guard_holds("c", {"(!tk_h"}));
       });
    lc("s11a_int_and_char_vacuity", "the same with check(false) after the loop: it fails",
       [=](Kit& k)
       {
           k.fail("check", two_types(k, true));
       });
}

} // namespace
