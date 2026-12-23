// (included by selftest.cpp) S16 (record 0065 item 19, "Amended by S16", 19d; question 763): a null test on the OTHER root in the receiver disjointness of a loop's value places.  The cases are named
// `s16b_*`; each shape is a correct loop that writes a cell beside a structure root that may be null at the loop's entry, with a vacuity twin (`check(false)` after the loop).  The text checks pin
// the tested conjunct (`s11a_line_holds`, selftest_cases75.inc); the last shape pins that a global's own address, which is never null, gets no test.
namespace {

enum class S16bShape
{
    Local,
    Param,
    Global,
    Loaded,
    GlobalRoot
};

// `""` when no line of the emitted text holds every one of `parts`
std::function<std::string(const std::string&)> s16b_no_line_holds(const std::string& what,
                                                                  std::vector<std::string> parts)
{
    const auto holds = s11a_line_holds(what, std::move(parts));
    return [=](const std::string& t) -> std::string
    {
        return holds(t).empty() ? "a line holds " + what : std::string {};
    };
}

void define_s16b_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.b.text(k.num(k.i32, v), v);
    };

    // The shapes.  The root that may be null is the one the places of the others ask about: it comes first in the order of the places.
    //    Local       `void f(int c)`: `struct pair *p = NULL; if (c != 0) p = malloc(); int *x = malloc()`; the loop writes p->a under `p != NULL`, and *x: the cell place of `x` is apart from the
    //                members of `p` only where `p` is not null
    //    Param       `void f(struct pair *o, int *x) requires(o == NULL || owns(*o)) requires(owns(*x))`: the same loop over the parameters
    //    Global      `int g; void f(struct box *o) requires(o == NULL || owns(*o)) requires(owns(g))`, one member: the null test is the whole guard of the place of `g`
    //    Loaded      `void f(struct pair **pq) requires(owns(*pq)) requires(*pq == NULL || owns(**pq))`, then `int *x = malloc()`: the other root is a load, a derived key
    //    GlobalRoot  `int g; void f() requires(owns(g))`, then `int *x = malloc()`; the loop writes g and *x: the other root of x's conjunct is g's own address, never null
    const auto shape = [=](Kit& k, S16bShape sh, bool vacuity) -> SrcLoc
    {
        const bool one_member {sh == S16bShape::Global};
        StructType* S {one_member ? k.strukt("box", {{"v", k.i32}}) : k.strukt("pair", {{"a", k.i32}, {"b", k.i32}})};
        const Type ps {k.ptr(k.st(S))};
        const Type pi {k.ptr(k.i32)};
        Function* msh {nullptr};
        Function* fsh {nullptr};
        Function* mi {nullptr};
        Function* fi {nullptr};
        if (sh == S16bShape::Local)
        {
            msh = heap_alloc_view(k, "malloc", k.st(S), false);
            fsh = heap_free_view(k, k.st(S));
        }
        if (sh == S16bShape::Local || sh == S16bShape::Loaded || sh == S16bShape::GlobalRoot)
        {
            mi = heap_alloc_view(k, "malloc", k.i32, false);
            fi = heap_free_view(k, k.i32);
        }
        Global* g {nullptr};
        if (sh == S16bShape::Global || sh == S16bShape::GlobalRoot)
        {
            g = k.prog.add_global("g", k.i32, k.at(), nullptr);
            g->init = k.num(k.i32, "0");
            g->value = "0";
        }
        std::vector<Kit::P> params;
        if (sh == S16bShape::Local)
        {
            params = {{"c", k.i32}};
        }
        else if (sh == S16bShape::Param)
        {
            params = {{"o", ps}, {"x", pi}};
        }
        else if (sh == S16bShape::Global)
        {
            params = {{"o", ps}};
        }
        else if (sh == S16bShape::Loaded)
        {
            params = {{"pq", k.ptr(ps)}};
        }
        Function* f {k.fn("f", k.vd, params)};
        auto ext = [&](int i)
        {
            return k.b.text(k.F(f, i), params[static_cast<size_t>(i)].name);
        };
        auto owns = [&](const Expr* e, int id)
        {
            return k.b.atom(AtomKind::Owns, e, id, k.at());
        };
        auto global_owns = [&]()
        {
            // the permission atoms of the `requires` are numbered in order: after o's where there is one
            return k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), sh == S16bShape::Global ? 1 : 0, k.at());
        };
        if (sh == S16bShape::Local)
        {
            k.req(f, k.le(N(k, "0"), k.F(f, 0)));
            k.req(f, k.le(k.F(f, 0), N(k, "1")));
        }
        if (sh == S16bShape::Param || sh == S16bShape::Global)
        {
            const auto maybe_owns = [&]()
            {
                return k.lor(k.eq(ext(0), k.nul(ps)), owns(ext(0), 0));
            };
            k.req(f, maybe_owns());
            k.ens(f, maybe_owns());
        }
        if (sh == S16bShape::Param)
        {
            k.req(f, owns(ext(1), 1));
            k.ens(f, owns(ext(1), 1));
        }
        if (sh == S16bShape::Global || sh == S16bShape::GlobalRoot)
        {
            k.req(f, global_owns());
            k.ens(f, global_owns());
        }
        if (sh == S16bShape::Loaded)
        {
            k.req(f, owns(ext(0), 0));
            k.req(f, k.lor(k.eq(k.deref(ext(0)), k.nul(ps)), owns(k.deref(ext(0)), 1)));
        }
        // declaration order is the order of the places: the structure pointer before the cell that asks about it
        Var* p {sh == S16bShape::Local ? k.local(f, "p", ps) : nullptr};
        Var* x {mi != nullptr ? k.local(f, "x", pi) : nullptr};
        Var* i {k.local(f, "i", k.i32)};

        std::vector<const Stmt*> body;
        const auto maybe = [&]() -> const Expr*
        {
            if (sh == S16bShape::Local)
            {
                return k.pn(p);
            }
            if (sh == S16bShape::Loaded)
            {
                return k.deref(k.pn(f->param_var(0)));
            }
            return k.pn(f->param_var(0));
        };
        if (sh != S16bShape::GlobalRoot)
        {
            body.push_back(k.iff(k.ne(maybe(), k.nul(ps)), k.blk({k.lstore(maybe(), 0, k.v(i))})));
        }
        if (g != nullptr)
        {
            body.push_back(k.store(k.b.global_addr(g, k.at()), k.v(i)));
        }
        if (x != nullptr)
        {
            body.push_back(k.store(k.pn(x), k.v(i)));
        }
        else if (sh == S16bShape::Param)
        {
            body.push_back(k.store(k.pn(f->param_var(1)), k.v(i)));
        }
        body.push_back(k.asg(i, k.add(k.v(i), N(k, "1"))));
        std::vector<const Stmt*> in {k.decl(i, N(k, "0")),
                                     k.whl(k.lt(k.v(i), N(k, "3")), {k.cl(k.range(k.v(i), k.i32, "0", "3"))},
                                           {k.cl(k.sub(N(k, "3"), k.v(i)))}, k.blkc(body))};
        SrcLoc where;
        if (vacuity)
        {
            const Stmt* c {k.chk(k.no())};
            where = c->loc;
            in.push_back(c);
        }

        std::vector<const Stmt*> top;
        if (p != nullptr)
        {
            top.push_back(k.decl(p, k.nul(ps)));
            top.push_back(k.iff(k.ne(k.pv(f, 0), N(k, "0")), k.blk({k.asg(p, k.call(msh, {}))})));
        }
        if (x != nullptr)
        {
            in.insert(in.begin(), k.store(k.pn(x), N(k, "0")));
            in.push_back(k.es(k.call(fi, {k.pn(x)})));
            top.push_back(k.decl(x, k.call(mi, {})));
            top.push_back(k.iff(k.ne(k.pn(x), k.nul(pi)), k.blk(in)));
        }
        else
        {
            top.insert(top.end(), in.begin(), in.end());
        }
        if (p != nullptr)
        {
            top.push_back(k.es(k.call(fsh, {k.pn(p)})));
        }
        f->body = k.blkc(top);
        k.done(f);
        return where;
    };

    const auto verifies = [=](const char* name, const char* doc, S16bShape sh,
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
    const auto vacuity = [=](const char* name, const char* doc, S16bShape sh)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               k.fail("check", shape(k, sh, true));
           });
    };

    verifies("s16b_local_beside_null_local",
             "a loop writes *x beside a structure local p that may be null: x's cell place stays on", S16bShape::Local,
             {s11a_line_holds("x's cell apart from the members of p only where p is not null",
                              {"invariant ", " != null) ==> (v_x__", " != loc(member(v_p__"})});
    vacuity("s16b_local_beside_null_local_vacuity", "the same with check(false) after the loop: it fails",
            S16bShape::Local);
    verifies("s16b_param_beside_null_param",
             "a loop writes *x beside a structure parameter o that may be null: x's place stays on", S16bShape::Param,
             {s11a_line_holds("x's cell apart from the members of o only where o is not null",
                              {"invariant ", "((p_o__0 != null) ==> (p_x__1 != loc(member(p_o__0, 0), 0)))"})});
    vacuity("s16b_param_beside_null_param_vacuity", "the same with check(false) after the loop: it fails",
            S16bShape::Param);
    verifies("s16b_global_beside_null_param",
             "a loop writes the global g beside a structure parameter o that may be null: the test is g's whole guard",
             S16bShape::Global,
             {s11a_line_holds("g's cell apart from the member of o only where o is not null",
                              {"invariant ((p_o__0 != null) ==> (loc(GB_g__0(), 0) != loc(member(p_o__0, 0), 0))) ==> "
                               "(acc("})});
    vacuity("s16b_global_beside_null_param_vacuity", "the same with check(false) after the loop: it fails",
            S16bShape::Global);
    verifies("s16b_local_beside_null_loaded",
             "a loop writes *x beside a structure loaded through pq that may be null: x's cell place stays on",
             S16bShape::Loaded,
             {s11a_line_holds("x's cell apart from the members of the loaded structure only where it is not null",
                              {"invariant ", " != null) ==> (v_x__", " != loc(member(eb_"})});
    vacuity("s16b_local_beside_null_loaded_vacuity", "the same with check(false) after the loop: it fails",
            S16bShape::Loaded);
    verifies("s16b_local_beside_global",
             "a loop writes the global g and *x: a global's own address is never null, the conjunct stays bare",
             S16bShape::GlobalRoot,
             {s11a_line_holds("x's cell apart from g's with no test",
                              {"invariant ", "(v_x__", " != loc(GB_g__0(), 0))) ==> (acc("}),
              s16b_no_line_holds("a null test of g's address before x's receiver",
                                 {"(loc(GB_g__0(), 0) != null) ==> (v_x__"})});
    vacuity("s16b_local_beside_global_vacuity", "the same with check(false) after the loop: it fails",
            S16bShape::GlobalRoot);
}

} // namespace
