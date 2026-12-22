// (included by selftest.cpp) S11 Part B (record 0065 item 19, "Amended by S11", 19b): a null test on the OTHER root in every disjointness of a token place, of two heap array places and of a value
// place against a heap array part.  The cases are named `s11b_*`; each shape is a correct loop beside a root that may be null at the loop's entry, with a vacuity twin (`check(false)` after the
// loop) and, where it gives the block away, a leak twin (the block the loop borrows is never freed).  The text checks pin the tested conjunct (`s11a_line_holds`, selftest_cases75.inc).
namespace {

enum class S11bShape
{
    CellPart,
    Local,
    Param,
    Loaded
};

enum class S11bTwin
{
    None,
    Vacuity,
    Leak
};

void define_s11b_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.b.text(k.num(k.i32, v), v);
    };

    // The shapes; in each the loop writes through the root that may be null only under `!= NULL`:
    //    CellPart  `void f(int *x, int c)` with owns(*x): `s = NULL; if (c != 0) s = malloc()` of `struct parts { int m; int a[3]; }`, then `t = malloc()` of the same; the loop writes *x, t->a[0]
    //              and s->a[0]: the place of `x` and the part of `t` are apart from the part of `s` only where `s` is not null.  Leak twin: no free(t)
    //    Local     `void f(int c)`: `a = NULL; if (c != 0) a = malloc()` of `struct box { int v; }`, then `b = malloc()`; the loop lends `b` to `touch(b)` (which takes and returns
    //              `owns_block(b)`) and writes a->v: the token of `b` is apart from the block of `a` only where `a` is not null.  Leak twin: no free(b)
    //    Param     `void f(struct box *a, struct box *b) requires(a == NULL || owns_block(a)) requires(owns_block(b))`: the same loop over the two copies.  Leak twin: no free(b)
    //    Loaded    `void f(struct box **pa, struct box **pb)` with owns(*pa), `*pa == NULL || owns_block(*pa)`, owns(*pb), owns_block(*pb) (two block sites through loads: two derived keys): the
    //              loop lends *pb and writes (*pa)->v.  Leak twin: no free(*pb)
    const auto shape = [=](Kit& k, S11bShape sh, S11bTwin tw) -> SrcLoc
    {
        const bool parts {sh == S11bShape::CellPart};
        StructType* S {parts ? k.strukt("parts", {{"m", k.i32}, {"a", k.prog.array_of(k.i32, 3U)}})
                             : k.strukt("box", {{"v", k.i32}})};
        const Type ps {k.ptr(k.st(S))};
        Function* ms {heap_alloc_view(k, "malloc", k.st(S), false)};
        Function* fs {heap_free_view(k, k.st(S))};
        auto owns_block = [&](const Expr* e)
        {
            return k.b.atom(AtomKind::OwnsBlock, e, -1, k.at());
        };
        Function* touch {nullptr};
        if (!parts)
        {
            touch = k.fn("touch", k.vd, {{"b", ps}});
            const auto ext = [&]()
            {
                return k.b.text(k.F(touch, 0), "b");
            };
            k.req(touch, owns_block(ext()));
            k.ens(touch, owns_block(ext()));
            touch->body = k.blkc({k.lstore(k.pn(touch->param_var(0)), 0, N(k, "1"))});
            k.done(touch);
        }
        std::vector<Kit::P> params;
        if (sh == S11bShape::CellPart)
        {
            params = {{"x", k.ptr(k.i32)}, {"c", k.i32}};
        }
        else if (sh == S11bShape::Local)
        {
            params = {{"c", k.i32}};
        }
        else if (sh == S11bShape::Param)
        {
            params = {{"a", ps}, {"b", ps}};
        }
        else
        {
            params = {{"pa", k.ptr(ps)}, {"pb", k.ptr(ps)}};
        }
        Function* f {k.fn("f", k.vd, params)};
        auto ext = [&](int i)
        {
            return k.b.text(k.F(f, i), params[static_cast<size_t>(i)].name);
        };
        if (sh == S11bShape::CellPart)
        {
            const auto cell = [&]()
            {
                return k.b.atom(AtomKind::Owns, ext(0), 0, k.at());
            };
            k.req(f, cell());
            k.ens(f, cell());
        }
        if (sh == S11bShape::Param)
        {
            k.req(f, k.lor(k.eq(ext(0), k.nul(ps)), owns_block(ext(0))));
            k.req(f, owns_block(ext(1)));
        }
        if (sh == S11bShape::Loaded)
        {
            const auto cell = [&](int i)
            {
                return k.b.atom(AtomKind::Owns, ext(i), i, k.at());
            };
            k.req(f, cell(0));
            k.req(f, k.lor(k.eq(k.deref(ext(0)), k.nul(ps)), owns_block(k.deref(ext(0)))));
            k.req(f, cell(1));
            k.req(f, owns_block(k.deref(ext(1))));
            k.ens(f, cell(0));
            k.ens(f, cell(1));
        }
        const bool has_c {sh == S11bShape::CellPart || sh == S11bShape::Local};
        if (has_c)
        {
            const int c {sh == S11bShape::CellPart ? 1 : 0};
            k.req(f, k.le(N(k, "0"), k.F(f, c)));
            k.req(f, k.le(k.F(f, c), N(k, "1")));
        }
        // the root that may be null (`a`, `s`) is declared before the other: the other's places are then the ones that ask about its block
        Var* a {sh == S11bShape::Local || sh == S11bShape::CellPart ? k.local(f, parts ? "s" : "a", ps) : nullptr};
        Var* b {sh == S11bShape::Local || sh == S11bShape::CellPart ? k.local(f, parts ? "t" : "b", ps) : nullptr};
        Var* i {k.local(f, "i", k.i32)};

        // the pointers as the body reads them
        auto maybe = [&]() -> const Expr*
        {
            if (sh == S11bShape::Param)
            {
                return k.pn(f->param_var(0));
            }
            if (sh == S11bShape::Loaded)
            {
                return k.deref(k.pn(f->param_var(0)));
            }
            return k.pn(a);
        };
        auto other = [&]() -> const Expr*
        {
            if (sh == S11bShape::Param)
            {
                return k.pn(f->param_var(1));
            }
            if (sh == S11bShape::Loaded)
            {
                return k.deref(k.pn(f->param_var(1)));
            }
            return k.pn(b);
        };

        std::vector<const Stmt*> body;
        if (parts)
        {
            body.push_back(k.store(k.pn(f->param_var(0)), k.v(i)));
            body.push_back(k.store(k.b.elem_addr(k.mem(other(), 1), N(k, "0"), k.at()), k.v(i)));
            body.push_back(k.iff(k.ne(maybe(), k.nul(ps)),
                                 k.blk({k.store(k.b.elem_addr(k.mem(maybe(), 1), N(k, "0"), k.at()), k.v(i))})));
        }
        else
        {
            body.push_back(k.es(k.call(touch, {other()})));
            body.push_back(k.iff(k.ne(maybe(), k.nul(ps)), k.blk({k.lstore(maybe(), 0, k.v(i))})));
        }
        body.push_back(k.asg(i, k.add(k.v(i), N(k, "1"))));
        std::vector<const Stmt*> in {k.decl(i, N(k, "0")),
                                     k.whl(k.lt(k.v(i), N(k, "3")), {k.cl(k.range(k.v(i), k.i32, "0", "3"))},
                                           {k.cl(k.sub(N(k, "3"), k.v(i)))}, k.blkc(body))};
        SrcLoc where;
        if (tw == S11bTwin::Vacuity)
        {
            const Stmt* v {k.chk(k.no())};
            where = v->loc;
            in.push_back(v);
        }
        if (tw != S11bTwin::Leak)
        {
            in.push_back(k.es(k.call(fs, {other()})));
        }

        std::vector<const Stmt*> top;
        if (a != nullptr)
        {
            const int c {sh == S11bShape::CellPart ? 1 : 0};
            top.push_back(k.decl(a, k.nul(ps)));
            top.push_back(k.iff(k.ne(k.pv(f, c), N(k, "0")), k.blk({k.asg(a, k.call(ms, {}))})));
            top.push_back(k.decl(b, k.call(ms, {})));
            if (!parts)
            {
                // `touch` takes a block whose cells have values
                in.insert(in.begin(), k.lstore(k.pn(b), 0, N(k, "0")));
            }
            top.push_back(k.iff(k.ne(k.pn(b), k.nul(ps)), k.blk(in)));
        }
        else
        {
            top = in;
        }
        top.push_back(k.es(k.call(fs, {maybe()})));
        f->body = k.blkc(top);
        k.done(f);
        return tw == S11bTwin::Leak ? f->end_loc : where;
    };

    const auto verifies = [=](const char* name, const char* doc, S11bShape sh,
                              std::vector<std::function<std::string(const std::string&)>> checks)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               shape(k, sh, S11bTwin::None);
               for (const auto& c : checks)
               {
                   k.text_checks.push_back(c);
               }
           });
    };
    const auto vacuity = [=](const char* name, const char* doc, S11bShape sh)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               k.fail("check", shape(k, sh, S11bTwin::Vacuity));
           });
    };
    const auto leaks = [=](const char* name, const char* doc, S11bShape sh)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               k.fail("leak", shape(k, sh, S11bTwin::Leak));
           });
    };

    verifies("s11b_cell_beside_null_part",
             "*x written beside the array parts of a structure s that may be null: x's place and t's part stay on",
             S11bShape::CellPart,
             {s11a_line_holds("x's value place apart from the part of s only where s is not null",
                              {"invariant ", "((v_s__", " != null) ==> (block_of(p_x__0) != block_of(t__"}),
              s11a_line_holds("the two parts apart only where s is not null",
                              {"invariant ", "((v_s__", " != null) ==> (block_of(t__", ") != block_of(t__"})});
    vacuity("s11b_cell_beside_null_part_vacuity", "the same with check(false) after the loop: it fails",
            S11bShape::CellPart);
    leaks("s11b_cell_beside_null_part_leak", "the same without free(t): the block the loop holds is leaked",
          S11bShape::CellPart);
    verifies("s11b_local_beside_null_local",
             "a loop lends the block of b to a callee beside a local a that may be null: b's token place stays on",
             S11bShape::Local,
             {s11a_line_holds("b's token apart from a's block only where a is not null",
                              {"invariant ", "((v_a__", " != null) ==> (block_of(v_b__", ".tok"})});
    vacuity("s11b_local_beside_null_local_vacuity", "the same with check(false) after the loop: it fails",
            S11bShape::Local);
    leaks("s11b_local_beside_null_local_leak", "the same without free(b): the block the loop lends is leaked",
          S11bShape::Local);
    verifies("s11b_param_beside_null_param",
             "a loop lends the block of b to a callee beside a parameter a that may be null: b's token place stays on",
             S11bShape::Param,
             {s11a_line_holds("the copy of b's token apart from the block of the copy of a only where it is not null",
                              {"invariant ", "((v_a__", " != null) ==> (block_of(v_b__", ".tok"})});
    vacuity("s11b_param_beside_null_param_vacuity", "the same with check(false) after the loop: it fails",
            S11bShape::Param);
    leaks("s11b_param_beside_null_param_leak", "the same without free(b): the block the parameter brought is leaked",
          S11bShape::Param);
    verifies("s11b_loaded_beside_null_loaded",
             "a loop lends *pb to a callee while *pa may be null: the token place of the site through *pb stays on",
             S11bShape::Loaded,
             {s11a_line_holds("the second derived key's token apart from the first's only where it is not null",
                              {"invariant ", "((eb_", " != null) ==> (block_of(eb_", ".tok"})});
    vacuity("s11b_loaded_beside_null_loaded_vacuity", "the same with check(false) after the loop: it fails",
            S11bShape::Loaded);
    leaks("s11b_loaded_beside_null_loaded_leak", "the same without free(*pb): the block the site brought is leaked",
          S11bShape::Loaded);
}

} // namespace
