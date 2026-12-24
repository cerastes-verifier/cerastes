// (included by selftest.cpp) M4.7 session 7, record 0076 item 19 (questions 824 and 828): a `static` local whose address leaves this file without a permission, beside a
// function without a body that hands something back, and a heap block in the `ensures` of such a function.  `static_leak_ok_*`: each point of the list of what does not
// let the address out, and each verifies; `static_leak_rej_*`: what `check_program` refuses behind the encoder.  Built with `sel_static` and its helpers of
// selftest_cases80.inc.
namespace {

// `int *get(void) ensures(r, r != NULL && owns(*r))`, declared only: it carries no atom of any `static` local
Function* leak_get(Kit& k)
{
    Function* get {k.fn("get", k.ptr(k.i32))};
    k.ens(get, k.land(k.ne(k.R(get), k.nul(k.ptr(k.i32))), k.b.atom(AtomKind::Owns, k.R(get), 0, k.at())));
    k.trusted(get);
    k.done(get);
    return get;
}

// `int *make(void) ensures(r, r == NULL || owns_block(r))`, declared only: a heap block, and no permission as an output atom
Function* leak_make(Kit& k)
{
    Function* make {k.fn("make", k.ptr(k.i32))};
    k.ens(make, k.lor(k.eq(k.R(make), k.nul(k.ptr(k.i32))), k.b.atom(AtomKind::OwnsBlock, k.R(make), -1, k.at())));
    k.trusted(make);
    k.done(make);
    return make;
}

// `void keep(void)` with the `static int n` whose implicit atom it holds; the caller gives the body
struct LeakKeep
{
    Function* keep {nullptr};
    Global* n {nullptr};
};

LeakKeep leak_keep(Kit& k)
{
    LeakKeep r;
    r.keep = k.fn("keep", k.vd);
    r.n = sel_static(k, r.keep);
    sel_implicit(k, r.keep, r.n, 0);
    return r;
}

// `int *g = get(); *g = 5;`: the permission that comes back
std::vector<const Stmt*> leak_use(Kit& k, Function* keep, const Function* get)
{
    const Var* g {k.local(keep, "g", k.ptr(k.i32))};
    return {k.decl(g, k.call(get, {})), k.store(k.v(g), k.num(k.i32, "5"))};
}

// `void bump(int *x) requires(owns(*x)) ensures(owns(*x)) { *x = 1; }`
Function* leak_bump(Kit& k, bool runs)
{
    Function* f {k.fn("bump", k.vd, {{"x", k.ptr(k.i32)}})};
    k.req(f, k.b.atom(AtomKind::Owns, k.F(f, 0), 0, k.at()));
    k.ens(f, k.b.atom(AtomKind::Owns, k.F(f, 0), 0, k.at()));
    f->body = k.blk({k.store(k.pv(f, 0), k.num(k.i32, "1"))});
    f->definition_runs = runs;
    k.done(f);
    return f;
}

// `void look(int *x) requires(reads(*x)) ensures(reads(*x))`, declared only, with or without the mark of a routine of the library
Function* leak_look(Kit& k, bool library)
{
    Function* f {k.fn("look", k.vd, {{"x", k.ptr(k.i32)}})};
    k.req(f, k.b.atom(AtomKind::Reads, k.F(f, 0), 0, k.at()));
    k.ens(f, k.b.atom(AtomKind::Reads, k.F(f, 0), 0, k.at()));
    k.trusted(f);
    f->vlibc_routine = library;
    k.done(f);
    return f;
}

// `keep` calls `bump(&n)` or `look(&n)` and takes what `get` hands back
void leak_call(Kit& k, const Function* callee)
{
    const LeakKeep s {leak_keep(k)};
    const Function* get {leak_get(k)};
    std::vector<const Stmt*> body {k.es(k.call(callee, {k.b.global_addr(s.n, k.at())}))};
    for (const Stmt* x : leak_use(k, s.keep, get))
    {
        body.push_back(x);
    }
    s.keep->body = k.blk(body);
    k.done(s.keep);
}

// `static int *here(void) ensures(r, r != NULL && owns(*r)) { return &n; }`, and `keep`, which writes through what it returns and takes what `get` hands back; with `lets_out`,
// `keep` returns that value
void leak_accessor(Kit& k, bool only_here, bool lets_out)
{
    Function* here {k.fn("here", k.ptr(k.i32))};
    Function* keep {k.fn("keep", lets_out ? k.ptr(k.i32) : k.vd)};
    Global* n {sel_static(k, here)};
    sel_implicit(k, keep, n, 0);
    sel_implicit(k, here, n, 0);
    k.ens(here, k.land(k.ne(k.R(here), k.nul(k.ptr(k.i32))), k.b.atom(AtomKind::Owns, k.R(here), 1, k.at())));
    here->body = k.blk({k.ret(k.b.global_addr(n, k.at()))});
    here->definition_runs = true;
    here->all_calls_here = only_here;
    k.done(here);
    const Function* get {leak_get(k)};
    std::vector<const Stmt*> body {leak_use(k, keep, get)};
    const Var* p {k.local(keep, "p", k.ptr(k.i32))};
    body.push_back(k.decl(p, k.call(here, {})));
    body.push_back(k.store(k.v(p), k.num(k.i32, "1")));
    if (lets_out)
    {
        body.push_back(k.ret(k.v(p)));
    }
    keep->body = k.blk(body);
    k.done(keep);
}

void define_static_leaks()
{
    lc("static_leak_ok_in_place",
       "a `static` local read, written and compared in place beside a declared-only function that hands back a permission: nothing leaves, and it verifies",
       [](Kit& k)
       {
           const LeakKeep s {leak_keep(k)};
           const Function* get {leak_get(k)};
           const auto n = [&]()
           {
               return k.b.global_addr(s.n, k.at());
           };
           std::vector<const Stmt*> body {leak_use(k, s.keep, get)};
           body.push_back(k.store(n(), k.num(k.i32, "1")));
           body.push_back(k.iff(k.ne(n(), k.nul(k.ptr(k.i32))), k.blk({k.store(n(), k.num(k.i32, "2"))})));
           body.push_back(k.chk(k.eq_c(k.deref(n()), k.i32, "2")));
           s.keep->body = k.blk(body);
           k.done(s.keep);
       });
    lc("static_leak_ok_variable",
       "pointer variables that keep the address (an initializer, an assigned value, the value of an assignment after a comma, a discarded value) and are only read and written through: it verifies",
       [](Kit& k)
       {
           const LeakKeep s {leak_keep(k)};
           const Function* get {leak_get(k)};
           const Var* p {k.local(s.keep, "p", k.ptr(k.i32))};
           const Var* q {k.local(s.keep, "q", k.ptr(k.i32))};
           std::vector<const Stmt*> body {leak_use(k, s.keep, get)};
           body.push_back(k.decl(p, k.b.global_addr(s.n, k.at())));
           body.push_back(k.decl(q, nullptr));
           body.push_back(k.es(k.v(p)));
           const Expr* kept {k.b.comma(k.b.assign_expr(q, k.v(p), k.at()), k.v(q), k.at())};
           body.push_back(k.store(kept, k.num(k.i32, "3")));
           body.push_back(k.chk(k.eq_c(k.deref(k.v(p)), k.i32, "3")));
           s.keep->body = k.blk(body);
           k.done(s.keep);
       });
    lc("static_leak_ok_param",
       "the address passed to a function with a body in this unit, whose parameter is only written through: it verifies",
       [](Kit& k)
       {
           leak_call(k, leak_bump(k, true));
       });
    lc("static_leak_ok_accessor",
       "a function that only this unit calls returns the address under `owns(*r)`, and its caller only writes through what it gets: it verifies",
       [](Kit& k)
       {
           leak_accessor(k, true, false);
       });
    lc("static_leak_ok_library", "the address passed to a routine of the library, which keeps nothing: it verifies",
       [](Kit& k)
       {
           leak_call(k, leak_look(k, true));
       });
    lc("static_leak_ok_ptr_diff",
       "the difference of two pointers is an integer: both operands are used in place, and it verifies",
       [](Kit& k)
       {
           const LeakKeep s {leak_keep(k)};
           const Function* get {leak_get(k)};
           const Var* d {k.local(s.keep, "d", k.i64)};
           std::vector<const Stmt*> body {leak_use(k, s.keep, get)};
           body.push_back(
               k.decl(d, k.b.ptr_diff(k.b.global_addr(s.n, k.at()), k.b.global_addr(s.n, k.at()), k.i64, k.at())));
           body.push_back(k.chk(k.eq_c(k.v(d), k.i64, "0")));
           s.keep->body = k.blk(body);
           k.done(s.keep);
       });
    lc("static_leak_ok_uncalled",
       "a `static` local whose address is returned, beside declared-only functions that give a permission and a heap block and that no body calls: they give this program nothing, and it verifies",
       [](Kit& k)
       {
           Function* keep {k.fn("keep", k.ptr(k.i32))};
           Global* n {sel_static(k, keep)};
           sel_implicit(k, keep, n, 0);
           keep->body = k.blk({k.ret(k.b.global_addr(n, k.at()))});
           k.done(keep);
           leak_get(k);
           leak_make(k);
       });
    rc("static_leak_rej_accessor_called_elsewhere", "leaves this file",
       [](Kit& k)
       {
           leak_accessor(k, false, false);
       });
    rc("static_leak_rej_accessor_result_returned", "leaves this file",
       [](Kit& k)
       {
           leak_accessor(k, true, true);
       });
    rc("static_leak_rej_mark_all_calls", "is marked as called only by the bodies of this unit",
       [](Kit& k)
       {
           Function* f {leak_look(k, false)};
           f->all_calls_here = true;
       });
    rc("static_leak_rej_param_other_definition", "leaves this file",
       [](Kit& k)
       {
           leak_call(k, leak_bump(k, false));
       });
    rc("static_leak_rej_bodiless_argument", "leaves this file",
       [](Kit& k)
       {
           leak_call(k, leak_look(k, false));
       });
    rc("static_leak_rej_output", "leaves this file",
       [](Kit& k)
       {
           Function* keep {k.fn("keep", k.ptr(k.i32))};
           Global* n {sel_static(k, keep)};
           sel_implicit(k, keep, n, 0);
           const Function* get {leak_get(k)};
           keep->body = k.blk({k.es(k.call(get, {})), k.ret(k.b.global_addr(n, k.at()))});
           k.done(keep);
       });
    rc("static_leak_rej_result_block", "leaves this file",
       [](Kit& k)
       {
           Function* keep {k.fn("keep", k.ptr(k.i32))};
           Global* n {sel_static(k, keep)};
           sel_implicit(k, keep, n, 0);
           const Function* make {leak_make(k)};
           keep->body = k.blk({k.es(k.call(make, {})), k.ret(k.b.global_addr(n, k.at()))});
           k.done(keep);
       });
    rc("static_leak_rej_block", "leaves this file",
       [](Kit& k)
       {
           Function* fire {sel_declared(k, "fire", k.vd)};
           Function* keep {k.fn("keep", k.ptr(k.ptr(k.i32)))};
           Global* p {sel_owning_static(k, keep)};
           sel_owned(k, keep, p, 0);
           sel_owned(k, fire, p, 0);
           keep->body = k.blk({k.ret(k.b.global_addr(p, k.at()))});
           k.done(keep);
       });
    rc("static_leak_rej_handed_result_block", "gives a heap block that could be the local",
       [](Kit& k)
       {
           Function* give {sel_hander(k, k.i32, SelHand::Owns)};
           Global* n {sel_static(k, give)};
           sel_hand(k, give, n, SelHand::Owns);
           Function* make {k.fn("make", k.ptr(k.i32))};
           sel_implicit(k, make, n, 0);
           k.ens(make,
                 k.lor(k.eq(k.R(make), k.nul(k.ptr(k.i32))), k.b.atom(AtomKind::OwnsBlock, k.R(make), -1, k.at())));
           k.trusted(make);
           k.done(make);
       });
    rc("static_leak_rej_mark_library", "is marked as a routine of the library",
       [](Kit& k)
       {
           Function* f {leak_bump(k, true)};
           f->vlibc_routine = true;
       });
    rc("static_leak_rej_mark_definition", "is marked as running the definition",
       [](Kit& k)
       {
           Function* f {leak_look(k, false)};
           f->definition_runs = true;
       });
}

} // namespace
