// (included by selftest.cpp) M4.7 session 8, Part Q (record 0076 item 24, question 740): what a predicate says about a callback.  `sq_*` are the programs, `sq_*_rej_*` check_program's refusals.  (i) the member clause
// `p->cb == NULL`.
namespace {

// The clause `p->cb <op> <other>` over the member `member` (name `name`) of the predicate `P`'s structure: `designator` null is a null pointer constant, written `null_text`
void sq_clause(Kit& k, Function* P, int member, const std::string& name, BinaryOp op, const Expr* designator = nullptr,
               const std::string& null_text = "NULL")
{
    PredicateBody::MemberClause c;
    c.member = member;
    c.member_name = name;
    c.loc = k.at();
    c.op = op;
    c.designator = designator;
    c.null_text = designator != nullptr ? std::string() : null_text;
    P->pbody.member_clauses.push_back(c);
}

// `struct box { K cb; int n; }` over `sel_cell`, `inc` converted in `reg`, the predicate `box(p)` (`p == NULL || ...` when `nullable`), `malloc` or `calloc`, `free`, and, with `clause`, `p->cb == NULL`
SelPred sq_box(Kit& k, bool nullable, bool clause, bool zeroed)
{
    const SelPred s {sel_pred(k, false, nullable, false, false, zeroed)};
    if (clause)
    {
        sq_clause(k, s.P, 0, "cb", BinaryOp::Eq);
    }
    return s;
}

enum class SqMode
{
    Good,           // verifies
    Vacuity,        // `check false` after the `unfold` in `run` and at the end of `make`
    VacuityEnd,     // `check false` at the end of `run`
    NoClause,       // no clause: the `check(p->cb == NULL)` after the `unfold` fails
    StoredInc,      // `p->cb = inc` between the `unfold` and the `fold`: the clause's row at that `fold`
    Zeroed,         // `calloc` then `fold`: verifies (null)
    Unwritten,      // `malloc`, `cb` never written, then `fold`: `uninitialized`, and the clause's row
    CallAfterUnfold // `p->cb(1)` after the `unfold`: the call through a null pointer fails
};

// `void run(struct box *p) requires box(p) ensures box(p) { unfold box(p); [if (p != NULL)] check(p->cb == NULL); fold box(p); }` and `void make() { p = malloc; if (p != NULL) { p->cb = NULL; p->n = 1;
// fold box(p); run(p); unfold box(p); free(p); } }`
void sq_null_program(Kit& k, SqMode mode, bool nullable)
{
    const SelPred s {sq_box(k, nullable, mode != SqMode::NoClause, mode == SqMode::Zeroed)};
    Function* run {k.fn("run", k.vd, {{"p", s.SP}})};
    k.req(run, pred_inst(k, s.P, k.F(run, 0)));
    k.ens(run, pred_inst(k, s.P, k.F(run, 0)));
    const Var* p {run->param_var(0)};
    std::vector<const Stmt*> in {k.b.unfold_stmt(pred_inst(k, s.P, k.pn(p)), k.at())};
    if (mode == SqMode::Vacuity)
    {
        const Stmt* c {k.chk(k.no())};
        k.fail("check", c->loc);
        in.push_back(c);
    }
    std::vector<const Stmt*> held;
    if (mode == SqMode::CallAfterUnfold)
    {
        const Expr* call {sel_through(k, s.c.t, k.leaf(k.pn(p), 0))};
        k.fail("null-dereference", call->loc);
        held.push_back(k.es(call));
    }
    else
    {
        const Stmt* c {k.chk(k.eq(k.leaf(k.pn(p), 0), k.b.fn_null(s.c.t, k.at())))};
        if (mode == SqMode::NoClause)
        {
            k.fail("check", c->loc);
        }
        held.push_back(c);
    }
    if (mode == SqMode::StoredInc)
    {
        // (under the guard, as the store must be)
        held.push_back(k.lstore(k.pn(p), 0, FnSel::value(k, s.c.t, s.c.inc)));
    }
    if (nullable)
    {
        in.push_back(k.iff(k.ne(k.pn(p), k.nul(s.SP)), k.blk(held)));
    }
    else
    {
        in.insert(in.end(), held.begin(), held.end());
    }
    const Stmt* f {k.b.fold_stmt(pred_inst(k, s.P, k.pn(p)), k.at())};
    in.push_back(f);
    if (mode == SqMode::StoredInc)
    {
        k.fail("fold", f->loc);
    }
    if (mode == SqMode::VacuityEnd)
    {
        const Stmt* c {k.chk(k.no())};
        k.fail("check", c->loc);
        in.push_back(c);
    }
    run->body = k.blk(in);
    k.done(run);

    Function* mk {k.fn("make", k.vd)};
    std::vector<const Stmt*> body;
    if (nullable)
    {
        // a null instance folds: no clause is owed for it
        Var* z {k.local(mk, "z", s.SP)};
        body.push_back(k.decl(z, k.nul(s.SP)));
        body.push_back(k.b.fold_stmt(pred_inst(k, s.P, k.nul(s.SP)), k.at()));
        body.push_back(k.es(k.call(run, {k.pn(z)})));
        body.push_back(k.b.unfold_stmt(pred_inst(k, s.P, k.pn(z)), k.at()));
    }
    Var* q {k.local(mk, "q", s.SP)};
    std::vector<const Stmt*> held_q;
    if (mode != SqMode::Zeroed && mode != SqMode::Unwritten)
    {
        held_q.push_back(k.lstore(k.pn(q), 0, k.b.fn_null(s.c.t, k.at())));
    }
    if (mode != SqMode::Zeroed)
    {
        held_q.push_back(k.lstore(k.pn(q), 1, k.num(k.i32, "1")));
    }
    const Stmt* mf {k.b.fold_stmt(pred_inst(k, s.P, k.pn(q)), k.at())};
    held_q.push_back(mf);
    held_q.push_back(k.es(k.call(run, {k.pn(q)})));
    held_q.push_back(k.b.unfold_stmt(pred_inst(k, s.P, k.pn(q)), k.at()));
    held_q.push_back(k.es(k.call(s.fr, {k.pn(q)})));
    if (mode == SqMode::Unwritten)
    {
        // the block atom's `uninitialized` rows come one per leaf, the callback's first, then the clause's
        k.fail_only("uninitialized", mf->loc, 2U, 0U);
        k.fail("fold", mf->loc);
    }
    body.push_back(k.decl(q, k.call(mode == SqMode::Zeroed ? s.ca : s.ma, {})));
    body.push_back(k.iff(k.ne(k.pn(q), k.nul(s.SP)), k.blk(held_q)));
    if (mode == SqMode::Vacuity)
    {
        const Stmt* c {k.chk(k.no())};
        k.fail("check", c->loc);
        body.push_back(c);
    }
    mk->body = k.blk(body);
    k.done(mk);
    FnSel::body(k, s.c.t);
    sel_no_range(k);
}

void define_sq_cases()
{
    const auto null_case = [](const std::string& name, const std::string& what, SqMode mode, bool nullable)
    {
        lc(name, what,
           [=](Kit& k)
           {
               sq_null_program(k, mode, nullable);
               if (mode != SqMode::NoClause)
               {
                   sel_has(k, ".v_fn_1_int_x20_x28int_x29 == 0");
               }
               if (mode == SqMode::StoredInc)
               {
                   k.require_map("fold", "folds `box(p)` while `p->cb == NULL` may not hold");
               }
           });
    };
    null_case("sq_null", "`box(p)` holds `p->cb == NULL`: the `fold` owes it, the `unfold` gives it", SqMode::Good,
              false);
    null_case("sq_null_guarded",
              "the same in a nullable `box`: the clause stands under the guard, `fold box(NULL)` owes none",
              SqMode::Good, true);
    null_case("sq_null_without_the_clause", "without the clause the `check` after the `unfold` fails", SqMode::NoClause,
              false);
    null_case("sq_null_stored_before_fold", "a function stored between `unfold` and `fold`: the row of the clause",
              SqMode::StoredInc, false);
    null_case("sq_null_guarded_stored_before_fold", "the same under the guard", SqMode::StoredInc, true);
    null_case("sq_null_fold_after_calloc", "`calloc` gives the null callback the clause asks for", SqMode::Zeroed,
              false);
    null_case("sq_null_fold_unwritten", "a callback never written: `uninitialized`, and the clause's row",
              SqMode::Unwritten, false);
    null_case("sq_null_call_after_unfold", "a call through a callback the clause says is null fails",
              SqMode::CallAfterUnfold, false);
    null_case("sq_null_vacuity", "`check false` after the `unfold` and at the end of `make` fail", SqMode::Vacuity,
              false);
    null_case("sq_null_guarded_vacuity", "the same, nullable", SqMode::Vacuity, true);
    null_case("sq_null_vacuity_end", "`check false` at the end of `run` fails", SqMode::VacuityEnd, false);

    // ---- check_program: the member clause of item 24 (positive identification) ----
    rc("sq_rej_clause_operator", "compares with another operator than `==` and `!=`",
       [](Kit& k)
       {
           const SelPred s {sq_box(k, false, false, false)};
           sq_clause(k, s.P, 0, "cb", BinaryOp::Lt);
           FnSel::body(k, s.c.t);
       });
}

} // namespace
