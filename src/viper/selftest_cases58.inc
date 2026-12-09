// (included by selftest.cpp) M4.5f5 session 2, Part L (record 0073 items 13 to 15): the loops.  `partl13_*`: an ORDINARY loop that loads the link leaf of a `requires` block site carries a liveness-only place
// for it (no token, no cell, no instance: the instance stays in the frame); `partl14_*`: a hand-over by block site inside a loop; `partl15_*`: the call row's text.  `lc` cases run through Silicon; `rc` cases are
// check_program's refusals, `ru` cases the backstops of lowering.
namespace {

// `0 <= i && i <= 3`
const Expr* partl_range(Kit& k, const Var* i)
{
    return k.land(k.le(k.num(k.i32, "0"), k.pn(i)), k.le(k.pn(i), k.num(k.i32, "3")));
}

// the kit of a holder of a node: `struct stack { struct node *head [[owning]]; [struct node *tail [[owning]];] }` over a list node (or `struct stack { struct tree *head [[owning]]; }` over a tree node), the node predicate,
// free of a node, abort
struct PlKit
{
    StructType* S {nullptr};
    Function* P {nullptr};
    Type SP;
    StructType* T {nullptr};
    Type TP;
    Function* frn {nullptr};
    Function* ab {nullptr};
    size_t leaves {1U};
};

PlKit partl_kit(Kit& k, bool tree, size_t leaves)
{
    PlKit r;
    r.S = tree ? tree_node_struct(k) : list_node(k);
    r.P = tree ? tree_pred(k, r.S) : list_pred(k, r.S);
    r.SP = k.ptr(k.st(r.S));
    std::vector<Kit::P> members {{"head", r.SP}};
    if (leaves > 1U)
    {
        members.push_back({"tail", r.SP});
    }
    r.T = k.strukt("stack", members);
    for (StructMember& m : r.T->members)
    {
        m.owning = true;
    }
    r.TP = k.ptr(k.st(r.T));
    r.frn = heap_free_view(k, k.st(r.S));
    r.ab = k.abort_fn();
    r.leaves = leaves;
    return r;
}

// `void <name>(struct stack *s)`, its `requires` and (when `ens`) its `ensures`: `owns_block(s)` and the node instance over each leaf `s->head`, `s->tail`
Function* partl_holder_fn(Kit& k, const PlKit& pk, const std::string& name, bool ens = true)
{
    Function* f {k.fn(name, k.vd, {{"s", pk.TP}})};
    auto clause = [&]()
    {
        const Expr* c {k.b.atom(AtomKind::OwnsBlock, k.F(f, 0), -1, k.at())};
        for (size_t m {0U}; m < pk.leaves; ++m)
        {
            c = k.land(c, pred_inst(k, pk.P,
                                    k.b.text(k.deref(k.mem(k.F(f, 0), static_cast<int>(m))),
                                             m == 0U ? "s->head" : "s->tail")));
        }
        return c;
    };
    k.req(f, clause());
    if (ens)
    {
        k.ens(f, clause());
    }
    return f;
}

// modes of `partl13_program`: `void touch_head(struct stack *s)` (`requires` and `ensures` the stack's site and its list) with `n = s->head;` (modes 3 and 4 only) and `while (i < 3) { <body> i = i + 1; }`
// 0 `h = s->head` declared in the body, and nothing else (the loop loads the leaf)
// (1 and 2 are not used: a loop that frees the head or stores into it writes the leaf's field, and the load's `lifetime` row fails besides)
// 3 `n = s->head` before the loop, `if (n == NULL) { }` in it (the loop does not load the leaf)
// 4 `n = s->head` before the loop, `h = s->head; if (h == n) { }` in it (the loop loads the leaf and uses the copy: one reference)
// 5 `h = s->tail` of a holder with TWO link leaves (`head` and `tail`): the listed limit, no place
// 6 nothing but `i = i + 1` (the loop never reads the leaf)
// 7 `h = s->head` over a TREE holder
// 9 NESTED: an outer loop whose body loads `h = s->head` and holds an inner loop that loads it too (the outer loop's place only; the inner one gets none and its load fails `lifetime`)
// 10 NESTED: an outer loop that loads `h = s->head` around an inner loop that does not read the leaf (the outer loop keeps its place; the inner one has none)
// 11 NESTED (item 3): ONLY the inner loop loads `h2 = s->head` (the outer loop's body holds nothing but the inner loop)
// 12 NESTED, three levels (item 3): every level loads `s->head` (the outer `h`, the middle `h2`, the innermost `h3`)
// 8 `h = s->head; if (h != NULL) { x = h->x; }` with no inserted unfold (the reader would insert one and make the loop a predicate loop; here the loop reads the node's content: the place holds the liveness cell only)
SrcLoc partl13_program(Kit& k, int mode)
{
    const PlKit pk {partl_kit(k, mode == 7, mode == 5 ? 2U : 1U)};
    SrcLoc where;
    Function* f {partl_holder_fn(k, pk, "touch_head")};
    const Var* s {f->param_var(0)};
    Var* i {k.local(f, "i", k.i32)};
    Var* h {k.local(f, "h", pk.SP)};
    Var* n {k.local(f, "n", pk.SP)};
    Var* x {k.local(f, "x", k.i32)};
    std::vector<const Stmt*> before {k.decl(i, k.num(k.i32, "0"))};
    std::vector<const Stmt*> body;
    if (mode == 3 || mode == 4)
    {
        before.push_back(k.decl(n, k.leaf(k.pn(s), 0)));
    }
    if (mode == 0 || mode == 4 || mode == 7 || mode == 8 || mode == 9 || mode == 10 || mode == 12)
    {
        body.push_back(k.decl(h, k.leaf(k.pn(s), 0)));
    }
    if (mode == 5)
    {
        const Expr* read {k.leaf(k.pn(s), 1)};
        body.push_back(k.decl(h, read));
        where = read->loc;
    }
    if (mode == 8)
    {
        const Expr* read {k.leaf(k.pn(h), 0)};
        body.push_back(k.iff(k.ne(k.pn(h), k.nul(pk.SP)), k.blk({k.decl(x, read)})));
        where = read->loc;
    }
    if (mode == 3)
    {
        const Expr* use {k.pn(n)};
        body.push_back(k.iff(k.eq(use, k.nul(pk.SP)), k.blk({})));
        where = use->loc;
    }
    if (mode == 4)
    {
        body.push_back(k.iff(k.eq(k.pn(h), k.pn(n)), k.blk({})));
    }
    if (mode == 9 || mode == 10 || mode == 11 || mode == 12)
    {
        Var* j {k.local(f, "j", k.i32)};
        Var* h2 {k.local(f, "h2", pk.SP)};
        std::vector<const Stmt*> inner_body;
        if (mode == 9 || mode == 11 || mode == 12)
        {
            const Expr* read {k.leaf(k.pn(s), 0)};
            inner_body.push_back(k.decl(h2, read));
            where = read->loc;
        }
        if (mode == 12)
        {
            // a third level: the innermost loop (id 2) loads the leaf too
            Var* l {k.local(f, "l", k.i32)};
            Var* h3 {k.local(f, "h3", pk.SP)};
            const Expr* read {k.leaf(k.pn(s), 0)};
            const Stmt* innermost {whl_id(k, 2, k.lt(k.v(l), k.num(k.i32, "3")), {k.cl(partl_range(k, l))},
                                          {k.cl(k.sub(k.num(k.i32, "3"), k.v(l)))},
                                          k.blk({k.decl(h3, read), k.asg(l, k.add(k.v(l), k.num(k.i32, "1")))}))};
            inner_body.push_back(k.decl(l, k.num(k.i32, "0")));
            inner_body.push_back(innermost);
            where = read->loc;
        }
        inner_body.push_back(k.asg(j, k.add(k.v(j), k.num(k.i32, "1"))));
        const Stmt* inner {whl_id(k, 1, k.lt(k.v(j), k.num(k.i32, "3")), {k.cl(partl_range(k, j))},
                                  {k.cl(k.sub(k.num(k.i32, "3"), k.v(j)))}, k.blk(inner_body))};
        body.push_back(k.decl(j, k.num(k.i32, "0")));
        body.push_back(inner);
    }
    body.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
    const Stmt* loop {k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(partl_range(k, i))},
                            {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blk(body))};
    before.push_back(loop);
    f->body = k.blk(before);
    k.done(f);
    return where;
}

// `stack_dispose` (a predicate loop over `n = s->head`, as `listpc_stack_dispose`) whose body also loads `s->head` (item 13 never gives a predicate loop a place; the pointer variable `s` is no holder of the loop)
void partl13_predicate_loop_program(Kit& k, bool nested = false)
{
    const PlKit pk {partl_kit(k, false, 1U)};
    Function* f {partl_holder_fn(k, pk, "stack_dispose", false)};
    const Var* s {f->param_var(0)};
    Var* n {k.local(f, "n", pk.SP)};
    Var* next {k.local(f, "next", pk.SP)};
    Var* h {k.local(f, "h", pk.SP)};
    // `nested`: the load of `s->head` stands in an ordinary loop inside the predicate loop's body (item 3: an enclosing predicate loop gives no place; check_program refuses `s` in a predicate loop at any depth)
    std::vector<const Stmt*> load {k.decl(h, k.leaf(k.pn(s), 0))};
    if (nested)
    {
        Var* j {k.local(f, "j", k.i32)};
        load = {k.decl(j, k.num(k.i32, "0")),
                whl_id(k, 1, k.lt(k.v(j), k.num(k.i32, "3")), {k.cl(partl_range(k, j))},
                       {k.cl(k.sub(k.num(k.i32, "3"), k.v(j)))},
                       k.blk({k.decl(h, k.leaf(k.pn(s), 0)), k.asg(j, k.add(k.v(j), k.num(k.i32, "1")))}))};
    }
    std::vector<const Stmt*> pbody {k.b.unfold_stmt(pred_inst(k, pk.P, k.pn(n)), k.at(), true),
                                    k.decl(next, k.leaf(k.pn(n), 1))};
    pbody.insert(pbody.end(), load.begin(), load.end());
    pbody.push_back(k.b.unfold_stmt(pred_inst(k, pk.P, k.pn(n)), k.at(), true));
    pbody.push_back(k.es(k.call(pk.frn, {k.pn(n)})));
    pbody.push_back(k.asg(n, k.pn(next)));
    const Stmt* loop {k.whl(k.ne(k.pn(n), k.nul(pk.SP)), {k.cl(pred_inst(k, pk.P, k.pn(n)))},
                            {k.cl(pred_inst(k, pk.P, k.pn(n)))}, k.blk(pbody))};
    f->body = k.blk({k.decl(n, k.leaf(k.pn(s), 0)), loop});
    k.done(f);
}

// item 14: `detach_all(n)`: `while (n != NULL) { next = n->next; [n->next = NULL;] node_free(n); n = next; }` over a list the function owns, the loop holds `n` and hands it to `node_free` by its block site
// (`requires owns_block(n) && list(n->next)`; `node_free` hands the tail to `nodes_dispose` and frees the node).  Modes: 0 detaches first (the call's fold over the null leaf makes its own empty instance first);
// 1 forgets to detach (the tail is still attached: the node's list is one the loop does not carry on); 2 `g()`: a loop that creates a stack per iteration and hands it to nobody (a leak at the back edge)
SrcLoc partl14_program(Kit& k, int mode)
{
    const LPbKit lk {lpb_kit(k)};
    SrcLoc where;
    if (mode == 2)
    {
        Function* g {k.fn("g", k.vd)};
        Var* i {k.local(g, "i", k.i32)};
        Var* v {k.local(g, "v", lk.l.TP)};
        const Stmt* body {k.blkc({k.decl(v, k.call(lk.l.ms, {})), not_null(k, lk.l, v, lk.l.TP),
                                  k.lstore(k.pn(v), 0, k.nul(lk.l.SP)), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))})};
        const Stmt* loop {k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(partl_range(k, i))},
                                {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, body)};
        g->body = k.blk({k.decl(i, k.num(k.i32, "0")), loop});
        k.done(g);
        return body->end_loc;
    }
    Function* dispose {node_fn(k, lk, "nodes_dispose", true, false, false)};
    {
        const Var* n {dispose->param_var(0)};
        Var* next {k.local(dispose, "next", lk.l.SP)};
        const Stmt* loop {k.whl(k.ne(k.pn(n), k.nul(lk.l.SP)), {k.cl(pred_inst(k, lk.l.P, k.pn(n)))},
                                {k.cl(pred_inst(k, lk.l.P, k.pn(n)))},
                                k.blk({ins_unfold(k, lk, n), k.decl(next, k.leaf(k.pn(n), 1)), ins_unfold(k, lk, n),
                                       k.es(k.call(lk.frn, {k.pn(n)})), k.asg(n, k.pn(next))}))};
        dispose->body = k.blk({loop});
        k.done(dispose);
    }
    Function* node_free {k.fn("node_free", k.vd, {{"n", lk.l.SP}})};
    {
        k.req(node_free, k.land(k.b.atom(AtomKind::OwnsBlock, k.F(node_free, 0), -1, k.at()),
                                pred_inst(k, lk.l.P, k.b.text(k.deref(k.mem(k.F(node_free, 0), 1)), "n->next"))));
        const Var* n {node_free->param_var(0)};
        Var* next {k.local(node_free, "next", lk.l.SP)};
        node_free->body = k.blk(
            {k.decl(next, k.leaf(k.pn(n), 1)), k.es(k.call(dispose, {k.pn(next)})), k.es(k.call(lk.frn, {k.pn(n)}))});
        k.done(node_free);
    }
    Function* f {node_fn(k, lk, "detach_all", true, false, false)};
    const Var* n {f->param_var(0)};
    Var* next {k.local(f, "next", lk.l.SP)};
    std::vector<const Stmt*> body {ins_unfold(k, lk, n), k.decl(next, k.leaf(k.pn(n), 1)), ins_unfold(k, lk, n)};
    if (mode == 0)
    {
        body.push_back(k.lstore(k.pn(n), 1, k.nul(lk.l.SP)));
    }
    body.push_back(k.es(k.call(node_free, {k.pn(n)})));
    const Expr* tail {k.pn(next)};
    body.push_back(k.asg(n, tail));
    where = tail->loc;
    f->body = k.blk({k.whl(k.ne(k.pn(n), k.nul(lk.l.SP)), {k.cl(pred_inst(k, lk.l.P, k.pn(n)))},
                           {k.cl(pred_inst(k, lk.l.P, k.pn(n)))}, k.blk(body))});
    k.done(f);
    return where;
}

void define_part_l_cases()
{
    // ---- item 15: the fold on demand's block row at a call, in the form of the loop's rows ----
    lc("partl15_call_row_text_list",
       "record 0073 item 15: the call's block row says what the callee needs and that cerastes folds one node back on demand (the list noun)",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* consume {node_fn(k, lk, "consume", true, false, true)};
           consume->body = k.blk({});
           k.done(consume);
           Function* caller {node_fn(k, lk, "caller", true, false, true)};
           caller->body = k.blk({k.es(k.call(consume, {k.pn(caller->param_var(0))}))});
           k.done(caller);
           k.require_map(
               "permission",
               "calls `consume` without owning the whole allocation `n` points to: `consume` needs the list `n` owns, and cerastes folds one node back on demand");
       });
    lc("partl15_call_row_text_tree", "item 15 over a tree: the same row with the tree noun",
       [=](Kit& k)
       {
           const TreeKit tk {tree_kit(k)};
           Function* consume {tree_fn(k, tk, "consume", 1U)};
           consume->body = k.blk({});
           k.done(consume);
           Function* caller {tree_fn(k, tk, "caller", 1U)};
           caller->body = k.blk({k.es(k.call(consume, {k.pn(caller->param_var(0))}))});
           k.done(caller);
           k.require_map(
               "permission",
               "calls `consume` without owning the whole allocation `a` points to: `consume` needs the tree `a` owns, and cerastes folds one node back on demand");
       });
    // ---- item 14 (D7): a hand-over by block site inside a loop ----
    lc("partl14_node_site_loop",
       "record 0073 item 14: a loop that holds the node `n`, detaches its tail and hands it to `node_free` by its block site: the fold over the null leaf makes its own empty instance first",
       [=](Kit& k)
       {
           partl14_program(k, 0);
           pb_has(k, "fold acc(PL_node__0(null), write)", 2U, 100U);
       });
    lc("partl14_node_site_loop_without_detach_fails",
       "item 14 twin: the same loop without the detach hands over a node whose tail is still attached",
       [=](Kit& k)
       {
           const SrcLoc at {partl14_program(k, 1)};
           k.fail_only("lifetime", at, 1U, 0U);
       });
    lc("partl14_holder_not_disposed_fails",
       "item 14 twin: a loop that creates a stack per iteration and hands it to nobody: the allocation is a leak at the back edge",
       [=](Kit& k)
       {
           const SrcLoc at {partl14_program(k, 2)};
           k.fail_only("leak", at, 2U, 0U);
       });
    ru("partl14_lower_argument_not_held", "neither holds nor declares",
       [=](Kit& k)
       {
           loop_program_c(k, 11);
       });

    // ---- item 13 (D6): the liveness-only place of a link leaf ----
    lc("partl13_loop_loads_head",
       "record 0073 item 13: an ordinary loop that loads `s->head` of a requires block site carries a liveness-only place for the leaf (the loop-entry snapshot of the leaf, the liveness permission, the not-lost row)",
       [=](Kit& k)
       {
           partl13_program(k, 0);
           pb_has(k, "lb_", 1U, 100U);
       });
    lc("partl13_loop_loads_tree_root", "item 13 over a holder of a tree (one link leaf): the same place",
       [=](Kit& k)
       {
           partl13_program(k, 7);
           pb_has(k, "lb_", 1U, 100U);
       });
    lc("partl13_loop_without_load_unchanged",
       "item 13's gate: a loop that never reads the leaf carries no place for it",
       [=](Kit& k)
       {
           partl13_program(k, 6);
           pb_has(k, "lb_", 0U, 0U);
       });
    lc("partl13_local_copy_unchanged",
       "item 13's gate: a local copy of the leaf taken before a loop that does not load it: no place for the leaf; the loop frames the copy as it did (its own liveness place), and verifies",
       [=](Kit& k)
       {
           partl13_program(k, 3);
           pb_has(k, "lb_", 0U, 0U);
       });
    lc("partl13_alias_local",
       "item 13: the loop loads the leaf and also uses the copy `n = s->head` taken before it: one reference, the place carries the liveness the copy's use needs",
       [=](Kit& k)
       {
           partl13_program(k, 4);
           pb_has(k, "lb_", 1U, 100U);
       });
    lc("partl13_two_leaves_stay_lifetime",
       "item 13's gate (pinned as it behaves, home M8): a holder with two link leaves has no place for either: the loop that loads one fails `lifetime`",
       [=](Kit& k)
       {
           const SrcLoc at {partl13_program(k, 5)};
           k.fail_only("lifetime", at, 1U, 0U);
           pb_has(k, "lb_", 0U, 0U);
       });
    rc("partl13_predicate_loop_that_loads_the_leaf_is_refused", "is used in a loop whose invariant holds an instance",
       [=](Kit& k)
       {
           partl13_predicate_loop_program(k);
       });
    rc("partl13_nested_in_a_predicate_loop_is_refused", "is used in a loop whose invariant holds an instance",
       [=](Kit& k)
       {
           partl13_predicate_loop_program(k, true);
       });
    lc("partl13_nested_inner_loop_gets_a_place",
       "item 13 as widened (session 3, the owner's item 3): an ordinary loop nested in an ordinary loop that carries the same place carries one too: its snapshot and amount are assigned right before its own loop, inside the enclosing body; both loads verify",
       [=](Kit& k)
       {
           partl13_program(k, 9);
           pb_has(k, "kl_lb_2__0__0 :=", 1U, 1U);
           pb_has(k, "kl_lb_2__1__1 :=", 1U, 1U);
       });
    lc("partl13_nested_only_the_inner_loop_loads",
       "item 3: only the inner loop loads the leaf: the outer loop reads it through its inner loop, so it carries the place and the inner loop's amount is what the outer invariant frames; the load verifies",
       [=](Kit& k)
       {
           partl13_program(k, 11);
           pb_has(k, "kl_lb_2__0__0 :=", 1U, 1U);
           pb_has(k, "kl_lb_2__1__1 :=", 1U, 1U);
       });
    lc("partl13_nested_three_levels",
       "item 3: three nested ordinary loops that all load the leaf: one place each, the snapshot of each right before its own loop",
       [=](Kit& k)
       {
           partl13_program(k, 12);
           pb_has(k, "kl_lb_2__0__0 :=", 1U, 1U);
           pb_has(k, "kl_lb_2__1__1 :=", 1U, 1U);
           pb_has(k, "kl_lb_2__2__2 :=", 1U, 1U);
       });
    lc("partl13_nested_loop_that_does_not_load_keeps_the_outer_place",
       "item 13: the outer loop loads the leaf and holds an inner loop that does not read it: the outer loop keeps its one place, the inner loop has none",
       [=](Kit& k)
       {
           partl13_program(k, 10);
           pb_has(k, "kl_lb_2__0__0 :=", 1U, 1U);
           pb_has(k, "kl_lb_2__1__1", 0U, 0U);
       });
    lc("partl13_read_through_head_fails",
       "item 13: the loop reads the head's content: the place holds the liveness cell only, so the read of `h->x` has no permission",
       [=](Kit& k)
       {
           const SrcLoc at {partl13_program(k, 8)};
           k.fail_only("permission", at, 1U, 0U);
       });
}

} // namespace
