// (included by selftest.cpp) M4.7 session 5, Part N2 (record 0076 item 17): `&x` of a pointer local as the argument for a parameter whose contract holds an instance over `*n`.  Cases `local_*`: each
// verifies, its twins fail at the row they name; `placerej_local_*` are the rules of `check_program`.  Built with `pl_good` and `ListKit` of selftest_cases85.inc.  The reader's copy of the cell for a
// by-value argument, a `fold` and an `unfold` is a plain local declared before the statement.
namespace {

// `void dispose(struct node *m)` by value and `struct node *make(void)` (`ensures(r, nodes(r))`, an empty list)
struct LcKit
{
    ListKit l;
    Function* walk;
    Function* dispose;
    Function* make;
};

LcKit lc_kit(Kit& k)
{
    const ListKit l {list_make(k)};
    Function* fr {heap_free_view(k, k.st(l.S))};
    Function* w {pl_good(k, l)};
    Function* d {k.fn("dispose", k.vd, {{"m", l.SP}})};
    k.req(d, pred_inst(k, l.nodes, k.F(d, 0)));
    k.dec(d, k.b.apply(l.count, {k.F(d, 0)}, "nodes_count(m)", k.at()));
    const Var* m {d->param_var(0)};
    Var* next {k.local(d, "next", l.SP)};
    d->body = k.blk(
        {k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(m)), k.at()),
         k.iff(k.ne(k.pn(m), k.nul(l.SP)),
               k.blk({k.decl(next, k.leaf(k.pn(m), 1)), k.es(k.call(fr, {k.pn(m)})), k.es(k.call(d, {k.pn(next)}))}))});
    k.done(d);
    Function* mk {k.fn("make", l.SP)};
    k.ens(mk, pred_inst(k, l.nodes, k.R(mk)));
    mk->body = k.blk({k.b.fold_stmt(pred_inst(k, l.nodes, k.nul(l.SP)), k.at()), k.ret(k.nul(l.SP))});
    k.done(mk);
    return LcKit {l, w, d, mk};
}

// The copy of the cell `x` in a local of its own, declared before the statement that reads it (`into` receives the statement)
const Var* lc_copy(Kit& k, Function* f, const LcKit& c, const Var* x, std::vector<const Stmt*>& into)
{
    Var* t {k.local(f, x->name, c.l.SP)};
    into.push_back(k.decl(t, k.pn(x)));
    return t;
}

// `struct node *x = NULL; fold(nodes(x)); walk(&x); walk(&x); dispose(x);`.  Modes: 0 verifies; 1 `check false` after the calls; 2 the list is not disposed (leak); 3 a copy of `x` read before a
// call is what is disposed of (stale: the cell may hold another pointer now); 4 `dispose(x)` twice (`read`: where the second use reads the cell)
SrcLoc lc_local(Kit& k, int mode, SrcLoc* read = nullptr)
{
    const LcKit c {lc_kit(k)};
    Function* f {k.fn("run", k.vd)};
    Var* x {k.cell(f, "x", c.l.SP)};
    std::vector<const Stmt*> s {k.decl(x, k.nul(c.l.SP))};
    const Var* t0 {lc_copy(k, f, c, x, s)};
    s.push_back(k.b.fold_stmt(pred_inst(k, c.l.nodes, k.pn(t0)), k.at()));
    const Var* old {mode == 3 ? lc_copy(k, f, c, x, s) : nullptr};
    s.push_back(k.es(k.call(c.walk, {k.addr(x)})));
    s.push_back(k.es(k.call(c.walk, {k.addr(x)})));
    SrcLoc out;
    if (mode == 1)
    {
        const Stmt* q {k.chk(k.no())};
        out = q->loc;
        s.push_back(q);
    }
    if (mode != 2)
    {
        const Var* t1 {mode == 3 ? old : lc_copy(k, f, c, x, s)};
        const Expr* call {k.call(c.dispose, {k.pn(t1)})};
        if (mode == 3)
        {
            out = call->loc;
        }
        s.push_back(k.es(call));
    }
    if (mode == 4)
    {
        const Var* t2 {lc_copy(k, f, c, x, s)};
        if (read != nullptr)
        {
            *read = s.back()->expr->loc;
        }
        const Expr* again {k.call(c.dispose, {k.pn(t2)})};
        out = again->loc;
        s.push_back(k.es(again));
    }
    f->body = k.blkc(s);
    k.done(f);
    if (mode == 2)
    {
        out = f->end_loc;
    }
    return out;
}

// `struct node *x = NULL; fold; unfold; fold; walk(&x); dispose(x);`
void lc_local_null(Kit& k)
{
    const LcKit c {lc_kit(k)};
    Function* f {k.fn("run", k.vd)};
    Var* x {k.cell(f, "x", c.l.SP)};
    std::vector<const Stmt*> s {k.decl(x, k.nul(c.l.SP))};
    const Var* t0 {lc_copy(k, f, c, x, s)};
    s.push_back(k.b.fold_stmt(pred_inst(k, c.l.nodes, k.pn(t0)), k.at()));
    const Var* t1 {lc_copy(k, f, c, x, s)};
    s.push_back(k.b.unfold_stmt(pred_inst(k, c.l.nodes, k.pn(t1)), k.at()));
    const Var* t2 {lc_copy(k, f, c, x, s)};
    s.push_back(k.b.fold_stmt(pred_inst(k, c.l.nodes, k.pn(t2)), k.at()));
    s.push_back(k.es(k.call(c.walk, {k.addr(x)})));
    const Var* t3 {lc_copy(k, f, c, x, s)};
    s.push_back(k.es(k.call(c.dispose, {k.pn(t3)})));
    f->body = k.blkc(s);
    k.done(f);
}

// `struct node *x = make(); walk(&x); dispose(x); x = make(); walk(&x); dispose(x);`, the two calls of `make` as the reader writes them: into a local and a store
void lc_local_result(Kit& k)
{
    const LcKit c {lc_kit(k)};
    Function* f {k.fn("run", k.vd)};
    Var* x {k.cell(f, "x", c.l.SP)};
    Var* r1 {k.local(f, "make(...)", c.l.SP)};
    std::vector<const Stmt*> s {k.decl(r1, k.call(c.make, {})), k.decl(x, k.pn(r1))};
    s.push_back(k.es(k.call(c.walk, {k.addr(x)})));
    const Var* t0 {lc_copy(k, f, c, x, s)};
    s.push_back(k.es(k.call(c.dispose, {k.pn(t0)})));
    Var* r2 {k.local(f, "make(...)", c.l.SP)};
    s.push_back(k.decl(r2, k.call(c.make, {})));
    s.push_back(k.asg(x, k.pn(r2)));
    s.push_back(k.es(k.call(c.walk, {k.addr(x)})));
    const Var* t1 {lc_copy(k, f, c, x, s)};
    s.push_back(k.es(k.call(c.dispose, {k.pn(t1)})));
    f->body = k.blkc(s);
    k.done(f);
}

// A body over `struct node **` whose callee has an instance over `*n`: the rejection cases.  `make` writes the body of `run` (a parameter `v`), given `walk` and the list
void lc_rej(const std::string& name, const std::string& must,
            std::function<void(Kit&, const LcKit&, Function*, std::vector<const Stmt*>&)> make)
{
    rc("placerej_local_" + name, must,
       [=](Kit& k)
       {
           const LcKit c {lc_kit(k)};
           Function* f {k.fn("run", k.vd, {{"v", c.l.SP}})};
           std::vector<const Stmt*> s;
           make(k, c, f, s);
           f->body = k.blkc(s);
           k.done(f);
       });
}

void define_local_instance_cases()
{
    lc("local_instance_filter",
       "`struct node *x = NULL; fold nodes(x); walk(&x); walk(&x); dispose(x)`, `x` a cell, each value use read into a local of its own: every row holds",
       [](Kit& k)
       {
           lc_local(k, 0);
       });
    lc("local_instance_null",
       "`fold`, `unfold` and `fold` over the value of a null cell local, then `walk(&x)` and `dispose(x)`: verified",
       [](Kit& k)
       {
           lc_local_null(k);
       });
    lc("local_instance_result",
       "`x = make()` (the call into a local, then the store), `walk(&x)`, `dispose(x)`, twice, as initializer and as assignment: verified",
       [](Kit& k)
       {
           lc_local_result(k);
       });
    lc("local_instance_after_false", "`check false` after the calls of `walk(&x)` (check)",
       [](Kit& k)
       {
           k.fail("check", lc_local(k, 1));
       });
    lc("local_instance_leak", "the list the cell holds is not disposed of at the end of the block (leak)",
       [](Kit& k)
       {
           k.fail("leak", lc_local(k, 2), 1U, "", "may return while it still holds a `nodes` that");
       });
    lc("local_instance_stale_copy",
       "a copy of `x` read before `walk(&x)` is disposed of after it: the cell's value may be another now (permission)",
       [](Kit& k)
       {
           k.fail("permission", lc_local(k, 3), 1U, "", "which needs `nodes(x)`, which this function does not hold");
       });
    lc("local_instance_twice",
       "`dispose(x)` twice: the second reads a pointer to a freed object (lifetime) and asks an instance no one holds (permission)",
       [](Kit& k)
       {
           SrcLoc read;
           const SrcLoc w {lc_local(k, 4, &read)};
           k.fail("lifetime", read);
           k.fail("permission", w, 1U, "", "which needs `nodes(x)`, which this function does not hold");
       });

    lc_rej("other_address", "is taken for something else",
           [](Kit& k, const LcKit& c, Function* f, std::vector<const Stmt*>& s)
           {
               Var* x {k.cell(f, "x", c.l.SP)};
               Var* pp {k.local(f, "pp", k.ptr(c.l.SP))};
               s = {k.decl(x, k.pn(f->param_var(0))), k.decl(pp, k.addr(x)), k.es(k.call(c.walk, {k.addr(x)}))};
           });
    lc_rej("other_address_after", "is taken for something else",
           [](Kit& k, const LcKit& c, Function* f, std::vector<const Stmt*>& s)
           {
               Var* x {k.cell(f, "x", c.l.SP)};
               Var* pp {k.local(f, "pp", k.ptr(c.l.SP))};
               s = {k.decl(x, k.pn(f->param_var(0))), k.es(k.call(c.walk, {k.addr(x)})), k.decl(pp, k.addr(x))};
           });
    lc_rej("parameter", "neither a constant nor an unmarked variable",
           [](Kit& k, const LcKit& c, Function* f, std::vector<const Stmt*>& s)
           {
               f->mark_address_taken(f->param_var(0));
               s = {k.es(k.call(c.walk, {k.addr(f->param_var(0))}))};
           });
    lc_rej("by_value_cell", "neither a constant nor an unmarked variable",
           [](Kit& k, const LcKit& c, Function* f, std::vector<const Stmt*>& s)
           {
               // the reader reads the cell into a local for a by-value argument: the cell itself is no argument
               Var* x {k.cell(f, "x", c.l.SP)};
               s = {k.decl(x, k.pn(f->param_var(0))), k.es(k.call(c.dispose, {k.pn(x)})),
                    k.es(k.call(c.walk, {k.addr(x)}))};
           });
    lc_rej("other_type", "is not exactly the parameter's type",
           [](Kit& k, const LcKit& c, Function* f, std::vector<const Stmt*>& s)
           {
               Var* x {k.cell(f, "x", k.ptr(k.i32))};
               s = {k.decl(x, k.nul(k.ptr(k.i32))), k.es(k.call(c.walk, {k.addr(x)}))};
           });
}
} // namespace
