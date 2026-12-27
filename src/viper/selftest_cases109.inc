// (included by selftest.cpp) M4.5e3 session 1, Part K (record 0082 items 3 and 5): the refusals that keep the read classes and the ghosts of a quantifier apart.
// `rc` is check_program's refusal; `ru` lowers a program check_program refuses, where the lowering's own backstop must report an internal error.
namespace {

void define_fqk_cases()
{
    // `cerastes_forall(q, a)`: for every `i`, `!(0 <= i && i < bound) || e >= 0`, `e` built over `i` and the argument
    using Read = std::function<const Expr*(Kit&, const Expr* i, const Expr* a)>;
    const auto quant = [](Kit& k, const Expr* arg, int bound, const Read& read) -> const Expr*
    {
        const Expr* i {k.b.bound(0, k.i32.int_type, "i", k.at())};
        const Expr* a {k.b.forall_arg(
            0, 0, arg->type.is_ptr() && arg->type.pointee->is_array() ? k.ptr(*arg->type.pointee->element) : arg->type,
            "a", k.at())};
        const Expr* in {k.land(k.ge_c(i, k.i32, "0"), k.lt(i, k.num(k.i32, std::to_string(bound))))};
        const Expr* body {k.lor(k.lnot(in), k.ge_c(read(k, i, a), k.i32, "0"))};
        return k.b.forall(0, k.i32.int_type, body, {arg}, "forall(q)", "q", k.at());
    };

    // A getter whose `requires` holds a quantified clause over its instance's pointer, applied to the result: the clause would be lowered over the result, and a
    // ghost's root is a formal or a global (the lowering once named the ghost of formal 0)
    const auto getter_at_result = [=](Kit& k)
    {
        const Type ip {k.ptr(k.i32)};
        Function* P {pred_make(k, "cell", ip)};
        Function* g {k.fn("get", k.i32, {{"h", ip}})};
        g->pure = true;
        const Expr* q {quant(k, k.F(g, 0), 0,
                             [](Kit& kk, const Expr* i, const Expr* a)
                             {
                                 return kk.deref(kk.b.elem_addr(a, i, kk.at()));
                             })};
        k.req(g, k.land(pred_inst(k, P, k.F(g, 0)), q));
        g->pure_body = k.b.unfolding(pred_inst(k, P, k.F(g, 0)), k.num(k.i32, "1"), "get(h)", k.at());
        k.done(g);
        Function* f {k.fn("f", ip, {{"z", ip}, {"p", ip}})};
        k.req(f, pred_inst(k, P, k.F(f, 1)));
        const Expr* applied {k.b.apply(g, {k.R(f)}, "get(r)", k.at())};
        k.ens(f, k.land(pred_inst(k, P, k.R(f)), k.eq(applied, k.num(k.i32, "1"))));
        f->body = k.blk({k.ret(k.pn(f->param_var(1)))});
        k.done(f);
    };
    rc("fqk_rej_getter_result_at_a_quantified_parameter",
       "is the result, and is a trailing argument of a quantified clause of the callee", getter_at_result);
    // The same program lowered past the checker: the class at the result files no ghost function in `f__wf`, and `forall_expr` ends there, not in the exception
    // of a quantifier with no trigger set
    ru("fqk_lower_getter_result_at_a_quantified_parameter", "the root of a quantified read's ghost function",
       getter_at_result);

    // `*(a - i)` under the quantifier of a `check`: the element is `a[-i]`, no read of the class of `a[i]` (`BadIndex`)
    rc("fqk_rej_check_subtracted_element", "an index that names the bound variable in another form",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* a {f->new_local("a", k.prog.array_of(k.i32, 4U), k.at())};
           f->mark_address_taken(a);
           std::vector<const Stmt*> st {k.decl(a, nullptr)};
           for (const char* j : {"0", "1", "2", "3"})
           {
               st.push_back(k.store(k.b.elem_addr(k.addr(a), k.num(k.i32, j), k.at()), k.num(k.i32, "1")));
           }
           st.push_back(k.chk(quant(k, k.addr(a), 2,
                                    [](Kit& kk, const Expr* i, const Expr* x)
                                    {
                                        return kk.deref(kk.b.elem_addr(x, i, kk.at(), ElemForm::Sub));
                                    })));
           f->body = k.blkc(std::move(st));
           k.done(f);
       });

    // `p[i][i]`: the bound variable twice, behind a load (`Unmatched`).  check_program refuses the read; the lowering's class walker must not take it for a read the
    // binder does not index
    ru("fqk_guard_read_names_the_bound_variable_twice", "is no class read reached lowering",
       [=](Kit& k)
       {
           const Type pp {k.ptr(k.ptr(k.i32))};
           Function* f {k.fn("f", k.vd, {{"p", pp}})};
           k.req(f, k.b.range_atom(AtomKind::ReadsRange, k.F(f, 0), k.num(k.i32, "2"), 0, k.at()));
           const Expr* q {quant(k, k.F(f, 0), 2,
                                [](Kit& kk, const Expr* i, const Expr* a)
                                {
                                    const Expr* row {kk.deref(kk.b.elem_addr(a, i, kk.at()))};
                                    return kk.deref(kk.b.elem_addr(row, i, kk.at()));
                                })};
           k.req(f, q);
           f->body = k.blk({});
           k.done(f);
       });
}

} // namespace
