// (included by selftest.cpp) M4.5f2 session 1, Part A step A1 (record 0070 items 1 to 3, traps 1, 2, 3, 5, 10 and 11): a read predicate's body as data (`Function::pbody`).  Step A1 accepts exactly 0069's
// shape: `predbody_*` refusals are check_program's (positive identification of the body, the structural rules of a nested instance, the cycle rule), `predbody_lower_*` are the loud branches of
// lowering (a program check_program refuses, lowered raw: each site that was written for 0069's predicate reports an internal error naming the step of record 0070 that gives it its rule).
namespace {

// a one-member structure `node` and a read predicate over a pointer to it
struct PredBodyKit
{
    StructType* S {nullptr};
    Type SP;
    Function* P {nullptr};
};

PredBodyKit predbody_make(Kit& k, const std::string& name = "nodes")
{
    PredBodyKit r;
    r.S = k.strukt("node", {{"x", k.i32}});
    r.SP = k.ptr(k.st(r.S));
    r.P = pred_make(k, name, r.SP);
    return r;
}

// the predicate P as a guarded one (the guard `p == NULL || (...)`, item 1)
void predbody_nullable(Function* P)
{
    P->pbody.nullable = true;
}

// P nests an instance of Q over the member `member` of its structure
void predbody_nest(Function* P, const Function* Q, int member = 0)
{
    P->pbody.nested.callee = Q;
    P->pbody.nested.member = member;
    P->pbody.nested.member_name = "next";
    P->pbody.nested.text = Q->c_name + "(n->next)";
}

void define_predicate_body_cases()
{
    // ---- check_program: the body's data (positive identification: step A1 builds 0069's shape only) ----
    rc("predbody_guard_refused", "has the guard `p == NULL || (...)`",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nullable(b.P);
       });
    rc("predbody_guard_names_its_step", "built by step A2",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nullable(b.P);
       });
    rc("predbody_nested_refused", "nests an instance of 'nodes' (record 0070 item 1; built by step A2)",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nest(b.P, b.P);
       });
    rc("predbody_nested_not_a_predicate", "which is not a read predicate of the program",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           Function* g {k.fn("g", k.vd, {{"p", b.SP}})};
           g->body = k.blk({});
           k.done(g);
           predbody_nest(b.P, g);
       });
    rc("predbody_nested_link_not_a_pointer", "over a member that is not a pointer",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nest(b.P, b.P, 0);
       });
    rc("predbody_nested_link_out_of_range", "over a member that is not a pointer",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nest(b.P, b.P, 7);
       });
    rc("predbody_clause_refused", "has a value clause (record 0070 item 1; built by Part B)",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nest(b.P, b.P);
           PredicateBody::ValueClause c;
           c.op = BinaryOp::Lt;
           c.lhs = k.num(k.i32, "0");
           c.rhs = k.num(k.i32, "1");
           c.loc = k.at();
           b.P->pbody.clauses.push_back(c);
       });
    rc("predbody_clause_without_nested", "has a value clause but no nested instance to read",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           PredicateBody::ValueClause c;
           c.op = BinaryOp::Lt;
           c.lhs = k.num(k.i32, "0");
           c.rhs = k.num(k.i32, "1");
           c.loc = k.at();
           b.P->pbody.clauses.push_back(c);
       });
    // the cycle rule (item 1): two predicates that nest each other; each member is refused at its own definition
    rc("predbody_cycle_two_predicates", "is part of a cycle of predicates that is not a self-loop",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k, "a")};
           Function* Q {pred_make(k, "b", b.SP)};
           predbody_nest(b.P, Q);
           predbody_nest(Q, b.P);
       });
    rc("predbody_cycle_member_message_names_a", "the predicate 'a' is part of a cycle",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k, "a")};
           Function* Q {pred_make(k, "b", b.SP)};
           predbody_nest(b.P, Q);
           predbody_nest(Q, b.P);
       });
    rc("predbody_cycle_member_message_names_b", "the predicate 'b' is part of a cycle",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k, "a")};
           Function* Q {pred_make(k, "b", b.SP)};
           predbody_nest(b.P, Q);
           predbody_nest(Q, b.P);
       });
    rc("predbody_cycle_three_predicates", "the predicate 'c' is part of a cycle",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k, "a")};
           Function* Q {pred_make(k, "b", b.SP)};
           Function* R {pred_make(k, "c", b.SP)};
           predbody_nest(b.P, Q);
           predbody_nest(Q, R);
           predbody_nest(R, b.P);
       });
    rc("predbody_nesting_a_cycle_member", "nests an instance of the refused predicate 'a'",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k, "a")};
           Function* Q {pred_make(k, "b", b.SP)};
           Function* R {pred_make(k, "r", b.SP)};
           predbody_nest(b.P, Q);
           predbody_nest(Q, b.P);
           predbody_nest(R, b.P);
       });
    rc("predbody_nesting_a_refused_chain", "nests an instance of the refused predicate 'r'",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k, "a")};
           Function* Q {pred_make(k, "b", b.SP)};
           Function* R {pred_make(k, "r", b.SP)};
           Function* T {pred_make(k, "t", b.SP)};
           predbody_nest(b.P, Q);
           predbody_nest(Q, b.P);
           predbody_nest(R, b.P);
           predbody_nest(T, R);
       });

    // trap 11: a predicate's contract holds no instance (the same-pointer rules of `instance_rules` stand aside for a predicate, and `predicate_rules` refuses what they would have seen)
    rc("predbody_instance_in_a_predicate_contract",
       "has a body that is not `cerastes_owns_block(p)` over its parameter",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           Function* q {k.fn("q", Type::bool_type(), {{"p", b.SP}})};
           q->predicate = true;
           k.req(q, pred_inst(k, b.P, k.F(q, 0)));
           k.done(q);
       });

    // ---- lowering: every site written for 0069's predicate is an internal error for another body (the program is refused by check_program; lowered raw) ----
    // trap 1: the Viper predicate is driven by the data
    ru("predbody_lower_decl_guard",
       "the Viper predicate over the predicate 'nodes', whose body is guarded (`p == NULL || ...`) (record 0070, step A2",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nullable(b.P);
       });
    ru("predbody_lower_decl_nested",
       "the Viper predicate over the predicate 'nodes', whose body nests an instance (record 0070, step A2",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nest(b.P, b.P);
       });
    ru("predbody_lower_decl_clause", "holds a value clause (record 0070, step A2",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nest(b.P, b.P);
           PredicateBody::ValueClause c;
           c.op = BinaryOp::Lt;
           c.lhs = k.num(k.i32, "0");
           c.rhs = k.num(k.i32, "1");
           c.loc = k.at();
           b.P->pbody.clauses.push_back(c);
       });
    ru("predbody_lower_decl_no_block_atom", "has no block atom as its body",
       [=](Kit& k)
       {
           Function* p {k.fn("nodes", Type::bool_type(), {{"p", k.ptr(k.i32)}})};
           p->predicate = true;
           k.req(p, k.b.atom(AtomKind::Reads, k.deref(k.F(p, 0)), 0, k.at()));
           k.done(p);
       });
    // trap 1 and trap 10: `fold` and `unfold` take their rows from the data
    ru("predbody_lower_fold_guard",
       "a `fold` over the predicate 'nodes', whose body is guarded (`p == NULL || ...`) (record 0070, step A4",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nullable(b.P);
           Function* f {k.fn("f", k.vd, {{"n", b.SP}})};
           f->body = k.blk({k.b.fold_stmt(pred_inst(k, b.P, k.pn(f->param_var(0))), k.at())});
           k.done(f);
       });
    ru("predbody_lower_fold_nested",
       "a `fold` over the predicate 'nodes', whose body nests an instance (record 0070, step A4",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nest(b.P, b.P);
           Function* f {k.fn("f", k.vd, {{"n", b.SP}})};
           f->body = k.blk({k.b.fold_stmt(pred_inst(k, b.P, k.pn(f->param_var(0))), k.at())});
           k.done(f);
       });
    ru("predbody_lower_unfold_nested",
       "an `unfold` over the predicate 'nodes', whose body nests an instance (record 0070, step A4",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nest(b.P, b.P);
           Function* f {k.fn("f", k.vd, {{"n", b.SP}})};
           k.req(f, pred_inst(k, b.P, k.F(f, 0)));
           f->body = k.blk({k.b.unfold_stmt(pred_inst(k, b.P, k.pn(f->param_var(0))), k.at())});
           k.done(f);
       });
    // trap 2: the unit of a nullable predicate's instance
    ru("predbody_lower_unit_in_requires",
       "an instance in a contract over the nullable predicate 'nodes', whose instance may be null (record 0070, step A3",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nullable(b.P);
           Function* f {k.fn("f", k.vd, {{"n", b.SP}})};
           k.req(f, pred_inst(k, b.P, k.F(f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    ru("predbody_lower_unit_in_ensures", "an instance in a contract over the nullable predicate 'nodes'",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nullable(b.P);
           Function* f {k.fn("f", k.vd, {{"n", b.SP}})};
           k.ens(f, pred_inst(k, b.P, k.F(f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    ru("predbody_lower_call_rows", "the rows of a call (held, non-null, liveness) over the nullable predicate 'nodes'",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nullable(b.P);
           Function* g {k.fn("g", k.vd, {{"n", b.SP}})};
           k.req(g, pred_inst(k, b.P, k.F(g, 0)));
           k.trusted(g);
           k.done(g);
           Function* f {k.fn("f", k.vd, {{"n", b.SP}})};
           f->body = k.blk({k.es(k.call(g, {k.pn(f->param_var(0))}))});
           k.done(f);
       });
    ru("predbody_lower_return_rows",
       "the rows of a return (held, non-null, liveness) over the nullable predicate 'nodes'",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nullable(b.P);
           Function* f {k.fn("f", k.vd, {{"n", b.SP}})};
           k.req(f, pred_inst(k, b.P, k.F(f, 0)));
           k.ens(f, pred_inst(k, b.P, k.F(f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    // trap 5: the leak rows of a function end and of a loop's back edge are written for 0069's predicates
    ru("predbody_lower_leak_row",
       "the leak row of a function end or a loop's back edge over the predicate 'nodes', whose body is guarded (`p == NULL || ...`) (record 0070, step A3",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nullable(b.P);
           Function* f {k.fn("f", k.vd, {})};
           f->body = k.blk({});
           k.done(f);
       });
    ru("predbody_lower_leak_row_nested",
       "the leak row of a function end or a loop's back edge over the predicate 'nodes', whose body nests an instance",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           predbody_nest(b.P, b.P);
           Function* f {k.fn("f", k.vd, {})};
           f->body = k.blk({});
           k.done(f);
       });
    // traps 1 and 3: a getter over a guarded or recursive predicate is Part B's
    const auto getter_over = [=](Kit& k, int mode)
    {
        StructType* S {k.strukt("cell", {{"x", k.i32}})};
        const Type SP {k.ptr(k.st(S))};
        Function* P {pred_make(k, "cell", SP)};
        Function* g {getter_make(k, P, SP)};
        if (mode == 0)
        {
            predbody_nullable(P);
        }
        else if (mode == 1)
        {
            predbody_nest(P, P);
        }
        if (mode == 2)
        {
            // an application in a function's contract, the predicate guarded
            predbody_nullable(P);
            Function* f {k.fn("f", k.vd, {{"c", SP}})};
            k.req(f, k.land(pred_inst(k, P, k.F(f, 0)),
                            k.eq(k.b.apply(g, {k.F(f, 0)}, "cell_value(c)", k.at()), k.num(k.i32, "0"))));
            f->body = k.blk({});
            k.done(f);
        }
        if (mode == 3)
        {
            // an application in an `ensures`, the predicate recursive (not nullable: the unit stands), the framing row of the return
            predbody_nest(P, P);
            Function* f {k.fn("f", k.vd, {{"c", SP}})};
            k.req(f, pred_inst(k, P, k.F(f, 0)));
            k.ens(f, k.land(pred_inst(k, P, k.F(f, 0)),
                            k.eq(k.b.apply(g, {k.F(f, 0)}, "cell_value(c)", k.at()), k.num(k.i32, "0"))));
            f->body = k.blk({});
            k.done(f);
        }
    };
    ru("predbody_lower_getter_guard",
       "the Viper function of the getter 'cell_value' over the predicate 'cell', whose body is guarded (`p == NULL || ...`) (record 0070, Part B",
       [=](Kit& k)
       {
           getter_over(k, 0);
       });
    ru("predbody_lower_getter_nested",
       "the Viper function of the getter 'cell_value' over the predicate 'cell', whose body nests an instance (record 0070, Part B",
       [=](Kit& k)
       {
           getter_over(k, 1);
       });
    ru("predbody_lower_getter_wf", "the `__wf` method of the getter 'cell_value' over the predicate 'cell'",
       [=](Kit& k)
       {
           getter_over(k, 1);
       });
    ru("predbody_lower_getter_guard_of_an_application",
       "the guard of an application of the getter 'cell_value' over the predicate 'cell'",
       [=](Kit& k)
       {
           getter_over(k, 2);
       });
    ru("predbody_lower_getter_frame_row",
       "the framing row of an application of the getter 'cell_value' over the predicate 'cell'",
       [=](Kit& k)
       {
           getter_over(k, 3);
       });
}

} // namespace
