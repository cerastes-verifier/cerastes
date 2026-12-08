// (included by selftest.cpp) M4.5f5 session 1, Part A step A1 (record 0073 items 2, 3, 8 and 12): the loud plumbing of a node predicate's body as a list of links and payloads
// (`PredicateBody::links`, `payloads`).  Every existing program has one link and no payload, so no case here changes any Viper: `nodepl_*` refusals are check_program's (a second link, a payload: the
// shapes steps A2 and P build), `nodepl_lower_*` are the loud branches of lowering (a program check_program refuses, lowered raw).
namespace {

// `struct node { int x; struct node *next [[owning]]; struct node *right [[owning]]; }`: a tree node (two links to itself)
StructType* tree_node_struct(Kit& k)
{
    StructType* S {list_node(k, "tree")};
    k.prog.add_member(S, "right", k.ptr(k.st(S)), k.at());
    S->members[2U].owning = true;
    return S;
}

// the node predicate over a tree node: nullable, nesting itself over both links (a body that lowering has no rule for until step A2)
Function* tree_pred(Kit& k, StructType* S)
{
    Function* P {pred_make(k, "tree", k.ptr(k.st(S)))};
    P->pbody.nullable = true;
    predbody_nest(P, P, 1);
    predbody_nest(P, P, 2);
    P->list_predicate = true;
    return P;
}

void define_node_plumbing_cases()
{
    // ---- check_program: the shapes that steps A2 and P build ----
    rc("nodepl_two_links_list_predicate", "several links are built in step A2",
       [=](Kit& k)
       {
           // a list node (one owning member) whose predicate nests itself over `next` and over the plain link `prev`
           StructType* S {list_node(k)};
           k.prog.add_member(S, "prev", k.ptr(k.st(S)), k.at());
           Function* P {list_pred(k, S)};
           predbody_nest(P, P, 2);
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

    rc("nodepl_node_without_its_predicate", "has no node predicate",
       [=](Kit& k)
       {
           list_node(k);
       });

    // ---- lowering: each site with no rule for a second link or a payload reports an internal error (raw lowering of a refused program) ----
    ru("nodepl_lower_two_links", "has 2 links and 0 payloads, which this step does not lower",
       [=](Kit& k)
       {
           tree_pred(k, tree_node_struct(k));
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
    ru("nodepl_lower_fold_on_demand_second_link", "the fold on demand of a node with several links or a payload",
       [=](Kit& k)
       {
           StructType* S {tree_node_struct(k)};
           Function* P {tree_pred(k, S)};
           Function* g {k.fn("g", k.vd, {{"t", k.ptr(k.st(S))}})};
           k.req(g, pred_inst(k, P, k.F(g, 0)));
           g->body = k.blk({});
           k.done(g);
           Function* f {k.fn("f", k.vd, {{"t", k.ptr(k.st(S))}})};
           f->body = k.blk({k.es(k.call(g, {k.pn(f->param_var(0))}))});
           k.done(f);
       });
    ru("nodepl_lower_written_fold_second_link", "the `fold` of a node with several links or a payload",
       [=](Kit& k)
       {
           StructType* S {tree_node_struct(k)};
           Function* P {tree_pred(k, S)};
           Function* f {k.fn("f", k.vd, {{"t", k.ptr(k.st(S))}})};
           f->body = k.blk({k.b.fold_stmt(pred_inst(k, P, k.pn(f->param_var(0))), k.at())});
           k.done(f);
       });
}

} // namespace
