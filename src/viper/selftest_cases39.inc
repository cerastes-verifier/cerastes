// (included by selftest.cpp) M4.5e1e2, Part W (record 0064 item 17, "The type witness"; question 405): the head line of `program_start` and of every method built from a C function's parameters
// ends in `// cerastes:struct-types <ref>=<type> ...`, written from the VIR type of the formal, the result or the global.  The cases are two-type units: two structures with an array member at
// member index 1 and different counts (`struct A { int n; int a[2]; }`, `struct B { int n; int b[3]; }`), so that an entry that names the wrong structure is a different text.  The names of
// the cases start with `e1e2w_`.
namespace {

// The head line of the first method whose name starts with `prefix` (`program_start`, `f_fa__`) and that is (`wf`) or is not a well-formedness method: the line from `method ` to its end;
// empty when there is none.
std::string e1e2w_head(const std::string& vpr, const std::string& prefix, bool wf)
{
    std::istringstream in(vpr);
    std::string l;
    const std::string start {"method " + prefix};
    while (std::getline(in, l))
    {
        if (l.rfind(start, 0U) != 0U)
        {
            continue;
        }
        const std::string name {l.substr(7U, l.find('(') - 7U)};
        const bool is_wf {name.size() > 4U && name.compare(name.size() - 4U, 4U, "__wf") == 0};
        if (is_wf == wf)
        {
            return l;
        }
    }
    return "";
}
// A text check: the head line of the method (see e1e2w_head) ends exactly in the witness `// cerastes:struct-types <entries>`; with empty `entries`, it carries no witness at all.
std::function<std::string(const std::string&)> e1e2w_pin(const std::string& prefix, bool wf, const std::string& entries)
{
    return [=](const std::string& vpr) -> std::string
    {
        const std::string head {e1e2w_head(vpr, prefix, wf)};
        if (head.empty())
        {
            return "no head line of a " + std::string(wf ? "well-formedness " : "") + "method `" + prefix + "...`";
        }
        if (entries.empty())
        {
            return head.find("cerastes:struct-types") == std::string::npos
                       ? ""
                       : "the head line `" + head + "` carries a witness, and no entry was expected";
        }
        const std::string want {" // cerastes:struct-types " + entries};
        if (head.size() < want.size() || head.compare(head.size() - want.size(), want.size(), want) != 0)
        {
            return "the head line `" + head + "` does not end in `" + want + "`";
        }
        return "";
    };
}
// A text check: the witness comment occurs on exactly `n` lines of the whole text (nowhere else than the heads the case pins)
std::function<std::string(const std::string&)> e1e2w_total(size_t n)
{
    return [=](const std::string& vpr) -> std::string
    {
        size_t found {0U};
        for (size_t at {vpr.find("cerastes:struct-types")}; at != std::string::npos;
             at = vpr.find("cerastes:struct-types", at + 1U))
        {
            ++found;
        }
        return found == n ? "" : "expected " + std::to_string(n) + " witness comments, found " + std::to_string(found);
    };
}

void define_part_w_witness_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    // struct A { int n; int a[2]; }   struct B { int n; int b[3]; }: ids 0 and 1, the array at member index 1 in both
    auto mk_a = [](Kit& k)
    {
        return k.strukt("A", {{"n", k.i32}, {"a", k.prog.array_of(k.i32, 2U)}});
    };
    auto mk_b = [](Kit& k)
    {
        return k.strukt("B", {{"n", k.i32}, {"b", k.prog.array_of(k.i32, 3U)}});
    };
    // struct S <name>[2] = {{nv, {cells...}}}: element 0 listed (`n` and the array member), the rest zero
    auto garr = [](Kit& k, const char* name, StructType* S, const char* nv, const std::vector<const char*>& cells,
                   const Function* owner) -> Global*
    {
        Global* g {k.prog.add_global(name, k.prog.array_of(k.st(S), 2U), k.at(), owner)};
        GlobalLeaf el;
        el.kind = GlobalInit::Value;
        el.loc = k.at();
        GlobalLeaf ln;
        ln.kind = GlobalInit::Value;
        ln.init = k.num(k.i32, nv);
        ln.value = nv;
        ln.loc = k.at();
        el.leaves.push_back(ln);
        GlobalLeaf la;
        la.kind = GlobalInit::Value;
        la.rest = ArrayRest::Zero;
        la.loc = k.at();
        for (const char* v : cells)
        {
            GlobalLeaf c;
            c.kind = GlobalInit::Value;
            c.value = v;
            c.init = k.num(k.i32, v);
            c.loc = k.at();
            la.elems.push_back(c);
        }
        el.leaves.push_back(la);
        g->elems.push_back(el);
        g->rest = ArrayRest::Zero;
        return g;
    };
    // g[i].a[j] (member 1) and g[i].n (member 0), read
    auto cell = [](Kit& k, const Global* g, const char* i, const char* j)
    {
        return k.deref(k.b.elem_addr(
            k.b.member_addr(k.b.elem_addr(k.b.global_addr(g, k.at()), k.num(k.i32, i), k.at()), 1, k.at()),
            k.num(k.i32, j), k.at()));
    };
    auto nread = [](Kit& k, const Global* g, const char* i)
    {
        return k.deref(k.b.member_addr(k.b.elem_addr(k.b.global_addr(g, k.at()), k.num(k.i32, i), k.at()), 0, k.at()));
    };
    // int main(void) { check(ga[0].n == 7 && ga[0].a[1] == 2 && ga[1].a[0] == 0 && gb[0].n == 8 && gb[0].b[2] == <want> && gb[1].b[2] == 0); return 0; }
    auto main_reads = [=](Kit& k, const Global* ga, const Global* gb, const char* want) -> const Stmt*
    {
        Function* m {k.fn("main", k.i32)};
        auto is = [&](const Expr* e, const char* v)
        {
            return k.eq_c(e, k.i32, v);
        };
        const Expr* both {
            k.land(k.land(is(nread(k, ga, "0"), "7"), is(cell(k, ga, "0", "1"), "2")), is(cell(k, ga, "1", "0"), "0"))};
        const Expr* other {k.land(k.land(is(nread(k, gb, "0"), "8"), is(cell(k, gb, "0", "2"), want)),
                                  is(cell(k, gb, "1", "2"), "0"))};
        const Stmt* c {k.chk(k.land(both, other))};
        m->body = k.blk({c, k.ret(N(k, "0"))});
        k.done(m);
        k.prog.set_entry(m);
        return c;
    };
    // ---- program_start: a global array of each structure, in two orders ----
    // struct A ga[2] = {{7, {1, 2}}}; struct B gb[2] = {{8, {4, 5, 6}}};
    lc("e1e2w_two_globals_a_then_b",
       "a global array of struct A, then one of struct B: program_start's head names each global with its own structure, in declaration order; main reads both and the check holds",
       [=](Kit& k)
       {
           StructType* A {mk_a(k)};
           StructType* B {mk_b(k)};
           Global* ga {garr(k, "ga", A, "7", {"1", "2"}, nullptr)};
           Global* gb {garr(k, "gb", B, "8", {"4", "5", "6"}, nullptr)};
           main_reads(k, ga, gb, "6");
           k.text_checks.push_back(e1e2w_pin("program_start", false, "GB_ga__0=struct_0_A GB_gb__1=struct_1_B"));
           k.text_checks.push_back(e1e2w_total(1U));
       });
    lc("e1e2w_two_globals_b_then_a",
       "the same two globals declared in the other order: the entries follow the declaration order and each global keeps its own structure (gb is global 0 and struct B is type 1)",
       [=](Kit& k)
       {
           StructType* A {mk_a(k)};
           StructType* B {mk_b(k)};
           Global* gb {garr(k, "gb", B, "8", {"4", "5", "6"}, nullptr)};
           Global* ga {garr(k, "ga", A, "7", {"1", "2"}, nullptr)};
           main_reads(k, ga, gb, "6");
           k.text_checks.push_back(e1e2w_pin("program_start", false, "GB_gb__0=struct_1_B GB_ga__1=struct_0_A"));
           k.text_checks.push_back(e1e2w_total(1U));
       });
    lc("e1e2w_two_globals_wrong_value_fail",
       "the two-type unit with gb[0].b[2] claimed to be 5 where the list says 6: the check fails (the unit's rows are consistent, only the claim is wrong)",
       [=](Kit& k)
       {
           StructType* A {mk_a(k)};
           StructType* B {mk_b(k)};
           Global* ga {garr(k, "ga", A, "7", {"1", "2"}, nullptr)};
           Global* gb {garr(k, "gb", B, "8", {"4", "5", "6"}, nullptr)};
           k.fail("check", main_reads(k, ga, gb, "5")->loc);
           k.text_checks.push_back(e1e2w_pin("program_start", false, "GB_ga__0=struct_0_A GB_gb__1=struct_1_B"));
       });
    // ---- what program_start's head names and what it does not: a structure global with no array member, a pointer global and a scalar global get no entry of their own kind ----
    // struct C { int x; } gc; struct A *gp = NULL; int gi; struct B gb[2] = {...}
    lc("e1e2w_globals_mixed",
       "a structure global with no array member, a scalar global, a pointer-to-structure global and a global array of struct B: the structure global and the array get an entry, the scalar and the pointer none",
       [=](Kit& k)
       {
           StructType* A {mk_a(k)};
           StructType* B {mk_b(k)};
           StructType* C {k.strukt("C", {{"x", k.i32}})};
           Global* gc {k.prog.add_global("gc", k.st(C), k.at(), nullptr)};
           GlobalLeaf lx;
           lx.kind = GlobalInit::Value;
           lx.init = N(k, "3");
           lx.value = "3";
           lx.loc = k.at();
           gc->leaves.push_back(lx);
           Global* gi {k.prog.add_global("gi", k.i32, k.at(), nullptr)};
           gi->init_kind = GlobalInit::Value;
           gi->value = "1";
           gi->init = N(k, "1");
           Global* gp {k.prog.add_global("gp", k.ptr(k.st(A)), k.at(), nullptr)};
           gp->init_kind = GlobalInit::Null;
           Global* gb {garr(k, "gb", B, "8", {"4", "5", "6"}, nullptr)};
           Function* m {k.fn("main", k.i32)};
           (void)gi;
           (void)gp;
           const Stmt* c {
               k.chk(k.land(k.eq_c(k.deref(k.b.member_addr(k.b.global_addr(gc, k.at()), 0, k.at())), k.i32, "3"),
                            k.eq_c(cell(k, gb, "0", "1"), k.i32, "5")))};
           m->body = k.blk({c, k.ret(N(k, "0"))});
           k.done(m);
           k.prog.set_entry(m);
           k.text_checks.push_back(e1e2w_pin("program_start", false, "GB_gc__0=struct_2_C GB_gb__3=struct_1_B"));
           k.text_checks.push_back(e1e2w_total(1U));
       });
    // int counter(void) { static struct A s[2] = {{7, {1, 2}}}; s[0].n = 5; return s[0].n; }  beside the global array of struct B
    lc("e1e2w_static_local_and_global",
       "a static local array of struct A in counter() beside a global array of struct B: program_start names the static local under its own storage name (the owner's name in it) and the global under its",
       [=](Kit& k)
       {
           StructType* A {mk_a(k)};
           StructType* B {mk_b(k)};
           Function* f {k.fn("counter", k.i32)};
           Global* s {garr(k, "s", A, "7", {"1", "2"}, f)};
           Global* gb {garr(k, "gb", B, "8", {"4", "5", "6"}, nullptr)};
           f->requires_.push_back(k.cl(k.b.global_atom(AtomKind::Owns, k.b.global_addr(s, k.at()), 0, k.at(), true)));
           f->ensures_.push_back(k.cl(k.b.global_atom(AtomKind::Owns, k.b.global_addr(s, k.at()), 0, k.at(), true)));
           k.ens(f, k.eq_c(k.R(f), k.i32, "5"));
           f->body =
               k.blk({k.store(k.b.member_addr(k.b.elem_addr(k.b.global_addr(s, k.at()), N(k, "0"), k.at()), 0, k.at()),
                              N(k, "5")),
                      k.ret(nread(k, s, "0"))});
           k.done(f);
           Function* m {k.fn("main", k.i32)};
           Var* r {k.local(m, "r", k.i32)};
           m->body = k.blk({k.decl(r, k.call(f, {})),
                            k.chk(k.land(k.eq_c(k.v(r), k.i32, "5"), k.eq_c(cell(k, gb, "0", "2"), k.i32, "6"))),
                            k.ret(N(k, "0"))});
           k.done(m);
           k.prog.set_entry(m);
           k.text_checks.push_back(
               e1e2w_pin("program_start", false, "GB_counter__s__0=struct_0_A GB_gb__1=struct_1_B"));
           k.text_checks.push_back(e1e2w_total(1U));
       });
    // ---- the methods built from a function's parameters ----
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto RO = [=](Kit& k, Function* f, int pi, int ni, int amount)
    {
        return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, pi), fx(k, f, ni), amount, k.at());
    };
    // void <name>(struct S *p, int n) requires(owns_range(p, n)) ensures(owns_range(p, n));   a declaration (trusted contract)
    auto declared_range = [=](Kit& k, const char* name, StructType* S) -> Function*
    {
        Function* f {k.fn(name, k.vd, {{"p", k.ptr(k.st(S))}, {"n", k.i32}})};
        k.trusted(f, "a declaration with a range over its structure");
        k.req(f, RO(k, f, 0, 1, 0));
        k.ens(f, RO(k, f, 0, 1, 0));
        k.done(f);
        return f;
    };
    lc("e1e2w_declared_ranges",
       "two declarations, fa(struct A *p, int n) and fb(struct B *p, int n), each with a range over its own structure: each head, and each well-formedness method's, names p with its own structure",
       [=](Kit& k)
       {
           StructType* A {mk_a(k)};
           StructType* B {mk_b(k)};
           declared_range(k, "fa", A);
           declared_range(k, "fb", B);
           k.text_checks.push_back(e1e2w_pin("f_fa__", false, "p_p__0=struct_0_A"));
           k.text_checks.push_back(e1e2w_pin("f_fa__", true, "p_p__0=struct_0_A"));
           k.text_checks.push_back(e1e2w_pin("f_fb__", false, "p_p__0=struct_1_B"));
           k.text_checks.push_back(e1e2w_pin("f_fb__", true, "p_p__0=struct_1_B"));
           k.text_checks.push_back(e1e2w_total(4U));
       });
    lc("e1e2w_declared_ranges_reversed",
       "the same declarations in the other order (fb first): each function keeps its own structure, whatever the order of the unit",
       [=](Kit& k)
       {
           StructType* A {mk_a(k)};
           StructType* B {mk_b(k)};
           declared_range(k, "fb", B);
           declared_range(k, "fa", A);
           k.text_checks.push_back(e1e2w_pin("f_fa__", false, "p_p__0=struct_0_A"));
           k.text_checks.push_back(e1e2w_pin("f_fb__", false, "p_p__0=struct_1_B"));
           k.text_checks.push_back(e1e2w_total(4U));
       });
    // void g(struct A *p, struct B *q, int n) requires(owns_range(p, n) && owns_range(q, n) && n > 1) ensures(owns_range(p, n) && owns_range(q, n))
    //   { p[1].a[1] = 3; q[1].b[2] = 4; check(p[1].a[1] == 3 && q[1].b[2] == <want>); }
    // (`swap`: the formals in the order q, p)
    auto both_formals = [=](Kit& k, bool swap, const char* want) -> const Stmt*
    {
        StructType* A {mk_a(k)};
        StructType* B {mk_b(k)};
        Function* f {swap ? k.fn("g", k.vd, {{"q", k.ptr(k.st(B))}, {"p", k.ptr(k.st(A))}, {"n", k.i32}})
                          : k.fn("g", k.vd, {{"p", k.ptr(k.st(A))}, {"q", k.ptr(k.st(B))}, {"n", k.i32}})};
        const int pi {swap ? 1 : 0};
        const int qi {swap ? 0 : 1};
        k.req(f, k.land(k.land(RO(k, f, pi, 2, 0), RO(k, f, qi, 2, 1)), k.gt(fx(k, f, 2), N(k, "1"))));
        k.ens(f, k.land(RO(k, f, pi, 2, 0), RO(k, f, qi, 2, 1)));
        auto at_a = [&](Function* fn)
        {
            return k.b.elem_addr(k.b.member_addr(k.b.elem_addr(k.pv(fn, pi), N(k, "1"), k.at()), 1, k.at()), N(k, "1"),
                                 k.at());
        };
        auto at_b = [&](Function* fn)
        {
            return k.b.elem_addr(k.b.member_addr(k.b.elem_addr(k.pv(fn, qi), N(k, "1"), k.at()), 1, k.at()), N(k, "2"),
                                 k.at());
        };
        const Stmt* wa {k.store(at_a(f), N(k, "3"))};
        const Stmt* wb {k.store(at_b(f), N(k, "4"))};
        const Stmt* c {k.chk(k.land(k.eq_c(k.deref(at_a(f)), k.i32, "3"), k.eq_c(k.deref(at_b(f)), k.i32, want)))};
        f->body = k.blk({wa, wb, c});
        k.done(f);
        return c;
    };
    lc("e1e2w_defined_two_formals",
       "g(struct A *p, struct B *q, int n) with a range over each, defined: the head of g and of g's well-formedness method name p with A and q with B, in the order of the formals; the writes and the check hold",
       [=](Kit& k)
       {
           both_formals(k, false, "4");
           k.text_checks.push_back(e1e2w_pin("f_g__", false, "p_p__0=struct_0_A p_q__1=struct_1_B"));
           k.text_checks.push_back(e1e2w_pin("f_g__", true, "p_p__0=struct_0_A p_q__1=struct_1_B"));
           k.text_checks.push_back(e1e2w_total(2U));
       });
    lc("e1e2w_defined_two_formals_swapped",
       "the same with the formals in the order q, p: the entries follow the formals' order and keep their structures (q is B, p is A)",
       [=](Kit& k)
       {
           both_formals(k, true, "4");
           k.text_checks.push_back(e1e2w_pin("f_g__", false, "p_q__0=struct_1_B p_p__1=struct_0_A"));
           k.text_checks.push_back(e1e2w_pin("f_g__", true, "p_q__0=struct_1_B p_p__1=struct_0_A"));
           k.text_checks.push_back(e1e2w_total(2U));
       });
    lc("e1e2w_defined_two_formals_wrong_claim_fail",
       "the two-formal function with q[1].b[2] claimed to be 3 where it wrote 4: the check fails",
       [=](Kit& k)
       {
           k.fail("check", both_formals(k, false, "3")->loc);
           k.text_checks.push_back(e1e2w_pin("f_g__", false, "p_p__0=struct_0_A p_q__1=struct_1_B"));
       });
    // ---- a result, a pointer to a pointer, a scalar pointer ----
    // struct B *id(struct B *q) requires(owns(*q)) ensures(owns(*result));   a declaration: the formal and the result are both pointers to struct B
    lc("e1e2w_result_and_formal",
       "a declaration taking and returning a pointer to struct B: the entries are the formal q and the result, in that order, under one structure",
       [=](Kit& k)
       {
           mk_a(k);
           StructType* B {mk_b(k)};
           Function* f {k.fn("id", k.ptr(k.st(B)), {{"q", k.ptr(k.st(B))}})};
           k.trusted(f, "a declaration taking and returning a structure pointer");
           k.req(f, k.b.atom(AtomKind::Owns, fx(k, f, 0), 0, k.at()));
           k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.R(f), "r"), 1, k.at()));
           k.done(f);
           k.text_checks.push_back(e1e2w_pin("f_id__", false, "p_q__0=struct_1_B res=struct_1_B"));
           k.text_checks.push_back(e1e2w_pin("f_id__", true, "p_q__0=struct_1_B res=struct_1_B"));
       });
    // void pp(struct B **p) requires(owns(*p)) ensures(owns(*p));   int *: a pointer to a pointer to a structure and a pointer to an integer are not pointers to a structure: no entry
    lc("e1e2w_no_entry_pointer_to_pointer",
       "a declaration taking struct B ** and one taking int *: neither is a pointer to a structure, so neither head carries a witness (the text of such a method is unchanged)",
       [=](Kit& k)
       {
           mk_a(k);
           StructType* B {mk_b(k)};
           Function* f {k.fn("pp", k.vd, {{"p", k.ptr(k.ptr(k.st(B)))}})};
           k.trusted(f, "a declaration taking a pointer to a pointer to a structure");
           k.req(f, k.b.atom(AtomKind::Owns, fx(k, f, 0), 0, k.at()));
           k.ens(f, k.b.atom(AtomKind::Owns, fx(k, f, 0), 0, k.at()));
           k.done(f);
           Function* h {k.fn("ip", k.vd, {{"p", k.ptr(k.i32)}})};
           k.trusted(h, "a declaration taking a pointer to an integer");
           k.req(h, k.b.atom(AtomKind::Owns, fx(k, h, 0), 0, k.at()));
           k.ens(h, k.b.atom(AtomKind::Owns, fx(k, h, 0), 0, k.at()));
           k.done(h);
           k.text_checks.push_back(e1e2w_pin("f_pp__", false, ""));
           k.text_checks.push_back(e1e2w_pin("f_pp__", true, ""));
           k.text_checks.push_back(e1e2w_pin("f_ip__", false, ""));
           k.text_checks.push_back(e1e2w_total(0U));
       });
    // struct H { struct A *p; int *q; int n; };   void take(struct H h);   a declaration with a by-value structure whose pointer leaves are a pointer to struct A and a pointer to an integer
    lc("e1e2w_by_value_structure_pointer_leaf",
       "a declaration taking struct H { struct A *p; int *q; int n; } by value: its leaves are formals, and the leaf that points to struct A gets an entry, the integer pointer leaf none (head and well-formedness head)",
       [=](Kit& k)
       {
           StructType* A {mk_a(k)};
           mk_b(k);
           StructType* H {k.strukt("H", {{"p", k.ptr(k.st(A))}, {"q", k.ptr(k.i32)}, {"n", k.i32}})};
           Function* f {k.fn("take", k.vd, {{"h", k.st(H)}})};
           f->mark_address_taken(f->param_var(0));
           k.trusted(f, "a declaration taking a structure with pointer leaves by value");
           k.done(f);
           k.text_checks.push_back(e1e2w_pin("f_take__", false, "p_h__0_m0=struct_0_A"));
           // the integer pointer leaf (p_h__0_m1) and the integer leaf have no entry; the declaration has a contract of no clause, so no well-formedness method
           k.text_checks.push_back(
               [](const std::string& vpr) -> std::string
               {
                   const std::string head {e1e2w_head(vpr, "f_take__", false)};
                   return head.find("p_h__0_m1: Ref") != std::string::npos &&
                                  head.find("p_h__0_m1=") == std::string::npos
                              ? ""
                              : "the integer pointer leaf is missing from the head or has an entry: `" + head + "`";
               });
           k.text_checks.push_back(e1e2w_total(1U));
       });
}

} // namespace
