// (included by selftest.cpp) M4.5f3 session 4, Part M (record 0074 item 20): the second map row on the `decreases` line of a method and of a loop whose measure is a node instance.  Cases `partm_*`;
// additions only.  The row (Silicon's `predicateinstance.no.access`, reason insufficient.permission, category `termination`) stands beside the line's `termination.failed` row, at the measure's position,
// for a function in a recursion cycle with an instance measure and for a loop over a list (a lemma is a method and goes through the same code, but no VIR program reaches it: `check_program` refuses a lemma that holds a node predicate's instance and a lemma measure that is a user predicate's); the `.vpr` text is the same.  Every other `decreases` line keeps its one row.
namespace {

// the text of the second row
const char* const partm_row_text {"the list or tree this measure counts is open, or is not the one passed on"};

// a recursion over a tree that disposes of it (the program of `partb_tree_dispose`), with the measure's own position returned
Function* partm_tdispose(Kit& k, const PartBKit& pk, const std::string& name, SrcLoc& mloc)
{
    const TreeKit& tk {pk.tk};
    Function* f {k.fn(name, k.vd, {{"t", tk.SP}})};
    k.req(f, tinst(k, tk, k.F(f, 0), "t"));
    k.dec(f, tinst(k, tk, k.F(f, 0), "t"));
    mloc = f->decreases_.front().loc;
    const Var* t {f->param_var(0)};
    Var* l {k.local(f, "l", tk.SP)};
    Var* r {k.local(f, "r", tk.SP)};
    f->body =
        k.blk({k.iff(k.ne(k.pn(t), k.nul(tk.SP)),
                     k.blk({tree_unfold(k, tk, t, true), k.decl(l, k.leaf(k.pn(t), 1)), k.es(k.call(f, {k.pn(l)})),
                            tree_unfold(k, tk, t, true), k.decl(r, k.leaf(k.pn(t), 2)), k.es(k.call(f, {k.pn(r)})),
                            tree_unfold(k, tk, t, true), k.es(k.call(pk.frn, {k.pn(t)}))}))});
    k.done(f);
    return f;
}

// `void tree_both(struct tree *t, struct tree *u)`, the reproducer of P91 (c) (`P3_both_swapped.c`): the measure is the tree `t`, and the first call passes `u` and then `t->left`: not the tree the measure counts, while
// `t` is open.  `swapped`: `tree_both(u, t->left)` (Silicon reports the termination error at the call and the permission failure at the measure's line); otherwise `tree_both(t->left, u)` (verifies)
void partm_tree_both(Kit& k, bool swapped)
{
    const PartBKit pk {partb_kit(k)};
    const TreeKit& tk {pk.tk};
    SrcLoc dloc;
    Function* d {partm_tdispose(k, pk, "tree_dispose", dloc)};
    Function* f {k.fn("tree_both", k.vd, {{"t", tk.SP}, {"u", tk.SP}})};
    k.req(f, k.land(tinst(k, tk, k.F(f, 0), "t"), tinst(k, tk, k.F(f, 1), "u")));
    k.dec(f, tinst(k, tk, k.F(f, 0), "t"));
    const SrcLoc mloc {f->decreases_.front().loc};
    const Var* t {f->param_var(0)};
    const Var* u {f->param_var(1)};
    Var* l {k.local(f, "l", tk.SP)};
    Var* r {k.local(f, "r", tk.SP)};
    const Expr* first {k.call(f, {swapped ? k.pn(u) : k.pn(l), swapped ? k.pn(l) : k.pn(u)})};
    f->body = k.blk({k.iff(
        k.eq(k.pn(t), k.nul(tk.SP)), k.blk({k.es(k.call(d, {k.pn(u)}))}),
        k.blk({tree_unfold(k, tk, t, true), k.decl(l, k.leaf(k.pn(t), 1)), k.es(first), tree_unfold(k, tk, t, true),
               k.decl(r, k.leaf(k.pn(t), 2)), k.es(k.call(f, {k.pn(r), k.nul(tk.SP)})), tree_unfold(k, tk, t, true),
               k.es(k.call(pk.frn, {k.pn(t)}))}))});
    k.done(f);
    k.rows("termination", mloc, 2U);
    k.require_map("termination", partm_row_text);
    pb_has(k, "decreases PL_tree__0(p_t__0)", 2U, 2U);
    if (swapped)
    {
        k.fail("termination", first->loc, 1U, "", "may not terminate");
        k.fail("termination", mloc, 1U, "predicateinstance.no.access");
    }
}

// `void nodes_dispose(struct node *n)` (the loop of `listpc_nodes_dispose`): `while (n != NULL)` with the invariant the list over `n` and the measure the list instance; the loop's `decreases` line is `mloc`
void partm_loop_nodes_dispose(Kit& k)
{
    const LPbKit lk {lpb_kit(k)};
    Function* f {k.fn("nodes_dispose", k.vd, {{"n", lk.l.SP}})};
    k.req(f, pred_inst(k, lk.l.P, k.F(f, 0)));
    const Var* n {f->param_var(0)};
    Var* next {k.local(f, "next", lk.l.SP)};
    const Clause measure {k.cl(pred_inst(k, lk.l.P, k.pn(n)))};
    const Stmt* loop {k.whl(k.ne(k.pn(n), k.nul(lk.l.SP)), {k.cl(pred_inst(k, lk.l.P, k.pn(n)))}, {measure},
                            k.blk({ins_unfold(k, lk, n), k.decl(next, k.leaf(k.pn(n), 1)), ins_unfold(k, lk, n),
                                   k.es(k.call(lk.frn, {k.pn(n)})), k.asg(n, k.pn(next))}))};
    f->body = k.blk({loop});
    k.done(f);
    k.rows("termination", measure.loc, 2U);
    k.require_map("termination", partm_row_text);
    pb_has(k, "decreases PL_node__0(v_n__0)", 1U, 1U);
}

// the integer measures keep their one row: `void down(int n)` (requires n >= 0, decreases n, calls itself on n - 1) and `while (i < 3)` counting up (measure 3 - i)
void partm_integer_measures(Kit& k, bool loop)
{
    if (!loop)
    {
        Function* f {k.fn("down", k.vd, {{"n", k.i32}})};
        k.req(f, k.ge(k.F(f, 0), k.num(k.i32, "0")));
        k.dec(f, k.F(f, 0));
        f->body = k.blk({k.iff(k.gt(k.pv(f, 0), k.num(k.i32, "0")),
                               k.blk({k.es(k.call(f, {k.sub(k.pv(f, 0), k.num(k.i32, "1"))}))}))});
        k.done(f);
        k.rows("termination", f->decreases_.front().loc, 1U);
        return;
    }
    Function* f {k.fn("count", k.vd)};
    Var* i {k.local(f, "i", k.i32)};
    const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
    const Clause measure {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))};
    f->body = k.blk({k.decl(i, k.num(k.i32, "0")), k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(range)}, {measure},
                                                         k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
    k.done(f);
    k.rows("termination", measure.loc, 1U);
}

void define_part_m_cases()
{
    lc("partm_method_tree_both",
       "item 20: the method's `decreases` line of a recursion over a tree has two rows (termination.failed and predicateinstance.no.access), the text of the second, the `.vpr` unchanged; `tree_both(t->left, u)` verifies",
       [=](Kit& k)
       {
           partm_tree_both(k, false);
       });
    lc("partm_method_tree_both_swapped",
       "item 20, P91 (c): `tree_both(u, t->left)` with `t` open: the one `termination` error at the call and the permission failure at the measure's line (`predicateinstance.no.access`, reason insufficient.permission)",
       [=](Kit& k)
       {
           partm_tree_both(k, true);
       });
    lc("partm_method_tree_dispose", "item 20: a tree disposal's `decreases` line has the two rows (a must-verify)",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           SrcLoc mloc;
           partm_tdispose(k, pk, "tdispose", mloc);
           k.rows("termination", mloc, 2U);
           k.require_map("termination", partm_row_text);
           pb_has(k, "decreases PL_tree__0(p_t__0)", 1U, 1U);
       });
    lc("partm_loop_nodes_dispose",
       "item 20, the owner's answer Q-s1-1: a loop whose measure is the list instance has the two rows on its `decreases` line (no C program makes the second fail: the pin is a hand-made `.vpr`), a must-verify",
       [=](Kit& k)
       {
           partm_loop_nodes_dispose(k);
       });
    lc("partm_method_integer_measure_one_row", "item 20's twin: an integer measure on a method keeps its one row",
       [=](Kit& k)
       {
           partm_integer_measures(k, false);
       });
    lc("partm_loop_integer_measure_one_row", "item 20's twin: an integer measure on a loop keeps its one row",
       [=](Kit& k)
       {
           partm_integer_measures(k, true);
       });
}

} // namespace
