// (included by selftest.cpp) M4.7 session 8, Part Q (record 0076 item 24, question 740): what a predicate says about a callback.  `sq_*` are the programs, `sq_*_rej_*` check_program's refusals.  (i) the member clause
// `p->cb == NULL`; (ii) `p->cb == f` and `p->cb != f`, with the seal of the function types; (iii) a getter that returns or compares the callback.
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

// ---- (iii) a getter that reads a callback ----

enum class SqClause
{
    None,
    NotNull,
    Null,
    Inc,
    Other // `p->cb == other`
};

// `box(p)` of `sq_fns` with the clause `clause`
SqFns sq_get_box(Kit& k, SqClause clause, bool nullable = false)
{
    const SqFns s {sq_fns(k, nullable)};
    switch (clause)
    {
        case SqClause::None:
            break;
        case SqClause::NotNull:
            sq_clause(k, s.P, 0, "cb", BinaryOp::Ne);
            break;
        case SqClause::Null:
            sq_clause(k, s.P, 0, "cb", BinaryOp::Eq);
            break;
        case SqClause::Inc:
            sq_fn_clause(k, s.P, 0, "cb", BinaryOp::Eq, s.c.t, s.c.inc);
            break;
        case SqClause::Other:
            sq_fn_clause(k, s.P, 0, "cb", BinaryOp::Eq, s.c.t, s.other);
            break;
    }
    return s;
}

// The getter `name` of type `ret` over `box(p)`: `unfolding box(p) in value(p)`; `ens`, when set, is its one `ensures` (of its result)
Function* sq_getter(Kit& k, const SqFns& s, const std::string& name, Type ret,
                    const std::function<const Expr*(Function*)>& value,
                    const std::function<const Expr*(Function*)>& ens = {})
{
    Function* g {k.fn(name, ret, {{"p", s.SP}})};
    g->pure = true;
    k.req(g, pred_inst(k, s.P, k.F(g, 0)));
    if (ens)
    {
        k.ens(g, ens(g));
    }
    g->pure_body = k.b.unfolding(pred_inst(k, s.P, k.F(g, 0)), value(g), name + "(p)", k.at());
    k.done(g);
    return g;
}

// `K *box_cb(struct box *p) { return cerastes_unfolding(box(p), p->cb); }` (`p == NULL ? NULL : p->cb` when `nullable`), `ensures r != NULL` or `r == NULL` when `ens` says so
Function* sq_box_cb(Kit& k, const SqFns& s, BinaryOp ens = BinaryOp::Lt, bool nullable = false,
                    const std::string& name = "box_cb")
{
    std::function<const Expr*(Function*)> e;
    if (ens == BinaryOp::Ne || ens == BinaryOp::Eq)
    {
        e = [&](Function* g)
        {
            const Expr* r {k.R(g)};
            const Expr* n {k.b.fn_null(s.c.t, k.at())};
            return ens == BinaryOp::Eq ? k.eq(r, n) : k.ne(r, n);
        };
    }
    return sq_getter(
        k, s, name, FnSel::ptr(s.c.t),
        [&](Function* g)
        {
            const Expr* cell {k.leaf(k.F(g, 0), 0)};
            return nullable ? k.cond(k.eq(k.F(g, 0), k.nul(s.SP)), k.b.fn_null(s.c.t, k.at()), cell) : cell;
        },
        e);
}

// `g(p)` in a contract of `f` (its formal `arg`), and in a body (the parameter's variable)
const Expr* sq_app(Kit& k, const Function* g, Function* f, int arg = 0)
{
    return k.b.apply(g, {k.F(f, arg)}, g->c_name + "(p)", k.at());
}
const Expr* sq_app_in(Kit& k, const Function* g, Function* f, int arg = 0)
{
    return k.b.apply(g, {k.pn(f->param_var(arg))}, g->c_name + "(p)", k.at());
}

enum class SqGet
{
    Kept,      // `ensures box(p) && box_cb(p) == cerastes_old_value(box_cb(p))`: verifies
    Changed,   // the body stores `other` before the `fold`: that `ensures` fails
    Known,     // `check(box_cb(p) != NULL)` with `box` folded: the getter's `ensures` says the callback is there
    NotKnown,  // without the getter's `ensures` that `check` fails
    AfterCall, // `check false` after the call
    Vacuity,   // `check false` after the `unfold` in `run` and at the end of `make`
    Unguarded // over a nullable `box`, the value reads `p->cb` without the `p == NULL ? NULL : ..`: `null-dereference` in the getter
};

// `run` over `box` with `p->cb != NULL` and `box_cb`
void sq_get_program(Kit& k, SqGet mode, bool nullable = false)
{
    const SqFns s {sq_get_box(k, SqClause::NotNull, nullable)};
    // (under a nullable `box` the getter's `ensures` would not be true: `p == NULL` gives null)
    Function* g {sq_box_cb(k, s, mode == SqGet::NotKnown || nullable ? BinaryOp::Lt : BinaryOp::Ne,
                           nullable && mode != SqGet::Unguarded)};
    if (mode == SqGet::Unguarded)
    {
        k.fail("null-dereference", g->pure_body->b->loc);
    }
    Function* run {k.fn("run", k.vd, {{"p", s.SP}})};
    if (nullable)
    {
        k.req(run, k.ne(k.F(run, 0), k.nul(s.SP)));
    }
    k.req(run, pred_inst(k, s.P, k.F(run, 0)));
    const Expr* before {k.b.old_value(sq_app(k, g, run), "cerastes_old_value(box_cb(p))", k.at())};
    k.ens(run, k.land(pred_inst(k, s.P, k.F(run, 0)), k.eq(sq_app(k, g, run), before)));
    const Var* p {run->param_var(0)};
    std::vector<const Stmt*> in;
    if (mode == SqGet::Known || mode == SqGet::NotKnown)
    {
        const Stmt* c {k.chk(k.ne(sq_app_in(k, g, run), k.b.fn_null(s.c.t, k.at())))};
        if (mode == SqGet::NotKnown)
        {
            k.fail("check", c->loc);
        }
        in.push_back(c);
    }
    in.push_back(k.b.unfold_stmt(pred_inst(k, s.P, k.pn(p)), k.at()));
    if (mode == SqGet::Vacuity)
    {
        const Stmt* c {k.chk(k.no())};
        k.fail("check", c->loc);
        in.push_back(c);
    }
    in.push_back(k.es(sel_through(k, s.c.t, k.leaf(k.pn(p), 0))));
    if (mode == SqGet::AfterCall)
    {
        const Stmt* c {k.chk(k.no())};
        k.fail("check", c->loc);
        in.push_back(c);
    }
    if (mode == SqGet::Changed)
    {
        in.push_back(k.lstore(k.pn(p), 0, FnSel::value(k, s.c.t, s.other)));
    }
    in.push_back(k.b.fold_stmt(pred_inst(k, s.P, k.pn(p)), k.at()));
    run->body = k.blk(in);
    k.done(run);
    if (mode == SqGet::Changed)
    {
        k.fail("postcondition", run->end_loc);
    }
    Function* mk {k.fn("make", k.vd)};
    Var* q {k.local(mk, "q", s.SP)};
    std::vector<const Stmt*> held {
        k.lstore(k.pn(q), 0, FnSel::value(k, s.c.t, s.c.inc)), k.lstore(k.pn(q), 1, k.num(k.i32, "1")),
        k.b.fold_stmt(pred_inst(k, s.P, k.pn(q)), k.at()),     k.es(k.call(run, {k.pn(q)})),
        k.b.unfold_stmt(pred_inst(k, s.P, k.pn(q)), k.at()),   k.es(k.call(s.fr, {k.pn(q)}))};
    mk->body = k.blk({k.decl(q, k.call(s.ma, {})), k.iff(k.ne(k.pn(q), k.nul(s.SP)), k.blk(held))});
    k.done(mk);
    FnSel::body(k, s.c.t);
    sel_no_range(k);
}

// `struct box *p` held folded: `requires box(p) && box_cb(p) == inc` (the clause of `box` says nothing), `run` unfolds, calls and folds, and `box_cb(p) == inc` comes back.  `other`: the body stores
// `other` before the `fold`
void sq_get_equals_program(Kit& k, bool other)
{
    const SqFns s {sq_get_box(k, SqClause::None)};
    Function* g {sq_box_cb(k, s)};
    Function* run {k.fn("run", k.vd, {{"p", s.SP}})};
    const auto is_inc = [&]()
    {
        return k.eq(sq_app(k, g, run), k.b.fn_value(s.c.t, s.c.inc, k.at()));
    };
    k.req(run, k.land(pred_inst(k, s.P, k.F(run, 0)), is_inc()));
    k.ens(run, k.land(pred_inst(k, s.P, k.F(run, 0)), is_inc()));
    const Var* p {run->param_var(0)};
    std::vector<const Stmt*> in {k.b.unfold_stmt(pred_inst(k, s.P, k.pn(p)), k.at()),
                                 k.es(sel_through(k, s.c.t, k.leaf(k.pn(p), 0)))};
    if (other)
    {
        in.push_back(k.lstore(k.pn(p), 0, FnSel::value(k, s.c.t, s.other)));
    }
    in.push_back(k.b.fold_stmt(pred_inst(k, s.P, k.pn(p)), k.at()));
    run->body = k.blk(in);
    k.done(run);
    if (other)
    {
        k.fail("postcondition", run->end_loc);
    }
    FnSel::body(k, s.c.t);
    sel_no_range(k);
}

// The function that returns the callback (item 11): `K *get(struct box *p) requires box(p) ensures box(p) && r == box_cb(p) { unfold box(p); K *v = p->cb; fold box(p); return v; }` (`other`: `return
// other;`), and a caller: `void use(struct box *p) requires box(p) ensures box(p) { K *v = get(p); check(v == box_cb(p)); check(v != NULL); v(1); }`
void sq_get_result_program(Kit& k, bool other)
{
    const SqFns s {sq_get_box(k, SqClause::NotNull)};
    Function* g {sq_box_cb(k, s, BinaryOp::Ne)};
    Function* get {k.fn("get", FnSel::ptr(s.c.t), {{"p", s.SP}})};
    k.req(get, pred_inst(k, s.P, k.F(get, 0)));
    k.ens(get, k.land(pred_inst(k, s.P, k.F(get, 0)), k.eq(k.R(get), sq_app(k, g, get))));
    const Var* p {get->param_var(0)};
    Var* v {k.local(get, "v", FnSel::ptr(s.c.t))};
    const Stmt* ret {k.ret(other ? FnSel::value(k, s.c.t, s.other) : k.v(v))};
    get->body = k.blk({k.b.unfold_stmt(pred_inst(k, s.P, k.pn(p)), k.at()), k.decl(v, k.leaf(k.pn(p), 0)),
                       k.b.fold_stmt(pred_inst(k, s.P, k.pn(p)), k.at()), ret});
    k.done(get);
    if (other)
    {
        k.fail("postcondition", ret->loc);
    }
    Function* use {k.fn("use", k.vd, {{"p", s.SP}})};
    k.req(use, pred_inst(k, s.P, k.F(use, 0)));
    k.ens(use, pred_inst(k, s.P, k.F(use, 0)));
    Var* w {k.local(use, "w", FnSel::ptr(s.c.t))};
    use->body = k.blk({k.decl(w, k.call(get, {k.pv(use, 0)})), k.chk(k.eq(k.v(w), sq_app_in(k, g, use))),
                       k.chk(k.ne(k.v(w), k.b.fn_null(s.c.t, k.at()))), k.es(sel_through(k, s.c.t, k.v(w)))});
    k.done(use);
    FnSel::body(k, s.c.t);
    sel_no_range(k);
}

// Two holders: `requires box(p) && box(q) && box_cb(p) == box_cb(q)`, `check(box_cb(p) == box_cb(q))`; `wrong`: `check(box_cb(p) != box_cb(q))`
void sq_get_two_holders_program(Kit& k, bool wrong)
{
    const SqFns s {sq_get_box(k, SqClause::None)};
    Function* g {sq_box_cb(k, s)};
    Function* run {k.fn("run", k.vd, {{"p", s.SP}, {"q", s.SP}})};
    const auto same = [&]()
    {
        return k.eq(sq_app(k, g, run, 0), sq_app(k, g, run, 1));
    };
    k.req(run, pred_inst(k, s.P, k.F(run, 0)));
    k.req(run, pred_inst(k, s.P, k.F(run, 1)));
    k.req(run, same());
    k.ens(run, pred_inst(k, s.P, k.F(run, 0)));
    k.ens(run, pred_inst(k, s.P, k.F(run, 1)));
    const Stmt* c {k.chk(wrong ? k.ne(sq_app_in(k, g, run, 0), sq_app_in(k, g, run, 1))
                               : k.eq(sq_app_in(k, g, run, 0), sq_app_in(k, g, run, 1)))};
    if (wrong)
    {
        k.fail("check", c->loc);
    }
    run->body = k.blk({c});
    k.done(run);
    FnSel::body(k, s.c.t);
    sel_no_range(k);
}

// A getter that compares: `int box_is_inc(struct box *p) { return cerastes_unfolding(box(p), p->cb == inc ? 1 : 0); }` over a `box` whose clause says `p->cb == inc` or `p->cb == other`:
// after `unfold box(p); fold box(p);`, `check(box_is_inc(p) == 1)` holds for the first
void sq_get_compare_program(Kit& k, SqClause clause)
{
    const SqFns s {sq_get_box(k, clause)};
    Function* g {sq_getter(k, s, "box_is_inc", k.i32,
                           [&](Function* f)
                           {
                               return k.cond(k.eq(k.leaf(k.F(f, 0), 0), k.b.fn_value(s.c.t, s.c.inc, k.at())),
                                             k.num(k.i32, "1"), k.num(k.i32, "0"));
                           })};
    Function* run {k.fn("run", k.vd, {{"p", s.SP}})};
    k.req(run, pred_inst(k, s.P, k.F(run, 0)));
    k.ens(run, pred_inst(k, s.P, k.F(run, 0)));
    // (the value is known after an `unfold` and a `fold`: the snapshot holds what the clause says)
    const Var* p {run->param_var(0)};
    const Stmt* c {k.chk(k.eq(sq_app_in(k, g, run), k.num(k.i32, "1")))};
    if (clause != SqClause::Inc)
    {
        k.fail("check", c->loc);
    }
    run->body = k.blk(
        {k.b.unfold_stmt(pred_inst(k, s.P, k.pn(p)), k.at()), k.b.fold_stmt(pred_inst(k, s.P, k.pn(p)), k.at()), c});
    k.done(run);
    FnSel::body(k, s.c.t);
    sel_no_range(k);
}

// The bool getter `box_cb_ok(p)` (`p->cb != NULL`), over a nullable `box` when `nullable` (`p != NULL && p->cb != NULL`)
void sq_get_bool_program(Kit& k, bool clause, bool nullable)
{
    const SqFns s {sq_get_box(k, clause ? SqClause::NotNull : SqClause::None, nullable)};
    Function* g {sq_getter(k, s, "box_cb_ok", k.bl,
                           [&](Function* f)
                           {
                               const Expr* there {k.ne(k.leaf(k.F(f, 0), 0), k.b.fn_null(s.c.t, k.at()))};
                               return nullable ? k.land(k.ne(k.F(f, 0), k.nul(s.SP)), there) : there;
                           })};
    Function* run {k.fn("run", k.vd, {{"p", s.SP}})};
    if (nullable)
    {
        k.req(run, k.ne(k.F(run, 0), k.nul(s.SP)));
    }
    k.req(run, k.land(pred_inst(k, s.P, k.F(run, 0)), sq_app(k, g, run)));
    k.ens(run, pred_inst(k, s.P, k.F(run, 0)));
    const Var* p {run->param_var(0)};
    const Expr* call {sel_through(k, s.c.t, k.leaf(k.pn(p), 0))};
    run->body = k.blk({k.b.unfold_stmt(pred_inst(k, s.P, k.pn(p)), k.at()), k.es(call),
                       k.b.fold_stmt(pred_inst(k, s.P, k.pn(p)), k.at())});
    k.done(run);
    FnSel::body(k, s.c.t);
    sel_no_range(k);
}

// The getter's `ensures` with a predicate whose clause does or does not give it: `ens` `!=` or `==`
void sq_get_ensures_program(Kit& k, SqClause clause, BinaryOp ens)
{
    const SqFns s {sq_get_box(k, clause)};
    Function* g {sq_box_cb(k, s, ens)};
    Function* run {k.fn("run", k.vd, {{"p", s.SP}})};
    k.req(run, pred_inst(k, s.P, k.F(run, 0)));
    k.ens(run, pred_inst(k, s.P, k.F(run, 0)));
    const Expr* app {sq_app_in(k, g, run)};
    const Stmt* c {
        k.chk(ens == BinaryOp::Ne ? k.ne(app, k.b.fn_null(s.c.t, k.at())) : k.eq(app, k.b.fn_null(s.c.t, k.at())))};
    run->body = k.blk({c});
    k.done(run);
    const bool proved {(ens == BinaryOp::Ne && (clause == SqClause::NotNull || clause == SqClause::Inc)) ||
                       (ens == BinaryOp::Eq && clause == SqClause::Null)};
    if (!proved)
    {
        k.fail("postcondition", g->pure_body->loc);
    }
    FnSel::body(k, s.c.t);
    sel_no_range(k);
}

// A loop whose invariant holds `box(p) && box_cb(p) == inc`
void sq_get_loop_program(Kit& k, bool wrong)
{
    const SqFns s {sq_get_box(k, SqClause::None)};
    Function* g {sq_box_cb(k, s)};
    Function* run {k.fn("run", k.vd, {{"p", s.SP}})};
    const auto is = [&](const Function* f, bool body)
    {
        return k.eq(body ? sq_app_in(k, g, run) : sq_app(k, g, run), k.b.fn_value(s.c.t, f, k.at()));
    };
    k.req(run, k.land(pred_inst(k, s.P, k.F(run, 0)), is(s.c.inc, false)));
    k.ens(run, pred_inst(k, s.P, k.F(run, 0)));
    Var* i {k.local(run, "i", k.i32)};
    const Clause inv {k.land(k.land(k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3"))),
                                    pred_inst(k, s.P, k.pn(run->param_var(0)))),
                             is(wrong ? s.other : s.c.inc, true)),
                      k.at()};
    const Stmt* loop {k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {inv}, {Clause {k.sub(k.num(k.i32, "3"), k.v(i)), k.at()}},
                            k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))};
    if (wrong)
    {
        k.fail("invariant-entry", inv.loc);
    }
    run->body = k.blk({k.decl(i, k.num(k.i32, "0")), loop, k.chk(is(s.c.inc, true))});
    k.done(run);
    FnSel::body(k, s.c.t);
    sel_no_range(k);
}

// The refusals of check_program for item 24 (iii): each program is a getter or a function over `box` with the one defect
void sq_refused(const std::string& name, const std::string& must, const std::function<void(Kit&, const SqFns&)>& make)
{
    rc(name, must,
       [=](Kit& k)
       {
           const SqFns s {sq_get_box(k, SqClause::NotNull)};
           make(k, s);
           FnSel::body(k, s.c.t);
       });
}

void define_sq_getter_refusals()
{
    const std::string value {"that is no member of the object its instance names, null or `?:` of these"};
    const std::string compares {
        "compares a pointer to a function other than a member of the object its instance names"};
    sq_refused("sq_rej_get_value_is_a_function", value,
               [](Kit& k, const SqFns& s)
               {
                   sq_getter(k, s, "box_cb", FnSel::ptr(s.c.t),
                             [&](Function*)
                             {
                                 return k.b.fn_value(s.c.t, s.c.inc, k.at());
                             });
               });
    sq_refused("sq_rej_get_value_is_another_getters", value,
               [](Kit& k, const SqFns& s)
               {
                   const Function* g {sq_box_cb(k, s)};
                   sq_getter(k, s, "box_cb2", FnSel::ptr(s.c.t),
                             [&](Function* f)
                             {
                                 return sq_app(k, g, f);
                             });
               });
    sq_refused("sq_rej_get_compares_two_members", compares,
               [](Kit& k, const SqFns& s)
               {
                   sq_getter(k, s, "box_same", k.bl,
                             [&](Function* f)
                             {
                                 return k.eq(k.leaf(k.F(f, 0), 0), k.leaf(k.F(f, 0), 0));
                             });
               });
    sq_refused("sq_rej_get_bare_condition", "a getter reads a pointer to a function other than in a comparison",
               [](Kit& k, const SqFns& s)
               {
                   sq_getter(k, s, "box_has", k.i32,
                             [&](Function* f)
                             {
                                 return k.cond(k.b.to_bool(k.leaf(k.F(f, 0), 0), k.at()), k.num(k.i32, "1"),
                                               k.num(k.i32, "0"));
                             });
               });
    sq_refused("sq_rej_get_ensures_a_function",
               "in a measure, a constant, an initializer of static storage or a specification function",
               [](Kit& k, const SqFns& s)
               {
                   sq_getter(
                       k, s, "box_cb", FnSel::ptr(s.c.t),
                       [&](Function* f)
                       {
                           return k.leaf(k.F(f, 0), 0);
                       },
                       [&](Function* f)
                       {
                           return k.eq(k.R(f), k.b.fn_value(s.c.t, s.c.inc, k.at()));
                       });
               });
    const auto in_run = [](Kit& k, const SqFns& s, const std::function<void(Function*, const Function*)>& body)
    {
        const Function* g {sq_box_cb(k, s)};
        Function* run {k.fn("run", k.vd, {{"p", s.SP}})};
        k.req(run, pred_inst(k, s.P, k.F(run, 0)));
        k.ens(run, pred_inst(k, s.P, k.F(run, 0)));
        body(run, g);
        k.done(run);
    };
    sq_refused("sq_rej_get_bare_check", "compared with nothing",
               [=](Kit& k, const SqFns& s)
               {
                   in_run(k, s,
                          [&](Function* run, const Function* g)
                          {
                              run->body = k.blk({k.chk(sq_app_in(k, g, run))});
                          });
               });
    sq_refused("sq_rej_get_argument", "the value of a getter of a pointer to a function other than as an operand",
               [=](Kit& k, const SqFns& s)
               {
                   Function* sink {k.fn("sink", k.vd, {{"f", FnSel::ptr(s.c.t)}})};
                   sink->body = k.blk({});
                   k.done(sink);
                   in_run(k, s,
                          [&](Function* run, const Function* g)
                          {
                              run->body = k.blk({k.es(k.call(sink, {sq_app_in(k, g, run)}))});
                          });
               });
    sq_refused("sq_rej_get_ghost", "ghost code holds the value of a getter",
               [=](Kit& k, const SqFns& s)
               {
                   in_run(k, s,
                          [&](Function* run, const Function* g)
                          {
                              Var* b {k.local(run, "b", k.bl)};
                              b->ghost = true;
                              run->body = k.blk(
                                  {k.b.ghost_decl(b, k.ne(sq_app_in(k, g, run), k.b.fn_null(s.c.t, k.at())), k.at())});
                          });
               });
    sq_refused("sq_rej_get_lemma_contract",
               "in a measure, a constant, an initializer of static storage or a specification function",
               [](Kit& k, const SqFns& s)
               {
                   const Function* g {sq_box_cb(k, s)};
                   Function* lem {k.fn("lem", k.vd, {{"p", s.SP}})};
                   lem->lemma = true;
                   k.req(lem, pred_inst(k, s.P, k.F(lem, 0)));
                   k.req(lem, k.ne(sq_app(k, g, lem), k.b.fn_null(s.c.t, k.at())));
                   lem->body = k.blk({});
                   k.done(lem);
               });
    sq_refused("sq_rej_get_no_body", "that is not the application of a getter of that type",
               [](Kit& k, const SqFns& s)
               {
                   const Function* g {sq_box_cb(k, s)};
                   Function* ext {k.fn("ext", k.vd, {{"p", s.SP}})};
                   ext->trusted_reason = "external";
                   k.req(ext, pred_inst(k, s.P, k.F(ext, 0)));
                   k.req(ext, k.ne(sq_app(k, g, ext), k.b.fn_null(s.c.t, k.at())));
                   k.done(ext);
               });
    sq_refused("sq_rej_get_pure_not_a_getter", "which a specification function or a function type cannot return",
               [](Kit& k, const SqFns& s)
               {
                   Function* g {k.fn("pick", FnSel::ptr(s.c.t), {{"x", k.i32}})};
                   g->pure = true;
                   g->pure_body = k.b.fn_null(s.c.t, k.at());
                   k.done(g);
               });
    sq_refused("sq_rej_get_value_of_another_type", value,
               [](Kit& k, const SqFns& s)
               {
                   FnType* t2 {FnSel::type(k, "int (int) 2", k.i32, {k.i32})};
                   sq_getter(k, s, "box_cb", FnSel::ptr(t2),
                             [&](Function* f)
                             {
                                 return k.leaf(k.F(f, 0), 0);
                             });
               });
    sq_refused("sq_rej_get_direct_form",
               "in a measure, a constant, an initializer of static storage or a specification function",
               [](Kit& k, const SqFns& s)
               {
                   Function* g {sq_box_cb(k, s)};
                   g->direct_form = true;
               });
    sq_refused("sq_rej_get_pure_contract",
               "in a measure, a constant, an initializer of static storage or a specification function",
               [](Kit& k, const SqFns& s)
               {
                   const Function* g {sq_box_cb(k, s)};
                   Function* h {k.fn("h", k.i32, {{"p", s.SP}})};
                   h->pure = true;
                   k.req(h, pred_inst(k, s.P, k.F(h, 0)));
                   k.req(h, k.ne(sq_app(k, g, h), k.b.fn_null(s.c.t, k.at())));
                   h->pure_body = k.b.unfolding(pred_inst(k, s.P, k.F(h, 0)), k.num(k.i32, "1"), "h(p)", k.at());
                   k.done(h);
               });
    sq_refused("sq_rej_get_value_clause", "compares a pointer to a function (record 0076 item 24)",
               [](Kit& k, const SqFns& s)
               {
                   const Function* g {sq_box_cb(k, s)};
                   Function* Q {pred_make(k, "outer", s.SP)};
                   predbody_nest(Q, s.P, 1);
                   PredicateBody::ValueClause vc;
                   vc.op = BinaryOp::Ne;
                   vc.lhs = k.b.apply(g, {k.leaf(k.F(Q, 0), 1)}, "box_cb(p)", k.at());
                   vc.rhs = k.b.fn_null(s.c.t, k.at());
                   vc.loc = k.at();
                   vc.text = "box_cb(p) != NULL";
                   Q->pbody.clauses.push_back(vc);
               });
}

void define_sq_getter_cases()
{
    const auto get = [](const std::string& name, const std::string& what, SqGet mode, bool nullable = false)
    {
        lc(name, what,
           [=](Kit& k)
           {
               sq_get_program(k, mode, nullable);
               sel_has(k, "function pg_box_cb__");
           });
    };
    get("sq_get_kept", "`box_cb(p)` is what `p->cb` holds: it comes back across `unfold`, a call and `fold`",
        SqGet::Kept);
    get("sq_get_changed", "a store of another function before the `fold` changes `box_cb(p)`", SqGet::Changed);
    get("sq_get_known",
        "the getter's `ensures r != NULL` tells a caller with a folded `box` that the callback is there", SqGet::Known);
    get("sq_get_not_known", "without that `ensures` the caller does not know", SqGet::NotKnown);
    get("sq_get_after_call", "`check false` after the call fails", SqGet::AfterCall);
    get("sq_get_vacuity", "`check false` after the `unfold` fails", SqGet::Vacuity);
    get("sq_get_nullable_box", "over a nullable `box`: `p == NULL ? NULL : p->cb`", SqGet::Kept, true);
    get("sq_get_nullable_unguarded", "without the guard the value reads a member of no object", SqGet::Unguarded, true);
    lc("sq_get_equals", "`requires box(p) && box_cb(p) == inc` and it comes back",
       [](Kit& k)
       {
           sq_get_equals_program(k, false);
       });
    lc("sq_get_equals_changed", "with `other` stored it does not",
       [](Kit& k)
       {
           sq_get_equals_program(k, true);
       });
    lc("sq_get_result",
       "`ensures r == box_cb(p)` of the function that returns the callback, and its caller calls through",
       [](Kit& k)
       {
           sq_get_result_program(k, false);
       });
    lc("sq_get_result_wrong", "returning another function breaks it",
       [](Kit& k)
       {
           sq_get_result_program(k, true);
       });
    lc("sq_get_two_holders", "two holders with one callback: `box_cb(p) == box_cb(q)`",
       [](Kit& k)
       {
           sq_get_two_holders_program(k, false);
       });
    lc("sq_get_two_holders_wrong", "and the `!=` of them fails",
       [](Kit& k)
       {
           sq_get_two_holders_program(k, true);
       });
    lc("sq_get_compare", "a getter `p->cb == inc ? 1 : 0` over a `box` that holds `p->cb == inc`",
       [](Kit& k)
       {
           sq_get_compare_program(k, SqClause::Inc);
       });
    lc("sq_get_compare_other", "over one that holds `p->cb == other` it is not 1",
       [](Kit& k)
       {
           sq_get_compare_program(k, SqClause::Other);
       });
    lc("sq_get_bool", "a `bool` getter `p->cb != NULL` in a `requires`, and the call follows",
       [](Kit& k)
       {
           sq_get_bool_program(k, true, false);
       });
    lc("sq_get_bool_no_clause", "the same without a clause: the getter's value is the `requires`'s",
       [](Kit& k)
       {
           sq_get_bool_program(k, false, false);
       });
    lc("sq_get_bool_nullable", "over a nullable `box`",
       [](Kit& k)
       {
           sq_get_bool_program(k, false, true);
       });
    const auto ens = [](const std::string& name, const std::string& what, SqClause clause, BinaryOp op)
    {
        lc(name, what,
           [=](Kit& k)
           {
               sq_get_ensures_program(k, clause, op);
           });
    };
    ens("sq_get_ensures_not_null", "`ensures r != NULL` over `p->cb != NULL`", SqClause::NotNull, BinaryOp::Ne);
    ens("sq_get_ensures_inc", "`ensures r != NULL` over `p->cb == inc`", SqClause::Inc, BinaryOp::Ne);
    ens("sq_get_ensures_null", "`ensures r == NULL` over `p->cb == NULL`", SqClause::Null, BinaryOp::Eq);
    ens("sq_get_ensures_without_the_clause", "`ensures r != NULL` without the clause: `postcondition`", SqClause::None,
        BinaryOp::Ne);
    ens("sq_get_ensures_null_over_not_null", "`ensures r == NULL` over `p->cb != NULL`: `postcondition`",
        SqClause::NotNull, BinaryOp::Eq);
    lc("sq_get_loop", "a loop invariant `box(p) && box_cb(p) == inc`",
       [](Kit& k)
       {
           sq_get_loop_program(k, false);
       });
    lc("sq_get_loop_wrong", "and `== other` is false at its entry",
       [](Kit& k)
       {
           sq_get_loop_program(k, true);
       });
    define_sq_getter_refusals();
}

void define_sq_cases()
{
    define_sq_getter_cases();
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
