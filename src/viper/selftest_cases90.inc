// (included by selftest.cpp) S12 (record 0038, "Amended by S12" item 7a): a `return` inside a loop lands outside it. The cases `s12_*` pin where each row of such a `return` stands in the emitted
// text (`s12_shape`): the value in place, `goto l_ret__<k>` inside the `while`, no `goto l_end` there, and after one `goto l_end` the landings in order, each ending in `goto l_end`, then `label
// l_end`.  A vacuity twin (`*_vacuity`) adds `ensures(false)` last: every `return` reports it, those in a loop from their landing, so no landing is unreachable and no joined state is
// inconsistent.
namespace {

struct S12Landing
{
    int depth;                     // the `while`s around its `goto`
    size_t lines;                  // its lines between the label and the closing `goto l_end`, exactly
    std::vector<std::string> rows; // substrings of its lines, in this order
    std::vector<std::string> absent;
};

std::string s12_shape(const std::string& vpr, const std::vector<S12Landing>& want,
                      const std::vector<std::string>& in_loop)
{
    std::vector<std::vector<std::string>> methods {{}};
    std::istringstream in {vpr};
    for (std::string line; std::getline(in, line);)
    {
        if (line.rfind("method ", 0U) == 0U)
        {
            methods.emplace_back();
        }
        const size_t b {line.find_first_not_of(' ')};
        methods.back().push_back(b == std::string::npos ? std::string() : line.substr(b));
    }
    // the methods that name a landing's label: the function under test, or none
    std::vector<const std::vector<std::string>*> landed;
    for (const auto& m : methods)
    {
        if (std::any_of(m.begin(), m.end(),
                        [](const std::string& l)
                        {
                            return l.find("l_ret__") != std::string::npos;
                        }))
        {
            landed.push_back(&m);
        }
    }
    if (want.empty())
    {
        if (!landed.empty())
        {
            return "a landing, and this program has no `return` in a `while`";
        }
        if (vpr.find("goto l_end") == std::string::npos)
        {
            return "the `return` does not jump to `l_end`";
        }
        return {};
    }
    if (landed.size() != 1U)
    {
        return "not exactly one method has a landing";
    }
    const std::vector<std::string>& m {*landed.front()};
    std::vector<bool> braces;
    bool pending_while {false};
    size_t next_goto {1U};
    size_t next_label {1U};
    std::vector<size_t> labels;
    size_t end_label {0U};
    std::vector<std::string> looped;
    for (size_t i {0U}; i < m.size(); ++i)
    {
        const std::string& t {m[i]};
        const auto depth {static_cast<int>(std::count(braces.begin(), braces.end(), true))};
        if (depth > 0)
        {
            looped.push_back(t);
        }
        if (t.rfind("while (", 0U) == 0U)
        {
            pending_while = true;
        }
        if (!t.empty() && t.front() == '}' && !braces.empty())
        {
            braces.pop_back();
        }
        if (!t.empty() && t.back() == '{')
        {
            const bool loop {pending_while && t == "{"};
            braces.push_back(loop);
            pending_while = pending_while && !loop;
        }
        if (t == "goto l_end" && depth > 0)
        {
            return "`goto l_end` inside a `while`";
        }
        if (t.rfind("goto l_ret__", 0U) == 0U)
        {
            if (next_goto > want.size() || t != "goto l_ret__" + std::to_string(next_goto))
            {
                return "unexpected `" + t + "`";
            }
            if (depth != want[next_goto - 1U].depth)
            {
                return "`" + t + "` stands inside " + std::to_string(depth) + " `while`s";
            }
            ++next_goto;
        }
        if (t.rfind("label l_ret__", 0U) == 0U)
        {
            if (depth != 0 || t != "label l_ret__" + std::to_string(next_label))
            {
                return "unexpected `" + t + "`";
            }
            ++next_label;
            labels.push_back(i);
        }
        if (t == "label l_end")
        {
            end_label = i;
        }
    }
    if (next_goto != want.size() + 1U || labels.size() != want.size())
    {
        return "expected " + std::to_string(want.size()) + " `goto l_ret__<k>` and as many landings";
    }
    if (labels.front() == 0U || m[labels.front() - 1U] != "goto l_end" || end_label < labels.back())
    {
        return "the landings do not stand between one `goto l_end` and `label l_end`";
    }
    for (const std::string& s : in_loop)
    {
        if (std::none_of(looped.begin(), looped.end(),
                         [&](const std::string& l)
                         {
                             return l.find(s) != std::string::npos;
                         }))
        {
            return "no line in a `while` holds `" + s + "`";
        }
    }
    for (size_t k {0U}; k < want.size(); ++k)
    {
        const size_t first {labels[k] + 1U};
        const size_t last {(k + 1U < labels.size() ? labels[k + 1U] : end_label)}; // one past the closing `goto l_end`
        const std::string name {"landing " + std::to_string(k + 1U)};
        if (last <= first || m[last - 1U] != "goto l_end")
        {
            return name + " does not end in `goto l_end`";
        }
        if (last - first - 1U != want[k].lines)
        {
            return name + " has " + std::to_string(last - first - 1U) + " lines, not " + std::to_string(want[k].lines);
        }
        size_t next_row {0U};
        for (size_t i {first}; i + 1U < last; ++i)
        {
            const std::string& t {m[i]};
            if (t.rfind("goto ", 0U) == 0U || t.rfind("while (", 0U) == 0U || t.rfind("label ", 0U) == 0U)
            {
                return name + " holds `" + t + "`";
            }
            // the result is assigned in place, and a landing only checks
            if ((t.rfind("res", 0U) == 0U && t.find(" := ") != std::string::npos) || t.rfind("inhale", 0U) == 0U ||
                t.rfind("assume", 0U) == 0U)
            {
                return name + " holds `" + t + "`";
            }
            for (const std::string& a : want[k].absent)
            {
                if (t.find(a) != std::string::npos)
                {
                    return name + " holds `" + a + "`";
                }
            }
            if (next_row < want[k].rows.size() && t.find(want[k].rows[next_row]) != std::string::npos)
            {
                ++next_row;
            }
        }
        if (next_row != want[k].rows.size())
        {
            return name + " lacks, in order, `" + want[k].rows[next_row] + "`";
        }
    }
    return {};
}

void s12_text(Kit& k, std::vector<S12Landing> want, std::vector<std::string> in_loop = {})
{
    k.text_checks.push_back(
        [want = std::move(want), in_loop = std::move(in_loop)](const std::string& vpr)
        {
            return s12_shape(vpr, want, in_loop);
        });
}

void define_s12_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto PT = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    // the vacuity twin's clause, and its error at every `return` in `at` (the note is the clause)
    auto vacuity = [](Kit& k, Function* f, const std::vector<SrcLoc>& at)
    {
        const SrcLoc clause {k.at()};
        f->ensures_.push_back(Clause {k.no(), clause});
        for (const SrcLoc& l : at)
        {
            k.fail_with_note("postcondition", l, clause.line);
        }
    };
    // `owns_block(q)` over the parameter `i` of `f`, in the `requires` and the `ensures`: a block the loops below never name, so only the frame holds it
    auto block_contract = [](Kit& k, Function* f, int i)
    {
        auto atom = [&]()
        {
            return k.b.atom(AtomKind::OwnsBlock, k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name), -1,
                            k.at());
        };
        k.req(f, atom());
        k.ens(f, atom());
    };
    const std::vector<std::string> block_rows {"(-1)).tok", "lvloc(", ".v_int", "assert (res"};
    // `while (i < limit) inv 0 <= i && i <= limit decreases limit - i { <body>; i = i + 1; }`, `limit` made by each use
    auto counting = [=](Kit& k, Var* i, const std::function<const Expr*()>& limit, std::vector<const Stmt*> body,
                        const std::vector<const Expr*>& more = {}) -> const Stmt*
    {
        std::vector<Clause> inv;
        for (const Expr* e : more)
        {
            inv.push_back(k.cl(e));
        }
        inv.push_back(k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), limit()))));
        body.push_back(k.asg(i, k.add(k.v(i), N(k, "1"))));
        return k.whl(k.lt(k.v(i), limit()), std::move(inv), {k.cl(k.sub(limit(), k.v(i)))}, k.blkc(std::move(body)));
    };
    auto three = [=](Kit& k)
    {
        return std::function<const Expr*()>(
            [&k, N]()
            {
                return N(k, "3");
            });
    };
    // `if (i == v) <then>`
    auto at_i = [=](Kit& k, const Var* i, const char* v, const Stmt* then)
    {
        return k.iff(k.eq_c(k.v(i), k.i32, v), k.blkc({then}));
    };
    auto bounded = [](Kit& k, const Expr* e, const char* lo, const char* hi)
    {
        return k.range(e, k.i32, lo, hi);
    };
    // each program with its vacuity twin: `build(k, vac)`
    auto pair = [](const std::string& name, const std::string& doc, const std::function<void(Kit&, bool)>& build)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               build(k, false);
           });
        lc(name + "_vacuity", "the same with `ensures(false)` last: every `return` reports it, those in a loop too",
           [=](Kit& k)
           {
               build(k, true);
           });
    };

    // int f(int *q, int n) requires(owns_block(q) && 0 <= n && n <= 3) ensures(owns_block(q) && 0 <= result && result <= 3) { int i = 0; while (i < n) .. { if (i == 1) return i; i = i + 1; } return 0; }
    pair("s12_block_in_frame",
         "the defect S12 mends: a block the loop does not name is given back by the `return`'s rows, in the landing",
         [=](Kit& k, bool vac)
         {
             Function* f {k.fn("f", k.i32, {{"q", PT(k)}, {"n", k.i32}})};
             block_contract(k, f, 0);
             k.req(f, bounded(k, k.F(f, 1), "0", "3"));
             k.ens(f, bounded(k, k.R(f), "0", "3"));
             Var* i {k.local(f, "i", k.i32)};
             const std::function<const Expr*()> n {[&k, f]()
                                                   {
                                                       return k.pv(f, 1);
                                                   }};
             const Stmt* in {k.ret(k.v(i))};
             const Stmt* out {k.ret(N(k, "0"))};
             f->body = k.blkc({k.decl(i, N(k, "0")), counting(k, i, n, {at_i(k, i, "1", in)}), out});
             k.done(f);
             s12_text(k, {{1, 11U + vac, block_rows, {}}}, {"res := v_i__"});
             if (vac)
             {
                 vacuity(k, f, {in->loc, out->loc});
             }
         });

    // the same block, the `return` in the inner of two loops
    pair("s12_depth_two", "a `return` at loop depth 2: the edge leaves two loops, the landing stands after both",
         [=](Kit& k, bool vac)
         {
             Function* f {k.fn("f", k.i32, {{"q", PT(k)}})};
             block_contract(k, f, 0);
             k.ens(f, bounded(k, k.R(f), "0", "3"));
             Var* i {k.local(f, "i", k.i32)};
             Var* j {k.local(f, "j", k.i32)};
             const Stmt* in {k.ret(k.v(j))};
             const Stmt* inner {counting(k, j, three(k), {at_i(k, j, "1", in)})};
             const Stmt* outer {counting(k, i, three(k), {k.asg(j, N(k, "0")), inner})};
             const Stmt* out {k.ret(N(k, "0"))};
             f->body = k.blkc({k.decl(i, N(k, "0")), k.decl(j, N(k, "0")), outer, out});
             k.done(f);
             s12_text(k, {{2, 11U + vac, block_rows, {}}}, {"res := v_j__"});
             if (vac)
             {
                 vacuity(k, f, {in->loc, out->loc});
             }
         });

    // int f(struct stack *s) requires(owns_block(s) && list(s->head)) ensures(owns_block(s) && list(s->head) && ..)
    // { struct node *d = s->head; int i = 0; while (i < 3) inv list(d) && .. { if (i == 1) return i; .. } return 0; }
    pair(
        "s12_predicate_loop",
        "a predicate loop carries its instances and nothing else: the block the loop does not name is given back in the landing",
        [=](Kit& k, bool vac)
        {
            const LPbKit lk {lpb_kit(k)};
            Function* f {list_fn(k, lk.l, "f")};
            f->ret = k.i32;
            k.ens(f, bounded(k, k.R(f), "0", "3"));
            Var* i {k.local(f, "i", k.i32)};
            Var* d {k.local(f, "d", lk.l.SP)};
            const Stmt* in {k.ret(k.v(i))};
            const std::vector<const Expr*> held {pred_inst(k, lk.l.P, k.pn(d))};
            const Stmt* loop {counting(k, i, three(k), {at_i(k, i, "1", in)}, held)};
            const Stmt* out {k.ret(N(k, "0"))};
            f->body = k.blkc({k.decl(i, N(k, "0")), k.decl(d, k.leaf(k.pn(f->param_var(0)), 0)), loop, out});
            k.done(f);
            // the block's rows, then the fold on demand of the list over `s->head`, then the result's clause
            s12_text(k, {{1, 34U + vac, {"(-1)).tok", "lvloc(", "fold acc(PL_node__0(", "assert (res"}, {}}},
                     {"res := v_i__"});
            if (vac)
            {
                vacuity(k, f, {in->loc, out->loc});
            }
        });

    // void f(int *q) requires(owns_block(q)) ensures(owns_block(q)) { while (i < 3) .. { if (i == 1) return; .. } }
    pair("s12_void_fallthrough_rows",
         "a `void` function: its own end rows, then the one `goto l_end`, then the landing",
         [=](Kit& k, bool vac)
         {
             Function* f {k.fn("f", k.vd, {{"q", PT(k)}})};
             block_contract(k, f, 0);
             Var* i {k.local(f, "i", k.i32)};
             const Stmt* in {k.ret(nullptr)};
             f->body = k.blkc({k.decl(i, N(k, "0")), counting(k, i, three(k), {at_i(k, i, "1", in)})});
             k.done(f);
             s12_text(k, {{1, 10U + vac, {"(-1)).tok", "lvloc(", ".v_int"}, {}}});
             if (vac)
             {
                 vacuity(k, f, {in->loc, f->end_loc});
             }
         });

    // two `return`s in one loop and a third in a second loop, all in one method
    pair("s12_three_returns",
         "three `return`s in two loops: three labels in lowering order, each reported at its own `return`",
         [=](Kit& k, bool vac)
         {
             Function* f {k.fn("f", k.i32, {{"q", PT(k)}})};
             block_contract(k, f, 0);
             k.ens(f, bounded(k, k.R(f), "0", "9"));
             Var* i {k.local(f, "i", k.i32)};
             Var* j {k.local(f, "j", k.i32)};
             const Stmt* r1 {k.ret(N(k, "1"))};
             const Stmt* r2 {k.ret(N(k, "2"))};
             const Stmt* r3 {k.ret(N(k, "3"))};
             const Stmt* first {counting(k, i, three(k), {at_i(k, i, "1", r1), at_i(k, i, "2", r2)})};
             const Stmt* second {counting(k, j, three(k), {at_i(k, j, "1", r3)})};
             const Stmt* out {k.ret(N(k, "0"))};
             f->body = k.blkc({k.decl(i, N(k, "0")), first, k.decl(j, N(k, "0")), second, out});
             k.done(f);
             s12_text(k,
                      {{1, 11U + vac, block_rows, {}}, {1, 11U + vac, block_rows, {}}, {1, 11U + vac, block_rows, {}}},
                      {"res := 1", "res := 2", "res := 3"});
             if (vac)
             {
                 vacuity(k, f, {r1->loc, r2->loc, r3->loc, out->loc});
             }
         });

    // int f(int *q) .. { int i = 0; do { if (i == 1) return i; i = i + 1; } while (i < 3); return 0; }
    pair("s12_do_while", "a `return` in a `do ... while`: a `while (true)` with its exit test at the end of the body",
         [=](Kit& k, bool vac)
         {
             Function* f {k.fn("f", k.i32, {{"q", PT(k)}})};
             block_contract(k, f, 0);
             k.ens(f, bounded(k, k.R(f), "0", "3"));
             Var* i {k.local(f, "i", k.i32)};
             const Stmt* in {k.ret(k.v(i))};
             const Stmt* step {k.asg(i, k.add(k.v(i), N(k, "1")))};
             const Stmt* loop {k.loop(k.lt(k.v(i), N(k, "3")),
                                      {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "3")))},
                                      {k.cl(k.sub(N(k, "3"), k.v(i)))}, k.blkc({at_i(k, i, "1", in), step}), nullptr,
                                      LoopForm::DoWhile, k.jid())};
             const Stmt* out {k.ret(N(k, "0"))};
             f->body = k.blkc({k.decl(i, N(k, "0")), loop, out});
             k.done(f);
             s12_text(k, {{1, 11U + vac, block_rows, {}}}, {"res := v_i__"});
             if (vac)
             {
                 vacuity(k, f, {in->loc, out->loc});
             }
         });

    // int f(int *q) .. { int i; for (i = 0; i < 3; i = i + 1) { switch (i) { case 1: return 1; case 2: return 2; default: break; } } return 0; }
    pair("s12_for_switch",
         "`return`s in the cases of a `switch` in a `for`: the switch's jumps are no `return`s, two landings",
         [=](Kit& k, bool vac)
         {
             Function* f {k.fn("f", k.i32, {{"q", PT(k)}})};
             block_contract(k, f, 0);
             k.ens(f, bounded(k, k.R(f), "0", "2"));
             Var* i {k.local(f, "i", k.i32)};
             const int lid {k.jid()};
             const int sid {k.jid()};
             const Stmt* r1 {k.ret(N(k, "1"))};
             const Stmt* r2 {k.ret(N(k, "2"))};
             const Stmt* body {
                 k.blkc({k.sw(k.v(i), k.blkc({k.cs(N(k, "1")), r1, k.cs(N(k, "2")), r2, k.dflt(), k.brk(sid)}), sid)})};
             const Stmt* step {k.asg(i, k.add(k.v(i), N(k, "1")))};
             const Stmt* loop {k.loop(k.lt(k.v(i), N(k, "3")),
                                      {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "3")))},
                                      {k.cl(k.sub(N(k, "3"), k.v(i)))}, body, step, LoopForm::While, lid)};
             const Stmt* out {k.ret(N(k, "0"))};
             f->body = k.blkc({k.decl(i, N(k, "0")), loop, out});
             k.done(f);
             s12_text(k, {{1, 11U + vac, block_rows, {}}, {1, 11U + vac, block_rows, {}}}, {"res := 1", "res := 2"});
             if (vac)
             {
                 vacuity(k, f, {r1->loc, r2->loc, out->loc});
             }
         });

    // `do { if (i == 1) return i; } while (0);` inside a loop: the `return` is inside a `while` and lands
    const auto do_once = [=](Kit& k, bool vac, bool in_a_loop)
    {
        Function* f {k.fn("f", k.i32, {{"q", PT(k)}, {"c", k.i32}})};
        block_contract(k, f, 0);
        k.req(f, bounded(k, k.F(f, 1), "0", "3"));
        k.ens(f, bounded(k, k.R(f), "0", "3"));
        Var* i {k.local(f, "i", k.i32)};
        const Stmt* in {k.ret(k.pv(f, 1))};
        const Stmt* once {k.loop(k.no(), {}, {}, k.blkc({k.iff(k.eq_c(k.pv(f, 1), k.i32, "1"), k.blkc({in}))}), nullptr,
                                 LoopForm::DoOnce, k.jid())};
        const Stmt* out {k.ret(N(k, "0"))};
        if (in_a_loop)
        {
            f->body = k.blkc({k.decl(i, N(k, "0")), counting(k, i, three(k), {once}), out});
        }
        else
        {
            f->body = k.blkc({once, out});
        }
        k.done(f);
        if (in_a_loop)
        {
            s12_text(k, {{1, 11U + vac, block_rows, {}}}, {"res := v_c__"});
        }
        else
        {
            s12_text(k, {});
        }
        if (vac)
        {
            vacuity(k, f, {in->loc, out->loc});
        }
    };
    pair("s12_do_once_in_loop", "a `return` in `do { } while (0)` inside a loop: it is inside a `while`, it lands",
         [=](Kit& k, bool vac)
         {
             do_once(k, vac, true);
         });
    pair("s12_do_once_outside",
         "a `return` in `do { } while (0)` outside every loop: no `while`, the text of before S12",
         [=](Kit& k, bool vac)
         {
             do_once(k, vac, false);
         });

    // a holder of a string literal (the model: `lit_loop_return`): the group's give-back rows stand in the landing
    pair("s12_literal_holder", "a literal holder: the groups' rows of a `return` in a loop stand in its landing",
         [=](Kit& k, bool vac)
         {
             Function* f {k.fn("h", k.i32)};
             k.ens(f, bounded(k, k.R(f), "0", "9"));
             Var* p {k.local(f, "p", k.ptr(k.i8))};
             const Expr* text {k.b.literal_addr(k.prog.add_literal({97, 98, 99}, k.i8, k.at()), k.at())};
             Var* j {k.local(f, "j", k.i32)};
             const Stmt* in {k.ret(N(k, "7"))};
             const Stmt* out {k.ret(N(k, "7"))};
             f->body =
                 k.blkc({k.decl(p, text), k.decl(j, N(k, "0")), counting(k, j, three(k), {at_i(k, j, "2", in)}), out});
             k.done(f);
             s12_text(k, {{1, 4U + vac, {"LIT_1", "lvloc(", "assert (res"}, {}}}, {"res := 7"});
             if (vac)
             {
                 vacuity(k, f, {in->loc, out->loc});
             }
         });

    // `const int K[2] = {7, 9};  int f() ensures(..) { while (..) { if (j == 1) return K[0]; .. } return K[1]; }`
    pair("s12_ro_global_holder",
         "a holder of a read-only global: the group's rows of a `return` in a loop stand in its landing",
         [=](Kit& k, bool vac)
         {
             Global* g {k.prog.add_global("K", k.prog.array_of(k.i32, 2U), k.at(), nullptr)};
             for (const char* v : {"7", "9"})
             {
                 GlobalLeaf l;
                 l.kind = GlobalInit::Value;
                 l.value = v;
                 l.init = N(k, v);
                 g->elems.push_back(l);
             }
             g->rest = ArrayRest::Zero;
             g->read_only = true;
             auto elem = [&](const char* at)
             {
                 return k.deref(k.b.elem_addr(k.b.global_addr(g, k.at()), N(k, at), k.at()));
             };
             Function* f {k.fn("f", k.i32)};
             k.ens(f, bounded(k, k.R(f), "7", "9"));
             Var* j {k.local(f, "j", k.i32)};
             const Stmt* in {k.ret(elem("0"))};
             const Stmt* out {k.ret(elem("1"))};
             f->body = k.blkc({k.decl(j, N(k, "0")), counting(k, j, three(k), {at_i(k, j, "1", in)}), out});
             k.done(f);
             s12_text(k, {{1, 4U + vac, {"GB_K", "lvloc(", "assert (res"}, {}}}, {"res := loc(block_of(ga_K__"});
             if (vac)
             {
                 vacuity(k, f, {in->loc, out->loc});
             }
         });

    // struct P { int x; int y; };  int f() { while (..) { { struct P v[2]; v[..] = ..; if (j == 1) return 1; } if (j == 2) return 2; .. } return 0; }
    pair(
        "s12_array_of_structs_scope",
        "an array of structures is in scope at one `return` (its scope exit is in that landing) and out of scope at another",
        [=](Kit& k, bool vac)
        {
            StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
            Function* f {k.fn("f", k.i32)};
            k.ens(f, bounded(k, k.R(f), "0", "2"));
            Var* j {k.local(f, "j", k.i32)};
            Var* v {f->new_local("v", k.prog.array_of(k.st(P), 2U), k.at())};
            f->mark_address_taken(v);
            const Stmt* r1 {k.ret(N(k, "1"))};
            const Stmt* r2 {k.ret(N(k, "2"))};
            const Stmt* block {k.blkc({k.decl(v, nullptr), at_i(k, j, "1", r1)})};
            const Stmt* loop {counting(k, j, three(k), {block, at_i(k, j, "2", r2)})};
            const Stmt* out {k.ret(N(k, "0"))};
            f->body = k.blkc({k.decl(j, N(k, "0")), loop, out});
            k.done(f);
            s12_text(k, {{1, 11U + vac, {"exhale", "assert (res"}, {}}, {1, 1U + vac, {"assert (res"}, {"exhale"}}},
                     {"res := 1", "res := 2"});
            if (vac)
            {
                vacuity(k, f, {r1->loc, r2->loc, out->loc});
            }
        });

    // struct P make(int *q) requires(owns_block(q)) ensures(owns_block(q) && result.x == 1) { while (..) { if (j == 1) return (struct P){1, j}; .. } return (struct P){1, 0}; }
    pair("s12_struct_result", "a structure result: its leaves are assigned in place, the rows over them land",
         [=](Kit& k, bool vac)
         {
             StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
             Function* f {k.fn("make", k.st(P), {{"q", PT(k)}})};
             block_contract(k, f, 0);
             k.ens(f, k.eq_c(k.b.field(k.R(f), 0, k.at()), k.i32, "1"));
             Var* j {k.local(f, "j", k.i32)};
             auto value = [&](const Expr* y)
             {
                 return k.b.aggregate(k.st(P), {N(k, "1"), y}, k.at());
             };
             const Stmt* in {k.ret(value(k.v(j)))};
             const Stmt* out {k.ret(value(N(k, "0")))};
             f->body = k.blkc({k.decl(j, N(k, "0")), counting(k, j, three(k), {at_i(k, j, "1", in)}), out});
             k.done(f);
             s12_text(k, {{1, 11U + vac, {"(-1)).tok", "lvloc(", ".v_int", "assert res_m0 == 1"}, {}}},
                      {"res_m0 := ", "res_m1 := "});
             if (vac)
             {
                 vacuity(k, f, {in->loc, out->loc});
             }
         });

    // noreturn void die(int c) { while (..) { if (i == c) return; .. } abort(); }   the `return` is reachable: the error is its row, in the landing
    lc("s12_noreturn",
       "a function that does not return: the `assert false` of a `return` in a loop is its landing's row, reported at the `return`",
       [=](Kit& k)
       {
           Function* a {k.abort_fn()};
           Function* f {k.fn("die", k.vd, {{"c", k.i32}})};
           f->noreturn = true;
           Var* i {k.local(f, "i", k.i32)};
           const Stmt* in {k.ret(nullptr)};
           const Stmt* loop {counting(k, i, three(k), {k.iff(k.eq(k.v(i), k.pv(f, 0)), k.blkc({in}))})};
           f->body = k.blkc({k.decl(i, N(k, "0")), loop, k.es(k.call(a, {}))});
           k.done(f);
           k.fail("noreturn", in->loc);
           s12_text(k, {{1, 1U, {"assert false"}, {}}});
       });

    // int f(int *q) .. { while (..) { if (i == 1) return g(i); .. } return 0; }
    pair("s12_return_a_call",
         "a `return` whose value is a call: the call and the assignment of the result stay in the loop, the rows land",
         [=](Kit& k, bool vac)
         {
             Function* g {k.fn("g", k.i32, {{"x", k.i32}})};
             k.req(g, bounded(k, k.F(g, 0), "0", "3"));
             k.ens(g, k.eq(k.R(g), k.F(g, 0)));
             k.trusted(g);
             Function* f {k.fn("f", k.i32, {{"q", PT(k)}})};
             block_contract(k, f, 0);
             k.ens(f, bounded(k, k.R(f), "0", "3"));
             Var* i {k.local(f, "i", k.i32)};
             const Stmt* in {k.ret(k.call(g, {k.v(i)}))};
             const Stmt* out {k.ret(N(k, "0"))};
             f->body = k.blkc({k.decl(i, N(k, "0")), counting(k, i, three(k), {at_i(k, i, "1", in)}), out});
             k.done(f);
             s12_text(k, {{1, 11U + vac, block_rows, {"f_g__"}}}, {"f_g__", "res := t__"});
             if (vac)
             {
                 vacuity(k, f, {in->loc, out->loc});
             }
         });

    // ---- the three rows that assign a local in the landing (T-A): no program of the corpus had one ----
    // struct S { int a[2]; };  void keep(int *x) requires(owns(x)) [trusted]
    // int f() { struct S s; s.a[0] = 1; s.a[1] = 2; while (..) { if (i == 1) { [keep(&s.a[1]);] return i; } .. } return 0; }
    // `mode` 0: verifies; 1: `keep` has taken an element before the `return`, so the scope exit's row over `t__<n>` fails there
    const auto struct_array = [=](Kit& k, int mode, bool vac)
    {
        StructType* S {k.strukt("S", {{"a", k.prog.array_of(k.i32, 2U)}})};
        Function* keep {k.fn("keep", k.vd, {{"x", PT(k)}})};
        k.req(keep, k.b.atom(AtomKind::Owns, k.b.text(k.F(keep, 0), "x"), 0, k.at()));
        k.trusted(keep);
        Function* f {k.fn("f", k.i32)};
        k.ens(f, bounded(k, k.R(f), "0", "3"));
        Var* s {k.scell(f, "s", S)};
        Var* i {k.local(f, "i", k.i32)};
        auto elem = [&](const char* at)
        {
            return k.b.elem_addr(k.mem(k.addr(s), 0), N(k, at), k.at());
        };
        const Stmt* in {k.ret(k.v(i))};
        std::vector<const Stmt*> then;
        if (mode == 1)
        {
            then.push_back(k.es(k.call(keep, {elem("1")})));
        }
        then.push_back(in);
        const Stmt* out {k.ret(N(k, "0"))};
        f->body = k.blkc({k.decl(s, nullptr), k.store(elem("0"), N(k, "1")), k.store(elem("1"), N(k, "2")),
                          k.decl(i, N(k, "0")),
                          counting(k, i, three(k), {k.iff(k.eq_c(k.v(i), k.i32, "1"), k.blkc(then))}), out});
        k.done(f);
        s12_text(k, {{1, 8U + vac, {"t__", ".v_int)", "lvloc(", "exhale", "assert (res"}, {}}}, {"res := v_i__"});
        if (mode == 1)
        {
            k.fail_only("lifetime", in->loc, 3U, 0U);
        }
        if (vac)
        {
            vacuity(k, f, {in->loc, out->loc});
        }
    };
    pair(
        "s12_struct_local_array_member",
        "a structure local with an array member in scope at a `return` in a loop: the landing assigns the member's first slot and reads it",
        [=](Kit& k, bool vac)
        {
            struct_array(k, 0, vac);
        });
    lc("s12_struct_local_array_member_kept",
       "the twin: a callee kept an element before the `return`: the scope exit's row over that slot fails there (lifetime)",
       [=](Kit& k)
       {
           struct_array(k, 1, false);
       });

    // struct S { int a[2]; };  struct S *malloc();
    // struct S *make(int c) ensures(result == NULL || owns_block(result)) { struct S *p = malloc(); if (p != NULL) { p->a[0] = 1; [p->a[1] = 2;] } while (..) { if (i == c) return p; .. } return p; }
    // the guard is false on the path where malloc returned NULL; `mode` 1: an element is left uninitialized and the block's row over `t__<n>` fails at each `return`
    const auto guarded_block = [=](Kit& k, int mode, bool vac)
    {
        StructType* S {k.strukt("S", {{"a", k.prog.array_of(k.i32, 2U)}})};
        const Type SP {k.ptr(k.st(S))};
        Function* m {heap_alloc_view(k, "malloc", k.st(S), false)};
        Function* f {k.fn("make", SP, {{"c", k.i32}})};
        k.ens(f, k.lor(k.eq(k.R(f), k.nul(SP)), k.b.atom(AtomKind::OwnsBlock, k.b.text(k.R(f), "r"), -1, k.at())));
        Var* p {k.local(f, "p", SP)};
        Var* i {k.local(f, "i", k.i32)};
        auto elem = [&](const char* at)
        {
            return k.b.elem_addr(k.mem(k.pn(p), 0), N(k, at), k.at());
        };
        std::vector<const Stmt*> init {k.store(elem("0"), N(k, "1"))};
        if (mode == 0)
        {
            init.push_back(k.store(elem("1"), N(k, "2")));
        }
        const Stmt* in {k.ret(k.pn(p))};
        const Stmt* out {k.ret(k.pn(p))};
        f->body = k.blkc({k.decl(p, k.call(m, {})), k.iff(k.ne(k.pn(p), k.nul(SP)), k.blkc(std::move(init))),
                          k.decl(i, N(k, "0")),
                          counting(k, i, three(k), {k.iff(k.eq(k.v(i), k.pv(f, 0)), k.blkc({in}))}), out});
        k.done(f);
        s12_text(k, {{1, 29U + vac, {"if (!(res == null))", "t__", ".v_int)", "t__", ".d_int)"}, {}}},
                 {"res := v_p__"});
        if (mode == 1)
        {
            k.fail_only("uninitialized", in->loc, 1U, 0U);
            k.fail_only("uninitialized", out->loc, 1U, 0U);
        }
        if (vac)
        {
            vacuity(k, f, {in->loc, out->loc});
        }
    };
    pair(
        "s12_guarded_array_block",
        "a guarded `owns_block` of a block with an array member in the `ensures`: the landing assigns the first slot under the guard, which is false for NULL",
        [=](Kit& k, bool vac)
        {
            guarded_block(k, 0, vac);
        });
    lc("s12_guarded_array_block_uninit",
       "the twin: an element is never written: the block's row over that slot fails at each `return` (uninitialized)",
       [=](Kit& k)
       {
           guarded_block(k, 1, false);
       });

    // int *f(int c) ensures(reads(*result)) { static int s = 5; static int h = 6; while (..) { if (i == c) return &[s|h]; .. } return &s; }
    // the `reads` atom has no partner in the `requires`: each `return` assigns the output amount `out_<n>`; `mode` 1: the loop's `return` gives `&h`, which the function does not hold
    const auto reads_output = [=](Kit& k, int mode, bool vac)
    {
        Function* f {k.fn("f", PT(k), {{"c", k.i32}})};
        auto glob = [&](const char* name, const char* v)
        {
            Global* g {k.prog.add_global(name, k.i32, k.at(), f)};
            g->init = N(k, v);
            g->value = v;
            return g;
        };
        Global* s {glob("s", "5")};
        Global* h {glob("h", "6")};
        auto held = [&]()
        {
            return k.b.global_atom(AtomKind::Owns, k.b.global_addr(s, k.at()), 0, k.at(), true);
        };
        k.req(f, held());
        k.ens(f, held());
        k.ens(f, k.b.atom(AtomKind::Reads, k.b.text(k.R(f), "r"), 1, k.at()));
        Var* i {k.local(f, "i", k.i32)};
        const Stmt* in {k.ret(k.b.global_addr(mode == 1 ? h : s, k.at()))};
        const Stmt* out {k.ret(k.b.global_addr(s, k.at()))};
        f->body = k.blkc(
            {k.decl(i, N(k, "0")), counting(k, i, three(k), {k.iff(k.eq(k.v(i), k.pv(f, 0)), k.blkc({in}))}), out});
        k.done(f);
        s12_text(k, {{1, 21U + vac, {"out_0 := ", "out_0 > none", ">= out_0"}, {}}},
                 {mode == 1 ? "res := loc(GB_f__h__" : "res := loc(GB_f__s__"});
        if (mode == 1)
        {
            k.fail_only("permission", in->loc, 14U, 0U);
        }
        if (vac)
        {
            vacuity(k, f, {in->loc, out->loc});
        }
    };
    pair("s12_reads_output",
         "a partnerless `reads` output at a `return` in a loop: the landing assigns the output amount and reads it",
         [=](Kit& k, bool vac)
         {
             reads_output(k, 0, vac);
         });
    lc("s12_reads_output_unheld",
       "the twin: the loop's `return` gives a cell the function does not hold: the row over the output amount fails there (permission)",
       [=](Kit& k)
       {
           reads_output(k, 1, false);
       });
}

} // namespace
