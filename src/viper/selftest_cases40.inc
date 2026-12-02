// (included by selftest.cpp) M4.5e2 (record 0065), Part A: pointer arithmetic in code.  The cases are named `e2a_*`.
// Sub-step A1 (the form on an element address, the pointer difference node, their Builders and spellings), A2 (check_program: the forms are accepted in code alone, the
// type rules) and A0 (the traps); A3 and A4 add the rows.  The spelling of a node is read from the message that quotes it.
namespace {

// Sub-steps A1 and A2: the new forms in annotations (refused by check_program, an internal error if lowering is handed one) and in code (accepted by check_program; their rows are A3's
// and A4's, so lowering reports that they are not built yet).
void define_e2a_form_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto PI = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    auto index_with = [=](Kit& k, const char* idx_value, const char* idx_text)
    {
        const Expr* i {N(k, idx_value)};
        return idx_text[0] != '\0' ? k.b.text(i, idx_text) : i;
    };
    // void f(int *p, int *q) requires(<p form idx> == q) {}   the form in a contract
    auto in_requires = [=](Kit& k, ElemForm fm, const char* idx_value, const char* idx_text)
    {
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
        const Expr* p {k.b.text(k.F(f, 0), "p")};
        k.req(f, k.eq(k.b.elem_addr(p, index_with(k, idx_value, idx_text), k.at(), fm), k.F(f, 1)));
        f->body = k.blk({});
        k.done(f);
    };
    // void f(int *p, int *q) { check(<p form idx> == q); }   the form in a `check`
    auto in_check = [=](Kit& k, ElemForm fm, const char* idx_value, const char* idx_text)
    {
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
        const Expr* ea {k.b.elem_addr(k.pn(f->param_var(0)), index_with(k, idx_value, idx_text), k.at(), fm)};
        f->body = k.blk({k.chk(k.eq(ea, k.pn(f->param_var(1))))});
        k.done(f);
    };
    // `p - q` in a function body, with the pointer types and the result type as given
    auto diff_in_code = [=](Kit& k, Type pt, Type qt, Type result, bool null_q)
    {
        Function* f {k.fn("f", result, {{"p", pt}, {"q", qt}})};
        const Expr* q {null_q ? k.nul(pt) : k.pn(f->param_var(1))};
        f->body = k.blk({k.ret(k.b.ptr_diff(k.pn(f->param_var(0)), q, result, k.at()))});
        k.done(f);
    };
    // `p < q` (or another ordering) in a function body
    auto order_in_code = [=](Kit& k, BinaryOp op, Type pt, Type qt, bool null_q)
    {
        Function* f {k.fn("f", k.bl, {{"p", pt}, {"q", qt}})};
        const Expr* q {null_q ? k.nul(pt) : k.pn(f->param_var(1))};
        f->body = k.blk({k.ret(k.bin(op, k.pn(f->param_var(0)), q))});
        k.done(f);
    };
    // ---- annotations refuse the new forms (check_program), quoting the Builder's spelling; lowering would otherwise read them as a subscript ----
    rc("e2a_a2_add_in_requires_refused", "the address `p + 1` of an array element in an annotation is not accepted yet",
       [=](Kit& k)
       {
           in_requires(k, ElemForm::Add, "1", "");
       });
    rc("e2a_a2_sub_in_check_refused", "the address `p - 2` of an array element in an annotation is not accepted yet",
       [=](Kit& k)
       {
           in_check(k, ElemForm::Sub, "2", "");
       });
    rc("e2a_a1_add_spelling_name", "the address `p + n` of an array element",
       [=](Kit& k)
       {
           in_check(k, ElemForm::Add, "1", "n");
       });
    rc("e2a_a1_sub_spelling_compound", "the address `p - (n - 1)` of an array element",
       [=](Kit& k)
       {
           in_check(k, ElemForm::Sub, "1", "n - 1");
       });
    rc("e2a_a2_add_in_invariant_refused",
       "the address `p + 1` of an array element in an annotation is not accepted yet",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* ea {k.b.elem_addr(k.pn(f->param_var(0)), N(k, "1"), k.at(), ElemForm::Add)};
           f->body = k.blk({k.decl(i, N(k, "0")),
                            k.whl(k.lt(k.v(i), N(k, "2")), {k.cl(k.eq(ea, k.pn(f->param_var(1))))},
                                  {k.cl(k.sub(N(k, "2"), k.v(i)))}, k.blk({k.asg(i, k.add(k.v(i), N(k, "1")))}))});
           k.done(f);
       });
    rc("e2a_a2_diff_in_requires_refused", "a pointer difference `p - q` in an annotation is not accepted yet",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           k.req(f, k.eq(k.b.ptr_diff(k.b.text(k.F(f, 0), "p"), k.b.text(k.F(f, 1), "q"), k.i64, k.at()),
                         k.num(k.i64, "1")));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2a_a2_order_in_check_refused", "an ordering of pointers in an annotation is not accepted yet",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           f->body = k.blk({k.chk(k.lt(k.pn(f->param_var(0)), k.pn(f->param_var(1))))});
           k.done(f);
       });
    ru("e2a_a2_add_in_requires_reaches_lowering", "in an annotation reached lowering",
       [=](Kit& k)
       {
           in_requires(k, ElemForm::Add, "1", "");
       });
    ru("e2a_a2_sub_in_requires_reaches_lowering", "in an annotation reached lowering",
       [=](Kit& k)
       {
           in_requires(k, ElemForm::Sub, "1", "");
       });
    ru("e2a_a2_diff_in_requires_reaches_lowering", "pointer difference in an annotation reached lowering",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           k.req(f, k.eq(k.b.ptr_diff(k.F(f, 0), k.F(f, 1), k.i64, k.at()), k.num(k.i64, "1")));
           f->body = k.blk({});
           k.done(f);
       });
    ru("e2a_a2_order_in_requires_reaches_lowering", "ordering of pointers in an annotation reached lowering",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           k.req(f, k.lt(k.F(f, 0), k.F(f, 1)));
           f->body = k.blk({});
           k.done(f);
       });
    // ---- code accepts them: check_program takes the program and lowering says the rows are not built yet (sub-steps A3 and A4 replace these cases) ----
    // ---- the type rules (record 0065 items 2, 4 and 5) ----
    rc("e2a_a2_diff_different_types", "of pointers of different types",
       [=](Kit& k)
       {
           diff_in_code(k, PI(k), k.ptr(k.i64), k.i64, false);
       });
    rc("e2a_a2_diff_null_operand", "with the null constant as an operand",
       [=](Kit& k)
       {
           diff_in_code(k, PI(k), PI(k), k.i64, true);
       });
    rc("e2a_a2_diff_unsigned_result", "not a signed integer type",
       [=](Kit& k)
       {
           diff_in_code(k, PI(k), PI(k), k.u64, false);
       });
    rc("e2a_a2_diff_void_pointers", "no arithmetic, difference or ordering on `void *`",
       [=](Kit& k)
       {
           diff_in_code(k, k.ptr(k.vd), k.ptr(k.vd), k.i64, false);
       });
    rc("e2a_a2_order_null_operand", "with the null constant as an operand",
       [=](Kit& k)
       {
           order_in_code(k, BinaryOp::Le, PI(k), PI(k), true);
       });
    rc("e2a_a2_order_different_types", "of pointers of different types",
       [=](Kit& k)
       {
           order_in_code(k, BinaryOp::Gt, PI(k), k.ptr(k.i64), false);
       });
    rc("e2a_a2_order_pointer_with_integer", "both must be pointers",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.bl, {{"p", PI(k)}, {"n", k.i32}})};
           f->body = k.blk({k.ret(k.lt(k.pn(f->param_var(0)), k.pv(f, 1)))});
           k.done(f);
       });
    rc("e2a_a2_order_void_pointers", "no arithmetic, difference or ordering on `void *`",
       [=](Kit& k)
       {
           order_in_code(k, BinaryOp::Lt, k.ptr(k.vd), k.ptr(k.vd), false);
       });
    // `p + 1` over a `void *` and over a pointer to an array that is no row parameter (a local `int (*r)[3]`): the base is no accepted pointer
    rc("e2a_a2_add_void_pointer", "the address of an element of anything but a local array or a pointer to",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.vd)}})};
           Var* r {k.local(f, "r", k.ptr(k.vd))};
           f->body = k.blk({k.decl(r, k.b.elem_addr(k.pn(f->param_var(0)), N(k, "1"), k.at(), ElemForm::Add))});
           k.done(f);
       });
    rc("e2a_a2_add_pointer_to_array_local", "of a row of an array of arrays is not accepted",
       [=](Kit& k)
       {
           const Type row {k.ptr(k.prog.array_of(k.i32, 3U))};
           Function* f {k.fn("f", k.vd)};
           Var* r {k.local(f, "r", row)};
           Var* s {k.local(f, "s", row)};
           f->body = k.blk({k.decl(r, nullptr), k.decl(s, k.b.elem_addr(k.v(r), N(k, "1"), k.at(), ElemForm::Add))});
           k.done(f);
       });
}

// Sub-step A2b (the audit of every consumer of an element address's index, record 0065 item 2): a node of the form `Sub` reads as a subscript at any reader that takes `->b` as `+ b`.
// The readers reached from code honour the form or take no key (the Sequencer's `elem_key`, the copy relation's chain); the readers of an annotation are guarded by check_program (every
// annotation refuses the forms) and, as a backstop, by `deref`.  The cases here are the refusals.
void define_e2a_audit_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto PI = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    const char* const refused {"in an annotation is not accepted yet"};
    // void f(int *p, int *q) requires(owns(*(p + 1)))     the form as the operand of an atom
    rc("e2a_a2b_atom_on_sum_refused", refused,
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"q", PI(k)}})};
           const Expr* ea {k.b.elem_addr(k.b.text(k.F(f, 0), "p"), N(k, "1"), k.at(), ElemForm::Add)};
           k.req(f, k.b.atom(AtomKind::Owns, ea, 0, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2a_a2b_range_atom_at_difference_refused", refused,
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           const Expr* ea {k.b.elem_addr(k.b.text(k.F(f, 0), "p"), N(k, "1"), k.at(), ElemForm::Sub)};
           k.req(f, k.b.range_atom(AtomKind::OwnsRange, ea, k.F(f, 1), 0, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("e2a_a2b_ensures_refused", refused,
       [=](Kit& k)
       {
           Function* f {k.fn("f", PI(k), {{"p", PI(k)}})};
           k.ens(f, k.eq(k.R(f), k.b.elem_addr(k.b.text(k.F(f, 0), "p"), N(k, "1"), k.at(), ElemForm::Add)));
           f->body = k.blk({k.ret(k.pn(f->param_var(0)))});
           k.done(f);
       });
    // a read through the form in a contract: refused by check_program on the node, and lowering, handed the program, reports an internal error at the read
    rc("e2a_a2b_read_through_sum_refused", refused,
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           k.req(f, k.eq_c(k.deref(k.b.elem_addr(k.b.text(k.F(f, 0), "p"), N(k, "1"), k.at(), ElemForm::Add)), k.i32,
                           "0"));
           f->body = k.blk({});
           k.done(f);
       });
    ru("e2a_a2b_read_through_sum_reaches_lowering",
       "a read through `p + i` or `p - i` in an annotation reached lowering",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           k.req(f, k.eq_c(k.deref(k.b.elem_addr(k.b.text(k.F(f, 0), "p"), N(k, "1"), k.at(), ElemForm::Sub)), k.i32,
                           "0"));
           f->body = k.blk({});
           k.done(f);
       });
    // int m[2][3]; int (*r)[3] = m - 1;   the row `-1` of a matrix: no reader of a row's indexes takes it
    rc("e2a_a2b_row_difference_refused", "of a row of an array of arrays is not accepted",
       [=](Kit& k)
       {
           const Type row {k.prog.array_of(k.i32, 3U)};
           Function* f {k.fn("f", k.vd)};
           Var* m {f->new_local("m", k.prog.array_of(row, 2U), k.at())};
           f->mark_address_taken(m);
           const Expr* ea {k.b.elem_addr(k.addr(m), N(k, "1"), k.at(), ElemForm::Sub)};
           Var* r {k.local(f, "r", k.ptr(row))};
           f->body = k.blkc({k.decl(m, nullptr), k.decl(r, ea)});
           k.done(f);
       });
    // question 479: no arithmetic on a row pointer, `m + i` included; no difference and no ordering of two row pointers (the encoder rejects each at its C line: this is the backstop)
    // int m[2][3]; int (*r)[3] = m + 1;
    rc("e2a_a2b_row_sum_refused", "of a row of an array of arrays is not accepted",
       [=](Kit& k)
       {
           const Type row {k.prog.array_of(k.i32, 3U)};
           Function* f {k.fn("f", k.vd)};
           Var* m {f->new_local("m", k.prog.array_of(row, 2U), k.at())};
           f->mark_address_taken(m);
           const Expr* ea {k.b.elem_addr(k.addr(m), N(k, "1"), k.at(), ElemForm::Add)};
           Var* r {k.local(f, "r", k.ptr(row))};
           f->body = k.blkc({k.decl(m, nullptr), k.decl(r, ea)});
           k.done(f);
       });
    // void f(int (*m)[3]) { m + 1; }   and  m - 1;   a row parameter's pointer
    const auto row_param_step = [=](Kit& k, ElemForm fm)
    {
        const Type row {k.ptr(k.prog.array_of(k.i32, 3U))};
        Function* f {k.fn("f", k.vd, {{"m", row}})};
        f->body = k.blk({k.es(k.b.elem_addr(k.pn(f->param_var(0)), N(k, "1"), k.at(), fm))});
        k.done(f);
    };
    rc("e2a_a2b_row_param_sum_refused", "of a row of an array of arrays is not accepted",
       [=](Kit& k)
       {
           row_param_step(k, ElemForm::Add);
       });
    rc("e2a_a2b_row_param_difference_refused", "of a row of an array of arrays is not accepted",
       [=](Kit& k)
       {
           row_param_step(k, ElemForm::Sub);
       });
    // void f(int (*m)[3], int (*n)[3]) { m - n; }   and  m < n;
    const auto row_param_pair = [=](Kit& k, bool difference)
    {
        const Type row {k.ptr(k.prog.array_of(k.i32, 3U))};
        Function* f {k.fn("f", difference ? k.i64 : k.bl, {{"m", row}, {"n", row}})};
        const Expr* v {difference ? k.b.ptr_diff(k.pn(f->param_var(0)), k.pn(f->param_var(1)), k.i64, k.at())
                                  : k.bin(BinaryOp::Lt, k.pn(f->param_var(0)), k.pn(f->param_var(1)))};
        f->body = k.blk({k.ret(v)});
        k.done(f);
    };
    rc("e2a_a2b_row_param_difference_of_two_refused",
       "a pointer to an array is the type of a row parameter and of nothing else",
       [=](Kit& k)
       {
           row_param_pair(k, true);
       });
    rc("e2a_a2b_row_param_ordering_refused", "a pointer to an array is the type of a row parameter and of nothing else",
       [=](Kit& k)
       {
           row_param_pair(k, false);
       });
}

// Sub-step A3 (record 0065 item 2 and item 3): `p + i`, `i + p` and `p - i` in code, built as an `ElemAddr` of the form `Add` or `Sub`: the rows of `&p[i]` in the same order (null, lifetime, then
// one `out-of-bounds` row with one past the end allowed), a named array drawing the bound row alone, the `Sub` offset an exact subtraction, and `*(p + i)` the element place (`len <= off`).
void define_e2a_address_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto PI = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    // an automatic array local of `count` elements of `element`, a cell declared without an initializer (`zero_filled`: every element is 0 and initialized)
    auto arr = [](Kit& k, Function* f, const char* name, Type element, unsigned long long count, bool zero_filled)
    {
        Var* x {f->new_local(name, k.prog.array_of(element, count), k.at())};
        f->mark_address_taken(x);
        x->zero_filled = zero_filled;
        return x;
    };
    auto sub_of = [](Kit& k, const Expr* base, const Expr* i)
    {
        return k.b.elem_addr(base, i, k.at(), ElemForm::Sub);
    };
    auto add_of = [](Kit& k, const Expr* base, const Expr* i)
    {
        return k.b.elem_addr(base, i, k.at(), ElemForm::Add);
    };
    auto subscript = [](Kit& k, const Expr* base, const Expr* i)
    {
        return k.b.elem_addr(base, i, k.at());
    };
    auto owned_param = [=](Kit& k, const char* name)
    {
        Function* f {k.fn("f", k.vd, {{name, PI(k)}})};
        const Expr* fp {k.b.text(k.F(f, 0), name)};
        k.req(f, k.b.atom(AtomKind::Owns, fp, 0, k.at()));
        k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), name), 0, k.at()));
        return f;
    };
    // int a[4] = {0}; int *p = a + 1; int *q = p + 2; int *r = q - 3; int *e = a + 4;  then r == &a[0], q == &a[3], and *q == 0
    lc("e2a_a3_add_sub_walk",
       "p = a + 1 (a named array: the bound row alone), q = p + 2 (a pointer: null, lifetime, bound), r = q - 3 (exact: offset 0), e = a + 4 (one past the end is formed): r is &a[0], q is &a[3] and *q is 0",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", k.i32, 4U, true)};
           Var* p {k.local(f, "p", PI(k))};
           Var* q {k.local(f, "q", PI(k))};
           Var* r {k.local(f, "r", PI(k))};
           Var* e {k.local(f, "e", PI(k))};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, add_of(k, k.addr(a), N(k, "1"))),
                             k.decl(q, add_of(k, k.pn(p), N(k, "2"))), k.decl(r, sub_of(k, k.pn(q), N(k, "3"))),
                             k.decl(e, add_of(k, k.addr(a), N(k, "4"))),
                             k.chk(k.land(k.eq(k.pn(r), subscript(k, k.addr(a), N(k, "0"))),
                                          k.eq(k.pn(q), subscript(k, k.addr(a), N(k, "3"))))),
                             k.chk(k.eq_c(k.deref(k.pn(q)), k.i32, "0"))});
           k.done(f);
       });
    lc("e2a_a3_add_named_past_fail",
       "int *p = a + 5 over int a[4]: beyond one past the end, reported at the address, in the words of the sum",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", k.i32, 4U, true)};
           Var* p {k.local(f, "p", PI(k))};
           const Expr* ea {add_of(k, k.addr(a), N(k, "5"))};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, ea)});
           k.done(f);
           k.fail("out-of-bounds", ea->loc, 1U, "", "forms `a + 5` before the start or beyond one past the end of `a`");
       });
    lc("e2a_a3_sub_named_before_fail",
       "int *p = a - 1 over int a[4]: before the start, reported at the address, in the words of the difference",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", k.i32, 4U, true)};
           Var* p {k.local(f, "p", PI(k))};
           const Expr* ea {sub_of(k, k.addr(a), N(k, "1"))};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, ea)});
           k.done(f);
           k.fail("out-of-bounds", ea->loc, 1U, "", "forms `a - 1` before the start or beyond one past the end of `a`");
       });
    // void f(int *p) requires(owns(*p)) ensures(owns(*p)) { int *q = p + 1; }   the object may end at p + 1 (one past the end is formed)
    lc("e2a_a3_add_param_one_past_ok",
       "p + 1 of a parameter that owns *p: the atom carries offset_of(p) < len(block_of(p)), so one past the end is formed",
       [=](Kit& k)
       {
           Function* f {owned_param(k, "p")};
           Var* q {k.local(f, "q", PI(k))};
           f->body = k.blk({k.decl(q, add_of(k, k.pn(f->param_var(0)), N(k, "1")))});
           k.done(f);
       });
    lc("e2a_a3_add_param_beyond_fail",
       "p + 2 of the same parameter: the object may end at p + 1, so p + 2 is beyond one past the end (out-of-bounds, the words of the sum, the object p points into)",
       [=](Kit& k)
       {
           Function* f {owned_param(k, "p")};
           Var* q {k.local(f, "q", PI(k))};
           const Expr* ea {add_of(k, k.pn(f->param_var(0)), N(k, "2"))};
           f->body = k.blk({k.decl(q, ea)});
           k.done(f);
           k.fail("out-of-bounds", ea->loc, 1U, "",
                  "forms `p + 2` before the start or beyond one past the end of the object `p` points into");
       });
    lc("e2a_a3_sub_param_before_fail",
       "p - 1 of a parameter that owns *p: p may be the first element, so p - 1 is before the start (out-of-bounds, the words of the difference)",
       [=](Kit& k)
       {
           Function* f {owned_param(k, "p")};
           Var* q {k.local(f, "q", PI(k))};
           const Expr* ea {sub_of(k, k.pn(f->param_var(0)), N(k, "1"))};
           f->body = k.blk({k.decl(q, ea)});
           k.done(f);
           k.fail("out-of-bounds", ea->loc, 1U, "",
                  "forms `p - 1` before the start or beyond one past the end of the object `p` points into");
       });
    // void f(int *p) { int *q = p + 0; }   p may be null (null-dereference) or dangle (lifetime): the first row is the null row, in the words of the sum
    lc("e2a_a3_add_null_fail",
       "p + 0 of a pointer parameter with no contract: p may be null (`adds to p, which may be null`) or dangle (lifetime)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           Var* q {k.local(f, "q", PI(k))};
           const Expr* ea {add_of(k, k.pn(f->param_var(0)), N(k, "0"))};
           f->body = k.blk({k.decl(q, ea)});
           k.done(f);
           k.fail("null-dereference", ea->loc, 1U, "", "adds to `p`, which may be null");
           k.fail_only("lifetime", ea->loc, 2U, 0U);
       });
    lc("e2a_a3_sub_null_fail", "p - 0 of a pointer parameter with no contract: the null row says `subtracts from p`",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
           Var* q {k.local(f, "q", PI(k))};
           const Expr* ea {sub_of(k, k.pn(f->param_var(0)), N(k, "0"))};
           f->body = k.blk({k.decl(q, ea)});
           k.done(f);
           k.fail("null-dereference", ea->loc, 1U, "", "subtracts from `p`, which may be null");
           k.fail_only("lifetime", ea->loc, 2U, 0U);
       });
    // int a[4] = {0}; int *p = a + 2; unsigned i (requires i <= <hi>); int *q = p - i;  the operand is exact: an unsigned 2 - i is 0 or more when i <= 2
    const auto unsigned_sub = [=](Kit& k, const char* hi) -> const Expr*
    {
        Function* f {k.fn("f", k.vd, {{"i", k.u32}})};
        k.req(f, k.le_c(k.F(f, 0), k.u32, hi));
        Var* a {arr(k, f, "a", k.i32, 4U, true)};
        Var* p {k.local(f, "p", PI(k))};
        Var* q {k.local(f, "q", PI(k))};
        const Expr* ea {sub_of(k, k.pn(p), k.b.text(k.pv(f, 0), "i"))};
        f->body = k.blkc({k.decl(a, nullptr), k.decl(p, add_of(k, k.addr(a), N(k, "2"))), k.decl(q, ea)});
        k.done(f);
        return ea;
    };
    lc("e2a_a3_sub_unsigned_ok",
       "p - i with an unsigned i <= 2 from a + 2: the offset is 2 - i, exactly, never 2 + (-i) with a conversion: it is 0 or more",
       [=](Kit& k)
       {
           unsigned_sub(k, "2");
       });
    lc("e2a_a3_sub_unsigned_fail",
       "the same with i <= 3: i == 3 gives offset -1 (out-of-bounds): the unsigned operand is not wrapped",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", unsigned_sub(k, "3")->loc);
       });
    // int a[4] = {0}; *(a + 1) = 5; check(a[1] == 5); the place `*(a + 1)` is the element 1: written and read as a place
    lc("e2a_a3_deref_add_named",
       "*(a + 1) = 5: the element place of a named array, then a[1] is 5 and *(a + 3 - 2) is 5 too",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", k.i32, 4U, true)};
           Var* x {k.local(f, "x", k.i32)};
           f->body = k.blkc({k.decl(a, nullptr), k.store(add_of(k, k.addr(a), N(k, "1")), N(k, "5")),
                             k.chk(k.eq_c(k.deref(subscript(k, k.addr(a), N(k, "1"))), k.i32, "5")),
                             k.decl(x, k.deref(sub_of(k, add_of(k, k.addr(a), N(k, "3")), N(k, "2")))),
                             k.chk(k.eq_c(k.v(x), k.i32, "5"))});
           k.done(f);
       });
    lc("e2a_a3_deref_add_one_past_fail",
       "int x = *(a + 4) over int a[4]: the place is one past the end, accessed: out-of-bounds (len <= off) at the read, in the words of the place `*(a + 4)`",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", k.i32, 4U, true)};
           Var* x {k.local(f, "x", k.i32)};
           const Expr* r {k.deref(add_of(k, k.addr(a), N(k, "4")))};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(x, r)});
           k.done(f);
           k.fail("out-of-bounds", r->loc, 1U, "", "reads `*(a + 4)`, whose index may be outside `a`");
       });
    lc("e2a_a3_deref_add_param_beyond_fail",
       "int x = *(p + 1) with owns(*p): the place may be one past the end: out-of-bounds at the read (the object `p` points into), not a permission row",
       [=](Kit& k)
       {
           Function* f {owned_param(k, "p")};
           Var* x {k.local(f, "x", k.i32)};
           const Expr* r {k.deref(add_of(k, k.pn(f->param_var(0)), N(k, "1")))};
           f->body = k.blk({k.decl(x, r)});
           k.done(f);
           k.fail("out-of-bounds", r->loc, 1U, "", "reads `*(p + 1)` outside the object `p` points into");
           k.fail("permission", r->loc);
       });
    // int *p; { int a[2]; p = a + 1; } int *q = p + 0;  the object ended: lifetime
    lc("e2a_a3_add_dead_fail",
       "p = a + 1 inside a block, then q = p + 0 after the block: the object ended, so the use of p is a lifetime error at the sum",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* p {k.local(f, "p", PI(k))};
           Var* q {k.local(f, "q", PI(k))};
           Var* a {arr(k, f, "a", k.i32, 2U, true)};
           const Expr* ea {add_of(k, k.pn(p), N(k, "0"))};
           f->body = k.blkc({k.decl(p, k.nul(PI(k))),
                             k.blkc({k.decl(a, nullptr), k.asg(p, add_of(k, k.addr(a), N(k, "1")))}), k.decl(q, ea)});
           k.done(f);
           k.fail_only("lifetime", ea->loc, 2U, 0U);
       });
    // int a[3] = {0}; int x = a[1] + (*(a + 1) = 3);   the same element named by a subscript and by a sum: one object, a write beside a read in one expression
    rc("e2a_a3_seq_add_same_element_refused", "unsequenced modification of",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", k.i32, 3U, true)};
           Var* x {k.local(f, "x", k.i32)};
           const Expr* read {k.deref(subscript(k, k.addr(a), N(k, "1")))};
           const Expr* write {k.b.store_expr(add_of(k, k.addr(a), N(k, "1")), N(k, "3"), k.at())};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(x, k.add(read, write))});
           k.done(f);
       });
    // int a[3] = {0}; int x = a[<read>] + (*(a - 0) = 3);   `a - 0` is the element 0: the Sequencer keeps no key for a difference, so the read of element 0 is the path-precise row's (unsequenced)
    const auto sub_seq = [=](Kit& k, const char* read_index) -> const Expr*
    {
        Function* f {k.fn("f", k.vd)};
        Var* a {arr(k, f, "a", k.i32, 3U, true)};
        Var* x {k.local(f, "x", k.i32)};
        const Expr* read {k.deref(subscript(k, k.addr(a), N(k, read_index)))};
        const Expr* write {k.b.store_expr(sub_of(k, k.addr(a), N(k, "0")), N(k, "3"), k.at())};
        f->body = k.blkc({k.decl(a, nullptr), k.decl(x, k.add(read, write))});
        k.done(f);
        return write;
    };
    lc("e2a_a3_seq_sub_other_element_ok",
       "x = a[1] + (*(a - 0) = 3): the element 1 is read and the element 0 written: two objects, no unsequenced row fails",
       [=](Kit& k)
       {
           sub_seq(k, "1");
       });
    lc("e2a_a3_seq_sub_same_element_fail",
       "x = a[0] + (*(a - 0) = 3): one element read and written in one expression: unsequenced, reported by the path-precise row (the Sequencer has no key for a difference)",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", sub_seq(k, "0")->loc, 1U, 0U);
       });
    // struct P { int x; int y; } v[3]; struct P *p = v + 1; struct P *q = p - 1;  check(q == &v[0])   a structure pointer is stepped by whole structures
    lc("e2a_a3_add_sub_struct_elements",
       "p = v + 1, q = p - 1 over struct P v[3]: a structure pointer moves by whole structures; q is &v[0] and p + 1 is &v[2]",
       [=](Kit& k)
       {
           StructType* S {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
           Function* f {k.fn("f", k.vd)};
           Var* v {f->new_local("v", k.prog.array_of(k.st(S), 3U), k.at())};
           f->mark_address_taken(v);
           Var* p {k.local(f, "p", k.ptr(k.st(S)))};
           Var* q {k.local(f, "q", k.ptr(k.st(S)))};
           Var* r {k.local(f, "r", k.ptr(k.st(S)))};
           f->body = k.blkc({k.decl(v, nullptr), k.decl(p, add_of(k, k.addr(v), N(k, "1"))),
                             k.decl(q, sub_of(k, k.pn(p), N(k, "1"))), k.decl(r, add_of(k, k.pn(p), N(k, "1"))),
                             k.chk(k.land(k.eq(k.pn(q), subscript(k, k.addr(v), N(k, "0"))),
                                          k.eq(k.pn(r), subscript(k, k.addr(v), N(k, "2")))))});
           k.done(f);
       });
}

// Sub-step A4 (record 0065 items 4 and 5): `p - q` and `p < q` (and the other orderings) of two pointers in code.  Rows, in this order: `lifetime` of each operand, one `pointer-comparison`
// row (both non-null, one block), then, for the difference, `overflow` of the result type.  The value is the offsets'.
void define_e2a_difference_cases()
{
    auto PI = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    auto arr = [](Kit& k, Function* f, const char* name, unsigned long long count)
    {
        Var* x {f->new_local(name, k.prog.array_of(k.i32, count), k.at())};
        f->mark_address_taken(x);
        x->zero_filled = true;
        return x;
    };
    auto at_ = [](Kit& k, const Var* a, const char* i)
    {
        return k.b.elem_addr(k.addr(a), k.num(k.i32, i), k.at());
    };
    auto diff = [](Kit& k, const Expr* p, const Expr* q, Type result)
    {
        return k.b.ptr_diff(p, q, result, k.at());
    };
    // int a[4] = {0}; int *p = &a[1]; int *q = &a[3]; long d = p - q; long e = q - p;  d == -2 && e == 2
    lc("e2a_a4_diff_walk", "p = &a[1], q = &a[3]: p - q is -2 and q - p is 2, two pointers into one array",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 4U)};
           Var* p {k.local(f, "p", PI(k))};
           Var* q {k.local(f, "q", PI(k))};
           Var* d {k.local(f, "d", k.i64)};
           Var* e {k.local(f, "e", k.i64)};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, at_(k, a, "1")), k.decl(q, at_(k, a, "3")),
                             k.decl(d, diff(k, k.pn(p), k.pn(q), k.i64)), k.decl(e, diff(k, k.pn(q), k.pn(p), k.i64)),
                             k.chk(k.land(k.eq_c(k.v(d), k.i64, "-2"), k.eq_c(k.v(e), k.i64, "2")))});
           k.done(f);
       });
    lc("e2a_a4_diff_wrong_value_fail", "the same with the claim d == 2 (it is -2): the check fails, the rows hold",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 4U)};
           Var* p {k.local(f, "p", PI(k))};
           Var* q {k.local(f, "q", PI(k))};
           Var* d {k.local(f, "d", k.i64)};
           const Stmt* c {k.chk(k.eq_c(k.v(d), k.i64, "2"))};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, at_(k, a, "1")), k.decl(q, at_(k, a, "3")),
                             k.decl(d, diff(k, k.pn(p), k.pn(q), k.i64)), c});
           k.done(f);
           k.fail("check", c->loc);
       });
    lc("e2a_a4_diff_two_arrays_fail",
       "p = &a[1], q = &b[1], d = p - q: two objects: the one-object row (pointer-comparison) fails, in the words of the difference",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 4U)};
           Var* b {arr(k, f, "b", 4U)};
           Var* p {k.local(f, "p", PI(k))};
           Var* q {k.local(f, "q", PI(k))};
           Var* d {k.local(f, "d", k.i64)};
           const Expr* df {diff(k, k.pn(p), k.pn(q), k.i64)};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(b, nullptr), k.decl(p, at_(k, a, "1")),
                             k.decl(q, at_(k, b, "1")), k.decl(d, df)});
           k.done(f);
           k.fail("pointer-comparison", df->loc, 1U, "", "subtracts `q` from `p`, which may not point into one object");
       });
    lc("e2a_a4_diff_null_operand_fail",
       "q = NULL (a variable holding it), d = p - q: the one-object row fails (a null operand is the same row as two blocks)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 4U)};
           Var* p {k.local(f, "p", PI(k))};
           Var* q {k.local(f, "q", PI(k))};
           Var* d {k.local(f, "d", k.i64)};
           const Expr* df {diff(k, k.pn(p), k.pn(q), k.i64)};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, at_(k, a, "1")), k.decl(q, k.nul(PI(k))), k.decl(d, df)});
           k.done(f);
           k.fail("pointer-comparison", df->loc);
       });
    // int *p; int *q; { int a[4]; p = &a[1]; q = &a[3]; } d = p - q;   the object ended: both operands fail their lifetime row
    lc("e2a_a4_diff_dead_fail",
       "p and q point into a block that ended: the first operand's lifetime row fails (Silicon assumes the failed row, and both pointers name one block, so the second operand's holds), and the one-object row holds",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* p {k.local(f, "p", PI(k))};
           Var* q {k.local(f, "q", PI(k))};
           Var* a {arr(k, f, "a", 4U)};
           Var* d {k.local(f, "d", k.i64)};
           const Expr* df {diff(k, k.pn(p), k.pn(q), k.i64)};
           f->body = k.blkc({k.decl(p, k.nul(PI(k))), k.decl(q, k.nul(PI(k))),
                             k.blkc({k.decl(a, nullptr), k.asg(p, at_(k, a, "1")), k.asg(q, at_(k, a, "3"))}),
                             k.decl(d, df)});
           k.done(f);
           k.fail("lifetime", df->a->loc);
       });
    // int a[200] = {0}; signed char d = &a[0] - &a[<hi>];  (the result type is a hand-built signed char: the overflow row of the result type, one side at a time)
    const auto narrow = [=](Kit& k, const char* hi) -> const Expr*
    {
        Function* f {k.fn("f", k.vd)};
        Var* a {arr(k, f, "a", 200U)};
        Var* p {k.local(f, "p", PI(k))};
        Var* q {k.local(f, "q", PI(k))};
        Var* d {k.local(f, "d", k.i8)};
        const Expr* df {diff(k, k.pn(p), k.pn(q), k.i8)};
        f->body = k.blkc({k.decl(a, nullptr), k.decl(p, at_(k, a, "0")), k.decl(q, at_(k, a, hi)), k.decl(d, df)});
        k.done(f);
        return df;
    };
    lc("e2a_a4_diff_overflow_ok",
       "p - q of a signed char result with the difference -100: it fits, the overflow row holds",
       [=](Kit& k)
       {
           narrow(k, "100");
       });
    lc("e2a_a4_diff_overflow_fail",
       "the same with the difference -150: it does not fit a signed char: the overflow row fails, and only it",
       [=](Kit& k)
       {
           k.fail("overflow", narrow(k, "150")->loc);
       });
    // ---- orderings ----
    // int a[4] = {0}; int *p = &a[1]; int *q = &a[3]; bool x1 = p < q; x2 = p <= q; x3 = p > q; x4 = p >= q; x5 = p <= p;   x1 && x2 && !x3 && !x4 && x5
    lc("e2a_a4_order_walk",
       "p = &a[1], q = &a[3]: p < q and p <= q hold, p > q and p >= q do not, and p <= p holds: the offsets are compared",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 4U)};
           Var* p {k.local(f, "p", PI(k))};
           Var* q {k.local(f, "q", PI(k))};
           Var* x1 {k.local(f, "x1", k.bl)};
           Var* x2 {k.local(f, "x2", k.bl)};
           Var* x3 {k.local(f, "x3", k.bl)};
           Var* x4 {k.local(f, "x4", k.bl)};
           Var* x5 {k.local(f, "x5", k.bl)};
           f->body = k.blkc(
               {k.decl(a, nullptr), k.decl(p, at_(k, a, "1")), k.decl(q, at_(k, a, "3")),
                k.decl(x1, k.lt(k.pn(p), k.pn(q))), k.decl(x2, k.le(k.pn(p), k.pn(q))),
                k.decl(x3, k.gt(k.pn(p), k.pn(q))), k.decl(x4, k.ge(k.pn(p), k.pn(q))),
                k.decl(x5, k.le(k.pn(p), k.pn(p))),
                k.chk(k.land(k.land(k.land(k.v(x1), k.v(x2)), k.land(k.lnot(k.v(x3)), k.lnot(k.v(x4)))), k.v(x5)))});
           k.done(f);
       });
    lc("e2a_a4_order_one_past_ok",
       "p = &a[1], e = &a[4] (one past the end): p < e holds and the rows hold: the end pointer is in the object",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 4U)};
           Var* p {k.local(f, "p", PI(k))};
           Var* e {k.local(f, "e", PI(k))};
           Var* x {k.local(f, "x", k.bl)};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, at_(k, a, "1")), k.decl(e, at_(k, a, "4")),
                             k.decl(x, k.lt(k.pn(p), k.pn(e))), k.chk(k.v(x))});
           k.done(f);
       });
    lc("e2a_a4_order_wrong_value_fail", "p = &a[1], q = &a[3], check(p > q): the claim is false, the rows hold",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 4U)};
           Var* p {k.local(f, "p", PI(k))};
           Var* q {k.local(f, "q", PI(k))};
           Var* x {k.local(f, "x", k.bl)};
           const Stmt* c {k.chk(k.v(x))};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, at_(k, a, "1")), k.decl(q, at_(k, a, "3")),
                             k.decl(x, k.gt(k.pn(p), k.pn(q))), c});
           k.done(f);
           k.fail("check", c->loc);
       });
    lc("e2a_a4_order_two_arrays_fail",
       "p = &a[1], q = &b[1], x = p < q: two objects: the one-object row fails, in the words of the comparison",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 4U)};
           Var* b {arr(k, f, "b", 4U)};
           Var* p {k.local(f, "p", PI(k))};
           Var* q {k.local(f, "q", PI(k))};
           Var* x {k.local(f, "x", k.bl)};
           const Expr* o {k.lt(k.pn(p), k.pn(q))};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(b, nullptr), k.decl(p, at_(k, a, "1")),
                             k.decl(q, at_(k, b, "1")), k.decl(x, o)});
           k.done(f);
           k.fail("pointer-comparison", o->loc, 1U, "",
                  "compares `p` and `q` for order, which may not point into one object");
       });
    lc("e2a_a4_order_null_operand_fail", "q = NULL (a variable holding it), x = p <= q: the one-object row fails",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", 4U)};
           Var* p {k.local(f, "p", PI(k))};
           Var* q {k.local(f, "q", PI(k))};
           Var* x {k.local(f, "x", k.bl)};
           const Expr* o {k.le(k.pn(p), k.pn(q))};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, at_(k, a, "1")), k.decl(q, k.nul(PI(k))), k.decl(x, o)});
           k.done(f);
           k.fail("pointer-comparison", o->loc);
       });
    lc("e2a_a4_order_dead_fail",
       "p and q point into a block that ended: x = p < q fails the first operand's lifetime row (the failed row is assumed, and both pointers name one block, so the second holds)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* p {k.local(f, "p", PI(k))};
           Var* q {k.local(f, "q", PI(k))};
           Var* a {arr(k, f, "a", 4U)};
           Var* x {k.local(f, "x", k.bl)};
           const Expr* o {k.lt(k.pn(p), k.pn(q))};
           f->body =
               k.blkc({k.decl(p, k.nul(PI(k))), k.decl(q, k.nul(PI(k))),
                       k.blkc({k.decl(a, nullptr), k.asg(p, at_(k, a, "1")), k.asg(q, at_(k, a, "3"))}), k.decl(x, o)});
           k.done(f);
           k.fail("lifetime", o->a->loc);
       });
}

// Sub-step A0 (record 0065 traps 1 and 2): arithmetic with a pointer operand is no `Binary`, and the Builders' update fallbacks no longer hand a pointer target the right-hand side
// (`p++` was `p = 1`): each is the ill-typed `p op rhs`, refused by name by check_program, and an internal error if it reaches lowering.
void define_e2a_trap_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto PI = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    const char* const named {"arithmetic on a pointer operand"};
    // void f() { int *q = NULL; <stmt on q>; }
    auto on_local = [=](Kit& k, const std::function<const Stmt*(Kit&, Var*)>& mk)
    {
        Function* f {k.fn("f", k.vd)};
        Var* q {k.local(f, "q", PI(k))};
        f->body = k.blk({k.decl(q, k.nul(PI(k))), mk(k, q)});
        k.done(f);
    };
    // void f() { int *c; int **pc = &c; <stmt on the cell c>; }  the cell is an address-taken pointer
    auto on_cell = [=](Kit& k, const std::function<const Stmt*(Kit&, const Expr*)>& mk)
    {
        Function* f {k.fn("f", k.vd)};
        Var* c {k.cell(f, "c", PI(k))};
        f->body = k.blkc({k.decl(c, k.nul(PI(k))), mk(k, k.addr(c))});
        k.done(f);
    };
    // Part B (record 0065 item 6) builds `p++`, `p--`, `p += i` and `p -= i` as pointer updates (the e2b_* cases); every OTHER operator on a pointer target stays the ill-typed `Binary`
    // that check_program refuses by name (these cases were the eight Builders' refusals of Part A's trap 2 until sub-step B1)
    rc("e2a_a0_compound_assign_multiply_pointer_refused", named,
       [=](Kit& k)
       {
           on_local(k,
                    [=](Kit& k2, Var* q)
                    {
                        return k2.b.compound_assign(q, BinaryOp::Mul, N(k2, "2"), k2.at());
                    });
       });
    rc("e2a_a0_compound_assign_shift_pointer_refused", named,
       [=](Kit& k)
       {
           on_local(k,
                    [=](Kit& k2, Var* q)
                    {
                        return k2.b.compound_assign(q, BinaryOp::Shl, N(k2, "1"), k2.at());
                    });
       });
    rc("e2a_a0_compound_assign_pointer_operand_refused", named,
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* q {k.local(f, "q", PI(k))};
           Var* r {k.local(f, "r", PI(k))};
           f->body = k.blk({k.decl(q, k.nul(PI(k))), k.decl(r, k.nul(PI(k))),
                            k.b.compound_assign(q, BinaryOp::Add, k.pn(r), k.at())});
           k.done(f);
       });
    rc("e2a_a0_compound_assign_expr_divide_pointer_refused", named,
       [=](Kit& k)
       {
           on_local(k,
                    [=](Kit& k2, Var* q)
                    {
                        return k2.es(k2.cmpE(q, BinaryOp::Div, N(k2, "2")));
                    });
       });
    rc("e2a_a0_cell_compound_store_bitand_refused", named,
       [=](Kit& k)
       {
           on_cell(k,
                   [=](Kit& k2, const Expr* a)
                   {
                       return k2.cstore(a, BinaryOp::BitAnd, N(k2, "1"));
                   });
       });
    rc("e2a_a0_cell_compound_store_expr_multiply_refused", named,
       [=](Kit& k)
       {
           on_cell(k,
                   [=](Kit& k2, const Expr* a)
                   {
                       return k2.es(k2.b.compound_store_expr(a, BinaryOp::Mul, N(k2, "3"), k2.at()));
                   });
       });
    // a hand-built `p + 1`, `p * 2` and `p - q` as a Binary (what an encoder mistake would build)
    auto binary_of = [=](Kit& k, BinaryOp op, bool second_pointer)
    {
        Function* f {k.fn("f", PI(k), {{"p", PI(k)}, {"q", PI(k)}})};
        const Expr* rhs {second_pointer ? k.pn(f->param_var(1)) : N(k, "1")};
        f->body = k.blk({k.ret(k.bin(op, k.pn(f->param_var(0)), rhs))});
        k.done(f);
    };
    rc("e2a_a0_binary_add_pointer_refused", named,
       [=](Kit& k)
       {
           binary_of(k, BinaryOp::Add, false);
       });
    rc("e2a_a0_binary_sub_pointers_refused", named,
       [=](Kit& k)
       {
           binary_of(k, BinaryOp::Sub, true);
       });
    ru("e2a_a0_binary_add_pointer_reaches_lowering", "pointer arithmetic reached lowering as a binary operation",
       [=](Kit& k)
       {
           binary_of(k, BinaryOp::Add, false);
       });
    ru("e2a_a0_binary_mul_pointer_reaches_lowering", "pointer arithmetic reached lowering as a binary operation",
       [=](Kit& k)
       {
           binary_of(k, BinaryOp::Mul, false);
       });
    ru("e2a_a0_binary_sub_pointers_reaches_lowering", "pointer arithmetic reached lowering as a binary operation",
       [=](Kit& k)
       {
           binary_of(k, BinaryOp::Sub, true);
       });
}

// The gaps of Part A's consumer audit (sub-step A2c): a `p - i` element beside an unsequenced access of the same element, in the copy relation, in a loop's derived base, as a call
// argument and as a returned value.
void define_e2a_gap_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    auto PI = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    auto arr = [](Kit& k, Function* f, const char* name, Type element, unsigned long long count, bool zero_filled)
    {
        Var* x {f->new_local(name, k.prog.array_of(element, count), k.at())};
        f->mark_address_taken(x);
        x->zero_filled = zero_filled;
        return x;
    };
    auto sub_of = [](Kit& k, const Expr* base, const Expr* i)
    {
        return k.b.elem_addr(base, i, k.at(), ElemForm::Sub);
    };
    auto add_of = [](Kit& k, const Expr* base, const Expr* i)
    {
        return k.b.elem_addr(base, i, k.at(), ElemForm::Add);
    };
    auto subscript = [](Kit& k, const Expr* base, const Expr* i)
    {
        return k.b.elem_addr(base, i, k.at());
    };
    const char* const refused_text {"in an annotation is not accepted yet"};
    // ---- the Sequencer: `p - i` over a pointer base keeps no key; the lowering's path-precise row must report what the Sequencer would have refused ----
    // int a[3] = {0}; int *p = a + 1; int kk = <init_k>; int x = <read> + (*(p - 1) = 3);  returns the write, where the failure is reported
    using Read = std::function<const Expr*(Kit&, Var*, Var*)>;
    const auto read_plus_write = [=](Kit& k, const char* init_k, const Read& read) -> const Expr*
    {
        Function* f {k.fn("f", k.vd)};
        Var* a {arr(k, f, "a", k.i32, 3U, true)};
        Var* p {k.local(f, "p", PI(k))};
        Var* kk {k.local(f, "kk", k.i32)};
        Var* x {k.local(f, "x", k.i32)};
        const Expr* w {k.b.store_expr(sub_of(k, k.pn(p), N(k, "1")), N(k, "3"), k.at())};
        f->body = k.blkc({k.decl(a, nullptr), k.decl(p, add_of(k, k.addr(a), N(k, "1"))), k.decl(kk, N(k, init_k)),
                          k.decl(x, k.add(read(k, p, kk), w))});
        k.done(f);
        return w;
    };
    lc("e2a_a2c_seq_sub_vs_subscript_fail",
       "x = p[-1] + (*(p - 1) = 3) with p == a + 1: one element read and written in one expression (the Sequencer keeps no key for a difference; the path-precise row reports it)",
       [=](Kit& k)
       {
           k.fail_only("unsequenced",
                       read_plus_write(k, "0",
                                       [=](Kit& k2, Var* p, Var*)
                                       {
                                           return k2.deref(subscript(k2, k2.pn(p), N(k2, "-1")));
                                       })
                           ->loc,
                       1U, 0U);
       });
    lc("e2a_a2c_seq_sub_vs_sub_fail",
       "x = *(p - 1) + (*(p - 1) = 3) with p == a + 1: the same element named by two differences: unsequenced",
       [=](Kit& k)
       {
           k.fail_only("unsequenced",
                       read_plus_write(k, "0",
                                       [=](Kit& k2, Var* p, Var*)
                                       {
                                           return k2.deref(sub_of(k2, k2.pn(p), N(k2, "1")));
                                       })
                           ->loc,
                       1U, 0U);
       });
    lc("e2a_a2c_seq_sub_other_element_ok",
       "x = p[0] + (*(p - 1) = 3) with p == a + 1: the elements 1 and 0 are two objects: no unsequenced row fails",
       [=](Kit& k)
       {
           read_plus_write(k, "0",
                           [=](Kit& k2, Var* p, Var*)
                           {
                               return k2.deref(subscript(k2, k2.pn(p), N(k2, "0")));
                           });
       });
    lc("e2a_a2c_seq_sub_vs_symbolic_subscript_fail",
       "x = p[kk] + (*(p - 1) = 3) with kk == -1 and p == a + 1: the subscript names the element the difference writes: unsequenced",
       [=](Kit& k)
       {
           k.fail_only("unsequenced",
                       read_plus_write(k, "-1",
                                       [=](Kit& k2, Var* p, Var* kk)
                                       {
                                           return k2.deref(subscript(k2, k2.pn(p), k2.v(kk)));
                                       })
                           ->loc,
                       1U, 0U);
       });
    lc("e2a_a2c_seq_sub_vs_symbolic_subscript_ok",
       "the same with kk == 0: the subscript names the element 1, the difference the element 0: two objects",
       [=](Kit& k)
       {
           read_plus_write(k, "0",
                           [=](Kit& k2, Var* p, Var* kk)
                           {
                               return k2.deref(subscript(k2, k2.pn(p), k2.v(kk)));
                           });
       });
    // int a[3] = {0}; int *p = a + 1; *(p - 1) = p[<j>]++;   the statement form: the element 0 written, the element j read and written
    const auto store_postfix = [=](Kit& k, const char* j) -> SrcLoc
    {
        Function* f {k.fn("f", k.vd)};
        Var* a {arr(k, f, "a", k.i32, 3U, true)};
        Var* p {k.local(f, "p", PI(k))};
        const Expr* inc {k.b.inc_dec_store_expr(subscript(k, k.pn(p), N(k, j)), true, true, k.at())};
        const Stmt* st {k.store(sub_of(k, k.pn(p), N(k, "1")), inc)};
        f->body = k.blkc({k.decl(a, nullptr), k.decl(p, add_of(k, k.addr(a), N(k, "1"))), st});
        k.done(f);
        return st->loc;
    };
    // the integer analogue without a difference: int *p = a + 1; int kk = -1, jj = -1; p[kk] = p[jj]++;   two locals, two keys: only the lowering can see that one element is meant
    lc("e2a_a2c_seq_store_subscript_two_locals",
       "p[kk] = p[jj]++ with kk == jj == -1: the same element by two locals (no static key can tell)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", k.i32, 3U, true)};
           Var* p {k.local(f, "p", PI(k))};
           Var* kk {k.local(f, "kk", k.i32)};
           Var* jj {k.local(f, "jj", k.i32)};
           const Expr* inc {k.b.inc_dec_store_expr(subscript(k, k.pn(p), k.v(jj)), true, true, k.at())};
           const Stmt* st {k.store(subscript(k, k.pn(p), k.v(kk)), inc)};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, add_of(k, k.addr(a), N(k, "1"))), k.decl(kk, N(k, "-1")),
                             k.decl(jj, N(k, "-1")), st});
           k.done(f);
           k.fail_only("unsequenced", st->loc, 1U, 0U);
       });
    // the same on a NAMED array (a pre-Part-A shape): int a[3] = {0}; int kk = 1, jj = 1; a[kk] = a[jj]++;
    lc("e2a_a2c_seq_store_named_two_locals", "a[kk] = a[jj]++ with kk == jj == 1 on a named array",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", k.i32, 3U, true)};
           Var* kk {k.local(f, "kk", k.i32)};
           Var* jj {k.local(f, "jj", k.i32)};
           const Expr* inc {k.b.inc_dec_store_expr(subscript(k, k.addr(a), k.v(jj)), true, true, k.at())};
           const Stmt* st {k.store(subscript(k, k.addr(a), k.v(kk)), inc)};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(kk, N(k, "1")), k.decl(jj, N(k, "1")), st});
           k.done(f);
           k.fail_only("unsequenced", st->loc, 1U, 0U);
       });
    // a pointer base, the same constant element by a subscript on both sides: int *p = a + 1; p[-1] = p[-1]++;
    lc("e2a_a2c_seq_store_pointer_same_subscript", "p[-1] = p[-1]++ over a pointer base (no Sub)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {arr(k, f, "a", k.i32, 3U, true)};
           Var* p {k.local(f, "p", PI(k))};
           const Expr* inc {k.b.inc_dec_store_expr(subscript(k, k.pn(p), N(k, "-1")), true, true, k.at())};
           const Stmt* st {k.store(subscript(k, k.pn(p), N(k, "-1")), inc)};
           f->body = k.blkc({k.decl(a, nullptr), k.decl(p, add_of(k, k.addr(a), N(k, "1"))), st});
           k.done(f);
           k.fail_only("unsequenced", st->loc, 1U, 0U);
       });
    lc("e2a_a2c_seq_store_sub_postfix_other_ok",
       "*(p - 1) = p[0]++ with p == a + 1: the element 0 written with the old value of the element 1, which is incremented: two objects",
       [=](Kit& k)
       {
           store_postfix(k, "0");
       });
    lc("e2a_a2c_seq_store_sub_postfix_same_fail",
       "*(p - 1) = p[-1]++ with p == a + 1: the element 0 is written by the store and by the increment: unsequenced",
       [=](Kit& k)
       {
           k.fail_only("unsequenced", store_postfix(k, "-1"), 1U, 0U);
       });

    // ---- the copy relation: a `p - i` element of a named array's structures (the chain ends at the difference, so the guarded copy), and `(v + 0) + 1` (composed offsets) ----
    // struct P { int n; int a[3]; } v[2] (zero filled); v[<from>].n = 3; v[<from>].a[2] = 3; *dst = *src (the cell n by a store, the array member by ArrayCopy);
    // check((*dst).n == 3 && (*dst).a[2] == <want>);  `dst` and `src` build a fresh address expression of an element each time they are called
    using Elem = std::function<const Expr*(Kit&, Var*)>;
    const auto copy_case = [=](Kit& k, const char* from, const Elem& dst, const Elem& src, const char* dst_index,
                               const char* want) -> SrcLoc
    {
        StructType* P {k.strukt("P", {{"n", k.i32}, {"a", k.prog.array_of(k.i32, 3U)}})};
        Function* f {k.fn("f", k.vd)};
        Var* v {f->new_local("v", k.prog.array_of(k.st(P), 2U), k.at())};
        f->mark_address_taken(v);
        v->zero_filled = true;
        const auto cellp = [&](const Expr* e)
        {
            return k.b.member_addr(e, 0, k.at());
        };
        const auto arrp = [&](const Expr* e)
        {
            return k.b.member_addr(e, 1, k.at());
        };
        const Stmt* chk {k.chk(k.land(
            k.eq(k.deref(cellp(subscript(k, k.addr(v), N(k, dst_index)))), N(k, "3")),
            k.eq(k.deref(subscript(k, arrp(subscript(k, k.addr(v), N(k, dst_index))), N(k, "2"))), N(k, want))))};
        f->body = k.blkc({k.decl(v, nullptr), k.store(cellp(subscript(k, k.addr(v), N(k, from))), N(k, "3")),
                          k.store(subscript(k, arrp(subscript(k, k.addr(v), N(k, from))), N(k, "2")), N(k, "3")),
                          k.store(cellp(dst(k, v)), k.deref(cellp(src(k, v)))),
                          k.b.array_copy(arrp(dst(k, v)), arrp(src(k, v)), k.at()), chk});
        k.done(f);
        return chk->loc;
    };
    const Elem v1 {[=](Kit& k, Var* v)
                   {
                       return subscript(k, k.addr(v), N(k, "1"));
                   }};
    const Elem v0 {[=](Kit& k, Var* v)
                   {
                       return subscript(k, k.addr(v), N(k, "0"));
                   }};
    // `(v + 1) - 1`: the element 0 spelled as a difference of a sum; `(v + 0) + 1`: the element 1 as a sum of a sum
    const Elem v0_by_difference {[=](Kit& k, Var* v)
                                 {
                                     return sub_of(k, add_of(k, k.addr(v), N(k, "1")), N(k, "1"));
                                 }};
    const Elem v1_by_two_sums {[=](Kit& k, Var* v)
                               {
                                   return add_of(k, add_of(k, k.addr(v), N(k, "0")), N(k, "1"));
                               }};
    // question 480: the copy of an array member whose SOURCE is reached through `p + i` or `p - i` (at any depth) is refused by check_program: its Viper names a source slot outside the lint's
    // canonical chain.  (These were lowering cases `e2a_a2c_copy_source_by_difference`, its `_wrong_fail` twin and `e2a_a2c_copy_two_sums_one_element` until sub-step A2d.)
    const char* const copy_refused {"a copy of an array member from a place reached through"};
    rc("e2a_a2c_copy_source_by_difference_refused", copy_refused,
       [=](Kit& k)
       {
           copy_case(k, "0", v1, v0_by_difference, "1", "3");
       });
    rc("e2a_a2c_copy_source_two_sums_refused", copy_refused,
       [=](Kit& k)
       {
           copy_case(k, "1", v1, v1_by_two_sums, "1", "3");
       });
    rc("e2a_a2c_copy_source_by_sum_refused", copy_refused,
       [=](Kit& k)
       {
           copy_case(
               k, "1", v0,
               [=](Kit& k2, Var* v)
               {
                   return add_of(k2, k2.addr(v), N(k2, "1"));
               },
               "0", "3");
       });
    lc("e2a_a2c_copy_destination_by_difference",
       "*((v + 1) - 1) = v[1] over struct P v[2]: the destination is the element 0 spelled as a difference; the copy is v[1]'s",
       [=](Kit& k)
       {
           copy_case(k, "1", v0_by_difference, v1, "0", "3");
       });
    lc("e2a_a2c_copy_destination_by_difference_wrong_fail",
       "the same checking the array member's cell is 4: the check fails",
       [=](Kit& k)
       {
           k.fail("check", copy_case(k, "1", v0_by_difference, v1, "0", "4"));
       });
    lc("e2a_a2c_copy_destination_two_sums_one_element",
       "*((v + 0) + 1) = v[1] over struct P v[2]: the element 1 named twice, the destination by two sums (composed offsets, not rows of a matrix): an exact self-copy, the guarded one",
       [=](Kit& k)
       {
           copy_case(k, "1", v1_by_two_sums, v1, "1", "3");
       });
    // ---- a loop's derived base: the atoms of a contract name no difference (check_program refuses it), whatever the place under the atom ----
    // void f(int **pp) requires(owns(*(*pp - 1)))   the difference under a load
    rc("e2a_a2c_atom_place_sub_under_load_refused", refused_text,
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"pp", k.ptr(PI(k))}})};
           const Expr* inner {k.deref(k.b.text(k.F(f, 0), "pp"))};
           k.req(f, k.b.atom(AtomKind::Owns, k.b.elem_addr(inner, N(k, "1"), k.at(), ElemForm::Sub), 0, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    // struct P { int x; int y; }; void f(struct P *p) requires(owns((p - 1)->y))   the difference under a member step
    rc("e2a_a2c_atom_place_sub_under_member_refused", refused_text,
       [=](Kit& k)
       {
           StructType* S {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
           const Expr* e {k.b.elem_addr(k.b.text(k.F(f, 0), "p"), N(k, "1"), k.at(), ElemForm::Sub)};
           k.req(f, k.b.atom(AtomKind::Owns, k.b.member_addr(e, 1, k.at()), 0, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    // ---- a form as a call argument and as a returned value ----
    // void g(int *q) requires(owns(*q)) ensures(owns(*q) && *q == 5) { *q = 5; }
    // int a[3] = {0}; int *p = a + 1; g(p - 1); check(a[0] == 5 && a[1] == 0 && a[2] == 0);
    const auto call_sub = [=](Kit& k, const char* a0, const char* a1) -> SrcLoc
    {
        Function* g {k.fn("g", k.vd, {{"q", PI(k)}})};
        k.req(g, k.b.atom(AtomKind::Owns, k.b.text(k.F(g, 0), "q"), 0, k.at()));
        k.ens(g, k.land(k.b.atom(AtomKind::Owns, k.b.text(k.F(g, 0), "q"), 0, k.at()),
                        k.eq(k.deref(k.F(g, 0)), N(k, "5"))));
        g->body = k.blk({k.store(k.pn(g->param_var(0)), N(k, "5"))});
        k.done(g);
        Function* f {k.fn("f", k.vd)};
        Var* a {arr(k, f, "a", k.i32, 3U, true)};
        Var* p {k.local(f, "p", PI(k))};
        const Stmt* c {k.chk(k.land(k.eq(k.deref(subscript(k, k.addr(a), N(k, "0"))), N(k, a0)),
                                    k.eq(k.deref(subscript(k, k.addr(a), N(k, "1"))), N(k, a1))))};
        f->body = k.blkc({k.decl(a, nullptr), k.decl(p, add_of(k, k.addr(a), N(k, "1"))),
                          k.es(k.call(g, {sub_of(k, k.pn(p), N(k, "1"))})), c});
        k.done(f);
        return c->loc;
    };
    lc("e2a_a2c_call_argument_difference",
       "g(p - 1) with p == a + 1 and g writing 5 through its argument: the element 0 is 5, the element 1 is untouched",
       [=](Kit& k)
       {
           call_sub(k, "5", "0");
       });
    lc("e2a_a2c_call_argument_difference_wrong_fail",
       "the same checking a[1] == 5: g wrote the element 0 (the argument is p - 1, not p + 1 or p), so the check fails",
       [=](Kit& k)
       {
           k.fail("check", call_sub(k, "5", "5"));
       });
    lc("e2a_a2c_call_argument_difference_unwritten_fail", "the same checking a[0] == 0: g wrote it, so the check fails",
       [=](Kit& k)
       {
           k.fail("check", call_sub(k, "0", "0"));
       });
    // audit finding 1 (invariant 7): the call's permission message names the argument's place `*(p + 1)`, never `*p + 1`
    // void g(int *q) requires(owns(*q)) ensures(owns(*q)) {}   void f(int *p) requires(owns(*p)) ensures(owns(*p)) { g(<p + 1 | &p[1]>); }   (the cell one past the end is not held)
    const auto call_past = [=](Kit& k, bool arith) -> const Expr*
    {
        Function* g {k.fn("g", k.vd, {{"q", PI(k)}})};
        k.req(g, k.b.atom(AtomKind::Owns, k.b.text(k.F(g, 0), "q"), 0, k.at()));
        k.ens(g, k.b.atom(AtomKind::Owns, k.b.text(k.F(g, 0), "q"), 0, k.at()));
        g->body = k.blk({});
        k.done(g);
        Function* f {k.fn("f", k.vd, {{"p", PI(k)}})};
        k.req(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
        k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
        const Expr* arg {arith ? add_of(k, k.pn(f->param_var(0)), N(k, "1"))
                               : subscript(k, k.pn(f->param_var(0)), N(k, "1"))};
        const Expr* c {k.call(g, {arg})};
        f->body = k.blk({k.es(c)});
        k.done(f);
        return c;
    };
    lc("e2a_a2c_call_message_names_the_sum_place",
       "g(p + 1) with owns(*p): the cell one past the end is not held: the message says g needs to own `*(p + 1)`, in C's reading",
       [=](Kit& k)
       {
           const SrcLoc at {call_past(k, true)->loc};
           k.fail_only("permission", at, 10U, 2U, "needs to own `*(p + 1)`");
           k.fail_only("permission", at, 10U, 3U, "needs to own `*(p + 1)`");
       });
    lc("e2a_a2c_call_message_subscript_unchanged",
       "g(&p[1]) with owns(*p): the same call, spelled with a subscript: the message names `p[1]`, as before",
       [=](Kit& k)
       {
           const SrcLoc at {call_past(k, false)->loc};
           k.fail_only("permission", at, 10U, 2U, "needs to own `p[1]`");
           k.fail_only("permission", at, 10U, 3U, "needs to own `p[1]`");
       });
    // int *h(int *p) requires(owns(*p)) ensures(owns(*p)) { return p <form> <n>; }
    const auto return_form = [=](Kit& k, ElemForm fm, const char* n) -> const Expr*
    {
        Function* f {k.fn("h", PI(k), {{"p", PI(k)}})};
        k.req(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
        k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
        const Expr* ea {k.b.elem_addr(k.pn(f->param_var(0)), N(k, n), k.at(), fm)};
        f->body = k.blk({k.ret(ea)});
        k.done(f);
        return ea;
    };
    lc("e2a_a2c_return_sum_one_past_ok",
       "return p + 1 with owns(*p): one past the end is formed, and returned (the object is the caller's)",
       [=](Kit& k)
       {
           return_form(k, ElemForm::Add, "1");
       });
    lc("e2a_a2c_return_sum_beyond_fail",
       "return p + 2 with owns(*p): beyond one past the end, reported at the returned address",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", return_form(k, ElemForm::Add, "2")->loc, 1U, "",
                  "forms `p + 2` before the start or beyond one past the end of the object `p` points into");
       });
    lc("e2a_a2c_return_difference_before_fail",
       "return p - 1 with owns(*p): before the start, reported at the returned address",
       [=](Kit& k)
       {
           k.fail("out-of-bounds", return_form(k, ElemForm::Sub, "1")->loc, 1U, "",
                  "forms `p - 1` before the start or beyond one past the end of the object `p` points into");
       });
}

// Sub-step A5 (Flips P, record 0065 item 3): the `permission` row of a place reached by dereferencing a pointer value says that the pointer may be one past the end of its object.
// A pointer formed one past the end of the object a parameter owns is the case.  (The place by name and the element place keep their words: every older case shows them, byte for byte.)
void define_e2a_flip_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.num(k.i32, v);
    };
    // void f(int *p) requires(owns(*p)) ensures(owns(*p)) { int *q = p + 1; int x = *q; }
    lc("e2a_flipsp_read_one_past_the_end",
       "int *q = p + 1; int x = *q; with owns(*p): the read is a permission error, and the message says q may be one past the end of its object",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.i32)}})};
           k.req(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
           k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
           Var* q {k.local(f, "q", k.ptr(k.i32))};
           Var* x {k.local(f, "x", k.i32)};
           const Expr* use {k.deref(k.pn(q))};
           f->body = k.blkc(
               {k.decl(q, k.b.elem_addr(k.pn(f->param_var(0)), N(k, "1"), k.at(), ElemForm::Add)), k.decl(x, use)});
           k.done(f);
           k.fail(
               "permission", use->loc, 1U, "",
               "reads `*q` without owning it: the object it points to may have ended, or `q` may be one past the end of its object");
       });
    // void f(int *p) requires(owns(*p)) ensures(owns(*p)) { int *q = p + 1; *q = 1; }
    lc("e2a_flipsp_write_one_past_the_end",
       "int *q = p + 1; *q = 1; with owns(*p): the write is a permission error, and the message says q may be one past the end of its object",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.i32)}})};
           k.req(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
           k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
           Var* q {k.local(f, "q", k.ptr(k.i32))};
           const Stmt* st {k.store(k.pn(q), N(k, "1"))};
           f->body = k.blkc({k.decl(q, k.b.elem_addr(k.pn(f->param_var(0)), N(k, "1"), k.at(), ElemForm::Add)), st});
           k.done(f);
           k.fail(
               "permission", st->loc, 1U, "",
               "writes `*q` without owning it: the object it points to may have ended, or `q` may be one past the end of its object");
       });
    // struct P { int x; int y; }; void f(struct P *p) requires(owns(*p)) ensures(owns(*p)) { struct P *q = p + 1; int x = q->y; }
    lc("e2a_flipsp_member_one_past_the_end",
       "struct P *q = p + 1; int x = q->y; with owns(*p): the member read names q, the pointer whose object may end before it",
       [=](Kit& k)
       {
           StructType* S {k.strukt("P", {{"x", k.i32}, {"y", k.i32}})};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
           k.req(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
           k.ens(f, k.b.atom(AtomKind::Owns, k.b.text(k.F(f, 0), "p"), 0, k.at()));
           Var* q {k.local(f, "q", k.ptr(k.st(S)))};
           Var* x {k.local(f, "x", k.i32)};
           const Expr* use {k.deref(k.mem(k.pn(q), 1))};
           f->body = k.blkc(
               {k.decl(q, k.b.elem_addr(k.pn(f->param_var(0)), N(k, "1"), k.at(), ElemForm::Add)), k.decl(x, use)});
           k.done(f);
           k.fail(
               "permission", use->loc, 1U, "",
               "reads `q->y` without owning it: the object it points to may have ended, or `q` may be one past the end of its object");
       });
}

} // namespace

void define_e2a_cases()
{
    define_e2a_form_cases();
    define_e2a_address_cases();
    define_e2a_difference_cases();
    define_e2a_audit_cases();
    define_e2a_trap_cases();
    define_e2a_gap_cases();
    define_e2a_flip_cases();
}
