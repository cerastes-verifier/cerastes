// (included by selftest.cpp) M4.5e1f session 1, Part A (record 0081 items 1 to 3): the least share over a range at calls.  Cases `least_*`: each shape a call lends after a callee kept
// part of one element's share, with its smoke twin `<name>_smoke` (the same program with `check(false)` after the lend, which must be reported: item 1's probe, under a `requires` that makes
// the range non-empty), and the places that keep the first slot (a kept walk, a base tied to a read-only block) or write no statement (no keeping call, a literal lend).  The text checks
// count the least statements; no case drops the marked row of a statement's leaf.
namespace {

// the text of the emitted program holds exactly `n` `inhale` lines, and the locals `lm__0` to `lm__<n-1>` are declared
void least_count(Kit& k, size_t n)
{
    k.text_checks.push_back(
        [n](const std::string& t) -> std::string
        {
            size_t hits {0U};
            std::istringstream in(t);
            std::string l;
            while (std::getline(in, l))
            {
                const size_t at {l.find_first_not_of(' ')};
                if (at != std::string::npos && l.compare(at, 7U, "inhale ") == 0)
                {
                    ++hits;
                }
            }
            if (hits != n)
            {
                return "expected " + std::to_string(n) + " least statement(s), found " + std::to_string(hits);
            }
            for (size_t i {0U}; i < n; ++i)
            {
                if (t.find("var lm__" + std::to_string(i) + ": Perm") == std::string::npos)
                {
                    return "`lm__" + std::to_string(i) + "` is not declared";
                }
            }
            return std::string {};
        });
}

const Expr* least_n(Kit& k, const char* v)
{
    return k.b.text(k.num(k.i32, v), v);
}

const Expr* least_fx(Kit& k, Function* f, int i)
{
    return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
}

// `reads_range(p, n)` over the parameters `p` and `n` of `f`
const Expr* least_rr(Kit& k, Function* f, int p, int n, int amount)
{
    return k.b.range_atom(AtomKind::ReadsRange, least_fx(k, f, p), least_fx(k, f, n), amount, k.at());
}

// `p[i]` as an address, over the parameter's local copy
const Expr* least_at(Kit& k, Function* f, int p, const char* i)
{
    return k.b.elem_addr(k.pn(f->param_var(p)), least_n(k, i), k.at());
}

// `void keep_slot(T *x) requires(reads(*x)) ensures(live(x)) {}`: keeps a share of its cell and gives the liveness back
Function* least_keep(Kit& k, Type ptr)
{
    Function* f {k.fn("keep_slot", k.vd, {{"x", ptr}})};
    k.req(f, k.b.atom(AtomKind::Reads, least_fx(k, f, 0), 0, k.at()));
    k.ens(f, k.b.atom(AtomKind::Live, least_fx(k, f, 0), 1, k.at()));
    f->body = k.blk({});
    k.done(f);
    return f;
}

// `void <name>(T *p, int n) requires(reads_range(p, n)) ensures(reads_range(p, n)) {}`
Function* least_reader(Kit& k, Type ptr, const std::string& name = "peek")
{
    Function* f {k.fn(name, k.vd, {{"p", ptr}, {"n", k.i32}})};
    k.req(f, least_rr(k, f, 0, 1, 0));
    k.ens(f, least_rr(k, f, 0, 1, 0));
    f->body = k.blk({});
    k.done(f);
    return f;
}

// `void bothr(int *p, int n, int *q, int m) requires(reads_range(p, n) && reads_range(q, m)) ensures(the same) {}`
Function* least_two_reader(Kit& k)
{
    Function* f {k.fn("bothr", k.vd, {{"p", k.ptr(k.i32)}, {"n", k.i32}, {"q", k.ptr(k.i32)}, {"m", k.i32}})};
    k.req(f, k.land(least_rr(k, f, 0, 1, 0), least_rr(k, f, 2, 3, 1)));
    k.ens(f, k.land(least_rr(k, f, 0, 1, 0), least_rr(k, f, 2, 3, 1)));
    f->body = k.blk({});
    k.done(f);
    return f;
}

// the smoke twin's `check(false)`, appended where the twin's builder asks for it
void least_smoke_tail(Kit& k, std::vector<const Stmt*>& st)
{
    if (k.vac_tail)
    {
        const Stmt* v {k.chk(k.no())};
        st.push_back(v);
        k.vac_loc = v->loc;
    }
}

// `void f(T *p, int n) requires(reads_range(p, n) && n > <lo>) { <body> [check(false);] }`
void least_f(Kit& k, Type ptr, const char* lo, const std::function<std::vector<const Stmt*>(Kit&, Function*)>& body)
{
    Function* f {k.fn("f", k.vd, {{"p", ptr}, {"n", k.i32}})};
    k.req(f, k.land(least_rr(k, f, 0, 1, 0), k.gt(least_fx(k, f, 1), least_n(k, lo))));
    std::vector<const Stmt*> st {body(k, f)};
    least_smoke_tail(k, st);
    f->body = k.blk(std::move(st));
    k.done(f);
}

// a verifying case and its smoke twin
void least_case(const std::string& name, const std::string& doc, const std::function<void(Kit&)>& build)
{
    lc(name, doc, build);
    lc(name + "_smoke",
       "the smoke probe of the same program: check(false) after the lend is reported, so the statement cuts no path",
       [build](Kit& k)
       {
           k.vac_tail = true;
           build(k);
           k.fail("check", k.vac_loc);
       });
}

void define_least_cases()
{
    // ---- one atom: each shape ----
    least_case(
        "least_scalars",
        "keep_slot(&p[1]) twice, then peek(p, n) of reads_range(p, n) over int: the amount takes the least over the range (lm__0, lm__1), and the call passes",
        [](Kit& k)
        {
            least_count(k, 2U);
            Function* keep {least_keep(k, k.ptr(k.i32))};
            Function* peek {least_reader(k, k.ptr(k.i32))};
            least_f(k, k.ptr(k.i32), "1",
                    [=](Kit& kk, Function* f)
                    {
                        return std::vector<const Stmt*> {kk.es(kk.call(keep, {least_at(kk, f, 0, "1")})),
                                                         kk.es(kk.call(keep, {least_at(kk, f, 0, "1")})),
                                                         kk.es(kk.call(peek, {kk.pn(f->param_var(0)), kk.pv(f, 1)}))};
                    });
        });
    least_case("least_offset", "the same kept at p[2], then peek(&p[1], n - 1): a range that begins at an offset",
               [](Kit& k)
               {
                   least_count(k, 2U);
                   Function* keep {least_keep(k, k.ptr(k.i32))};
                   Function* peek {least_reader(k, k.ptr(k.i32))};
                   least_f(
                       k, k.ptr(k.i32), "2",
                       [=](Kit& kk, Function* f)
                       {
                           return std::vector<const Stmt*> {
                               kk.es(kk.call(keep, {least_at(kk, f, 0, "2")})),
                               kk.es(kk.call(keep, {least_at(kk, f, 0, "2")})),
                               kk.es(kk.call(peek, {least_at(kk, f, 0, "1"), kk.sub(kk.pv(f, 1), least_n(kk, "1"))}))};
                       });
               });
    least_case(
        "least_chars", "a buffer of char kept at p[1], then lent as a whole: the fields are those of signed char",
        [](Kit& k)
        {
            least_count(k, 2U);
            Function* keep {least_keep(k, k.ptr(k.i8))};
            Function* peek {least_reader(k, k.ptr(k.i8))};
            least_f(k, k.ptr(k.i8), "1",
                    [=](Kit& kk, Function* f)
                    {
                        return std::vector<const Stmt*> {kk.es(kk.call(keep, {least_at(kk, f, 0, "1")})),
                                                         kk.es(kk.call(keep, {least_at(kk, f, 0, "1")})),
                                                         kk.es(kk.call(peek, {kk.pn(f->param_var(0)), kk.pv(f, 1)}))};
                    });
        });
    least_case(
        "least_struct",
        "struct P { int x; int y; }: p[1].y kept, then the range of structures lent: one statement per leaf and field (four)",
        [](Kit& k)
        {
            least_count(k, 4U);
            StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
            const Type pp {k.ptr(k.st(P))};
            Function* keep {least_keep(k, k.ptr(k.i32))};
            Function* peek {least_reader(k, pp)};
            least_f(k, pp, "1",
                    [=](Kit& kk, Function* f)
                    {
                        return std::vector<const Stmt*> {kk.es(kk.call(keep, {kk.mem(least_at(kk, f, 0, "1"), 1)})),
                                                         kk.es(kk.call(keep, {kk.mem(least_at(kk, f, 0, "1"), 1)})),
                                                         kk.es(kk.call(peek, {kk.pn(f->param_var(0)), kk.pv(f, 1)}))};
                    });
        });
    least_case(
        "least_member_array",
        "struct W { int a[3]; int n; }: p[1].a[2] kept, then the range lent: the array member's leaf has an inner binder, the scalar member has none",
        [](Kit& k)
        {
            least_count(k, 4U);
            StructType* W {k.strukt("W", {{"a", k.prog.array_of(k.i32, 3U)}, {"n", k.i32}})};
            const Type pw {k.ptr(k.st(W))};
            Function* keep {least_keep(k, k.ptr(k.i32))};
            Function* peek {least_reader(k, pw)};
            least_f(k, pw, "1",
                    [=](Kit& kk, Function* f)
                    {
                        const auto kept = [&]()
                        {
                            return kk.b.elem_addr(kk.mem(least_at(kk, f, 0, "1"), 0), least_n(kk, "2"), kk.at());
                        };
                        return std::vector<const Stmt*> {kk.es(kk.call(keep, {kept()})), kk.es(kk.call(keep, {kept()})),
                                                         kk.es(kk.call(peek, {kk.pn(f->param_var(0)), kk.pv(f, 1)}))};
                    });
        });
    least_case("least_rows", "int (*a)[3]: a[1][2] kept, then reads_range(a, n) lent: an inner binder over the row",
               [](Kit& k)
               {
                   least_count(k, 2U);
                   const Type pr {k.ptr(e1e2e_row(k))};
                   Function* keep {least_keep(k, k.ptr(k.i32))};
                   Function* peek {least_reader(k, pr)};
                   least_f(k, pr, "1",
                           [=](Kit& kk, Function* f)
                           {
                               const auto kept = [&]()
                               {
                                   return kk.b.elem_addr(least_at(kk, f, 0, "1"), least_n(kk, "2"), kk.at());
                               };
                               return std::vector<const Stmt*> {
                                   kk.es(kk.call(keep, {kept()})), kk.es(kk.call(keep, {kept()})),
                                   kk.es(kk.call(peek, {kk.pn(f->param_var(0)), kk.pv(f, 1)}))};
                           });
               });
    least_case("least_matrix", "int (*a)[2][3]: a[1][1][2] kept, then the range of matrices lent: two inner binders",
               [](Kit& k)
               {
                   least_count(k, 2U);
                   const Type pm {k.ptr(e1e2f_mp_matrix(k))};
                   Function* keep {least_keep(k, k.ptr(k.i32))};
                   Function* peek {least_reader(k, pm)};
                   least_f(k, pm, "1",
                           [=](Kit& kk, Function* f)
                           {
                               const auto kept = [&]()
                               {
                                   const Expr* row {kk.b.elem_addr(least_at(kk, f, 0, "1"), least_n(kk, "1"), kk.at())};
                                   return kk.b.elem_addr(row, least_n(kk, "2"), kk.at());
                               };
                               return std::vector<const Stmt*> {
                                   kk.es(kk.call(keep, {kept()})), kk.es(kk.call(keep, {kept()})),
                                   kk.es(kk.call(peek, {kk.pn(f->param_var(0)), kk.pv(f, 1)}))};
                           });
               });
    least_case(
        "least_reads_parts",
        "struct B { int a[4]; int n; }: s->a[1] kept under reads(*s), then total(s) of reads(*s): the array part takes the least, the scalar member keeps its own cell",
        [](Kit& k)
        {
            least_count(k, 2U);
            StructType* B {k.strukt("B", {{"a", k.prog.array_of(k.i32, 4U)}, {"n", k.i32}})};
            const Type pb {k.ptr(k.st(B))};
            Function* keep {least_keep(k, k.ptr(k.i32))};
            Function* total {k.fn("total", k.vd, {{"s", pb}})};
            k.req(total, k.b.atom(AtomKind::Reads, least_fx(k, total, 0), 0, k.at()));
            k.ens(total, k.b.atom(AtomKind::Reads, least_fx(k, total, 0), 0, k.at()));
            total->body = k.blk({});
            k.done(total);
            Function* f {k.fn("f", k.vd, {{"s", pb}})};
            k.req(f, k.b.atom(AtomKind::Reads, least_fx(k, f, 0), 0, k.at()));
            const auto kept = [&]()
            {
                return k.b.elem_addr(k.mem(k.pn(f->param_var(0)), 0), least_n(k, "1"), k.at());
            };
            std::vector<const Stmt*> st {k.es(k.call(keep, {kept()})), k.es(k.call(keep, {kept()})),
                                         k.es(k.call(total, {k.pn(f->param_var(0))}))};
            least_smoke_tail(k, st);
            f->body = k.blk(std::move(st));
            k.done(f);
        });
    least_case(
        "least_guarded",
        "a callee that takes n == 0 || reads_range(p, n): the statement stands under the guard of the count, the guard of the atom is true here (n > 1)",
        [](Kit& k)
        {
            least_count(k, 2U);
            Function* keep {least_keep(k, k.ptr(k.i32))};
            Function* peek {k.fn("peek_g", k.vd, {{"p", k.ptr(k.i32)}, {"n", k.i32}})};
            k.req(peek, k.lor(k.eq(least_fx(k, peek, 1), least_n(k, "0")), least_rr(k, peek, 0, 1, 0)));
            k.ens(peek, k.lor(k.eq(least_fx(k, peek, 1), least_n(k, "0")), least_rr(k, peek, 0, 1, 0)));
            peek->body = k.blk({});
            k.done(peek);
            least_f(k, k.ptr(k.i32), "1",
                    [=](Kit& kk, Function* f)
                    {
                        return std::vector<const Stmt*> {kk.es(kk.call(keep, {least_at(kk, f, 0, "1")})),
                                                         kk.es(kk.call(keep, {least_at(kk, f, 0, "1")})),
                                                         kk.es(kk.call(peek, {kk.pn(f->param_var(0)), kk.pv(f, 1)}))};
                    });
        });
    least_case(
        "least_element_array",
        "an element atom reads(p[i]) over struct W { int a[3]; int n; }: its array leaf takes the least (two statements), its scalar leaf keeps the first slot",
        [](Kit& k)
        {
            least_count(k, 2U);
            StructType* W {k.strukt("W", {{"a", k.prog.array_of(k.i32, 3U)}, {"n", k.i32}})};
            const Type pw {k.ptr(k.st(W))};
            Function* keep {least_keep(k, k.ptr(k.i32))};
            Function* peek {k.fn("peek_elem", k.vd, {{"p", pw}, {"i", k.i32}})};
            const auto element = [&]()
            {
                const Expr* a {k.b.range_atom(AtomKind::ReadsRange, least_fx(k, peek, 0), k.num(k.i64, "1"), 0, k.at(),
                                              least_fx(k, peek, 1))};
                return k.b.text(a, "reads(p[i])");
            };
            k.req(peek, k.land(element(), k.le(least_n(k, "0"), least_fx(k, peek, 1))));
            k.ens(peek, element());
            peek->body = k.blk({});
            k.done(peek);
            least_f(k, pw, "1",
                    [=](Kit& kk, Function* f)
                    {
                        const auto kept = [&]()
                        {
                            return kk.b.elem_addr(kk.mem(least_at(kk, f, 0, "1"), 0), least_n(kk, "2"), kk.at());
                        };
                        return std::vector<const Stmt*> {
                            kk.es(kk.call(keep, {kept()})), kk.es(kk.call(keep, {kept()})),
                            kk.es(kk.call(peek, {kk.pn(f->param_var(0)), least_n(kk, "1")}))};
                    });
        });
    least_case(
        "least_string",
        "cerastes_string(s) with strlen(s) > 1: s[1] kept, then look(s) of the string atom: the count of the statement is the ghost length plus one",
        [](Kit& k)
        {
            least_count(k, 2U);
            const Type cp {k.ptr(k.i8)};
            Function* keep {least_keep(k, cp)};
            Function* look {k.fn("look", k.vd, {{"s", cp}})};
            k.req(look, k.b.string_atom(AtomKind::ReadsRange, least_fx(k, look, 0), k.u64, 0, k.at()));
            k.ens(look, k.b.string_atom(AtomKind::ReadsRange, least_fx(k, look, 0), k.u64, 0, k.at()));
            look->body = k.blk({});
            k.done(look);
            Function* f {k.fn("f", k.vd, {{"s", cp}})};
            k.req(f, k.land(k.b.string_atom(AtomKind::ReadsRange, least_fx(k, f, 0), k.u64, 0, k.at()),
                            k.gt(k.b.str_len(least_fx(k, f, 0), k.u64, k.at()), k.num(k.u64, "1"))));
            std::vector<const Stmt*> st {k.es(k.call(keep, {least_at(k, f, 0, "1")})),
                                         k.es(k.call(keep, {least_at(k, f, 0, "1")})),
                                         k.es(k.b.call(look, {k.pn(f->param_var(0))}, k.at(),
                                                       {StrArg {0, StrRoot::OwnParam, least_fx(k, f, 0)}}))};
            least_smoke_tail(k, st);
            f->body = k.blk(std::move(st));
            k.done(f);
        });
    least_case("least_predicate",
               "the scalars shape in a program that declares a predicate (Silicon runs it with --exhaleMode=2)",
               [](Kit& k)
               {
                   least_count(k, 2U);
                   Function* cell {pred_make(k, "cell", k.ptr(k.i32))};
                   Function* use {k.fn("use_cell", k.vd, {{"q", k.ptr(k.i32)}})};
                   k.req(use, pred_inst(k, cell, k.F(use, 0)));
                   k.ens(use, pred_inst(k, cell, k.F(use, 0)));
                   use->body = k.blk({});
                   k.done(use);
                   Function* keep {least_keep(k, k.ptr(k.i32))};
                   Function* peek {least_reader(k, k.ptr(k.i32))};
                   least_f(k, k.ptr(k.i32), "1",
                           [=](Kit& kk, Function* f)
                           {
                               return std::vector<const Stmt*> {
                                   kk.es(kk.call(keep, {least_at(kk, f, 0, "1")})),
                                   kk.es(kk.call(keep, {least_at(kk, f, 0, "1")})),
                                   kk.es(kk.call(peek, {kk.pn(f->param_var(0)), kk.pv(f, 1)}))};
                           });
               });

    // ---- two atoms, two arms, a loop body, a function pointer ----
    least_case(
        "least_two_atoms_same",
        "keep_slot(&p[1]) once, then bothr(p, n, p, n): two amounts over one range each take the least (four statements), and their sum fits",
        [](Kit& k)
        {
            least_count(k, 4U);
            Function* keep {least_keep(k, k.ptr(k.i32))};
            Function* both {least_two_reader(k)};
            least_f(k, k.ptr(k.i32), "1",
                    [=](Kit& kk, Function* f)
                    {
                        return std::vector<const Stmt*> {kk.es(kk.call(keep, {least_at(kk, f, 0, "1")})),
                                                         kk.es(kk.call(both, {kk.pn(f->param_var(0)), kk.pv(f, 1),
                                                                              kk.pn(f->param_var(0)), kk.pv(f, 1)}))};
                    });
        });
    least_case("least_two_atoms_meet",
               "keep_slot(&p[2]) twice, then bothr(p, n, &p[1], n - 1): two ranges that meet at the kept slot",
               [](Kit& k)
               {
                   least_count(k, 4U);
                   Function* keep {least_keep(k, k.ptr(k.i32))};
                   Function* both {least_two_reader(k)};
                   least_f(k, k.ptr(k.i32), "2",
                           [=](Kit& kk, Function* f)
                           {
                               return std::vector<const Stmt*> {
                                   kk.es(kk.call(keep, {least_at(kk, f, 0, "2")})),
                                   kk.es(kk.call(keep, {least_at(kk, f, 0, "2")})),
                                   kk.es(kk.call(both, {kk.pn(f->param_var(0)), kk.pv(f, 1), least_at(kk, f, 0, "1"),
                                                        kk.sub(kk.pv(f, 1), least_n(kk, "1"))}))};
                           });
               });
    // void f(int *p, int n, int c) requires(reads_range(p, n) && n > 1) { keep_slot(&p[1]); keep_slot(&p[1]); if (c != 0) { peek(p, n); } else { peek(p, n); } }
    // `smoke`: check(false) at the end of EACH arm (one after the `if` would be reported through either arm alone)
    const auto arms = [](Kit& k, bool smoke)
    {
        least_count(k, 4U);
        Function* keep {least_keep(k, k.ptr(k.i32))};
        Function* peek {least_reader(k, k.ptr(k.i32))};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.i32)}, {"n", k.i32}, {"c", k.i32}})};
        k.req(f, k.land(least_rr(k, f, 0, 1, 0), k.gt(least_fx(k, f, 1), least_n(k, "1"))));
        std::vector<const Stmt*> st {k.es(k.call(keep, {least_at(k, f, 0, "1")})),
                                     k.es(k.call(keep, {least_at(k, f, 0, "1")}))};
        const auto arm = [&]()
        {
            std::vector<const Stmt*> a {k.es(k.call(peek, {k.pn(f->param_var(0)), k.pv(f, 1)}))};
            if (smoke)
            {
                const Stmt* v {k.chk(k.no())};
                a.push_back(v);
                k.fail("check", v->loc);
            }
            return k.blk(std::move(a));
        };
        const Stmt* yes {arm()};
        const Stmt* no {arm()};
        st.push_back(k.iff(k.ne(k.pv(f, 2), least_n(k, "0")), yes, no));
        f->body = k.blk(std::move(st));
        k.done(f);
    };
    lc("least_both_arms",
       "a lend in both arms of an if after the keeping calls: each arm has its own statements (four)",
       [=](Kit& k)
       {
           arms(k, false);
       });
    lc("least_both_arms_smoke",
       "the smoke probe of the same program: check(false) at the end of each arm, both reported",
       [=](Kit& k)
       {
           arms(k, true);
       });
    least_case(
        "least_loop_body",
        "the keeping calls and the lend of a local array inside a loop body that ends in abort(): the loop holds no place of the range",
        [](Kit& k)
        {
            least_count(k, 2U);
            Function* keep {least_keep(k, k.ptr(k.i32))};
            Function* peek {least_reader(k, k.ptr(k.i32))};
            Function* stop {k.abort_fn()};
            Function* f {k.fn("f", k.vd, {{"rounds", k.i32}})};
            k.req(f, k.gt(least_fx(k, f, 0), least_n(k, "0")));
            Var* h {f->new_local("h", k.prog.array_of(k.i32, 3U), k.at())};
            f->mark_address_taken(h);
            const auto at = [&](const char* i)
            {
                return k.b.elem_addr(k.addr(h), least_n(k, i), k.at());
            };
            std::vector<const Stmt*> body {k.decl(h, nullptr),
                                           k.store(at("0"), least_n(k, "1")),
                                           k.store(at("1"), least_n(k, "2")),
                                           k.store(at("2"), least_n(k, "3")),
                                           k.es(k.call(keep, {at("1")})),
                                           k.es(k.call(keep, {at("1")})),
                                           k.es(k.call(peek, {at("0"), least_n(k, "3")}))};
            least_smoke_tail(k, body);
            body.push_back(k.es(k.call(stop, {})));
            f->body = k.blk({k.whl(k.gt(k.pv(f, 0), least_n(k, "0")), {k.cl(k.ge(k.pv(f, 0), least_n(k, "0")))},
                                   {k.cl(k.pv(f, 0))}, k.blkc(std::move(body)))});
            k.done(f);
        });
    least_case(
        "least_through_pointer",
        "a contract type that takes reads_range(p, n) and gives nothing back: the lend of the call through the pointer takes the least, and the dispatcher, which calls a keeping implementer, has none",
        [](Kit& k)
        {
            least_count(k, 2U);
            const Type ip {k.ptr(k.i32)};
            FnType* t {FnSel::type(k, "void (int *, int)", k.vd, {ip, k.i32},
                                   [](Kit& kk, Function* f)
                                   {
                                       kk.req(f, least_rr(kk, f, 0, 1, 0));
                                   })};
            Function* imp {k.fn("drop", k.vd, {{"p", ip}, {"n", k.i32}})};
            k.req(imp, least_rr(k, imp, 0, 1, 0));
            imp->body = k.blk({});
            k.done(imp);
            std::vector<SrcLoc> sites;
            sel_register(k, t, {imp}, sites);
            Function* f {k.fn("f", k.vd, {{"fp", FnSel::ptr(t)}, {"p", ip}, {"n", k.i32}})};
            k.req(f, FnSel::nonnull(k, t, k.F(f, 0)));
            k.req(f, k.land(least_rr(k, f, 1, 2, 0), k.gt(least_fx(k, f, 2), least_n(k, "0"))));
            std::vector<const Stmt*> st {
                k.es(k.call(t->call, {k.pn(f->param_var(1)), k.pv(f, 2), k.b.text(k.pv(f, 0), "fp")}))};
            least_smoke_tail(k, st);
            f->body = k.blk(std::move(st));
            k.done(f);
            FnSel::body(k, t);
            k.text_checks.push_back(
                [](const std::string& vpr) -> std::string
                {
                    std::istringstream in(vpr);
                    std::string l;
                    bool dispatcher {false};
                    bool seen {false};
                    while (std::getline(in, l))
                    {
                        if (l.rfind("method ", 0U) == 0U)
                        {
                            dispatcher = l.rfind("method fnptr_call_", 0U) == 0U;
                            seen = seen || dispatcher;
                        }
                        if (dispatcher && l.find("inhale ") != std::string::npos)
                        {
                            return "a dispatcher holds a least statement";
                        }
                    }
                    return seen ? std::string {} : std::string {"the program has no dispatcher method"};
                });
        });

    // ---- no keeping call, a literal lend, a function that holds a literal ----
    least_case(
        "least_no_keeping_call",
        "the callee gives its read share back, so no contract keeps a share: the first slot stands for the range, no statement is written",
        [](Kit& k)
        {
            least_count(k, 0U);
            const Type ip {k.ptr(k.i32)};
            Function* back {k.fn("back_slot", k.vd, {{"x", ip}})};
            k.req(back, k.b.atom(AtomKind::Reads, least_fx(k, back, 0), 0, k.at()));
            k.ens(back, k.b.atom(AtomKind::Reads, least_fx(k, back, 0), 0, k.at()));
            back->body = k.blk({});
            k.done(back);
            Function* peek {least_reader(k, ip)};
            least_f(k, ip, "1",
                    [=](Kit& kk, Function* f)
                    {
                        return std::vector<const Stmt*> {kk.es(kk.call(back, {least_at(kk, f, 0, "1")})),
                                                         kk.es(kk.call(back, {least_at(kk, f, 0, "1")})),
                                                         kk.es(kk.call(peek, {kk.pn(f->param_var(0)), kk.pv(f, 1)}))};
                    });
        });
    least_case(
        "least_literal_lend",
        "a keeping call, then a range lent from a string literal: a literal lend has liveness only, no statement",
        [](Kit& k)
        {
            least_count(k, 0U);
            const Type ip {k.ptr(k.i32)};
            Function* keep {least_keep(k, ip)};
            Function* rdc {least_reader(k, k.ptr(k.i8), "peek_c")};
            Function* f {k.fn("f", k.vd, {{"x", ip}})};
            k.req(f, k.b.atom(AtomKind::Reads, least_fx(k, f, 0), 0, k.at()));
            const Literal* lit {k.prog.add_literal({'a', 'b', 'c'}, k.i8, k.at())};
            std::vector<const Stmt*> st {k.es(k.call(keep, {k.pn(f->param_var(0))})),
                                         k.es(k.call(rdc, {k.b.literal_addr(lit, k.at()), least_n(k, "3")}))};
            least_smoke_tail(k, st);
            f->body = k.blk(std::move(st));
            k.done(f);
        });
    least_case(
        "least_holder",
        "a function that holds a literal and lends a parameter's range after keeping calls: the statement stands before the dividend of the cap",
        [](Kit& k)
        {
            least_count(k, 2U);
            // the statements are followed by the dividend (which takes the least), and the dividend by the capped amount
            k.text_checks.push_back(
                [](const std::string& vpr) -> std::string
                {
                    const size_t last {vpr.rfind("inhale ")};
                    if (last == std::string::npos)
                    {
                        return "no statement";
                    }
                    std::istringstream in(vpr.substr(last));
                    std::string statement;
                    std::string dividend;
                    std::string amount;
                    std::getline(in, statement);
                    std::getline(in, dividend);
                    std::getline(in, amount);
                    if (dividend.find(":= ") == std::string::npos || dividend.find("lm__0") == std::string::npos ||
                        amount.find("< (write / 2)") == std::string::npos || amount.find("lm__") != std::string::npos)
                    {
                        return "the statement does not stand before the dividend of the cap";
                    }
                    return std::string {};
                });
            Function* keep {least_keep(k, k.ptr(k.i32))};
            Function* peek {least_reader(k, k.ptr(k.i32))};
            const Literal* lit {k.prog.add_literal({'a', 'b', 'c'}, k.i8, k.at())};
            least_f(k, k.ptr(k.i32), "1",
                    [=](Kit& kk, Function* f)
                    {
                        Var* q {kk.local(f, "q", kk.ptr(kk.i8))};
                        return std::vector<const Stmt*> {kk.decl(q, kk.b.literal_addr(lit, kk.at())),
                                                         kk.es(kk.call(keep, {least_at(kk, f, 0, "1")})),
                                                         kk.es(kk.call(keep, {least_at(kk, f, 0, "1")})),
                                                         kk.es(kk.call(peek, {kk.pn(f->param_var(0)), kk.pv(f, 1)}))};
                    });
        });

    // ---- the places that keep the first slot ----
    // a walk over a list; in one branch of its body a new block of three, written, two keeping calls, the lend of the block's range, abort().  A walk function's contract holds the instance
    // alone (record 0069 item 4) and it may not declare an array (record 0070 item 11), so the block is allocated in the branch
    lc("least_walk_first_slot",
       "the keeping calls and the lend inside the body of a kept walk: no statement is written there, the first slot stands for the range, and the lend fails as before (question 238, the walk's limit)",
       [](Kit& k)
       {
           least_count(k, 0U);
           const Deep d {deep_kit(k, 1U)};
           const Type ip {k.ptr(k.i32)};
           Function* keep {least_keep(k, ip)};
           Function* peek {least_reader(k, ip)};
           Function* make {heap_alloc_counted_view(k, "malloc", k.i32)};
           Function* stop {k.abort_fn()};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           Var* h {k.local(f, "h", ip)};
           const auto at = [&](const char* i)
           {
               return k.b.elem_addr(k.pn(h), least_n(k, i), k.at());
           };
           const Expr* lend {k.call(peek, {k.pn(h), least_n(k, "3")})};
           const Stmt* branch {k.blk({k.decl(h, k.call(make, {least_n(k, "3")})),
                                      k.iff(k.eq(k.pn(h), k.nul(ip)), k.blk({k.es(k.call(stop, {}))})),
                                      k.store(at("0"), least_n(k, "1")), k.store(at("1"), least_n(k, "2")),
                                      k.store(at("2"), least_n(k, "3")), k.es(k.call(keep, {at("1")})),
                                      k.es(k.call(keep, {at("1")})), k.es(lend), k.es(k.call(stop, {}))})};
           const Stmt* test {k.iff(k.ne(k.leaf(k.pn(n), 0), k.num(k.i32, "0")), branch)};
           f->body = k.blk({walk_loop(k, d, n, walk_body(k, d, f, n, 1, "nx", {test}), k.jid())});
           k.done(f);
           // the rows of the call, as in the const-array cases below: the marked value row fails at slot 1 (first slot)
           k.fail_only("permission", lend->loc, 9U, 5U);
       });
    // const int K[4] = {1, 2, 3, 4};  f() { keep_slot(&K[1]); keep_slot(&K[1]); peek(&K[0], 4); }, `local`: through `const int *p = &K[0];`
    const auto const_array = [](Kit& k, bool local)
    {
        least_count(k, 0U);
        Global* g {k.prog.add_global("K", k.prog.array_of(k.i32, 4U), k.at(), nullptr)};
        for (const char* v : {"1", "2", "3", "4"})
        {
            GlobalLeaf l;
            l.kind = GlobalInit::Value;
            l.value = v;
            l.init = k.num(k.i32, v);
            g->elems.push_back(l);
        }
        g->rest = ArrayRest::Zero;
        g->read_only = true;
        Function* keep {least_keep(k, k.ptr(k.i32))};
        Function* peek {least_reader(k, k.ptr(k.i32))};
        Function* f {k.fn("f", k.vd)};
        Var* p {k.local(f, "p", k.ptr(k.i32))};
        const auto at = [&](const char* i)
        {
            const Expr* base {local ? k.pn(p) : k.b.global_addr(g, k.at())};
            return k.b.elem_addr(base, least_n(k, i), k.at());
        };
        std::vector<const Stmt*> st;
        if (local)
        {
            st.push_back(k.decl(p, k.b.elem_addr(k.b.global_addr(g, k.at()), least_n(k, "0"), k.at())));
        }
        st.push_back(k.es(k.call(keep, {at("1")})));
        st.push_back(k.es(k.call(keep, {at("1")})));
        const Expr* lend {k.call(peek, {local ? k.pn(p) : at("0"), least_n(k, "4")})};
        st.push_back(k.es(lend));
        f->body = k.blk(std::move(st));
        k.done(f);
        // the rows of the call: the shape, first-slot and liveness rows, the amount's two, then the marked value row, which fails at slot 1 (first slot)
        k.fail_only("permission", lend->loc, 9U, 5U);
    };
    lc("least_const_array_first_slot",
       "a const array of static storage lent after keeping calls: the base may be read-only, so no statement is written and the first slot fails as before (session 2)",
       [=](Kit& k)
       {
           const_array(k, false);
       });
    lc("least_const_pointer_local_first_slot",
       "the same through a pointer local in a function that holds the const array: no statement either",
       [=](Kit& k)
       {
           const_array(k, true);
       });

    // ---- two read ranges of the field in `requires`: the first slot (question 1917) ----
    // void f(int *p, int n, int *q, int m) requires(reads_range(p, n) && reads_range(q, m) && n > 1) { keep_slot(&p[1]); keep_slot(&p[1]); peek(p, n); }
    lc("least_two_ranges_first_slot",
       "the caller holds two read ranges of the field: no statement is written, and the first slot fails as before",
       [](Kit& k)
       {
           least_count(k, 0U);
           const Type ip {k.ptr(k.i32)};
           Function* keep {least_keep(k, ip)};
           Function* peek {least_reader(k, ip)};
           Function* f {k.fn("f", k.vd, {{"p", ip}, {"n", k.i32}, {"q", ip}, {"m", k.i32}})};
           k.req(f, k.land(k.land(least_rr(k, f, 0, 1, 0), least_rr(k, f, 2, 3, 1)),
                           k.gt(least_fx(k, f, 1), least_n(k, "1"))));
           const Expr* lend {k.call(peek, {k.pn(f->param_var(0)), k.pv(f, 1)})};
           f->body = k.blk({k.es(k.call(keep, {least_at(k, f, 0, "1")})), k.es(k.call(keep, {least_at(k, f, 0, "1")})),
                            k.es(lend)});
           k.done(f);
           // the rows of the call as in `least_const_array_first_slot`: the marked value row fails at slot 1
           k.fail_only("permission", lend->loc, 9U, 5U);
       });

    // void f(int *p, int n, int *x, int *y) requires(reads_range(p, n) && n > 1 && reads(*x) && reads(*y)) { keep_slot(&p[1]); keep_slot(&p[1]); peek(p, n); }
    lc("least_two_cells_first_slot",
       "one read range and two read cells of the field in `requires`: no statement is written, and the first slot fails as before",
       [](Kit& k)
       {
           least_count(k, 0U);
           const Type ip {k.ptr(k.i32)};
           Function* keep {least_keep(k, ip)};
           Function* peek {least_reader(k, ip)};
           Function* f {k.fn("f", k.vd, {{"p", ip}, {"n", k.i32}, {"x", ip}, {"y", ip}})};
           k.req(f, k.land(k.land(least_rr(k, f, 0, 1, 0), k.gt(least_fx(k, f, 1), least_n(k, "1"))),
                           k.land(k.b.atom(AtomKind::Reads, least_fx(k, f, 2), 1, k.at()),
                                  k.b.atom(AtomKind::Reads, least_fx(k, f, 3), 2, k.at()))));
           const Expr* lend {k.call(peek, {k.pn(f->param_var(0)), k.pv(f, 1)})};
           f->body = k.blk({k.es(k.call(keep, {least_at(k, f, 0, "1")})), k.es(k.call(keep, {least_at(k, f, 0, "1")})),
                            k.es(lend)});
           k.done(f);
           // the rows of the call as in `least_const_array_first_slot`: the marked value row fails at slot 1
           k.fail_only("permission", lend->loc, 9U, 5U);
       });
    // the same with an OWNED range in place of the read range: void f(int *p, int n, int *x, int *y) requires(owns_range(p, n) && n > 1 && reads(*x) && reads(*y))
    lc("least_owned_range_two_cells_first_slot",
       "an owned range and two read cells of the field in `requires`: no statement is written, and the first slot fails as before",
       [](Kit& k)
       {
           least_count(k, 0U);
           const Type ip {k.ptr(k.i32)};
           Function* keep {least_keep(k, ip)};
           Function* peek {least_reader(k, ip)};
           Function* f {k.fn("f", k.vd, {{"p", ip}, {"n", k.i32}, {"x", ip}, {"y", ip}})};
           k.req(f, k.land(k.land(k.b.range_atom(AtomKind::OwnsRange, least_fx(k, f, 0), least_fx(k, f, 1), 0, k.at()),
                                  k.gt(least_fx(k, f, 1), least_n(k, "1"))),
                           k.land(k.b.atom(AtomKind::Reads, least_fx(k, f, 2), 1, k.at()),
                                  k.b.atom(AtomKind::Reads, least_fx(k, f, 3), 2, k.at()))));
           const Expr* lend {k.call(peek, {k.pn(f->param_var(0)), k.pv(f, 1)})};
           f->body = k.blk({k.es(k.call(keep, {least_at(k, f, 0, "1")})), k.es(k.call(keep, {least_at(k, f, 0, "1")})),
                            k.es(lend)});
           k.done(f);
           // the rows of the call as in `least_two_cells_first_slot`: the marked value row fails at slot 1
           k.fail_only("permission", lend->loc, 9U, 5U);
       });
    // void f(int *p, int n, struct Pt *s) requires(reads_range(p, n) && n > 1 && reads(*s)) { keep_slot(&p[1]); keep_slot(&p[1]); peek(p, n); }
    least_case(
        "least_range_and_struct",
        "one read range and one read structure with two cells of the field: the structure counts once, so the range takes the least",
        [](Kit& k)
        {
            least_count(k, 2U);
            StructType* P {k.strukt("Pt", {{"x", k.i32}, {"y", k.i32}})};
            const Type ip {k.ptr(k.i32)};
            Function* keep {least_keep(k, ip)};
            Function* peek {least_reader(k, ip)};
            Function* f {k.fn("f", k.vd, {{"p", ip}, {"n", k.i32}, {"s", k.ptr(k.st(P))}})};
            k.req(f, k.land(k.land(least_rr(k, f, 0, 1, 0), k.gt(least_fx(k, f, 1), least_n(k, "1"))),
                            k.b.atom(AtomKind::Reads, least_fx(k, f, 2), 1, k.at())));
            std::vector<const Stmt*> st {k.es(k.call(keep, {least_at(k, f, 0, "1")})),
                                         k.es(k.call(keep, {least_at(k, f, 0, "1")})),
                                         k.es(k.call(peek, {k.pn(f->param_var(0)), k.pv(f, 1)}))};
            least_smoke_tail(k, st);
            f->body = k.blk(std::move(st));
            k.done(f);
        });

    // ---- a slot with nothing ----
    // void take(int *x) requires(owns(*x)) {}  void f(int *p, int n) requires(owns_range(p, n) && n > 1) { take(&p[1]); keep_slot(&p[0]); peek(p, n); }
    lc("least_element_gone",
       "an element given away whole before the lend: the least is none, so the row `none < amount` of the atom fails at the call",
       [](Kit& k)
       {
           least_count(k, 2U);
           const Type ip {k.ptr(k.i32)};
           Function* take {k.fn("take", k.vd, {{"x", ip}})};
           k.req(take, k.b.atom(AtomKind::Owns, least_fx(k, take, 0), 0, k.at()));
           take->body = k.blk({});
           k.done(take);
           Function* keep {least_keep(k, ip)};
           Function* peek {least_reader(k, ip)};
           Function* f {k.fn("f", k.vd, {{"p", ip}, {"n", k.i32}})};
           k.req(f, k.land(k.b.range_atom(AtomKind::OwnsRange, least_fx(k, f, 0), least_fx(k, f, 1), 0, k.at()),
                           k.gt(least_fx(k, f, 1), least_n(k, "1"))));
           const Expr* lend {k.call(peek, {k.pn(f->param_var(0)), k.pv(f, 1)})};
           f->body = k.blk({k.es(k.call(take, {least_at(k, f, 0, "1")})), k.es(k.call(keep, {least_at(k, f, 0, "0")})),
                            k.es(lend)});
           k.done(f);
           // the rows of the call: the shape, first-slot and liveness rows, `none < amount` (the least over the range: none at p[1]), which fails
           k.fail_only("permission", lend->loc, 9U, 3U);
       });

    // ---- order D (record 0081 item 4): the marked rows of an `owns_range` over structures, rows or matrices stand before its shape row at a call; over cells they keep their place ----
    // struct P { int x; int y; }; void g(struct P *p, int n) requires(owns_range(p, n)) ensures(the same) {}
    // void f(struct P *p, int n) requires(owns_range(p, n) && n > 0 && n < 100) ensures(owns_range(p, n)) { g(p, n [+ 1]); }
    const auto struct_forward = [](Kit& k, bool more) -> SrcLoc
    {
        StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
        const Type sp {k.ptr(k.st(P))};
        const auto own = [](Kit& kk, Function* h)
        {
            return kk.b.range_atom(AtomKind::OwnsRange, least_fx(kk, h, 0), least_fx(kk, h, 1), 0, kk.at());
        };
        Function* g {k.fn("g", k.vd, {{"p", sp}, {"n", k.i32}})};
        k.req(g, own(k, g));
        k.ens(g, own(k, g));
        g->body = k.blk({});
        k.done(g);
        Function* f {k.fn("f", k.vd, {{"p", sp}, {"n", k.i32}})};
        k.req(f, k.land(own(k, f),
                        k.land(k.gt(least_fx(k, f, 1), least_n(k, "0")), k.lt(least_fx(k, f, 1), least_n(k, "100")))));
        k.ens(f, own(k, f));
        const Expr* c {k.call(g, {k.pv(f, 0), more ? k.add(k.pv(f, 1), least_n(k, "1")) : k.pv(f, 1)})};
        f->body = k.blk({k.es(c)});
        k.done(f);
        return c->loc;
    };
    lc("orderd_struct_forward",
       "a range of structures forwarded whole to a callee that owns it: the marked rows before the shape row pass",
       [=](Kit& k)
       {
           struct_forward(k, false);
       });
    lc("orderd_struct_forward_one_more_fail",
       "the same forwarding one element more than it owns: one error, the marked row of the member `x`, which ends the path before the shape row and the length facts",
       [=](Kit& k)
       {
           const SrcLoc at {struct_forward(k, true)};
           // the permission rows of the member `x`: its value row (first, the one that fails), its flag row and its type's range under the flag
           k.fail_only("permission", at, 3U, 0U, "(the member `x` of every element)");
       });

    // void g(struct P *p, int n) requires(n == 0 || owns_range(p, n)) ensures(the same) {}
    // void f(struct P *p, int n) requires(owns_range(p, n) && n > 0 && n < 100) ensures(owns_range(p, n)) { g(p, n [+ 1]); }
    const auto guarded_forward = [](Kit& k, bool more) -> SrcLoc
    {
        StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
        const Type sp {k.ptr(k.st(P))};
        const auto own = [](Kit& kk, Function* h)
        {
            return kk.b.range_atom(AtomKind::OwnsRange, least_fx(kk, h, 0), least_fx(kk, h, 1), 0, kk.at());
        };
        Function* g {k.fn("g", k.vd, {{"p", sp}, {"n", k.i32}})};
        k.req(g, k.lor(k.eq_c(least_fx(k, g, 1), k.i32, "0"), own(k, g)));
        k.ens(g, k.lor(k.eq_c(least_fx(k, g, 1), k.i32, "0"), own(k, g)));
        g->body = k.blk({});
        k.done(g);
        Function* f {k.fn("f", k.vd, {{"p", sp}, {"n", k.i32}})};
        k.req(f, k.land(own(k, f),
                        k.land(k.gt(least_fx(k, f, 1), least_n(k, "0")), k.lt(least_fx(k, f, 1), least_n(k, "100")))));
        k.ens(f, own(k, f));
        const Expr* c {k.call(g, {k.pv(f, 0), more ? k.add(k.pv(f, 1), least_n(k, "1")) : k.pv(f, 1)})};
        f->body = k.blk({k.es(c)});
        k.done(f);
        // at the call each leaf's marked rows stand in an `if (g) { }` and the shape row, under the same guard, follows the last of them
        k.text_checks.push_back(
            [](const std::string& t) -> std::string
            {
                std::vector<std::string> lines;
                std::istringstream in(t);
                std::string l;
                while (std::getline(in, l))
                {
                    const size_t at {l.find_first_not_of(' ')};
                    lines.push_back(at == std::string::npos ? std::string {} : l.substr(at));
                }
                const auto block = [&](size_t i)
                {
                    return lines[i].rfind("if (", 0U) == 0U && lines[i + 1U].rfind("assert forall ", 0U) == 0U &&
                           lines[i + 2U].rfind("assert forall ", 0U) == 0U && lines[i + 3U] == "}";
                };
                for (size_t i {0U}; i + 8U < lines.size(); ++i)
                {
                    if (block(i) && block(i + 4U) && lines[i + 8U].find(" ==> (") != std::string::npos &&
                        lines[i + 8U].find("len(block_of(t__") != std::string::npos)
                    {
                        return std::string {};
                    }
                }
                return std::string {
                    "the call's marked rows in `if (g) { }` do not stand directly before the shape row"};
            });
        return c->loc;
    };
    lc("orderd_guarded_forward",
       "a guarded owned range forwarded whole: the marked rows in `if (g) { }` before the shape row pass",
       [=](Kit& k)
       {
           guarded_forward(k, false);
       });
    lc("orderd_guarded_forward_one_more_fail",
       "the same forwarding one element more than it owns: one error, the first marked row, which ends the path",
       [=](Kit& k)
       {
           k.fail_only("permission", guarded_forward(k, true), 12U, 0U);
       });

    // void h(struct P *a, int na, struct P *b, int nb) requires(owns_range(a, na) && owns_range(b, nb)) ensures(the same) {}
    // void f(struct P *p, int n, struct P *q, int m) requires(owns_range(p, n) && owns_range(q, m) && n > 0 && m > 0 && m < 100) ensures(both) { h(p, n, q, m [+ 1]); }
    const auto two_owned = [](Kit& k, bool more) -> SrcLoc
    {
        StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
        const Type sp {k.ptr(k.st(P))};
        const auto own = [](Kit& kk, Function* h, int p, int n, int amount)
        {
            return kk.b.range_atom(AtomKind::OwnsRange, least_fx(kk, h, p), least_fx(kk, h, n), amount, kk.at());
        };
        Function* h {k.fn("h", k.vd, {{"a", sp}, {"na", k.i32}, {"b", sp}, {"nb", k.i32}})};
        k.req(h, k.land(own(k, h, 0, 1, 0), own(k, h, 2, 3, 1)));
        k.ens(h, k.land(own(k, h, 0, 1, 0), own(k, h, 2, 3, 1)));
        h->body = k.blk({});
        k.done(h);
        Function* f {k.fn("f", k.vd, {{"p", sp}, {"n", k.i32}, {"q", sp}, {"m", k.i32}})};
        k.req(f, k.land(k.land(own(k, f, 0, 1, 0), own(k, f, 2, 3, 1)),
                        k.land(k.gt(least_fx(k, f, 1), least_n(k, "0")),
                               k.land(k.gt(least_fx(k, f, 3), least_n(k, "0")),
                                      k.lt(least_fx(k, f, 3), least_n(k, "100"))))));
        k.ens(f, k.land(own(k, f, 0, 1, 0), own(k, f, 2, 3, 1)));
        const Expr* c {
            k.call(h, {k.pv(f, 0), k.pv(f, 1), k.pv(f, 2), more ? k.add(k.pv(f, 3), least_n(k, "1")) : k.pv(f, 3)})};
        f->body = k.blk({k.es(c)});
        k.done(f);
        return c->loc;
    };
    lc("orderd_two_owned", "two owned ranges forwarded whole: each atom's marked rows before its own shape row pass",
       [=](Kit& k)
       {
           two_owned(k, false);
       });
    lc("orderd_two_owned_second_more_fail",
       "the same with the second range one element longer than the caller owns: the first atom's rows pass and the second's first marked row is the one error",
       [=](Kit& k)
       {
           // the rows of the call: the first atom's marked rows (0 to 3), shape and liveness rows (4, 5); the second atom's marked value row of `x` (6) is the one that fails
           k.fail_only("permission", two_owned(k, true), 26U, 6U);
       });

    // over cells the rows keep their order: the shape row before the marked rows (record 0081 item 4, question 1918)
    // void g(int *p, int n) requires(owns_range(p, n)) ensures(the same) {}  void f(int *p, int n) requires(owns_range(p, n)) ensures(the same) { g(p, n); }
    lc("orderd_cells_keep_order",
       "a range of cells forwarded whole: the shape row of the call stands before the first marked row",
       [](Kit& k)
       {
           const Type ip {k.ptr(k.i32)};
           const auto own = [](Kit& kk, Function* h)
           {
               return kk.b.range_atom(AtomKind::OwnsRange, least_fx(kk, h, 0), least_fx(kk, h, 1), 0, kk.at());
           };
           Function* g {k.fn("g", k.vd, {{"p", ip}, {"n", k.i32}})};
           k.req(g, own(k, g));
           k.ens(g, own(k, g));
           g->body = k.blk({});
           k.done(g);
           Function* f {k.fn("f", k.vd, {{"p", ip}, {"n", k.i32}})};
           k.req(f, own(k, f));
           k.ens(f, own(k, f));
           f->body = k.blk({k.es(k.call(g, {k.pv(f, 0), k.pv(f, 1)}))});
           k.done(f);
           k.text_checks.push_back(
               [](const std::string& t) -> std::string
               {
                   std::istringstream in(t);
                   std::string l;
                   bool shape {false};
                   while (std::getline(in, l))
                   {
                       const size_t at {l.find_first_not_of(' ')};
                       const std::string line {at == std::string::npos ? std::string {} : l.substr(at)};
                       if (line.rfind("assert forall ", 0U) == 0U && line.find("block_of(t__") != std::string::npos &&
                           line.find(" ==> acc(") != std::string::npos)
                       {
                           return shape ? std::string {}
                                        : std::string {"a marked row of the call stands before its shape row"};
                       }
                       shape = shape ||
                               (line.rfind("assert ", 0U) == 0U && line.find("len(block_of(t__") != std::string::npos);
                   }
                   return std::string {"the call has no marked row"};
               });
       });

    // A later wrong call after a wrong one (record 0081 item 4; Audit D, S1): the first call's count may pass the array's end.
    // void t(T *p, int n) requires(owns_range(p, n)) ensures(the same) {}  void w(int n) requires(n >= 0 && n <= 5) { T a[4] = {0}; T b[2] = {0}; t(a, n); t(b, 3); }
    const auto later = [](Kit& k, bool structs) -> std::pair<SrcLoc, SrcLoc>
    {
        StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
        const Type elem {structs ? k.st(P) : k.i32};
        const Type ep {k.ptr(elem)};
        const auto own = [](Kit& kk, Function* h)
        {
            return kk.b.range_atom(AtomKind::OwnsRange, least_fx(kk, h, 0), least_fx(kk, h, 1), 0, kk.at());
        };
        Function* g {k.fn("t", k.vd, {{"p", ep}, {"n", k.i32}})};
        k.req(g, own(k, g));
        k.ens(g, own(k, g));
        g->body = k.blk({});
        k.done(g);
        Function* f {k.fn("w", k.vd, {{"n", k.i32}})};
        k.req(f, k.land(k.gt(least_fx(k, f, 0), least_n(k, "-1")), k.lt(least_fx(k, f, 0), least_n(k, "6"))));
        Var* a {f->new_local("a", k.prog.array_of(elem, 4U), k.at())};
        f->mark_address_taken(a);
        a->zero_filled = true;
        Var* b {f->new_local("b", k.prog.array_of(elem, 2U), k.at())};
        f->mark_address_taken(b);
        b->zero_filled = true;
        const Expr* first {k.call(g, {k.b.elem_addr(k.addr(a), least_n(k, "0"), k.at()), k.pv(f, 0)})};
        const Expr* second {k.call(g, {k.b.elem_addr(k.addr(b), least_n(k, "0"), k.at()), least_n(k, "3")})};
        f->body = k.blkc({k.decl(a, nullptr), k.decl(b, nullptr), k.es(first), k.es(second)});
        k.done(f);
        return {first->loc, second->loc};
    };
    lc("orderd_later_hidden_struct_fail",
       "over structures: the first call's marked row fails and ends the path, so the later wrong call is not reported: one error, as record 0081 item 4 states",
       [=](Kit& k)
       {
           k.fail_only("permission", later(k, true).first, 12U, 0U);
       });
    lc("orderd_later_reported_cells_fail",
       "the same over cells: the first call's shape row fails and Silicon goes on under it, so the later wrong call is reported too: two errors",
       [=](Kit& k)
       {
           const auto [first, second] = later(k, false);
           k.fail_only("permission", first, 8U, 0U);
           k.fail_only("permission", second, 8U, 0U);
       });
}

} // namespace
