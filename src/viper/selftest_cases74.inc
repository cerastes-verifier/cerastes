// (included by selftest.cpp) M4.6 session 9, question 668 (record 0075 item 9, "Amended in session 9"; the design is build/m4.6/s9/668/design-668.md and its addendum for question 670): a CALL in a function that
// holds a group (a literal's or a read-only global's) lends a place of its own parameter, or of a pointer local initialized from one, to a callee.  Cases `mc_*` (each verifies, its twin fails at the one row
// the record names).  The amount the call lends is the place's OWN amount: `perm(..)` less `((lvloc(block_of(P)) == lvloc(G)) ? S : none)` for every held group, in `held_group_rows` order, and for a `reads`
// cell of a held group's field the cell's value and flag amounts less the cell terms of the loop's snapshots.  A place that is not the parameter's own as written keeps its text: every case that must keep
// the text `lacks` the term and `has` the plain line.
namespace {

void define_mc_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto CP = [](Kit& k)
    {
        return k.ptr(k.i8);
    };
    auto IP = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto has = [](Kit& k, const std::string& needle)
    {
        k.text_checks.push_back(
            [needle](const std::string& vpr)
            {
                if (vpr.find(needle) != std::string::npos)
                {
                    return std::string();
                }
                std::string where;
                for (size_t at {vpr.find(":= perm(")}; at != std::string::npos && where.size() < 900U;
                     at = vpr.find(":= perm(", at + 1U))
                {
                    const size_t from {vpr.rfind('\n', at) + 1U};
                    where += "\n    " + vpr.substr(from, vpr.find('\n', at) - from);
                }
                return "the Viper lacks `" + needle + "`; its amounts:" + where;
            });
    };
    auto lacks = [](Kit& k, const std::string& needle)
    {
        k.text_checks.push_back(
            [needle](const std::string& vpr)
            {
                return vpr.find(needle) == std::string::npos ? std::string()
                                                             : "the Viper has `" + needle + "` and must not";
            });
    };
    // a positive case and its vacuity twin (the same with check(false) last, which must fail: the rows of the groups and of the place are consistent)
    auto lcv = [](const char* name, const char* doc, const std::function<void(Kit&)>& build)
    {
        lc(name, doc, build);
        lc(std::string(name) + "_vacuity",
           "the same with check(false) after everything: it fails (the rows of the groups and of the lent place are consistent)",
           [build](Kit& k)
           {
               k.vac_tail = true;
               build(k);
               k.fail("check", k.vac_loc);
           });
    };
    // a read-only global `const int K[2] = {1, 2}`
    auto rog = [](Kit& k) -> Global*
    {
        Global* g {k.prog.add_global("K", k.prog.array_of(k.i32, 2U), k.at(), nullptr)};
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
        return g;
    };
    auto RR = [=](Kit& k, Function* f, int p, int n)
    {
        return k.b.range_atom(AtomKind::ReadsRange, fx(k, f, p), fx(k, f, n), 0, k.at());
    };
    auto RO = [=](Kit& k, Function* f, int p, int n)
    {
        return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, p), fx(k, f, n), 0, k.at());
    };

    // ---- the program of every case ----
    // void callee(T *p [, int n]) requires(<atom on p>) [ensures(<the same>)] { <writes or reads *p> }          the callee: `set`/`seta` (owns), `get` (reads), `fill` (owns_range), `scan` (reads_range)
    // void f(T *p [, int n] [, int *q]) requires(<atom on p>) ensures(<the same>) { [char *s = "x";] [char *t = "y";] [<the lent place>] callee(<place>[, count]); [check(*p == 1);] check(s[0] == 'x' | K[0] == 1); }
    // `sh`: what the callee takes (cell of `int`, a `char` cell that it reads, an `int` cell that it reads, a range it owns, a range it reads, a member `&s->a`); `rt`: what the argument is
    // (the parameter itself; a pointer local copy `r = p` (`r = p + 1` for the range); the same assigned a second time; a local copied from a local; the address-taken pointer local; a pointer local tied to a
    // literal; a local cell; a heap place); `ro`: the read-only global `K` is the held group instead of the literal; `lits`: the literals (1 or 2); `caller_reads`: the caller holds the place by `reads`,
    // else by `owns`; `keep`: the callee does not give the place back; `wrong`: a `check(*p == 1)` after the call that the callee's contract does not give
    enum class Sh
    {
        OwnsCell,
        ReadsChar,
        ReadsInt,
        OwnsRange,
        ReadsRange,
        Member
    };
    enum class Rt
    {
        Param,
        Copy,
        Assigned,
        TwoLevel,
        AddrTaken,
        Tied,
        LocalCell,
        Heap
    };
    struct Spec
    {
        Sh sh {Sh::OwnsCell};
        Rt rt {Rt::Param};
        bool ro {false};
        int lits {1};
        bool caller_reads {false};
        bool keep {false};
        bool wrong {false};
    };
    struct Made
    {
        const Stmt* call {nullptr};
        SrcLoc call_loc; // the call expression's position (the map's row of the call's precondition)
        const Stmt* wrong {nullptr};
        Function* f {nullptr};
        std::string r; // the Viper name of the pointer local `r` (`v_r__<id>`), if any
    };
    const auto lend_prog = [=](Kit& k, const Spec& sp) -> Made
    {
        Made out;
        const bool range {sp.sh == Sh::OwnsRange || sp.sh == Sh::ReadsRange};
        const bool cal_reads {sp.sh == Sh::ReadsChar || sp.sh == Sh::ReadsInt || sp.sh == Sh::ReadsRange};
        const bool chr {sp.sh == Sh::ReadsChar || sp.rt == Rt::Tied};
        const Type T {chr ? k.i8 : k.i32};
        StructType* S {sp.sh == Sh::Member ? k.strukt("S", {{"a", k.i32}, {"b", k.i32}}) : nullptr};
        Function* heap_malloc {sp.rt == Rt::Heap ? heap_alloc_view(k, "malloc", k.i32, false) : nullptr};
        Function* heap_free {sp.rt == Rt::Heap ? heap_free_view(k, k.i32) : nullptr};
        // the callee
        std::vector<Kit::P> cp {{"p", k.ptr(T)}};
        if (range)
        {
            cp.push_back({"n", k.i32});
        }
        const char* cname {sp.sh == Sh::Member       ? "seta"
                           : sp.sh == Sh::OwnsRange  ? "fill"
                           : sp.sh == Sh::ReadsRange ? "scan"
                           : cal_reads               ? "get"
                                                     : "set"};
        Function* cal {k.fn(cname, k.vd, cp)};
        auto cal_atom = [&](Function* g)
        {
            if (range)
            {
                return k.land(k.ge_c(fx(k, g, 1), k.i32, "0"),
                              sp.sh == Sh::OwnsRange ? RO(k, g, 0, 1) : RR(k, g, 0, 1));
            }
            return k.b.atom(cal_reads ? AtomKind::Reads : AtomKind::Owns, fx(k, g, 0), 0, k.at());
        };
        k.req(cal, cal_atom(cal));
        if (!sp.keep)
        {
            k.ens(cal, cal_atom(cal));
        }
        if (range)
        {
            cal->body = k.blk({});
        }
        else if (cal_reads)
        {
            Var* t {k.local(cal, "t", T)};
            cal->body = k.blk({k.decl(t, k.deref(k.pn(cal->param_var(0))))});
        }
        else
        {
            cal->body = k.blk({k.store(k.pn(cal->param_var(0)), N(k, "1"))});
        }
        k.done(cal);
        // the caller
        const bool tied {sp.rt == Rt::Tied};
        const bool local_cell {sp.rt == Rt::LocalCell};
        const bool heap {sp.rt == Rt::Heap};
        std::vector<Kit::P> fp;
        if (!tied && !local_cell && !heap)
        {
            fp.push_back({"p", sp.sh == Sh::Member ? k.ptr(k.st(S)) : k.ptr(T)});
            if (range)
            {
                fp.push_back({"n", k.i32});
            }
            if (sp.rt == Rt::Assigned)
            {
                fp.push_back({"q", k.ptr(T)});
            }
        }
        Function* f {k.fn("f", k.vd, fp)};
        out.f = f;
        const bool has_p {!fp.empty()};
        auto caller_atom = [&]()
        {
            if (range)
            {
                return k.land(k.land(k.ge_c(fx(k, f, 1), k.i32, "1"), k.le_c(fx(k, f, 1), k.i32, "99")),
                              sp.caller_reads ? RR(k, f, 0, 1) : RO(k, f, 0, 1));
            }
            return k.b.atom(sp.caller_reads ? AtomKind::Reads : AtomKind::Owns, fx(k, f, 0), 0, k.at());
        };
        if (has_p)
        {
            k.req(f, caller_atom());
            k.ens(f, caller_atom());
            if (sp.rt == Rt::Assigned)
            {
                k.req(f, k.b.atom(AtomKind::Owns, fx(k, f, 1), 1, k.at()));
                k.ens(f, k.b.atom(AtomKind::Owns, fx(k, f, 1), 1, k.at()));
            }
        }
        const Global* g {sp.ro ? rog(k) : nullptr};
        // the locals, in an order that fixes their ids: the pointer locals first
        Var* r {nullptr};
        Var* r2 {nullptr};
        if (sp.rt == Rt::Copy || sp.rt == Rt::Assigned || sp.rt == Rt::TwoLevel)
        {
            r = k.local(f, "r", sp.sh == Sh::Member ? IP(k) : k.ptr(T));
        }
        if (sp.rt == Rt::TwoLevel)
        {
            r2 = k.local(f, "r2", k.ptr(T));
        }
        if (sp.rt == Rt::AddrTaken)
        {
            r = k.cell(f, "r", k.ptr(T));
        }
        if (r != nullptr)
        {
            out.r = "v_r__" + std::to_string(r->id);
        }
        if (tied)
        {
            r = k.local(f, "q", CP(k));
        }
        Var* x {local_cell ? k.cell(f, "x", k.i32) : nullptr};
        Var* hp {heap ? k.local(f, "h", IP(k)) : nullptr};
        Var* s {!sp.ro ? k.local(f, "s", CP(k)) : nullptr};
        Var* s2 {!sp.ro && sp.lits >= 2 ? k.local(f, "u", CP(k)) : nullptr};
        std::vector<const Stmt*> st;
        if (!sp.ro)
        {
            st.push_back(k.decl(s, k.b.literal_addr(k.prog.add_literal({120}, k.i8, k.at()), k.at())));
        }
        if (s2 != nullptr)
        {
            st.push_back(k.decl(s2, k.b.literal_addr(k.prog.add_literal({121}, k.i8, k.at()), k.at())));
        }
        const Expr* base {has_p ? k.pn(f->param_var(0)) : nullptr};
        const Expr* place {sp.sh == Sh::Member ? k.mem(base, 0) : base};
        std::vector<const Expr*> args;
        std::vector<const Stmt*> body;
        auto call_it = [&](const Expr* arg, const Expr* count)
        {
            std::vector<const Expr*> a {arg};
            if (count != nullptr)
            {
                a.push_back(count);
            }
            const Expr* c {k.call(cal, a)};
            out.call_loc = c->loc;
            out.call = k.es(c);
            return out.call;
        };
        switch (sp.rt)
        {
            case Rt::Param:
                body.push_back(call_it(place, range ? k.pn(f->param_var(1)) : nullptr));
                break;
            case Rt::Copy:
            {
                // a range is lent from `p + 1` (n - 1 elements), a cell or a member from `p`/`&p->a`
                const Expr* init {range ? k.b.elem_addr(base, N(k, "1"), k.at(), ElemForm::Add) : place};
                body.push_back(k.decl(r, init));
                body.push_back(call_it(k.pn(r), range ? k.sub(k.pn(f->param_var(1)), N(k, "1")) : nullptr));
                break;
            }
            case Rt::Assigned:
                body.push_back(k.decl(r, base));
                body.push_back(k.asg(r, k.pn(f->param_var(1))));
                body.push_back(call_it(k.pn(r), nullptr));
                break;
            case Rt::TwoLevel:
                body.push_back(k.decl(r, base));
                body.push_back(k.decl(r2, k.pn(r)));
                body.push_back(call_it(k.pn(r2), nullptr));
                break;
            case Rt::AddrTaken:
                body.push_back(k.decl(r, base));
                body.push_back(call_it(k.pn(r), nullptr));
                break;
            case Rt::Tied:
                body.push_back(k.decl(r, k.b.literal_addr(k.prog.add_literal({122}, k.i8, k.at()), k.at())));
                body.push_back(call_it(k.pn(r), nullptr));
                break;
            case Rt::LocalCell:
                body.push_back(k.decl(x, N(k, "7")));
                body.push_back(call_it(k.addr(x), nullptr));
                break;
            case Rt::Heap:
            {
                body.push_back(k.decl(hp, k.call(heap_malloc, {})));
                std::vector<const Stmt*> inner {k.store(k.pn(hp), N(k, "5")), call_it(k.pn(hp), nullptr),
                                                k.es(k.call(heap_free, {k.pn(hp)}))};
                body.push_back(k.iff(k.ne(k.pn(hp), k.nul(IP(k))), k.blkc(std::move(inner))));
                break;
            }
        }
        if (sp.wrong)
        {
            out.wrong = k.chk(k.eq_c(k.deref(k.pn(f->param_var(0))), k.i32, "1"));
            body.push_back(out.wrong);
        }
        for (const Stmt* b : body)
        {
            st.push_back(b);
        }
        if (sp.ro)
        {
            st.push_back(
                k.chk(k.eq_c(k.deref(k.b.elem_addr(k.b.global_addr(g, k.at()), N(k, "0"), k.at())), k.i32, "1")));
        }
        else if (!tied)
        {
            st.push_back(k.chk(k.eq_c(k.deref(k.b.elem_addr(k.pn(s), N(k, "0"), k.at())), k.i8, "120")));
        }
        if (k.vac_tail)
        {
            const Stmt* v {k.chk(k.no())};
            st.push_back(v);
            k.vac_loc = v->loc;
        }
        f->body = k.blkc(std::move(st));
        k.done(f);
        return out;
    };

    const std::string LIVE_P {"perm(lvloc(block_of(v_p__0)).lv)"};
    const std::string TERM_LIT {" - ((lvloc(block_of(v_p__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)"};

    // ---- a parameter's own place, beside a literal or a read-only global (design 668, 2.2's table) ----
    lcv("mc_lend_owns_cell_lit",
        "item 9 (question 668): `owns(*p)` of an `int` lent to a callee that gives it back, beside a literal: the call lends the place's own amount, `perm(lvloc(block_of(p)).lv)` less the literal's share",
        [=](Kit& k)
        {
            lend_prog(k, Spec {});
            has(k, "t__0 := " + LIVE_P + TERM_LIT);
        });
    lc("mc_lend_owns_cell_lit_keep",
       "the twin: the callee keeps the cell: the caller returns without owning `*p` (`permission` at the function's end)",
       [=](Kit& k)
       {
           Spec sp;
           sp.keep = true;
           const Made m {lend_prog(k, sp)};
           has(k, "t__0 := " + LIVE_P + TERM_LIT);
           k.fail_only("permission", m.f->end_loc, 6U, 1U, "returns without owning `*p`");
       });
    lc("mc_lend_owns_cell_lit_wrong",
       "the twin: a `check(*p == 1)` after the call that the callee's contract (`owns(*p)` only) does not give: `check`",
       [=](Kit& k)
       {
           Spec sp;
           sp.wrong = true;
           const Made m {lend_prog(k, sp)};
           k.fail("check", m.wrong->loc);
       });
    lcv("mc_lend_owns_cell_ro",
        "the same beside a read-only global `K` (no cap: the amount stays inline in the call, one term over `GB_K`)",
        [=](Kit& k)
        {
            Spec sp;
            sp.ro = true;
            lend_prog(k, sp);
            has(k, "(" + LIVE_P + " - ((lvloc(block_of(v_p__0)) == lvloc(GB_K__0())) ? (write / 2) : none))");
        });
    lcv("mc_lend_owns_cell_two_lits",
        "two literals held: one term per group, in the order of the groups' rows (the share is `write / 3`)",
        [=](Kit& k)
        {
            Spec sp;
            sp.lits = 2;
            lend_prog(k, sp);
            has(k,
                "t__0 := (" + LIVE_P +
                    " - ((lvloc(block_of(v_p__0)) == lvloc(block_of(LIT_1()))) ? (write / 3) : none)) - ((lvloc(block_of(v_p__0)) == lvloc(block_of(LIT_2()))) ? (write / 3) : none)");
        });
    lcv("mc_lend_member_lit",
        "a member's address `&s->a` lent to a callee that gives it back, beside a literal: the root `loc(member(s, 0), 0)` is the parameter's own place",
        [=](Kit& k)
        {
            Spec sp;
            sp.sh = Sh::Member;
            lend_prog(k, sp);
            has(k,
                "t__0 := perm(lvloc(block_of(loc(member(v_p__0, 0), 0))).lv) - ((lvloc(block_of(loc(member(v_p__0, 0), 0))) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)");
        });
    lcv("mc_lend_owns_range_lit",
        "`owns_range(p, n)` lent whole to a callee that gives it back, beside a literal: the range's liveness amount is the place's own",
        [=](Kit& k)
        {
            Spec sp;
            sp.sh = Sh::OwnsRange;
            lend_prog(k, sp);
            has(k,
                "t__2 := perm(lvloc(block_of(t__0)).lv) - ((lvloc(block_of(t__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)");
        });
    lc("mc_lend_owns_range_lit_keep",
       "the twin: the callee keeps the range: the caller returns without owning `p[0..n)` (`permission` at the function's end)",
       [=](Kit& k)
       {
           Spec sp;
           sp.sh = Sh::OwnsRange;
           sp.keep = true;
           const Made m {lend_prog(k, sp)};
           k.fail_only("permission", m.f->end_loc, 6U, 0U, "returns without owning `p[0..n)`");
       });
    lcv("mc_lend_owns_range_ro", "the same beside a read-only global `K`",
        [=](Kit& k)
        {
            Spec sp;
            sp.sh = Sh::OwnsRange;
            sp.ro = true;
            lend_prog(k, sp);
            has(k,
                "perm(lvloc(block_of(t__0)).lv) - ((lvloc(block_of(t__0)) == lvloc(GB_K__0())) ? (write / 2) : none)");
        });
    lcv("mc_lend_reads_char_lit",
        "`reads(*p)` of a `char` lent to a callee that reads it, beside a `char` literal (the group has the cell's field): the value and flag amounts and the liveness are the place's own",
        [=](Kit& k)
        {
            Spec sp;
            sp.sh = Sh::ReadsChar;
            sp.caller_reads = true;
            lend_prog(k, sp);
            has(k,
                "(perm(v_p__0.v_schar) - ((((block_of(v_p__0) == block_of(LIT_1())) && (offset_of(LIT_1()) <= offset_of(v_p__0))) && (offset_of(v_p__0) < (offset_of(LIT_1()) + 2))) ? (write / 2) : none))");
            has(k,
                "(perm(v_p__0.d_schar) - ((((block_of(v_p__0) == block_of(LIT_1())) && (offset_of(LIT_1()) <= offset_of(v_p__0))) && (offset_of(v_p__0) < (offset_of(LIT_1()) + 2))) ? (write / 2) : none))");
            has(k, "(" + LIVE_P + TERM_LIT + ")");
        });
    lcv("mc_lend_reads_int_ro",
        "`reads(*p)` of an `int` beside a `const int K[2]` (the group has the cell's field), the offsets from 0: the cell terms over `GB_K`",
        [=](Kit& k)
        {
            Spec sp;
            sp.sh = Sh::ReadsInt;
            sp.ro = true;
            sp.caller_reads = true;
            lend_prog(k, sp);
            has(k,
                "(perm(v_p__0.v_int) - ((((block_of(v_p__0) == GB_K__0()) && (0 <= offset_of(v_p__0))) && (offset_of(v_p__0) < 2)) ? (write / 2) : none))");
        });
    lcv("mc_lend_owns_to_reads_int_lit",
        "the caller holds `owns(*p)` of an `int` and lends it to a callee that reads it, beside a `char` literal (no group of the cell's field): the liveness amount is the place's own, the value and flag amounts (`write`) are not",
        [=](Kit& k)
        {
            Spec sp;
            sp.sh = Sh::ReadsInt;
            lend_prog(k, sp);
            has(k, LIVE_P + TERM_LIT);
            lacks(k, "(block_of(v_p__0) == block_of(LIT_1()))");
        });
    lcv("mc_lend_reads_int_lit_keeps_text",
        "the caller holds `reads(*p)` of an `int` and lends it to a callee that reads it, beside a `char` literal (no group of the cell's field): its own amount bounds the lend, the text is as it was",
        [=](Kit& k)
        {
            Spec sp;
            sp.sh = Sh::ReadsInt;
            sp.caller_reads = true;
            lend_prog(k, sp);
            lacks(k, "? (write / 2) : none");
            has(k, "perm(lvloc(block_of(v_p__0)).lv)");
        });
    lcv("mc_lend_owns_range_to_reads_range_lit",
        "the caller holds `owns_range(p, n)` and lends it to a callee that reads the range, beside a literal: no read amount of the caller bounds the lend, so the liveness amount is the place's own",
        [=](Kit& k)
        {
            Spec sp;
            sp.sh = Sh::ReadsRange;
            lend_prog(k, sp);
            has(k, " - ((lvloc(block_of(t__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)");
        });
    lcv("mc_lend_reads_range_lit_keeps_text",
        "the caller holds `reads_range(p, n)` and lends it to a callee that reads the range, beside a literal: the caller's own read amount bounds the lend (question 657's tests), the text is as it was",
        [=](Kit& k)
        {
            Spec sp;
            sp.sh = Sh::ReadsRange;
            sp.caller_reads = true;
            lend_prog(k, sp);
            lacks(k, "? (write / 2) : none");
            has(k, "amt_0");
        });

    // ---- a pointer local that copies a parameter (question 670), and the places that keep their text ----
    lcv("mc_lend_local_copy_owns_cell_lit",
        "question 670: `int *r = p; set(r);` beside a literal: the pointer local's one initializer is the parameter's own place and it is never assigned, so the lend takes the own amount on `r`",
        [=](Kit& k)
        {
            Spec sp;
            sp.rt = Rt::Copy;
            const Made m {lend_prog(k, sp)};
            has(k, "t__0 := perm(lvloc(block_of(" + m.r + ")).lv) - ((lvloc(block_of(" + m.r +
                       ")) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)");
        });
    lc("mc_lend_local_copy_owns_cell_lit_keep",
       "the twin: `int *r = p; keep(r);` (the callee keeps the cell): `permission` at the function's end",
       [=](Kit& k)
       {
           Spec sp;
           sp.rt = Rt::Copy;
           sp.keep = true;
           const Made m {lend_prog(k, sp)};
           k.fail_only("permission", m.f->end_loc, 6U, 1U, "returns without owning `*p`");
       });
    lcv("mc_lend_local_copy_owns_cell_ro",
        "question 670 beside a read-only global `K`: the amount stays inline in the call",
        [=](Kit& k)
        {
            Spec sp;
            sp.rt = Rt::Copy;
            sp.ro = true;
            const Made m {lend_prog(k, sp)};
            has(k, "(perm(lvloc(block_of(" + m.r + ")).lv) - ((lvloc(block_of(" + m.r +
                       ")) == lvloc(GB_K__0())) ? (write / 2) : none))");
        });
    lcv("mc_lend_local_copy_member_lit", "question 670: `int *r = &s->a; seta(r);` beside a literal",
        [=](Kit& k)
        {
            Spec sp;
            sp.sh = Sh::Member;
            sp.rt = Rt::Copy;
            const Made m {lend_prog(k, sp)};
            has(k, "t__0 := perm(lvloc(block_of(" + m.r + ")).lv) - ((lvloc(block_of(" + m.r +
                       ")) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)");
        });
    lcv("mc_lend_local_copy_range_offset_lit",
        "question 670: `int *r = p + 1; fill(r, n - 1);` beside a literal: the range's root is the local",
        [=](Kit& k)
        {
            Spec sp;
            sp.sh = Sh::OwnsRange;
            sp.rt = Rt::Copy;
            lend_prog(k, sp);
            has(k,
                "perm(lvloc(block_of(t__0)).lv) - ((lvloc(block_of(t__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)");
        });
    lcv("mc_lend_local_copy_reads_char_lit",
        "question 670: `char *r = p; get(r);` with `reads(*p)` beside a `char` literal: the cell terms are over `r`",
        [=](Kit& k)
        {
            Spec sp;
            sp.sh = Sh::ReadsChar;
            sp.rt = Rt::Copy;
            sp.caller_reads = true;
            const Made m {lend_prog(k, sp)};
            has(k, "(perm(" + m.r + ".v_schar) - ((((block_of(" + m.r +
                       ") == block_of(LIT_1())) && (offset_of(LIT_1()) <= offset_of(" + m.r + "))) && (offset_of(" +
                       m.r + ") < (offset_of(LIT_1()) + 2))) ? (write / 2) : none))");
        });
    // the forms that keep their text.  The first three are exit 3 today (Silicon's own check of the call's precondition: an internal check at the call): the program is the builder's, its verdict is the
    // lowering's
    lc("mc_lend_local_assigned_lit",
       "a pointer local that is assigned (`int *r = p; r = q; set(r);`) keeps its text and the call ends in the internal check (exit 3, fail closed; record 0075 item 9's listed limit; Silicon's reason is insufficient permission at the call, not a failed assertion: question 160's correction after the first run)",
       [=](Kit& k)
       {
           Spec sp;
           sp.rt = Rt::Assigned;
           const Made m {lend_prog(k, sp)};
           lacks(k, "? (write / 2) : none");
           has(k, "t__0 := perm(lvloc(block_of(" + m.r + ")).lv)\n");
           k.fail_reason("internal", m.call_loc, "insufficient.permission");
       });
    lc("mc_lend_local_two_level_lit",
       "a local copied from a local (`r = p; r2 = r; set(r2);`): one level only, the text is as it was and the call ends in the internal check (Silicon's reason is insufficient permission at the call: question 160's correction after the first run)",
       [=](Kit& k)
       {
           Spec sp;
           sp.rt = Rt::TwoLevel;
           const Made m {lend_prog(k, sp)};
           lacks(k, "? (write / 2) : none");
           k.fail_reason("internal", m.call_loc, "insufficient.permission");
       });
    lc("mc_lend_local_addr_taken_lit",
       "a pointer local whose address is taken (a cell) keeps its text; the call ends in the internal check (Silicon's reason is insufficient permission at the call: question 160's correction after the first run)",
       [=](Kit& k)
       {
           Spec sp;
           sp.rt = Rt::AddrTaken;
           const Made m {lend_prog(k, sp)};
           lacks(k, "? (write / 2) : none");
           k.fail_reason("internal", m.call_loc, "insufficient.permission");
       });
    lcv("mc_lend_local_tied_literal",
        "a pointer local tied to a literal (`const char *q = \"z\"; get(q);`, the callee reads `*q` beside it) keeps its text: its block IS the group's, the own amount would lend nothing",
        [=](Kit& k)
        {
            Spec sp;
            sp.sh = Sh::ReadsChar;
            sp.rt = Rt::Tied;
            sp.caller_reads = true;
            lend_prog(k, sp);
            lacks(k, "? (write / 2) : none");
            lacks(k, "? (write / 3) : none");
            has(k, "perm(lvloc(block_of(v_q__0)).lv)");
        });
    lcv("mc_lend_local_cell_lit",
        "a local cell (`int x = 7; set(&x);`) beside a literal keeps its text: its block is provably apart from the group's",
        [=](Kit& k)
        {
            Spec sp;
            sp.rt = Rt::LocalCell;
            lend_prog(k, sp);
            lacks(k, "? (write / 2) : none");
        });
    lcv("mc_lend_heap_lit", "a heap place (`*h` of a pointer from `malloc`) lent beside a literal keeps its text",
        [=](Kit& k)
        {
            Spec sp;
            sp.rt = Rt::Heap;
            lend_prog(k, sp);
            lacks(k, "? (write / 2) : none");
        });
}

} // namespace
