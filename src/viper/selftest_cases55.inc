// (included by selftest.cpp) M4.5f4 session 2, Part C (record 0071 items 8 (at a loop's entry and back edge), 10, 11 and 12): loops over a list.
namespace {

// a `while` loop with its own jump id (a function with more than one loop needs distinct ids: the labels `l_brk__<id>`)
const Stmt* whl_id(Kit& k, int id, const Expr* c, std::vector<Clause> inv, std::vector<Clause> measure,
                   const Stmt* body)
{
    return k.b.loop(c, std::move(inv), std::move(measure), body, nullptr, LoopForm::While, id, k.at());
}

// modes of `loop_program_c`:
// 0 `nodes_dispose(n)`: requires the list `n` owns; the loop frees the list; the inserted unfold before each dereference; the measure is the list instance
// 1 `stack_dispose(s)`: requires the stack's site and the list its head owns; the loop does not use `s`; `free(s)` after the loop
// 2 `never_opens(n)`: the body reads nothing and leaves n: the measure does not get shorter (termination)
SrcLoc loop_program_c(Kit& k, int mode)
{
    const LPbKit lk {lpb_kit(k)};
    SrcLoc where;
    // 9, 10 and 11 (record 0071 item 8, Audit CL re-read; record 0073 item 14): mode 0 (9) or mode 1 (10, 11), and a function `g()` that loops three times and hands a value to that consumer in the loop.  9:
    // `nodes_dispose(v)` with `v == NULL` (the instance over the bare variable `v`: the fold on demand over a variable is built); 10: `stack_dispose(v)` of a malloc'ed stack whose `head` holds NULL, `v` declared
    // in the loop's body (the block site whose closure covers the list leaf `v->head`: the fold on demand stands over the loaded leaf in the loop, and the loop is a predicate loop; record 0073 item 14 lifts the
    // refusal of record 0071); 11: the same with `v` declared before the loop (the loop neither holds nor declares it: refused, M8)
    const bool handover_loop {mode >= 9};
    const bool site {mode == 10 || mode == 11};
    const bool outer_variable {
        mode == 11}; // record 0073 item 14: `v` is declared BEFORE the loop (the loop neither holds nor declares it)
    if (handover_loop)
    {
        mode = site ? 1 : 0;
    }
    if (mode == 0 || mode == 2)
    {
        Function* f {k.fn(mode == 0 ? "nodes_dispose" : "never_opens", k.vd, {{"n", lk.l.SP}})};
        k.req(f, pred_inst(k, lk.l.P, k.F(f, 0)));
        const Var* n {f->param_var(0)};
        Var* next {k.local(f, "next", lk.l.SP)};
        std::vector<const Stmt*> body;
        if (mode == 0)
        {
            body = {ins_unfold(k, lk, n), k.decl(next, k.leaf(k.pn(n), 1)), ins_unfold(k, lk, n),
                    k.es(k.call(lk.frn, {k.pn(n)})), k.asg(n, k.pn(next))};
        }
        else
        {
            body = {k.es(k.call(lk.l.ab, {}))};
            body.clear();
        }
        const Expr* inst {pred_inst(k, lk.l.P, k.pn(n))};
        const Stmt* loop {
            k.whl(k.ne(k.pn(n), k.nul(lk.l.SP)), {k.cl(inst)}, {k.cl(pred_inst(k, lk.l.P, k.pn(n)))}, k.blk(body))};
        f->body = k.blk({loop});
        k.done(f);
        if (mode == 2)
        {
            where = loop->measure.front().loc;
        }
    }
    if (mode == 1)
    {
        Function* f {list_fn(k, lk.l, "stack_dispose")};
        // requires only (no ensures): list_fn gave both; drop the ensures
        f->ensures_.clear();
        const Var* s {f->param_var(0)};
        Var* n {k.local(f, "n", lk.l.SP)};
        Var* next {k.local(f, "next", lk.l.SP)};
        const Stmt* loop {k.whl(k.ne(k.pn(n), k.nul(lk.l.SP)), {k.cl(pred_inst(k, lk.l.P, k.pn(n)))},
                                {k.cl(pred_inst(k, lk.l.P, k.pn(n)))},
                                k.blk({ins_unfold(k, lk, n), k.decl(next, k.leaf(k.pn(n), 1)), ins_unfold(k, lk, n),
                                       k.es(k.call(lk.frn, {k.pn(n)})), k.asg(n, k.pn(next))}))};
        f->body = k.blk({k.decl(n, k.leaf(k.pn(s), 0)), loop, k.es(k.call(lk.l.fr, {k.pn(s)}))});
        k.done(f);
    }
    if (mode == 6)
    {
        // an ORDINARY loop in a program that declares a list predicate: allocates and frees a node per iteration, holds no fold, no list instance, no call that holds one
        Function* f {k.fn("churn", k.vd)};
        Var* i {k.local(f, "i", k.i32)};
        Var* t {k.local(f, "t", lk.l.SP)};
        const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
        const Stmt* loop {k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(range)},
                                {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                                k.blk({k.decl(t, k.call(lk.l.mn, {})), not_null(k, lk.l, t, lk.l.SP),
                                       k.es(k.call(lk.frn, {k.pn(t)})), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))};
        f->body = k.blk({k.decl(i, k.num(k.i32, "0")), loop});
        k.done(f);
    }
    if (mode == 7)
    {
        // walk(n): the loop reads the node and moves on without freeing it: the opened node stays open (its token, its cells) at the back edge: a leak (the listed limit: a walk that keeps its list needs segments)
        Function* f {k.fn("walk", k.vd, {{"n", lk.l.SP}})};
        k.req(f, pred_inst(k, lk.l.P, k.F(f, 0)));
        const Var* n {f->param_var(0)};
        Var* next {k.local(f, "next", lk.l.SP)};
        const Stmt* body {k.blkc({ins_unfold(k, lk, n), k.decl(next, k.leaf(k.pn(n), 1)), k.asg(n, k.pn(next))})};
        const Stmt* loop {k.whl(k.ne(k.pn(n), k.nul(lk.l.SP)), {k.cl(pred_inst(k, lk.l.P, k.pn(n)))},
                                {k.cl(pred_inst(k, lk.l.P, k.pn(n)))}, body)};
        f->body = k.blk({loop});
        k.done(f);
        where = body->end_loc;
    }
    if (mode == 8)
    {
        // walk2(n): the body opens `n`, then the node after it, and moves `n` on: two nodes are open at the back edge (the fold on demand folds one back; the first node's token stays open)
        Function* f {k.fn("walk2", k.vd, {{"n", lk.l.SP}})};
        k.req(f, pred_inst(k, lk.l.P, k.F(f, 0)));
        const Var* n {f->param_var(0)};
        Var* next {k.local(f, "next", lk.l.SP)};
        Var* a {k.local(f, "a", k.i32)};
        const Stmt* body {k.blkc({ins_unfold(k, lk, n), k.decl(next, k.leaf(k.pn(n), 1)),
                                  k.iff(k.ne(k.pn(next), k.nul(lk.l.SP)),
                                        k.blk({ins_unfold(k, lk, next), k.decl(a, k.leaf(k.pn(next), 0))})),
                                  k.asg(n, k.pn(next))})};
        const Stmt* loop {k.whl(k.ne(k.pn(n), k.nul(lk.l.SP)), {k.cl(pred_inst(k, lk.l.P, k.pn(n)))},
                                {k.cl(pred_inst(k, lk.l.P, k.pn(n)))}, body)};
        f->body = k.blk({loop});
        k.done(f);
        where = body->end_loc;
    }
    if (mode == 3)
    {
        // stack_clear(s): requires and ensures the stack and its list; the loop frees the nodes, `s->head = NULL` afterwards
        Function* f {list_fn(k, lk.l, "stack_clear")};
        const Var* s {f->param_var(0)};
        Var* n {k.local(f, "n", lk.l.SP)};
        Var* next {k.local(f, "next", lk.l.SP)};
        const Stmt* loop {k.whl(k.ne(k.pn(n), k.nul(lk.l.SP)), {k.cl(pred_inst(k, lk.l.P, k.pn(n)))},
                                {k.cl(pred_inst(k, lk.l.P, k.pn(n)))},
                                k.blk({ins_unfold(k, lk, n), k.decl(next, k.leaf(k.pn(n), 1)), ins_unfold(k, lk, n),
                                       k.es(k.call(lk.frn, {k.pn(n)})), k.asg(n, k.pn(next))}))};
        f->body = k.blk({k.decl(n, k.leaf(k.pn(s), 0)), loop, k.lstore(k.pn(s), 0, k.nul(lk.l.SP))});
        k.done(f);
    }
    if (mode == 4)
    {
        // drop_first(a, b): two lists; the loop frees `a`'s, `b`'s is carried (two instances: the measure is written)
        Function* f {k.fn("drop_first", k.vd, {{"a", lk.l.SP}, {"b", lk.l.SP}})};
        k.req(f, k.land(pred_inst(k, lk.l.P, k.F(f, 0)), pred_inst(k, lk.l.P, k.F(f, 1))));
        k.req(f, k.ne(k.F(f, 1), k.nul(lk.l.SP)));
        k.ens(f, pred_inst(k, lk.l.P, k.F(f, 1)));
        const Var* a {f->param_var(0)};
        const Var* b {f->param_var(1)};
        Var* next {k.local(f, "next", lk.l.SP)};
        const Stmt* loop {k.whl(k.ne(k.pn(a), k.nul(lk.l.SP)),
                                {k.cl(k.land(pred_inst(k, lk.l.P, k.pn(a)), pred_inst(k, lk.l.P, k.pn(b))))},
                                {k.cl(pred_inst(k, lk.l.P, k.pn(a)))},
                                k.blk({ins_unfold(k, lk, a), k.decl(next, k.leaf(k.pn(a), 1)), ins_unfold(k, lk, a),
                                       k.es(k.call(lk.frn, {k.pn(a)})), k.asg(a, k.pn(next))}))};
        f->body = k.blk({loop});
        k.done(f);
    }
    if (mode == 5)
    {
        // nested: an outer counting loop whose body holds the list loop; the outer one is a predicate loop by the trigger (its invariant carries the list over n too)
        Function* f {node_fn(k, lk, "twice_over", true, false, false)};
        const Var* n {f->param_var(0)};
        Var* i {k.local(f, "i", k.i32)};
        Var* next {k.local(f, "next", lk.l.SP)};
        const Stmt* inner {whl_id(k, 0, k.ne(k.pn(n), k.nul(lk.l.SP)), {k.cl(pred_inst(k, lk.l.P, k.pn(n)))},
                                  {k.cl(pred_inst(k, lk.l.P, k.pn(n)))},
                                  k.blk({ins_unfold(k, lk, n), k.decl(next, k.leaf(k.pn(n), 1)), ins_unfold(k, lk, n),
                                         k.es(k.call(lk.frn, {k.pn(n)})), k.asg(n, k.pn(next))}))};
        const Stmt* outer {whl_id(
            k, 1, k.lt(k.v(i), k.num(k.i32, "2")),
            {k.cl(k.land(pred_inst(k, lk.l.P, k.pn(n)),
                         k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "2")))))},
            {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))}, k.blk({inner, k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))};
        Var* next2 {k.local(f, "next2", lk.l.SP)};
        const Stmt* last {whl_id(k, 2, k.ne(k.pn(n), k.nul(lk.l.SP)), {k.cl(pred_inst(k, lk.l.P, k.pn(n)))},
                                 {k.cl(pred_inst(k, lk.l.P, k.pn(n)))},
                                 k.blk({ins_unfold(k, lk, n), k.decl(next2, k.leaf(k.pn(n), 1)), ins_unfold(k, lk, n),
                                        k.es(k.call(lk.frn, {k.pn(n)})), k.asg(n, k.pn(next2))}))};
        f->body = k.blk({k.decl(i, k.num(k.i32, "0")), outer, last});
        k.done(f);
    }
    if (handover_loop)
    {
        Function* consumer {nullptr};
        for (const Function& f : k.prog.functions())
        {
            if (f.c_name == (site ? "stack_dispose" : "nodes_dispose"))
            {
                consumer = const_cast<Function*>(&f);
            }
        }
        Function* g {k.fn("g", k.vd)};
        Var* i {k.local(g, "i", k.i32)};
        Var* v {k.local(g, "v", site ? lk.l.TP : lk.l.SP)};
        const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
        std::vector<const Stmt*> body;
        std::vector<const Stmt*> before; // mode 11 only
        if (outer_variable)
        {
            before.push_back(k.decl(v, k.call(lk.l.ms, {})));
            before.push_back(not_null(k, lk.l, v, lk.l.TP));
            before.push_back(k.lstore(k.pn(v), 0, k.nul(lk.l.SP)));
        }
        else if (site)
        {
            body = {k.decl(v, k.call(lk.l.ms, {})), not_null(k, lk.l, v, lk.l.TP),
                    k.lstore(k.pn(v), 0, k.nul(lk.l.SP))};
        }
        else
        {
            body = {k.decl(v, k.nul(lk.l.SP))};
        }
        body.push_back(k.es(k.call(consumer, {k.pn(v)})));
        body.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
        const Stmt* loop {k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(range)},
                                {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blk(body))};
        before.push_back(k.decl(i, k.num(k.i32, "0")));
        before.push_back(loop);
        g->body = k.blk(before);
        k.done(g);
    }
    return where;
}

// item 11 refusals and the F6 split: the program of `loop_program(k, 25)` (a user's predicate loop that allocates, folds and frees) with the `requires` block site of the parameter `q`
// variants: 0 the plain site over `int *q` (admitted, `loop_program(k, 25)` itself); 1 a guarded site `q == NULL || owns_block(q)`; 2 a site through a load, `owns_block(*pp)` over `int **pp`; 3 a site over a structure whose owning member points to a leaf that is no list node (`struct box { int *p [[owning]]; }`); 4 the plain site of a parameter marked `not_invalidating`
void site_loop_program(Kit& k, int variant)
{
    const CellKit c {cell_kit(k)};
    StructType* box {nullptr};
    if (variant == 3)
    {
        box = k.strukt("box", {{"p", k.ptr(k.i32)}});
        box->members[0U].owning = true;
    }
    const Type qt {variant == 2 ? k.ptr(k.ptr(k.i32)) : variant == 3 ? k.ptr(k.st(box)) : k.ptr(k.i32)};
    Function* f {k.fn("f", k.vd, {{"c", qt}})};
    f->params[0U].not_invalidating = variant == 4;
    Var* i {k.local(f, "i", k.i32)};
    Var* t {k.local(f, "t", c.SP)};
    const Expr* site {variant == 2 ? k.b.atom(AtomKind::OwnsBlock, k.deref(k.F(f, 0)), -1, k.at())
                                   : k.b.atom(AtomKind::OwnsBlock, k.F(f, 0), -1, k.at())};
    if (variant == 1)
    {
        site = k.lor(k.eq(k.F(f, 0), k.nul(qt)), site);
    }
    k.req(f, site);
    k.ens(f, variant == 0 ? k.b.atom(AtomKind::OwnsBlock, k.F(f, 0), -1, k.at()) : site);
    const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
    const Stmt* loop {
        k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(range)}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
              k.blk({k.decl(t, k.call(c.ma, {})), k.iff(k.eq(k.pn(t), k.nul(c.SP)), k.blk({k.es(k.call(c.ab, {}))})),
                     k.lstore(k.pn(t), 0, k.num(k.i32, "0")), k.b.fold_stmt(pred_inst(k, c.P, k.pn(t)), k.at()),
                     k.b.unfold_stmt(pred_inst(k, c.P, k.pn(t)), k.at()), k.es(k.call(c.fr, {k.pn(t)})),
                     k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))};
    f->body = k.blk({k.decl(i, k.num(k.i32, "0")), loop});
    k.done(f);
}

// the refusals of item 10 (the measure that is a list instance) and of item 8's trigger, each over `nodes_dispose`'s shape (`while (n != NULL) { ... free(n) ... n = next }`, invariant the list over `n`)
// variants of the measure / loop: 0 two components (`decreases P(n), 3 - i`: a list measure beside another component); 1 the measure over `m`, a list the invariants do not hold (only `n`); 2 the same loop as a `do ... while`
// (`LoopForm::DoWhile`); 3 the same as a `do ... while (0)` (`DoOnce`); 4 the measure over a loaded leaf (`s->head`)
void list_measure_program(Kit& k, int variant)
{
    const LPbKit lk {lpb_kit(k)};
    Function* f {k.fn("f", k.vd, {{"n", lk.l.SP}, {"m", lk.l.SP}})};
    k.req(f, k.land(pred_inst(k, lk.l.P, k.F(f, 0)), pred_inst(k, lk.l.P, k.F(f, 1))));
    k.ens(f, pred_inst(k, lk.l.P, k.F(f, 1)));
    const Var* n {f->param_var(0)};
    const Var* m {f->param_var(1)};
    Var* i {k.local(f, "i", k.i32)};
    Var* next {k.local(f, "next", lk.l.SP)};
    std::vector<Clause> measure {k.cl(pred_inst(k, lk.l.P, k.pn(variant == 1 ? m : n)))};
    if (variant == 0)
    {
        measure.push_back(k.cl(k.sub(k.num(k.i32, "3"), k.v(i))));
    }
    const Stmt* body {k.blk({ins_unfold(k, lk, n), k.decl(next, k.leaf(k.pn(n), 1)), ins_unfold(k, lk, n),
                             k.es(k.call(lk.frn, {k.pn(n)})), k.asg(n, k.pn(next))})};
    const Expr* cond {k.ne(k.pn(n), k.nul(lk.l.SP))};
    std::vector<Clause> inv {k.cl(variant == 1 ? pred_inst(k, lk.l.P, k.pn(n))
                                               : k.land(pred_inst(k, lk.l.P, k.pn(n)), pred_inst(k, lk.l.P, k.pn(m))))};
    const LoopForm form {variant == 2 ? LoopForm::DoWhile : variant == 3 ? LoopForm::DoOnce : LoopForm::While};
    const Stmt* loop {k.b.loop(cond, inv, measure, body, nullptr, form, 0, k.at())};
    f->body = k.blk({k.decl(i, k.num(k.i32, "0")), loop});
    k.done(f);
}

// item 10's refusal that the measure of a loop over a user's predicate (not a list's) is not an instance: `while (i < 3) { i++ }` with the invariant and the measure `cell(d)`
void user_predicate_measure_program(Kit& k)
{
    const CellKit c {cell_kit(k)};
    Function* f {k.fn("f", k.vd, {{"c", c.SP}})};
    k.req(f, pred_inst(k, c.P, k.F(f, 0)));
    k.ens(f, pred_inst(k, c.P, k.F(f, 0)));
    Var* i {k.local(f, "i", k.i32)};
    Var* d {k.local(f, "d", c.SP)};
    const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
    f->body = k.blk({k.decl(i, k.num(k.i32, "0")), k.decl(d, k.pn(f->param_var(0))),
                     k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.land(pred_inst(k, c.P, k.pn(d)), range))},
                           {k.cl(pred_inst(k, c.P, k.pn(d)))}, k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
    k.done(f);
}

void define_list_part_c_cases()
{
    rc("listpc_site_loop_guarded", "block atom that is not the plain site of a pointer parameter",
       [=](Kit& k)
       {
           site_loop_program(k, 1);
       });
    rc("listpc_site_loop_through_a_load", "block atom that is not the plain site of a pointer parameter",
       [=](Kit& k)
       {
           site_loop_program(k, 2);
       });
    rc("listpc_site_loop_owning_leaf_that_is_no_list", "block atom that is not the plain site of a pointer parameter",
       [=](Kit& k)
       {
           site_loop_program(k, 3);
       });
    rc("listpc_site_loop_marked_parameter", "block atom that is not the plain site of a pointer parameter",
       [=](Kit& k)
       {
           site_loop_program(k, 4);
       });
    lc("listpc_site_loop_plain",
       "item 11: the plain site of `int *q` beside a user's predicate loop that does not use it",
       [=](Kit& k)
       {
           site_loop_program(k, 0);
       });
    // ---- item 10: the measure that is a list instance (check_program's refusals, each positive identification's complement) ----
    rc("listpc_measure_beside_another_component", "a list measure beside another component",
       [=](Kit& k)
       {
           list_measure_program(k, 0);
       });
    rc("listpc_measure_over_a_list_no_invariant_holds",
       "a measure that is a list instance over something that is not the argument of an instance",
       [=](Kit& k)
       {
           list_measure_program(k, 1);
       });
    rc("listpc_measure_on_a_do_loop", "a measure that is an instance on a `do` loop",
       [=](Kit& k)
       {
           list_measure_program(k, 2);
       });
    rc("listpc_measure_on_a_do_once_loop", "a measure that is an instance on a `do` loop",
       [=](Kit& k)
       {
           list_measure_program(k, 3);
       });
    rc("listpc_measure_is_a_user_predicate", "a measure that is an instance of a predicate that is no list's",
       [=](Kit& k)
       {
           user_predicate_measure_program(k);
       });
    // ---- the backstop of lowering (a program check_program refuses, lowered raw) ----
    ru("listpc_lower_measure_instance_of_a_user_predicate",
       "a loop measure that is an instance of something that is no list's",
       [=](Kit& k)
       {
           user_predicate_measure_program(k);
       });
    lc("listpc_nodes_dispose", "nodes_dispose: the loop that frees a list owned through its next field (S58 (m)/(a))",
       [=](Kit& k)
       {
           loop_program_c(k, 0);
       });
    lc("listpc_stack_dispose",
       "stack_dispose: the same loop beside the `requires` site of the stack, `free(s)` after it (S58 (a))",
       [=](Kit& k)
       {
           loop_program_c(k, 1);
       });
    lc("listpc_stack_clear",
       "stack_clear: the loop, then `s->head = NULL`, handed back as the stack's list (the null instance the loop leaves and the one the return folds)",
       [=](Kit& k)
       {
           loop_program_c(k, 3);
       });
    lc("listpc_two_lists", "two lists, the loop frees one and carries the other; the measure is written",
       [=](Kit& k)
       {
           loop_program_c(k, 4);
       });
    lc("listpc_nested", "an outer counting loop around the list loop: the outer is a predicate loop by the trigger",
       [=](Kit& k)
       {
           loop_program_c(k, 5);
       });
    lc("listpc_loop_handover_over_a_variable",
       "record 0071 item 8: a loop that hands `nodes_dispose` a pointer variable (null) at each iteration: the fold on demand over the bare variable stays built (Audit CL re-read, e3/e4/c1)",
       [=](Kit& k)
       {
           loop_program_c(k, 9);
       });
    // record 0073 item 14 (the owner's rule): the case that refused a hand-over by a block site inside a loop is retired; its program (mode 10) now verifies, and the twin that stays refused hands over an outer variable
    lc("listpc_loop_handover_of_a_block_site_in_a_loop",
       "record 0073 item 14: a loop hands `stack_dispose` a stack it declares in its body: the fold on demand stands over the loaded leaf, the loop is a predicate loop, the call makes the null leaf's own empty instance first",
       [=](Kit& k)
       {
           loop_program_c(k, 10);
           pb_has(k, "fold acc(PL_node__0(null), write)", 1U, 100U);
       });
    rc("listpc_loop_handover_of_an_outer_variable_refused", "neither holds nor declares",
       [=](Kit& k)
       {
           loop_program_c(k, 11);
       });
    lc("listpc_user_loop_beside_a_site",
       "item 11: a user's predicate loop that allocates, folds and frees beside the `requires` site of an `int *q` parameter it does not use",
       [=](Kit& k)
       {
           loop_program(k, 25);
       });
    lc("listpc_ordinary_loop",
       "an ordinary allocating loop in a program that declares a list predicate: its back edge holds the list leak row with no instance to carry",
       [=](Kit& k)
       {
           loop_program_c(k, 6);
       });
    lc("listpc_walk_keeps_the_list",
       "a walk that reads the node and moves on: the node it opened stays open at the back edge",
       [=](Kit& k)
       {
           k.fail_only("leak", loop_program_c(k, 7), 33U, 32U);
       });
    lc("listpc_walk_with_two_nodes_open",
       "a walk that opens the node and the one after it: two nodes are open at the back edge",
       [=](Kit& k)
       {
           k.fail_only("leak", loop_program_c(k, 8), 46U, 45U);
       });
    lc("listpc_never_opens", "a loop over a list whose body leaves n: the measure does not get shorter",
       [=](Kit& k)
       {
           // the measure's line has two rows since record 0074 item 20 (termination.failed, then the instance row): the first is the one that fails
           k.fail_only("termination", loop_program_c(k, 2), 2U, 0U);
       });
}

} // namespace
