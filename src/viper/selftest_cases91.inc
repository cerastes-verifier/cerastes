// (included by selftest.cpp) M4.7 session 6, record 0076 item 21: a table of function pointers, `K2 **`, as a parameter of a function type K1.  Cases `fnptr_tabparam*`:
// `int (*)(int (**t)(int), int i)` with a range atom over the table and a quantifier over its elements; `check_program` admits that shape alone.  Built with `FnSel` of
// selftest_cases80.inc and the table helpers of selftest_cases83.inc.
namespace {

// `int run_at(T *t, int i) requires reads_range(t, 2) && 0 <= i < 2 && forall(nn, t, 2) ensures reads_range(t, 2) && 1 <= r <= 200 { return t[i](1); }`, the implementer of K1;
// `int use() { T v[2] = {inc, other}; K1 p = run_at; int r = p(v, 1); check(1 <= r <= 200); return r; }`.  `short_type`: K1's contract leaves the quantifier out, so it
// gives less than `run_at` requires (function-type at the conversion)
void tabparam_case(Kit& k, bool short_type)
{
    const ArrKit a {arr_kit(k)};
    const Type pt {k.ptr(FnSel::ptr(a.t))};
    const auto two = [](Kit& kk)
    {
        return kk.num(kk.i32, "2");
    };
    const auto contract = [&](Kit& kk, Function* f, bool quantified)
    {
        kk.req(f, arr_range(kk, f, AtomKind::ReadsRange, 0, two(kk), 0));
        kk.req(f, kk.land(kk.ge_c(kk.F(f, 1), kk.i32, "0"), kk.le_c(kk.F(f, 1), kk.i32, "1")));
        if (quantified)
        {
            kk.req(f, arr_forall_nonnull(kk, a, 0, kk.F(f, 0), two(kk)));
        }
        kk.ens(f, arr_range(kk, f, AtomKind::ReadsRange, 0, two(kk), 0));
        kk.ens(f, kk.land(kk.ge_c(kk.R(f), kk.i32, "1"), kk.le_c(kk.R(f), kk.i32, "200")));
    };
    FnType* k1 {FnSel::type(k, "int (int (**)(int), int)", k.i32, {pt, k.i32},
                            [&](Kit& kk, Function* f)
                            {
                                contract(kk, f, !short_type);
                            })};
    Function* run {k.fn("run_at", k.i32, {{"a0", pt}, {"a1", k.i32}})};
    contract(k, run, true);
    arr_done(k, run, {k.ret(arr_call(k, a, k.deref(k.b.elem_addr(k.pv(run, 0), k.pv(run, 1), k.at())), "t[i]"))});
    Function* use {k.fn("use", k.i32)};
    Var* v {k.local(use, "v", arr_of(k, a, 2U))};
    use->mark_address_taken(v);
    v->zero_filled = true;
    const auto el = [&](const std::string& i)
    {
        return k.b.elem_addr(k.addr(v), k.num(k.i32, i), k.at());
    };
    const Var* p {k.local(use, "p", FnSel::ptr(k1))};
    SrcLoc site;
    const Stmt* convert {k.decl(p, FnSel::value(k, k1, run, &site))};
    const Var* r {k.local(use, "r", k.i32)};
    const Expr* through {k.call(k1->call, {el("0"), k.num(k.i32, "1"), k.b.text(k.v(p), "p")})};
    arr_done(k, use,
             {k.decl(v, nullptr), k.store(el("0"), FnSel::value(k, a.t, a.inc)),
              k.store(el("1"), FnSel::value(k, a.t, a.other)), convert, k.decl(r, through),
              k.chk(k.land(k.ge_c(k.v(r), k.i32, "1"), k.le_c(k.v(r), k.i32, "200"))), k.ret(k.v(r))});
    arr_end(k, a);
    FnSel::body(k, k1);
    if (short_type)
    {
        // the branch has two precondition rows at the conversion, `run_at`'s index bound (which the type gives) and its quantifier: the second fails
        k.fail_only("function-type", site, 2U, 1U, "[precondition]");
    }
}

// A function type with the result `ret` and the one parameter `p`, given the value type of `int (int)`; nothing converts to it and nothing calls through it
void tabparam_type_only(Kit& k, const std::function<Type(Kit&, Type)>& ret, const std::function<Type(Kit&, Type)>& p)
{
    const ArrKit a {arr_kit(k)};
    arr_end(k, a);
    FnSel::shell(k, "F", ret(k, FnSel::ptr(a.t)), {p(k, FnSel::ptr(a.t))});
}

void define_fnptr_table_param_cases()
{
    lc("fnptr_tabparam", "a function type with a table as parameter: the range atom and the quantifier of its contract",
       [](Kit& k)
       {
           tabparam_case(k, false);
       });
    lc("fnptr_tabparam_type_gives_less", "a type that does not state what its implementer needs of the table",
       [](Kit& k)
       {
           tabparam_case(k, true);
       });
    const auto as_int = [](Kit& k, Type)
    {
        return k.i32;
    };
    rc("fnptr_tabparam_rej_function_pointer", "signature mentions a pointer to a function",
       [=](Kit& k)
       {
           tabparam_type_only(k, as_int,
                              [](Kit&, Type fp)
                              {
                                  return fp;
                              });
       });
    rc("fnptr_tabparam_rej_deeper", "signature mentions a pointer to a function",
       [=](Kit& k)
       {
           tabparam_type_only(k, as_int,
                              [](Kit& kk, Type fp)
                              {
                                  return kk.ptr(kk.ptr(fp));
                              });
       });
    rc("fnptr_tabparam_rej_result", "signature mentions a pointer to a function",
       [](Kit& k)
       {
           tabparam_type_only(
               k,
               [](Kit& kk, Type fp)
               {
                   return kk.ptr(fp);
               },
               [](Kit& kk, Type)
               {
                   return kk.i32;
               });
       });
}

} // namespace
