// (included by selftest.cpp) M4.5f2 session 2, Part D (record 0070 items 9 to 12): predicates in loops and measures.  `pl_popn_loop`, `pl_dispose_loop` and `pl_len_measure` are S57 (d) and (e)
// (`popn.c`'s two loops, `nodes_get_sum`) written as VIR; the other `lc` cases are their small relatives, the `rc` cases are check_program's rules for a predicate loop, an instance, a getter and
// `cerastes_old_value` in an invariant and a getter as a measure, the `ru` cases the backstops of lowering (a program check_program refuses, lowered anyway: an internal error, never a verdict).
namespace {

// `struct cell { int x; }`, the read predicate `cell`, the getter `cell_value`, malloc, free and abort views, and `main`: what the small programs share
struct CellKit
{
    StructType* S {nullptr};
    Type SP;
    Function* P {nullptr};
    Function* g {nullptr};
    Function* ma {nullptr};
    Function* fr {nullptr};
    Function* ab {nullptr};
};

CellKit cell_kit(Kit& k, bool with_main = true)
{
    CellKit c;
    c.S = k.strukt("cell", {{"x", k.i32}});
    c.SP = k.ptr(k.st(c.S));
    c.P = pred_make(k, "cell", c.SP);
    c.g = getter_make(k, c.P, c.SP);
    c.ma = heap_alloc_view(k, "malloc", k.st(c.S), false);
    c.fr = heap_free_view(k, k.st(c.S));
    c.ab = k.abort_fn();
    if (with_main)
    {
        list_main(k);
    }
    return c;
}

// `struct node *pop(struct stack *s)` of S57 (a): requires stack(s) && 0 < stack_count(s) ensures stack(s) && stack_count(s) == old(stack_count(s)) - 1
Function* list_pop(Kit& k, const ListKit& l, Function* fr)
{
    const auto count_of = [&](Function* f)
    {
        return k.b.apply(l.scount, {k.F(f, 0)}, "stack_count(s)", k.at());
    };
    Function* pop {k.fn("pop", k.i32, {{"s", l.TP}})};
    k.req(pop, k.land(pred_inst(k, l.stack, k.F(pop, 0)), k.lt(k.num(k.i32, "0"), count_of(pop))));
    k.ens(pop,
          k.land(pred_inst(k, l.stack, k.F(pop, 0)),
                 k.eq(count_of(pop), k.sub(k.b.old_value(count_of(pop), "cerastes_old_value(stack_count(s))", k.at()),
                                           k.num(k.i32, "1")))));
    const Var* s {pop->param_var(0)};
    Var* h {k.local(pop, "h", l.SP)};
    Var* r {k.local(pop, "r", k.i32)};
    pop->body = k.blk({k.b.unfold_stmt(pred_inst(k, l.stack, k.pn(s)), k.at()), k.decl(h, k.leaf(k.pn(s), 0)),
                       k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(h)), k.at()), k.decl(r, k.leaf(k.pn(h), 0)),
                       k.lstore(k.pn(s), 0, k.leaf(k.pn(h), 1)), k.es(k.call(fr, {k.pn(h)})),
                       k.b.fold_stmt(pred_inst(k, l.stack, k.pn(s)), k.at()), k.ret(k.v(r))});
    k.done(pop);
    return pop;
}

// A function `f(c)` over the one-member `cell`, `requires cell(c) ensures cell(c)`, whose body is `i = 0; d = c; <loop>`; the loop is `while (i < 3) { i++ }` with the invariant and measure the mode names.
// 0 verifies: `cell(d) && 0 <= i && i <= 3 && cell_value(d) == cerastes_old_value(cell_value(c))` (`requires` also says `cell_value(c) == 0`), measure `3 - i`.  The refusals:
// 1 the instance under `||`; 2 over a `Formal`; 3 twice over `d`; 4 over an address-taken variable; 5 a pointer variable `e` used in the body that no instance holds; 6 a loop with no instance that folds and
// unfolds the outer `d`; 7 a function whose `requires` holds a permission atom (a loop that allocates, folds and frees); 8 an atom in the invariant; 9 an owning local; 10 the getter before its instance;
// 11 the getter over `e`; 12 the getter inside the measure's arithmetic; 13 the measure over `e`; 14 `old_value` over a local; 15 `old_value` of a parameter the function assigns; 16 `old_value` of a parameter
// whose instance the `requires` does not hold; 17 a getter in an invariant that holds no instance; 18 a `do ... while` loop of predicate shape; 19 a read through the holder in the invariant;
// 20 to 23 mode 0's program beside a cell local the loop does not name (audit D item 1: a predicate loop carries nothing but its holders): 20 an address-taken `int`, 21 a structure local, 22 an array local,
// 23 an address-taken parameter's copy; 25 a block atom in the `requires` (mode 7's program); 26 the instance under `!`; 27 the instance in the invariant of a `do ... while (0)`; 28 under `old`;
// 29 a `check` of the instance in the body; 32 an argument
// that is a member read; 33 an argument that is an `owning` local; 34 an argument of the wrong type; 35 a getter in the invariant of a `do ... while (0)`; 36 a `check` of the entry value in the body (the
// lowering's backstop: `cerastes_old_value` in a `check`); 37 the loop assigns its holder (verifies)
void loop_program(Kit& k, int mode, SrcLoc* where = nullptr)
{
    const CellKit c {cell_kit(k)};
    const bool atom_mode {mode == 7 || mode == 8 || mode == 25};
    Function* f {k.fn("f", k.vd, {{"c", atom_mode ? k.ptr(k.i32) : c.SP}})};
    Var* i {k.local(f, "i", k.i32)};
    Var* d {k.local(f, "d", c.SP)};
    Var* e {k.local(f, "e", c.SP)};
    const auto app = [&](const Expr* arg)
    {
        return k.b.apply(c.g, {arg}, "cell_value(c)", k.at());
    };
    const auto zero = [&](const Expr* v)
    {
        return k.eq(v, k.num(k.i32, "0"));
    };
    const auto inst_d = [&]()
    {
        return pred_inst(k, c.P, k.pn(d));
    };
    const auto bump = [&]()
    {
        return k.asg(i, k.add(k.v(i), k.num(k.i32, "1")));
    };
    const Expr* entry_value {k.b.old_value(app(k.F(f, 0)), "cerastes_old_value(cell_value(c))", k.at())};
    if (mode == 16)
    {
        // no instance in the `requires`
    }
    else if (atom_mode)
    {
        // the contract holds no instance: the loop is in a function that holds a permission atom
    }
    else
    {
        k.req(f, k.land(pred_inst(k, c.P, k.F(f, 0)), zero(app(k.F(f, 0)))));
        if (mode != 37)
        {
            k.ens(f, pred_inst(k, c.P, k.F(f, 0)));
        }
    }
    std::vector<Clause> inv;
    std::vector<Clause> measure {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))};
    std::vector<const Stmt*> body;
    std::vector<const Stmt*> before {k.decl(i, k.num(k.i32, "0")), k.decl(d, k.pn(f->param_var(0)))};
    const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
    switch (mode)
    {
        case 0:
            inv.push_back(k.cl(k.land(k.land(inst_d(), range), k.eq(app(k.pn(d)), entry_value))));
            break;
        case 1:
            inv.push_back(k.cl(k.lor(inst_d(), k.eq(k.v(i), k.num(k.i32, "0")))));
            break;
        case 2:
            inv.push_back(k.cl(k.land(pred_inst(k, c.P, k.F(f, 0)), range)));
            break;
        case 3:
            inv.push_back(k.cl(k.land(k.land(inst_d(), inst_d()), range)));
            break;
        case 4:
        {
            Var* q {k.cell(f, "q", c.SP)};
            before.push_back(k.decl(q, k.pn(d)));
            inv.push_back(k.cl(k.land(pred_inst(k, c.P, k.pn(q)), range)));
            break;
        }
        case 5:
            before.push_back(k.decl(e, k.pn(d)));
            inv.push_back(k.cl(k.land(inst_d(), range)));
            body.push_back(k.chk(k.ne(k.pn(e), k.nul(c.SP))));
            break;
        case 6:
            inv.push_back(k.cl(range));
            body.push_back(k.b.unfold_stmt(inst_d(), k.at()));
            body.push_back(k.b.fold_stmt(inst_d(), k.at()));
            break;
        case 10:
            inv.push_back(k.cl(k.land(k.land(zero(app(k.pn(d))), inst_d()), range)));
            break;
        case 11:
            before.push_back(k.decl(e, k.pn(d)));
            inv.push_back(k.cl(k.land(k.land(inst_d(), zero(app(k.pn(e)))), range)));
            break;
        case 12:
            inv.push_back(k.cl(k.land(inst_d(), range)));
            measure = {k.cl(k.add(app(k.pn(d)), k.sub(k.num(k.i32, "3"), k.v(i))))};
            break;
        case 13:
            before.push_back(k.decl(e, k.pn(d)));
            inv.push_back(k.cl(k.land(inst_d(), range)));
            measure = {k.cl(app(k.pn(e)))};
            break;
        case 14:
            inv.push_back(k.cl(k.land(k.land(inst_d(), range),
                                      zero(k.b.old_value(app(k.pn(d)), "cerastes_old_value(cell_value(d))", k.at())))));
            break;
        case 15:
            before.push_back(k.asg(f->param_var(0), k.pn(d)));
            inv.push_back(k.cl(k.land(k.land(inst_d(), range), zero(entry_value))));
            break;
        case 16:
            inv.push_back(k.cl(k.land(k.land(inst_d(), range), zero(entry_value))));
            break;
        case 17:
            inv.push_back(k.cl(k.land(range, zero(app(k.pn(d))))));
            break;
        case 19:
        {
            // a read of memory through the holder in the invariant: the loop holds no place for it
            const Expr* rd {k.leaf(k.pn(d), 0)};
            if (where != nullptr)
            {
                *where = rd->loc;
            }
            inv.push_back(k.cl(k.land(k.land(inst_d(), range), k.le(k.num(k.i32, "0"), rd))));
            break;
        }
        case 20:
        case 21:
        case 22:
        case 23:
        {
            // mode 0's program beside a cell the loop does not name
            inv.push_back(k.cl(k.land(k.land(inst_d(), range), k.eq(app(k.pn(d)), entry_value))));
            if (mode == 20)
            {
                before.push_back(k.decl(k.cell(f, "q", k.i32), k.num(k.i32, "0")));
            }
            else if (mode == 21)
            {
                before.push_back(k.decl(k.scell(f, "sv", c.S), nullptr));
            }
            else if (mode == 22)
            {
                before.push_back(k.decl(k.cell(f, "av", k.prog.array_of(k.i32, 3U)), nullptr));
            }
            else
            {
                f->mark_address_taken(f->param_var(0));
            }
            break;
        }
        case 26:
            inv.push_back(k.cl(k.land(k.lnot(inst_d()), range)));
            break;
        case 27:
        case 35:
            inv.push_back(k.cl(mode == 27 ? k.land(inst_d(), range) : k.land(range, zero(app(k.pn(d))))));
            break;
        case 28:
            inv.push_back(k.cl(k.land(k.old(inst_d()), range)));
            break;
        case 29:
            inv.push_back(k.cl(k.land(inst_d(), range)));
            body.push_back(k.chk(inst_d()));
            break;
        case 32:
        {
            StructType* L {k.strukt("link", {{"p", c.SP}})};
            Var* lk {k.local(f, "lk", k.ptr(k.st(L)))};
            before.push_back(k.decl(lk, k.nul(k.ptr(k.st(L)))));
            inv.push_back(k.cl(k.land(pred_inst(k, c.P, k.leaf(k.pn(lk), 0)), range)));
            break;
        }
        case 33:
        {
            Var* ow {k.local(f, "ow", c.SP)};
            ow->owning = true;
            before.push_back(k.decl(ow, k.nul(c.SP)));
            inv.push_back(k.cl(k.land(pred_inst(k, c.P, k.pn(ow)), range)));
            break;
        }
        case 34:
        {
            Var* w {k.local(f, "w", k.ptr(k.i32))};
            before.push_back(k.decl(w, k.nul(k.ptr(k.i32))));
            inv.push_back(k.cl(k.land(pred_inst(k, c.P, k.pn(w)), range)));
            break;
        }
        case 36:
            inv.push_back(k.cl(k.land(inst_d(), range)));
            body.push_back(k.chk(zero(entry_value)));
            break;
        case 37:
            // the function does not return the instance (`d` is not known to be `c` after the loop): it unfolds and frees the block
            inv.push_back(k.cl(k.land(k.land(inst_d(), range), k.eq(app(k.pn(d)), entry_value))));
            body.push_back(k.asg(d, k.pn(d)));
            break;
        default:
            inv.push_back(k.cl(range));
            break;
    }
    if (mode == 7 || mode == 8 || mode == 9 || mode == 25)
    {
        // the loop that allocates, folds and frees its own block: it holds a `fold`, so it is a predicate loop with no instance of its own to carry
        Var* t {k.local(f, "t", c.SP)};
        body = {k.decl(t, k.call(c.ma, {})),
                k.iff(k.eq(k.pn(t), k.nul(c.SP)), k.blk({k.es(k.call(c.ab, {}))})),
                k.lstore(k.pn(t), 0, k.num(k.i32, "0")),
                k.b.fold_stmt(pred_inst(k, c.P, k.pn(t)), k.at()),
                k.b.unfold_stmt(pred_inst(k, c.P, k.pn(t)), k.at()),
                k.es(k.call(c.fr, {k.pn(t)}))};
        before = {k.decl(i, k.num(k.i32, "0"))};
        inv = {k.cl(range)};
        if (mode == 8)
        {
            const Var* q {f->param_var(0)};
            inv = {k.cl(k.land(range, k.b.atom(AtomKind::Reads, k.pn(q), 0, k.at())))};
        }
        if (mode == 9)
        {
            Var* ow {k.local(f, "ow", c.SP)};
            ow->owning = true;
            before.push_back(k.decl(ow, k.nul(c.SP)));
        }
    }
    if (atom_mode)
    {
        // `f(q: struct cell *)` reads `*q`: the atom is a place the loop would carry beside the loop's instances
        const AtomKind ak {mode == 25 ? AtomKind::OwnsBlock : AtomKind::Reads};
        const int depth {mode == 25 ? -1 : 0};
        k.req(f, k.b.atom(ak, k.F(f, 0), depth, k.at()));
        k.ens(f, k.b.atom(ak, k.F(f, 0), depth, k.at()));
    }
    body.push_back(bump());
    const Stmt* loop_stmt {mode == 18 ? k.loop(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.land(inst_d(), range))},
                                               measure, k.blk(body), nullptr, LoopForm::DoWhile, k.jid())
                           : (mode == 27 || mode == 35)
                               ? k.loop(k.no(), inv, {}, k.blk(body), nullptr, LoopForm::DoOnce, k.jid())
                               : k.whl(k.lt(k.v(i), k.num(k.i32, "3")), inv, measure, k.blk(body))};
    before.push_back(loop_stmt);
    if (mode == 37)
    {
        before.push_back(k.b.unfold_stmt(inst_d(), k.at()));
        before.push_back(k.es(k.call(c.fr, {k.pn(d)})));
    }
    f->body = (mode >= 20 && mode <= 22) ? k.blkc(before) : k.blk(before);
    k.done(f);
}

// `f(c, c2)` over the one-member `cell` whose loop's invariant holds two instances (audit D item 2: a user error at a unit row ends its path although two instances are held).
// modes: 0 `requires cell(c) && cell(c2)`, `d = c`, `e = c2`, the loop holds `cell(d) && cell(e)` and only counts (verifies); 1 the loop holds `cell(d)` over `d = c3`, which the function does not
// hold (`d = NULL`), with two instances held: the entry row of the held instance fails (one `permission`); 2 the loop's body unfolds `cell(e)`: the back-edge row of the second instance fails (one `permission`).
// `where` receives the position the failing rows stand at
void two_cells_program(Kit& k, int mode, SrcLoc* where = nullptr)
{
    const CellKit c {cell_kit(k)};
    Function* f {k.fn("f", k.vd, {{"c", c.SP}, {"c2", c.SP}})};
    Var* i {k.local(f, "i", k.i32)};
    Var* d {k.local(f, "d", c.SP)};
    Var* e {k.local(f, "e", c.SP)};
    k.req(f, k.land(pred_inst(k, c.P, k.F(f, 0)), pred_inst(k, c.P, k.F(f, 1))));
    k.ens(f, k.land(pred_inst(k, c.P, k.F(f, 0)), pred_inst(k, c.P, k.F(f, 1))));
    const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
    const Expr* inst_d {pred_inst(k, c.P, k.pn(d))};
    const Expr* inst_e {pred_inst(k, c.P, k.pn(e))};
    std::vector<const Stmt*> body;
    if (mode == 2)
    {
        body.push_back(k.b.unfold_stmt(pred_inst(k, c.P, k.pn(e)), k.at()));
    }
    body.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
    const Stmt* body_block {k.blkc(body)};
    const Expr* inv {mode == 1 ? k.land(inst_d, range) : k.land(k.land(inst_d, inst_e), range)};
    if (mode == 2 && where != nullptr)
    {
        *where = body_block->end_loc;
    }
    else if (mode == 1 && where != nullptr)
    {
        *where = inst_d->loc;
    }
    f->body = k.blk(
        {k.decl(i, k.num(k.i32, "0")), k.decl(d, mode == 1 ? k.nul(c.SP) : k.pn(f->param_var(0))),
         k.decl(e, k.pn(f->param_var(1))),
         k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(inv)}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, body_block)});
    k.done(f);
}

// `main` holds the loop that allocates, folds, unfolds and frees its own block (a predicate loop with no holder), beside a global variable when `with_global` (audit D item 1: the entry function holds every
// global from `program_start`, a place its loop would carry)
void main_loop_program(Kit& k, bool with_global)
{
    const CellKit c {cell_kit(k, false)};
    if (with_global)
    {
        k.prog.add_global("g", k.i32, k.at(), nullptr);
    }
    Function* m {k.fn("main", k.i32)};
    k.prog.set_entry(m);
    Var* t {k.local(m, "t", c.SP)};
    Var* i {k.local(m, "i", k.i32)};
    m->body = k.blk(
        {k.decl(i, k.num(k.i32, "0")),
         k.whl(k.lt(k.v(i), k.num(k.i32, "3")),
               {k.cl(k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3"))))},
               {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
               k.blk({k.decl(t, k.call(c.ma, {})), k.iff(k.eq(k.pn(t), k.nul(c.SP)), k.blk({k.es(k.call(c.ab, {}))})),
                      k.lstore(k.pn(t), 0, k.num(k.i32, "0")), k.b.fold_stmt(pred_inst(k, c.P, k.pn(t)), k.at()),
                      k.b.unfold_stmt(pred_inst(k, c.P, k.pn(t)), k.at()), k.es(k.call(c.fr, {k.pn(t)})),
                      k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))})),
         k.ret(k.num(k.i32, "0"))});
    k.done(m);
}

void define_predicate_loop_cases()
{
    // ---- S57 (d), (e): popn.c's two loops and nodes_get_sum, as VIR ----
    // popn: `stack(s) && 0 <= i && i <= n && stack_count(s) == cerastes_old_value(stack_count(s)) - i`, measure `n - i`, the body `pop(s)`.  Modes: 0 verifies; 1 the invariant without the instance (the
    // loop cannot call pop: its `requires` instance is not held in the loop)
    const auto popn_program = [=](Kit& k)
    {
        const ListKit l {list_make(k)};
        Function* fr {heap_free_view(k, k.st(l.S))};
        Function* pop {list_pop(k, l, fr)};
        list_main(k);
        Function* popn {k.fn("stack_popn", k.vd, {{"s", l.TP}, {"n", k.i32}})};
        const auto count_of = [&](const Expr* arg)
        {
            return k.b.apply(l.scount, {arg}, "stack_count(s)", k.at());
        };
        k.req(popn, k.land(k.land(pred_inst(k, l.stack, k.F(popn, 0)), k.le(k.num(k.i32, "0"), k.F(popn, 1))),
                           k.le(k.F(popn, 1), count_of(k.F(popn, 0)))));
        k.ens(popn,
              k.land(pred_inst(k, l.stack, k.F(popn, 0)),
                     k.eq(count_of(k.F(popn, 0)),
                          k.sub(k.b.old_value(count_of(k.F(popn, 0)), "cerastes_old_value(stack_count(s))", k.at()),
                                k.F(popn, 1)))));
        const Var* s {popn->param_var(0)};
        const Var* n {popn->param_var(1)};
        Var* i {k.local(popn, "i", k.i32)};
        Var* t {k.local(popn, "t", k.i32)};
        const Expr* inv {k.land(
            k.land(k.land(pred_inst(k, l.stack, k.pn(s)), k.le(k.num(k.i32, "0"), k.v(i))), k.le(k.v(i), k.pn(n))),
            k.eq(count_of(k.pn(s)),
                 k.sub(k.b.old_value(count_of(k.F(popn, 0)), "cerastes_old_value(stack_count(s))", k.at()), k.v(i))))};
        popn->body =
            k.blk({k.decl(i, k.num(k.i32, "0")),
                   k.whl(k.lt(k.v(i), k.pn(n)), {k.cl(inv)}, {k.cl(k.sub(k.pn(n), k.v(i)))},
                         k.blk({k.decl(t, k.call(pop, {k.pn(s)})), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
        k.done(popn);
    };
    lc("pl_popn_loop",
       "S57 (d) stack_popn: the unit of `stack(s)` as an invariant line, the getter applied to it, `cerastes_old_value` of the entry count, the measure `n - i`, the rows at the entry and the back edge and both leak rows",
       [=](Kit& k)
       {
           popn_program(k);
           // the unit before every user line; the old value of the formal; the framing and leak rows in S57's order
           pb_has(
               k,
               "invariant ((v_s__0 != null) && acc(P_stack__1(v_s__0), write)) && acc(lvloc(block_of(v_s__0)).lv, write)",
               1U, 1U);
           pb_has(k, "old((p_s__0 == p_s__0) ? pg_stack_count__3(p_s__0) : 0)", 8U, 8U);
           pb_has(k, "decreases v_n__1 - v_i__2", 1U, 1U);
           pb_has(k, "assert forperm x: Ref [P_stack__1(x)] :: x == v_s__0", 1U, 1U);
           pb_has(k, "assert forperm x: Ref [P_nodes__0(x)] :: false", 4U, 4U);
           // S57's order at the back edge: the unit rows, the framing, the token row, then the rows of each predicate
           pb_has(
               k,
               "(perm(P_stack__1(v_s__0)) > none)\n    assert forperm t: Ref [t.tok] :: false\n    assert forperm x: Ref [P_nodes__0(x)] :: false\n    assert forperm x: Ref [P_stack__1(x)] :: x == v_s__0\n  }",
               1U, 1U);
       });

    // dispose: the unfold gives the list; the loop frees node by node under `nodes(n)`, measure `nodes_count(n)`
    lc("pl_dispose_loop",
       "S57 (d) stack_dispose: the instance of a nullable predicate as the invariant, the getter as the measure (`decreases (G ? pg(n) : 0)`), `unfold` and `free` in the body, the last `unfold` of the null instance after the loop, and the `perm <= write` row of the nullable instance",
       [=](Kit& k)
       {
           const ListKit l {list_make(k)};
           Function* fn {heap_free_view(k, k.st(l.S))};
           Function* fs {heap_free_view(k, k.st(l.T))};
           list_main(k);
           Function* dispose {k.fn("stack_dispose", k.vd, {{"s", l.TP}})};
           k.req(dispose, pred_inst(k, l.stack, k.F(dispose, 0)));
           const Var* s {dispose->param_var(0)};
           Var* n {k.local(dispose, "n", l.SP)};
           Var* next {k.local(dispose, "next", l.SP)};
           const Stmt* loop_stmt {
               k.whl(k.ne(k.pn(n), k.nul(l.SP)), {k.cl(pred_inst(k, l.nodes, k.pn(n)))},
                     {k.cl(k.b.apply(l.count, {k.pn(n)}, "nodes_count(n)", k.at()))},
                     k.blk({k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at()), k.decl(next, k.leaf(k.pn(n), 1)),
                            k.es(k.call(fn, {k.pn(n)})), k.asg(n, k.pn(next))}))};
           dispose->body =
               k.blk({k.b.unfold_stmt(pred_inst(k, l.stack, k.pn(s)), k.at()), k.decl(n, k.leaf(k.pn(s), 0)), loop_stmt,
                      k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at()), k.es(k.call(fs, {k.pn(s)}))});
           k.done(dispose);
           pb_has(
               k,
               "invariant acc(P_nodes__0(v_n__1), write) && ((v_n__1 != null) ==> acc(lvloc(block_of(v_n__1)).lv, write))",
               1U, 1U);
           pb_has(k, "decreases (v_n__1 == v_n__1) ? pg_nodes_count__2(v_n__1) : 0", 1U, 1U);
           pb_has(k, "assert perm(P_nodes__0(v_n__1)) <= write", 1U, 1U);
           pb_has(k, "assert forperm x: Ref [P_nodes__0(x)] :: x == v_n__1", 1U, 1U);
           pb_has(k, "assert forperm x: Ref [P_stack__1(x)] :: false", 3U, 3U);
       });

    // nodes_len (S57 (e)'s `nodes_get_sum` without the sum): a recursion measured by the getter over its own `requires` instance
    lc("pl_len_measure",
       "S57 (e): a function's measure that is the getter alone over its `requires` instance: `decreases (G ? pg(n) : 0)` on the method, the recursive call after the `unfold`, the measure's framing in `f__wf`",
       [=](Kit& k)
       {
           const ListKit l {list_make(k)};
           list_main(k);
           Function* len {k.fn("nodes_len", k.i32, {{"n", l.SP}})};
           k.req(len, pred_inst(k, l.nodes, k.F(len, 0)));
           k.ens(len, k.land(k.land(pred_inst(k, l.nodes, k.F(len, 0)),
                                    k.eq(k.R(len), k.b.apply(l.count, {k.F(len, 0)}, "nodes_count(n)", k.at()))),
                             k.eq(k.b.apply(l.count, {k.F(len, 0)}, "nodes_count(n)", k.at()),
                                  k.b.old_value(k.b.apply(l.count, {k.F(len, 0)}, "nodes_count(n)", k.at()),
                                                "cerastes_old_value(nodes_count(n))", k.at()))));
           k.dec(len, k.b.apply(l.count, {k.F(len, 0)}, "nodes_count(n)", k.at()));
           const Var* n {len->param_var(0)};
           Var* next {k.local(len, "next", l.SP)};
           Var* result {k.local(len, "result", k.i32)};
           len->body =
               k.blk({k.decl(result, k.num(k.i32, "0")), k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at()),
                      k.iff(k.ne(k.pn(n), k.nul(l.SP)),
                            k.blk({k.decl(next, k.leaf(k.pn(n), 1)), k.asg(result, k.call(len, {k.pn(next)})),
                                   k.asg(result, k.add(k.v(result), k.num(k.i32, "1")))})),
                      k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at()), k.ret(k.v(result))});
           k.done(len);
           pb_has(k, "decreases (p_n__0 == p_n__0) ? pg_nodes_count__2(p_n__0) : 0", 1U, 1U);
       });

    // ---- the small cell programs ----
    lc("pl_cell_loop",
       "a loop whose invariant holds `cell(d)` over a copy of the parameter, the getter over it and the entry value of the parameter's getter: the unit line, the rows, the old value",
       [=](Kit& k)
       {
           loop_program(k, 0);
           pb_has(
               k,
               "invariant ((v_d__2 != null) && acc(P_cell__0(v_d__2), write)) && acc(lvloc(block_of(v_d__2)).lv, write)",
               1U, 1U);
           pb_has(k, "old((p_c__0 == p_c__0) ? pg_cell_value__1(p_c__0) : 0)", 2U, 6U);
       });
    lc("pl_fold_in_ordinary_loop_function",
       "retires pred_fold_in_loop_function: a function that folds and unfolds beside a loop that touches neither the instance nor its pointer is no predicate loop: the loop is lowered as today, the instance stays in the frame",
       [=](Kit& k)
       {
           const CellKit c {cell_kit(k)};
           Function* f {k.fn("f", k.vd)};
           Var* t {k.local(f, "t", c.SP)};
           Var* i {k.local(f, "i", k.i32)};
           f->body =
               k.blk({k.decl(t, k.call(c.ma, {})), k.iff(k.eq(k.pn(t), k.nul(c.SP)), k.blk({k.es(k.call(c.ab, {}))})),
                      k.lstore(k.pn(t), 0, k.num(k.i32, "0")), k.b.fold_stmt(pred_inst(k, c.P, k.pn(t)), k.at()),
                      k.decl(i, k.num(k.i32, "0")),
                      k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                            k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))})),
                      k.b.unfold_stmt(pred_inst(k, c.P, k.pn(t)), k.at()), k.es(k.call(c.fr, {k.pn(t)}))});
           k.done(f);
           pb_has(k, "assert forperm x: Ref [P_cell__0(x)] :: false", 2U, 2U);
       });
    lc("pl_loop_allocates_folds_and_frees",
       "a loop with no instance in its invariant that allocates, folds, unfolds and frees its own block each iteration: a predicate loop with no holder (the block is declared inside), both leak rows with the exemption `false`",
       [=](Kit& k)
       {
           const CellKit c {cell_kit(k)};
           Function* f {k.fn("f", k.vd)};
           Var* t {k.local(f, "t", c.SP)};
           Var* i {k.local(f, "i", k.i32)};
           f->body = k.blk(
               {k.decl(i, k.num(k.i32, "0")),
                k.whl(k.lt(k.v(i), k.num(k.i32, "3")),
                      {k.cl(k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3"))))},
                      {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                      k.blk({k.decl(t, k.call(c.ma, {})),
                             k.iff(k.eq(k.pn(t), k.nul(c.SP)), k.blk({k.es(k.call(c.ab, {}))})),
                             k.lstore(k.pn(t), 0, k.num(k.i32, "0")), k.b.fold_stmt(pred_inst(k, c.P, k.pn(t)), k.at()),
                             k.b.unfold_stmt(pred_inst(k, c.P, k.pn(t)), k.at()), k.es(k.call(c.fr, {k.pn(t)})),
                             k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
           pb_has(k, "assert forperm x: Ref [P_cell__0(x)] :: false", 3U, 3U);
       });
    lc("pl_fold_in_nested_loop",
       "an outer loop whose body holds an inner loop that carries `cell(t)` (t declared in the outer body): the outer loop is a predicate loop by the nested `fold` and unfold, the inner one holds the instance",
       [=](Kit& k)
       {
           const CellKit c {cell_kit(k)};
           Function* f {k.fn("f", k.vd)};
           Var* t {k.local(f, "t", c.SP)};
           Var* i {k.local(f, "i", k.i32)};
           Var* j {k.local(f, "j", k.i32)};
           const auto range = [&](Var* v)
           {
               return k.land(k.le(k.num(k.i32, "0"), k.v(v)), k.le(k.v(v), k.num(k.i32, "2")));
           };
           const Stmt* inner {k.whl(
               k.lt(k.v(j), k.num(k.i32, "2")), {k.cl(k.land(pred_inst(k, c.P, k.pn(t)), range(j)))},
               {k.cl(k.sub(k.num(k.i32, "2"), k.v(j)))},
               k.blk({k.b.unfold_stmt(pred_inst(k, c.P, k.pn(t)), k.at()), k.lstore(k.pn(t), 0, k.v(j)),
                      k.b.fold_stmt(pred_inst(k, c.P, k.pn(t)), k.at()), k.asg(j, k.add(k.v(j), k.num(k.i32, "1")))}))};
           f->body = k.blk(
               {k.decl(i, k.num(k.i32, "0")),
                k.whl(k.lt(k.v(i), k.num(k.i32, "2")), {k.cl(range(i))}, {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))},
                      k.blk({k.decl(t, k.call(c.ma, {})),
                             k.iff(k.eq(k.pn(t), k.nul(c.SP)), k.blk({k.es(k.call(c.ab, {}))})),
                             k.lstore(k.pn(t), 0, k.num(k.i32, "0")), k.b.fold_stmt(pred_inst(k, c.P, k.pn(t)), k.at()),
                             k.decl(j, k.num(k.i32, "0")), inner, k.b.unfold_stmt(pred_inst(k, c.P, k.pn(t)), k.at()),
                             k.es(k.call(c.fr, {k.pn(t)})), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
       });
    lc("pl_old_value_ordinary_loop",
       "retires get_old_value_in_a_loop_invariant_reaches_lowering: `cerastes_old_value(cell_value(c))` in the invariant of a loop that holds no instance, over a parameter the function never assigns whose instance its `requires` holds: `old((G ? pg(c) : d))`",
       [=](Kit& k)
       {
           const CellKit c {cell_kit(k)};
           Function* f {k.fn("f", k.vd, {{"c", c.SP}})};
           Var* i {k.local(f, "i", k.i32)};
           k.req(f, k.land(pred_inst(k, c.P, k.F(f, 0)),
                           k.eq(k.b.apply(c.g, {k.F(f, 0)}, "cell_value(c)", k.at()), k.num(k.i32, "0"))));
           k.ens(f, pred_inst(k, c.P, k.F(f, 0)));
           const Expr* ov {k.b.old_value(k.b.apply(c.g, {k.F(f, 0)}, "cell_value(c)", k.at()),
                                         "cerastes_old_value(cell_value(c))", k.at())};
           f->body = k.blk(
               {k.decl(i, k.num(k.i32, "0")),
                k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.eq(ov, k.num(k.i32, "0")))},
                      {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
           pb_has(k, "invariant old((p_c__0 == p_c__0) ? pg_cell_value__1(p_c__0) : 0) == 0", 1U, 1U);
       });

    // a read of memory in a predicate loop's invariant has no place to frame it: the framing row is a user error (`permission`, at the entry and the back edge), never an internal error and never silently unframed
    lc("pl_invariant_reads_through_the_holder",
       "the invariant of a predicate loop reads `d->x` through its holder: no place frames the read, so the framing row fails with `permission` at the read (the entry row; the back edge row stands on the path that does not exist)",
       [=](Kit& k)
       {
           SrcLoc at;
           loop_program(k, 19, &at);
           k.fail_only("permission", at, 2U, 0U);
       });

    // ---- audit D, item 2: the unit rows with two instances held ----
    // the two cases below pin the row's category, position and count with two chunks held, and that the one `permission` row is the only report when the failing pointer is a constant (`NULL`) or the instance is
    // dropped by the body.  A pointer the function knows nothing about (an unheld parameter) drew the unit line's `internal` report behind the user's error with two chunks held, under Silicon's greedy exhale;
    // with `--exhaleMode=2` (record 0071 item 13: Silicon is started so for a Viper file that declares a predicate) the user's row is the only report (S58 (e)(i))
    lc("pl_two_instances",
       "a loop that holds two instances of one predicate over two variables (two unit lines, the pair row `d != e` at the entry and the back edge): verifies",
       [=](Kit& k)
       {
           two_cells_program(k, 0);
       });
    lc("pl_two_chunks_unit_row_fails_at_entry",
       "two instances held, the loop's invariant needs an instance the function does not hold (`d = NULL`): the held row at the entry fails, as the only report (the held, non-null and liveness rows stand at the conjunct; the first fails)",
       [=](Kit& k)
       {
           SrcLoc at;
           two_cells_program(k, 1, &at);
           k.fail_only("permission", at, 3U, 0U);
       });
    lc("pl_two_chunks_unit_row_fails_at_back_edge",
       "two instances in the invariant, the body unfolds the second: the held row of the second instance at the back edge fails, as the only report (d's three rows, e's three, the pair row: seven at the body's closing brace)",
       [=](Kit& k)
       {
           SrcLoc at;
           two_cells_program(k, 2, &at);
           k.fail_only("permission", at, 7U, 3U);
       });
    lc("pl_assigned_holder",
       "the loop assigns its holder (`d = d`): the holder keeps its structure's shape at the head, the unit line and the rows are as for a holder that is not assigned",
       [=](Kit& k)
       {
           loop_program(k, 37);
       });
    lc("pl_loop_in_main_without_globals",
       "the entry function's predicate loop in a program with no global variable: the rule of the entry function's globals leaves it alone (the must-verify partner of `pl_carrier_global_in_entry`)",
       [=](Kit& k)
       {
           main_loop_program(k, false);
       });
    // `writes_in` is silent for `fold` and `unfold` where `need_lb` reads a whole body (retires `pred_writes_in_unreachable`, which was an `ru` case: its program is now accepted).  `f` holds an atom through
    // a load (`reads(pp)` and `reads(*pp)`: the place `*pp` is derived, with a loop-entry snapshot where the body may write), allocates, folds, unfolds and frees a block of its own, and has an ORDINARY loop
    // after them: held_keys asks `need_lb` for the derived key, which walks the function's whole body, the `fold` and the `unfold` included
    lc("pl_writes_in_silent",
       "a function with an atom through a load, a block it allocates, folds, unfolds and frees, and an ordinary loop after them: `need_lb` reads the whole body, and `writes_in` meets the `fold` and the `unfold` in silence",
       [=](Kit& k)
       {
           const CellKit c {cell_kit(k)};
           Function* f {k.fn("f", k.vd, {{"pp", k.ptr(c.SP)}})};
           const auto atoms = [&]()
           {
               return k.land(k.b.atom(AtomKind::Reads, k.F(f, 0), 0, k.at()),
                             k.b.atom(AtomKind::Reads, k.deref(k.F(f, 0)), 1, k.at()));
           };
           k.req(f, atoms());
           k.ens(f, atoms());
           Var* t {k.local(f, "t", c.SP)};
           Var* i {k.local(f, "i", k.i32)};
           f->body = k.blk(
               {k.decl(t, k.call(c.ma, {})), k.iff(k.eq(k.pn(t), k.nul(c.SP)), k.blk({k.es(k.call(c.ab, {}))})),
                k.lstore(k.pn(t), 0, k.num(k.i32, "0")), k.b.fold_stmt(pred_inst(k, c.P, k.pn(t)), k.at()),
                k.b.unfold_stmt(pred_inst(k, c.P, k.pn(t)), k.at()), k.es(k.call(c.fr, {k.pn(t)})),
                k.decl(i, k.num(k.i32, "0")),
                k.whl(k.lt(k.v(i), k.num(k.i32, "3")),
                      {k.cl(k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3"))))},
                      {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
       });

    // ---- check_program's rules ----
    rc("pl_inst_under_or", "outside a top-level `&&` conjunct",
       [=](Kit& k)
       {
           loop_program(k, 1);
       });
    rc("pl_inst_arg_formal", "the argument of an instance in a loop invariant is not a pointer variable",
       [=](Kit& k)
       {
           loop_program(k, 2);
       });
    rc("pl_inst_same_var_twice", "the argument of two instances of one loop's invariants",
       [=](Kit& k)
       {
           loop_program(k, 3);
       });
    rc("pl_inst_arg_address_taken", "of an instance in a loop invariant is address-taken",
       [=](Kit& k)
       {
           loop_program(k, 4);
       });
    rc("pl_pointer_not_holder", "is not the argument of an instance of its invariant",
       [=](Kit& k)
       {
           loop_program(k, 5);
       });
    rc("pl_fold_loop_pointer_not_holder", "is not the argument of an instance of its invariant",
       [=](Kit& k)
       {
           loop_program(k, 6);
       });
    rc("pl_carrier_requires_atom", "whose `requires` holds a permission atom",
       [=](Kit& k)
       {
           loop_program(k, 7);
       });
    rc("pl_carrier_invariant_atom", "a permission atom in the invariant of a loop",
       [=](Kit& k)
       {
           loop_program(k, 8);
       });
    rc("pl_carrier_owning_local", "in a program with an `owning` local or global",
       [=](Kit& k)
       {
           loop_program(k, 9);
       });
    rc("pl_getter_before_instance", "written before it in this invariant holds",
       [=](Kit& k)
       {
           loop_program(k, 10);
       });
    rc("pl_getter_over_unheld_var", "written before it in this invariant holds",
       [=](Kit& k)
       {
           loop_program(k, 11);
       });
    rc("pl_measure_getter_in_arithmetic", "a measure never but the application of a getter alone",
       [=](Kit& k)
       {
           loop_program(k, 12);
       });
    rc("pl_measure_getter_unheld_var", "a measure never but the application of a getter alone",
       [=](Kit& k)
       {
           loop_program(k, 13);
       });
    rc("pl_old_value_arg_local", "is not a bare parameter",
       [=](Kit& k)
       {
           loop_program(k, 14);
       });
    rc("pl_old_value_assigned_param", "a parameter that the function assigns",
       [=](Kit& k)
       {
           loop_program(k, 15);
       });
    rc("pl_old_value_requires_lacks_instance", "does not hold over that parameter",
       [=](Kit& k)
       {
           loop_program(k, 16);
       });
    rc("pl_getter_in_invariant_without_instance", "written before it in this invariant holds",
       [=](Kit& k)
       {
           loop_program(k, 17);
       });
    rc("pl_do_while_refused", "a `do ... while` loop whose invariant holds an instance",
       [=](Kit& k)
       {
           loop_program(k, 18);
       });

    // audit D item 1 and the position rules: a predicate loop carries nothing but its holders (a cell local anywhere in its function, a global in the entry function, a block atom in the `requires`)
    rc("pl_carrier_address_taken_local", "in a function with the cell local 'q'",
       [=](Kit& k)
       {
           loop_program(k, 20);
       });
    rc("pl_carrier_struct_local", "in a function with the cell local 'sv'",
       [=](Kit& k)
       {
           loop_program(k, 21);
       });
    rc("pl_carrier_array_local", "in a function with the cell local 'av'",
       [=](Kit& k)
       {
           loop_program(k, 22);
       });
    rc("pl_carrier_address_taken_param", "in a function with the cell local 'c'",
       [=](Kit& k)
       {
           loop_program(k, 23);
       });
    rc("pl_carrier_global_in_entry", "in the entry function of a program with the global variable 'g'",
       [=](Kit& k)
       {
           main_loop_program(k, true);
       });
    rc("pl_carrier_requires_block_atom", "whose `requires` holds a block atom",
       [=](Kit& k)
       {
           loop_program(k, 25);
       });
    rc("pl_inst_under_not", "outside a top-level `&&` conjunct",
       [=](Kit& k)
       {
           loop_program(k, 26);
       });
    rc("pl_inst_in_do_once", "outside a top-level `&&` conjunct",
       [=](Kit& k)
       {
           loop_program(k, 27);
       });
    rc("pl_inst_under_old_in_invariant", "`old` outside an `ensures`",
       [=](Kit& k)
       {
           loop_program(k, 28);
       });
    rc("pl_inst_in_check", "outside a top-level `&&` conjunct",
       [=](Kit& k)
       {
           loop_program(k, 29);
       });
    // the same node written as a conjunct of an `ensures` and again under `old`: no reader builds it, so only this self-test reaches the backstop text of `instance_node`
    rc("pl_inst_under_old", "under `old` or under a quantifier's binder",
       [=](Kit& k)
       {
           const CellKit c {cell_kit(k)};
           Function* f {k.fn("f", k.vd, {{"c", c.SP}})};
           const Expr* in {pred_inst(k, c.P, k.F(f, 0))};
           k.req(f, pred_inst(k, c.P, k.F(f, 0)));
           k.ens(f, k.land(in, k.old(in)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("pl_inst_arg_member", "the argument of an instance in a loop invariant is not a pointer variable",
       [=](Kit& k)
       {
           loop_program(k, 32);
       });
    rc("pl_inst_arg_owning", "of an instance in a loop invariant is address-taken, owning or marked",
       [=](Kit& k)
       {
           loop_program(k, 33);
       });
    rc("pl_inst_arg_wrong_type", "does not have the type of the predicate's parameter",
       [=](Kit& k)
       {
           loop_program(k, 34);
       });
    rc("pl_getter_in_do_once", "an application of the getter 'cell_value' outside",
       [=](Kit& k)
       {
           loop_program(k, 35);
       });
    rc("pl_measure_getter_function_arg_not_requires_instance", "a measure never but the application of a getter alone",
       [=](Kit& k)
       {
           const CellKit c {cell_kit(k)};
           Function* h {k.fn("h", k.vd, {{"c", c.SP}, {"c2", c.SP}})};
           k.req(h, pred_inst(k, c.P, k.F(h, 0)));
           k.ens(h, pred_inst(k, c.P, k.F(h, 0)));
           k.dec(h, k.b.apply(c.g, {k.F(h, 1)}, "cell_value(c2)", k.at()));
           h->body = k.blk({});
           k.done(h);
       });

    // ---- the backstops of lowering ----
    ru("pl_lower_inst_misplaced", "reached an expression lowering of a position that refuses it",
       [=](Kit& k)
       {
           loop_program(k, 1);
       });
    ru("pl_lower_not_holder", "which is no instance's argument in its invariant",
       [=](Kit& k)
       {
           loop_program(k, 5);
       });
    ru("pl_lower_atom_carrier", "would carry a parameter's atom",
       [=](Kit& k)
       {
           loop_program(k, 7);
       });
    ru("pl_lower_getter_without_instance", "with no instance of its invariant in view",
       [=](Kit& k)
       {
           loop_program(k, 17);
       });
    ru("pl_lower_carrier_place", "would carry a cell of an open scope",
       [=](Kit& k)
       {
           loop_program(k, 20);
       });
    ru("pl_lower_carrier_struct_local", "would carry a cell of an open scope",
       [=](Kit& k)
       {
           loop_program(k, 21);
       });
    ru("pl_lower_carrier_array_local", "would carry an array or a structure's array leaf",
       [=](Kit& k)
       {
           loop_program(k, 22);
       });
    ru("pl_lower_carrier_param_copy", "would carry a cell of an open scope",
       [=](Kit& k)
       {
           loop_program(k, 23);
       });
    ru("pl_lower_carrier_global", "would carry a global",
       [=](Kit& k)
       {
           main_loop_program(k, true);
       });
    ru("pl_lower_carrier_owner", "would carry an owner",
       [=](Kit& k)
       {
           loop_program(k, 9);
       });
    ru("pl_lower_old_value_in_check",
       "a `cerastes_old_value` reached an expression lowering of a position that refuses it",
       [=](Kit& k)
       {
           loop_program(k, 36);
       });
}

} // namespace
