// (included by selftest.cpp) M4.5e3 session 5, Part A1 (record 0082 item 8): a trailing argument of a quantifier, whose parameter is no pointer, that reads memory
// (`fqc_*`).  Each program that verifies has a twin that fails at its own row; `rc` is check_program's refusal.
namespace {

void define_fqc_cases()
{
    const auto N = [](Kit& k, int v)
    {
        return k.num(k.i32, std::to_string(v));
    };
    const auto PI = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    const auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    // `struct S { int items[4]; int top; _Bool on; }`
    const auto s_type = [](Kit& k)
    {
        return k.strukt("S", {{"items", k.prog.array_of(k.i32, 4U)}, {"top", k.i32}, {"on", Type::bool_type()}});
    };
    // `base->items`, the member array itself; `base->top` and `base->on`, the reads; `base->items[idx]`
    const auto items = [](Kit& k, const Expr* base)
    {
        return k.b.text(k.mem(base, 0), "p->items");
    };
    const auto top = [](Kit& k, const Expr* base)
    {
        return k.leaf(base, 1);
    };
    const auto elem = [](Kit& k, const Expr* base, const Expr* idx)
    {
        return k.deref(k.b.elem_addr(k.mem(base, 0), idx, k.at()));
    };
    const auto owns_of = [](Kit& k, const Expr* ptr)
    {
        return k.b.atom(AtomKind::Owns, ptr, 0, k.at());
    };
    const auto reads_of = [](Kit& k, const Expr* ptr, int amount = 0)
    {
        return k.b.atom(AtomKind::Reads, ptr, amount, k.at());
    };
    // `cerastes_forall(all, args...)` over the one bound variable `i`; `body` receives `i` and the parameters of `all` in the order of `args`, a pointer to an array
    // as a pointer to its element
    using Body = std::function<const Expr*(Kit&, const Expr* i, const std::vector<const Expr*>& x)>;
    const auto quant = [](Kit& k, const std::vector<const Expr*>& args, const Body& body)
    {
        const Expr* i {k.b.bound(0, k.i32.int_type, "i", k.at())};
        std::vector<const Expr*> x;
        for (size_t j {0U}; j < args.size(); ++j)
        {
            const Type& t {args[j]->type};
            x.push_back(k.b.forall_arg(0, static_cast<int>(j),
                                       t.is_ptr() && t.pointee->is_array() ? k.ptr(*t.pointee->element) : t,
                                       j == 0U ? "a" : "n", k.at()));
        }
        const Expr* e {body(k, i, x)};
        return k.b.forall(0, k.i32.int_type, e, args, "forall(all)", "all", k.at());
    };
    const auto in = [=](Kit& k, const Expr* i, const Expr* n)
    {
        return k.land(k.ge_c(i, k.i32, "0"), k.lt(i, n));
    };
    const auto at = [](Kit& k, const Expr* x, const Expr* i)
    {
        return k.deref(k.b.elem_addr(x, i, k.at()));
    };
    // `0 <= i && i < n` implies `a[i] >= 0`
    const Body nonneg {[=](Kit& k, const Expr* i, const std::vector<const Expr*>& x)
                       {
                           return k.implies(in(k, i, x[1]), k.ge_c(at(k, x[0], i), k.i32, "0"));
                       }};
    // `0 <= i && i + 1 < n` implies `a[i] <= a[i + 1]`, or the reverse order
    const auto sorted = [=](bool reverse) -> Body
    {
        return [=](Kit& k, const Expr* i, const std::vector<const Expr*>& x)
        {
            const Expr* lo {at(k, x[0], i)};
            const Expr* hi {at(k, x[0], k.add(i, N(k, 1)))};
            const Expr* g {k.land(k.ge_c(i, k.i32, "0"), k.lt(i, k.sub(x[1], N(k, 1))))};
            return k.implies(g, reverse ? k.ge(lo, hi) : k.le(lo, hi));
        };
    };
    // `0 <= p->top && p->top <= hi`
    const auto top_in = [=](Kit& k, const Expr* base, int lo, int hi)
    {
        return k.land(k.ge_c(top(k, base), k.i32, std::to_string(lo)), k.le_c(top(k, base), k.i32, std::to_string(hi)));
    };
    // `nonneg(p->items, p->top)`
    const auto stack_fact = [=](Kit& k, const Expr* base)
    {
        return quant(k, {items(k, base), top(k, base)}, nonneg);
    };

    // ---- 1: the callee uses the clause: an element below the count is not negative ----
    const auto use_fact = [=](Kit& k, bool below)
    {
        const StructType* S {s_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
        const auto p = [&]()
        {
            return fx(k, f, 0);
        };
        k.req(f, k.land(k.land(reads_of(k, p()), top_in(k, p(), below ? 1 : 0, below ? 4 : 3)), stack_fact(k, p())));
        k.ens(f, reads_of(k, p()));
        const auto local = [&]()
        {
            return k.pn(f->param_var(0));
        };
        const Stmt* c {k.chk(k.ge_c(elem(k, local(), below ? N(k, 0) : top(k, local())), k.i32, "0"))};
        f->body = k.blk({c});
        k.done(f);
        if (!below)
        {
            k.fail("check", c->loc);
        }
    };
    lc("fqc_requires", "the element below the count is not negative",
       [=](Kit& k)
       {
           use_fact(k, true);
       });
    lc("fqc_requires_at_count_fail", "the element at the count is under no clause",
       [=](Kit& k)
       {
           use_fact(k, false);
       });

    // ---- 2: a caller establishes the clause ----
    const auto caller = [=](Kit& k, int second)
    {
        const StructType* S {s_type(k)};
        Function* h {k.fn("h", k.vd, {{"p", k.ptr(k.st(S))}})};
        k.req(h, k.land(k.land(reads_of(k, fx(k, h, 0)), top_in(k, fx(k, h, 0), 0, 4)), stack_fact(k, fx(k, h, 0))));
        k.ens(h, reads_of(k, fx(k, h, 0)));
        h->body = k.blk({});
        k.done(h);
        Function* f {k.fn("f", k.vd, {{"s", k.ptr(k.st(S))}})};
        k.req(f, owns_of(k, fx(k, f, 0)));
        k.ens(f, owns_of(k, fx(k, f, 0)));
        const auto s = [&]()
        {
            return k.pn(f->param_var(0));
        };
        const Stmt* w0 {k.store(k.b.elem_addr(k.mem(s(), 0), N(k, 0), k.at()), N(k, 1))};
        const Stmt* w1 {k.store(k.b.elem_addr(k.mem(s(), 0), N(k, 1), k.at()), N(k, second))};
        const Stmt* wt {k.lstore(s(), 1, N(k, 2))};
        const Expr* c {k.call(h, {s()})};
        f->body = k.blk({w0, w1, wt, k.es(c)});
        k.done(f);
        if (second < 0)
        {
            // the rows of `h`'s clauses at the call: the count's two bounds, then the quantifier
            k.fail_only("precondition", c->loc, 3U, 2U);
        }
    };
    lc("fqc_call", "two elements written, a count of 2: the callee's clause holds",
       [=](Kit& k)
       {
           caller(k, 1);
       });
    lc("fqc_call_fail", "an element below the count is -1",
       [=](Kit& k)
       {
           caller(k, -1);
       });

    // ---- 3 and 4: push and pop: the `ensures` reads the count of its own state ----
    // form 0: `p->items[p->top] = value; p->top++`; form 1: `p->top--`; form 2: `p->top++` with no write
    const auto stack_op = [=](Kit& k, int form, int value)
    {
        const StructType* S {s_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
        const auto p = [&]()
        {
            return fx(k, f, 0);
        };
        k.req(f, k.land(k.land(owns_of(k, p()), top_in(k, p(), form == 1 ? 1 : 0, form == 1 ? 4 : 3)),
                        stack_fact(k, p())));
        k.ens(f, k.land(k.land(owns_of(k, p()), top_in(k, p(), 0, 4)), stack_fact(k, p())));
        const auto l = [&]()
        {
            return k.pn(f->param_var(0));
        };
        std::vector<const Stmt*> body;
        if (form == 0)
        {
            body.push_back(k.store(k.b.elem_addr(k.mem(l(), 0), top(k, l()), k.at()), N(k, value)));
        }
        body.push_back(k.lstore(l(), 1, form == 1 ? k.sub(top(k, l()), N(k, 1)) : k.add(top(k, l()), N(k, 1))));
        const Stmt* r {k.ret(nullptr)};
        body.push_back(r);
        f->body = k.blk(body);
        k.done(f);
        if (form == 2 || value < 0)
        {
            // the rows at the return: the count's two bounds, then the quantifier
            k.fail_only("postcondition", r->loc, 3U, 2U);
        }
    };
    lc("fqc_push", "the pushed value is not negative: the clause holds over the new count",
       [=](Kit& k)
       {
           stack_op(k, 0, 1);
       });
    lc("fqc_push_fail", "-1 is pushed",
       [=](Kit& k)
       {
           stack_op(k, 0, -1);
       });
    lc("fqc_pop", "the count goes down: the clause holds",
       [=](Kit& k)
       {
           stack_op(k, 1, 1);
       });
    lc("fqc_count_changed_fail", "the count goes up with no write: the clause at entry says nothing of the new element",
       [=](Kit& k)
       {
           stack_op(k, 2, 1);
       });

    // ---- 5 and 6: a loop invariant over the count, which the body changes ----
    // form 0: `while (p->top > 0) p->top--;`; form 1: `while (p->top < 4) p->top++;`; form 2: form 0 with no clause in `requires`
    const auto loop = [=](Kit& k, int form)
    {
        const StructType* S {s_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
        const auto p = [&]()
        {
            return fx(k, f, 0);
        };
        const Expr* atoms {k.land(owns_of(k, p()), top_in(k, p(), 0, 4))};
        k.req(f, form == 2 ? atoms : k.land(atoms, stack_fact(k, p())));
        k.ens(f, owns_of(k, p()));
        const auto l = [&]()
        {
            return k.pn(f->param_var(0));
        };
        const Expr* inv {stack_fact(k, l())};
        const Clause user {k.cl(inv)};
        const Stmt* step {k.lstore(l(), 1, form == 1 ? k.add(top(k, l()), N(k, 1)) : k.sub(top(k, l()), N(k, 1)))};
        const Expr* c {form == 1 ? k.lt(top(k, l()), N(k, 4)) : k.gt(top(k, l()), N(k, 0))};
        const Expr* m {form == 1 ? k.sub(N(k, 4), top(k, l())) : top(k, l())};
        const Stmt* w {k.whl(c, {k.cl(top_in(k, l(), 0, 4)), user}, {k.cl(m)}, k.blk({step}))};
        f->body = k.blk({w});
        k.done(f);
        if (form == 1)
        {
            k.fail("invariant-preserved", user.loc);
        }
        else if (form == 2)
        {
            k.fail("invariant-entry", user.loc);
        }
    };
    lc("fqc_loop", "the body decrements the count: the invariant over it holds",
       [=](Kit& k)
       {
           loop(k, 0);
       });
    lc("fqc_loop_count_up_fail", "the body increments the count without a write",
       [=](Kit& k)
       {
           loop(k, 1);
       });
    lc("fqc_loop_entry_fail", "nothing gives the invariant at entry",
       [=](Kit& k)
       {
           loop(k, 2);
       });

    // ---- 7, 12 and 14: a `check` of a local structure and of a null pointer ----
    // `s.items[0] = 1; s.items[1] = second; (all four where the count asks for them) s.top = count; check(nonneg(s.items, s.top));`
    const auto check_local = [=](Kit& k, int second, int count, bool all)
    {
        const StructType* S {s_type(k)};
        Function* f {k.fn("f", k.vd)};
        Var* s {k.scell(f, "s", S)};
        std::vector<const Stmt*> body;
        body.push_back(k.decl(s, nullptr));
        const int written {all ? 4 : 2};
        for (int j {0}; j < written; ++j)
        {
            body.push_back(k.store(k.b.elem_addr(k.mem(k.addr(s), 0), N(k, j), k.at()), N(k, j == 1 ? second : 1)));
        }
        body.push_back(k.lstore(k.addr(s), 1, N(k, count)));
        const Expr* q {stack_fact(k, k.addr(s))};
        const Stmt* c {k.chk(q)};
        body.push_back(c);
        f->body = k.blkc(body);
        k.done(f);
        if (count > 4)
        {
            k.fail("out-of-bounds", q->loc);
        }
        else if (second < 0)
        {
            k.fail("check", c->loc);
        }
    };
    lc("fqc_check", "a check over s.top of a local structure",
       [=](Kit& k)
       {
           check_local(k, 1, 2, false);
       });
    lc("fqc_check_fail", "an element below the count is -1",
       [=](Kit& k)
       {
           check_local(k, -1, 2, false);
       });
    lc("fqc_check_whole", "a count read from memory that is the array's bound",
       [=](Kit& k)
       {
           check_local(k, 1, 4, true);
       });
    lc("fqc_check_past_bound_fail", "a count read from memory of 5 over int[4]",
       [=](Kit& k)
       {
           check_local(k, 1, 5, true);
       });

    // ---- 8: `*n` in a `requires`, and without its atom ----
    const auto requires_deref = [=](Kit& k, bool atom)
    {
        Function* f {k.fn("f", k.vd, {{"a", PI(k)}, {"n", PI(k)}})};
        const Expr* count {k.deref(fx(k, f, 1))};
        const Expr* range {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), N(k, 4), 0, k.at())};
        const Expr* q {quant(k, {fx(k, f, 0), count}, nonneg)};
        const Expr* bounded {k.le_c(k.deref(fx(k, f, 1)), k.i32, "4")};
        const Expr* held {k.ne(fx(k, f, 1), k.nul(PI(k)))};
        k.req(f, atom ? k.land(k.land(range, reads_of(k, fx(k, f, 1), 1)), k.land(bounded, q))
                      : k.land(k.land(range, held), q));
        f->body = k.blk({});
        k.done(f);
        if (!atom)
        {
            // `*n` is not held; the elements below a value that is not known lie anywhere
            k.fail("permission", count->loc);
            k.fail("permission", q->loc);
        }
    };
    lc("fqc_requires_deref", "a count `*n` under reads(*n)",
       [=](Kit& k)
       {
           requires_deref(k, true);
       });
    lc("fqc_requires_deref_unframed_fail", "a count `*n` with no atom on n",
       [=](Kit& k)
       {
           requires_deref(k, false);
       });

    // ---- 9: the same in a `check` ----
    const auto check_deref = [=](Kit& k, bool atom)
    {
        Function* f {k.fn("f", k.vd, {{"a", PI(k)}, {"n", PI(k)}})};
        const Expr* range {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), N(k, 4), 0, k.at())};
        const Expr* elements {k.ge_c(k.deref(k.b.elem_addr(fx(k, f, 0), N(k, 0), k.at())), k.i32, "0")};
        if (atom)
        {
            k.req(f, k.land(k.land(range, reads_of(k, fx(k, f, 1), 1)),
                            k.land(k.eq(k.deref(fx(k, f, 1)), N(k, 1)), elements)));
        }
        else
        {
            k.req(f, k.land(k.land(range, k.ne(fx(k, f, 1), k.nul(PI(k)))), elements));
        }
        const Expr* count {k.deref(k.pn(f->param_var(1)))};
        const Expr* q {quant(k, {k.pn(f->param_var(0)), count}, nonneg)};
        const Stmt* c {k.chk(q)};
        f->body = k.blk({c});
        k.done(f);
        if (!atom)
        {
            // `*n` is not held; then the rows of the elements below its value: the value field's fails and ends the path, the flag field's follows it
            k.fail("permission", count->loc);
            k.fail_only("permission", q->loc, 2U, 0U);
        }
    };
    lc("fqc_check_deref", "a check whose count is `*n`, held",
       [=](Kit& k)
       {
           check_deref(k, true);
       });
    lc("fqc_check_deref_unframed_fail", "`*n` with no atom on n",
       [=](Kit& k)
       {
           check_deref(k, false);
       });

    // ---- 10: a global scalar as the count ----
    const auto check_global = [=](Kit& k, bool zero)
    {
        Global* g {k.prog.add_global("g", k.i32, k.at(), nullptr)};
        Function* f {k.fn("f", k.vd, {{"a", PI(k)}})};
        const Expr* range {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), N(k, 4), 0, k.at())};
        const Expr* held {k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 1, k.at())};
        const Expr* value {k.deref(k.b.global_addr(g, k.at()))};
        const Expr* about {zero ? k.eq(value, N(k, 0)) : k.land(k.ge_c(value, k.i32, "0"), k.le_c(value, k.i32, "4"))};
        k.req(f, k.land(k.land(range, held), about));
        k.ens(f, k.b.global_atom(AtomKind::Owns, k.b.global_addr(g, k.at()), 1, k.at()));
        const Expr* q {quant(k, {k.pn(f->param_var(0)), k.deref(k.b.global_addr(g, k.at()))}, nonneg)};
        const Stmt* c {k.chk(q)};
        f->body = k.blk({c});
        k.done(f);
        if (!zero)
        {
            k.fail("check", c->loc);
        }
    };
    lc("fqc_check_global", "a global count that is 0",
       [=](Kit& k)
       {
           check_global(k, true);
       });
    lc("fqc_check_global_fail", "a global count in [0, 4] over unknown elements",
       [=](Kit& k)
       {
           check_global(k, false);
       });

    // ---- 11 and 13: an address-taken local and an element of a local array as the count ----
    const auto check_cell = [=](Kit& k, bool initialized)
    {
        Function* f {k.fn("f", k.vd, {{"a", PI(k)}})};
        const Expr* range {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), N(k, 4), 0, k.at())};
        k.req(f, k.land(range, k.ge_c(k.deref(k.b.elem_addr(fx(k, f, 0), N(k, 0), k.at())), k.i32, "0")));
        Var* n {k.cell(f, "n", k.i32)};
        const Stmt* d {k.decl(n, initialized ? N(k, 1) : nullptr)};
        const Expr* count {k.pn(n)};
        const Expr* q {quant(k, {k.pn(f->param_var(0)), count}, nonneg)};
        const Stmt* c {k.chk(q)};
        f->body = k.blkc({d, c});
        k.done(f);
        if (!initialized)
        {
            k.fail("uninitialized", count->loc);
        }
    };
    lc("fqc_check_cell", "a count in an address-taken local",
       [=](Kit& k)
       {
           check_cell(k, true);
       });
    lc("fqc_check_cell_uninitialized_fail", "the local holds no value",
       [=](Kit& k)
       {
           check_cell(k, false);
       });
    const auto check_null = [=](Kit& k, bool null)
    {
        const StructType* S {s_type(k)};
        Function* f {k.fn("f", k.vd, {{"a", PI(k)}, {"p", k.ptr(k.st(S))}})};
        const Expr* range {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), N(k, 4), 0, k.at())};
        k.req(f, k.land(k.land(range, reads_of(k, fx(k, f, 1), 1)), k.eq(top(k, fx(k, f, 1)), N(k, 0))));
        std::vector<const Stmt*> body;
        const Var* s {f->param_var(1)};
        if (null)
        {
            Var* z {k.local(f, "z", k.ptr(k.st(S)))};
            body.push_back(k.decl(z, k.nul(k.ptr(k.st(S)))));
            s = z;
        }
        const Expr* count {top(k, k.pn(s))};
        const Expr* q {quant(k, {k.pn(f->param_var(0)), count}, nonneg)};
        body.push_back(k.chk(q));
        f->body = k.blk(body);
        k.done(f);
        if (null)
        {
            k.fail("null-dereference", count->loc);
        }
    };
    lc("fqc_check_pointer", "a count read through a pointer variable",
       [=](Kit& k)
       {
           check_null(k, false);
       });
    lc("fqc_check_null_fail", "the pointer is null",
       [=](Kit& k)
       {
           check_null(k, true);
       });
    // `int m[2] = {1, 1}; check(nonneg(a, m[k]))` under `0 <= k && k < top_k`
    const auto check_element = [=](Kit& k, int below)
    {
        Function* f {k.fn("f", k.vd, {{"a", PI(k)}, {"k", k.i32}})};
        const Expr* range {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), N(k, 4), 0, k.at())};
        k.req(f, k.land(range, k.ge_c(k.deref(k.b.elem_addr(fx(k, f, 0), N(k, 0), k.at())), k.i32, "0")));
        k.req(f, k.land(k.ge_c(fx(k, f, 1), k.i32, "0"), k.lt(fx(k, f, 1), N(k, below))));
        Var* m {k.cell(f, "m", k.prog.array_of(k.i32, 2U))};
        std::vector<const Stmt*> body {k.decl(m, nullptr)};
        for (int j {0}; j < 2; ++j)
        {
            body.push_back(k.store(k.b.elem_addr(k.addr(m), N(k, j), k.at()), N(k, 1)));
        }
        const Expr* count {k.deref(k.b.elem_addr(k.addr(m), k.pn(f->param_var(1)), k.at()))};
        const Expr* q {quant(k, {k.pn(f->param_var(0)), count}, nonneg)};
        body.push_back(k.chk(q));
        f->body = k.blkc(body);
        k.done(f);
        if (below > 2)
        {
            k.fail("out-of-bounds", count->loc);
        }
    };
    lc("fqc_check_element", "a count in an element of a local array",
       [=](Kit& k)
       {
           check_element(k, 2);
       });
    lc("fqc_check_element_past_bound_fail", "the element's index may be past the bound",
       [=](Kit& k)
       {
           check_element(k, 3);
       });

    // ---- 15: two counts are two values ----
    const auto two_counts = [=](Kit& k, bool other)
    {
        const StructType* S {s_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}, {"q", k.ptr(k.st(S))}})};
        const auto p = [&]()
        {
            return fx(k, f, 0);
        };
        const auto q = [&]()
        {
            return fx(k, f, 1);
        };
        k.req(f, k.land(k.land(k.land(reads_of(k, p()), reads_of(k, q(), 1)),
                               k.land(top_in(k, p(), 0, 4), top_in(k, q(), 0, 4))),
                        stack_fact(k, p())));
        const auto l = [&](int j)
        {
            return k.pn(f->param_var(j));
        };
        const Expr* claim {quant(k, {items(k, l(0)), top(k, l(other ? 1 : 0))}, nonneg)};
        const Stmt* c {k.chk(claim)};
        f->body = k.blk({c});
        k.done(f);
        if (other)
        {
            k.fail("check", c->loc);
        }
    };
    lc("fqc_two_counts", "the clause over p->top is claimed over p->top",
       [=](Kit& k)
       {
           two_counts(k, false);
       });
    lc("fqc_two_counts_fail", "the clause over p->top gives nothing over q->top",
       [=](Kit& k)
       {
           two_counts(k, true);
       });

    // ---- 16: several read classes, the count in the guard ----
    const auto two_classes = [=](Kit& k, bool reverse)
    {
        const StructType* S {s_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
        const auto p = [&]()
        {
            return fx(k, f, 0);
        };
        k.req(f, k.land(k.land(reads_of(k, p()), top_in(k, p(), 0, 4)),
                        quant(k, {items(k, p()), top(k, p())}, sorted(false))));
        k.ens(f, k.land(reads_of(k, p()), quant(k, {items(k, p()), top(k, p())}, sorted(false))));
        const auto l = [&]()
        {
            return k.pn(f->param_var(0));
        };
        const Stmt* c {k.chk(quant(k, {items(k, l()), top(k, l())}, sorted(reverse)))};
        f->body = k.blk({c});
        k.done(f);
        if (reverse)
        {
            k.fail("check", c->loc);
        }
    };
    lc("fqc_two_classes", "a[i] <= a[i + 1] below a count from memory, in a contract and a check",
       [=](Kit& k)
       {
           two_classes(k, false);
       });
    lc("fqc_two_classes_fail", "the reverse order is not given",
       [=](Kit& k)
       {
           two_classes(k, true);
       });

    // ---- 17: arithmetic over the count keeps its row ----
    const auto arithmetic = [=](Kit& k, bool overflows)
    {
        const StructType* S {s_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
        const auto p = [&]()
        {
            return fx(k, f, 0);
        };
        const Expr* bound {nullptr};
        const Body body {[&](Kit& kk, const Expr* i, const std::vector<const Expr*>& x)
                         {
                             bound = kk.add(x[1], N(kk, overflows ? 2147483647 : 1));
                             return kk.implies(in(kk, i, x[1]), kk.le(at(kk, x[0], i), bound));
                         }};
        const Expr* q {quant(k, {items(k, p()), top(k, p())}, body)};
        k.req(f, k.land(k.land(reads_of(k, p()), top_in(k, p(), 1, 4)), q));
        f->body = k.blk({});
        k.done(f);
        if (overflows)
        {
            k.fail_with_note("overflow", q->loc, bound->loc.line);
        }
    };
    lc("fqc_arithmetic", "`a[i] <= n + 1` with a count from memory in [1, 4]",
       [=](Kit& k)
       {
           arithmetic(k, false);
       });
    lc("fqc_arithmetic_overflow_fail", "`a[i] <= n + INT_MAX` with a count of at least 1",
       [=](Kit& k)
       {
           arithmetic(k, true);
       });

    // ---- 18: the argument's own arithmetic ----
    const auto argument_sum = [=](Kit& k, bool bounded)
    {
        const StructType* S {s_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
        const auto p = [&]()
        {
            return fx(k, f, 0);
        };
        const Expr* sum {k.add(top(k, p()), N(k, 1))};
        const Body body {[=](Kit& kk, const Expr* i, const std::vector<const Expr*>& x)
                         {
                             return kk.implies(kk.land(in(kk, i, x[1]), kk.lt(i, N(kk, 4))),
                                               kk.ge_c(at(kk, x[0], i), kk.i32, "0"));
                         }};
        const Expr* atoms {bounded ? k.land(reads_of(k, p()), top_in(k, p(), 0, 3)) : reads_of(k, p())};
        k.req(f, k.land(atoms, quant(k, {items(k, p()), sum}, body)));
        f->body = k.blk({});
        k.done(f);
        if (!bounded)
        {
            k.fail("overflow", sum->loc);
        }
    };
    lc("fqc_argument_sum", "the argument `p->top + 1` with a bounded count",
       [=](Kit& k)
       {
           argument_sum(k, true);
       });
    lc("fqc_argument_sum_overflow_fail", "`p->top + 1` may overflow",
       [=](Kit& k)
       {
           argument_sum(k, false);
       });

    // ---- 19: a `bool` from memory as a guard ----
    const auto flag = [=](Kit& k, bool stated)
    {
        const StructType* S {s_type(k)};
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
        const auto p = [&]()
        {
            return fx(k, f, 0);
        };
        const Body body {[=](Kit& kk, const Expr* i, const std::vector<const Expr*>& x)
                         {
                             return kk.implies(kk.land(x[1], in(kk, i, N(kk, 4))),
                                               kk.ge_c(at(kk, x[0], i), kk.i32, "0"));
                         }};
        const Expr* atoms {stated ? k.land(reads_of(k, p()), k.leaf(p(), 2)) : reads_of(k, p())};
        k.req(f, k.land(atoms, quant(k, {items(k, p()), k.leaf(p(), 2)}, body)));
        k.ens(f, reads_of(k, p()));
        const Stmt* c {k.chk(k.ge_c(elem(k, k.pn(f->param_var(0)), N(k, 0)), k.i32, "0"))};
        f->body = k.blk({c});
        k.done(f);
        if (!stated)
        {
            k.fail("check", c->loc);
        }
    };
    lc("fqc_flag", "a `bool` member as the guard of the clause, and it holds",
       [=](Kit& k)
       {
           flag(k, true);
       });
    lc("fqc_flag_fail", "the member is not known to be true",
       [=](Kit& k)
       {
           flag(k, false);
       });

    // ======== the refusals of check_program ========
    // a read through a loaded pointer (question 1987): `*p->q`, the pointer `p->q` itself loaded from memory
    rc("fqc_rej_loaded_pointer", "reads through a loaded pointer",
       [=](Kit& k)
       {
           StructType* S {k.strukt("Q", {{"items", k.prog.array_of(k.i32, 4U)}, {"q", PI(k)}})};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
           k.req(f, quant(k, {items(k, fx(k, f, 0)), k.deref(k.leaf(fx(k, f, 0), 1))}, nonneg));
           f->body = k.blk({});
           k.done(f);
       });
    // `void f(struct S *p, int *q) requires(forall(all, p->items, argument))`
    const auto refused_argument =
        [=](const char* name, const char* text, const std::function<const Expr*(Kit&, Function*)>& argument)
    {
        rc(name, text,
           [=](Kit& k)
           {
               const StructType* S {s_type(k)};
               Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}, {"q", PI(k)}})};
               const Body body {[=](Kit& kk, const Expr* i, const std::vector<const Expr*>& x)
                                {
                                    return kk.implies(in(kk, i, N(kk, 4)), kk.ge_c(at(kk, x[0], i), kk.i32, "0"));
                                }};
               const Expr* n {argument(k, f)};
               k.req(f, quant(k, {items(k, fx(k, f, 0)), n}, body));
               f->body = k.blk({});
               k.done(f);
           });
    };
    rc("fqc_rej_pointer_argument", "a pointer argument of a quantifier that reads memory",
       [=](Kit& k)
       {
           StructType* S {k.strukt("Q", {{"q", PI(k)}})};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
           k.req(f, quant(k, {k.leaf(fx(k, f, 0), 0), N(k, 4)}, nonneg));
           f->body = k.blk({});
           k.done(f);
       });
    refused_argument("fqc_rej_application", "holds an application, a call, an atom",
                     [=](Kit& k, Function* f)
                     {
                         Function* h {k.prog.add_function("same", k.i32, k.at(), SrcLoc {})};
                         h->add_param("x", k.i32, k.at());
                         h->pure = true;
                         h->pure_body = k.F(h, 0);
                         k.done(h);
                         return k.b.apply(h, {top(k, fx(k, f, 0))}, "same(p->top)", k.at());
                     });
    refused_argument("fqc_rej_old_argument", "holds `old`",
                     [=](Kit& k, Function* f)
                     {
                         return k.old(top(k, fx(k, f, 0)));
                     });
    refused_argument("fqc_rej_atom_argument", "holds an application, a call, an atom",
                     [=](Kit& k, Function* f)
                     {
                         return k.bi(k.i32, k.land(reads_of(k, fx(k, f, 1)), k.ge_c(k.deref(fx(k, f, 1)), k.i32, "0")));
                     });
    const auto read_only_count = [=](const char* name, bool read_only, const char* text)
    {
        refused_argument(name, text,
                         [=](Kit& k, Function*)
                         {
                             Global* g {k.prog.add_global("limit", k.i32, k.at(), nullptr)};
                             g->read_only = read_only;
                             return k.deref(k.b.global_addr(g, k.at()));
                         });
    };
    read_only_count("fqc_rej_read_only", true, "a `const` object of static storage");
    // the quantifier in a `pure` function's contract
    rc("fqc_rej_pure_contract", "in the contract of a `pure` function",
       [=](Kit& k)
       {
           Function* f {k.fn("f", Type::bool_type(), {{"a", PI(k)}, {"n", PI(k)}})};
           f->pure = true;
           k.req(f, k.land(k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), N(k, 4), 0, k.at()),
                           quant(k, {fx(k, f, 0), k.deref(fx(k, f, 1))}, nonneg)));
           f->pure_body = k.yes();
           k.done(f);
       });
    // the contract of a function-pointer type: its two synthesized functions
    rc("fqc_rej_function_type", "a function-pointer type",
       [=](Kit& k)
       {
           const StructType* S {s_type(k)};
           const Type sp {k.ptr(k.st(S))};
           std::vector<Param> params(1U);
           params[0U].type = sp;
           params[0U].loc = k.at();
           FnType* t {k.prog.add_fn_type("void (*)(struct S *)", k.vd, params, k.at())};
           t->contracted = true;
           const auto routine = [&]()
           {
               Function* f {k.prog.add_function(t->c_name, t->ret, t->loc, t->loc)};
               f->add_param("a0", sp, t->loc);
               f->add_param("fp", Type::integer(t->value_type), t->loc);
               k.req(f, k.land(reads_of(k, fx(k, f, 0)), stack_fact(k, fx(k, f, 0))));
               return f;
           };
           t->ext = routine();
           t->ext->fn_ext = t;
           t->ext->trusted_reason = "a function this unit did not convert to `" + t->c_name + "`: another unit's proof";
           t->call = routine();
           t->call->fn_dispatch = t;
           // the dispatcher of a type that no function is converted to: `fnptr_ext(a0, fp);`
           const Expr* ext {k.b.call(
               t->ext, {k.b.local(t->call->param_var(0), t->loc), k.b.local(t->call->param_var(1), t->loc)}, t->loc)};
           t->call->body = k.b.block({k.b.expr_stmt(ext, t->loc)}, t->loc, t->loc);
           t->call->end_loc = t->loc;
           Clause c {k.b.binary(BinaryOp::Ne, k.b.text(k.b.formal(*t->call, 1, t->loc), "fp"), k.b.fn_null(t, t->loc),
                                t->loc),
                     t->loc};
           c.fn_nonnull = true;
           t->call->requires_.push_back(c);
       });

    // In a predicate.  `predicate_rules` refuses every predicate that holds a quantifier too (its one `requires` is the block atom, it has no `ensures` and no body), so
    // the site rule's `fn_->predicate` is a backstop behind it: the case matches the site rule's own text, which no other rule gives.
    rc("fqc_rej_predicate", "in the contract of a `pure` function, a predicate",
       [=](Kit& k)
       {
           Function* f {k.fn("f", Type::bool_type(), {{"p", PI(k)}})};
           f->predicate = true;
           k.req(f, k.b.atom(AtomKind::OwnsBlock, fx(k, f, 0), 0, k.at()));
           k.req(f, quant(k, {fx(k, f, 0), k.deref(fx(k, f, 0))}, nonneg));
           k.done(f);
       });
    // In a `CERASTES_KEEPS` condition there is no case: the site rule's `!in_keeps_` is a backstop that no program reaches.  `keeps_part` takes no quantifier in either
    // condition (a `Forall` is in neither of its two lists of node kinds) and `keeps_clause` returns before it walks them.

    // ---- the body's uses of the parameter ----
    // `requires(reads(*p) && forall(all, p->items, p->top, q))` with the body given; `ensures` instead where `post`
    const auto refused_body = [=](const char* name, const char* text, const Body& body, bool post)
    {
        rc(name, text,
           [=](Kit& k)
           {
               const StructType* S {s_type(k)};
               Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}, {"q", PI(k)}})};
               const auto atoms = [&]()
               {
                   return k.land(reads_of(k, fx(k, f, 0)), reads_of(k, fx(k, f, 1), 1));
               };
               const auto q = [&]()
               {
                   return quant(k, {items(k, fx(k, f, 0)), top(k, fx(k, f, 0)), fx(k, f, 1)}, body);
               };
               if (post)
               {
                   k.req(f, atoms());
                   k.ens(f, k.land(atoms(), q()));
               }
               else
               {
                   k.req(f, k.land(atoms(), q()));
               }
               f->body = k.blk({});
               k.done(f);
           });
    };
    const char* const index_text {"the body uses in an index"};
    const char* const old_text {"the body uses under `cerastes_old`"};
    refused_body(
        "fqc_rej_index_unindexed", index_text,
        [=](Kit& k, const Expr* i, const std::vector<const Expr*>& x)
        {
            return k.implies(in(k, i, N(k, 3)), k.le(at(k, x[0], i), at(k, x[0], x[1])));
        },
        false);
    refused_body(
        "fqc_rej_index_offset", index_text,
        [=](Kit& k, const Expr* i, const std::vector<const Expr*>& x)
        {
            return k.implies(in(k, i, N(k, 2)), k.ge_c(at(k, x[0], k.add(i, x[1])), k.i32, "0"));
        },
        false);
    refused_body(
        "fqc_rej_index_converted", index_text,
        [=](Kit& k, const Expr* i, const std::vector<const Expr*>& x)
        {
            // through a conversion and arithmetic: `a[(long)n - 1]`
            const Expr* index {k.sub(k.cv(k.i64, x[1]), k.num(k.i64, "1"))};
            return k.implies(in(k, i, N(k, 4)), k.le(at(k, x[0], i), at(k, x[0], index)));
        },
        false);
    refused_body(
        "fqc_rej_index_address", index_text,
        [=](Kit& k, const Expr* i, const std::vector<const Expr*>& x)
        {
            return k.implies(in(k, i, N(k, 4)), k.ne(x[2], k.b.elem_addr(x[2], x[1], k.at())));
        },
        false);
    refused_body(
        "fqc_rej_old_parameter", old_text,
        [=](Kit& k, const Expr* i, const std::vector<const Expr*>& x)
        {
            return k.implies(in(k, i, N(k, 4)), k.ge(at(k, x[0], i), k.old(x[1])));
        },
        true);
    refused_body(
        "fqc_rej_index_old", index_text,
        [=](Kit& k, const Expr* i, const std::vector<const Expr*>& x)
        {
            return k.implies(in(k, i, N(k, 4)), k.ge(at(k, x[0], i), k.old(at(k, x[0], x[1]))));
        },
        true);

    // A node of the body that the walk over the parameter's uses does not name, here the address of a global in `a[i] <= limit`.  The walk's default branch is a backstop:
    // the body's own list of node kinds in `expr` takes no other kind than the walk names but a quantifier, which is refused as nested, and this program is refused too by
    // the rule about what is read in a body.  The case matches the branch's own text.
    refused_body(
        "fqc_rej_body_unjudged", "whose uses of that argument are not judged",
        [=](Kit& k, const Expr* i, const std::vector<const Expr*>& x)
        {
            Global* g {k.prog.add_global("limit", k.i32, k.at(), nullptr)};
            return k.implies(in(k, i, N(k, 4)), k.le(at(k, x[0], i), k.deref(k.b.global_addr(g, k.at()))));
        },
        false);

    // ---- nodes that no encoder builds there ----
    // a write as the argument of a `check`'s quantifier
    rc("fqc_rej_argument_write", "holds an application, a call, an atom",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"a", PI(k)}, {"n", PI(k)}})};
           const Expr* range {k.b.range_atom(AtomKind::ReadsRange, fx(k, f, 0), N(k, 4), 0, k.at())};
           k.req(f, k.land(range, owns_of(k, fx(k, f, 1))));
           const Expr* write {k.b.compound_store_expr(k.pn(f->param_var(1)), BinaryOp::Add, N(k, 1), k.at())};
           const Stmt* c {k.chk(quant(k, {k.pn(f->param_var(0)), write}, nonneg))};
           f->body = k.blk({c});
           k.done(f);
       });
}

} // namespace
