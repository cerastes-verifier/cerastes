// (included by selftest.cpp) M4.5f5 session 2, Part B (record 0073 items 5 and 10): recursion over a node.  A function in a recursion cycle takes an INSTANCE as its measure (`decreases P(p)` over the
// parameter's entry value; Silicon's termination check at each call into the cycle is the only check there is, so every shape but this one is refused by check_program or is an internal error of lowering), and
// an instance over the result (`ensures` `r == NULL || owns_block(r)`, keyed apart from every parameter).  `partb_*` `lc` cases run through Silicon; `rc` cases are check_program's refusals, `ru` cases the
// backstops of lowering (a program check_program refuses, lowered anyway).
namespace {

struct PartBKit
{
    TreeKit tk;
    Function* frn {nullptr}; // free of a tree node (the typed view of one node)
};

PartBKit partb_kit(Kit& k)
{
    PartBKit r;
    r.tk = tree_kit(k);
    r.frn = heap_free_view(k, k.st(r.tk.S));
    return r;
}

// the instance of the tree predicate over `arg`, spelled `name`
const Expr* tinst(Kit& k, const TreeKit& tk, const Expr* arg, const char* name)
{
    return pred_inst(k, tk.P, k.b.text(arg, name));
}

// `void <name>(struct tree *t)`, `requires` the tree `t` owns, no `ensures`, and (when `measure`) `decreases P(t)`
Function* tree_rec_fn(Kit& k, const TreeKit& tk, const std::string& name, bool measure = true)
{
    Function* f {k.fn(name, k.vd, {{"t", tk.SP}})};
    k.req(f, tinst(k, tk, k.F(f, 0), "t"));
    if (measure)
    {
        k.dec(f, tinst(k, tk, k.F(f, 0), "t"));
    }
    return f;
}

// the arm's `decreases` clause of the Viper text, and the termination note
void partb_measure_text(Kit& k, const std::string& callee, const char* noun_text, const char* verb)
{
    k.require_map("termination", "the recursion through this call to `" + callee + "` may not terminate: " + noun_text +
                                     " may not get " + verb);
}

void define_tree_recursion_cases()
{
    // ---- the programs the reader builds for a tree's recursion, through Silicon ----
    // `void tdispose(struct tree *t)`: if (t != NULL) { struct tree *l = t->left; tdispose(l); struct tree *r = t->right; tdispose(r); free(t); }  (item 10's measure, item 11's locals)
    lc("partb_tree_dispose",
       "a recursion over a tree: `decreases PL(t)` on the method over the parameter's entry value, each call on a local that took a subtree (item 11), the node freed after its subtrees",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           const TreeKit& tk {pk.tk};
           Function* f {tree_rec_fn(k, tk, "tdispose")};
           const Var* t {f->param_var(0)};
           Var* l {k.local(f, "l", tk.SP)};
           Var* r {k.local(f, "r", tk.SP)};
           f->body = k.blk(
               {k.iff(k.ne(k.pn(t), k.nul(tk.SP)),
                      k.blk({tree_unfold(k, tk, t, true), k.decl(l, k.leaf(k.pn(t), 1)), k.es(k.call(f, {k.pn(l)})),
                             tree_unfold(k, tk, t, true), k.decl(r, k.leaf(k.pn(t), 2)), k.es(k.call(f, {k.pn(r)})),
                             tree_unfold(k, tk, t, true), k.es(k.call(pk.frn, {k.pn(t)}))}))});
           k.done(f);
           pb_has(k, "decreases PL_tree__0(p_t__0)", 1U, 1U);
           pb_has(k, "decreases PL_tree__0(", 1U, 1U);
           partb_measure_text(k, "tdispose", "the tree `t` owns", "smaller");
       });
    // the same over a list: the noun and the verb of the text
    lc("partb_list_dispose",
       "a recursion over a list: `decreases PL(n)`, the call on a local that took `n->next`, the text says the list gets shorter",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {k.fn("ldispose", k.vd, {{"n", lk.l.SP}})};
           k.req(f, pred_inst(k, lk.l.P, k.b.text(k.F(f, 0), "n")));
           k.dec(f, pred_inst(k, lk.l.P, k.b.text(k.F(f, 0), "n")));
           const Var* n {f->param_var(0)};
           Var* next {k.local(f, "next", lk.l.SP)};
           f->body = k.blk(
               {k.iff(k.ne(k.pn(n), k.nul(lk.l.SP)),
                      k.blk({ins_unfold(k, lk, n), k.decl(next, k.leaf(k.pn(n), 1)), k.es(k.call(f, {k.pn(next)})),
                             ins_unfold(k, lk, n), k.es(k.call(lk.frn, {k.pn(n)}))}))});
           k.done(f);
           pb_has(k, "decreases PL_node__0(p_n__0)", 1U, 1U);
           partb_measure_text(k, "ldispose", "the list `n` owns", "shorter");
       });
    // `struct tree *leaf(int v)`: ensures the tree `r` owns and r != NULL: the instance over the result, the zero-spare form (nothing is held before the return but the new node)
    lc("partb_result_leaf",
       "an instance over the result: a new node with both links NULL handed back; the fold on demand at the return makes each link's empty instance, the leak row's exemption is the returned value",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           const TreeKit& tk {pk.tk};
           Function* f {k.fn("leaf", tk.SP, {{"v", k.i32}})};
           k.ens(f, tinst(k, tk, k.R(f), "r"));
           k.ens(f, k.ne(k.R(f), k.nul(tk.SP)));
           Var* n {k.local(f, "n", tk.SP)};
           f->body = k.blk({k.decl(n, k.call(tk.mn, {})),
                            k.iff(k.eq(k.pn(n), k.nul(tk.SP)), k.blk({k.es(k.call(tk.ab, {}))})),
                            k.lstore(k.pn(n), 1, k.nul(tk.SP)), k.lstore(k.pn(n), 2, k.nul(tk.SP)),
                            k.lstore(k.pn(n), 0, k.pv(f, 0)), k.ret(k.pn(n))});
           k.done(f);
           pb_has(k, "fold acc(PL_tree__0(null), write)", 2U, 2U);
           pb_has(k, "ensures acc(PL_tree__0(res), write)", 1U, 1U);
           // the leak row's exemption is the returned value
           pb_has(k, "forperm x: Ref [PL_tree__0(x)] :: (x == null) || (x == res)", 1U, 1U);
       });
    // `struct tree *insert(struct tree *t, int v)`: the recursion `t->left = insert(t->left, v)` as the reader writes it (item 11: a local took the argument, a local took the result, then the store)
    lc("partb_tree_insert",
       "insert: the tree in and out, `decreases PL(t)`, the recursive call on a local that took `t->left` and its result stored back; the fold on demand at the return hands the tree back",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           const TreeKit& tk {pk.tk};
           Function* f {k.fn("insert", tk.SP, {{"t", tk.SP}, {"v", k.i32}})};
           k.req(f, tinst(k, tk, k.F(f, 0), "t"));
           k.ens(f, tinst(k, tk, k.R(f), "r"));
           k.ens(f, k.ne(k.R(f), k.nul(tk.SP)));
           k.dec(f, tinst(k, tk, k.F(f, 0), "t"));
           const Var* t {f->param_var(0)};
           Var* n {k.local(f, "n", tk.SP)};
           Var* l {k.local(f, "l", tk.SP)};
           Var* nl {k.local(f, "nl", tk.SP)};
           f->body = k.blk({k.iff(k.eq(k.pn(t), k.nul(tk.SP)),
                                  k.blk({k.decl(n, k.call(tk.mn, {})),
                                         k.iff(k.eq(k.pn(n), k.nul(tk.SP)), k.blk({k.es(k.call(tk.ab, {}))})),
                                         k.lstore(k.pn(n), 1, k.nul(tk.SP)), k.lstore(k.pn(n), 2, k.nul(tk.SP)),
                                         k.lstore(k.pn(n), 0, k.pv(f, 1)), k.ret(k.pn(n))}),
                                  k.blk({tree_unfold(k, tk, t, true), k.decl(l, k.leaf(k.pn(t), 1)),
                                         k.decl(nl, k.call(f, {k.pn(l), k.pv(f, 1)})), tree_unfold(k, tk, t, true),
                                         k.lstore(k.pn(t), 1, k.pn(nl)), k.ret(k.pn(t))}))});
           k.done(f);
           pb_has(k, "decreases PL_tree__0(p_t__0)", 1U, 1U);
           partb_measure_text(k, "insert", "the tree `t` owns", "smaller");
       });
    // a caller that receives a tree from a function that returns one and hands it to the function that frees it: the unit comes from the postcondition, no row stands beside the call
    lc("partb_result_unit_at_a_call",
       "`t = leaf(3); tdispose(t);`: the call that receives the tree stands alone, its unit comes from the postcondition, and the next call consumes it",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           const TreeKit& tk {pk.tk};
           Function* mk {k.fn("leaf", tk.SP, {{"v", k.i32}})};
           k.ens(mk, tinst(k, tk, k.R(mk), "r"));
           k.ens(mk, k.ne(k.R(mk), k.nul(tk.SP)));
           Var* n {k.local(mk, "n", tk.SP)};
           mk->body = k.blk({k.decl(n, k.call(tk.mn, {})),
                             k.iff(k.eq(k.pn(n), k.nul(tk.SP)), k.blk({k.es(k.call(tk.ab, {}))})),
                             k.lstore(k.pn(n), 1, k.nul(tk.SP)), k.lstore(k.pn(n), 2, k.nul(tk.SP)),
                             k.lstore(k.pn(n), 0, k.pv(mk, 0)), k.ret(k.pn(n))});
           k.done(mk);
           Function* d {tree_rec_fn(k, tk, "tdispose")};
           const Var* t {d->param_var(0)};
           Var* l {k.local(d, "l", tk.SP)};
           Var* r {k.local(d, "r", tk.SP)};
           d->body = k.blk(
               {k.iff(k.ne(k.pn(t), k.nul(tk.SP)),
                      k.blk({tree_unfold(k, tk, t, true), k.decl(l, k.leaf(k.pn(t), 1)), k.es(k.call(d, {k.pn(l)})),
                             tree_unfold(k, tk, t, true), k.decl(r, k.leaf(k.pn(t), 2)), k.es(k.call(d, {k.pn(r)})),
                             tree_unfold(k, tk, t, true), k.es(k.call(pk.frn, {k.pn(t)}))}))});
           k.done(d);
           Function* use {k.fn("use", k.vd)};
           Var* u {k.local(use, "u", tk.SP)};
           use->body = k.blk({k.decl(u, k.call(mk, {k.num(k.i32, "3")})), k.es(k.call(d, {k.pn(u)}))});
           k.done(use);
       });
    // two functions that dispose of a tree by calling each other on the subtrees: one cycle, both measures instances
    lc("partb_mutual_recursion",
       "`a_dispose` and `b_dispose` call each other on the two subtrees: a cycle of two functions, each with its instance measure over its own parameter",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           const TreeKit& tk {pk.tk};
           Function* a {tree_rec_fn(k, tk, "a_dispose")};
           Function* b {tree_rec_fn(k, tk, "b_dispose")};
           for (Function* f : {a, b})
           {
               Function* other {f == a ? b : a};
               const Var* t {f->param_var(0)};
               Var* l {k.local(f, "l", tk.SP)};
               Var* r {k.local(f, "r", tk.SP)};
               f->body = k.blk({k.iff(
                   k.ne(k.pn(t), k.nul(tk.SP)),
                   k.blk({tree_unfold(k, tk, t, true), k.decl(l, k.leaf(k.pn(t), 1)), k.es(k.call(other, {k.pn(l)})),
                          tree_unfold(k, tk, t, true), k.decl(r, k.leaf(k.pn(t), 2)), k.es(k.call(other, {k.pn(r)})),
                          tree_unfold(k, tk, t, true), k.es(k.call(pk.frn, {k.pn(t)}))}))});
           }
           k.done(a);
           k.done(b);
           pb_has(k, "decreases PL_tree__0(p_t__0)", 2U, 2U);
           partb_measure_text(k, "b_dispose", "the tree `t` owns", "smaller");
       });
    // ---- the result's unit at a return (item 5), must-fail twins: each row of the return is one report ----
    lc("partb_result_drops_the_input",
       "`return NULL;` from a function that owns the tree `t` and promises one over the result: the empty tree is held, the tree `t` owns is not handed back: one `leak` at the return",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           const TreeKit& tk {pk.tk};
           Function* f {k.fn("drop", tk.SP, {{"t", tk.SP}})};
           k.req(f, tinst(k, tk, k.F(f, 0), "t"));
           k.ens(f, tinst(k, tk, k.R(f), "r"));
           const Stmt* ret {k.ret(k.nul(tk.SP))};
           f->body = k.blk({ret});
           k.done(f);
           k.fail_only("leak", f->end_loc, 2U, 1U);
       });
    lc("partb_result_unwritten_member",
       "a new node whose `x` was never written, returned as the tree `r` owns: every cell has a value is one of the fold on demand's rows, it fails at the return, the one report",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           const TreeKit& tk {pk.tk};
           Function* f {k.fn("half", tk.SP, {{"v", k.i32}})};
           k.ens(f, tinst(k, tk, k.R(f), "r"));
           Var* n {k.local(f, "n", tk.SP)};
           const Stmt* ret {k.ret(k.pn(n))};
           f->body = k.blk({k.decl(n, k.call(tk.mn, {})),
                            k.iff(k.eq(k.pn(n), k.nul(tk.SP)), k.blk({k.es(k.call(tk.ab, {}))})),
                            k.lstore(k.pn(n), 1, k.nul(tk.SP)), k.lstore(k.pn(n), 2, k.nul(tk.SP)), ret});
           k.done(f);
           k.fail_only("uninitialized", ret->loc, 3U, 0U);
       });
    lc("partb_result_leaks_the_other",
       "two trees held, one handed back: the leak row's exemption is the returned value only, so the other is the one `leak` at the end",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           const TreeKit& tk {pk.tk};
           Function* f {k.fn("pick", tk.SP, {{"a", tk.SP}, {"b", tk.SP}})};
           k.req(f, tinst(k, tk, k.F(f, 0), "a"));
           k.req(f, tinst(k, tk, k.F(f, 1), "b"));
           k.ens(f, tinst(k, tk, k.R(f), "r"));
           f->body = k.blk({k.ret(k.pn(f->param_var(0)))});
           k.done(f);
           k.fail_only("leak", f->end_loc, 2U, 1U);
       });

    // ---- the termination check is Silicon's, at each call: a call that does not descend is the one error ----
    lc("partb_dispose_on_itself_fails",
       "`tdispose(t)` called on the parameter itself: the recursion does not get smaller, the one `termination` error at the call",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           const TreeKit& tk {pk.tk};
           Function* f {tree_rec_fn(k, tk, "tdispose")};
           const Var* t {f->param_var(0)};
           const Expr* call {k.call(f, {k.pn(t)})};
           f->body = k.blk({k.es(call)});
           k.done(f);
           k.fail("termination", call->loc, 1U, "", "may not terminate");
           partb_measure_text(k, "tdispose", "the tree `t` owns", "smaller");
       });
    lc("partb_dispose_on_a_fresh_node_fails",
       "`tdispose(n)` on a node the function just made: not a subtree of `t`, the one `termination` error at the call",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           const TreeKit& tk {pk.tk};
           Function* f {tree_rec_fn(k, tk, "tdispose")};
           const Var* t {f->param_var(0)};
           Var* n {k.local(f, "n", tk.SP)};
           Var* l {k.local(f, "l", tk.SP)};
           Var* r {k.local(f, "r", tk.SP)};
           const Expr* call {k.call(f, {k.pn(n)})};
           // the node `n` is made and handed to the recursion (the error), then `t` is disposed of as `partb_tree_dispose` does (the rest verifies)
           f->body = k.blk(
               {k.decl(n, k.call(tk.mn, {})), k.iff(k.eq(k.pn(n), k.nul(tk.SP)), k.blk({k.es(k.call(tk.ab, {}))})),
                k.lstore(k.pn(n), 1, k.nul(tk.SP)), k.lstore(k.pn(n), 2, k.nul(tk.SP)),
                k.lstore(k.pn(n), 0, k.num(k.i32, "0")), k.es(call),
                k.iff(k.ne(k.pn(t), k.nul(tk.SP)),
                      k.blk({tree_unfold(k, tk, t, true), k.decl(l, k.leaf(k.pn(t), 1)), k.es(k.call(f, {k.pn(l)})),
                             tree_unfold(k, tk, t, true), k.decl(r, k.leaf(k.pn(t), 2)), k.es(k.call(f, {k.pn(r)})),
                             tree_unfold(k, tk, t, true), k.es(k.call(pk.frn, {k.pn(t)}))}))});
           k.done(f);
           k.fail("termination", call->loc, 1U, "", "may not terminate");
       });
}

// ---- check_program's refusals of a measure that is an instance (record 0073 item 10) ----

// a recursion over a tree whose measure clauses the test chooses: `f(t)` requires the tree `t` owns (when `held`), calls itself on `t` (a self-call: the function is in a cycle)
Function* partb_rec(Kit& k, const PartBKit& pk, const std::string& name, bool held = true)
{
    Function* f {k.fn(name, k.vd, {{"t", pk.tk.SP}})};
    if (held)
    {
        k.req(f, tinst(k, pk.tk, k.F(f, 0), "t"));
    }
    f->body = k.blk({k.es(k.call(f, {k.pn(f->param_var(0))}))});
    return f;
}

void define_tree_recursion_check_cases()
{
    rc("partb_measure_not_in_a_cycle", "which is in no recursion cycle",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           Function* f {k.fn("walk", k.vd, {{"t", pk.tk.SP}})};
           k.req(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.dec(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           f->body = k.blk({});
           k.done(f);
       });
    rc("partb_measure_beside_an_integer", "beside another component",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           Function* f {partb_rec(k, pk, "f")};
           k.dec(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.dec(f, k.num(k.i32, "3"));
           k.done(f);
       });
    rc("partb_measure_an_integer_before_an_instance", "beside another component",
       [=](Kit& k)
       {
           // the integer FIRST, the instance second: the instance is judged where it stands, not only when it is the front component
           const PartBKit pk {partb_kit(k)};
           Function* f {partb_rec(k, pk, "f")};
           k.dec(f, k.num(k.i32, "3"));
           k.dec(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.done(f);
       });
    rc("partb_measure_two_instances", "beside another component",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           Function* f {partb_rec(k, pk, "f")};
           k.dec(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.dec(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.done(f);
       });
    rc("partb_measure_requires_does_not_hold", "whose instance the `requires` does not hold",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           Function* f {partb_rec(k, pk, "f", false)};
           k.dec(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.done(f);
       });
    rc("partb_measure_held_only_by_the_ensures", "whose instance the `requires` does not hold",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           Function* f {partb_rec(k, pk, "f", false)};
           k.ens(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.dec(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.done(f);
       });
    rc("partb_measure_over_a_local", "not a pointer parameter",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           Function* f {partb_rec(k, pk, "f")};
           Var* l {k.local(f, "l", pk.tk.SP)};
           k.dec(f, tinst(k, pk.tk, k.pn(l), "l"));
           k.done(f);
       });
    rc("partb_measure_over_the_result", "not a pointer parameter",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           Function* f {partb_rec(k, pk, "f")};
           k.dec(f, tinst(k, pk.tk, k.R(f), "r"));
           k.done(f);
       });
    rc("partb_measure_of_a_user_predicate", "no node predicate's",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           StructType* C {k.strukt("cell", {{"x", k.i32}})};
           Function* cp {pred_make(k, "cell", k.ptr(k.st(C)))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.st(C))}})};
           k.req(f, pred_inst(k, cp, k.b.text(k.F(f, 0), "c")));
           k.dec(f, pred_inst(k, cp, k.b.text(k.F(f, 0), "c")));
           f->body = k.blk({k.es(k.call(f, {k.pn(f->param_var(0))}))});
           k.done(f);
           (void)pk;
       });
    rc("partb_measure_on_a_function_with_no_body", "which is not a function with a statement body",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           Function* f {k.fn("g", k.vd, {{"t", pk.tk.SP}})};
           k.req(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.dec(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.trusted(f);
           k.done(f);
       });
    rc("partb_measure_mixed_cycle", "whose measure is not an instance of a node predicate",
       [=](Kit& k)
       {
           // f (an instance measure) and g (an integer one) call each other: a cycle that mixes kinds
           const PartBKit pk {partb_kit(k)};
           Function* f {k.fn("f", k.vd, {{"t", pk.tk.SP}})};
           Function* g {k.fn("g", k.vd, {{"t", pk.tk.SP}})};
           k.req(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.dec(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.req(g, tinst(k, pk.tk, k.F(g, 0), "t"));
           k.dec(g, k.num(k.i32, "1"));
           f->body = k.blk({k.es(k.call(g, {k.pn(f->param_var(0))}))});
           g->body = k.blk({k.es(k.call(f, {k.pn(g->param_var(0))}))});
           k.done(f);
           k.done(g);
       });
    // an instance over the result is keyed apart from parameter 0's: one over each is fine (the two are two keys), two over the result are the error
    lc("partb_result_and_parameter_keys",
       "an instance over parameter 0 in the `requires` and one over the result in the `ensures`: two keys, accepted",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           const TreeKit& tk {pk.tk};
           Function* f {k.fn("same", tk.SP, {{"t", tk.SP}})};
           k.req(f, tinst(k, tk, k.F(f, 0), "t"));
           k.ens(f, tinst(k, tk, k.R(f), "r"));
           f->body = k.blk({k.ret(k.pn(f->param_var(0)))});
           k.done(f);
       });
    rc("partb_two_instances_over_the_result", "the argument of two instances in one clause list",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           const TreeKit& tk {pk.tk};
           Function* f {k.fn("same", tk.SP, {{"t", tk.SP}})};
           k.req(f, tinst(k, tk, k.F(f, 0), "t"));
           k.ens(f, tinst(k, tk, k.R(f), "r"));
           k.ens(f, k.land(tinst(k, tk, k.R(f), "r"), k.yes()));
           f->body = k.blk({k.ret(k.pn(f->param_var(0)))});
           k.done(f);
       });
    rc("partb_instance_over_the_result_in_a_requires", "the argument of an instance in a contract is neither",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           const TreeKit& tk {pk.tk};
           Function* f {k.fn("bad", tk.SP, {{"t", tk.SP}})};
           k.req(f, tinst(k, tk, k.R(f), "r"));
           f->body = k.blk({k.ret(k.pn(f->param_var(0)))});
           k.done(f);
       });

    // ---- the backstops of lowering: a program check_program refuses, lowered anyway, is an internal error and never a clause ----
    ru("partb_lower_measure_in_no_cycle", "is an instance on a function in no recursion cycle",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           Function* f {k.fn("walk", k.vd, {{"t", pk.tk.SP}})};
           k.req(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.dec(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           f->body = k.blk({});
           k.done(f);
       });
    ru("partb_lower_measure_beside_an_integer", "is an instance that is not alone (record",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           Function* f {partb_rec(k, pk, "f")};
           k.dec(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.dec(f, k.num(k.i32, "3"));
           k.done(f);
       });
    ru("partb_lower_an_integer_before_an_instance", "is an instance that is not alone (record",
       [=](Kit& k)
       {
           // `decreases_` = [3, P(t)]: the method's header arm judges the instance clause wherever it stands (the at-call arms read the front clause, an integer, and take the integer path: the caller's own measure
           // holds an instance, so that path ends in the mixed-kind arm; no program with such a function lowers without an internal error)
           const PartBKit pk {partb_kit(k)};
           Function* f {partb_rec(k, pk, "f")};
           k.dec(f, k.num(k.i32, "3"));
           k.dec(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.done(f);
       });
    ru("partb_lower_measure_over_a_local", "not a parameter's entry value",
       [=](Kit& k)
       {
           const PartBKit pk {partb_kit(k)};
           Function* f {partb_rec(k, pk, "f")};
           Var* l {k.local(f, "l", pk.tk.SP)};
           k.dec(f, tinst(k, pk.tk, k.pn(l), "l"));
           k.done(f);
       });
    ru("partb_lower_measure_of_a_user_predicate", "is an instance of something that is no node predicate's (record",
       [=](Kit& k)
       {
           StructType* C {k.strukt("cell", {{"x", k.i32}})};
           Function* cp {pred_make(k, "cell", k.ptr(k.st(C)))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.st(C))}})};
           k.req(f, pred_inst(k, cp, k.b.text(k.F(f, 0), "c")));
           k.dec(f, pred_inst(k, cp, k.b.text(k.F(f, 0), "c")));
           f->body = k.blk({k.es(k.call(f, {k.pn(f->param_var(0))}))});
           k.done(f);
       });
    ru("partb_lower_fixed_point_before_the_call",
       "a fixed point precedes a recursive call whose measure is an instance",
       [=](Kit& k)
       {
           // `return cnt(t) + cnt(t);`: the second call comes after the first, which the explicit row would have to guard: there is none for an instance measure
           const PartBKit pk {partb_kit(k)};
           Function* f {k.fn("cnt", k.i32, {{"t", pk.tk.SP}})};
           k.req(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.ens(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.dec(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           const Var* t {f->param_var(0)};
           f->body = k.blk({k.ret(k.add(k.call(f, {k.pn(t)}), k.call(f, {k.pn(t)})))});
           k.done(f);
       });
    // f (an instance measure) and g (an integer one) call each other: the call from g into f is the arm "the caller's measure is not an instance", the call from f into g the arm "the callee's measure is an
    // integer one"; one program, each arm's own needle
    const auto mixed_cycle = [](Kit& k)
    {
        const PartBKit pk {partb_kit(k)};
        Function* f {k.fn("f", k.vd, {{"t", pk.tk.SP}})};
        Function* g {k.fn("g", k.vd, {{"t", pk.tk.SP}})};
        k.req(f, tinst(k, pk.tk, k.F(f, 0), "t"));
        k.dec(f, tinst(k, pk.tk, k.F(f, 0), "t"));
        k.req(g, tinst(k, pk.tk, k.F(g, 0), "t"));
        k.dec(g, k.num(k.i32, "1"));
        f->body = k.blk({k.es(k.call(g, {k.pn(f->param_var(0))}))});
        g->body = k.blk({k.es(k.call(f, {k.pn(g->param_var(0))}))});
        k.done(f);
        k.done(g);
    };
    ru("partb_lower_call_into_an_instance_measure_from_an_integer", "while the caller's measure is not an instance",
       mixed_cycle);
    ru("partb_lower_call_from_an_instance_measure_into_an_integer",
       "whose measure is an instance, into a recursion cycle", mixed_cycle);
    rh("partb_lower_call_in_a_cycle_to_a_function_with_no_measure", "which has no termination measure",
       [=](Kit& k)
       {
           // f and g call each other and neither has a measure: the reader's missing-measure rule makes this unreachable; lowering fails closed
           const PartBKit pk {partb_kit(k)};
           Function* f {k.fn("f", k.vd, {{"t", pk.tk.SP}})};
           Function* g {k.fn("g", k.vd, {{"t", pk.tk.SP}})};
           f->body = k.blk({k.es(k.call(g, {k.pn(f->param_var(0))}))});
           g->body = k.blk({k.es(k.call(f, {k.pn(g->param_var(0))}))});
           k.done(f);
           k.done(g);
       });
    ru("partb_lower_call_to_a_measure_that_is_not_alone", "is an instance that is not alone, at a call",
       [=](Kit& k)
       {
           // `f` has two measure components, the instance first; `g`, in no cycle with it, calls it
           const PartBKit pk {partb_kit(k)};
           Function* f {k.fn("f", k.vd, {{"t", pk.tk.SP}})};
           k.req(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.dec(f, tinst(k, pk.tk, k.F(f, 0), "t"));
           k.dec(f, k.num(k.i32, "3"));
           f->body = k.blk({});
           k.done(f);
           Function* g {k.fn("g", k.vd, {{"t", pk.tk.SP}})};
           k.req(g, tinst(k, pk.tk, k.F(g, 0), "t"));
           g->body = k.blk({k.es(k.call(f, {k.pn(g->param_var(0))}))});
           k.done(g);
       });
    ru("partb_lower_call_to_a_measure_of_a_user_predicate", "no node predicate's, or has no argument, at a call",
       [=](Kit& k)
       {
           StructType* C {k.strukt("cell", {{"x", k.i32}})};
           Function* cp {pred_make(k, "cell", k.ptr(k.st(C)))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.st(C))}})};
           k.req(f, pred_inst(k, cp, k.b.text(k.F(f, 0), "c")));
           k.dec(f, pred_inst(k, cp, k.b.text(k.F(f, 0), "c")));
           f->body = k.blk({});
           k.done(f);
           Function* g {k.fn("g", k.vd, {{"c", k.ptr(k.st(C))}})};
           k.req(g, pred_inst(k, cp, k.b.text(k.F(g, 0), "c")));
           g->body = k.blk({k.es(k.call(f, {k.pn(g->param_var(0))}))});
           k.done(g);
       });
}

} // namespace
