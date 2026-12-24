// (included by selftest.cpp) M4.7 session 7, Part B1 (record 0076 item 23): a predicate loop over a list held by a local's address.  Cases `ref_*`: each verifies, its twins fail at the row they
// name; `refrej_*` are the rules of `check_program`.  Built with `ListKit` of selftest_cases51.inc and `pl_good` of selftest_cases85.inc.
namespace {

struct RefKit
{
    ListKit l;
    Function* fr {nullptr};
    Function* push {nullptr};
    Function* consume {nullptr};
    Function* dispose {nullptr};
    Function* make {nullptr};
};

const Expr* ref_count(Kit& k, const ListKit& l, const Expr* arg, const std::string& text)
{
    return k.b.apply(l.count, {arg}, text, k.at());
}
const Expr* ref_inst(Kit& k, const ListKit& l, const Expr* arg)
{
    return pred_inst(k, l.nodes, arg);
}

// `dispose(m)`, `make()` (the empty list), `push(struct node **n)` (a node at the front; `len(*n) == old(len(*n)) + 1`) and `consume(struct node **n)` (the list is disposed of and the cell is kept:
// no `ensures`)
RefKit ref_kit(Kit& k)
{
    RefKit r {list_make(k)};
    const ListKit& l {r.l};
    r.fr = heap_free_view(k, k.st(l.S));
    Function* mn {heap_alloc_view(k, "malloc", k.st(l.S), false)};
    Function* ab {k.abort_fn()};
    Function* d {k.fn("dispose", k.vd, {{"m", l.SP}})};
    k.req(d, ref_inst(k, l, k.F(d, 0)));
    k.dec(d, ref_count(k, l, k.F(d, 0), "nodes_count(m)"));
    const Var* m {d->param_var(0)};
    Var* next {k.local(d, "next", l.SP)};
    d->body =
        k.blk({k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(m)), k.at()),
               k.iff(k.ne(k.pn(m), k.nul(l.SP)), k.blk({k.decl(next, k.leaf(k.pn(m), 1)), k.es(k.call(r.fr, {k.pn(m)})),
                                                        k.es(k.call(d, {k.pn(next)}))}))});
    k.done(d);
    r.dispose = d;

    Function* mk {k.fn("make", l.SP)};
    k.ens(mk,
          k.land(ref_inst(k, l, k.R(mk)), k.eq(ref_count(k, l, k.R(mk), "nodes_count(result)"), k.num(k.i32, "0"))));
    mk->body = k.blk({k.b.fold_stmt(pred_inst(k, l.nodes, k.nul(l.SP)), k.at()), k.ret(k.nul(l.SP))});
    k.done(mk);
    r.make = mk;

    Function* p {k.fn("push", k.vd, {{"n", k.ptr(l.SP)}})};
    k.req(p, k.land(pl_owns(k, p), k.land(pl_inst(k, l.nodes, pl_cell(k, p)),
                                          k.lt(pl_count(k, l, pl_cell(k, p)), k.num(k.i32, "100")))));
    k.ens(p, k.land(pl_owns(k, p), k.land(pl_inst(k, l.nodes, pl_cell(k, p)),
                                          k.eq(pl_count(k, l, pl_cell(k, p)),
                                               k.add(k.b.old_value(pl_count(k, l, pl_cell(k, p)),
                                                                   "cerastes_old_value(nodes_count(*n))", k.at()),
                                                     k.num(k.i32, "1"))))));
    Var* node {k.local(p, "node", l.SP)};
    const Var* n {p->param_var(0)};
    p->body = k.blk({k.decl(node, k.call(mn, {})), k.iff(k.eq(k.pn(node), k.nul(l.SP)), k.blk({k.es(k.call(ab, {}))})),
                     k.lstore(k.pn(node), 0, k.num(k.i32, "1")), k.lstore(k.pn(node), 1, k.deref(k.pn(n))),
                     k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(node)), k.at()), k.store(k.pn(n), k.pn(node))});
    k.done(p);
    r.push = p;

    Function* c {k.fn("consume", k.vd, {{"n", k.ptr(l.SP)}})};
    k.req(c, k.land(pl_owns(k, c), pl_inst(k, l.nodes, pl_cell(k, c))));
    Var* kept {k.local(c, "kept", l.SP)};
    c->body = k.blk({k.decl(kept, k.deref(k.pn(c->param_var(0)))), k.es(k.call(d, {k.pn(kept)}))});
    k.done(c);
    r.consume = c;
    return r;
}

// The copy of the cell `x` in a local of its own, read before a statement that uses the value
const Var* ref_copy(Kit& k, Function* f, const RefKit& r, const Var* x, std::vector<const Stmt*>& into)
{
    Var* t {k.local(f, x->name, r.l.SP)};
    into.push_back(k.decl(t, k.pn(x)));
    return t;
}

// `struct node *head = NULL; fold(nodes(head)); for (i = 0; i < 3; i++) invariant(nodes(head) && 0 <= i && i <= 3 && nodes_count(head) == i) { push(&head); }  dispose(head);`
// Modes: 0 verifies; 1 the loop begins without the list (no `fold`); 2 an iteration ends without it (`head = NULL`: the old list is dropped, no new `nodes(NULL)`); 3 the old list is dropped and
// the empty one folded; 4 the count clause is off by one; 5 a list is kept by a callee before the loop (the framing row of the argument); 6 `check false` in the body; 7 `check false` after the loop;
// 8 the list is not disposed (leak); 9 the condition reads `head` (verifies); 10 a second list `out` is walked beside it (`nodes(head) && nodes(cur)`: verifies); 11 the same with `cur` pointing to
// `head`'s list
struct RefLoop
{
    SrcLoc where;
    SrcLoc body_end;
    SrcLoc inv;
    SrcLoc second; // the instance over `cur`
    SrcLoc count_clause;
    SrcLoc call;
    SrcLoc end;
};
RefLoop ref_loop(Kit& k, int mode)
{
    const RefKit r {ref_kit(k)};
    const ListKit& l {r.l};
    RefLoop out;
    Function* f {k.fn("run", k.vd)};
    Var* i {k.local(f, "i", k.i32)};
    Var* head {k.cell(f, "head", l.SP)};
    std::vector<const Stmt*> s {k.decl(i, k.num(k.i32, "0")), k.decl(head, k.nul(l.SP))};
    const Var* t0 {ref_copy(k, f, r, head, s)};
    if (mode != 1)
    {
        s.push_back(k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(t0)), k.at()));
    }
    const Var* cur {nullptr};
    if (mode == 10 || mode == 11)
    {
        Var* c {k.local(f, "cur", l.SP)};
        if (mode == 10)
        {
            s.push_back(k.decl(c, k.call(r.make, {})));
        }
        else
        {
            const Var* t {ref_copy(k, f, r, head, s)};
            s.push_back(k.decl(c, k.pn(t)));
        }
        cur = c;
    }
    if (mode == 5)
    {
        const Expr* kept {k.call(r.consume, {k.addr(head)})};
        s.push_back(k.es(kept));
    }
    const Expr* inst {ref_inst(k, l, k.pn(head))};
    out.inv = inst->loc;
    const Expr* count {ref_count(k, l, k.pn(head), "nodes_count(head)")};
    const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
    const Expr* clause {k.eq(count, mode == 4 ? k.add(k.v(i), k.num(k.i32, "1")) : k.v(i))};
    const Expr* inv {inst};
    if (cur != nullptr)
    {
        const Expr* second {ref_inst(k, l, k.pn(cur))};
        out.second = second->loc;
        inv = k.land(inv, second);
    }
    inv = k.land(k.land(inv, range), clause);
    std::vector<const Stmt*> body;
    if (mode == 2 || mode == 3)
    {
        body.push_back(k.asg(head, k.nul(l.SP)));
        if (mode == 3)
        {
            const Var* t {ref_copy(k, f, r, head, body)};
            body.push_back(k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(t)), k.at()));
        }
    }
    const Expr* pushed {k.call(r.push, {k.addr(head)})};
    out.call = pushed->loc;
    body.push_back(k.es(pushed));
    if (mode == 6)
    {
        const Stmt* q {k.chk(k.no())};
        out.where = q->loc;
        body.push_back(q);
    }
    body.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
    const Expr* cond {k.lt(k.v(i), k.num(k.i32, "3"))};
    if (mode == 9)
    {
        cond = k.land(k.lt(k.v(i), k.num(k.i32, "3")), k.ne(k.pn(head), k.nul(l.SP)));
    }
    const Stmt* loop_body {k.blkc(body)};
    out.body_end = loop_body->end_loc;
    const Clause invariant {k.cl(inv)};
    out.count_clause = invariant.loc;
    s.push_back(k.whl(cond, {invariant}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, loop_body));
    if (mode == 7)
    {
        const Stmt* q {k.chk(k.no())};
        out.where = q->loc;
        s.push_back(q);
    }
    if (mode != 8)
    {
        const Var* t1 {ref_copy(k, f, r, head, s)};
        s.push_back(k.es(k.call(r.dispose, {k.pn(t1)})));
    }
    if (cur != nullptr)
    {
        s.push_back(k.es(k.call(r.dispose, {k.pn(cur)})));
    }
    f->body = k.blkc(s);
    k.done(f);
    out.end = f->end_loc;
    return out;
}

// A loop that does not name `head` leaves the cell and its list in the frame: `head` holds one node before it; the loop walks its own `cur` (`invariant(nodes(cur) && ..)`); after it `head` is disposed
// of.  Modes: 0 verifies; 1 `head` is not disposed of after the loop (leak: the framed list is still the function's); 2 `head`'s list is disposed of before a loop that holds a `return` (verifies);
// 3 a `return` in the loop while the framed list is held (leak).  A `return` that disposes of the list would name `head`; 4 an ordinary loop stands inside the predicate loop (verifies)
SrcLoc ref_frame(Kit& k, int mode)
{
    const RefKit r {ref_kit(k)};
    const ListKit& l {r.l};
    Function* f {k.fn("run", k.vd)};
    Var* i {k.local(f, "i", k.i32)};
    Var* head {k.cell(f, "head", l.SP)};
    Var* cur {k.local(f, "cur", l.SP)};
    std::vector<const Stmt*> s {k.decl(i, k.num(k.i32, "0")), k.decl(head, k.nul(l.SP))};
    const Var* t0 {ref_copy(k, f, r, head, s)};
    s.push_back(k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(t0)), k.at()));
    s.push_back(k.es(k.call(r.push, {k.addr(head)})));
    s.push_back(k.decl(cur, k.call(r.make, {})));
    if (mode == 2)
    {
        const Var* t {ref_copy(k, f, r, head, s)};
        s.push_back(k.es(k.call(r.dispose, {k.pn(t)})));
    }
    std::vector<const Stmt*> body;
    if (mode == 2 || mode == 3)
    {
        std::vector<const Stmt*> ret;
        ret.push_back(k.es(k.call(r.dispose, {k.pn(cur)})));
        ret.push_back(k.ret(nullptr));
        body.push_back(k.iff(k.eq(k.v(i), k.num(k.i32, "1")), k.blkc(ret)));
    }
    if (mode == 4)
    {
        Var* j {k.local(f, "j", k.i32)};
        body.push_back(k.decl(j, k.num(k.i32, "0")));
        body.push_back(k.whl(k.lt(k.v(j), k.num(k.i32, "2")),
                             {k.cl(k.land(k.le(k.num(k.i32, "0"), k.v(j)), k.le(k.v(j), k.num(k.i32, "2"))))},
                             {k.cl(k.sub(k.num(k.i32, "2"), k.v(j)))},
                             k.blkc({k.asg(j, k.add(k.v(j), k.num(k.i32, "1")))})));
    }
    body.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
    const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
    s.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.land(ref_inst(k, l, k.pn(cur)), range))},
                      {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blkc(body)));
    if (mode != 1 && mode != 2)
    {
        const Var* t1 {ref_copy(k, f, r, head, s)};
        s.push_back(k.es(k.call(r.dispose, {k.pn(t1)})));
    }
    s.push_back(k.es(k.call(r.dispose, {k.pn(cur)})));
    f->body = k.blkc(s);
    k.done(f);
    // the rows of a `return` inside a predicate loop stand at the landing (record 0038 item 7a), at the closing brace
    return f->end_loc;
}

// A rejected loop over `head`, written by `make`: the function holds `head` (and a second cell `other`) and calls `push` over `head`; `make` returns the loop's invariant, measure and body
void ref_rej(const std::string& name, const std::string& must, int mode)
{
    rc("refrej_" + name, must,
       [=](Kit& k)
       {
           const RefKit r {ref_kit(k)};
           const ListKit& l {r.l};
           Function* f {k.fn("run", k.vd, {{"q", l.TP}})};
           Var* i {k.local(f, "i", k.i32)};
           Var* head {k.cell(f, "head", l.SP)};
           Var* other {mode == 2 || mode == 4 ? k.cell(f, "other", l.SP) : nullptr};
           Var* cur {k.local(f, "cur", l.SP)};
           std::vector<const Stmt*> s {k.decl(i, k.num(k.i32, "0")), k.decl(head, k.nul(l.SP)),
                                       k.decl(cur, k.nul(l.SP))};
           s.push_back(k.es(k.call(r.push, {k.addr(head)})));
           if (mode == 2 || mode == 4)
           {
               s.push_back(k.decl(other, k.nul(l.SP)));
               s.push_back(k.es(k.call(r.push, {k.addr(other)})));
           }
           const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
           const Expr* inv {k.land(ref_inst(k, l, k.pn(head)), range)};
           std::vector<Clause> measure {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))};
           std::vector<const Stmt*> body {k.es(k.call(r.push, {k.addr(head)})),
                                          k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))};
           switch (mode)
           {
               case 1:
                   // names `head` with no instance over it
                   inv = k.land(ref_inst(k, l, k.pn(cur)), range);
                   break;
               case 2:
                   // two cells
                   inv = k.land(inv, ref_inst(k, l, k.pn(other)));
                   body.push_back(k.es(k.call(r.push, {k.addr(other)})));
                   break;
               case 3:
                   // another predicate beside it
                   inv = k.land(inv, pred_inst(k, l.stack, k.pn(f->param_var(0))));
                   break;
               case 4:
                   // two cells, the second named without an instance
                   body.push_back(k.es(k.call(r.push, {k.addr(other)})));
                   break;
               case 5:
               {
                   // a third instance beside the cell's
                   Var* c2 {k.local(f, "c2", l.SP)};
                   s.push_back(k.decl(c2, k.nul(l.SP)));
                   inv = k.land(inv, k.land(ref_inst(k, l, k.pn(cur)), ref_inst(k, l, k.pn(c2))));
                   break;
               }
               case 6:
                   // the getter as the measure
                   measure = {k.cl(ref_count(k, l, k.pn(head), "nodes_count(head)"))};
                   break;
               case 7:
               {
                   // a `goto` out of a loop that leaves `head` in the frame
                   const int id {k.jid()};
                   inv = k.land(ref_inst(k, l, k.pn(cur)), range);
                   body = {k.iff(k.eq(k.v(i), k.num(k.i32, "1")), k.blk({k.go(id)})),
                           k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))};
                   const Stmt* lp {k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(inv)}, measure, k.blkc(body))};
                   s.push_back(lp);
                   s.push_back(k.lab(id));
                   s.push_back(k.es(k.call(r.dispose, {k.pn(cur)})));
                   f->body = k.blkc(s);
                   k.done(f);
                   return;
               }
               case 8:
                   // two instances over one local
                   inv = k.land(inv, ref_inst(k, l, k.pn(head)));
                   break;
               case 9:
                   // a list instance of `owning` fields over the local (the predicate is marked as one cerastes writes)
                   l.nodes->list_predicate = true;
                   break;
               default:
                   break;
           }
           s.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(inv)}, measure, k.blkc(body)));
           f->body = k.blkc(s);
           k.done(f);
       });
}

// A loop over a plain `cur` that leaves by `goto` for a label, beside a cell `late` declared AFTER the loop.  `nested`: the loop and `late` stand in a block of their own and the label after it, so
// the jump leaves the block whose exit covers `late` (refused); else the label stands in `late`'s own block, ahead of it, and the jump leaves no scope with a cell (accepted)
void ref_goto_late(Kit& k, bool nested)
{
    const RefKit r {ref_kit(k)};
    const ListKit& l {r.l};
    Function* f {k.fn("run", k.vd)};
    Var* i {k.local(f, "i", k.i32)};
    Var* cur {k.local(f, "cur", l.SP)};
    Var* late {k.cell(f, "late", l.SP)};
    const int id {k.jid()};
    std::vector<const Stmt*> s {k.decl(i, k.num(k.i32, "0")), k.decl(cur, k.call(r.make, {}))};
    std::vector<const Stmt*> body {k.iff(k.eq(k.v(i), k.num(k.i32, "1")), k.blk({k.go(id)})),
                                   k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))};
    const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
    const Stmt* loop {k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.land(ref_inst(k, l, k.pn(cur)), range))},
                            {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blkc(body))};
    std::vector<const Stmt*> tail {k.decl(late, k.nul(l.SP))};
    const Var* t0 {ref_copy(k, f, r, late, tail)};
    tail.push_back(k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(t0)), k.at()));
    tail.push_back(k.es(k.call(r.push, {k.addr(late)})));
    const Var* t1 {ref_copy(k, f, r, late, tail)};
    tail.push_back(k.es(k.call(r.dispose, {k.pn(t1)})));
    const Stmt* finish {k.es(k.call(r.dispose, {k.pn(cur)}))};
    if (nested)
    {
        std::vector<const Stmt*> inner {loop};
        inner.insert(inner.end(), tail.begin(), tail.end());
        s.push_back(k.blkc(inner));
        s.push_back(k.lab(id));
        s.push_back(finish);
    }
    else
    {
        s.push_back(loop);
        s.push_back(k.lab(id));
        s.push_back(finish);
        s.insert(s.end(), tail.begin(), tail.end());
    }
    f->body = k.blkc(s);
    k.done(f);
}

void define_ref_loop_cases()
{
    lc("ref_local_goto_beside_late_cell",
       "a `goto` out of a predicate loop to a label of the same block, with a cell declared after the label: the jump leaves no scope with a cell, verified",
       [=](Kit& k)
       {
           ref_goto_late(k, false);
       });
    rc("refrej_goto_out_late_cell", "with a `goto` to a label outside it, while the local 'late' stays in the frame",
       [=](Kit& k)
       {
           ref_goto_late(k, true);
       });
    lc("ref_local_push_loop",
       "`push(&head)` three times in a loop with `invariant(nodes(head) && .. && nodes_count(head) == i)`, then `dispose(head)`: every row holds",
       [=](Kit& k)
       {
           ref_loop(k, 0);
       });
    lc("ref_local_push_loop_no_instance_at_entry",
       "the loop begins without `nodes(head)` (no `fold`): the held row fails",
       [=](Kit& k)
       {
           const RefLoop p {ref_loop(k, 1)};
           k.fail("permission", p.inv, 1U, "", "which the function does not hold when the loop begins");
       });
    lc("ref_local_push_loop_dropped_no_fold",
       "the body sets `head = NULL` and folds nothing before `push`: the callee's `nodes(head)` is missing at the call",
       [=](Kit& k)
       {
           k.fail("permission", ref_loop(k, 2).call, 1U, "",
                  "which needs `nodes(head)`, which this function does not hold");
       });
    lc("ref_local_push_loop_old_list_dropped",
       "the body sets `head = NULL` and folds `nodes(NULL)`: the list the cell held is still held at the back edge (`leak`)",
       [=](Kit& k)
       {
           k.fail("leak", ref_loop(k, 3).body_end, 1U, "", "still holds a `nodes` that the loop does not carry");
       });
    lc("ref_local_push_loop_count_wrong", "`nodes_count(head) == i + 1` fails when the loop begins",
       [=](Kit& k)
       {
           k.fail("invariant-entry", ref_loop(k, 4).count_clause);
       });
    lc("ref_local_push_loop_cell_consumed",
       "`consume(&head)` before the loop keeps the cell: the framing row of the instance's argument fails",
       [=](Kit& k)
       {
           k.fail("permission", ref_loop(k, 5).inv, 1U, "",
                  "this loop's invariant reads `head`, which this function does not hold");
       });
    lc("ref_local_push_loop_body_false", "`check false` in the body fails: the loop is not vacuous",
       [=](Kit& k)
       {
           k.fail("check", ref_loop(k, 6).where);
       });
    lc("ref_local_push_loop_after_false", "`check false` after the loop fails",
       [=](Kit& k)
       {
           k.fail("check", ref_loop(k, 7).where);
       });
    lc("ref_local_push_loop_leak", "the list is not disposed of: `leak`",
       [=](Kit& k)
       {
           k.fail("leak", ref_loop(k, 8).end, 1U, "", "may return while it still holds a `nodes`");
       });
    lc("ref_local_push_loop_condition_reads_cell",
       "the loop's condition reads `head` (`i < 3 && head != NULL`): verified",
       [=](Kit& k)
       {
           ref_loop(k, 9);
       });
    lc("ref_local_push_loop_beside_holder",
       "`invariant(nodes(head) && nodes(cur))`, `cur` a pointer variable: the counted row of record 0074 item 10, verified",
       [=](Kit& k)
       {
           ref_loop(k, 10);
       });
    lc("ref_local_push_loop_beside_its_alias",
       "the same with `cur` a copy of `head`'s value: the pair is one object twice, refused at the loop's entry",
       [=](Kit& k)
       {
           k.fail("permission", ref_loop(k, 11).second, 1U, "", "held once each");
       });
    lc("ref_local_framed_by_loop",
       "a predicate loop that does not name `head` leaves its cell and list in the frame: after the loop `head` is disposed of",
       [=](Kit& k)
       {
           ref_frame(k, 0);
       });
    lc("ref_local_framed_by_loop_with_inner_loop",
       "an ordinary loop inside the predicate loop that leaves `head` in the frame: verified",
       [=](Kit& k)
       {
           ref_frame(k, 4);
       });
    lc("ref_local_framed_by_loop_leak", "the framed list is not disposed of: `leak`",
       [=](Kit& k)
       {
           k.fail("leak", ref_frame(k, 1), 1U, "", "may return while it still holds a `nodes`");
       });
    lc("ref_local_framed_by_loop_return",
       "`head` is disposed of before a loop with a `return` that does not name it: verified",
       [=](Kit& k)
       {
           ref_frame(k, 2);
       });
    lc("ref_local_framed_by_loop_return_leak", "a `return` in the loop that drops the framed list: `leak`",
       [=](Kit& k)
       {
           k.fail("leak", ref_frame(k, 3), 1U, "", "may return while it still holds a `nodes`");
       });
    ref_rej("named_without_instance", "without an instance over it in its invariant", 1);
    ref_rej("two_cells", "instances over two cells", 2);
    ref_rej("other_predicate", "other than one more instance of the same predicate", 3);
    ref_rej("second_cell_without_instance", "names the local 'other'", 4);
    ref_rej("three_instances", "other than one more instance of the same predicate", 5);
    ref_rej("measure_getter", "a measure never but the application of a getter alone", 6);
    ref_rej("goto_out_framed", "with a `goto` to a label outside it", 7);
    ref_rej("two_instances_one_cell", "two instances over the local 'head'", 8);
    ref_rej("list_instance", "holds a list instance of `owning` fields over the local 'head'", 9);
}

} // namespace
