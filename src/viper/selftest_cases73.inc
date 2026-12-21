// (included by selftest.cpp) M4.6 session 9, question 663 (decision 0037 item 12, "Amended in M4.6 session 9"): a pointer `==` or `!=` in the contract of a function without a body, which
// nothing proves.  check_program accepts an occurrence only where it is WEAK (`!=` at positive polarity, `==` at negative), STATED (both operands a bare parameter or a global's address that the
// `requires` shows is not one past the end of its object) or a DESIGNATION (STRONG, one operand an output, the other an input; two designations of one output only as alternatives), and refuses
// every other one at the comparison; a trusted `requires` accepts a STRONG or a STATED one.  Cases `pe_rej_*` are refusals (each names the tail of its message), `pe_ok_*` accepted builds (each
// verifies: a trusted contract of this shape is well formed).
namespace {

void define_pe_cases()
{
    auto CP = [](Kit& k)
    {
        return k.ptr(k.i8);
    };
    auto PP = [](Kit& k)
    {
        return k.ptr(k.ptr(k.i8));
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto own = [=](Kit& k, Function* f, int i, int amount)
    {
        return k.b.atom(AtomKind::Owns, fx(k, f, i), amount, k.at());
    };
    auto rd = [=](Kit& k, Function* f, int i, int amount)
    {
        return k.b.atom(AtomKind::Reads, fx(k, f, i), amount, k.at());
    };
    auto lv = [=](Kit& k, Function* f, int i, int amount)
    {
        return k.b.atom(AtomKind::Live, fx(k, f, i), amount, k.at());
    };
    auto rr = [=](Kit& k, Function* f, int i, const char* count, int amount)
    {
        return k.b.range_atom(AtomKind::ReadsRange, fx(k, f, i), k.num(k.u64, count), amount, k.at());
    };
    auto trusted_fn = [](Kit& k, const char* name, Type ret, const std::vector<Kit::P>& params)
    {
        Function* f {k.fn(name, ret, params)};
        k.trusted(f);
        return f;
    };
    // `ret name(char *a, char *b)`
    auto two = [=](Kit& k, const char* name, Type ret)
    {
        return trusted_fn(k, name, ret, {{"a", CP(k)}, {"b", CP(k)}});
    };
    auto a_eq_b = [=](Kit& k, Function* f)
    {
        return k.eq(fx(k, f, 0), fx(k, f, 1));
    };
    auto a_ne_b = [=](Kit& k, Function* f)
    {
        return k.ne(fx(k, f, 0), fx(k, f, 1));
    };
    auto r_is = [](Kit& k, Function* f, const char* v)
    {
        return k.eq_c(k.R(f), k.i32, v);
    };
    // `r == p` for the pointer result
    auto r_eq = [=](Kit& k, Function* f, const Expr* p)
    {
        return k.eq(k.R(f), p);
    };
    auto star = [](Kit& k, Function* f, int i)
    {
        return k.deref(k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name));
    };
    auto C0 = [](Kit& k)
    {
        return k.num(k.i32, "0");
    };

    const std::string value_tail {"(its answer is used as a value)"};
    const std::string two_args {"(it asserts that two arguments are equal)"};
    const std::string chain_tail {
        "(two designations of one result or stored pointer that are not alternatives of each other)"};
    const std::string ord_two {"(it orders two values that the function does not set)"};
    const std::string vals_eq {
        "(it asserts that two values are equal, neither of which the contract names as set by the function)"};
    const std::string tie_tail {"(a tie `P == old(P)` is accepted only for a cell the function owns"};
    const std::string ord_null_tail {"(an ordering designates only against a parameter on which the `requires` holds"};
    const std::string req_tail {"(a trusted `requires` may assert an equality, not a difference)"};

    // ---- refusals: a VALUE occurrence ----
    // bool same(char *a, char *b) ensures(r, r == (a == b));   (the hole of question 662: a caller proves same(&x[1], &y[0]) == 0, C may say 1)
    rc("pe_rej_value_result_eq", value_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "same", k.bl)};
           k.ens(f, k.eq(k.R(f), a_eq_b(k, f)));
       });
    rc("pe_rej_value_result_ne", value_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "same", k.bl)};
           k.ens(f, k.ne(k.R(f), a_eq_b(k, f)));
       });
    rc("pe_rej_value_cond_condition", value_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "same", k.i32)};
           k.ens(f, k.cond(a_eq_b(k, f), r_is(k, f, "1"), r_is(k, f, "0")));
       });
    // the value is an operand of an `int` comparison: the C spelling `r == (a == b)` with an `int` result
    rc("pe_rej_value_bool_to_int", value_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "same", k.i32)};
           k.ens(f, k.eq(k.R(f), k.bi(k.i32, a_eq_b(k, f))));
       });

    // ---- refusals: two inputs asserted equal, at either polarity ----
    rc("pe_rej_two_inputs_top", two_args,
       [=](Kit& k)
       {
           Function* f {two(k, "must_equal", k.vd)};
           k.ens(f, a_eq_b(k, f));
       });
    rc("pe_rej_two_inputs_or_arm", two_args,
       [=](Kit& k)
       {
           Function* f {two(k, "f", k.i32)};
           k.ens(f, k.lor(r_is(k, f, "1"), a_eq_b(k, f)));
       });
    rc("pe_rej_two_inputs_not_ne", two_args,
       [=](Kit& k)
       {
           Function* f {two(k, "f", k.vd)};
           k.ens(f, k.lnot(a_ne_b(k, f)));
       });
    rc("pe_rej_two_inputs_double_not", two_args,
       [=](Kit& k)
       {
           Function* f {two(k, "f", k.vd)};
           k.ens(f, k.lnot(k.lnot(a_eq_b(k, f))));
       });
    rc("pe_rej_two_inputs_old", two_args,
       [=](Kit& k)
       {
           Function* f {two(k, "f", k.vd)};
           k.ens(f, k.old(a_eq_b(k, f)));
       });
    // pc_polar2.c: the first clause is weak (accepted), the second asserts a == b (refused): one conjunction
    rc("pe_rej_polar_two_clauses", two_args,
       [=](Kit& k)
       {
           Function* f {two(k, "f", k.i32)};
           k.ens(f, k.lor(r_is(k, f, "1"), a_ne_b(k, f)));
           k.ens(f, k.lor(r_is(k, f, "0"), a_eq_b(k, f)));
       });
    // pc_polar.c: (a == b || r == 0) && (a != b || r == 1)
    rc("pe_rej_polar_one_clause", two_args,
       [=](Kit& k)
       {
           Function* f {two(k, "f", k.i32)};
           k.ens(f, k.land(k.lor(a_eq_b(k, f), r_is(k, f, "0")), k.lor(a_ne_b(k, f), r_is(k, f, "1"))));
       });
    // an atom's guard is the other operand of `||`: `a == b || owns(*c)` holds `owns(*c)` where `a != b`, so `a == b` is at positive polarity
    rc("pe_rej_guard_of_an_atom", two_args,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"a", CP(k)}, {"b", CP(k)}, {"c", CP(k)}})};
           k.req(f, own(k, f, 2, 0));
           k.ens(f, k.lor(a_eq_b(k, f), own(k, f, 2, 0)));
       });
    // a reads-only load is an input: `*pp == q` asserts two arguments equal
    rc("pe_rej_reads_load_two_inputs", vals_eq,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.i32, {{"pp", PP(k)}, {"q", CP(k)}})};
           k.req(f, rd(k, f, 0, 0));
           k.ens(f, k.land(rd(k, f, 0, 0), k.lor(r_is(k, f, "1"), k.eq(star(k, f, 0), fx(k, f, 1)))));
       });

    // ---- refusals: the chain rule (two designations of one output) ----
    rc("pe_rej_chain_and", chain_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "same_ptr", CP(k))};
           k.ens(f, k.land(r_eq(k, f, fx(k, f, 0)), r_eq(k, f, fx(k, f, 1))));
       });
    rc("pe_rej_chain_two_clauses", chain_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "same_ptr", CP(k))};
           k.ens(f, r_eq(k, f, fx(k, f, 0)));
           k.ens(f, r_eq(k, f, fx(k, f, 1)));
       });
    rc("pe_rej_chain_negated_or", chain_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "same_ptr", CP(k))};
           k.ens(f, k.lnot(k.lor(k.ne(k.R(f), fx(k, f, 0)), k.ne(k.R(f), fx(k, f, 1)))));
       });
    rc("pe_rej_chain_cond_and_outside", chain_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "pick", CP(k), {{"a", CP(k)}, {"b", CP(k)}, {"c", k.i32}})};
           const Expr* c {k.ne(fx(k, f, 2), C0(k))};
           k.ens(f, k.land(k.cond(c, r_eq(k, f, fx(k, f, 0)), r_eq(k, f, fx(k, f, 1))), r_eq(k, f, fx(k, f, 0))));
       });
    // the same output through a member of the result: two designations of `r.q`
    rc("pe_rej_chain_member_of_result", chain_tail,
       [=](Kit& k)
       {
           StructType* s {k.strukt("S", {{"q", CP(k)}})};
           Function* f {trusted_fn(k, "mk", k.st(s), {{"a", CP(k)}, {"b", CP(k)}})};
           k.ens(f, k.land(k.eq(k.b.field(k.R(f), 0, k.at()), fx(k, f, 0)),
                           k.eq(k.b.field(k.R(f), 0, k.at()), fx(k, f, 1))));
       });
    // two designations of one owned cell: `*pp == a && *pp == b`
    rc("pe_rej_chain_owned_load", chain_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "set", k.vd, {{"pp", PP(k)}, {"a", CP(k)}, {"b", CP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f,
                 k.land(own(k, f, 0, 0), k.land(k.eq(star(k, f, 0), fx(k, f, 1)), k.eq(star(k, f, 0), fx(k, f, 2)))));
       });

    // ---- refusals: two outputs, an operand of no accepted form ----
    rc("pe_rej_two_outputs", "(it compares two results or stored pointers)",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", CP(k), {{"pp", PP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), r_eq(k, f, star(k, f, 0))));
       });
    // `*pp` under a guarded `owns` is neither an output (not unguarded) nor an input (the function may write it)
    rc("pe_rej_guarded_owned_load", "(an operand of no accepted form)",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", CP(k), {{"pp", PP(k)}, {"c", k.i32}})};
           const Expr* guard {k.eq(fx(k, f, 1), C0(k))};
           k.req(f, k.lor(guard, own(k, f, 0, 0)));
           k.ens(f, k.land(k.lor(k.eq(fx(k, f, 1), C0(k)), own(k, f, 0, 0)), r_eq(k, f, star(k, f, 0))));
       });
    // `*pp == a` where `pp` is owned by a RANGE atom: not an `owns` atom of the record, so no output; the range may be written, so no input
    rc("pe_rej_range_owned_load", "(an operand of no accepted form)",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"pp", PP(k)}, {"a", CP(k)}})};
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), k.num(k.u64, "2"), 0, k.at()));
           k.ens(f, k.land(k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), k.num(k.u64, "2"), 0, k.at()),
                           k.eq(star(k, f, 0), fx(k, f, 1))));
       });
    // the result inside an input: `r == (r_dependent ? a : b)` has an operand that mentions the result
    rc("pe_rej_input_holds_result", "(an operand of no accepted form)",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", CP(k), {{"a", CP(k)}, {"b", CP(k)}})};
           const Expr* c {k.ne(k.R(f), k.nul(CP(k)))};
           k.ens(f, r_eq(k, f, k.cond(c, fx(k, f, 0), fx(k, f, 1))));
       });

    // ---- refusals: what is not stated ----
    const auto stated_form = [=](Kit& k, int variant)
    {
        // bool same(char *a, char *b) requires(<atoms of variant>) ensures(<the same> && r == (a == b))
        Function* f {two(k, "same", k.bl)};
        auto both = [&](const std::function<const Expr*(int)>& atom_of)
        {
            const Expr* req {k.land(atom_of(0), atom_of(1))};
            k.req(f, req);
        };
        const Expr* value {k.eq(k.R(f), a_eq_b(k, f))};
        switch (variant)
        {
            case 0: // only the first operand
                k.req(f, own(k, f, 0, 0));
                k.ens(f, k.land(own(k, f, 0, 0), value));
                break;
            case 1: // live allows one past the end
                both(
                    [&](int i)
                    {
                        return lv(k, f, i, i);
                    });
                k.ens(f, k.land(k.land(lv(k, f, 0, 0), lv(k, f, 1, 1)), value));
                break;
            case 2: // a guarded atom
            {
                const Expr* g {k.eq(k.num(k.i32, "0"), k.num(k.i32, "0"))};
                k.req(f, k.land(k.lor(g, own(k, f, 0, 0)), own(k, f, 1, 1)));
                k.ens(f, k.land(k.land(k.lor(k.eq(k.num(k.i32, "0"), k.num(k.i32, "0")), own(k, f, 0, 0)),
                                       own(k, f, 1, 1)),
                                value));
                break;
            }
            default: // a range of a count that is not a literal 1 or more (zero)
                k.req(f, k.land(rr(k, f, 0, "0", 0), rr(k, f, 1, "0", 1)));
                k.ens(f, k.land(k.land(rr(k, f, 0, "0", 0), rr(k, f, 1, "0", 1)), value));
                break;
        }
    };
    rc("pe_rej_stated_one_operand", value_tail,
       [=](Kit& k)
       {
           stated_form(k, 0);
       });
    rc("pe_rej_stated_live_only", value_tail,
       [=](Kit& k)
       {
           stated_form(k, 1);
       });
    rc("pe_rej_stated_guarded_atom", value_tail,
       [=](Kit& k)
       {
           stated_form(k, 2);
       });
    rc("pe_rej_stated_range_of_zero", value_tail,
       [=](Kit& k)
       {
           stated_form(k, 3);
       });
    // `a + 1` is never stated, even beside `reads_range(a, 2)` (a + 2 beside a range of 2 is one past the end)
    rc("pe_rej_stated_not_bare", value_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "same", k.bl)};
           k.req(f, k.land(rr(k, f, 0, "2", 0), rr(k, f, 1, "2", 1)));
           const Expr* plus {k.b.elem_addr(fx(k, f, 0), k.num(k.i32, "1"), k.at(), ElemForm::Add)};
           k.ens(f, k.land(k.land(rr(k, f, 0, "2", 0), rr(k, f, 1, "2", 1)), k.eq(k.R(f), k.eq(plus, fx(k, f, 1)))));
       });
    // an atom of the `ensures` alone does not state: both operands are stated only by an atom of the `requires`
    rc("pe_rej_stated_ensures_atom_only", value_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "same", k.bl)};
           k.ens(f, k.land(k.land(own(k, f, 0, 0), own(k, f, 1, 1)), k.eq(k.R(f), a_eq_b(k, f))));
       });

    // ---- refusals: through a `pure` function ----
    // pure bool eqp(char *a, char *b) { return a == b; }   bool same(char *a, char *b) ensures(r, r == eqp(a, b));
    const auto pure_eq = [=](Kit& k)
    {
        Function* p {k.fn("eqp", k.bl, {{"a", CP(k)}, {"b", CP(k)}})};
        p->pure = true;
        p->pure_body = k.eq(fx(k, p, 0), fx(k, p, 1));
        k.done(p);
        return p;
    };
    rc("pe_rej_pure_direct", "(the `pure` function 'eqp' compares pointers)",
       [=](Kit& k)
       {
           Function* p {pure_eq(k)};
           Function* f {two(k, "same", k.bl)};
           k.ens(f, k.eq(k.R(f), k.b.apply(p, {fx(k, f, 0), fx(k, f, 1)}, "eqp(a, b)", k.at())));
       });
    rc("pe_rej_pure_transitive", "(the `pure` function 'eqp2' compares pointers)",
       [=](Kit& k)
       {
           Function* p {pure_eq(k)};
           Function* p2 {k.fn("eqp2", k.bl, {{"a", CP(k)}, {"b", CP(k)}})};
           p2->pure = true;
           p2->pure_body = k.b.apply(p, {fx(k, p2, 0), fx(k, p2, 1)}, "eqp(a, b)", k.at());
           k.done(p2);
           Function* f {two(k, "same", k.bl)};
           k.ens(f, k.eq(k.R(f), k.b.apply(p2, {fx(k, f, 0), fx(k, f, 1)}, "eqp2(a, b)", k.at())));
       });

    // ---- refusals: the trusted `requires` (a WEAK or an unstated VALUE occurrence) ----
    rc("pe_rej_requires_ne", req_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "differ", k.i32)};
           k.req(f, a_ne_b(k, f));
           k.ens(f, r_is(k, f, "1"));
       });
    rc("pe_rej_requires_or_ne", req_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "differ", k.i32, {{"a", CP(k)}, {"b", CP(k)}, {"n", k.i32}})};
           k.req(f, k.lor(k.eq(fx(k, f, 2), C0(k)), a_ne_b(k, f)));
           k.ens(f, r_is(k, f, "1"));
       });
    rc("pe_rej_requires_ne_beside_atom", req_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "differ", k.i32, {{"a", CP(k)}, {"b", CP(k)}, {"c", CP(k)}})};
           k.req(f, k.lor(a_ne_b(k, f), own(k, f, 2, 0)));
           k.ens(f, k.land(own(k, f, 2, 0), r_is(k, f, "1")));
       });
    rc("pe_rej_requires_not_eq", req_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "differ", k.i32)};
           k.req(f, k.lnot(a_eq_b(k, f)));
           k.ens(f, r_is(k, f, "1"));
       });
    rc("pe_rej_requires_value", value_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.i32, {{"a", CP(k)}, {"b", CP(k)}, {"flag", k.bl}})};
           k.req(f, k.eq(fx(k, f, 2), a_eq_b(k, f)));
           k.ens(f, r_is(k, f, "1"));
       });
    // a `requires` that applies a `pure` function that compares pointers
    rc("pe_rej_requires_pure", "(the `pure` function 'eqp' compares pointers)",
       [=](Kit& k)
       {
           Function* p {pure_eq(k)};
           Function* f {two(k, "f", k.i32)};
           k.req(f, k.b.apply(p, {fx(k, f, 0), fx(k, f, 1)}, "eqp(a, b)", k.at()));
           k.ens(f, r_is(k, f, "1"));
       });

    // ---- accepted: WEAK ----
    lc("pe_ok_weak_ne_in_or",
       "r == 1 || a != b in the ensures of a trusted function: the claim only gets harder to satisfy when the model calls two pointers different",
       [=](Kit& k)
       {
           Function* f {two(k, "w", k.i32)};
           k.ens(f, k.lor(r_is(k, f, "1"), a_ne_b(k, f)));
       });
    lc("pe_ok_weak_not_eq", "!(a == b) || r == 0 in a trusted ensures is weak too",
       [=](Kit& k)
       {
           Function* f {two(k, "w", k.i32)};
           k.ens(f, k.lor(k.lnot(a_eq_b(k, f)), r_is(k, f, "0")));
       });
    lc("pe_ok_weak_top_ne", "a != b as a whole clause of a trusted ensures (weak at positive polarity)",
       [=](Kit& k)
       {
           Function* f {two(k, "w", k.vd)};
           k.ens(f, a_ne_b(k, f));
       });

    // ---- accepted: STATED (each form) ----
    lc("pe_ok_stated_owns_value",
       "r == (a == b) with owns(*a) and owns(*b) in the requires: neither is one past the end, so the model's identity is C's equality",
       [=](Kit& k)
       {
           Function* f {two(k, "same", k.bl)};
           k.req(f, k.land(own(k, f, 0, 0), own(k, f, 1, 1)));
           k.ens(f, k.land(k.land(own(k, f, 0, 0), own(k, f, 1, 1)), k.eq(k.R(f), a_eq_b(k, f))));
       });
    lc("pe_ok_stated_reads_value_first",
       "the comparison before its atoms in the clause order, with reads atoms: stated all the same",
       [=](Kit& k)
       {
           Function* f {two(k, "same", k.bl)};
           k.req(f, k.land(rd(k, f, 0, 0), rd(k, f, 1, 1)));
           k.ens(f, k.land(k.eq(k.R(f), a_eq_b(k, f)), k.land(rd(k, f, 0, 0), rd(k, f, 1, 1))));
       });
    lc("pe_ok_stated_two_equal", "a == b asserted for two stated parameters (reads atoms): stated at any position",
       [=](Kit& k)
       {
           Function* f {two(k, "must_equal", k.vd)};
           k.req(f, k.land(rd(k, f, 0, 0), rd(k, f, 1, 1)));
           k.ens(f, k.land(k.land(rd(k, f, 0, 0), rd(k, f, 1, 1)), a_eq_b(k, f)));
       });
    lc("pe_ok_stated_range_literal",
       "reads_range(a, 2) and reads_range(b, 1): a literal count of at least 1 and no offset states both operands",
       [=](Kit& k)
       {
           Function* f {two(k, "same", k.bl)};
           k.req(f, k.land(rr(k, f, 0, "2", 0), rr(k, f, 1, "1", 1)));
           k.ens(f, k.land(k.land(rr(k, f, 0, "2", 0), rr(k, f, 1, "1", 1)), k.eq(k.R(f), a_eq_b(k, f))));
       });
    lc("pe_ok_stated_global_and_param", "the address of a global is stated by itself: a == &g beside reads(*a)",
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("g", k.i8, k.at(), nullptr)};
           Function* f {trusted_fn(k, "is_g", k.bl, {{"a", CP(k)}})};
           k.req(f, rd(k, f, 0, 0));
           k.ens(f, k.land(rd(k, f, 0, 0), k.eq(k.R(f), k.eq(fx(k, f, 0), k.b.global_addr(g, k.at())))));
       });
    lc("pe_ok_stated_old_operand", "old(a) of a stated parameter is stated",
       [=](Kit& k)
       {
           Function* f {two(k, "same", k.bl)};
           k.req(f, k.land(own(k, f, 0, 0), own(k, f, 1, 1)));
           k.ens(f,
                 k.land(k.land(own(k, f, 0, 0), own(k, f, 1, 1)), k.eq(k.R(f), k.eq(k.old(fx(k, f, 0)), fx(k, f, 1)))));
       });

    // ---- accepted: DESIGNATION ----
    lc("pe_ok_designation_result", "char *id(char *a) ensures(r == a): the result designates its argument",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "id", CP(k), {{"a", CP(k)}})};
           k.ens(f, r_eq(k, f, fx(k, f, 0)));
       });
    lc("pe_ok_designation_negated", "!(r != a): a designation spelled through a negated difference",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "id", CP(k), {{"a", CP(k)}})};
           k.ens(f, k.lnot(k.ne(k.R(f), fx(k, f, 0))));
       });
    lc("pe_ok_designation_member_of_result",
       "S mk(char *a) ensures(r.q == a): a member of the result designates its argument",
       [=](Kit& k)
       {
           StructType* s {k.strukt("S", {{"q", CP(k)}})};
           Function* f {trusted_fn(k, "mk", k.st(s), {{"a", CP(k)}})};
           k.ens(f, k.eq(k.b.field(k.R(f), 0, k.at()), fx(k, f, 0)));
       });
    lc("pe_ok_designation_param_member",
       "char *get(S s) ensures(r == s.q): a member of a parameter passed by value is an input",
       [=](Kit& k)
       {
           StructType* s {k.strukt("S", {{"q", CP(k)}})};
           Function* f {trusted_fn(k, "get", CP(k), {{"s", k.st(s)}})};
           f->mark_address_taken(f->param_var(0));
           k.ens(f, r_eq(k, f, k.b.field(k.F(f, 0), 0, k.at())));
       });
    lc("pe_ok_designation_p_plus_i",
       "r == a + i beside reads_range(a, 4) and 0 <= i <= 4: an address computed from an input is an input, and the contract is well formed",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "adv", CP(k), {{"a", CP(k)}, {"i", k.i32}})};
           k.req(f,
                 k.land(rr(k, f, 0, "4", 0), k.land(k.ge_c(fx(k, f, 1), k.i32, "0"), k.le_c(fx(k, f, 1), k.i32, "4"))));
           k.ens(f, k.land(rr(k, f, 0, "4", 0),
                           r_eq(k, f, k.b.elem_addr(fx(k, f, 0), fx(k, f, 1), k.at(), ElemForm::Add))));
       });
    lc("pe_ok_designation_old", "r == old(a): the entry value of an input",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "id", CP(k), {{"a", CP(k)}})};
           k.ens(f, r_eq(k, f, k.old(fx(k, f, 0))));
       });
    lc("pe_ok_designation_cond_arms",
       "r == (c != 0 ? a : b): a pointer conditional of inputs, the condition a value position",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "pick", CP(k), {{"a", CP(k)}, {"b", CP(k)}, {"c", k.i32}})};
           k.ens(f, r_eq(k, f, k.cond(k.ne(fx(k, f, 2), C0(k)), fx(k, f, 0), fx(k, f, 1))));
       });
    lc("pe_ok_designation_cond_null_arm", "r == (c != 0 ? a : NULL): a null constant is an input as an arm",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "maybe", CP(k), {{"a", CP(k)}, {"c", k.i32}})};
           k.ens(f, r_eq(k, f, k.cond(k.ne(fx(k, f, 1), C0(k)), fx(k, f, 0), k.nul(CP(k)))));
       });
    lc("pe_ok_designation_or_alternatives",
       "(c != 0 && r == a) || (c == 0 && r == b): two designations of r under an || at positive polarity",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "pick", CP(k), {{"a", CP(k)}, {"b", CP(k)}, {"c", k.i32}})};
           const Expr* left {k.land(k.ne(fx(k, f, 2), C0(k)), r_eq(k, f, fx(k, f, 0)))};
           const Expr* right {k.land(k.eq(fx(k, f, 2), C0(k)), r_eq(k, f, fx(k, f, 1)))};
           k.ens(f, k.lor(left, right));
       });
    lc("pe_ok_designation_bool_cond_arms", "c != 0 ? r == a : r == b as a Bool conditional: the arms are alternatives",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "pick", CP(k), {{"a", CP(k)}, {"b", CP(k)}, {"c", k.i32}})};
           k.ens(f, k.cond(k.ne(fx(k, f, 2), C0(k)), r_eq(k, f, fx(k, f, 0)), r_eq(k, f, fx(k, f, 1))));
       });
    lc("pe_ok_designation_negated_and",
       "!(r != a && r != b) is r == a || r == b: an && at negative polarity joins alternatives",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "pick", CP(k), {{"a", CP(k)}, {"b", CP(k)}})};
           k.ens(f, k.lnot(k.land(k.ne(k.R(f), fx(k, f, 0)), k.ne(k.R(f), fx(k, f, 1)))));
       });
    lc("pe_ok_designation_or_plain", "r == a || r == b: the result is one of them",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "pick", CP(k), {{"a", CP(k)}, {"b", CP(k)}})};
           k.ens(f, k.lor(r_eq(k, f, fx(k, f, 0)), r_eq(k, f, fx(k, f, 1))));
       });
    lc("pe_ok_designation_owned_load",
       "void put(char **pp, char *v) requires(owns(*pp)) ensures(owns(*pp) && *pp == v): a cell the function owns, read after the call",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "put", k.vd, {{"pp", PP(k)}, {"v", CP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), k.eq(star(k, f, 0), fx(k, f, 1))));
       });
    lc("pe_ok_designation_owned_load_kept", "*pp == old(*pp): the frame idiom, an owned load against its entry value",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "keep", k.vd, {{"pp", PP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), k.eq(star(k, f, 0), k.old(star(k, f, 0)))));
       });
    lc("pe_ok_designation_two_owned_cells",
       "two owned cells each designated once: *pp == a && *qq == b are two outputs, no chain",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "put2", k.vd, {{"pp", PP(k)}, {"qq", PP(k)}, {"a", CP(k)}, {"b", CP(k)}})};
           k.req(f, k.land(own(k, f, 0, 0), own(k, f, 1, 1)));
           k.ens(f, k.land(k.land(own(k, f, 0, 0), own(k, f, 1, 1)),
                           k.land(k.eq(star(k, f, 0), fx(k, f, 2)), k.eq(star(k, f, 1), fx(k, f, 3)))));
       });
    lc("pe_ok_designation_reads_load",
       "char *rd(char **pp) requires(reads(*pp)) ensures(reads(*pp) && r == *pp): a read the function cannot change is an input",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "rd", CP(k), {{"pp", PP(k)}})};
           k.req(f, rd(k, f, 0, 0));
           k.ens(f, k.land(rd(k, f, 0, 0), r_eq(k, f, star(k, f, 0))));
       });

    // ---- accepted: a null comparison, and the weak form beside a designation ----
    lc("pe_ok_null_comparison",
       "bool isnull(char *a) ensures(r == (a == NULL)): a comparison with a null constant is no occurrence",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "isnull", k.bl, {{"a", CP(k)}})};
           k.ens(f, k.eq(k.R(f), k.eq(fx(k, f, 0), k.nul(CP(k)))));
       });
    lc("pe_ok_designation_beside_weak",
       "r == a && (r != b || c != 0): a designation and a weak difference in one conjunction",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", CP(k), {{"a", CP(k)}, {"b", CP(k)}, {"c", k.i32}})};
           k.ens(f, k.land(r_eq(k, f, fx(k, f, 0)), k.lor(k.ne(k.R(f), fx(k, f, 1)), k.ne(fx(k, f, 2), C0(k)))));
       });

    // ---- accepted: the `requires` mirror (a STRONG or a STATED occurrence) ----
    lc("pe_ok_requires_eq", "requires(a == b): the caller proves the model's identity, which implies C's equality",
       [=](Kit& k)
       {
           Function* f {two(k, "same_only", k.i32)};
           k.req(f, a_eq_b(k, f));
           k.ens(f, r_is(k, f, "1"));
       });
    lc("pe_ok_requires_not_ne", "requires(!(a != b)): strong at negative polarity",
       [=](Kit& k)
       {
           Function* f {two(k, "same_only", k.i32)};
           k.req(f, k.lnot(a_ne_b(k, f)));
           k.ens(f, r_is(k, f, "1"));
       });
    lc("pe_ok_requires_stated_ne",
       "requires(owns(*a) && owns(*b) && a != b): both operands stated by the requires, a difference is then C's too",
       [=](Kit& k)
       {
           Function* f {two(k, "differ", k.i32)};
           k.req(f, k.land(k.land(own(k, f, 0, 0), own(k, f, 1, 1)), a_ne_b(k, f)));
           k.ens(f, k.land(k.land(own(k, f, 0, 0), own(k, f, 1, 1)), r_is(k, f, "1")));
       });
    lc("pe_ok_requires_null", "requires(a != NULL): a null comparison in a trusted requires",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "nonnull", k.i32, {{"a", CP(k)}})};
           k.req(f, k.ne(fx(k, f, 0), k.nul(CP(k))));
           k.ens(f, r_is(k, f, "1"));
       });

    // ======== the second build (go-663b): the frame tie, same-root operands, orderings, the chain exception, the two heads ========
    const std::string ord_req_tail {"(a trusted `requires` may assert an ordering, not its negation)"};
    const std::string no_form {"(an operand of no accepted form)"};
    const auto cmp = [](Kit& k, BinaryOp op, const Expr* a, const Expr* b)
    {
        return k.bin(op, a, b);
    };
    // `char *f(char *p, int n)`: the range `p..p+n`
    const auto plus = [](Kit& k, const Expr* p, const Expr* i)
    {
        return k.b.elem_addr(p, i, k.at(), ElemForm::Add);
    };
    // struct S { char *x; char *y; }; struct A { S *b [[owning]]; }; `a->b->x` as a place of a parameter `a`
    const auto chain_x = [](Kit& k, Function* f, StructType*, StructType*, int member)
    {
        return k.deref(k.b.member_addr(k.deref(k.b.member_addr(k.F(f, 0), 0, k.at())), member, k.at()));
    };

    // ---- the heads: an `ensures` and a `requires` each name their own accepted uses ----
    rc("pe_rej_head_ensures", "in the `ensures` of a function without a body",
       [=](Kit& k)
       {
           Function* f {two(k, "same", k.bl)};
           k.ens(f, k.eq(k.R(f), a_eq_b(k, f)));
       });
    rc("pe_rej_head_requires", "in the `requires` of a function without a body",
       [=](Kit& k)
       {
           Function* f {two(k, "differ", k.i32)};
           k.req(f, a_ne_b(k, f));
           k.ens(f, r_is(k, f, "1"));
       });

    // ---- orderings: occurrences, never stated ----
    rc("pe_rej_ord_ensures_two_inputs", ord_two,
       [=](Kit& k)
       {
           Function* f {two(k, "le", k.vd)};
           k.ens(f, cmp(k, BinaryOp::Le, fx(k, f, 0), fx(k, f, 1)));
       });
    rc("pe_rej_ord_value", value_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "less", k.bl)};
           k.ens(f, k.eq(k.R(f), cmp(k, BinaryOp::Lt, fx(k, f, 0), fx(k, f, 1))));
       });
    rc("pe_rej_ord_not_ge_requires_negated", ord_req_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "f", k.i32)};
           k.req(f, k.lnot(cmp(k, BinaryOp::Lt, fx(k, f, 0), fx(k, f, 1))));
           k.ens(f, r_is(k, f, "1"));
       });
    // atoms never state an ordering: owns(*a) && owns(*b) does not make `a < b` an answer of C's
    rc("pe_rej_ord_requires_value_stated_atoms", value_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.i32, {{"a", CP(k)}, {"b", CP(k)}, {"flag", k.bl}})};
           k.req(f, k.land(k.land(own(k, f, 0, 0), own(k, f, 1, 1)),
                           k.eq(fx(k, f, 2), cmp(k, BinaryOp::Lt, fx(k, f, 0), fx(k, f, 1)))));
           k.ens(f, k.land(k.land(own(k, f, 0, 0), own(k, f, 1, 1)), r_is(k, f, "1")));
       });
    rc("pe_rej_ord_ensures_stated_atoms_still_two_inputs", ord_two,
       [=](Kit& k)
       {
           Function* f {two(k, "le", k.vd)};
           k.req(f, k.land(own(k, f, 0, 0), own(k, f, 1, 1)));
           k.ens(f, k.land(k.land(own(k, f, 0, 0), own(k, f, 1, 1)), cmp(k, BinaryOp::Le, fx(k, f, 0), fx(k, f, 1))));
       });
    // chain rule with orderings: `a <= r && r <= b` and `r == a && b <= r` relate two inputs through the result
    rc("pe_rej_chain_ord_two_roots", chain_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "between", CP(k))};
           k.req(f, k.land(rd(k, f, 0, 0), rd(k, f, 1, 1)));
           k.ens(f, k.land(k.land(rd(k, f, 0, 0), rd(k, f, 1, 1)), k.land(cmp(k, BinaryOp::Le, fx(k, f, 0), k.R(f)),
                                                                          cmp(k, BinaryOp::Le, k.R(f), fx(k, f, 1)))));
       });
    rc("pe_rej_chain_eq_and_ord_two_roots", chain_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "between", CP(k))};
           k.req(f, k.land(rd(k, f, 0, 0), rd(k, f, 1, 1)));
           k.ens(f, k.land(k.land(rd(k, f, 0, 0), rd(k, f, 1, 1)),
                           k.land(r_eq(k, f, fx(k, f, 0)), cmp(k, BinaryOp::Le, fx(k, f, 1), k.R(f)))));
       });
    // two designations of one output of two roots in two clauses (the chain spans the clauses)
    rc("pe_rej_chain_ord_two_roots_two_clauses", chain_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "between", CP(k))};
           k.req(f, k.land(rd(k, f, 0, 0), rd(k, f, 1, 1)));
           k.ens(f, k.land(k.land(rd(k, f, 0, 0), rd(k, f, 1, 1)), cmp(k, BinaryOp::Le, fx(k, f, 0), k.R(f))));
           k.ens(f, cmp(k, BinaryOp::Lt, k.R(f), fx(k, f, 1)));
       });
    // an ordering of two results or stored pointers
    rc("pe_rej_ord_two_outputs", "(it compares two results or stored pointers)",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", CP(k), {{"pp", PP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), cmp(k, BinaryOp::Lt, k.R(f), star(k, f, 0))));
       });
    rc("pe_rej_ord_inside_old", ord_two,
       [=](Kit& k)
       {
           Function* f {two(k, "f", k.vd)};
           k.ens(f, k.old(cmp(k, BinaryOp::Ge, fx(k, f, 0), fx(k, f, 1))));
       });

    // ---- the frame tie: `P == old(P)` ----
    rc("pe_rej_tie_then_designation", chain_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"pp", PP(k)}, {"v", CP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0),
                           k.land(k.eq(star(k, f, 0), k.old(star(k, f, 0))), k.eq(star(k, f, 0), fx(k, f, 1)))));
       });
    rc("pe_rej_designation_then_tie", chain_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"pp", PP(k)}, {"v", CP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0),
                           k.land(k.eq(star(k, f, 0), fx(k, f, 1)), k.eq(star(k, f, 0), k.old(star(k, f, 0))))));
       });
    // the tie is not a value
    rc("pe_rej_tie_as_value", value_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.bl, {{"pp", PP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), k.eq(k.R(f), k.eq(star(k, f, 0), k.old(star(k, f, 0))))));
       });
    // two different places are no tie: `a->b->x == old(a->b->y)` equates two members
    rc("pe_rej_tie_other_member", no_form,
       [=](Kit& k)
       {
           StructType* s {k.strukt("S", {{"x", CP(k)}, {"y", CP(k)}})};
           StructType* a {k.strukt("A", {{"b", k.ptr(k.st(s))}})};
           a->members[0].owning = true;
           Function* f {trusted_fn(k, "f", k.vd, {{"a", k.ptr(k.st(a))}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), k.eq(chain_x(k, f, a, s, 0), k.old(chain_x(k, f, a, s, 1)))));
       });
    // the tie is the same place spelled twice: an index that reads memory is no tie (`pp[*q]`)
    rc("pe_rej_tie_index_reads_memory", no_form,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"pp", PP(k)}, {"q", k.ptr(k.i32)}})};
           k.req(f, k.land(rr(k, f, 0, "2", 0), own(k, f, 1, 1)));
           const Expr* cell {k.deref(k.b.elem_addr(fx(k, f, 0), k.deref(fx(k, f, 1)), k.at()))};
           const Expr* cell_old {k.deref(k.b.elem_addr(fx(k, f, 0), k.deref(fx(k, f, 1)), k.at()))};
           k.ens(f, k.land(k.land(rr(k, f, 0, "2", 0), own(k, f, 1, 1)), k.eq(cell, k.old(cell_old))));
       });

    // ---- same-root operands ----
    rc("pe_rej_same_root_index_reads_owned", no_form,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"a", CP(k)}, {"q", k.ptr(k.i32)}})};
           k.req(f, own(k, f, 1, 0));
           k.ens(f, k.land(own(k, f, 1, 0), k.eq(plus(k, fx(k, f, 0), k.deref(fx(k, f, 1))), fx(k, f, 0))));
       });
    // two roots are no same-root: `a + 1 == b`
    rc("pe_rej_same_root_two_roots", two_args,
       [=](Kit& k)
       {
           Function* f {two(k, "f", k.vd)};
           k.ens(f, k.eq(plus(k, fx(k, f, 0), k.num(k.i32, "1")), fx(k, f, 1)));
       });
    // a member's address is no element offset: `&a->y == a->x`-like forms are not same-root
    rc("pe_rej_same_root_member_address", no_form,
       [=](Kit& k)
       {
           StructType* s {k.strukt("S", {{"x", k.i32}, {"y", k.i32}})};
           Function* f {trusted_fn(k, "f", k.vd, {{"p", k.ptr(k.st(s))}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), k.eq(k.b.member_addr(fx(k, f, 0), 1, k.at()), fx(k, f, 0))));
       });
    // in a `requires` too: an unstated value of two roots is refused
    rc("pe_rej_requires_ord_two_roots_value", value_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.i32, {{"a", CP(k)}, {"b", CP(k)}, {"flag", k.bl}})};
           k.req(f, k.eq(fx(k, f, 2), cmp(k, BinaryOp::Le, fx(k, f, 0), fx(k, f, 1))));
           k.ens(f, r_is(k, f, "1"));
       });

    // ---- accepted ----
    // an owning chain `a->b->x`, S { x, y }, A { b [[owning]] }; the place of the cell `a->b`
    const auto chain_types = [=](Kit& k, bool owning)
    {
        StructType* s {k.strukt("S", {{"x", CP(k)}, {"y", CP(k)}})};
        StructType* a {k.strukt("A", {{"b", k.ptr(k.st(s))}})};
        a->members[0].owning = owning;
        return std::make_pair(a, s);
    };
    const auto link = [](Kit& k, Function* f)
    {
        return k.deref(k.b.member_addr(k.F(f, 0), 0, k.at()));
    };
    // `a->b->x == old(a->b->x)` with the pointer loaded on the way not tied: the function may re-point `a->b`, and the two sides read two cells (Audit P's B1c)
    rc("pe_rej_tie_chain_untied_prefix", tie_tail,
       [=](Kit& k)
       {
           const auto [a, s] {chain_types(k, true)};
           Function* f {trusted_fn(k, "f", k.vd, {{"a", k.ptr(k.st(a))}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), k.eq(chain_x(k, f, a, s, 0), k.old(chain_x(k, f, a, s, 0)))));
       });
    // the prefix tie stands under `||`, not in a conjunction that encloses the deep tie
    rc("pe_rej_tie_chain_prefix_under_or", tie_tail,
       [=](Kit& k)
       {
           const auto [a, s] {chain_types(k, true)};
           Function* f {trusted_fn(k, "f", k.vd, {{"a", k.ptr(k.st(a))}, {"c", k.i32}})};
           k.req(f, own(k, f, 0, 0));
           const Expr* prefix {k.lor(k.ne(fx(k, f, 1), C0(k)), k.eq(link(k, f), k.old(link(k, f))))};
           k.ens(f,
                 k.land(own(k, f, 0, 0), k.land(prefix, k.eq(chain_x(k, f, a, s, 0), k.old(chain_x(k, f, a, s, 0))))));
       });
    // the member is not owning: the function does not own the pointee
    rc("pe_rej_tie_chain_member_not_owning", tie_tail,
       [=](Kit& k)
       {
           const auto [a, s] {chain_types(k, false)};
           Function* f {trusted_fn(k, "f", k.vd, {{"a", k.ptr(k.st(a))}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), k.land(k.eq(link(k, f), k.old(link(k, f))),
                                                   k.eq(chain_x(k, f, a, s, 0), k.old(chain_x(k, f, a, s, 0))))));
       });
    // a guarded owns does not give the function the cell
    rc("pe_rej_tie_guarded_owns", tie_tail,
       [=](Kit& k)
       {
           StructType* s {k.strukt("S", {{"q", CP(k)}})};
           Function* f {trusted_fn(k, "keep", k.vd, {{"a", k.ptr(k.st(s))}, {"c", k.i32}})};
           const Expr* guard {k.gt(fx(k, f, 1), k.num(k.i32, "0"))};
           const Expr* q {k.deref(k.b.member_addr(fx(k, f, 0), 0, k.at()))};
           k.req(f, k.cond(guard, own(k, f, 0, 0), k.yes()));
           k.ens(f, k.cond(guard, k.land(own(k, f, 0, 0), k.eq(q, k.old(q))), k.yes()));
       });
    // a cell that the function only reads is not its own
    rc("pe_rej_tie_under_reads", tie_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"pp", PP(k)}})};
           k.req(f, rd(k, f, 0, 0));
           k.ens(f, k.land(rd(k, f, 0, 0), k.eq(star(k, f, 0), k.old(star(k, f, 0)))));
       });
    // the same cell spelled `pp[0]`, `*(pp + 0)` or `pp[i]`: no subscript, no arithmetic (Audit P's B1a)
    rc("pe_rej_tie_subscript", tie_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "tie", k.vd, {{"pp", PP(k)}, {"q", CP(k)}})};
           k.req(f, own(k, f, 0, 0));
           const Expr* cell {k.deref(k.b.elem_addr(fx(k, f, 0), k.num(k.i32, "0"), k.at()))};
           k.ens(f, k.land(own(k, f, 0, 0), k.land(k.eq(cell, k.old(cell)), k.eq(star(k, f, 0), fx(k, f, 1)))));
       });
    rc("pe_rej_tie_plus_zero", tie_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "tie", k.vd, {{"pp", PP(k)}, {"q", CP(k)}})};
           k.req(f, own(k, f, 0, 0));
           const Expr* cell {k.deref(plus(k, fx(k, f, 0), k.num(k.i32, "0")))};
           k.ens(f, k.land(own(k, f, 0, 0), k.land(k.eq(cell, k.old(cell)), k.eq(star(k, f, 0), fx(k, f, 1)))));
       });
    rc("pe_rej_tie_param_index", tie_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "tie", k.vd, {{"pp", PP(k)}, {"q", CP(k)}, {"i", k.i32}})};
           k.req(f, k.land(own(k, f, 0, 0), k.eq(fx(k, f, 2), C0(k))));
           const Expr* cell {k.deref(k.b.elem_addr(fx(k, f, 0), fx(k, f, 2), k.at()))};
           k.ens(f, k.land(own(k, f, 0, 0), k.land(k.eq(cell, k.old(cell)), k.eq(star(k, f, 0), fx(k, f, 1)))));
       });
    // a global's cell that the `requires` does not own, `g == old(g)` alone
    rc("pe_rej_tie_global", tie_tail,
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("g", CP(k), k.at(), nullptr)};
           g->init_kind = Global::Init::Null;
           Function* f {trusted_fn(k, "f", k.vd, {})};
           const Expr* cell {k.deref(k.b.global_addr(g, k.at()))};
           k.ens(f, k.eq(cell, k.old(cell)));
       });
    // `reads(g)` does not give the function the cell
    rc("pe_rej_tie_global_reads", tie_tail,
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("g", CP(k), k.at(), nullptr)};
           g->init_kind = Global::Init::Null;
           Function* f {trusted_fn(k, "f", k.vd, {})};
           const Expr* cell {k.deref(k.b.global_addr(g, k.at()))};
           k.req(f, k.b.global_atom(AtomKind::Reads, k.b.global_addr(g, k.at()), 0, k.at()));
           k.ens(f, k.land(k.b.global_atom(AtomKind::Reads, k.b.global_addr(g, k.at()), 0, k.at()),
                           k.eq(cell, k.old(cell))));
       });
    // a tie of a global's cell and a designation of it
    rc("pe_rej_tie_global_designated", chain_tail,
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("g", CP(k), k.at(), nullptr)};
           g->init_kind = Global::Init::Null;
           Function* f {trusted_fn(k, "f", k.vd, {{"q", CP(k)}})};
           const Expr* cell {k.deref(k.b.global_addr(g, k.at()))};
           k.req(f, k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 0, k.at()));
           k.ens(f, k.land(k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 0, k.at()),
                           k.land(k.eq(cell, k.old(cell)), k.eq(cell, fx(k, f, 0)))));
       });
    // the pointer loaded through another root that may alias the owned cell (Audit P's B1b): `**ppp` is a load through a non-member
    rc("pe_rej_tie_load_alias", tie_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "tie", k.vd, {{"pp", PP(k)}, {"ppp", k.ptr(PP(k))}, {"q", CP(k)}})};
           k.req(f, k.land(own(k, f, 0, 0), rd(k, f, 1, 1)));
           const Expr* deep {k.deref(k.deref(fx(k, f, 1)))};
           k.ens(f, k.land(k.land(own(k, f, 0, 0), rd(k, f, 1, 1)),
                           k.land(k.eq(deep, k.old(deep)), k.eq(star(k, f, 0), fx(k, f, 2)))));
       });

    // ---- accepted: the frame tie ----
    // (the owning chain `a->b == old(a->b) && a->b->x == old(a->b->x)` is accepted: tests/memory/owning_field_bodiless_chain.c and the not_invalidating_bodiless_chain pair run it; as a lowering case
    // an owning member makes the program declare `field tok: Bool`, which the lint refuses in a program without a block site)
    lc("pe_ok_tie_global_owned",
       "g == old(g) beside owns(g): a global's own cell, owned by the function, the same place twice",
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("g", CP(k), k.at(), nullptr)};
           g->init_kind = Global::Init::Null;
           Function* f {trusted_fn(k, "f", k.vd, {})};
           const Expr* cell {k.deref(k.b.global_addr(g, k.at()))};
           k.req(f, k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 0, k.at()));
           k.ens(f, k.land(k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 0, k.at()),
                           k.eq(cell, k.old(cell))));
       });
    lc("pe_ok_tie_twice", "the same tie twice in one conjunction states one claim twice",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"pp", PP(k)}})};
           k.req(f, own(k, f, 0, 0));
           const Expr* t1 {k.eq(star(k, f, 0), k.old(star(k, f, 0)))};
           const Expr* t2 {k.eq(star(k, f, 0), k.old(star(k, f, 0)))};
           k.ens(f, k.land(own(k, f, 0, 0), k.land(t1, t2)));
       });
    lc("pe_ok_tie_negated", "!(*pp != old(*pp)): strong at negative polarity too",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"pp", PP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), k.lnot(k.ne(star(k, f, 0), k.old(star(k, f, 0))))));
       });
    lc("pe_ok_tie_two_places", "*pp == old(*pp) && *qq == old(*qq): two ties of two places are no chain",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"pp", PP(k)}, {"qq", PP(k)}})};
           k.req(f, k.land(own(k, f, 0, 0), own(k, f, 1, 1)));
           k.ens(f,
                 k.land(k.land(own(k, f, 0, 0), own(k, f, 1, 1)),
                        k.land(k.eq(star(k, f, 0), k.old(star(k, f, 0))), k.eq(star(k, f, 1), k.old(star(k, f, 1))))));
       });
    lc("pe_ok_same_root_requires_range",
       "requires(owns_range(p, 2) && &p[1] != p): both operands one pointer plus an element offset, so C's answer is the model's",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.i32, {{"p", CP(k)}})};
           const auto rg = [&]()
           {
               return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), k.num(k.u64, "2"), 0, k.at());
           };
           k.req(f, k.land(rg(), k.ne(k.b.elem_addr(fx(k, f, 0), k.num(k.i32, "1"), k.at()), fx(k, f, 0))));
           k.ens(f, k.land(rg(), r_is(k, f, "1")));
       });
    lc("pe_ok_same_root_ensures_value",
       "r == (p + 1 != p) beside reads_range(p, 2): a value of two operands of one root",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.bl, {{"p", CP(k)}})};
           k.req(f, rr(k, f, 0, "2", 0));
           k.ens(f,
                 k.land(rr(k, f, 0, "2", 0), k.eq(k.R(f), k.ne(plus(k, fx(k, f, 0), k.num(k.i32, "1")), fx(k, f, 0)))));
       });
    lc("pe_ok_ord_designation_strong",
       "p <= r beside reads(*p): the result points into p's object at or after p, a designation of the result, and p is shown non-null",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", CP(k), {{"p", CP(k)}})};
           k.req(f, rd(k, f, 0, 0));
           k.ens(f, k.land(rd(k, f, 0, 0), cmp(k, BinaryOp::Le, fx(k, f, 0), k.R(f))));
       });
    lc("pe_ok_ord_designation_owns", "p <= r beside owns(*p): an owns atom shows p non-null too",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", CP(k), {{"p", CP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), cmp(k, BinaryOp::Le, fx(k, f, 0), k.R(f))));
       });
    lc("pe_ok_ord_designation_range",
       "r < p + 2 beside reads_range(p, 2): an upper bound against p + 2 designates the result's object (the result points into p's object, so it is not null: Audit P2's n5), and the range shows p non-null",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", CP(k), {{"p", CP(k)}})};
           k.req(f, rr(k, f, 0, "2", 0));
           k.ens(f, k.land(rr(k, f, 0, "2", 0), cmp(k, BinaryOp::Lt, k.R(f), plus(k, fx(k, f, 0), k.num(k.i32, "2")))));
       });
    // Audit P's B2a: with a null argument C++'s `p <= r` is true (two null pointers are equal) and the model's false
    rc("pe_rej_ord_designation_no_atom", ord_null_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "id", CP(k), {{"p", CP(k)}})};
           k.ens(f, cmp(k, BinaryOp::Le, fx(k, f, 0), k.R(f)));
       });
    rc("pe_rej_ord_designation_live_only", ord_null_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "id", CP(k), {{"p", CP(k)}})};
           k.req(f, lv(k, f, 0, 0));
           k.ens(f, k.land(lv(k, f, 0, 0), cmp(k, BinaryOp::Le, fx(k, f, 0), k.R(f))));
       });
    // a range atom holds its pointer non-null whatever its count: a count of 0 and a count that is a parameter show `p` non-null too
    lc("pe_ok_ord_designation_range_zero", "p <= r beside reads_range(p, 0): the atom's Viper still says p != null",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "id", CP(k), {{"p", CP(k)}})};
           k.req(f, rr(k, f, 0, "0", 0));
           k.ens(f, k.land(rr(k, f, 0, "0", 0), cmp(k, BinaryOp::Le, fx(k, f, 0), k.R(f))));
       });
    lc("pe_ok_ord_designation_range_count", "p <= r beside owns_range(p, n): a variable count",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "id", CP(k), {{"p", CP(k)}, {"n", k.u64}})};
           const auto rg = [&]()
           {
               return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at());
           };
           k.req(f, rg());
           k.ens(f, k.land(rg(), cmp(k, BinaryOp::Le, fx(k, f, 0), k.R(f))));
       });
    rc("pe_rej_ord_designation_guarded_atom", ord_null_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "id", CP(k), {{"p", CP(k)}, {"c", k.i32}})};
           const Expr* guard {k.gt(fx(k, f, 1), C0(k))};
           k.req(f, k.cond(guard, own(k, f, 0, 0), k.yes()));
           k.ens(f, k.land(k.cond(guard, own(k, f, 0, 0), k.yes()), cmp(k, BinaryOp::Le, fx(k, f, 0), k.R(f))));
       });
    // `old(*pp) <= *pp` over loaded pointers: no parameter to show non-null
    rc("pe_rej_ord_designation_loaded", ord_null_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "adv", k.vd, {{"pp", PP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), cmp(k, BinaryOp::Le, k.old(star(k, f, 0)), star(k, f, 0))));
       });
    // Audit P's B2b: an ordering is never same-root: `r == (p <= old(p))` (a value) and `p <= old(p)` (two inputs)
    rc("pe_rej_ord_same_root_value", value_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "le", k.bl, {{"p", CP(k)}})};
           k.ens(f, k.eq(k.R(f), cmp(k, BinaryOp::Le, fx(k, f, 0), k.old(fx(k, f, 0)))));
       });
    rc("pe_rej_ord_same_root_sub", ord_two,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"p", CP(k)}})};
           const Expr* minus {k.b.elem_addr(fx(k, f, 0), k.num(k.i32, "0"), k.at(), ElemForm::Sub)};
           k.req(f, rr(k, f, 0, "1", 0));
           k.ens(f, k.land(rr(k, f, 0, "1", 0), cmp(k, BinaryOp::Lt, minus, k.old(fx(k, f, 0)))));
       });
    lc("pe_ok_ord_chain_same_root",
       "p <= r && r < p + n beside reads_range(p, 4) and 0 <= n <= 4: two designations of r whose inputs are one root: the chain exception",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", CP(k), {{"p", CP(k)}, {"n", k.i32}})};
           k.req(f,
                 k.land(rr(k, f, 0, "4", 0), k.land(k.ge_c(fx(k, f, 1), k.i32, "0"), k.le_c(fx(k, f, 1), k.i32, "4"))));
           k.ens(f,
                 k.land(rr(k, f, 0, "4", 0), k.land(cmp(k, BinaryOp::Le, fx(k, f, 0), k.R(f)),
                                                    cmp(k, BinaryOp::Lt, k.R(f), plus(k, fx(k, f, 0), fx(k, f, 1))))));
       });
    lc("pe_ok_ord_chain_same_root_two_clauses", "the chain exception across two clauses, under the same range",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", CP(k), {{"p", CP(k)}, {"n", k.i32}})};
           k.req(f,
                 k.land(rr(k, f, 0, "4", 0), k.land(k.ge_c(fx(k, f, 1), k.i32, "0"), k.le_c(fx(k, f, 1), k.i32, "4"))));
           k.ens(f, k.land(rr(k, f, 0, "4", 0), cmp(k, BinaryOp::Le, fx(k, f, 0), k.R(f))));
           k.ens(f, cmp(k, BinaryOp::Lt, k.R(f), plus(k, fx(k, f, 0), fx(k, f, 1))));
       });
    lc("pe_ok_chain_eq_old_same_root", "r == p && r == old(p): the two inputs are one root",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", CP(k), {{"p", CP(k)}})};
           k.ens(f, k.land(r_eq(k, f, fx(k, f, 0)), r_eq(k, f, k.old(fx(k, f, 0)))));
       });
    lc("pe_ok_ord_weak_negated", "!(a < b) in an ensures is weak (a difference of order)",
       [=](Kit& k)
       {
           Function* f {two(k, "f", k.vd)};
           k.ens(f, k.lnot(cmp(k, BinaryOp::Lt, fx(k, f, 0), fx(k, f, 1))));
       });
    lc("pe_ok_ord_requires_strong", "requires(a <= b): the caller proves the model's order, which implies C's",
       [=](Kit& k)
       {
           Function* f {two(k, "f", k.i32)};
           k.req(f, cmp(k, BinaryOp::Le, fx(k, f, 0), fx(k, f, 1)));
           k.ens(f, r_is(k, f, "1"));
       });

    // ======== the fifth build (go-663e; Audit P2's B3): an output's place holds no loaded pointer; only a frame tie passes through a load; classification by shape and polarity ========
    // the atom `owns(*e)` of a pointer expression `e` that is not a bare parameter (`owns(*a->b)`, `owns(**ppp)`)
    const auto own_e = [=](Kit& k, const Expr* e, int amount)
    {
        return k.b.atom(AtomKind::Owns, e, amount, k.at());
    };
    const auto conj = [=](Kit& k, std::vector<const Expr*> v)
    {
        const Expr* r {v.back()};
        for (size_t i {v.size() - 1U}; i-- > 0U;)
        {
            r = k.land(v[i], r);
        }
        return r;
    };
    // `n->x`, with `n` the parameter 1 of type `S *`
    const auto n_x = [=](Kit& k, Function* f)
    {
        return k.deref(k.b.member_addr(fx(k, f, 1), 0, k.at()));
    };
    // `void swap_in(A *a, S *n)` of the audit's h1 program: requires(owns(*a) && owns(*a->b) && owns(*n)); ensures(owns(*a) && owns(*n) && a->b == n && n->x == old(n->x) && <last>)
    const auto swap_in =
        [=](Kit& k, bool owning, const std::function<const Expr*(Kit&, Function*, StructType*, StructType*)>& last)
    {
        const auto [a, s] {chain_types(k, owning)};
        Function* f {trusted_fn(k, "swap_in", k.vd, {{"a", k.ptr(k.st(a))}, {"n", k.ptr(k.st(s))}})};
        k.req(f, conj(k, {own(k, f, 0, 0), own_e(k, link(k, f), 1), own(k, f, 1, 2)}));
        k.ens(f, conj(k, {own(k, f, 0, 0), own(k, f, 1, 2), k.eq(link(k, f), fx(k, f, 1)),
                          k.eq(n_x(k, f), k.old(n_x(k, f))), last(k, f, a, s)}));
    };
    // B3a: a tie of `a->b->x` spelled `!(P != old(P))`, the loaded `a->b` re-pointed (designated) by `a->b == n`: refused as a tie, not taken for a designation of the cell
    rc("pe_rej_repoint_not_ne", tie_tail,
       [=](Kit& k)
       {
           swap_in(k, false,
                   [=](Kit& k2, Function* f, StructType* a, StructType* s)
                   {
                       return k2.lnot(k2.ne(chain_x(k2, f, a, s, 0), k2.old(chain_x(k2, f, a, s, 0))));
                   });
       });
    rc("pe_rej_repoint_not_ne_owning", tie_tail,
       [=](Kit& k)
       {
           swap_in(k, true,
                   [=](Kit& k2, Function* f, StructType* a, StructType* s)
                   {
                       return k2.lnot(k2.ne(chain_x(k2, f, a, s, 0), k2.old(chain_x(k2, f, a, s, 0))));
                   });
       });
    rc("pe_rej_repoint_eq_owning", tie_tail,
       [=](Kit& k)
       {
           swap_in(k, true,
                   [=](Kit& k2, Function* f, StructType* a, StructType* s)
                   {
                       return k2.eq(chain_x(k2, f, a, s, 0), k2.old(chain_x(k2, f, a, s, 0)));
                   });
       });
    // the old operand first
    rc("pe_rej_repoint_old_first_owning", tie_tail,
       [=](Kit& k)
       {
           swap_in(k, true,
                   [=](Kit& k2, Function* f, StructType* a, StructType* s)
                   {
                       return k2.eq(k2.old(chain_x(k2, f, a, s, 0)), chain_x(k2, f, a, s, 0));
                   });
       });
    // `a->b->x == old(n->x)` (the audit's h5): a read through the loaded `a->b`, designated: no longer an output, and not an input (the function may write it)
    rc("pe_rej_repoint_desig_old_other", no_form,
       [=](Kit& k)
       {
           swap_in(k, false,
                   [=](Kit& k2, Function* f, StructType* a, StructType* s)
                   {
                       return k2.eq(chain_x(k2, f, a, s, 0), k2.old(n_x(k2, f)));
                   });
       });
    // a place that holds a load is no output even where nothing re-points it: `**ppp == q` under `owns(**ppp)`
    rc("pe_rej_load_place_designation", no_form,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "put", k.vd, {{"ppp", k.ptr(PP(k))}, {"q", CP(k)}})};
           k.req(f, k.land(own(k, f, 0, 0), own_e(k, star(k, f, 0), 1)));
           k.ens(f, k.land(own(k, f, 0, 0), k.eq(k.deref(star(k, f, 0)), fx(k, f, 1))));
       });
    // B3b: `*ppp == pp && *pp == old(*pp) && **ppp == q`: the tie of `*pp` and the designation `**ppp` are one cell once `*ppp == pp`
    rc("pe_rej_repoint_tie_designated", no_form,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f4", k.vd, {{"ppp", k.ptr(PP(k))}, {"pp", PP(k)}, {"q", CP(k)}})};
           k.req(f, conj(k, {own(k, f, 0, 0), own_e(k, star(k, f, 0), 1), own(k, f, 1, 2)}));
           k.ens(f, conj(k, {own(k, f, 0, 0), own(k, f, 1, 2), k.eq(star(k, f, 0), fx(k, f, 1)),
                             k.eq(star(k, f, 1), k.old(star(k, f, 1))), k.eq(k.deref(star(k, f, 0)), fx(k, f, 2))}));
       });
    // the member variant: `bx->slot == pp && *pp == old(*pp) && *bx->slot == q`
    rc("pe_rej_repoint_member", no_form,
       [=](Kit& k)
       {
           StructType* box {k.strukt("Box", {{"slot", PP(k)}})};
           Function* f {trusted_fn(k, "f5", k.vd, {{"bx", k.ptr(k.st(box))}, {"pp", PP(k)}, {"q", CP(k)}})};
           const auto slot = [&]()
           {
               return k.deref(k.b.member_addr(fx(k, f, 0), 0, k.at()));
           };
           k.req(f, conj(k, {own(k, f, 0, 0), own_e(k, slot(), 1), own(k, f, 1, 2)}));
           k.ens(f, conj(k, {own(k, f, 0, 0), own(k, f, 1, 2), k.eq(slot(), fx(k, f, 1)),
                             k.eq(star(k, f, 1), k.old(star(k, f, 1))), k.eq(k.deref(slot()), fx(k, f, 2))}));
       });
    // the global variant: `*ppp == &g && g == old(g) && **ppp == q` beside owns(g)
    rc("pe_rej_repoint_global", no_form,
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("g", CP(k), k.at(), nullptr)};
           g->init_kind = Global::Init::Null;
           Function* f {trusted_fn(k, "f6", k.vd, {{"ppp", k.ptr(PP(k))}, {"q", CP(k)}})};
           const auto gown = [&]()
           {
               return k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 0, k.at());
           };
           const auto cell = [&]()
           {
               return k.deref(k.b.global_addr(g, k.at()));
           };
           k.req(f, conj(k, {gown(), own(k, f, 0, 1), own_e(k, star(k, f, 0), 2)}));
           k.ens(f, conj(k, {gown(), own(k, f, 0, 1), k.eq(star(k, f, 0), k.b.global_addr(g, k.at())),
                             k.eq(cell(), k.old(cell())), k.eq(k.deref(star(k, f, 0)), fx(k, f, 1))}));
       });
    // B3c: two designations of one cell with no tie: `*ppp == pp && **ppp == a && *pp == b`
    rc("pe_rej_repoint_two_designations", no_form,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f3", k.vd, {{"ppp", k.ptr(PP(k))}, {"pp", PP(k)}, {"a", CP(k)}, {"b", CP(k)}})};
           k.req(f, conj(k, {own(k, f, 0, 0), own_e(k, star(k, f, 0), 1), own(k, f, 1, 2)}));
           k.ens(f, conj(k, {own(k, f, 0, 0), own(k, f, 1, 2), k.eq(star(k, f, 0), fx(k, f, 1)),
                             k.eq(k.deref(star(k, f, 0)), fx(k, f, 2)), k.eq(star(k, f, 1), fx(k, f, 3))}));
       });

    // ---- classification by shape and polarity: a tie and a designation under any spelling ----
    // `old(P) == P`, `old(P) != P` negated, `!(old(P) != P)`: a tie of a cell that is not the function's is refused AS a tie, whatever the spelling
    rc("pe_rej_tie_reversed_reads", tie_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"pp", PP(k)}})};
           k.req(f, rd(k, f, 0, 0));
           k.ens(f, k.land(rd(k, f, 0, 0), k.eq(k.old(star(k, f, 0)), star(k, f, 0))));
       });
    rc("pe_rej_tie_not_ne_reads", tie_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"pp", PP(k)}})};
           k.req(f, rd(k, f, 0, 0));
           k.ens(f, k.land(rd(k, f, 0, 0), k.lnot(k.ne(star(k, f, 0), k.old(star(k, f, 0))))));
       });
    // a tie spelled `!(P != old(P))` and a designation of the same cell: the chain
    rc("pe_rej_tie_not_ne_then_designation", chain_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"pp", PP(k)}, {"v", CP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, conj(k, {own(k, f, 0, 0), k.lnot(k.ne(star(k, f, 0), k.old(star(k, f, 0)))),
                             k.eq(star(k, f, 0), fx(k, f, 1))}));
       });
    // an ordering is no tie: `*pp <= old(*pp)` is a designation by an ordering, against an input that no atom shows non-null
    rc("pe_rej_ord_tie_shape", ord_null_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"pp", PP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), cmp(k, BinaryOp::Le, star(k, f, 0), k.old(star(k, f, 0)))));
       });
    // `!(r != a) && !(r != b)`: two designations of the result under an `&&` at positive polarity
    rc("pe_rej_chain_negated_ne_and", chain_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "same_ptr", CP(k))};
           k.ens(f, k.land(k.lnot(k.ne(k.R(f), fx(k, f, 0))), k.lnot(k.ne(k.R(f), fx(k, f, 1)))));
       });
    rc("pe_rej_chain_negated_ne_and_two_clauses", chain_tail,
       [=](Kit& k)
       {
           Function* f {two(k, "same_ptr", CP(k))};
           k.ens(f, k.lnot(k.ne(k.R(f), fx(k, f, 0))));
           k.ens(f, k.lnot(k.ne(k.R(f), fx(k, f, 1))));
       });
    // the two spellings of one designation of an owned cell, `!(*pp != v)` and `*pp == w`: the chain
    rc("pe_rej_chain_owned_not_ne_and_eq", chain_tail,
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "set", k.vd, {{"pp", PP(k)}, {"a", CP(k)}, {"b", CP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, conj(k, {own(k, f, 0, 0), k.lnot(k.ne(star(k, f, 0), fx(k, f, 1))),
                             k.eq(star(k, f, 0), fx(k, f, 2))}));
       });
    // the "does not set" tail is not printed for a cell the function owns through another place (the audit's g1): `g == old(g) && *pp == q` beside `pp == &g`
    rc("pe_rej_values_tail_global_alias", vals_eq,
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("g", CP(k), k.at(), nullptr)};
           g->init_kind = Global::Init::Null;
           Function* f {trusted_fn(k, "tie", k.vd, {{"pp", PP(k)}, {"q", CP(k)}})};
           const auto gown = [&]()
           {
               return k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 0, k.at());
           };
           const auto cell = [&]()
           {
               return k.deref(k.b.global_addr(g, k.at()));
           };
           k.req(f, k.land(gown(), k.eq(fx(k, f, 0), k.b.global_addr(g, k.at()))));
           k.ens(f, conj(k, {gown(), k.eq(cell(), k.old(cell())), k.eq(star(k, f, 0), fx(k, f, 1))}));
       });
    // the tie tail names the grammar: no subscript, no arithmetic
    rc("pe_rej_tie_tail_names_grammar", "named with no subscript and no arithmetic",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "tie", k.vd, {{"pp", PP(k)}})};
           k.req(f, own(k, f, 0, 0));
           const Expr* cell {k.deref(k.b.elem_addr(fx(k, f, 0), k.num(k.i32, "0"), k.at()))};
           k.ens(f, k.land(own(k, f, 0, 0), k.eq(cell, k.old(cell))));
       });

    // ---- accepted: the same shapes where the place holds no load ----
    lc("pe_ok_tie_reversed", "old(*pp) == *pp beside owns(*pp): the same tie with the operands the other way round",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"pp", PP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), k.eq(k.old(star(k, f, 0)), star(k, f, 0))));
       });
    lc("pe_ok_tie_reversed_not_ne",
       "!(old(*pp) != *pp) beside owns(*pp): a tie at negative polarity, the operands the other way round",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"pp", PP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), k.lnot(k.ne(k.old(star(k, f, 0)), star(k, f, 0)))));
       });
    lc("pe_ok_weak_tie_ne", "*pp != old(*pp) beside owns(*pp): the difference of a cell from its entry value is weak",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"pp", PP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), k.ne(star(k, f, 0), k.old(star(k, f, 0)))));
       });
    lc("pe_ok_designation_not_ne_owned",
       "!(*pp != v) beside owns(*pp): a designation of an owned cell spelled through a negated difference",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "put", k.vd, {{"pp", PP(k)}, {"v", CP(k)}})};
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), k.lnot(k.ne(star(k, f, 0), fx(k, f, 1)))));
       });
    lc("pe_ok_designation_member_owned",
       "a->q == v beside owns(*a): a member of an owned structure, the atom's own place with no load",
       [=](Kit& k)
       {
           StructType* s {k.strukt("S", {{"q", CP(k)}})};
           Function* f {trusted_fn(k, "put", k.vd, {{"a", k.ptr(k.st(s))}, {"v", CP(k)}})};
           const auto q = [&]()
           {
               return k.deref(k.b.member_addr(fx(k, f, 0), 0, k.at()));
           };
           k.req(f, own(k, f, 0, 0));
           k.ens(f, k.land(own(k, f, 0, 0), k.eq(q(), fx(k, f, 1))));
       });
    lc("pe_ok_designation_global_owned", "g == v beside owns(g): a global's own cell, the atom's own place",
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("g", CP(k), k.at(), nullptr)};
           g->init_kind = Global::Init::Null;
           Function* f {trusted_fn(k, "put", k.vd, {{"v", CP(k)}})};
           const auto gown = [&]()
           {
               return k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 0, k.at());
           };
           k.req(f, gown());
           k.ens(f, k.land(gown(), k.eq(k.deref(k.b.global_addr(g, k.at())), fx(k, f, 0))));
       });
    lc("pe_ok_two_cells_no_load",
       "*ppp == pp && *pp == old(*pp) beside owns(*ppp) && owns(*pp): two owned cells with no load in either place, a designation of one and a tie of the other",
       [=](Kit& k)
       {
           Function* f {trusted_fn(k, "f", k.vd, {{"ppp", k.ptr(PP(k))}, {"pp", PP(k)}})};
           k.req(f, k.land(own(k, f, 0, 0), own(k, f, 1, 1)));
           k.ens(f, conj(k, {own(k, f, 0, 0), own(k, f, 1, 1), k.eq(star(k, f, 0), fx(k, f, 1)),
                             k.eq(star(k, f, 1), k.old(star(k, f, 1)))}));
       });
}

} // namespace
