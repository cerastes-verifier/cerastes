// (included by selftest.cpp) S15 session 4, record 0078 item 12 (Part S): `cerastes_string(r)` on a result that points into a string argument.  Cases `str_result_*`: the accepted shapes (each
// verifies), the row of each rule and the twin that notices its loss, the tied call's rows and its vacuity twin; `str_result_rej_*`: the rules of `check_program` (`result_string_rules`).
namespace {

// The spellings of one `ensures` of `const char *find(const char *s)`
enum class StrResult
{
    Guarded,    // `string(s) && (r == NULL || (s <= r && r <= s + strlen(s) && string(r) && strlen(r) <= strlen(s)))`
    Plain,      // no guard, the spellings `r >= s`, `s + strlen(s) > r`
    Zero,       // the guarded chain with `strlen(r) == 0` in place of the last conjunct
    NoOrder,    // the guarded chain without the two orderings
    Behind,     // the orderings behind the atom
    OtherGuard, // `r != NULL` in front of the chain's `||` (no null test)
    TwoStrings, // the result ordered into two parameters' strings
    NoPartner,  // the `ensures` without the atom on `s`
    RestAsBool, // `cerastes_strlen(r)` under `!`
    RestBefore, // `cerastes_strlen(r)` before the atom
    Twice,      // the atom twice
    Pure,       // in a `pure` function
    InRequires  // in a `requires`
};

struct StrResultKit
{
    static Type chars(Kit& k)
    {
        return k.ptr(k.i8);
    }
    static const Expr* param(Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    }
    static const Expr* result(Kit& k, Function* f)
    {
        return k.b.text(k.R(f), "r");
    }
    static const Expr* len(Kit& k, Function* f, int i)
    {
        return k.b.str_len(param(k, f, i), k.u64, k.at());
    }
    static const Expr* atom(Kit& k, Function* f, int i, int amount)
    {
        return k.b.string_atom(AtomKind::ReadsRange, param(k, f, i), k.u64, amount, k.at());
    }

    // `const char *find(const char *s)`, declared elsewhere, its `ensures` in the spelling `mode`
    static Function* find(Kit& k, StrResult mode)
    {
        const Type cp {chars(k)};
        std::vector<Kit::P> ps {{"s", cp}};
        if (mode == StrResult::TwoStrings)
        {
            ps.push_back({"t", cp});
        }
        Function* f {k.fn("find", cp, ps)};
        auto at_end = [&](int i)
        {
            return k.b.elem_addr(param(k, f, i), len(k, f, i), k.at(), ElemForm::Add);
        };
        const bool two {mode == StrResult::TwoStrings};
        k.req(f, two ? k.land(atom(k, f, 0, 0), atom(k, f, 1, 1)) : atom(k, f, 0, 0));
        const Expr* sr {k.le(param(k, f, 0), result(k, f))};
        const Expr* re {k.le(result(k, f), at_end(0))};
        if (mode == StrResult::Plain)
        {
            sr = k.ge(result(k, f), param(k, f, 0));
            re = k.gt(at_end(0), result(k, f));
        }
        const Expr* res {k.b.str_result(result(k, f), param(k, f, 0), k.at())};
        const Expr* rest {k.b.str_rest(result(k, f), param(k, f, 0), k.u64, k.at())};
        const Expr* fact {mode == StrResult::Zero ? k.eq(rest, k.num(k.u64, "0")) : k.le(rest, len(k, f, 0))};
        const Expr* chain {k.land(k.land(sr, re), k.land(res, fact))};
        if (mode == StrResult::NoOrder)
        {
            chain = k.land(res, fact);
        }
        if (mode == StrResult::Behind)
        {
            chain = k.land(res, k.land(sr, re));
        }
        if (mode == StrResult::RestAsBool)
        {
            chain = k.land(k.land(sr, re),
                           k.land(res, k.lnot(k.tb(k.b.str_rest(result(k, f), param(k, f, 0), k.u64, k.at())))));
        }
        if (mode == StrResult::RestBefore)
        {
            chain = k.land(k.land(sr, re), k.land(fact, res));
        }
        if (mode == StrResult::Twice)
        {
            chain = k.land(chain, k.b.str_result(result(k, f), param(k, f, 0), k.at()));
        }
        if (two)
        {
            chain = k.land(
                k.land(k.land(sr, re), k.land(k.le(param(k, f, 1), result(k, f)), k.le(result(k, f), at_end(1)))), res);
        }
        const Expr* guard {mode == StrResult::OtherGuard ? k.ne(result(k, f), k.nul(cp))
                                                         : k.eq(result(k, f), k.nul(cp))};
        const Expr* body {mode == StrResult::Plain ? chain : k.lor(guard, chain)};
        if (mode == StrResult::InRequires)
        {
            k.req(f, k.b.str_result(result(k, f), param(k, f, 0), k.at()));
            k.done(f);
            return f;
        }
        if (mode != StrResult::NoPartner)
        {
            k.ens(f, two ? k.land(k.land(atom(k, f, 0, 0), atom(k, f, 1, 1)), body) : k.land(atom(k, f, 0, 0), body));
        }
        else
        {
            k.ens(f, body);
        }
        if (mode == StrResult::Pure)
        {
            f->pure = true;
            f->pure_body = k.nul(cp);
        }
        else
        {
            k.trusted(f);
        }
        k.done(f);
        return f;
    }

    // `const char *self(const char *s)`, with a body `return s;`: `s <= r && r <= s + strlen(s) && string(r) && strlen(r) + <add> == strlen(s)`
    static void self(Kit& k, const char* add, SrcLoc* at)
    {
        const Type cp {chars(k)};
        Function* f {k.fn("self", cp, {{"s", cp}})};
        k.req(f, atom(k, f, 0, 0));
        const Expr* end {k.b.elem_addr(param(k, f, 0), len(k, f, 0), k.at(), ElemForm::Add)};
        const Expr* rest {k.b.str_rest(result(k, f), param(k, f, 0), k.u64, k.at())};
        k.ens(f, k.land(atom(k, f, 0, 0), k.land(k.land(k.le(param(k, f, 0), result(k, f)), k.le(result(k, f), end)),
                                                 k.land(k.b.str_result(result(k, f), param(k, f, 0), k.at()),
                                                        k.eq(k.add(rest, k.num(k.u64, add)), len(k, f, 0))))));
        const Stmt* ret {k.ret(k.pv(f, 0))};
        *at = ret->loc;
        f->body = k.blk({ret});
        k.done(f);
    }

    // `void use(const char *s) requires string(s) ensures string(s) { const char *r = find(s); if (r != NULL) { check(*r == 0); } }` with `find` in the spelling `mode`
    static void use(Kit& k, StrResult mode, SrcLoc* at)
    {
        const Type cp {chars(k)};
        Function* g {find(k, mode)};
        Function* f {k.fn("use", k.vd, {{"s", cp}})};
        k.req(f, atom(k, f, 0, 0));
        k.ens(f, atom(k, f, 0, 0));
        const Var* r {k.local(f, "r", cp)};
        const Expr* c {k.b.call(g, {k.pv(f, 0)}, k.at(), {StrArg {0, StrRoot::OwnParam, param(k, f, 0)}})};
        const Stmt* chk {k.chk(k.eq(k.deref(k.pn(r)), k.num(k.i8, "0")))};
        *at = chk->loc;
        f->body = k.blk({k.decl(r, c), k.iff(k.ne(k.pn(r), k.nul(cp)), k.blk({chk}))});
        k.done(f);
    }

    // `size_t len(const char *p) requires string(p) ensures r == strlen(p) && string(p)`, declared elsewhere, then
    // `void use(const char *s) requires string(s) { r = find(s); if (r != NULL) { n = len(r); check(n == <value>); } }`: the tie (`r`'s root is `s`'s) with `find` ensuring `strlen(r) == 0`;
    // `vacuous`: a `check(false)` after the tied call
    static void tied(Kit& k, const char* value, bool vacuous, SrcLoc* at)
    {
        const Type cp {chars(k)};
        Function* l {k.fn("len", k.u64, {{"p", cp}})};
        k.req(l, atom(k, l, 0, 0));
        k.ens(l, k.land(atom(k, l, 0, 0), k.eq(k.R(l), len(k, l, 0))));
        k.trusted(l);
        k.done(l);
        Function* g {find(k, StrResult::Zero)};
        Function* f {k.fn("use", k.vd, {{"s", cp}})};
        k.req(f, atom(k, f, 0, 0));
        k.ens(f, atom(k, f, 0, 0));
        const Var* r {k.local(f, "r", cp)};
        const Var* n {k.local(f, "n", k.u64)};
        const Expr* c {k.b.call(g, {k.pv(f, 0)}, k.at(), {StrArg {0, StrRoot::OwnParam, param(k, f, 0)}})};
        const Expr* tied_call {k.b.call(l, {k.pn(r)}, k.at(), {StrArg {0, StrRoot::OwnParam, param(k, f, 0)}})};
        const Stmt* last {vacuous ? k.chk(k.no()) : k.chk(k.eq(k.v(n), k.num(k.u64, value)))};
        *at = last->loc;
        f->body = k.blk({k.decl(r, c), k.iff(k.ne(k.pn(r), k.nul(cp)), k.blk({k.decl(n, tied_call), last}))});
        k.done(f);
    }
};

void define_s15s4_str_cases()
{
    lc("str_result_guarded", "record 0078 item 12: `cerastes_string(r)` under `r == NULL ||`: a claim of nothing",
       [](Kit& k)
       {
           StrResultKit::find(k, StrResult::Guarded);
       });
    lc("str_result_plain_spellings", "item 12: no guard, the orderings as `r >= s` and `s + strlen(s) > r`",
       [](Kit& k)
       {
           StrResultKit::find(k, StrResult::Plain);
       });
    lc("str_result_body", "item 12: a body returns the string itself: `strlen(r)` is `strlen(s)`",
       [](Kit& k)
       {
           SrcLoc at;
           StrResultKit::self(k, "0", &at);
           pb_has(k, "(sl_s__0 - (offset_of(res) - offset_of(p_s__0)))", 1U, 100U);
       });
    lc("str_result_body_wrong_length", "the twin: `strlen(r) + 1 == strlen(s)` of the string itself",
       [](Kit& k)
       {
           SrcLoc at;
           StrResultKit::self(k, "1", &at);
           k.fail("postcondition", at);
       });
    lc("str_result_use", "item 12: at a call, `strlen(r) == 0` places the result on the terminator",
       [](Kit& k)
       {
           SrcLoc at;
           StrResultKit::use(k, StrResult::Zero, &at);
       });
    lc("str_result_use_no_zero", "the twin: `strlen(r) <= strlen(s)` does not place the result on the terminator",
       [](Kit& k)
       {
           SrcLoc at;
           StrResultKit::use(k, StrResult::Guarded, &at);
           k.fail("check", at);
       });
    lc("str_result_tied", "item 12: the result as a string argument of the caller, its root `s`'s",
       [](Kit& k)
       {
           SrcLoc at;
           StrResultKit::tied(k, "0", false, &at);
           pb_has(k, "t__6 := v_r__1", 1U, 1U);
       });
    lc("str_result_tied_wrong", "the twin: the length of a result on the terminator is not 1",
       [](Kit& k)
       {
           SrcLoc at;
           StrResultKit::tied(k, "1", false, &at);
           k.fail("check", at);
       });
    lc("str_result_tied_vacuity", "`check(false)` after the tied call fails: the call assumes nothing false",
       [](Kit& k)
       {
           SrcLoc at;
           StrResultKit::tied(k, "0", true, &at);
           k.fail("check", at);
       });

    auto reject = [](const char* name, const char* must, StrResult mode)
    {
        rc(name, must,
           [mode](Kit& k)
           {
               StrResultKit::find(k, mode);
           });
    };
    reject("str_result_rej_no_order", "without `s <= r`", StrResult::NoOrder);
    reject("str_result_rej_order_behind", "without `s <= r`", StrResult::Behind);
    reject("str_result_rej_other_guard", "outside the positions", StrResult::OtherGuard);
    reject("str_result_rej_two_strings", "ordered into two strings", StrResult::TwoStrings);
    reject("str_result_rej_no_partner", "does not stand in the `requires`", StrResult::NoPartner);
    reject("str_result_rej_rest_as_bool", "outside the positions", StrResult::RestAsBool);
    reject("str_result_rej_rest_before", "outside the positions", StrResult::RestBefore);
    reject("str_result_rej_twice", "a second result's string", StrResult::Twice);
    reject("str_result_rej_pure", "in a `pure` function", StrResult::Pure);
    reject("str_result_rej_in_requires", "outside the positions", StrResult::InRequires);
    // a node no contract holds: in a `check` of a body
    rc("str_result_rej_in_check", "outside a contract",
       [](Kit& k)
       {
           const Type cp {StrResultKit::chars(k)};
           Function* f {k.fn("f", cp, {{"s", cp}})};
           f->body = k.blk({k.chk(k.b.str_result(k.R(f), k.F(f, 0), k.at())), k.ret(k.nul(cp))});
           k.done(f);
       });
}

} // namespace
