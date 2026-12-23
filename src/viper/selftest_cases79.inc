// (included by selftest.cpp) S16 (record 0075 item 9, "Amended in S16"; question 671): two lends of a `reads` cell of a held group's field that keep the text of before question 668.  C1: in a program that declares
// a predicate, where the caller holds the place by a `reads` cell atom and no `owns` atom.  C2: in the then-branch of an `if` that equates the lent parameter, or the pointer local that copies it, with a pointer
// rooted in a group.  Both only where the function's own `ensures` gives the place back, where nothing runs after the lending call but the return (T) and where the callee holds no group (H).  The cases are
// named `s16c_*`; each is text-checked for the lend: the own amount has one `? (write / (L + 1)) : none` term per held group (`L` the literals), the older text none.
namespace {

enum class S16cCond
{
    None,
    Alias, // `c == 1 && t == q`, `t = p`, `q = s`
    Or,    // `p == s || c == 1`
    Index, // `p + i == s` with `requires(i == 0)`
    Label  // `p == s`, the branch holds a label
};

// What stands after (or around) the lend, where `cond` is None
enum class S16cTail
{
    None,
    CallAfter,      // `get(p); other();`
    SameStatement,  // `(get(p), other());`
    BranchCall,     // `get(p); if (c == 1) other();`
    ReturnThenCall, // `if (c == 1) { get(p); return; } other();`
    LoopAfter,      // `get(p); while (false) { }`
    ReturnInLoop,   // `while (c == 1) { get(p); return; }`
    LoopContinues,  // `while (c == 1) { get(p); c = 0; }`
    DoOnce,         // `do { get(p); } while (0);`
    LabelAfter,     // `get(p); L: ;`
    SwitchAfter     // `get(p); switch (c) { default: break; }`
};

struct S16cSpec
{
    bool pred {false};        // the program declares a predicate, added after the function that holds the literal
    bool caller_owns {false}; // the caller holds `owns(*p)`, else `reads(*p)`
    bool promised {true};     // the caller's `ensures` gives the place back
    bool keep {false};        // the callee does not give `*p` back
    bool holder {false};      // the callee reads a literal of its own: it holds a group
    S16cCond cond {S16cCond::None};
    S16cTail tail {S16cTail::None};
};

void define_s16c_cases()
{
    auto CP = [](Kit& k)
    {
        return k.ptr(k.i8);
    };
    // `void get(const char *p)` reads `*p` (`keep`: without the `ensures`); `void f(const char *p, int c, int i)`: `char *s = "x"; [<cond>] get(p); check(s[0] == 'x');`
    const auto prog = [=](Kit& k, const S16cSpec& sp) -> Function*
    {
        auto fx = [&](Function* f, int i)
        {
            return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
        };
        auto atom = [&](Function* f, AtomKind kind)
        {
            return k.b.atom(kind, fx(f, 0), 0, k.at());
        };
        Function* get {k.fn("get", k.vd, {{"p", CP(k)}})};
        k.req(get, atom(get, AtomKind::Reads));
        if (!sp.keep)
        {
            k.ens(get, atom(get, AtomKind::Reads));
        }
        Var* v {k.local(get, "v", k.i8)};
        std::vector<const Stmt*> gb {k.decl(v, k.deref(k.pn(get->param_var(0))))};
        if (sp.holder)
        {
            const Expr* y {k.b.literal_addr(k.prog.add_literal({121}, k.i8, k.at()), k.at())};
            gb.push_back(k.asg(v, k.deref(k.b.elem_addr(y, k.num(k.i32, "0"), k.at()))));
        }
        get->body = k.blk(std::move(gb));
        k.done(get);
        Function* other {nullptr};
        if (sp.tail == S16cTail::CallAfter || sp.tail == S16cTail::SameStatement || sp.tail == S16cTail::BranchCall ||
            sp.tail == S16cTail::ReturnThenCall)
        {
            other = k.fn("other", k.i32, {});
            other->body = k.blk({k.ret(k.num(k.i32, "0"))});
            k.done(other);
        }

        Function* f {k.fn("f", k.vd, {{"p", CP(k)}, {"c", k.i32}, {"i", k.i32}})};
        const AtomKind held {sp.caller_owns ? AtomKind::Owns : AtomKind::Reads};
        k.req(f, atom(f, held));
        if (sp.promised)
        {
            k.ens(f, atom(f, held));
        }
        if (sp.cond == S16cCond::Index)
        {
            k.req(f, k.eq_c(fx(f, 2), k.i32, "0"));
        }
        Var* t {sp.cond == S16cCond::Alias ? k.local(f, "t", CP(k)) : nullptr};
        Var* q {sp.cond == S16cCond::Alias ? k.local(f, "q", CP(k)) : nullptr};
        Var* s {k.local(f, "s", CP(k))};
        const Expr* p {k.pn(f->param_var(0))};
        std::vector<const Stmt*> st;
        st.push_back(k.decl(s, k.b.literal_addr(k.prog.add_literal({120}, k.i8, k.at()), k.at())));
        auto lend = [&](const Expr* a)
        {
            return k.es(k.call(get, {a}));
        };
        auto c_is_1 = [&]()
        {
            return k.eq_c(k.pn(f->param_var(1)), k.i32, "1");
        };
        auto next = [&]()
        {
            return k.es(k.call(other, {}));
        };
        // a loop over `c == 1` or `false`, with `measure`
        auto loop = [&](const Expr* c, const Expr* measure, std::vector<const Stmt*> body)
        {
            return k.whl(c, {}, {k.cl(measure)}, k.blkc(std::move(body)));
        };
        auto tail = [&]()
        {
            switch (sp.tail)
            {
                case S16cTail::None:
                    st.push_back(lend(p));
                    break;
                case S16cTail::CallAfter:
                    st.push_back(lend(p));
                    st.push_back(next());
                    break;
                case S16cTail::SameStatement:
                    st.push_back(k.es(k.comma(k.call(get, {p}), k.call(other, {}))));
                    break;
                case S16cTail::BranchCall:
                    st.push_back(lend(p));
                    st.push_back(k.iff(c_is_1(), k.blkc({next()})));
                    break;
                case S16cTail::ReturnThenCall:
                    st.push_back(k.iff(c_is_1(), k.blkc({lend(p), k.ret(nullptr)})));
                    st.push_back(next());
                    break;
                case S16cTail::LoopAfter:
                    st.push_back(lend(p));
                    st.push_back(loop(k.no(), k.num(k.i32, "0"), {}));
                    break;
                case S16cTail::ReturnInLoop:
                    st.push_back(loop(c_is_1(), k.num(k.i32, "0"), {lend(p), k.ret(nullptr)}));
                    break;
                case S16cTail::LoopContinues:
                    st.push_back(
                        loop(c_is_1(), k.pn(f->param_var(1)), {lend(p), k.asg(f->param_var(1), k.num(k.i32, "0"))}));
                    break;
                case S16cTail::DoOnce:
                    st.push_back(k.loop(k.no(), {}, {}, k.blkc({lend(p)}), nullptr, LoopForm::DoOnce, k.jid()));
                    break;
                case S16cTail::LabelAfter:
                    st.push_back(lend(p));
                    st.push_back(k.lab(1));
                    break;
                case S16cTail::SwitchAfter:
                {
                    const int id {k.jid()};
                    st.push_back(lend(p));
                    st.push_back(k.sw(k.pn(f->param_var(1)), k.blkc({k.dflt(), k.brk(id)}), id));
                    break;
                }
            }
        };
        switch (sp.cond)
        {
            case S16cCond::None:
                tail();
                break;
            case S16cCond::Alias:
                st.push_back(k.decl(t, p));
                st.push_back(k.decl(q, k.pn(s)));
                st.push_back(k.iff(k.land(c_is_1(), k.eq(k.pn(t), k.pn(q))), k.blkc({lend(k.pn(t))})));
                break;
            case S16cCond::Or:
                st.push_back(k.iff(k.lor(k.eq(p, k.pn(s)), c_is_1()), k.blkc({lend(p)})));
                break;
            case S16cCond::Index:
                st.push_back(k.iff(k.eq(k.b.elem_addr(p, k.pn(f->param_var(2)), k.at(), ElemForm::Add), k.pn(s)),
                                   k.blkc({lend(p)})));
                break;
            case S16cCond::Label:
                st.push_back(k.iff(k.eq(p, k.pn(s)), k.blkc({k.lab(1), lend(p)})));
                break;
        }
        st.push_back(k.chk(k.eq_c(k.deref(k.b.elem_addr(k.pn(s), k.num(k.i32, "0"), k.at())), k.i8, "120")));
        if (k.vac_tail)
        {
            const Stmt* vac {k.chk(k.no())};
            st.push_back(vac);
            k.vac_loc = vac->loc;
        }
        f->body = k.blkc(std::move(st));
        k.done(f);
        if (sp.pred)
        {
            // an unnamed predicate is no part of a program (record 0069 item 1): a function holds an instance in its contract
            Function* cell {pred_make(k, "cell", k.ptr(k.i32))};
            Function* h {k.fn("h", k.vd, {{"c", k.ptr(k.i32)}})};
            k.req(h, pred_inst(k, cell, k.b.text(k.F(h, 0), "c")));
            k.ens(h, pred_inst(k, cell, k.b.text(k.F(h, 0), "c")));
            h->body = k.blk({});
            k.done(h);
        }
        return f;
    };
    // the lend of `get`, read from the lines that bind its amount (`t__N := ...`; a loop's snapshots have the same group terms): the older text (no group term) or the own amount
    auto text = [](Kit& k, bool older, const std::string& share = "2")
    {
        k.text_checks.push_back(
            [older, share](const std::string& vpr)
            {
                const std::string term_text {"? (write / " + share + ") : none"};
                bool bound {false};
                bool term {false};
                std::istringstream in {vpr};
                for (std::string line; std::getline(in, line);)
                {
                    if (line.find("t__") != std::string::npos && line.find(" := ") != std::string::npos)
                    {
                        bound = true;
                        term = term || line.find(term_text) != std::string::npos;
                    }
                }
                if (bound && term != older)
                {
                    return std::string();
                }
                return std::string(!bound  ? "no line binds the amount of a lend"
                                   : older ? "the lend has a group term and must keep the text of before question 668"
                                           : "the lend lacks the group terms of the own amount");
            });
    };
    const auto lc_text = [=](const char* name, const char* doc, S16cSpec sp, bool older, const std::string& share = "2")
    {
        lc(name, doc,
           [=](Kit& k)
           {
               Function* f {prog(k, sp)};
               if (sp.keep && sp.promised)
               {
                   // the give-back rows of the group: the value, the flag, the liveness; the first fails and ends the path
                   k.fail_only("permission", f->end_loc, 3U, 0U, "does not give back the share of the string literal");
               }
               text(k, older, share);
           });
    };

    // ---- C1 ----
    S16cSpec pred;
    pred.pred = true;
    lc_text("s16c_pred_after_holder",
            "C1: a predicate declared after the function that holds the literal: the lend keeps the older text", pred,
            true);
    lc_text("s16c_nopred_own", "the same program without the predicate: the lend takes the own amount", S16cSpec {},
            false);
    S16cSpec pred_owns {pred};
    pred_owns.caller_owns = true;
    lc_text(
        "s16c_pred_owns_held",
        "C1 is for a place the caller holds by `reads`: held by `owns`, the lend takes the own amount beside a predicate",
        pred_owns, false);
    S16cSpec pred_keep {pred};
    pred_keep.keep = true;
    lc_text("s16c_pred_after_holder_keep",
            "the twin of s16c_pred_after_holder: the callee keeps the cell: `permission` alone, the give-back row's",
            pred_keep, true);
    S16cSpec pred_kept {pred_keep};
    pred_kept.promised = false;
    lc_text(
        "s16c_pred_not_promised",
        "C1 needs the `ensures` to give `*p` back: without it a callee that keeps the cell is right and the lend takes the own amount",
        pred_kept, false);

    // ---- (T) and (H), over C1's program ----
    const auto tail_case = [=](const char* name, const char* doc, S16cTail t, bool older)
    {
        S16cSpec sp {pred};
        sp.tail = t;
        lc_text(name, doc, sp, older);
    };
    tail_case("s16c_t_call_after", "(T): a call after the lend: the own amount", S16cTail::CallAfter, false);
    tail_case("s16c_t_same_statement", "(T): a second call in the lending statement: the own amount",
              S16cTail::SameStatement, false);
    tail_case("s16c_t_branch_call", "(T): a call on one path after the lend: the own amount", S16cTail::BranchCall,
              false);
    tail_case("s16c_t_return_then_call", "(T): a `return` ends the path: a later call does not count",
              S16cTail::ReturnThenCall, true);
    tail_case("s16c_t_loop_after", "(T): a loop after the lend: the own amount", S16cTail::LoopAfter, false);
    tail_case("s16c_t_return_in_loop", "(T): a lend followed by `return` inside a loop keeps the older text",
              S16cTail::ReturnInLoop, true);
    tail_case("s16c_t_loop_continues", "(T): the end of a loop body runs into the back edge: the own amount",
              S16cTail::LoopContinues, false);
    tail_case("s16c_t_do_once", "(T): `do { } while (0)` is no loop: the older text", S16cTail::DoOnce, true);
    tail_case("s16c_t_label_after", "(T): a function with a label qualifies nowhere: the own amount",
              S16cTail::LabelAfter, false);
    tail_case("s16c_t_switch_after", "(T): a function with a `switch` qualifies nowhere: the own amount",
              S16cTail::SwitchAfter, false);
    S16cSpec holder {pred};
    holder.holder = true;
    lc_text("s16c_h_callee_holds", "(H): a callee that holds a group: the own amount", holder, false, "3");

    // ---- C2 ----
    S16cSpec alias;
    alias.cond = S16cCond::Alias;
    lc_text("s16c_alias_if",
            "C2: `if (c == 1 && t == q) get(t);`, `t` a copy of `p`, `q` of a literal's pointer: the older text", alias,
            true);
    lc("s16c_alias_if_vacuity", "the same with check(false) after everything: it fails",
       [=](Kit& k)
       {
           k.vac_tail = true;
           prog(k, alias);
           k.fail("check", k.vac_loc);
       });
    S16cSpec alias_keep {alias};
    alias_keep.keep = true;
    lc_text("s16c_alias_if_keep", "the twin of s16c_alias_if: the callee keeps the cell: `permission` alone",
            alias_keep, true);
    S16cSpec alias_kept {alias_keep};
    alias_kept.promised = false;
    lc_text(
        "s16c_alias_not_promised",
        "C2 needs the `ensures` to give `*p` back: without it a callee that keeps the cell is right and the lend takes the own amount",
        alias_kept, false);
    S16cSpec orr;
    orr.cond = S16cCond::Or;
    lc_text("s16c_alias_or", "`p == s || c == 1` does not equate: the own amount", orr, false);
    S16cSpec index;
    index.cond = S16cCond::Index;
    lc_text("s16c_alias_index", "`p + i == s` has an element step: nothing is equated, the own amount", index, false);
    S16cSpec label;
    label.cond = S16cCond::Label;
    lc_text("s16c_alias_label", "a branch that holds a label equates nothing: the own amount", label, false);
}

} // namespace
