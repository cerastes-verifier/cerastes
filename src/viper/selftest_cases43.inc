// (included by selftest.cpp) M4.5e2 session 3 (record 0065 items 7 to 10, Part C): annotations.  The cases are named `e2c0_*`.  Sub-step C0 ("silent sites first"): the offset of a range atom is its
// third operand; check.cpp refuses each form Part C will build wherever Part C does not build it, each lowering consumer of a range atom's bounds reports an internal error on a non-zero offset, and
// every refusal has a case that reaches it.  Nothing is accepted that was refused before.  C0a: the VIR operand, the checker's rules.
namespace {

void define_e2c0_check_cases()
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
    // owns_range(p, n) / reads_range(p, n) on parameters (0, 1) of `f`, `off` the offset operand (null: absent)
    auto RA = [=](Kit& k, Function* f, AtomKind kind, int amount, const Expr* off)
    {
        return k.b.range_atom(kind, fx(k, f, 0), fx(k, f, 1), amount, k.at(), off);
    };
    // int p + 1 == q as an int: `(p + 1 == q) ? 1 : 0`
    auto add_cond = [=](Kit& k, Function* f)
    {
        const Expr* pa {k.b.elem_addr(fx(k, f, 0), N(k, "1"), k.at(), ElemForm::Add)};
        return k.cond(k.eq(pa, fx(k, f, 1)), N(k, "1"), N(k, "0"));
    };
    const char* const measure_text {"in a measure (a `decreases`) is Part D's"};
    const char* const count_text {
        "in the count, the offset, the index of an element or a trailing quantifier argument of a contract is not accepted"};
    const char* const base_text {"over a base that is not a pointer parameter"};
    // ---- 1. a function's `decreases` and a loop measure: the new forms are Part D's (one flag, two callers) ----
    rc("e2c0_measure_function_decreases_ptr_diff", measure_text,
       [=](Kit& k)
       {
           // void f(int *p, int *q) decreases(q - p)
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           k.dec(f, k.b.ptr_diff(fx(k, f, 1), fx(k, f, 0), k.i64, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_measure_function_decreases_ptr_add", measure_text,
       [=](Kit& k)
       {
           // void f(int *p) decreases(*(p + 1))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           k.dec(f, k.deref(k.b.elem_addr(fx(k, f, 0), N(k, "1"), k.at(), ElemForm::Add)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_measure_loop_ptr_add", measure_text,
       [=](Kit& k)
       {
           // void f(int *p) { int i = 0; while (i < 2) measure(*(p + 1)) { i = i + 1; } }
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* ea {k.b.elem_addr(k.pn(f->param_var(0)), N(k, "1"), k.at(), ElemForm::Add)};
           f->body = k.blk({k.decl(i, N(k, "0")), k.whl(k.lt(k.v(i), N(k, "2")), {}, {k.cl(k.deref(ea))},
                                                        k.blk({k.asg(i, k.add(k.v(i), N(k, "1")))}))});
           k.done(f);
       });
    rc("e2c0_measure_loop_ordering", measure_text,
       [=](Kit& k)
       {
           // void f(int *p, int *q) { int i = 0; while (i < 2) measure((p < q) ? 1 : 0) { i = i + 1; } }
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* m {k.cond(k.lt(k.pn(f->param_var(0)), k.pn(f->param_var(1))), N(k, "1"), N(k, "0"))};
           f->body = k.blk({k.decl(i, N(k, "0")), k.whl(k.lt(k.v(i), N(k, "2")), {}, {k.cl(m)},
                                                        k.blk({k.asg(i, k.add(k.v(i), N(k, "1")))}))});
           k.done(f);
       });
    // the positive twin: `p[e]` and `*p` in a function's `decreases` are built as before
    lc("e2c0_measure_subscript_still_built",
       "void f(int *p) requires(owns(*p) && *p >= 0) ensures(owns(*p)) decreases(*p): a read in a measure is unchanged",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           const Expr* own {k.b.atom(AtomKind::Owns, fx(k, f, 0), 0, k.at())};
           k.req(f, k.land(own, k.ge(k.deref(fx(k, f, 0)), N(k, "0"))));
           k.ens(f, k.b.atom(AtomKind::Owns, fx(k, f, 0), 0, k.at()));
           k.dec(f, k.deref(fx(k, f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    // ---- 2 and 3. the value form in a contract: a pointer parameter's base alone; no row pointer ----
    rc("e2c0_value_form_result_base", base_text,
       [=](Kit& k)
       {
           // int *f(int *p) ensures(result + 1 == p)
           Function* f {k.fn("f", PI(k), {{"p", PI(k)}})};
           k.ens(f, k.eq(k.b.elem_addr(k.R(f), N(k, "1"), k.at(), ElemForm::Add), fx(k, f, 0)));
           f->body = k.blk({k.ret(k.pn(f->param_var(0)))});
           k.done(f);
       });
    rc("e2c0_value_form_global_base", base_text,
       [=](Kit& k)
       {
           // int g[3]; void f(int *p) requires(g + 1 == p)
           Global* g {k.prog.add_global("g", k.prog.array_of(k.i32, 3U), k.at(), nullptr)};
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           k.req(f, k.eq(k.b.elem_addr(k.b.global_addr(g, k.at()), N(k, "1"), k.at(), ElemForm::Add), fx(k, f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_value_form_global_base_subscript", base_text,
       [=](Kit& k)
       {
           // int g[3]; void f(int *p) requires(&g[1] == p)
           Global* g {k.prog.add_global("g", k.prog.array_of(k.i32, 3U), k.at(), nullptr)};
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           k.req(f, k.eq(k.b.elem_addr(k.b.global_addr(g, k.at()), N(k, "1"), k.at()), fx(k, f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_value_form_member_base", base_text,
       [=](Kit& k)
       {
           // struct W { int a[4]; }; void f(struct W *w, int *q) requires(w->a + 1 == q)
           StructType* W {k.strukt("W", {{"a", k.prog.array_of(k.i32, 4U)}})};
           Function* f {k.fn("f", k.vd, {{"w", k.ptr(k.st(W))}, {"q", PI(k)}})};
           const Expr* member {k.b.member_addr(fx(k, f, 0), 0, k.at())};
           k.req(f, k.eq(k.b.elem_addr(member, N(k, "1"), k.at(), ElemForm::Add), fx(k, f, 1)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_row_pointer_value_form", "the address of a row of an array of arrays in a contract",
       [=](Kit& k)
       {
           // void f(int (*m)[3]) requires(&m[1] == m)
           const Type row {k.ptr(k.prog.array_of(k.i32, 3U))};
           Function* f {k.fn("f", k.vd, {{"m", row}})};
           k.req(f, k.eq(k.b.elem_addr(k.F(f, 0), N(k, "1"), k.at()), k.F(f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_row_pointer_value_form_add", "the address of a row of an array of arrays in a contract",
       [=](Kit& k)
       {
           // void f(int (*m)[3]) requires(m + 1 == m)
           const Type row {k.ptr(k.prog.array_of(k.i32, 3U))};
           Function* f {k.fn("f", k.vd, {{"m", row}})};
           k.req(f, k.eq(k.b.elem_addr(k.F(f, 0), N(k, "1"), k.at(), ElemForm::Add), k.F(f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    // ---- 4. the new forms inside a contract's count, offset, index and quantifier's trailing argument ----
    rc("e2c0_count_ptr_diff", count_text,
       [=](Kit& k)
       {
           // void f(int *p, int *q) requires(owns_range(p, q - p))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0),
                                   k.b.ptr_diff(fx(k, f, 1), fx(k, f, 0), k.i64, k.at()), 0, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_count_ordering", count_text,
       [=](Kit& k)
       {
           // void f(int *p, int *q) requires(owns_range(p, (q < p) ? 1 : 2))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0),
                                   k.cond(k.lt(fx(k, f, 1), fx(k, f, 0)), N(k, "1"), N(k, "2")), 0, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_count_ptr_add", count_text,
       [=](Kit& k)
       {
           // void f(int *p, int *q) requires(owns_range(p, (p + 1 == q) ? 1 : 0))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           const Expr* c {k.cond(k.eq(k.b.elem_addr(fx(k, f, 0), N(k, "1"), k.at(), ElemForm::Add), fx(k, f, 1)),
                                 N(k, "1"), N(k, "0"))};
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), c, 0, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_offset_operand_ptr_add", count_text,
       [=](Kit& k)
       {
           // void f(int *p, int *q) requires(owns_range(p + ((p + 1 == q) ? 1 : 0), 2))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "2"), 0, k.at(), add_cond(k, f)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_offset_operand_ptr_diff", count_text,
       [=](Kit& k)
       {
           // void f(int *p, int *q) requires(owns_range(p + (q - p), 2))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "2"), 0, k.at(),
                                   k.b.ptr_diff(fx(k, f, 1), fx(k, f, 0), k.i64, k.at())));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_index_ptr_diff", count_text,
       [=](Kit& k)
       {
           // void f(int *p, int *q) requires(p[q - p] == 0)
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           const Expr* ix {k.b.ptr_diff(fx(k, f, 1), fx(k, f, 0), k.i64, k.at())};
           k.req(f, k.eq(k.deref(k.b.elem_addr(fx(k, f, 0), ix, k.at())), N(k, "0")));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_forall_trailing_ptr_diff", count_text,
       [=](Kit& k)
       {
           // bool zero_at(int k, const int *p, int m); void f(int *p, int *q) requires(forall zero_at(p, q - p))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           const int id {0};
           const Expr* i {k.b.bound(id, k.i32.int_type, "i", k.at())};
           const std::vector<const Expr*> args {fx(k, f, 0), k.b.ptr_diff(fx(k, f, 1), fx(k, f, 0), k.i32, k.at())};
           const std::vector<Type> ptypes {PI(k), k.i32};
           std::vector<const Expr*> a;
           for (size_t j {0U}; j < args.size(); ++j)
           {
               a.push_back(k.b.forall_arg(id, static_cast<int>(j), ptypes[j], j == 0U ? "p" : "q - p", k.at()));
           }
           const Expr* elem {k.deref(k.b.elem_addr(a[0], i, k.at()))};
           const Expr* body {k.lor(k.lnot(k.land(k.ge_c(i, k.i32, "0"), k.lt(i, a[1]))), k.eq(elem, N(k, "0")))};
           k.req(f, k.b.forall(id, k.i32.int_type, body, args, "forall(zero_at)", "zero_at", k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    // ---- the offset operand's own rules (record 0065 item 8; the count's test; a parameter base; a contract) ----
    rc("e2c0_offset_in_invariant_refused",
       "outside the `requires` and `ensures` of a function (record 0060 item 3; in a loop invariant: M4.5e2's Part D, record 0065 item 1, question 237)",
       [=](Kit& k)
       {
           // void f(int *p, int n) { int i = 0; while (i < 2) invariant(owns_range(p + 1, n)) { i = i + 1; } }
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* at_off {k.b.range_atom(AtomKind::OwnsRange, k.pn(f->param_var(0)), k.pn(f->param_var(1)), -1,
                                              k.at(), N(k, "1"))};
           f->body = k.blk(
               {k.decl(i, N(k, "0")), k.whl(k.lt(k.v(i), N(k, "2")), {k.cl(at_off)}, {k.cl(k.sub(N(k, "2"), k.v(i)))},
                                            k.blk({k.asg(i, k.add(k.v(i), N(k, "1")))}))});
           k.done(f);
       });
    rc("e2c0_offset_negative_constant", "the offset of a range permission atom is a negative constant",
       [=](Kit& k)
       {
           // void f(int *p, int n) requires(owns_range(p + -1, n))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, RA(k, f, AtomKind::OwnsRange, 0, N(k, "-1")));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_offset_bool_type", "the offset of a range permission atom has the type",
       [=](Kit& k)
       {
           // void f(int *p, int n) requires(owns_range(p + true, n))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, RA(k, f, AtomKind::OwnsRange, 0, k.yes()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_offset_reads_memory",
       "the offset of a range permission atom reads memory, names the result or is under `old`",
       [=](Kit& k)
       {
           // void f(int *p, int n, int *q) requires(owns_range(p + *q, n))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}, {"q", PI(k)}})};
           k.req(f, RA(k, f, AtomKind::OwnsRange, 0, k.deref(fx(k, f, 2))));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_offset_names_result",
       "the offset of a range permission atom reads memory, names the result or is under `old`",
       [=](Kit& k)
       {
           // int f(int *p, int n) requires(owns_range(p, n)) ensures(owns_range(p + result, n))
           Function* f {k.fn("f", k.i32, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, RA(k, f, AtomKind::OwnsRange, 0, nullptr));
           k.ens(f, RA(k, f, AtomKind::OwnsRange, 0, k.R(f)));
           f->body = k.blk({k.ret(N(k, "0"))});
           k.done(f);
       });
    rc("e2c0_offset_on_row_base", "a range permission atom at an offset whose base is not a pointer parameter",
       [=](Kit& k)
       {
           // void f(int (*m)[3], int n) requires(owns_range(m + 1, n))
           const Type row {k.ptr(k.prog.array_of(k.i32, 3U))};
           Function* f {k.fn("f", k.vd, {{"m", row}, {"n", k.i32}})};
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, k.F(f, 0), fx(k, f, 1), 0, k.at(), N(k, "1")));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_offset_on_global_array", "a range permission atom at an offset whose base is not a pointer parameter",
       [=](Kit& k)
       {
           // int g[3]; void f(void) requires(owns_range(g + 1, 3)): `owns(g)`'s atom, with an offset
           Global* g {k.prog.add_global("g", k.prog.array_of(k.i32, 3U), k.at(), nullptr)};
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, k.b.global_addr(g, k.at()), N(k, "3"), 0, k.at(), N(k, "1")));
           f->body = k.blk({});
           k.done(f);
       });
    // ---- 5. the partner match: the same range at another offset is never a partner ----
    rc("e2c0_partner_offset_differs", "an `ensures` range atom at another offset than its `requires` partner's",
       [=](Kit& k)
       {
           // void f(int *p, int n) requires(owns_range(p, n)) ensures(owns_range(p + 1, n))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, RA(k, f, AtomKind::OwnsRange, 0, nullptr));
           k.ens(f, RA(k, f, AtomKind::OwnsRange, 0, N(k, "1")));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_partner_offset_differs_reversed",
       "an `ensures` range atom at another offset than its `requires` partner's",
       [=](Kit& k)
       {
           // void f(int *p, int n) requires(owns_range(p + 1, n)) ensures(owns_range(p, n))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, RA(k, f, AtomKind::OwnsRange, 0, N(k, "1")));
           k.ens(f, RA(k, f, AtomKind::OwnsRange, 0, nullptr));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_partner_offset_differs_two_constants",
       "an `ensures` range atom at another offset than its `requires` partner's",
       [=](Kit& k)
       {
           // requires(owns_range(p + 1, n)) ensures(owns_range(p + 2, n))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, RA(k, f, AtomKind::OwnsRange, 0, N(k, "1")));
           k.ens(f, RA(k, f, AtomKind::OwnsRange, 0, N(k, "2")));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_partner_offset_differs_symbolic",
       "an `ensures` range atom at another offset than its `requires` partner's",
       [=](Kit& k)
       {
           // requires(owns_range(p + k, n)) ensures(owns_range(p + n, n))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}, {"k", k.i32}})};
           k.req(f, RA(k, f, AtomKind::OwnsRange, 0, fx(k, f, 2)));
           k.ens(f, RA(k, f, AtomKind::OwnsRange, 0, fx(k, f, 1)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2c0_partner_reads_offset_differs", "an `ensures` range atom at another offset than its `requires` partner's",
       [=](Kit& k)
       {
           // requires(reads_range(p, n)) ensures(reads_range(p + 1, n))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, RA(k, f, AtomKind::ReadsRange, 0, nullptr));
           k.ens(f, RA(k, f, AtomKind::ReadsRange, 0, N(k, "1")));
           f->body = k.blk({});
           k.done(f);
       });
    // `p + 0` is `p`: the Builder drops a constant-zero offset to absent (record 0065 item 8), so the atom, its spelling and the Viper are the plain atom's byte for byte.  The two cases are one program
    // each (the second written with the zero offset in both clauses, the first plain): their files are compared by the proof of C0a
    lc("e2c0_zero_offset_plain",
       "void f(int *p, int n) requires(owns_range(p, n)) ensures(owns_range(p, n)): the plain atom",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, RA(k, f, AtomKind::OwnsRange, 0, nullptr));
           k.ens(f, RA(k, f, AtomKind::OwnsRange, 0, nullptr));
           f->body = k.blk({});
           k.done(f);
       });
    lc("e2c0_partner_offset_zero_equals_absent",
       "void f(int *p, int n) requires(owns_range(p + 0, n)) ensures(owns_range(p, n)): the offset 0 is no offset (the two spellings of the same atom pair)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, RA(k, f, AtomKind::OwnsRange, 0, N(k, "0")));
           k.ens(f, RA(k, f, AtomKind::OwnsRange, 0, nullptr));
           f->body = k.blk({});
           k.done(f);
       });
    lc("e2c0_zero_offset_both_clauses",
       "void f(int *p, int n) requires(owns_range(p + 0, n)) ensures(owns_range(p + 0, n)): the zero offset in both clauses is the plain program",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, RA(k, f, AtomKind::OwnsRange, 0, N(k, "0")));
           k.ens(f, RA(k, f, AtomKind::OwnsRange, 0, N(k, "0")));
           f->body = k.blk({});
           k.done(f);
       });
    // C3 Step B3 lifts the marker refusal: the marked rows follow the bounds (cases e2c3b3_marker_*); the rejection case e2c0_marker_offset_refused is replaced by them
    // ---- 8. a `pure` function's own contract and body ----
    rc("e2c0_pure_own_contract_offset", "a range atom at an offset in the contract of the `pure` function",
       [=](Kit& k)
       {
           // pure int g(int *p, int n) requires(reads_range(p + 1, n)) { return 0; }
           Function* f {k.fn("g", k.i32, {{"p", PI(k)}, {"n", k.i32}})};
           f->pure = true;
           f->pure_body = N(k, "0");
           k.req(f, RA(k, f, AtomKind::ReadsRange, 0, N(k, "1")));
           k.done(f);
       });
    rc("e2c0_pure_own_requires_ptr_add", "of the `pure` function 'g' is M4.5f1's",
       [=](Kit& k)
       {
           // pure int g(int *p, int *q) requires(p + 1 == q) { return 0; }
           Function* f {k.fn("g", k.i32, {{"p", PI(k)}, {"q", PI(k)}})};
           f->pure = true;
           f->pure_body = N(k, "0");
           k.req(f, k.eq(k.b.elem_addr(fx(k, f, 0), N(k, "1"), k.at(), ElemForm::Add), fx(k, f, 1)));
           k.done(f);
       });
    rc("e2c0_pure_own_ensures_ordering", "of the `pure` function 'g' is M4.5f1's",
       [=](Kit& k)
       {
           // pure int g(int *p, int *q) ensures(p < q) { return 0; }
           Function* f {k.fn("g", k.i32, {{"p", PI(k)}, {"q", PI(k)}})};
           f->pure = true;
           f->pure_body = N(k, "0");
           k.ens(f, k.lt(fx(k, f, 0), fx(k, f, 1)));
           k.done(f);
       });
    rc("e2c0_pure_own_requires_ptr_diff", "of the `pure` function 'g' is M4.5f1's",
       [=](Kit& k)
       {
           // pure int g(int *p, int *q) requires(q - p == 1) { return 0; }
           Function* f {k.fn("g", k.i32, {{"p", PI(k)}, {"q", PI(k)}})};
           f->pure = true;
           f->pure_body = N(k, "0");
           k.req(f, k.eq(k.b.ptr_diff(fx(k, f, 1), fx(k, f, 0), k.i64, k.at()), k.num(k.i64, "1")));
           k.done(f);
       });
    rc("e2c0_pure_body_ptr_add", "of the `pure` function 'g' is M4.5f1's",
       [=](Kit& k)
       {
           // pure int g(int *p, int *q) { return (p + 1 == q) ? 1 : 0; }
           Function* f {k.fn("g", k.i32, {{"p", PI(k)}, {"q", PI(k)}})};
           f->pure = true;
           f->pure_body = add_cond(k, f);
           k.done(f);
       });
    // ---- 9. `old` over a pointer formed by arithmetic ----
    rc("e2c0_old_ptr_add", "`old` of a pointer value formed by arithmetic",
       [=](Kit& k)
       {
           // int *f(int *p) ensures(old(p + 1) == result)
           Function* f {k.fn("f", PI(k), {{"p", PI(k)}})};
           k.ens(f, k.eq(k.old(k.b.elem_addr(fx(k, f, 0), N(k, "1"), k.at(), ElemForm::Add)), k.R(f)));
           f->body = k.blk({k.ret(k.pn(f->param_var(0)))});
           k.done(f);
       });
}

// Sub-step C0b ("silent sites first", the lowering half): every consumer of a range atom's count or base reports an internal error naming itself when the atom is at an offset.  The
// programs are accepted by check_program (the offset is C0a's operand) and lowered as the driver would; a case names the consumer's own site string in `must_contain`, so putting that
// consumer's read back to the raw one fails its case (the mutation).  A program check_program refuses (a `pure` function's own atom at an offset) is lowered raw (`ru`).
void define_e2c0b_cases()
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
    auto RA = [=](Kit& k, Function* f, AtomKind kind, int amount, const Expr* off)
    {
        return k.b.range_atom(kind, fx(k, f, 0), fx(k, f, 1), amount, k.at(), off);
    };
    // void g(int *p, int n) requires(owns_range(p + 1, n) [&& extra]) ensures(owns_range(p + 1, n)) { }
    const auto mk_g = [=](Kit& k, AtomKind kind, const Expr* extra_req) -> Function*
    {
        Function* g {k.fn("g", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        const Expr* ra {RA(k, g, kind, 0, N(k, "1"))};
        k.req(g, extra_req == nullptr ? ra : k.land(ra, extra_req));
        k.ens(g, RA(k, g, kind, 0, N(k, "1")));
        g->body = k.blk({});
        k.done(g);
        return g;
    };
    // void f(int *p, int n) requires(owns_range(p + 1, n)) ensures(owns_range(p + 1, n)) { g(p, n); }
    const auto mk_call = [=](Kit& k)
    {
        Function* g {mk_g(k, AtomKind::OwnsRange, nullptr)};
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        k.req(f, RA(k, f, AtomKind::OwnsRange, 0, N(k, "1")));
        k.ens(f, RA(k, f, AtomKind::OwnsRange, 0, N(k, "1")));
        f->body = k.blkc({k.es(k.call(g, {k.pn(f->param_var(0)), k.pn(f->param_var(1))}))});
        k.done(f);
    };
    // C3 Step B2 builds call_atoms and the call's interval: the two hook cases e2c0b_call_atoms and e2c0b_call_interval (a call of a callee whose range is at an offset) are replaced by this positive case
    // (the callee's range p + 1 is the caller's own); the loud helpers they pinned are gone
    lc("e2c3b2_call_forward_ok",
       "void f(int *p, int n) requires(owns_range(p + 1, n)) ensures(owns_range(p + 1, n)) { g(p, n); } with g the same: the callee's range at an offset is the caller's own; verifies (was e2c0b_call_atoms and e2c0b_call_interval)",
       mk_call);
    // C3 Step B3 builds the loop's range place: the hook case e2c0b_loop_range_place is replaced by the cases e2c3b3_loop_*
    // pure int h(int *a, int n) requires(reads_range(a + 1, n)) { return 0; }  (refused by check_program: a `pure` function's own atom at an offset)
    const auto pure_h = [=](Kit& k, int offset_kind) -> Function*
    {
        Function* h {k.fn("h", k.i32, {{"a", PI(k)}, {"n", k.i32}})};
        h->pure = true;
        h->pure_body = N(k, "0");
        k.req(h, k.b.range_atom(AtomKind::ReadsRange, fx(k, h, 0), fx(k, h, 1), 0, k.at(),
                                offset_kind == 0 ? nullptr : N(k, "1")));
        k.done(h);
        return h;
    };
    // int f(int *p, int n) requires(reads_range(p, n) && h(p, n) == 0) ensures(reads_range(p, n)) { return 0; } : the application in the contract (the pure function's own atom at an offset)
    ru("e2c0b_pure_apply_conjuncts", "reached apply_conjuncts",
       [=](Kit& k)
       {
           Function* h {pure_h(k, 1)};
           Function* f {k.fn("f", k.i32, {{"p", PI(k)}, {"n", k.i32}})};
           const Expr* ap {k.b.apply(h, {fx(k, f, 0), fx(k, f, 1)}, "h(p, n)", k.at())};
           k.req(f, k.land(k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at()),
                           k.eq(ap, N(k, "0"))));
           k.ens(f, k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at()));
           f->body = k.blk({k.ret(N(k, "0"))});
           k.done(f);
       });
    ru("e2c0b_pure_apply_check", "reached apply_check",
       [=](Kit& k)
       {
           Function* h {pure_h(k, 1)};
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at()));
           k.ens(f, k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at()));
           const Expr* ap {k.b.apply(h, {k.pn(f->param_var(0)), k.pn(f->param_var(1))}, "h(p, n)", k.at())};
           f->body = k.blkc({k.chk(k.eq(ap, N(k, "0")))});
           k.done(f);
       });
    ru("e2c0b_pure_apply_inv", "reached apply_inv",
       [=](Kit& k)
       {
           Function* h {pure_h(k, 1)};
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at()));
           k.ens(f, k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at()));
           Var* i {k.local(f, "i", k.i32)};
           const Expr* ap {k.b.apply(h, {k.pn(f->param_var(0)), k.pn(f->param_var(1))}, "h(p, n)", k.at())};
           const Stmt* lp {k.whl(k.lt(k.v(i), N(k, "1")),
                                 {k.cl(k.range(k.v(i), k.i32, "0", "1")), k.cl(k.eq(ap, N(k, "0")))},
                                 {k.cl(k.sub(N(k, "1"), k.v(i)))}, k.blkc({k.incS(i)}))};
           f->body = k.blkc({k.decl(i, N(k, "0")), lp});
           k.done(f);
       });
    ru("e2c0b_pure_own_atom_pf_atom_quants", "reached pf_atom_quants",
       [=](Kit& k)
       {
           pure_h(k, 1);
       });
    // void f(int *p, int n) requires(reads_range(p, n)) ensures(reads_range(p, n) && h(p, n) == 0) {}  with h's own atom at an offset: the ensures' application reaches the callee-side guards (wf_keep_facts #2, built by hand: no hook)
    ru("e2c3b4_guard_callee_atom_in_ensures", "reached wf_keep_facts #2",
       [=](Kit& k)
       {
           Function* h {pure_h(k, 1)};
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at()));
           const Expr* ap {k.b.apply(h, {fx(k, f, 0), fx(k, f, 1)}, "h(p, n)", k.at())};
           k.ens(f, k.land(k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at()),
                           k.eq(ap, N(k, "0"))));
           f->body = k.blk({});
           k.done(f);
       });
    // the rows backstop (C3 Step B1): a range over rows at an offset (record 0065 item 1 rejects row-pointer arithmetic; check_program refuses it, the case is lowered raw).  Built by hand: the test hook that
    // gave every corpus program an offset (a Builder method for the self-test) is gone (audit round C-a, finding 9)
    // int f(int (*a)[3], int n) requires(reads_range(a + 1, n)) ensures(reads_range(a + 1, n)) {}
    ru("e2c3b1_row_at_offset_backstop", "reached lowering (record 0065 item 1: row-pointer arithmetic is rejected)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"a", k.ptr(k.prog.array_of(k.i32, 3U))}, {"n", k.i32}})};
           k.req(f, k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at(), N(k, "1")));
           k.ens(f, k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at(), N(k, "1")));
           f->body = k.blk({});
           k.done(f);
       });
}

// Record 0065 item 8 (Part C0): the offset is an operand of the range atom (`Expr::c`, null = zero); `p + 0` is `p`; partners need equal offsets.  The Builder's product for a range atom with no offset
// (what `owning(n)`'s merge builds, which the encoder keeps at no offset) has none.
int check_range_offsets()
{
    int bad {0};
    auto expect = [&](bool ok, const char* what)
    {
        if (!ok)
        {
            std::fprintf(stderr, "FAIL (range offsets) %s\n", what);
            ++bad;
        }
    };
    Kit k;
    Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.i32)}, {"n", k.i32}})};
    auto atom = [&](AtomKind kind, const Expr* off)
    {
        return k.b.range_atom(kind, k.b.text(k.F(f, 0), "p"), k.b.text(k.F(f, 1), "n"), 0, k.at(), off);
    };
    auto N = [&](const char* v)
    {
        return k.num(k.i32, v);
    };
    const Expr* none {atom(AtomKind::OwnsRange, nullptr)};
    const Expr* zero {atom(AtomKind::OwnsRange, N("0"))};
    const Expr* one {atom(AtomKind::OwnsRange, N("1"))};
    const Expr* one2 {atom(AtomKind::OwnsRange, N("1"))};
    const Expr* two {atom(AtomKind::OwnsRange, N("2"))};
    const Expr* sym {atom(AtomKind::OwnsRange, k.b.text(k.F(f, 1), "n"))};
    const Expr* rd_none {atom(AtomKind::ReadsRange, nullptr)};
    expect(none->c == nullptr && range_offset(*none) == nullptr,
           "e2c0_owning_range_atom_has_no_offset: a range atom built without an offset has none");
    expect(none->c_text == "owns_range(p, n)", "the spelling of a range atom with no offset is owns_range(p, n)");
    expect(one->c_text.empty(), "a range atom with an offset leaves its spelling to the encoder");
    expect(range_offset(*one) == one->c && range_offset(*one) != nullptr, "range_offset reads the third operand");
    expect(
        zero->c == nullptr && zero->c_text == "owns_range(p, n)",
        "e2c0_zero_offset_dropped: a constant-zero offset is dropped to absent (the atom and its spelling are the plain atom's)");
    expect(range_offset_is_zero(*none) && range_offset_is_zero(*zero) && !range_offset_is_zero(*one),
           "range_offset_is_zero: absent and the constant 0 are zero, 1 is not");
    expect(same_range_offset(*none, *zero) && same_range_offset(*zero, *none), "absent equals the constant 0");
    expect(!same_range_offset(*none, *one) && !same_range_offset(*one, *none), "absent is not 1");
    expect(same_range_offset(*one, *one2) && !same_range_offset(*one, *two),
           "two present offsets compare structurally");
    expect(!same_range_offset(*one, *sym) && same_range_offset(*sym, *sym),
           "a constant and a parameter differ; a parameter equals itself");
    expect(atom_partners(*none, *zero), "atom_partners: p and p + 0 pair");
    expect(!atom_partners(*none, *one) && !atom_partners(*one, *none),
           "atom_partners: p and p + 1 do not pair (either order)");
    expect(atom_partners(*one, *one2) && !atom_partners(*one, *two),
           "atom_partners: p + 1 pairs with p + 1, not with p + 2");
    expect(!atom_partners(*one, *sym), "atom_partners: p + 1 and p + n do not pair");
    expect(!atom_partners(*none, *rd_none), "atom_partners: owns_range and reads_range do not pair");
    return bad;
}

// ---- C1 (record 0065 item 7): `p ± i`, a pointer difference and an ordering of pointers as VALUES in a requires, an ensures, a loop invariant and a `check`.  Cases `e2c1_*`. ----
void define_e2c1_cases()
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
    auto own = [=](Kit& k, Function* f, int n)
    {
        // owns_range(p, n) as a requires atom and its ensures partner
        k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, std::to_string(n).c_str()), 0, k.at()));
        k.ens(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, std::to_string(n).c_str()), 0, k.at()));
    };
    auto addf = [=](Kit& k, const Expr* base, const char* n, ElemForm fm)
    {
        return k.b.elem_addr(base, N(k, n), k.at(), fm);
    };
    // ---- C1a: the term and the rows of the position, in a requires (rows of `f__wf`) ----
    // void f(int *p, int *q) requires(owns_range(p, 3)) requires(q == p + k | p - k) ensures(owns_range(p, 3)) {}
    auto req_form = [=](Kit& k, ElemForm fm, const char* n, bool owned) -> const Expr*
    {
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
        if (owned)
        {
            own(k, f, 3);
        }
        const Expr* ea {addf(k, fx(k, f, 0), n, fm)};
        k.req(f, k.eq(fx(k, f, 1), ea));
        f->body = k.blk({});
        k.done(f);
        return ea;
    };
    lc("e2c1_req_add_ok", "requires(owns_range(p, 3)) requires(q == p + 1): the bound row holds (offset + 1 <= len)",
       [=](Kit& k)
       {
           req_form(k, ElemForm::Add, "1", true);
       });
    lc("e2c1_req_add_one_past_ok", "q == p + 3 over owns_range(p, 3): one past the end is formed",
       [=](Kit& k)
       {
           req_form(k, ElemForm::Add, "3", true);
       });
    lc("e2c1_req_add_beyond_fail", "q == p + 4 over owns_range(p, 3): beyond one past the end, a row of f__wf",
       [=](Kit& k)
       {
           const Expr* ea {req_form(k, ElemForm::Add, "4", true)};
           k.fail("out-of-bounds", ea->loc, 1U, "",
                  "forms `p + 4` before the start or beyond one past the end of the object `p` points into");
       });
    lc("e2c1_req_sub_before_fail",
       "q == p - 1 over owns_range(p, 3): the offset of p may be 0, so p - 1 may be before the start",
       [=](Kit& k)
       {
           const Expr* ea {req_form(k, ElemForm::Sub, "1", true)};
           k.fail("out-of-bounds", ea->loc, 1U, "",
                  "forms `p - 1` before the start or beyond one past the end of the object `p` points into");
       });
    lc("e2c1_req_add_unowned_fail", "q == p + 1 with nothing known of p: the null row and the bound row both fail",
       [=](Kit& k)
       {
           const Expr* ea {req_form(k, ElemForm::Add, "1", false)};
           k.fail("null-dereference", ea->loc);
           k.fail("out-of-bounds", ea->loc);
       });
    // a caller: g(p, p + 1) satisfies g's `requires(q == p + 1)`; g(p, p + 2) does not
    auto call_form = [=](Kit& k, const char* n) -> const Expr*
    {
        Function* g {k.fn("g", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
        own(k, g, 3);
        k.req(g, k.eq(fx(k, g, 1), addf(k, fx(k, g, 0), "1", ElemForm::Add)));
        g->body = k.blk({});
        k.done(g);
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
        own(k, f, 3);
        const Expr* arg {addf(k, k.pn(f->param_var(0)), n, ElemForm::Add)};
        const Expr* c {k.call(g, {k.pn(f->param_var(0)), arg})};
        f->body = k.blk({k.es(c)});
        k.done(f);
        return c;
    };
    lc("e2c1_call_add_ok",
       "g(p, p + 1) against requires(q == p + 1): the contract's term is written over the arguments",
       [=](Kit& k)
       {
           call_form(k, "1");
       });
    lc("e2c1_call_add_wrong_fail", "g(p, p + 2) against requires(q == p + 1): the precondition fails at the call",
       [=](Kit& k)
       {
           const Expr* c {call_form(k, "2")};
           k.fail("precondition", c->loc);
       });
    // `result == p + i` used by a caller
    auto result_form = [=](Kit& k, const char* in_body, const char* in_caller) -> std::pair<SrcLoc, SrcLoc>
    {
        Function* h {k.fn("h", PI(k), {{"p", PI(k)}})};
        own(k, h, 3);
        k.ens(h, k.eq(k.R(h), addf(k, fx(k, h, 0), "1", ElemForm::Add)));
        const Stmt* rs {k.ret(addf(k, k.pn(h->param_var(0)), in_body, ElemForm::Add))};
        h->body = k.blk({rs});
        k.done(h);
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
        own(k, f, 3);
        Var* q {k.local(f, "q", PI(k))};
        const Expr* c {k.eq(k.pn(q), addf(k, k.pn(f->param_var(0)), in_caller, ElemForm::Add))};
        const Stmt* ck {k.chk(c)};
        f->body = k.blk({k.decl(q, k.call(h, {k.pn(f->param_var(0))})), ck});
        k.done(f);
        return {rs->loc, ck->loc};
    };
    lc("e2c1_ens_result_add_ok", "ensures(result == p + 1) of h, which returns p + 1; the caller checks q == p + 1",
       [=](Kit& k)
       {
           result_form(k, "1", "1");
       });
    lc("e2c1_ens_result_add_body_wrong_fail",
       "h returns p + 2 against ensures(result == p + 1): the postcondition fails",
       [=](Kit& k)
       {
           k.fail("postcondition", result_form(k, "2", "1").first);
       });
    lc("e2c1_ens_result_add_caller_wrong_fail", "the caller checks q == p + 2 although h gave p + 1: the check fails",
       [=](Kit& k)
       {
           k.fail("check", result_form(k, "1", "2").second);
       });
    // ---- C1b: a loop invariant ----
    // grows == false: int *q = p; int i = 0; while (i < 2) invariant(0 <= i && i <= 2 && q == p + i) { q = q + 1; i = i + 1; }  (verifies over owns_range(p, 3))
    // grows == true:  int *q = p; ...  invariant(0 <= i && i <= 2 && q == p + (i + 4)) { i = i + 1; }  (the offset i + 4 is beyond owns_range(p, 3) already on entry: the bound row's obligation line fails at entry)
    auto inv_form = [=](Kit& k, bool grows) -> std::pair<const Expr*, SrcLoc>
    {
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
        own(k, f, 3);
        Var* i {k.local(f, "i", k.i32)};
        Var* q {k.local(f, "q", PI(k))};
        const Expr* off {grows ? k.add(k.v(i), N(k, "4")) : k.v(i)};
        const Expr* ea {k.b.elem_addr(k.pn(f->param_var(0)), off, k.at(), ElemForm::Add)};
        const Expr* bounds {k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "2"))};
        const Expr* top {k.land(bounds, k.eq(k.v(q), ea))};
        const Clause invc {k.cl(top)};
        std::vector<const Stmt*> body;
        if (!grows)
        {
            body.push_back(k.asg(q, k.b.elem_addr(k.v(q), N(k, "1"), k.at(), ElemForm::Add)));
        }
        body.push_back(k.asg(i, k.add(k.v(i), N(k, "1"))));
        const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "2")), {invc}, {k.cl(k.sub(N(k, "2"), k.v(i)))}, k.blk(body))};
        const Expr* init {k.pn(f->param_var(0))};
        f->body = k.blk({k.decl(i, N(k, "0")), k.decl(q, init), loop});
        k.done(f);
        return {ea, invc.loc};
    };
    lc("e2c1_inv_add_ok",
       "invariant(i <= 2 && q == p + i) over owns_range(p, 3), q = q + 1 each iteration: the bound row is an obligation line of the invariant",
       [=](Kit& k)
       {
           inv_form(k, false);
       });
    lc("e2c1_inv_add_grows_fail",
       "invariant(q == p + (i + 4)) over owns_range(p, 3): the bound row of p + (i + 4) is an obligation line, and fails on entry, beside the value clause (q == p, not p + 4)",
       [=](Kit& k)
       {
           const auto r {inv_form(k, true)};
           k.fail_only("out-of-bounds", r.first->loc, 2U, 0U);
           k.fail("invariant-entry", r.second);
       });
    // ---- C1b: a `check` ----
    auto check_form = [=](Kit& k, const char* n, const char* m) -> std::pair<const Expr*, const Stmt*>
    {
        // void f(int *p) requires(owns_range(p, 3)) ... { int *q = p + 1; check(q == p + n); }   and a difference: check(q - p == m)
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
        own(k, f, 3);
        Var* q {k.local(f, "q", PI(k))};
        const Expr* c {n[0] != '\0'
                           ? k.eq(k.pn(q), addf(k, k.pn(f->param_var(0)), n, ElemForm::Add))
                           : k.eq(k.b.ptr_diff(k.pn(q), k.pn(f->param_var(0)), k.i64, k.at()), k.num(k.i64, m))};
        const Stmt* ck {k.chk(c)};
        f->body = k.blk({k.decl(q, addf(k, k.pn(f->param_var(0)), "1", ElemForm::Add)), ck});
        k.done(f);
        return {c, ck};
    };
    lc("e2c1_check_add_ok", "int *q = p + 1; check(q == p + 1)",
       [=](Kit& k)
       {
           check_form(k, "1", "");
       });
    lc("e2c1_check_add_wrong_fail", "int *q = p + 1; check(q == p + 2): the check fails",
       [=](Kit& k)
       {
           k.fail("check", check_form(k, "2", "").second->loc);
       });
    lc("e2c1_check_add_beyond_fail",
       "check(q == p + 4) over owns_range(p, 3): the bound row of the formed address, at the check's line",
       [=](Kit& k)
       {
           const auto r {check_form(k, "4", "")};
           k.fail("out-of-bounds", r.first->b->loc);
           k.fail("check", r.second->loc);
       });
    // ---- C1d: a pointer difference ----
    lc("e2c1_check_diff_ok", "int *q = p + 1; check(q - p == 1)",
       [=](Kit& k)
       {
           check_form(k, "", "1");
       });
    lc("e2c1_check_diff_wrong_fail", "int *q = p + 1; check(q - p == 2)",
       [=](Kit& k)
       {
           k.fail("check", check_form(k, "", "2").second->loc);
       });
    // ---- C1c and C1d in a contract: the ordering is a statement ----
    // void f(int *p, int *q, int n) requires(owns_range(p, n)) requires(p <= q && q <= p + n) ensures(owns_range(p, n)) ensures(q - p <= n) {}
    lc("e2c1_order_places_q_ok",
       "p <= q && q <= p + n places q in the range of p: the difference's one-object row is discharged by the statement",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}, {"n", k.i32}})};
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 2), 0, k.at()));
           k.req(f, k.land(k.le(fx(k, f, 0), fx(k, f, 1)),
                           k.le(fx(k, f, 1), k.b.elem_addr(fx(k, f, 0), fx(k, f, 2), k.at(), ElemForm::Add))));
           k.ens(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 2), 0, k.at()));
           k.ens(f, k.le(k.b.ptr_diff(fx(k, f, 1), fx(k, f, 0), k.i64, k.at()), k.cv(k.i64, fx(k, f, 2))));
           f->body = k.blk({});
           k.done(f);
       });
    lc("e2c1_diff_unordered_fail",
       "requires(q - p == 1) with q unrelated to p: the one-object row of the difference fails; the overflow row is not written (the difference is the direct operand of a comparison with a long: question 528)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           own(k, f, 3);
           const Expr* d {k.b.ptr_diff(fx(k, f, 1), fx(k, f, 0), k.i64, k.at())};
           k.req(f, k.eq(d, k.num(k.i64, "1")));
           f->body = k.blk({});
           k.done(f);
           k.fail("pointer-comparison", d->loc);
       });
    lc("e2c1_order_draws_no_row_ok",
       "requires(p < q) over two pointers nothing is known of: a statement draws no row (f__wf has none to fail)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           k.req(f, k.lt(fx(k, f, 0), fx(k, f, 1)));
           f->body = k.blk({});
           k.done(f);
       });
    lc("e2c1_order_negation_fail",
       "requires(!(p < q)) ensures(q <= p): the negation of the statement does not give q <= p (q may be elsewhere)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           k.req(f, k.lnot(k.lt(fx(k, f, 0), fx(k, f, 1))));
           const Expr* e {k.le(fx(k, f, 1), fx(k, f, 0))};
           k.ens(f, e);
           f->body = k.blk({});
           k.done(f);
           // Silicon reports the three failing conjuncts of the asserted statement one by one (p != null, q is in p's object, ...): three errors at the one row
           for (int n {0}; n < 3; ++n)
           {
               k.fail("postcondition", f->end_loc);
           }
       });
    lc("e2c1_order_antisymmetry_ok", "requires(p <= q) ensures(!(q < p)): the statement p <= q holds offsets in order",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           k.req(f, k.le(fx(k, f, 0), fx(k, f, 1)));
           k.ens(f, k.lnot(k.lt(fx(k, f, 1), fx(k, f, 0))));
           f->body = k.blk({});
           k.done(f);
       });
    // THE BIT MUST NOT LEAK: a code ordering after a `check` that holds one still draws the code's rows
    lc("e2c1_order_leak_code_after_check_fail",
       "check(p <= q || !(p <= q)); int r = (p < q) ? 1 : 0;: the code's comparison reports (lifetime of each operand, one object)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           Var* r {k.local(f, "r", k.i32)};
           const Expr* cp {k.pn(f->param_var(0))};
           const Expr* cq {k.pn(f->param_var(1))};
           const Expr* ord {k.le(k.pn(f->param_var(0)), k.pn(f->param_var(1)))};
           const Expr* cmp_p {k.pn(f->param_var(0))};
           const Expr* cmp_q {k.pn(f->param_var(1))};
           const Expr* lt {k.lt(cmp_p, cmp_q)};
           f->body = k.blk({k.chk(k.lor(k.le(cp, cq), k.lnot(ord))), k.decl(r, k.cond(lt, N(k, "1"), N(k, "0")))});
           k.done(f);
           k.fail("lifetime", cmp_p->loc);
           k.fail("lifetime", cmp_q->loc);
           k.fail("pointer-comparison", lt->loc);
       });

    // ---- C1's leftovers (instance 5): a difference and an ordering in a loop invariant, in a callee's ensures seen by a caller, and at a return ----
    // void f(int *p, int n) requires(0 <= n) requires(owns_range(p, n)) ensures(owns_range(p, n))
    //   { int i = 0; int *q = p; while (i < n) invariant(0 <= i && i <= n && p <= q && q <= p + n && q - p == i) { q = q + 1; i = i + 1; } }
    // `order_only`: invariant(0 <= i && i <= n && p <= q && q <= p + i), the difference left out
    auto inv_order = [=](Kit& k, bool order_only)
    {
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        k.req(f, k.ge_c(fx(k, f, 1), k.i32, "0"));
        k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at()));
        k.ens(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at()));
        Var* i {k.local(f, "i", k.i32)};
        Var* q {k.local(f, "q", PI(k))};
        const Expr* bounds {k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pn(f->param_var(1))))};
        const Expr* hi {
            k.b.elem_addr(k.pn(f->param_var(0)), order_only ? k.v(i) : k.pn(f->param_var(1)), k.at(), ElemForm::Add)};
        const Expr* ord {k.land(k.le(k.pn(f->param_var(0)), k.v(q)), k.le(k.v(q), hi))};
        const Expr* top {k.land(bounds, ord)};
        if (!order_only)
        {
            top = k.land(top, k.eq(k.b.ptr_diff(k.v(q), k.pn(f->param_var(0)), k.i64, k.at()), k.cv(k.i64, k.v(i))));
        }
        const Stmt* loop {k.whl(k.lt(k.v(i), k.pn(f->param_var(1))), {k.cl(top)},
                                {k.cl(k.sub(k.pn(f->param_var(1)), k.v(i)))},
                                k.blk({k.asg(q, k.b.elem_addr(k.v(q), N(k, "1"), k.at(), ElemForm::Add)),
                                       k.asg(i, k.add(k.v(i), N(k, "1")))}))};
        f->body = k.blk({k.decl(i, N(k, "0")), k.decl(q, k.pn(f->param_var(0))), loop});
        k.done(f);
    };
    lc("e2c1l_inv_order_diff_ok",
       "invariant(p <= q && q <= p + n && q - p == i), q stepped with i: the ordering places q in p's object, so the difference's rows hold; no read through q",
       [=](Kit& k)
       {
           inv_order(k, false);
       });
    lc("e2c1l_inv_order_only_ok",
       "invariant(p <= q && q <= p + i), q stepped with i: the ordering alone is kept by the step",
       [=](Kit& k)
       {
           inv_order(k, true);
       });
    // void f(int *p, int *r) requires(owns_range(p, 3)) ensures(owns_range(p, 3)) { int i = 0; int *q = r; while (i < 2) invariant(0 <= i && i <= 2 && q - p == 0) { i = i + 1; } }
    lc("e2c1l_inv_diff_unrelated_fail",
       "invariant(q - p == 0) with q = r, an unrelated pointer: the one-object row of the difference is an obligation line of the invariant and fails; no overflow line (the difference is the direct operand of a comparison with a long: question 528)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"r", PI(k)}})};
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "3"), 0, k.at()));
           // r is owned too (one cell), so that `q = r` draws no lifetime row and the only failures are the invariant's
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 1), N(k, "1"), 1, k.at()));
           k.ens(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "3"), 0, k.at()));
           k.ens(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 1), N(k, "1"), 1, k.at()));
           Var* i {k.local(f, "i", k.i32)};
           Var* q {k.local(f, "q", PI(k))};
           const Expr* d {k.b.ptr_diff(k.v(q), k.pn(f->param_var(0)), k.i64, k.at())};
           const Expr* top {
               k.land(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "2")), k.eq(d, k.num(k.i64, "0")))};
           const Clause tc {k.cl(top)};
           const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "2")), {tc}, {k.cl(k.sub(N(k, "2"), k.v(i)))},
                                   k.blk({k.asg(i, k.add(k.v(i), N(k, "1")))}))};
           f->body = k.blk({k.decl(i, N(k, "0")), k.decl(q, k.pn(f->param_var(1))), loop});
           k.done(f);
           // the entry check fails; the check at the back edge holds (q is not assigned, the invariant pins what it needs)
           k.fail_only("pointer-comparison", d->loc, 2U, 0U);
           k.fail("invariant-entry", tc.loc);
       });
    // void f(int *p) requires(owns_range(p, 3)) ... { int i = 0; int *q = p; while (i < 2) invariant(0 <= i && i <= 2 && q == p + i) invariant(!(p < q)) { q = q + 1; i = i + 1; } }
    lc("e2c1l_inv_order_negation_fail",
       "invariant(!(p < q)) holds at the entry (q == p) and is broken by q = q + 1: the second clause's preservation fails",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           own(k, f, 3);
           Var* i {k.local(f, "i", k.i32)};
           Var* q {k.local(f, "q", PI(k))};
           const Expr* first {
               k.land(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "2")),
                      k.eq(k.v(q), k.b.elem_addr(k.pn(f->param_var(0)), k.v(i), k.at(), ElemForm::Add)))};
           const Clause c1 {k.cl(first)};
           const Clause c2 {k.cl(k.lnot(k.lt(k.pn(f->param_var(0)), k.v(q))))};
           const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "2")), {c1, c2}, {k.cl(k.sub(N(k, "2"), k.v(i)))},
                                   k.blk({k.asg(q, k.b.elem_addr(k.v(q), N(k, "1"), k.at(), ElemForm::Add)),
                                          k.asg(i, k.add(k.v(i), N(k, "1")))}))};
           f->body = k.blk({k.decl(i, N(k, "0")), k.decl(q, k.pn(f->param_var(0))), loop});
           k.done(f);
           k.fail("invariant-preserved", c2.loc);
       });
    // int *h(int *p) requires(owns_range(p, 3)) ensures(owns_range(p, 3)) ensures(p < result && result <= p + 3) { return p + body; }
    // void f(int *p) requires(owns_range(p, 3)) ... { int *q = h(p); check(<caller_check>); }
    auto order_result = [=](Kit& k, bool body_wrong, int caller_check) -> std::pair<SrcLoc, SrcLoc>
    {
        Function* h {k.fn("h", PI(k), {{"p", PI(k)}})};
        own(k, h, 3);
        k.ens(h, k.land(k.lt(fx(k, h, 0), k.R(h)), k.le(k.R(h), addf(k, fx(k, h, 0), "3", ElemForm::Add))));
        const Stmt* rs {k.ret(body_wrong ? k.pn(h->param_var(0)) : addf(k, k.pn(h->param_var(0)), "1", ElemForm::Add))};
        h->body = k.blk({rs});
        k.done(h);
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
        own(k, f, 3);
        Var* q {k.local(f, "q", PI(k))};
        const Expr* c {nullptr};
        if (caller_check == 0)
        {
            c = k.lt(k.pn(f->param_var(0)), k.pn(q));
        }
        else if (caller_check == 1)
        {
            c = k.le(k.b.ptr_diff(k.pn(q), k.pn(f->param_var(0)), k.i64, k.at()), k.num(k.i64, "3"));
        }
        else
        {
            c = k.le(k.pn(q), k.pn(f->param_var(0)));
        }
        const Stmt* ck {k.chk(c)};
        f->body = k.blk({k.decl(q, k.call(h, {k.pn(f->param_var(0))})), ck});
        k.done(f);
        return {rs->loc, ck->loc};
    };
    lc("e2c1l_call_order_ok", "h ensures(p < result && result <= p + 3); the caller checks p < q",
       [=](Kit& k)
       {
           order_result(k, false, 0);
       });
    lc("e2c1l_call_order_diff_ok",
       "the same callee; check(q - p <= 3): the one-object row of the difference is discharged by the ensures' statement",
       [=](Kit& k)
       {
           order_result(k, false, 1);
       });
    lc("e2c1l_call_order_caller_wrong_fail", "the same callee; check(q <= p) contradicts p < q: the check fails",
       [=](Kit& k)
       {
           k.fail("check", order_result(k, false, 2).second);
       });
    lc("e2c1l_ret_order_body_wrong_fail",
       "h returns p against ensures(p < result): the return must establish the ordering, and does not (postcondition at the return)",
       [=](Kit& k)
       {
           k.fail("postcondition", order_result(k, true, 0).first);
       });

    // ---- C2: what stays refused, and the backstop behind it ----
    // void f(int *p) { int i = 0; while (i < 2) invariant(*(p + 1) == 0) { i = i + 1; } }   the element READ `p[+1]` of an invariant is a later sub-step (item 3)
    rc("e2c1_read_through_sum_in_invariant_refused",
       "a read through `p + i` or `p - i` in an annotation is not accepted yet",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* rd {
               k.eq(k.deref(k.b.elem_addr(k.pn(f->param_var(0)), N(k, "1"), k.at(), ElemForm::Add)), N(k, "0"))};
           f->body =
               k.blk({k.decl(i, N(k, "0")), k.whl(k.lt(k.v(i), N(k, "2")), {k.cl(rd)}, {k.cl(k.sub(N(k, "2"), k.v(i)))},
                                                  k.blk({k.asg(i, k.add(k.v(i), N(k, "1")))}))});
           k.done(f);
       });
    // int *f(int *p) ensures(result + 1 == p): check_program refuses a base that is not a pointer parameter; lowering, handed it, reports an internal error
    ru("e2c1_value_form_result_base_reaches_lowering",
       "over a base that is not a pointer parameter (record 0065 item 7)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", PI(k), {{"p", PI(k)}})};
           k.ens(f, k.eq(k.b.elem_addr(k.R(f), N(k, "1"), k.at(), ElemForm::Add), fx(k, f, 0)));
           f->body = k.blk({k.ret(k.pn(f->param_var(0)))});
           k.done(f);
       });
}

// ---- C3 Step B1: a callee whose contract holds a range atom at an offset, nobody calls it, no loop (record 0065 items 8 and 9) ----
void define_e2c3b1_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    // void f(int *p, int k, int n) requires(<bounds> && <RA>) [ensures(<RA> && ...)] { ...; return 0; }: the shape of every callee below.  `p` is parameter 0, the offset `k` parameter 1, the
    // count `n` parameter 2; `<RA>` is `owns_range(p + k, n)` or `reads_range(p + k, n)`.
    // k <= 100 && 1 <= n <= 100 (so that the sums of the bodies cannot overflow), then `floor` for k: "" none, else `k >= floor`
    auto bounds = [=](Kit& k, Function* f, const char* floor)
    {
        const Expr* kk {fx(k, f, 1)};
        const Expr* nn {fx(k, f, 2)};
        const Expr* r {k.land(k.le_c(kk, k.i32, "100"), k.land(k.ge_c(nn, k.i32, "1"), k.le_c(nn, k.i32, "100")))};
        if (floor[0] != '\0')
        {
            r = k.land(k.ge_c(kk, k.i32, floor), r);
        }
        return r;
    };
    // an element address of the body's copy of `p`, a read and a store through it
    auto at = [=](Kit& k, Function* f, const Expr* idx)
    {
        return k.b.elem_addr(k.pn(f->param_var(0)), idx, k.at());
    };
    auto rd = [=](Kit& k, Function* f, const Expr* idx)
    {
        return k.deref(at(k, f, idx));
    };
    auto wr = [=](Kit& k, Function* f, const Expr* idx, const Expr* v)
    {
        return k.store(at(k, f, idx), v);
    };
    // the emitted text holds `needle` at least `min` times (the consumers whose output no verdict depends on, and every consumer's offset in its own words: a mutation that drops an offset there fails the case)
    auto needs = [](Kit& k, const std::string& needle, size_t min)
    {
        k.text_checks.push_back(
            [=](const std::string& t) -> std::string
            {
                size_t n {0U};
                for (size_t at {t.find(needle)}; at != std::string::npos; at = t.find(needle, at + 1U))
                {
                    ++n;
                }
                return n >= min
                           ? std::string {}
                           : "expected " + std::to_string(min) + " of `" + needle + "`, found " + std::to_string(n);
            });
    };
    auto kidx = [=](Kit& k, Function* f) // k
    {
        return k.pv(f, 1);
    };
    auto last = [=](Kit& k, Function* f) // k + n - 1
    {
        return k.sub(k.add(k.pv(f, 1), k.pv(f, 2)), N(k, "1"));
    };
    auto past = [=](Kit& k, Function* f) // k + n
    {
        return k.add(k.pv(f, 1), k.pv(f, 2));
    };
    auto below = [=](Kit& k, Function* f) // k - 1
    {
        return k.sub(k.pv(f, 1), N(k, "1"));
    };
    // a contract read p[idx] of the formal p
    auto crd = [=](Kit& k, Function* f, const Expr* idx)
    {
        return k.deref(k.b.elem_addr(fx(k, f, 0), idx, k.at()));
    };
    // the parts a case chooses: the atom's kind, whether the `ensures` holds the partner, the floor of k, the extra `requires` conjunct, the `ensures` conjunct, the body
    struct Spec
    {
        AtomKind kind {AtomKind::OwnsRange};
        bool ens {true};
        bool strukt {false}; // the pointee is `struct P { int x; int y; }`
        bool one {false};    // the count is the constant 1: the element atom `owns(p[k])`
        bool guard_req {
            false}; // the requires' atom stands under `k == 5 ||`: a guard the ensures' partner does not have
        const char* floor {"0"};
        SrcLoc* req_loc {nullptr}; // out: the position of the ensures' atom (where f__wf's partner row is reported)
        std::function<const Expr*(Kit&, Function*)> req_extra;
        std::function<const Expr*(Kit&, Function*)> ens_extra;
        std::function<std::vector<const Stmt*>(Kit&, Function*)> body;
    };
    // builds the function and returns the last statement of its body (the `return`), whose line a failing postcondition names
    const auto build = [=](Kit& k, const Spec& sp) -> const Stmt*
    {
        const Type pointee {sp.strukt ? k.st(k.strukt("P", {{"x", k.i32}, {"y", k.i32}})) : k.i32};
        Function* f {k.fn("f", k.i32, {{"p", k.ptr(pointee)}, {"k", k.i32}, {"n", k.i32}})};
        const auto atom = [&](int amount)
        {
            return k.b.range_atom(sp.kind, fx(k, f, 0), sp.one ? N(k, "1") : fx(k, f, 2), amount, k.at(), fx(k, f, 1));
        };
        const Expr* req_atom {atom(0)};
        const Expr* rq {
            k.land(bounds(k, f, sp.floor), sp.guard_req ? k.lor(k.eq_c(fx(k, f, 1), k.i32, "5"), req_atom) : req_atom)};
        if (sp.req_extra)
        {
            rq = k.land(rq, sp.req_extra(k, f));
        }
        k.req(f, rq);
        if (sp.ens)
        {
            const Expr* en {atom(0)};
            if (sp.req_loc != nullptr)
            {
                *sp.req_loc = en->loc;
            }
            if (sp.ens_extra)
            {
                en = k.land(en, sp.ens_extra(k, f));
            }
            k.ens(f, en);
        }
        std::vector<const Stmt*> stmts {sp.body(k, f)};
        const Stmt* ret {k.ret(N(k, "0"))};
        stmts.push_back(ret);
        f->body = k.blk(std::move(stmts));
        k.done(f);
        return ret;
    };
    // ---- the callee that owns the range at an offset: reads and writes at both ends of it ----
    // int f(int *p, int k, int n) requires(0 <= k <= 100 && 1 <= n <= 100 && owns_range(p + k, n)) ensures(owns_range(p + k, n) && p[k] == 7) { p[k] = 7; p[k + n - 1] = p[k]; return 0; }
    const auto rw_spec = [=](const char* v)
    {
        Spec sp;
        sp.ens_extra = [=](Kit& k, Function* f)
        {
            return k.eq(crd(k, f, fx(k, f, 1)), N(k, v));
        };
        sp.body = [=](Kit& k, Function* f)
        {
            return std::vector<const Stmt*> {wr(k, f, kidx(k, f), N(k, "7")),
                                             wr(k, f, last(k, f), rd(k, f, kidx(k, f)))};
        };
        return sp;
    };
    lc("e2c3b1_owns_rw_ok",
       "requires(owns_range(p + k, n)) ensures(owns_range(p + k, n) && p[k] == 7): writes p[k] and p[k + n - 1] (both ends of the range at the offset) and reads p[k]; verifies",
       [=](Kit& k)
       {
           build(k, rw_spec("7"));
           const std::string lo {
               "(((offset_of(p_p__0) + p_k__1) <= k) && (k < ((offset_of(p_p__0) + p_k__1) + p_n__2)))"};
           // range_atom_value: the four facts of the requires and the four of the ensures over [offset_of(p) + k, (offset_of(p) + k) + n); the shape lines
           needs(k, "requires forall k: Int :: { loc(block_of(p_p__0), k) } " + lo, 4U);
           needs(k, "ensures forall k: Int :: { loc(block_of(p_p__0), k) } " + lo, 4U);
           needs(
               k,
               "requires 0 <= p_k__1\n  requires 0 <= p_n__2\n  requires ((offset_of(p_p__0) + p_k__1) + p_n__2) <= len(block_of(p_p__0))",
               1U);
           // range_returns: the marked rows, the flags and the type's range at the return over the same bounds (four rows: v, d, the flag, the range)
           needs(k, "assert forall k: Int :: { loc(block_of(p_p__0), k) } " + lo, 4U);
           needs(
               k,
               "assert ((((p_p__0 != null) && ((p_p__0 == null) || (((p_p__0 == loc(block_of(p_p__0), offset_of(p_p__0))) && (0 <= offset_of(p_p__0))) && (offset_of(p_p__0) <= len(block_of(p_p__0)))))) && (0 <= p_k__1)) && (0 <= p_n__2)) && (((offset_of(p_p__0) + p_k__1) + p_n__2) <= len(block_of(p_p__0)))",
               1U);
           // contract_read: the read p[k] of the ensures is framed by the interval at the offset
           needs(k, "((offset_of(p_p__0) + p_k__1) <= offset_of(loc(block_of(p_p__0), offset_of(p_p__0) + p_k__1)))",
                 1U);
       });
    lc("e2c3b1_owns_rw_post_wrong_fail",
       "the same claiming p[k] == 8 in the ensures: postcondition at the return (the return rows themselves hold)",
       [=](Kit& k)
       {
           k.fail("postcondition", build(k, rw_spec("8"))->loc);
       });
    // ---- the partnerless callee keeps the range ----
    lc("e2c3b1_owns_partnerless_ok",
       "requires(owns_range(p + k, n)) and no ensures: the callee takes the range; p[k] and p[k + n - 1] are written; verifies",
       [=](Kit& k)
       {
           Spec sp;
           sp.ens = false;
           sp.body = [=](Kit& k2, Function* f)
           {
               return std::vector<const Stmt*> {wr(k2, f, kidx(k2, f), N(k2, "1")), wr(k2, f, last(k2, f), N(k2, "2"))};
           };
           build(k, sp);
       });
    // ---- reads_range at an offset ----
    // int f(...) requires(reads_range(p + k, n)) ensures(reads_range(p + k, n) && p[k] == old(p[k])) { check(p[k + n - 1] == p[k + n - 1]); return 0; }
    lc("e2c3b1_reads_ok",
       "requires(reads_range(p + k, n)) ensures(reads_range(p + k, n) && p[k] == old(p[k])): reads both ends of the range; verifies (the borrowed element keeps its value)",
       [=](Kit& k)
       {
           Spec sp;
           sp.kind = AtomKind::ReadsRange;
           sp.ens_extra = [=](Kit& k2, Function* f)
           {
               return k2.eq(crd(k2, f, fx(k2, f, 1)), k2.old(crd(k2, f, fx(k2, f, 1))));
           };
           sp.body = [=](Kit& k2, Function* f)
           {
               return std::vector<const Stmt*> {k2.chk(k2.eq(rd(k2, f, last(k2, f)), rd(k2, f, last(k2, f))))};
           };
           build(k, sp);
           // wf_method #3: the partner's tie of the borrowed element, `p[k]` after is `p[k]` before, under "the address is inside [offset_of(p) + k, ...)" (f__wf; no verdict of a callee depends on it yet)
           needs(
               k,
               "requires (((block_of(loc(block_of(p_p__0), offset_of(p_p__0) + p_k__1)) == block_of(p_p__0)) && ((offset_of(p_p__0) + p_k__1) <= offset_of(loc(block_of(p_p__0), offset_of(p_p__0) + p_k__1)))) && (offset_of(loc(block_of(p_p__0), offset_of(p_p__0) + p_k__1)) < ((offset_of(p_p__0) + p_k__1) + p_n__2))) ==> (hv_e0_post == hv_e0_pre)",
               1U);
       });
    lc("e2c3b1_reads_write_fail",
       "the same body writes p[k] = 0 through reads_range: permission at the store (a fraction is held, not the write permission)",
       [=](Kit& k)
       {
           Spec sp;
           sp.kind = AtomKind::ReadsRange;
           const Stmt* w {nullptr};
           sp.body = [&](Kit& k2, Function* f)
           {
               w = wr(k2, f, kidx(k2, f), N(k2, "0"));
               return std::vector<const Stmt*> {w};
           };
           build(k, sp);
           k.fail("permission", w->loc);
       });
    // ---- one element outside the range ----
    lc("e2c3b1_write_below_fail",
       "1 <= k stated: p[k - 1] = 0 is one slot below the range: the bound row holds and the permission row fails (one error)",
       [=](Kit& k)
       {
           Spec sp;
           sp.floor = "1";
           const Stmt* w {nullptr};
           sp.body = [&](Kit& k2, Function* f)
           {
               w = wr(k2, f, below(k2, f), N(k2, "0"));
               return std::vector<const Stmt*> {w};
           };
           build(k, sp);
           k.fail("permission", w->loc);
       });
    lc("e2c3b1_write_past_fail",
       "p[k + n] = 0 is one slot past the range: the block's length is not stated, so the bound row and the permission row both fail (two errors at the store, as rng_store_past)",
       [=](Kit& k)
       {
           Spec sp;
           const Stmt* w {nullptr};
           sp.body = [&](Kit& k2, Function* f)
           {
               w = wr(k2, f, past(k2, f), N(k2, "0"));
               return std::vector<const Stmt*> {w};
           };
           build(k, sp);
           k.fail("out-of-bounds", w->loc);
           k.fail("permission", w->loc);
       });
    lc("e2c3b1_write_inside_ok",
       "the contrast of the two twins above: p[k] = 0 inside the range with the same contract (floor 1): verifies",
       [=](Kit& k)
       {
           Spec sp;
           sp.floor = "1";
           sp.body = [=](Kit& k2, Function* f)
           {
               return std::vector<const Stmt*> {wr(k2, f, kidx(k2, f), N(k2, "0"))};
           };
           build(k, sp);
       });
    // ---- a contract read ----
    lc("e2c3b1_contract_read_inside_ok",
       "requires(1 <= k && owns_range(p + k, n) && p[k + n - 1] == p[k + n - 1]): the read is inside the range, its framing row holds (f__wf verifies)",
       [=](Kit& k)
       {
           Spec sp;
           sp.floor = "1";
           sp.req_extra = [=](Kit& k2, Function* f)
           {
               const Expr* e {crd(k2, f, k2.sub(k2.add(fx(k2, f, 1), fx(k2, f, 2)), N(k2, "1")))};
               return k2.eq(e, e);
           };
           sp.body = [=](Kit&, Function*)
           {
               return std::vector<const Stmt*> {};
           };
           build(k, sp);
       });
    lc("e2c3b1_contract_read_outside_fail",
       "requires(1 <= k && owns_range(p + k, n) && p[k - 1] == 0): the read is one below the range: permission at the read in f__wf (the bound row holds: one error)",
       [=](Kit& k)
       {
           Spec sp;
           sp.floor = "1";
           const Expr* r {nullptr};
           sp.req_extra = [&](Kit& k2, Function* f)
           {
               r = crd(k2, f, k2.sub(fx(k2, f, 1), N(k2, "1")));
               return k2.eq(r, N(k2, "0"));
           };
           sp.body = [=](Kit&, Function*)
           {
               return std::vector<const Stmt*> {};
           };
           build(k, sp);
           k.fail("permission", r->loc);
       });
    // ---- a symbolic offset that may be negative ----
    lc("e2c3b1_negative_k_vacuous_ok",
       "no `0 <= k` in the requires: the atom's shape line gives it, so check(0 <= k) holds (the body is not reached for a negative k: it is vacuous there)",
       [=](Kit& k)
       {
           Spec sp;
           sp.floor = "";
           sp.body = [=](Kit& k2, Function* f)
           {
               return std::vector<const Stmt*> {k2.chk(k2.ge_c(k2.pv(f, 1), k2.i32, "0"))};
           };
           build(k, sp);
       });
    lc("e2c3b1_negative_k_one_fail",
       "the same with check(1 <= k): k == 0 is allowed, so the check fails (the shape line's bound is 0, not 1)",
       [=](Kit& k)
       {
           Spec sp;
           sp.floor = "";
           const Stmt* c {nullptr};
           sp.body = [&](Kit& k2, Function* f)
           {
               c = k2.chk(k2.ge_c(k2.pv(f, 1), k2.i32, "1"));
               return std::vector<const Stmt*> {c};
           };
           build(k, sp);
           k.fail("check", c->loc);
       });
    // ---- a structure pointee: the leaves' quantifiers and the per-slot length facts on the same bounds ----
    // struct P { int x; int y; }; int f(struct P *p, int k, int n) requires(owns_range(p + k, n)) ensures(owns_range(p + k, n) && p[k].x == 7) { p[k].x = 7; p[k + n - 1].y = 3; return 0; }
    lc("e2c3b1_struct_rw_ok",
       "owns_range(p + k, n) over struct P: p[k].x = 7 and p[k + n - 1].y = 3, ensures p[k].x == 7: every leaf's rows and the length facts stand over [offset_of(p) + k, ...)",
       [=](Kit& k)
       {
           Spec sp;
           sp.strukt = true;
           sp.ens_extra = [=](Kit& k2, Function* f)
           {
               return k2.eq(k2.leaf(k2.b.elem_addr(fx(k2, f, 0), fx(k2, f, 1), k2.at()), 0), N(k2, "7"));
           };
           sp.body = [=](Kit& k2, Function* f)
           {
               return std::vector<const Stmt*> {k2.lstore(at(k2, f, kidx(k2, f)), 0, N(k2, "7")),
                                                k2.lstore(at(k2, f, last(k2, f)), 1, N(k2, "3"))};
           };
           build(k, sp);
       });
    lc("e2c3b1_struct_write_below_fail",
       "the same range (1 <= k): p[k - 1].x = 0 is a leaf of the element below the range: permission at the store (one error)",
       [=](Kit& k)
       {
           Spec sp;
           sp.strukt = true;
           sp.floor = "1";
           const Stmt* w {nullptr};
           sp.body = [&](Kit& k2, Function* f)
           {
               w = k2.lstore(at(k2, f, below(k2, f)), 0, N(k2, "0"));
               return std::vector<const Stmt*> {w};
           };
           build(k, sp);
           k.fail("permission", w->loc);
       });
    // ---- the element atom: owns(p[k]) is the range of one element at the offset k (record 0065 item 9) ----
    lc("e2c3b1_element_atom_ok",
       "owns_range(p + k, 1) (the element atom owns(p[k])) with p[k] read in the requires and in the ensures: p[k] = 7; the claim p[k] == 7 holds",
       [=](Kit& k)
       {
           Spec sp;
           sp.one = true;
           sp.req_extra = [=](Kit& k2, Function* f)
           {
               const Expr* e {crd(k2, f, fx(k2, f, 1))};
               return k2.eq(e, e);
           };
           sp.ens_extra = [=](Kit& k2, Function* f)
           {
               return k2.eq(crd(k2, f, fx(k2, f, 1)), N(k2, "7"));
           };
           sp.body = [=](Kit& k2, Function* f)
           {
               return std::vector<const Stmt*> {wr(k2, f, kidx(k2, f), N(k2, "7"))};
           };
           build(k, sp);
       });
    lc("e2c3b1_element_atom_neighbor_fail",
       "the same element atom (1 <= k): p[k - 1] = 0 is the neighbour below: permission at the store (one error)",
       [=](Kit& k)
       {
           Spec sp;
           sp.one = true;
           sp.floor = "1";
           const Stmt* w {nullptr};
           sp.body = [&](Kit& k2, Function* f)
           {
               w = wr(k2, f, below(k2, f), N(k2, "0"));
               return std::vector<const Stmt*> {w};
           };
           build(k, sp);
           k.fail("permission", w->loc);
       });
    // ---- a return that does not hold the range: the partner's guard is not the ensures' (the guard `k == 5 ||` of the requires has no twin in the ensures) ----
    lc("e2c3b1_return_guard_not_implied_fail",
       "requires(k == 5 || owns_range(p + k, n)) ensures(owns_range(p + k, n)): on the path k == 5 the range was never given: the return and f__wf's check of the partner's guard fail (two permission errors)",
       [=](Kit& k)
       {
           Spec sp;
           sp.guard_req = true;
           SrcLoc partner_loc;
           sp.req_loc = &partner_loc;
           sp.body = [=](Kit&, Function*)
           {
               return std::vector<const Stmt*> {};
           };
           const Stmt* r {build(k, sp)};
           // two errors, as the C program without the offset gives (probe build/e2s7-probe/g0.c): the return draws six `permission` rows, the first marked row fails and ends the path (S43 G2), so one is reported at the return; and f__wf's own check at the ensures' atom, "the contract of `f` returns the range on a path where its `requires` did not take it" (the ensures' partner has no `k == 5 ||`; the same row without an offset)
           k.fail_only("permission", r->loc, 6U, 0U);
           k.fail("permission", partner_loc);
       });
    // ---- the consumers a verdict cannot show without a caller: their emitted text ----
    // struct P { int x; int y; }; int f(struct P *p, int k, int n) requires(reads_range(p + k, n)) ensures(reads_range(p + k, n) && p[k].x == old(p[k].x)) { return 0; }   (wf_method #2: a leaf of an element)
    lc("e2c3b1_struct_reads_ok",
       "reads_range(p + k, n) over struct P, ensures p[k].x == old(p[k].x): verifies; the tie of the borrowed leaf names the leaf's cell inside the range at the offset (f__wf)",
       [=](Kit& k)
       {
           Spec sp;
           sp.strukt = true;
           sp.kind = AtomKind::ReadsRange;
           sp.ens_extra = [=](Kit& k2, Function* f)
           {
               const Expr* e {k2.leaf(k2.b.elem_addr(fx(k2, f, 0), fx(k2, f, 1), k2.at()), 0)};
               return k2.eq(e, k2.old(e));
           };
           sp.body = [=](Kit&, Function*)
           {
               return std::vector<const Stmt*> {};
           };
           build(k, sp);
           // wf_method #2: the tie's fact (an `f__wf` precondition) names the leaf's slot inside [offset_of(p) + k, ...)
           needs(k, "requires (((((offset_of(p_p__0) + p_k__1) <= offset_of(parent_of(", 1U);
       });
    // ---- a cell beside the range (atom_returns #1): void g(int *p, int k, int n, int *q) requires(reads_range(p + k, n) && reads(*q)) ensures(same) ----
    lc("e2c3b1_cell_beside_reads_range_ok",
       "reads_range(p + k, n) beside reads(*q) (a borrowed cell that may lie inside the range): the return's amount of q's cell adds the range's amount where the cell is inside [offset_of(p) + k, ...); verifies",
       [=](Kit& k)
       {
           Function* g {k.fn("g", k.vd, {{"p", k.ptr(k.i32)}, {"k", k.i32}, {"n", k.i32}, {"q", k.ptr(k.i32)}})};
           const auto cell = [&](int amount)
           {
               return k.b.atom(AtomKind::Reads, k.b.text(k.F(g, 3), "q"), amount, k.at());
           };
           const auto range = [&](int amount)
           {
               return k.b.range_atom(AtomKind::ReadsRange, fx(k, g, 0), fx(k, g, 2), amount, k.at(), fx(k, g, 1));
           };
           k.req(g, k.land(k.land(bounds(k, g, "0"), range(0)), cell(1)));
           k.ens(g, k.land(range(0), cell(1)));
           g->body = k.blk({});
           k.done(g);
           needs(k, "((offset_of(p_p__0) + p_k__1) <= offset_of(", 2U);
       });
}

// ---- C3 Task 2: the element read through pointer arithmetic in a contract, `*(p + i)` and `*(p - i)` (record 0065 items 3 and 7; record 0060 item 5's path) ----
void define_e2c3r_cases()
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
    // `*(p + e)` or `*(p - e)` of the formal `p` (parameter `p`), and `p[e]`
    auto arith = [=](Kit& k, Function* f, int p, const Expr* idx, ElemForm form)
    {
        return k.deref(k.b.elem_addr(fx(k, f, p), idx, k.at(), form));
    };
    // the body's copy of parameter `p`: a read and a store of `p[idx]`
    auto bat = [=](Kit& k, Function* f, int p, const Expr* idx)
    {
        return k.b.elem_addr(k.pn(f->param_var(p)), idx, k.at());
    };
    const auto needs = [](Kit& k, const std::string& needle, size_t min, size_t max)
    {
        k.text_checks.push_back(
            [=](const std::string& t) -> std::string
            {
                size_t n {0U};
                for (size_t at {t.find(needle)}; at != std::string::npos; at = t.find(needle, at + 1U))
                {
                    ++n;
                }
                return n >= min && n <= max ? std::string {}
                                            : "expected " + std::to_string(min) + " to " + std::to_string(max) +
                                                  " of `" + needle + "`, found " + std::to_string(n);
            });
    };
    // ---- the Add form: int f(int *p, int n) requires(3 <= n && n <= 100 && owns_range(p, n) && *(p + 1) < 100) ensures(owns_range(p, n) && *(p + 1) == old(*(p + 1)) + 1) ----
    // `body`: 0 `p[1] = p[1] + 1`, 1 `p[1] = p[1] + 2`, 2 `p[2] = 0`
    const auto inc = [=](Kit& k, int body) -> std::pair<Function*, const Stmt*>
    {
        Function* f {k.fn("f", k.i32, {{"p", PI(k)}, {"n", k.i32}})};
        const Expr* ra {k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at())};
        k.req(f, k.land(k.land(k.ge_c(fx(k, f, 1), k.i32, "3"), k.le_c(fx(k, f, 1), k.i32, "100")),
                        k.land(ra, k.lt(arith(k, f, 0, N(k, "1"), ElemForm::Add), N(k, "100")))));
        const Expr* ea {k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at())};
        k.ens(f, k.land(ea, k.eq(arith(k, f, 0, N(k, "1"), ElemForm::Add),
                                 k.add(k.old(arith(k, f, 0, N(k, "1"), ElemForm::Add)), N(k, "1")))));
        const Stmt* w {nullptr};
        if (body == 2)
        {
            w = k.store(bat(k, f, 0, N(k, "2")), N(k, "0"));
        }
        else
        {
            w = k.store(bat(k, f, 0, N(k, "1")), k.add(k.deref(bat(k, f, 0, N(k, "1"))), N(k, body == 0 ? "1" : "2")));
        }
        const Stmt* r {k.ret(N(k, "0"))};
        f->body = k.blk({w, r});
        k.done(f);
        return {f, r};
    };
    lc("e2c3r_add_inc_ok",
       "requires(owns_range(p, n) && *(p + 1) < 100) ensures(owns_range(p, n) && *(p + 1) == old(*(p + 1)) + 1) { p[1] = p[1] + 1; }: the element read `p[1]` spelled `*(p + 1)`, framed by the range, old and new; verifies",
       [=](Kit& k)
       {
           inc(k, 0);
       });
    lc("e2c3r_add_inc_wrong_fail", "the same body adds 2: postcondition at the return",
       [=](Kit& k)
       {
           k.fail("postcondition", inc(k, 1).second->loc);
       });
    lc("e2c3r_add_inc_other_slot_fail",
       "the same body writes p[2] = 0 and leaves p[1]: postcondition at the return (the read is the cell p[1], not p[2])",
       [=](Kit& k)
       {
           k.fail("postcondition", inc(k, 2).second->loc);
       });
    // a caller: int a[3] = {0, 5, 0}; f(&a[0], 3); check(a[1] == 6): the ensures' two states are two ghost values (the old key is not the post key)
    const auto caller = [=](Kit& k, const char* want) -> const Stmt*
    {
        Function* callee {inc(k, 0).first};
        Function* g {k.fn("c", k.vd)};
        Var* a {g->new_local("a", k.prog.array_of(k.i32, 3U), k.at())};
        g->mark_address_taken(a);
        const auto aat = [&](const char* i)
        {
            return k.b.elem_addr(k.addr(a), N(k, i), k.at());
        };
        std::vector<const Stmt*> st {k.decl(a, nullptr)};
        st.push_back(k.store(aat("0"), N(k, "0")));
        st.push_back(k.store(aat("1"), N(k, "5")));
        st.push_back(k.store(aat("2"), N(k, "0")));
        st.push_back(k.es(k.call(callee, {aat("0"), N(k, "3")})));
        const Stmt* ck {k.chk(k.eq(k.deref(aat("1")), N(k, want)))};
        st.push_back(ck);
        if (k.vac_tail)
        {
            const Stmt* v {k.chk(k.no())};
            st.push_back(v);
            k.vac_loc = v->loc;
        }
        g->body = k.blkc(std::move(st));
        k.done(g);
        return ck;
    };
    lc("e2c3r_call_inc_ok",
       "int a[3] = {0, 5, 0}; f(&a[0], 3); check(a[1] == 6): the caller uses the ensures' read through `p + 1`",
       [=](Kit& k)
       {
           caller(k, "6");
       });
    lc("e2c3r_call_inc_vacuity",
       "the same with check(false) after it: it fails (the facts of the call are not inconsistent)",
       [=](Kit& k)
       {
           k.vac_tail = true;
           caller(k, "6");
           k.fail("check", k.vac_loc);
       });
    lc("e2c3r_call_inc_wrong_fail", "the same checks a[1] == 7: the check fails",
       [=](Kit& k)
       {
           k.fail("check", caller(k, "7")->loc);
       });
    // ---- outside the range ----
    lc("e2c3r_add_past_fail",
       "requires(1 <= n && n <= 100 && owns_range(p, n) && *(p + n) == 0): the read is one past the range: permission at the read in f__wf (one error)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"p", PI(k)}, {"n", k.i32}})};
           const Expr* ra {k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at())};
           const Expr* rd {arith(k, f, 0, fx(k, f, 1), ElemForm::Add)};
           k.req(f, k.land(k.land(k.ge_c(fx(k, f, 1), k.i32, "1"), k.le_c(fx(k, f, 1), k.i32, "100")),
                           k.land(ra, k.eq(rd, N(k, "0")))));
           f->body = k.blk({k.ret(N(k, "0"))});
           k.done(f);
           k.fail("permission", rd->loc);
       });
    // a range at an offset frames the read at the offset and not below it: int f(int *p, int n) requires(1 <= n && n <= 100 && owns_range(p + 2, n) && *(p + E) == 0)
    const auto at_offset = [=](Kit& k, const char* e) -> const Expr*
    {
        Function* f {k.fn("f", k.i32, {{"p", PI(k)}, {"n", k.i32}})};
        const Expr* ra {k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at(), N(k, "2"))};
        const Expr* rd {arith(k, f, 0, N(k, e), ElemForm::Add)};
        k.req(f, k.land(k.land(k.ge_c(fx(k, f, 1), k.i32, "1"), k.le_c(fx(k, f, 1), k.i32, "100")),
                        k.land(ra, k.eq(rd, N(k, "0")))));
        f->body = k.blk({k.ret(N(k, "0"))});
        k.done(f);
        return rd;
    };
    lc("e2c3r_add_at_offset_ok",
       "requires(owns_range(p + 2, n) && *(p + 2) == 0): the first cell of the range at the offset; verifies",
       [=](Kit& k)
       {
           at_offset(k, "2");
       });
    lc("e2c3r_add_below_offset_fail",
       "requires(owns_range(p + 2, n) && *(p + 1) == 0): one below the range: permission at the read",
       [=](Kit& k)
       {
           k.fail("permission", at_offset(k, "1")->loc);
       });
    // ---- the Sub form: int g(int *p, int *r, unsigned i, int n)
    //      requires(i == IV && 6 <= n && n <= 100 && p == r + 2 && owns_range(r, n) && *(p - RQ) == 0) ensures(owns_range(r, n) && *(p - 1) == old(*(p - 1))) ----
    // the range frames r[0, n); p is r + 2, so `p - 1` is r[1] and `p - 3` is r[-1] (below the range, though r[5] if the form's sign were dropped)
    // `rq`: the amount read in the requires (a constant, or "i"), `iv`: the value of i, `body`: 0 nothing, 1 `r[1] = 5`, 2 `r[3] = 5`
    const auto subf = [=](Kit& k, const char* rq, const char* iv, int body,
                          bool plus1 = false) -> std::pair<const Expr*, const Stmt*>
    {
        Function* f {k.fn("g", k.i32, {{"p", PI(k)}, {"r", PI(k)}, {"i", k.u32}, {"n", k.i32}})};
        const Expr* ra {k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 1), fx(k, f, 3), 0, k.at())};
        const Expr* amount {std::string(rq) == "i" ? fx(k, f, 2) : N(k, rq)};
        const Expr* rd {arith(k, f, 0, amount, ElemForm::Sub)};
        const Expr* tie {k.eq(fx(k, f, 0), k.b.elem_addr(fx(k, f, 1), N(k, "2"), k.at(), ElemForm::Add))};
        k.req(f, k.land(k.land(k.eq_c(fx(k, f, 2), k.u32, iv),
                               k.land(k.ge_c(fx(k, f, 3), k.i32, "6"), k.le_c(fx(k, f, 3), k.i32, "100"))),
                        k.land(ra, k.land(tie, plus1 ? k.land(k.eq(rd, N(k, "0")),
                                                              k.eq(arith(k, f, 0, N(k, "1"), ElemForm::Add), N(k, "0")))
                                                     : k.eq(rd, N(k, "0"))))));
        const Expr* ea {k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 1), fx(k, f, 3), 0, k.at())};
        k.ens(f, k.land(ea, k.eq(arith(k, f, 0, N(k, "1"), ElemForm::Sub),
                                 k.old(arith(k, f, 0, N(k, "1"), ElemForm::Sub)))));
        std::vector<const Stmt*> st;
        if (body != 0)
        {
            st.push_back(k.store(bat(k, f, 1, N(k, body == 1 ? "1" : "3")), N(k, "5")));
        }
        const Stmt* r {k.ret(N(k, "0"))};
        st.push_back(r);
        f->body = k.blk(std::move(st));
        k.done(f);
        return {rd, r};
    };
    lc("e2c3r_sub_read_ok",
       "p == r + 2, requires(owns_range(r, n) && *(p - 1) == 0) ensures(owns_range(r, n) && *(p - 1) == old(*(p - 1))): `p - 1` is r[1], inside the range; verifies",
       [=](Kit& k)
       {
           subf(k, "1", "1", 0);
           // `old(*(p - 1))` and `*(p - 1)` are two states of one read: two ghost values in f__wf
           needs(k, "hv_e0_pre: Int", 1U, 1U);
           needs(k, "hv_e0_post: Int", 1U, 1U);
       });
    lc("e2c3r_sub_and_add_two_keys_ok",
       "requires(p == r + 2 && owns_range(r, n) && *(p - 1) == 0 && *(p + 1) == 0): `p - 1` (r[1]) and `p + 1` (r[3]) are two elements, two keys, two ghost values in f__wf; verifies",
       [=](Kit& k)
       {
           subf(k, "1", "1", 0, true);
           needs(k, "hv_e1_pre: Int", 1U, 1U);
           needs(k, "hv_e2_pre: Int", 0U, 0U);
       });
    lc("e2c3r_sub_write_hit_fail",
       "the same body writes r[1] = 5: postcondition at the return (`p - 1` is the cell r[1], so its value changed)",
       [=](Kit& k)
       {
           k.fail("postcondition", subf(k, "1", "1", 1).second->loc);
       });
    lc("e2c3r_sub_write_far_ok",
       "the same body writes r[3] = 5: the ensures holds (`p - 1` is r[1], not r[3]: the form's sign is not dropped); verifies",
       [=](Kit& k)
       {
           subf(k, "1", "1", 2);
       });
    lc("e2c3r_sub_below_fail",
       "requires(p == r + 2 && owns_range(r, n) && *(p - 3) == 0): `p - 3` is r[-1], below the range: permission at the read (one error)",
       [=](Kit& k)
       {
           k.fail("permission", subf(k, "3", "1", 0).first->loc);
       });
    lc("e2c3r_sub_unsigned_ok",
       "the same read written `*(p - i)` with `unsigned i`, i == 1: the subtracted operand is the element count 1 (p[-1] is r[1]); verifies",
       [=](Kit& k)
       {
           subf(k, "i", "1", 0);
       });
    lc("e2c3r_sub_unsigned_below_fail",
       "`*(p - i)` with unsigned i == 3: the cell r[-1], below the range: permission at the read (the operand is not wrapped to a large number nor negated)",
       [=](Kit& k)
       {
           k.fail("permission", subf(k, "i", "3", 0).first->loc);
       });
    // ---- two reads of a contract that may be one cell: f__wf ties their ghost values when the places are equal (`pa == pb ==> hv_a == hv_b`); the place of `*(p - 1)` is the slot BELOW p ----
    // int g(int *p, int *r, int n) requires(6 <= n && n <= 100 && owns_range(r, n) && p == r + 2 && *(p - 1) == 1 && *(p + 1) == 0 && *(r <below ? - 1 : + 4>) == 0)
    // `p - 1` is r[1] and `p + 1` is r[3]: two cells, so the requires is consistent; with the tie taken at the slot ABOVE p for `p - 1` the two reads would be one cell, one value, and the rest of f__wf vacuous
    const auto alias = [=](Kit& k, bool below) -> const Expr*
    {
        Function* f {k.fn("g", k.i32, {{"p", PI(k)}, {"r", PI(k)}, {"n", k.i32}})};
        const Expr* ra {k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 1), fx(k, f, 2), 0, k.at())};
        const Expr* tie {k.eq(fx(k, f, 0), k.b.elem_addr(fx(k, f, 1), N(k, "2"), k.at(), ElemForm::Add))};
        const Expr* last {arith(k, f, 1, N(k, below ? "1" : "4"), below ? ElemForm::Sub : ElemForm::Add)};
        k.req(f, k.land(k.land(k.ge_c(fx(k, f, 2), k.i32, "6"), k.le_c(fx(k, f, 2), k.i32, "100")),
                        k.land(ra, k.land(tie, k.land(k.eq(arith(k, f, 0, N(k, "1"), ElemForm::Sub), N(k, "1")),
                                                      k.land(k.eq(arith(k, f, 0, N(k, "1"), ElemForm::Add), N(k, "0")),
                                                             k.eq(last, N(k, "0"))))))));
        f->body = k.blk({k.ret(N(k, "0"))});
        k.done(f);
        return last;
    };
    lc("e2c3r_alias_tie_two_cells_ok",
       "requires(p == r + 2 && owns_range(r, n) && *(p - 1) == 1 && *(p + 1) == 0 && *(r + 4) == 0): three cells r[1], r[3], r[4], all inside the range; verifies",
       [=](Kit& k)
       {
           alias(k, false);
       });
    lc("e2c3r_alias_tie_below_fail",
       "the same ending in *(r - 1) == 0: one below the range, permission at that read (one error: the first two reads are two cells, so the requires is not vacuous)",
       [=](Kit& k)
       {
           k.fail("permission", alias(k, true)->loc);
       });
    // ---- one element, two spellings: `p[1]` and `*(p + 1)` are one key (one ghost value in f__wf) ----
    lc("e2c3r_two_spellings_one_ghost_ok",
       "requires(owns_range(p, n) && p[1] == *(p + 1)) ensures(owns_range(p, n) && *(p + 1) == p[1]): the two spellings of one element share one ghost value in f__wf; verifies",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"p", PI(k)}, {"n", k.i32}})};
           const Expr* ra {k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at())};
           k.req(f, k.land(k.land(k.ge_c(fx(k, f, 1), k.i32, "3"), k.le_c(fx(k, f, 1), k.i32, "100")),
                           k.land(ra, k.eq(k.deref(k.b.elem_addr(fx(k, f, 0), N(k, "1"), k.at())),
                                           arith(k, f, 0, N(k, "1"), ElemForm::Add)))));
           const Expr* ea {k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at())};
           k.ens(f, k.land(ea, k.eq(arith(k, f, 0, N(k, "1"), ElemForm::Add),
                                    k.deref(k.b.elem_addr(fx(k, f, 0), N(k, "1"), k.at())))));
           f->body = k.blk({k.ret(N(k, "0"))});
           k.done(f);
           needs(k, "hv_e1_pre", 0U, 0U);
       });
}

// ---- audit round C-a's fixes (record 0065 item 7: "Its `overflow` row", question 528; findings 4, 5 and 6): the cases are named `e2cf_*` ----
void define_e2cf_cases()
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
    auto live = [=](Kit& k, Function* f, int i)
    {
        return k.b.atom(AtomKind::Live, fx(k, f, i), i, k.at());
    };
    // void f(int *p, int *q, <T> k) requires(live(p) && live(q) && <order ? p <= q : true> && COND) ensures(live(p) && live(q)) {}; `make` builds COND from the difference `q - p` and the parameter `k`
    // (the third parameter: a `long`, or an `unsigned long` for the conversion twins)
    auto diff_req = [=](Kit& k, Type kt, bool order,
                        const std::function<const Expr*(Kit&, const Expr*, const Expr*)>& make, const Expr** diff_out,
                        const Expr** top_out = nullptr) -> Function*
    {
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}, {"k", kt}})};
        const Expr* d {k.b.ptr_diff(fx(k, f, 1), fx(k, f, 0), k.i64, k.at())};
        *diff_out = d;
        const Expr* c {make(k, d, fx(k, f, 2))};
        if (top_out != nullptr)
        {
            *top_out = c;
        }
        const Expr* pre {k.land(live(k, f, 0), live(k, f, 1))};
        if (order)
        {
            pre = k.land(pre, k.le(fx(k, f, 0), fx(k, f, 1)));
        }
        k.req(f, k.land(pre, c));
        k.ens(f, k.land(live(k, f, 0), live(k, f, 1)));
        f->body = k.blk({});
        k.done(f);
        return f;
    };
    // ---- F-528: the difference as the direct operand of a comparison with a signed operand of its type or wider: no `overflow` row in an annotation ----
    lc("e2cf_diff_eq_long_ok",
       "requires(live(p) && live(q) && p <= q && q - p == k) with a long k: the comparison reads the exact difference, no overflow row",
       [=](Kit& k)
       {
           const Expr* d {nullptr};
           diff_req(
               k, k.i64, true,
               [&](Kit& kk, const Expr* dd, const Expr* kv)
               {
                   return kk.eq(dd, kv);
               },
               &d);
       });
    lc("e2cf_diff_eq_int_k_ok",
       "the same with an int k: C converts k to long, so the node on that side is a conversion of k and the difference itself is the direct operand",
       [=](Kit& k)
       {
           const Expr* d {nullptr};
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}, {"k", k.i32}})};
           d = k.b.ptr_diff(fx(k, f, 1), fx(k, f, 0), k.i64, k.at());
           k.req(f, k.land(k.land(k.land(live(k, f, 0), live(k, f, 1)), k.le(fx(k, f, 0), fx(k, f, 1))),
                           k.eq(d, k.cv(k.i64, fx(k, f, 2)))));
           k.ens(f, k.land(live(k, f, 0), live(k, f, 1)));
           f->body = k.blk({});
           k.done(f);
       });
    lc("e2cf_diff_right_operand_ok",
       "requires(... && p <= q && k <= q - p) with a long k: the difference on the right of the comparison is as direct",
       [=](Kit& k)
       {
           const Expr* d {nullptr};
           diff_req(
               k, k.i64, true,
               [&](Kit& kk, const Expr* dd, const Expr* kv)
               {
                   return kk.le(kv, dd);
               },
               &d);
       });
    lc("e2cf_diff_ne_ok", "requires(... && p <= q && q - p != k) with a long k: != is a comparison too",
       [=](Kit& k)
       {
           const Expr* d {nullptr};
           diff_req(
               k, k.i64, true,
               [&](Kit& kk, const Expr* dd, const Expr* kv)
               {
                   return kk.ne(dd, kv);
               },
               &d);
       });
    lc("e2cf_diff_unordered_one_row_fail",
       "requires(live(p) && live(q) && q - p == k) with no ordering: the one-object row fails and nothing else (the overflow row is not written)",
       [=](Kit& k)
       {
           const Expr* d {nullptr};
           diff_req(
               k, k.i64, false,
               [&](Kit& kk, const Expr* dd, const Expr* kv)
               {
                   return kk.eq(dd, kv);
               },
               &d);
           k.fail("pointer-comparison", d->loc);
       });
    lc("e2cf_diff_plus_one_fail",
       "requires(... && p <= q && (q - p) + 1 == k): the difference is the operand of an addition, so its overflow row stays; the addition's own row fails beside it",
       [=](Kit& k)
       {
           const Expr* d {nullptr};
           const Expr* top {nullptr};
           diff_req(
               k, k.i64, true,
               [&](Kit& kk, const Expr* dd, const Expr* kv)
               {
                   return kk.eq(kk.add(dd, kk.num(kk.i64, "1")), kv);
               },
               &d, &top);
           k.fail("overflow", d->loc);
           k.fail("overflow", top->a->loc);
       });
    lc("e2cf_diff_unsigned_fail",
       "requires(... && p <= q && q - p == n) with an unsigned long n: C converts the difference, so the node under the comparison is the conversion and the overflow row stays",
       [=](Kit& k)
       {
           const Expr* d {nullptr};
           diff_req(
               k, k.u64, true,
               [&](Kit& kk, const Expr* dd, const Expr* nv)
               {
                   return kk.eq(kk.cv(kk.u64, dd), nv);
               },
               &d);
           k.fail("overflow", d->loc);
       });
    lc("e2cf_diff_negated_fail",
       "requires(... && p <= q && -(q - p) <= k): the difference is the operand of a negation, its overflow row stays",
       [=](Kit& k)
       {
           const Expr* d {nullptr};
           diff_req(
               k, k.i64, true,
               [&](Kit& kk, const Expr* dd, const Expr* kv)
               {
                   return kk.le(kk.neg(dd), kv);
               },
               &d);
           k.fail("overflow", d->loc);
       });
    lc("e2cf_diff_converted_to_int_fail",
       "requires(... && p <= q && (int)(q - p) == m) with an int m: the conversion of the difference keeps its overflow row, and the conversion's own row fails beside it",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}, {"m", k.i32}})};
           const Expr* d {k.b.ptr_diff(fx(k, f, 1), fx(k, f, 0), k.i64, k.at())};
           const Expr* cvd {k.cv(k.i32, d)};
           k.req(f, k.land(k.land(k.land(live(k, f, 0), live(k, f, 1)), k.le(fx(k, f, 0), fx(k, f, 1))),
                           k.eq(cvd, fx(k, f, 2))));
           k.ens(f, k.land(live(k, f, 0), live(k, f, 1)));
           f->body = k.blk({});
           k.done(f);
           k.fail("overflow", d->loc);
           k.fail("conversion", cvd->loc);
       });
    // the auditor's section 6.3: the difference as a `pure` application's argument keeps its row (a user row), in a requires and in a check; never an internal row
    const auto twice = [=](Kit& k) -> Function*
    {
        Function* g {k.fn("twice", k.i64, {{"d", k.i64}})};
        g->pure = true;
        g->pure_body = k.F(g, 0);
        k.done(g);
        return g;
    };
    lc("e2cf_diff_pure_arg_requires_fail",
       "requires(live(p) && live(q) && p <= q && twice(q - p) >= 0): the difference is an application's argument, so its overflow row stays and the application's parameter-range row keeps its premise (no internal row fails)",
       [=](Kit& k)
       {
           Function* g {twice(k)};
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           const Expr* d {k.b.ptr_diff(fx(k, f, 1), fx(k, f, 0), k.i64, k.at())};
           const Expr* ap {k.b.apply(g, {d}, "twice(q - p)", k.at())};
           k.req(f, k.land(k.land(k.land(live(k, f, 0), live(k, f, 1)), k.le(fx(k, f, 0), fx(k, f, 1))),
                           k.ge(ap, k.num(k.i64, "0"))));
           k.ens(f, k.land(live(k, f, 0), live(k, f, 1)));
           f->body = k.blk({});
           k.done(f);
           k.fail("overflow", d->loc);
       });
    lc("e2cf_diff_pure_arg_check_fail",
       "the same application in a check of the body: the overflow row of the difference is a check row at the argument",
       [=](Kit& k)
       {
           Function* g {twice(k)};
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           k.req(f, k.land(k.land(live(k, f, 0), live(k, f, 1)), k.le(fx(k, f, 0), fx(k, f, 1))));
           k.ens(f, k.land(live(k, f, 0), live(k, f, 1)));
           const Expr* d {k.b.ptr_diff(k.pn(f->param_var(1)), k.pn(f->param_var(0)), k.i64, k.at())};
           const Expr* ap {k.b.apply(g, {d}, "twice(q - p)", k.at())};
           f->body = k.blk({k.chk(k.ge(ap, k.num(k.i64, "0")))});
           k.done(f);
           k.fail("overflow", d->loc);
       });
    lc("e2cf_diff_ensures_bodiless_ok",
       "long f(p, q) requires(live(p) && live(q) && p <= q) ensures(live(p) && live(q) && r == q - p), no body: the ensures compares the exact difference (no row in f__wf)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.i64, {{"p", PI(k)}, {"q", PI(k)}})};
           k.req(f, k.land(k.land(live(k, f, 0), live(k, f, 1)), k.le(fx(k, f, 0), fx(k, f, 1))));
           k.ens(f, k.land(k.land(live(k, f, 0), live(k, f, 1)),
                           k.eq(k.R(f), k.b.ptr_diff(fx(k, f, 1), fx(k, f, 0), k.i64, k.at()))));
           k.trusted(f);
           k.done(f);
       });
    lc("e2cf_diff_code_row_stays_fail",
       "long f(p, q) requires(live(p) && live(q) && p <= q) { return q - p; }: IN CODE the difference keeps its overflow row (no row is dropped outside an annotation)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.i64, {{"p", PI(k)}, {"q", PI(k)}})};
           k.req(f, k.land(k.land(live(k, f, 0), live(k, f, 1)), k.le(fx(k, f, 0), fx(k, f, 1))));
           k.ens(f, k.land(live(k, f, 0), live(k, f, 1)));
           const Expr* d {k.b.ptr_diff(k.pn(f->param_var(1)), k.pn(f->param_var(0)), k.i64, k.at())};
           f->body = k.blk({k.ret(d)});
           k.done(f);
           k.fail("overflow", d->loc);
       });
    lc("e2cf_diff_check_ok",
       "void f(p, q) requires(live(p) && live(q) && p <= q) { check(q - p == k); } with a long local-free parameter k: the check's comparison is direct too, so the row is not written",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}, {"k", k.i64}})};
           k.req(f, k.land(k.land(live(k, f, 0), live(k, f, 1)), k.le(fx(k, f, 0), fx(k, f, 1))));
           k.req(f, k.eq(k.b.ptr_diff(fx(k, f, 1), fx(k, f, 0), k.i64, k.at()), fx(k, f, 2)));
           k.ens(f, k.land(live(k, f, 0), live(k, f, 1)));
           const Expr* d {k.b.ptr_diff(k.pn(f->param_var(1)), k.pn(f->param_var(0)), k.i64, k.at())};
           f->body = k.blk({k.chk(k.eq(d, k.pn(f->param_var(2))))});
           k.done(f);
       });
    // ---- F-5: the invariant of a `do { } while (0)` loop is an annotation ----
    // void f(int *p, int *q) requires(!(p < q)) { invariant(!(p < q)) do { } while (0); }  (the ordering is a statement: nothing to fail; as code it was a row)
    auto once = [=](Kit& k, const std::function<const Expr*(Kit&, Function*)>& inv,
                    const std::function<const Stmt*(Kit&, Function*)>& after, const Expr* (*pre)(Kit&, Function*),
                    SrcLoc* inv_loc) -> Function*
    {
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
        const Expr* lv {k.land(live(k, f, 0), live(k, f, 1))};
        k.req(f, pre != nullptr ? k.land(lv, pre(k, f)) : lv);
        k.ens(f, k.land(live(k, f, 0), live(k, f, 1)));
        const Clause c {k.cl(inv(k, f))};
        if (inv_loc != nullptr)
        {
            *inv_loc = c.loc;
        }
        const int id {k.jid()};
        std::vector<const Stmt*> st {k.loop(k.no(), {c}, {}, k.blk({}), nullptr, LoopForm::DoOnce, id)};
        if (after != nullptr)
        {
            st.push_back(after(k, f));
        }
        f->body = k.blk(st);
        k.done(f);
        return f;
    };
    const auto not_lt = [](Kit& k, Function* f) -> const Expr*
    {
        return k.lnot(k.lt(k.pn(f->param_var(0)), k.pn(f->param_var(1))));
    };
    const auto not_lt_formal = +[](Kit& k, Function* f) -> const Expr*
    {
        return k.lnot(k.lt(k.b.text(k.F(f, 0), "p"), k.b.text(k.F(f, 1), "q")));
    };
    lc("e2cf_once_inv_order_ok",
       "requires(!(p < q)) { invariant(!(p < q)) do { } while (0); }: the invariant's ordering is the statement, so it holds at entry (as code it drew the one-object row and failed)",
       [=](Kit& k)
       {
           once(k, not_lt, nullptr, not_lt_formal, nullptr);
       });
    lc("e2cf_once_inv_order_not_given_fail",
       "requires(!(p < q)) { invariant(p <= q) do { } while (0); }: the negation of the statement does not give p <= q: invariant-entry fails at the clause",
       [=](Kit& k)
       {
           SrcLoc at;
           once(
               k,
               [](Kit& kk, Function* f)
               {
                   return kk.le(kk.pn(f->param_var(0)), kk.pn(f->param_var(1)));
               },
               nullptr, not_lt_formal, &at);
           // Silicon reports the conjuncts of the asserted statement that fail, one by one (the pointers are live, so: one block, the offsets)
           for (int n {0}; n < 2; ++n)
           {
               k.fail("invariant-entry", at);
           }
       });
    lc("e2cf_once_code_order_after_fail",
       "requires(!(p < q)) { invariant(!(p < q)) do { } while (0); if (p < q) { } }: the invariant holds; the comparison after the loop is code and reports pointer-comparison",
       [=](Kit& k)
       {
           const Expr* cmp {nullptr};
           once(
               k, not_lt,
               [&](Kit& kk, Function* f)
               {
                   cmp = kk.lt(kk.pn(f->param_var(0)), kk.pn(f->param_var(1)));
                   return kk.iff(cmp, kk.blk({}));
               },
               not_lt_formal, nullptr);
           k.fail("pointer-comparison", cmp->loc);
       });
    lc("e2cf_once_inv_diff_ok",
       "requires(live(p) && live(q) && p <= q) { invariant(q - p >= 0) do { } while (0); }: the invariant is an annotation, so the difference compared with a long constant draws no overflow row (as code it drew one, which nothing proves)",
       [=](Kit& k)
       {
           once(
               k,
               [](Kit& kk, Function* f)
               {
                   return kk.ge(kk.b.ptr_diff(kk.pn(f->param_var(1)), kk.pn(f->param_var(0)), kk.i64, kk.at()),
                                kk.num(kk.i64, "0"));
               },
               nullptr,
               +[](Kit& kk, Function* f) -> const Expr*
               {
                   return kk.le(kk.b.text(kk.F(f, 0), "p"), kk.b.text(kk.F(f, 1), "q"));
               },
               nullptr);
       });
    // ---- F-4 (finding 4): `&p[e]` as a VALUE is refused where `p + i` is: a contract's count, offset, index and trailing quantifier argument, a `pure` function's body and own contract, a measure ----
    const char* const count_text {
        "in the count, the offset, the index of an element or a trailing quantifier argument of a contract is not accepted"};
    const char* const measure_text {"in a measure (a `decreases`) is Part D's"};
    const char* const pure_text {"of the `pure` function 'h' is M4.5f1's"};
    // `(&p[1] == q) ? 1 : 2` over parameters (0, 1) of `f`: an int that holds the address of an element as a value
    auto sub_cond = [=](Kit& k, Function* f)
    {
        return k.cond(k.eq(k.b.elem_addr(fx(k, f, 0), N(k, "1"), k.at()), fx(k, f, 1)), N(k, "1"), N(k, "2"));
    };
    rc("e2cf_value_subscript_index", count_text,
       [=](Kit& k)
       {
           // void f(int *p, int *q) requires(p[(&p[1] == q) ? 1 : 2] == 0)
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           k.req(f, k.eq(k.deref(k.b.elem_addr(fx(k, f, 0), sub_cond(k, f), k.at())), N(k, "0")));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2cf_value_subscript_count", count_text,
       [=](Kit& k)
       {
           // void f(int *p, int *q) requires(owns_range(p, (&p[1] == q) ? 1 : 2))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), sub_cond(k, f), 0, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2cf_value_subscript_offset", count_text,
       [=](Kit& k)
       {
           // void f(int *p, int *q) requires(owns_range(p + ((&p[1] == q) ? 1 : 2), 2))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "2"), 0, k.at(), sub_cond(k, f)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2cf_value_subscript_forall_trailing", count_text,
       [=](Kit& k)
       {
           // bool zero_at(int k, const int *p, int m); void f(int *p, int *q) requires(forall zero_at(p, (&p[1] == q) ? 1 : 2))
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           const int id {0};
           const Expr* i {k.b.bound(id, k.i32.int_type, "i", k.at())};
           const std::vector<const Expr*> args {fx(k, f, 0), sub_cond(k, f)};
           const std::vector<Type> ptypes {PI(k), k.i32};
           std::vector<const Expr*> a;
           for (size_t j {0U}; j < args.size(); ++j)
           {
               a.push_back(k.b.forall_arg(id, static_cast<int>(j), ptypes[j], j == 0U ? "p" : "m", k.at()));
           }
           const Expr* elem {k.deref(k.b.elem_addr(a[0], i, k.at()))};
           const Expr* body {k.lor(k.lnot(k.land(k.ge_c(i, k.i32, "0"), k.lt(i, a[1]))), k.eq(elem, N(k, "0")))};
           k.req(f, k.b.forall(id, k.i32.int_type, body, args, "forall(zero_at)", "zero_at", k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2cf_value_subscript_pure_body", pure_text,
       [=](Kit& k)
       {
           // pure int h(int *a, int *b) { return (&a[1] == b) ? 1 : 2; }
           Function* h {k.fn("h", k.i32, {{"a", PI(k)}, {"b", PI(k)}})};
           h->pure = true;
           h->pure_body = sub_cond(k, h);
           k.done(h);
       });
    rc("e2cf_value_subscript_pure_requires", pure_text,
       [=](Kit& k)
       {
           // pure int h(int *a, int *b) requires(&a[1] == b) { return 1; }
           Function* h {k.fn("h", k.i32, {{"a", PI(k)}, {"b", PI(k)}})};
           h->pure = true;
           h->pure_body = N(k, "1");
           k.req(h, k.eq(k.b.elem_addr(fx(k, h, 0), N(k, "1"), k.at()), fx(k, h, 1)));
           k.done(h);
       });
    rc("e2cf_value_subscript_function_decreases", measure_text,
       [=](Kit& k)
       {
           // void f(int *p, int *q) decreases((&p[1] == q) ? 1 : 2)
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           k.dec(f, sub_cond(k, f));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2cf_value_subscript_loop_measure", measure_text,
       [=](Kit& k)
       {
           // void f(int *p, int *q) { int i = 0; while (i < 2) measure((&p[1] == q) ? 1 : 2) { i = i + 1; } }
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* m {k.cond(k.eq(k.b.elem_addr(k.pn(f->param_var(0)), N(k, "1"), k.at()), k.pn(f->param_var(1))),
                                 N(k, "1"), N(k, "2"))};
           f->body = k.blk({k.decl(i, N(k, "0")), k.whl(k.lt(k.v(i), N(k, "2")), {}, {k.cl(m)},
                                                        k.blk({k.asg(i, k.add(k.v(i), N(k, "1")))}))});
           k.done(f);
       });
    // the positive twins: `p[e]` as a READ is untouched in the same positions (a function's `decreases`, a `pure` function's body, a contract's index `p[1]`'s own read)
    lc("e2cf_read_subscript_function_decreases_ok",
       "void f(int *p) requires(owns_range(p, 3) && p[0] >= 0) ensures(owns_range(p, 3)) decreases(p[0]): a read in a measure is unchanged",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           k.req(f, k.land(k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "3"), 0, k.at()),
                           k.ge(k.deref(k.b.elem_addr(fx(k, f, 0), N(k, "0"), k.at())), N(k, "0"))));
           k.ens(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "3"), 0, k.at()));
           k.dec(f, k.deref(k.b.elem_addr(fx(k, f, 0), N(k, "0"), k.at())));
           f->body = k.blk({});
           k.done(f);
       });
    lc("e2cf_read_subscript_pure_body_ok",
       "pure int h(int *a) requires(reads_range(a, 3)) { return a[1]; }: a read in a pure body is unchanged",
       [=](Kit& k)
       {
           Function* h {k.fn("h", k.i32, {{"a", PI(k)}})};
           h->pure = true;
           h->pure_body = k.deref(k.b.elem_addr(fx(k, h, 0), N(k, "1"), k.at()));
           k.req(h, k.b.range_atom(AtomKind::ReadsRange, fx(k, h, 0), N(k, "3"), 0, k.at()));
           k.done(h);
       });
    // ---- F-6 (finding 6; question 530): the value form over a pointer to STRUCTURES in a requires, an ensures and a loop invariant (record 0064's rule for the element of a pointer to a structure is lifted for the value form only) ----
    const auto own_s = [=](Kit& k, Function* f)
    {
        // owns_range(p, 3) as a requires atom and its ensures partner
        k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "3"), 0, k.at()));
        k.ens(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "3"), 0, k.at()));
    };
    // struct P { int x; int y; }; struct P *h(struct P *p) requires(owns_range(p, 3)) ensures(owns_range(p, 3) && result == p + 1) { return p + <in_body>; }
    // void f(struct P *p) requires(owns_range(p, 3)) ensures(owns_range(p, 3)) { struct P *q = h(p); check(q == p + <in_caller>); }
    const auto struct_result = [=](Kit& k, const char* in_body, const char* in_caller) -> std::pair<SrcLoc, SrcLoc>
    {
        const Type sp {k.ptr(k.st(k.strukt("P", {{"x", k.i32}, {"y", k.i32}})))};
        Function* h {k.fn("h", sp, {{"p", sp}})};
        own_s(k, h);
        k.ens(h, k.eq(k.R(h), k.b.elem_addr(fx(k, h, 0), N(k, "1"), k.at(), ElemForm::Add)));
        const Stmt* rs {k.ret(k.b.elem_addr(k.pn(h->param_var(0)), N(k, in_body), k.at(), ElemForm::Add))};
        h->body = k.blk({rs});
        k.done(h);
        Function* f {k.fn("f", k.vd, {{"p", sp}})};
        own_s(k, f);
        Var* q {k.local(f, "q", sp)};
        const Stmt* ck {
            k.chk(k.eq(k.pn(q), k.b.elem_addr(k.pn(f->param_var(0)), N(k, in_caller), k.at(), ElemForm::Add)))};
        f->body = k.blk({k.decl(q, k.call(h, {k.pn(f->param_var(0))})), ck});
        k.done(f);
        return {rs->loc, ck->loc};
    };
    lc("e2cf_struct_result_add_ok",
       "struct P *h(struct P *p) requires(owns_range(p, 3)) ensures(owns_range(p, 3) && result == p + 1) { return p + 1; }, and a caller's check(q == p + 1): the value form over structures",
       [=](Kit& k)
       {
           struct_result(k, "1", "1");
       });
    lc("e2cf_struct_result_body_wrong_fail",
       "h returns p + 2 against ensures(result == p + 1): the postcondition fails",
       [=](Kit& k)
       {
           k.fail("postcondition", struct_result(k, "2", "1").first);
       });
    lc("e2cf_struct_result_caller_wrong_fail", "the caller checks q == p + 2 although h gave p + 1: the check fails",
       [=](Kit& k)
       {
           k.fail("check", struct_result(k, "1", "2").second);
       });
    // struct P { int x; int y; }; void f(struct P *p, struct P *q) requires(owns_range(p, 3)) requires(q == p + <n>) ensures(owns_range(p, 3)) {}
    const auto struct_req = [=](Kit& k, const char* n) -> const Expr*
    {
        const Type sp {k.ptr(k.st(k.strukt("P", {{"x", k.i32}, {"y", k.i32}})))};
        Function* f {k.fn("f", k.vd, {{"p", sp}, {"q", sp}})};
        own_s(k, f);
        const Expr* ea {k.b.elem_addr(fx(k, f, 0), N(k, n), k.at(), ElemForm::Add)};
        k.req(f, k.eq(fx(k, f, 1), ea));
        f->body = k.blk({});
        k.done(f);
        return ea;
    };
    lc("e2cf_struct_req_add_ok",
       "requires(owns_range(p, 3)) requires(q == p + 3) over struct P: one past the end is formed",
       [=](Kit& k)
       {
           struct_req(k, "3");
       });
    lc("e2cf_struct_req_beyond_fail",
       "q == p + 4 over owns_range(p, 3) of struct P: beyond one past the end, a row of f__wf",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", struct_req(k, "4")->loc);
       });
    // struct P *q = p; int i = 0; while (i < 2) invariant(0 <= i && i <= 2 && q == p + (i [+ 4])) { q = q + 1; i = i + 1; }   (over owns_range(p, 3))
    const auto struct_inv = [=](Kit& k, bool grows) -> std::pair<const Expr*, SrcLoc>
    {
        const Type sp {k.ptr(k.st(k.strukt("P", {{"x", k.i32}, {"y", k.i32}})))};
        Function* f {k.fn("f", k.vd, {{"p", sp}})};
        own_s(k, f);
        Var* i {k.local(f, "i", k.i32)};
        Var* q {k.local(f, "q", sp)};
        const Expr* off {grows ? k.add(k.v(i), N(k, "4")) : k.v(i)};
        const Expr* ea {k.b.elem_addr(k.pn(f->param_var(0)), off, k.at(), ElemForm::Add)};
        const Expr* top {k.land(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "2")), k.eq(k.v(q), ea))};
        const Clause invc {k.cl(top)};
        std::vector<const Stmt*> body;
        if (!grows)
        {
            body.push_back(k.asg(q, k.b.elem_addr(k.v(q), N(k, "1"), k.at(), ElemForm::Add)));
        }
        body.push_back(k.asg(i, k.add(k.v(i), N(k, "1"))));
        const Stmt* loop {k.whl(k.lt(k.v(i), N(k, "2")), {invc}, {k.cl(k.sub(N(k, "2"), k.v(i)))}, k.blk(body))};
        f->body = k.blk({k.decl(i, N(k, "0")), k.decl(q, k.pn(f->param_var(0))), loop});
        k.done(f);
        return {ea, invc.loc};
    };
    lc("e2cf_struct_inv_add_ok",
       "invariant(i <= 2 && q == p + i) over owns_range(p, 3) of struct P, q = q + 1 each iteration: the bound row is an obligation line",
       [=](Kit& k)
       {
           struct_inv(k, false);
       });
    lc("e2cf_struct_inv_grows_fail",
       "invariant(q == p + (i + 4)) over struct P: the bound row's obligation line fails on entry, beside the value clause",
       [=](Kit& k)
       {
           const auto r {struct_inv(k, true)};
           k.fail_only("out-of-bounds", r.first->loc, 2U, 0U);
           k.fail("invariant-entry", r.second);
       });
}

// ---- C3 Step B2: a CALLER of a function whose contract holds a range atom at an offset (record 0065 item 8; record 0060 items 6, 8 and 10) ----
void define_e2c3b2_cases()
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
    // a read of the formal `p`'s element in a contract, and the body's copy of parameter `p`: an element address, a read, a store
    auto crd = [=](Kit& k, Function* f, const Expr* idx)
    {
        return k.deref(k.b.elem_addr(fx(k, f, 0), idx, k.at()));
    };
    auto bat = [=](Kit& k, Function* f, int p, const Expr* idx)
    {
        return k.b.elem_addr(k.pn(f->param_var(p)), idx, k.at());
    };
    auto bwr = [=](Kit& k, Function* f, int p, const Expr* idx, const Expr* v)
    {
        return k.store(bat(k, f, p, idx), v);
    };
    // the emitted text holds `needle` at least `min` times
    [[maybe_unused]] const auto needs = [](Kit& k, const std::string& needle, size_t min)
    {
        k.text_checks.push_back(
            [=](const std::string& t) -> std::string
            {
                size_t n {0U};
                for (size_t at {t.find(needle)}; at != std::string::npos; at = t.find(needle, at + 1U))
                {
                    ++n;
                }
                return n >= min
                           ? std::string {}
                           : "expected " + std::to_string(min) + " of `" + needle + "`, found " + std::to_string(n);
            });
    };
    // ---- the callees: int f(int *p, int k, int n) requires(k <= 100 && 1 <= n <= 100 && <atom over p + k, n>) [ensures(...)] { ...; return 0; } ----
    enum class CK
    {
        Owns, // owns_range(p + k, n), ensures owns_range(p + k, n) && p[k] == 7; writes p[k] = 7 and p[k + n - 1] = p[k]
        Partnerless, // owns_range(p + k, n), no ensures: the callee keeps the range; writes p[k] = 1 and p[k + n - 1] = 2
        Reads,       // reads_range(p + k, n), ensures reads_range(p + k, n) && p[k] == old(p[k])
        Elem         // owns(p[k]) (the range of one), ensures owns(p[k]) && p[k] == 5; writes p[k] = 5
    };
    const auto callee = [=](Kit& k, CK kind, bool floor0) -> Function*
    {
        Function* f {k.fn("f", k.i32, {{"p", PI(k)}, {"k", k.i32}, {"n", k.i32}})};
        const bool reads {kind == CK::Reads};
        const bool one {kind == CK::Elem};
        const auto atom = [&](int amount)
        {
            return k.b.range_atom(reads ? AtomKind::ReadsRange : AtomKind::OwnsRange, fx(k, f, 0),
                                  one ? N(k, "1") : fx(k, f, 2), amount, k.at(), fx(k, f, 1));
        };
        const Expr* kk {fx(k, f, 1)};
        const Expr* nn {fx(k, f, 2)};
        const Expr* b {k.land(k.le_c(kk, k.i32, "100"), k.land(k.ge_c(nn, k.i32, "1"), k.le_c(nn, k.i32, "100")))};
        if (floor0)
        {
            b = k.land(k.ge_c(kk, k.i32, "0"), b);
        }
        k.req(f, k.land(b, atom(0)));
        if (kind == CK::Owns)
        {
            k.ens(f, k.land(atom(0), k.eq(crd(k, f, kk), N(k, "7"))));
        }
        else if (reads)
        {
            k.ens(f, k.land(atom(0), k.eq(crd(k, f, kk), k.old(crd(k, f, kk)))));
        }
        else if (one)
        {
            k.ens(f, k.land(atom(0), k.eq(crd(k, f, kk), N(k, "5"))));
        }
        std::vector<const Stmt*> st;
        const Expr* last {k.sub(k.add(k.pv(f, 1), k.pv(f, 2)), N(k, "1"))};
        if (kind == CK::Owns || kind == CK::Partnerless)
        {
            st.push_back(bwr(k, f, 0, k.pv(f, 1), N(k, kind == CK::Owns ? "7" : "1")));
            st.push_back(bwr(k, f, 0, last, kind == CK::Owns ? k.deref(bat(k, f, 0, k.pv(f, 1))) : N(k, "2")));
        }
        else if (one)
        {
            st.push_back(bwr(k, f, 0, k.pv(f, 1), N(k, "5")));
        }
        st.push_back(k.ret(N(k, "0")));
        f->body = k.blk(std::move(st));
        k.done(f);
        return f;
    };
    // the local array of `len` ints, all assigned 0 (so every flag holds); `elem(a, i)` is `&a[i]` and `rdl(a, i)` the read
    const auto eadr = [=](Kit& k, Var* a, const char* i)
    {
        return k.b.elem_addr(k.addr(a), N(k, i), k.at());
    };
    const auto rdl = [=](Kit& k, Var* a, const char* i)
    {
        return k.deref(k.b.elem_addr(k.addr(a), N(k, i), k.at()));
    };
    const auto zeros = [=](Kit& k, Function* g, Var* a, int len, int skip) -> std::vector<const Stmt*>
    {
        std::vector<const Stmt*> st {k.decl(a, nullptr)};
        for (int i {0}; i < len; ++i)
        {
            if (i != skip)
            {
                st.push_back(k.store(eadr(k, a, std::to_string(i).c_str()), N(k, "0")));
            }
        }
        static_cast<void>(g);
        return st;
    };
    // c() { int a[len] = {0, ...}; f(<args>); <checks> }: `mk` builds the call from `a`, `after` appends the checks; returns the call expression (for a failure at the call)
    const auto lcaller = [=](Kit& k, Function* cf, int len, int skip, const std::function<const Expr*(Kit&, Var*)>& mk,
                             const std::function<void(Kit&, Var*, std::vector<const Stmt*>&)>& after) -> const Expr*
    {
        static_cast<void>(cf);
        Function* g {k.fn("c", k.vd)};
        Var* a {g->new_local("a", k.prog.array_of(k.i32, static_cast<unsigned>(len)), k.at())};
        g->mark_address_taken(a);
        std::vector<const Stmt*> st {zeros(k, g, a, len, skip)};
        const Expr* ce {mk(k, a)};
        st.push_back(k.es(ce));
        after(k, a, st);
        g->body = k.blkc(std::move(st));
        k.done(g);
        return ce;
    };
    const auto checkv = [=](Kit& k, Var* a, const char* idx, const char* v, std::vector<const Stmt*>& st) -> SrcLoc
    {
        const Stmt* ck {k.chk(k.eq(rdl(k, a, idx), N(k, v)))};
        st.push_back(ck);
        return ck->loc;
    };
    // ---- the owning callee at an offset, called with a local array ----
    lc("e2c3b2_call_owns_ok",
       "int a[6] = {0}; f(&a[0], 2, 3) with f requiring and ensuring owns_range(p + k, n) && p[k] == 7: a[2] == 7, a[1] and a[5] keep their value; verifies",
       [=](Kit& k)
       {
           Function* f {callee(k, CK::Owns, true)};
           lcaller(
               k, f, 6, -1,
               [=](Kit& k2, Var* a)
               {
                   return k2.call(f, {eadr(k2, a, "0"), N(k2, "2"), N(k2, "3")});
               },
               [=](Kit& k2, Var* a, std::vector<const Stmt*>& st)
               {
                   checkv(k2, a, "2", "7", st);
                   checkv(k2, a, "1", "0", st);
                   checkv(k2, a, "5", "0", st);
                   checkv(k2, a, "0", "0", st);
                   if (k2.vac_tail)
                   {
                       const Stmt* v {k2.chk(k2.no())};
                       st.push_back(v);
                       k2.vac_loc = v->loc;
                   }
               });
       });
    lc("e2c3b2_call_owns_vacuity",
       "the same with check(false) after it: it fails (the facts of the call are not inconsistent)",
       [=](Kit& k)
       {
           k.vac_tail = true;
           Function* f {callee(k, CK::Owns, true)};
           lcaller(
               k, f, 6, -1,
               [=](Kit& k2, Var* a)
               {
                   return k2.call(f, {eadr(k2, a, "0"), N(k2, "2"), N(k2, "3")});
               },
               [=](Kit& k2, Var* a, std::vector<const Stmt*>& st)
               {
                   checkv(k2, a, "2", "7", st);
                   const Stmt* v {k2.chk(k2.no())};
                   st.push_back(v);
                   k2.vac_loc = v->loc;
               });
           k.fail("check", k.vac_loc);
       });
    // the caller assumes a value the ensures does not give (a[4] was written by the callee, but its contract says nothing about it) and a wrong one
    const auto owns_assume = [=](Kit& k, const char* idx, const char* v) -> SrcLoc
    {
        Function* f {callee(k, CK::Owns, true)};
        SrcLoc loc;
        lcaller(
            k, f, 6, -1,
            [=](Kit& k2, Var* a)
            {
                return k2.call(f, {eadr(k2, a, "0"), N(k2, "2"), N(k2, "3")});
            },
            [&](Kit& k2, Var* a, std::vector<const Stmt*>& st)
            {
                loc = checkv(k2, a, idx, v, st);
            });
        return loc;
    };
    lc("e2c3b2_call_owns_unknown_value_fail",
       "the same checks a[4] == 7: the callee wrote p[k + n - 1] but its ensures says nothing about it: the check fails",
       [=](Kit& k)
       {
           k.fail("check", owns_assume(k, "4", "7"));
       });
    lc("e2c3b2_call_owns_wrong_value_fail", "the same checks a[2] == 8: the ensures says 7: the check fails",
       [=](Kit& k)
       {
           k.fail("check", owns_assume(k, "2", "8"));
       });
    // ---- the shape row: a one-short array, a negative k, a null base ----
    lc("e2c3b2_call_one_short_fail",
       "int a[4]; f(&a[0], 2, 3): the callee needs a[2..5) and the array ends at 4: permission at the call (the shape row, one error)",
       [=](Kit& k)
       {
           Function* f {callee(k, CK::Owns, false)};
           const Expr* ce {lcaller(
               k, f, 4, -1,
               [=](Kit& k2, Var* a)
               {
                   return k2.call(f, {eadr(k2, a, "0"), N(k2, "2"), N(k2, "3")});
               },
               [=](Kit&, Var*, std::vector<const Stmt*>&) {})};
           k.fail_only("permission", ce->loc, 8U, 0U);
       });
    lc("e2c3b2_call_exact_fit_ok", "int a[5]; f(&a[0], 2, 3): the range a[2..5) ends with the array; verifies",
       [=](Kit& k)
       {
           Function* f {callee(k, CK::Owns, false)};
           lcaller(
               k, f, 5, -1,
               [=](Kit& k2, Var* a)
               {
                   return k2.call(f, {eadr(k2, a, "0"), N(k2, "2"), N(k2, "3")});
               },
               [=](Kit&, Var*, std::vector<const Stmt*>&) {});
       });
    lc("e2c3b2_call_negative_k_fail",
       "int a[6]; f(&a[0], -1, 3) with f not stating 0 <= k itself: the atom's shape line `0 <= k` fails at the call: permission",
       [=](Kit& k)
       {
           Function* f {callee(k, CK::Owns, false)};
           const Expr* ce {lcaller(
               k, f, 6, -1,
               [=](Kit& k2, Var* a)
               {
                   return k2.call(f, {eadr(k2, a, "0"), k2.neg(N(k2, "1")), N(k2, "3")});
               },
               [=](Kit&, Var*, std::vector<const Stmt*>&) {})};
           k.fail_only("permission", ce->loc, 8U, 0U);
       });
    // c(int j) requires(LO <= j && j <= HI) { int a[6] = {0}; f(a + j or &a[0], j or 2, 3) }
    const auto sym = [=](Kit& k, const char* lo, const char* hi, bool as_base) -> const Expr*
    {
        Function* f {callee(k, CK::Owns, false)};
        Function* g {k.fn("c", k.vd, {{"j", k.i32}})};
        k.req(g, k.land(k.ge_c(fx(k, g, 0), k.i32, lo), k.le_c(fx(k, g, 0), k.i32, hi)));
        Var* a {g->new_local("a", k.prog.array_of(k.i32, 6U), k.at())};
        g->mark_address_taken(a);
        std::vector<const Stmt*> st {zeros(k, g, a, 6, -1)};
        const Expr* ce {
            as_base ? k.call(f, {k.b.elem_addr(k.addr(a), k.pv(g, 0), k.at(), ElemForm::Add), N(k, "2"), N(k, "3")})
                    : k.call(f, {eadr(k, a, "0"), k.pv(g, 0), N(k, "3")})};
        st.push_back(k.es(ce));
        g->body = k.blkc(std::move(st));
        k.done(g);
        return ce;
    };
    lc("e2c3b2_call_symbolic_k_ok", "c(j) with 0 <= j <= 2: f(&a[0], j, 3) over int a[6]: j + 3 <= 5; verifies",
       [=](Kit& k)
       {
           sym(k, "0", "2", false);
       });
    lc("e2c3b2_call_symbolic_k_negative_fail",
       "c(j) with -5 <= j <= 2: f(&a[0], j, 3): j may be negative: the shape row `0 <= k` fails (permission at the call)",
       [=](Kit& k)
       {
           k.fail_only("permission", sym(k, "-5", "2", false)->loc, 8U, 0U);
       });
    lc("e2c3b2_call_symbolic_k_long_fail",
       "c(j) with 0 <= j <= 4: f(&a[0], j, 3): j + 3 may pass 6: permission at the call",
       [=](Kit& k)
       {
           k.fail_only("permission", sym(k, "0", "4", false)->loc, 8U, 0U);
       });
    lc("e2c3b2_call_derived_base_ok",
       "c(j) with 0 <= j <= 1: f(a + j, 2, 3) over int a[6]: the bounds compose, offset_of(a + j) + 2 + 3 <= 6; verifies",
       [=](Kit& k)
       {
           sym(k, "0", "1", true);
       });
    lc("e2c3b2_call_derived_base_fail",
       "c(j) with 0 <= j <= 2: f(a + j, 2, 3): j + 5 may pass 6: permission at the call",
       [=](Kit& k)
       {
           k.fail_only("permission", sym(k, "0", "2", true)->loc, 8U, 0U);
       });
    lc("e2c3b2_call_null_fail", "f((int *)0, 2, 3): the shape row fails on the null base: permission at the call",
       [=](Kit& k)
       {
           Function* f {callee(k, CK::Owns, true)};
           Function* g {k.fn("c", k.vd)};
           const Expr* ce {k.call(f, {k.nul(PI(k)), N(k, "2"), N(k, "3")})};
           g->body = k.blkc({k.es(ce)});
           k.done(g);
           k.fail_only("permission", ce->loc, 8U, 0U);
       });
    // ---- an atom whose offset is a constant: int h(int *p, int n) requires(1 <= n <= 100 && owns_range(p + 1, n)) ensures(owns_range(p + 1, n) && p[1] == 7) { p[1] = 7; } ----
    const auto h_call = [=](Kit& k, int len, const char* check_idx,
                            const char* check_v) -> std::pair<const Expr*, SrcLoc>
    {
        Function* h {k.fn("h", k.i32, {{"p", PI(k)}, {"n", k.i32}})};
        const auto ra = [&]()
        {
            return k.b.range_atom(AtomKind::OwnsRange, fx(k, h, 0), fx(k, h, 1), 0, k.at(), N(k, "1"));
        };
        k.req(h, k.land(k.land(k.ge_c(fx(k, h, 1), k.i32, "1"), k.le_c(fx(k, h, 1), k.i32, "100")), ra()));
        k.ens(h, k.land(ra(), k.eq(crd(k, h, N(k, "1")), N(k, "7"))));
        h->body = k.blk({bwr(k, h, 0, N(k, "1"), N(k, "7")), k.ret(N(k, "0"))});
        k.done(h);
        SrcLoc ck;
        const Expr* ce {lcaller(
            k, h, len, -1,
            [=](Kit& k2, Var* a)
            {
                return k2.call(h, {eadr(k2, a, "1"), N(k2, "3")});
            },
            [&](Kit& k2, Var* a, std::vector<const Stmt*>& st)
            {
                ck = checkv(k2, a, check_idx, check_v, st);
            })};
        return {ce, ck};
    };
    lc("e2c3b2_const_offset_ok",
       "int a[6] = {0}; h(&a[1], 3) with h's range at p + 1: the range is a[2..5): a[2] == 7 after the call; verifies",
       [=](Kit& k)
       {
           h_call(k, 6, "2", "7");
       });
    lc("e2c3b2_const_offset_below_fail",
       "the same checks a[1] == 7: the argument's own slot is outside the range at the offset: it keeps 0: the check fails",
       [=](Kit& k)
       {
           k.fail("check", h_call(k, 6, "1", "7").second);
       });
    lc("e2c3b2_const_offset_one_short_fail",
       "int a[4]; h(&a[1], 3): the range a[2..5) passes the array's end: permission at the call (without the offset the bound a[1..4) would fit)",
       [=](Kit& k)
       {
           k.fail_only("permission", h_call(k, 4, "0", "0").first->loc, 8U, 0U);
       });
    // ---- reads_range at an offset ----
    lc("e2c3b2_call_reads_ok",
       "int a[6] = {0}; f(&a[0], 2, 3) with f borrowing reads_range(p + k, n) and keeping p[k]: a[2] == 0 and a[3] can be written afterwards; verifies",
       [=](Kit& k)
       {
           Function* f {callee(k, CK::Reads, true)};
           lcaller(
               k, f, 6, -1,
               [=](Kit& k2, Var* a)
               {
                   return k2.call(f, {eadr(k2, a, "0"), N(k2, "2"), N(k2, "3")});
               },
               [=](Kit& k2, Var* a, std::vector<const Stmt*>& st)
               {
                   checkv(k2, a, "2", "0", st);
                   st.push_back(k2.store(eadr(k2, a, "3"), N(k2, "4")));
                   checkv(k2, a, "3", "4", st);
               });
       });
    lc("e2c3b2_call_reads_wrong_value_fail",
       "the same checks a[2] == 1: the borrowed element kept its value 0: the check fails",
       [=](Kit& k)
       {
           Function* f {callee(k, CK::Reads, true)};
           SrcLoc loc;
           lcaller(
               k, f, 6, -1,
               [=](Kit& k2, Var* a)
               {
                   return k2.call(f, {eadr(k2, a, "0"), N(k2, "2"), N(k2, "3")});
               },
               [&](Kit& k2, Var* a, std::vector<const Stmt*>& st)
               {
                   loc = checkv(k2, a, "2", "1", st);
               });
           k.fail("check", loc);
       });
    // ---- the element atom at a call: int f(int *p, int k, int n) requires(owns(p[k])) ensures(owns(p[k]) && p[k] == 5) { p[k] = 5; } ----
    lc("e2c3b2_call_elem_ok", "int a[6] = {0}; f(&a[0], 2, 1) with f's owns(p[k]): a[2] == 5, a[3] == 0; verifies",
       [=](Kit& k)
       {
           Function* f {callee(k, CK::Elem, true)};
           lcaller(
               k, f, 6, -1,
               [=](Kit& k2, Var* a)
               {
                   return k2.call(f, {eadr(k2, a, "0"), N(k2, "2"), N(k2, "1")});
               },
               [=](Kit& k2, Var* a, std::vector<const Stmt*>& st)
               {
                   checkv(k2, a, "2", "5", st);
                   checkv(k2, a, "3", "0", st);
               });
       });
    lc("e2c3b2_call_elem_neighbor_fail", "the same checks a[3] == 5: the neighbour was not given: the check fails",
       [=](Kit& k)
       {
           Function* f {callee(k, CK::Elem, true)};
           SrcLoc loc;
           lcaller(
               k, f, 6, -1,
               [=](Kit& k2, Var* a)
               {
                   return k2.call(f, {eadr(k2, a, "0"), N(k2, "2"), N(k2, "1")});
               },
               [&](Kit& k2, Var* a, std::vector<const Stmt*>& st)
               {
                   loc = checkv(k2, a, "3", "5", st);
               });
           k.fail("check", loc);
       });
    lc("e2c3b2_call_elem_one_short_fail",
       "int a[2]; f(&a[0], 2, 1): the element a[2] is past the array: permission at the call",
       [=](Kit& k)
       {
           Function* f {callee(k, CK::Elem, true)};
           const Expr* ce {lcaller(
               k, f, 2, -1,
               [=](Kit& k2, Var* a)
               {
                   return k2.call(f, {eadr(k2, a, "0"), N(k2, "2"), N(k2, "1")});
               },
               [=](Kit&, Var*, std::vector<const Stmt*>&) {})};
           k.fail_only("permission", ce->loc, 8U, 0U);
       });
    // ---- an element the caller never assigned: the flags row ----
    lc("e2c3b2_call_uninitialised_fail",
       "int a[6]; a[3] never assigned; f(&a[0], 2, 3): the callee needs a[2..5) to have values: uninitialized at the call",
       [=](Kit& k)
       {
           Function* f {callee(k, CK::Owns, true)};
           const Expr* ce {lcaller(
               k, f, 6, 3,
               [=](Kit& k2, Var* a)
               {
                   return k2.call(f, {eadr(k2, a, "0"), N(k2, "2"), N(k2, "3")});
               },
               [=](Kit&, Var*, std::vector<const Stmt*>&) {})};
           k.fail("uninitialized", ce->loc);
       });
    // ---- the caller that keeps part of its own range: c(int *q, int n) requires(6 <= n <= 100 && owns_range(q, n)) { <body> } ----
    const auto pcaller =
        [=](Kit& k, bool partnerless, const std::function<std::vector<const Stmt*>(Kit&, Function*, Function*)>& body)
    {
        Function* f {callee(k, partnerless ? CK::Partnerless : CK::Owns, true)};
        Function* c {k.fn("c", k.vd, {{"q", PI(k)}, {"n", k.i32}})};
        k.req(c, k.land(k.land(k.ge_c(fx(k, c, 1), k.i32, "6"), k.le_c(fx(k, c, 1), k.i32, "100")),
                        k.b.range_atom(AtomKind::OwnsRange, fx(k, c, 0), fx(k, c, 1), 0, k.at())));
        c->body = k.blkc(body(k, c, f));
        k.done(c);
    };
    // f(q, 2, 3) takes q[2..5) and keeps it; then store q[IDX] = 9
    const auto lost = [=](Kit& k, int idx) -> SrcLoc
    {
        SrcLoc loc;
        pcaller(k, true,
                [&](Kit& k2, Function* c, Function* f) -> std::vector<const Stmt*>
                {
                    const Stmt* s {bwr(k2, c, 0, N(k2, std::to_string(idx).c_str()), N(k2, "9"))};
                    loc = s->loc;
                    return {k2.es(k2.call(f, {k2.pn(c->param_var(0)), N(k2, "2"), N(k2, "3")})), s};
                });
        return loc;
    };
    lc("e2c3b2_lost_below_ok",
       "c(q, n) with owns_range(q, n): f(q, 2, 3) keeps q[2..5); q[1] = 9 is still the caller's: verifies",
       [=](Kit& k)
       {
           lost(k, 1);
       });
    lc("e2c3b2_lost_above_ok", "the same stores q[5] = 9 (just past the lent range): verifies",
       [=](Kit& k)
       {
           lost(k, 5);
       });
    lc("e2c3b2_lost_first_fail", "the same stores q[2] = 9: the first lent element: permission at the store",
       [=](Kit& k)
       {
           k.fail("permission", lost(k, 2));
       });
    lc("e2c3b2_lost_last_fail", "the same stores q[4] = 9: the last lent element: permission at the store",
       [=](Kit& k)
       {
           k.fail("permission", lost(k, 4));
       });
    // two lends of one caller: f(q, A, B) then f(q, C, D)
    const auto two = [=](Kit& k, const char* a1, const char* b1, const char* a2, const char* b2) -> const Expr*
    {
        const Expr* second {nullptr};
        pcaller(k, true,
                [&](Kit& k2, Function* c, Function* f) -> std::vector<const Stmt*>
                {
                    const Expr* first {k2.call(f, {k2.pn(c->param_var(0)), N(k2, a1), N(k2, b1)})};
                    second = k2.call(f, {k2.pn(c->param_var(0)), N(k2, a2), N(k2, b2)});
                    return {k2.es(first), k2.es(second)};
                });
        return second;
    };
    lc("e2c3b2_two_lends_adjacent_ok",
       "f(q, 2, 3) then f(q, 5, 1): the second range q[5..6) is disjoint from q[2..5); verifies",
       [=](Kit& k)
       {
           two(k, "2", "3", "5", "1");
       });
    lc("e2c3b2_two_lends_overlap_fail",
       "f(q, 2, 3) then f(q, 4, 2): q[4] is gone: the marked row of the second call fails: permission at the second call",
       [=](Kit& k)
       {
           k.fail_only("permission", two(k, "2", "3", "4", "2")->loc, 8U, 4U);
       });
    lc("e2c3b2_two_lends_upper_fail",
       "f(q, 4, 1) then f(q, 2, 3): only the last element q[4] of the second range is gone: the marked row's upper end: permission at the second call",
       [=](Kit& k)
       {
           k.fail_only("permission", two(k, "4", "1", "2", "3")->loc, 8U, 4U);
       });
    // a caller that owns only the range at an offset itself: c(q) requires(owns_range(q + 2, 3)) { f(q, 2, 3); }
    lc("e2c3b2_own_offset_exact_ok",
       "c(q) requires(owns_range(q + 2, 3)): f(q, 2, 3) takes exactly the caller's range q[2..5); verifies",
       [=](Kit& k)
       {
           Function* f {callee(k, CK::Partnerless, true)};
           Function* c {k.fn("c", k.vd, {{"q", PI(k)}})};
           k.req(c, k.b.range_atom(AtomKind::OwnsRange, fx(k, c, 0), N(k, "3"), 0, k.at(), N(k, "2")));
           c->body = k.blkc({k.es(k.call(f, {k.pn(c->param_var(0)), N(k, "2"), N(k, "3")}))});
           k.done(c);
       });
    lc("e2c3b2_own_offset_short_fail",
       "c(q) requires(owns_range(q + 2, 2)): f(q, 2, 3) needs q[2..5): the caller holds q[2..4): the block may end at q + 4 (the shape row) and q[4] is not owned (the first marked row): two permission errors at the call, as a callee forwarding (p, n + 1) gets (record 0060 item 8)",
       [=](Kit& k)
       {
           Function* f {callee(k, CK::Partnerless, true)};
           Function* c {k.fn("c", k.vd, {{"q", PI(k)}})};
           k.req(c, k.b.range_atom(AtomKind::OwnsRange, fx(k, c, 0), N(k, "2"), 0, k.at(), N(k, "2")));
           const Expr* ce {k.call(f, {k.pn(c->param_var(0)), N(k, "2"), N(k, "3")})};
           c->body = k.blkc({k.es(ce)});
           k.done(c);
           k.fail_only("permission", ce->loc, 8U, 0U);
           k.fail_only("permission", ce->loc, 8U, 4U);
       });
    lc("e2c3b2_own_offset_below_fail",
       "c(q) requires(owns_range(q + 2, 3)): f(q, 1, 3) needs q[1..4): the block's room is known from the caller's own range (q[1] is inside it) but q[1] is not owned: the first marked row fails: permission at the call (one error)",
       [=](Kit& k)
       {
           Function* f {callee(k, CK::Partnerless, true)};
           Function* c {k.fn("c", k.vd, {{"q", PI(k)}})};
           k.req(c, k.b.range_atom(AtomKind::OwnsRange, fx(k, c, 0), N(k, "3"), 0, k.at(), N(k, "2")));
           const Expr* ce {k.call(f, {k.pn(c->param_var(0)), N(k, "1"), N(k, "3")})};
           c->body = k.blkc({k.es(ce)});
           k.done(c);
           k.fail_only("permission", ce->loc, 8U, 4U);
       });
    // c(q) requires(reads_range(q + 2, 3)) ensures(reads_range(q + 2, 3)) { f(q, 2, 3); }: the reads callee's amount is taken at the range's FIRST SLOT q[2]
    lc("e2c3b2_reads_offset_amount_ok",
       "c(q) requires(reads_range(q + 2, 3)) ensures(same): f(q, 2, 3) borrows reads_range(p + k, n): the amount reads the first slot q[2] (the caller holds nothing at q[0]); verifies",
       [=](Kit& k)
       {
           Function* f {callee(k, CK::Reads, true)};
           Function* c {k.fn("c", k.vd, {{"q", PI(k)}})};
           const auto ra = [&]()
           {
               return k.b.range_atom(AtomKind::ReadsRange, fx(k, c, 0), N(k, "3"), 0, k.at(), N(k, "2"));
           };
           k.req(c, ra());
           k.ens(c, ra());
           c->body = k.blkc({k.es(k.call(f, {k.pn(c->param_var(0)), N(k, "2"), N(k, "3")}))});
           k.done(c);
       });

    // ---- separation: two ranges that overlap only because of their offsets, and a cell beside a range at an offset ----
    // int g(int *p, int *q, int n) requires(1 <= n <= 100 && owns_range(p + OP, n) && owns_range(q + OQ, n)) (OQ negative-free: an absent offset when "0")
    const auto gcall = [=](Kit& k, const char* op, const char* oq, const char* nv) -> const Expr*
    {
        Function* g {k.fn("g", k.i32, {{"p", PI(k)}, {"q", PI(k)}, {"n", k.i32}})};
        const auto ra = [&](int pi, const char* off)
        {
            return k.b.range_atom(AtomKind::OwnsRange, fx(k, g, pi), fx(k, g, 2), pi, k.at(),
                                  std::string(off) == "0" ? nullptr : N(k, off));
        };
        k.req(g, k.land(k.land(k.ge_c(fx(k, g, 2), k.i32, "1"), k.le_c(fx(k, g, 2), k.i32, "100")),
                        k.land(ra(0, op), ra(1, oq))));
        g->body = k.blk({k.ret(N(k, "0"))});
        k.done(g);
        const Expr* ce {nullptr};
        pcaller(k, true,
                [&](Kit& k2, Function* c, Function*) -> std::vector<const Stmt*>
                {
                    ce = k2.call(g, {k2.pn(c->param_var(0)), k2.pn(c->param_var(0)), N(k2, nv)});
                    return {k2.es(ce)};
                });
        return ce;
    };
    lc("e2c3b2_sep_ranges_one_offset_ok",
       "g(q, q, 2) with owns_range(p + 2, n) && owns_range(q, n): q[2..4) and q[0..2) share no slot; verifies",
       [=](Kit& k)
       {
           gcall(k, "2", "0", "2");
       });
    lc("e2c3b2_sep_ranges_one_offset_fail",
       "g(q, q, 3): q[2..5) and q[0..3) share q[2] (they overlap only because of the offset): permission at the call",
       [=](Kit& k)
       {
           k.fail_only("permission", gcall(k, "2", "0", "3")->loc, 17U, 4U);
       });
    lc("e2c3b2_sep_ranges_two_offsets_ok",
       "g(q, q, 2) with owns_range(p + 1, n) && owns_range(q + 3, n): q[1..3) and q[3..5); verifies",
       [=](Kit& k)
       {
           gcall(k, "1", "3", "2");
       });
    lc("e2c3b2_sep_ranges_two_offsets_fail",
       "g(q, q, 3) with p + 1 and q + 3: q[1..4) and q[3..6) share q[3]: permission at the call",
       [=](Kit& k)
       {
           k.fail_only("permission", gcall(k, "1", "3", "3")->loc, 17U, 4U);
       });
    // int hc(int *p, int *c, int n) requires(1 <= n <= 100 && owns_range(p + 2, n) && owns(*c)); the cell argument &q[IDX], n = 3: the range is q[2..5)
    const auto hcall = [=](Kit& k, int idx, bool reads) -> const Expr*
    {
        Function* h {k.fn("hc", k.i32, {{"p", PI(k)}, {"c", PI(k)}, {"n", k.i32}})};
        k.req(h, k.land(k.land(k.ge_c(fx(k, h, 2), k.i32, "1"), k.le_c(fx(k, h, 2), k.i32, "100")),
                        k.land(k.b.range_atom(reads ? AtomKind::ReadsRange : AtomKind::OwnsRange, fx(k, h, 0),
                                              fx(k, h, 2), 0, k.at(), N(k, "2")),
                               k.b.atom(reads ? AtomKind::Reads : AtomKind::Owns, fx(k, h, 1), 1, k.at()))));
        h->body = k.blk({k.ret(N(k, "0"))});
        k.done(h);
        const Expr* ce {nullptr};
        pcaller(k, true,
                [&](Kit& k2, Function* c, Function*) -> std::vector<const Stmt*>
                {
                    ce = k2.call(
                        h, {k2.pn(c->param_var(0)), bat(k2, c, 0, N(k2, std::to_string(idx).c_str())), N(k2, "3")});
                    return {k2.es(ce)};
                });
        return ce;
    };
    lc("e2c3b2_sep_cell_below_ok",
       "hc(q, &q[1], 3) with owns_range(p + 2, n) && owns(*c): the cell is just below q[2..5); verifies",
       [=](Kit& k)
       {
           hcall(k, 1, false);
       });
    lc("e2c3b2_sep_cell_above_ok", "hc(q, &q[5], 3): the cell is just past the range; verifies",
       [=](Kit& k)
       {
           hcall(k, 5, false);
       });
    lc("e2c3b2_sep_cell_first_fail",
       "hc(q, &q[2], 3): the cell is the range's first slot: permission at the call (the separation row)",
       [=](Kit& k)
       {
           k.fail_only("permission", hcall(k, 2, false)->loc, 19U, 9U);
       });
    lc("e2c3b2_sep_cell_last_fail", "hc(q, &q[4], 3): the cell is the range's last slot: permission at the call",
       [=](Kit& k)
       {
           k.fail_only("permission", hcall(k, 4, false)->loc, 19U, 9U);
       });
    lc("e2c3b2_reads_cell_inside_ok",
       "hc(q, &q[3], 3) with reads_range(p + 2, n) && reads(*c): a borrowed cell inside the borrowed range; the sum of the two amounts at it; verifies",
       [=](Kit& k)
       {
           hcall(k, 3, true);
           // the cell's sum terms (record 0060 item 8, "x in range r"): the borrowed range's amount where the cell lies in [offset_of(p) + 2, ...)
           needs(
               k,
               "<= offset_of(loc(block_of(v_q__0), offset_of(v_q__0) + 3)))) && (offset_of(loc(block_of(v_q__0), offset_of(v_q__0) + 3)) < ((offset_of(t__0) + t__2) + t__1))) ?",
               2U);
       });
    // ---- sequencing: int s = <a[IDX]> + f(&a[0], 2, 3): the call holds a[2..5) ----
    const auto seq = [=](Kit& k, const char* idx, bool read_first) -> const Expr*
    {
        Function* f {callee(k, CK::Owns, true)};
        Function* g {k.fn("c", k.vd)};
        Var* a {g->new_local("a", k.prog.array_of(k.i32, 6U), k.at())};
        g->mark_address_taken(a);
        Var* s {g->new_local("s", k.i32, k.at())};
        std::vector<const Stmt*> st {zeros(k, g, a, 6, -1)};
        const Expr* r {rdl(k, a, idx)};
        const Expr* ce {k.call(f, {eadr(k, a, "0"), N(k, "2"), N(k, "3")})};
        st.push_back(k.decl(s, read_first ? k.add(r, ce) : k.add(ce, r)));
        g->body = k.blkc(std::move(st));
        k.done(g);
        return r;
    };
    lc("e2c3b2_seq_below_ok", "int s = a[1] + f(&a[0], 2, 3): the callee holds a[2..5), a[1] is outside it; verifies",
       [=](Kit& k)
       {
           seq(k, "1", true);
       });
    lc("e2c3b2_seq_above_ok", "int s = f(&a[0], 2, 3) + a[5]: a[5] is just past the callee's range; verifies",
       [=](Kit& k)
       {
           seq(k, "5", false);
       });
    lc("e2c3b2_seq_first_fail",
       "int s = a[2] + f(&a[0], 2, 3): a[2] is the callee's first slot: unsequenced at the read",
       [=](Kit& k)
       {
           k.fail("unsequenced", seq(k, "2", true)->loc);
       });
    lc("e2c3b2_seq_last_fail", "int s = f(&a[0], 2, 3) + a[4]: a[4] is the callee's last slot: unsequenced at the read",
       [=](Kit& k)
       {
           k.fail("unsequenced", seq(k, "4", false)->loc);
       });
    // two calls of one expression, each holding a range at an offset (the Step A readers of `atoms_disjoint`): f(&a[0], K1, N1) < f(&a[0], K2, N2) (a comparison: no overflow row)
    const auto seq2 = [=](Kit& k, const char* k1, const char* n1, const char* k2,
                          const char* n2) -> std::pair<const Expr*, const Expr*>
    {
        Function* f {callee(k, CK::Owns, true)};
        Function* g {k.fn("c", k.vd)};
        Var* a {g->new_local("a", k.prog.array_of(k.i32, 8U), k.at())};
        g->mark_address_taken(a);
        std::vector<const Stmt*> st {zeros(k, g, a, 8, -1)};
        const Expr* c1 {k.call(f, {eadr(k, a, "0"), N(k, k1), N(k, n1)})};
        const Expr* c2 {k.call(f, {eadr(k, a, "0"), N(k, k2), N(k, n2)})};
        st.push_back(k.es(k.lt(c1, c2)));
        g->body = k.blkc(std::move(st));
        k.done(g);
        return {c1, c2};
    };
    lc("e2c3b2_seq_two_calls_ok",
       "f(&a[0], 0, 2) < f(&a[0], 2, 3): the two callees hold a[0..2) and a[2..5), which share no slot; verifies",
       [=](Kit& k)
       {
           seq2(k, "0", "2", "2", "3");
       });
    lc("e2c3b2_seq_two_calls_overlap_fail",
       "f(&a[0], 1, 2) < f(&a[0], 2, 3): a[1..3) and a[2..5) share a[2] (they overlap only through their offsets): unsequenced at a call",
       [=](Kit& k)
       {
           k.fail("unsequenced", seq2(k, "1", "2", "2", "3").second->loc);
       });
    // ---- recursion: void fill(int *p, int k, int n) requires(0 <= k && k <= 100 && 0 <= n && n <= 100 && owns_range(p + k, n)) ensures(owns_range(p + k, n)) decreases(n) ----
    const auto fill = [=](Kit& k, const char* kn, const char* nn2) -> const Expr*
    {
        Function* f {k.fn("fill", k.vd, {{"p", PI(k)}, {"k", k.i32}, {"n", k.i32}})};
        const auto ra = [&]()
        {
            return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 2), 0, k.at(), fx(k, f, 1));
        };
        k.req(f,
              k.land(k.land(k.range(fx(k, f, 1), k.i32, "0", "100"), k.range(fx(k, f, 2), k.i32, "0", "100")), ra()));
        // (the recursion below stays under `n > 0 && k < 98`, so every argument meets the callee's own bounds and only the range's rows can fail)
        k.ens(f, ra());
        k.dec(f, fx(k, f, 2));
        const Expr* nk {std::string(kn) == "k+1"   ? k.add(k.pv(f, 1), N(k, "1"))
                        : std::string(kn) == "k+2" ? k.add(k.pv(f, 1), N(k, "2"))
                                                   : k.pv(f, 1)};
        const Expr* nn {std::string(nn2) == "n-1" ? k.sub(k.pv(f, 2), N(k, "1")) : k.pv(f, 2)};
        const Expr* rec {k.call(f, {k.pn(f->param_var(0)), nk, nn})};
        f->body = k.blk({k.iff(k.land(k.gt(k.pv(f, 2), N(k, "0")), k.lt(k.pv(f, 1), N(k, "98"))),
                               k.blk({bwr(k, f, 0, k.pv(f, 1), N(k, "0")), k.es(rec)}))});
        k.done(f);
        return rec;
    };
    lc("e2c3b2_recursion_ok",
       "fill(p, k, n) writes p[k] = 0 and calls fill(p, k + 1, n - 1) under decreases(n): the callee's range at an offset is the caller's own range minus its first slot; verifies",
       [=](Kit& k)
       {
           fill(k, "k+1", "n-1");
       });
    lc("e2c3b2_recursion_same_start_ok",
       "fill(p, k, n - 1): the recursive range p[k..k + n - 1) is a part of the own range and comes back with it; verifies",
       [=](Kit& k)
       {
           fill(k, "k", "n-1");
       });
    lc("e2c3b2_recursion_past_fail",
       "fill(p, k + 2, n - 1): the range p[k + 2..k + n + 1) passes the own range's end: the shape row and the first marked row fail (two permission errors at the recursive call)",
       [=](Kit& k)
       {
           const Expr* rec {fill(k, "k+2", "n-1")};
           k.fail_only("permission", rec->loc, 8U, 0U);
           k.fail_only("permission", rec->loc, 8U, 4U);
       });
    // pk(int *p, int *q, int n) requires(1 <= n <= 100 && reads_range(p + 2, n) && reads_range(q + 1, n)); pk(q, q, 2): two read ranges of one call that may meet (q[2..4) and q[1..3)): the sum form
    lc("e2c3b2_reads_two_ranges_ok",
       "pk(q, q, 2) with reads_range(p + 2, n) && reads_range(q + 1, n): the two borrowed ranges meet at q[2]: each marked row takes the other's amount where the slot lies in it; verifies",
       [=](Kit& k)
       {
           // the sum form of each range's marked rows (record 0060 item 8, audit round 3 B1): the other range's amount where the slot lies in [offset_of(base) + k, ... + n): v and d rows of each
           needs(k, "((offset_of(t__3) + t__5) <= k)) && (k < ((offset_of(t__3) + t__5) + t__4))) ? t__7 : none", 2U);
           needs(k, "((offset_of(t__0) + t__2) <= k)) && (k < ((offset_of(t__0) + t__2) + t__1))) ? t__6 : none", 2U);
           pcaller(k, true,
                   [&](Kit& k2, Function* c, Function*) -> std::vector<const Stmt*>
                   {
                       Function* g {k2.fn("pk", k2.i32, {{"p", PI(k2)}, {"q", PI(k2)}, {"n", k2.i32}})};
                       k2.req(g,
                              k2.land(k2.land(k2.ge_c(fx(k2, g, 2), k2.i32, "1"), k2.le_c(fx(k2, g, 2), k2.i32, "100")),
                                      k2.land(k2.b.range_atom(AtomKind::ReadsRange, fx(k2, g, 0), fx(k2, g, 2), 0,
                                                              k2.at(), N(k2, "2")),
                                              k2.b.range_atom(AtomKind::ReadsRange, fx(k2, g, 1), fx(k2, g, 2), 1,
                                                              k2.at(), N(k2, "1")))));
                       g->body = k2.blk({k2.ret(N(k2, "0"))});
                       k2.done(g);
                       return {k2.es(k2.call(g, {k2.pn(c->param_var(0)), k2.pn(c->param_var(0)), N(k2, "2")}))};
                   });
       });
    // ---- a range over STRUCTURES at an offset: the leaf rows of the call (struct P { int x; int y; }) ----
    // fs(struct P *p, int k, int n) requires(k <= 100 && 1 <= n <= 100 && owns_range(p + k, n)), no ensures; the caller cs(struct P *q, int n) requires(6 <= n <= 100 && owns_range(q, n))
    const auto spcaller = [=](Kit& k, const std::function<Function*(Kit&, const Type&)>& mkcallee,
                              const std::function<std::vector<const Stmt*>(Kit&, Function*, Function*)>& body)
    {
        const Type pt {k.st(k.strukt("P", {{"x", k.i32}, {"y", k.i32}}))};
        Function* f {mkcallee(k, pt)};
        Function* c {k.fn("cs", k.vd, {{"q", k.ptr(pt)}, {"n", k.i32}})};
        k.req(c, k.land(k.land(k.ge_c(fx(k, c, 1), k.i32, "6"), k.le_c(fx(k, c, 1), k.i32, "100")),
                        k.b.range_atom(AtomKind::OwnsRange, fx(k, c, 0), fx(k, c, 1), 0, k.at())));
        c->body = k.blkc(body(k, c, f));
        k.done(c);
    };
    const auto fs_callee = [=](Kit& k, const Type& pt) -> Function*
    {
        Function* f {k.fn("fs", k.i32, {{"p", k.ptr(pt)}, {"k", k.i32}, {"n", k.i32}})};
        k.req(f, k.land(k.land(k.ge_c(fx(k, f, 1), k.i32, "0"), k.le_c(fx(k, f, 1), k.i32, "100")),
                        k.land(k.land(k.ge_c(fx(k, f, 2), k.i32, "1"), k.le_c(fx(k, f, 2), k.i32, "100")),
                               k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 2), 0, k.at(), fx(k, f, 1)))));
        f->body = k.blk({k.ret(N(k, "0"))});
        k.done(f);
        return f;
    };
    // fs(q, 2, 3) takes q[2..5) (both members of every element); then q[IDX].m = 9
    const auto slost = [=](Kit& k, int idx, int member) -> SrcLoc
    {
        SrcLoc loc;
        spcaller(k, fs_callee,
                 [&](Kit& k2, Function* c, Function* f) -> std::vector<const Stmt*>
                 {
                     const Stmt* s {k2.lstore(bat(k2, c, 0, N(k2, std::to_string(idx).c_str())), member, N(k2, "9"))};
                     loc = s->loc;
                     return {k2.es(k2.call(f, {k2.pn(c->param_var(0)), N(k2, "2"), N(k2, "3")})), s};
                 });
        return loc;
    };
    lc("e2c3b2_struct_lost_below_ok",
       "cs(q, n) over struct P: fs(q, 2, 3) keeps q[2..5): q[1].x = 9 is still the caller's; verifies",
       [=](Kit& k)
       {
           slost(k, 1, 0);
       });
    lc("e2c3b2_struct_lost_above_ok", "the same stores q[5].y = 9 (just past the lent range); verifies",
       [=](Kit& k)
       {
           slost(k, 5, 1);
       });
    lc("e2c3b2_struct_lost_first_fail", "the same stores q[2].x = 9: the first lent element: permission at the store",
       [=](Kit& k)
       {
           k.fail("permission", slost(k, 2, 0));
       });
    lc("e2c3b2_struct_lost_last_fail", "the same stores q[4].y = 9: the last lent element: permission at the store",
       [=](Kit& k)
       {
           k.fail("permission", slost(k, 4, 1));
       });
    // gs(struct P *p, struct P *q, int n) requires(1 <= n <= 100 && owns_range(p + 2, n) && owns_range(q, n)); gs(q, q, N)
    const auto sgcall = [=](Kit& k, const char* nv) -> const Expr*
    {
        const Expr* ce {nullptr};
        spcaller(
            k,
            [&](Kit& k2, const Type& pt) -> Function*
            {
                Function* g {k2.fn("gs", k2.i32, {{"p", k2.ptr(pt)}, {"q", k2.ptr(pt)}, {"n", k2.i32}})};
                k2.req(g,
                       k2.land(k2.land(k2.ge_c(fx(k2, g, 2), k2.i32, "1"), k2.le_c(fx(k2, g, 2), k2.i32, "100")),
                               k2.land(k2.b.range_atom(AtomKind::OwnsRange, fx(k2, g, 0), fx(k2, g, 2), 0, k2.at(),
                                                       N(k2, "2")),
                                       k2.b.range_atom(AtomKind::OwnsRange, fx(k2, g, 1), fx(k2, g, 2), 1, k2.at()))));
                g->body = k2.blk({k2.ret(N(k2, "0"))});
                k2.done(g);
                return g;
            },
            [&](Kit& k2, Function* c, Function* g) -> std::vector<const Stmt*>
            {
                ce = k2.call(g, {k2.pn(c->param_var(0)), k2.pn(c->param_var(0)), N(k2, nv)});
                return {k2.es(ce)};
            });
        return ce;
    };
    lc("e2c3b2_struct_sep_ranges_ok",
       "gs(q, q, 2) with owns_range(p + 2, n) && owns_range(q, n) over struct P: q[2..4) and q[0..2) share no slot; verifies",
       [=](Kit& k)
       {
           sgcall(k, "2");
       });
    lc("e2c3b2_struct_sep_ranges_fail",
       "gs(q, q, 3): q[2..5) and q[0..3) share q[2]: permission at the call (the leaf rows of the two ranges)",
       [=](Kit& k)
       {
           k.fail_only("permission", sgcall(k, "3")->loc, 26U, 4U);
       });
    // hs(struct P *p, struct P *c, int n) requires(1 <= n <= 100 && owns_range(p + 2, n) && owns(*c)); hs(q, &q[IDX], 3)
    const auto shcall = [=](Kit& k, int idx) -> const Expr*
    {
        const Expr* ce {nullptr};
        spcaller(
            k,
            [&](Kit& k2, const Type& pt) -> Function*
            {
                Function* h {k2.fn("hs", k2.i32, {{"p", k2.ptr(pt)}, {"c", k2.ptr(pt)}, {"n", k2.i32}})};
                k2.req(h, k2.land(k2.land(k2.ge_c(fx(k2, h, 2), k2.i32, "1"), k2.le_c(fx(k2, h, 2), k2.i32, "100")),
                                  k2.land(k2.b.range_atom(AtomKind::OwnsRange, fx(k2, h, 0), fx(k2, h, 2), 0, k2.at(),
                                                          N(k2, "2")),
                                          k2.b.atom(AtomKind::Owns, fx(k2, h, 1), 1, k2.at()))));
                h->body = k2.blk({k2.ret(N(k2, "0"))});
                k2.done(h);
                return h;
            },
            [&](Kit& k2, Function* c, Function* h) -> std::vector<const Stmt*>
            {
                ce =
                    k2.call(h, {k2.pn(c->param_var(0)), bat(k2, c, 0, N(k2, std::to_string(idx).c_str())), N(k2, "3")});
                return {k2.es(ce)};
            });
        return ce;
    };
    lc("e2c3b2_struct_sep_cell_below_ok", "hs(q, &q[1], 3) over struct P: the cell is just below q[2..5); verifies",
       [=](Kit& k)
       {
           shcall(k, 1);
       });
    lc("e2c3b2_struct_sep_cell_above_ok", "hs(q, &q[5], 3): the cell is just past the range; verifies",
       [=](Kit& k)
       {
           shcall(k, 5);
       });
    lc("e2c3b2_struct_sep_cell_first_fail",
       "hs(q, &q[2], 3): the cell is the range's first element: permission at the call",
       [=](Kit& k)
       {
           k.fail_only("permission", shcall(k, 2)->loc, 29U, 12U);
       });
    lc("e2c3b2_struct_sep_cell_last_fail",
       "hs(q, &q[4], 3): the cell is the range's last element: permission at the call",
       [=](Kit& k)
       {
           k.fail_only("permission", shcall(k, 4)->loc, 29U, 12U);
       });
}

// ---- C3 Step B2 completed, group 1 (record 0060 item 9, record 0065 item 8): the return rows of a callee whose `ensures` holds a range atom at an offset beside a cell or a second range.  Cases `e2c3g1_*`. ----
void define_e2c3g1_cases()
{
    [[maybe_unused]] auto N = [](Kit& k, const char* v)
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
    [[maybe_unused]] const auto needs = [](Kit& k, const std::string& needle, size_t min)
    {
        k.text_checks.push_back(
            [=](const std::string& t) -> std::string
            {
                size_t n {0U};
                for (size_t at {t.find(needle)}; at != std::string::npos; at = t.find(needle, at + 1U))
                {
                    ++n;
                }
                return n >= min
                           ? std::string {}
                           : "expected " + std::to_string(min) + " of `" + needle + "`, found " + std::to_string(n);
            });
    };
    // 1 <= n <= 100 && 0 <= k <= 100 for the parameters at `kk` and `nn`
    const auto bounds = [=](Kit& k, Function* f, int kk, int nn)
    {
        return k.land(k.range(fx(k, f, kk), k.i32, "0", "100"), k.range(fx(k, f, nn), k.i32, "1", "100"));
    };
    // The callee `g(<first>, int *p, int k, int n)`: `first` is the other parameter's type (a structure pointer); atoms: `a_kind(first)` then `reads_range(p + k, n)` (a range over `rt`)
    enum class First
    {
        ArrayStruct,   // struct W { int a[3]; } *s, reads(*s)  (an array part of ints)
        ArrayOfStruct, // struct Q { struct P a[2]; } *s, reads(*s)  (an array part of structures)
    };
    const auto beside = [=](Kit& k, First first, bool range_over_structs, bool partner_ens) -> Function*
    {
        StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
        StructType* W {first == First::ArrayStruct ? k.strukt("W", {{"a", k.prog.array_of(k.i32, 3U)}})
                                                   : k.strukt("Q", {{"a", k.prog.array_of(k.st(P), 2U)}})};
        Function* g {k.fn(
            "g", k.vd,
            {{"s", k.ptr(k.st(W))}, {"p", range_over_structs ? k.ptr(k.st(P)) : PI(k)}, {"k", k.i32}, {"n", k.i32}})};
        const auto cell = [&](int amount)
        {
            return k.b.atom(AtomKind::Reads, fx(k, g, 0), amount, k.at());
        };
        const auto range = [&](int amount)
        {
            return k.b.range_atom(AtomKind::ReadsRange, fx(k, g, 1), fx(k, g, 3), amount, k.at(), fx(k, g, 2));
        };
        k.req(g, k.land(k.land(bounds(k, g, 2, 3), cell(0)), range(1)));
        if (partner_ens)
        {
            k.ens(g, k.land(cell(0), range(1)));
        }
        else
        {
            k.ens(g, cell(0));
        }
        g->body = k.blk({});
        k.done(g);
        return g;
    };
    lc("e2c3g1_array_part_beside_reads_range_ok",
       "struct W { int a[3]; } *s, reads(*s) beside reads_range(p + k, n) over ints: the return's amount of each of a's slots adds the range's amount where the slot is inside [offset_of(p) + k, ...) (atom_returns #3); verifies",
       [=](Kit& k)
       {
           beside(k, First::ArrayStruct, false, true);
           needs(k, "((offset_of(p_p__1) + p_k__2) <=", 1U);
       });
    lc("e2c3g1_array_part_beside_struct_range_ok",
       "struct W { int a[3]; } *s, reads(*s) beside reads_range(p + k, n) over struct P: the slot of a is one of the range's leaf cells of the field (atom_returns #2, a range over structures); verifies",
       [=](Kit& k)
       {
           beside(k, First::ArrayStruct, true, true);
       });
    lc("e2c3g1_struct_array_part_beside_reads_range_ok",
       "struct Q { struct P a[2]; } *s, reads(*s) beside reads_range(p + k, n) over ints: a leaf of the member array of structures is one cell of the range (atom_returns #2, a member array of structures); verifies",
       [=](Kit& k)
       {
           beside(k, First::ArrayOfStruct, false, true);
       });
    // ---- a cell beside a range at an offset: void g(int *p, int k, int n, int *q) requires(<bounds> && <RA>(p + k, n) && <CA>(*q)) ensures(same), then callers and a body that gives an element away ----
    // `kind` is the range's kind; the cell's is `reads` for a reads range and `owns` for an owns range.  The body calls `drop(&p[k])` when `give_away` (drop requires owns(*x), no ensures).
    const auto cellg = [=](Kit& k, AtomKind kind, bool give_away, SrcLoc* ret_loc) -> Function*
    {
        const bool reads {kind == AtomKind::ReadsRange};
        Function* drop {nullptr};
        if (give_away)
        {
            drop = k.fn("drop", k.vd, {{"x", PI(k)}});
            k.req(drop, k.b.atom(AtomKind::Owns, fx(k, drop, 0), 0, k.at()));
            drop->body = k.blk({});
            k.done(drop);
        }
        Function* g {k.fn("g", k.i32, {{"p", PI(k)}, {"k", k.i32}, {"n", k.i32}, {"q", PI(k)}})};
        const auto range = [&](int amount)
        {
            return k.b.range_atom(kind, fx(k, g, 0), fx(k, g, 2), amount, k.at(), fx(k, g, 1));
        };
        const auto cell = [&](int amount)
        {
            return k.b.atom(reads ? AtomKind::Reads : AtomKind::Owns, fx(k, g, 3), amount, k.at());
        };
        k.req(g, k.land(k.land(bounds(k, g, 1, 2), range(0)), cell(1)));
        k.ens(g, k.land(range(0), cell(1)));
        std::vector<const Stmt*> st;
        if (give_away)
        {
            st.push_back(k.es(k.call(drop, {k.b.elem_addr(k.pn(g->param_var(0)), k.pv(g, 1), k.at())})));
        }
        const Stmt* r {k.ret(N(k, "0"))};
        st.push_back(r);
        if (ret_loc != nullptr)
        {
            *ret_loc = r->loc;
        }
        g->body = k.blk(std::move(st));
        k.done(g);
        return g;
    };
    lc("e2c3g1_owns_cell_beside_range_ok",
       "owns_range(p + k, n) beside owns(*q) in requires and ensures, empty body: verifies (the return gives back the range at its offset and the cell)",
       [=](Kit& k)
       {
           cellg(k, AtomKind::OwnsRange, false, nullptr);
       });
    lc("e2c3g1_owns_cell_beside_range_give_away_fail",
       "the same, the body calls drop(&p[k]) (an owns(*x) callee without an ensures): the element of the offset range is gone at the return (two permission errors at the return: q's liveness row, which drop's liveness amount shorted, and the range's first marked row)",
       [=](Kit& k)
       {
           SrcLoc r;
           cellg(k, AtomKind::OwnsRange, true, &r);
           // two errors: the liveness row of q's block (drop took the block's liveness amount, and q may be in p's block: row 5 of 12) and the range's marked row (row 6)
           k.fail_only("permission", r, 12U, 5U);
           k.fail_only("permission", r, 12U, 6U);
       });
    lc("e2c3g1_reads_cell_beside_range_ok",
       "reads_range(p + k, n) beside reads(*q) in requires and ensures, empty body: verifies (atom_returns #1 sums the range's amount at q's cell where it is inside the range at the offset)",
       [=](Kit& k)
       {
           cellg(k, AtomKind::ReadsRange, false, nullptr);
       });
    // c() { int a[5] = {0}; g(&a[0], 1, 3, &a[2]); a[2] = 5; check(a[2] == 5); }: the cell is inside the range at the offset (a[1..4)).  A reads cell may lie inside a reads range; an owns cell may not.
    const auto cell_caller = [=](Kit& k, AtomKind kind, const char* qidx) -> const Expr*
    {
        Function* g {cellg(k, kind, false, nullptr)};
        Function* c {k.fn("c", k.vd)};
        Var* a {c->new_local("a", k.prog.array_of(k.i32, 5U), k.at())};
        c->mark_address_taken(a);
        const auto at_i = [&](const char* i)
        {
            return k.b.elem_addr(k.addr(a), N(k, i), k.at());
        };
        std::vector<const Stmt*> st {k.decl(a, nullptr)};
        for (int i {0}; i < 5; ++i)
        {
            st.push_back(k.store(at_i(std::to_string(i).c_str()), N(k, "0")));
        }
        const Expr* ce {k.call(g, {at_i("0"), N(k, "1"), N(k, "3"), at_i(qidx)})};
        st.push_back(k.es(ce));
        st.push_back(k.store(at_i(qidx), N(k, "5")));
        st.push_back(k.chk(k.eq(k.deref(at_i(qidx)), N(k, "5"))));
        c->body = k.blkc(std::move(st));
        k.done(c);
        return ce;
    };
    lc("e2c3g1_reads_cell_inside_range_caller_ok",
       "g(&a[0], 1, 3, &a[2]) with reads_range(p + k, n) and reads(*q): q is a[2], inside a[1..4); two read amounts of a[2] are fine, the caller regains the whole and writes it; verifies",
       [=](Kit& k)
       {
           cell_caller(k, AtomKind::ReadsRange, "2");
       });
    lc("e2c3g1_reads_cell_below_range_caller_ok", "the same with q = &a[0], below the range; verifies",
       [=](Kit& k)
       {
           cell_caller(k, AtomKind::ReadsRange, "0");
       });
    lc("e2c3g1_owns_cell_inside_range_caller_fail",
       "g(&a[0], 1, 3, &a[2]) with owns_range(p + k, n) and owns(*q): q is a[2], inside the range: permission at the call (the separation row)",
       [=](Kit& k)
       {
           const Expr* ce {cell_caller(k, AtomKind::OwnsRange, "2")};
           k.fail_only("permission", ce->loc, 19U, 9U);
       });
    lc("e2c3g1_owns_cell_below_range_caller_ok", "the same with q = &a[0], below the range; verifies",
       [=](Kit& k)
       {
           cell_caller(k, AtomKind::OwnsRange, "0");
       });
    // an ensures range one longer than the requires': a re-counted range is not a partner (record 0060 item 9, M8): check.cpp refuses it
    rc("e2c3g1_ensures_range_one_longer_refused", "an `ensures` atom whose partner in the `requires`",
       [=](Kit& k)
       {
           Function* g {k.fn("g", k.vd, {{"p", PI(k)}, {"k", k.i32}, {"n", k.i32}})};
           k.req(g, k.land(bounds(k, g, 1, 2),
                           k.b.range_atom(AtomKind::OwnsRange, fx(k, g, 0), fx(k, g, 2), 0, k.at(), fx(k, g, 1))));
           k.ens(g, k.b.range_atom(AtomKind::OwnsRange, fx(k, g, 0), k.add(fx(k, g, 2), N(k, "1")), 0, k.at(),
                                   fx(k, g, 1)));
           g->body = k.blk({});
           k.done(g);
       });
    // ---- the GUARD cases of Step B2 completed: sites no program reaches with a range atom at an offset ----
    // check.cpp refuses a range atom whose base is not a pointer parameter (a loaded pointer included), so no range atom has a place through a load: entry_snapshots' `s.via.empty()` and ens_amount's loads never meet one
    rc("e2c3g1_range_on_loaded_base_refused", "a range permission atom of something other than a pointer parameter",
       [=](Kit& k)
       {
           Function* g {k.fn("g", k.vd, {{"pp", k.ptr(PI(k))}, {"k", k.i32}, {"n", k.i32}})};
           const Expr* base {k.deref(fx(k, g, 0))};
           k.req(g, k.land(bounds(k, g, 1, 2),
                           k.b.range_atom(AtomKind::OwnsRange, base, fx(k, g, 2), 0, k.at(), fx(k, g, 1))));
           g->body = k.blk({});
           k.done(g);
       });
    // void g(int *p, int k, int n, int *r) requires(<bounds> && owns_range(p + k, n)) ensures(owns_range(p + k, n)) { int *x = nl(); }: `r` has no atom of its own (entry_checks' atomless-parameter splits skip the range atom's site)
    // and a call with a pointer result runs result_splits over the requires' sites (which skip a range atom); both pass with no internal error
    lc("e2c3g1_atomless_param_beside_range_ok",
       "owns_range(p + k, n) beside an atomless pointer parameter r, a call of int *nl() in the body: entry_checks' and result_splits' loops over the requires' sites skip the range atom at its offset; verifies",
       [=](Kit& k)
       {
           Function* id {k.fn("nl", PI(k))};
           k.ens(id, k.eq(k.R(id), k.nul(PI(k))));
           id->body = k.blk({k.ret(k.nul(PI(k)))});
           k.done(id);
           Function* g {k.fn("g", k.vd, {{"p", PI(k)}, {"k", k.i32}, {"n", k.i32}, {"r", PI(k)}})};
           const auto range = [&]()
           {
               return k.b.range_atom(AtomKind::OwnsRange, fx(k, g, 0), fx(k, g, 2), 0, k.at(), fx(k, g, 1));
           };
           k.req(g, k.land(bounds(k, g, 1, 2), range()));
           k.ens(g, range());
           Var* x {g->new_local("x", PI(k), k.at())};
           g->body = k.blk({k.decl(x, k.call(id, {}))});
           k.done(g);
       });
    // a range atom with no partner in the `requires` (an output atom: nothing to return it to) is refused: cov_of, leaf_cover_read and given_result_splits' output atoms are never a range atom
    rc("e2c3g1_partnerless_ensures_range_refused", "an `ensures` range permission atom without a `requires` range atom",
       [=](Kit& k)
       {
           Function* g {k.fn("g", k.vd, {{"p", PI(k)}, {"k", k.i32}, {"n", k.i32}})};
           k.req(g, bounds(k, g, 1, 2));
           k.ens(g, k.b.range_atom(AtomKind::OwnsRange, fx(k, g, 0), fx(k, g, 2), 0, k.at(), fx(k, g, 1)));
           g->body = k.blk({});
           k.done(g);
       });
    // int *mk(void) ensures(owns(*result)) (no body); void h(int *p, int k, int n) requires(<bounds> && owns_range(p + k, n)) ensures(owns_range(p + k, n)) { int *x = mk(); }:
    // given_result_splits splits the callee's given liveness against the liveness cell of the caller's range atom's block (the block of p: the offset names a slot of it, not another block)
    lc("e2c3g1_given_result_beside_range_ok",
       "a callee that gives owns(*result), called from a function holding owns_range(p + k, n): the split of the given liveness cell against the range's block (given_result_splits); verifies",
       [=](Kit& k)
       {
           Function* mk {k.fn("mk", PI(k))};
           k.trusted(mk);
           k.ens(mk, k.b.atom(AtomKind::Owns, k.R(mk), 0, k.at()));
           k.done(mk);
           Function* g {k.fn("g", k.vd, {{"p", PI(k)}, {"k", k.i32}, {"n", k.i32}})};
           const auto range = [&]()
           {
               return k.b.range_atom(AtomKind::OwnsRange, fx(k, g, 0), fx(k, g, 2), 0, k.at(), fx(k, g, 1));
           };
           k.req(g, k.land(bounds(k, g, 1, 2), range()));
           k.ens(g, range());
           Var* x {g->new_local("x", PI(k), k.at())};
           g->body = k.blk({k.decl(x, k.call(mk, {}))});
           k.done(g);
       });
}

// ---- C3 Step B3 (record 0060 item 11, record 0065 item 8): LOOPS in a function whose `requires` holds a range atom at an offset.  Cases `e2c3b3_loop_*`. ----
void define_e2c3b3_cases()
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
    // 0 <= k <= 100 && 1 <= n <= 100 for the parameters at `kk` and `nn`
    const auto bounds = [=](Kit& k, Function* f, int kk, int nn, const char* klo = "0")
    {
        return k.land(k.range(fx(k, f, kk), k.i32, klo, "100"), k.range(fx(k, f, nn), k.i32, "1", "100"));
    };
    const auto needs = [](Kit& k, const std::string& needle, size_t min)
    {
        k.text_checks.push_back(
            [=](const std::string& t) -> std::string
            {
                size_t n {0U};
                for (size_t at {t.find(needle)}; at != std::string::npos; at = t.find(needle, at + 1U))
                {
                    ++n;
                }
                return n >= min
                           ? std::string {}
                           : "expected " + std::to_string(min) + " of `" + needle + "`, found " + std::to_string(n);
            });
    };
    // `p[e]` in the body, over the parameter's local copy
    const auto at = [=](Kit& k, Function* f, int p, const Expr* idx)
    {
        return k.b.elem_addr(k.pn(f->param_var(p)), idx, k.at());
    };
    [[maybe_unused]] const auto rd = [=](Kit& k, Function* f, int p, const Expr* idx)
    {
        return k.deref(at(k, f, p, idx));
    };
    // `owns_range(p + k, n)` / `reads_range(p + k, n)` over the parameters at `p`, `n`, `k` (k < 0: the constant offset `off`)
    const auto ra = [=](Kit& k, Function* f, AtomKind kind, int p, int n, int kk, int amount, const char* off = "1")
    {
        return k.b.range_atom(kind, fx(k, f, p), fx(k, f, n), amount, k.at(), kk >= 0 ? fx(k, f, kk) : N(k, off));
    };
    const auto inc = [](Kit& k, Var* i)
    {
        return k.asg(i, k.add(k.v(i), k.num(k.i32, "1")));
    };
    // 0 <= i <= n
    const auto ibound = [=](Kit& k, Function* f, Var* i, int n)
    {
        return k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pv(f, n)));
    };
    const auto idx_of = [=](Kit& k, Function* f, int kk, Var* i) -> const Expr*
    {
        return kk >= 0 ? k.add(k.pv(f, kk), k.v(i)) : k.add(N(k, "1"), k.v(i));
    };

    // void fill(int *p, int k, int n) requires(<bounds> && owns_range(p + k, n)) ensures(owns_range(p + k, n))
    //   { int i = 0; while (i < n) inv 0 <= i <= n decreases n - i { [p[k - 1] = 0;] p[k + i] = i; i++; } [check(false);] }
    // `mode`: 0 the fill, 1 the body also writes p[k - 1] (one below the range; 1 <= k), 2 check(false) after the loop
    const auto fill = [=](Kit& k, int mode) -> const Stmt*
    {
        Function* f {k.fn("fill", k.vd, {{"p", PI(k)}, {"k", k.i32}, {"n", k.i32}})};
        k.req(f, k.land(bounds(k, f, 1, 2, mode == 1 ? "1" : "0"), ra(k, f, AtomKind::OwnsRange, 0, 2, 1, 0)));
        k.ens(f, ra(k, f, AtomKind::OwnsRange, 0, 2, 1, 0));
        Var* i {k.local(f, "i", k.i32)};
        std::vector<const Stmt*> bs;
        const Stmt* below {nullptr};
        if (mode == 1)
        {
            below = k.store(at(k, f, 0, k.sub(k.pv(f, 1), N(k, "1"))), N(k, "0"));
            bs.push_back(below);
        }
        bs.push_back(k.store(at(k, f, 0, idx_of(k, f, 1, i)), k.v(i)));
        bs.push_back(inc(k, i));
        const Stmt* loop {
            k.whl(k.lt(k.v(i), k.pv(f, 2)), {k.cl(ibound(k, f, i, 2))}, {k.cl(k.sub(k.pv(f, 2), k.v(i)))}, k.blkc(bs))};
        const Stmt* c {mode == 2 ? k.chk(k.no()) : nullptr};
        std::vector<const Stmt*> body {k.decl(i, N(k, "0")), loop};
        if (c != nullptr)
        {
            body.push_back(c);
        }
        f->body = k.blk(std::move(body));
        k.done(f);
        return mode == 1 ? below : c;
    };
    lc("e2c3b3_loop_fill_ok",
       "while (i < n) p[k + i] = i over owns_range(p + k, n): the range place's bounds are offset_of(p) + k and offset_of(p) + k + n; its marked rows and the conjuncts hold; verifies",
       [=](Kit& k)
       {
           fill(k, 0);
           // the marked entry and back-edge rows, the conjuncts and the return rows all carry the bounds `offset_of(p) + k` and `offset_of(p) + k + n`
           needs(
               k,
               "(((offset_of(p_p__0) + p_k__1) <= k) && (k < ((offset_of(p_p__0) + p_k__1) + p_n__2))) ==> acc(loc(block_of(p_p__0), k).v_int)",
               6U);
       });
    lc("e2c3b3_loop_fill_vacuity_fail",
       "the same with check(false) after the loop: it fails (the path through the loop is not empty)",
       [=](Kit& k)
       {
           k.fail("check", fill(k, 2)->loc);
       });
    lc("e2c3b3_loop_fill_below_fail",
       "the body also writes p[k - 1], one below owns_range(p + k, n) (1 <= k, so it is inside the block): ONE permission error at that store",
       [=](Kit& k)
       {
           k.fail("permission", fill(k, 1)->loc);
       });

    // int search(int *p, int n, int x) requires(1 <= n <= 100 && reads_range(p + 1, n)) ensures(reads_range(p + 1, n) && (result == -1 || (0 <= result && result < n && p[result + 1] == x)))
    //   { int i = 0; while (i < n) inv 0 <= i <= n && (i == 0 || p[i] != x) [&& p[0] <= INT_MAX] decreases n - i { if (p[i + 1] == x) return i; i++; } return -1; }
    // The invariant reads p[i] (the element the last iteration compared), inside the place [offset_of(p) + 1, offset_of(p) + 1 + n) for 1 <= i <= n.
    // `mode`: 0 the search, 1 the invariant also reads p[0] (one below the place), 2 check(false) after the loop
    const auto search = [=](Kit& k, int mode, const Stmt** chk_out = nullptr, const Expr** read_out = nullptr)
    {
        Function* f {k.fn("search", k.i32, {{"p", PI(k)}, {"n", k.i32}, {"x", k.i32}})};
        k.req(f, k.land(k.range(fx(k, f, 1), k.i32, "1", "100"), ra(k, f, AtomKind::ReadsRange, 0, 1, -1, 0)));
        const Expr* hit {k.deref(k.b.elem_addr(fx(k, f, 0), k.add(k.R(f), N(k, "1")), k.at()))};
        k.ens(f, k.land(ra(k, f, AtomKind::ReadsRange, 0, 1, -1, 0),
                        k.lor(k.eq_c(k.R(f), k.i32, "-1"),
                              k.land(k.land(k.ge_c(k.R(f), k.i32, "0"), k.lt(k.R(f), fx(k, f, 1))),
                                     k.eq(hit, fx(k, f, 2))))));
        Var* i {k.local(f, "i", k.i32)};
        const Expr* prev {k.lor(k.eq_c(k.v(i), k.i32, "0"), k.ne(rd(k, f, 0, k.v(i)), k.pv(f, 2)))};
        const Expr* inv {k.land(ibound(k, f, i, 1), prev)};
        if (mode == 1)
        {
            const Expr* below {rd(k, f, 0, N(k, "0"))};
            if (read_out != nullptr)
            {
                *read_out = below;
            }
            inv = k.land(inv, k.le_c(below, k.i32, "2147483647"));
        }
        const Stmt* body {
            k.blkc({k.iff(k.eq(rd(k, f, 0, k.add(k.v(i), N(k, "1"))), k.pv(f, 2)), k.blkc({k.ret(k.v(i))}), nullptr),
                    inc(k, i)})};
        const Stmt* loop {k.whl(k.lt(k.v(i), k.pv(f, 1)), {k.cl(inv)}, {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, body)};
        const Stmt* c {mode == 2 ? k.chk(k.no()) : nullptr};
        if (chk_out != nullptr)
        {
            *chk_out = c;
        }
        std::vector<const Stmt*> bs {k.decl(i, N(k, "0")), loop};
        if (c != nullptr)
        {
            bs.push_back(c);
        }
        bs.push_back(k.ret(N(k, "-1")));
        f->body = k.blk(std::move(bs));
        k.done(f);
        return loop;
    };
    lc("e2c3b3_loop_search_ok",
       "a search over reads_range(p + 1, n) with p[i + 1] in the body and p[i] in the invariant: the read is framed by the place [offset_of(p) + 1, offset_of(p) + 1 + n), the values are kept; verifies",
       [=](Kit& k)
       {
           search(k, 0);
           // the invariant's read of p[i] and the body's read of p[i + 1] are framed by the interval test at the offset
           needs(k, "(offset_of(p_p__0) + 1) <= offset_of(loc(block_of(v_p__0), offset_of(v_p__0) + v_i__3))", 3U);
       });
    lc("e2c3b3_loop_search_vacuity_fail", "the same with check(false) after the loop: it fails",
       [=](Kit& k)
       {
           const Stmt* c {nullptr};
           search(k, 2, &c);
           k.fail("check", c->loc);
       });
    lc("e2c3b3_loop_search_inv_below_fail",
       "the invariant also reads p[0], one below reads_range(p + 1, n): permission (`this loop invariant reads ..., which this loop does not hold`)",
       [=](Kit& k)
       {
           const Expr* read {nullptr};
           search(k, 1, nullptr, &read);
           k.fail_only("permission", read->loc, 2U, 0U,
                       "this loop invariant reads `p[0]`, which this loop does not hold");
       });

    // void keep_slot(int *x) requires(reads(*x)) ensures(live(x)): it takes a fraction of the slot and gives back only the liveness
    const auto keep_fn = [=](Kit& k) -> Function*
    {
        Function* kf {k.fn("keep_slot", k.vd, {{"x", PI(k)}})};
        k.req(kf, k.b.atom(AtomKind::Reads, fx(k, kf, 0), 0, k.at()));
        k.ens(kf, k.b.atom(AtomKind::Live, fx(k, kf, 0), 1, k.at()));
        kf->body = k.blk({});
        k.done(kf);
        return kf;
    };
    // void f(int *p, int k, int n) requires(0 <= k <= 100 && 2 <= n <= 100 && reads_range(p + k, n)) ensures(reads_range(p + k, n))
    //   { keep_slot(&p[k + 1]); int i = 0; int x = 0; while (i < n) inv 0 <= i <= n decreases n - i { x = p[k + i]; i++; } }
    lc("e2c3b3_loop_keep_entry_fail",
       "keep_slot(&p[k + 1]) keeps a fraction of one slot of reads_range(p + k, n) before the loop: the loop begins without the permission to every element of the range; the first marked entry row fails at the loop (permission); the failed row ends the path",
       [=](Kit& k)
       {
           Function* kf {keep_fn(k)};
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"k", k.i32}, {"n", k.i32}})};
           k.req(f, k.land(k.land(k.range(fx(k, f, 1), k.i32, "0", "100"), k.range(fx(k, f, 2), k.i32, "2", "100")),
                           ra(k, f, AtomKind::ReadsRange, 0, 2, 1, 0)));
           k.ens(f, ra(k, f, AtomKind::ReadsRange, 0, 2, 1, 0));
           Var* i {k.local(f, "i", k.i32)};
           Var* x {k.local(f, "x", k.i32)};
           const Stmt* loop {k.whl(k.lt(k.v(i), k.pv(f, 2)), {k.cl(ibound(k, f, i, 2))},
                                   {k.cl(k.sub(k.pv(f, 2), k.v(i)))},
                                   k.blkc({k.asg(x, rd(k, f, 0, idx_of(k, f, 1, i))), inc(k, i)}))};
           f->body = k.blk({k.es(k.call(kf, {at(k, f, 0, k.add(k.pv(f, 1), N(k, "1")))})), k.decl(i, N(k, "0")),
                            k.decl(x, N(k, "0")), loop});
           k.done(f);
           k.fail_only("permission", loop->loc, 2U, 0U,
                       "this loop begins without the permission to every element of `p[k..k + n)`");
       });

    // void f(int *p, int k, int n, int *q) requires(<bounds> && owns_range(p + k, n) && owns(*q)) ensures(the same) { int i = 0; while (i < n) inv 0 <= i <= n decreases n - i { p[k + i] = i; *q = i; i++; } }
    // reads: reads_range(p + k, n) && reads(*q), the body reads both.  The cell place of *q carries the guard "not inside the range", with its case split before the snapshots.
    const auto cell_loop = [=](Kit& k, bool reads)
    {
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"k", k.i32}, {"n", k.i32}, {"q", PI(k)}})};
        const AtomKind rk {reads ? AtomKind::ReadsRange : AtomKind::OwnsRange};
        const auto cell = [&]()
        {
            return k.b.atom(reads ? AtomKind::Reads : AtomKind::Owns, fx(k, f, 3), 1, k.at());
        };
        k.req(f, k.land(k.land(bounds(k, f, 1, 2), ra(k, f, rk, 0, 2, 1, 0)), cell()));
        k.ens(f, k.land(ra(k, f, rk, 0, 2, 1, 0), cell()));
        Var* i {k.local(f, "i", k.i32)};
        Var* x {k.local(f, "x", k.i32)};
        std::vector<const Stmt*> bs;
        if (reads)
        {
            bs.push_back(k.asg(x, rd(k, f, 0, idx_of(k, f, 1, i))));
            bs.push_back(k.asg(x, k.deref(k.pn(f->param_var(3)))));
        }
        else
        {
            bs.push_back(k.store(at(k, f, 0, idx_of(k, f, 1, i)), k.v(i)));
            bs.push_back(k.store(k.pn(f->param_var(3)), k.v(i)));
        }
        bs.push_back(inc(k, i));
        const Stmt* loop {
            k.whl(k.lt(k.v(i), k.pv(f, 2)), {k.cl(ibound(k, f, i, 2))}, {k.cl(k.sub(k.pv(f, 2), k.v(i)))}, k.blkc(bs))};
        f->body = k.blk({k.decl(i, N(k, "0")), k.decl(x, N(k, "0")), loop});
        k.done(f);
    };
    lc("e2c3b3_loop_cell_beside_owns_ok",
       "a loop writing p[k + i] and *q under owns_range(p + k, n) && owns(*q): the cell place's guard \"not inside the range\" is the range place's test at its offset; verifies",
       [=](Kit& k)
       {
           cell_loop(k, false);
       });
    lc("e2c3b3_loop_cell_beside_reads_ok",
       "a loop reading p[k + i] and *q under reads_range(p + k, n) && reads(*q) (q may be inside the range): the guard and the entry case split at the offset; verifies",
       [=](Kit& k)
       {
           cell_loop(k, true);
       });

    // void f(int *p, int n, int *q, int m) requires(1 <= n <= 100 && m == n && reads_range(p + 1, n) && reads_range(q + <offq>, m)) ensures(the same)
    //   { [keep_slot(&p[2]);] int i = 0; int x = 0; while (i < n) inv 0 <= i <= n decreases n - i { x = p[1 + i]; x = q[<offq> + i]; i++; } [check(false);] }
    // `mode`: 0 the loop, 1 keep_slot(&p[2]) keeps a fraction of p's slot before it (the entry rows fail), 2 check(false) after the loop; `offq` the second range's offset ("0": none)
    const auto two_reads =
        [=](Kit& k, int mode, const char* offq, const Stmt** loop_out = nullptr, const Stmt** chk_out = nullptr)
    {
        Function* kf {mode == 1 ? keep_fn(k) : nullptr};
        if (mode == 3)
        {
            // void eat(int *x, int c) requires(reads_range(x, c)): bodiless, it keeps the fraction it takes of every slot
            kf = k.fn("eat", k.vd, {{"x", PI(k)}, {"c", k.i32}});
            k.req(kf, k.b.range_atom(AtomKind::ReadsRange, fx(k, kf, 0), fx(k, kf, 1), 0, k.at()));
            k.trusted(kf);
            k.done(kf);
        }
        Function* f {k.fn("two_reads", k.vd, {{"p", PI(k)}, {"n", k.i32}, {"q", PI(k)}, {"m", k.i32}})};
        const bool zq {std::string {offq} == "0"};
        const auto rq = [&]()
        {
            return zq ? k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 2), fx(k, f, 3), 1, k.at())
                      : ra(k, f, AtomKind::ReadsRange, 2, 3, -1, 1, offq);
        };
        const Expr* shape {k.land(k.range(fx(k, f, 1), k.i32, mode == 3 ? "1" : "2", mode == 3 ? "1" : "100"),
                                  k.eq(fx(k, f, 3), fx(k, f, 1)))};
        if (mode == 3)
        {
            shape = k.land(shape, k.eq(fx(k, f, 2), fx(k, f, 0))); // p == q: every slot of the range is shared
        }
        k.req(f, k.land(k.land(shape, ra(k, f, AtomKind::ReadsRange, 0, 1, -1, 0)), rq()));
        k.ens(f, k.land(ra(k, f, AtomKind::ReadsRange, 0, 1, -1, 0), rq()));
        Var* i {k.local(f, "i", k.i32)};
        Var* x {k.local(f, "x", k.i32)};
        const Expr* qi {k.add(N(k, offq), k.v(i))};
        const Stmt* loop {
            k.whl(k.lt(k.v(i), k.pv(f, 1)), {k.cl(ibound(k, f, i, 1))}, {k.cl(k.sub(k.pv(f, 1), k.v(i)))},
                  k.blkc({k.asg(x, rd(k, f, 0, k.add(N(k, "1"), k.v(i)))), k.asg(x, rd(k, f, 2, qi)), inc(k, i)}))};
        std::vector<const Stmt*> st;
        if (kf != nullptr && mode == 1)
        {
            st.push_back(k.es(k.call(kf, {at(k, f, 0, N(k, "2"))})));
        }
        if (mode == 3)
        {
            st.push_back(k.es(k.call(kf, {at(k, f, 0, N(k, "1")), k.pv(f, 1)})));
        }
        st.push_back(k.decl(i, N(k, "0")));
        st.push_back(k.decl(x, N(k, "0")));
        st.push_back(loop);
        const Stmt* c {mode == 2 ? k.chk(k.no()) : nullptr};
        if (c != nullptr)
        {
            st.push_back(c);
        }
        f->body = k.blk(std::move(st));
        k.done(f);
        if (loop_out != nullptr)
        {
            *loop_out = loop;
        }
        if (chk_out != nullptr)
        {
            *chk_out = c;
        }
    };
    lc("e2c3b3_loop_two_reads_ok",
       "two reads_range places that may overlap, reads_range(p + 1, n) and reads_range(q, m), both read in the body: both marked rows take the sum form over the interval test at the offset; verifies",
       [=](Kit& k)
       {
           two_reads(k, 0, "0");
       });
    lc("e2c3b3_loop_two_reads_offsets_ok",
       "the same with reads_range(q + 2, m): each place's sum term names the other's interval at its offset; verifies",
       [=](Kit& k)
       {
           two_reads(k, 0, "2");
       });
    lc("e2c3b3_loop_two_reads_offsets_vacuity_fail", "the same with check(false) after the loop: it fails",
       [=](Kit& k)
       {
           const Stmt* c {nullptr};
           two_reads(k, 2, "2", nullptr, &c);
           k.fail("check", c->loc);
       });
    lc("e2c3b3_loop_two_reads_keep_entry_fail",
       "keep_slot(&p[2]) keeps a fraction of slot 1 of reads_range(p + 1, n) before the loop (reads_range(q + 2, m) beside it): the first marked entry row fails at the loop (permission); the failed row ends the path",
       [=](Kit& k)
       {
           const Stmt* loop {nullptr};
           two_reads(k, 1, "2", &loop);
           k.fail_only("permission", loop->loc, 2U, 0U,
                       "this loop begins without the permission to every element of `p[1..1 + n)`");
       });

    // ---- markers (record 0060 item 12) over a range at an offset: `must_init` and `ref_to_uninit` on a parameter whose atom is `owns_range(p + 1, n)` ----
    const auto arr4 = [](Kit& k, Function* f, const char* name, unsigned long long count)
    {
        Var* x {f->new_local(name, k.prog.array_of(k.i32, count), k.at())};
        f->mark_address_taken(x);
        return x;
    };
    const auto aat4 = [](Kit& k, const Var* a, const Expr* i)
    {
        return k.b.elem_addr(k.addr(a), i, k.at());
    };
    // void fill3(int *p) [must_init p] requires(owns_range(p + 1, 3)) ensures(owns_range(p + 1, 3)) { p[1] = 1; p[2] = 2; [p[3] = 3;] }
    // `written`: the elements it writes (3: all, 2: leaves p[3])
    const auto filler1 = [=](Kit& k, int written, SrcLoc* end = nullptr) -> Function*
    {
        Function* f {k.fn("fill3", k.vd, {{"p", PI(k)}})};
        f->params[0U].init = InitMarker::MustInit;
        const auto atom = [&]()
        {
            return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), k.b.text(N(k, "3"), "3"), 0, k.at(),
                                  k.b.text(N(k, "1"), "1"));
        };
        k.req(f, atom());
        k.ens(f, atom());
        std::vector<const Stmt*> st;
        for (int j {0}; j < written; ++j)
        {
            st.push_back(
                k.store(at(k, f, 0, N(k, std::to_string(j + 1).c_str())), N(k, std::to_string(j + 1).c_str())));
        }
        f->body = k.blk(std::move(st));
        k.done(f);
        if (end != nullptr)
        {
            *end = f->end_loc;
        }
        return f;
    };
    lc("e2c3b3_marker_filler_ok",
       "a must_init filler writes p[1], p[2], p[3] of owns_range(p + 1, 3): the flags row at the return holds over the offset range, no flag is assumed on entry; verifies",
       [=](Kit& k)
       {
           filler1(k, 3);
       });
    lc("e2c3b3_marker_filler_leaves_one_fail",
       "the filler writes only p[1] and p[2]: its flags row at the return fails (postcondition at the end of the function)",
       [=](Kit& k)
       {
           SrcLoc end;
           filler1(k, 2, &end);
           k.fail(
               "postcondition", end, 1U, "",
               "returns without initializing every element of `p[1..4)`, which `cerastes::must_init` on `p` promises");
       });
    // int user(void) { int a[4]; fill3(&a[0]); int x = a[<2|0>]; return x; }   the call has no flags row; a[1..3] have values after it, a[0] never had one
    const auto filler_user = [=](Kit& k, bool read_below) -> const Expr*
    {
        Function* ff {filler1(k, 3)};
        Function* u {k.fn("user", k.i32)};
        Var* a {arr4(k, u, "a", 4U)};
        Var* x {k.local(u, "x", k.i32)};
        const Expr* rd {k.deref(aat4(k, a, N(k, read_below ? "0" : "2")))};
        u->body = k.blkc({k.decl(a, nullptr), k.es(k.call(ff, {aat4(k, a, N(k, "0"))})), k.decl(x, rd), k.ret(k.v(x))});
        k.done(u);
        return rd;
    };
    lc("e2c3b3_marker_filler_caller_ok",
       "fill3(&a[0]) on int a[4] with no element written: the call has no flags row, and a[2] is readable after it (the filler promised p[1..4)); verifies",
       [=](Kit& k)
       {
           filler_user(k, false);
       });
    lc("e2c3b3_marker_filler_caller_below_fail",
       "the same reading a[0], below the range the filler promised: it never had a value, uninitialized at the read",
       [=](Kit& k)
       {
           k.fail("uninitialized", filler_user(k, true)->loc);
       });
    // void wr(int *p, int n) [ref_to_uninit p] requires(owns_range(p + 1, n) && n > 0) ensures(owns_range(p + 1, n)) { [int x = p[1];] p[1] = 1; }
    const auto ref_wr = [=](Kit& k, bool read_first) -> const Expr*
    {
        Function* f {k.fn("wr", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        f->params[0U].init = InitMarker::RefToUninit;
        const auto atom = [&]()
        {
            return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at(), k.b.text(N(k, "1"), "1"));
        };
        k.req(f, k.land(atom(), k.gt(fx(k, f, 1), N(k, "0"))));
        k.ens(f, atom());
        Var* x {k.local(f, "x", k.i32)};
        const Expr* rd {k.deref(at(k, f, 0, N(k, "1")))};
        std::vector<const Stmt*> st;
        if (read_first)
        {
            st.push_back(k.decl(x, rd));
        }
        st.push_back(k.store(at(k, f, 0, N(k, "1")), N(k, "1")));
        f->body = k.blk(std::move(st));
        k.done(f);
        return rd;
    };
    lc("e2c3b3_marker_ref_callee_ok",
       "a ref_to_uninit callee writes p[1] of owns_range(p + 1, n): no flags on entry, the flags it had come back, the range under the flag; verifies",
       [=](Kit& k)
       {
           ref_wr(k, false);
       });
    lc("e2c3b3_marker_ref_read_first_fail",
       "the callee reads p[1] before it writes it: nothing says the element has a value, uninitialized at the read",
       [=](Kit& k)
       {
           k.fail("uninitialized", ref_wr(k, true)->loc);
       });
    // int use_ref(void) { int a[4]; [a[1] = 7;] wr(&a[0], 3); int y = a[<1|2>]; return y; }
    // `mode`: 0 a[1] written before the call and read after (the flag it had is kept), 1 nothing written and a[2] read after (it never had a value)
    const auto ref_user = [=](Kit& k, int mode) -> const Expr*
    {
        Function* wf {nullptr};
        {
            wf = k.fn("wr", k.vd, {{"p", PI(k)}, {"n", k.i32}});
            wf->params[0U].init = InitMarker::RefToUninit;
            const auto atom = [&]()
            {
                return k.b.range_atom(AtomKind::OwnsRange, fx(k, wf, 0), fx(k, wf, 1), 0, k.at(),
                                      k.b.text(N(k, "1"), "1"));
            };
            k.req(wf, k.land(atom(), k.gt(fx(k, wf, 1), N(k, "0"))));
            k.ens(wf, atom());
            wf->body = k.blk({k.store(at(k, wf, 0, N(k, "1")), N(k, "1"))});
            k.done(wf);
        }
        Function* u {k.fn("use_ref", k.i32)};
        Var* a {arr4(k, u, "a", 4U)};
        Var* y {k.local(u, "y", k.i32)};
        std::vector<const Stmt*> st {k.decl(a, nullptr)};
        if (mode == 0)
        {
            st.push_back(k.store(aat4(k, a, N(k, "1")), N(k, "7")));
        }
        st.push_back(k.es(k.call(wf, {aat4(k, a, N(k, "0")), N(k, "3")})));
        const Expr* rd {k.deref(aat4(k, a, N(k, mode == 0 ? "1" : "2")))};
        st.push_back(k.decl(y, rd));
        st.push_back(k.ret(k.v(y)));
        u->body = k.blkc(std::move(st));
        k.done(u);
        return rd;
    };
    lc("e2c3b3_marker_ref_caller_kept_ok",
       "a[1] is written, wr(&a[0], 3) is called on the array, a[1] is read after: the flag it had is kept; verifies",
       [=](Kit& k)
       {
           ref_user(k, 0);
       });
    lc("e2c3b3_marker_ref_caller_unwritten_fail",
       "nothing is written before wr(&a[0], 3) (the call passes: no flags row) and a[2] is read after it: it never had a value, uninitialized at the read",
       [=](Kit& k)
       {
           k.fail("uninitialized", ref_user(k, 1)->loc);
       });

    // ---- a loop over a range of structures beside a range of ints, both read: the sum form's leaf branch (the cells of two types never alias, so the offset shows in the text only) ----
    lc("e2c3b3_loop_struct_beside_ints_ok",
       "reads_range(p + 1, n) over struct P beside reads_range(q, m) over ints, both read in a loop: the range place of the leaf and the int place; verifies",
       [=](Kit& k)
       {
           StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}, {"q", PI(k)}, {"m", k.i32}})};
           k.req(f, k.land(k.land(k.land(k.range(fx(k, f, 1), k.i32, "1", "100"), k.eq(fx(k, f, 3), fx(k, f, 1))),
                                  k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at(), N(k, "1"))),
                           k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 2), fx(k, f, 3), 1, k.at())));
           k.ens(f, k.land(k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at(), N(k, "1")),
                           k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 2), fx(k, f, 3), 1, k.at())));
           Var* i {k.local(f, "i", k.i32)};
           Var* x {k.local(f, "x", k.i32)};
           const Expr* pe {at(k, f, 0, k.add(N(k, "1"), k.v(i)))};
           const Stmt* loop {k.whl(k.lt(k.v(i), k.pv(f, 1)), {k.cl(ibound(k, f, i, 1))},
                                   {k.cl(k.sub(k.pv(f, 1), k.v(i)))},
                                   k.blkc({k.asg(x, k.leaf(pe, 0)), k.asg(x, rd(k, f, 2, k.v(i))), inc(k, i)}))};
           f->body = k.blk({k.decl(i, N(k, "0")), k.decl(x, N(k, "0")), loop});
           k.done(f);
       });

    // ---- item 5: the place's spelling in a message (record 0065 item 9: `q[1..4)`, `q[k..k + n)`, the element `q[n]`; the zero form's text is unchanged) ----
    const auto sp = [=](Kit& k, const char* v)
    {
        return k.b.text(N(k, v), v);
    };
    // void set1(int *p, int n, int v) requires(1 <= n <= 100 && owns_range(p + 1, n)) ensures(owns_range(p + 1, n)) (bodiless);  void user(int *q) requires(reads_range(q, 4)) { set1(q, 3, 7); }
    lc("e2c3b3_msg_call_range_two_numbers_fail",
       "set1(q, 3, 7) with owns_range(p + 1, n) held only as reads_range(q, 4): permission at the call, the message names the elements `q[1..4)`, not `q[0..3)`",
       [=](Kit& k)
       {
           Function* g {k.fn("set1", k.vd, {{"p", PI(k)}, {"n", k.i32}, {"v", k.i32}})};
           const auto atom = [&]()
           {
               return k.b.range_atom(AtomKind::OwnsRange, fx(k, g, 0), fx(k, g, 1), 0, k.at(), sp(k, "1"));
           };
           k.req(g, k.land(k.range(fx(k, g, 1), k.i32, "1", "100"), atom()));
           k.ens(g, atom());
           k.trusted(g);
           k.done(g);
           Function* f {k.fn("user", k.vd, {{"q", PI(k)}})};
           k.req(f, k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), sp(k, "4"), 0, k.at()));
           k.ens(f, k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), sp(k, "4"), 0, k.at()));
           const Expr* ce {k.call(g, {k.pn(f->param_var(0)), sp(k, "3"), sp(k, "7")})};
           f->body = k.blkc({k.es(ce)});
           k.done(f);
           k.fail_only("permission", ce->loc, 8U, 4U, "which needs to own `q[1..4)`, without owning it");
       });
    // void setk(int *p, int k, int n) requires(0 <= k <= 100 && 1 <= n <= 100 && owns_range(p + k, n)) ensures(same) (bodiless);  user(int *q, int j, int m) requires(reads_range(q, 100) ...) { setk(q, j, m); }
    lc("e2c3b3_msg_call_range_symbolic_fail",
       "setk(q, j, m) with owns_range(p + k, n) held as reads_range(q, 100): the message names `q[j..j + m)`: the offset and the count as the arguments' spelling",
       [=](Kit& k)
       {
           Function* g {k.fn("setk", k.vd, {{"p", PI(k)}, {"k", k.i32}, {"n", k.i32}})};
           const auto atom = [&]()
           {
               return k.b.range_atom(AtomKind::OwnsRange, fx(k, g, 0), fx(k, g, 2), 0, k.at(), fx(k, g, 1));
           };
           k.req(g, k.land(bounds(k, g, 1, 2), atom()));
           k.ens(g, atom());
           k.trusted(g);
           k.done(g);
           Function* f {k.fn("user", k.vd, {{"q", PI(k)}, {"j", k.i32}, {"m", k.i32}})};
           k.req(f, k.land(bounds(k, f, 1, 2),
                           k.land(k.le(k.add(fx(k, f, 1), fx(k, f, 2)), N(k, "100")),
                                  k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), sp(k, "100"), 0, k.at()))));
           k.ens(f, k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), sp(k, "100"), 0, k.at()));
           const Expr* ce {k.call(g, {k.pn(f->param_var(0)), k.pn(f->param_var(1)), k.pn(f->param_var(2))})};
           f->body = k.blkc({k.es(ce)});
           k.done(f);
           k.fail_only("permission", ce->loc, 8U, 4U, "which needs to own `q[j..j + m)`, without owning it");
       });
    // void set_at(int *p, int i, int v) requires(0 <= i <= 99 && owns(p[i])) ensures(owns(p[i])) (bodiless);  user(int *q, int n) requires(0 <= n <= 3 && reads_range(q, 4)) { set_at(q, n, 5); }
    lc("e2c3b3_msg_call_element_fail",
       "set_at(q, n, 5) with owns(p[i]) held as reads_range(q, 4): the message names the element `q[n]`, not `q[0..1)`",
       [=](Kit& k)
       {
           Function* g {k.fn("set_at", k.vd, {{"p", PI(k)}, {"i", k.i32}, {"v", k.i32}})};
           const auto atom = [&]()
           {
               const Expr* a {k.b.range_atom(AtomKind::OwnsRange, fx(k, g, 0), N(k, "1"), 0, k.at(), fx(k, g, 1))};
               return k.b.text(a, "owns(p[i])");
           };
           k.req(g, k.land(k.range(fx(k, g, 1), k.i32, "0", "99"), atom()));
           k.ens(g, atom());
           k.trusted(g);
           k.done(g);
           Function* f {k.fn("user", k.vd, {{"q", PI(k)}, {"n", k.i32}})};
           k.req(f, k.land(k.range(fx(k, f, 1), k.i32, "0", "3"),
                           k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), sp(k, "4"), 0, k.at())));
           k.ens(f, k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), sp(k, "4"), 0, k.at()));
           const Expr* ce {k.call(g, {k.pn(f->param_var(0)), k.pn(f->param_var(1)), sp(k, "5")})};
           f->body = k.blkc({k.es(ce)});
           k.done(f);
           k.fail_only("permission", ce->loc, 8U, 4U, "which needs to own `q[n]`, without owning it");
       });
    // void bad(int *p, int n) requires(1 <= n <= 100 && owns_range(p + 1, n)) ensures(owns_range(p + 1, n)) { drop(&p[1]); }  drop requires owns(*x), no ensures
    lc("e2c3b3_msg_return_fail",
       "bad gives away p[1] of owns_range(p + 1, n): the return's row names the range `p[1..1 + n)` as written",
       [=](Kit& k)
       {
           Function* drop {k.fn("drop", k.vd, {{"x", PI(k)}})};
           k.req(drop, k.b.atom(AtomKind::Owns, fx(k, drop, 0), 0, k.at()));
           drop->body = k.blk({});
           k.done(drop);
           Function* f {k.fn("bad", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           const auto atom = [&]()
           {
               return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at(), sp(k, "1"));
           };
           k.req(f, k.land(k.range(fx(k, f, 1), k.i32, "1", "100"), atom()));
           k.ens(f, atom());
           f->body = k.blk({k.es(k.call(drop, {at(k, f, 0, sp(k, "1"))}))});
           k.done(f);
           k.fail_only("permission", f->end_loc, 6U, 0U, "`p[1..1 + n)`");
       });
    lc("e2c3b3_loop_two_reads_eat_entry_fail",
       "p == q, n == 1, reads_range(p + 1, n) and reads_range(q + 1, m), and eat(&p[1], n) (bodiless: it keeps the fraction it takes of every slot) before the loop: every slot is shared, each place's own amount is still there, their sum is not: the first sum-form marked entry row fails at the loop (permission); with the sum form's bounds at the wrong offset Silicon's own invariant check fails on entry",
       [=](Kit& k)
       {
           const Stmt* loop {nullptr};
           two_reads(k, 3, "1", &loop);
           k.fail_only("permission", loop->loc, 2U, 0U,
                       "this loop begins without the permission to every element of `p[1..1 + n)`");
       });
}

// ---- C3 Step B4 (record 0065 item 8): the framers of a `pure` application against a range the APPLYING function holds at an offset.  The callee's own atom is at offset zero (a `pure` function's range atom at an
// offset is refused); the holder's `requires(reads_range(p + 1, n))` is compared with it by absolute slots.  Cases `e2c3b4_*`. ----
void define_e2c3b4_cases()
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
    const auto needs = [](Kit& k, const std::string& needle, size_t min)
    {
        k.text_checks.push_back(
            [=](const std::string& t) -> std::string
            {
                size_t n {0U};
                for (size_t at {t.find(needle)}; at != std::string::npos; at = t.find(needle, at + 1U))
                {
                    ++n;
                }
                return n >= min
                           ? std::string {}
                           : "expected " + std::to_string(min) + " of `" + needle + "`, found " + std::to_string(n);
            });
    };
    // A positive case and its vacuity twin: the same program with `check(false)` after everything, which must fail
    const auto lcv_b4 = [](const char* name, const char* doc, const std::function<void(Kit&)>& build)
    {
        lc(name, doc, build);
        lc(std::string(name) + "_vacuity",
           "the same with check(false) after everything: it fails (the assumed facts are not inconsistent)",
           [build](Kit& k)
           {
               k.vac_tail = true;
               build(k);
               Function* g {k.fn("vac", k.vd)};
               const Stmt* v {k.chk(k.no())};
               g->body = k.blk({v});
               k.done(g);
               k.fail("check", v->loc);
           });
    };
    // pure int h(int *a, int n) requires(0 <= n && reads_range(a, n)) { return a[0] or 0; }  (`reads0`: the body reads a[0], so 1 <= n)
    const auto pure_h = [=](Kit& k, bool reads0) -> Function*
    {
        Function* h {k.fn("h", k.i32, {{"a", PI(k)}, {"n", k.i32}})};
        h->pure = true;
        const Expr* atom {k.b.range_atom(AtomKind::ReadsRange, fx(k, h, 0), fx(k, h, 1), 0, k.at())};
        k.req(h, k.land(k.ge_c(fx(k, h, 1), k.i32, reads0 ? "1" : "0"), atom));
        h->pure_body = reads0 ? k.deref(k.b.elem_addr(k.F(h, 0), N(k, "0"), k.at())) : N(k, "0");
        k.done(h);
        return h;
    };
    // the holder's atoms over p (0) and n (2): `reads_range(p + 1, n)` / `owns_range(p + 1, n)`
    const auto held = [=](Kit& k, Function* f, AtomKind kind)
    {
        return k.b.range_atom(kind, fx(k, f, 0), fx(k, f, 2), 0, k.at(), N(k, "1"));
    };
    const auto pq = [=](Kit& k, Function* f)
    {
        return k.eq(fx(k, f, 1), k.b.elem_addr(fx(k, f, 0), N(k, "1"), k.at(), ElemForm::Add));
    };
    // void f(int *p, int *q, int n) requires(0 <= n <= 100 && reads_range(p + 1, n) && q == p + 1 [&& h(q|p, n) == 0]) ensures(reads_range(p + 1, n) [&& h(q|p, n) == 0]) { [check(h(q|p, n) == 0)] | [loop] }
    // `where`: 0 requires, 1 ensures, 2 check, 3 loop invariant; `bad`: the application is h(p, n) (it reads p[0], one below the held range) instead of h(q, n)
    const auto apply_in = [=](Kit& k, int where, bool bad) -> const Expr*
    {
        Function* h {pure_h(k, false)};
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}, {"n", k.i32}})};
        const auto app = [&](bool in_body)
        {
            const Expr* a0 {in_body ? k.pn(f->param_var(bad ? 0 : 1)) : fx(k, f, bad ? 0 : 1)};
            const Expr* a1 {in_body ? k.pn(f->param_var(2)) : fx(k, f, 2)};
            return k.b.apply(h, {a0, a1}, bad ? "h(p, n)" : "h(q, n)", k.at());
        };
        const Expr* ap {nullptr};
        const Expr* pre {
            k.land(k.range(fx(k, f, 2), k.i32, "0", "100"), k.land(held(k, f, AtomKind::ReadsRange), pq(k, f)))};
        if (where == 0)
        {
            ap = app(false);
            pre = k.land(pre, k.eq(ap, N(k, "0")));
        }
        k.req(f, pre);
        const Expr* post {held(k, f, AtomKind::ReadsRange)};
        if (where == 1)
        {
            ap = app(false);
            post = k.land(post, k.eq(ap, N(k, "0")));
        }
        k.ens(f, post);
        if (where == 2)
        {
            ap = app(true);
            f->body = k.blkc({k.chk(k.eq(ap, N(k, "0")))});
        }
        else if (where == 3)
        {
            ap = app(true);
            Var* i {k.local(f, "i", k.i32)};
            const Expr* ib {k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pn(f->param_var(2))))};
            const Stmt* lp {k.whl(k.lt(k.v(i), k.pn(f->param_var(2))), {k.cl(ib), k.cl(k.eq(ap, N(k, "0")))},
                                  {k.cl(k.sub(k.pn(f->param_var(2)), k.v(i)))}, k.blkc({k.incS(i)}))};
            f->body = k.blkc({k.decl(i, N(k, "0")), lp});
        }
        else
        {
            f->body = k.blk({});
        }
        k.done(f);
        return ap;
    };
    lc("e2c3b4_apply_requires_ok",
       "requires(reads_range(p + 1, n) && q == p + 1 && h(q, n) == 0): the application's interval is the held one; the framing holds (apply_frame, held offset 1)",
       [=](Kit& k)
       {
           apply_in(k, 0, false);
       });
    lc("e2c3b4_apply_requires_below_fail",
       "the same with h(p, n): the application reads p[0], one below reads_range(p + 1, n): permission, once",
       [=](Kit& k)
       {
           k.fail("permission", apply_in(k, 0, true)->loc);
       });
    lc("e2c3b4_apply_ensures_ok",
       "ensures(reads_range(p + 1, n) && h(q, n) == 0) with q == p + 1 required: the framing of the post-state's application holds",
       [=](Kit& k)
       {
           apply_in(k, 1, false);
       });
    lc("e2c3b4_apply_ensures_below_fail", "the same with h(p, n) in the ensures: permission, once",
       [=](Kit& k)
       {
           k.fail("permission", apply_in(k, 1, true)->loc);
       });
    lc("e2c3b4_apply_check_ok",
       "check(h(q, n) == 0) under reads_range(p + 1, n) and q == p + 1: the marked rows (apply_check) hold",
       [=](Kit& k)
       {
           apply_in(k, 2, false);
       });
    lc("e2c3b4_apply_check_below_fail",
       "check(h(p, n) == 0): the application reads p[0], one below the held range: permission",
       [=](Kit& k)
       {
           k.fail_only("permission", apply_in(k, 2, true)->loc, 2U, 0U);
       });
    lc("e2c3b4_apply_inv_ok",
       "a loop whose invariant applies h(q, n) under reads_range(p + 1, n), q == p + 1: the loop's range place at offset 1 frames the application (apply_inv)",
       [=](Kit& k)
       {
           apply_in(k, 3, false);
       });
    lc("e2c3b4_apply_inv_below_fail", "the same invariant with h(p, n): the loop does not hold p[0]: permission",
       [=](Kit& k)
       {
           k.fail_only("permission", apply_in(k, 3, true)->loc, 2U, 0U);
       });

    // int h0(int *a, int n) [pure] requires(1 <= n && reads_range(a, n)) { return a[0]; }
    // void f(int *p, int *q, int n) requires(1 <= n <= 100 && <atom>(p + 1, n) && q == p + 1 && 0 <= h0(q, n) < 100) ensures(<atom>(p + 1, n) && h0(q, n) + 1 > 0) {}
    // the overflow row of `h0(q, n) + 1` in the ensures rests on the keep fact (wf_keep_facts): a `reads_range` holder keeps its values, so the post-state's h0(q, n) is the entry's, < 100; `owns_range` keeps nothing
    const auto keep = [=](Kit& k, AtomKind kind, bool extra_far) -> const Expr*
    {
        Function* h {pure_h(k, true)};
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}, {"n", k.i32}})};
        const auto app = [&]()
        {
            return k.b.apply(h, {fx(k, f, 1), fx(k, f, 2)}, "h(q, n)", k.at());
        };
        k.req(f, k.land(k.range(fx(k, f, 2), k.i32, "1", "100"),
                        k.land(held(k, f, kind),
                               k.land(pq(k, f), k.land(k.ge_c(app(), k.i32, "0"), k.lt(app(), N(k, "100")))))));
        const Expr* sum {k.add(app(), extra_far ? N(k, "2147483647") : N(k, "1"))};
        k.ens(f, k.land(held(k, f, kind), k.gt(sum, N(k, "0"))));
        f->body = k.blk({});
        k.done(f);
        return sum;
    };
    lcv_b4(
        "e2c3b4_keep_fact_ok",
        "reads_range(p + 1, n): the post-state's h0(q, n) is the entry's (wf_keep_facts: q's interval is inside p + 1's), so h0(q, n) + 1 cannot overflow",
        [=](Kit& k)
        {
            keep(k, AtomKind::ReadsRange, false);
            needs(k, "(offset_of(p_p__0) + 1)", 1U);
        });
    lc("e2c3b4_keep_fact_far_fail",
       "the same with + 2147483647: the entry bound h0 < 100 does not keep it from overflowing: overflow at the sum (the fact is not vacuous)",
       [=](Kit& k)
       {
           k.fail("overflow", keep(k, AtomKind::ReadsRange, true)->loc, 1U);
       });
    lc("e2c3b4_keep_fact_owns_fail",
       "the same over owns_range(p + 1, n): no keep fact (an owner may change its values): the overflow row of h0(q, n) + 1 fails",
       [=](Kit& k)
       {
           k.fail("overflow", keep(k, AtomKind::OwnsRange, false)->loc, 1U);
       });
    // int kern(int *a, int n) [declared only] requires(reads_range(a + 1, n) && forall lt100s(a, n)) ensures(reads_range(a + 1, n) && forall succ_le_s(a, n, result)); lt100s: a[i + 1] < 100; succ_le_s: a[i + 1] + 1 <= m
    // wf_method #4 at an offset: the (d) keep fact of `reads_range(a + 1, n)` over the slots [offset_of(a) + 1, offset_of(a) + 1 + n)
    const auto kern = [=](Kit& k, AtomKind kind) -> const Expr*
    {
        Function* f {k.fn("kern", k.i32, {{"a", PI(k)}, {"n", k.i32}})};
        const auto atom = [&]()
        {
            return k.b.range_atom(kind, fx(k, f, 0), fx(k, f, 1), 0, k.at(), N(k, "1"));
        };
        const auto inr = [&](const Expr* i, const Expr* n)
        {
            return k.land(k.ge_c(i, k.i32, "0"), k.lt(i, n));
        };
        const auto elem = [&](const Expr* a, const Expr* i)
        {
            return k.deref(k.b.elem_addr(a, k.add(i, N(k, "1")), k.at()));
        };
        const auto q = [&](int id, const char* name, const std::vector<const Expr*>& args,
                           const std::function<const Expr*(const Expr*, const std::vector<const Expr*>&)>& body)
        {
            const Expr* i {k.b.bound(id, k.i32.int_type, "i", k.at())};
            std::vector<const Expr*> a;
            for (size_t j {0U}; j < args.size(); ++j)
            {
                a.push_back(k.b.forall_arg(id, static_cast<int>(j), args[j]->type,
                                           args[j]->c_text.empty() ? "x" : args[j]->c_text, k.at()));
            }
            return k.b.forall(id, k.i32.int_type, body(i, a), args, std::string("forall(") + name + ")", name, k.at());
        };
        k.req(f, k.land(atom(), q(0, "lt100s", {fx(k, f, 0), fx(k, f, 1)},
                                  [&](const Expr* i, const std::vector<const Expr*>& x)
                                  {
                                      return k.lor(k.lnot(inr(i, x[1])), k.lt(elem(x[0], i), N(k, "100")));
                                  })));
        const Expr* sq {q(1, "succ_le_s", {fx(k, f, 0), fx(k, f, 1), k.R(f)},
                          [&](const Expr* i, const std::vector<const Expr*>& x)
                          {
                              return k.lor(k.lnot(inr(i, x[1])), k.le(k.add(elem(x[0], i), N(k, "1")), x[2]));
                          })};
        k.ens(f, k.land(atom(), sq));
        k.trusted(f);
        return sq;
    };
    lcv_b4(
        "e2c3b4_quant_keep_fact_ok",
        "kern at an offset: reads_range(a + 1, n) keeps a[i + 1], so a[i + 1] + 1 in the ensures cannot overflow (wf_method #4's keep fact over [offset_of(a) + 1, offset_of(a) + 1 + n))",
        [=](Kit& k)
        {
            kern(k, AtomKind::ReadsRange);
        });
    lc("e2c3b4_quant_keep_fact_owns_fail",
       "the same over owns_range(a + 1, n): no keep fact: the overflow row of a[i + 1] + 1 fails at the quantifier's site",
       [=](Kit& k)
       {
           k.fail_only("overflow", kern(k, AtomKind::OwnsRange)->loc, 2U, 1U);
       });
    // ======== instance 13 (C3 audit addendum): tests and mutations; prefix e2c3b5_ ========
    // ---- item 1: given_result_splits beside a range at an offset ----
    // int *mk(void) [declared only] ensures(owns(*result)); void g(int *p, int n) requires(1 <= n <= 100 && owns_range(p + 1, n)) ensures(owns_range(p + 1, n)) { int *x = mk(); *x = 5; <w>; check(*x == 5); }
    // `w`: 0 = p[1] = 6 (inside the range), 1 = p[0] = 6 (one below the range)
    const auto given_w = [=](Kit& k, int w, bool vac) -> SrcLoc
    {
        // given_result_splits' split of the given liveness against the liveness cell of the range's block (the offset names a slot of it, not another block)
        needs(k, "== lvloc(block_of(p_p__0))) { }", 1U);
        Function* mk {k.fn("mk", PI(k))};
        k.trusted(mk);
        k.ens(mk, k.b.atom(AtomKind::Owns, k.R(mk), 0, k.at()));
        k.done(mk);
        Function* g {k.fn("g", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        const auto range = [&]()
        {
            return k.b.range_atom(AtomKind::OwnsRange, fx(k, g, 0), fx(k, g, 1), 0, k.at(), N(k, "1"));
        };
        k.req(g, k.land(k.range(fx(k, g, 1), k.i32, "1", "100"), range()));
        k.ens(g, range());
        Var* x {g->new_local("x", PI(k), k.at())};
        std::vector<const Stmt*> st {k.decl(x, k.call(mk, {})), k.store(k.pn(x), N(k, "5"))};
        const Stmt* w_st {k.store(k.b.elem_addr(k.pn(g->param_var(0)), N(k, w == 0 ? "1" : "0"), k.at()), N(k, "6"))};
        st.push_back(w_st);
        if (w == 0)
        {
            st.push_back(k.chk(k.eq(k.deref(k.pn(x)), N(k, "5"))));
        }
        SrcLoc loc {w_st->loc};
        if (vac)
        {
            const Stmt* v {k.chk(k.no())};
            st.push_back(v);
            loc = v->loc;
        }
        g->body = k.blk(std::move(st));
        k.done(g);
        return loc;
    };
    lc("e2c3b5_given_result_write_ok",
       "g(p, n) requires owns_range(p + 1, n); x = mk() gives owns(*result): *x = 5, p[1] = 6, check(*x == 5): the split is by block, so the given cell is not p[1]; verifies",
       [=](Kit& k)
       {
           given_w(k, 0, false);
       });
    lc("e2c3b5_given_result_write_vacuity_fail",
       "the same with check(false) after it: it fails (the split's branches are not inconsistent)",
       [=](Kit& k)
       {
           k.fail("check", given_w(k, 0, true));
       });
    lc("e2c3b5_given_result_below_fail",
       "the same writing p[0] = 6 (one below owns_range(p + 1, n)) after *x = 5: the caller owns nothing at p[0] (x is not p: the given liveness is a different block): one permission at the store",
       [=](Kit& k)
       {
           k.fail("permission", given_w(k, 1, false));
       });

    // ---- items 2 and 3: a range over structures at an offset beside a reads cell, a second read range, an access, a cell and another call ----
    const auto zeros_unused = 0;
    static_cast<void>(zeros_unused);
    // the caller cs(struct P *q, int n) requires(6 <= n <= 100 && owns_range(q, n)) with the callee made by `mkc` (it gets P and, for the W cases, W too)
    const auto bat5 = [=](Kit& k, Function* f, int p, const Expr* idx)
    {
        return k.b.elem_addr(k.pn(f->param_var(p)), idx, k.at());
    };
    // struct P { int x; int y; }; struct W { struct P p; int z; }
    // kx(struct W *w, int *c, int n) requires(1 <= n <= 100 && reads_range(w + 2, n) && reads(*c)) ensures(same): the cell `c` may be a member of one of the range's elements
    const auto kx_cell = [=](Kit& k, int idx, const SrcLoc** unused) -> const Expr*
    {
        static_cast<void>(unused);
        StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
        StructType* W {k.strukt("W", {{"p", k.st(P)}, {"z", k.i32}})};
        Function* f {k.fn("kx", k.i32, {{"w", k.ptr(k.st(W))}, {"c", PI(k)}, {"n", k.i32}})};
        const auto range = [&]()
        {
            return k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 2), 0, k.at(), N(k, "2"));
        };
        const auto cell = [&]()
        {
            return k.b.atom(AtomKind::Reads, fx(k, f, 1), 1, k.at());
        };
        k.req(f, k.land(k.range(fx(k, f, 2), k.i32, "1", "100"), k.land(range(), cell())));
        k.ens(f, k.land(range(), cell()));
        f->body = k.blk({k.ret(N(k, "0"))});
        k.done(f);
        Function* c {k.fn("cs", k.vd, {{"q", k.ptr(k.st(W))}, {"n", k.i32}})};
        k.req(c, k.land(k.range(fx(k, c, 1), k.i32, "6", "100"),
                        k.b.range_atom(AtomKind::OwnsRange, fx(k, c, 0), fx(k, c, 1), 0, k.at())));
        const Expr* ce {k.call(f, {k.pn(c->param_var(0)),
                                   k.mem(k.mem(bat5(k, c, 0, N(k, std::to_string(idx).c_str())), 0), 0), N(k, "3")})};
        c->body = k.blkc({k.es(ce)});
        k.done(c);
        return ce;
    };
    lc("e2c3b5_x3b_cell_inside_ok",
       "kx(q, &q[3].p.x, 3) with reads_range(w + 2, n) over struct W and reads(*c): the cell is a leaf of q[3], inside q[2..5): the sum of the two read amounts at it (call_atoms part 5, range_covers_cell); verifies",
       [=](Kit& k)
       {
           kx_cell(k, 3, nullptr);
           // the sum term of the reads cell where it lies in the range at the offset (call_atoms part 5, range_covers_cell): the range's first slot is offset_of(w) + 2
           needs(
               k,
               "(offset_of(t__0) + t__2) <= offset_of(parent_of(block_of(parent_of(block_of(loc(member(loc(member(loc(block_of(v_q__0), offset_of(v_q__0) + 3)",
               2U);
       });
    lc("e2c3b5_x3b_cell_below_ok", "kx(q, &q[1].p.x, 3): the cell is a leaf of q[1], below q[2..5); verifies",
       [=](Kit& k)
       {
           kx_cell(k, 1, nullptr);
       });
    // kr(struct W *w, struct P *r, int n) requires(1 <= n <= 100 && reads_range(w + 2, n) && reads_range(r, 1)) ensures(same): the second read range over the member structure of an element
    const auto kx_range = [=](Kit& k, int idx) -> const Expr*
    {
        StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
        StructType* W {k.strukt("W", {{"p", k.st(P)}, {"z", k.i32}})};
        Function* f {k.fn("kr", k.i32, {{"w", k.ptr(k.st(W))}, {"r", k.ptr(k.st(P))}, {"n", k.i32}})};
        const auto range = [&]()
        {
            return k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 2), 0, k.at(), N(k, "2"));
        };
        const auto range2 = [&]()
        {
            return k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 1), N(k, "1"), 1, k.at());
        };
        k.req(f, k.land(k.range(fx(k, f, 2), k.i32, "1", "100"), k.land(range(), range2())));
        k.ens(f, k.land(range(), range2()));
        f->body = k.blk({k.ret(N(k, "0"))});
        k.done(f);
        Function* c {k.fn("cs", k.vd, {{"q", k.ptr(k.st(W))}, {"n", k.i32}})};
        k.req(c, k.land(k.range(fx(k, c, 1), k.i32, "6", "100"),
                        k.b.range_atom(AtomKind::OwnsRange, fx(k, c, 0), fx(k, c, 1), 0, k.at())));
        const Expr* ce {
            k.call(f, {k.pn(c->param_var(0)), k.mem(bat5(k, c, 0, N(k, std::to_string(idx).c_str())), 0), N(k, "3")})};
        c->body = k.blkc({k.es(ce)});
        k.done(c);
        return ce;
    };
    lc("e2c3b5_x3b_range_inside_ok",
       "kr(q, &q[3].p, 3) with reads_range(w + 2, n) over struct W and reads_range(r, 1) over struct P: the second range is the member structure of q[3], inside q[2..5): the sum at each of its leaves (the leaf amount of the marked rows, range_covers_cell); verifies",
       [=](Kit& k)
       {
           kx_range(k, 3);
           // the leaf amount of the marked rows (call_atoms 4b): the other range's amount where its leaves cover the slot, over [offset_of(w) + 2, ...)
           needs(
               k,
               "(offset_of(t__0) + t__2) <= offset_of(parent_of(block_of(parent_of(block_of(loc(member(loc(block_of(t__3), k), 0), 0)",
               2U);
       });
    lc("e2c3b5_x3b_range_below_ok", "kr(q, &q[1].p, 3): the second range is below q[2..5); verifies",
       [=](Kit& k)
       {
           kx_range(k, 1);
       });

    // ---- item 3: an access beside a call whose range is over structures at an offset ----
    // cs(struct P *q, int n) requires(6 <= n <= 100 && owns_range(q, n)) { int s = <expr>; }; fs(struct P *p, int k, int n) requires(0 <= k <= 100 && 1 <= n <= 100 && owns_range(p + k, n)) { return 0; }
    // gc(int *c) requires(owns(*c)) { return 0; }
    // `form`: 0 = fs(q, 2, 3) + q[IDX].x, 1 = fs(q, 2, 3) + gc(&q[IDX].x), 2 = fs(q, K1, 2) < fs(q, 2, 3)
    const auto sseq = [=](Kit& k, int form, int idx, int k1) -> const Expr*
    {
        StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
        const Type pt {k.st(P)};
        const auto mkfs = [&]()
        {
            Function* f {k.fn("fs", k.i32, {{"p", k.ptr(pt)}, {"k", k.i32}, {"n", k.i32}})};
            k.req(f, k.land(k.range(fx(k, f, 1), k.i32, "0", "100"),
                            k.land(k.range(fx(k, f, 2), k.i32, "1", "100"),
                                   k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 2), 0, k.at(),
                                                  fx(k, f, 1)))));
            f->body = k.blk({k.ret(N(k, "0"))});
            k.done(f);
            return f;
        };
        Function* fs {mkfs()};
        Function* gc {nullptr};
        if (form == 1)
        {
            gc = k.fn("gc", k.i32, {{"c", PI(k)}});
            k.req(gc, k.b.atom(AtomKind::Owns, fx(k, gc, 0), 0, k.at()));
            gc->body = k.blk({k.ret(N(k, "0"))});
            k.done(gc);
        }
        Function* c {k.fn("cs", k.vd, {{"q", k.ptr(pt)}, {"n", k.i32}})};
        k.req(c, k.land(k.range(fx(k, c, 1), k.i32, "6", "100"),
                        k.b.range_atom(AtomKind::OwnsRange, fx(k, c, 0), fx(k, c, 1), 0, k.at())));
        const auto q0 = [&]()
        {
            return k.pn(c->param_var(0));
        };
        const Expr* first {
            k.call(fs, {q0(), N(k, form == 2 ? std::to_string(k1).c_str() : "2"), N(k, form == 2 ? "2" : "3")})};
        const Expr* at {nullptr};
        const Expr* whole {nullptr};
        if (form == 0)
        {
            at = k.leaf(bat5(k, c, 0, N(k, std::to_string(idx).c_str())), 0);
            whole = k.lt(first, at);
        }
        else if (form == 1)
        {
            at = k.call(gc, {k.mem(bat5(k, c, 0, N(k, std::to_string(idx).c_str())), 0)});
            whole = k.lt(first, at);
        }
        else
        {
            at = k.call(fs, {q0(), N(k, "2"), N(k, "3")});
            whole = k.lt(first, at);
        }
        c->body = k.blkc({k.es(whole)});
        k.done(c);
        return at;
    };
    lc("e2c3b5_seq_struct_below_ok", "fs(q, 2, 3) < q[1].x: the callee holds q[2..5), q[1].x is below it; verifies",
       [=](Kit& k)
       {
           sseq(k, 0, 1, 0);
       });
    lc("e2c3b5_seq_struct_above_ok", "the same with q[5].x, just past the range; verifies",
       [=](Kit& k)
       {
           sseq(k, 0, 5, 0);
       });
    lc("e2c3b5_seq_struct_inside_fail",
       "the same with q[3].x, inside q[2..5): unsequenced at the read (cell_outside, the leaf branch)",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", sseq(k, 0, 3, 0)->loc, 2U, 0U);
       });
    lc("e2c3b5_seq_struct_first_fail",
       "the same with q[2].x, the first element of the callee's range: unsequenced at the read",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", sseq(k, 0, 2, 0)->loc, 2U, 0U);
       });
    lc("e2c3b5_seq_struct_cell_below_ok",
       "fs(q, 2, 3) < gc(&q[1].x): a second call whose cell is q[1].x, below q[2..5): atoms_disjoint of a range over structures and a plain cell (the mixed branch); verifies",
       [=](Kit& k)
       {
           sseq(k, 1, 1, 0);
       });
    lc("e2c3b5_seq_struct_cell_inside_fail",
       "the same with gc(&q[3].x), inside q[2..5): unsequenced at the second call (atoms_disjoint, the mixed branch)",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", sseq(k, 1, 3, 0)->loc, 2U, 0U);
       });
    lc("e2c3b5_seq_struct_two_calls_ok",
       "fs(q, 0, 2) < fs(q, 2, 3): the callees hold q[0..2) and q[2..5), no element in common (leaf_ranges_disjoint at the offsets); verifies",
       [=](Kit& k)
       {
           sseq(k, 2, 0, 0);
       });
    lc("e2c3b5_seq_struct_two_calls_fail",
       "fs(q, 1, 2) < fs(q, 2, 3): q[1..3) and q[2..5) share q[2]: unsequenced at a call",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", sseq(k, 2, 0, 1)->loc, 4U, 0U);
       });

    // ---- item 4: the kept-fraction caller at an offset (record 0060 item 6's listed shape; the one attempt) ----
    // int keep_slot(int *x) requires(reads(*x)) ensures(live(x)) {}; int pk(int *p, int *q, int n) requires(1 <= n <= 100 && reads_range(p + 2, n) && reads_range(q + 1, n)) ensures(the two atoms) {}
    // void f(int *p, int n) requires(<lo> < n <= 100 && reads_range(p + 1, n)) { keep_slot(&p[IDX]); pk(p, p, 2); }
    const auto kept = [=](Kit& k, int lo, int idx) -> const Expr*
    {
        Function* kf {k.fn("keep_slot", k.vd, {{"x", PI(k)}})};
        k.req(kf, k.b.atom(AtomKind::Reads, fx(k, kf, 0), 0, k.at()));
        k.ens(kf, k.b.atom(AtomKind::Live, fx(k, kf, 0), 1, k.at()));
        kf->body = k.blk({});
        k.done(kf);
        Function* g {k.fn("pk", k.i32, {{"p", PI(k)}, {"q", PI(k)}, {"n", k.i32}})};
        const auto ra = [&]()
        {
            return k.b.range_atom(AtomKind::ReadsRange, fx(k, g, 0), fx(k, g, 2), 0, k.at(), N(k, "2"));
        };
        const auto rb = [&]()
        {
            return k.b.range_atom(AtomKind::ReadsRange, fx(k, g, 1), fx(k, g, 2), 1, k.at(), N(k, "1"));
        };
        k.req(g, k.land(k.range(fx(k, g, 2), k.i32, "1", "100"), k.land(ra(), rb())));
        k.ens(g, k.land(ra(), rb()));
        g->body = k.blk({k.ret(N(k, "0"))});
        k.done(g);
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        k.req(f, k.land(k.range(fx(k, f, 1), k.i32, std::to_string(lo + 1).c_str(), "100"),
                        k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at(), N(k, "1"))));
        const Expr* c1 {k.call(kf, {k.b.elem_addr(k.pn(f->param_var(0)), N(k, std::to_string(idx).c_str()), k.at())})};
        const Expr* c2 {k.call(g, {k.pn(f->param_var(0)), k.pn(f->param_var(0)), N(k, "2")})};
        f->body = k.blk({k.es(c1), k.es(c2)});
        k.done(f);
        return c2;
    };
    lc("e2c3b5_kept_two_reads_meet_ok",
       "f(p, n) requires reads_range(p + 1, n) && 2 < n; keep_slot(&p[2]) leaves slot 2 a fraction; pk(p, p, 2) takes reads_range(p + 2, 2) and reads_range(p + 1, 2), which meet at slot 2: the ONE attempt at the kept-fraction program at an offset. It VERIFIES (the zero-offset pin rngc_reads_meet_kept, whose two ranges are identical, errors): the amounts are as the call chose them, so the program does not reach question 238's false alarm",
       [=](Kit& k)
       {
           kept(k, 2, 2);
           // the sum form of the marked rows between the two read ranges (call_atoms 4b, `loj`): the other range's amount where the slot is in [offset_of(base) + k, ...)
           needs(k, "((offset_of(t__4) + t__6) <= k)) && (k < ((offset_of(t__4) + t__6) + t__5))) ? t__8 : none", 2U);
       });
    lc("e2c3b5_kept_outside_ok",
       "the same with keep_slot(&p[4]) and 3 < n: slot 4 is in neither of pk's ranges (p[1..3) and p[2..4)); verifies",
       [=](Kit& k)
       {
           kept(k, 3, 4);
       });

    // ---- item 6: the wording of a call whose atom is over structures: an element atom says "the element", a range says "every element" ----
    // void set_at(struct P *p, int i) requires(0 <= i <= 99 && owns(p[i])) ensures(owns(p[i])) [declared only]; void set_r(struct P *p, int n) requires(1 <= n <= 100 && owns_range(p + 1, n)) ensures(same) [declared only]
    // user(struct P *q) requires(reads_range(q, 4)) ensures(same) { set_at(q, 3) | set_r(q, 3) }: the callee needs to own what the caller only reads: permission at the call, the message names the place and the member
    const auto msg_struct = [=](Kit& k, bool element) -> const Expr*
    {
        StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
        const Type pt {k.st(P)};
        Function* g {k.fn(element ? "set_at" : "set_r", k.vd, {{"p", k.ptr(pt)}, {element ? "i" : "n", k.i32}})};
        const auto atom = [&]()
        {
            if (element)
            {
                return k.b.text(k.b.range_atom(AtomKind::OwnsRange, fx(k, g, 0), N(k, "1"), 0, k.at(), fx(k, g, 1)),
                                "owns(p[i])");
            }
            return k.b.range_atom(AtomKind::OwnsRange, fx(k, g, 0), fx(k, g, 1), 0, k.at(), N(k, "1"));
        };
        k.req(g, k.land(element ? k.range(fx(k, g, 1), k.i32, "0", "99") : k.range(fx(k, g, 1), k.i32, "1", "100"),
                        atom()));
        k.ens(g, atom());
        k.trusted(g);
        k.done(g);
        Function* f {k.fn("user", k.vd, {{"q", k.ptr(pt)}})};
        const auto rr = [&]()
        {
            return k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), N(k, "4"), 0, k.at());
        };
        k.req(f, rr());
        k.ens(f, rr());
        const Expr* ce {k.call(g, {k.pn(f->param_var(0)), N(k, "3")})};
        f->body = k.blkc({k.es(ce)});
        k.done(f);
        return ce;
    };
    lc("e2c3b5_msg_struct_element_fail",
       "set_at(q, 3) with owns(p[i]) over struct P held as reads_range(q, 4): the message says the member of THE element: `q[3]` ... (the member `x` of the element)",
       [=](Kit& k)
       {
           k.fail_only("permission", msg_struct(k, true)->loc, 3U, 0U, "(the member `x` of the element)");
       });
    lc("e2c3b5_msg_struct_range_fail",
       "set_r(q, 3) with owns_range(p + 1, n) over struct P held as reads_range(q, 4): the range form's text is unchanged: (the member `x` of every element)",
       [=](Kit& k)
       {
           k.fail_only("permission", msg_struct(k, false)->loc, 3U, 0U, "(the member `x` of every element)");
       });
}

// ---- C4 (record 0065 item 10): the quantifier's pointer argument at an offset ----------------------------------------------------------------------------------------------------------
// `cerastes_forall(f, p + 1, n - 1)`: the read class's base is the ROOT `p` and the offset joins the index (`i = q - offset_of(p) - 1 - c`); two arguments over one root are tied by
// `q1 == offset_of(p) + ac1 + c1 + (q0 - offset_of(p) - ac0 - c0)`, each argument's offset in it.  The cases `e2c4_*`.
void define_e2c4_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.b.text(k.num(k.i32, v), v);
    };
    auto PI = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto RR = [=](Kit& k, Function* f, int p, int n)
    {
        return k.b.range_atom(AtomKind::ReadsRange, fx(k, f, p), fx(k, f, n), 0, k.at());
    };
    auto RO = [=](Kit& k, Function* f, int p, int n)
    {
        return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, p), fx(k, f, n), 0, k.at());
    };
    auto lcv = [](const char* name, const char* doc, const std::function<void(Kit&)>& build)
    {
        lc(name, doc, build);
        lc(std::string(name) + "_vacuity",
           "the same with check(false) after everything: it fails (the assumed facts are not inconsistent)",
           [build](Kit& k)
           {
               k.vac_tail = true;
               build(k);
               k.fail("check", k.vac_loc);
           });
    };
    auto mkq = [=](Kit& k, int id, const char* fname, const std::vector<const Expr*>& args,
                   const std::function<const Expr*(const Expr*, const std::vector<const Expr*>&)>& body)
    {
        const Expr* i {k.b.bound(id, k.i32.int_type, "i", k.at())};
        std::vector<const Expr*> a;
        for (size_t j {0U}; j < args.size(); ++j)
        {
            a.push_back(k.b.forall_arg(id, static_cast<int>(j), args[j]->type,
                                       args[j]->c_text.empty() ? "x" : args[j]->c_text, k.at()));
        }
        const Expr* b {body(i, a)};
        return k.b.forall(id, k.i32.int_type, b, args, std::string("forall(") + fname + ")", fname, k.at());
    };
    auto brd = [=](Kit& k, const Expr* p, const Expr* idx)
    {
        return k.deref(k.b.elem_addr(p, idx, k.at()));
    };
    auto in_range = [=](Kit& k, const Expr* i, const Expr* n)
    {
        return k.land(k.ge_c(i, k.i32, "0"), k.lt(i, n));
    };
    // `p + c` (the Add form) and `&p[c]` (the Subscript form) over `base`
    auto padd = [=](Kit& k, const Expr* base, const char* c)
    {
        const Expr* e {k.b.elem_addr(base, N(k, c), k.at(), ElemForm::Add)};
        return k.b.text(e, std::string(base->c_text.empty() ? "p" : base->c_text) + " + " + c);
    };
    // forall nonneg(arg, n): for every i, !(0 <= i && i < n) || arg[i] >= 0
    auto nonneg = [=](Kit& k, int id, const Expr* arg, const Expr* n)
    {
        return mkq(k, id, "nonneg", {arg, n},
                   [&](const Expr* i, const std::vector<const Expr*>& x)
                   {
                       return k.lor(k.lnot(in_range(k, i, x[1])), k.ge_c(brd(k, x[0], i), k.i32, "0"));
                   });
    };
    // forall gt_at(a, b, m): for every i, !(0 <= i && i < m) || a[i] > b[i]
    auto gt_at = [=](Kit& k, int id, const Expr* a, const Expr* b, const Expr* m)
    {
        return mkq(k, id, "gt_at", {a, b, m},
                   [&](const Expr* i, const std::vector<const Expr*>& x)
                   {
                       return k.lor(k.lnot(in_range(k, i, x[2])), k.gt(brd(k, x[0], i), brd(k, x[1], i)));
                   });
    };
    auto nm1 = [=](Kit& k, Function* f)
    {
        return k.sub(fx(k, f, 1), N(k, "1"));
    };
    auto rd = [=](Kit& k, Function* f, const char* i)
    {
        return k.deref(k.b.elem_addr(k.pn(f->param_var(0)), N(k, i), k.at()));
    };
    auto vac_fn = [=](Kit& k)
    {
        if (k.vac_tail)
        {
            Function* g {k.fn("vac", k.vd)};
            const Stmt* v {k.chk(k.no())};
            g->body = k.blk({v});
            k.done(g);
            k.vac_loc = v->loc;
        }
    };

    // ---- 1. a contract: the callee uses the fact at p + 1, and nothing below it ----
    // int use1(int *p, int n) requires(reads_range(p, n) && n >= 2 && [forall nonneg(p + 1, n - 1)]) ensures(reads_range(p, n) && result >= 0) { return p[IDX]; }
    const auto use1 = [=](Kit& k, bool with_fact, const char* idx) -> Function*
    {
        Function* f {k.fn("use1", k.i32, {{"p", PI(k)}, {"n", k.i32}})};
        k.req(f, k.land(RR(k, f, 0, 1), k.ge_c(fx(k, f, 1), k.i32, "2")));
        if (with_fact)
        {
            k.req(f, nonneg(k, 0, padd(k, fx(k, f, 0), "1"), nm1(k, f)));
        }
        k.ens(f, k.land(RR(k, f, 0, 1), k.ge_c(k.R(f), k.i32, "0")));
        const Stmt* r {k.ret(rd(k, f, idx))};
        f->body = k.blk({r});
        k.done(f);
        if (!with_fact || std::string(idx) == "0")
        {
            k.fail("postcondition", r->loc);
        }
        return f;
    };
    lcv("e2c4_contract_use",
        "requires(forall nonneg(p + 1, n - 1)): the callee's return of p[1] meets result >= 0 (the class is at the slots from offset_of(p) + 1)",
        [=](Kit& k)
        {
            use1(k, true, "1");
            vac_fn(k);
        });
    lc("e2c4_contract_below_fail",
       "the same returning p[0]: the fact says nothing of the element below the argument's offset (postcondition at the return)",
       [=](Kit& k)
       {
           use1(k, true, "0");
       });
    lc("e2c4_contract_nofact_fail",
       "the same returning p[1] without the quantified requires: postcondition at the return",
       [=](Kit& k)
       {
           use1(k, false, "1");
       });

    // ---- 2. a caller on a local array: the precondition row at the call ----
    // void c() { int a[4]; a[0] = -1; a[1] = 1; a[2] = [2|-1]; a[3] = 3; use1(&a[0], 4); }
    const auto caller1 = [=](Kit& k, bool bad) -> const Expr*
    {
        Function* callee {use1(k, true, "1")};
        Function* f {k.fn("c", k.vd)};
        Var* a {f->new_local("a", k.prog.array_of(k.i32, 4U), k.at())};
        f->mark_address_taken(a);
        std::vector<const Stmt*> st {k.decl(a, nullptr)};
        const char* vals[] {"-1", "1", bad ? "-1" : "2", "3"};
        for (int i {0}; i < 4; ++i)
        {
            st.push_back(k.store(k.b.elem_addr(k.addr(a), N(k, std::to_string(i).c_str()), k.at()), N(k, vals[i])));
        }
        const Expr* call {k.call(callee, {k.b.elem_addr(k.addr(a), N(k, "0"), k.at()), N(k, "4")})};
        st.push_back(k.es(call));
        if (k.vac_tail)
        {
            const Stmt* v {k.chk(k.no())};
            st.push_back(v);
            k.vac_loc = v->loc;
        }
        f->body = k.blkc(std::move(st));
        k.done(f);
        return call;
    };
    lcv("e2c4_caller_ok",
        "int a[4] = -1, 1, 2, 3; use1(&a[0], 4): a[0] is negative and the quantified requires holds, because it starts at a[1]",
        [=](Kit& k)
        {
            caller1(k, false);
        });
    lc("e2c4_caller_fail", "the same with a[2] == -1: the precondition row of the quantified clause fails at the call",
       [=](Kit& k)
       {
           k.fail_only("precondition", caller1(k, true)->loc, 2U, 1U);
       });

    // ---- 3. an ensures at an offset: a bodiless fill1 promises p[1..n) non-negative ----
    // void fill1(int *p, int n) [declared only] requires(owns_range(p, n) && n >= 2) ensures(owns_range(p, n) && forall nonneg(p + 1, n - 1)); caller: int a[4]; fill1(&a[0], 4); check(a[IDX] >= 0)
    const auto caller_fill1 = [=](Kit& k, const char* idx) -> const Stmt*
    {
        Function* fill {k.fn("fill1", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        k.req(fill, k.land(RO(k, fill, 0, 1), k.ge_c(fx(k, fill, 1), k.i32, "2")));
        k.ens(fill, k.land(RO(k, fill, 0, 1), nonneg(k, 0, padd(k, fx(k, fill, 0), "1"), nm1(k, fill))));
        k.trusted(fill);
        Function* f {k.fn("c", k.vd)};
        Var* a {f->new_local("a", k.prog.array_of(k.i32, 4U), k.at())};
        f->mark_address_taken(a);
        std::vector<const Stmt*> st {k.decl(a, nullptr)};
        for (int i {0}; i < 4; ++i)
        {
            st.push_back(k.store(k.b.elem_addr(k.addr(a), N(k, std::to_string(i).c_str()), k.at()), N(k, "-5")));
        }
        st.push_back(k.es(k.call(fill, {k.b.elem_addr(k.addr(a), N(k, "0"), k.at()), N(k, "4")})));
        const Stmt* c {k.chk(k.ge_c(k.deref(k.b.elem_addr(k.addr(a), N(k, idx), k.at())), k.i32, "0"))};
        st.push_back(c);
        if (k.vac_tail)
        {
            const Stmt* v {k.chk(k.no())};
            st.push_back(v);
            k.vac_loc = v->loc;
        }
        f->body = k.blkc(std::move(st));
        k.done(f);
        return c;
    };
    lcv("e2c4_ensures_fill",
        "a bodiless fill1(p, n) promises p[1..n) non-negative: the caller's check(a[1] >= 0) holds after the call",
        [=](Kit& k)
        {
            caller_fill1(k, "1");
        });
    lc("e2c4_ensures_fill_below_fail", "the same checking a[0] >= 0: the promise starts at a[1] (check)",
       [=](Kit& k)
       {
           k.fail("check", caller_fill1(k, "0")->loc);
       });

    // ---- 4. two pointer arguments over one root: the tie reads each argument's offset (S52 (e)) ----
    // int f(int *p, int n) requires(reads_range(p, n) && 4 <= n && forall gt_at(A0, A1, n - W)) ensures(reads_range(p, n) && result == CLAIM) { return LHS > RHS ? 1 : 0; }
    // `shape` 0: (p, p + 1), 1: (p + 1, p), 2: (p + 1, p + 2); the claim is true (1) or false (0)
    const auto two_args = [=](Kit& k, int shape, bool claim_one) -> const Stmt*
    {
        Function* f {k.fn("f", k.i32, {{"p", PI(k)}, {"n", k.i32}})};
        k.req(f, k.land(RR(k, f, 0, 1), k.ge_c(fx(k, f, 1), k.i32, "4")));
        const Expr* p0 {fx(k, f, 0)};
        const Expr* a0 {shape == 0 ? p0 : padd(k, p0, "1")};
        const Expr* a1 {shape == 0 ? padd(k, p0, "1") : (shape == 1 ? p0 : padd(k, p0, "2"))};
        k.req(f, gt_at(k, 0, a0, a1, k.sub(fx(k, f, 1), N(k, shape == 2 ? "2" : "1"))));
        k.ens(f, k.land(RR(k, f, 0, 1), k.eq(k.R(f), N(k, claim_one ? "1" : "0"))));
        // shape 0: p[i] > p[i + 1]: p[0] > p[2].  shape 1: p[i + 1] > p[i]: p[2] > p[0].  shape 2: p[i + 1] > p[i + 2]: p[1] > p[3].
        const Expr* lhs {shape == 0 ? rd(k, f, "0") : (shape == 1 ? rd(k, f, "2") : rd(k, f, "1"))};
        const Expr* rhs {shape == 0 ? rd(k, f, "2") : (shape == 1 ? rd(k, f, "0") : rd(k, f, "3"))};
        // the middle element is read too: the instance of the tie at (off + 1, off + 2) needs the slot's term (S52 (e): the spike's callee reads all three)
        Var* mid {k.local(f, "mid", k.i32)};
        const Stmt* r {k.ret(k.cond(k.gt(lhs, rhs), N(k, "1"), N(k, "0")))};
        f->body = k.blkc({k.decl(mid, rd(k, f, shape == 2 ? "2" : "1")), r});
        k.done(f);
        if (!claim_one)
        {
            k.fail("postcondition", r->loc);
        }
        return r;
    };
    const char* const shape_name[] {"p_p1", "p1_p", "p1_p2"};
    const char* const shape_doc[] {"forall gt_at(p, p + 1, n - 1) (p[i] > p[i + 1]): p[0] > p[2]",
                                   "forall gt_at(p + 1, p, n - 1) (p[i + 1] > p[i]): p[2] > p[0]",
                                   "forall gt_at(p + 1, p + 2, n - 2) (p[i + 1] > p[i + 2]): p[1] > p[3]"};
    for (int shape {0}; shape < 3; ++shape)
    {
        lcv((std::string("e2c4_two_args_") + shape_name[shape]).c_str(),
            (std::string(shape_doc[shape]) +
             ": the tie between the two classes reads each argument's offset, so the derived claim holds")
                .c_str(),
            [=](Kit& k)
            {
                two_args(k, shape, true);
                vac_fn(k);
            });
        lc(std::string("e2c4_two_args_") + shape_name[shape] + "_false_fail",
           std::string(shape_doc[shape]) +
               ": the false claim result == 0 (the twin that would verify if the classes were independent, or the tie dropped an offset): postcondition at the return",
           [=](Kit& k)
           {
               two_args(k, shape, false);
           });
    }

    // ---- 5. a `check`: the argument is a parameter at an offset, and a named local array at an offset ----
    // void f(int *p, int n) requires(reads_range(p, n) && n >= 2 && forall nonneg(p + [1|2], n - [1|2])) ensures(reads_range(p, n)) { check(forall nonneg(p + 1, n - 1)); }
    const auto check_param = [=](Kit& k, bool covered) -> const Stmt*
    {
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        k.req(f, k.land(RR(k, f, 0, 1), k.ge_c(fx(k, f, 1), k.i32, "2")));
        k.req(f, covered ? nonneg(k, 0, padd(k, fx(k, f, 0), "1"), nm1(k, f))
                         : nonneg(k, 0, padd(k, fx(k, f, 0), "2"), k.sub(fx(k, f, 1), N(k, "2"))));
        k.ens(f, RR(k, f, 0, 1));
        const Stmt* c {
            k.chk(nonneg(k, 1, padd(k, k.pn(f->param_var(0)), "1"), k.sub(k.pn(f->param_var(1)), N(k, "1"))))};
        std::vector<const Stmt*> st {c};
        f->body = k.blkc(std::move(st));
        k.done(f);
        return c;
    };
    lcv("e2c4_check_param",
        "check(forall nonneg(p + 1, n - 1)) with the same fact in the requires: the rows of the quantified read (null, liveness, the marked rows), then the fact",
        [=](Kit& k)
        {
            check_param(k, true);
            vac_fn(k);
        });
    lc("e2c4_check_param_short_fail", "the fact in the requires starts at p + 2: the check of p[1] fails (check)",
       [=](Kit& k)
       {
           k.fail("check", check_param(k, false)->loc);
       });
    // void f() { int a[4]; a[0] = -1; a[1] = 1; a[2] = [2|-1]; a[3] = 3; check(forall nonneg(a + 1, 3)); }
    const auto check_array = [=](Kit& k, bool bad, int base) -> const Stmt*
    {
        Function* f {k.fn("f", k.vd)};
        Var* a {f->new_local("a", k.prog.array_of(k.i32, 4U), k.at())};
        f->mark_address_taken(a);
        std::vector<const Stmt*> st {k.decl(a, nullptr)};
        const char* vals[] {"-1", "1", bad ? "-1" : "2", "3"};
        for (int i {0}; i < 4; ++i)
        {
            st.push_back(k.store(k.b.elem_addr(k.addr(a), N(k, std::to_string(i).c_str()), k.at()), N(k, vals[i])));
        }
        const Expr* arg {base == 0
                             ? k.b.elem_addr(k.addr(a), N(k, "0"), k.at())
                             : k.b.elem_addr(k.addr(a), N(k, std::to_string(base).c_str()), k.at(), ElemForm::Add)};
        const Stmt* c {k.chk(nonneg(k, 0, arg, N(k, base == 0 ? "4" : "3")))};
        st.push_back(c);
        if (k.vac_tail)
        {
            const Stmt* v {k.chk(k.no())};
            st.push_back(v);
            k.vac_loc = v->loc;
        }
        f->body = k.blkc(std::move(st));
        k.done(f);
        return c;
    };
    lcv("e2c4_check_array",
        "int a[4] = -1, 1, 2, 3; check(forall nonneg(a + 1, 3)): the class is at a[1..3], the bound and flag rows of a named array",
        [=](Kit& k)
        {
            check_array(k, false, 1);
        });
    lc("e2c4_check_array_bad_fail", "the same with a[2] == -1: the check fails",
       [=](Kit& k)
       {
           k.fail("check", check_array(k, true, 1)->loc);
       });
    lc("e2c4_check_array_zero_fail",
       "check(forall nonneg(&a[0], 4)) with a[0] == -1: the check fails (the zero offset, the root itself)",
       [=](Kit& k)
       {
           k.fail("check", check_array(k, false, 0)->loc);
       });
    // ---- 6. what stays refused (each with its home in the text) ----
    // `check(forall nonneg(ARG, n))` over a pointer parameter: the argument built by `mk`
    const auto rej_arg = [=](const char* name, const char* text, const std::function<const Expr*(Kit&, Function*)>& mk)
    {
        rc(name, text,
           [=](Kit& k)
           {
               Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
               k.req(f, k.land(RR(k, f, 0, 1), k.ge_c(fx(k, f, 1), k.i32, "2")));
               k.ens(f, RR(k, f, 0, 1));
               f->body = k.blkc({k.chk(nonneg(k, 0, mk(k, f), k.sub(fx(k, f, 1), N(k, "1"))))});
               k.done(f);
           });
    };
    rej_arg("e2c4_rej_sub_argument", "`p - c` as the pointer argument of a quantifier",
            [=](Kit& k, Function* f)
            {
                return k.b.elem_addr(k.pn(f->param_var(0)), N(k, "1"), k.at(), ElemForm::Sub);
            });
    rej_arg("e2c4_rej_variable_offset", "not written as an integer constant",
            [=](Kit& k, Function* f)
            {
                return k.b.elem_addr(k.pn(f->param_var(0)), k.pn(f->param_var(1)), k.at(), ElemForm::Add);
            });
    rej_arg("e2c4_rej_negative_offset", "at a negative constant offset",
            [=](Kit& k, Function* f)
            {
                return k.b.elem_addr(k.pn(f->param_var(0)), N(k, "-1"), k.at(), ElemForm::Add);
            });
    // a quantifier whose body reads a[0] (the bound variable does not index it) over `p + 1`
    rc("e2c4_rej_read_not_indexed", "a read the bound variable does not index",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, k.land(RR(k, f, 0, 1), k.ge_c(fx(k, f, 1), k.i32, "2")));
           k.req(f, mkq(k, 0, "ge_first", {padd(k, fx(k, f, 0), "1"), nm1(k, f)},
                        [&](const Expr* i, const std::vector<const Expr*>& x)
                        {
                            return k.lor(k.lnot(in_range(k, i, x[1])), k.ge(brd(k, x[0], i), brd(k, x[0], N(k, "0"))));
                        }));
           k.ens(f, RR(k, f, 0, 1));
           f->body = k.blk({});
           k.done(f);
       });
    // the root of an element address is a global array (a contract's base is a pointer parameter alone)
    rc("e2c4_rej_global_root", "pointer argument is not a pointer parameter",
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("g", k.prog.array_of(k.i32, 4U), k.at(), nullptr)};
           Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
           k.req(f,
                 nonneg(k, 0, k.b.elem_addr(k.b.global_addr(g, k.at()), N(k, "1"), k.at(), ElemForm::Add), N(k, "3")));
           f->body = k.blk({});
           k.done(f);
       });
}

// Record 0065 item 10 (Part C4, the application half): a `pure` application whose pointer argument is `p + c` or `&p[c]` (a constant `c`), in a contract of an ordinary function, a `check` and a loop invariant.
// The rows (the callee's interval, its null, liveness, marked and flag rows) read the ROOT at `offset_of(root) + c`; the framing reads the argument as it is.
void define_e2c4b_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.b.text(k.num(k.i32, v), v);
    };
    auto PI = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto pnx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.pn(f->param_var(i)), f->params[static_cast<size_t>(i)].name);
    };
    auto RR = [=](Kit& k, Function* f, int p, int n)
    {
        return k.b.range_atom(AtomKind::ReadsRange, fx(k, f, p), fx(k, f, n), 0, k.at());
    };
    auto lcv = [](const char* name, const char* doc, const std::function<void(Kit&)>& build)
    {
        lc(name, doc, build);
        lc(std::string(name) + "_vacuity",
           "the same with check(false) after everything: it fails (the assumed facts are not inconsistent)",
           [build](Kit& k)
           {
               k.vac_tail = true;
               build(k);
               k.fail("check", k.vac_loc);
           });
    };
    auto vac_fn = [=](Kit& k)
    {
        if (k.vac_tail)
        {
            Function* g {k.fn("vac", k.vd)};
            const Stmt* v {k.chk(k.no())};
            g->body = k.blk({v});
            k.done(g);
            k.vac_loc = v->loc;
        }
    };
    // `p + c` (the Add form) and `&p[c]` (the Subscript form) over `base`
    auto padd = [=](Kit& k, const Expr* base, const char* c, bool subscript = false)
    {
        const Expr* e {k.b.elem_addr(base, N(k, c), k.at(), subscript ? ElemForm::Subscript : ElemForm::Add)};
        return k.b.text(e, subscript ? std::string("&") + (base->c_text.empty() ? "p" : base->c_text) + "[" + c + "]"
                                     : std::string(base->c_text.empty() ? "p" : base->c_text) + " + " + c);
    };
    // pure int pick(int *a, int i) { return i; }            (reads nothing through `a`: audit round C-a, finding 1)
    // pure int hz(int *a, int n) requires(0 <= n && reads_range(a, n)) { return 0; }   (a read range, the value is a constant: the framing is all it tests)
    // pure int rd1(int *a, int n) requires(1 <= n && reads_range(a, n)) { return a[0]; }
    const auto pick_fn = [=](Kit& k) -> Function*
    {
        Function* h {k.fn("pick", k.i32, {{"a", PI(k)}, {"i", k.i32}})};
        h->pure = true;
        h->pure_body = fx(k, h, 1);
        k.done(h);
        return h;
    };
    const auto hz_fn = [=](Kit& k, bool reads0) -> Function*
    {
        Function* h {k.fn(reads0 ? "rd1" : "hz", k.i32, {{"a", PI(k)}, {"n", k.i32}})};
        h->pure = true;
        k.req(h, k.land(k.ge_c(fx(k, h, 1), k.i32, reads0 ? "1" : "0"), RR(k, h, 0, 1)));
        h->pure_body = reads0 ? k.deref(k.b.elem_addr(k.F(h, 0), N(k, "0"), k.at())) : N(k, "0");
        k.done(h);
        return h;
    };
    (void)hz_fn;

    // ---- 1. audit finding 1: a callee that reads nothing through its pointer argument ----
    // int f(int *p) requires(owns_range(p, 3) && pick(p + 1, 0) == 0) ensures(owns_range(p, 3) && result == 0) { return 0; }
    lcv("e2c4b_noread_requires_ok",
        "requires(owns_range(p, 3) && pick(p + 1, 0) == 0): a callee that ignores its pointer argument, applied at p + 1, is a value of the argument (the element address's own rows, no framing)",
        [=](Kit& k)
        {
            Function* h {pick_fn(k)};
            Function* f {k.fn("f", k.i32, {{"p", PI(k)}})};
            const Expr* ap {k.b.apply(h, {padd(k, fx(k, f, 0), "1"), N(k, "0")}, "pick(p + 1, 0)", k.at())};
            k.req(f,
                  k.land(k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "3"), 0, k.at()), k.eq(ap, N(k, "0"))));
            k.ens(f, k.land(k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "3"), 0, k.at()),
                            k.eq(k.R(f), N(k, "0"))));
            f->body = k.blk({k.ret(N(k, "0"))});
            k.done(f);
            vac_fn(k);
        });
    // void f(int *p) requires(owns_range(p, 3)) ensures(owns_range(p, 3)) { check(pick(p + 1, 0) == V); }   [the Subscript form for `sub`]
    const auto noread_check_p = [=](Kit& k, bool sub, const char* val) -> const Stmt*
    {
        Function* h {pick_fn(k)};
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
        k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "3"), 0, k.at()));
        k.ens(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "3"), 0, k.at()));
        const Expr* ap {k.b.apply(h, {padd(k, pnx(k, f, 0), "1", sub), N(k, "0")},
                                  sub ? "pick(&p[1], 0)" : "pick(p + 1, 0)", k.at())};
        const Stmt* c {k.chk(k.eq(ap, N(k, val)))};
        f->body = k.blkc({c});
        k.done(f);
        return c;
    };
    lcv("e2c4b_noread_check_param",
        "check(pick(p + 1, 0) == 0) over a pointer parameter: verifies (the argument's rows, then the fact)",
        [=](Kit& k)
        {
            noread_check_p(k, false, "0");
            vac_fn(k);
        });
    lc("e2c4b_noread_check_param_wrong_fail", "check(pick(p + 1, 0) == 1): the check fails",
       [=](Kit& k)
       {
           k.fail("check", noread_check_p(k, false, "1")->loc);
       });
    lc("e2c4b_noread_check_param_subscript", "check(pick(&p[1], 0) == 0): the Subscript spelling of the same argument",
       [=](Kit& k)
       {
           noread_check_p(k, true, "0");
       });
    // void f(int *p) requires(owns_range(p, 3)) ensures(...) { check(pick(p + 5, 0) == 0); }: the address is formed beyond one past the end
    lc("e2c4b_noread_check_out_of_bounds_fail",
       "check(pick(p + 5, 0) == 0) over owns_range(p, 3): the address is formed outside the object (out-of-bounds at the argument)",
       [=](Kit& k)
       {
           Function* h {pick_fn(k)};
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "3"), 0, k.at()));
           k.ens(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "3"), 0, k.at()));
           const Expr* pa {padd(k, pnx(k, f, 0), "5")};
           const Expr* ap {k.b.apply(h, {pa, N(k, "0")}, "pick(p + 5, 0)", k.at())};
           f->body = k.blkc({k.chk(k.eq(ap, N(k, "0")))});
           k.done(f);
           k.fail("out-of-bounds", pa->loc);
       });
    // ---- 2. a callee that reads through its pointer argument: the interval is [offset_of(p) + c, + n) ----
    auto sub1 = [=](Kit& k, const Expr* x, const char* c)
    {
        return k.sub(x, N(k, c));
    };
    // void f(int *p, int n) requires(1 <= n <= 100 && reads_range(p, n) [&& hz(p + 1, A) == 0]) ensures(reads_range(p, n) [&& hz(p + 1, A) == 0]) {}
    // `where` 0: the requires, 1: the ensures; `count`: A is n - 1 (inside the held [off, off + n)) or n (one past it)
    const auto hz_contract = [=](Kit& k, int where, bool beyond) -> const Expr*
    {
        Function* h {hz_fn(k, false)};
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        const Expr* ap {k.b.apply(h, {padd(k, fx(k, f, 0), "1"), beyond ? fx(k, f, 1) : sub1(k, fx(k, f, 1), "1")},
                                  "hz(p + 1, n)", k.at())};
        const Expr* pre {k.land(k.range(fx(k, f, 1), k.i32, "1", "100"), RR(k, f, 0, 1))};
        k.req(f, where == 0 ? k.land(pre, k.eq(ap, N(k, "0"))) : pre);
        k.ens(f, where == 1 ? k.land(RR(k, f, 0, 1), k.eq(ap, N(k, "0"))) : RR(k, f, 0, 1));
        f->body = k.blk({});
        k.done(f);
        return ap;
    };
    lcv("e2c4b_req_apply_ok",
        "requires(reads_range(p, n) && hz(p + 1, n - 1) == 0): the callee's interval [p + 1, p + n) is inside the held [p, p + n) (apply_frame over the argument p + 1)",
        [=](Kit& k)
        {
            hz_contract(k, 0, false);
            vac_fn(k);
        });
    lc("e2c4b_req_apply_beyond_fail",
       "the same with hz(p + 1, n): the callee's interval ends one past the held range: permission, once (a frame that dropped the offset would verify it)",
       [=](Kit& k)
       {
           k.fail("permission", hz_contract(k, 0, true)->loc);
       });
    lcv("e2c4b_ens_apply_ok",
        "ensures(reads_range(p, n) && hz(p + 1, n - 1) == 0): the post-state's application is framed by the post-state's held range",
        [=](Kit& k)
        {
            hz_contract(k, 1, false);
            vac_fn(k);
        });
    lc("e2c4b_ens_apply_beyond_fail", "the same with hz(p + 1, n) in the ensures: permission, once",
       [=](Kit& k)
       {
           k.fail("permission", hz_contract(k, 1, true)->loc);
       });
    // int f(int *p, int n) requires(2 <= n <= 100 && reads_range(p, n)) ensures(reads_range(p, n) && result == rd1(p + 1, 1)) { return p[IDX]; }
    const auto rd1_value = [=](Kit& k, const char* idx) -> const Stmt*
    {
        Function* h {hz_fn(k, true)};
        Function* f {k.fn("f", k.i32, {{"p", PI(k)}, {"n", k.i32}})};
        k.req(f, k.land(k.range(fx(k, f, 1), k.i32, "2", "100"), RR(k, f, 0, 1)));
        const Expr* ap {k.b.apply(h, {padd(k, fx(k, f, 0), "1"), N(k, "1")}, "rd1(p + 1, 1)", k.at())};
        k.ens(f, k.land(RR(k, f, 0, 1), k.eq(k.R(f), ap)));
        const Stmt* r {k.ret(k.deref(k.b.elem_addr(k.pn(f->param_var(0)), N(k, idx), k.at())))};
        f->body = k.blk({r});
        k.done(f);
        if (std::string(idx) != "1")
        {
            k.fail("postcondition", r->loc);
        }
        return r;
    };
    lcv("e2c4b_ens_value_ok",
        "ensures(result == rd1(p + 1, 1)) returning p[1]: the application's value is the element at the argument",
        [=](Kit& k)
        {
            rd1_value(k, "1");
            vac_fn(k);
        });
    lc("e2c4b_ens_value_wrong_fail",
       "the same returning p[0]: postcondition at the return (the value of the application is p[1], not p[0])",
       [=](Kit& k)
       {
           rd1_value(k, "0");
       });
    // ---- 3. a `check` over a pointer parameter ----
    // void f(int *p, int n) requires(1 <= n <= 100 && reads_range(p, n)) ensures(reads_range(p, n)) { check(hz(p + 1, A) == 0); }
    const auto hz_check = [=](Kit& k, bool beyond, bool sub) -> const Expr*
    {
        Function* h {hz_fn(k, false)};
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        k.req(f, k.land(k.range(fx(k, f, 1), k.i32, "1", "100"), RR(k, f, 0, 1)));
        k.ens(f, RR(k, f, 0, 1));
        const Expr* ap {k.b.apply(h,
                                  {padd(k, pnx(k, f, 0), "1", sub), beyond ? pnx(k, f, 1) : sub1(k, pnx(k, f, 1), "1")},
                                  sub ? "hz(&p[1], n)" : "hz(p + 1, n)", k.at())};
        f->body = k.blkc({k.chk(k.eq(ap, N(k, "0")))});
        k.done(f);
        return ap;
    };
    lcv("e2c4b_check_apply_param",
        "check(hz(p + 1, n - 1) == 0) under reads_range(p, n): the marked rows read [p + 1, p + n), held",
        [=](Kit& k)
        {
            hz_check(k, false, false);
            vac_fn(k);
        });
    lc("e2c4b_check_apply_param_subscript", "the same spelled hz(&p[1], n - 1)",
       [=](Kit& k)
       {
           hz_check(k, false, true);
       });
    lc("e2c4b_check_apply_param_beyond_fail",
       "check(hz(p + 1, n) == 0) under reads_range(p, n): the callee's interval ends one past the held range: the precondition's range line (the block's length is not given), and permission (the marked row; a row that dropped the offset would verify)",
       [=](Kit& k)
       {
           const Expr* ap {hz_check(k, true, false)};
           k.fail_only("precondition", ap->loc, 5U, 3U);
           k.fail_only("permission", ap->loc, 2U, 0U);
       });
    // ---- 4. a `check` over a named local array, and a global array ----
    // void f() { int a[3] = {1, 2, 3}; check(rd1(a + C, N) == V); }
    const auto rd1_array = [=](Kit& k, const char* off, const char* cnt, const char* val,
                               bool sub) -> std::pair<const Expr*, const Stmt*>
    {
        Function* h {hz_fn(k, true)};
        Function* f {k.fn("f", k.vd)};
        Var* a {f->new_local("a", k.prog.array_of(k.i32, 3U), k.at())};
        f->mark_address_taken(a);
        std::vector<const Stmt*> st {k.decl(a, nullptr)};
        const char* vals[] {"1", "2", "3"};
        for (int i {0}; i < 3; ++i)
        {
            st.push_back(k.store(k.b.elem_addr(k.addr(a), N(k, std::to_string(i).c_str()), k.at()), N(k, vals[i])));
        }
        const Expr* arg {k.b.elem_addr(k.addr(a), N(k, off), k.at(), sub ? ElemForm::Subscript : ElemForm::Add)};
        const Expr* ap {k.b.apply(h, {arg, N(k, cnt)}, "rd1(a + 1, 1)", k.at())};
        const Stmt* c {k.chk(k.eq(ap, N(k, val)))};
        st.push_back(c);
        f->body = k.blkc(std::move(st));
        k.done(f);
        return {ap, c};
    };
    lc("e2c4b_check_array_ok", "int a[3] = 1, 2, 3; check(rd1(a + 1, 1) == 2): the callee reads a[1]",
       [=](Kit& k)
       {
           rd1_array(k, "1", "1", "2", false);
       });
    lc("e2c4b_check_array_subscript_ok", "the same spelled rd1(&a[1], 1)",
       [=](Kit& k)
       {
           rd1_array(k, "1", "1", "2", true);
       });
    lc("e2c4b_check_array_value_fail",
       "check(rd1(a + 1, 1) == 1): a[1] is 2, a[0] is 1: the check fails (the value is read at the argument)",
       [=](Kit& k)
       {
           k.fail("check", rd1_array(k, "1", "1", "1", false).second->loc);
       });
    lc("e2c4b_check_array_beyond_fail",
       "check(rd1(a + 2, 2) == 0) over int a[3]: the callee's range [a + 2, a + 4) is past the array: the precondition's range line fails (a failed row is assumed, so the rows over the interval, which would be out-of-bounds, hold)",
       [=](Kit& k)
       {
           k.fail_only("precondition", rd1_array(k, "2", "2", "0", false).first->loc, 5U, 3U);
       });
    // ---- 5. a loop invariant ----
    // void f(int *p, int n) requires(1 <= n <= 100 && reads_range(p, n)) ensures(reads_range(p, n)) { int i = 0; while (i < n) invariant(0 <= i <= n && hz(p + 1, A) == 0) decreases(n - i) { i++; } }
    const auto hz_inv = [=](Kit& k, bool beyond) -> const Expr*
    {
        Function* h {hz_fn(k, false)};
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        k.req(f, k.land(k.range(fx(k, f, 1), k.i32, "1", "100"), RR(k, f, 0, 1)));
        k.ens(f, RR(k, f, 0, 1));
        const Expr* ap {k.b.apply(h, {padd(k, pnx(k, f, 0), "1"), beyond ? pnx(k, f, 1) : sub1(k, pnx(k, f, 1), "1")},
                                  "hz(p + 1, n)", k.at())};
        Var* i {k.local(f, "i", k.i32)};
        const Expr* n {pnx(k, f, 1)};
        const Expr* ib {k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), n))};
        const Stmt* lp {k.whl(k.lt(k.v(i), pnx(k, f, 1)), {k.cl(ib), k.cl(k.eq(ap, N(k, "0")))},
                              {k.cl(k.sub(pnx(k, f, 1), k.v(i)))}, k.blkc({k.incS(i)}))};
        f->body = k.blkc({k.decl(i, N(k, "0")), lp});
        k.done(f);
        return ap;
    };
    lc("e2c4b_inv_apply_param_ok",
       "invariant hz(p + 1, n - 1) == 0 under reads_range(p, n): the loop's range place frames the application's interval [p + 1, p + n)",
       [=](Kit& k)
       {
           hz_inv(k, false);
       });
    lc("e2c4b_inv_apply_param_beyond_fail",
       "the same invariant with hz(p + 1, n): the interval ends one past the loop's range: the framing of the application (permission)",
       [=](Kit& k)
       {
           const Expr* ap {hz_inv(k, true)};
           k.fail_only("permission", ap->loc, 2U, 0U);
       });
    // void f() { int a[3] = {1, 2, 3}; int i = 0; while (i < 2) invariant(0 <= i <= 2 && rd1(a + 1, 1) == V) decreases(2 - i) { i++; } }
    const auto rd1_inv_array = [=](Kit& k, const char* val) -> SrcLoc
    {
        Function* h {hz_fn(k, true)};
        Function* f {k.fn("f", k.vd)};
        Var* a {f->new_local("a", k.prog.array_of(k.i32, 3U), k.at())};
        f->mark_address_taken(a);
        std::vector<const Stmt*> st {k.decl(a, nullptr)};
        const char* vals[] {"1", "2", "3"};
        for (int j {0}; j < 3; ++j)
        {
            st.push_back(k.store(k.b.elem_addr(k.addr(a), N(k, std::to_string(j).c_str()), k.at()), N(k, vals[j])));
        }
        Var* i {k.local(f, "i", k.i32)};
        st.push_back(k.decl(i, N(k, "0")));
        const Expr* arg {k.b.elem_addr(k.addr(a), N(k, "1"), k.at(), ElemForm::Add)};
        const Expr* ap {k.b.apply(h, {arg, N(k, "1")}, "rd1(a + 1, 1)", k.at())};
        const Clause fact {k.cl(k.eq(ap, N(k, val)))};
        const Stmt* lp {k.whl(k.lt(k.v(i), N(k, "2")), {k.cl(k.range(k.v(i), k.i32, "0", "2")), fact},
                              {k.cl(k.sub(N(k, "2"), k.v(i)))}, k.blkc({k.incS(i)}))};
        st.push_back(lp);
        f->body = k.blkc(std::move(st));
        k.done(f);
        return fact.loc;
    };
    lc("e2c4b_inv_array_ok",
       "int a[3] = 1, 2, 3; a loop whose invariant has rd1(a + 1, 1) == 2: the array is a place of the loop and the callee reads a[1]",
       [=](Kit& k)
       {
           rd1_inv_array(k, "2");
       });
    lc("e2c4b_inv_array_value_fail", "the same invariant with == 1 (a[0], not a[1]): invariant-entry",
       [=](Kit& k)
       {
           k.fail("invariant-entry", rd1_inv_array(k, "1"));
       });
    // int a[3]; a[0] = 1; a[1] = 2; (a[2] is not given a value) int i = 0; while (i < 2) invariant(0 <= i <= 2 && rd1(a + 2, 1) == 0) decreases(2 - i) { i++; }
    lc("e2c4b_inv_array_uninit_fail",
       "an invariant rd1(a + 2, 1) == 0 over an array whose a[2] was never given a value: the flag row at the offset fails (uninitialized; the rows read the root at the offset, a row that dropped it would read a[0] and verify)",
       [=](Kit& k)
       {
           Function* h {hz_fn(k, true)};
           Function* f {k.fn("f", k.vd)};
           Var* a {f->new_local("a", k.prog.array_of(k.i32, 3U), k.at())};
           f->mark_address_taken(a);
           std::vector<const Stmt*> st {k.decl(a, nullptr)};
           for (int j {0}; j < 2; ++j)
           {
               st.push_back(k.store(k.b.elem_addr(k.addr(a), N(k, std::to_string(j).c_str()), k.at()), N(k, "1")));
           }
           Var* i {k.local(f, "i", k.i32)};
           st.push_back(k.decl(i, N(k, "0")));
           const Expr* arg {k.b.elem_addr(k.addr(a), N(k, "2"), k.at(), ElemForm::Add)};
           const Expr* ap {k.b.apply(h, {arg, N(k, "1")}, "rd1(a + 2, 1)", k.at())};
           const Stmt* lp {k.whl(k.lt(k.v(i), N(k, "2")),
                                 {k.cl(k.range(k.v(i), k.i32, "0", "2")), k.cl(k.eq(ap, N(k, "0")))},
                                 {k.cl(k.sub(N(k, "2"), k.v(i)))}, k.blkc({k.incS(i)}))};
           st.push_back(lp);
           f->body = k.blkc(std::move(st));
           k.done(f);
           k.fail_only("uninitialized", ap->loc, 2U, 0U);
       });
    // a bodiless callee whose ensures applies a `pure` function at an offset, and its caller (the staged tail_sum):
    // int tail(int *a, int n) [declared only] requires(2 <= n && reads_range(a, n)) ensures(reads_range(a, n) && result == rd1(a + 1, 1));
    // void c() { int a[3] = {1, 2, 3}; int t = tail(&a[0], 2); check(t == rd1(a + OFF, 1)); }
    const auto tail_caller = [=](Kit& k, const char* off) -> const Stmt*
    {
        Function* h {hz_fn(k, true)};
        Function* tl {k.fn("tail", k.i32, {{"a", PI(k)}, {"n", k.i32}})};
        k.req(tl, k.land(k.ge_c(fx(k, tl, 1), k.i32, "2"), RR(k, tl, 0, 1)));
        const Expr* ap {k.b.apply(h, {padd(k, fx(k, tl, 0), "1"), N(k, "1")}, "rd1(a + 1, 1)", k.at())};
        k.ens(tl, k.land(RR(k, tl, 0, 1), k.eq(k.R(tl), ap)));
        k.trusted(tl);
        Function* f {k.fn("c", k.vd)};
        Var* a {f->new_local("a", k.prog.array_of(k.i32, 3U), k.at())};
        f->mark_address_taken(a);
        std::vector<const Stmt*> st {k.decl(a, nullptr)};
        const char* vals[] {"1", "2", "3"};
        for (int j {0}; j < 3; ++j)
        {
            st.push_back(k.store(k.b.elem_addr(k.addr(a), N(k, std::to_string(j).c_str()), k.at()), N(k, vals[j])));
        }
        Var* tv {k.local(f, "t", k.i32)};
        st.push_back(k.decl(tv, k.call(tl, {k.b.elem_addr(k.addr(a), N(k, "0"), k.at()), N(k, "2")})));
        const Expr* arg {k.b.elem_addr(k.addr(a), N(k, off), k.at(), ElemForm::Add)};
        const Expr* ap2 {k.b.apply(h, {arg, N(k, "1")}, "rd1(a + OFF, 1)", k.at())};
        const Stmt* c {k.chk(k.eq(k.v(tv), ap2))};
        st.push_back(c);
        if (k.vac_tail)
        {
            const Stmt* v {k.chk(k.no())};
            st.push_back(v);
            k.vac_loc = v->loc;
        }
        f->body = k.blkc(std::move(st));
        k.done(f);
        return c;
    };
    lcv("e2c4b_tail_caller_ok",
        "a bodiless tail(a, n) ensures result == rd1(a + 1, 1); the caller's check(t == rd1(a + 1, 1)) holds (the application of the ensures at the caller's argument, a[1])",
        [=](Kit& k)
        {
            tail_caller(k, "1");
        });
    lc("e2c4b_tail_caller_wrong_fail", "the same checking t == rd1(a + 0, 1) (a[0] = 1, t = a[1] = 2): the check fails",
       [=](Kit& k)
       {
           k.fail("check", tail_caller(k, "0")->loc);
       });
    // ---- 6. a global array in a `check` and a loop invariant (question 510) ----
    // static int g[4] = {-1, 2, 3, 4}; int main() { check(rd1(g + 1, 1) == V); return 0; }
    const auto rd1_global = [=](Kit& k, const char* val, bool inv) -> SrcLoc
    {
        Global* g {k.prog.add_global("g", k.prog.array_of(k.i32, 4U), k.at(), nullptr)};
        const char* vals[] {"-1", "2", "3", "4"};
        for (const char* v : vals)
        {
            GlobalLeaf l;
            l.kind = GlobalInit::Value;
            l.value = v;
            l.init = k.num(k.i32, v);
            g->elems.push_back(l);
        }
        g->rest = ArrayRest::Zero;
        Function* h {hz_fn(k, true)};
        Function* m {k.fn("main", k.i32)};
        const Expr* arg {k.b.elem_addr(k.b.global_addr(g, k.at()), N(k, "1"), k.at(), ElemForm::Add)};
        const Expr* ap {k.b.apply(h, {arg, N(k, "1")}, "rd1(g + 1, 1)", k.at())};
        SrcLoc at;
        if (inv)
        {
            Var* i {k.local(m, "i", k.i32)};
            const Clause fact {k.cl(k.eq(ap, N(k, val)))};
            const Stmt* lp {k.whl(k.lt(k.v(i), N(k, "2")), {k.cl(k.range(k.v(i), k.i32, "0", "2")), fact},
                                  {k.cl(k.sub(N(k, "2"), k.v(i)))}, k.blkc({k.incS(i)}))};
            m->body = k.blkc({k.decl(i, N(k, "0")), lp, k.ret(N(k, "0"))});
            at = fact.loc;
        }
        else
        {
            const Stmt* c {k.chk(k.eq(ap, N(k, val)))};
            m->body = k.blkc({c, k.ret(N(k, "0"))});
            at = c->loc;
        }
        k.done(m);
        k.prog.set_entry(m);
        return at;
    };
    lc("e2c4b_check_global_ok", "static int g[4] = -1, 2, 3, 4; check(rd1(g + 1, 1) == 2) in main",
       [=](Kit& k)
       {
           rd1_global(k, "2", false);
       });
    lc("e2c4b_check_global_value_fail", "the same with == -1 (g[0]): the check fails (the application reads g[1])",
       [=](Kit& k)
       {
           k.fail("check", rd1_global(k, "-1", false));
       });
    lc("e2c4b_inv_global_ok", "the same fact as the invariant of a loop in main",
       [=](Kit& k)
       {
           rd1_global(k, "2", true);
       });
    lc("e2c4b_inv_global_value_fail", "the invariant with == -1: invariant-entry",
       [=](Kit& k)
       {
           k.fail("invariant-entry", rd1_global(k, "-1", true));
       });
    // ---- 7. R3, quantified clauses of the callee, loop-invariant quantifier at an offset, and what stays refused ----
    const auto mkq = [=](Kit& k, int id, const char* fname, const std::vector<const Expr*>& args,
                         const std::function<const Expr*(const Expr*, const std::vector<const Expr*>&)>& body)
    {
        const Expr* i {k.b.bound(id, k.i32.int_type, "i", k.at())};
        std::vector<const Expr*> a;
        for (size_t j {0U}; j < args.size(); ++j)
        {
            a.push_back(k.b.forall_arg(id, static_cast<int>(j), args[j]->type,
                                       args[j]->c_text.empty() ? "x" : args[j]->c_text, k.at()));
        }
        const Expr* b {body(i, a)};
        return k.b.forall(id, k.i32.int_type, b, args, std::string("forall(") + fname + ")", fname, k.at());
    };
    const auto in_rng = [=](Kit& k, const Expr* i, const Expr* n)
    {
        return k.land(k.ge_c(i, k.i32, "0"), k.lt(i, n));
    };
    // forall nonneg(a, n): for every i, !(0 <= i && i < n) || a[i] >= 0
    const auto nonneg = [=](Kit& k, int id, const Expr* arg, const Expr* n)
    {
        return mkq(k, id, "nonneg", {arg, n},
                   [&](const Expr* i, const std::vector<const Expr*>& x)
                   {
                       return k.lor(k.lnot(in_rng(k, i, x[1])),
                                    k.ge_c(k.deref(k.b.elem_addr(x[0], i, k.at())), k.i32, "0"));
                   });
    };
    // R3: int f(int *p, int *q, int n) requires(reads_range(q, 1) && p == q + 1 && reads_range(p, n) && 3 <= n <= 100 && forall lt100(p, n) && *(p [-|+] 1) + 1 > -2147483647) ensures(reads_range(q, 1) && reads_range(p, n)) {}
    // p[-1] is q[0], which the quantifier over p[0..n) says nothing of (the overflow row of `+ 1`); p[1] is under it
    const auto r3 = [=](Kit& k, bool below) -> const Expr*
    {
        Function* f {k.fn("f", k.i32, {{"p", PI(k)}, {"q", PI(k)}, {"n", k.i32}})};
        const Expr* lt100 {mkq(k, 0, "lt100", {fx(k, f, 0), fx(k, f, 2)},
                               [&](const Expr* i, const std::vector<const Expr*>& x)
                               {
                                   return k.lor(k.lnot(in_rng(k, i, x[1])),
                                                k.lt(k.deref(k.b.elem_addr(x[0], i, k.at())), N(k, "100")));
                               })};
        const Expr* rd {k.deref(k.b.elem_addr(fx(k, f, 0), N(k, "1"), k.at(), below ? ElemForm::Sub : ElemForm::Add))};
        const Expr* sum {k.add(rd, N(k, "1"))};
        // the atoms are made in the order they are written (the permission atoms of a clause are numbered in order)
        const Expr* a_q {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 1), N(k, "1"), 0, k.at())};
        const Expr* pq_eq {k.eq(fx(k, f, 0), padd(k, fx(k, f, 1), "1"))};
        const Expr* a_p {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 2), 1, k.at())};
        k.req(f, k.land(a_q, k.land(pq_eq, k.land(a_p, k.land(k.range(fx(k, f, 2), k.i32, "3", "100"),
                                                              k.land(lt100, k.gt(sum, N(k, "-2147483647"))))))));
        const Expr* e_q {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 1), N(k, "1"), 0, k.at())};
        const Expr* e_p {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 2), 1, k.at())};
        k.ens(f, k.land(e_q, e_p));
        f->body = k.blk({k.ret(N(k, "0"))});
        k.done(f);
        return sum;
    };
    lcv("e2c4b_r3_above_ok",
        "forall lt100(p, n) beside *(p + 1) + 1: p[1] is under the quantifier, so `+ 1` does not overflow",
        [=](Kit& k)
        {
            r3(k, false);
            vac_fn(k);
        });
    lc("e2c4b_r3_below_overflow_fail",
       "forall lt100(p, n) beside *(p - 1) + 1: p[-1] is q[0], not under the quantifier: the overflow row of `+ 1` fails (the quantifier's ghost tie reads the Sub slot, not the Add one)",
       [=](Kit& k)
       {
           k.fail("overflow", r3(k, true)->loc);
       });
    // a callee with a quantified clause: pure int fnn(int *a, int n) requires(1 <= n && reads_range(a, n) && forall nonneg(a, n)) { return a[0]; }
    // void f(int *p, int n) requires(2 <= n <= 100 && reads_range(p, n) [&& forall nonneg(p + 1, n - 1)]) ensures(reads_range(p, n)) { check(fnn(p + 1, n - 1) >= 0); }
    const auto fnn_check = [=](Kit& k, bool with_fact) -> const Expr*
    {
        Function* h {k.fn("fnn", k.i32, {{"a", PI(k)}, {"n", k.i32}})};
        h->pure = true;
        k.req(h,
              k.land(k.ge_c(fx(k, h, 1), k.i32, "1"), k.land(RR(k, h, 0, 1), nonneg(k, 0, fx(k, h, 0), fx(k, h, 1)))));
        h->pure_body = k.deref(k.b.elem_addr(k.F(h, 0), N(k, "0"), k.at()));
        k.done(h);
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        const Expr* pre {k.land(k.range(fx(k, f, 1), k.i32, "2", "100"), RR(k, f, 0, 1))};
        k.req(f, with_fact ? k.land(pre, nonneg(k, 1, padd(k, fx(k, f, 0), "1"), sub1(k, fx(k, f, 1), "1"))) : pre);
        k.ens(f, RR(k, f, 0, 1));
        const Expr* ap {
            k.b.apply(h, {padd(k, pnx(k, f, 0), "1"), sub1(k, pnx(k, f, 1), "1")}, "fnn(p + 1, n - 1)", k.at())};
        const Stmt* c {k.chk(k.ge_c(ap, k.i32, "0"))};
        f->body = k.blkc({c});
        k.done(f);
        return ap;
    };
    // question 543: fnn has a quantified clause, so fnn(p + 1, n - 1) is refused, with the fact given or not (instance 15's `e2c4b_quant_clause_check_ok` with its vacuity twin and
    // `e2c4b_quant_clause_check_nofact_fail` were verdict cases of this application: removed, these two replace them)
    rc("e2c4b_rej_quant_callee_check_fnn", "cannot be applied to an element address",
       [=](Kit& k)
       {
           fnn_check(k, true);
       });
    rc("e2c4b_rej_quant_callee_check_fnn_nofact", "cannot be applied to an element address",
       [=](Kit& k)
       {
           fnn_check(k, false);
       });
    // a quantifier at an offset in a loop invariant: void f(int *p, int n) requires(2 <= n <= 100 && reads_range(p, n) && forall nonneg(p + 1, n - 1)) ensures(reads_range(p, n)) { int i = 0; while (i < n) invariant(0 <= i <= n && forall nonneg(p + 1, K)) decreases(n - i) { i++; } }
    const auto forall_inv = [=](Kit& k, bool beyond) -> SrcLoc
    {
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        k.req(f, k.land(k.range(fx(k, f, 1), k.i32, "2", "100"),
                        k.land(RR(k, f, 0, 1), nonneg(k, 0, padd(k, fx(k, f, 0), "1"), sub1(k, fx(k, f, 1), "1")))));
        k.ens(f, RR(k, f, 0, 1));
        Var* i {k.local(f, "i", k.i32)};
        const Expr* n {pnx(k, f, 1)};
        const Expr* ib {k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), n))};
        const Expr* qx {nonneg(k, 1, padd(k, pnx(k, f, 0), "1"), beyond ? pnx(k, f, 1) : sub1(k, pnx(k, f, 1), "1"))};
        const Clause q {k.cl(qx)};
        const Stmt* lp {
            k.whl(k.lt(k.v(i), pnx(k, f, 1)), {k.cl(ib), q}, {k.cl(k.sub(pnx(k, f, 1), k.v(i)))}, k.blkc({k.incS(i)}))};
        f->body = k.blkc({k.decl(i, N(k, "0")), lp});
        k.done(f);
        return qx->loc;
    };
    lc("e2c4b_forall_inv_ok",
       "a loop whose invariant has forall nonneg(p + 1, n - 1), the same fact the requires gives: the loop's range place frames the read class at p + 1",
       [=](Kit& k)
       {
           forall_inv(k, false);
       });
    lc("e2c4b_forall_inv_beyond_fail",
       "the same invariant with forall nonneg(p + 1, n): the class reads p[n], past the loop's range: the framing of the read (permission)",
       [=](Kit& k)
       {
           k.fail_only("permission", forall_inv(k, true), 2U, 0U);
       });
    // ---- what stays refused ----
    const auto rej_app = [=](const char* name, const char* text, const std::function<const Expr*(Kit&, Function*)>& mk)
    {
        rc(name, text,
           [=](Kit& k)
           {
               Function* h {hz_fn(k, true)};
               Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
               k.req(f, k.land(k.range(fx(k, f, 1), k.i32, "2", "100"), RR(k, f, 0, 1)));
               k.ens(f, RR(k, f, 0, 1));
               const Expr* ap {k.b.apply(h, {mk(k, f), N(k, "1")}, "rd1(arg, 1)", k.at())};
               f->body = k.blkc({k.chk(k.eq(ap, N(k, "0")))});
               k.done(f);
           });
    };
    rej_app("e2c4b_rej_apply_sub_argument", "`p - c` as the pointer argument of a `pure` application",
            [=](Kit& k, Function* f)
            {
                return k.b.elem_addr(k.pn(f->param_var(0)), N(k, "1"), k.at(), ElemForm::Sub);
            });
    rej_app("e2c4b_rej_apply_variable_offset", "not written as an integer constant",
            [=](Kit& k, Function* f)
            {
                return k.b.elem_addr(k.pn(f->param_var(0)), k.pn(f->param_var(1)), k.at(), ElemForm::Add);
            });
    rej_app("e2c4b_rej_apply_negative_offset", "at a negative constant offset",
            [=](Kit& k, Function* f)
            {
                return k.b.elem_addr(k.pn(f->param_var(0)), N(k, "-1"), k.at(), ElemForm::Add);
            });
    // a global array plus a constant as the application's argument in a CONTRACT stays refused (a contract's base is a pointer parameter)
    rc("e2c4b_rej_apply_global_in_contract", "is not a parameter of the function",
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("g", k.prog.array_of(k.i32, 4U), k.at(), nullptr)};
           Function* h {hz_fn(k, true)};
           Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
           const Expr* ap {
               k.b.apply(h, {k.b.elem_addr(k.b.global_addr(g, k.at()), N(k, "1"), k.at(), ElemForm::Add), N(k, "1")},
                         "rd1(g + 1, 1)", k.at())};
           k.req(f, k.eq(ap, N(k, "0")));
           f->body = k.blk({});
           k.done(f);
       });
    // a `pure` function's OWN requires keeps the M4.5f1 refusal
    rc("e2c4b_rej_pure_own_requires", "M4.5f1's",
       [=](Kit& k)
       {
           Function* h {hz_fn(k, true)};
           Function* g {k.fn("g", k.i32, {{"a", PI(k)}, {"n", k.i32}})};
           g->pure = true;
           const Expr* ap {k.b.apply(h, {padd(k, fx(k, g, 0), "1"), N(k, "1")}, "rd1(a + 1, 1)", k.at())};
           k.req(g, k.land(k.land(k.ge_c(fx(k, g, 1), k.i32, "2"), RR(k, g, 0, 1)), k.eq(ap, N(k, "0"))));
           g->pure_body = N(k, "0");
           k.done(g);
       });
    // `p + c` over a pointer to STRUCTURES as the argument of a callee that does not read through it, and of a quantifier
    rc("e2c4b_rej_forall_struct_pointee", "members and globals under a binder",
       [=](Kit& k)
       {
           StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(P))}, {"n", k.i32}})};
           k.req(f, k.land(k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at()),
                           k.gt(fx(k, f, 1), N(k, "1"))));
           const Expr* q {mkq(k, 0, "xnn",
                              {k.b.text(k.b.elem_addr(fx(k, f, 0), N(k, "1"), k.at(), ElemForm::Add), "p + 1"),
                               sub1(k, fx(k, f, 1), "1")},
                              [&](const Expr* i, const std::vector<const Expr*>& x)
                              {
                                  return k.lor(
                                      k.lnot(in_rng(k, i, x[1])),
                                      k.ge_c(k.b.member_addr(k.b.elem_addr(x[0], i, k.at()), 0, k.at())
                                                 ? k.deref(k.b.member_addr(k.b.elem_addr(x[0], i, k.at()), 0, k.at()))
                                                 : x[1],
                                             k.i32, "0"));
                              })};
           k.req(f, q);
           f->body = k.blk({});
           k.done(f);
       });
    // ---- audit round C-b, item 7: the quantifier's own `out-of-bounds` row at its argument, and question 510's form for the quantifier ----
    // void f() { int a[4]; a[i] = i - 1 (i < 4); check(forall nonneg(a + 5, 1)); }: the argument forms `a + 5`, beyond one past the end of `a`: ONE out-of-bounds at the argument
    lc("e2c4b_forall_arg_out_of_bounds_fail",
       "int a[4]; check(forall nonneg(a + 5, 1)): the argument's own bound row fails (out-of-bounds at the argument, one error)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {f->new_local("a", k.prog.array_of(k.i32, 4U), k.at())};
           f->mark_address_taken(a);
           std::vector<const Stmt*> st {k.decl(a, nullptr)};
           const char* vals[] {"0", "1", "2", "3"};
           for (int i {0}; i < 4; ++i)
           {
               st.push_back(k.store(k.b.elem_addr(k.addr(a), N(k, std::to_string(i).c_str()), k.at()), N(k, vals[i])));
           }
           const Expr* arg {k.b.elem_addr(k.addr(a), N(k, "5"), k.at(), ElemForm::Add)};
           st.push_back(k.chk(nonneg(k, 0, arg, N(k, "1"))));
           f->body = k.blkc(std::move(st));
           k.done(f);
           k.fail("out-of-bounds", arg->loc);
       });
    lc("e2c4b_forall_arg_one_past_ok",
       "int a[4] = 0, 1, 2, 3; check(forall nonneg(a + 4, 0)): `a + 4` is one past the end, an empty class; verifies",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {f->new_local("a", k.prog.array_of(k.i32, 4U), k.at())};
           f->mark_address_taken(a);
           std::vector<const Stmt*> st {k.decl(a, nullptr)};
           const char* vals[] {"0", "1", "2", "3"};
           for (int i {0}; i < 4; ++i)
           {
               st.push_back(k.store(k.b.elem_addr(k.addr(a), N(k, std::to_string(i).c_str()), k.at()), N(k, vals[i])));
           }
           st.push_back(k.chk(nonneg(k, 0, k.b.elem_addr(k.addr(a), N(k, "4"), k.at(), ElemForm::Add), N(k, "0"))));
           f->body = k.blkc(std::move(st));
           k.done(f);
       });
    // static int g[4] = -1, V, 3, 4; int main() { check(forall nonneg(g + 1, 3)); }
    const auto quant_global = [=](Kit& k, const char* v2) -> const Stmt*
    {
        Global* g {k.prog.add_global("g", k.prog.array_of(k.i32, 4U), k.at(), nullptr)};
        const char* vals[] {"-1", v2, "3", "4"};
        for (const char* v : vals)
        {
            GlobalLeaf l;
            l.kind = GlobalInit::Value;
            l.value = v;
            l.init = k.num(k.i32, v);
            g->elems.push_back(l);
        }
        g->rest = ArrayRest::Zero;
        Function* m {k.fn("main", k.i32)};
        const Expr* arg {k.b.elem_addr(k.b.global_addr(g, k.at()), N(k, "1"), k.at(), ElemForm::Add)};
        const Stmt* c {k.chk(nonneg(k, 0, arg, N(k, "3")))};
        std::vector<const Stmt*> st {c};
        if (k.vac_tail)
        {
            const Stmt* v {k.chk(k.no())};
            st.push_back(v);
            k.vac_loc = v->loc;
        }
        st.push_back(k.ret(N(k, "0")));
        m->body = k.blkc(std::move(st));
        k.done(m);
        k.prog.set_entry(m);
        return c;
    };
    lcv("e2c4b_forall_check_global_ok",
        "static int g[4] = -1, 2, 3, 4; check(forall nonneg(g + 1, 3)) in main (question 510's form for the quantifier): verifies",
        [=](Kit& k)
        {
            quant_global(k, "2");
        });
    lc("e2c4b_forall_check_global_fail", "the same with g[1] == -1: the check fails (the class starts at g[1])",
       [=](Kit& k)
       {
           k.fail("check", quant_global(k, "-1")->loc);
       });
    // ---- audit round C-c, X1: a callee's quantified clause that reads its pointer other than at the bound variable's index, applied at an offset ----
    // pure int minfirst(int *a, int n) requires(1 <= n && reads_range(a, n) && forall ge_first(a, n)) { return a[0]; }, ge_first(i, a, n): !(0 <= i < n) || a[i] >= a[0]  (star: >= *a)
    const auto ge_first_q = [=](Kit& k, int id, const Expr* arg, const Expr* n, bool star)
    {
        return mkq(k, id, "ge_first", {arg, n},
                   [&](const Expr* i, const std::vector<const Expr*>& x)
                   {
                       const Expr* first {star ? k.deref(x[0]) : k.deref(k.b.elem_addr(x[0], N(k, "0"), k.at()))};
                       return k.lor(k.lnot(in_rng(k, i, x[1])), k.ge(k.deref(k.b.elem_addr(x[0], i, k.at())), first));
                   });
    };
    const auto minfirst_fn = [=](Kit& k, bool star) -> Function*
    {
        Function* h {k.fn("minfirst", k.i32, {{"a", PI(k)}, {"n", k.i32}})};
        h->pure = true;
        k.req(h, k.land(k.ge_c(fx(k, h, 1), k.i32, "1"),
                        k.land(RR(k, h, 0, 1), ge_first_q(k, 0, fx(k, h, 0), fx(k, h, 1), star))));
        h->pure_body = k.deref(k.b.elem_addr(k.F(h, 0), N(k, "0"), k.at()));
        k.done(h);
        return h;
    };
    // the application minfirst(ARG, n - 1) >= 0 in a requires of f, in a check in f's body, and in a loop invariant in it; ARG built by `mk` over the parameter p
    const auto minfirst_at = [=](Kit& k, int where, bool star, bool offset, bool subscript)
    {
        Function* h {minfirst_fn(k, star)};
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        const Expr* pre {k.land(k.range(fx(k, f, 1), k.i32, "3", "100"), RR(k, f, 0, 1))};
        if (!offset)
        {
            pre = k.land(pre, ge_first_q(k, 1, fx(k, f, 0), fx(k, f, 1),
                                         star)); // the callee's clause at the bare argument is f's own requires
        }
        const auto app = [&](bool in_code) -> const Expr*
        {
            const Expr* base {in_code ? pnx(k, f, 0) : fx(k, f, 0)};
            const Expr* arg {offset ? padd(k, base, "1", subscript) : base};
            const Expr* cnt {in_code ? sub1(k, pnx(k, f, 1), "1") : sub1(k, fx(k, f, 1), "1")};
            return k.ge_c(k.b.apply(h, {arg, offset ? cnt : (in_code ? pnx(k, f, 1) : fx(k, f, 1))},
                                    offset ? "minfirst(p + 1, n - 1)" : "minfirst(p, n)", k.at()),
                          k.i32, "0");
        };
        k.req(f, where == 0 ? k.land(pre, app(false)) : pre);
        k.ens(f, RR(k, f, 0, 1));
        if (where == 0)
        {
            f->body = k.blk({});
        }
        else if (where == 1)
        {
            f->body = k.blkc({k.chk(app(true))});
        }
        else
        {
            Var* i {k.local(f, "i", k.i32)};
            const Expr* ib {k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "3"))};
            const Stmt* lp {k.whl(k.lt(k.v(i), N(k, "3")), {k.cl(ib), k.cl(app(true))},
                                  {k.cl(k.sub(N(k, "3"), k.v(i)))}, k.blkc({k.incS(i)}))};
            f->body = k.blkc({k.decl(i, N(k, "0")), lp});
        }
        k.done(f);
    };
    // question 543: a `pure` application whose pointer argument is at an offset is refused when the callee's contract holds a quantified clause, whatever the clause reads (these five were
    // audit round C-c's X1 cases, `e2c4b_rej_clause_unindexed_*`, refused by a walk of the clause; the rule is now the construct's)
    const char* const quant_callee {"cannot be applied to an element address"};
    rc("e2c4b_rej_quant_callee_contract", quant_callee,
       [=](Kit& k)
       {
           minfirst_at(k, 0, false, true, false);
       });
    rc("e2c4b_rej_quant_callee_check", quant_callee,
       [=](Kit& k)
       {
           minfirst_at(k, 1, false, true, false);
       });
    rc("e2c4b_rej_quant_callee_invariant", quant_callee,
       [=](Kit& k)
       {
           minfirst_at(k, 2, false, true, false);
       });
    rc("e2c4b_rej_quant_callee_star_contract", quant_callee,
       [=](Kit& k)
       {
           minfirst_at(k, 0, true, true, false);
       });
    rc("e2c4b_rej_quant_callee_subscript_check", quant_callee,
       [=](Kit& k)
       {
           minfirst_at(k, 1, false, true, true);
       });
    // the subscript form `&p[1]` in a contract (the element address of the subscript form, not `p + 1`)
    rc("e2c4b_rej_quant_callee_subscript_contract", quant_callee,
       [=](Kit& k)
       {
           minfirst_at(k, 0, false, true, true);
       });
    lc("e2c4b_clause_unindexed_bare_ok",
       "the same callee at a BARE argument, minfirst(p, n) in a contract of f: the clause's read of a[0] is the argument's own (accepted before audit round C-c, unchanged)",
       [=](Kit& k)
       {
           minfirst_at(k, 0, false, false, false);
       });
    // pure bool nn_or_same(i, a, b, n): !(0 <= i < n) || a == b || a[i] >= 0;  pure int pf(a, b, n) requires(reads_range(a, n) && 1 <= n && forall nn_or_same(a, b, n)) { return a[0]; }
    // int f(int *p, int n) requires(3 <= n <= 100 && reads_range(p, n) && pf(p + 1, SECOND, n - 1) >= -5) ensures(reads_range(p, n)): the clause uses its pointers as VALUES (not refused at an application)
    const auto pf_value = [=](Kit& k, bool same) -> const Expr*
    {
        Function* h {k.fn("pf", k.i32, {{"a", PI(k)}, {"b", PI(k)}, {"n", k.i32}})};
        h->pure = true;
        const Expr* q {
            mkq(k, 0, "nn_or_same", {fx(k, h, 0), fx(k, h, 1), fx(k, h, 2)},
                [&](const Expr* i, const std::vector<const Expr*>& x)
                {
                    return k.lor(k.lnot(in_rng(k, i, x[2])),
                                 k.lor(k.eq(x[0], x[1]), k.ge_c(k.deref(k.b.elem_addr(x[0], i, k.at())), k.i32, "0")));
                })};
        k.req(h, k.land(k.ge_c(fx(k, h, 2), k.i32, "1"), k.land(RR(k, h, 0, 2), q)));
        h->pure_body = k.deref(k.b.elem_addr(k.F(h, 0), N(k, "0"), k.at()));
        k.done(h);
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        const Expr* ap {k.b.apply(
            h, {padd(k, fx(k, f, 0), "1"), same ? padd(k, fx(k, f, 0), "1") : fx(k, f, 0), sub1(k, fx(k, f, 1), "1")},
            same ? "pf(p + 1, p + 1, n - 1)" : "pf(p + 1, p, n - 1)", k.at())};
        k.req(f, k.land(k.range(fx(k, f, 1), k.i32, "3", "100"), k.land(RR(k, f, 0, 1), k.ge_c(ap, k.i32, "-5"))));
        k.ens(f, RR(k, f, 0, 1));
        f->body = k.blk({});
        k.done(f);
        return ap;
    };
    // question 543: pf's clause uses its pointers as values, and pf(p + 1, ...) is refused all the same (the rule is on the construct): `e2c4b_clause_value_at_offset_ok` and
    // `e2c4b_clause_value_at_offset_fail` (audit round C-c's b5f shape, which verified) are removed by name; these two replace them
    rc("e2c4b_rej_quant_callee_value_same", "cannot be applied to an element address",
       [=](Kit& k)
       {
           pf_value(k, true);
       });
    rc("e2c4b_rej_quant_callee_value_differ", "cannot be applied to an element address",
       [=](Kit& k)
       {
           pf_value(k, false);
       });
    // minfirst(g + 1, 3) in a `check` of main over a global array plus a constant (question 510's form)
    rc("e2c4b_rej_quant_callee_global_check", "cannot be applied to an element address",
       [=](Kit& k)
       {
           Global* g {k.prog.add_global("g", k.prog.array_of(k.i32, 4U), k.at(), nullptr)};
           const char* vals[] {"-1", "2", "3", "4"};
           for (const char* v : vals)
           {
               GlobalLeaf l;
               l.kind = GlobalInit::Value;
               l.value = v;
               l.init = k.num(k.i32, v);
               g->elems.push_back(l);
           }
           g->rest = ArrayRest::Zero;
           Function* h {minfirst_fn(k, false)};
           Function* m {k.fn("main", k.i32)};
           const Expr* arg {k.b.elem_addr(k.b.global_addr(g, k.at()), N(k, "1"), k.at(), ElemForm::Add)};
           const Expr* ap {k.b.apply(h, {arg, N(k, "3")}, "minfirst(g + 1, 3)", k.at())};
           m->body = k.blkc({k.chk(k.ge_c(ap, k.i32, "0")), k.ret(N(k, "0"))});
           k.done(m);
           k.prog.set_entry(m);
       });
    // the clause in the callee's ENSURES: pure int ens_q(int *a, int n) requires(1 <= n && reads_range(a, n)) ensures(forall ge_first(a, n)) { return a[0]; } (x02a's shape), applied at p + 1 in a contract
    rc("e2c4b_rej_quant_callee_ensures", "cannot be applied to an element address",
       [=](Kit& k)
       {
           Function* h {k.fn("ens_q", k.i32, {{"a", PI(k)}, {"n", k.i32}})};
           h->pure = true;
           k.req(h, k.land(k.ge_c(fx(k, h, 1), k.i32, "1"), RR(k, h, 0, 1)));
           k.ens(h, ge_first_q(k, 0, fx(k, h, 0), fx(k, h, 1), false));
           h->pure_body = k.deref(k.b.elem_addr(k.F(h, 0), N(k, "0"), k.at()));
           k.done(h);
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           const Expr* ap {
               k.b.apply(h, {padd(k, fx(k, f, 0), "1"), sub1(k, fx(k, f, 1), "1")}, "ens_q(p + 1, n - 1)", k.at())};
           k.req(f, k.land(k.range(fx(k, f, 1), k.i32, "3", "100"), k.land(RR(k, f, 0, 1), k.ge_c(ap, k.i32, "0"))));
           k.ens(f, RR(k, f, 0, 1));
           f->body = k.blk({});
           k.done(f);
       });
    // ---- audit round C-e, S1: a matrix row for a parameter the callee does not name is accepted, as before this milestone (any other element address is rejected, a cast form too: round C-f, F1) ----
    // pure int mu(int *a, int *u, int n) requires(1 <= n && reads_range(a, n) && forall nonneg(a, n)) { return a[0]; }   (`a` is named by an atom and by the quantified clause, `u` by neither)
    const auto mu_fn = [=](Kit& k) -> Function*
    {
        Function* h {k.fn("mu", k.i32, {{"a", PI(k)}, {"u", PI(k)}, {"n", k.i32}})};
        h->pure = true;
        k.req(h,
              k.land(k.ge_c(fx(k, h, 2), k.i32, "1"), k.land(RR(k, h, 0, 2), nonneg(k, 0, fx(k, h, 0), fx(k, h, 2)))));
        h->pure_body = k.deref(k.b.elem_addr(k.F(h, 0), N(k, "0"), k.at()));
        k.done(h);
        return h;
    };
    // the decay of the row m[1] of int m[2][3] (an ElemAddr, Subscript form, index 0, over the row ElemAddr(AddrOf m, 1)), as the encoder builds it for `m[1]` used as a pointer
    const auto row_decay = [=](Kit& k, Var* m, const char* row, const char* text) -> const Expr*
    {
        const Expr* r {k.b.elem_addr(k.addr(m), N(k, row), k.at())};
        return k.b.text(k.b.elem_addr(r, N(k, "0"), k.at()), text);
    };
    // void f() { int a[3] = {9, 1, 2}; int m[2][3] = {0}; check(mu(a, m[1], 3) == V); }   (the same row in a loop invariant, audit probe d13, is accepted through `apply_inv`, and has neither a case here, which session 3 removed (audit C-f, note N-d), nor a test: tests/memory/ptr_spec_apply_quantified_callee_row.c does not pin it, because the lint's application guard refuses its Viper, S9's list)
    const auto mu_row = [=](Kit& k, const char* val) -> SrcLoc
    {
        Function* h {mu_fn(k)};
        Function* f {k.fn("f", k.vd)};
        Var* a {f->new_local("a", k.prog.array_of(k.i32, 3U), k.at())};
        f->mark_address_taken(a);
        Var* m {f->new_local("m", k.prog.array_of(k.prog.array_of(k.i32, 3U), 2U), k.at())};
        f->mark_address_taken(m);
        m->zero_filled = true;
        std::vector<const Stmt*> st {k.decl(a, nullptr)};
        const char* vals[] {"9", "1", "2"};
        for (int j {0}; j < 3; ++j)
        {
            st.push_back(k.store(k.b.elem_addr(k.addr(a), N(k, std::to_string(j).c_str()), k.at()), N(k, vals[j])));
        }
        st.push_back(k.decl(m, nullptr));
        const Expr* ap {k.b.apply(h, {k.addr(a), row_decay(k, m, "1", "m[1]"), N(k, "3")}, "mu(a, m[1], 3)", k.at())};
        const Stmt* c {k.chk(k.eq(ap, N(k, val)))};
        st.push_back(c);
        f->body = k.blkc(std::move(st));
        k.done(f);
        return c->loc;
    };
    lc("e2c4b_unnamed_row_check_ok",
       "check(mu(a, m[1], 3) == 9): the matrix row m[1] is the argument of a parameter the callee's clause does not name (round C-e, S1: the tree before this milestone verified it; the clause is instantiated over `a` alone)",
       [=](Kit& k)
       {
           mu_row(k, "9");
       });
    lc("e2c4b_unnamed_row_check_wrong_fail", "the same check with == 10 (a[0] is 9): check fails",
       [=](Kit& k)
       {
           k.fail("check", mu_row(k, "10"));
       });
    // void f(int *p, int n) requires(reads_range(p, n)) { check(mu(p, ARG, n) == 0); } with ARG = p + 1, &p[1] (the `p + c` and `&p[c]` forms for an unnamed parameter: refused, as the tree before this milestone's encoder did)
    const auto mu_at_offset = [=](Kit& k, bool subscript, bool in_contract, const char* off = "1") -> const Expr*
    {
        Function* h {mu_fn(k)};
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        const Expr* ap {k.b.apply(h,
                                  {in_contract ? fx(k, f, 0) : pnx(k, f, 0),
                                   padd(k, in_contract ? fx(k, f, 0) : pnx(k, f, 0), off, subscript),
                                   in_contract ? fx(k, f, 1) : pnx(k, f, 1)},
                                  std::string("mu(p, ") +
                                      (subscript ? "&p[" + std::string(off) + "]" : "p + " + std::string(off)) + ", n)",
                                  k.at())};
        k.req(f, in_contract ? k.land(RR(k, f, 0, 1), k.ge_c(ap, k.i32, "0")) : RR(k, f, 0, 1));
        k.ens(f, RR(k, f, 0, 1));
        f->body = in_contract ? k.blk({}) : k.blkc({k.chk(k.eq(ap, N(k, "0")))});
        k.done(f);
        return ap;
    };
    const char* const quant_callee_arg {"cannot be applied to an element address"};
    rc("e2c4b_rej_quant_callee_unnamed_add_check", quant_callee_arg,
       [=](Kit& k)
       {
           mu_at_offset(k, false, false);
       });
    rc("e2c4b_rej_quant_callee_unnamed_subscript_check", quant_callee_arg,
       [=](Kit& k)
       {
           mu_at_offset(k, true, false);
       });
    // the index 0 (`&p[0]`, `p + 0`) is no row's decay either: the exemption needs the base to be a ROW (a mutation that dropped that conjunct let these through, and no case with the offset 1 saw it)
    rc("e2c4b_rej_quant_callee_unnamed_subscript0_check", quant_callee_arg,
       [=](Kit& k)
       {
           mu_at_offset(k, true, false, "0");
       });
    rc("e2c4b_rej_quant_callee_unnamed_add0_check", quant_callee_arg,
       [=](Kit& k)
       {
           mu_at_offset(k, false, false, "0");
       });
    rc("e2c4b_rej_quant_callee_unnamed_add_contract", quant_callee_arg,
       [=](Kit& k)
       {
           mu_at_offset(k, false, true);
       });
    // void f() { int a[3] = {9, 1, 2}; check(mu(a, a + 1, 3) == 9); }: an array plus a constant for the unnamed parameter (audit probe h24a's shape over an array)
    rc("e2c4b_rej_quant_callee_unnamed_array_add", quant_callee_arg,
       [=](Kit& k)
       {
           Function* h {mu_fn(k)};
           Function* f {k.fn("f", k.vd)};
           Var* a {f->new_local("a", k.prog.array_of(k.i32, 3U), k.at())};
           f->mark_address_taken(a);
           const Expr* ap {k.b.apply(h,
                                     {k.addr(a), k.b.elem_addr(k.addr(a), N(k, "1"), k.at(), ElemForm::Add), N(k, "3")},
                                     "mu(a, a + 1, 3)", k.at())};
           f->body = k.blkc({k.decl(a, nullptr), k.chk(k.eq(ap, N(k, "9")))});
           k.done(f);
       });
    // a row for the parameter the clause NAMES: minfirst(m[1], 3) (audit probe d06): refused (before the milestone by the argument's own rule, now also by this one)
    rc("e2c4b_rej_quant_callee_named_row", quant_callee_arg,
       [=](Kit& k)
       {
           Function* h {minfirst_fn(k, false)};
           Function* f {k.fn("f", k.vd)};
           Var* m {f->new_local("m", k.prog.array_of(k.prog.array_of(k.i32, 3U), 2U), k.at())};
           f->mark_address_taken(m);
           m->zero_filled = true;
           const Expr* ap {k.b.apply(h, {row_decay(k, m, "1", "m[1]"), N(k, "3")}, "minfirst(m[1], 3)", k.at())};
           f->body = k.blkc({k.decl(m, nullptr), k.chk(k.ge_c(ap, k.i32, "0"))});
           k.done(f);
       });
    // the backstop of the same rule in lowering (`apply_site_forall`), reached on programs check_program refuses: an element address for a NAMED parameter (minfirst(p + 1, n - 1) in a check), and a
    // `p + 1` for an UNNAMED one (mu(p, p + 1, n))
    ru("e2c4b_guard_quant_callee_named",
       "a quantified clause of a callee instantiated at an application whose pointer argument is at an offset reached lowering",
       [=](Kit& k)
       {
           minfirst_at(k, 1, false, true, false);
       });
    ru("e2c4b_guard_quant_callee_unnamed",
       "a quantified clause of a callee instantiated at an application whose pointer argument is at an offset reached lowering",
       [=](Kit& k)
       {
           mu_at_offset(k, false, false);
       });
}

void define_e2cb_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.b.text(k.num(k.i32, v), v);
    };
    auto PI = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto lcv = [](const char* name, const char* doc, const std::function<void(Kit&)>& build)
    {
        lc(name, doc, build);
        lc(std::string(name) + "_vacuity",
           "the same with check(false) after everything: it fails (the assumed facts are not inconsistent)",
           [build](Kit& k)
           {
               k.vac_tail = true;
               build(k);
               k.fail("check", k.vac_loc);
           });
    };
    auto vac_fn = [=](Kit& k)
    {
        if (k.vac_tail)
        {
            Function* g {k.fn("vac", k.vd)};
            const Stmt* v {k.chk(k.no())};
            g->body = k.blk({v});
            k.done(g);
            k.vac_loc = v->loc;
        }
    };
    // ---- F1 (audit round C-b): an owns_block site beside a range or element atom at an offset on ANOTHER parameter ----
    // The three rows (the call's separation rows, the entry's, the return's) compare liveness cells, which name the block: the offset is not read.
    // struct N { int v; };
    // int g(struct N *b, int *p, int n) requires(owns_block(b) && owns_range(p + OFF, n) && 1 <= n) [ensures(r, owns_block(b) && owns_range(p + OFF, n))] { p[OFF] = 0; b->v = 1; return 0; }
    // OFF "0" is the zero form (no offset operand); `elem`: the element atom owns(p[i]) (count 1, offset the parameter i)
    struct G
    {
        const char* off {"1"};
        bool body {true};
        bool ens {true};
        bool elem {false};
        bool int_block {false}; // b is an `int *` (the same type as p: the two may name one object)
        bool ens_block {true};  // the ensures keeps owns_block(b)
        bool frees {false};     // the body frees b first (int_block only)
    };
    const auto make_g = [=](Kit& k, const G& s) -> Function*
    {
        StructType* NT {k.strukt("N", {{"v", k.i32}})};
        const Type bt {s.int_block ? PI(k) : k.ptr(k.st(NT))};
        Function* f {k.fn("g", k.i32, {{"b", bt}, {"p", PI(k)}, {"n", k.i32}})};
        const auto atom = [&]()
        {
            const bool zero {std::string(s.off) == "0" && !s.elem};
            return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 1), s.elem ? N(k, "1") : fx(k, f, 2), 0, k.at(),
                                  zero ? nullptr : (s.elem ? fx(k, f, 2) : N(k, s.off)));
        };
        const Expr* bl {k.b.atom(AtomKind::OwnsBlock, fx(k, f, 0), -1, k.at())};
        const Expr* lo {s.elem ? k.ge_c(fx(k, f, 2), k.i32, "0") : k.ge_c(fx(k, f, 2), k.i32, "1")};
        k.req(f, k.land(bl, k.land(atom(), lo)));
        if (s.ens)
        {
            if (s.ens_block)
            {
                const Expr* eb {k.b.atom(AtomKind::OwnsBlock, fx(k, f, 0), -1, k.at())};
                k.ens(f, k.land(eb, atom()));
            }
            else
            {
                k.ens(f, atom());
            }
        }
        if (s.body)
        {
            const Expr* idx {s.elem ? k.pv(f, 2) : N(k, s.off)};
            std::vector<const Stmt*> st;
            if (s.frees)
            {
                st.push_back(k.es(k.call(heap_free_view(k, k.i32), {k.pn(f->param_var(0))})));
            }
            st.push_back(k.store(k.b.elem_addr(k.pn(f->param_var(1)), idx, k.at()), N(k, "0")));
            if (!s.int_block)
            {
                st.push_back(k.lstore(k.pn(f->param_var(0)), 0, N(k, "1")));
            }
            st.push_back(k.ret(N(k, "0")));
            f->body = k.blk(std::move(st));
        }
        else
        {
            k.trusted(f);
        }
        k.done(f);
        return f;
    };
    lc("e2cb_block_param_ok",
       "g(struct N *b, int *p, int n) requires(owns_block(b) && owns_range(p + 1, n) && 1 <= n) ensures(owns_block(b) && owns_range(p + 1, n)) { p[1] = 0; b->v = 1; }: the entry rows and the return rows beside the offset; verifies",
       [=](Kit& k)
       {
           make_g(k, G {});
       });
    lc("e2cb_block_param_zero_ok", "the zero-offset twin (owns_range(p, n), p[0] = 0)",
       [=](Kit& k)
       {
           G s;
           s.off = "0";
           make_g(k, s);
       });
    lc("e2cb_block_element_param_ok",
       "the element atom owns(p[i]) (count 1, offset i) beside owns_block(b), ensures the same; verifies",
       [=](Kit& k)
       {
           G s;
           s.elem = true;
           make_g(k, s);
       });
    // the callee only declared: the separation rows of the call and the caller's own return rows
    // int caller(struct N *b, int *p, int n) requires(owns_block(b) && owns_range(p, n) && 3 <= n) ensures(r, owns_block(b) && owns_range(p, n)) { return g(b, p, 2); }
    const auto caller_g = [=](Kit& k, const char* off, bool elem) -> void
    {
        G s;
        s.off = off;
        s.body = false;
        s.elem = elem;
        Function* g {make_g(k, s)};
        Function* c {k.fn("caller", k.i32, {{"b", g->params[0].type}, {"p", PI(k)}, {"n", k.i32}})};
        k.req(c, k.land(k.b.atom(AtomKind::OwnsBlock, fx(k, c, 0), -1, k.at()),
                        k.land(k.b.range_atom(AtomKind::OwnsRange, fx(k, c, 1), fx(k, c, 2), 0, k.at()),
                               k.ge_c(fx(k, c, 2), k.i32, "3"))));
        k.ens(c, k.land(k.b.atom(AtomKind::OwnsBlock, fx(k, c, 0), -1, k.at()),
                        k.b.range_atom(AtomKind::OwnsRange, fx(k, c, 1), fx(k, c, 2), 0, k.at())));
        const Stmt* r {k.ret(k.call(g, {k.pv(c, 0), k.pv(c, 1), N(k, "2")}))};
        c->body = k.blk({r});
        k.done(c);
        vac_fn(k);
    };
    lcv("e2cb_block_call_ok",
        "the callee g (offset 1, only declared) called as g(b, p, 2) from a function that holds the block and owns_range(p, n): the call's rows compare the blocks' liveness; verifies",
        [=](Kit& k)
        {
            caller_g(k, "1", false);
        });
    lcv("e2cb_block_call_zero_ok", "the zero-offset twin",
        [=](Kit& k)
        {
            caller_g(k, "0", false);
        });
    lcv("e2cb_block_call_element_ok", "the element atom's twin: g(b, p, 2) with owns(p[i]), i == 2",
        [=](Kit& k)
        {
            caller_g(k, "1", true);
        });
    // ---- must-fail twins ----
    // int caller(int *p, int n) requires(owns_range(p, n) && 3 <= n) ensures(owns_range(p, n)) { g(p, p, 2); }   g(int *b, int *p, int n) requires(owns_block(b) && owns_range(p + 1, n) ...): the caller passes p as the block it does not own
    lc("e2cb_block_call_alias_fail",
       "a caller that holds owns_range(p, n) and passes p as the block of g's owns_block(b) beside g's owns_range(p + 1, n): the caller does not own the whole allocation: permission at the call",
       [=](Kit& k)
       {
           G s;
           s.int_block = true;
           s.body = false;
           Function* g {make_g(k, s)};
           Function* c {k.fn("caller", k.i32, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(c, k.land(k.b.range_atom(AtomKind::OwnsRange, fx(k, c, 0), fx(k, c, 1), 0, k.at()),
                           k.ge_c(fx(k, c, 1), k.i32, "3")));
           k.ens(c, k.b.range_atom(AtomKind::OwnsRange, fx(k, c, 0), fx(k, c, 1), 0, k.at()));
           const Expr* call {k.call(g, {k.pv(c, 0), k.pv(c, 0), N(k, "2")})};
           c->body = k.blk({k.ret(call)});
           k.done(c);
           k.fail_only("permission", call->loc, 14U, 8U);
       });
    // void fr(int *b, int *p, int n) requires(owns_block(b) && owns_range(p + 1, n) && 1 <= n) ensures([owns_block(b) &&] owns_range(p + 1, n)) { free(b); p[1] = 0; }
    lc("e2cb_block_free_ok", "the callee frees b and promises only the range at the offset: verifies",
       [=](Kit& k)
       {
           G s;
           s.int_block = true;
           s.frees = true;
           s.ens_block = false;
           make_g(k, s);
       });
    lc("e2cb_block_free_still_promised_fail",
       "the same callee that frees b and still promises owns_block(b): the return does not own it (permission at the return)",
       [=](Kit& k)
       {
           G s;
           s.int_block = true;
           s.frees = true;
           Function* f {make_g(k, s)};
           k.fail_only("permission", f->body->stmts.back()->loc, 12U, 7U);
       });
    // int *f(int *p, int n) requires(owns_range(p + OFF, n) && 1 <= n) ensures(r, owns_range(p + OFF, n) && (r == NULL || owns_block(r))) { owning int *v = malloc(); if (v != NULL) { *v = 1; } return v; }
    // (CERASTES_OWNING on the function is exactly `ensures(r == NULL || owns_block(r))`, merged by the encoder (encode.cpp, decision 0047 item 5): the same VIR; x25 writes the atom without the `r == NULL ||`)
    const auto result_f = [=](Kit& k, const char* off) -> void
    {
        Function* f {k.fn("f", PI(k), {{"p", PI(k)}, {"n", k.i32}})};
        const auto atom = [&]()
        {
            return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at(),
                                  std::string(off) == "0" ? nullptr : N(k, off));
        };
        k.req(f, k.land(atom(), k.ge_c(fx(k, f, 1), k.i32, "1")));
        k.ens(f, k.land(atom(), k.lor(k.eq(k.b.text(k.R(f), "r"), k.nul(PI(k))),
                                      k.b.atom(AtomKind::OwnsBlock, k.b.text(k.R(f), "r"), -1, k.at()))));
        // owning int *v = malloc(); if (v != NULL) { *v = 1; } return v;   (the result's block site is live: the return rows of x25 and b07)
        Function* m {heap_alloc_view(k, "malloc", k.i32, false)};
        Var* v {k.local(f, "v", PI(k))};
        v->owning = true;
        f->body = k.blkc({k.decl(v, k.call(m, {})),
                          k.iff(k.ne(k.pn(v), k.nul(PI(k))), k.blk({k.store(k.pn(v), N(k, "1"))})), k.ret(k.pn(v))});
        k.done(f);
    };
    lc("e2cb_block_result_ok",
       "an owns_block site on the result beside owns_range(p + 1, n) (an owning result; x25, b07): the return rows with a live block; verifies",
       [=](Kit& k)
       {
           result_f(k, "1");
       });
    lc("e2cb_block_result_zero_ok", "the zero-offset twin",
       [=](Kit& k)
       {
           result_f(k, "0");
       });
    // ---- F2 (audit round C-b): five mutations of the partner ties and the element read's key, each pinned by a WRONG contract that Silicon must report ----
    // an element read through the formal `p`: `*(p +- c)` (the Add and Sub forms) or `p[c]` (the Subscript form)
    const auto rdp = [=](Kit& k, Function* f, int pi, const char* c, ElemForm form)
    {
        return k.deref(k.b.elem_addr(fx(k, f, pi), N(k, c), k.at(), form));
    };
    // int m6(int *p, int *q, int n) requires(reads_range(p + 1, n) && owns(*q) && q == p && 1 <= n <= 100 && p[IDX] < 100) ensures(r, reads_range(p + 1, n) && owns(*q) && p[IDX] + 1 > -2147483647) { *q = 2147483647; return 0; }
    // IDX 0 is q's cell, below the reads range (M6: the tie of wf_method #3 must not cover it); IDX 1 is inside the range (the twin)
    const auto m6 = [=](Kit& k, const char* idx) -> const Expr*
    {
        Function* f {k.fn("w_m6", k.i32, {{"p", PI(k)}, {"q", PI(k)}, {"n", k.i32}})};
        const Expr* rq {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 2), 0, k.at(), N(k, "1"))};
        const Expr* oq {k.b.atom(AtomKind::Owns, fx(k, f, 1), 1, k.at())};
        k.req(f,
              k.land(rq, k.land(oq, k.land(k.eq(fx(k, f, 1), fx(k, f, 0)),
                                           k.land(k.ge_c(fx(k, f, 2), k.i32, "1"),
                                                  k.land(k.le_c(fx(k, f, 2), k.i32, "100"),
                                                         k.land(k.gt(rdp(k, f, 0, idx, ElemForm::Subscript), N(k, "0")),
                                                                k.lt(rdp(k, f, 0, idx, ElemForm::Subscript),
                                                                     N(k, "100")))))))));
        const Expr* er {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 2), 0, k.at(), N(k, "1"))};
        const Expr* eo {k.b.atom(AtomKind::Owns, fx(k, f, 1), 1, k.at())};
        const Expr* sum {k.add(rdp(k, f, 0, idx, ElemForm::Subscript), N(k, "1"))};
        k.ens(f, k.land(er, k.land(eo, k.gt(sum, N(k, "-2147483647")))));
        f->body = k.blk({k.store(k.pn(f->param_var(1)), N(k, "2147483647")), k.ret(N(k, "0"))});
        k.done(f);
        return sum;
    };
    lc("e2cb_m6_cell_below_range_fail",
       "reads_range(p + 1, n) && owns(*q) && q == p, p[0] < 100 required and p[0] + 1 promised, the body writes *q = INT_MAX: p[0] is q's cell below the range, so the sum overflows (one overflow); a tie of the borrowed element that dropped the offset would cover p[0] and verify",
       [=](Kit& k)
       {
           k.fail("overflow", m6(k, "0")->loc);
       });
    lc("e2cb_m6_cell_inside_range_ok", "the same with p[1] (inside the range; the body writes p[0] only): verifies",
       [=](Kit& k)
       {
           m6(k, "1");
       });
    // struct P { int x; int y; }; int m7(struct P *p, struct P *q, int n) requires(reads_range(p + 1, n) && owns(*q) && q == p && 1 <= n <= 100 && p[IDX].x < 100) ensures(r, ... && p[IDX].x + 1 > -2147483647) { q->x = 2147483647; return 0; }
    const auto m7 = [=](Kit& k, const char* idx) -> const Expr*
    {
        StructType* P {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
        const Type sp {k.ptr(k.st(P))};
        Function* f {k.fn("w_m7", k.i32, {{"p", sp}, {"q", sp}, {"n", k.i32}})};
        const auto px = [&]()
        {
            return k.leaf(k.b.elem_addr(fx(k, f, 0), N(k, idx), k.at()), 0);
        };
        const Expr* rq {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 2), 0, k.at(), N(k, "1"))};
        const Expr* oq {k.b.atom(AtomKind::Owns, fx(k, f, 1), 1, k.at())};
        k.req(f,
              k.land(rq, k.land(oq, k.land(k.eq(fx(k, f, 1), fx(k, f, 0)),
                                           k.land(k.ge_c(fx(k, f, 2), k.i32, "1"),
                                                  k.land(k.le_c(fx(k, f, 2), k.i32, "100"),
                                                         k.land(k.gt(px(), N(k, "0")), k.lt(px(), N(k, "100")))))))));
        const Expr* er {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), fx(k, f, 2), 0, k.at(), N(k, "1"))};
        const Expr* eo {k.b.atom(AtomKind::Owns, fx(k, f, 1), 1, k.at())};
        const Expr* sum {k.add(px(), N(k, "1"))};
        k.ens(f, k.land(er, k.land(eo, k.gt(sum, N(k, "-2147483647")))));
        f->body = k.blk({k.lstore(k.pn(f->param_var(1)), 0, N(k, "2147483647")), k.ret(N(k, "0"))});
        k.done(f);
        return sum;
    };
    lc("e2cb_m7_leaf_below_range_fail",
       "the same over struct P with p[0].x: the leaf of q's cell below the range; the body writes q->x = INT_MAX: one overflow (a tie of the borrowed leaf that dropped the offset would verify)",
       [=](Kit& k)
       {
           k.fail("overflow", m7(k, "0")->loc);
       });
    lc("e2cb_m7_leaf_inside_range_ok", "the same with p[1].x (inside the range): verifies",
       [=](Kit& k)
       {
           m7(k, "1");
       });
    // int r5(const int *p, const int *r, int n) requires(reads_range(r, n) && 6 <= n <= 100 && p == r + 2 && *(p - 1) < 100 && *(p + 1) + 1 > -2147483647) ensures(x, reads_range(r, n)) {}   (*(p - 1) is r[1], *(p + 1) is r[3]: two keys)
    // twin: *(p - 1) both times
    const auto r5 = [=](Kit& k, bool same) -> const Expr*
    {
        Function* f {k.fn("w_r5", k.i32, {{"p", PI(k)}, {"r", PI(k)}, {"n", k.i32}})};
        const Expr* rr {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 1), fx(k, f, 2), 0, k.at())};
        const Expr* second {rdp(k, f, 0, "1", same ? ElemForm::Sub : ElemForm::Add)};
        const Expr* sum {k.add(second, N(k, "1"))};
        k.req(f, k.land(rr, k.land(k.ge_c(fx(k, f, 2), k.i32, "6"),
                                   k.land(k.le_c(fx(k, f, 2), k.i32, "100"),
                                          k.land(k.eq(fx(k, f, 0),
                                                      k.b.elem_addr(fx(k, f, 1), N(k, "2"), k.at(), ElemForm::Add)),
                                                 k.land(k.lt(rdp(k, f, 0, "1", ElemForm::Sub), N(k, "100")),
                                                        k.gt(sum, N(k, "-2147483647"))))))));
        k.ens(f, k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 1), fx(k, f, 2), 0, k.at()));
        f->body = k.blk({k.ret(N(k, "0"))});
        k.done(f);
        return sum;
    };
    lc("e2cb_r5_sign_class_fail",
       "requires(... p == r + 2 && *(p - 1) < 100 && *(p + 1) + 1 > -2147483647): *(p + 1) is r[3], not *(p - 1) (r[1]): the sum overflows (one overflow); a key that ignored the sign class would make them one ghost and verify",
       [=](Kit& k)
       {
           k.fail("overflow", r5(k, false)->loc);
       });
    lc("e2cb_r5_same_key_ok", "the same with *(p - 1) + 1 in the second place (one key, one ghost, < 100): verifies",
       [=](Kit& k)
       {
           r5(k, true);
       });
    // int r4(int *p, int n) requires(owns_range(p, n) && 3 <= n <= 100 && *(p + 1) < 100) ensures(x, owns_range(p, n) && ENS) { p[1] = 2147483647; return 0; }
    // ENS: `*(p + 1) + 1 > -2147483647` (the post value: overflows) or `old(*(p + 1)) + 1 > -2147483647` (the old value, < 100: holds)
    const auto r4 = [=](Kit& k, bool old_state) -> const Expr*
    {
        Function* f {k.fn("w_r4", k.i32, {{"p", PI(k)}, {"n", k.i32}})};
        const Expr* ro {k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at())};
        k.req(f, k.land(ro, k.land(k.ge_c(fx(k, f, 1), k.i32, "3"),
                                   k.land(k.le_c(fx(k, f, 1), k.i32, "100"),
                                          k.land(k.gt(rdp(k, f, 0, "1", ElemForm::Add), N(k, "0")),
                                                 k.lt(rdp(k, f, 0, "1", ElemForm::Add), N(k, "100")))))));
        const Expr* rd {rdp(k, f, 0, "1", ElemForm::Add)};
        const Expr* sum {k.add(old_state ? k.old(rd) : rd, N(k, "1"))};
        k.ens(f, k.land(k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at()),
                        k.gt(sum, N(k, "-2147483647"))));
        f->body = k.blk(
            {k.store(k.b.elem_addr(k.pn(f->param_var(0)), N(k, "1"), k.at()), N(k, "2147483647")), k.ret(N(k, "0"))});
        k.done(f);
        return sum;
    };
    lc("e2cb_r4_post_state_fail",
       "requires(owns_range(p, n) && *(p + 1) < 100) ensures(owns_range(p, n) && *(p + 1) + 1 > -2147483647) { p[1] = INT_MAX; }: the post value overflows (one overflow); a key that shared the old and the post ghost would verify",
       [=](Kit& k)
       {
           k.fail("overflow", r4(k, false)->loc);
       });
    lc("e2cb_r4_old_state_ok", "the same promising old(*(p + 1)) + 1 > -2147483647 (the old value, < 100): verifies",
       [=](Kit& k)
       {
           r4(k, true);
       });
    // ---- item 5 (audit round C-b): the wording of an element atom written `owns(*(p + i))` ----
    // void set_at(int *p, int i, int v) requires(0 <= i <= 99 && owns(*(p + i))) ensures(owns(*(p + i))) (bodiless);  user(int *q, int n) requires(0 <= n <= 3 && reads_range(q, 4)) { set_at(q, n, 5); }
    lc("e2cb_msg_deref_call_fail",
       "set_at(q, n, 5) with owns(*(p + i)) held as reads_range(q, 4): the message names the place as the callee wrote it, with the argument substituted: `*(q + n)`, not `q[n]`",
       [=](Kit& k)
       {
           Function* g {k.fn("set_at", k.vd, {{"p", PI(k)}, {"i", k.i32}, {"v", k.i32}})};
           const auto atom = [&]()
           {
               return k.b.text(k.b.range_atom(AtomKind::OwnsRange, fx(k, g, 0), N(k, "1"), 0, k.at(), fx(k, g, 1)),
                               "owns(*(p + i))");
           };
           k.req(g, k.land(k.range(fx(k, g, 1), k.i32, "0", "99"), atom()));
           k.ens(g, atom());
           k.trusted(g);
           k.done(g);
           Function* f {k.fn("user", k.vd, {{"q", PI(k)}, {"n", k.i32}})};
           k.req(f, k.land(k.range(fx(k, f, 1), k.i32, "0", "3"),
                           k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), N(k, "4"), 0, k.at())));
           k.ens(f, k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), N(k, "4"), 0, k.at()));
           const Expr* ce {k.call(g, {k.pn(f->param_var(0)), k.pn(f->param_var(1)), N(k, "5")})};
           f->body = k.blkc({k.es(ce)});
           k.done(f);
           k.fail_only("permission", ce->loc, 8U, 4U, "which needs to own `*(q + n)`, without owning it");
       });
    // void bad(int *p, int i) requires(0 <= i <= 99 && owns(*(p + i))) ensures(owns(*(p + i))) { drop(p + i); }   drop requires owns(*x), no ensures
    lc("e2cb_msg_deref_return_fail",
       "bad gives away *(p + i): the return's row names the element as written, `*(p + i)`",
       [=](Kit& k)
       {
           Function* drop {k.fn("drop", k.vd, {{"x", PI(k)}})};
           k.req(drop, k.b.atom(AtomKind::Owns, fx(k, drop, 0), 0, k.at()));
           drop->body = k.blk({});
           k.done(drop);
           Function* f {k.fn("bad", k.vd, {{"p", PI(k)}, {"i", k.i32}})};
           const auto atom = [&]()
           {
               return k.b.text(k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "1"), 0, k.at(), fx(k, f, 1)),
                               "owns(*(p + i))");
           };
           k.req(f, k.land(k.range(fx(k, f, 1), k.i32, "0", "99"), atom()));
           k.ens(f, atom());
           f->body = k.blk({k.es(k.call(drop, {k.b.elem_addr(k.pn(f->param_var(0)), k.pn(f->param_var(1)), k.at())}))});
           k.done(f);
           k.fail_only("permission", f->end_loc, 6U, 0U, "`*(p + i)`");
       });
    // void fill(int *p [[must_init]], int i) requires(0 <= i <= 99 && owns(p[i])) ensures(owns(p[i])) {}: the element is not written
    lc("e2cb_msg_must_init_element_fail",
       "an element atom on a must_init parameter that the body does not write: the postcondition says `returns without initializing `p[i]``, not `every element of`",
       [=](Kit& k)
       {
           Function* f {k.fn("fill", k.vd, {{"p", PI(k)}, {"i", k.i32}})};
           f->params[0].init = InitMarker::MustInit;
           const auto atom = [&]()
           {
               return k.b.text(k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "1"), 0, k.at(), fx(k, f, 1)),
                               "owns(p[i])");
           };
           k.req(f, k.land(k.range(fx(k, f, 1), k.i32, "0", "99"), atom()));
           k.ens(f, atom());
           f->body = k.blk({});
           k.done(f);
           k.fail_only("postcondition", f->end_loc, 1U, 0U, "returns without initializing `p[i]`, which");
       });
    // void set_at(int *p, int i, int v) requires(0 <= i <= 99 && owns(p[i])) ensures(owns(p[i])) (bodiless);  void user() { int a[4]; set_at(&a[0], 1, 5); }
    lc("e2cb_msg_uninitialized_element_fail",
       "set_at(&a[0], 1, 5) over an array a that was never written: the `uninitialized` row names the CALLER's place `a[1]` and not `every element of`",
       [=](Kit& k)
       {
           Function* g {k.fn("set_at", k.vd, {{"p", PI(k)}, {"i", k.i32}, {"v", k.i32}})};
           const auto atom = [&]()
           {
               return k.b.text(k.b.range_atom(AtomKind::OwnsRange, fx(k, g, 0), N(k, "1"), 0, k.at(), fx(k, g, 1)),
                               "owns(p[i])");
           };
           k.req(g, k.land(k.range(fx(k, g, 1), k.i32, "0", "99"), atom()));
           k.ens(g, atom());
           k.trusted(g);
           k.done(g);
           Function* f {k.fn("user", k.vd)};
           Var* a {f->new_local("a", k.prog.array_of(k.i32, 4U), k.at())};
           f->mark_address_taken(a);
           const Expr* ce {
               k.call(g, {k.b.text(k.b.elem_addr(k.addr(a), N(k, "0"), k.at()), "&a[0]"), N(k, "1"), N(k, "5")})};
           f->body = k.blkc({k.decl(a, nullptr), k.es(ce)});
           k.done(f);
           k.fail_only("uninitialized", ce->loc, 1U, 0U, "needs `a[1]` to have a value");
       });
    // ---- item 4 (audit round C-b, W1): an offset that is an operator expression over constants is held to the negative-constant rule by its VALUE (the front end does not fold it) ----
    // void f(int *p, int n) requires(owns_range(p + OFF, n)): OFF = `0 - 1`, `-(2 - 1)`; the element atom owns(p[0 - 1]) is the range of one
    const auto neg_off = [=](Kit& k, int form)
    {
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
        const Expr* off {form == 1 ? k.neg(k.sub(N(k, "2"), N(k, "1"))) : k.sub(N(k, "0"), N(k, "1"))};
        k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), form == 2 ? N(k, "1") : fx(k, f, 1), 0, k.at(), off));
        f->body = k.blk({});
        k.done(f);
    };
    rc("e2cb_offset_negative_expression", "the offset of a range permission atom is a negative constant",
       [=](Kit& k)
       {
           neg_off(k, 0);
       });
    rc("e2cb_offset_negative_unary_expression", "the offset of a range permission atom is a negative constant",
       [=](Kit& k)
       {
           neg_off(k, 1);
       });
    rc("e2cb_offset_negative_element_atom", "the offset of a range permission atom is a negative constant",
       [=](Kit& k)
       {
           neg_off(k, 2);
       });
    // int f(int *p, int n) requires(owns_range(p + (A - B), n) && 1 <= n <= 100) ensures(owns_range(p + (A - B), n)) { p[W] = 0; return 0; }
    const auto expr_off = [=](Kit& k, const char* a, const char* w) -> const Stmt*
    {
        Function* f {k.fn("f", k.i32, {{"p", PI(k)}, {"n", k.i32}})};
        const auto atom = [&]()
        {
            return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at(), k.sub(N(k, a), N(k, "1")));
        };
        k.req(f, k.land(atom(), k.land(k.ge_c(fx(k, f, 1), k.i32, "1"), k.le_c(fx(k, f, 1), k.i32, "100"))));
        k.ens(f, atom());
        const Stmt* w_st {k.store(k.b.elem_addr(k.pn(f->param_var(0)), N(k, w), k.at()), N(k, "0"))};
        f->body = k.blk({w_st, k.ret(N(k, "0"))});
        k.done(f);
        return w_st;
    };
    lc("e2cb_offset_expression_ok",
       "owns_range(p + (2 - 1), n) with p[1] = 0: the offset is the constant expression's value 1; accepted and verifies",
       [=](Kit& k)
       {
           expr_off(k, "2", "1");
       });
    lc("e2cb_offset_expression_three_ok", "owns_range(p + (3 - 1), n) with p[2] = 0 (`N - 1` with N == 3): verifies",
       [=](Kit& k)
       {
           expr_off(k, "3", "2");
       });
    lc("e2cb_offset_expression_below_fail",
       "owns_range(p + (2 - 1), n) with p[0] = 0: one below the range (the offset is read as 1, not 0): permission at the store",
       [=](Kit& k)
       {
           k.fail("permission", expr_off(k, "2", "0")->loc);
       });

    // ---- audit round C-c, V1: an offset built of constants alone whose value `eval_const` cannot give is refused, whatever its sign (the checker cannot say it is not negative) ----
    // void f(int *p, int n) requires(owns_range(p + (OFF), n)): OFF built by `mk`
    const auto unknown_off = [=](const char* name, const std::function<const Expr*(Kit&)>& mk, int form)
    {
        rc(name, "built of constants but its value is not one the checker can compute",
           [=](Kit& k)
           {
               Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
               k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), form == 1 ? N(k, "1") : fx(k, f, 1), 0, k.at(),
                                       mk(k)));
               f->body = k.blk({});
               k.done(f);
           });
    };
    // `-1 >> 1` and `-(1 << 3)` (a shift: unknown to `eval_const`)
    unknown_off(
        "e2cc_offset_shift_refused",
        [=](Kit& k)
        {
            return k.shr(k.neg(N(k, "1")), N(k, "1"));
        },
        0);
    unknown_off(
        "e2cc_offset_negated_shift_refused",
        [=](Kit& k)
        {
            return k.neg(k.shl(N(k, "1"), N(k, "3")));
        },
        0);
    // `(__int128)0 - 1` (a 128-bit operand)
    unknown_off(
        "e2cc_offset_int128_refused",
        [=](Kit& k)
        {
            return k.sub(k.b.convert(k.i128, N(k, "0"), true, k.at()), k.num(k.i128, "1"));
        },
        0);
    // C++: `QM + 0` for `enum E { QM = -1, QP = 1 }`: an enumerator inside an operator
    unknown_off(
        "e2cc_offset_enumerator_in_operator_refused",
        [=](Kit& k)
        {
            const Type e {k.en("E", 32, true, "-1", "1")};
            return k.add(k.b.convert(k.i32, k.num(e, "-1"), false, k.at()), N(k, "0"));
        },
        0);
    // the element atom owns(p[-1 >> 1]) is the range of one at the same offset
    unknown_off(
        "e2cc_offset_element_atom_shift_refused",
        [=](Kit& k)
        {
            return k.shr(k.neg(N(k, "1")), N(k, "1"));
        },
        1);
    // the text (S2 of the re-read): what to write, and the element atom's index named as the index; the atom's text as the encoder writes it (`owns(p[...])` is an element atom)
    rc("e2cc_offset_text_range_what_to_write",
       "the offset of a range permission atom is built of constants but its value is not one the checker can compute: write a number, an arithmetic expression of numbers (`2 - 1`), a macro for one, or a `constexpr` or `const` integer object",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at(),
                                   k.shr(k.neg(N(k, "1")), N(k, "1"))));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2cc_offset_text_element_index",
       "the index of an element permission atom is built of constants but its value is not one the checker can compute: write a number",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, k.b.text(k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), N(k, "1"), 0, k.at(),
                                            k.shr(k.neg(N(k, "1")), N(k, "1"))),
                             "owns(p[-1 >> 1])"));
           f->body = k.blk({});
           k.done(f);
       });
    // an offset with a parameter in it is not refused: int f(int *p, int n, int k) requires(1 <= k <= 2 && owns_range(p + (k - 1), n) && 1 <= n <= 100) ensures(owns_range(p + (k - 1), n)) {}
    lc("e2cc_offset_symbolic_ok",
       "owns_range(p + (k - 1), n) with 1 <= k <= 2: an offset that names a parameter is held by its shape row, not refused",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"p", PI(k)}, {"n", k.i32}, {"k", k.i32}})};
           const auto atom = [&]()
           {
               return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at(),
                                     k.sub(fx(k, f, 2), N(k, "1")));
           };
           k.req(f, k.land(k.range(fx(k, f, 2), k.i32, "1", "2"),
                           k.land(atom(), k.range(fx(k, f, 1), k.i32, "1", "100"))));
           k.ens(f, atom());
           f->body = k.blk({k.ret(N(k, "0"))});
           k.done(f);
       });
}

} // namespace
