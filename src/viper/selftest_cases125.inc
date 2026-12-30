// (included by selftest.cpp) M4.8, record 0088 item 1: the order of two members of one object.  `po_*` are the programs (a case that verifies beside twins
// that fail at their own rows), `po_rej_*` the internal errors.  `FnSel`, `sel_register` are selftest_cases80.inc's.
namespace {

// `struct pair { int x; int y; int z; }` and `struct outer { struct pair in; int w; }`
StructType* po_pair(Kit& k)
{
    return k.strukt("pair", {{"x", k.i32}, {"y", k.i32}, {"z", k.i32}});
}
StructType* po_outer(Kit& k, const StructType* in)
{
    return k.strukt("outer", {{"in", k.st(in)}, {"w", k.i32}});
}
Var* po_object(Kit& k, Function* f, const char* name, const StructType* s, std::vector<const Stmt*>& body)
{
    Var* v {k.scell(f, name, s)};
    body.push_back(k.decl(v, nullptr));
    return v;
}
// `&s.m`, and `&s.m + 1`
const Expr* po_m(Kit& k, const Var* s, int member)
{
    return k.mem(k.addr(s), member);
}
const Expr* po_end(Kit& k, const Var* s, int member)
{
    return k.b.elem_addr(po_m(k, s, member), k.num(k.i32, "1"), k.at());
}
// `void <name>() { struct pair s; check(E); }`, the check failing when `fails`
void po_check(Kit& k, const StructType* S, const std::string& name, bool fails,
              const std::function<const Expr*(Kit&, const Var*)>& e)
{
    Function* f {k.fn(name, k.vd)};
    std::vector<const Stmt*> body;
    Var* s {po_object(k, f, "s", S, body)};
    const Stmt* c {k.chk(e(k, s))};
    body.push_back(c);
    f->body = k.blkc(std::move(body));
    k.done(f);
    if (fails)
    {
        k.fail("check", c->loc);
    }
}
// `void <name>() { struct outer o; check(E); }`
void po_check_outer(Kit& k, const StructType* O, const std::string& name, bool fails,
                    const std::function<const Expr*(Kit&, const Var*)>& e)
{
    po_check(k, O, name, fails, e);
}
// `void <name>() { struct pair a[2]; check(E); }`
void po_check_elements(Kit& k, const StructType* S, const std::string& name, bool fails,
                       const std::function<const Expr*(Kit&, const Expr*, const Expr*)>& e)
{
    Function* f {k.fn(name, k.vd)};
    Var* a {f->new_local("a", k.prog.array_of(k.st(S), 2U), k.at())};
    f->mark_address_taken(a);
    const Expr* first {k.b.elem_addr(k.addr(a), k.num(k.i32, "0"), k.at())};
    const Expr* second {k.b.elem_addr(k.addr(a), k.num(k.i32, "1"), k.at())};
    const Stmt* c {k.chk(e(k, first, second))};
    f->body = k.blkc({k.decl(a, nullptr), c});
    k.done(f);
    if (fails)
    {
        k.fail("check", c->loc);
    }
}
// `int a; int b; check(E);` or, `code`, `bool r = E; check(true);`
void po_two_objects(Kit& k, const std::string& name, bool fails, bool code,
                    const std::function<const Expr*(Kit&, const Expr*, const Expr*)>& e)
{
    Function* f {k.fn(name, k.vd)};
    Var* a {k.cell(f, "a", k.i32)};
    Var* b {k.cell(f, "b", k.i32)};
    std::vector<const Stmt*> body {k.decl(a, nullptr), k.decl(b, nullptr)};
    const Expr* x {e(k, k.addr(a), k.addr(b))};
    const SrcLoc row {x->loc};
    const Stmt* c {nullptr};
    if (code)
    {
        Var* r {k.local(f, "r", k.bl)};
        body.push_back(k.decl(r, x));
    }
    else
    {
        c = k.chk(x);
        body.push_back(c);
    }
    f->body = k.blkc(std::move(body));
    k.done(f);
    if (fails)
    {
        k.fail(code ? "pointer-comparison" : "check", code ? row : c->loc);
    }
}
// `int r = 0; if (E) r = 1; check(P);` over `struct outer o`
void po_branch(Kit& k, const StructType* O, const std::string& name, bool fails,
               const std::function<const Expr*(Kit&, const Var*)>& claim)
{
    Function* f {k.fn(name, k.vd)};
    std::vector<const Stmt*> body;
    Var* o {po_object(k, f, "o", O, body)};
    Var* r {k.local(f, "r", k.i32)};
    body.push_back(k.decl(r, k.num(k.i32, "0")));
    body.push_back(k.iff(k.lt(k.mem(po_m(k, o, 0), 1), po_m(k, o, 1)), k.asg(r, k.num(k.i32, "1"))));
    const Stmt* c {k.chk(claim(k, r))};
    body.push_back(c);
    f->body = k.blkc(std::move(body));
    k.done(f);
    if (fails)
    {
        k.fail("check", c->loc);
    }
}
using PoClause = std::function<const Expr*(Kit&, const Expr*, const Expr*)>;
// `void <name>_g(int *p, int *q) requires(C) {}` and a caller that passes `&s.x` and `&s.y`; `fails`: the `requires` is not met
void po_call(Kit& k, const StructType* S, const std::string& name, bool fails, const PoClause& clause)
{
    const Type ip {k.ptr(k.i32)};
    Function* g {k.fn(name + "_g", k.vd, {{"p", ip}, {"q", ip}})};
    k.req(g, clause(k, k.F(g, 0), k.F(g, 1)));
    g->body = k.blk({});
    k.done(g);
    Function* f {k.fn(name, k.vd)};
    std::vector<const Stmt*> body;
    Var* s {po_object(k, f, "s", S, body)};
    const Expr* call {k.call(g, {po_m(k, s, 0), po_m(k, s, 1)})};
    body.push_back(k.es(call));
    f->body = k.blkc(std::move(body));
    k.done(f);
    if (fails)
    {
        k.fail("precondition", call->loc);
    }
}
// `void <name>(int *p, int *q) requires(A) ensures(B) {}`
void po_contract(Kit& k, const std::string& name, bool fails, const PoClause& before, const PoClause& after)
{
    const Type ip {k.ptr(k.i32)};
    Function* g {k.fn(name, k.vd, {{"p", ip}, {"q", ip}})};
    k.req(g, before(k, k.F(g, 0), k.F(g, 1)));
    k.ens(g, after(k, k.F(g, 0), k.F(g, 1)));
    g->body = k.blk({});
    k.done(g);
    if (fails)
    {
        k.fail("postcondition", g->end_loc);
    }
}
// `struct pair s; int i = 0; while (i < 1) invariant(E) { i++; }`, or (`once`) `do { } while (0)` with `invariant(E)`
void po_loop(Kit& k, const StructType* S, const std::string& name, bool fails, bool once,
             const std::function<const Expr*(Kit&, const Var*)>& e)
{
    Function* f {k.fn(name, k.vd)};
    std::vector<const Stmt*> body;
    Var* s {po_object(k, f, "s", S, body)};
    const Clause inv {k.cl(e(k, s))};
    if (once)
    {
        body.push_back(k.loop(k.no(), {inv}, {}, k.blk({}), nullptr, LoopForm::DoOnce, k.jid()));
    }
    else
    {
        Var* i {k.local(f, "i", k.i32)};
        body.push_back(k.decl(i, k.num(k.i32, "0")));
        body.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "1")), {inv, k.cl(k.range(k.v(i), k.i32, "0", "1"))},
                             {k.cl(k.sub(k.num(k.i32, "1"), k.v(i)))}, k.blk({k.incS(i)})));
    }
    f->body = k.blkc(std::move(body));
    k.done(f);
    if (fails)
    {
        k.fail("invariant-entry", inv.loc);
    }
}
// `void (int *, int *)` with `requires(T)`, and a function with `requires(F)` converted to it
void po_conform(Kit& k, bool fails, const PoClause& of_type, const PoClause& of_function)
{
    const Type ip {k.ptr(k.i32)};
    FnType* t {FnSel::type(k, "void (int *, int *)", k.vd, {ip, ip},
                           [of_type](Kit& kk, Function* f)
                           {
                               kk.req(f, of_type(kk, kk.F(f, 0), kk.F(f, 1)));
                           })};
    Function* g {k.fn("g", k.vd, {{"p", ip}, {"q", ip}})};
    k.req(g, of_function(k, k.F(g, 0), k.F(g, 1)));
    g->body = k.blk({});
    k.done(g);
    std::vector<SrcLoc> sites;
    sel_register(k, t, {g}, sites);
    FnSel::body(k, t);
    if (fails)
    {
        k.fail("function-type", sites[0U], 1U, "", "[precondition]");
    }
}
// the Viper holds `function rank(r: Ref): Int` exactly when `wanted`, and names `rank` in no `axiom`
void po_rank_line(Kit& k, bool wanted)
{
    k.text_checks.push_back(
        [wanted](const std::string& vpr) -> std::string
        {
            size_t declared {0U};
            std::istringstream in {vpr};
            std::string line;
            while (std::getline(in, line))
            {
                if (line.find("function rank(r: Ref): Int") != std::string::npos)
                {
                    ++declared;
                }
                else if (line.find("axiom") != std::string::npos && line.find("rank(") != std::string::npos)
                {
                    return "an axiom names `rank`";
                }
            }
            if (declared != (wanted ? 1U : 0U))
            {
                return std::string {"`function rank` is declared "} + std::to_string(declared) + " time(s)";
            }
            if (!wanted && vpr.find("rank(") != std::string::npos)
            {
                return "`rank` is used";
            }
            return "";
        });
}

void define_order_of_members_cases()
{
    lc("po_members_decided", "`&s.x < &s.y` and its kin in a `check`: C's order of two members of one structure",
       [](Kit& k)
       {
           StructType* S {po_pair(k)};
           po_check(k, S, "f1", false,
                    [](Kit& kk, const Var* s)
                    {
                        return kk.lt(po_m(kk, s, 0), po_m(kk, s, 1));
                    });
           po_check(k, S, "f2", false,
                    [](Kit& kk, const Var* s)
                    {
                        return kk.land(kk.le(po_m(kk, s, 0), po_m(kk, s, 1)), kk.gt(po_m(kk, s, 1), po_m(kk, s, 0)));
                    });
           po_check(k, S, "f3", false,
                    [](Kit& kk, const Var* s)
                    {
                        return kk.land(kk.ge(po_m(kk, s, 2), po_m(kk, s, 0)), kk.lt(po_m(kk, s, 0), po_m(kk, s, 2)));
                    });
           po_check(k, S, "f4", false,
                    [](Kit& kk, const Var* s)
                    {
                        return kk.lnot(kk.lt(po_m(kk, s, 1), po_m(kk, s, 0)));
                    });
           // one past the end of a member against the next: the lower one is not at its end, so the indexes decide
           po_check(k, S, "f5", false,
                    [](Kit& kk, const Var* s)
                    {
                        return kk.lt(po_m(kk, s, 0), po_end(kk, s, 1));
                    });
           po_rank_line(k, true);
       });
    lc("po_members_wrong",
       "the false halves of the sibling rule: `>`, `>=` and a negated `<=` of the first member against the second",
       [](Kit& k)
       {
           StructType* S {po_pair(k)};
           po_check(k, S, "f1", true,
                    [](Kit& kk, const Var* s)
                    {
                        return kk.gt(po_m(kk, s, 0), po_m(kk, s, 1));
                    });
           po_check(k, S, "f2", true,
                    [](Kit& kk, const Var* s)
                    {
                        return kk.ge(po_m(kk, s, 0), po_m(kk, s, 1));
                    });
           po_check(k, S, "f3", true,
                    [](Kit& kk, const Var* s)
                    {
                        return kk.lnot(kk.le(po_m(kk, s, 0), po_m(kk, s, 1)));
                    });
       });
    lc("po_edge_undecided_fail",
       "`&s.x + 1` against `&s.y` (and `&s.z`): at the edge neither the ordering nor its negation is proved",
       [](Kit& k)
       {
           StructType* S {po_pair(k)};
           for (int other : {1, 2})
           {
               const std::string n {std::to_string(other)};
               po_check(k, S, "lt" + n, true,
                        [other](Kit& kk, const Var* s)
                        {
                            return kk.lt(po_end(kk, s, 0), po_m(kk, s, other));
                        });
               po_check(k, S, "nlt" + n, true,
                        [other](Kit& kk, const Var* s)
                        {
                            return kk.lnot(kk.lt(po_end(kk, s, 0), po_m(kk, s, other)));
                        });
               po_check(k, S, "ge" + n, true,
                        [other](Kit& kk, const Var* s)
                        {
                            return kk.ge(po_m(kk, s, other), po_end(kk, s, 0));
                        });
               po_check(k, S, "nge" + n, true,
                        [other](Kit& kk, const Var* s)
                        {
                            return kk.lnot(kk.ge(po_m(kk, s, other), po_end(kk, s, 0)));
                        });
           }
       });
    lc("po_parents_differ",
       "a nested member against one outside its structure, and members of two array elements: undecided; siblings inside the nested one: decided",
       [](Kit& k)
       {
           StructType* S {po_pair(k)};
           StructType* O {po_outer(k, S)};
           po_check_outer(k, O, "in", false,
                          [](Kit& kk, const Var* o)
                          {
                              return kk.lt(kk.mem(po_m(kk, o, 0), 0), kk.mem(po_m(kk, o, 0), 1));
                          });
           po_check_outer(k, O, "out_lt", true,
                          [](Kit& kk, const Var* o)
                          {
                              return kk.lt(kk.mem(po_m(kk, o, 0), 1), po_m(kk, o, 1));
                          });
           po_check_outer(k, O, "out_nlt", true,
                          [](Kit& kk, const Var* o)
                          {
                              return kk.lnot(kk.lt(kk.mem(po_m(kk, o, 0), 1), po_m(kk, o, 1)));
                          });
           po_check_elements(k, S, "el_lt", true,
                             [](Kit& kk, const Expr* a, const Expr* b)
                             {
                                 return kk.lt(kk.mem(a, 1), kk.mem(b, 0));
                             });
           po_check_elements(k, S, "el_nlt", true,
                             [](Kit& kk, const Expr* a, const Expr* b)
                             {
                                 return kk.lnot(kk.lt(kk.mem(a, 1), kk.mem(b, 0)));
                             });
       });
    lc("po_two_objects",
       "two local variables: an annotation's ordering is false and its negation holds; in code `pointer-comparison`",
       [](Kit& k)
       {
           po_two_objects(k, "n_lt", false, false,
                          [](Kit& kk, const Expr* a, const Expr* b)
                          {
                              return kk.land(kk.lnot(kk.lt(a, b)), kk.lnot(kk.ge(a, b)));
                          });
           po_two_objects(k, "lt", true, false,
                          [](Kit& kk, const Expr* a, const Expr* b)
                          {
                              return kk.lt(a, b);
                          });
           po_two_objects(k, "code", true, true,
                          [](Kit& kk, const Expr* a, const Expr* b)
                          {
                              return kk.lt(a, b);
                          });
       });
    lc("po_code",
       "in code the row asks one complete object: two members pass it, and a branch is proved for both answers where undecided",
       [](Kit& k)
       {
           StructType* S {po_pair(k)};
           StructType* O {po_outer(k, S)};
           Function* f {k.fn("decided", k.vd)};
           std::vector<const Stmt*> body;
           Var* s {po_object(k, f, "s", S, body)};
           Var* r {k.local(f, "r", k.bl)};
           Var* t {k.local(f, "t", k.bl)};
           body.push_back(k.decl(r, k.lt(po_m(k, s, 0), po_m(k, s, 1))));
           body.push_back(k.decl(t, k.le(po_m(k, s, 1), po_m(k, s, 0))));
           body.push_back(k.chk(k.land(k.v(r), k.lnot(k.v(t)))));
           f->body = k.blkc(std::move(body));
           k.done(f);
           po_branch(k, O, "both", false,
                     [](Kit& kk, const Var* x)
                     {
                         return kk.lor(kk.eq_c(kk.v(x), kk.i32, "0"), kk.eq_c(kk.v(x), kk.i32, "1"));
                     });
           po_branch(k, O, "one", true,
                     [](Kit& kk, const Var* x)
                     {
                         return kk.eq_c(kk.v(x), kk.i32, "1");
                     });
           po_branch(k, O, "zero", true,
                     [](Kit& kk, const Var* x)
                     {
                         return kk.eq_c(kk.v(x), kk.i32, "0");
                     });
       });
    lc("po_contract_today_fail",
       "a `requires` whose ordering stands under `&&`, `||`, an arm of `?:` or a truth-keeping node is one array and ordered: two members do not meet it",
       [](Kit& k)
       {
           StructType* S {po_pair(k)};
           po_call(k, S, "bare", true,
                   [](Kit& kk, const Expr* p, const Expr* q)
                   {
                       return kk.le(p, q);
                   });
           po_call(k, S, "or_", true,
                   [](Kit& kk, const Expr* p, const Expr* q)
                   {
                       return kk.lor(kk.le(p, q), kk.lt(p, q));
                   });
           po_call(k, S, "arm", true,
                   [](Kit& kk, const Expr* p, const Expr* q)
                   {
                       return kk.cond(kk.eq(p, p), kk.le(p, q), kk.yes());
                   });
           po_call(k, S, "other_arm", true,
                   [](Kit& kk, const Expr* p, const Expr* q)
                   {
                       return kk.cond(kk.ne(p, p), kk.yes(), kk.le(p, q));
                   });
           po_call(k, S, "wrapped", true,
                   [](Kit& kk, const Expr* p, const Expr* q)
                   {
                       return kk.tb(kk.bi(kk.i32, kk.le(p, q)));
                   });
           po_call(k, S, "reported", true,
                   [](Kit& kk, const Expr* p, const Expr* q)
                   {
                       return kk.b.report_at(kk.le(p, q), kk.at());
                   });
           po_call(k, S, "right_of_not", true,
                   [](Kit& kk, const Expr* p, const Expr* q)
                   {
                       return kk.lor(kk.lnot(kk.lt(p, q)), kk.le(p, q));
                   });
           po_call(k, S, "negated", true,
                   [](Kit& kk, const Expr* p, const Expr* q)
                   {
                       return kk.lnot(kk.lt(p, q));
                   });
       });
    lc("po_contract_c_order",
       "a `requires` with the ordering under a negation, a comparison or the condition of `?:` states C's order: two members meet it",
       [](Kit& k)
       {
           StructType* S {po_pair(k)};
           po_call(k, S, "not_not", false,
                   [](Kit& kk, const Expr* p, const Expr* q)
                   {
                       return kk.lnot(kk.lnot(kk.le(p, q)));
                   });
           po_call(k, S, "not_", false,
                   [](Kit& kk, const Expr* p, const Expr* q)
                   {
                       return kk.lnot(kk.le(q, p));
                   });
           po_call(k, S, "compared", false,
                   [](Kit& kk, const Expr* p, const Expr* q)
                   {
                       return kk.eq(kk.lt(p, q), kk.yes());
                   });
           po_call(k, S, "condition", false,
                   [](Kit& kk, const Expr* p, const Expr* q)
                   {
                       return kk.cond(kk.lt(p, q), kk.yes(), kk.no());
                   });
       });
    lc("po_ensures", "`ensures` is read alike: `p <= q` asks for one array, which `!!(p <= q)` does not give",
       [](Kit& k)
       {
           const PoClause stated {[](Kit& kk, const Expr* p, const Expr* q)
                                  {
                                      return kk.le(p, q);
                                  }};
           const PoClause c_order {[](Kit& kk, const Expr* p, const Expr* q)
                                   {
                                       return kk.lnot(kk.lnot(kk.le(p, q)));
                                   }};
           po_contract(k, "same", false, stated, stated);
           po_contract(k, "weaker", false, stated, c_order);
           po_contract(k, "stronger", true, c_order, stated);
       });
    lc("po_invariant",
       "a loop invariant, that of `do {} while (0)` too: today's meaning, and C's order under a negation",
       [](Kit& k)
       {
           StructType* S {po_pair(k)};
           const std::function<const Expr*(Kit&, const Var*)> stated {[](Kit& kk, const Var* s)
                                                                      {
                                                                          return kk.le(po_m(kk, s, 0), po_m(kk, s, 1));
                                                                      }};
           const std::function<const Expr*(Kit&, const Var*)> negated {
               [](Kit& kk, const Var* s)
               {
                   return kk.lnot(kk.le(po_m(kk, s, 1), po_m(kk, s, 0)));
               }};
           po_loop(k, S, "loop_stated", true, false, stated);
           po_loop(k, S, "loop_negated", false, false, negated);
           po_loop(k, S, "once_stated", true, true, stated);
           po_loop(k, S, "once_negated", false, true, negated);
       });
    lc("po_conform_weaker", "a function that requires `!!(p <= q)` under a contract type that requires `p <= q`",
       [](Kit& k)
       {
           po_conform(
               k, false,
               [](Kit& kk, const Expr* p, const Expr* q)
               {
                   return kk.le(p, q);
               },
               [](Kit& kk, const Expr* p, const Expr* q)
               {
                   return kk.lnot(kk.lnot(kk.le(p, q)));
               });
       });
    lc("po_conform_stronger_fail", "the reverse: the type gives C's order, the function asks for one array",
       [](Kit& k)
       {
           po_conform(
               k, true,
               [](Kit& kk, const Expr* p, const Expr* q)
               {
                   return kk.lnot(kk.lnot(kk.le(p, q)));
               },
               [](Kit& kk, const Expr* p, const Expr* q)
               {
                   return kk.le(p, q);
               });
       });
    lc("po_no_rank_today", "a program whose orderings are all today's has no `rank`",
       [](Kit& k)
       {
           const PoClause stated {[](Kit& kk, const Expr* p, const Expr* q)
                                  {
                                      return kk.le(p, q);
                                  }};
           po_contract(k, "same", false, stated, stated);
           po_rank_line(k, false);
       });
    lc("po_no_rank", "a program without an ordering has no `rank`",
       [](Kit& k)
       {
           StructType* S {po_pair(k)};
           po_check(k, S, "f", false,
                    [](Kit& kk, const Var* s)
                    {
                        return kk.ne(po_m(kk, s, 0), po_m(kk, s, 1));
                    });
           po_rank_line(k, false);
       });
}

void define_order_of_members_rejections()
{
    // the value of a `pure` function is lowered in a contract's mode, and no walk over the clauses reaches it
    ru("po_rej_unclassified", "an ordering of pointers in a contract or an invariant that was not classified",
       [](Kit& k)
       {
           const Type ip {k.ptr(k.i32)};
           Function* h {k.fn("lt", k.bl, {{"p", ip}, {"q", ip}})};
           h->pure = true;
           h->pure_body = k.lt(k.F(h, 0), k.F(h, 1));
           k.done(h);
       });
    rh("po_rej_two_meanings", "one ordering of pointers stands in two positions with two meanings",
       [](Kit& k)
       {
           const Type ip {k.ptr(k.i32)};
           Function* g {k.fn("g", k.vd, {{"p", ip}, {"q", ip}})};
           const Expr* e {k.le(k.F(g, 0), k.F(g, 1))};
           k.req(g, e);
           k.req(g, k.lnot(e));
           g->body = k.blk({});
           k.done(g);
       });
}

} // namespace
