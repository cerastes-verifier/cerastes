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

// `struct tag { int x; struct tag *next; }`: member 0 a scalar, member 1 a link to the structure itself
StructType* link_struct(Kit& k, const std::string& tag)
{
    StructType* S {k.strukt(tag, {{"x", k.i32}})};
    k.prog.add_member(S, "next", k.ptr(k.st(S)), k.at());
    return S;
}

PredBodyKit predbody_make(Kit& k, const std::string& name = "nodes")
{
    PredBodyKit r;
    r.S = link_struct(k, "node");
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
void predbody_nest(Function* P, const Function* Q, int member = 1)
{
    P->pbody.nested.callee = Q;
    P->pbody.nested.member = member;
    const Type& pointee {*P->params[0U].type.pointee};
    if (pointee.is_struct() && member >= 0 && static_cast<size_t>(member) < pointee.struct_type->members.size())
    {
        P->pbody.nested.member_name = pointee.struct_type->members[static_cast<size_t>(member)].name;
    }
    P->pbody.nested.text = Q->c_name + "(p->" + P->pbody.nested.member_name + ")";
}

// a needle in the emitted text, at least `min` and at most `max` times
[[maybe_unused]] void pb_has(Kit& k, const std::string& needle, size_t min, size_t max)
{
    k.text_checks.push_back(
        [=](const std::string& t) -> std::string
        {
            size_t n {0U};
            for (size_t at {t.find(needle)}; at != std::string::npos; at = t.find(needle, at + 1U))
            {
                ++n;
            }
            return n >= min && n <= max ? std::string {}
                                        : "expected " + std::to_string(min) + " to " + std::to_string(max) + " of `" +
                                              needle + "`, found " + std::to_string(n);
        });
}

void define_predicate_body_cases()
{
    // ---- A2: the Viper predicate of a guarded, a recursive and a nesting body (record 0070 item 3) ----
    // `nodes` (nullable, nests itself over `next`), `box` (not nullable, nests `nodes` over its member `head`), `pair` (not nullable, nests the non-nullable `solo`): held in a contract by a function
    // with an empty body, so that the program is a read one and lowers
    lc("predbody_a2_predicates",
       "nodes is guarded and nests itself, box nests nodes, pair nests the non-nullable solo: the Viper predicates (the guard, the link leaf's lines, the nested unit)",
       [=](Kit& k)
       {
           StructType* S {link_struct(k, "node")};
           const Type SP {k.ptr(k.st(S))};
           Function* nodes {pred_make(k, "nodes", SP)};
           predbody_nullable(nodes);
           predbody_nest(nodes, nodes);
           StructType* B {k.strukt("box", {{"head", SP}})};
           const Type BP {k.ptr(k.st(B))};
           Function* box {pred_make(k, "box", BP)};
           predbody_nest(box, nodes, 0);
           StructType* T {k.strukt("one", {{"x", k.i32}})};
           const Type TP {k.ptr(k.st(T))};
           Function* solo {pred_make(k, "solo", TP)};
           StructType* Q {k.strukt("pair", {{"first", TP}})};
           const Type QP {k.ptr(k.st(Q))};
           Function* pair {pred_make(k, "pair", QP)};
           predbody_nest(pair, solo, 0);
           Function* f {k.fn("f", k.vd, {{"b", BP}, {"q", QP}})};
           k.req(f, k.land(pred_inst(k, box, k.F(f, 0)), pred_inst(k, pair, k.F(f, 1))));
           k.ens(f, k.land(pred_inst(k, box, k.F(f, 0)), pred_inst(k, pair, k.F(f, 1))));
           // the guard once (the other two bodies have none), the link leaf's unit in each nesting form: a nullable Q (the liveness under `a != null ==>`), a non-nullable Q (`a != null &&` first)
           pb_has(k, "(p != null) ==> ", 1U, 1U);
           pb_has(
               k,
               "acc(P_nodes__0(loc(member(p, 1), 0).v_ptr_struct_0_node), write) && ((loc(member(p, 1), 0).v_ptr_struct_0_node != null) ==> acc(lvloc(block_of(loc(member(p, 1), 0).v_ptr_struct_0_node)).lv, write))",
               1U, 1U);
           pb_has(
               k,
               "acc(P_nodes__0(loc(member(p, 0), 0).v_ptr_struct_0_node), write) && ((loc(member(p, 0), 0).v_ptr_struct_0_node != null) ==> acc(lvloc(block_of(loc(member(p, 0), 0).v_ptr_struct_0_node)).lv, write))",
               1U, 1U);
           pb_has(
               k,
               "((loc(member(p, 0), 0).v_ptr_struct_2_one != null) && acc(P_solo__2(loc(member(p, 0), 0).v_ptr_struct_2_one), write)) && acc(lvloc(",
               1U, 1U);
           f->body = k.blk({});
           k.done(f);
       });

    // ---- check_program: the body's data (positive identification: step A1 builds 0069's shape only) ----
    rc("predbody_nested_not_a_predicate", "which is not a read predicate of the program",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           Function* g {k.fn("g", k.vd, {{"p", b.SP}})};
           g->body = k.blk({});
           k.done(g);
           predbody_nest(b.P, g);
       });
    rc("predbody_nested_link_to_another_structure", "over a link that does not point to the structure",
       [=](Kit& k)
       {
           PredBodyKit b {predbody_make(k)};
           StructType* T {k.strukt("other", {{"x", k.i32}})};
           Function* Q {pred_make(k, "other_p", k.ptr(k.st(T)))};
           predbody_nest(b.P, Q, 1);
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

    // ---- A3: the unit of a nullable instance in a contract, the rows of a call and of a return, the leak row (record 0070 items 3, 4 and 7) ----
    // `nodes` (nullable, nests itself): touch(n) requires nodes(n) ensures nodes(n); swap2(a, b) requires and ensures both; modes: 0 verifies (a call that holds the instance, a call of swap2 with
    // `a != b`); 1 touch(n) with no nodes(n) held: the call's held row; 2 ensures nodes(n) with nothing held: the return's held row; 3 swap2(c, c) with one nodes(c): the pair row; 4 swap2(a, b) with
    // nodes(a) and nodes(b) and no `a != b`: two null instances are feasible, the pair row fails (the pinned false alarm, M8); 5 a function that holds nodes(n) and ends: the leak row
    const auto nodes_program = [=](Kit& k, int mode) -> SrcLoc
    {
        StructType* S {link_struct(k, "node")};
        const Type SP {k.ptr(k.st(S))};
        Function* nodes {pred_make(k, "nodes", SP)};
        predbody_nullable(nodes);
        predbody_nest(nodes, nodes);
        SrcLoc where;
        Function* touch {k.fn("touch", k.vd, {{"n", SP}})};
        k.req(touch, pred_inst(k, nodes, k.F(touch, 0)));
        k.ens(touch, pred_inst(k, nodes, k.F(touch, 0)));
        touch->body = k.blk({});
        k.done(touch);
        Function* swap2 {k.fn("swap2", k.vd, {{"a", SP}, {"b", SP}})};
        // `a != b` in the `requires` (two null instances held at once would otherwise fail the pair row at swap2's own return)
        k.req(swap2, k.land(k.land(pred_inst(k, nodes, k.F(swap2, 0)), pred_inst(k, nodes, k.F(swap2, 1))),
                            k.ne(k.F(swap2, 0), k.F(swap2, 1))));
        k.ens(swap2, k.land(pred_inst(k, nodes, k.F(swap2, 0)), pred_inst(k, nodes, k.F(swap2, 1))));
        swap2->body = k.blk({});
        k.done(swap2);
        if (mode == 0 || mode == 1)
        {
            Function* use {k.fn("use", k.vd, {{"n", SP}})};
            if (mode == 0)
            {
                k.req(use, pred_inst(k, nodes, k.F(use, 0)));
                k.ens(use, pred_inst(k, nodes, k.F(use, 0)));
            }
            const Expr* c {k.call(touch, {k.pn(use->param_var(0))})};
            if (mode == 1)
            {
                where = c->loc;
            }
            use->body = k.blk({k.es(c)});
            k.done(use);
        }
        if (mode == 0 || mode == 4)
        {
            Function* use2 {k.fn("use2", k.vd, {{"a", SP}, {"b", SP}})};
            const Expr* both {k.land(pred_inst(k, nodes, k.F(use2, 0)), pred_inst(k, nodes, k.F(use2, 1)))};
            k.req(use2, mode == 0 ? k.land(both, k.ne(k.F(use2, 0), k.F(use2, 1))) : both);
            k.ens(use2, k.land(pred_inst(k, nodes, k.F(use2, 0)), pred_inst(k, nodes, k.F(use2, 1))));
            const Expr* c {k.call(swap2, {k.pn(use2->param_var(0)), k.pn(use2->param_var(1))})};
            if (mode == 4)
            {
                where = c->loc;
            }
            use2->body = k.blk({k.es(c)});
            k.done(use2);
        }
        if (mode == 2)
        {
            Function* r {k.fn("r", k.vd, {{"n", SP}})};
            k.ens(r, pred_inst(k, nodes, k.F(r, 0)));
            r->body = k.blk({});
            k.done(r);
            where = r->end_loc;
        }
        if (mode == 3)
        {
            Function* same {k.fn("same", k.vd, {{"c", SP}})};
            k.req(same, pred_inst(k, nodes, k.F(same, 0)));
            k.ens(same, pred_inst(k, nodes, k.F(same, 0)));
            const Expr* c {k.call(swap2, {k.pn(same->param_var(0)), k.pn(same->param_var(0))})};
            where = c->loc;
            same->body = k.blk({k.es(c)});
            k.done(same);
        }
        if (mode == 5)
        {
            Function* keep {k.fn("keep", k.vd, {{"n", SP}})};
            k.req(keep, pred_inst(k, nodes, k.F(keep, 0)));
            keep->body = k.blk({});
            k.done(keep);
            where = keep->end_loc;
        }
        return where;
    };
    lc("predbody_a3_nullable_instances",
       "a nullable nodes in the contracts of touch and swap2 and at their calls: the unit with the guarded liveness, the call rows (held, guarded liveness, the pair), the return rows, the leak row; every row holds",
       [=](Kit& k)
       {
           nodes_program(k, 0);
           // trap 2: the liveness cell of a nullable instance is never an unguarded `acc` (two null instances would hold one cell twice)
           pb_has(k, "&& acc(lvloc(block_of(p_n__0)).lv, write)", 0U, 0U);
           pb_has(k, "acc(P_nodes__0(p_n__0), write) && ((p_n__0 != null) ==> acc(lvloc(block_of(p_n__0)).lv, write))",
                  2U, 4U);
           // item 4: the call and return rows hold the liveness under `a != null ==>` and write no non-null row
           pb_has(k, "assert (v_n__0 != null) ==> (perm(lvloc(block_of(v_n__0)).lv) == write)", 1U, 1U);
           pb_has(k, "assert (p_n__0 != null) ==> (perm(lvloc(block_of(p_n__0)).lv) == write)", 1U, 4U);
           pb_has(k, "assert p_n__0 != null", 0U, 0U);
           pb_has(k, "assert v_n__0 != null", 0U, 0U);
           // audit A, finding 1: a nullable instance the `ensures` hands back is held once (`perm <= write`), and the row stands before the predicate's `forperm`
           pb_has(k, "assert perm(P_nodes__0(p_n__0)) <= write", 1U, 4U);
       });
    lc("predbody_a3_call_not_held", "touch(n) with no nodes(n) held: the call's first row (permission) fails",
       [=](Kit& k)
       {
           k.fail_only("permission", nodes_program(k, 1), 2U, 0U);
       });
    lc("predbody_a3_return_not_held",
       "a function whose ensures holds nodes(n) that it does not hold: the return's first row (permission) fails",
       [=](Kit& k)
       {
           k.fail_only("permission", nodes_program(k, 2), 2U, 0U);
       });
    lc("predbody_a3_pair_same_pointer", "swap2(c, c) with one nodes(c): the pair row `a != b` (permission) fails",
       [=](Kit& k)
       {
           k.fail_only("permission", nodes_program(k, 3), 5U, 4U);
       });
    lc("predbody_a3_two_null_instances",
       "swap2(a, b) with nodes(a) and nodes(b), no `a != b`: two null instances are feasible, the pair row (permission) fails (the pinned false alarm)",
       [=](Kit& k)
       {
           k.fail_only("permission", nodes_program(k, 4), 5U, 4U);
       });
    lc("predbody_a3_leak_held_instance",
       "keep(n) holds nodes(n) and ends: the leak row of the predicate fails, with the text of a nullable predicate",
       [=](Kit& k)
       {
           k.fail_only("leak", nodes_program(k, 5), 2U, 1U);
       });

    // ---- A4: `fold` and `unfold` from the body (record 0070 items 5 and 6): the stack of tutorial_solutions/stack.c without a count ----
    // `nodes` (nullable, nests itself), `stack` (not nullable, nests `nodes` over `head`); nil() folds nodes(NULL); create_stack, push, pop hold and give back stack(s).  Modes: 0 verifies;
    // 1 push without `fold nodes(n)`: the nested held row of `fold stack(s)`; 2 `n->x` never written: the block atom's flag row of `fold nodes(n)` (uninitialized); 3 `n->next` never written: the
    // link leaf's flag row; 4 a function that folds nodes(NULL) and ends: the leak row of a null instance; 5 `fold stack(NULL)`: the null row of a predicate that is not nullable; 6 `unfold nodes(n)` with
    // nothing held: the unfold row; 7 `fold stack(s)` twice: the token row of the second
    const auto stack_program = [=](Kit& k, int mode) -> SrcLoc
    {
        StructType* S {link_struct(k, "node")};
        const Type SP {k.ptr(k.st(S))};
        StructType* T {k.strukt("stack", {{"head", SP}})};
        const Type TP {k.ptr(k.st(T))};
        Function* mn {heap_alloc_view(k, "malloc", k.st(S), false)};
        Function* ms {heap_alloc_view(k, "malloc", k.st(T), false)};
        Function* fr {heap_free_view(k, k.st(S))};
        Function* ab {k.abort_fn()};
        Function* nodes {pred_make(k, "nodes", SP)};
        predbody_nullable(nodes);
        predbody_nest(nodes, nodes);
        Function* stack {pred_make(k, "stack", TP)};
        predbody_nest(stack, nodes, 0);
        SrcLoc where;
        const auto notnull = [&](Var* c, const Type& t)
        {
            return k.iff(k.eq(k.pn(c), k.nul(t)), k.blk({k.es(k.call(ab, {}))}));
        };
        // struct node *nil(void) ensures nodes(r): fold nodes(NULL); return NULL
        {
            Function* nil {k.fn("nil", SP)};
            k.ens(nil, pred_inst(k, nodes, k.R(nil)));
            nil->body = k.blk({k.b.fold_stmt(pred_inst(k, nodes, k.nul(SP)), k.at()), k.ret(k.nul(SP))});
            k.done(nil);
        }
        // struct stack *create_stack(void) ensures stack(r)
        {
            Function* cs {k.fn("create_stack", TP)};
            Var* s {k.local(cs, "s", TP)};
            k.ens(cs, pred_inst(k, stack, k.R(cs)));
            cs->body = k.blk({k.decl(s, k.call(ms, {})), notnull(s, TP), k.lstore(k.pn(s), 0, k.nul(SP)),
                              k.b.fold_stmt(pred_inst(k, nodes, k.nul(SP)), k.at()),
                              k.b.fold_stmt(pred_inst(k, stack, k.pn(s)), k.at()), k.ret(k.pn(s))});
            k.done(cs);
        }
        // void push(struct stack *s, int v) requires stack(s) ensures stack(s)
        {
            Function* push {k.fn("push", k.vd, {{"s", TP}, {"v", k.i32}})};
            k.req(push, pred_inst(k, stack, k.F(push, 0)));
            k.ens(push, pred_inst(k, stack, k.F(push, 0)));
            const Var* s {push->param_var(0)};
            Var* n {k.local(push, "n", SP)};
            std::vector<const Stmt*> body {k.b.unfold_stmt(pred_inst(k, stack, k.pn(s)), k.at()),
                                           k.decl(n, k.call(mn, {})), notnull(n, SP)};
            if (mode != 3)
            {
                body.push_back(k.lstore(k.pn(n), 1, k.leaf(k.pn(s), 0)));
            }
            if (mode != 2)
            {
                body.push_back(k.lstore(k.pn(n), 0, k.pv(push, 1)));
            }
            body.push_back(k.lstore(k.pn(s), 0, k.pn(n)));
            const Stmt* fn_ {k.b.fold_stmt(pred_inst(k, nodes, k.pn(n)), k.at())};
            if (mode == 2 || mode == 3)
            {
                where = fn_->loc;
            }
            if (mode != 1)
            {
                body.push_back(fn_);
            }
            const Stmt* fs {k.b.fold_stmt(pred_inst(k, stack, k.pn(s)), k.at())};
            if (mode == 1)
            {
                where = fs->loc;
            }
            body.push_back(fs);
            if (mode == 7)
            {
                const Stmt* again {k.b.fold_stmt(pred_inst(k, stack, k.pn(s)), k.at())};
                where = again->loc;
                body.push_back(again);
            }
            push->body = k.blk(body);
            k.done(push);
        }
        // int pop(struct stack *s) requires stack(s) ensures stack(s): an empty stack gives 0
        {
            Function* pop {k.fn("pop", k.i32, {{"s", TP}})};
            k.req(pop, pred_inst(k, stack, k.F(pop, 0)));
            k.ens(pop, pred_inst(k, stack, k.F(pop, 0)));
            const Var* s {pop->param_var(0)};
            Var* h {k.local(pop, "h", SP)};
            Var* r {k.local(pop, "r", k.i32)};
            const Stmt* then_blk {
                k.blk({k.b.unfold_stmt(pred_inst(k, nodes, k.pn(h)), k.at()), k.asg(r, k.leaf(k.pn(h), 0)),
                       k.lstore(k.pn(s), 0, k.leaf(k.pn(h), 1)), k.es(k.call(fr, {k.pn(h)}))})};
            pop->body = k.blk({k.b.unfold_stmt(pred_inst(k, stack, k.pn(s)), k.at()), k.decl(h, k.leaf(k.pn(s), 0)),
                               k.decl(r, k.num(k.i32, "0")), k.iff(k.ne(k.pn(h), k.nul(SP)), then_blk),
                               k.b.fold_stmt(pred_inst(k, stack, k.pn(s)), k.at()), k.ret(k.v(r))});
            k.done(pop);
        }
        if (mode == 4)
        {
            Function* f {k.fn("forget", k.vd, {})};
            f->body = k.blk({k.b.fold_stmt(pred_inst(k, nodes, k.nul(SP)), k.at())});
            k.done(f);
            where = f->end_loc;
        }
        if (mode == 5)
        {
            Function* f {k.fn("nothing", k.vd, {})};
            const Stmt* fo {k.b.fold_stmt(pred_inst(k, stack, k.nul(TP)), k.at())};
            where = fo->loc;
            f->body = k.blk({fo});
            k.done(f);
        }
        if (mode == 8)
        {
            // audit A, finding 1: `twice(a)` holds nodes(a) and folds a second nodes(NULL); with a == NULL it ends holding two units of the one instance it hands back
            Function* f {k.fn("twice", k.vd, {{"a", SP}})};
            k.req(f, pred_inst(k, nodes, k.F(f, 0)));
            k.ens(f, pred_inst(k, nodes, k.F(f, 0)));
            f->body = k.blk({k.b.fold_stmt(pred_inst(k, nodes, k.nul(SP)), k.at())});
            k.done(f);
            where = f->end_loc;
        }
        if (mode == 6)
        {
            Function* f {k.fn("lost", k.vd, {{"n", SP}})};
            const Stmt* u {k.b.unfold_stmt(pred_inst(k, nodes, k.pn(f->param_var(0))), k.at())};
            where = u->loc;
            f->body = k.blk({u});
            k.done(f);
        }
        return where;
    };
    lc("predbody_a4_stack",
       "nil, create_stack, push and pop over a nullable nodes and a stack that nests it: the fold rows under the guard (no null row), the nested held and liveness rows, the fold of NULL; every row holds",
       [=](Kit& k)
       {
           stack_program(k, 0);
       });
    lc("predbody_a4_push_nested_not_held",
       "push folds stack(s) without fold nodes(n): the nested instance's held row (permission) fails",
       [=](Kit& k)
       {
           k.fail_only("permission", stack_program(k, 1), 6U, 4U);
       });
    lc("predbody_a4_value_unset",
       "push never writes n->x: the block atom's flag row of fold nodes(n) (uninitialized) fails",
       [=](Kit& k)
       {
           k.fail_only("uninitialized", stack_program(k, 2), 2U, 0U);
       });
    lc("predbody_a4_link_unset",
       "push never writes n->next: the link leaf's flag row of fold nodes(n) (uninitialized) fails",
       [=](Kit& k)
       {
           const SrcLoc w {stack_program(k, 3)};
           k.fail_only("uninitialized", w, 2U, 1U);
           // the link was never written, so the nested instance is not the one the unwritten value names: its held row fails too
           k.fail_only("permission", w, 6U, 4U);
       });
    lc("predbody_a4_leak_null_instance",
       "a function that folds nodes(NULL) and ends: the leak row of the predicate (leak) fails",
       [=](Kit& k)
       {
           k.fail_only("leak", stack_program(k, 4), 3U, 1U);
       });
    lc("predbody_a4_fold_null_not_nullable",
       "fold stack(NULL): stack is not nullable, the block atom's null row (permission) fails",
       [=](Kit& k)
       {
           k.fail_only("permission", stack_program(k, 5), 6U, 0U);
       });
    lc("predbody_a4_unfold_not_held", "unfold nodes(n) with nothing held: the unfold row (permission) fails",
       [=](Kit& k)
       {
           k.fail("permission", stack_program(k, 6));
       });
    lc("predbody_a4_second_unit_handed_back",
       "twice(a) requires and ensures nodes(a) and folds a second nodes(NULL): with a == NULL two units of the handed-back instance are held (the row `perm <= write`, leak), with a != NULL the extra nodes(NULL) is not handed back (the predicate row, leak)",
       [=](Kit& k)
       {
           const SrcLoc w {stack_program(k, 8)};
           k.fail_only("leak", w, 4U, 1U);
           k.fail_only("leak", w, 4U, 2U);
       });
    lc("predbody_a4_fold_twice", "fold stack(s) a second time: the token row (permission) fails",
       [=](Kit& k)
       {
           k.fail_only("permission", stack_program(k, 7), 6U, 1U);
       });

    // audit A1, finding 1: a predicate whose body data was never read (`shaped` unset) is refused, not taken for 0069's shape
    const auto unshaped_program = [=](Kit& k)
    {
        Function* p {k.fn("cell", Type::bool_type(), {{"p", k.ptr(k.i32)}})};
        p->predicate = true;
        k.req(p, k.b.atom(AtomKind::OwnsBlock, k.F(p, 0), -1, k.at()));
        k.done(p);
    };
    rc("predbody_unshaped_refused", "has a body that was never read",
       [=](Kit& k)
       {
           unshaped_program(k);
       });
    ru("predbody_lower_unshaped", "has a body that was never read",
       [=](Kit& k)
       {
           unshaped_program(k);
       });
    // audit A1, finding 2: an instance under `||` in a contract (check_program refuses it) must not become a Viper `||` over the unit
    ru("predbody_lower_instance_under_or", "an instance of a read predicate under `||` reached an expression lowering",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           k.req(f, k.lor(k.eq(k.F(f, 0), k.nul(k.ptr(k.i32))), pred_inst(k, p, k.F(f, 0))));
           f->body = k.blk({});
           k.done(f);
       });
    // audit A1, finding 5: an instance without a predicate (check_program refuses it as "not a read predicate of the program")
    rc("predbody_instance_without_predicate", "an instance of something that is not a read predicate of the program",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           k.req(f, k.b.instance(nullptr, k.F(f, 0), "cell(c)", k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    ru("predbody_lower_instance_without_predicate", "an instance without a predicate reached lowering",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           k.req(f, k.b.instance(nullptr, k.F(f, 0), "cell(c)", k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    // audit A1, finding 5: the link rule of `predicate_body_rules` (a link that points to another structure) is `predbody_nested_link_to_another_structure` above

    // ---- lowering: every site written for 0069's predicate is an internal error for another body (the program is refused by check_program; lowered raw) ----
    // trap 1: the Viper predicate is driven by the data
    ru("predbody_lower_decl_clause", "holds a value clause (record 0070, Part B",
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
    // trap 2: the unit of a nullable predicate's instance
    // trap 5: the leak rows of a function end and of a loop's back edge are written for 0069's predicates
    // traps 1 and 3: a getter over a guarded or recursive predicate is Part B's
    const auto getter_over = [=](Kit& k, int mode)
    {
        StructType* S {link_struct(k, "cell")};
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
    rh("predbody_lower_getter_guard",
       "the Viper function of the getter 'cell_value' over the predicate 'cell', whose body is guarded (`p == NULL || ...`) (record 0070, Part B",
       [=](Kit& k)
       {
           getter_over(k, 0);
       });
    rh("predbody_lower_getter_nested",
       "the Viper function of the getter 'cell_value' over the predicate 'cell', whose body nests an instance (record 0070, Part B",
       [=](Kit& k)
       {
           getter_over(k, 1);
       });
    rh("predbody_lower_getter_wf", "the `__wf` method of the getter 'cell_value' over the predicate 'cell'",
       [=](Kit& k)
       {
           getter_over(k, 1);
       });
    rh("predbody_lower_getter_guard_of_an_application",
       "the guard of an application of the getter 'cell_value' over the predicate 'cell'",
       [=](Kit& k)
       {
           getter_over(k, 2);
       });
    rh("predbody_lower_getter_frame_row",
       "the framing row of an application of the getter 'cell_value' over the predicate 'cell'",
       [=](Kit& k)
       {
           getter_over(k, 3);
       });
}

} // namespace
