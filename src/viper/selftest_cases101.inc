// (included by selftest.cpp) M4.7 session 8, Part Q (record 0076 item 24, question 740): what a predicate says about a callback.  `sq_*` are the programs, `sq_*_rej_*` check_program's refusals.  (i) the member clause
// `p->cb == NULL`; (ii) `p->cb == f` and `p->cb != f`, with the seal of the function types.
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

// ---- (ii) `p->cb == f` and `p->cb != f` ----

// The clause `p->cb <op> f` over the member `member` of `P`: the clause's operand is the constant of `f` converted to `t` at a site of its own, which is the clause's
void sq_fn_clause(Kit& k, Function* P, int member, const std::string& name, BinaryOp op, FnType* t, const Function* f,
                  const std::string& text = "")
{
    const Expr* d {FnSel::value(k, t, f)};
    if (!text.empty())
    {
        k.b.text(d, text);
    }
    sq_clause(k, P, member, name, op, d);
    P->pbody.member_clauses.back().loc = d->loc;
}

// The box of `sq_box` with a second function of the type, `other`; both `inc` and `other` converted in `reg`, and the predicate `box` without a clause
struct SqFns
{
    SelCell c;
    Function* other {nullptr};
    StructType* S {nullptr};
    Type SP;
    Function* P {nullptr};
    Function* ma {nullptr};
    Function* fr {nullptr};
};

SqFns sq_fns(Kit& k, bool nullable, bool two = false)
{
    SqFns r;
    r.c = sel_cell(k);
    r.other = sel_inc(k, "other", "1000");
    std::vector<SrcLoc> sites;
    sel_register(k, r.c.t, {r.c.inc, r.other}, sites);
    r.S = two ? k.strukt("two", {{"cb", FnSel::ptr(r.c.t)}, {"cb2", FnSel::ptr(r.c.t)}, {"n", k.i32}}) : r.c.box;
    r.SP = k.ptr(k.st(r.S));
    r.P = pred_make(k, "box", r.SP);
    if (nullable)
    {
        predbody_nullable(r.P);
    }
    r.ma = heap_alloc_view(k, "malloc", k.st(r.S), false);
    r.fr = heap_free_view(k, k.st(r.S));
    return r;
}

enum class SqStore
{
    Keep,
    Inc,
    Other,
    Null,
    Unknown // the pointer parameter `fp` of `run`, about which nothing is known
};

enum class SqProbe
{
    Check,        // `check(p->cb <op> inc)` after the `unfold`
    Call,         // `p->cb(1)` after the `unfold`
    CallContract, // the call's result is the TYPE's (`<= 200` holds, `== 2` does not)
    None,
    Vacuity // `check false` after the `unfold` and at the end of `make`
};

// `void run(struct box *p, K fp) requires box(p) ensures box(p) { unfold box(p); [if (p != NULL)] { PROBE; STORE } fold box(p); }` and `void make() { p = malloc; if (p != NULL) { p->cb = inc (other for `!=`);
// p->n = 1; fold box(p); run(p, NULL); unfold box(p); free(p); } }`
void sq_fn_program(Kit& k, BinaryOp op, SqStore store, SqProbe probe, bool nullable, bool clause = true,
                   const std::string& text = "")
{
    const SqFns s {sq_fns(k, nullable)};
    if (clause)
    {
        sq_fn_clause(k, s.P, 0, "cb", op, s.c.t, s.c.inc, text);
    }
    const Function* holds {op == BinaryOp::Eq ? s.c.inc : s.other};
    Function* run {k.fn("run", k.vd, {{"p", s.SP}, {"fp", FnSel::ptr(s.c.t)}})};
    k.req(run, pred_inst(k, s.P, k.F(run, 0)));
    k.ens(run, pred_inst(k, s.P, k.F(run, 0)));
    const Var* p {run->param_var(0)};
    std::vector<const Stmt*> in {k.b.unfold_stmt(pred_inst(k, s.P, k.pn(p)), k.at())};
    std::vector<const Stmt*> held;
    if (probe == SqProbe::Vacuity)
    {
        const Stmt* c {k.chk(k.no())};
        k.fail("check", c->loc);
        in.push_back(c);
    }
    else if (probe == SqProbe::Check)
    {
        const Expr* cell {k.leaf(k.pn(p), 0)};
        const Expr* f {k.b.fn_value(s.c.t, s.c.inc, k.at())};
        const Stmt* c {k.chk(op == BinaryOp::Eq ? k.eq(cell, f) : k.ne(cell, f))};
        if (!clause)
        {
            k.fail("check", c->loc);
        }
        held.push_back(c);
    }
    else if (probe == SqProbe::Call)
    {
        const Expr* call {sel_through(k, s.c.t, k.leaf(k.pn(p), 0))};
        if (op == BinaryOp::Ne || !clause)
        {
            k.fail("null-dereference", call->loc);
        }
        held.push_back(k.es(call));
    }
    else if (probe == SqProbe::CallContract)
    {
        Var* r {k.local(run, "r", k.i32)};
        held.push_back(k.decl(r, sel_through(k, s.c.t, k.leaf(k.pn(p), 0))));
        held.push_back(k.chk(k.le(k.v(r), k.num(k.i32, "200"))));
        const Stmt* c {k.chk(k.eq(k.v(r), k.num(k.i32, "2")))};
        k.fail("check", c->loc);
        held.push_back(c);
    }
    if (store != SqStore::Keep)
    {
        const Expr* v {store == SqStore::Inc     ? FnSel::value(k, s.c.t, s.c.inc)
                       : store == SqStore::Other ? FnSel::value(k, s.c.t, s.other)
                       : store == SqStore::Null  ? k.b.fn_null(s.c.t, k.at())
                                                 : k.pv(run, 1)};
        held.push_back(k.lstore(k.pn(p), 0, v));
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
    // `== f` asks for that function, `!= f` for any value that is known to be another: a value nothing is known of is not one
    const bool broken {op == BinaryOp::Eq
                           ? store == SqStore::Other || store == SqStore::Null || store == SqStore::Unknown
                           : store == SqStore::Inc || store == SqStore::Unknown};
    if (clause && broken)
    {
        k.fail("fold", f->loc);
    }
    run->body = k.blk(in);
    k.done(run);

    Function* mk {k.fn("make", k.vd)};
    std::vector<const Stmt*> body;
    Var* q {k.local(mk, "q", s.SP)};
    std::vector<const Stmt*> held_q {
        k.lstore(k.pn(q), 0, FnSel::value(k, s.c.t, holds)), k.lstore(k.pn(q), 1, k.num(k.i32, "1")),
        k.b.fold_stmt(pred_inst(k, s.P, k.pn(q)), k.at()),   k.es(k.call(run, {k.pn(q), k.b.fn_null(s.c.t, k.at())})),
        k.b.unfold_stmt(pred_inst(k, s.P, k.pn(q)), k.at()), k.es(k.call(s.fr, {k.pn(q)}))};
    body.push_back(k.decl(q, k.call(s.ma, {})));
    body.push_back(k.iff(k.ne(k.pn(q), k.nul(s.SP)), k.blk(held_q)));
    if (probe == SqProbe::Vacuity)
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

// `box` over a callback that ONLY the clause names, `big` (`bad`: it promises less than the type, `ensures r >= x`): the clause is its conversion, its dispatcher branch and the proof of it
void sq_named_only_program(Kit& k, bool bad)
{
    const SqFns s {sq_fns(k, false)};
    Function* big {sel_inc(k, "big", "1000", bad)};
    sq_fn_clause(k, s.P, 0, "cb", BinaryOp::Eq, s.c.t, big);
    const SrcLoc at {s.P->pbody.member_clauses.back().loc};
    Function* run {k.fn("run", k.vd, {{"p", s.SP}})};
    k.req(run, pred_inst(k, s.P, k.F(run, 0)));
    k.ens(run, pred_inst(k, s.P, k.F(run, 0)));
    const Var* p {run->param_var(0)};
    run->body =
        k.blk({k.b.unfold_stmt(pred_inst(k, s.P, k.pn(p)), k.at()), k.es(sel_through(k, s.c.t, k.leaf(k.pn(p), 0))),
               k.b.fold_stmt(pred_inst(k, s.P, k.pn(p)), k.at())});
    k.done(run);
    if (bad)
    {
        k.fail("function-type", at, 1U, "", "[postcondition]");
    }
    FnSel::body(k, s.c.t);
    sel_no_range(k);
}

// Two callbacks: `cb == inc` and `cb2 != inc`.  `swap`: `run` stores `inc` into `cb2`, the row of the second clause at the `fold`
void sq_two_program(Kit& k, bool swap)
{
    const SqFns s {sq_fns(k, false, true)};
    sq_fn_clause(k, s.P, 0, "cb", BinaryOp::Eq, s.c.t, s.c.inc, "&inc");
    sq_fn_clause(k, s.P, 1, "cb2", BinaryOp::Ne, s.c.t, s.c.inc);
    Function* run {k.fn("run", k.vd, {{"p", s.SP}})};
    k.req(run, pred_inst(k, s.P, k.F(run, 0)));
    k.ens(run, pred_inst(k, s.P, k.F(run, 0)));
    const Var* p {run->param_var(0)};
    std::vector<const Stmt*> in {k.b.unfold_stmt(pred_inst(k, s.P, k.pn(p)), k.at()),
                                 k.es(sel_through(k, s.c.t, k.leaf(k.pn(p), 0)))};
    if (swap)
    {
        in.push_back(k.lstore(k.pn(p), 1, FnSel::value(k, s.c.t, s.c.inc)));
    }
    const Stmt* f {k.b.fold_stmt(pred_inst(k, s.P, k.pn(p)), k.at())};
    in.push_back(f);
    if (swap)
    {
        k.fail_only("fold", f->loc, 2U, 1U);
    }
    run->body = k.blk(in);
    k.done(run);
    FnSel::body(k, s.c.t);
    sel_no_range(k);
}

// The seal of the function types (item 24): after it a conversion that adds nothing passes, and one that adds a number, an implementer or an earlier site throws
void sq_seal_program(Kit& k)
{
    const SelCell c {sel_cell(k)};
    sel_reg(k, c.t, c.inc);
    Function* third {sel_inc(k, "third", "1000")};
    FnType* t2 {FnSel::type(k, "int (int) 2", k.i32, {k.i32})};
    FnSel::body(k, c.t);
    FnSel::body(k, t2);
    k.prog.seal_fn_types();
    const auto throws = [](const std::function<void()>& g)
    {
        try
        {
            g();
        }
        catch (const std::logic_error&)
        {
            return true;
        }
        return false;
    };
    const SrcLoc early {"t.c", 1, 1};
    SrcLoc late {k.at()};
    const bool repeat {throws(
        [&]
        {
            k.b.fn_value(c.t, c.inc, late);
        })};
    const bool earlier {throws(
        [&]
        {
            k.b.fn_value(c.t, c.inc, early);
        })};
    const bool number {throws(
        [&]
        {
            k.b.fn_value(c.t, third, late);
        })};
    const bool type {throws(
        [&]
        {
            k.b.fn_value(t2, c.inc, late);
        })};
    k.text_checks.push_back(
        [=](const std::string&)
        {
            return !repeat && earlier && number && type
                       ? std::string()
                       : std::string("the seal: repeat ") + (repeat ? "1" : "0") + " earlier " + (earlier ? "1" : "0") +
                             " number " + (number ? "1" : "0") + " type " + (type ? "1" : "0");
        });
    sel_no_range(k);
}

void define_sq_fn_cases()
{
    const auto fn_case = [](const std::string& name, const std::string& what, BinaryOp op, SqStore store, SqProbe probe,
                            bool nullable, bool clause = true)
    {
        lc(name, what,
           [=](Kit& k)
           {
               sq_fn_program(k, op, store, probe, nullable, clause);
               if (clause)
               {
                   sel_has(k, std::string(".v_fn_1_int_x20_x28int_x29 ") + (op == BinaryOp::Eq ? "==" : "!=") + " 1");
               }
           });
    };
    const BinaryOp eq {BinaryOp::Eq};
    const BinaryOp ne {BinaryOp::Ne};
    fn_case("sq_eq", "`box(p)` holds `p->cb == inc`: the `check` after the `unfold` holds, and the `fold` owes it", eq,
            SqStore::Keep, SqProbe::Check, false);
    fn_case("sq_eq_stored_again", "a store of the same function is the clause", eq, SqStore::Inc, SqProbe::Check,
            false);
    fn_case("sq_eq_call", "`== inc` gives a call through the member no test: a number is positive", eq, SqStore::Keep,
            SqProbe::Call, false);
    fn_case("sq_eq_call_type_contract", "the call gives the type's contract, never `inc`'s own", eq, SqStore::Keep,
            SqProbe::CallContract, false);
    fn_case("sq_eq_without_the_clause_check", "without the clause the `check` fails", eq, SqStore::Keep, SqProbe::Check,
            false, false);
    fn_case("sq_eq_without_the_clause_call", "without the clause the call fails", eq, SqStore::Keep, SqProbe::Call,
            false, false);
    fn_case("sq_eq_other_function", "another function of the type at the `fold`: the clause's row", eq, SqStore::Other,
            SqProbe::None, false);
    fn_case("sq_eq_null_stored", "null at the `fold`: the clause's row", eq, SqStore::Null, SqProbe::None, false);
    fn_case("sq_eq_unknown", "a value of which nothing is known at the `fold`: the clause's row", eq, SqStore::Unknown,
            SqProbe::None, false);
    fn_case("sq_eq_guarded", "the same in a nullable `box`", eq, SqStore::Keep, SqProbe::Call, true);
    fn_case("sq_eq_guarded_other_function", "under the guard, another function at the `fold`", eq, SqStore::Other,
            SqProbe::None, true);
    fn_case("sq_eq_vacuity", "`check false` after the `unfold` and at the end of `make` fail", eq, SqStore::Keep,
            SqProbe::Vacuity, false);
    fn_case("sq_ne", "`box(p)` holds `p->cb != inc`: the `check` after the `unfold` holds", ne, SqStore::Keep,
            SqProbe::Check, false);
    fn_case("sq_ne_other_function", "another function folds", ne, SqStore::Other, SqProbe::None, false);
    fn_case("sq_ne_null_stored", "null folds: it is not `inc`", ne, SqStore::Null, SqProbe::None, false);
    fn_case("sq_ne_stored_inc", "`inc` at the `fold`: the clause's row", ne, SqStore::Inc, SqProbe::None, false);
    fn_case("sq_ne_unknown", "a value of which nothing is known may be `inc`: the clause's row", ne, SqStore::Unknown,
            SqProbe::None, false);
    fn_case("sq_ne_call", "`!= inc` does not say the callback is there: the call needs a test", ne, SqStore::Keep,
            SqProbe::Call, false);
    fn_case("sq_ne_without_the_clause", "without the clause the `check` fails", ne, SqStore::Keep, SqProbe::Check,
            false, false);
    fn_case("sq_ne_guarded_stored_inc", "under the guard, `inc` at the `fold`", ne, SqStore::Inc, SqProbe::None, true);
    fn_case("sq_ne_vacuity", "`check false` after the `unfold` and at the end of `make` fail", ne, SqStore::Keep,
            SqProbe::Vacuity, false);
    lc("sq_eq_message", "the `fold` row's text names the designator as written",
       [](Kit& k)
       {
           sq_fn_program(k, BinaryOp::Eq, SqStore::Other, SqProbe::None, false, true, "&inc");
           k.require_map("fold", "folds `box(p)` while `p->cb == &inc` may not hold");
       });
    lc("sq_ne_message", "and of `!=`",
       [](Kit& k)
       {
           sq_fn_program(k, BinaryOp::Ne, SqStore::Inc, SqProbe::None, false);
           k.require_map("fold", "folds `box(p)` while `p->cb != inc` may not hold");
       });
    lc("sq_two_callbacks", "`cb == &inc` and `cb2 != inc` in one predicate",
       [](Kit& k)
       {
           sq_two_program(k, false);
       });
    lc("sq_two_callbacks_second_broken", "`inc` into the second member: its row alone",
       [](Kit& k)
       {
           sq_two_program(k, true);
       });
    lc("sq_eq_named_only", "a function that only a clause names is an implementer, with its branch and its proof",
       [](Kit& k)
       {
           sq_named_only_program(k, false);
       });
    lc("sq_eq_named_only_unsatisfying",
       "and one that does not satisfy the type fails its `function-type` row at the clause",
       [](Kit& k)
       {
           sq_named_only_program(k, true);
       });
    lc("sq_seal", "the seal: a repeated conversion passes, a new number, implementer or earlier site throws",
       [](Kit& k)
       {
           sq_seal_program(k);
       });

    // ---- check_program: a designator that is no converted function of the member's type, and a conversion that came after the dispatcher's body ----
    const auto refused_designator =
        [](const std::string& name, const std::function<const Expr*(Kit&, const SqFns&)>& designator)
    {
        rc(name, "compares the member with something other than a function converted to the member's own type",
           [=](Kit& k)
           {
               const SqFns s {sq_fns(k, false)};
               sq_clause(k, s.P, 0, "cb", BinaryOp::Eq, designator(k, s));
               FnSel::body(k, s.c.t);
           });
    };
    refused_designator("sq_rej_designator_a_bare_number",
                       [](Kit& k, const SqFns& s)
                       {
                           return k.b.int_const(Type::integer(s.c.t->value_type), "99", k.at());
                       });
    refused_designator("sq_rej_designator_the_null_constant",
                       [](Kit& k, const SqFns& s)
                       {
                           return k.b.fn_null(s.c.t, k.at());
                       });
    refused_designator("sq_rej_designator_of_another_type",
                       [](Kit& k, const SqFns& s)
                       {
                           FnType* t2 {FnSel::type(k, "int (int) 2", k.i32, {k.i32})};
                           // `inc`'s number is the same for every type, so only the type of the constant tells them apart
                           const Expr* d {k.b.fn_value(t2, s.c.inc, k.at())};
                           FnSel::body(k, t2);
                           return d;
                       });
    refused_designator("sq_rej_designator_not_a_constant",
                       [](Kit& k, const SqFns& s)
                       {
                           return k.F(s.P, 0);
                       });
    rc("sq_rej_converted_after_the_dispatcher",
       "does not have one branch for each function converted to the type and the trusted call",
       [](Kit& k)
       {
           const SqFns s {sq_fns(k, false)};
           Function* third {sel_inc(k, "third", "1000")};
           FnSel::body(k, s.c.t);
           sq_fn_clause(k, s.P, 0, "cb", BinaryOp::Eq, s.c.t, third);
       });
}

void define_sq_cases()
{
    define_sq_fn_cases();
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
