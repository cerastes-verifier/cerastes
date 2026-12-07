// (included by selftest.cpp) M4.5f4 session 1, Part A step A1 (record 0071 items 2, 3, 4, 6; traps 1 to 4, 7, 8, 9 and 11 of `predicates.md` section 12 and the unbounded traversals of `owning.md` section 2): the
// loud plumbing for the list predicate (`Function::list_predicate`) and the inserted `unfold` (`Stmt::inserted`).  `listpl_*` refusals are check_program's; `listpl_lower_*` are the branches of lowering (a program
// check_program refuses, lowered raw: each site that has no rule yet for a list reports an internal error naming the step that builds it).  No existing program sets either flag, so no case here changes any Viper.
namespace {

// `struct node { int x; struct node *next [[owning]]; }`
StructType* list_node(Kit& k, const std::string& tag = "node")
{
    StructType* S {link_struct(k, tag)};
    S->members[1U].owning = true;
    return S;
}

// the list predicate over `S`: nullable, its nested instance over the owning member (itself)
Function* list_pred(Kit& k, StructType* S, const std::string& name = "node")
{
    const Type SP {k.ptr(k.st(S))};
    Function* P {pred_make(k, name, SP)};
    P->pbody.nullable = true;
    predbody_nest(P, P);
    P->list_predicate = true;
    return P;
}

// `struct stack { int n; struct node *head; }`: a header whose member is a pointer to the list node
StructType* list_header(Kit& k, StructType* S)
{
    return k.strukt("stack", {{"n", k.i32}, {"head", k.ptr(k.st(S))}});
}

// a function `f(s)` over the header, its `requires` holding the list instance over the loaded leaf `s->head`
Function* loaded_leaf_contract(Kit& k, Function* P, StructType* T, const std::string& name, bool in_requires = true)
{
    Function* f {k.fn(name, k.vd, {{"s", k.ptr(k.st(T))}})};
    const Expr* leaf {k.deref(k.mem(k.F(f, 0), 1))};
    if (in_requires)
    {
        k.req(f, pred_inst(k, P, leaf));
    }
    f->body = k.blk({});
    k.done(f);
    return f;
}

void define_list_plumbing_cases()
{
    // ---- check_program: nothing of a list predicate stands until step A3 ----
    rc("listpl_predicate_refused", "a list predicate reached check_program before step A3",
       [=](Kit& k)
       {
           list_pred(k, list_node(k));
       });
    rc("listpl_added_after_a_routine", "a list predicate is added after a routine that is not one",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({});
           k.done(f);
           list_pred(k, list_node(k));
       });
    rc("listpl_instance_in_requires", "an instance of a list predicate reached check_program",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           Function* P {list_pred(k, S)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
           k.req(f, pred_inst(k, P, k.F(f, 0)));
           f->body = k.blk({});
           k.done(f);
       });
    rc("listpl_instance_in_ensures", "an instance of a list predicate reached check_program",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           Function* P {list_pred(k, S)};
           Function* f {k.fn("f", k.ptr(k.st(S)))};
           k.ens(f, pred_inst(k, P, k.R(f)));
           f->body = k.blk({k.ret(k.nul(k.ptr(k.st(S))))});
           k.done(f);
       });
    rc("listpl_fold_refused", "an instance of a list predicate reached check_program",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           Function* P {list_pred(k, S)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
           f->body = k.blk({k.b.fold_stmt(pred_inst(k, P, k.pn(f->param_var(0))), k.at())});
           k.done(f);
       });
    rc("listpl_instance_over_a_loaded_leaf", "an instance of a list predicate reached check_program",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           StructType* T {list_header(k, S)};
           loaded_leaf_contract(k, list_pred(k, S), T, "f");
       });
    // ---- the inserted `unfold` (item 6): a user's predicate, the flag set ----
    const auto inserted_program = [=](Kit& k, bool fold)
    {
        StructType* S {k.strukt("cell", {{"x", k.i32}})};
        const Type SP {k.ptr(k.st(S))};
        Function* P {pred_make(k, "cell", SP)};
        Function* f {k.fn("f", k.vd, {{"p", SP}})};
        k.req(f, pred_inst(k, P, k.F(f, 0)));
        k.ens(f, pred_inst(k, P, k.F(f, 0)));
        const Expr* inst {pred_inst(k, P, k.pn(f->param_var(0)))};
        f->body = k.blk({fold ? k.b.fold_stmt(inst, k.at(), true) : k.b.unfold_stmt(inst, k.at(), true)});
        k.done(f);
    };
    rc("listpl_inserted_unfold_refused", "an inserted `unfold` reached check_program before step A3",
       [=](Kit& k)
       {
           inserted_program(k, false);
       });
    rc("listpl_inserted_fold_refused", "an inserted `fold`",
       [=](Kit& k)
       {
           inserted_program(k, true);
       });
    // ---- trap 9: a read predicate over a structure with an `owning` member that is no list's ----
    rc("listpl_predicate_over_an_owning_member", "reads a structure with the marked member",
       [=](Kit& k)
       {
           StructType* T {k.strukt("inner", {{"x", k.i32}})};
           StructType* S {k.strukt("outer", {{"x", k.i32}, {"in", k.ptr(k.st(T))}})};
           S->members[1U].owning = true;
           pred_make(k, "outer", k.ptr(k.st(S)));
       });
    // ---- trap 3: an instance whose argument is neither a parameter nor the result is keyed by kind, never by `index` ----
    rc("listpl_key_by_kind", "keyed by kind",
       [=](Kit& k)
       {
           StructType* S {link_struct(k, "node")};
           Function* P {pred_make(k, "nodes", k.ptr(k.st(S)))};
           P->pbody.nullable = true;
           predbody_nest(P, P);
           StructType* T {list_header(k, S)};
           loaded_leaf_contract(k, P, T, "f");
       });

    // ---- lowering: each site with no rule for a list reports an internal error (raw lowering of a refused program) ----
    ru("listpl_lower_leak_row", "the leak row of a list predicate (record 0071 item 12) is built in step A3",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           list_pred(k, S);
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({});
           k.done(f);
       });
    ru("listpl_lower_call_over_a_loaded_leaf", "an instance over a pointer that is no parameter at a call is built in step A3",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           StructType* T {list_header(k, S)};
           Function* g {loaded_leaf_contract(k, list_pred(k, S), T, "g")};
           Function* f {k.fn("f", k.vd, {{"s", k.ptr(k.st(T))}})};
           f->body = k.blk({k.es(k.call(g, {k.pn(f->param_var(0))}))});
           k.done(f);
       });
    ru("listpl_lower_getter_over_a_loaded_leaf", "an instance of a getter over something that is no parameter",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           StructType* T {list_header(k, S)};
           Function* P {list_pred(k, S)};
           Function* g {k.fn("g", k.i32, {{"s", k.ptr(k.st(T))}})};
           g->pure = true;
           const Expr* leaf {k.deref(k.mem(k.F(g, 0), 1))};
           k.req(g, pred_inst(k, P, leaf));
           g->pure_body = k.b.unfolding(pred_inst(k, P, leaf), k.leaf(k.F(g, 0), 0), "g(s)", k.at());
           k.done(g);
       });
    ru("listpl_lower_inserted_unfold", "an inserted `unfold` reached lowering before step A3",
       [=](Kit& k)
       {
           inserted_program(k, false);
       });
    ru("listpl_lower_inserted_unfold_in_a_loop", "a loop that holds an inserted `unfold` reached lowering",
       [=](Kit& k)
       {
           StructType* S {k.strukt("cell", {{"x", k.i32}})};
           const Type SP {k.ptr(k.st(S))};
           Function* P {pred_make(k, "cell", SP)};
           Function* f {k.fn("f", k.vd, {{"p", SP}})};
           Var* d {k.local(f, "d", SP)};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* inst {pred_inst(k, P, k.pn(d))};
           f->body = k.blk({k.decl(i, k.num(k.i32, "0")), k.decl(d, k.pn(f->param_var(0))),
                            k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.land(inst, k.le(k.v(i), k.num(k.i32, "3"))))},
                                  {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                                  k.blk({k.b.unfold_stmt(inst, k.at(), true),
                                         k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
       });
    ru("listpl_lower_loop_invariant_over_a_loaded_leaf", "an instance in a loop invariant over something that is no pointer variable",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           StructType* T {list_header(k, S)};
           Function* P {list_pred(k, S)};
           Function* f {k.fn("f", k.vd, {{"s", k.ptr(k.st(T))}})};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* leaf {k.deref(k.mem(k.pn(f->param_var(0)), 1))};
           f->body = k.blk({k.decl(i, k.num(k.i32, "0")),
                            k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(pred_inst(k, P, leaf))},
                                  {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                                  k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
       });
    // trap 7: a block site beside a list instance, at a call and at a return
    ru("listpl_lower_call_beside_block_sites", "beside block sites reached lowering before step A3",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           Function* P {list_pred(k, S)};
           Function* g {k.fn("g", k.vd, {{"p", k.ptr(k.st(S))}, {"q", k.ptr(k.i32)}})};
           k.req(g, pred_inst(k, P, k.F(g, 0)));
           k.req(g, k.b.atom(AtomKind::OwnsBlock, k.F(g, 1), -1, k.at()));
           g->body = k.blk({});
           k.done(g);
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}, {"q", k.ptr(k.i32)}})};
           f->body = k.blk({k.es(k.call(g, {k.pn(f->param_var(0)), k.pn(f->param_var(1))}))});
           k.done(f);
       });
    ru("listpl_lower_return_beside_block_sites", "a return of a function whose contract holds a list instance beside block sites",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           Function* P {list_pred(k, S)};
           Function* f {k.fn("f", k.ptr(k.i32), {{"p", k.ptr(k.st(S))}})};
           k.ens(f, pred_inst(k, P, k.F(f, 0)));
           k.ens(f, k.b.atom(AtomKind::OwnsBlock, k.R(f), -1, k.at()));
           f->body = k.blk({k.ret(k.nul(k.ptr(k.i32)))});
           k.done(f);
       });
    // traps 8 and the traversals 6 and 7: a named object that holds a list
    ru("listpl_lower_struct_local_that_holds_a_list", "that holds a list reached an owner of lowering",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           StructType* T {list_header(k, S)};
           T->members[1U].owning = true;
           Function* f {k.fn("f", k.vd)};
           Var* h {k.scell(f, "h", T)};
           f->body = k.blk({k.decl(h, nullptr)});
           k.done(f);
       });
}

} // namespace
