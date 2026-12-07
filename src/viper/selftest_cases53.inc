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
    // ---- check_program: the rules of a list predicate and its instances (record 0071, step A3) ----
    rc("listpl_predicate_not_over_a_list_node", "is not over a list node",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           k.prog.add_member(S, "prev", k.ptr(k.st(S)), k.at());
           S->members[2U].owning = true;
           list_pred(k, S);
       });
    rc("listpl_added_after_a_routine", "a list predicate is added after a routine that is not one",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({});
           k.done(f);
           list_pred(k, list_node(k));
       });
    rc("listpl_instance_without_a_body", "no statement body",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           Function* P {list_pred(k, S)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
           k.req(f, pred_inst(k, P, k.F(f, 0)));
           k.trusted(f);
       });
    rc("listpl_fold_refused", "a loop invariant, a `fold` or an `unfold`",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           Function* P {list_pred(k, S)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}})};
           f->body = k.blk({k.b.fold_stmt(pred_inst(k, P, k.pn(f->param_var(0))), k.at())});
           k.done(f);
       });
    rc("listpl_instance_over_a_leaf_that_is_not_owning", "neither a pointer parameter",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           StructType* T {list_header(k, S)};
           loaded_leaf_contract(k, list_pred(k, S), T, "f");
       });
    rc("listpl_leaf_instance_without_a_site", "has no unguarded plain block site in the same clause list",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           StructType* T {list_header(k, S)};
           T->members[1U].owning = true;
           loaded_leaf_contract(k, list_pred(k, S), T, "f");
       });
    rc("listpl_leaf_instance_beside_a_guarded_site", "a block atom beside an instance",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           StructType* T {list_header(k, S)};
           T->members[1U].owning = true;
           Function* P {list_pred(k, S)};
           Function* f {k.fn("f", k.vd, {{"s", k.ptr(k.st(T))}})};
           k.req(f, k.lor(k.eq(k.F(f, 0), k.nul(k.ptr(k.st(T)))),
                          k.land(k.b.atom(AtomKind::OwnsBlock, k.F(f, 0), -1, k.at()),
                                 pred_inst(k, P, k.deref(k.mem(k.F(f, 0), 1))))));
           f->body = k.blk({});
           k.done(f);
       });
    rc("listpl_user_instance_beside_a_block_site", "a block atom beside an instance",
       [=](Kit& k)
       {
           StructType* S {link_struct(k, "node")};
           Function* P {pred_make(k, "nodes", k.ptr(k.st(S)))};
           P->pbody.nullable = true;
           predbody_nest(P, P);
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.st(S))}, {"q", k.ptr(k.i32)}})};
           k.req(f, pred_inst(k, P, k.F(f, 0)));
           k.req(f, k.b.atom(AtomKind::OwnsBlock, k.F(f, 1), -1, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("listpl_site_without_its_list_instance", "has no list instance over it",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           StructType* T {list_header(k, S)};
           T->members[1U].owning = true;
           list_pred(k, S);
           Function* f {k.fn("f", k.vd, {{"s", k.ptr(k.st(T))}})};
           k.req(f, k.b.atom(AtomKind::OwnsBlock, k.F(f, 0), -1, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    rc("listpl_ensures_site_without_its_list_instance", "has no list instance over it",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           StructType* T {list_header(k, S)};
           T->members[1U].owning = true;
           list_pred(k, S);
           Function* f {k.fn("f", k.ptr(k.st(T)))};
           k.ens(f, k.b.atom(AtomKind::OwnsBlock, k.R(f), -1, k.at()));
           f->body = k.blk({k.ret(k.nul(k.ptr(k.st(T))))});
           k.done(f);
       });
    rc("listpl_named_object_that_holds_a_list", "holds a list",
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
    rc("listpl_inserted_unfold_refused", "an inserted `unfold` reached check_program before Part B",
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
    ru("listpl_lower_call_over_a_loaded_leaf",
       "an instance over a pointer that is neither a parameter nor a list instance's loaded owning leaf at a call",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           StructType* T {list_header(k, S)};
           Function* g {loaded_leaf_contract(k, list_pred(k, S), T, "g")};
           Function* f {k.fn("f", k.vd, {{"s", k.ptr(k.st(T))}})};
           f->body = k.blk({k.es(k.call(g, {k.pn(f->param_var(0))}))});
           k.done(f);
       });
    ru("listpl_lower_getter_over_a_loaded_leaf", "a getter's instance over something that is no parameter",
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
    ru("listpl_lower_inserted_unfold", "an inserted `unfold` reached lowering before Part B",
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
           f->body =
               k.blk({k.decl(i, k.num(k.i32, "0")), k.decl(d, k.pn(f->param_var(0))),
                      k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.land(inst, k.le(k.v(i), k.num(k.i32, "3"))))},
                            {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                            k.blk({k.b.unfold_stmt(inst, k.at(), true), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
       });
    ru("listpl_lower_loop_invariant_over_a_loaded_leaf",
       "an instance in a loop invariant over something that is no pointer variable",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           StructType* T {list_header(k, S)};
           Function* P {list_pred(k, S)};
           Function* f {k.fn("f", k.vd, {{"s", k.ptr(k.st(T))}})};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* leaf {k.deref(k.mem(k.pn(f->param_var(0)), 1))};
           f->body = k.blk(
               {k.decl(i, k.num(k.i32, "0")),
                k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(pred_inst(k, P, leaf))},
                      {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
       });
    // trap 7: a block site beside a list instance, at a call and at a return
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
    // audit A1 SF1 and SF3 (record 0071 item 3): the owner guards of lowering, each reached by a program check_program refuses
    const auto holder = [=](Kit& k, StructType*& S, StructType*& T)
    {
        S = list_node(k);
        list_pred(k, S);
        T = list_header(k, S);
        T->members[1U].owning = true;
    };
    ru("listpl_lower_global_that_holds_a_list", "that holds a list reached an owner of lowering",
       [=](Kit& k)
       {
           StructType* S {nullptr};
           StructType* T {nullptr};
           holder(k, S, T);
           k.prog.add_global("g", k.st(T), k.at());
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({});
           k.done(f);
       });
    ru("listpl_lower_param_by_value_that_holds_a_list", "that holds a list reached an owner of lowering",
       [=](Kit& k)
       {
           StructType* S {nullptr};
           StructType* T {nullptr};
           holder(k, S, T);
           Function* f {k.fn("f", k.vd, {{"t", k.st(T)}})};
           const_cast<Var*>(f->param_var(0))->address_taken = true;
           f->body = k.blk({});
           k.done(f);
       });
    ru("listpl_lower_owning_global_exemption", "an owning leaf that points to a list node",
       [=](Kit& k)
       {
           StructType* S {nullptr};
           StructType* T {nullptr};
           holder(k, S, T);
           Global* g {k.prog.add_global("g", k.ptr(k.st(T)), k.at())};
           g->owning = true;
           heap_alloc_view(k, "malloc", k.st(S),
                           false); // a heap program: `main` writes the exemption of its static owners
           Function* mn {k.fn("main", k.i32)};
           mn->body = k.blk({k.ret(k.num(k.i32, "0"))});
           k.done(mn);
           k.prog.set_entry(mn);
       });
    const auto loop_owner = [=](Kit& k, bool node_owner)
    {
        StructType* S {nullptr};
        StructType* T {nullptr};
        holder(k, S, T);
        const Type OT {node_owner ? k.ptr(k.st(S)) : k.ptr(k.st(T))};
        Function* f {k.fn("f", k.vd)};
        Var* o {k.local(f, "o", OT)};
        o->owning = true;
        Var* i {k.local(f, "i", k.i32)};
        f->body = k.blk({k.decl(o, k.nul(OT)), k.decl(i, k.num(k.i32, "0")),
                         k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.le(k.v(i), k.num(k.i32, "3")))},
                               {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                               k.blk({k.es(k.eq(k.pn(o), k.nul(OT))), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
        k.done(f);
    };
    ru("listpl_lower_loop_owner_leaf_to_a_list", "a loop owner whose owning leaf points to a list node",
       [=](Kit& k)
       {
           loop_owner(k, false);
       });
    ru("listpl_lower_loop_owner_is_a_list_node", "a loop owner that points to a list node",
       [=](Kit& k)
       {
           loop_owner(k, true);
       });
}

// ---- step A3: the list instance end to end (record 0071 items 2, 4, 7, 8, 12): `struct node { int x; node *next [[owning]]; }`, `struct stack { node *head [[owning]]; }`, the contracts
// `requires/ensures owns_block(s) && list(s->head)` the reader's closure writes, and the bodies a C programmer writes with no annotation but the contracts ----
struct LPlKit
{
    StructType* S {nullptr};
    StructType* T {nullptr};
    Type SP;
    Type TP;
    Function* P {nullptr};
    Function* mn {nullptr};
    Function* ms {nullptr};
    Function* fr {nullptr};
    Function* ab {nullptr};
};

LPlKit lpl_kit(Kit& k)
{
    LPlKit r;
    r.S = list_node(k);
    r.P = list_pred(k, r.S);
    r.SP = k.ptr(k.st(r.S));
    r.T = k.strukt("stack", {{"head", r.SP}});
    r.T->members[0U].owning = true;
    r.TP = k.ptr(k.st(r.T));
    r.mn = heap_alloc_view(k, "malloc", k.st(r.S), false);
    r.ms = heap_alloc_view(k, "malloc", k.st(r.T), false);
    r.fr = heap_free_view(k, k.st(r.T));
    r.ab = k.abort_fn();
    return r;
}

// `owns_block(root) && list(root->head)`: the site and the list instance over its owning leaf
const Expr* list_site(Kit& k, const LPlKit& lk, const Expr* root)
{
    return k.land(k.b.atom(AtomKind::OwnsBlock, root, -1, k.at()),
                  pred_inst(k, lk.P, k.b.text(k.deref(k.mem(root, 0)), "s->head")));
}

// a function `f(s)` of the stack, its `requires` and `ensures` the site and the list
Function* list_fn(Kit& k, const LPlKit& lk, const std::string& name, const std::vector<Kit::P>& more = {})
{
    std::vector<Kit::P> ps {{"s", lk.TP}};
    ps.insert(ps.end(), more.begin(), more.end());
    Function* f {k.fn(name, k.vd, ps)};
    k.req(f, list_site(k, lk, k.F(f, 0)));
    k.ens(f, list_site(k, lk, k.F(f, 0)));
    return f;
}

const Stmt* not_null(Kit& k, const LPlKit& lk, Var* v, const Type& t)
{
    return k.iff(k.eq(k.pn(v), k.nul(t)), k.blk({k.es(k.call(lk.ab, {}))}));
}

// mode 0: create_stack, push, push twice, a node whose `next` is NULL handed over (question 563), release of an empty stack.  Twins (each fails for one reason, at the returned location):
// 1 push forgets to link the old list (`n->next = NULL`): the old list is a leak at the return; 2 push links an unowned pointer (`n->next = q`): the value rule; 3 a call that passes a stack
// without its list held (`bare(s)` after `release`)
SrcLoc list_program(Kit& k, int mode, SrcLoc* q_loc = nullptr)
{
    SrcLoc q_where;
    const LPlKit lk {lpl_kit(k)};
    SrcLoc where;
    // struct stack *create_stack(void) ensures owns_block(r) && list(r->head)
    {
        Function* cs {k.fn("create_stack", lk.TP)};
        k.ens(cs, list_site(k, lk, k.R(cs)));
        Var* s {k.local(cs, "s", lk.TP)};
        cs->body = k.blk({k.decl(s, k.call(lk.ms, {})), not_null(k, lk, s, lk.TP), k.lstore(k.pn(s), 0, k.nul(lk.SP)),
                          k.ret(k.pn(s))});
        k.done(cs);
    }
    // void push(struct stack *s, int v)
    {
        Function* push {list_fn(k, lk, "push", {{"v", k.i32}})};
        const Var* s {push->param_var(0)};
        Var* n {k.local(push, "n", lk.SP)};
        std::vector<const Stmt*> body {k.decl(n, k.call(lk.mn, {})), not_null(k, lk, n, lk.SP)};
        if (mode == 1)
        {
            body.push_back(k.lstore(k.pn(n), 1, k.nul(lk.SP)));
        }
        else
        {
            body.push_back(k.lstore(k.pn(n), 1, k.leaf(k.pn(s), 0)));
        }
        body.push_back(k.lstore(k.pn(n), 0, k.pv(push, 1)));
        const Stmt* link {k.lstore(k.pn(s), 0, k.pn(n))};
        body.push_back(link);
        push->body = k.blk(body);
        k.done(push);
        if (mode == 1)
        {
            where = push->end_loc;
        }
    }
    // void two(struct stack *s): two pushes (the fold on demand at each call, the separation rows)
    {
        Function* push {nullptr};
        for (const Function& f : k.prog.functions())
        {
            if (f.c_name == "push")
            {
                push = const_cast<Function*>(&f);
            }
        }
        Function* two {list_fn(k, lk, "two")};
        two->body = k.blk({k.es(k.call(push, {k.pn(two->param_var(0)), k.num(k.i32, "1")})),
                           k.es(k.call(push, {k.pn(two->param_var(0)), k.num(k.i32, "2")}))});
        k.done(two);
    }
    if (mode == 3)
    {
        // void loopy(struct stack *s): a loop that calls `push`; the call holds a fold (item 8), so the loop is a predicate loop that uses the pointer variable `s` (Part C builds it)
        Function* push {nullptr};
        for (const Function& f : k.prog.functions())
        {
            if (f.c_name == "push")
            {
                push = const_cast<Function*>(&f);
            }
        }
        Function* loopy {list_fn(k, lk, "loopy")};
        Var* i {k.local(loopy, "i", k.i32)};
        loopy->body = k.blk({k.decl(i, k.num(k.i32, "0")),
                             k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.le(k.v(i), k.num(k.i32, "3")))},
                                   {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                                   k.blk({k.es(k.call(push, {k.pn(loopy->param_var(0)), k.num(k.i32, "1")})),
                                          k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
        k.done(loopy);
    }
    // struct stack *one(void) ensures owns_block(r) && list(r->head): a node whose `next` holds NULL, handed over (question 563)
    {
        Function* one {k.fn("one", lk.TP)};
        k.ens(one, list_site(k, lk, k.R(one)));
        Var* s {k.local(one, "s", lk.TP)};
        Var* n {k.local(one, "n", lk.SP)};
        one->body = k.blk({k.decl(s, k.call(lk.ms, {})), not_null(k, lk, s, lk.TP), k.decl(n, k.call(lk.mn, {})),
                           not_null(k, lk, n, lk.SP), k.lstore(k.pn(n), 1, k.nul(lk.SP)),
                           k.lstore(k.pn(n), 0, k.num(k.i32, "1")), k.lstore(k.pn(s), 0, k.pn(n)), k.ret(k.pn(s))});
        k.done(one);
    }
    // void release(struct stack *s) requires owns_block(s) && list(s->head): frees an empty stack
    {
        Function* rel {k.fn("release", k.vd, {{"s", lk.TP}})};
        k.req(rel, list_site(k, lk, k.F(rel, 0)));
        k.req(rel, k.eq(k.leaf(k.F(rel, 0), 0), k.nul(lk.SP)));
        const Var* s {rel->param_var(0)};
        rel->body = k.blk({k.es(k.call(lk.fr, {k.pn(s)}))});
        k.done(rel);
    }
    if (mode == 2)
    {
        // void bad(struct stack *s, struct node *q): `n->next = q`, a pointer that is neither a block it holds nor a list it holds
        Function* bad {list_fn(k, lk, "bad", {{"q", lk.SP}})};
        const Var* s {bad->param_var(0)};
        Var* n {k.local(bad, "n", lk.SP)};
        const Expr* qv {k.pn(bad->param_var(1))};
        const Stmt* store {k.lstore(k.pn(n), 1, qv)};
        where = store->loc;
        q_where = qv->loc;
        // abort ends the path: the one reason is the only report (nothing after it is a consequence)
        bad->body = k.blk({k.decl(n, k.call(lk.mn, {})), not_null(k, lk, n, lk.SP), store, k.es(k.call(lk.ab, {}))});
        (void)s;
        k.done(bad);
    }
    if (q_loc != nullptr)
    {
        *q_loc = q_where;
    }
    return where;
}

void define_list_end_to_end_cases()
{
    rc("listpl_call_makes_the_loop_a_predicate_loop", "is used in a loop whose invariant holds an instance",
       [=](Kit& k)
       {
           list_program(k, 3);
       });
    // record 0071 "Inside the row" (audit A, should-fix 4): a predicate loop in a program with a list predicate is refused at the loop, naming Part C (not an internal inconsistency in lowering)
    rc("listpl_predicate_loop_names_part_c", "the loops over such a list are built in M4.5f4 Part C",
       [=](Kit& k)
       {
           list_program(k, 3);
       });
    lc("listpl_stack",
       "create_stack, push, two pushes, a node with `next == NULL` handed over (the fold of the null instance, question 563) and the release of an empty stack: every row holds",
       [=](Kit& k)
       {
           list_program(k, 0);
       });
    lc("listpl_push_drops_the_list",
       "push stores `n->next = NULL` instead of the old list: the old list `s->head` owns is a leak at the return",
       [=](Kit& k)
       {
           k.fail_only("leak", list_program(k, 1), 2U, 1U);
       });
    lc("listpl_store_neither_block_nor_list",
       "`n->next = q` with a pointer the function holds neither as a block nor as a list: the value rule fails",
       [=](Kit& k)
       {
           SrcLoc q;
           const SrcLoc store {list_program(k, 2, &q)};
           // the use of the unowned `q` is a `lifetime` row of its own; the value rule is the second of the store's two `permission` rows
           k.fail("lifetime", q);
           k.fail_only("permission", store, 2U, 1U);
       });
}

} // namespace
