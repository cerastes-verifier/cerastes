// (included by selftest.cpp) M4.5f1 session 2, Part B (record 0069 items 8 to 10): getters (a `pure` function over an instance whose value is one `unfolding`), applications of them in a
// contract, at calls and returns, in `f__wf`, and `cerastes_old_value`.  The cases are named `get_*`; `get_*` refusals are check_program's (the position rules) or lowering's backstops.
namespace {

// `int cell_value(struct cell *c)`: a getter over the predicate `cell`, its value `unfolding cell(c) in c->x`
Function* getter_make(Kit& k, Function* P, const Type& SP, const std::string& name = "cell_value", bool direct = false)
{
    Function* g {k.fn(name, k.i32, {{"c", SP}})};
    g->pure = true;
    g->direct_form = direct;
    k.req(g, pred_inst(k, P, k.F(g, 0)));
    g->pure_body = k.b.unfolding(pred_inst(k, P, k.F(g, 0)), k.leaf(k.F(g, 0), 0), name + "(c)", k.at());
    k.done(g);
    return g;
}

void define_getter_cases()
{
    // ---- B1: the getter's Viper function and its definition check ----
    lc("get_getter_alone",
       "a predicate over one member and its getter: the function `pg_cell_value__<id>` (acc(P, wildcard), an unfolding body) and its `__wf` method",
       [=](Kit& k)
       {
           StructType* S {k.strukt("cell", {{"x", k.i32}})};
           const Type SP {k.ptr(k.st(S))};
           Function* P {pred_make(k, "cell", SP)};
           getter_make(k, P, SP);
           Function* mn {k.fn("main", k.i32)};
           mn->body = k.blk({k.ret(k.num(k.i32, "0"))});
           k.done(mn);
       });
    // a getter whose value has an operation: its obligations are rows of the definition check, in the function, at the operation (record 0062 item 9)
    const auto op_getter = [=](Kit& k, bool overflow) -> SrcLoc
    {
        StructType* S {k.strukt("cell", {{"x", k.i32}})};
        const Type SP {k.ptr(k.st(S))};
        Function* P {pred_make(k, "cell", SP)};
        Function* g {k.fn("cell_op", k.i32, {{"c", SP}})};
        g->pure = true;
        k.req(g, pred_inst(k, P, k.F(g, 0)));
        const Expr* op {overflow ? k.add(k.leaf(k.F(g, 0), 0), k.num(k.i32, "1"))
                                 : k.div(k.leaf(k.F(g, 0), 0), k.num(k.i32, "2"))};
        g->pure_body = k.b.unfolding(pred_inst(k, P, k.F(g, 0)), op, "cell_op(c)", k.at());
        k.done(g);
        Function* mn {k.fn("main", k.i32)};
        mn->body = k.blk({k.ret(k.num(k.i32, "0"))});
        k.done(mn);
        return op->loc;
    };
    lc("get_getter_value_division",
       "a getter whose value is `c->x / 2`: no operation can fail, the definition check holds",
       [=](Kit& k)
       {
           op_getter(k, false);
       });
    lc("get_getter_value_overflow",
       "a getter whose value is `c->x + 1`: the leaf may be INT_MAX, the overflow row of the definition check fails at the `+`",
       [=](Kit& k)
       {
           k.fail("overflow", op_getter(k, true));
       });

    // a prelude function in a getter's value: the prelude functions print an empty `decreases` in a program that holds a getter, as in one that holds a `pf_` function (record 0069 item 8, 0062 item 6)
    lc("get_getter_value_prelude_function",
       "a getter whose value is `c->x & m` applies a prelude function: with the empty `decreases` Silicon's termination check accepts it",
       [=](Kit& k)
       {
           StructType* S {k.strukt("cell", {{"x", k.i32}})};
           const Type SP {k.ptr(k.st(S))};
           Function* P {pred_make(k, "cell", SP)};
           Function* g {k.fn("cell_masked", k.i32, {{"c", SP}, {"m", k.i32}})};
           g->pure = true;
           k.req(g, pred_inst(k, P, k.F(g, 0)));
           g->pure_body = k.b.unfolding(pred_inst(k, P, k.F(g, 0)), k.band(k.leaf(k.F(g, 0), 0), k.F(g, 1)),
                                        "cell_masked(c, m)", k.at());
           k.done(g);
           Function* mn {k.fn("main", k.i32)};
           mn->body = k.blk({k.ret(k.num(k.i32, "0"))});
           k.done(mn);
       });

    // ---- B2: applications of a getter in a contract, at calls and returns, in `f__wf` (record 0069 item 8): cell.c over one member with `cell_value` ----
    // The contracts state values through `cell_value`; main cannot read one (a getter is applied in contracts only), so the values a caller learns from a callee's `ensures` are used by a
    // callee's `requires` (`cell_check`) and by the caller's own `ensures` (`five`).  A callee that returns the cell does not keep the value: its `ensures` is a fresh instance (item 8: no
    // keep fact), the value is stated with `cerastes_old_value` (B3).
    // modes: 0 verifies; 1 `six` promises `cell_value(c) == 7` after cell_set(c, 6) (the return's postcondition row); 2 `big` sets 500 and then calls `cell_check`, whose `requires` is
    // `cell_value(c) <= 100` (the call's precondition row); 3 a contract applies `cell_value(d)` for a pointer `d` that its contract holds no instance of (the `__wf` row and the
    // return's framing row); 4 the application stands before the instance in one clause (`cell_value(c) == 0 && cell(c)`: the instance is not in view); 5 the same in a `requires`
    const auto get_cell_program = [=](Kit& k, int mode, std::vector<SrcLoc>* locs) -> SrcLoc
    {
        StructType* S {k.strukt("cell", {{"x", k.i32}})};
        const Type SP {k.ptr(k.st(S))};
        Function* m {heap_alloc_view(k, "malloc", k.st(S), false)};
        Function* fr {heap_free_view(k, k.st(S))};
        Function* ab {k.abort_fn()};
        Function* P {pred_make(k, "cell", SP)};
        Function* g {getter_make(k, P, SP)};
        SrcLoc where;
        const auto value_of = [&](const Expr* arg, const char* text)
        {
            return k.b.apply(g, {arg}, text, k.at());
        };
        // struct cell *create_cell(void) ensures cell(r) && cell_value(r) == 0
        Function* create {k.fn("create_cell", SP)};
        {
            Var* c {k.local(create, "c", SP)};
            std::vector<const Stmt*> body {k.decl(c, k.call(m, {})),
                                           k.iff(k.eq(k.pn(c), k.nul(SP)), k.blk({k.es(k.call(ab, {}))})),
                                           k.lstore(k.pn(c), 0, k.num(k.i32, "0")),
                                           k.b.fold_stmt(pred_inst(k, P, k.pn(c)), k.at()), k.ret(k.pn(c))};
            k.ens(create, k.land(pred_inst(k, P, k.R(create)),
                                 k.eq(value_of(k.R(create), "cell_value(r)"), k.num(k.i32, "0"))));
            create->body = k.blk(body);
            k.done(create);
        }
        // void cell_set(struct cell *c, int v) requires cell(c) ensures cell(c) && cell_value(c) == v
        Function* set {k.fn("cell_set", k.vd, {{"c", SP}, {"v", k.i32}})};
        {
            const Var* c {set->param_var(0)};
            k.req(set, pred_inst(k, P, k.F(set, 0)));
            k.ens(set, k.land(pred_inst(k, P, k.F(set, 0)), k.eq(value_of(k.F(set, 0), "cell_value(c)"), k.F(set, 1))));
            set->body = k.blk({k.b.unfold_stmt(pred_inst(k, P, k.pn(c)), k.at()), k.lstore(k.pn(c), 0, k.pv(set, 1)),
                               k.b.fold_stmt(pred_inst(k, P, k.pn(c)), k.at())});
            k.done(set);
        }
        // void cell_check(struct cell *c) requires cell(c) && cell_value(c) <= 100 ensures cell(c)
        Function* chk {k.fn("cell_check", k.vd, {{"c", SP}})};
        {
            k.req(chk, k.land(pred_inst(k, P, k.F(chk, 0)),
                              k.le(value_of(k.F(chk, 0), "cell_value(c)"), k.num(k.i32, "100"))));
            k.ens(chk, pred_inst(k, P, k.F(chk, 0)));
            chk->body = k.blk({});
            k.done(chk);
        }
        // void cell_dispose(struct cell *c) requires cell(c)
        Function* dispose {k.fn("cell_dispose", k.vd, {{"c", SP}})};
        {
            const Var* c {dispose->param_var(0)};
            k.req(dispose, pred_inst(k, P, k.F(dispose, 0)));
            dispose->body = k.blk({k.b.unfold_stmt(pred_inst(k, P, k.pn(c)), k.at()), k.es(k.call(fr, {k.pn(c)}))});
            k.done(dispose);
        }
        // void five(struct cell *c) requires cell(c) ensures cell(c) { cell_set(c, 5); cell_check(c); }
        Function* five {k.fn("five", k.vd, {{"c", SP}})};
        {
            const Var* c {five->param_var(0)};
            k.req(five, pred_inst(k, P, k.F(five, 0)));
            k.ens(five, pred_inst(k, P, k.F(five, 0)));
            five->body = k.blk({k.es(k.call(set, {k.pn(c), k.num(k.i32, "5")})), k.es(k.call(chk, {k.pn(c)}))});
            k.done(five);
        }
        // void six(struct cell *c) requires cell(c) ensures cell(c) && cell_value(c) == 6 { cell_set(c, 6); }
        Function* six {k.fn("six", k.vd, {{"c", SP}})};
        {
            const Var* c {six->param_var(0)};
            k.req(six, pred_inst(k, P, k.F(six, 0)));
            k.ens(six, k.land(pred_inst(k, P, k.F(six, 0)),
                              k.eq(value_of(k.F(six, 0), "cell_value(c)"), k.num(k.i32, mode == 1 ? "7" : "6"))));
            six->body = k.blk({k.es(k.call(set, {k.pn(c), k.num(k.i32, "6")}))});
            k.done(six);
            if (mode == 1)
            {
                where = six->end_loc;
            }
        }
        if (mode == 2)
        {
            // void big(struct cell *c) requires cell(c) ensures cell(c) { cell_set(c, 500); cell_check(c); }
            Function* big {k.fn("big", k.vd, {{"c", SP}})};
            const Var* c {big->param_var(0)};
            k.req(big, pred_inst(k, P, k.F(big, 0)));
            k.ens(big, pred_inst(k, P, k.F(big, 0)));
            const Expr* bad {k.call(chk, {k.pn(c)})};
            big->body = k.blk({k.es(k.call(set, {k.pn(c), k.num(k.i32, "500")})), k.es(bad)});
            k.done(big);
            where = bad->loc;
        }
        if (mode == 6)
        {
            // void consume(struct cell *c) requires cell(c) ensures cell_value(c) == 0 { unfold cell(c); free(c); }: the instance is in the `requires` only, which frames no
            // application of the `ensures` (the state of an `ensures` is the return state, where the instance is gone)
            Function* consume {k.fn("consume", k.vd, {{"c", SP}})};
            const Var* c {consume->param_var(0)};
            k.req(consume, pred_inst(k, P, k.F(consume, 0)));
            const Expr* app {value_of(k.F(consume, 0), "cell_value(c)")};
            k.ens(consume, k.eq(app, k.num(k.i32, "0")));
            consume->body = k.blk({k.b.unfold_stmt(pred_inst(k, P, k.pn(c)), k.at()), k.es(k.call(fr, {k.pn(c)}))});
            k.done(consume);
            where = app->loc;
            if (locs != nullptr)
            {
                locs->push_back(consume->end_loc);
            }
        }
        if (mode >= 3 && mode <= 5)
        {
            // void peek(struct cell *c, struct cell *d): the contracts of modes 3 to 5
            Function* peek {k.fn("peek", k.vd, {{"c", SP}, {"d", SP}})};
            const Expr* app {nullptr};
            if (mode == 3)
            {
                k.req(peek, pred_inst(k, P, k.F(peek, 0)));
                app = value_of(k.F(peek, 1), "cell_value(d)");
                k.ens(peek, k.land(pred_inst(k, P, k.F(peek, 0)), k.eq(app, k.num(k.i32, "0"))));
            }
            else if (mode == 4)
            {
                k.req(peek, pred_inst(k, P, k.F(peek, 0)));
                app = value_of(k.F(peek, 0), "cell_value(c)");
                k.ens(peek, k.land(k.eq(app, k.num(k.i32, "0")), pred_inst(k, P, k.F(peek, 0))));
            }
            else
            {
                app = value_of(k.F(peek, 0), "cell_value(c)");
                k.req(peek, k.land(k.eq(app, k.num(k.i32, "0")), pred_inst(k, P, k.F(peek, 0))));
                k.ens(peek, pred_inst(k, P, k.F(peek, 0)));
            }
            peek->body = k.blk({});
            k.done(peek);
            where = app->loc;
            if (locs != nullptr)
            {
                locs->push_back(app->loc);
                locs->push_back(peek->end_loc);
            }
        }
        // int main(void): c = create_cell(); cell_check(c); five(c); six(c); cell_dispose(c)
        Function* mn {k.fn("main", k.i32)};
        {
            Var* c {k.local(mn, "c", SP)};
            mn->body =
                k.blk({k.decl(c, k.call(create, {})), k.es(k.call(chk, {k.pn(c)})), k.es(k.call(five, {k.pn(c)})),
                       k.es(k.call(six, {k.pn(c)})), k.es(k.call(dispose, {k.pn(c)})), k.ret(k.num(k.i32, "0"))});
            k.done(mn);
        }
        return where;
    };
    lc("get_cell",
       "cell.c with a getter: create_cell and cell_set promise their values through cell_value, cell_check requires one, five and six rest on them; every row holds",
       [=](Kit& k)
       {
           get_cell_program(k, 0, nullptr);
       });
    lc("get_cell_wrong_postcondition",
       "six promises cell_value(c) == 7 after cell_set(c, 6): the return's postcondition row fails",
       [=](Kit& k)
       {
           k.fail("postcondition", get_cell_program(k, 1, nullptr));
       });
    lc("get_cell_wrong_precondition",
       "big sets 500 and calls cell_check, whose requires is cell_value(c) <= 100: the call's precondition row fails",
       [=](Kit& k)
       {
           k.fail("precondition", get_cell_program(k, 2, nullptr));
       });
    lc("get_cell_application_without_instance",
       "a contract applies cell_value(d) for a pointer d whose instance the contract does not hold: the `__wf` row and the return's framing row (permission) fail",
       [=](Kit& k)
       {
           std::vector<SrcLoc> locs;
           get_cell_program(k, 3, &locs);
           k.fail("permission", locs[0]);
           k.fail_only("permission", locs[1], 4U, 3U);
           // when `d == c` the value the clause asks for is `c`'s, which the contract does not state: the clause is also a failed postcondition
           k.fail("postcondition", locs[1]);
       });
    lc("get_cell_application_before_instance",
       "`cell_value(c) == 0 && cell(c)` in an ensures: the instance comes after the application, so it is not in view: the `__wf` row fails",
       [=](Kit& k)
       {
           k.fail("permission", get_cell_program(k, 4, nullptr));
       });
    lc("get_cell_application_of_the_other_list",
       "consume(c) requires cell(c) and promises cell_value(c) == 0 without handing the cell back: the instance of the requires frames nothing in the ensures, the `__wf` row fails",
       [=](Kit& k)
       {
           std::vector<SrcLoc> locs;
           k.fail("permission", get_cell_program(k, 6, &locs));
           k.fail("permission",
                  locs[0]); // and the return's framing row: the instance is gone when the function returns
       });
    lc("get_cell_application_before_instance_requires", "the same in a requires: the `__wf` row fails",
       [=](Kit& k)
       {
           k.fail("permission", get_cell_program(k, 5, nullptr));
       });

    // ---- B3: `cerastes_old_value` (record 0069 item 10) and the direct form (item 9): cell.c with values ----
    // modes: 0 verifies (cell_inc, cell_get, cell_swap, main reads the swapped value); 1 `cell_inc` promises `cell_value(c) == cell_value(c) + v` (the state of both is the return's); 2 a
    // `cell_swap` that swaps nothing; 3 `main` checks the wrong number after the swap; 4 an `old_value` of a pointer whose instance the `requires` does not hold (the `__wf` row);
    // 5 the same program written with the direct form `cerastes_unfolding(cell(c), c->x)` for the getter (item 9: the synthesized getter `pg_unf__<id>`); 6 its twin with the wrong number
    const auto get_old_program = [=](Kit& k, int mode, std::vector<SrcLoc>* locs) -> SrcLoc
    {
        StructType* S {k.strukt("cell", {{"x", k.i32}})};
        const Type SP {k.ptr(k.st(S))};
        Function* m {heap_alloc_view(k, "malloc", k.st(S), false)};
        Function* fr {heap_free_view(k, k.st(S))};
        Function* ab {k.abort_fn()};
        Function* P {pred_make(k, "cell", SP)};
        const bool direct {mode == 5 || mode == 6};
        Function* g {getter_make(k, P, SP, direct ? "cerastes_unfolding" : "cell_value", direct)};
        SrcLoc where;
        const auto value_of = [&](const Expr* arg)
        {
            return k.b.apply(g, {arg}, direct ? "cerastes_unfolding(cell(c), c->x)" : "cell_value(c)", k.at());
        };
        const auto old_of = [&](const Expr* formal)
        {
            return k.b.old_value(value_of(formal), "cerastes_old_value(cell_value(c))", k.at());
        };
        const auto inst = [&](Function* f, int i)
        {
            return pred_inst(k, P, k.F(f, i));
        };
        // struct cell *create_cell(void) ensures cell(r) && cell_value(r) == 0
        Function* create {k.fn("create_cell", SP)};
        {
            Var* c {k.local(create, "c", SP)};
            k.ens(create, k.land(pred_inst(k, P, k.R(create)), k.eq(value_of(k.R(create)), k.num(k.i32, "0"))));
            create->body =
                k.blk({k.decl(c, k.call(m, {})), k.iff(k.eq(k.pn(c), k.nul(SP)), k.blk({k.es(k.call(ab, {}))})),
                       k.lstore(k.pn(c), 0, k.num(k.i32, "0")), k.b.fold_stmt(pred_inst(k, P, k.pn(c)), k.at()),
                       k.ret(k.pn(c))});
            k.done(create);
        }
        // void cell_set(struct cell *c, int v) requires cell(c) ensures cell(c) && cell_value(c) == v
        Function* set {k.fn("cell_set", k.vd, {{"c", SP}, {"v", k.i32}})};
        {
            const Var* c {set->param_var(0)};
            k.req(set, inst(set, 0));
            k.ens(set, k.land(inst(set, 0), k.eq(value_of(k.F(set, 0)), k.F(set, 1))));
            set->body = k.blk({k.b.unfold_stmt(pred_inst(k, P, k.pn(c)), k.at()), k.lstore(k.pn(c), 0, k.pv(set, 1)),
                               k.b.fold_stmt(pred_inst(k, P, k.pn(c)), k.at())});
            k.done(set);
        }
        // void cell_inc(struct cell *c, int v) requires cell(c) && 0 <= v && v <= 1000 && cell_value(c) <= 1000000
        //                                      ensures cell(c) && cell_value(c) == cerastes_old_value(cell_value(c)) + v
        Function* inc {k.fn("cell_inc", k.vd, {{"c", SP}, {"v", k.i32}})};
        {
            const Var* c {inc->param_var(0)};
            Var* t {k.local(inc, "t", k.i32)};
            k.req(inc, inst(inc, 0));
            k.req(inc, k.land(k.le(k.num(k.i32, "0"), k.F(inc, 1)), k.le(k.F(inc, 1), k.num(k.i32, "1000"))));
            k.req(inc, k.le(value_of(k.F(inc, 0)), k.num(k.i32, "1000000")));
            const Expr* now {value_of(k.F(inc, 0))};
            const Expr* sum {mode == 1 ? k.add(value_of(k.F(inc, 0)), k.F(inc, 1))
                                       : k.add(old_of(k.F(inc, 0)), k.F(inc, 1))};
            k.ens(inc, k.land(inst(inc, 0), k.eq(now, sum)));
            inc->body = k.blk({k.b.unfold_stmt(pred_inst(k, P, k.pn(c)), k.at()), k.decl(t, k.leaf(k.pn(c), 0)),
                               k.lstore(k.pn(c), 0, k.add(k.v(t), k.pv(inc, 1))),
                               k.b.fold_stmt(pred_inst(k, P, k.pn(c)), k.at())});
            k.done(inc);
            if (mode == 1)
            {
                where = inc->end_loc;
                if (locs != nullptr)
                {
                    locs->push_back(sum->loc);
                }
            }
        }
        // int cell_get(struct cell *c) requires cell(c) ensures cell(c) && r == cerastes_old_value(cell_value(c)) && cell_value(c) == r
        Function* get {k.fn("cell_get", k.i32, {{"c", SP}})};
        {
            const Var* c {get->param_var(0)};
            Var* t {k.local(get, "t", k.i32)};
            k.req(get, inst(get, 0));
            k.ens(get, k.land(k.land(inst(get, 0), k.eq(k.R(get), old_of(k.F(get, 0)))),
                              k.eq(value_of(k.F(get, 0)), k.R(get))));
            get->body = k.blk({k.b.unfold_stmt(pred_inst(k, P, k.pn(c)), k.at()), k.decl(t, k.leaf(k.pn(c), 0)),
                               k.b.fold_stmt(pred_inst(k, P, k.pn(c)), k.at()), k.ret(k.v(t))});
            k.done(get);
        }
        // void cell_swap(struct cell *a, struct cell *b) requires cell(a) && cell(b)
        //   ensures cell(a) && cell(b) && cell_value(a) == cerastes_old_value(cell_value(b)) && cell_value(b) == cerastes_old_value(cell_value(a))
        Function* swap {k.fn("cell_swap", k.vd, {{"a", SP}, {"b", SP}})};
        {
            Var* t1 {k.local(swap, "t1", k.i32)};
            Var* t2 {k.local(swap, "t2", k.i32)};
            k.req(swap, k.land(inst(swap, 0), inst(swap, 1)));
            k.ens(swap, k.land(k.land(inst(swap, 0), inst(swap, 1)),
                               k.land(k.eq(value_of(k.F(swap, 0)), old_of(k.F(swap, 1))),
                                      k.eq(value_of(k.F(swap, 1)), old_of(k.F(swap, 0))))));
            std::vector<const Stmt*> body {k.decl(t1, k.call(get, {k.pn(swap->param_var(0))})),
                                           k.decl(t2, k.call(get, {k.pn(swap->param_var(1))}))};
            if (mode != 2)
            {
                body.push_back(k.es(k.call(set, {k.pn(swap->param_var(0)), k.v(t2)})));
                body.push_back(k.es(k.call(set, {k.pn(swap->param_var(1)), k.v(t1)})));
            }
            swap->body = k.blk(body);
            k.done(swap);
            if (mode == 2)
            {
                where = swap->end_loc;
            }
        }
        // void cell_dispose(struct cell *c) requires cell(c)
        Function* dispose {k.fn("cell_dispose", k.vd, {{"c", SP}})};
        {
            const Var* c {dispose->param_var(0)};
            k.req(dispose, inst(dispose, 0));
            dispose->body = k.blk({k.b.unfold_stmt(pred_inst(k, P, k.pn(c)), k.at()), k.es(k.call(fr, {k.pn(c)}))});
            k.done(dispose);
        }
        if (mode == 4)
        {
            // void peek(struct cell *c, struct cell *d) requires cell(c) ensures cell(c) && cerastes_old_value(cell_value(d)) == 0
            Function* peek {k.fn("peek", k.vd, {{"c", SP}, {"d", SP}})};
            k.req(peek, inst(peek, 0));
            const Expr* o {old_of(k.F(peek, 1))};
            k.ens(peek, k.land(inst(peek, 0), k.eq(o, k.num(k.i32, "0"))));
            peek->body = k.blk({});
            k.done(peek);
            where = o->a->loc;
            if (locs != nullptr)
            {
                locs->push_back(peek->end_loc);
            }
        }
        // int main(void): c1, c2 = create_cell(); cell_set(c1, 5); cell_set(c2, 10); cell_inc(c1, 3); cell_swap(c1, c2); t = cell_get(c1); check(t == 10); dispose both
        Function* mn {k.fn("main", k.i32)};
        {
            Var* c1 {k.local(mn, "c1", SP)};
            Var* c2 {k.local(mn, "c2", SP)};
            Var* t {k.local(mn, "t", k.i32)};
            const Stmt* ck {k.chk(k.eq(k.v(t), k.num(k.i32, mode == 3 || mode == 6 ? "5" : "10")))};
            mn->body = k.blk(
                {k.decl(c1, k.call(create, {})), k.decl(c2, k.call(create, {})),
                 k.es(k.call(set, {k.pn(c1), k.num(k.i32, "5")})), k.es(k.call(set, {k.pn(c2), k.num(k.i32, "10")})),
                 k.es(k.call(swap, {k.pn(c1), k.pn(c2)})), k.decl(t, k.call(get, {k.pn(c1)})), ck,
                 k.es(k.call(dispose, {k.pn(c1)})), k.es(k.call(dispose, {k.pn(c2)})), k.ret(k.num(k.i32, "0"))});
            k.done(mn);
            if (mode == 3 || mode == 6)
            {
                where = ck->loc;
            }
        }
        return where;
    };
    lc("get_old_cell",
       "cell.c with values and old values: cell_inc adds to the value it entered with, cell_get returns it, cell_swap exchanges two, main reads the swapped value; every row holds",
       [=](Kit& k)
       {
           get_old_program(k, 0, nullptr);
       });
    lc("get_old_cell_not_old",
       "cell_inc promises cell_value(c) == cell_value(c) + v (no old): the return's postcondition row fails",
       [=](Kit& k)
       {
           std::vector<SrcLoc> locs;
           k.fail("postcondition", get_old_program(k, 1, &locs));
           k.fail("overflow",
                  locs[0]); // `__wf`: the sum of two values of the same state is not bounded by the `requires`
       });
    lc("get_old_cell_swap_nothing", "cell_swap that exchanges nothing: the return's postcondition row fails",
       [=](Kit& k)
       {
           k.fail("postcondition", get_old_program(k, 2, nullptr));
       });
    lc("get_old_cell_wrong_number", "main checks t == 5 after the swap: the callee's ensures give 10, the check fails",
       [=](Kit& k)
       {
           k.fail("check", get_old_program(k, 3, nullptr));
       });
    lc("get_old_cell_old_of_a_pointer_the_requires_does_not_hold",
       "ensures `cerastes_old_value(cell_value(d)) == 0` for a d the requires holds no instance of: the `__wf` row (permission) fails",
       [=](Kit& k)
       {
           std::vector<SrcLoc> locs;
           k.fail("permission", get_old_program(k, 4, &locs));
           k.fail("postcondition", locs[0]); // `d == c` is possible, and the clause asks for the value at c to be 0
       });
    lc("get_direct_form",
       "the same cell.c with the direct form cerastes_unfolding(cell(c), c->x) in place of cell_value(c): the synthesized getter `pg_unf__<id>`; every row holds",
       [=](Kit& k)
       {
           get_old_program(k, 5, nullptr);
       });
    lc("get_direct_form_wrong_number", "the direct form's twin: main checks t == 5 after the swap, the check fails",
       [=](Kit& k)
       {
           k.fail("check", get_old_program(k, 6, nullptr));
       });

    // ---- the position rules of check_program (record 0069 items 8 to 10) ----
    rc("get_unfolding_in_a_contract", "an `unfolding` that is not the whole value of a getter",
       [=](Kit& k)
       {
           StructType* S {k.strukt("cell", {{"x", k.i32}})};
           const Type SP {k.ptr(k.st(S))};
           Function* P {pred_make(k, "cell", SP)};
           Function* f {k.fn("f", k.vd, {{"c", SP}})};
           k.req(f, pred_inst(k, P, k.F(f, 0)));
           k.ens(f, k.land(pred_inst(k, P, k.F(f, 0)),
                           k.eq(k.b.unfolding(pred_inst(k, P, k.F(f, 0)), k.leaf(k.F(f, 0), 0), "u", k.at()),
                                k.num(k.i32, "0"))));
           f->body = k.blk({});
           k.done(f);
       });
    rc("get_unfolding_not_the_whole_value", "an `unfolding` that is not the whole value of a getter",
       [=](Kit& k)
       {
           StructType* S {k.strukt("cell", {{"x", k.i32}})};
           const Type SP {k.ptr(k.st(S))};
           Function* P {pred_make(k, "cell", SP)};
           Function* g {k.fn("cell_value", k.i32, {{"c", SP}})};
           g->pure = true;
           k.req(g, pred_inst(k, P, k.F(g, 0)));
           g->pure_body =
               k.add(k.b.unfolding(pred_inst(k, P, k.F(g, 0)), k.leaf(k.F(g, 0), 0), "u", k.at()), k.num(k.i32, "1"));
           k.done(g);
       });
    rc("get_body_is_not_an_unfolding", "is not an `unfolding` of one of its instances",
       [=](Kit& k)
       {
           StructType* S {k.strukt("cell", {{"x", k.i32}})};
           const Type SP {k.ptr(k.st(S))};
           Function* P {pred_make(k, "cell", SP)};
           Function* g {k.fn("cell_value", k.i32, {{"c", SP}})};
           g->pure = true;
           k.req(g, pred_inst(k, P, k.F(g, 0)));
           g->pure_body = k.num(k.i32, "0");
           k.done(g);
       });
    rc("get_unfolding_of_another_pointer", "an `unfolding` of an instance that is not one of the `requires` instances",
       [=](Kit& k)
       {
           StructType* S {k.strukt("cell", {{"x", k.i32}})};
           const Type SP {k.ptr(k.st(S))};
           Function* P {pred_make(k, "cell", SP)};
           Function* g {k.fn("cell_value", k.i32, {{"c", SP}, {"d", SP}})};
           g->pure = true;
           k.req(g, pred_inst(k, P, k.F(g, 0)));
           g->pure_body = k.b.unfolding(pred_inst(k, P, k.F(g, 1)), k.leaf(k.F(g, 1), 0), "u", k.at());
           k.done(g);
       });
    rc("get_read_of_another_pointer", "a read in the value of the getter",
       [=](Kit& k)
       {
           StructType* S {k.strukt("cell", {{"x", k.i32}})};
           const Type SP {k.ptr(k.st(S))};
           Function* P {pred_make(k, "cell", SP)};
           Function* g {k.fn("cell_value", k.i32, {{"c", SP}, {"d", k.ptr(k.i32)}})};
           g->pure = true;
           k.req(g, pred_inst(k, P, k.F(g, 0)));
           g->pure_body = k.b.unfolding(pred_inst(k, P, k.F(g, 0)), k.deref(k.F(g, 1)), "u", k.at());
           k.done(g);
       });
    rc("get_read_of_the_other_instance_object", "a read in the value of the getter",
       [=](Kit& k)
       {
           StructType* S {k.strukt("cell", {{"x", k.i32}})};
           const Type SP {k.ptr(k.st(S))};
           Function* P {pred_make(k, "cell", SP)};
           Function* g {k.fn("cell_first", k.i32, {{"p", SP}, {"q", SP}})};
           g->pure = true;
           k.req(g, k.land(pred_inst(k, P, k.F(g, 0)), pred_inst(k, P, k.F(g, 1))));
           g->pure_body = k.b.unfolding(pred_inst(k, P, k.F(g, 0)), k.leaf(k.F(g, 1), 0), "u", k.at());
           k.done(g);
       });
    rc("get_atom_in_requires", "an atom in the contract of the getter",
       [=](Kit& k)
       {
           StructType* S {k.strukt("cell", {{"x", k.i32}})};
           const Type SP {k.ptr(k.st(S))};
           Function* P {pred_make(k, "cell", SP)};
           Function* g {k.fn("cell_value", k.i32, {{"c", SP}, {"d", k.ptr(k.i32)}})};
           g->pure = true;
           k.req(g, pred_inst(k, P, k.F(g, 0)));
           k.req(g, k.b.atom(AtomKind::Reads, k.deref(k.F(g, 1)), -1, k.at()));
           g->pure_body = k.b.unfolding(pred_inst(k, P, k.F(g, 0)), k.leaf(k.F(g, 0), 0), "u", k.at());
           k.done(g);
       });
    rc("get_instance_in_ensures", "an instance in the `ensures` of the getter",
       [=](Kit& k)
       {
           StructType* S {k.strukt("cell", {{"x", k.i32}})};
           const Type SP {k.ptr(k.st(S))};
           Function* P {pred_make(k, "cell", SP)};
           Function* g {k.fn("cell_value", k.i32, {{"c", SP}})};
           g->pure = true;
           k.req(g, pred_inst(k, P, k.F(g, 0)));
           k.ens(g, pred_inst(k, P, k.F(g, 0)));
           g->pure_body = k.b.unfolding(pred_inst(k, P, k.F(g, 0)), k.leaf(k.F(g, 0), 0), "u", k.at());
           k.done(g);
       });
    rc("get_the_same_pointer_twice", "a pointer that is the argument of two instances",
       [=](Kit& k)
       {
           StructType* S {k.strukt("cell", {{"x", k.i32}})};
           const Type SP {k.ptr(k.st(S))};
           Function* P {pred_make(k, "cell", SP)};
           Function* g {k.fn("cell_value", k.i32, {{"c", SP}})};
           g->pure = true;
           k.req(g, k.land(pred_inst(k, P, k.F(g, 0)), pred_inst(k, P, k.F(g, 0))));
           g->pure_body = k.b.unfolding(pred_inst(k, P, k.F(g, 0)), k.leaf(k.F(g, 0), 0), "u", k.at());
           k.done(g);
       });
    // B2: where a getter may be applied
    const auto apply_program = [=](Kit& k, int mode)
    {
        StructType* S {k.strukt("cell", {{"x", k.i32}})};
        const Type SP {k.ptr(k.st(S))};
        Function* P {pred_make(k, "cell", SP)};
        Function* g {getter_make(k, P, SP)};
        Function* f {k.fn("f", k.vd, {{"c", SP}})};
        const auto app = [&](const Expr* arg)
        {
            return k.b.apply(g, {arg}, "cell_value(c)", k.at());
        };
        if (mode == 0)
        {
            // in a `check`
            Var* v {k.local(f, "v", SP)};
            f->body = k.blk({k.decl(v, k.pn(f->param_var(0))), k.chk(k.eq(app(k.pn(v)), k.num(k.i32, "0")))});
        }
        else if (mode == 1)
        {
            // in the contract of a function with no body
            k.req(f, k.land(pred_inst(k, P, k.F(f, 0)), k.eq(app(k.F(f, 0)), k.num(k.i32, "0"))));
            k.trusted(f);
        }
        else if (mode == 2)
        {
            // as the body of a `pure` function
            Function* h {k.fn("h", k.i32, {{"c", SP}})};
            h->pure = true;
            k.req(h, pred_inst(k, P, k.F(h, 0)));
            h->pure_body = k.b.unfolding(pred_inst(k, P, k.F(h, 0)), k.leaf(k.F(h, 0), 0), "u", k.at());
            Function* h2 {k.fn("h2", k.i32, {{"c", SP}})};
            h2->pure = true;
            h2->pure_body = app(k.F(h2, 0));
            k.done(h);
            k.done(h2);
            f->body = k.blk({});
        }
        else if (mode == 3)
        {
            // an instance argument that is `c + 1`
            k.req(f, pred_inst(k, P, k.F(f, 0)));
            k.ens(f, k.land(pred_inst(k, P, k.F(f, 0)),
                            k.eq(app(k.b.elem_addr(k.F(f, 0), k.num(k.i32, "1"), k.at(), ElemForm::Add)),
                                 k.num(k.i32, "0"))));
            f->body = k.blk({});
        }
        else if (mode == 4)
        {
            // an instance argument that is NULL
            k.req(f, pred_inst(k, P, k.F(f, 0)));
            k.ens(f, k.land(pred_inst(k, P, k.F(f, 0)), k.eq(app(k.nul(SP)), k.num(k.i32, "0"))));
            f->body = k.blk({});
        }
        else if (mode == 6)
        {
            // in a loop's condition (record 0074 item 17, Part G, lifted the refusal in a `check`: this is the refused position that stands in its place)
            Var* i {k.local(f, "i", k.i32)};
            k.req(f, pred_inst(k, P, k.F(f, 0)));
            k.ens(f, pred_inst(k, P, k.F(f, 0)));
            f->body = k.blk({k.decl(i, k.num(k.i32, "0")), k.whl(k.lt(app(k.pn(f->param_var(0))), k.num(k.i32, "3")),
                                                                 {}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                                                                 k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
        }
        else
        {
            // in a loop invariant
            Var* i {k.local(f, "i", k.i32)};
            k.req(f, pred_inst(k, P, k.F(f, 0)));
            k.ens(f, pred_inst(k, P, k.F(f, 0)));
            f->body = k.blk(
                {k.decl(i, k.num(k.i32, "0")),
                 k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.eq(app(k.F(f, 0)), k.num(k.i32, "0")))},
                       {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
        }
        k.done(f);
    };
    // (`get_apply_in_a_check` and `get_apply_in_a_check_reaches_lowering` are retired: record 0074 item 17, Part G, lifted the refusal of a getter in a `check`; their positions are the loop condition's, below, and the
    // `ghost_getter_*` cases of selftest_cases63.inc pin the accepted form and its held row)
    rc("get_apply_in_a_loop_condition", "an application of a `pure` function outside a `check`",
       [=](Kit& k)
       {
           apply_program(k, 6);
       });
    rc("get_apply_in_a_bodiless_contract", "outside the `requires` and `ensures` of a function with a body",
       [=](Kit& k)
       {
           apply_program(k, 1);
       });
    rc("get_apply_in_a_pure_body", "outside the `requires` and `ensures` of a function with a body",
       [=](Kit& k)
       {
           apply_program(k, 2);
       });
    rc("get_apply_to_an_offset_pointer",
       "is a pointer the callee's `reads` names, and is not a parameter of the function",
       [=](Kit& k)
       {
           apply_program(k, 3);
       });
    rc("get_apply_to_null", "is a pointer the callee's `reads` names, and is not a parameter of the function",
       [=](Kit& k)
       {
           apply_program(k, 4);
       });
    rc("get_apply_in_a_loop_invariant", "written before it in this invariant holds",
       [=](Kit& k)
       {
           apply_program(k, 5);
       });
    ru("get_apply_in_a_loop_condition_reaches_lowering",
       "an application of a getter reached an expression lowering of a position that refuses it",
       [=](Kit& k)
       {
           apply_program(k, 6);
       });
    ru("get_apply_to_null_reaches_lowering", "the instance argument of a getter's application",
       [=](Kit& k)
       {
           apply_program(k, 4);
       });
    // B3: where `cerastes_old_value` may stand
    const auto old_program = [=](Kit& k, int mode)
    {
        StructType* S {k.strukt("cell", {{"x", k.i32}})};
        const Type SP {k.ptr(k.st(S))};
        Function* P {pred_make(k, "cell", SP)};
        Function* g {getter_make(k, P, SP)};
        Function* h {k.fn("plain", k.i32, {{"n", k.i32}})};
        h->pure = true;
        h->pure_body = k.F(h, 0);
        k.done(h);
        Function* f {k.fn("f", k.vd, {{"c", SP}, {"n", k.i32}})};
        const auto app = [&](const Expr* arg)
        {
            return k.b.apply(g, {arg}, "cell_value(c)", k.at());
        };
        const auto ov = [&](const Expr* a)
        {
            return k.b.old_value(a, "cerastes_old_value(...)", k.at());
        };
        const auto zero = [&](const Expr* e)
        {
            return k.eq(e, k.num(k.i32, "0"));
        };
        k.req(f, pred_inst(k, P, k.F(f, 0)));
        const Expr* inst {pred_inst(k, P, k.F(f, 0))};
        f->body = k.blk({});
        switch (mode)
        {
            case 0: // in a `requires`
                k.req(f, zero(ov(app(k.F(f, 0)))));
                k.ens(f, inst);
                break;
            case 1: // of something that is no getter
                k.ens(f, k.land(inst, zero(ov(k.b.apply(h, {k.F(f, 1)}, "plain(n)", k.at())))));
                break;
            case 2: // an argument that is no bare parameter
                k.ens(f, k.land(inst, zero(ov(app(k.F(f, 0))))));
                f->ensures_.back().expr =
                    k.land(inst, zero(k.b.old_value(
                                     k.b.apply(g, {k.b.elem_addr(k.F(f, 0), k.num(k.i32, "0"), k.at(), ElemForm::Add)},
                                               "cell_value(c)", k.at()),
                                     "cerastes_old_value(cell_value(c + 0))", k.at())));
                break;
            case 3: // in a `check`
            {
                Var* v {k.local(f, "v", SP)};
                k.ens(f, inst);
                f->body = k.blk({k.decl(v, k.pn(f->param_var(0))), k.chk(zero(ov(app(k.pn(v)))))});
                break;
            }
            case 4: // nested
                k.ens(f, k.land(inst, zero(ov(ov(app(k.F(f, 0)))))));
                break;
            case 5: // under `old`
                k.ens(f, k.land(inst, zero(k.old(ov(app(k.F(f, 0)))))));
                break;
            case 6: // the result as the argument
            {
                Function* r {k.fn("r", SP, {{"c", SP}})};
                k.req(r, pred_inst(k, P, k.F(r, 0)));
                k.ens(r, k.land(pred_inst(k, P, k.R(r)), zero(ov(app(k.R(r))))));
                r->body = k.blk({k.ret(k.F(r, 0))});
                k.done(r);
                break;
            }
            default: // in the `ensures` of a `pure` function
            {
                Function* q {k.fn("q", k.i32, {{"c", SP}})};
                q->pure = true;
                k.req(q, pred_inst(k, P, k.F(q, 0)));
                q->pure_body = k.b.unfolding(pred_inst(k, P, k.F(q, 0)), k.leaf(k.F(q, 0), 0), "u", k.at());
                k.ens(q, zero(ov(app(k.F(q, 0)))));
                k.done(q);
                k.ens(f, inst);
                break;
            }
        }
        k.done(f);
    };
    rc("get_old_value_in_a_requires", "`cerastes_old_value` outside the `ensures` of a function with a body",
       [=](Kit& k)
       {
           old_program(k, 0);
       });
    rc("get_old_value_of_a_non_getter", "`cerastes_old_value` of something that is not the application of a getter",
       [=](Kit& k)
       {
           old_program(k, 1);
       });
    rc("get_old_value_of_an_argument_that_is_no_parameter", "is not a bare parameter",
       [=](Kit& k)
       {
           old_program(k, 2);
       });
    rc("get_old_value_in_a_check", "`cerastes_old_value` outside the `ensures` of a function with a body",
       [=](Kit& k)
       {
           old_program(k, 3);
       });
    rc("get_old_value_nested", "`cerastes_old_value` of something that is not the application of a getter",
       [=](Kit& k)
       {
           old_program(k, 4);
       });
    rc("get_old_value_under_old", "`cerastes_old_value` under `old`",
       [=](Kit& k)
       {
           old_program(k, 5);
       });
    rc("get_old_value_of_the_result", "is not a bare parameter",
       [=](Kit& k)
       {
           old_program(k, 6);
       });
    rc("get_old_value_in_a_pure_ensures", "`cerastes_old_value` outside the `ensures` of a function with a body",
       [=](Kit& k)
       {
           old_program(k, 7);
       });
    // (the case `get_old_value_in_a_loop_invariant_reaches_lowering` is retired: record 0070 item 9 admits `cerastes_old_value` in a loop invariant; its program is `pl_old_value_ordinary_loop`)
    rc("get_a_getter_applies_a_getter", "applies the getter",
       [=](Kit& k)
       {
           StructType* S {k.strukt("cell", {{"x", k.i32}})};
           const Type SP {k.ptr(k.st(S))};
           Function* P {pred_make(k, "cell", SP)};
           Function* g {getter_make(k, P, SP)};
           Function* h {k.fn("cell_twice", k.i32, {{"c", SP}})};
           h->pure = true;
           k.req(h, pred_inst(k, P, k.F(h, 0)));
           h->pure_body = k.b.unfolding(pred_inst(k, P, k.F(h, 0)), k.b.apply(g, {k.F(h, 0)}, "cell_value(c)", k.at()),
                                        "u", k.at());
           k.done(h);
       });
}

} // namespace
