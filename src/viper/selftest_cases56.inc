// (included by selftest.cpp) M4.5f5 session 1, Part A (record 0073 items 2, 3, 6, 7, 8 and 12): a node predicate's body as a list of links and payloads (`PredicateBody::links`, `payloads`), and a TREE node
// (a structure whose several owning members all point to itself).  Step A1: the loud plumbing (`nodepl_*`: the shapes lowering has no rule for are refused by check_program or an internal error).  Step A2:
// the rules for a tree (`treea2_*`): the predicate with one unit per link, the folds per link and the sibling rows, the guarded pair row and the later instance's null fold, the texts.
namespace {

// `struct tree { int x; struct tree *left [[owning]]; struct tree *right [[owning]]; }`: a tree node (two links to itself)
StructType* tree_node_struct(Kit& k)
{
    StructType* S {k.strukt("tree", {{"x", k.i32}})};
    k.prog.add_member(S, "left", k.ptr(k.st(S)), k.at());
    k.prog.add_member(S, "right", k.ptr(k.st(S)), k.at());
    S->members[1U].owning = true;
    S->members[2U].owning = true;
    return S;
}

// the node predicate over a tree node: nullable, nesting itself over both links
Function* tree_pred(Kit& k, StructType* S)
{
    Function* P {pred_make(k, "tree", k.ptr(k.st(S)))};
    P->pbody.nullable = true;
    predbody_nest(P, P, 1);
    predbody_nest(P, P, 2);
    P->list_predicate = true;
    return P;
}

struct TreeKit
{
    StructType* S {nullptr};
    Type SP;
    Function* P {nullptr};
    Function* mn {nullptr};
    Function* ab {nullptr};
};

TreeKit tree_kit(Kit& k)
{
    TreeKit r;
    r.S = tree_node_struct(k);
    r.P = tree_pred(k, r.S);
    r.SP = k.ptr(k.st(r.S));
    r.mn = heap_alloc_view(k, "malloc", k.st(r.S), false);
    r.ab = k.abort_fn();
    return r;
}

// a function `f(a[, b])` over pointers to a tree, its `requires` and `ensures` holding the tree instance over each (`a == NULL || owns_block(a)`, record 0073 item 5's spelling)
Function* tree_fn(Kit& k, const TreeKit& tk, const std::string& name, size_t params, bool contract = true)
{
    std::vector<Kit::P> ps;
    ps.push_back({"a", tk.SP});
    if (params > 1U)
    {
        ps.push_back({"b", tk.SP});
    }
    Function* f {k.fn(name, k.vd, ps)};
    if (contract)
    {
        for (size_t i {0U}; i < params; ++i)
        {
            k.req(f, pred_inst(k, tk.P, k.b.text(k.F(f, static_cast<int>(i)), i == 0U ? "a" : "b")));
        }
        for (size_t i {0U}; i < params; ++i)
        {
            k.ens(f, pred_inst(k, tk.P, k.b.text(k.F(f, static_cast<int>(i)), i == 0U ? "a" : "b")));
        }
    }
    return f;
}

const Stmt* tree_unfold(Kit& k, const TreeKit& tk, const Var* v, bool inserted)
{
    return k.b.unfold_stmt(pred_inst(k, tk.P, k.pn(v)), k.at(), inserted);
}

void define_node_plumbing_cases()
{
    // ---- check_program: the shapes that step A1 refused and A2 builds, and the ones that stay refused ----
    rc("nodepl_two_links_list_predicate", "does not nest itself over each owning member",
       [=](Kit& k)
       {
           // a list node (one owning member) whose predicate nests itself over `next` and over the plain link `prev`: the links of the predicate are not the owning members of the node
           StructType* S {list_node(k)};
           k.prog.add_member(S, "prev", k.ptr(k.st(S)), k.at());
           Function* P {list_pred(k, S)};
           predbody_nest(P, P, 2);
       });
    rc("nodepl_tree_predicate_misses_a_link", "does not nest itself over each owning member",
       [=](Kit& k)
       {
           StructType* S {tree_node_struct(k)};
           Function* P {pred_make(k, "tree", k.ptr(k.st(S)))};
           P->pbody.nullable = true;
           predbody_nest(P, P, 1);
           P->list_predicate = true;
       });
    rc("nodepl_two_links_user_predicate", "keeps one nested instance",
       [=](Kit& k)
       {
           StructType* S {link_struct(k, "node")};
           k.prog.add_member(S, "prev", k.ptr(k.st(S)), k.at());
           Function* P {pred_make(k, "nodes", k.ptr(k.st(S)))};
           P->pbody.nullable = true;
           predbody_nest(P, P, 1);
           predbody_nest(P, P, 2);
       });
    rc("nodepl_payload_on_a_user_predicate", "has a payload",
       [=](Kit& k)
       {
           StructType* S {link_struct(k, "node")};
           Function* P {pred_make(k, "nodes", k.ptr(k.st(S)))};
           PredicateBody::Payload pay;
           pay.member = 0;
           pay.member_name = "x";
           pay.pointee = k.i32;
           P->pbody.payloads.push_back(pay);
       });
    rc("nodepl_node_without_its_predicate", "has 0 node predicates",
       [=](Kit& k)
       {
           list_node(k);
       });
    rc("nodepl_tree_without_its_predicate", "has 0 node predicates",
       [=](Kit& k)
       {
           tree_node_struct(k);
       });
    rc("nodepl_node_with_two_predicates", "has 2 node predicates",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           list_pred(k, S, "node");
           list_pred(k, S, "again");
       });
    rc("nodepl_payload_on_a_node_predicate", "a payload is built in Part P",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           Function* P {list_pred(k, S)};
           PredicateBody::Payload pay;
           pay.member = 0;
           pay.member_name = "x";
           pay.pointee = k.i32;
           P->pbody.payloads.push_back(pay);
       });

    // a link without a predicate: refused by check_program, and an internal error (never a null dereference) in raw lowering
    rc("nodepl_link_without_a_predicate", "nests an instance without a predicate",
       [=](Kit& k)
       {
           StructType* S {link_struct(k, "node")};
           Function* P {pred_make(k, "nodes", k.ptr(k.st(S)))};
           PredicateBody::Link link;
           link.member = 1;
           link.member_name = "next";
           P->pbody.links.push_back(link);
       });

    // ---- lowering: each site with no rule for a link to another node or a payload reports an internal error (raw lowering of a refused program) ----
    ru("nodepl_lower_link_without_a_predicate", "has a link without a predicate",
       [=](Kit& k)
       {
           StructType* S {link_struct(k, "node")};
           Function* P {pred_make(k, "nodes", k.ptr(k.st(S)))};
           PredicateBody::Link link;
           link.member = 1;
           link.member_name = "next";
           P->pbody.links.push_back(link);
       });
    // a link without a predicate with a function that folds over it: the gate only records its error and lowering goes on, so the fold's own rows must not dereference the link's callee
    ru("nodepl_lower_written_fold_link_without_a_predicate", "has no predicate for a written fold",
       [=](Kit& k)
       {
           StructType* S {link_struct(k, "node")};
           Function* P {pred_make(k, "nodes", k.ptr(k.st(S)))};
           P->pbody.nullable = true;
           PredicateBody::Link link;
           link.member = 1;
           link.member_name = "next";
           P->pbody.links.push_back(link);
           Function* f {k.fn("f", k.vd, {{"n", k.ptr(k.st(S))}})};
           f->body = k.blk({k.b.fold_stmt(pred_inst(k, P, k.pn(f->param_var(0))), k.at())});
           k.done(f);
       });
    ru("nodepl_lower_fold_on_demand_link_without_a_predicate", "has no predicate to fold on demand",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           Function* P {list_pred(k, S)};
           P->pbody.links[0U].callee = nullptr;
           Function* g {k.fn("g", k.vd, {{"n", k.ptr(k.st(S))}})};
           k.req(g, pred_inst(k, P, k.F(g, 0)));
           g->body = k.blk({});
           k.done(g);
           Function* f {k.fn("f", k.vd, {{"n", k.ptr(k.st(S))}})};
           k.req(f, pred_inst(k, P, k.F(f, 0)));
           f->body = k.blk({k.es(k.call(g, {k.pn(f->param_var(0))}))});
           k.done(f);
       });
    ru("nodepl_lower_user_predicate_two_links", "is a user's predicate with 2 nested instances",
       [=](Kit& k)
       {
           StructType* S {link_struct(k, "node")};
           k.prog.add_member(S, "prev", k.ptr(k.st(S)), k.at());
           Function* P {pred_make(k, "nodes", k.ptr(k.st(S)))};
           P->pbody.nullable = true;
           predbody_nest(P, P, 1);
           predbody_nest(P, P, 2);
       });
    ru("nodepl_lower_value_clause_without_a_link", "has a value clause and not exactly one nested instance to read",
       [=](Kit& k)
       {
           StructType* S {link_struct(k, "node")};
           Function* P {pred_make(k, "nodes", k.ptr(k.st(S)))};
           PredicateBody::ValueClause c;
           c.op = BinaryOp::Lt;
           c.lhs = k.num(k.i32, "0");
           c.rhs = k.num(k.i32, "1");
           c.loc = k.at();
           P->pbody.clauses.push_back(c);
       });
    ru("nodepl_lower_list_predicate_link_to_another_predicate",
       "has 1 links and 0 payloads, which this step does not lower",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           Function* P {list_pred(k, S)};
           StructType* T {link_struct(k, "other")};
           Function* Q {pred_make(k, "other", k.ptr(k.st(T)))};
           P->pbody.links[0U].callee = Q;
       });
    ru("nodepl_lower_link_to_another_predicate", "has 2 links and 0 payloads, which this step does not lower",
       [=](Kit& k)
       {
           StructType* S {tree_node_struct(k)};
           Function* P {tree_pred(k, S)};
           // the second link nests another read predicate: Part C's
           StructType* T {link_struct(k, "other")};
           Function* Q {pred_make(k, "other", k.ptr(k.st(T)))};
           P->pbody.links[1U].callee = Q;
       });
    ru("nodepl_lower_payload", "has 1 links and 1 payloads, which this step does not lower",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           Function* P {list_pred(k, S)};
           PredicateBody::Payload pay;
           pay.member = 0;
           pay.member_name = "x";
           pay.pointee = k.i32;
           P->pbody.payloads.push_back(pay);
       });
    ru("nodepl_lower_fold_on_demand_payload", "the fold on demand of a node with a payload",
       [=](Kit& k)
       {
           const TreeKit tk {tree_kit(k)};
           PredicateBody::Payload pay;
           pay.member = 0;
           pay.member_name = "x";
           pay.pointee = k.i32;
           tk.P->pbody.payloads.push_back(pay);
           Function* g {tree_fn(k, tk, "g", 1U)};
           g->body = k.blk({});
           k.done(g);
           Function* f {tree_fn(k, tk, "f", 1U)};
           f->body = k.blk({k.es(k.call(g, {k.pn(f->param_var(0))}))});
           k.done(f);
       });
    ru("nodepl_lower_written_fold_payload", "the `fold` of a node with a payload",
       [=](Kit& k)
       {
           const TreeKit tk {tree_kit(k)};
           PredicateBody::Payload pay;
           pay.member = 0;
           pay.member_name = "x";
           pay.pointee = k.i32;
           tk.P->pbody.payloads.push_back(pay);
           Function* f {tree_fn(k, tk, "f", 1U, false)};
           f->body = k.blk({k.b.fold_stmt(pred_inst(k, tk.P, k.pn(f->param_var(0))), k.at())});
           k.done(f);
       });
    // ---- step A2: a tree node, end to end (record 0073 items 2, 6, 8 and 12) ----
    lc("treea2_predicate_and_unit",
       "the tree predicate: the block atom's lines, then one unit per link in member order, each liveness cell under `!= null` (item 2)",
       [=](Kit& k)
       {
           const TreeKit tk {tree_kit(k)};
           Function* f {tree_fn(k, tk, "f", 1U)};
           f->body = k.blk({});
           k.done(f);
           pb_has(k, "acc(PL_tree__0(loc(member(p, 1), 0).v_ptr_struct_0_tree), write) && (", 1U, 1U);
           pb_has(k, "acc(PL_tree__0(loc(member(p, 2), 0).v_ptr_struct_0_tree), write) && (", 1U, 1U);
       });
    // `void put_leaf(struct stack *s)` requires owns_block(s) && tree(s->root) && s->root == NULL, ensures owns_block(s) && tree(s->root): a node whose links hold NULL stored in the holder's owning member and handed back
    // by the site's instance over the leaf `s->root` (the fold on demand at the return: the empty instance, the held row, the liveness row of each link, the sibling row).  No instance over the result (Part B's form)
    lc("treea2_leaf",
       "a leaf made and stored in a holder: both links NULL, so each link's empty instance is folded first, then each link's rows and the sibling row",
       [=](Kit& k)
       {
           const TreeKit tk {tree_kit(k)};
           StructType* T {k.strukt("stack", {{"root", tk.SP}})};
           T->members[0U].owning = true;
           const Type TP {k.ptr(k.st(T))};
           Function* f {k.fn("put_leaf", k.vd, {{"s", TP}})};
           const auto site = [&](const Expr* root)
           {
               return k.land(k.b.atom(AtomKind::OwnsBlock, root, -1, k.at()),
                             pred_inst(k, tk.P, k.b.text(k.deref(k.mem(root, 0)), "s->root")));
           };
           k.req(f, site(k.F(f, 0)));
           k.req(f, k.eq(k.leaf(k.F(f, 0), 0), k.nul(tk.SP)));
           k.ens(f, site(k.F(f, 0)));
           Var* n {k.local(f, "n", tk.SP)};
           f->body = k.blk({k.decl(n, k.call(tk.mn, {})),
                            k.iff(k.eq(k.pn(n), k.nul(tk.SP)), k.blk({k.es(k.call(tk.ab, {}))})),
                            k.lstore(k.pn(n), 1, k.nul(tk.SP)), k.lstore(k.pn(n), 2, k.nul(tk.SP)),
                            k.lstore(k.pn(n), 0, k.num(k.i32, "0")), k.lstore(k.pn(f->param_var(0)), 0, k.pn(n))});
           k.done(f);
           k.require_map("permission", "while `s->root->left` and `s->root->right` point to the same node");
           // the two empty-instance folds of the return (one per link): `s->root == NULL` leaves one spare `PL_tree__0(null)` in the frame, so a missing fold of one link would still verify; this count is what
           // detects it.  The zero-spare form (the instance over the result of a function that makes the leaf) comes back with Part B
           pb_has(k, "fold acc(PL_tree__0(null), write)", 2U, 2U);
       });
    // two instances at one call: the pair row is guarded and the second instance folds its own empty instance first (item 6)
    lc("treea2_two_empty",
       "two empty trees at one call, twice: the guarded pair row `a == null || a != b` holds and the second instance's null fold is taken",
       [=](Kit& k)
       {
           const TreeKit tk {tree_kit(k)};
           Function* two {tree_fn(k, tk, "two", 2U)};
           two->body = k.blk({});
           k.done(two);
           Function* caller {k.fn("caller", k.vd)};
           caller->body = k.blk(
               {k.es(k.call(two, {k.nul(tk.SP), k.nul(tk.SP)})), k.es(k.call(two, {k.nul(tk.SP), k.nul(tk.SP)}))});
           k.done(caller);
       });
    lc("treea2_pair_call_same_tree",
       "`two(t, t)` with `t` a held tree: the pair row `a == null || a != b` fails at the call, the one report",
       [=](Kit& k)
       {
           const TreeKit tk {tree_kit(k)};
           Function* two {tree_fn(k, tk, "two", 2U)};
           two->body = k.blk({});
           k.done(two);
           Function* bad {tree_fn(k, tk, "bad", 1U)};
           const Expr* call {k.call(two, {k.pn(bad->param_var(0)), k.pn(bad->param_var(0))})};
           bad->body = k.blk({k.es(call)});
           k.done(bad);
           k.fail("permission", call->loc, 1U, "", "they may be the same object");
       });
    // `void share(struct stack *s, struct tree *a)` requires owns_block(s) && tree(s->root) && s->root == NULL && tree(a), ensures owns_block(s) && tree(s->root): a new node whose two links hold the one held tree `a`
    // (the store rule holds for each: `a` is a tree the function holds), stored in the holder: the fold on demand at the return meets `a == b != NULL` at the sibling row.  The earlier shape of this case
    // (`t->right = t->left` on a node already held) failed twice, by two causes: the store dropped the old right subtree, a leak at the end (Silicon continues past the failed row assuming it, which keeps only the
    // branch where `t->left` is NULL, and the dropped subtree is still held there).  Here nothing is dropped.  No instance over the result (Part B's form)
    lc("treea2_shared_subtree",
       "a new node whose `left` and `right` are the same held tree, stored in a holder: the sibling row fails at the return, the one report",
       [=](Kit& k)
       {
           const TreeKit tk {tree_kit(k)};
           StructType* T {k.strukt("stack", {{"root", tk.SP}})};
           T->members[0U].owning = true;
           const Type TP {k.ptr(k.st(T))};
           Function* f {k.fn("share", k.vd, {{"s", TP}, {"a", tk.SP}})};
           const auto site = [&](const Expr* root)
           {
               return k.land(k.b.atom(AtomKind::OwnsBlock, root, -1, k.at()),
                             pred_inst(k, tk.P, k.b.text(k.deref(k.mem(root, 0)), "s->root")));
           };
           k.req(f, site(k.F(f, 0)));
           k.req(f, k.eq(k.leaf(k.F(f, 0), 0), k.nul(tk.SP)));
           k.req(f, pred_inst(k, tk.P, k.b.text(k.F(f, 1), "a")));
           k.ens(f, site(k.F(f, 0)));
           Var* n {k.local(f, "n", tk.SP)};
           f->body = k.blk({k.decl(n, k.call(tk.mn, {})),
                            k.iff(k.eq(k.pn(n), k.nul(tk.SP)), k.blk({k.es(k.call(tk.ab, {}))})),
                            k.lstore(k.pn(n), 1, k.pn(f->param_var(1))), k.lstore(k.pn(n), 2, k.pn(f->param_var(1))),
                            k.lstore(k.pn(n), 0, k.num(k.i32, "0")), k.lstore(k.pn(f->param_var(0)), 0, k.pn(n))});
           k.done(f);
           k.fail("permission", f->end_loc, 1U, "", "point to the same node");
       });
    lc("treea2_inserted_unfold_guard_is_the_first_link",
       "the inserted `unfold` of a tree node tests the cell of the node's FIRST link (`left`), never `right`'s (item 9)",
       [=](Kit& k)
       {
           const TreeKit tk {tree_kit(k)};
           Function* f {tree_fn(k, tk, "peek", 1U)};
           k.req(f, k.ne(k.F(f, 0), k.nul(tk.SP)));
           const Var* t {f->param_var(0)};
           Var* x {k.local(f, "x", k.i32)};
           f->body = k.blk({tree_unfold(k, tk, t, true), k.decl(x, k.leaf(k.pn(t), 0))});
           k.done(f);
           pb_has(k, "perm(loc(member(v_a__0, 1), 0).v_ptr_struct_0_tree) == none", 1U, 1U);
           pb_has(k, "perm(loc(member(v_a__0, 2), 0).v_ptr_struct_0_tree) == none", 0U, 0U);
       });
    lc("treea2_store_an_unowned_tree",
       "`n->left = q` with a pointer the function holds neither as a block nor as a tree: the value rule fails (item 7)",
       [=](Kit& k)
       {
           const TreeKit tk {tree_kit(k)};
           Function* f {k.fn("bad", k.vd, {{"q", tk.SP}})};
           Var* n {k.local(f, "n", tk.SP)};
           const Expr* qv {k.pn(f->param_var(0))};
           const Stmt* store {k.lstore(k.pn(n), 1, qv)};
           // abort ends the path: the one reason is the only report
           f->body = k.blk({k.decl(n, k.call(tk.mn, {})),
                            k.iff(k.eq(k.pn(n), k.nul(tk.SP)), k.blk({k.es(k.call(tk.ab, {}))})), store,
                            k.es(k.call(tk.ab, {}))});
           k.done(f);
           // the use of the unowned `q` is a `lifetime` row of its own; the value rule is the second of the store's two `permission` rows
           k.fail("lifetime", qv->loc);
           k.fail_only("permission", store->loc, 2U, 1U);
           k.require_map("permission", "nor a tree it holds");
       });
}

} // namespace
