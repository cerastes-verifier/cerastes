// (included by selftest.cpp) M4.7 session 7, Part B2 (record 0076 item 23): a predicate loop in a function that holds `owns(*n) && nodes(*n)`.  Cases `ref_place_*`: each verifies, its twins fail at the row they
// name; `refprej_*` are the rules of `check_program`.  Built with `ListKit` of selftest_cases51.inc, `pl_owns` of selftest_cases85.inc and `RefKit` of selftest_cases95.inc.
namespace {

// The written atom and the instance of a loop's invariant over `*n`, as the body reads it
const Expr* rp_cell(Kit& k, const Var* n)
{
    return k.b.text(k.deref(k.pn(n)), "*n");
}
const Expr* rp_owns(Kit& k, const Var* n)
{
    return k.b.atom(AtomKind::Owns, k.pn(n), -1, k.at());
}
const Expr* rp_inst(Kit& k, const Function* pred, const Var* n)
{
    return k.b.instance(pred, rp_cell(k, n), pred->c_name + "(*n)", k.at());
}
const Expr* rp_count(Kit& k, const ListKit& l, const Var* n)
{
    return k.b.apply(l.count, {rp_cell(k, n)}, "nodes_count(*n)", k.at());
}
// `cerastes_old_value(nodes_count(*n))`: the contract's own argument (the entry state, the read of `*n` included)
const Expr* rp_old_count(Kit& k, const ListKit& l, Function* f, int i = 0)
{
    return k.b.old_value(pl_count(k, l, pl_cell(k, f, i)), "cerastes_old_value(nodes_count(*n))", k.at());
}

struct RefPlace
{
    SrcLoc where;
    SrcLoc inv;
    SrcLoc second;
    SrcLoc count_clause;
    SrcLoc call;
    SrcLoc body_end;
    SrcLoc ens_clause;
    SrcLoc end;
};

// `void fill(struct node **n) requires(owns(*n) && nodes(*n) && len(*n) < 90) ensures(owns(*n) && nodes(*n) && len(*n) == old(len(*n)) + 3)`: `push(n)` three times in a loop whose invariant is
// `owns(*n) && nodes(*n) && 0 <= i && i <= 3 && len(*n) == old(len(*n)) + i`.  Modes: 0 verifies; 1 an iteration ends with `*n = NULL` and no `fold` (the held row at the back edge); 2 the same with
// `fold(nodes(NULL))` (the old list is dropped, `leak`); 3 the count clause is off by one; 4 `consume(n)` before the loop keeps the cell (the framing row); 5 `check false` after the loop; 6 `check
// false` in the body; 7 an early `return` in the loop (verifies; ensures `old(len) <= len(*n)`); 8 the condition reads `*n` (verifies); 9 a second list `cur` beside it (`nodes(*n) && nodes(cur)`:
// verifies); 10 the same with `cur` a copy of `*n` (the pair is one object twice)
RefPlace ref_place(Kit& k, int mode)
{
    const RefKit r {ref_kit(k)};
    const ListKit& l {r.l};
    RefPlace out;
    Function* f {k.fn("fill", k.vd, {{"n", k.ptr(l.SP)}})};
    const Var* n {f->param_var(0)};
    k.req(f, k.land(pl_owns(k, f), k.land(pl_inst(k, l.nodes, pl_cell(k, f)),
                                          k.lt(pl_count(k, l, pl_cell(k, f)), k.num(k.i32, "90")))));
    const Expr* grown {mode == 7
                           ? k.le(rp_old_count(k, l, f), pl_count(k, l, pl_cell(k, f)))
                           : k.eq(pl_count(k, l, pl_cell(k, f)), k.add(rp_old_count(k, l, f), k.num(k.i32, "3")))};
    out.ens_clause = grown->loc;
    k.ens(f, k.land(pl_owns(k, f), k.land(pl_inst(k, l.nodes, pl_cell(k, f)), grown)));
    Var* i {k.local(f, "i", k.i32)};
    std::vector<const Stmt*> s {k.decl(i, k.num(k.i32, "0"))};
    const Var* cur {nullptr};
    if (mode == 9 || mode == 10)
    {
        Var* c {k.local(f, "cur", l.SP)};
        s.push_back(mode == 9 ? k.decl(c, k.call(r.make, {})) : k.decl(c, rp_cell(k, n)));
        cur = c;
    }
    if (mode == 4)
    {
        s.push_back(k.es(k.call(r.consume, {k.pn(n)})));
    }
    const Expr* atom {rp_owns(k, n)};
    const Expr* inst {rp_inst(k, l.nodes, n)};
    out.inv = inst->loc;
    const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
    const Expr* clause {
        k.eq(rp_count(k, l, n), k.add(rp_old_count(k, l, f), mode == 3 ? k.add(k.v(i), k.num(k.i32, "1")) : k.v(i)))};
    const Expr* inv {k.land(atom, inst)};
    if (cur != nullptr)
    {
        const Expr* second {ref_inst(k, l, k.pn(cur))};
        out.second = second->loc;
        inv = k.land(inv, second);
    }
    inv = k.land(k.land(inv, range), clause);
    std::vector<const Stmt*> body;
    if (mode == 6)
    {
        const Stmt* q {k.chk(k.no())};
        out.where = q->loc;
        body.push_back(q);
    }
    const Expr* pushed {k.call(r.push, {k.pn(n)})};
    out.call = pushed->loc;
    body.push_back(k.es(pushed));
    if (mode == 1 || mode == 2)
    {
        body.push_back(k.store(k.pn(n), k.nul(l.SP)));
        if (mode == 2)
        {
            body.push_back(k.b.fold_stmt(pred_inst(k, l.nodes, k.nul(l.SP)), k.at()));
        }
    }
    if (mode == 7)
    {
        std::vector<const Stmt*> ret {k.ret(nullptr)};
        body.push_back(k.iff(k.eq(k.v(i), k.num(k.i32, "1")), k.blk(ret)));
    }
    body.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
    const Expr* cond {k.lt(k.v(i), k.num(k.i32, "3"))};
    if (mode == 8)
    {
        cond = k.land(k.lt(k.v(i), k.num(k.i32, "3")),
                      k.lor(k.eq(rp_cell(k, n), k.nul(l.SP)), k.ne(rp_cell(k, n), k.nul(l.SP))));
    }
    const Stmt* loop_body {k.blkc(body)};
    out.body_end = loop_body->end_loc;
    const Clause invariant {k.cl(inv)};
    out.count_clause = invariant.loc;
    s.push_back(k.whl(cond, {invariant}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, loop_body));
    if (mode == 5)
    {
        const Stmt* q {k.chk(k.no())};
        out.where = q->loc;
        s.push_back(q);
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

// The frame case (tests/memory/negative/pred_place_reject_predicate_loop.c): `walk(n)` (`owns(*n) && nodes(*n)`, and `owns(*n) && *n == NULL`) walks its own `cur` and never names `n` in the loop.
// Modes: 0 verifies; 1 without `*n = NULL` (the `ensures` fails); 2 `check false` at the start of the body; 3 after the loop; 4 at the function's end; 5 `check false` at the end of the body
RefPlace ref_place_frame(Kit& k, int mode)
{
    const RefKit r {ref_kit(k)};
    const ListKit& l {r.l};
    RefPlace out;
    Function* f {k.fn("walk", k.vd, {{"n", k.ptr(l.SP)}})};
    const Var* n {f->param_var(0)};
    k.req(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
    const Expr* null_at_end {k.eq(pl_cell(k, f), k.nul(l.SP))};
    k.ens(f, k.land(pl_owns(k, f), null_at_end));
    out.ens_clause = f->ensures_.back().loc;
    Var* cur {k.local(f, "cur", l.SP)};
    Var* next {k.local(f, "next", l.SP)};
    std::vector<const Stmt*> s {k.decl(cur, rp_cell(k, n))};
    std::vector<const Stmt*> body;
    if (mode == 2)
    {
        const Stmt* q {k.chk(k.no())};
        out.where = q->loc;
        body.push_back(q);
    }
    body.push_back(k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(cur)), k.at()));
    body.push_back(k.decl(next, k.leaf(k.pn(cur), 1)));
    body.push_back(k.es(k.call(r.fr, {k.pn(cur)})));
    body.push_back(k.asg(cur, k.pn(next)));
    if (mode == 5)
    {
        const Stmt* q {k.chk(k.no())};
        out.where = q->loc;
        body.push_back(q);
    }
    const Expr* inv {ref_inst(k, l, k.pn(cur))};
    s.push_back(k.whl(k.ne(k.pn(cur), k.nul(l.SP)), {k.cl(inv)}, {k.cl(ref_count(k, l, k.pn(cur), "nodes_count(cur)"))},
                      k.blkc(body)));
    if (mode == 3)
    {
        const Stmt* q {k.chk(k.no())};
        out.where = q->loc;
        s.push_back(q);
    }
    s.push_back(k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(cur)), k.at()));
    if (mode != 1)
    {
        s.push_back(k.store(k.pn(n), k.nul(l.SP)));
    }
    if (mode == 4)
    {
        const Stmt* q {k.chk(k.no())};
        out.where = q->loc;
        s.push_back(q);
    }
    f->body = k.blkc(s);
    k.done(f);
    out.end = f->end_loc;
    return out;
}

// A `return` in a loop that leaves `*n` in the frame (a branch that named `n` would need the pair).  Modes: 0 verifies; 1 the `ensures` claims one node more (fails at the landing); 2 `check false`
// before the `return`
RefPlace ref_place_frame_return(Kit& k, int mode)
{
    const RefKit r {ref_kit(k)};
    const ListKit& l {r.l};
    RefPlace out;
    Function* f {k.fn("walk", k.vd, {{"n", k.ptr(l.SP)}})};
    k.req(f, k.land(pl_owns(k, f), k.land(pl_inst(k, l.nodes, pl_cell(k, f)),
                                          k.lt(pl_count(k, l, pl_cell(k, f)), k.num(k.i32, "90")))));
    const Expr* kept {pl_inst(k, l.nodes, pl_cell(k, f))};
    if (mode == 1)
    {
        kept = k.land(kept, k.eq(pl_count(k, l, pl_cell(k, f)), k.add(rp_old_count(k, l, f), k.num(k.i32, "1"))));
    }
    k.ens(f, k.land(pl_owns(k, f), kept));
    out.ens_clause = f->ensures_.back().loc;
    Var* i {k.local(f, "i", k.i32)};
    Var* cur {k.local(f, "cur", l.SP)};
    std::vector<const Stmt*> s {k.decl(cur, k.call(r.make, {})), k.decl(i, k.num(k.i32, "0"))};
    std::vector<const Stmt*> ret;
    ret.push_back(k.es(k.call(r.dispose, {k.pn(cur)})));
    if (mode == 2)
    {
        const Stmt* q {k.chk(k.no())};
        out.where = q->loc;
        ret.push_back(q);
    }
    const Stmt* early {k.ret(nullptr)};
    out.call = early->loc;
    ret.push_back(early);
    std::vector<const Stmt*> body {k.iff(k.eq(k.v(i), k.num(k.i32, "1")), k.blkc(ret)),
                                   k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))};
    const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
    s.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.land(ref_inst(k, l, k.pn(cur)), range))},
                      {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blkc(body)));
    s.push_back(k.es(k.call(r.dispose, {k.pn(cur)})));
    f->body = k.blkc(s);
    k.done(f);
    out.end = f->end_loc;
    return out;
}

// Two places, both pairs; the loop names `a` alone (`push(a)`), `b`'s cell and list stay in the frame.  Modes: 0 verifies; 1 the `ensures` claims one node more at `*b` than at the entry
RefPlace ref_place_two(Kit& k, int mode)
{
    const RefKit r {ref_kit(k)};
    const ListKit& l {r.l};
    RefPlace out;
    Function* f {k.fn("fill", k.vd, {{"a", k.ptr(l.SP)}, {"b", k.ptr(l.SP)}})};
    const Var* a {f->param_var(0)};
    k.req(f, k.land(k.land(pl_owns(k, f, 0), pl_inst(k, l.nodes, pl_cell(k, f, 0))),
                    k.land(k.land(pl_owns(k, f, 1, 1), pl_inst(k, l.nodes, pl_cell(k, f, 1))),
                           k.land(k.lt(pl_count(k, l, pl_cell(k, f, 0)), k.num(k.i32, "90")),
                                  k.lt(pl_count(k, l, pl_cell(k, f, 1)), k.num(k.i32, "90"))))));
    const Expr* kept {k.land(k.land(pl_owns(k, f, 0), pl_inst(k, l.nodes, pl_cell(k, f, 0))),
                             k.land(pl_owns(k, f, 1, 1), pl_inst(k, l.nodes, pl_cell(k, f, 1))))};
    if (mode == 1)
    {
        kept = k.land(kept, k.eq(pl_count(k, l, pl_cell(k, f, 1)), k.add(rp_old_count(k, l, f, 1), k.num(k.i32, "1"))));
    }
    else
    {
        kept = k.land(kept, k.eq(pl_count(k, l, pl_cell(k, f, 1)), rp_old_count(k, l, f, 1)));
    }
    k.ens(f, kept);
    Var* i {k.local(f, "i", k.i32)};
    std::vector<const Stmt*> s {k.decl(i, k.num(k.i32, "0"))};
    std::vector<const Stmt*> body {k.es(k.call(r.push, {k.pn(a)}))};
    body.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
    const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
    const Expr* bound {k.eq(rp_count(k, l, a), k.add(rp_old_count(k, l, f), k.v(i)))};
    s.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "3")),
                      {k.cl(k.land(k.land(k.land(rp_owns(k, a), rp_inst(k, l.nodes, a)), range), bound))},
                      {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blkc(body)));
    f->body = k.blkc(s);
    k.done(f);
    out.end = f->end_loc;
    return out;
}

// A rejected loop in `run(struct node **n, struct node **m)` with the pair over `*n` in its `requires` (mode 1: the pair's atom alone; mode 9: nothing).  `run` holds a plain `cur`
void ref_place_rej(const std::string& name, const std::string& must, int mode)
{
    rc("refprej_" + name, must,
       [=](Kit& k)
       {
           const RefKit r {ref_kit(k)};
           const ListKit& l {r.l};
           Function* marks {nullptr};
           if (mode == 11 || mode == 16)
           {
               marks = pred_make(k, "marks", l.SP);
               predbody_nullable(marks);
               predbody_nest(marks, marks);
           }
           Function* f {k.fn("run", k.vd, {{"n", k.ptr(l.SP)}, {"m", k.ptr(l.SP)}, {"q", k.ptr(l.SP)}})};
           const Var* n {f->param_var(0)};
           const Var* m {f->param_var(1)};
           const Var* q {f->param_var(2)};
           if (mode == 1)
           {
               k.req(f, pl_owns(k, f));
           }
           else if (mode != 9)
           {
               k.req(f, k.land(pl_owns(k, f), pl_inst(k, l.nodes, pl_cell(k, f))));
           }
           if (mode == 7 || mode == 12)
           {
               k.req(f, k.land(pl_owns(k, f, 1, 1), pl_inst(k, l.nodes, pl_cell(k, f, 1))));
           }
           Var* i {k.local(f, "i", k.i32)};
           Var* cur {k.local(f, "cur", l.SP)};
           std::vector<const Stmt*> s {k.decl(i, k.num(k.i32, "0")), k.decl(cur, k.nul(l.SP))};
           const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
           const Expr* inv {k.land(k.land(rp_owns(k, n), rp_inst(k, l.nodes, n)), range)};
           std::vector<Clause> measure {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))};
           std::vector<const Stmt*> body {k.es(k.call(r.push, {k.pn(n)})), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))};
           switch (mode)
           {
               case 1:
                   // the lone atom in the `requires`: the loop's own `cur`
                   inv = k.land(ref_inst(k, l, k.pn(cur)), range);
                   body = {k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))};
                   break;
               case 2:
                   // the atom without the instance (the instance over `cur` makes it a predicate loop)
                   inv = k.land(k.land(rp_owns(k, n), ref_inst(k, l, k.pn(cur))), range);
                   break;
               case 3:
                   // the instance without the atom
                   inv = k.land(rp_inst(k, l.nodes, n), range);
                   break;
               case 4:
                   // the atom after the instance
                   inv = k.land(k.land(rp_inst(k, l.nodes, n), rp_owns(k, n)), range);
                   break;
               case 5:
                   // the atom twice
                   inv = k.land(k.land(k.land(rp_owns(k, n), rp_owns(k, n)), rp_inst(k, l.nodes, n)), range);
                   break;
               case 6:
                   // `n` assigned after the loop
                   break;
               case 7:
                   // two places
                   inv = k.land(k.land(k.land(rp_owns(k, n), rp_inst(k, l.nodes, n)),
                                       k.land(rp_owns(k, m), rp_inst(k, l.nodes, m))),
                                range);
                   body.push_back(k.es(k.call(r.push, {k.pn(m)})));
                   break;
               case 8:
                   // the getter as the measure
                   measure = {k.cl(rp_count(k, l, n))};
                   break;
               case 10:
                   // a `goto` out of a loop that leaves `*n` in the frame
                   inv = k.land(ref_inst(k, l, k.pn(cur)), range);
                   break;
               case 11:
                   // another predicate over `*n`
                   inv = k.land(k.land(rp_owns(k, n), rp_inst(k, marks, n)), range);
                   break;
               case 12:
                   // one place named, but the instance over another cell's place as the second
                   inv = k.land(k.land(k.land(rp_owns(k, n), rp_inst(k, l.nodes, n)), rp_inst(k, l.nodes, m)), range);
                   break;
               case 13:
                   // two instances over `*n`
                   inv = k.land(k.land(k.land(rp_owns(k, n), rp_inst(k, l.nodes, n)), rp_inst(k, l.nodes, n)), range);
                   break;
               case 14:
                   // the getter over `*n` before the loop's instance
                   inv = k.land(k.land(k.eq(rp_count(k, l, n), k.num(k.i32, "0")), rp_owns(k, n)),
                                k.land(rp_inst(k, l.nodes, n), range));
                   break;
               case 15:
                   // an instance over the place of a parameter whose `requires` holds no pair
                   inv = k.land(k.land(rp_owns(k, q), rp_inst(k, l.nodes, q)), range);
                   break;
               case 16:
                   // beside the instance over `*n`, an instance of another predicate over a pointer variable
                   inv = k.land(k.land(k.land(rp_owns(k, n), rp_inst(k, l.nodes, n)), pred_inst(k, marks, k.pn(cur))),
                                range);
                   break;
               default:
                   break;
           }
           if (mode == 10)
           {
               const int id {k.jid()};
               body = {k.iff(k.eq(k.v(i), k.num(k.i32, "1")), k.blk({k.go(id)})),
                       k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))};
               s.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(inv)}, measure, k.blkc(body)));
               s.push_back(k.lab(id));
           }
           else
           {
               s.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(inv)}, measure, k.blkc(body)));
           }
           if (mode == 6)
           {
               s.push_back(k.asg(n, k.pn(m)));
           }
           f->body = k.blkc(s);
           k.done(f);
       });
}

void define_ref_place_loop_cases()
{
    lc("ref_place_push_loop",
       "`push(n)` three times in a loop with `invariant(owns(*n) && nodes(*n) && .. && len(*n) == old(len(*n)) + i)`: every row holds",
       [=](Kit& k)
       {
           ref_place(k, 0);
       });
    lc("ref_place_push_loop_no_fold", "an iteration ends with `*n = NULL` and no new `nodes(NULL)`: the held row fails",
       [=](Kit& k)
       {
           const RefPlace p {ref_place(k, 1)};
           k.fail("permission", p.body_end, 1U, "", "which the function does not hold when an iteration ends");
       });
    lc("ref_place_push_loop_old_list_dropped", "`*n = NULL; fold(nodes(NULL))`: the old list is still held (`leak`)",
       [=](Kit& k)
       {
           k.fail("leak", ref_place(k, 2).body_end, 1U, "", "still holds a `nodes` that the loop does not carry");
       });
    lc("ref_place_push_loop_count_wrong", "`len(*n) == old + i + 1` fails when the loop begins",
       [=](Kit& k)
       {
           k.fail("invariant-entry", ref_place(k, 3).count_clause);
       });
    lc("ref_place_push_loop_cell_consumed", "`consume(n)` before the loop keeps the cell: the framing row fails",
       [=](Kit& k)
       {
           k.fail("permission", ref_place(k, 4).inv, 1U, "",
                  "this loop's invariant reads `*n`, which this function does not hold");
       });
    lc("ref_place_push_loop_after_false", "`check false` after the loop fails",
       [=](Kit& k)
       {
           k.fail("check", ref_place(k, 5).where);
       });
    lc("ref_place_push_loop_body_false", "`check false` in the body fails: the loop is not vacuous",
       [=](Kit& k)
       {
           k.fail("check", ref_place(k, 6).where);
       });
    lc("ref_place_push_loop_return", "an early `return` in the loop: the landing has the `ensures` rows; verified",
       [=](Kit& k)
       {
           ref_place(k, 7);
       });
    lc("ref_place_push_loop_condition_reads_cell", "the loop's condition reads `*n`: verified",
       [=](Kit& k)
       {
           ref_place(k, 8);
       });
    lc("ref_place_push_loop_beside_holder",
       "`nodes(*n) && nodes(cur)`: the counted row of record 0074 item 10, verified",
       [=](Kit& k)
       {
           ref_place(k, 9);
       });
    lc("ref_place_push_loop_beside_its_alias", "`cur` a copy of `*n`: one object twice, refused at the loop's entry",
       [=](Kit& k)
       {
           // the list at `*n` is not null here: both conjuncts of the pair's one row fail
           Expect e {"permission", ref_place(k, 10).second.line, 1U, "", "held once each", -1};
           e.repeat = 2U;
           k.expects.push_back(e);
       });
    lc("ref_place_framed_by_loop",
       "a predicate loop that does not name `n` leaves `*n` and its list in the frame; `*n = NULL` after it: verified",
       [=](Kit& k)
       {
           ref_place_frame(k, 0);
       });
    lc("ref_place_framed_by_loop_ens", "the same without `*n = NULL`: the `ensures` fails",
       [=](Kit& k)
       {
           k.fail("postcondition", ref_place_frame(k, 1).end);
       });
    lc("ref_place_framed_by_loop_body_false", "`check false` at the start of the body",
       [=](Kit& k)
       {
           k.fail("check", ref_place_frame(k, 2).where);
       });
    lc("ref_place_framed_by_loop_body_end_false", "`check false` at the end of the body",
       [=](Kit& k)
       {
           k.fail("check", ref_place_frame(k, 5).where);
       });
    lc("ref_place_framed_by_loop_after_false", "`check false` after the loop",
       [=](Kit& k)
       {
           k.fail("check", ref_place_frame(k, 3).where);
       });
    lc("ref_place_framed_by_loop_end_false", "`check false` at the function's end",
       [=](Kit& k)
       {
           k.fail("check", ref_place_frame(k, 4).where);
       });
    lc("ref_place_framed_by_loop_return", "a `return` in the loop that leaves `*n` in the frame: verified",
       [=](Kit& k)
       {
           ref_place_frame_return(k, 0);
       });
    lc("ref_place_framed_by_loop_return_ens", "a wrong claim about `*n` in the `ensures`: it fails at the landing",
       [=](Kit& k)
       {
           // the claim is wrong on both ways out: the early `return`'s landing and the body's end each have the row
           // the claim is wrong on both ways out: at the early `return` and at the body's end
           const RefPlace p {ref_place_frame_return(k, 1)};
           k.fail("postcondition", p.call);
           k.fail("postcondition", p.end);
       });
    lc("ref_place_framed_by_loop_return_false", "`check false` before that `return`",
       [=](Kit& k)
       {
           k.fail("check", ref_place_frame_return(k, 2).where);
       });
    lc("ref_place_two_framed", "two places, the loop names `a` alone: `b` stays in the frame, verified",
       [=](Kit& k)
       {
           ref_place_two(k, 0);
       });
    lc("ref_place_two_framed_ens", "the same, claiming one node more at `*b`: the `ensures` fails",
       [=](Kit& k)
       {
           k.fail("postcondition", ref_place_two(k, 1).end);
       });
    ref_place_rej("lone_atom", "whose `requires` holds a permission atom", 1);
    ref_place_rej("atom_without_instance", "without an instance over `*n` in its invariant", 2);
    ref_place_rej("instance_without_atom", "does not hold `cerastes_owns(*n)`, unguarded and once", 3);
    ref_place_rej("atom_after_instance", "does not hold `cerastes_owns(*n)`, unguarded and once", 4);
    ref_place_rej("two_atoms", "does not hold `cerastes_owns(*n)`, unguarded and once", 5);
    ref_place_rej("assigned", "which the function assigns or takes the address of", 6);
    ref_place_rej("two_places", "instances over two cells", 7);
    ref_place_rej("measure_getter", "a measure never but the application of a getter alone", 8);
    ref_place_rej("no_requires", "which the `requires` of this function does not hold with", 9);
    ref_place_rej("goto_out_framed", "with a `goto` to a label outside it, while `*n` stays in the frame", 10);
    ref_place_rej("other_predicate", "an instance of another predicate than the `requires`", 11);
    ref_place_rej("second_place_beside", "does not hold `cerastes_owns(*m)`", 12);
    ref_place_rej("two_instances", "two instances over `*n`", 13);
    ref_place_rej("getter_before_instance", "in a loop invariant over a pointer variable that no instance", 14);
    ref_place_rej("unpaired_parameter", "which the `requires` of this function does not hold with", 15);
    ref_place_rej("other_predicate_beside",
                  "beside the instance over `*n`, other than one more instance of the same predicate", 16);
}

} // namespace
