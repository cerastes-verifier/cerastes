// (included by selftest.cpp) M4.5f1 session 1, Part A step A1 (record 0069 items 1, 2, 4 and 6): the position rules of check_program for a read predicate, its instances and the `fold` and
// `unfold` statements (the cases `pred_*` that must be refused), and the loud plumbing of lowering (`pred_lower_*`: a program check_program accepts whose instance, `fold` or `unfold` reaches
// a lowering that has no rule for it yet reports an internal error, never a verdict).  The Viper of the instances comes with steps A2 to A4.
namespace {

// `bool P(T *p)`: a read predicate over the pointer type `pointer`, its one `requires` the block atom on the parameter (record 0069 item 2)
Function* pred_make(Kit& k, const std::string& name, Type pointer)
{
    Function* p {k.fn(name, Type::bool_type(), {{"p", pointer}})};
    p->predicate = true;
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
    rc("pred_shape_pointer_member", "has a parameter that is not a pointer to a bool, an integer, an enumeration or a structure of those",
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
        Function* g {with_int ? k.fn("g", k.i32, {{"c", k.ptr(k.i32)}, {"n", k.i32}}) : k.fn("g", k.i32, {{"c", k.ptr(k.i32)}})};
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

    // a read predicate that nothing names lowers to nothing: the function beside it is as it was (the memory prelude and the token field are the heap program's)
    lc("pred_declared_unused", "a read predicate no contract names and a function that returns its argument: the predicate has no Viper yet (step A1), the function verifies",
       [=](Kit& k)
       {
           pred_make(k, "cell", k.ptr(k.i32));
           Function* f {k.fn("f", k.i32, {{"x", k.i32}})};
           f->body = k.blk({k.ret(k.pv(f, 0))});
           k.done(f);
       });

    // ---- loud plumbing: a program check_program accepts reaches a lowering with no rule for it yet (steps A2 to A4 replace these cases by lowering cases) ----
    rh("pred_lower_contract_instance", "reached an expression lowering that has no rule for it yet",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           k.req(f, pred_inst(k, p, k.F(f, 0)));
           k.ens(f, pred_inst(k, p, k.F(f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    rh("pred_lower_fold_statement", "a `fold` or an `unfold` reached lowering before its rows exist",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           f->body = k.blk({k.b.unfold_stmt(pred_inst(k, p, k.pn(f->param_var(0))), k.at()),
                            k.b.fold_stmt(pred_inst(k, p, k.pn(f->param_var(0))), k.at())});
           k.done(f);
       });
    rh("pred_lower_call_of_an_instance_holder", "whose contract holds an instance of a read predicate, reached a call lowering",
       [=](Kit& k)
       {
           Function* p {pred_make(k, "cell", k.ptr(k.i32))};
           Function* g {holder(k, p, false)};
           Function* f {k.fn("f", k.vd, {{"c", k.ptr(k.i32)}})};
           k.req(f, pred_inst(k, p, k.F(f, 0)));
           k.ens(f, pred_inst(k, p, k.F(f, 0)));
           f->body = k.blk({k.es(k.call(g, {k.pn(f->param_var(0))}))});
           k.done(f);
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
    d.body = cerastes::low::and_(cerastes::low::bin(cerastes::low::BinOp::Ne, cerastes::low::var("p"), cerastes::low::null_()), cerastes::low::acc(cerastes::low::var("p"), "tok"));
    prog.predicates.push_back(d);
    cerastes::low::LPredicate w {d};
    w.name = "P_wit__10";
    w.head_comment = "cerastes:struct-types p=struct_0_cell";
    prog.predicates.push_back(w);
    cerastes::low::LMethod m;
    m.name = "f_f__1";
    m.has_body = true;
    m.formals.push_back(cerastes::low::LVar {"p_c__0", cerastes::low::LType::Ref});
    const cerastes::low::E held {cerastes::low::bin(cerastes::low::BinOp::Ge, cerastes::low::perm_of_pred("P_cell__9", cerastes::low::var("p_c__0")), cerastes::low::write_perm())};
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
    for (const std::string& want : {std::string("predicate P_cell__9(p: Ref) {\n  (p != null) && acc(p.tok)\n}\n"),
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
    for (const std::string& want : {std::string("unfold.failed"), std::string("fold.failed"), std::string("permission"), std::string("leak")})
    {
        if (e.map.find(want) == std::string::npos)
        {
            std::fprintf(stderr, "FAIL (predicate emit) the position map lacks \"%s\"\n", want.c_str());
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
