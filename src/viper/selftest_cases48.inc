// (included by selftest.cpp) M4.5f1 session 1, Part A step A1 (record 0069 items 1, 2, 4 and 6): the position rules of check_program for a read predicate, its instances and the `fold` and
// `unfold` statements (the cases `pred_*` that must be refused), and the loud plumbing of lowering (`pred_lower_*`: a program check_program accepts whose instance, `fold` or `unfold` reaches
// a lowering that has no rule for it yet reports an internal error, never a verdict).  The Viper of the instances comes with steps A2 to A4.
namespace {

// `bool P(T *p)`: a read predicate over the pointer type `pointer`, its one `requires` the block atom on the parameter (record 0069 item 2)
Function* pred_make(Kit& k, const std::string& name, Type pointer)
{
    Function* p {k.fn(name, Type::bool_type(), {{"p", pointer}})};
    p->predicate = true;
    p->pbody.shaped = true;
    k.req(p, k.b.atom(AtomKind::OwnsBlock, k.F(p, 0), -1, k.at()));
    k.done(p);
    return p;
}

const Expr* pred_inst(Kit& k, const Function* p, const Expr* arg)
{
    return k.b.instance(p, arg, p->c_name + "(" + (arg->c_text.empty() ? "x" : arg->c_text) + ")", k.at());
}

void define_predicate_cases()
{
    // ---- the shape of a read predicate (item 2) ----
    rc("pred_shape_two_parameters", "does not have exactly one parameter",
       [=](Kit& k)
       {
           Function* p {k.fn("two", Type::bool_type(), {{"p", k.ptr(k.i32)}, {"q", k.ptr(k.i32)}})};
           p->predicate = true;
           k.req(p, k.b.atom(AtomKind::OwnsBlock, k.F(p, 0), -1, k.at()));
           k.done(p);
       });
    rc("pred_shape_int_result", "does not return a bool",
       [=](Kit& k)
       {
           Function* p {k.fn("wide", k.i32, {{"p", k.ptr(k.i32)}})};
           p->predicate = true;
           k.req(p, k.b.atom(AtomKind::OwnsBlock, k.F(p, 0), -1, k.at()));
           k.done(p);
       });
    rc("pred_shape_other_atom", "has a body that is not `cerastes_owns_block(p)`",
       [=](Kit& k)
       {
           Function* p {k.fn("cell", Type::bool_type(), {{"p", k.ptr(k.i32)}})};
           p->predicate = true;
           k.req(p, k.b.atom(AtomKind::Reads, k.deref(k.F(p, 0)), 0, k.at()));
           k.done(p);
       });
    rc("pred_shape_ensures", "has an `ensures`, a measure or a local constant",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           k.ens(p, k.yes());
       });
    rc("pred_shape_pointer_member",
       "has a parameter that is not a pointer to a bool, an integer, an enumeration or a structure of those",
       [=](Kit& k)
       {
           StructType* S {k.strukt("S", {{"x", k.i32}, {"next", k.ptr(k.i32)}})};
           pred_make(k, "cell", k.ptr(k.st(S)));
       });
    rc("pred_shape_with_body", "is also a `pure` function, has a body",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           p->body = k.blk({});
       });
    rc("pred_call_in_code", "a call of the predicate",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           f->body = k.blk({k.es(k.call(p, {k.pn(f->param_var(0))}))});
           k.done(f);
       });

    // ---- where an instance may stand (item 4) ----
    rc("pred_instance_under_or", "outside a top-level `&&` conjunct",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           k.req(f, k.lor(pred_inst(k, p, k.F(f, 0)), k.yes()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("pred_instance_in_check", "outside a top-level `&&` conjunct",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           f->body = k.blk({k.chk(pred_inst(k, p, k.pn(f->param_var(0))))});
           k.done(f);
       });
    rc("pred_instance_bodiless", "outside a top-level `&&` conjunct",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           k.req(f, pred_inst(k, p, k.F(f, 0)));
           k.trusted(f);
           k.done(f);
       });
    rc("pred_instance_in_pure_body", "outside a top-level `&&` conjunct",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", Type::bool_type(), {{"c", k.ptr(k.i32)}})};
           f->pure = true;
           f->pure_body = pred_inst(k, p, k.F(f, 0));
           k.done(f);
       });
    rc("pred_instance_argument_null", "neither a pointer parameter nor, in an `ensures`, the result",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           k.req(f, pred_inst(k, p, k.nul(k.ptr(k.i32))));
           f->body = k.blk({});
           k.done(f);
       });
    rc("pred_instance_result_in_requires", "neither a pointer parameter nor, in an `ensures`, the result",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.ptr(k.i32), {})};
           k.req(f, pred_inst(k, p, k.R(f)));
           f->body = k.blk({k.ret(k.nul(k.ptr(k.i32)))});
           k.done(f);
       });
    rc("pred_instance_wrong_type", "does not have the type of the predicate's parameter",
       [=](Kit& k)
       {
           StructType* S {k.strukt("S", {{"x", k.i32}})};
           Function* p {pred_make(k, "cell", k.ptr(k.st(S)))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           k.req(f, pred_inst(k, p, k.F(f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("pred_instance_beside_atom", "an atom beside an instance",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}, {"d", k.ptr(k.i32)}})};
           k.req(f, k.land(pred_inst(k, p, k.F(f, 0)), k.b.atom(AtomKind::Reads, k.deref(k.F(f, 1)), 0, k.at())));
           f->body = k.blk({});
           k.done(f);
       });
    rc("pred_instance_beside_block_atom", "a block atom beside an instance",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           k.req(f, k.land(pred_inst(k, p, k.F(f, 0)), k.b.atom(AtomKind::OwnsBlock, k.F(f, 0), -1, k.at())));
           f->body = k.blk({});
           k.done(f);
       });
    rc("pred_instance_twice", "the argument of two instances",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           k.req(f, k.land(pred_inst(k, p, k.F(f, 0)), pred_inst(k, p, k.F(f, 0))));
           f->body = k.blk({});
           k.done(f);
       });
    rc("pred_instance_marked_parameter", "is marked or `restrict` and the contract holds an instance",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           f->params[0U].init = InitMarker::MustInit;
           k.req(f, pred_inst(k, p, k.F(f, 0)));
           f->body = k.blk({});
           k.done(f);
       });

    // ---- `fold` and `unfold` (item 6) ----
    rc("pred_fold_in_loop_function", "which holds a loop",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           Var* i {k.local(f, "i", k.i32)};
           f->body = k.blk({k.decl(i, k.num(k.i32, "0")), k.b.fold_stmt(pred_inst(k, p, k.pn(f->param_var(0))), k.at()),
                            k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                                  k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
       });
    rc("pred_fold_address_taken_variable", "is address-taken, owning or marked",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {})};
           Var* c {k.cell(f, "c", k.ptr(k.i32))};
           f->body = k.blk({k.decl(c, k.nul(k.ptr(k.i32))), k.b.unfold_stmt(pred_inst(k, p, k.v(c)), k.at())});
           k.done(f);
       });
    rc("pred_fold_of_something_else", "does not hold an instance",
       [=](Kit& k)
       {
           pred_make(k, "cell", k.ptr(k.i32));
           Function* f {k.fn("f", k.vd, {})};
           f->body = k.blk({k.b.fold_stmt(k.yes(), k.at())});
           k.done(f);
       });
    rc("pred_fold_outside_a_verified_function", "in a function that is not verified",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           // a `pure` function has no statement body: the statement stands in a fake body that check_program meets while it is `pure`
           f->pure = true;
           f->pure_body = k.yes();
           f->body = k.blk({k.b.fold_stmt(pred_inst(k, p, k.pn(f->param_var(0))), k.at())});
           k.done(f);
       });

    // ---- calls of a function whose contract holds an instance stand alone (item 4) ----
    auto holder = [](Kit& k, const Function* p, bool with_int) -> Function*
    {
        Function* g {with_int ? k.fn("g", k.i32, {{"c", k.ptr(k.i32)}, {"n", k.i32}})
                              : k.fn("g", k.i32, {{"c", k.ptr(k.i32)}})};
        k.req(g, pred_inst(k, p, k.F(g, 0)));
        k.ens(g, pred_inst(k, p, k.F(g, 0)));
        g->body = k.blk({k.ret(k.num(k.i32, "0"))});
        k.done(g);
        return g;
    };
    rc("pred_call_not_alone", "that is not a statement of its own",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* g {holder(k, p, false)};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           Var* y {k.local(f, "y", k.i32)};
           k.req(f, pred_inst(k, p, k.F(f, 0)));
           k.ens(f, pred_inst(k, p, k.F(f, 0)));
           f->body = k.blk({k.decl(y, k.add(k.num(k.i32, "1"), k.call(g, {k.pn(f->param_var(0))})))});
           k.done(f);
       });
    rc("pred_call_argument_not_a_variable", "is neither a constant nor an unmarked variable",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* g {holder(k, p, true)};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}, {"m", k.i32}})};
           k.req(f, pred_inst(k, p, k.F(f, 0)));
           k.ens(f, pred_inst(k, p, k.F(f, 0)));
           f->body = k.blk({k.es(k.call(g, {k.pn(f->param_var(0)), k.add(k.v(f->param_var(1)), k.num(k.i32, "1"))}))});
           k.done(f);
       });

    // a read predicate that nothing names is no part of the program (record 0069 item 1; audit A1, should-fix 1): the encoder makes no Function for an unread predicate
    rc("pred_declared_unused", "is not named by any instance, `fold` or `unfold`",
       [=](Kit& k)
       {
           pred_make(k, "cell", k.ptr(k.i32));
           Function* f {k.fn("f", k.i32, {{"x", k.i32}})};
           f->body = k.blk({k.ret(k.pv(f, 0))});
           k.done(f);
       });

    // ---- every other refusal branch (audit A1, should-fix 6; invariant 2) ----
    const auto PI = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    rc("pred_instance_not_a_predicate", "an instance of something that is not a read predicate",
       [=](Kit& k)
       {
           Function* g {k.fn("g", Type::bool_type(), {{"p", PI(k)}})};
           g->body = k.blk({k.ret(k.yes())});
           k.done(g);
           Function* f {k.fn("f", k.vd, {{"c", PI(k)}})};
           k.req(f, k.b.instance(g, k.F(f, 0), "g(c)", k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("pred_instance_under_not", "outside a top-level `&&` conjunct",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* f {k.fn("f", k.vd, {{"c", PI(k)}})};
           k.req(f, k.lnot(pred_inst(k, p, k.F(f, 0))));
           f->body = k.blk({});
           k.done(f);
       });
    rc("pred_instance_in_conditional", "outside a top-level `&&` conjunct",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* f {k.fn("f", k.vd, {{"c", PI(k)}})};
           k.ens(f, k.cond(k.yes(), pred_inst(k, p, k.F(f, 0)), k.yes()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("pred_instance_under_guard", "outside a top-level `&&` conjunct",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* f {k.fn("f", k.vd, {{"c", PI(k)}})};
           k.req(f, k.lor(k.eq(k.F(f, 0), k.nul(PI(k))), pred_inst(k, p, k.F(f, 0))));
           f->body = k.blk({});
           k.done(f);
       });
    rc("pred_instance_marked_result", "an instance of a marked result",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* f {k.fn("f", PI(k))};
           f->result_init = InitMarker::RefToUninit;
           k.ens(f, pred_inst(k, p, k.R(f)));
           f->body = k.blk({k.ret(k.nul(PI(k)))});
           k.done(f);
       });
    rc("pred_instance_marked_result_rule", "the result of 'f' is marked and the contract holds an instance",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* f {k.fn("f", PI(k), {{"c", PI(k)}})};
           f->result_init = InitMarker::RefToUninit;
           k.req(f, pred_inst(k, p, k.F(f, 0)));
           f->body = k.blk({k.ret(k.nul(PI(k)))});
           k.done(f);
       });
    rc("pred_instance_restrict_parameter", "is marked or `restrict` and the contract holds an instance",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* f {k.fn("f", k.vd, {{"c", PI(k)}})};
           f->params[0U].is_restrict = true;
           k.req(f, pred_inst(k, p, k.F(f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("pred_instance_not_invalidating_parameter", "is marked or `restrict` and the contract holds an instance",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* f {k.fn("f", k.vd, {{"c", PI(k)}})};
           f->params[0U].not_invalidating = true;
           k.req(f, pred_inst(k, p, k.F(f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("pred_instance_twice_in_ensures", "the argument of two instances",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* f {k.fn("f", k.vd, {{"c", PI(k)}})};
           k.ens(f, k.land(pred_inst(k, p, k.F(f, 0)), pred_inst(k, p, k.F(f, 0))));
           f->body = k.blk({});
           k.done(f);
       });
    rc("pred_instance_twice_on_the_result", "the argument of two instances",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* f {k.fn("f", PI(k))};
           k.ens(f, k.land(pred_inst(k, p, k.R(f)), pred_inst(k, p, k.R(f))));
           f->body = k.blk({k.ret(k.nul(PI(k)))});
           k.done(f);
       });
    rc("pred_atom_in_ensures_beside_requires_instance", "an atom beside an instance",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* f {k.fn("f", k.vd, {{"c", PI(k)}, {"d", PI(k)}})};
           k.req(f, pred_inst(k, p, k.F(f, 0)));
           k.ens(f, k.b.atom(AtomKind::Reads, k.deref(k.F(f, 1)), 0, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    // record 0070 item 6: a `fold` may take the null pointer constant (the cases `predbody_a4_*`); an `unfold` of one stays refused (M8)
    rc("pred_unfold_of_the_null_constant", "is not a pointer variable",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* f {k.fn("f", k.vd, {})};
           f->body = k.blk({k.b.unfold_stmt(pred_inst(k, p, k.nul(PI(k))), k.at())});
           k.done(f);
       });
    rc("pred_fold_of_owning_local", "is address-taken, owning or marked",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* f {k.fn("f", k.vd, {})};
           Var* o {k.local(f, "o", PI(k))};
           o->owning = true;
           f->body = k.blk({k.decl(o, k.nul(PI(k))), k.b.fold_stmt(pred_inst(k, p, k.pn(o)), k.at())});
           k.done(f);
       });
    rc("pred_fold_of_ref_to_uninit_parameter", "is address-taken, owning or marked",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* f {k.fn("f", k.vd, {{"c", PI(k)}})};
           f->params[0U].init = InitMarker::RefToUninit;
           f->body = k.blk({k.b.unfold_stmt(pred_inst(k, p, k.pn(f->param_var(0))), k.at())});
           k.done(f);
       });
    rc("pred_fold_of_owning_parameter", "is address-taken, owning or marked",
       [=](Kit& k)
       {
           // `owning` on a parameter is the implicit `owns` atom on its Formal (a parameter's copy never has Var::owning): audit A1, should-fix 2
           Function* p {pred_make(k, "cell", PI(k))};
           Function* f {k.fn("f", k.vd, {{"c", PI(k)}})};
           const Expr* own {k.b.atom(AtomKind::Owns, k.F(f, 0), 0, k.at())};
           const_cast<Expr*>(own)->implicit_atom = true;
           const Expr* back {k.b.atom(AtomKind::Owns, k.F(f, 0), 0, k.at())};
           const_cast<Expr*>(back)->implicit_atom = true;
           k.req(f, own);
           k.ens(f, back);
           f->body = k.blk({k.b.unfold_stmt(pred_inst(k, p, k.pn(f->param_var(0))), k.at())});
           k.done(f);
       });
    rc("pred_call_argument_owning_parameter", "is neither a constant nor an unmarked variable",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* g {k.fn("g", k.vd, {{"c", PI(k)}})};
           k.req(g, pred_inst(k, p, k.F(g, 0)));
           k.ens(g, pred_inst(k, p, k.F(g, 0)));
           g->body = k.blk({});
           k.done(g);
           Function* f {k.fn("f", k.vd, {{"c", PI(k)}})};
           const Expr* own {k.b.atom(AtomKind::Owns, k.F(f, 0), 0, k.at())};
           const_cast<Expr*>(own)->implicit_atom = true;
           const Expr* back {k.b.atom(AtomKind::Owns, k.F(f, 0), 0, k.at())};
           const_cast<Expr*>(back)->implicit_atom = true;
           k.req(f, own);
           k.ens(f, back);
           f->body = k.blk({k.es(k.call(g, {k.pn(f->param_var(0))}))});
           k.done(f);
       });
    rc("pred_call_argument_address_taken", "is neither a constant nor an unmarked variable",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* g {k.fn("g", k.vd, {{"c", PI(k)}})};
           k.req(g, pred_inst(k, p, k.F(g, 0)));
           k.ens(g, pred_inst(k, p, k.F(g, 0)));
           g->body = k.blk({});
           k.done(g);
           Function* f {k.fn("f", k.vd, {})};
           Var* c {k.cell(f, "c", PI(k))};
           f->body = k.blk({k.decl(c, k.nul(PI(k))), k.es(k.call(g, {k.pn(c)}))});
           k.done(f);
       });
    rc("pred_call_result_into_a_cell", "that is not a statement of its own",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* g {k.fn("g", k.i32, {{"c", PI(k)}})};
           k.req(g, pred_inst(k, p, k.F(g, 0)));
           k.ens(g, pred_inst(k, p, k.F(g, 0)));
           g->body = k.blk({k.ret(k.num(k.i32, "0"))});
           k.done(g);
           Function* f {k.fn("f", k.vd, {{"c", PI(k)}})};
           Var* y {k.cell(f, "y", k.i32)};
           f->body = k.blk({k.decl(y, k.call(g, {k.pn(f->param_var(0))}))});
           k.done(f);
       });
    rc("pred_shape_marked_parameter", "has a marked parameter",
       [=](Kit& k)
       {
           Function* p {k.fn("cell", Type::bool_type(), {{"p", PI(k)}})};
           p->predicate = true;
           p->params[0U].init = InitMarker::MustInit;
           k.req(p, k.b.atom(AtomKind::OwnsBlock, k.F(p, 0), -1, k.at()));
           k.done(p);
       });
    rc("pred_shape_no_requires", "does not have the block atom as its one `requires`",
       [=](Kit& k)
       {
           Function* p {k.fn("cell", Type::bool_type(), {{"p", PI(k)}})};
           p->predicate = true;
           k.done(p);
       });
    rc("pred_shape_two_requires", "does not have the block atom as its one `requires`",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           k.req(p, k.b.atom(AtomKind::OwnsBlock, k.F(p, 0), -1, k.at()));
       });
    rc("pred_shape_vlibc_block", "has a body that is not `cerastes_owns_block(p)`",
       [=](Kit& k)
       {
           Function* p {k.fn("cell", Type::bool_type(), {{"p", PI(k)}})};
           p->predicate = true;
           const Expr* a {k.b.atom(AtomKind::OwnsBlock, k.F(p, 0), -1, k.at())};
           const_cast<Expr*>(a)->vlibc_block = true;
           k.req(p, a);
           k.done(p);
       });
    rc("pred_apply_of_a_predicate", "which is not a `pure` function with a value expression",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", PI(k))};
           Function* f {k.fn("f", k.vd, {{"c", PI(k)}})};
           f->body = k.blk({k.chk(k.b.apply(p, {k.pn(f->param_var(0))}, "cell(c)", k.at()))});
           k.done(f);
       });

    // `writes_in` over a function that folds is unreachable for an accepted program (audit A, should-fix 6): check_program refuses a loop beside a fold, and lowering run on that
    // program anyway (a `Raw` case) reaches the internal error through a loop place reached by a load, whose snapshot reads the whole body's writes (`need_lb`)
    ru("pred_writes_in_unreachable", "which check_program refuses (record 0069 item 6",
       [=](Kit& k)
       {
           Function* P {pred_make(k, "cell", PI(k))};
           Function* f {k.fn("f", k.vd, {{"pp", k.ptr(PI(k))}, {"c", PI(k)}})};
           k.req(f, k.b.atom(AtomKind::Reads, k.deref(k.F(f, 0)), 0, k.at()));
           k.ens(f, k.b.atom(AtomKind::Reads, k.deref(k.F(f, 0)), 0, k.at()));
           Var* i {k.local(f, "i", k.i32)};
           f->body = k.blk({k.decl(i, k.num(k.i32, "0")), k.b.fold_stmt(pred_inst(k, P, k.pn(f->param_var(1))), k.at()),
                            k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                                  k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
       });

    // ---- lowering of instances, `fold` and `unfold` (record 0069 items 3 to 6; steps A2 and A3): cell.c over a one-member structure ----
    // modes: 0 verifies; 1 a use after the dispose (the call's first row); 2 a write through the folded instance (no unfold); 3 a fold before the member has a value;
    // 4 an unfold of an instance the function does not hold; 5 `swap(c, c)` (the pair row); 6 a call of `set` that passes a null pointer (the null row);
    // 7 a second `unfold` of the same instance; 8 `free` of a folded instance
    const auto cell_program = [=](Kit& k, int mode) -> SrcLoc
    {
        StructType* S {k.strukt("cell", {{"x", k.i32}})};
        const Type SP {k.ptr(k.st(S))};
        Function* m {heap_alloc_view(k, "malloc", k.st(S), false)};
        Function* fr {heap_free_view(k, k.st(S))};
        Function* ab {k.abort_fn()};
        Function* P {pred_make(k, "cell", SP)};
        SrcLoc where;
        const auto notnull = [&](Function*, Var* c)
        {
            return k.iff(k.eq(k.pn(c), k.nul(SP)), k.blk({k.es(k.call(ab, {}))}));
        };
        // struct cell *create_cell(void) ensures cell(r)
        Function* create {k.fn("create_cell", SP)};
        {
            Var* c {k.local(create, "c", SP)};
            std::vector<const Stmt*> body {k.decl(c, k.call(m, {})), notnull(create, c)};
            if (mode == 3)
            {
                const Stmt* f {k.b.fold_stmt(pred_inst(k, P, k.pn(c)), k.at())};
                where = f->loc;
                body.push_back(f);
            }
            else
            {
                body.push_back(k.lstore(k.pn(c), 0, k.num(k.i32, "0")));
                body.push_back(k.b.fold_stmt(pred_inst(k, P, k.pn(c)), k.at()));
            }
            body.push_back(k.ret(k.pn(c)));
            k.ens(create, pred_inst(k, P, k.R(create)));
            create->body = k.blk(body);
            k.done(create);
        }
        // void cell_set(struct cell *c, int v) requires cell(c) ensures cell(c)
        Function* set {k.fn("cell_set", k.vd, {{"c", SP}, {"v", k.i32}})};
        {
            const Var* c {set->param_var(0)};
            k.req(set, pred_inst(k, P, k.F(set, 0)));
            k.ens(set, pred_inst(k, P, k.F(set, 0)));
            std::vector<const Stmt*> body;
            if (mode != 2)
            {
                body.push_back(k.b.unfold_stmt(pred_inst(k, P, k.pn(c)), k.at()));
            }
            const Stmt* w {k.lstore(k.pn(c), 0, k.pv(set, 1))};
            if (mode == 2)
            {
                where = w->loc;
            }
            body.push_back(w);
            if (mode != 2)
            {
                body.push_back(k.b.fold_stmt(pred_inst(k, P, k.pn(c)), k.at()));
            }
            set->body = k.blk(body);
            k.done(set);
        }
        // void cell_dispose(struct cell *c) requires cell(c)
        Function* dispose {k.fn("cell_dispose", k.vd, {{"c", SP}})};
        {
            const Var* c {dispose->param_var(0)};
            k.req(dispose, pred_inst(k, P, k.F(dispose, 0)));
            std::vector<const Stmt*> body;
            if (mode != 8)
            {
                body.push_back(k.b.unfold_stmt(pred_inst(k, P, k.pn(c)), k.at()));
            }
            const Expr* fc {k.call(fr, {k.pn(c)})};
            if (mode == 8)
            {
                where = fc->loc;
            }
            body.push_back(k.es(fc));
            dispose->body = k.blk(body);
            k.done(dispose);
        }
        // void cell_swap(struct cell *a, struct cell *b) requires cell(a) && cell(b) ensures cell(a) && cell(b)
        Function* swap {k.fn("cell_swap", k.vd, {{"a", SP}, {"b", SP}})};
        {
            k.req(swap, k.land(pred_inst(k, P, k.F(swap, 0)), pred_inst(k, P, k.F(swap, 1))));
            k.ens(swap, k.land(pred_inst(k, P, k.F(swap, 0)), pred_inst(k, P, k.F(swap, 1))));
            swap->body = k.blk({});
            k.done(swap);
        }
        if (mode == 4)
        {
            // void lost(struct cell *c) { unfold cell(c); }: no instance in its contract
            Function* lost {k.fn("lost", k.vd, {{"c", SP}})};
            const Stmt* u {k.b.unfold_stmt(pred_inst(k, P, k.pn(lost->param_var(0))), k.at())};
            where = u->loc;
            lost->body = k.blk({u});
            k.done(lost);
        }
        if (mode == 7)
        {
            Function* twice {k.fn("twice", k.vd, {{"c", SP}})};
            k.req(twice, pred_inst(k, P, k.F(twice, 0)));
            const Stmt* u1 {k.b.unfold_stmt(pred_inst(k, P, k.pn(twice->param_var(0))), k.at())};
            const Stmt* u2 {k.b.unfold_stmt(pred_inst(k, P, k.pn(twice->param_var(0))), k.at())};
            where = u2->loc;
            twice->body = k.blk({u1, u2});
            k.done(twice);
        }
        // int main(void)
        Function* mn {k.fn("main", k.i32)};
        {
            Var* c {k.local(mn, "c", SP)};
            Var* d {k.local(mn, "d", SP)};
            std::vector<const Stmt*> body {k.decl(c, k.call(create, {})), k.decl(d, k.call(create, {}))};
            if (mode == 5)
            {
                const Expr* sw {k.call(swap, {k.pn(c), k.pn(c)})};
                where = sw->loc;
                body.push_back(k.es(sw));
            }
            else
            {
                body.push_back(k.es(k.call(swap, {k.pn(c), k.pn(d)})));
            }
            if (mode == 6)
            {
                const Expr* st {k.call(set, {k.nul(SP), k.num(k.i32, "1")})};
                where = st->loc;
                body.push_back(k.es(st));
            }
            body.push_back(k.es(k.call(set, {k.pn(c), k.num(k.i32, "5")})));
            body.push_back(k.es(k.call(dispose, {k.pn(c)})));
            if (mode == 1)
            {
                const Expr* again {k.call(set, {k.pn(c), k.num(k.i32, "6")})};
                where = again->loc;
                body.push_back(k.es(again));
            }
            if (mode != 9)
            {
                body.push_back(k.es(k.call(dispose, {k.pn(d)})));
            }
            if (mode == 10 || mode == 11)
            {
                // while (i < 3) { e = create_cell(); [cell_dispose(e);] i = i + 1; }: a loop whose body takes an instance from a call (step A4)
                Var* i {k.local(mn, "i", k.i32)};
                Var* e {k.local(mn, "e", SP)};
                std::vector<const Stmt*> in {k.asg(e, k.call(create, {}))};
                if (mode == 11)
                {
                    in.push_back(k.es(k.call(dispose, {k.pn(e)})));
                }
                in.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
                const Stmt* in_blk {k.blkc(in)};
                if (mode == 10)
                {
                    where = in_blk->end_loc;
                }
                body.push_back(k.decl(i, k.num(k.i32, "0")));
                body.push_back(k.decl(e, k.nul(SP)));
                body.push_back(
                    k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, in_blk));
            }
            body.push_back(k.ret(k.num(k.i32, "0")));
            mn->body = k.blk(body);
            k.done(mn);
            if (mode == 9)
            {
                where = mn->end_loc;
            }
        }
        return where;
    };
    lc("pred_cell",
       "cell.c over one member: create folds, set unfolds, writes and folds, dispose unfolds and frees, swap takes two instances; every row holds",
       [=](Kit& k)
       {
           cell_program(k, 0);
       });
    lc("pred_cell_use_after_dispose", "set(c) after dispose(c): the call's first row (the instance is held) fails",
       [=](Kit& k)
       {
           k.fail_only("permission", cell_program(k, 1), 3U, 0U);
       });
    lc("pred_cell_write_while_folded", "cell_set writes c->x with no unfold: the write row (permission) fails",
       [=](Kit& k)
       {
           k.fail("permission", cell_program(k, 2));
       });
    lc("pred_cell_fold_without_value", "create_cell folds before c->x has a value: the flag row (uninitialized) fails",
       [=](Kit& k)
       {
           k.fail("uninitialized", cell_program(k, 3));
       });
    lc("pred_cell_unfold_not_held", "a function that holds no cell(c) unfolds it: the unfold row (permission) fails",
       [=](Kit& k)
       {
           k.fail("permission", cell_program(k, 4));
       });
    lc("pred_cell_swap_same_pointer", "cell_swap(c, c): the pair row `a != b` (permission) fails",
       [=](Kit& k)
       {
           k.fail_only("permission", cell_program(k, 5), 7U, 6U);
       });
    lc("pred_cell_call_with_null",
       "cell_set(NULL, 1): no cell(NULL) is held, the first row of the call (permission) fails",
       [=](Kit& k)
       {
           k.fail_only("permission", cell_program(k, 6), 3U, 0U);
       });
    lc("pred_cell_second_unfold", "a second unfold of the same instance: the unfold row (permission) fails",
       [=](Kit& k)
       {
           k.fail("permission", cell_program(k, 7));
       });
    // audit A1's open point: an implicit permission that is no contract atom beside an instance on one block.  The blocks that hold such permissions (a local's cell, a global's
    // block, main's globals) have no token (the token alone separates heap blocks from the others, 0047 item 6), so no instance can be folded over them: the fold's token row fails
    lc("pred_fold_of_a_stack_block",
       "fold cell(q) with q = &x of a local int: the block has no free token, the token row of the fold (permission) fails",
       [=](Kit& k)
       {
           Function* P {pred_make(k, "int_cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd)};
           Var* x {k.cell(f, "x", k.i32)};
           Var* q {k.local(f, "q", k.ptr(k.i32))};
           const Stmt* fo {k.b.fold_stmt(pred_inst(k, P, k.pn(q)), k.at())};
           f->body = k.blkc({k.decl(x, k.num(k.i32, "1")), k.decl(q, k.addr(x)), fo});
           k.done(f);
           k.fail_only("permission", fo->loc, 4U, 1U);
       });
    lc("pred_cell_leak_at_the_end",
       "main forgets cell_dispose(d): the token row sees nothing (the token is inside the instance) and the predicate row (leak) reports the held instance",
       [=](Kit& k)
       {
           k.fail_only("leak", cell_program(k, 9), 2U, 1U);
       });
    lc("pred_cell_loop_leak",
       "a loop whose body takes a cell from create_cell and keeps it: the back edge's predicate row (leak) fails",
       [=](Kit& k)
       {
           k.fail_only("leak", cell_program(k, 10), 2U, 1U);
       });
    lc("pred_cell_loop_alloc_dispose",
       "a loop whose body takes a cell and disposes of it: nothing is held at the back edge, the rows hold",
       [=](Kit& k)
       {
           cell_program(k, 11);
       });
    lc("pred_cell_free_while_folded",
       "free(c) while the instance is folded: the token row of the free (invalid-free) fails",
       [=](Kit& k)
       {
           k.fail_only("invalid-free", cell_program(k, 8), 4U, 0U);
       });
}

// The emitter prints the nodes of record 0069 as S56's fixtures write them (`build/m4.5f1/s1/s56/out/`): a predicate with its body, `acc(P(a), write)`, `perm(P(a)) >= write`,
// `forperm x: Ref [P(x)] :: false`, `fold` and `unfold` with their map entries.  A hand-built lowered program, since lowering writes none of them before step A2.
int check_predicate_emit()
{
    int bad {0};
    cerastes::low::LProgram prog;
    prog.memory = true;
    prog.heap = true;
    cerastes::low::LPredicate d;
    d.name = "P_cell__9";
    d.comment = "C/C++ predicate `cell`";
    d.body = cerastes::low::and_(
        cerastes::low::bin(cerastes::low::BinOp::Ne, cerastes::low::var("p"), cerastes::low::null_()),
        cerastes::low::acc(cerastes::low::var("p"), "tok"));
    prog.predicates.push_back(d);
    cerastes::low::LPredicate w {d};
    w.name = "P_wit__10";
    w.head_comment = "cerastes:struct-types p=struct_0_cell";
    prog.predicates.push_back(w);
    cerastes::low::LMethod m;
    m.name = "f_f__1";
    m.has_body = true;
    m.formals.push_back(cerastes::low::LVar {"p_c__0", cerastes::low::LType::Ref});
    const cerastes::low::E held {cerastes::low::bin(
        cerastes::low::BinOp::Ge, cerastes::low::perm_of_pred("P_cell__9", cerastes::low::var("p_c__0")),
        cerastes::low::write_perm())};
    cerastes::low::LStmt chk;
    chk.kind = cerastes::low::LStmt::Kind::Assert;
    chk.expr = held;
    chk.check.viper_id = "assert.failed";
    chk.check.meta.category = "permission";
    chk.check.meta.loc = SrcLoc {"t.c", 7, 1};
    chk.check.meta.message = "unfolds `cell(c)`, which this function does not hold";
    cerastes::low::LStmt un;
    un.kind = cerastes::low::LStmt::Kind::Unfold;
    un.expr = cerastes::low::pred_acc("P_cell__9", cerastes::low::var("p_c__0"), cerastes::low::write_perm());
    un.check.viper_id = "unfold.failed";
    un.check.meta.category = "internal";
    un.check.meta.loc = SrcLoc {"t.c", 7, 1};
    un.check.meta.message = "Silicon could not unfold `cell(c)`";
    cerastes::low::LStmt fo {un};
    fo.kind = cerastes::low::LStmt::Kind::Fold;
    fo.check.viper_id = "fold.failed";
    cerastes::low::LStmt leak;
    leak.kind = cerastes::low::LStmt::Kind::Assert;
    leak.expr = cerastes::low::for_perm_pred("P_cell__9", cerastes::low::bool_lit(false));
    leak.check.viper_id = "assert.failed";
    leak.check.meta.category = "leak";
    leak.check.meta.loc = SrcLoc {"t.c", 9, 1};
    leak.check.meta.message = "f may return while it still holds a `cell`";
    m.body = {chk, un, fo, leak};
    prog.methods.push_back(m);
    const cerastes::viper::Emitted e {cerastes::viper::emit(prog)};
    for (const std::string& want :
         {std::string("predicate P_cell__9(p: Ref) {\n  (p != null) && acc(p.tok)\n}\n"),
          std::string("predicate P_wit__10(p: Ref) // cerastes:struct-types p=struct_0_cell\n{\n"),
          std::string("  assert perm(P_cell__9(p_c__0)) >= write\n"),
          std::string("  unfold acc(P_cell__9(p_c__0), write)\n"),
          std::string("  fold acc(P_cell__9(p_c__0), write)\n"),
          std::string("  assert forperm x: Ref [P_cell__9(x)] :: false\n")})
    {
        if (e.vpr.find(want) == std::string::npos)
        {
            std::fprintf(stderr, "FAIL (predicate emit) the emitted program lacks \"%s\"\n", want.c_str());
            ++bad;
        }
    }
    if (!e.problems.empty())
    {
        std::fprintf(stderr, "FAIL (predicate emit) the emitter reports a problem: %s\n", e.problems[0U].c_str());
        ++bad;
    }
    // the map has an entry for each of the four lines that carry a check, with the category and the id the table of run_tests.py reads
    for (const std::string& want :
         {std::string("\tunfold.failed\tinternal\t"), std::string("\tfold.failed\tinternal\t"),
          std::string("\tassert.failed\tpermission\t"), std::string("\tassert.failed\tleak\t")})
    {
        if (e.map.find(want) == std::string::npos)
        {
            std::fprintf(stderr, "FAIL (predicate emit) the position map lacks \"%s\"\n", want.c_str());
            ++bad;
        }
    }
    // a Fold or Unfold whose check is not Silicon's own `fold.failed` / `unfold.failed` with category internal is a problem of the emitter (audit A1, should-fix 4)
    {
        cerastes::low::LProgram q;
        cerastes::low::LMethod qm;
        qm.name = "f_g__1";
        qm.has_body = true;
        cerastes::low::LStmt wrong;
        wrong.kind = cerastes::low::LStmt::Kind::Fold;
        wrong.expr = cerastes::low::pred_acc("P_cell__9", cerastes::low::var("p"), cerastes::low::write_perm());
        wrong.check.viper_id = "assert.failed";
        wrong.check.meta.category = "permission";
        wrong.check.meta.loc = SrcLoc {"t.c", 3, 1};
        qm.body = {wrong};
        q.methods.push_back(qm);
        if (cerastes::viper::emit(q).problems.empty())
        {
            std::fprintf(stderr, "FAIL (predicate emit) a fold line with another check raises no problem\n");
            ++bad;
        }
    }
    for (const std::string& name : {std::string("Q_x"), std::string("P_"), std::string("f")})
    {
        bool threw {false};
        try
        {
            cerastes::low::pred_acc(name, cerastes::low::var("p"), nullptr);
        }
        catch (const std::logic_error&)
        {
            threw = true;
        }
        if (!threw)
        {
            std::fprintf(stderr, "FAIL (predicate emit) pred_acc accepts the name \"%s\"\n", name.c_str());
            ++bad;
        }
    }
    return bad;
}

} // namespace
