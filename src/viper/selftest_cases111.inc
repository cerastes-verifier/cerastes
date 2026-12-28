// (included by selftest.cpp) S18 Part U, record 0073 item 19: the condition `C` under which the source reads a chain stands as the first conjunct of the inserted `unfold`'s guard (`Stmt::when`).
// `s18u_*` cases: the text of `C` for `&&`, `||`, `?:`, two links with two conditions, a merged condition, a `bool` and a pointer test, an `if` judged by its condition only, no condition (item 18's text);
// the false alarm the condition mends and its twins; lowering's backstops.  A condition stands only in a function whose body holds a WRITTEN `fold` or `unfold` of a node (question 1738), so the programs of
// `s18u_fn` hold such a pair over `n` in front of the read; cases for the pass that takes conditions off otherwise (`settle_chain_conditions`) and for the checker's rule.
namespace {

const Stmt* s18u_step(Kit& k, const Deep& d, const Var* root, const std::vector<int>& members, const char* spelled,
                      const Expr* when, int extent, bool head_only = false)
{
    return k.b.chain_unfold_stmt(pred_inst(k, d.P, k.b.text(chain_expr(k, root, members), spelled)), k.at(), when,
                                 extent, head_only);
}

// `int f(T *n, int have, int other, bool flag, T *p) requires P(n) && n != NULL ensures P(n) { <unfold n>; int v = 0; if (n->next != NULL) { <body> } return v; }`
struct WhenFn
{
    Deep d;
    Function* f {nullptr};
    const Var* n {nullptr};
    const Var* have {nullptr};
    const Var* other {nullptr};
    const Var* flag {nullptr};
    const Var* p {nullptr};
    Var* v {nullptr};
};

WhenFn s18u_fn(Kit& k)
{
    WhenFn w;
    w.d = deep_kit(k, 1U);
    w.f = k.fn("f", k.i32, {{"n", w.d.SP}, {"have", k.i32}, {"other", k.i32}, {"flag", k.bl}, {"p", w.d.SP}});
    k.req(w.f, deep_inst(k, w.d, k.F(w.f, 0), "n"));
    k.req(w.f, k.ne(k.F(w.f, 0), k.nul(w.d.SP)));
    k.ens(w.f, deep_inst(k, w.d, k.F(w.f, 0), "n"));
    w.n = w.f->param_var(0);
    w.have = w.f->param_var(1);
    w.other = w.f->param_var(2);
    w.flag = w.f->param_var(3);
    w.p = w.f->param_var(4);
    w.v = k.local(w.f, "v", k.i32);
    return w;
}

// `CERASTES_FOLD(n); CERASTES_UNFOLD(n);`: written steps that leave the heap as it was
std::vector<const Stmt*> s18u_written(Kit& k, const WhenFn& w)
{
    return {k.b.fold_stmt(pred_inst(k, w.d.P, k.pn(w.n)), k.at()),
            k.b.unfold_stmt(pred_inst(k, w.d.P, k.pn(w.n)), k.at())};
}

// `<unfold n>; <written pair>; int v = 0; if (n->next != NULL) { <body> } return v;` (no pair when `written` is false: the case then holds what it needs)
void s18u_finish(Kit& k, WhenFn& w, const std::vector<const Stmt*>& body, bool written = true)
{
    const Stmt* in {k.iff(k.ne(k.leaf(k.pn(w.n), 1), k.nul(w.d.SP)), k.blk(body))};
    std::vector<const Stmt*> top {deep_unfold(k, w.d, w.n)};
    if (written)
    {
        const std::vector<const Stmt*> pair {s18u_written(k, w)};
        top.insert(top.end(), pair.begin(), pair.end());
    }
    top.insert(top.end(), {k.decl(w.v, k.num(k.i32, "0")), in, k.ret(k.v(w.v))});
    w.f->body = k.blk(top);
    k.done(w.f);
}

// `n->next->x > 0`
const Expr* s18u_read(Kit& k, const WhenFn& w)
{
    return k.gt(k.leaf(k.leaf(k.pn(w.n), 1), 0), k.num(k.i32, "0"));
}

// The guard of the chain `n->next` with the condition `c` in front: item 18's guard (`chain_guard_one`) with one conjunct more
std::string s18u_guard(const std::string& c)
{
    const std::string one {chain_guard_one};
    const std::string head {"if (((((v_n__0 != null)"};
    return "if ((((((" + c + ") && (v_n__0 != null))" + one.substr(head.size());
}

// The one-link program of `&&`, `||` and `?:`: `v = <shape>;` after the step with `when`
void s18u_one(Kit& k, const std::function<const Expr*(const WhenFn&)>& when,
              const std::function<const Expr*(const WhenFn&)>& value, const std::string& condition)
{
    WhenFn w {s18u_fn(k)};
    const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", when(w), 1)};
    s18u_finish(k, w, {step, k.asg(w.v, value(w))});
    pb_has(k, s18u_guard(condition), 1U, 1U);
    pb_has(k, "unfold acc(PL_node__0(loc(member(v_n__0, 1), 0).v_ptr_struct_0_node), write)", 1U, 1U);
    pb_has(k, "if (((((v_n__0 != null)", 0U, 0U);
}

// `void f(T *o, int have) requires P(o) && o != NULL && have == 0 ensures P(o) { T *m = <new node>; int v = have && m->next->x > 0; CERASTES_UNFOLD(o); free(m); }`: `m->next` is never written, so it holds an
// arbitrary value that may be `o`.  `mode` 0: the step carries `have`, nothing is opened, the written `unfold` finds `o` closed; 1: the step carries none (item 18's text), the guard may open `o`
SrcLoc s18u_unset_link(Kit& k, int mode)
{
    const Deep d {deep_kit(k, 1U)};
    Function* f {k.fn("f", k.vd, {{"o", d.SP}, {"have", k.i32}})};
    k.req(f, deep_inst(k, d, k.F(f, 0), "o"));
    k.req(f, k.ne(k.F(f, 0), k.nul(d.SP)));
    k.req(f, k.eq(k.F(f, 1), k.num(k.i32, "0")));
    k.ens(f, deep_inst(k, d, k.F(f, 0), "o"));
    const Var* o {f->param_var(0)};
    const Var* have {f->param_var(1)};
    Var* m {k.local(f, "m", d.SP)};
    Var* v {k.local(f, "v", k.i32)};
    std::vector<const Stmt*> body {k.decl(m, k.call(d.mn, {})),
                                   k.iff(k.eq(k.pn(m), k.nul(d.SP)), k.blk({k.es(k.call(d.ab, {}))})),
                                   k.decl(v, k.num(k.i32, "0"))};
    body.push_back(s18u_step(k, d, m, {1}, "m->next", mode == 1 ? nullptr : k.tb(k.v(have)), mode == 1 ? 0 : 1));
    const Expr* read {k.gt(k.leaf(k.leaf(k.pn(m), 1), 0), k.num(k.i32, "0"))};
    body.push_back(k.asg(v, k.bi(k.i32, k.land(k.tb(k.v(have)), read))));
    const Stmt* written {k.b.unfold_stmt(pred_inst(k, d.P, k.pn(o)), k.at())};
    body.push_back(written);
    body.push_back(k.es(k.call(d.frn, {k.pn(m)})));
    f->body = k.blk(body);
    k.done(f);
    return written->loc;
}

void define_s18u_cases()
{
    // ---- the text of `C`, each verifying ----
    lc("s18u_and_verifies",
       "record 0073 item 19: `v = have && n->next->x > 0`: the guard of `n->next` begins with `have`",
       [](Kit& k)
       {
           s18u_one(
               k,
               [&](const WhenFn& w)
               {
                   return k.tb(k.v(w.have));
               },
               [&](const WhenFn& w)
               {
                   return k.bi(k.i32, k.land(k.tb(k.v(w.have)), s18u_read(k, w)));
               },
               "v_have__1 != 0");
       });
    lc("s18u_or_verifies", "item 19: `v = have || n->next->x > 0`: the read stands under `!have`",
       [](Kit& k)
       {
           s18u_one(
               k,
               [&](const WhenFn& w)
               {
                   return k.lnot(k.tb(k.v(w.have)));
               },
               [&](const WhenFn& w)
               {
                   return k.bi(k.i32, k.lor(k.tb(k.v(w.have)), s18u_read(k, w)));
               },
               "!(v_have__1 != 0)");
       });
    lc("s18u_conditional_verifies", "item 19: `v = have ? n->next->x : 0`",
       [](Kit& k)
       {
           s18u_one(
               k,
               [&](const WhenFn& w)
               {
                   return k.tb(k.v(w.have));
               },
               [&](const WhenFn& w)
               {
                   return k.cond(k.tb(k.v(w.have)), k.leaf(k.leaf(k.pn(w.n), 1), 0), k.num(k.i32, "0"));
               },
               "v_have__1 != 0");
       });
    lc("s18u_merged_verifies",
       "item 19: `v = (have && n->next->x > 0) + (other && n->next->x > 0)`: one step, `have || other`",
       [](Kit& k)
       {
           s18u_one(
               k,
               [&](const WhenFn& w)
               {
                   return k.lor(k.tb(k.v(w.have)), k.tb(k.v(w.other)));
               },
               [&](const WhenFn& w)
               {
                   return k.add(k.bi(k.i32, k.land(k.tb(k.v(w.have)), s18u_read(k, w))),
                                k.bi(k.i32, k.land(k.tb(k.v(w.other)), s18u_read(k, w))));
               },
               "(v_have__1 != 0) || (v_other__2 != 0)");
       });
    lc("s18u_every_operand_form_verifies",
       "item 19: a `bool`, a pointer against `NULL` and as a truth value, C's wrapped `!have` and `flag == true` (no `?:` in the guard), a widened and a negated constant comparison in one condition",
       [](Kit& k)
       {
           const auto condition = [&](const WhenFn& w)
           {
               const Expr* flag_p {k.land(k.v(w.flag), k.ne(k.pn(w.n), k.nul(w.d.SP)))};
               const Expr* not_have {k.tb(k.bi(k.i32, k.lnot(k.tb(k.v(w.have)))))};
               const Expr* left {k.land(flag_p, k.land(k.tb(k.pn(w.n)), not_have))};
               const Expr* less {k.lt(k.cv(k.i64, k.v(w.other)), k.num(k.i64, "5"))};
               const Expr* wrapped {k.eq(k.bi(k.i32, k.v(w.flag)), k.bi(k.i32, k.yes()))};
               const Expr* above {k.gt(k.v(w.other), k.neg(k.num(k.i32, "1")))};
               return k.land(left, k.land(k.land(less, wrapped), above));
           };
           s18u_one(
               k, condition,
               [&](const WhenFn& w)
               {
                   return k.bi(k.i32, k.land(condition(w), s18u_read(k, w)));
               },
               "((v_flag__3 && (v_n__0 != null)) && ((v_n__0 != null) && (!(v_have__1 != 0)))) && "
               "(((v_other__2 < 5) && (v_flag__3 == true)) && (v_other__2 > (-1)))");
       });
    lc("s18u_two_links_verifies",
       "item 19: `(have && n->next->x > 0) + (other && n->next->next->x > 0)`: the prefix `n->next` is used under `have || other`, `n->next->next` under `other`",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* open {chain_unfold(k, w.d.P, w.n, {1}, "n->next")};
           const Stmt* one {s18u_step(k, w.d, w.n, {1}, "n->next", k.lor(k.tb(k.v(w.have)), k.tb(k.v(w.other))), 2)};
           const Stmt* two {s18u_step(k, w.d, w.n, {1, 1}, "n->next->next", k.tb(k.v(w.other)), 1)};
           const Expr* far {k.gt(k.leaf(k.leaf(k.leaf(k.pn(w.n), 1), 1), 0), k.num(k.i32, "0"))};
           const Stmt* st {k.asg(w.v, k.add(k.bi(k.i32, k.land(k.tb(k.v(w.have)), s18u_read(k, w))),
                                            k.bi(k.i32, k.land(k.tb(k.v(w.other)), far))))};
           const Stmt* in {k.iff(k.ne(k.leaf(k.leaf(k.pn(w.n), 1), 1), k.nul(w.d.SP)), k.blk({one, two, st}))};
           s18u_finish(k, w, {open, in});
           pb_has(k, s18u_guard("(v_have__1 != 0) || (v_other__2 != 0)"), 1U, 1U);
           pb_has(k, "if ((((((((v_other__2 != 0) && (v_n__0 != null))", 1U, 1U);
           pb_has(k, "if (((((v_n__0 != null)", 1U, 1U);
       });
    lc("s18u_if_head_only_verifies",
       "item 19: `if (have && n->next->x > 0) { have = 0; }`: the range of `have` ends at the condition, which the step records",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", k.tb(k.v(w.have)), 1, true)};
           const Stmt* st {
               k.iff(k.land(k.tb(k.v(w.have)), s18u_read(k, w)), k.blk({k.asg(w.have, k.num(k.i32, "0"))}))};
           s18u_finish(k, w, {step, st});
           pb_has(k, s18u_guard("v_have__1 != 0"), 1U, 1U);
       });
    lc("s18u_no_condition_keeps_the_text", "item 19: without a condition the guard is item 18's, byte for byte",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", nullptr, 0)};
           s18u_finish(k, w, {step, k.asg(w.v, k.bi(k.i32, s18u_read(k, w)))});
           pb_has(k, chain_guard_one, 1U, 1U);
           pb_has(k, "if ((((((", 0U, 0U);
       });
    // ---- the false alarm item 19 mends, and its twins ----
    lc("s18u_unset_link_under_false_verifies",
       "item 19, question 1210: a link never written is read under a condition that is false: nothing is opened, and the written `unfold` finds `o` closed",
       [](Kit& k)
       {
           s18u_unset_link(k, 0);
           pb_has(k, "if ((((((v_have__1 != 0) && (v_m__2 != null))", 1U, 1U);
       });
    lc("s18u_unset_link_without_condition_fails",
       "item 19's twin: without the condition the guard may open `o`, the unset link's value, and the written `unfold` fails",
       [](Kit& k)
       {
           const SrcLoc l {s18u_unset_link(k, 1)};
           pb_has(k, "if (((((v_m__2 != null)", 1U, 1U);
           k.fail("permission", l);
       });
    lc("s18u_condition_that_does_not_cover_the_read_fails",
       "item 19: `C` stands in the guard: a step under `other` in front of a read under `have` leaves the node closed where only `have` holds, and the read fails",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", k.tb(k.v(w.other)), 1)};
           const Expr* cell {k.leaf(k.leaf(k.pn(w.n), 1), 0)};
           const Expr* read {k.gt(cell, k.num(k.i32, "0"))};
           s18u_finish(k, w, {step, k.asg(w.v, k.bi(k.i32, k.land(k.tb(k.v(w.have)), read)))});
           pb_has(k, s18u_guard("v_other__2 != 0"), 1U, 1U);
           k.fail("permission", cell->loc);
       });
    // ---- where a condition stands (question 1738): only beside a written step over a node ----
    lc("s18u_written_step_in_a_nested_block_verifies",
       "item 19: the written pair stands in a block of its own beside the read; the condition stays",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", k.tb(k.v(w.have)), 1)};
           const Stmt* st {k.asg(w.v, k.bi(k.i32, k.land(k.tb(k.v(w.have)), s18u_read(k, w))))};
           s18u_finish(k, w, {k.blk(s18u_written(k, w)), step, st}, false);
           k.b.settle_chain_conditions(w.f);
           pb_has(k, s18u_guard("v_have__1 != 0"), 1U, 1U);
       });
    lc("s18u_written_step_in_a_loop_verifies",
       "item 19: the written pair stands in a loop's body (a predicate loop) in front of the read; the condition stays",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", k.tb(k.v(w.have)), 1)};
           const Stmt* st {k.asg(w.v, k.bi(k.i32, k.land(k.tb(k.v(w.have)), s18u_read(k, w))))};
           Var* i {k.local(w.f, "i", k.i32)};
           const std::vector<Clause> inv {
               k.cl(deep_inst(k, w.d, k.pn(w.n), "n")),
               k.cl(k.land(k.ge(k.v(i), k.num(k.i32, "0")), k.le(k.v(i), k.num(k.i32, "1"))))};
           std::vector<const Stmt*> round {k.b.unfold_stmt(pred_inst(k, w.d.P, k.pn(w.n)), k.at()),
                                           k.asg(i, k.num(k.i32, "1"))};
           const Stmt* loop {
               k.whl(k.lt(k.v(i), k.num(k.i32, "1")), inv, {k.cl(k.sub(k.num(k.i32, "1"), k.v(i)))}, k.blk(round))};
           const Stmt* in {k.iff(k.ne(k.leaf(k.pn(w.n), 1), k.nul(w.d.SP)), k.blk({step, st}))};
           w.f->body = k.blk({k.decl(i, k.num(k.i32, "0")), k.decl(w.v, k.num(k.i32, "0")), loop,
                              deep_unfold(k, w.d, w.n), in, k.ret(k.v(w.v))});
           k.done(w.f);
           k.b.settle_chain_conditions(w.f);
           pb_has(k, "if ((((((v_have__1 != 0) && (v_n__0 != null))", 1U, 1U);
       });
    lc("s18u_written_step_in_a_switch_body_keeps_the_condition",
       "item 19: the only written pair stands in a case of a `switch`; the condition stays",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const int id {k.jid()};
           std::vector<const Stmt*> cases {k.cs(k.num(k.i32, "1"))};
           const std::vector<const Stmt*> pair {s18u_written(k, w)};
           cases.insert(cases.end(), pair.begin(), pair.end());
           cases.insert(cases.end(), {k.brk(id), k.dflt(), k.brk(id)});
           const Stmt* sw {k.sw(k.v(w.other), k.blk(cases), id)};
           const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", k.tb(k.v(w.have)), 1)};
           const Stmt* st {k.asg(w.v, k.bi(k.i32, k.land(k.tb(k.v(w.have)), s18u_read(k, w))))};
           s18u_finish(k, w, {sw, step, st}, false);
           k.b.settle_chain_conditions(w.f);
           pb_has(k, "if ((((((v_have__1 != 0) && (v_n__0 != null))", 1U, 1U);
       });
    lc("s18u_settle_without_a_written_step_takes_the_condition_off",
       "item 19: a function whose steps are all inserted keeps item 18's guard byte for byte",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", k.tb(k.v(w.have)), 1, true)};
           const Stmt* st {
               k.iff(k.land(k.tb(k.v(w.have)), s18u_read(k, w)), k.blk({k.asg(w.have, k.num(k.i32, "0"))}))};
           s18u_finish(k, w, {step, st}, false);
           k.b.settle_chain_conditions(w.f);
           pb_has(k, chain_guard_one, 1U, 1U);
           pb_has(k, "if ((((((v_have__1", 0U, 0U);
       });
    // ---- lowering's backstops ----
    ru("s18u_lower_condition_on_a_variable_refused", "a condition on an inserted `unfold` of a variable",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* step {
               k.b.chain_unfold_stmt(pred_inst(k, w.d.P, k.pn(w.n)), k.at(), k.tb(k.v(w.have)), 0, false)};
           w.f->body = k.blk({step, k.ret(k.num(k.i32, "0"))});
           k.done(w.f);
       });
    const auto unread = [](const char* name, const std::function<const Expr*(Kit&, const WhenFn&)>& when)
    {
        ru(name, "a condition of an inserted `unfold` that lowering does not read",
           [when](Kit& k)
           {
               WhenFn w {s18u_fn(k)};
               const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", when(k, w), 1)};
               s18u_finish(k, w, {step, k.asg(w.v, k.bi(k.i32, s18u_read(k, w)))});
           });
    };
    unread("s18u_lower_condition_that_reads_memory_refused",
           [](Kit& k, const WhenFn& w)
           {
               return k.gt(k.leaf(k.pn(w.n), 0), k.num(k.i32, "0"));
           });
    unread("s18u_lower_condition_with_a_bool_as_an_operand_refused",
           [](Kit& k, const WhenFn& w)
           {
               return k.gt(k.bi(k.i32, k.v(w.flag)), k.num(k.i32, "0"));
           });
    unread("s18u_lower_condition_that_changes_a_sign_refused",
           [](Kit& k, const WhenFn& w)
           {
               return k.gt(k.cv(k.u32, k.v(w.have)), k.num(k.u32, "0"));
           });
    unread("s18u_lower_condition_with_a_division_refused",
           [](Kit& k, const WhenFn& w)
           {
               return k.ne(k.div(k.v(w.have), k.num(k.i32, "2")), k.num(k.i32, "0"));
           });
    unread("s18u_lower_condition_that_orders_pointers_refused",
           [](Kit& k, const WhenFn& w)
           {
               return k.lt(k.pn(w.p), k.pn(w.n));
           });
    unread("s18u_lower_condition_that_compares_two_pointers_refused",
           [](Kit& k, const WhenFn& w)
           {
               return k.eq(k.pn(w.p), k.pn(w.n));
           });
}

} // namespace

// ---- check_program's rules for `Stmt::when` (record 0073 item 19): the shapes, the range and what may carry a condition ----
namespace {

// The body `{ <list> }` of the one-link function, whose step `n->next` carries `when` over `extent` statements
void s18u_check_body(Kit& k, WhenFn& w, const Expr* when, int extent, bool head_only, std::vector<const Stmt*> list)
{
    list.insert(list.begin(), s18u_step(k, w.d, w.n, {1}, "n->next", when, extent, head_only));
    s18u_finish(k, w, list);
}

// `v = <n->next->x> > 0` as an int
const Stmt* s18u_store(Kit& k, const WhenFn& w)
{
    return k.asg(w.v, k.bi(k.i32, s18u_read(k, w)));
}

void s18u_reject_shape(const char* name, const std::function<const Expr*(Kit&, WhenFn&)>& when)
{
    rc(name, "reads plain locals and constants only",
       [when](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Expr* c {when(k, w)};
           s18u_check_body(k, w, c, 1, false, {s18u_store(k, w)});
       });
}

// `switch (other) { case 1: <step n->next, when `have`> <st> break; default: break; }`
void s18u_switch(Kit& k, WhenFn& w, const Stmt* st)
{
    const int id {k.jid()};
    const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", k.tb(k.v(w.have)), 1)};
    const Stmt* body {k.blk({k.cs(k.num(k.i32, "1")), step, st, k.brk(id), k.dflt(), k.brk(id)})};
    s18u_finish(k, w, {k.sw(k.v(w.other), body, id)});
}

void define_s18u_check_rejections()
{
    lc("s18u_write_behind_the_range_verifies",
       "record 0073 item 19: a local of the condition written by the statement BEHIND the source statement: the range ends before it",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* st {k.asg(w.v, k.bi(k.i32, k.land(k.tb(k.v(w.have)), s18u_read(k, w))))};
           s18u_check_body(k, w, k.tb(k.v(w.have)), 1, false, {st, k.asg(w.have, k.num(k.i32, "0"))});
           pb_has(k, s18u_guard("v_have__1 != 0"), 1U, 1U);
       });
    lc("s18u_converted_constant_verifies",
       "item 19: a constant converted to a type that holds its value (`u > 0` in the reader's VIR)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Expr* c {k.ne(k.cv(k.u32, k.num(k.i32, "1")), k.num(k.u32, "0"))};
           s18u_check_body(k, w, c, 1, false, {s18u_store(k, w)});
           pb_has(k, s18u_guard("1 != 0"), 1U, 1U);
       });
    lc("s18u_ghost_condition_verifies", "item 19: a ghost local is a Viper local like any other",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           Var* g {w.f->new_ghost_local("g", k.i32, k.at())};
           const Stmt* decl {k.b.ghost_decl(g, k.num(k.i32, "1"), k.at())};
           const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", k.tb(k.v(g)), 1)};
           s18u_finish(k, w, {decl, step, s18u_store(k, w)});
       });
    lc("s18u_head_only_before_a_switch_verifies",
       "item 19: `switch (have && n->next->x > 0) { case 1: have = 0; }`: the range of `have` ends at the scrutinee",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const int id {k.jid()};
           const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", k.tb(k.v(w.have)), 1, true)};
           const Stmt* body {
               k.blk({k.cs(k.num(k.i32, "1")), k.asg(w.have, k.num(k.i32, "0")), k.brk(id), k.dflt(), k.brk(id)})};
           const Stmt* st {k.sw(k.bi(k.i32, k.land(k.tb(k.v(w.have)), s18u_read(k, w))), body, id)};
           s18u_finish(k, w, {step, st});
           pb_has(k, s18u_guard("v_have__1 != 0"), 1U, 1U);
       });
    // ---- what may carry a condition ----
    rc("s18u_check_condition_without_a_written_step_refused",
       "holds no written `fold` or `unfold` of a node predicate (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", k.tb(k.v(w.have)), 1)};
           s18u_finish(k, w, {step, s18u_store(k, w)}, false);
       });
    rc("s18u_check_condition_beside_a_written_step_over_a_users_predicate_refused",
       "holds no written `fold` or `unfold` of a node predicate (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           Function* U {pred_make(k, "cell", k.ptr(k.i32))};
           Var* q {k.local(w.f, "q", k.ptr(k.i32))};
           const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", k.tb(k.v(w.have)), 1)};
           s18u_finish(k, w,
                       {k.decl(q, k.nul(k.ptr(k.i32))), k.b.fold_stmt(pred_inst(k, U, k.pn(q)), k.at()), step,
                        s18u_store(k, w)},
                       false);
       });
    rc("s18u_check_condition_on_a_variable_refused", "no inserted `unfold` over a chain of links (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* step {
               k.b.chain_unfold_stmt(pred_inst(k, w.d.P, k.pn(w.n)), k.at(), k.tb(k.v(w.have)), 1, false)};
           s18u_finish(k, w, {step, s18u_store(k, w)});
       });
    rc("s18u_check_condition_on_a_written_unfold_refused",
       "no inserted `unfold` over a chain of links (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* step {k.b.unfold_stmt(pred_inst(k, w.d.P, k.pn(w.n)), k.at())};
           const_cast<Stmt*>(step)->when = k.tb(k.v(w.have));
           const_cast<Stmt*>(step)->when_extent = 1;
           s18u_finish(k, w, {step, s18u_store(k, w)});
       });
    rc("s18u_check_condition_on_an_assignment_refused",
       "no inserted `unfold` over a chain of links (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* st {s18u_store(k, w)};
           const_cast<Stmt*>(st)->when = k.tb(k.v(w.have));
           const_cast<Stmt*>(st)->when_extent = 1;
           s18u_finish(k, w, {st, s18u_store(k, w)});
       });
    rc("s18u_check_condition_outside_a_block_refused", "no direct statement of a block (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", k.tb(k.v(w.have)), 1)};
           s18u_finish(k, w, {k.iff(k.tb(k.v(w.have)), step), s18u_store(k, w)});
       });
    rc("s18u_check_range_without_a_condition_refused", "on a statement that has no condition (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", nullptr, 0)};
           const_cast<Stmt*>(step)->when_extent = 1;
           s18u_finish(k, w, {step, s18u_store(k, w)});
       });
    rc("s18u_check_head_flag_without_a_condition_refused", "on a statement that has no condition (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", nullptr, 0)};
           const_cast<Stmt*>(step)->when_head_only = true;
           s18u_finish(k, w, {step, s18u_store(k, w)});
       });
    rc("s18u_check_condition_on_a_walk_head_refused", "before a kept walk's test or in its step (record 0073 item 19",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_nn_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           const Expr* c {
               k.land(k.ne(k.leaf(k.pn(n), 1), k.nul(d.SP)), k.ne(k.leaf(k.leaf(k.pn(n), 1), 0), k.num(k.i32, "0")))};
           const Stmt* head {chain_unfold(k, d, n, 1)};
           const_cast<Stmt*>(head)->when = k.ne(k.pn(n), k.nul(d.SP));
           const_cast<Stmt*>(head)->when_extent = 1;
           f->body = k.blk({walk_c_loop(k, d, n, c, {k.cl(k.ne(k.pn(n), k.nul(d.SP)))}, step_body(k, d, f, n, "nx"),
                                        {deep_unfold(k, d, n), head}, k.jid())});
           k.done(f);
       });
    rc("s18u_check_condition_on_a_walk_step_refused", "before a kept walk's test or in its step (record 0073 item 19",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_nn_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           Var* p {k.local(f, "p", d.SP)};
           const Stmt* loop {walk_for_loop(k, d, p, k.ne(k.leaf(k.pn(p), 1), k.nul(d.SP)),
                                           {k.cl(k.ne(k.pn(p), k.nul(d.SP)))}, {}, {deep_unfold(k, d, p)}, k.jid())};
           const Stmt* step {loop->step->stmts.front()};
           const_cast<Stmt*>(step)->when = k.ne(k.pn(p), k.nul(d.SP));
           const_cast<Stmt*>(step)->when_extent = 1;
           f->body = k.blk({k.decl(p, k.pn(n)), loop});
           k.done(f);
       });
    // ---- the shapes of a condition ----
    s18u_reject_shape("s18u_check_condition_that_is_no_bool_refused",
                      [](Kit& k, WhenFn& w)
                      {
                          return k.v(w.have);
                      });
    s18u_reject_shape("s18u_check_condition_that_reads_memory_refused",
                      [](Kit& k, WhenFn& w)
                      {
                          return k.gt(k.leaf(k.pn(w.n), 0), k.num(k.i32, "0"));
                      });
    s18u_reject_shape("s18u_check_condition_with_a_call_refused",
                      [](Kit& k, WhenFn& w)
                      {
                          Function* g {k.fn("g", k.i32, {})};
                          return k.land(k.tb(k.v(w.have)), k.gt(k.call(g, {}), k.num(k.i32, "0")));
                      });
    s18u_reject_shape("s18u_check_condition_with_a_division_refused",
                      [](Kit& k, WhenFn& w)
                      {
                          return k.ne(k.div(k.v(w.other), k.v(w.have)), k.num(k.i32, "0"));
                      });
    s18u_reject_shape("s18u_check_condition_with_a_shift_refused",
                      [](Kit& k, WhenFn& w)
                      {
                          return k.ne(k.shl(k.v(w.have), k.num(k.i32, "1")), k.num(k.i32, "0"));
                      });
    s18u_reject_shape("s18u_check_condition_that_orders_pointers_refused",
                      [](Kit& k, WhenFn& w)
                      {
                          return k.lt(k.pn(w.p), k.pn(w.n));
                      });
    s18u_reject_shape("s18u_check_condition_that_compares_two_pointers_refused",
                      [](Kit& k, WhenFn& w)
                      {
                          return k.eq(k.pn(w.p), k.pn(w.n));
                      });
    s18u_reject_shape("s18u_check_condition_that_changes_a_sign_refused",
                      [](Kit& k, WhenFn& w)
                      {
                          return k.gt(k.cv(k.u32, k.v(w.have)), k.num(k.u32, "0"));
                      });
    s18u_reject_shape("s18u_check_condition_with_a_bool_as_an_operand_refused",
                      [](Kit& k, WhenFn& w)
                      {
                          return k.gt(k.bi(k.i32, k.v(w.flag)), k.num(k.i32, "0"));
                      });
    s18u_reject_shape("s18u_check_condition_with_an_address_taken_local_refused",
                      [](Kit& k, WhenFn& w)
                      {
                          w.f->mark_address_taken(w.other);
                          return k.land(k.tb(k.v(w.have)), k.tb(k.v(w.other)));
                      });
    // ---- the flags that make a local no plain Viper local (positive identification: each is its own arm) ----
    const auto flagged = [](const char* name, void (*mark)(Kit&, WhenFn&))
    {
        s18u_reject_shape(name,
                          [mark](Kit& k, WhenFn& w)
                          {
                              mark(k, w);
                              return k.land(k.tb(k.v(w.have)), k.tb(k.v(w.other)));
                          });
    };
    flagged("s18u_check_condition_with_an_owning_local_refused",
            [](Kit&, WhenFn& w)
            {
                const_cast<Var*>(w.other)->owning = true;
            });
    flagged("s18u_check_condition_with_a_frozen_local_refused",
            [](Kit&, WhenFn& w)
            {
                w.f->mark_frozen(w.other);
            });
    flagged("s18u_check_condition_with_a_ref_to_uninit_local_refused",
            [](Kit&, WhenFn& w)
            {
                const_cast<Var*>(w.other)->ref_to_uninit = true;
            });
    flagged("s18u_check_condition_with_a_zero_filled_local_refused",
            [](Kit&, WhenFn& w)
            {
                const_cast<Var*>(w.other)->zero_filled = true;
            });
    flagged("s18u_check_condition_with_a_compound_literal_local_refused",
            [](Kit&, WhenFn& w)
            {
                const_cast<Var*>(w.other)->compound_literal = true;
            });
    // ---- the range ----
    rc("s18u_check_condition_of_a_written_local_refused", "writes or declares (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           s18u_check_body(k, w, k.tb(k.v(w.have)), 1, false, {k.asg(w.have, k.num(k.i32, "0"))});
       });
    rc("s18u_check_condition_of_a_local_written_by_a_later_statement_refused",
       "writes or declares (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           s18u_check_body(k, w, k.tb(k.v(w.have)), 2, false, {s18u_store(k, w), k.asg(w.have, k.num(k.i32, "0"))});
       });
    rc("s18u_check_condition_of_a_local_assigned_in_an_expression_refused", "writes or declares (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           s18u_check_body(k, w, k.tb(k.v(w.have)), 1, false, {k.es(k.asgE(w.have, k.num(k.i32, "0")))});
       });
    rc("s18u_check_condition_of_a_local_written_in_a_branch_refused", "writes or declares (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           s18u_check_body(k, w, k.tb(k.v(w.have)), 1, false,
                           {k.iff(s18u_read(k, w), k.blk({k.asg(w.have, k.num(k.i32, "0"))}))});
       });
    rc("s18u_check_condition_of_a_ghost_written_local_refused", "writes or declares (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           Var* g {w.f->new_ghost_local("g", k.i32, k.at())};
           const Stmt* decl {k.b.ghost_decl(g, k.num(k.i32, "1"), k.at())};
           const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", k.tb(k.v(g)), 1)};
           s18u_finish(k, w, {decl, step, k.b.ghost_assign(g, k.num(k.i32, "0"), k.at())});
       });
    rc("s18u_check_condition_of_a_local_declared_in_the_range_refused",
       "which is not declared where it stands (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           Var* later {k.local(w.f, "later", k.i32)};
           s18u_check_body(k, w, k.tb(k.v(later)), 1, false, {k.decl(later, k.num(k.i32, "1"))});
       });
    rc("s18u_check_range_with_a_null_statement_refused", "holds a null statement (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           s18u_check_body(k, w, k.tb(k.v(w.have)), 2, false, {nullptr, s18u_store(k, w)});
       });
    rc("s18u_check_condition_of_a_local_declared_again_in_the_range_refused",
       "writes or declares (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           Var* t {k.local(w.f, "t", k.i32)};
           const Stmt* step {s18u_step(k, w.d, w.n, {1}, "n->next", k.tb(k.v(t)), 1)};
           s18u_finish(k, w, {k.decl(t, k.num(k.i32, "1")), step, k.decl(t, k.num(k.i32, "2"))});
       });
    rc("s18u_check_condition_of_a_local_written_in_a_controlling_expression_refused",
       "writes or declares (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const int id {k.jid()};
           const Stmt* body {k.blk({k.dflt(), k.brk(id)})};
           const Stmt* st {k.sw(k.asgE(w.have, k.num(k.i32, "0")), body, id)};
           s18u_check_body(k, w, k.tb(k.v(w.have)), 1, true, {st});
       });
    rc("s18u_check_range_past_the_block_refused", "does not lie in its block (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           s18u_check_body(k, w, k.tb(k.v(w.have)), 2, false, {s18u_store(k, w)});
       });
    rc("s18u_check_empty_range_refused", "does not lie in its block (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           s18u_check_body(k, w, k.tb(k.v(w.have)), 0, false, {s18u_store(k, w)});
       });
    rc("s18u_check_range_that_ends_at_an_unfold_refused", "ends before its statement (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           const Stmt* next {chain_unfold(k, w.d.P, w.n, {1}, "n->next")};
           s18u_check_body(k, w, k.tb(k.v(w.have)), 1, false, {next, s18u_store(k, w)});
       });
    rc("s18u_check_head_flag_on_an_assignment_refused", "is no `if` and no `switch` (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           s18u_check_body(k, w, k.tb(k.v(w.have)), 1, true, {s18u_store(k, w)});
       });
    // ---- the body of a `switch` is a block too ----
    lc("s18u_in_a_switch_body_verifies",
       "item 19: `case 1: v = have && n->next->x > 0; break;`: the step stands directly in the body of the `switch`",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           s18u_switch(k, w, k.asg(w.v, k.bi(k.i32, k.land(k.tb(k.v(w.have)), s18u_read(k, w)))));
           pb_has(k, s18u_guard("v_have__1 != 0"), 1U, 1U);
       });
    rc("s18u_check_condition_of_a_local_written_in_a_switch_body_refused", "writes or declares (record 0073 item 19)",
       [](Kit& k)
       {
           WhenFn w {s18u_fn(k)};
           s18u_switch(k, w, k.asg(w.have, k.num(k.i32, "0")));
       });
}

} // namespace
