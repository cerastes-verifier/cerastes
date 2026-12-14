// (included by selftest.cpp) M4.5f3 session 4, Part L (record 0074 items 16 to 18): lemmas.  Cases `lemma_*`; additions only.  A lemma is a `Function` with `lemma` set (a void function whose parameters are integers,
// pointers and sequences, whose body is all ghost); its call is a `Stmt::Kind::GhostCall` whose `expr` is the ordinary `Call`.  The lowering cases are the programs of `il-analyst/l-vir-form.md` (the session's build
// directory): the Viper is a method with its body, `f_<name>__<id>`, no `decreases _`, the sequence parameters' `sq_in` among its first `requires`, the call a method call preceded by its rows at the ghost statement's
// line; the rejections pin each rule of `check_program`'s lemma rules and `ghost_call`, and the raw cases the backstops of lowering.
namespace {

// `void <name>(<params>)`, a lemma; its body is the caller's to set
Function* lemma_fn(Kit& k, const std::string& name, const std::vector<Kit::P>& params)
{
    Function* f {k.fn(name, k.vd, params)};
    f->lemma = true;
    return f;
}
// `CERASTES_GHOST(callee(args));`; `call_out` receives the call node (the rows stand at its line)
const Stmt* lemma_call_stmt(Kit& k, const Function* callee, std::vector<const Expr*> args,
                            const Expr** call_out = nullptr)
{
    const Expr* c {k.call(callee, std::move(args))};
    if (call_out != nullptr)
    {
        *call_out = c;
    }
    return k.b.ghost_call(c, k.at());
}
Type lemma_seq(Kit& k)
{
    return k.prog.seq_of(k.i32);
}

// `lem(a)`: `requires len(a) == 2`, `ensures len(a) == 2`, an empty body; the caller passes `cerastes_seq_of(1, 2)` (`fails` false) or `cerastes_seq_of(1)` (the precondition fails at the call)
void lemma_seq_len_program(Kit& k, bool fails)
{
    Function* lem {lemma_fn(k, "lem", {{"a", lemma_seq(k)}})};
    k.req(lem, seq_a3_len_is(k, k.F(lem, 0), "2"));
    k.ens(lem, seq_a3_len_is(k, k.F(lem, 0), "2"));
    lem->body = k.blk({});
    k.done(lem);
    Function* f {k.fn("f", k.vd)};
    const Expr* call {nullptr};
    f->body = k.blk({lemma_call_stmt(
        k, lem, {seq_a3_of(k, k.i32, fails ? std::vector<const char*> {"1"} : std::vector<const char*> {"1", "2"})},
        &call)});
    k.done(f);
    if (fails)
    {
        // two `precondition` rows stand at the call: the range of the sequence argument (holds) and the lemma's `requires` (fails)
        k.fail_only("precondition", call->loc, 2U, 1U);
    }
    else
    {
        // the method of a lemma is an ordinary one: no `decreases _` (item 18 (iii)), the sequence parameter's range first among the `requires`, the call preceded by the range row of its argument
        pb_has(k, "method f_lem__0(p_a__0: Seq[Int])", 1U, 1U);
        pb_has(k, "decreases _", 0U, 0U);
        // (twice: the method's and its `__wf` method's)
        pb_has(k, "requires sq_in(p_a__0, (-2147483648), 2147483647)", 2U, 2U);
        pb_has(k, "v_a__0 := p_a__0", 1U, 1U);
        pb_has(k, "f_lem__0(sq_cat(sq_one(1), sq_one(2)))", 1U, 1U);
        pb_has(k, "assert sq_in(sq_cat(sq_one(1), sq_one(2)), (-2147483648), 2147483647)", 1U, 1U);
    }
}

// `lem(a)`: `requires len(a) == 2`, a body `check(len(a) == 2)` (reading the parameter's copy; mode 0), and `ensures len(a) == 2`; mode 1: `ensures false` with an empty body (the postcondition fails at the
// closing brace: the `ensures` is proved from the body, never assumed)
void lemma_ensures_program(Kit& k, int mode)
{
    Function* lem {lemma_fn(k, "lem", {{"a", lemma_seq(k)}})};
    k.req(lem, seq_a3_len_is(k, k.F(lem, 0), "2"));
    if (mode == 0)
    {
        k.ens(lem, seq_a3_len_is(k, k.F(lem, 0), "2"));
        lem->body = k.blk({k.chk(seq_a3_len_is(k, k.pv(lem, 0), "2"))});
    }
    else
    {
        k.ens(lem, k.no());
        lem->body = k.blk({});
    }
    k.done(lem);
    if (mode == 1)
    {
        k.fail("postcondition", lem->end_loc);
    }
}

// A recursive lemma over a sequence: `lem(a)`: `ensures len(a) == len(a)`, `decreases len(a)`, the body `if (len(a) != 0) { rest = drop(a, 1); lem(rest | a); }`.  Mode 0 calls `lem(rest)` (verifies);
// mode 1 calls `lem(a)` (the measure does not decrease: `termination` at the call)
void lemma_recursive_program(Kit& k, int mode, const Expr** call_out = nullptr)
{
    const Type S {lemma_seq(k)};
    Function* lem {lemma_fn(k, "lem", {{"a", S}})};
    k.ens(lem, k.eq(seq_a3_len(k, k.F(lem, 0), true), seq_a3_len(k, k.F(lem, 0), true)));
    k.dec(lem, seq_a3_len(k, k.F(lem, 0), true));
    Var* rest {k.local(lem, "rest", S)};
    const Expr* call {nullptr};
    const Stmt* cs {lemma_call_stmt(k, lem, {mode == 0 ? k.v(rest) : k.pv(lem, 0)}, &call)};
    lem->body = k.blk({k.iff(
        k.ne(seq_a3_len(k, k.pv(lem, 0), true), k.num(k.u64, "0")),
        k.blk({k.decl(rest, k.b.seq_drop(k.pv(lem, 0), k.num(k.i32, "1"), "cerastes_seq_drop(s, n)", k.at())), cs}))});
    k.done(lem);
    if (call_out != nullptr)
    {
        *call_out = call;
    }
    if (mode == 1)
    {
        k.fail("termination", call->loc);
    }
    else
    {
        pb_has(k, "decreases sq_len(p_a__0)", 1U, 1U);
        pb_has(k, "var v_rest__1: Seq[Int]", 1U, 1U);
        pb_has(k, "v_rest__1 := sq_drop(v_a__0, 1)", 1U, 1U);
        pb_has(k, "f_lem__0(v_rest__1)", 1U, 1U);
        pb_has(k, "decreases _", 0U, 0U);
    }
}

// A lemma over the node predicate (S60's `nodes_unroll`'s shape; item 16): `lem(n)`: `requires nodes(n)`, `ensures nodes(n) && node_values(n) == cerastes_old_value(node_values(n))`, `decreases len(node_values(n))`,
// the body `unfold nodes(n); if (n != NULL) { next = n->next; [fold nodes(n) (mode 1);] lem(next | n); [unfold (mode 1)] } fold nodes(n);`.  Mode 0: the recursive call is on `next` (verifies); mode 1: on `n`
// itself, refolded first (the measure does not descend: `termination` at the call)
void lemma_nodes_program(Kit& k, int mode, SrcLoc* where = nullptr)
{
    const SeqListKit l {seqb_list_make(k)};
    list_main(k);
    Function* w {lemma_fn(k, "lem", {{"n", l.SP}})};
    const auto app = [&](const Expr* arg)
    {
        return k.b.apply(l.values, {arg}, "node_values(n)", k.at());
    };
    k.req(w, pred_inst(k, l.nodes, k.F(w, 0)));
    k.ens(w,
          k.land(pred_inst(k, l.nodes, k.F(w, 0)),
                 k.b.seq_eq(app(k.F(w, 0)), k.b.old_value(app(k.F(w, 0)), "cerastes_old_value(node_values(n))", k.at()),
                            "s == t", k.at())));
    k.dec(w, seq_a3_len(k, app(k.F(w, 0)), true));
    const Var* n {w->param_var(0)};
    Var* next {k.local(w, "next", l.SP)};
    const Expr* call {nullptr};
    const Stmt* cs {lemma_call_stmt(k, w, {mode == 1 ? k.pn(n) : k.pn(next)}, &call)};
    std::vector<const Stmt*> then_part {k.decl(next, k.leaf(k.pn(n), 1))};
    if (mode == 1)
    {
        then_part.push_back(k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at()));
    }
    then_part.push_back(cs);
    if (mode == 1)
    {
        then_part.push_back(k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at()));
    }
    w->body = k.blk({k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at()),
                     k.iff(k.ne(k.pn(n), k.nul(l.SP)), k.blk(then_part)),
                     k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(n)), k.at())});
    k.done(w);
    if (where != nullptr)
    {
        *where = call->loc;
    }
    if (mode == 1)
    {
        k.fail("termination", call->loc);
    }
    else
    {
        pb_has(k, "decreases _", 0U, 0U);
        pb_has(k, "decreases sq_len(", 1U, 1U);
        pb_has(k, "v_next__1 := ", 1U, 1U);
        pb_has(k, "f_lem__", 2U, 8U);
    }
}

// `a(x)` then `b(x)` calling `a`: A `requires len(x) == 2`; B `requires len(x) == 2` (mode 0: the call's precondition follows) or `== 3` (mode 1: the precondition of A fails at the call in B)
void lemma_calls_earlier_program(Kit& k, int mode)
{
    const Type S {lemma_seq(k)};
    Function* a {lemma_fn(k, "first", {{"x", S}})};
    k.req(a, seq_a3_len_is(k, k.F(a, 0), "2"));
    a->body = k.blk({});
    k.done(a);
    Function* b {lemma_fn(k, "second", {{"x", S}})};
    k.req(b, seq_a3_len_is(k, k.F(b, 0), mode == 0 ? "2" : "3"));
    const Expr* call {nullptr};
    b->body = k.blk({lemma_call_stmt(k, a, {k.pv(b, 0)}, &call)});
    k.done(b);
    if (mode == 1)
    {
        k.fail_only("precondition", call->loc, 2U, 1U);
    }
}

// An integer parameter and an integer local: `lem(n)`: `x = n; check(x == n | x == 5)` (mode 0 verifies, mode 1 fails at the check)
void lemma_int_local_program(Kit& k, int mode)
{
    Function* lem {lemma_fn(k, "lem", {{"n", k.i32}})};
    Var* x {k.local(lem, "x", k.i32)};
    const Stmt* c {k.chk(k.eq(k.v(x), mode == 0 ? k.pv(lem, 0) : k.num(k.i32, "5")))};
    lem->body = k.blk({k.decl(x, k.pv(lem, 0)), c});
    k.done(lem);
    if (mode == 1)
    {
        k.fail("check", c->loc);
    }
}

// What a lemma does with an instance it is given: `lem(n)`: `requires nodes(n)`.  Mode 0: `ensures nodes(n)`, a body `if (n == NULL) return;` (verifies: the `ensures` is exhaled at the early return and at the end); mode 1:
// no `ensures` (the instance is dropped: the leak row at the end); mode 2: `ensures nodes(n)` with no `requires` (forged: the instance is not held at the end)
void lemma_instance_program(Kit& k, int mode)
{
    const SeqListKit l {seqb_list_make(k)};
    list_main(k);
    Function* lem {lemma_fn(k, "lem", {{"n", l.SP}})};
    if (mode != 2)
    {
        k.req(lem, pred_inst(k, l.nodes, k.F(lem, 0)));
    }
    if (mode != 1)
    {
        k.ens(lem, pred_inst(k, l.nodes, k.F(lem, 0)));
    }
    lem->body =
        k.blk({mode == 0 ? k.iff(k.eq(k.pn(lem->param_var(0)), k.nul(l.SP)), k.blk({k.ret(nullptr)})) : k.blk({})});
    k.done(lem);
    if (mode == 1)
    {
        // three leak rows at the end (an allocation, a `nodes`, a `stack`): the `nodes` one fails
        k.fail_only("leak", lem->end_loc, 3U, 1U);
    }
    else if (mode == 2)
    {
        // the instance is not held (fails), nor the whole liveness cell of its allocation
        k.fail_only("permission", lem->end_loc, 2U, 0U);
    }
}

// The argument that reads through the instance the lemma consumes (Audit L's attack): `lem(n, s)`: `requires nodes(n) && s == node_values(n)`, `ensures nodes(n)` and, when `rel`, `&& node_values(n) == s`.
// `f(n)`: `requires nodes(n)` (not in mode 1), `ensures nodes(n)`; the body `ghost g = node_values(n); [CERASTES_GHOST(lem(n, node_values(n)));] check(node_values(n) == g)`.
// mode 0: the call alone, `rel` (verifies); mode 1: `f` holds no `nodes(n)`: the argument's own held row fails at the application's line, before the lemma's `requires`; mode 2: `rel` false, then the check:
// the post-call `node_values(n)` is a fresh value, the `check` FAILS (the argument is the value before the call, never the one after); mode 3: `rel` true, the same check verifies (the lemma says so)
void lemma_getter_arg_program(Kit& k, int mode)
{
    const SeqListKit l {seqb_list_make(k)};
    list_main(k);
    const auto app = [&](const Expr* arg)
    {
        return k.b.apply(l.values, {arg}, "node_values(n)", k.at());
    };
    const bool rel {mode != 2};
    Function* lem {lemma_fn(k, "lem", {{"n", l.SP}, {"s", l.seq}})};
    k.req(lem, k.land(pred_inst(k, l.nodes, k.F(lem, 0)), k.b.seq_eq(k.F(lem, 1), app(k.F(lem, 0)), "s == t", k.at())));
    k.ens(lem,
          rel ? k.land(pred_inst(k, l.nodes, k.F(lem, 0)), k.b.seq_eq(app(k.F(lem, 0)), k.F(lem, 1), "s == t", k.at()))
              : pred_inst(k, l.nodes, k.F(lem, 0)));
    lem->body = k.blk({});
    k.done(lem);
    Function* f {k.fn("f", k.vd, {{"n", l.SP}})};
    if (mode != 1)
    {
        k.req(f, pred_inst(k, l.nodes, k.F(f, 0)));
    }
    k.ens(f, pred_inst(k, l.nodes, k.F(f, 0)));
    Var* g {ghost_local(k, f, "g", l.seq)};
    const Var* n {f->param_var(0)};
    const Expr* arg {app(k.pn(n))};
    const Stmt* c {k.chk(k.b.seq_eq(app(k.pn(n)), k.v(g), "s == t", k.at()))};
    std::vector<const Stmt*> st;
    if (mode != 1)
    {
        st.push_back(gdecl(k, g, app(k.pn(n))));
    }
    else
    {
        st.push_back(gdecl(k, g, k.b.seq_empty(l.seq, "cerastes_seq_empty(int)", k.at())));
    }
    st.push_back(lemma_call_stmt(k, lem, {k.pn(n), arg}));
    if (mode == 2 || mode == 3)
    {
        st.push_back(c);
    }
    f->body = k.blk(st);
    k.done(f);
    if (mode == 1)
    {
        k.fail("permission", arg->loc);
    }
    else if (mode == 2)
    {
        k.fail("check", c->loc);
    }
}

// A pointer argument: `lem(p)` over `int *p` with no contract; the caller passes NULL (mode 0), a pointer local `q = NULL` (mode 1: an unmarked pointer variable; a parameter the caller does not own would fail the liveness row of the use, which is no lemma rule)
void lemma_pointer_arg_program(Kit& k, int mode)
{
    const Type P {k.ptr(k.i32)};
    Function* lem {lemma_fn(k, "lem", {{"p", P}})};
    lem->body = k.blk({});
    k.done(lem);
    Function* f {k.fn("f", k.vd)};
    Var* q {k.local(f, "q", P)};
    f->body = k.blk({k.decl(q, k.nul(P)), lemma_call_stmt(k, lem, {mode == 0 ? k.nul(P) : k.pn(q)})});
    k.done(f);
}

// A predicate loop calling a lemma: `lem(n)`: `requires nodes(n)`, `ensures nodes(n)`; `f(n)`: `requires nodes(n)`, `ensures nodes(n)`, `d = n; i = 0; while (i < 3) invariant nodes(d) { lem(d | NULL); i++ }`.  Mode 0:
// `lem(d)` (verifies: the loop holds `nodes(d)`); mode 1: `lem(NULL)` (the call's instance is not held: `permission` at the call)
void lemma_pred_loop_program(Kit& k, int mode)
{
    const SeqListKit l {seqb_list_make(k)};
    list_main(k);
    Function* lem {lemma_fn(k, "lem", {{"n", l.SP}})};
    k.req(lem, pred_inst(k, l.nodes, k.F(lem, 0)));
    k.ens(lem, pred_inst(k, l.nodes, k.F(lem, 0)));
    lem->body = k.blk({});
    k.done(lem);
    Function* f {k.fn("f", k.vd, {{"n", l.SP}})};
    k.req(f, pred_inst(k, l.nodes, k.F(f, 0)));
    k.ens(f, pred_inst(k, l.nodes, k.F(f, 0)));
    Var* i {k.local(f, "i", k.i32)};
    Var* d {k.local(f, "d", l.SP)};
    const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
    const Expr* inv {k.land(pred_inst(k, l.nodes, k.pn(d)), range)};
    const Expr* call {nullptr};
    const Stmt* cs {lemma_call_stmt(k, lem, {mode == 0 ? k.pn(d) : k.nul(l.SP)}, &call)};
    f->body = k.blk({k.decl(i, k.num(k.i32, "0")), k.decl(d, k.pn(f->param_var(0))),
                     k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(inv)}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                           k.blk({cs, k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
    k.done(f);
    if (mode == 1)
    {
        k.fail_only("permission", call->loc, 2U, 0U);
    }
}

// A ghost sequence kept by a loop with a lemma call per iteration (S60 (d)'s `fill_ones`'s shape): `lem(a)`: `requires len(a) <= 100`, `ensures len(a) <= 100`; `f()`: `ghost g = empty; i = 0; while (i < 3)
// invariant 0 <= i <= 3 [&& len(g) == i] { lem(g); g = g ++ [1]; i++ }`.  Mode 0: the invariant states the length (verifies); mode 1: it does not (the call's `requires` fails: `precondition` at the call)
void lemma_fill_loop_program(Kit& k, int mode)
{
    const Type S {lemma_seq(k)};
    Function* lem {lemma_fn(k, "lem", {{"a", S}})};
    k.req(lem, k.le(seq_a3_len(k, k.F(lem, 0), true), k.num(k.u64, "100")));
    k.ens(lem, k.le(seq_a3_len(k, k.F(lem, 0), true), k.num(k.u64, "100")));
    lem->body = k.blk({});
    k.done(lem);
    Function* f {k.fn("f", k.vd)};
    Var* i {k.local(f, "i", k.i32)};
    Var* g {ghost_local(k, f, "g", S)};
    const Expr* range {k.land(k.ge(k.v(i), k.num(k.i32, "0")), k.le(k.v(i), k.num(k.i32, "3")))};
    const Expr* inv {mode == 0 ? k.land(range, k.eq(seq_a3_len(k, k.v(g), true), k.cv(k.u64, k.v(i)))) : range};
    const Expr* call {nullptr};
    const Stmt* cs {lemma_call_stmt(k, lem, {k.v(g)}, &call)};
    f->body = k.blk(
        {k.decl(i, k.num(k.i32, "0")), gdecl(k, g, seq_a1_empty(k, k.i32)),
         k.whl(
             k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(inv)}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
             k.blk({cs,
                    gasg(k, g, k.b.seq_concat(k.v(g), seq_a3_of(k, k.i32, {"1"}), "cerastes_seq_concat(s, t)", k.at())),
                    k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
    k.done(f);
    if (mode == 1)
    {
        k.fail_only("precondition", call->loc, 2U, 1U);
    }
}

void define_lemma_cases()
{
    // ---- lemmas over sequences: the contract, the call, the rows at the ghost statement (item 18) ----
    lc("lemma_seq_len",
       "a lemma over a sequence, `requires len(a) == 2 ensures len(a) == 2`, an empty body, called with `cerastes_seq_of(1, 2)`: a method with its body, `requires sq_in(p_a, lo, hi)` first, no `decreases _`, the call preceded by the range row of its argument",
       [=](Kit& k)
       {
           lemma_seq_len_program(k, false);
       });
    lc("lemma_seq_pre_fail",
       "the same lemma called with `cerastes_seq_of(1)`: the `precondition` row at the ghost statement's call fails",
       [=](Kit& k)
       {
           lemma_seq_len_program(k, true);
       });
    lc("lemma_ensures_from_body",
       "the `ensures len(a) == 2` of a lemma whose body is `check(len(a) == 2)` over the parameter's copy: proved from the body and the `requires`",
       [=](Kit& k)
       {
           lemma_ensures_program(k, 0);
       });
    lc("lemma_ensures_false_fail",
       "a lemma with `ensures false` and an empty body: the `postcondition` fails at its closing brace (an `ensures` is proved from the body, never assumed)",
       [=](Kit& k)
       {
           lemma_ensures_program(k, 1);
       });
    lc("lemma_int_local",
       "a lemma's integer local `x = n; check(x == n)`: an ordinary declaration with an initializer, read as an annotation expression",
       [=](Kit& k)
       {
           lemma_int_local_program(k, 0);
       });
    lc("lemma_int_local_fail", "the same lemma with `check(x == 5)`: the `check` fails at its line",
       [=](Kit& k)
       {
           lemma_int_local_program(k, 1);
       });

    // ---- recursion with a measure (item 16: a lemma calls itself with a `decreases`) ----
    lc("lemma_recursive_terminates",
       "a lemma `lem(a)`, `decreases len(a)`, `if (len(a) != 0) { rest = drop(a, 1); lem(rest); }`: a sequence local, the recursive call, the method's `decreases sq_len(p_a__0)`; the self-call in an `if` inside a block is an edge of the call graph (`check_cycles` agrees)",
       [=](Kit& k)
       {
           lemma_recursive_program(k, 0);
       });
    lc("lemma_recursive_not_descending_fail",
       "the same lemma calling `lem(a)` on its own argument: the `termination` row at the call fails",
       [=](Kit& k)
       {
           lemma_recursive_program(k, 1);
       });
    lc("lemma_nodes_recursive",
       "a lemma over the node predicate (`nodes_unroll`'s shape): `unfold`, a pointer local `next = n->next`, the recursive call on `next`, `fold`; `decreases len(node_values(n))`",
       [=](Kit& k)
       {
           lemma_nodes_program(k, 0);
       });
    lc("lemma_nodes_self_call_fail",
       "the same lemma calling itself on `n` (refolded first): the measure does not descend, the `termination` row at the call fails",
       [=](Kit& k)
       {
           lemma_nodes_program(k, 1);
       });
    lc("lemma_calls_earlier",
       "a lemma calling the lemma defined before it with the argument its own `requires` establishes",
       [=](Kit& k)
       {
           lemma_calls_earlier_program(k, 0);
       });
    lc("lemma_calls_earlier_pre_fail",
       "the same call where the earlier lemma's `requires len(x) == 2` does not follow (`len(x) == 3`): the `precondition` fails at the call in the later lemma",
       [=](Kit& k)
       {
           lemma_calls_earlier_program(k, 1);
       });

    // ---- a lemma cannot drop or forge what it handles (item 18 (iv)) ----
    lc("lemma_returns_instance",
       "a lemma with `requires nodes(n) ensures nodes(n)` and an early `return;` on a branch: the instance is handed back at the return and at the end",
       [=](Kit& k)
       {
           lemma_instance_program(k, 0);
       });
    lc("lemma_drops_instance_fail",
       "a lemma with `requires nodes(n)` and no `ensures`: the instance is dropped, the leak row at its end fails",
       [=](Kit& k)
       {
           lemma_instance_program(k, 1);
       });
    lc("lemma_forges_instance_fail",
       "a lemma with `ensures nodes(n)` and no `requires`: the instance is not held at the end, the row fails there",
       [=](Kit& k)
       {
           lemma_instance_program(k, 2);
       });

    // ---- an argument that reads through the instance the lemma consumes (Audit L's attack; the table of report 1) ----
    lc("lemma_arg_reads_consumed_instance",
       "`lem(n, node_values(n))` with `requires nodes(n) && s == node_values(n)`: the argument is evaluated before the call's exhale, under its own held row; verifies",
       [=](Kit& k)
       {
           lemma_getter_arg_program(k, 0);
       });
    lc("lemma_arg_reads_consumed_instance_fail",
       "`lem(n, node_values(n))` in a function that holds no `nodes(n)`: the argument's own held row fails at the application's line",
       [=](Kit& k)
       {
           lemma_getter_arg_program(k, 1);
       });
    lc("lemma_arg_value_not_post_value_fail",
       "`ghost g = node_values(n); lem(n, node_values(n)); check(node_values(n) == g)` where the lemma `ensures` only `nodes(n)`: the instance handed back carries a fresh value, the `check` fails (the argument was the value before the call)",
       [=](Kit& k)
       {
           lemma_getter_arg_program(k, 2);
       });
    lc("lemma_arg_value_related_by_ensures",
       "the same program where the lemma `ensures node_values(n) == s`: the `check` after the call verifies",
       [=](Kit& k)
       {
           lemma_getter_arg_program(k, 3);
       });

    // ---- pointer arguments (item 16 (d)) ----
    lc("lemma_arg_null", "`lem(p)` over `int *p` with no contract, called with the null constant: accepted",
       [=](Kit& k)
       {
           lemma_pointer_arg_program(k, 0);
       });
    lc("lemma_arg_pointer_variable",
       "the same lemma called with a pointer local (`q = NULL`): an unmarked pointer variable, accepted",
       [=](Kit& k)
       {
           lemma_pointer_arg_program(k, 1);
       });

    // ---- loops ----
    lc("lemma_pred_loop",
       "a predicate loop (`invariant nodes(d)`) calling a lemma on `d` in each iteration: the call exhales and inhales the instance the invariant holds",
       [=](Kit& k)
       {
           lemma_pred_loop_program(k, 0);
       });
    lc("lemma_pred_loop_not_held_fail",
       "the same loop calling the lemma on the null constant: `nodes(NULL)` is not held, the `permission` row fails at the call",
       [=](Kit& k)
       {
           lemma_pred_loop_program(k, 1);
       });
    lc("lemma_fill_loop",
       "a ghost sequence assigned in a loop with a lemma call per iteration, the invariant stating its length: the call's `requires len(a) <= 100` follows",
       [=](Kit& k)
       {
           lemma_fill_loop_program(k, 0);
       });
    lc("lemma_fill_loop_no_length_fail",
       "the same loop whose invariant does not state the length: the call's `precondition` fails at the call",
       [=](Kit& k)
       {
           lemma_fill_loop_program(k, 1);
       });

    // ---- the rejections of check_program (each rule of `lemma_rules`, the statements of a lemma's body and `ghost_call`) ----
    const auto bare = [](Kit& k, const std::string& name = "lem")
    {
        Function* lem {lemma_fn(k, name, {})};
        lem->body = k.blk({});
        k.done(lem);
        return lem;
    };
    rc("lemma_rej_no_body", "has no body",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           k.done(lem);
       });
    rc("lemma_rej_trusted", "is trusted",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           lem->body = k.blk({});
           k.trusted(lem);
           k.done(lem);
       });
    rc("lemma_rej_noreturn", "`noreturn`",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           lem->body = k.blk({});
           lem->noreturn = true;
           k.done(lem);
       });
    rc("lemma_rej_result", "returns a value",
       [=](Kit& k)
       {
           Function* lem {k.fn("lem", k.i32)};
           lem->lemma = true;
           lem->body = k.blk({k.ret(k.num(k.i32, "0"))});
           k.done(lem);
       });
    rc("lemma_rej_pure", "is a `pure` function or a predicate",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {{"n", k.i32}})};
           lem->pure = true;
           lem->pure_body = k.F(lem, 0);
           k.done(lem);
       });
    rc("lemma_rej_entry", "is the entry function",
       [=](Kit& k)
       {
           Function* lem {bare(k, "main")};
           k.prog.set_entry(lem);
       });
    rc("lemma_rej_param_bool", "which no lemma parameter is",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {{"b", k.bl}})};
           lem->body = k.blk({});
           k.done(lem);
       });
    rc("lemma_rej_param_enum", "which no lemma parameter is",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {{"e", k.en("E", 32, true, "0", "2")}})};
           lem->body = k.blk({});
           k.done(lem);
       });
    rc("lemma_rej_param_struct", "which no lemma parameter is",
       [=](Kit& k)
       {
           StructType* S {k.strukt("s", {{"x", k.i32}})};
           Function* lem {lemma_fn(k, "lem", {{"v", k.st(S)}})};
           lem->body = k.blk({});
           k.done(lem);
       });
    rc("lemma_rej_param_marker", "is marked or `restrict`",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {{"p", k.ptr(k.i32)}})};
           lem->params[0U].init = InitMarker::MustInit;
           lem->body = k.blk({});
           k.done(lem);
       });
    rc("lemma_rej_param_restrict", "is marked or `restrict`",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {{"p", k.ptr(k.i32)}})};
           lem->params[0U].is_restrict = true;
           lem->body = k.blk({});
           k.done(lem);
       });
    rc("lemma_rej_ghost_local", "a statement that a lemma's body does not hold",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           Var* g {ghost_local(k, lem, "g", k.i32)};
           lem->body = k.blk({gdecl(k, g, k.num(k.i32, "1"))});
           k.done(lem);
       });
    rc("lemma_rej_ghost_local_declared", "holds the ghost local",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           ghost_local(k, lem, "g", k.i32);
           lem->body = k.blk({});
           k.done(lem);
       });
    rc("lemma_rej_assign", "a statement that a lemma's body does not hold",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           Var* x {k.local(lem, "x", k.i32)};
           lem->body = k.blk({k.decl(x, k.num(k.i32, "0")), k.asg(x, k.num(k.i32, "1"))});
           k.done(lem);
       });
    rc("lemma_rej_assign_to_a_parameter", "a statement that a lemma's body does not hold",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {{"n", k.i32}})};
           lem->body = k.blk({k.asg(lem->param_var(0), k.num(k.i32, "1"))});
           k.done(lem);
       });
    rc("lemma_rej_expression_statement", "a statement that a lemma's body does not hold",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {{"n", k.i32}})};
           lem->body = k.blk({k.es(k.pv(lem, 0))});
           k.done(lem);
       });
    rc("lemma_rej_loop", "a statement that a lemma's body does not hold",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           lem->body = k.blk({k.whl(k.yes(), {}, {k.cl(k.num(k.i32, "0"))}, k.blk({}))});
           k.done(lem);
       });
    rc("lemma_rej_switch", "a statement that a lemma's body does not hold",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {{"n", k.i32}})};
           const int id {k.jid()};
           lem->body = k.blk({k.sw(k.pv(lem, 0), k.blk({k.cs(k.num(k.i32, "1")), k.brk(id)}), id)});
           k.done(lem);
       });
    rc("lemma_rej_goto", "a statement that a lemma's body does not hold",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           const int id {k.jid()};
           lem->body = k.blk({k.go(id), k.lab(id)});
           k.done(lem);
       });
    rc("lemma_rej_store", "a statement that a lemma's body does not hold",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {{"p", k.ptr(k.i32)}})};
           lem->body = k.blk({k.store(k.pv(lem, 0), k.num(k.i32, "1"))});
           k.done(lem);
       });
    rc("lemma_rej_c_assert", "a C `assert` in a lemma's body",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           lem->body = k.blk({k.asrt(k.yes())});
           k.done(lem);
       });
    rc("lemma_rej_return_value", "a value returned from void function",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           lem->body = k.blk({k.ret(k.num(k.i32, "1"))});
           k.done(lem);
       });
    rc("lemma_rej_local_without_initializer", "has no initializer",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           Var* x {k.local(lem, "x", k.i32)};
           lem->body = k.blk({k.decl(x, nullptr)});
           k.done(lem);
       });
    rc("lemma_rej_local_is_a_cell", "is a cell, marked",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           Var* x {k.cell(lem, "x", k.i32)};
           lem->body = k.blkc({k.decl(x, k.num(k.i32, "1"))});
           k.done(lem);
       });
    rc("lemma_rej_local_owning", "is a cell, marked",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {{"p", k.ptr(k.i32)}})};
           Var* q {k.local(lem, "q", k.ptr(k.i32))};
           q->owning = true;
           lem->body = k.blk({k.decl(q, k.pv(lem, 0))});
           k.done(lem);
       });
    rc("lemma_rej_local_bool", "which a lemma's local does not have",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           Var* b {k.local(lem, "b", k.bl)};
           lem->body = k.blk({k.decl(b, k.yes())});
           k.done(lem);
       });
    rc("lemma_rej_pointer_local_from_an_address", "is none of a pointer variable, the null constant",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           Var* x {k.cell(lem, "x", k.i32)};
           Var* q {k.local(lem, "q", k.ptr(k.i32))};
           lem->body = k.blkc({k.decl(x, k.num(k.i32, "1")), k.decl(q, k.addr(x))});
           k.done(lem);
       });
    rc("lemma_rej_recursion_without_measure", "calls itself and has no `decreases`",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           lem->body = k.blk({lemma_call_stmt(k, lem, {})});
           k.done(lem);
       });
    rc("lemma_rej_mutual_recursion", "recursion cycle of more than one function",
       [=](Kit& k)
       {
           Function* a {lemma_fn(k, "first", {{"n", k.i32}})};
           Function* b {lemma_fn(k, "second", {{"n", k.i32}})};
           k.dec(a, k.F(a, 0));
           k.dec(b, k.F(b, 0));
           a->body = k.blk({lemma_call_stmt(k, b, {k.pv(a, 0)})});
           k.done(a);
           b->body = k.blk({lemma_call_stmt(k, a, {k.pv(b, 0)})});
           k.done(b);
       });
    rc("lemma_rej_call_not_in_a_block", "a lemma call that is not directly in a block",
       [=](Kit& k)
       {
           Function* lem {bare(k)};
           Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
           f->body = k.blk({k.iff(k.gt(k.pv(f, 0), k.num(k.i32, "0")), lemma_call_stmt(k, lem, {}))});
           k.done(f);
       });
    rc("lemma_rej_call_in_a_loop_step", "a loop step that is not an assignment",
       [=](Kit& k)
       {
           Function* lem {bare(k)};
           Function* f {k.fn("f", k.vd)};
           const int id {k.jid()};
           f->body = k.blk({k.loop(k.yes(), {}, {k.cl(k.num(k.i32, "0"))}, k.blk({}), lemma_call_stmt(k, lem, {}),
                                   LoopForm::While, id)});
           k.done(f);
       });
    rc("lemma_rej_call_of_an_ordinary_function", "is no lemma",
       [=](Kit& k)
       {
           Function* h {k.fn("h", k.vd)};
           h->body = k.blk({});
           k.done(h);
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({lemma_call_stmt(k, h, {})});
           k.done(f);
       });
    rc("lemma_rej_call_outside_a_ghost_statement", "outside a ghost statement",
       [=](Kit& k)
       {
           Function* lem {bare(k)};
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.es(k.call(lem, {}))});
           k.done(f);
       });
    rc("lemma_rej_call_with_a_missing_argument", "arguments, 1 expected",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {{"n", k.i32}})};
           lem->body = k.blk({});
           k.done(lem);
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({lemma_call_stmt(k, lem, {})});
           k.done(f);
       });
    rc("lemma_rej_call_with_a_wrong_argument_type", "(convert it)",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {{"a", lemma_seq(k)}})};
           lem->body = k.blk({});
           k.done(lem);
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({lemma_call_stmt(k, lem, {k.num(k.i32, "1")})});
           k.done(f);
       });
    rc("lemma_rej_call_with_a_call_argument", "a call in a loop condition or in a `check`",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {{"n", k.i32}})};
           lem->body = k.blk({});
           k.done(lem);
           Function* h {k.fn("h", k.i32)};
           h->body = k.blk({k.ret(k.num(k.i32, "1"))});
           k.done(h);
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({lemma_call_stmt(k, lem, {k.call(h, {})})});
           k.done(f);
       });
    // the pointer argument of a lemma call: the null constant or an unmarked pointer variable that is not address-taken (0069 item 4's rule), whether or not the lemma holds an instance
    const auto pointer_arg_case = [](const char* name, std::function<const Expr*(Kit&, Function*, const Type&)> make)
    {
        rc(name, "neither the null constant nor an unmarked pointer variable",
           [=](Kit& k)
           {
               const SeqListKit l {seqb_list_make(k)};
               Function* lem {lemma_fn(k, "lem", {{"n", l.SP}})};
               lem->body = k.blk({});
               k.done(lem);
               Function* f {k.fn("f", k.vd, {{"q", l.SP}})};
               const Expr* a {make(k, f, l.SP)};
               f->body = k.blk({lemma_call_stmt(k, lem, {a})});
               k.done(f);
           });
    };
    pointer_arg_case("lemma_rej_pointer_argument_a_load",
                     [](Kit& k, Function* f, const Type&)
                     {
                         return k.leaf(k.pv(f, 0), 1);
                     });
    pointer_arg_case("lemma_rej_pointer_argument_address_taken",
                     [](Kit& k, Function* f, const Type& t)
                     {
                         Var* p {k.local(f, "p", t)};
                         f->mark_address_taken(p);
                         return k.v(p);
                     });
    pointer_arg_case("lemma_rej_pointer_argument_a_restrict_parameter",
                     [](Kit& k, Function* f, const Type&)
                     {
                         f->params[0U].is_restrict = true;
                         return k.pv(f, 0);
                     });
    pointer_arg_case("lemma_rej_pointer_argument_a_marked_parameter",
                     [](Kit& k, Function* f, const Type&)
                     {
                         f->params[0U].init = InitMarker::MustInit;
                         return k.pv(f, 0);
                     });
    rc("lemma_rej_list_instance_in_the_contract", "holds an instance of a node predicate cerastes writes",
       [=](Kit& k)
       {
           const SeqListKit l {seqb_list_make(k)};
           l.nodes->list_predicate = true;
           Function* lem {lemma_fn(k, "lem", {{"n", l.SP}})};
           k.req(lem, pred_inst(k, l.nodes, k.F(lem, 0)));
           k.ens(lem, pred_inst(k, l.nodes, k.F(lem, 0)));
           lem->body = k.blk({});
           k.done(lem);
       });
    rc("lemma_rej_list_unfold_in_the_body", "of a node predicate cerastes writes in the body of a lemma",
       [=](Kit& k)
       {
           const SeqListKit l {seqb_list_make(k)};
           l.nodes->list_predicate = true;
           Function* lem {lemma_fn(k, "lem", {{"n", l.SP}})};
           lem->body = k.blk({k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(lem->param_var(0))), k.at())});
           k.done(lem);
       });
    // `loop`: a loop that holds a lemma call whose contract holds an instance is a predicate loop (0070 item 11), so a pointer variable it uses that its invariants do not hold is refused
    rc("lemma_rej_loop_call_makes_a_predicate_loop", "is not the argument of an instance of its invariant",
       [=](Kit& k)
       {
           const SeqListKit l {seqb_list_make(k)};
           list_main(k);
           Function* lem {lemma_fn(k, "lem", {{"n", l.SP}})};
           k.req(lem, pred_inst(k, l.nodes, k.F(lem, 0)));
           k.ens(lem, pred_inst(k, l.nodes, k.F(lem, 0)));
           lem->body = k.blk({});
           k.done(lem);
           Function* f {k.fn("f", k.vd, {{"n", l.SP}})};
           k.req(f, pred_inst(k, l.nodes, k.F(f, 0)));
           k.ens(f, pred_inst(k, l.nodes, k.F(f, 0)));
           Var* i {k.local(f, "i", k.i32)};
           Var* d {k.local(f, "d", l.SP)};
           const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
           f->body =
               k.blk({k.decl(i, k.num(k.i32, "0")), k.decl(d, k.pn(f->param_var(0))),
                      k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(range)}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                            k.blk({lemma_call_stmt(k, lem, {k.pn(d)}), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
       });
    // the sequence parameter and the sequence local stay refused outside a lemma (the older cases `seq_a1_rej_parameter` and `ghost_rej_real_sequence_local` pin the texts)

    // ---- the backstops of lowering (check_program refuses each program; lowering must report an internal error and write no method) ----
    ru("lemma_raw_bodiless", "a lemma that is bodiless, trusted",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           k.done(lem);
       });
    ru("lemma_raw_result", "a lemma that is bodiless, trusted",
       [=](Kit& k)
       {
           Function* lem {k.fn("lem", k.i32)};
           lem->lemma = true;
           lem->body = k.blk({k.ret(k.num(k.i32, "0"))});
           k.done(lem);
       });
    ru("lemma_raw_call_of_an_ordinary_function", "a lemma call that check_program refuses reached lowering",
       [=](Kit& k)
       {
           Function* h {k.fn("h", k.vd)};
           h->body = k.blk({});
           k.done(h);
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({lemma_call_stmt(k, h, {})});
           k.done(f);
       });
    ru("lemma_raw_call_outside_a_ghost_statement", "outside a ghost statement reached lowering",
       [=](Kit& k)
       {
           Function* lem {bare(k)};
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.es(k.call(lem, {}))});
           k.done(f);
       });
    ru("lemma_raw_recursion_without_measure", "which has no termination measure",
       [=](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           lem->body = k.blk({lemma_call_stmt(k, lem, {})});
           k.done(lem);
       });
    // (no `cycles_ignore_nested_calls` case: a lemma's only cycle is its self-call, a one-function component that `check_cycles`' component comparison cannot tell from no call, and `in_cycle` is true of a
    // function and itself either way; a two-lemma cycle is refused by check_program, `lemma_rej_mutual_recursion`)
}

} // namespace
