// (included by selftest.cpp) M4.5f3 Part A1 (record 0074 item 11): the plumbing of sequences, built before anything produced one.  `Type::Kind::Seq` (`operator==` compares elements, `str`), `LType::SeqInt`, the eight
// `Expr` kinds and their Builder functions.  Cases `seq_a1_*`; additions only: no existing case's output changes.  Part A3 (cases `seq_a3_*`, below) gave the kinds their rules and their lowering: the A1
// refusal of each kind in code now reads "a sequence expression in code", the raw-lowering cases (`seq_a1_raw_*`, which pinned the internal error before A3) are retired, `seq_a1_rej_eq_in_check` is a
// verified case, and the parameter refusal names the `pure` function.
namespace {

const Expr* seq_a1_empty(Kit& k, Type elem)
{
    return k.b.seq_empty(k.prog.seq_of(elem), "cerastes_seq_empty(T)", k.at());
}
const Expr* seq_a1_one(Kit& k, const char* v)
{
    return k.b.seq_one(k.num(k.i32, v), "cerastes_seq_of(int, v)", k.at());
}

// One function `void f(void) { <e>; }` for each node kind, `e` built by `make`: a sequence in code is refused (record 0074 item 3)
void seq_a1_node_case(const char* name, std::function<const Expr*(Kit&)> make)
{
    rc(std::string("seq_a1_rej_") + name, "a sequence expression in code, a loop condition, a constant or a case value",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.es(make(k))});
           k.done(f);
       });
}

void define_seq_plumbing_cases()
{
    seq_a1_node_case("empty",
                     [](Kit& k)
                     {
                         return seq_a1_empty(k, k.i32);
                     });
    seq_a1_node_case("one",
                     [](Kit& k)
                     {
                         return seq_a1_one(k, "1");
                     });
    seq_a1_node_case("len",
                     [](Kit& k)
                     {
                         return k.b.seq_len(seq_a1_empty(k, k.i32), k.u64, "cerastes_seq_len(s)", k.at());
                     });
    seq_a1_node_case("at",
                     [](Kit& k)
                     {
                         return k.b.seq_at(seq_a1_one(k, "1"), k.num(k.i32, "0"), "cerastes_seq_at(s, 0)", k.at());
                     });
    seq_a1_node_case("cat",
                     [](Kit& k)
                     {
                         return k.b.seq_concat(seq_a1_one(k, "1"), seq_a1_one(k, "2"), "cerastes_seq_concat(s, t)",
                                               k.at());
                     });
    seq_a1_node_case("take",
                     [](Kit& k)
                     {
                         return k.b.seq_take(seq_a1_one(k, "1"), k.num(k.i32, "1"), "cerastes_seq_take(s, 1)", k.at());
                     });
    seq_a1_node_case("drop",
                     [](Kit& k)
                     {
                         return k.b.seq_drop(seq_a1_one(k, "1"), k.num(k.i32, "1"), "cerastes_seq_drop(s, 1)", k.at());
                     });
    seq_a1_node_case("eq",
                     [](Kit& k)
                     {
                         return k.b.seq_eq(seq_a1_empty(k, k.i32), seq_a1_one(k, "1"), "s == t", k.at());
                     });

    // T1: two sequences of different element types are different types (the `?:` arms), spelled `cerastes_seq(T)`
    rc("seq_a1_rej_cond_arms_of_two_element_types",
       "the branches of `?:` have different types cerastes_seq(int) and cerastes_seq(long)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"c", k.i32}})};
           f->body = k.blk({k.es(k.cond(k.tb(k.pv(f, 0)), seq_a1_empty(k, k.i32), seq_a1_empty(k, k.i64)))});
           k.done(f);
       });
    // `==` of two sequences is never the integer `Eq` (the one kind is SeqEq)
    rc("seq_a1_rej_integer_eq_of_sequences", "equality operands have types cerastes_seq(int) and cerastes_seq(int)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.es(k.eq(seq_a1_empty(k, k.i32), seq_a1_empty(k, k.i32)))});
           k.done(f);
       });
    // a sequence is the parameter of a `pure` function only (A3: record 0074 item 1)
    rc("seq_a1_rej_parameter", "which only a `pure` function that is no getter may take",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"s", k.prog.seq_of(k.i32)}})};
           f->body = k.blk({});
           k.done(f);
       });
}

// ---- Part A3 (record 0074 items 2 to 7): the lowering of the eight operations, their rows, the implied element range, and the length's `conversion` row ----

// `cerastes_seq_of(T, v1, ..., vn)`: SeqCat over SeqOnes, the empty sequence for n = 0
const Expr* seq_a3_of(Kit& k, Type t, const std::vector<const char*>& vals)
{
    const Expr* r {nullptr};
    for (const char* v : vals)
    {
        const Expr* one {k.b.seq_one(k.num(t, v), "cerastes_seq_of(T, ...)", k.at())};
        r = r == nullptr ? one : k.b.seq_concat(r, one, "cerastes_seq_of(T, ...)", k.at());
    }
    return r == nullptr ? seq_a1_empty(k, t) : r;
}
// the length in an exact position (the operand of a comparison, a measure) and in any other (it gets its `conversion` row)
const Expr* seq_a3_len(Kit& k, const Expr* s, bool exact)
{
    return k.b.seq_len(s, k.u64, "cerastes_seq_len(s)", k.at(), exact);
}
const Expr* seq_a3_len_is(Kit& k, const Expr* s, const char* n)
{
    return k.eq(seq_a3_len(k, s, true), k.num(k.u64, n));
}

void define_seq_a3_cases()
{
    // ---- the eight operations on constants, in a `check` ----
    const auto ops_check = [](Kit& k)
    {
        Function* f {k.fn("f", k.vd)};
        const Type i {k.i32};
        std::vector<const Stmt*> st;
        st.push_back(k.chk(seq_a3_len_is(k, seq_a3_of(k, i, {"1", "2", "3"}), "3")));
        st.push_back(
            k.chk(k.eq(k.b.seq_at(seq_a3_of(k, i, {"10", "20", "30"}), k.num(i, "1"), "cerastes_seq_at(s, 1)", k.at()),
                       k.num(i, "20"))));
        st.push_back(k.chk(
            k.b.seq_eq(k.b.seq_take(seq_a3_of(k, i, {"1", "2", "3"}), k.num(i, "2"), "cerastes_seq_take(s, 2)", k.at()),
                       seq_a3_of(k, i, {"1", "2"}), "s == t", k.at())));
        st.push_back(k.chk(
            k.b.seq_eq(k.b.seq_drop(seq_a3_of(k, i, {"1", "2", "3"}), k.num(i, "1"), "cerastes_seq_drop(s, 1)", k.at()),
                       seq_a3_of(k, i, {"2", "3"}), "s == t", k.at())));
        st.push_back(k.chk(k.b.seq_eq(
            k.b.seq_concat(seq_a3_of(k, i, {"1"}), seq_a3_of(k, i, {"2"}), "cerastes_seq_concat(s, t)", k.at()),
            seq_a3_of(k, i, {"1", "2"}), "s == t", k.at())));
        st.push_back(k.chk(k.b.seq_eq(
            seq_a1_empty(k, i), k.b.seq_take(seq_a3_of(k, i, {"1"}), k.num(i, "0"), "cerastes_seq_take(s, 0)", k.at()),
            "s == t", k.at())));
        st.push_back(k.chk(k.lnot(k.b.seq_eq(seq_a3_of(k, i, {"1"}), seq_a3_of(k, i, {"2"}), "s == t", k.at()))));
        st.push_back(k.chk(k.eq(seq_a3_len(k, seq_a3_of(k, i, {"1", "2"}), false), k.num(k.u64, "2"))));
        if (k.vac_tail)
        {
            const Stmt* v {k.chk(k.no())};
            st.push_back(v);
            k.vac_loc = v->loc;
        }
        f->body = k.blk(st);
        k.done(f);
    };
    lc("seq_a3_ops_check",
       "the eight operations over constants in a `check`: length, element, take, drop, concatenation, equality, `!=`, and a non-exact length that fits",
       ops_check);
    lc("seq_a3_ops_check_vacuity",
       "the same followed by check(false): it fails (nothing the program assumes is inconsistent)",
       [=](Kit& k)
       {
           k.vac_tail = true;
           ops_check(k);
           k.fail("check", k.vac_loc);
       });
    lc("seq_a3_cond_check", "`c ? s : t` is a sequence: with `c` true it is the first arm",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"c", k.i32}})};
           k.req(f, k.eq(k.F(f, 0), k.num(k.i32, "1")));
           const Expr* pick {k.cond(k.tb(k.pv(f, 0)), seq_a3_of(k, k.i32, {"1"}), seq_a3_of(k, k.i32, {"2"}))};
           f->body = k.blk({k.chk(k.b.seq_eq(pick, seq_a3_of(k, k.i32, {"1"}), "s == t", k.at()))});
           k.done(f);
       });
    lc("seq_a3_cond_check_wrong_arm", "the same asks for the second arm: the check fails",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"c", k.i32}})};
           k.req(f, k.eq(k.F(f, 0), k.num(k.i32, "1")));
           const Expr* pick {k.cond(k.tb(k.pv(f, 0)), seq_a3_of(k, k.i32, {"1"}), seq_a3_of(k, k.i32, {"2"}))};
           const Stmt* c {k.chk(k.b.seq_eq(pick, seq_a3_of(k, k.i32, {"2"}), "s == t", k.at()))};
           f->body = k.blk({c});
           k.done(f);
           k.fail("check", c->loc);
       });

    // ---- item 5: each partial operation has its row, at the operation ----
    // an expression statement is code: each operation goes in a `check` instead
    const auto row_check = [](const char* name, const char* doc, int which, const char* count)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               Function* f {k.fn("f", k.vd)};
               const Expr* s {seq_a3_of(k, k.i32, {"1", "2"})};
               const Expr* n {k.num(k.i32, count)};
               const Expr* op {nullptr};
               const Expr* whole {nullptr};
               if (which == 0)
               {
                   op = k.b.seq_at(s, n, "cerastes_seq_at(s, n)", k.at());
                   whole = k.eq(op, k.num(k.i32, "0"));
               }
               else
               {
                   op = which == 1 ? k.b.seq_take(s, n, "cerastes_seq_take(s, n)", k.at())
                                   : k.b.seq_drop(s, n, "cerastes_seq_drop(s, n)", k.at());
                   whole = k.b.seq_eq(op, seq_a1_empty(k, k.i32), "s == t", k.at());
               }
               f->body = k.blk({k.chk(whole)});
               k.done(f);
               k.fail("out-of-bounds", op->loc);
           });
    };
    row_check("seq_a3_at_past_end_fail",
              "`cerastes_seq_at(of(1, 2), 2)`: one row at the operation (the check on the default 0 holds)", 0, "2");
    row_check("seq_a3_at_negative_fail", "`cerastes_seq_at(of(1, 2), -1)`: the lower bound of the same row", 0, "-1");
    row_check("seq_a3_take_past_len_fail", "`cerastes_seq_take(of(1, 2), 3)`", 1, "3");
    row_check("seq_a3_take_negative_fail", "`cerastes_seq_take(of(1, 2), -1)`", 1, "-1");
    row_check("seq_a3_drop_past_len_fail", "`cerastes_seq_drop(of(1, 2), 3)`", 2, "3");
    row_check("seq_a3_drop_negative_fail", "`cerastes_seq_drop(of(1, 2), -1)`", 2, "-1");
    lc("seq_a3_len_as_count",
       "`take(s, len(s))` and `drop(s, len(s))` with the length exact as the count: no `conversion` row, the item 5 row holds",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const auto s {[&]()
                         {
                             return seq_a3_of(k, k.i32, {"1", "2"});
                         }};
           f->body =
               k.blk({k.chk(k.b.seq_eq(k.b.seq_take(s(), seq_a3_len(k, s(), true), "cerastes_seq_take(s, len)", k.at()),
                                       s(), "s == t", k.at())),
                      k.chk(k.b.seq_eq(k.b.seq_drop(s(), seq_a3_len(k, s(), true), "cerastes_seq_drop(s, len)", k.at()),
                                       seq_a1_empty(k, k.i32), "s == t", k.at()))});
           k.done(f);
       });
    lc("seq_a3_rows_at_the_boundaries",
       "the last index, the count len and the count 0 hold: `at(s, len - 1)`, `take(s, len)`, `drop(s, len)`, `take(s, 0)`, `drop(s, 0)`",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Type i {k.i32};
           const auto s {[&]()
                         {
                             return seq_a3_of(k, i, {"1", "2"});
                         }};
           f->body = k.blk({k.chk(k.eq(k.b.seq_at(s(), k.num(i, "1"), "cerastes_seq_at(s, 1)", k.at()), k.num(i, "2"))),
                            k.chk(k.b.seq_eq(k.b.seq_take(s(), k.num(i, "2"), "cerastes_seq_take(s, 2)", k.at()), s(),
                                             "s == t", k.at())),
                            k.chk(k.b.seq_eq(k.b.seq_drop(s(), k.num(i, "2"), "cerastes_seq_drop(s, 2)", k.at()),
                                             seq_a1_empty(k, i), "s == t", k.at())),
                            k.chk(k.b.seq_eq(k.b.seq_take(s(), k.num(i, "0"), "cerastes_seq_take(s, 0)", k.at()),
                                             seq_a1_empty(k, i), "s == t", k.at())),
                            k.chk(k.b.seq_eq(k.b.seq_drop(s(), k.num(i, "0"), "cerastes_seq_drop(s, 0)", k.at()), s(),
                                             "s == t", k.at()))});
           k.done(f);
       });

    // ---- pure functions over sequences (item 7): the implied element range, the guarded row, the measure len(s) ----
    // seq_sc rev(seq_sc s) decreases(len(s)) { return len(s) == 0 ? s : concat(rev(drop(s, 1)), of(at(s, 0))); }  `variant`: 1 `at(s, 1)` (a row fails), 2 `rev(drop(s, 0))` (the measure does not decrease)
    const auto mk_rev = [](Kit& k, int variant)
    {
        const Type sq {k.prog.seq_of(k.i32)};
        Function* f {k.fn("rev", sq, {{"s", sq}})};
        f->pure = true;
        k.dec(f, seq_a3_len(k, k.F(f, 0), true));
        const Expr* rest {
            k.b.seq_drop(k.F(f, 0), k.num(k.i32, variant == 2 ? "0" : "1"), "cerastes_seq_drop(s, 1)", k.at())};
        const Expr* self {k.b.apply(f, {rest}, "rev(cerastes_seq_drop(s, 1))", k.at())};
        const Expr* head {
            k.b.seq_at(k.F(f, 0), k.num(k.i32, variant == 1 ? "1" : "0"), "cerastes_seq_at(s, 0)", k.at())};
        const Expr* one {k.b.seq_one(head, "cerastes_seq_of(int, at)", k.at())};
        f->pure_body = k.cond(seq_a3_len_is(k, k.F(f, 0), "0"), k.F(f, 0),
                              k.b.seq_concat(self, one, "cerastes_seq_concat(a, b)", k.at()));
        k.done(f);
        return std::make_tuple(f, head, self);
    };
    lc("seq_a3_reverse",
       "a recursive sequence-valued `pure` function: its implied `requires sq_in` and `ensures sq_in`, the guarded `at` and `drop` rows, the measure len(s); a caller's `check` on the empty argument",
       [=](Kit& k)
       {
           Function* g {std::get<0>(mk_rev(k, 0))};
           Function* f {k.fn("use", k.vd)};
           const Type i {k.i32};
           const Expr* app {k.b.apply(g, {seq_a1_empty(k, i)}, "rev(empty)", k.at())};
           f->body = k.blk({k.chk(k.b.seq_eq(app, seq_a1_empty(k, i), "s == t", k.at()))});
           k.done(f);
       });
    lc("seq_a3_reverse_at_wrong_index_fail",
       "the body reads `at(s, 1)` where only `len(s) != 0` is known: the row fails at the operation, once",
       [=](Kit& k)
       {
           const auto r {mk_rev(k, 1)};
           k.fail("out-of-bounds", std::get<1>(r)->loc);
       });
    lc("seq_a3_reverse_measure_fail",
       "the recursion on `drop(s, 0)`: the measure len(s) does not decrease, at the call",
       [=](Kit& k)
       {
           const auto r {mk_rev(k, 2)};
           k.fail("termination", std::get<2>(r)->loc);
       });

    // signed char sum of a sequence: the element range of the parameter is what bounds the sum (item 4), the length is exact in the measure and a comparison and gets its row in the `ensures`
    // int sum(seq_sc s) requires(len(s) < 1000) ensures(r, -128 * (int)len(s) <= r && r <= `hi` * (int)len(s)) decreases(len(s))
    //     { return len(s) == 0 ? 0 : at(s, 0) + sum(drop(s, 1)); }
    const auto mk_sum = [](Kit& k, const char* hi, bool bounded)
    {
        const Type sq {k.prog.seq_of(k.i8)};
        Function* f {k.fn("sum", k.i32, {{"s", sq}})};
        f->pure = true;
        if (bounded)
        {
            k.req(f, k.lt(seq_a3_len(k, k.F(f, 0), true), k.num(k.u64, "1000")));
        }
        const Expr* n {k.cv(k.i32, seq_a3_len(k, k.F(f, 0), false))};
        k.ens(f, k.land(k.le(k.mul(k.num(k.i32, "-128"), n), k.R(f)), k.le(k.R(f), k.mul(k.num(k.i32, hi), n))));
        k.dec(f, seq_a3_len(k, k.F(f, 0), true));
        const Expr* rest {k.b.seq_drop(k.F(f, 0), k.num(k.i32, "1"), "cerastes_seq_drop(s, 1)", k.at())};
        const Expr* self {k.b.apply(f, {rest}, "sum(cerastes_seq_drop(s, 1))", k.at())};
        const Expr* head {k.cv(k.i32, k.b.seq_at(k.F(f, 0), k.num(k.i32, "0"), "cerastes_seq_at(s, 0)", k.at()))};
        f->pure_body = k.cond(seq_a3_len_is(k, k.F(f, 0), "0"), k.num(k.i32, "0"), k.add(head, self));
        k.done(f);
        return f;
    };
    lc("seq_a3_sum",
       "a sum over a sequence of signed char: the bound `-128 * len <= r <= 127 * len` holds because the implied `requires` gives every element its range",
       [=](Kit& k)
       {
           mk_sum(k, "127", true);
       });
    lc("seq_a3_sum_wrong_bound_fail",
       "the same with 126: the element range is not over-assumed, the postcondition fails at the `return`",
       [=](Kit& k)
       {
           Function* g {mk_sum(k, "126", true)};
           k.fail("postcondition", g->pure_body->loc);
       });
    lc("seq_a3_sum_applied",
       "a caller applies the sum to `of(1, 2)`: the implied `requires` of the argument and the value clause are rows, and the callee's `ensures` is the fact (len 2)",
       [=](Kit& k)
       {
           Function* g {mk_sum(k, "127", true)};
           Function* f {k.fn("use", k.vd)};
           const Expr* app {k.b.apply(g, {seq_a3_of(k, k.i8, {"1", "2"})}, "sum(of(1, 2))", k.at())};
           f->body = k.blk({k.chk(k.le(app, k.num(k.i32, "254")))});
           k.done(f);
       });

    // the length as a result: a non-exact length gets its row
    const auto mk_len_fn = [](Kit& k, bool bounded)
    {
        const Type sq {k.prog.seq_of(k.i32)};
        Function* f {k.fn("length", k.u64, {{"s", sq}})};
        f->pure = true;
        if (bounded)
        {
            k.req(f, k.lt(seq_a3_len(k, k.F(f, 0), true), k.num(k.u64, "1000")));
        }
        const Expr* len {seq_a3_len(k, k.F(f, 0), false)};
        f->pure_body = len;
        k.done(f);
        return len;
    };
    lc("seq_a3_len_returned", "`return len(s)` with `requires(len(s) < 1000)`: the length fits `size_t`",
       [=](Kit& k)
       {
           mk_len_fn(k, true);
       });
    lc("seq_a3_len_returned_unbounded_fail", "`return len(s)` with no bound: one `conversion` row, at the length",
       [=](Kit& k)
       {
           const Expr* len {mk_len_fn(k, false)};
           k.fail("conversion", len->loc);
       });

    // a sequence in a contract of an ordinary function and in a loop invariant: a nullary `pure` function names a sequence
    const auto mk_tbl = [](Kit& k)
    {
        const Type sq {k.prog.seq_of(k.i32)};
        Function* f {k.fn("tbl", sq)};
        f->pure = true;
        f->pure_body = seq_a3_of(k, k.i32, {"5", "6", "7"});
        k.done(f);
        return f;
    };
    lc("seq_a3_contract", "an ordinary function whose `requires` holds `len(tbl()) == 3 && at(tbl(), 2) == 7`",
       [=](Kit& k)
       {
           Function* t {mk_tbl(k)};
           Function* f {k.fn("use", k.vd)};
           const Expr* app1 {k.b.apply(t, {}, "tbl()", k.at())};
           const Expr* app2 {k.b.apply(t, {}, "tbl()", k.at())};
           k.req(f, k.land(seq_a3_len_is(k, app1, "3"),
                           k.eq(k.b.seq_at(app2, k.num(k.i32, "2"), "cerastes_seq_at(tbl(), 2)", k.at()),
                                k.num(k.i32, "7"))));
           f->body = k.blk({});
           k.done(f);
           k.text_checks.push_back(
               [](const std::string& vpr) -> std::string
               {
                   // fact (i) of a sequence-valued application in `f__wf` (an application's range fact)
                   return vpr.find("requires sq_in(hva_f_use__1__pf_tbl__0_pre(), (-2147483648), 2147483647)") ==
                                  std::string::npos
                              ? "the definition check does not assume the element range of the application"
                              : "";
               });
       });
    lc("seq_a3_contract_at_fail",
       "`requires(at(tbl(), 3) > 0)`: the row fails at the operation, in the contract's well-formedness",
       [=](Kit& k)
       {
           Function* t {mk_tbl(k)};
           Function* f {k.fn("use", k.vd)};
           const Expr* app {k.b.apply(t, {}, "tbl()", k.at())};
           const Expr* at {k.b.seq_at(app, k.num(k.i32, "3"), "cerastes_seq_at(tbl(), 3)", k.at())};
           k.req(f, k.gt(at, k.num(k.i32, "0")));
           f->body = k.blk({});
           k.done(f);
           k.fail("out-of-bounds", at->loc);
       });
    lc("seq_a3_guarded_row",
       "`len(s) != 0 && at(s, 0) > 0` in a `requires` of a function over a `pure` function's sequence: the row holds under the `&&` guard",
       [=](Kit& k)
       {
           Function* t {mk_tbl(k)};
           Function* f {k.fn("use", k.vd, {{"i", k.i32}})};
           const Expr* a1 {k.b.apply(t, {}, "tbl()", k.at())};
           const Expr* a2 {k.b.apply(t, {}, "tbl()", k.at())};
           const Expr* at {k.b.seq_at(a2, k.F(f, 0), "cerastes_seq_at(tbl(), i)", k.at())};
           k.req(f, k.land(k.land(k.ge(k.F(f, 0), k.num(k.i32, "0")),
                                  k.b.binary(BinaryOp::Lt, k.cv(k.u64, k.F(f, 0)), seq_a3_len(k, a1, true), k.at())),
                           k.gt(at, k.num(k.i32, "0"))));
           f->body = k.blk({});
           k.done(f);
       });
    lc("seq_a3_unguarded_row_fail", "the same without the guard: the row fails at the operation",
       [=](Kit& k)
       {
           Function* t {mk_tbl(k)};
           Function* f {k.fn("use", k.vd, {{"i", k.i32}})};
           const Expr* a2 {k.b.apply(t, {}, "tbl()", k.at())};
           const Expr* at {k.b.seq_at(a2, k.F(f, 0), "cerastes_seq_at(tbl(), i)", k.at())};
           k.req(f, k.gt(at, k.num(k.i32, "0")));
           f->body = k.blk({});
           k.done(f);
           k.fail("out-of-bounds", at->loc);
       });
    const auto mk_loop = [=](Kit& k, const char* index)
    {
        Function* t {mk_tbl(k)};
        Function* f {k.fn("use", k.vd)};
        Var* i {k.local(f, "i", k.i32)};
        const Expr* app {k.b.apply(t, {}, "tbl()", k.at())};
        const Expr* at {k.b.seq_at(app, k.num(k.i32, index), "cerastes_seq_at(tbl(), n)", k.at())};
        f->body = k.blk(
            {k.decl(i, k.num(k.i32, "0")),
             k.whl(k.lt(k.v(i), k.num(k.i32, "3")),
                   {k.cl(k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))),
                    k.cl(k.eq(at, k.num(k.i32, "5")))},
                   {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
        k.done(f);
        return at;
    };
    lc("seq_a3_loop_invariant",
       "a loop whose invariant holds `at(tbl(), 0) == 5`: the row holds at entry and at the back edge",
       [=](Kit& k)
       {
           mk_loop(k, "0");
       });
    lc("seq_a3_loop_invariant_at_fail",
       "the invariant `at(tbl(), 3) == 5`: the row fails at entry (the head then assumes it false: the back edge is vacuous)",
       [=](Kit& k)
       {
           const Expr* at {mk_loop(k, "3")};
           k.fail_only("out-of-bounds", at->loc, 2U, 0U);
       });

    // ---- the branches of A1 (audit A1, SF1): each is pinned by a case, so that a mutant that drops one fails the self-test ----
    // `ltype` and `type_name`: the sequence is printed `Seq[Int]` in a formal, a result and a ghost function
    lc("seq_a3_types_printed",
       "a `pure` function over a sequence: the formal and the result are `Seq[Int]` (ltype, type_name), the default of its guarded self-application is `sq_empty()` (inv_dummy)",
       [=](Kit& k)
       {
           const Type sq {k.prog.seq_of(k.i32)};
           Function* f {k.fn("rev", sq, {{"s", sq}})};
           f->pure = true;
           k.dec(f, seq_a3_len(k, k.F(f, 0), true));
           const Expr* rest {k.b.seq_drop(k.F(f, 0), k.num(k.i32, "1"), "cerastes_seq_drop(s, 1)", k.at())};
           const Expr* self {k.b.apply(f, {rest}, "rev(cerastes_seq_drop(s, 1))", k.at())};
           f->pure_body = k.cond(seq_a3_len_is(k, k.F(f, 0), "0"), k.F(f, 0), self);
           k.done(f);
           k.text_checks.push_back(
               [](const std::string& vpr) -> std::string
               {
                   const std::string head {"function pf_rev__0(p_s__0: Seq[Int]): Seq[Int]"};
                   if (vpr.find(head) == std::string::npos)
                   {
                       return "the function's formal and result are not printed `Seq[Int]`";
                   }
                   if (vpr.find("pf_rev__0(sq_drop(p_s__0, 1)) : sq_empty()") == std::string::npos)
                   {
                       return "the default of the guarded self-application is not `sq_empty()`";
                   }
                   if (vpr.find("method pf_rev__0__wf(p_s__0: Seq[Int], res: Seq[Int])") == std::string::npos)
                   {
                       return "the formals of the definition check are not printed `Seq[Int]`";
                   }
                   // item 4: the implied `requires` of the parameter and `ensures` of the result, no result tag (site: a `pure` formal's range line and result)
                   if (vpr.find(
                           "  requires sq_in(p_s__0, (-2147483648), 2147483647)\n  ensures sq_in(result, (-2147483648), 2147483647)\n") ==
                           std::string::npos ||
                       vpr.find("cerastes:result") != std::string::npos)
                   {
                       return "the implied `requires`/`ensures` of the sequence parameter and result are not the lines of record 0074 item 4, or the result carries a tag";
                   }
                   // the definition check assumes both (the `__wf` formals and result), and fact (i) of the self-application
                   if (vpr.find(
                           "  requires sq_in(p_s__0, (-2147483648), 2147483647)\n  requires sq_in(res, (-2147483648), 2147483647)\n  requires sq_in(hva_pf_rev__0__pf_rev__0_pre(") ==
                       std::string::npos)
                   {
                       return "the definition check does not assume the element range of the parameter, the result and the application";
                   }
                   return "";
               });
       });
    lc("seq_a3_prelude_printed_once_when_used",
       "a program with no sequence prints no `sq_` function; one with a sequence prints the eight, once",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.chk(seq_a3_len_is(k, seq_a3_of(k, k.i32, {"1"}), "1"))});
           k.done(f);
           k.text_checks.push_back(
               [](const std::string& vpr) -> std::string
               {
                   size_t n {0U};
                   for (const char* name :
                        {"function sq_empty(", "function sq_one(", "function sq_len(", "function sq_at(",
                         "function sq_cat(", "function sq_take(", "function sq_drop(", "function sq_in("})
                   {
                       const size_t at {vpr.find(name)};
                       if (at == std::string::npos || vpr.find(name, at + 1U) != std::string::npos)
                       {
                           return std::string("the prelude function is not printed exactly once: ") + name;
                       }
                       ++n;
                   }
                   return n == 8U ? "" : "the prelude block does not hold eight functions";
               });
       });
    lc("seq_a3_no_sequence_no_prelude", "an ordinary program holds no `sq_` function (its Viper is as it was)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.chk(k.eq(k.num(k.i32, "1"), k.num(k.i32, "1")))});
           k.done(f);
           k.text_checks.push_back(
               [](const std::string& vpr) -> std::string
               {
                   return vpr.find("sq_") == std::string::npos ? "" : "an `sq_` name in a program with no sequence";
               });
       });
    // the guards of the sites that range-check an integer parameter, result or loop local: a method with a sequence parameter or result, and a loop that assigns a sequence local (audit A1, SF2)
    ru("seq_a3_raw_method_parameter", "a method with a sequence parameter reached lowering",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"s", k.prog.seq_of(k.i32)}})};
           f->body = k.blk({});
           k.done(f);
       });
    ru("seq_a3_raw_method_result", "a method with a sequence result reached lowering",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.prog.seq_of(k.i32))};
           f->body = k.blk({});
           k.done(f);
       });
    ru("seq_a3_raw_loop_local", "a loop assigns the local `x` of a sequence type",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* x {k.local(f, "x", k.prog.seq_of(k.i32))};
           Var* i {k.local(f, "i", k.i32)};
           f->body =
               k.blk({k.decl(x, seq_a1_empty(k, k.i32)), k.decl(i, k.num(k.i32, "0")),
                      k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                            k.blk({k.asg(x, seq_a1_empty(k, k.i32)), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
       });
    // `dummy_value`: a local of a sequence type with no value (a ghost local is Part G's)
    ru("seq_a3_raw_dummy_value", "reached the dummy value of a scalar",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* x {k.local(f, "x", k.prog.seq_of(k.i32))};
           f->body = k.blk({k.decl(x, nullptr)});
           k.done(f);
       });
    // `cell_suffix`, `use_cell_type`, `element_range`, `fkey`: a sequence is never in memory
    const auto cell_of_seq = [](Kit& k)
    {
        Function* f {k.fn("f", k.vd)};
        Var* x {k.cell(f, "x", k.prog.seq_of(k.i32))};
        f->body = k.blk({k.decl(x, nullptr)});
        k.done(f);
    };
    ru("seq_a3_raw_cell_suffix", "a sequence has no cell", cell_of_seq);
    ru("seq_a3_raw_use_cell_type", "a cell of a sequence type", cell_of_seq);
    const auto read_through_pointer = [](Kit& k)
    {
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.prog.seq_of(k.i32))}})};
        f->body = k.blk({k.es(k.deref(k.pv(f, 0)))});
        k.done(f);
    };
    // `element_range`'s own branch sits behind `use_cell_type`'s on every path a program can reach it by (a pointer to a sequence, a structure with a sequence member, an array of sequences: each reports
    // "a cell of a sequence type" first), so the pin of that branch is use_cell_type's case above
    ru("seq_a3_raw_fkey", "a sequence reached a site that names one cell field for it", read_through_pointer);
    // `closed_expr`: a named constant's initializer holds no sequence
    ru("seq_a3_raw_closed_expr", "or sequence in the initializer of a named constant",
       [=](Kit& k)
       {
           k.nc("c", k.u64, seq_a3_len(k, seq_a1_empty(k, k.i32), true), "0");
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({});
           k.done(f);
       });
    // the other seven kinds under the same label list
    for (const char* which : {"one", "at", "cat", "take", "drop", "eq"})
    {
        const std::string w {which};
        ru("seq_a3_raw_closed_expr_" + w, "or sequence in the initializer of a named constant",
           [=](Kit& k)
           {
               const Expr* e {nullptr};
               const Expr* s {seq_a1_one(k, "1")};
               if (w == "one")
               {
                   e = k.b.seq_eq(s, s, "s == t", k.at());
               }
               else if (w == "at")
               {
                   e = k.eq(k.b.seq_at(s, k.num(k.i32, "0"), "cerastes_seq_at(s, 0)", k.at()), k.num(k.i32, "1"));
               }
               else if (w == "cat")
               {
                   e = k.b.seq_eq(k.b.seq_concat(s, s, "cerastes_seq_concat(s, s)", k.at()), s, "s == t", k.at());
               }
               else if (w == "take")
               {
                   e = k.b.seq_eq(k.b.seq_take(s, k.num(k.i32, "0"), "cerastes_seq_take(s, 0)", k.at()), s, "s == t",
                                  k.at());
               }
               else if (w == "drop")
               {
                   e = k.b.seq_eq(k.b.seq_drop(s, k.num(k.i32, "0"), "cerastes_seq_drop(s, 0)", k.at()), s, "s == t",
                                  k.at());
               }
               else
               {
                   e = k.b.seq_eq(s, s, "s == t", k.at());
               }
               k.nc("c", k.bl, e, "true");
               Function* f {k.fn("f", k.vd)};
               f->body = k.blk({});
               k.done(f);
           });
    }
    // item 11's element mismatch at SeqEq and SeqCat, in a `pure` body and a contract (audit A1, N7)
    rc("seq_a3_rej_cat_of_int_and_long_in_contract",
       "a concatenation of operands that are not two sequences of one type",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.b.seq_eq(k.b.seq_concat(seq_a1_empty(k, k.i64), seq_a1_empty(k, k.i32),
                                              "cerastes_seq_concat(s, t)", k.at()),
                               seq_a1_empty(k, k.i64), "s == t", k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("seq_a3_rej_eq_of_int_and_unsigned", "an equality of sequences whose operands are not two sequences of one type",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.b.seq_eq(seq_a1_empty(k, k.i32), seq_a1_empty(k, k.u32), "s == t", k.at()));
           f->body = k.blk({});
           k.done(f);
       });

    // ---- the checker's rules (items 2, 3, 6, 11) ----
    rc("seq_a3_rej_exact_length_in_arithmetic",
       "the length of a sequence marked exact outside an operand of a comparison, the index or count",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk(
               {k.chk(k.lt(k.add(seq_a3_len(k, seq_a1_empty(k, k.i32), true), k.num(k.u64, "1")), k.num(k.u64, "9")))});
           k.done(f);
       });
    rc("seq_a3_rej_exact_length_converted",
       "the length of a sequence marked exact outside an operand of a comparison, the index or count",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body =
               k.blk({k.chk(k.lt(k.cv(k.u128, seq_a3_len(k, seq_a1_empty(k, k.i32), true)), k.num(k.u128, "9")))});
           k.done(f);
       });
    rc("seq_a3_rej_exact_length_as_value",
       "the length of a sequence marked exact outside an operand of a comparison, the index or count",
       [=](Kit& k)
       {
           Function* f {k.fn("length", k.u64, {{"s", k.prog.seq_of(k.i32)}})};
           f->pure = true;
           f->pure_body = seq_a3_len(k, k.F(f, 0), true);
           k.done(f);
       });
    rc("seq_a3_rej_cat_of_two_element_types", "a concatenation of operands that are not two sequences of one type",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.chk(k.b.seq_eq(
               k.b.seq_concat(seq_a1_empty(k, k.i32), seq_a1_empty(k, k.i64), "cerastes_seq_concat(s, t)", k.at()),
               seq_a1_empty(k, k.i32), "s == t", k.at()))});
           k.done(f);
       });
    rc("seq_a3_rej_eq_of_two_element_types",
       "an equality of sequences whose operands are not two sequences of one type",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.chk(k.b.seq_eq(seq_a1_empty(k, k.i32), seq_a1_empty(k, k.i64), "s == t", k.at()))});
           k.done(f);
       });
    rc("seq_a3_rej_result_of_an_ordinary_function", "which only a `pure` function may return",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.prog.seq_of(k.i32))};
           f->body = k.blk({});
           k.done(f);
       });
    rc("seq_a3_rej_in_assert", "a sequence expression in code, a loop condition, a constant or a case value",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.asrt(k.b.seq_eq(seq_a1_empty(k, k.i32), seq_a1_empty(k, k.i32), "s == t", k.at()))});
           k.done(f);
       });
    rc("seq_a3_rej_local", "a sequence value from a node that is none of the operations",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* x {k.local(f, "x", k.prog.seq_of(k.i32))};
           f->body = k.blk({k.chk(k.b.seq_eq(k.v(x), k.v(x), "s == t", k.at()))});
           k.done(f);
       });
}

int check_sequence_plumbing()
{
    int bad {0};
    auto expect = [&](bool ok, const char* what)
    {
        if (!ok)
        {
            std::fprintf(stderr, "FAIL (sequence plumbing) %s\n", what);
            ++bad;
        }
    };
    Kit k;
    const Type si32 {k.prog.seq_of(k.i32)};
    const Type si32b {k.prog.seq_of(k.i32)};
    const Type si64 {k.prog.seq_of(k.i64)};
    const Type su32 {k.prog.seq_of(k.u32)};
    expect(si32.is_seq() && !si32.is_int() && !si32.is_ptr() && !si32.is_array() && !si32.is_struct() &&
               si32.element != nullptr,
           "seq_of builds a Kind::Seq type with its element");
    expect(si32 == si32b && si32.element == si32b.element,
           "two seq_of(int) are one type and share the interned element");
    expect(si32 != si64 && si32 != su32 && !(si32 == si64),
           "T1: Seq(int) differs from Seq(long) and from Seq(unsigned int)");
    expect(si32 != k.i32 && si32 != k.bl && si32 != k.prog.pointer_to(k.i32) && si32 != Type::void_type(),
           "a sequence is no integer, bool, pointer or void");
    expect(si32.str() == "cerastes_seq(int)" && si64.str() == "cerastes_seq(long)", "Type::str spells cerastes_seq(T)");
    bool threw {false};
    try
    {
        k.prog.seq_of(k.bl);
    }
    catch (const std::logic_error&)
    {
        threw = true;
    }
    expect(threw, "seq_of refuses a bool element");
    threw = false;
    try
    {
        k.prog.seq_of(k.prog.seq_of(k.i32));
    }
    catch (const std::logic_error&)
    {
        threw = true;
    }
    expect(threw, "seq_of refuses a sequence element");
    threw = false;
    try
    {
        k.prog.seq_of(k.en("E", 32, true, "0", "2"));
    }
    catch (const std::logic_error&)
    {
        threw = true;
    }
    expect(threw, "seq_of refuses an enumeration element");

    // the Builder functions and their types
    Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.i32)}})};
    const Expr* e {seq_a1_empty(k, k.i32)};
    const Expr* one {seq_a1_one(k, "7")};
    const Expr* len {k.b.seq_len(one, k.u64, "len", k.at())};
    const Expr* at {k.b.seq_at(one, k.num(k.i32, "0"), "at", k.at())};
    const Expr* cat {k.b.seq_concat(e, one, "cat", k.at())};
    const Expr* take {k.b.seq_take(cat, k.num(k.i32, "1"), "take", k.at())};
    const Expr* drop {k.b.seq_drop(cat, k.num(k.i32, "1"), "drop", k.at())};
    const Expr* eqq {k.b.seq_eq(take, drop, "eq", k.at())};
    expect(e->kind == Expr::Kind::SeqEmpty && e->type == si32 && e->a == nullptr && e->b == nullptr &&
               e->c == nullptr && e->args.empty(),
           "seq_empty: kind, type, no operand");
    expect(one->kind == Expr::Kind::SeqOne && one->type == si32 && one->a != nullptr && one->b == nullptr &&
               one->c == nullptr,
           "seq_one: type is the sequence of the element's type, operand in a only");
    expect(len->kind == Expr::Kind::SeqLen && len->type == k.u64 && len->a == one && len->b == nullptr,
           "seq_len: the given size type, operand in a");
    expect(at->kind == Expr::Kind::SeqAt && at->type == k.i32 && at->a == one && at->b != nullptr && at->c == nullptr,
           "seq_at: the element type, operands in a and b");
    expect(cat->kind == Expr::Kind::SeqCat && cat->type == si32 && cat->a == e && cat->b == one,
           "seq_concat: the sequence's type, operands in a and b");
    expect(take->kind == Expr::Kind::SeqTake && take->type == si32 && drop->kind == Expr::Kind::SeqDrop &&
               drop->type == si32,
           "seq_take, seq_drop: the sequence's type");
    expect(eqq->kind == Expr::Kind::SeqEq && eqq->type.is_bool() && eqq->a == take && eqq->b == drop &&
               eqq->c == nullptr,
           "seq_eq: bool, operands in a and b");
    expect(
        !len->len_exact && k.b.seq_len(one, k.u64, "len", k.at(), true)->len_exact && !at->len_exact,
        "seq_len: len_exact is false unless the builder is asked (record 0074 item 6: the safe default gets the conversion row)");
    {
        const std::string text {cerastes::viper::sequence_prelude_text()};
        std::vector<std::string> names;
        for (size_t at_pos {text.find("function sq_")}; at_pos != std::string::npos;
             at_pos = text.find("function sq_", at_pos + 1U))
        {
            names.push_back(text.substr(at_pos + 9U, text.find('(', at_pos) - at_pos - 9U));
        }
        expect(names == std::vector<std::string> {"sq_empty", "sq_one", "sq_len", "sq_at", "sq_cat", "sq_take",
                                                  "sq_drop", "sq_in"},
               "the sequence prelude holds exactly the eight functions of record 0074 item 11, in its order");
        size_t decreases {0U};
        for (size_t at_pos {text.find("\n  decreases\n{")}; at_pos != std::string::npos;
             at_pos = text.find("\n  decreases\n{", at_pos + 1U))
        {
            ++decreases;
        }
        expect(decreases == 8U, "each prelude function has its empty `decreases` line");
        expect(text.find("forall x: Int :: { x in s } (x in s) ==> ((lo <= x) && (x <= hi))") != std::string::npos &&
                   text.find("forall i") == std::string::npos,
               "sq_in quantifies over membership, not over an index (S60 (a): the index form made a matching loop)");
    }
    expect(e->c_text == "cerastes_seq_empty(T)" && len->c_text == "len",
           "the builders keep the site's spelling in c_text");

    // reads_heap: a sequence expression reads memory exactly when an operand does
    const Expr* rd {k.b.deref(k.F(f, 0), k.at())};
    const Expr* s_rd {k.b.seq_one(rd, "of(*p)", k.at())};
    expect(!reads_heap(*e) && !reads_heap(*one) && !reads_heap(*eqq) && !reads_heap(*len),
           "reads_heap: a sequence of constants reads no memory");
    expect(reads_heap(*s_rd) && reads_heap(*k.b.seq_len(s_rd, k.u64, "len", k.at())) &&
               reads_heap(*k.b.seq_eq(s_rd, e, "eq", k.at())) && reads_heap(*k.b.seq_concat(e, s_rd, "cat", k.at())) &&
               reads_heap(*k.b.seq_at(e, rd, "at", k.at())) && reads_heap(*k.b.seq_take(e, rd, "take", k.at())),
           "reads_heap: a sequence node over a Deref (in a or in b) reads memory");
    // same_pure_expr: fails closed (never equal), even to itself
    expect(!same_pure_expr(*one, *one), "same_pure_expr: a sequence node is never equal (fail closed)");

    // builders refuse an operand that is no sequence
    threw = false;
    try
    {
        k.b.seq_len(k.num(k.i32, "1"), k.u64, "len", k.at());
    }
    catch (const std::logic_error&)
    {
        threw = true;
    }
    expect(threw, "seq_len refuses an operand that is no sequence");
    return bad;
}

} // namespace
