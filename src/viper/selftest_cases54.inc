// (included by selftest.cpp) M4.5f4 session 2, Part B (record 0071 items 6 and 9): the INSERTED `unfold` (cerastes's own, before a statement that dereferences a node variable: the guarded form with no row) and the
// WRITTEN list `fold` and `unfold` (0070 item 6's statements and rows over the list instance, the written `fold` taking item 8's step for the null instance below the node).  `listpb_*` refusals are check_program's
// (`rc`) or the backstops of lowering (`ru`); the `lc` cases are the programs the reader builds for a C stack and a list reader, through Silicon.
namespace {

// `struct node { int x; struct node *next [[owning]]; }` with its list predicate, `struct stack { struct node *head [[owning]]; }`, malloc and free of both, abort (lpl_kit) and free of a node
struct LPbKit
{
    LPlKit l;
    Function* frn {nullptr}; // free of a node
};

LPbKit lpb_kit(Kit& k)
{
    LPbKit r;
    r.l = lpl_kit(k);
    r.frn = heap_free_view(k, k.st(r.l.S));
    return r;
}

// the INSERTED `unfold` of the list instance over the pointer variable `v` (what the reader puts before a statement that dereferences it)
const Stmt* ins_unfold(Kit& k, const LPbKit& lk, const Var* v)
{
    return k.b.unfold_stmt(pred_inst(k, lk.l.P, k.pn(v)), k.at(), true);
}
// the WRITTEN `unfold` and `fold` of the list instance over `v`
const Stmt* wr_unfold(Kit& k, const LPbKit& lk, const Var* v, SrcLoc* where = nullptr)
{
    const Stmt* s {k.b.unfold_stmt(pred_inst(k, lk.l.P, k.pn(v)), k.at(), false)};
    if (where != nullptr)
    {
        *where = s->loc;
    }
    return s;
}
const Stmt* wr_fold(Kit& k, const LPbKit& lk, const Var* v, SrcLoc* where = nullptr)
{
    const Stmt* s {k.b.fold_stmt(pred_inst(k, lk.l.P, k.pn(v)), k.at(), false)};
    if (where != nullptr)
    {
        *where = s->loc;
    }
    return s;
}

// a function `f(n)` over a pointer to a list node whose `requires` and `ensures` hold the list instance over `n` (`n == NULL || owns_block(n)`, item 5's spelling), and, in `nonnull`, `n != NULL`
Function* node_fn(Kit& k, const LPbKit& lk, const std::string& name, bool list_in_requires = true, bool nonnull = true,
                  bool list_in_ensures = true)
{
    Function* f {k.fn(name, k.vd, {{"n", lk.l.SP}})};
    if (list_in_requires)
    {
        k.req(f, pred_inst(k, lk.l.P, k.F(f, 0)));
    }
    if (nonnull)
    {
        k.req(f, k.ne(k.F(f, 0), k.nul(lk.l.SP)));
    }
    if (list_in_ensures)
    {
        k.ens(f, pred_inst(k, lk.l.P, k.F(f, 0)));
    }
    return f;
}

// modes of `unfold_program`: 0 every function verifies; 1 `touch` reads `n->x` with no list held (the guard skips the unfold, the read's own row fails: `permission`); 2 `pop` that stores NULL into `s->head` and
// frees the node (the rest of the list is a leak at the return)
SrcLoc unfold_program(Kit& k, int mode)
{
    const LPbKit lk {lpb_kit(k)};
    SrcLoc where;
    // int pop(struct stack *s) requires s->head != NULL && owns_block(s) && list(s->head) ensures owns_block(s) && list(s->head): the three unfolds the reader inserts, the guard skips the second and the third
    {
        Function* pop {list_fn(k, lk.l, "pop")};
        pop->ret = k.i32;
        k.req(pop, k.ne(k.leaf(k.F(pop, 0), 0), k.nul(lk.l.SP)));
        const Var* s {pop->param_var(0)};
        Var* n {k.local(pop, "n", lk.l.SP)};
        Var* v {k.local(pop, "v", k.i32)};
        std::vector<const Stmt*> body {k.decl(n, k.leaf(k.pn(s), 0)), ins_unfold(k, lk, n),
                                       k.decl(v, k.leaf(k.pn(n), 0))};
        if (mode == 2)
        {
            body.push_back(k.lstore(k.pn(s), 0, k.nul(lk.l.SP)));
        }
        else
        {
            body.push_back(ins_unfold(k, lk, n));
            body.push_back(k.lstore(k.pn(s), 0, k.leaf(k.pn(n), 1)));
        }
        body.push_back(ins_unfold(k, lk, n));
        body.push_back(k.es(k.call(lk.frn, {k.pn(n)})));
        body.push_back(k.ret(k.pn(v)));
        pop->body = k.blk(body);
        k.done(pop);
        if (mode == 2)
        {
            where = pop->end_loc;
        }
    }
    // void twice(struct node *n) requires n == NULL || owns_block(n), n != NULL ensures the same: two reads (the second unfold is skipped: the node is open)
    {
        Function* f {node_fn(k, lk, "twice")};
        const Var* n {f->param_var(0)};
        Var* a {k.local(f, "a", k.i32)};
        Var* b {k.local(f, "b", k.i32)};
        f->body = k.blk(
            {ins_unfold(k, lk, n), k.decl(a, k.leaf(k.pn(n), 0)), ins_unfold(k, lk, n), k.decl(b, k.leaf(k.pn(n), 0))});
        k.done(f);
    }
    // void peek(struct node *n) requires n == NULL || owns_block(n) ensures the same: `int a = n != NULL ? n->x : 0;`, the unfold is inserted before the statement and skipped for NULL
    {
        Function* f {node_fn(k, lk, "peek", true, false)};
        const Var* n {f->param_var(0)};
        Var* a {k.local(f, "a", k.i32)};
        f->body = k.blk({ins_unfold(k, lk, n),
                         k.decl(a, k.cond(k.ne(k.pn(n), k.nul(lk.l.SP)), k.leaf(k.pn(n), 0), k.num(k.i32, "0")))});
        k.done(f);
    }
    if (mode == 1)
    {
        // void touch(struct node *n) requires n != NULL: the list is not held, so the guard skips the unfold and the read has no permission
        Function* f {node_fn(k, lk, "touch", false, true, false)};
        const Var* n {f->param_var(0)};
        Var* a {k.local(f, "a", k.i32)};
        const Expr* read {k.leaf(k.pn(n), 0)};
        f->body = k.blk({ins_unfold(k, lk, n), k.decl(a, read), k.es(k.call(lk.l.ab, {}))});
        k.done(f);
        where = read->loc;
    }
    return where;
}

// modes of `written_program`: 0 every function verifies; 1 `again` unfolds a node that is already open (the unfold's row); 2 `refold` folds a node that is folded (the fold's block rows); 3 `glue` folds a node
// whose `next` holds a block it holds, no list (the nested row)
SrcLoc written_program(Kit& k, int mode)
{
    const LPbKit lk {lpb_kit(k)};
    SrcLoc where;
    // void pair(struct node *n) requires n == NULL || owns_block(n) ensures the same: `unfold` then `fold` of the list `n` owns (a null `n` too: the null instance)
    {
        Function* f {node_fn(k, lk, "pair", true, false)};
        const Var* n {f->param_var(0)};
        f->body = k.blk({wr_unfold(k, lk, n), wr_fold(k, lk, n)});
        k.done(f);
    }
    // void between(struct node *n) requires the list and n != NULL: unfold, read (the inserted unfold is skipped: the node is open), fold
    {
        Function* f {node_fn(k, lk, "between")};
        const Var* n {f->param_var(0)};
        Var* a {k.local(f, "a", k.i32)};
        f->body = k.blk({wr_unfold(k, lk, n), ins_unfold(k, lk, n), k.decl(a, k.leaf(k.pn(n), 0)), wr_fold(k, lk, n)});
        k.done(f);
    }
    // struct stack *one(void) ensures owns_block(r) && list(r->head): a node whose `next` holds NULL, folded with the written `fold` (item 8's step for the null instance: "it is the same fold"), then handed over
    {
        Function* one {k.fn("one", lk.l.TP)};
        k.ens(one, list_site(k, lk.l, k.R(one)));
        Var* s {k.local(one, "s", lk.l.TP)};
        Var* n {k.local(one, "n", lk.l.SP)};
        one->body =
            k.blk({k.decl(s, k.call(lk.l.ms, {})), not_null(k, lk.l, s, lk.l.TP), k.decl(n, k.call(lk.l.mn, {})),
                   not_null(k, lk.l, n, lk.l.SP), ins_unfold(k, lk, n), k.lstore(k.pn(n), 1, k.nul(lk.l.SP)),
                   ins_unfold(k, lk, n), k.lstore(k.pn(n), 0, k.num(k.i32, "1")), wr_fold(k, lk, n),
                   k.lstore(k.pn(s), 0, k.pn(n)), k.ret(k.pn(s))});
        k.done(one);
    }
    // struct stack *two(void): the same with a second node linked in front of the first, both folded by the user's `fold`s, one node each
    {
        Function* two {k.fn("two", lk.l.TP)};
        k.ens(two, list_site(k, lk.l, k.R(two)));
        Var* s {k.local(two, "s", lk.l.TP)};
        Var* n {k.local(two, "n", lk.l.SP)};
        Var* m {k.local(two, "m", lk.l.SP)};
        two->body =
            k.blk({k.decl(s, k.call(lk.l.ms, {})), not_null(k, lk.l, s, lk.l.TP), k.decl(n, k.call(lk.l.mn, {})),
                   not_null(k, lk.l, n, lk.l.SP), ins_unfold(k, lk, n), k.lstore(k.pn(n), 1, k.nul(lk.l.SP)),
                   ins_unfold(k, lk, n), k.lstore(k.pn(n), 0, k.num(k.i32, "1")), wr_fold(k, lk, n),
                   k.decl(m, k.call(lk.l.mn, {})), not_null(k, lk.l, m, lk.l.SP), ins_unfold(k, lk, m),
                   k.lstore(k.pn(m), 1, k.pn(n)), ins_unfold(k, lk, m), k.lstore(k.pn(m), 0, k.num(k.i32, "2")),
                   wr_fold(k, lk, m), k.lstore(k.pn(s), 0, k.pn(m)), k.ret(k.pn(s))});
        k.done(two);
    }
    if (mode == 1)
    {
        // void again(struct node *n): `unfold` twice; the second has no instance to take
        Function* f {node_fn(k, lk, "again")};
        const Var* n {f->param_var(0)};
        SrcLoc w;
        const Stmt* first {wr_unfold(k, lk, n)};
        const Stmt* second {wr_unfold(k, lk, n, &w)};
        // abort ends the path: the one reason is the only report
        f->body = k.blk({first, second, k.es(k.call(lk.l.ab, {}))});
        k.done(f);
        where = w;
    }
    if (mode == 2)
    {
        // void refold(struct node *n): `fold` of a node that is folded: the block's cells are not held
        Function* f {node_fn(k, lk, "refold")};
        const Var* n {f->param_var(0)};
        SrcLoc w;
        const Stmt* fold {wr_fold(k, lk, n, &w)};
        f->body = k.blk({fold, k.es(k.call(lk.l.ab, {}))});
        k.done(f);
        where = w;
    }
    if (mode == 3)
    {
        // struct stack *glue(void): a node whose `next` holds a node the function holds as a block (offset 0 and its token: the value rule's first disjunct), folded with the written `fold`: the list
        // `n->next` owns is not held
        Function* g {k.fn("glue", k.vd)};
        Var* n {k.local(g, "n", lk.l.SP)};
        Var* m {k.local(g, "m", lk.l.SP)};
        SrcLoc w;
        g->body = k.blk({k.decl(n, k.call(lk.l.mn, {})), not_null(k, lk.l, n, lk.l.SP), k.decl(m, k.call(lk.l.mn, {})),
                         not_null(k, lk.l, m, lk.l.SP), ins_unfold(k, lk, n), k.lstore(k.pn(n), 1, k.pn(m)),
                         ins_unfold(k, lk, n), k.lstore(k.pn(n), 0, k.num(k.i32, "1")), wr_fold(k, lk, n, &w),
                         k.es(k.call(lk.l.ab, {}))});
        k.done(g);
        where = w;
    }
    return where;
}

void define_list_part_b_cases()
{
    // ---- check_program: the inserted `unfold` is exactly an `unfold` of a list instance over a pointer variable (item 6); a written list `fold` and `unfold` take a pointer variable (item 9) ----
    rc("listpb_inserted_fold_of_a_list_refused", "an inserted `fold`",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {node_fn(k, lk, "f")};
           f->body = k.blk({k.b.fold_stmt(pred_inst(k, lk.l.P, k.pn(f->param_var(0))), k.at(), true)});
           k.done(f);
       });
    rc("listpb_inserted_unfold_of_a_user_predicate_refused", "an inserted `unfold` that is not of a list instance",
       [=](Kit& k)
       {
           StructType* S {k.strukt("cell", {{"x", k.i32}})};
           const Type SP {k.ptr(k.st(S))};
           Function* P {pred_make(k, "cell", SP)};
           Function* f {k.fn("f", k.vd, {{"p", SP}})};
           k.req(f, pred_inst(k, P, k.F(f, 0)));
           k.ens(f, pred_inst(k, P, k.F(f, 0)));
           f->body = k.blk({k.b.unfold_stmt(pred_inst(k, P, k.pn(f->param_var(0))), k.at(), true)});
           k.done(f);
       });
    rc("listpb_inserted_unfold_over_a_formal_refused", "an inserted `unfold` that is not of a list instance",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {node_fn(k, lk, "f")};
           f->body = k.blk({k.b.unfold_stmt(pred_inst(k, lk.l.P, k.F(f, 0)), k.at(), true)});
           k.done(f);
       });
    rc("listpb_inserted_unfold_of_an_address_taken_pointer_refused", "is address-taken, owning or marked",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {node_fn(k, lk, "f")};
           Var* q {k.cell(f, "q", lk.l.SP)};
           f->body = k.blk({k.decl(q, k.pn(f->param_var(0))), ins_unfold(k, lk, q)});
           k.done(f);
       });
    rc("listpb_inserted_unfold_of_an_owning_pointer_refused", "is address-taken, owning or marked",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {node_fn(k, lk, "f")};
           Var* q {k.local(f, "q", lk.l.SP)};
           q->owning = true;
           f->body = k.blk({k.decl(q, k.pn(f->param_var(0))), ins_unfold(k, lk, q)});
           k.done(f);
       });
    rc("listpb_written_list_fold_of_null_refused", "is the null constant",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {node_fn(k, lk, "f")};
           f->body = k.blk({k.b.fold_stmt(pred_inst(k, lk.l.P, k.nul(lk.l.SP)), k.at(), false)});
           k.done(f);
       });
    rc("listpb_written_list_unfold_of_null_refused", "is the null constant",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {node_fn(k, lk, "f")};
           f->body = k.blk({k.b.unfold_stmt(pred_inst(k, lk.l.P, k.nul(lk.l.SP)), k.at(), false)});
           k.done(f);
       });
    rc("listpb_written_list_fold_over_a_loaded_pointer_refused", "is not a pointer variable",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {k.fn("f", k.vd, {{"s", lk.l.TP}})};
           f->body = k.blk({k.b.fold_stmt(pred_inst(k, lk.l.P, k.leaf(k.pn(f->param_var(0)), 0)), k.at(), false)});
           k.done(f);
       });
    rc("listpb_written_list_fold_of_a_formal_refused", "is not a pointer variable",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {node_fn(k, lk, "f")};
           f->body = k.blk({k.b.fold_stmt(pred_inst(k, lk.l.P, k.F(f, 0)), k.at(), false)});
           k.done(f);
       });
    rc("listpb_written_list_fold_of_a_marked_parameter_refused", "is address-taken, owning or marked",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {node_fn(k, lk, "f")};
           f->params[0U].not_invalidating = true;
           f->body = k.blk({wr_fold(k, lk, f->param_var(0))});
           k.done(f);
       });
    rc("listpb_list_instance_in_a_check_refused", "outside a top-level `&&` conjunct",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {node_fn(k, lk, "f")};
           f->body = k.blk({k.chk(pred_inst(k, lk.l.P, k.pn(f->param_var(0))))});
           k.done(f);
       });
    // a list instance in a loop invariant is built (M4.5f4 Part C, record 0071 item 8): a counting loop over the list `d` holds, carries and returns it
    lc("listpb_list_instance_in_a_loop_invariant",
       "a counting loop whose invariant holds the list instance over `d` (a copy of the parameter) and the counter's range: the loop is a predicate loop and carries `d`",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {node_fn(k, lk, "f")};
           Var* i {k.local(f, "i", k.i32)};
           Var* d {k.local(f, "d", lk.l.SP)};
           f->body = k.blk(
               {k.decl(i, k.num(k.i32, "0")), k.decl(d, k.pn(f->param_var(0))),
                k.whl(k.lt(k.v(i), k.num(k.i32, "3")),
                      {k.cl(k.land(pred_inst(k, lk.l.P, k.pn(d)), k.le(k.v(i), k.num(k.i32, "3"))))},
                      {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
       });
    // the form that stays refused: a list instance in a loop invariant over a loaded leaf (item 5: a pointer variable only; M8)
    rc("listpb_list_instance_in_a_loop_invariant_over_a_leaf_refused", "is not a pointer variable",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {list_fn(k, lk.l, "f")};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* leaf {k.leaf(k.pn(f->param_var(0)), 0)};
           f->body = k.blk(
               {k.decl(i, k.num(k.i32, "0")),
                k.whl(k.lt(k.v(i), k.num(k.i32, "3")),
                      {k.cl(k.land(pred_inst(k, lk.l.P, leaf), k.le(k.v(i), k.num(k.i32, "3"))))},
                      {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
       });
    rc("listpb_loop_that_holds_a_written_list_fold_refused",
       "is used in a loop whose invariant holds an instance, or that holds a `fold` or an `unfold`",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {node_fn(k, lk, "f")};
           Var* i {k.local(f, "i", k.i32)};
           f->body = k.blk({k.decl(i, k.num(k.i32, "0")),
                            k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.le(k.v(i), k.num(k.i32, "3")))},
                                  {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                                  k.blk({wr_unfold(k, lk, f->param_var(0)), wr_fold(k, lk, f->param_var(0)),
                                         k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
       });
    rc("listpb_loop_that_holds_an_inserted_unfold_refused",
       "is used in a loop whose invariant holds an instance, or that holds a `fold` or an `unfold`",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {node_fn(k, lk, "f")};
           Var* i {k.local(f, "i", k.i32)};
           Var* a {k.local(f, "a", k.i32)};
           f->body =
               k.blk({k.decl(i, k.num(k.i32, "0")),
                      k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.le(k.v(i), k.num(k.i32, "3")))},
                            {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                            k.blk({ins_unfold(k, lk, f->param_var(0)), k.decl(a, k.leaf(k.pn(f->param_var(0)), 0)),
                                   k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
       });
    // ---- the backstops of lowering (a program check_program refuses, lowered raw) ----
    ru("listpb_lower_inserted_fold", "an inserted statement that is not an `unfold` of a list instance",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {node_fn(k, lk, "f")};
           f->body = k.blk({k.b.fold_stmt(pred_inst(k, lk.l.P, k.pn(f->param_var(0))), k.at(), true)});
           k.done(f);
       });
    ru("listpb_lower_inserted_unfold_over_a_formal", "an inserted statement that is not an `unfold` of a list instance",
       [=](Kit& k)
       {
           const LPbKit lk {lpb_kit(k)};
           Function* f {node_fn(k, lk, "f")};
           f->body = k.blk({k.b.unfold_stmt(pred_inst(k, lk.l.P, k.F(f, 0)), k.at(), true)});
           k.done(f);
       });

    // ---- through Silicon ----
    lc("listpb_unfold_guard",
       "the three unfolds the reader inserts in `pop` (the first opens the folded node, the second and third are skipped: the node is open), `twice` (a second read), `peek` (a conditional read: the unfold is skipped for NULL)",
       [=](Kit& k)
       {
           unfold_program(k, 0);
       });
    lc("listpb_unfold_without_the_list",
       "a read of `n->x` with no list held: the guard skips the unfold, the read's own `permission` row fails",
       [=](Kit& k)
       {
           const SrcLoc read {unfold_program(k, 1)};
           k.fail("permission", read);
       });
    lc("listpb_pop_drops_the_rest",
       "`pop` that stores NULL into `s->head` and frees the node: the list the node owned stays held, a leak at the return",
       [=](Kit& k)
       {
           k.fail_only("leak", unfold_program(k, 2), 2U, 1U);
       });
    lc("listpb_written_forms",
       "a written `unfold` then `fold` of the list `n` owns (a null `n` too), a read between them (the inserted unfold is skipped), a node whose `next` holds NULL folded by the written `fold` (item 8's step for the null instance), two nodes folded one each",
       [=](Kit& k)
       {
           written_program(k, 0);
       });
    lc("listpb_written_unfold_twice", "`unfold` of the list `n` owns twice: the second has no instance to take",
       [=](Kit& k)
       {
           k.fail("permission", written_program(k, 1));
       });
    lc("listpb_written_fold_of_a_folded_node",
       "`fold` of the list `n` owns while it is folded: the node's cells are not held",
       [=](Kit& k)
       {
           k.fail_only("permission", written_program(k, 2), 6U, 0U);
       });
    lc("listpb_written_fold_without_the_next_list",
       "`fold` of a node whose `next` holds a block, no list: the list `n->next` owns is not held",
       [=](Kit& k)
       {
           k.fail_only("permission", written_program(k, 3), 6U, 4U);
       });
}

} // namespace
