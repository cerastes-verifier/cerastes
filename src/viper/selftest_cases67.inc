// (included by selftest.cpp) M4.6 session 3, question 597 (record 0075 item 14, "The negated quantifier, as designed"): `L || !cerastes_forall(...)` as the whole `ensures` clause of a read `pure`
// function (no predicate, no getter).  Cases `negq_*` (lowering: each verifies, its twin fails at the one row), `negq_rej_*` (the rules of `check_program`) and `negq_raw_*` (the lowering's backstop; the
// design is build/m4.6/s3/part-q-vir.md).  The functions are `all_zero(a, i, n)` over `zero_from(k, a, i, n) = !(i <= k && k < n) || a[k] == 0` (one read class) and `all_same(a, b, i, n)` over
// `same_from(k, a, b, i, n) = !(i <= k && k < n) || a[k] == b[k]` (two); the lowering of the clause is `(!L) ==> (!(forall ...))`, the quantifier's own text inside the negation, and `__wf`'s prior takes
// no clause that holds a negated quantifier.  Additions only.
namespace {

void define_negq_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto PI = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto RR = [=](Kit& k, Function* f, int p, int n, int amount)
    {
        return k.b.range_atom(AtomKind::ReadsRange, fx(k, f, p), fx(k, f, n), amount, k.at());
    };
    auto app = [](Kit& k, const Function* f, std::vector<const Expr*> args, const char* text)
    {
        return k.b.apply(f, std::move(args), text, k.at());
    };
    // the element read `p[idx]`
    auto rd = [](Kit& k, const Expr* p, const Expr* idx)
    {
        return k.deref(k.b.elem_addr(p, idx, k.at()));
    };
    // `forall(zero_from, a, i, n)` over the formals `base`, `base + 1`, `base + 2` of `f`; `through_n`: the range is `i <= k && k <= n` (a read of `a[n]`, one past the framed range)
    auto zq = [=](Kit& k, int id, Function* f, bool through_n, int base = 0)
    {
        const Expr* kk {k.b.bound(id, k.i32.int_type, "k", k.at())};
        const Expr* x0 {k.b.forall_arg(id, 0, PI(k), "a", k.at())};
        const Expr* x1 {k.b.forall_arg(id, 1, k.i32, "i", k.at())};
        const Expr* x2 {k.b.forall_arg(id, 2, k.i32, "n", k.at())};
        const Expr* in {k.land(k.le(x1, kk), through_n ? k.le(kk, x2) : k.lt(kk, x2))};
        const Expr* body {k.lor(k.lnot(in), k.eq(rd(k, x0, kk), N(k, "0")))};
        return k.b.forall(id, k.i32.int_type, body, {fx(k, f, base), fx(k, f, base + 1), fx(k, f, base + 2)},
                          "forall(zero_from)", "zero_from", k.at());
    };
    // bool all_zero(int *a, int i, int n) requires(0 <= i && i <= n && reads_range(a, n)) ensures(<clauses>) [decreases(n - i)] { <body> }
    // `variant` 0: `!r || F` then `r || !F`; the body `i == n || (a[i] == 0 && all_zero(a, i + 1, n))`
    //   1: the same but the body `i == n` (the converse is false: a may be all zero); 2: the body `true` (the first clause is false); 3: the negated clause first
    //   4: `!r || F` then `r || (i > n) || !F` (L is `r || c`); 5: C23's round trips as the encoder prints them (the left operand `ToBool(BoolToInt(!r))` of the first clause, the right operand `ToBool(BoolToInt(!F))` of the second; the clauses unwrapped); 6: C23's round trip inside the `!`
    //   7: the converse alone, the range `k <= n` (reads a[n]: not framed); 8: the converse alone, the range `k < n` (the twin of 7)
    // `body_out`: the pure body, `q_out`: the converse's quantifier
    const auto mk_zero = [=](Kit& k, int variant, const Expr** body_out, const Expr** q_out) -> Function*
    {
        Function* f {k.fn("all_zero", k.bl, {{"a", PI(k)}, {"i", k.i32}, {"n", k.i32}})};
        f->pure = true;
        k.req(f, k.land(k.land(k.ge_c(fx(k, f, 1), k.i32, "0"), k.le(fx(k, f, 1), fx(k, f, 2))), RR(k, f, 0, 2, 0)));
        const bool through_n {variant == 7};
        const Expr* pos {variant == 7 || variant == 8 ? nullptr : k.lor(k.lnot(k.R(f)), zq(k, 1, f, false))};
        const Expr* qn {zq(k, 2, f, through_n)};
        const Expr* neg {k.lor(k.R(f), k.lnot(qn))};
        if (variant == 4)
        {
            neg = k.lor(k.lor(k.R(f), k.gt(k.F(f, 1), k.F(f, 2))), k.lnot(qn));
        }
        if (variant == 5)
        {
            pos = k.lor(k.tb(k.bi(k.i32, k.lnot(k.R(f)))), zq(k, 1, f, false));
            neg = k.lor(k.R(f), k.tb(k.bi(k.i32, k.lnot(qn))));
        }
        if (variant == 6)
        {
            neg = k.lor(k.R(f), k.lnot(k.tb(k.bi(k.i32, qn))));
        }
        if (variant == 3)
        {
            k.ens(f, neg);
            k.ens(f, pos);
        }
        else
        {
            if (pos != nullptr)
            {
                k.ens(f, pos);
            }
            k.ens(f, neg);
        }
        if (q_out != nullptr)
        {
            *q_out = qn;
        }
        const bool recursive {variant != 1 && variant != 2 && variant != 7 && variant != 8};
        const Expr* body {nullptr};
        if (recursive)
        {
            k.dec(f, k.sub(k.F(f, 2), k.F(f, 1)));
            const Expr* self {app(k, f, {k.F(f, 0), k.add(k.F(f, 1), N(k, "1")), k.F(f, 2)}, "all_zero(a, i + 1, n)")};
            body =
                k.cond(k.eq(k.F(f, 1), k.F(f, 2)), k.yes(), k.land(k.eq(rd(k, k.F(f, 0), k.F(f, 1)), N(k, "0")), self));
        }
        else
        {
            body = variant == 1 ? k.eq(k.F(f, 1), k.F(f, 2)) : k.yes();
        }
        f->pure_body = body;
        k.done(f);
        if (body_out != nullptr)
        {
            *body_out = body;
        }
        return f;
    };
    // the Viper's `!(forall` is on exactly one line, an `ensures`, and on no line of an `assert` (`__wf`'s rows and prior); a round trip is never printed around the negated quantifier
    const auto neg_text = [](Kit& k)
    {
        k.text_checks.push_back(
            [](const std::string& vpr) -> std::string
            {
                size_t lines {0U};
                std::istringstream in(vpr);
                std::string l;
                while (std::getline(in, l))
                {
                    if (l.find("!(forall") == std::string::npos)
                    {
                        continue;
                    }
                    ++lines;
                    if (l.find("ensures ") == std::string::npos || l.find("assert ") != std::string::npos)
                    {
                        return "`!(forall` on a line that is no `ensures`: " + l;
                    }
                    if (l.find("? 1 : 0") != std::string::npos && l.find("!(forall") > l.find("? 1 : 0"))
                    {
                        return "a round trip before the negated quantifier: " + l;
                    }
                }
                return lines == 1U ? std::string() : "`!(forall` on " + std::to_string(lines) + " lines, not one";
            });
    };

    // ---- the helper: both clauses, and its twins ----
    lc("negq_zero_helper",
       "all_zero with `!r || forall(zero_from, a, i, n)` and `r || !forall(zero_from, a, i, n)`: the function and its `__wf` verify; `!(forall` is on the one `ensures` line only",
       [=](Kit& k)
       {
           mk_zero(k, 0, nullptr, nullptr);
           neg_text(k);
       });
    lc("negq_zero_converse_false",
       "the body is `i == n`: the converse `r || !forall` is false (a may be all zero), the first clause holds: one `postcondition` error at the second `ensures` row",
       [=](Kit& k)
       {
           const Expr* body {nullptr};
           mk_zero(k, 1, &body, nullptr);
           k.fail_only("postcondition", body->loc, 2U, 1U);
       });
    lc("negq_zero_first_false",
       "the body is `true`: the first clause `!r || forall` is false, the converse holds (r): one `postcondition` error at the first `ensures` row, the positive row is untouched",
       [=](Kit& k)
       {
           const Expr* body {nullptr};
           mk_zero(k, 2, &body, nullptr);
           k.fail_only("postcondition", body->loc, 2U, 0U);
       });
    lc("negq_zero_negated_first",
       "the negated clause first, then the positive one: verifies; `!(forall` is still on one `ensures` line and on no `__wf` assert (the prior takes no clause that holds a negated quantifier)",
       [=](Kit& k)
       {
           mk_zero(k, 3, nullptr, nullptr);
           neg_text(k);
       });
    lc("negq_chain_ok",
       "`r || (i > n) || !forall(...)`: the clause is `(r || c) || !F`, L holds no quantifier: verifies",
       [=](Kit& k)
       {
           mk_zero(k, 4, nullptr, nullptr);
           neg_text(k);
       });
    lc("negq_c23_round_trips",
       "C23's round trips as the encoder prints them: the first clause's left operand `ToBool(BoolToInt(!r))` and the second clause's right operand `ToBool(BoolToInt(!forall))`, the clauses unwrapped: the same program as `negq_zero_helper`; the negated quantifier prints without a round trip",
       [=](Kit& k)
       {
           mk_zero(k, 5, nullptr, nullptr);
           neg_text(k);
       });
    lc("negq_c23_round_trip_in_not",
       "the round trip inside the `!`: `r || !ToBool(BoolToInt(forall(...)))`: peeled, the same line",
       [=](Kit& k)
       {
           mk_zero(k, 6, nullptr, nullptr);
           neg_text(k);
       });
    lc("negq_unframed_read",
       "the converse alone over the range `i <= k && k <= n`: `a[n]` is read for every k in the range and `reads_range(a, n)` frames [0, n): one `permission` error at the quantifier (the negated clause owes the framing of every read, not only a witness's)",
       [=](Kit& k)
       {
           const Expr* q {nullptr};
           mk_zero(k, 7, nullptr, &q);
           k.fail("permission", q->loc);
       });
    lc("negq_framed_read", "the twin of `negq_unframed_read` over `k < n`: verifies",
       [=](Kit& k)
       {
           mk_zero(k, 8, nullptr, nullptr);
           neg_text(k);
       });

    // ---- L a formal condition: the guard is a plain condition, the quantifier is evaluated under it ----
    // bool nonzero_head(int *a, int n) requires(n > 0 && reads_range(a, n)) ensures(n <= 0 || !forall(zero_upto, a, n)) { return true; }
    // `witness`: zero_upto(k, a, n) = !(0 <= k && k < n) || (a[k] == 0 && k < 0), false at k = 0 whatever a holds (the witness is k = 0); otherwise `|| a[k] == 0`, which a may satisfy for every k
    // (the claim is not provable).  The requires reads no heap (the encoder refuses a value clause that reads memory in a pure function's requires, M8)
    const auto mk_head = [=](Kit& k, bool witness, const Expr** body_out)
    {
        Function* f {k.fn("nonzero_head", k.bl, {{"a", PI(k)}, {"n", k.i32}})};
        f->pure = true;
        const Expr* base {k.land(k.gt(fx(k, f, 1), N(k, "0")), RR(k, f, 0, 1, 0))};
        k.req(f, base);
        const int id {1};
        const Expr* kk {k.b.bound(id, k.i32.int_type, "k", k.at())};
        const Expr* x0 {k.b.forall_arg(id, 0, PI(k), "a", k.at())};
        const Expr* x1 {k.b.forall_arg(id, 1, k.i32, "n", k.at())};
        const Expr* in {k.land(k.ge(kk, N(k, "0")), k.lt(kk, x1))};
        const Expr* zero {k.eq(rd(k, x0, kk), N(k, "0"))};
        const Expr* body {k.lor(k.lnot(in), witness ? k.land(zero, k.lt(kk, N(k, "0"))) : zero)};
        const Expr* q {
            k.b.forall(id, k.i32.int_type, body, {fx(k, f, 0), fx(k, f, 1)}, "forall(zero_upto)", "zero_upto", k.at())};
        k.ens(f, k.lor(k.le(k.F(f, 1), N(k, "0")), k.lnot(q)));
        f->pure_body = k.yes();
        k.done(f);
        *body_out = f->pure_body;
    };
    lc("negq_guard_formal",
       "`n <= 0 || !forall(...)` under `n > 0`, the body false at k = 0 (`a[k] == 0 && k < 0`): the guard is a plain condition (n <= 0 is false here), the witness is k = 0: verifies",
       [=](Kit& k)
       {
           const Expr* body {nullptr};
           mk_head(k, true, &body);
           neg_text(k);
       });
    lc("negq_guard_formal_fail",
       "the same with the body `a[k] == 0`: the claim `!forall` is not provable (a may be all zero): one `postcondition` error",
       [=](Kit& k)
       {
           const Expr* body {nullptr};
           mk_head(k, false, &body);
           k.fail("postcondition", body->loc);
       });

    // ---- two read classes: all_same(a, b, i, n) over `a[k] == b[k]` ----
    // bool all_same(int *a, int *b, int i, int n) requires(0 <= i && i <= n && reads_range(a, n) && reads_range(b, n)) ensures(!r || F) ensures(r || !F) decreases(n - i)
    //   { return i == n || (a[i] == b[i] && all_same(a, b, i + 1, n)); }       (`wrong`: the body `i == n`)
    const auto mk_same = [=](Kit& k, bool wrong, const Expr** body_out)
    {
        Function* f {k.fn("all_same", k.bl, {{"a", PI(k)}, {"b", PI(k)}, {"i", k.i32}, {"n", k.i32}})};
        f->pure = true;
        k.req(f,
              k.land(k.land(k.land(k.ge_c(fx(k, f, 2), k.i32, "0"), k.le(fx(k, f, 2), fx(k, f, 3))), RR(k, f, 0, 3, 0)),
                     RR(k, f, 1, 3, 1)));
        const auto same_q = [&](int id)
        {
            const Expr* kk {k.b.bound(id, k.i32.int_type, "k", k.at())};
            const Expr* x0 {k.b.forall_arg(id, 0, PI(k), "a", k.at())};
            const Expr* x1 {k.b.forall_arg(id, 1, PI(k), "b", k.at())};
            const Expr* x2 {k.b.forall_arg(id, 2, k.i32, "i", k.at())};
            const Expr* x3 {k.b.forall_arg(id, 3, k.i32, "n", k.at())};
            const Expr* in {k.land(k.le(x2, kk), k.lt(kk, x3))};
            const Expr* body {k.lor(k.lnot(in), k.eq(rd(k, x0, kk), rd(k, x1, kk)))};
            return k.b.forall(id, k.i32.int_type, body, {fx(k, f, 0), fx(k, f, 1), fx(k, f, 2), fx(k, f, 3)},
                              "forall(same_from)", "same_from", k.at());
        };
        k.ens(f, k.lor(k.lnot(k.R(f)), same_q(1)));
        k.ens(f, k.lor(k.R(f), k.lnot(same_q(2))));
        const Expr* body {nullptr};
        if (wrong)
        {
            body = k.eq(k.F(f, 2), k.F(f, 3));
        }
        else
        {
            k.dec(f, k.sub(k.F(f, 3), k.F(f, 2)));
            const Expr* self {
                app(k, f, {k.F(f, 0), k.F(f, 1), k.add(k.F(f, 2), N(k, "1")), k.F(f, 3)}, "all_same(a, b, i + 1, n)")};
            body = k.cond(k.eq(k.F(f, 2), k.F(f, 3)), k.yes(),
                          k.land(k.eq(rd(k, k.F(f, 0), k.F(f, 2)), rd(k, k.F(f, 1), k.F(f, 2))), self));
        }
        f->pure_body = body;
        k.done(f);
        *body_out = body;
    };
    lc("negq_same_helper",
       "the two-pointer helper: the quantifier has two read classes, the equality binding the second slot binder to i stays inside the negation: verifies",
       [=](Kit& k)
       {
           const Expr* body {nullptr};
           mk_same(k, false, &body);
           neg_text(k);
       });
    lc("negq_same_converse_false",
       "the body `i == n`: the converse is false (the arrays may be equal): one `postcondition` error at the second row",
       [=](Kit& k)
       {
           const Expr* body {nullptr};
           mk_same(k, true, &body);
           k.fail_only("postcondition", body->loc, 2U, 1U);
       });

    // ---- the refusals: every other position of a negated quantifier keeps its message ----
    // the clause of a pure function `all_zero(a, i, n)` (L: the result, or a formal condition where there is no result; c: `i > n`)
    enum class Shape
    {
        Alone,
        UnderAnd,
        UnderAndRight,
        Left,
        Double,
        NestedRight,
        Eq,
        Arm,
        LeftHasForall,
        NotAnd,
        Plain
    };
    const auto clause_of = [=](Kit& k, Shape sh, const std::function<const Expr*(int)>& Q, const Expr* L,
                               const Expr* c) -> const Expr*
    {
        switch (sh)
        {
            case Shape::Alone:
                return k.lnot(Q(1));
            case Shape::UnderAnd:
                return k.land(k.lor(L, k.lnot(Q(1))), c);
            case Shape::UnderAndRight:
                return k.lor(L, k.land(c, k.lnot(Q(1))));
            case Shape::Left:
                return k.lor(k.lnot(Q(1)), L);
            case Shape::Double:
                return k.lor(L, k.lnot(k.lnot(Q(1))));
            case Shape::NestedRight:
                return k.lor(c, k.lor(L, k.lnot(Q(1))));
            case Shape::Eq:
                return k.eq(L, k.lnot(Q(1)));
            case Shape::Arm:
                return k.cond(c, k.lnot(Q(1)), L);
            case Shape::LeftHasForall:
                return k.lor(Q(1), k.lnot(Q(2)));
            case Shape::NotAnd:
                return k.lor(L, k.lnot(k.land(Q(1), c)));
            case Shape::Plain:
                return k.lor(L, k.lnot(Q(1)));
        }
        return nullptr;
    };
    // `where` 0: the `ensures` of a `pure` function; 1: its `requires` (under `&&` with the range atom); 2: the `ensures` of a function with a body; 3: a `requires` clause of its own (the shape is the whole clause)
    const auto mk_pos = [=](Kit& k, Shape sh, int where)
    {
        const bool pure {where != 2};
        Function* f {k.fn("all_zero", pure ? k.bl : k.vd, {{"a", PI(k)}, {"i", k.i32}, {"n", k.i32}})};
        if (pure)
        {
            f->pure = true;
        }
        const std::function<const Expr*(int)> Q {[&](int id)
                                                 {
                                                     return zq(k, id, f, false);
                                                 }};
        const Expr* L {where == 0 ? k.R(f) : k.lt(k.F(f, 1), N(k, "0"))};
        const Expr* c {k.gt(k.F(f, 1), k.F(f, 2))};
        const Expr* cl {clause_of(k, sh, Q, L, c)};
        const Expr* base {
            k.land(k.land(k.ge_c(fx(k, f, 1), k.i32, "0"), k.le(fx(k, f, 1), fx(k, f, 2))), RR(k, f, 0, 2, 0))};
        if (where == 1)
        {
            k.req(f, k.land(base, cl));
        }
        else if (where == 3)
        {
            k.req(f, base);
            k.req(f, cl);
        }
        else
        {
            k.req(f, base);
            k.ens(f, cl);
        }
        if (pure)
        {
            f->pure_body = k.yes();
        }
        else
        {
            f->body = k.blk(std::vector<const Stmt*> {});
        }
        k.done(f);
    };
    const char* const g_text {"a quantifier in a position that is not positive"};
    const char* const left_text {"a quantifier on the left of `||`"};
    rc("negq_rej_requires", g_text,
       [=](Kit& k)
       {
           mk_pos(k, Shape::Plain, 1);
       });
    // the shape as the whole clause, so that only the context refuses it (the `ctx == Ensures` term of `check_program`'s test): a `pure` function's `requires` clause of its own
    rc("negq_rej_requires_alone", g_text,
       [=](Kit& k)
       {
           mk_pos(k, Shape::Plain, 3);
       });
    // a getter's `ensures` (a `pure` function whose `requires` holds an instance: the getter term of the test): `L || !forall(...)` as the whole clause
    // bool cell_zero(struct cell *c, int *a, int i, int n) requires(cell(c)) ensures(r || !forall(zero_from, a, i, n)) { return unfolding cell(c) in c->x == 0; }
    const auto mk_getter = [=](Kit& k)
    {
        StructType* S {k.strukt("cell", {{"x", k.i32}})};
        const Type SP {k.ptr(k.st(S))};
        Function* P {pred_make(k, "cell", SP)};
        Function* g {k.fn("cell_zero", k.bl, {{"c", SP}, {"a", PI(k)}, {"i", k.i32}, {"n", k.i32}})};
        g->pure = true;
        k.req(g, pred_inst(k, P, k.F(g, 0)));
        k.ens(g, k.lor(k.R(g), k.lnot(zq(k, 1, g, false, 1))));
        g->pure_body =
            k.b.unfolding(pred_inst(k, P, k.F(g, 0)), k.eq(k.leaf(k.F(g, 0), 0), N(k, "0")), "cell_zero(c)", k.at());
        k.done(g);
    };
    rc("negq_rej_getter_ensures", g_text,
       [=](Kit& k)
       {
           mk_getter(k);
       });
    rc("negq_rej_verified_ensures", g_text,
       [=](Kit& k)
       {
           mk_pos(k, Shape::Plain, 2);
       });
    rc("negq_rej_alone", g_text,
       [=](Kit& k)
       {
           mk_pos(k, Shape::Alone, 0);
       });
    rc("negq_rej_under_and", g_text,
       [=](Kit& k)
       {
           mk_pos(k, Shape::UnderAnd, 0);
       });
    rc("negq_rej_under_and_right", g_text,
       [=](Kit& k)
       {
           mk_pos(k, Shape::UnderAndRight, 0);
       });
    rc("negq_rej_left", left_text,
       [=](Kit& k)
       {
           mk_pos(k, Shape::Left, 0);
       });
    rc("negq_rej_double", g_text,
       [=](Kit& k)
       {
           mk_pos(k, Shape::Double, 0);
       });
    rc("negq_rej_nested_right", g_text,
       [=](Kit& k)
       {
           mk_pos(k, Shape::NestedRight, 0);
       });
    rc("negq_rej_eq", g_text,
       [=](Kit& k)
       {
           mk_pos(k, Shape::Eq, 0);
       });
    rc("negq_rej_arm", g_text,
       [=](Kit& k)
       {
           mk_pos(k, Shape::Arm, 0);
       });
    rc("negq_rej_left_has_forall", left_text,
       [=](Kit& k)
       {
           mk_pos(k, Shape::LeftHasForall, 0);
       });
    rc("negq_rej_not_and", g_text,
       [=](Kit& k)
       {
           mk_pos(k, Shape::NotAnd, 0);
       });
    // void f(int *a, int i, int n) requires(0 <= i && i <= n && reads_range(a, n)) { check(n < 0 || !forall(zero_from, a, i, n)); }
    rc("negq_rej_check", "a quantifier in a loop invariant or a `check` that is not a top-level conjunct",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"a", PI(k)}, {"i", k.i32}, {"n", k.i32}})};
           k.req(f, k.land(k.land(k.ge_c(fx(k, f, 1), k.i32, "0"), k.le(fx(k, f, 1), fx(k, f, 2))), RR(k, f, 0, 2, 0)));
           const int id {1};
           const Expr* kk {k.b.bound(id, k.i32.int_type, "k", k.at())};
           const Expr* x0 {k.b.forall_arg(id, 0, PI(k), "a", k.at())};
           const Expr* x1 {k.b.forall_arg(id, 1, k.i32, "i", k.at())};
           const Expr* x2 {k.b.forall_arg(id, 2, k.i32, "n", k.at())};
           const Expr* in {k.land(k.le(x1, kk), k.lt(kk, x2))};
           const Expr* body {k.lor(k.lnot(in), k.eq(rd(k, x0, kk), N(k, "0")))};
           const Expr* q {k.b.forall(id, k.i32.int_type, body, {k.pn(f->param_var(0)), k.pv(f, 1), k.pv(f, 2)},
                                     "forall(zero_from)", "zero_from", k.at())};
           f->body = k.blk({k.chk(k.lor(k.lt(k.pv(f, 2), N(k, "0")), k.lnot(q)))});
           k.done(f);
       });

    // ---- the lowering's own backstop: a program `check_program` refuses, lowered anyway, never writes a `!(forall` outside the clause itself ----
    const char* const backstop {"a quantifier under `!` reached lowering"};
    ru("negq_raw_alone", backstop,
       [=](Kit& k)
       {
           mk_pos(k, Shape::Alone, 0);
       });
    ru("negq_raw_under_and", backstop,
       [=](Kit& k)
       {
           mk_pos(k, Shape::UnderAnd, 0);
       });
    ru("negq_raw_nested_right", backstop,
       [=](Kit& k)
       {
           mk_pos(k, Shape::NestedRight, 0);
       });
    ru("negq_raw_arm", backstop,
       [=](Kit& k)
       {
           mk_pos(k, Shape::Arm, 0);
       });
    ru("negq_raw_double", backstop,
       [=](Kit& k)
       {
           mk_pos(k, Shape::Double, 0);
       });
    ru("negq_raw_verified_ensures", backstop,
       [=](Kit& k)
       {
           mk_pos(k, Shape::Plain, 2);
       });
    // a getter's clause reaching the lowering (the lowering's own function-kind test is the shared `negated_forall_function`): an internal error, never the negated line
    ru("negq_raw_getter_ensures", backstop,
       [=](Kit& k)
       {
           mk_getter(k);
       });
    ru("negq_raw_requires_alone", backstop,
       [=](Kit& k)
       {
           mk_pos(k, Shape::Plain, 3);
       });
    ru("negq_raw_requires", backstop,
       [=](Kit& k)
       {
           mk_pos(k, Shape::Plain, 1);
       });
}

} // namespace
