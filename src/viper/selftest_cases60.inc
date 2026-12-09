// (included by selftest.cpp) M4.5f5 session 3, Part P (record 0073 items 1, 2, 8 and 12 for a PAYLOAD: an owning member of a node whose pointee is no node).  A node `struct entry { struct entry *next [[owning]]; struct
// record *rec [[owning]]; int key; }` has the node predicate with its link and its payload (`PredicateBody::payloads`); the payload's block clause stands in the predicate (item 2), its rows in both folds (item 8), its
// sibling row between payloads of one pointee type.  `partp_*` cases; the retired cases of the refusals this part lifts are named at their replacements.
namespace {

// a node `entry` with `next` (the link) and the payloads given as (name, pointee) pairs, `key` last; `payload_first` puts the payloads before `next`.  Its node predicate lists the link and the payloads
struct PayNode
{
    StructType* S {nullptr};
    Type SP;
    Function* P {nullptr};
    std::vector<Type> pointees;
    std::vector<int> member; // the member index of each payload
    int link {0};            // the member index of `next`
    Function* mn {nullptr};
    Function* fr {nullptr};
    Function* ab {nullptr};
};

PayNode pay_node(Kit& k, const std::vector<std::pair<std::string, Type>>& pays, bool payload_first = false)
{
    PayNode r;
    r.S = k.prog.add_struct("entry", "struct entry", k.at());
    r.SP = k.ptr(k.st(r.S));
    const auto add_link = [&]()
    {
        r.link = static_cast<int>(r.S->members.size());
        k.prog.add_member(r.S, "next", r.SP, k.at());
        r.S->members.back().owning = true;
    };
    const auto add_pays = [&]()
    {
        for (const auto& p : pays)
        {
            r.member.push_back(static_cast<int>(r.S->members.size()));
            r.pointees.push_back(p.second);
            k.prog.add_member(r.S, p.first, k.ptr(p.second), k.at());
            r.S->members.back().owning = true;
        }
    };
    if (payload_first)
    {
        add_pays();
        add_link();
    }
    else
    {
        add_link();
        add_pays();
    }
    k.prog.add_member(r.S, "key", k.i32, k.at());
    r.P = pred_make(k, "entry", r.SP);
    r.P->pbody.nullable = true;
    predbody_nest(r.P, r.P, payload_first ? static_cast<int>(pays.size()) : 0);
    for (size_t j {0U}; j < pays.size(); ++j)
    {
        PredicateBody::Payload pay;
        pay.member = r.member[j];
        pay.member_name = pays[j].first;
        pay.loc = k.at();
        pay.pointee = pays[j].second;
        r.P->pbody.payloads.push_back(pay);
    }
    r.P->list_predicate = true;
    r.mn = heap_alloc_view(k, "malloc", k.st(r.S), false);
    r.fr = heap_free_view(k, k.st(r.S));
    r.ab = k.abort_fn();
    return r;
}

// `struct record { int id; int score; }`, or with `array` `struct record { int id; int a[2]; }`
StructType* pay_record(Kit& k, bool array = false)
{
    return array ? k.strukt("record", {{"id", k.i32}, {"a", k.prog.array_of(k.i32, 2U)}})
                 : k.strukt("record", {{"id", k.i32}, {"score", k.i32}});
}

const Expr* pay_inst(Kit& k, const PayNode& n, const Expr* arg, const char* name)
{
    return pred_inst(k, n.P, k.b.text(arg, name));
}

// `struct entry *entry_new(struct entry *rest, int key)`: requires the instance over `rest`, ensures it over the result; a new entry with a new payload of each given pointee, `next = rest`.  The payload of a structure type
// has every member written (an array member's elements too), a scalar one its value.  `shared` stores the FIRST payload in every payload member (the second pointee is then the first's too); `written_fold` writes the
// `fold` (else the fold on demand at the return); `skip_write` leaves the first payload's first member unwritten.  Returns the `fold`'s location (or the `return`'s: the fold on demand's)
SrcLoc pay_new(Kit& k, const PayNode& n, bool written_fold, bool shared = false, bool skip_write = false,
               const char* name = "entry_new")
{
    Function* f {k.fn(name, n.SP, {{"rest", n.SP}, {"key", k.i32}})};
    k.req(f, pay_inst(k, n, k.F(f, 0), "rest"));
    k.ens(f, pay_inst(k, n, k.R(f), "r"));
    k.ens(f, k.ne(k.R(f), k.nul(n.SP)));
    Var* e {k.local(f, "e", n.SP)};
    std::vector<const Stmt*> body {k.decl(e, k.call(n.mn, {})),
                                   k.iff(k.eq(k.pn(e), k.nul(n.SP)), k.blk({k.es(k.call(n.ab, {}))}))};
    std::vector<Var*> recs;
    for (size_t j {0U}; j < n.pointees.size(); ++j)
    {
        const Type& pt {n.pointees[j]};
        const Type PT {k.ptr(pt)};
        if (shared && j > 0U)
        {
            recs.push_back(recs[0U]);
            continue;
        }
        Function* mr {heap_alloc_view(k, "malloc", pt, false)};
        Var* r {k.local(f, "r" + std::to_string(j), PT)};
        recs.push_back(r);
        body.push_back(k.decl(r, k.call(mr, {})));
        body.push_back(k.iff(k.eq(k.pn(r), k.nul(PT)), k.blk({k.es(k.call(n.ab, {}))})));
        if (pt.is_struct())
        {
            const StructType& st {*pt.struct_type};
            for (size_t m {0U}; m < st.members.size(); ++m)
            {
                if (skip_write && j == 0U && m == 0U)
                {
                    continue;
                }
                if (st.members[m].type.is_array())
                {
                    for (const char* i : {"0", "1"})
                    {
                        body.push_back(
                            k.store(k.b.elem_addr(k.mem(k.pn(r), static_cast<int>(m)), k.num(k.i32, i), k.at()),
                                    k.num(k.i32, "0")));
                    }
                    continue;
                }
                body.push_back(k.lstore(k.pn(r), static_cast<int>(m), k.num(k.i32, "0")));
            }
        }
        else if (!skip_write)
        {
            body.push_back(k.store(k.pn(r), pt.is_bool() ? k.no() : k.num(pt, "0")));
        }
    }
    body.push_back(k.lstore(k.pn(e), n.link, k.pn(f->param_var(0))));
    for (size_t j {0U}; j < n.pointees.size(); ++j)
    {
        body.push_back(k.lstore(k.pn(e), n.member[j], k.pn(recs[j])));
    }
    body.push_back(k.lstore(k.pn(e), static_cast<int>(n.S->members.size()) - 1, k.pn(f->param_var(1))));
    const Stmt* fold {written_fold ? k.b.fold_stmt(pred_inst(k, n.P, k.pn(e)), k.at()) : nullptr};
    if (fold != nullptr)
    {
        body.push_back(fold);
    }
    const Stmt* ret {k.ret(k.pn(e))};
    body.push_back(ret);
    f->body = k.blk(body);
    k.done(f);
    return fold != nullptr ? fold->loc : ret->loc;
}

void define_part_p_cases()
{
    // ---- check_program: the payload of a node and the node predicate's list of them (record 0073 items 1 and 2) ----
    // `partp_predicate_lists_its_payload` replaces the retired `nodepl_payload_on_a_node_predicate`, which pinned the refusal "a payload is built in Part P"; its twin stays refused
    lc("partp_predicate_lists_its_payload",
       "struct entry { next [[owning]]; rec [[owning]] -> struct record; key }: the node predicate lists the link and the payload, check_program accepts it, the body holds the payload's block clause under `rec != null ==>`",
       [=](Kit& k)
       {
           const PayNode n {pay_node(k, {{"rec", k.st(pay_record(k))}})};
           Function* f {k.fn("f", k.vd, {{"e", n.SP}})};
           k.req(f, pay_inst(k, n, k.F(f, 0), "e"));
           k.ens(f, pay_inst(k, n, k.F(f, 0), "e"));
           f->body = k.blk({});
           k.done(f);
       });
    rc("partp_predicate_does_not_list_the_payload", "does not list the payloads of its node exactly",
       [=](Kit& k)
       {
           const PayNode n {pay_node(k, {{"rec", k.st(pay_record(k))}})};
           n.P->pbody.payloads.clear();
       });
    // `partp_node_with_a_plain_payload_is_a_list_node` replaces the retired `listpl_predicate_not_over_a_list_node` (a second owning member to another structure made the node predicate over no node: that was the payload,
    // refused until Part P); its twin keeps the refusal for a payload structure with an owning member (M8)
    lc("partp_node_with_a_plain_payload_is_a_list_node",
       "struct node { int x; node *next [[owning]]; other *prev [[owning]]; } with struct other { int v; }: a node with a payload, its predicate lists `prev`",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           StructType* other {k.strukt("other", {{"v", k.i32}})};
           k.prog.add_member(S, "prev", k.ptr(k.st(other)), k.at());
           S->members[2U].owning = true;
           Function* P {list_pred(k, S)};
           PredicateBody::Payload pay;
           pay.member = 2;
           pay.member_name = "prev";
           pay.loc = k.at();
           pay.pointee = k.st(other);
           P->pbody.payloads.push_back(pay);
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({});
           k.done(f);
       });
    rc("partp_payload_structure_with_an_owning_member_is_no_node", "is not over a list node",
       [=](Kit& k)
       {
           StructType* S {list_node(k)};
           StructType* other {k.strukt("other", {{"v", k.i32}})};
           k.prog.add_member(other, "q", k.ptr(k.i32), k.at());
           other->members.back().owning = true;
           k.prog.add_member(S, "prev", k.ptr(k.st(other)), k.at());
           S->members[2U].owning = true;
           list_pred(k, S);
       });
    // `partp_self_node_with_a_payload_is_accepted` replaces the retired `owning_field_cycle_self` (a self link beside an owning member to another structure: "makes the struct own itself" until Part P); its twin refuses a
    // payload that holds an owning member
    lc("partp_self_node_with_a_payload_is_accepted",
       "struct node { left [[owning]] -> node; data [[owning]] -> struct payload { int v; } }: a node with a payload",
       [=](Kit& k)
       {
           StructType* P {k.strukt("payload", {{"v", k.i32}})};
           StructType* N {k.prog.add_struct("node", "struct node", k.at())};
           k.prog.add_member(N, "left", k.ptr(k.st(N)), k.at());
           k.prog.add_member(N, "data", k.ptr(k.st(P)), k.at());
           N->members[0U].owning = true;
           N->members[1U].owning = true;
           Function* NP {pred_make(k, "node", k.ptr(k.st(N)))};
           NP->pbody.nullable = true;
           predbody_nest(NP, NP, 0);
           PredicateBody::Payload pay;
           pay.member = 1;
           pay.member_name = "data";
           pay.loc = k.at();
           pay.pointee = k.st(P);
           NP->pbody.payloads.push_back(pay);
           NP->list_predicate = true;
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({});
           k.done(f);
       });
    rc("partp_self_node_payload_with_an_owning_member_refused", "makes the struct own itself",
       [=](Kit& k)
       {
           StructType* P {k.strukt("payload", {{"v", k.i32}})};
           k.prog.add_member(P, "q", k.ptr(k.i32), k.at());
           P->members.back().owning = true;
           StructType* N {k.prog.add_struct("node", "struct node", k.at())};
           k.prog.add_member(N, "left", k.ptr(k.st(N)), k.at());
           k.prog.add_member(N, "data", k.ptr(k.st(P)), k.at());
           N->members[0U].owning = true;
           N->members[1U].owning = true;
       });
    // `partp_payload_of_a_node_lowers` replaces the retired `partc_payload_of_a_node_refused` (a link to a struct that is no node, beside a link: "payload of a node", Part P): `entry_new`, the fold on demand at the return
    lc("partp_payload_of_a_node_lowers",
       "entry_new: a new entry with a new record, `next = rest`, handed back; the fold on demand at the return holds the payload's rows",
       [=](Kit& k)
       {
           const PayNode n {pay_node(k, {{"rec", k.st(pay_record(k))}})};
           pay_new(k, n, false);
       });
    rc("partp_payload_of_a_node_with_a_marked_member_refused", "makes the struct own itself",
       [=](Kit& k)
       {
           StructType* P {nodedef_fwd(k, "payload")};
           k.prog.add_member(P, "q", k.ptr(k.i32), k.at());
           P->members.back().ref_to_uninit = true;
           StructType* N {nodedef_fwd(k, "node")};
           nodedef_add_link(k, N, "next", N);
           nodedef_add_link(k, N, "data", P);
       });

    // ---- lowering: the clause, the folds' rows, the sibling row, the leak rows (record 0073 items 2, 8 and 12) ----
    lc("partp_written_fold_payload_rows",
       "entry_new with a written `fold` of the new entry: the payload's rows come after the link's rows, before Viper's own fold",
       [=](Kit& k)
       {
           const PayNode n {pay_node(k, {{"rec", k.st(pay_record(k))}})};
           pay_new(k, n, true);
           // the payload's token row stands once at the written fold and once more at the return's fold on demand under the `perm(PL) < write` guard of the fold on demand: the written fold's own copy stands once
           pb_has(
               k,
               "(v_e__2 != null) ==> ((loc(member(v_e__2, 1), 0).v_ptr_struct_0_record != null) ==> (!((perm(loc(block_of(",
               1U, 1U);
           pb_has(k, "fold acc(PL_entry__0(v_e__2), write)", 1U, 1U);
       });
    // the member order of the body: a payload declared BEFORE the link stands before the link's unit
    lc("partp_predicate_payload_before_link",
       "struct entry { rec [[owning]]; next [[owning]]; key }: the payload's clause is written first, the link's unit second (merged by member index); the fold's rows list the link first, then the payload",
       [=](Kit& k)
       {
           const PayNode n {pay_node(k, {{"rec", k.st(pay_record(k))}}, true)};
           pay_new(k, n, false);
           k.text_checks.push_back(
               [](const std::string& t) -> std::string
               {
                   const size_t body {t.find("predicate PL_entry__")};
                   const size_t clause {t.find("v_ptr_struct_0_record != null) ==> ", body)};
                   const size_t unit {
                       t.find("acc(PL_entry__0(loc(member(p, 1), 0).v_ptr_struct_1_entry), write)", body)};
                   return clause != std::string::npos && unit != std::string::npos && clause < unit
                              ? std::string {}
                              : "the payload's clause does not stand before the link's unit in the predicate body";
               });
       });
    lc("partp_predicate_int_payload",
       "struct entry { next [[owning]]; int *data [[owning]]; key }: an integer payload (one cell): its clause and the fold rows over the scalar block",
       [=](Kit& k)
       {
           const PayNode n {pay_node(k, {{"data", k.i32}})};
           pay_new(k, n, false);
           pb_has(k, "(len(block_of(loc(member(p, 1), 0).v_ptr_int)) == 1)", 1U, 1U);
       });
    lc("partp_predicate_bool_payload", "an owning `bool *` payload: the same clause over a bool cell",
       [=](Kit& k)
       {
           const PayNode n {pay_node(k, {{"flag", k.bl}})};
           pay_new(k, n, false);
       });
    // two payloads of one pointee type: the sibling row stands once, after both payloads' rows (item 8); the twins: two pointee types (no row), and the same record in both (the row fails at the return)
    lc("partp_two_payloads_sibling_row",
       "two payloads of struct record: the sibling row `a->rec1 == null || a->rec1 != a->rec2` stands once at the return's fold",
       [=](Kit& k)
       {
           StructType* R {pay_record(k)};
           const PayNode n {pay_node(k, {{"rec1", k.st(R)}, {"rec2", k.st(R)}})};
           pay_new(k, n, false);
           k.require_map("permission", "point to the same object");
           pb_has(
               k,
               "== null) || (loc(member(res, 1), 0).v_ptr_struct_0_record != loc(member(res, 2), 0).v_ptr_struct_0_record)",
               1U, 1U);
       });
    lc("partp_two_payloads_of_two_types_no_sibling_row",
       "payloads of struct record and of struct other: two typed blocks never share one, so no sibling row",
       [=](Kit& k)
       {
           StructType* R {pay_record(k)};
           StructType* O {k.strukt("other", {{"v", k.i32}})};
           const PayNode n {pay_node(k, {{"rec", k.st(R)}, {"oth", k.st(O)}})};
           pay_new(k, n, false);
           pb_has(k, "point to the same object", 0U, 0U);
           pb_has(k, "!= loc(member(res, 2), 0)", 0U, 0U);
       });
    lc("partp_two_payloads_shared_record_fails",
       "one record stored in both payload members: the sibling row fails at the return, the one report (Viper's own fold would be the only other check)",
       [=](Kit& k)
       {
           StructType* R {pay_record(k)};
           const PayNode n {pay_node(k, {{"rec1", k.st(R)}, {"rec2", k.st(R)}})};
           const SrcLoc at {pay_new(k, n, false, true)};
           k.fail("permission", at, 1U, "", "point to the same object");
       });
    lc("partp_record_member_unwritten_fails",
       "the record's first member never written: the payload's value row fails at the return's fold on demand, the one report",
       [=](Kit& k)
       {
           const PayNode n {pay_node(k, {{"rec", k.st(pay_record(k))}})};
           const SrcLoc at {pay_new(k, n, false, false, true)};
           k.fail("uninitialized", at, 1U, "", "r->rec->id` without a value");
       });
    // `partp_array_payload_clause_and_rows` (the array-of-scalars payload of Part P's first build) is RETIRED: the owner's amendment of record 0073 item 1 ("Refuse both, M8") refuses a payload structure with an
    // array member or a structure member held by value; its refusals are the rc twins below, its positive is any plain payload above
    // the block rows of a payload at a call name the PAYLOAD (`e->rec`), not the node (Audit P, issue 4)
    lc("partp_call_rows_name_the_payload",
       "g(e) calls h(e), both holding the instance over `e`: the fold on demand's block rows for the payload read \"... the whole allocation `e->rec` points to\", the node's `e`",
       [=](Kit& k)
       {
           const PayNode n {pay_node(k, {{"rec", k.st(pay_record(k))}})};
           Function* h {k.fn("h", k.vd, {{"e", n.SP}})};
           k.req(h, pay_inst(k, n, k.F(h, 0), "e"));
           k.ens(h, pay_inst(k, n, k.F(h, 0), "e"));
           h->body = k.blk({});
           k.done(h);
           Function* g {k.fn("g", k.vd, {{"e", n.SP}})};
           k.req(g, pay_inst(k, n, k.F(g, 0), "e"));
           k.ens(g, pay_inst(k, n, k.F(g, 0), "e"));
           g->body = k.blk({k.es(k.call(h, {k.pn(g->param_var(0))}))});
           k.done(g);
           k.require_map("permission", "calls `h` without owning the whole allocation `e->rec` points to: ");
           k.require_map("permission", "calls `h` without owning the whole allocation `e` points to: ");
       });
    // Audit P note 6 (session 4): the rows of a payload at a predicate loop's ENTRY and BACK EDGE are pinned as text, the whole allocation they name being the payload `d->rec` (tests/memory/negative/own_payload_loop_*_record_freed.c
    // pin the tag and the line only).  A counting loop whose invariant holds the instance over `d` (a copy of the parameter), as `listpb_list_instance_in_a_loop_invariant` does for a node with no payload
    lc("partp_loop_rows_name_the_payload",
       "a counting loop whose invariant holds the instance over `d`: the entry rows and the back-edge rows for the payload read \"... without owning the whole allocation `d->rec` points to: the loop's invariant needs the list `d` owns, and cerastes folds one node back on demand\"",
       [=](Kit& k)
       {
           const PayNode n {pay_node(k, {{"rec", k.st(pay_record(k))}})};
           Function* f {k.fn("f", k.vd, {{"e", n.SP}})};
           k.req(f, pay_inst(k, n, k.F(f, 0), "e"));
           k.req(f, k.ne(k.F(f, 0), k.nul(n.SP)));
           k.ens(f, pay_inst(k, n, k.F(f, 0), "e"));
           Var* i {k.local(f, "i", k.i32)};
           Var* d {k.local(f, "d", n.SP)};
           f->body = k.blk(
               {k.decl(i, k.num(k.i32, "0")), k.decl(d, k.pn(f->param_var(0))),
                k.whl(k.lt(k.v(i), k.num(k.i32, "3")),
                      {k.cl(k.land(pay_inst(k, n, k.pn(d), "d"), k.le(k.v(i), k.num(k.i32, "3"))))},
                      {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
           k.require_map(
               "permission",
               "this loop begins without owning the whole allocation `d->rec` points to: the loop's invariant needs the list `d` owns, and cerastes folds one node back on demand");
           k.require_map(
               "permission",
               "an iteration of this loop ends without owning the whole allocation `d->rec` points to: the loop's invariant needs the list `d` owns, and cerastes folds one node back on demand");
       });
    // item 12: a payload adds no leak row; the rows of a function that returns an entry are the two of any node
    lc("partp_leak_rows_with_a_payload",
       "the end of entry_new: exactly the token row `forperm t [t.tok] :: false` and the node's `forperm x [PL_entry(x)] :: x == null || x == res`; no row of its own for the payload",
       [=](Kit& k)
       {
           const PayNode n {pay_node(k, {{"rec", k.st(pay_record(k))}})};
           pay_new(k, n, false);
           pb_has(k, "forperm", 2U, 2U);
           pb_has(k, "forperm t: Ref [t.tok] :: false", 1U, 1U);
           pb_has(k, "forperm x: Ref [PL_entry__0(x)] :: (x == null) || (x == res)", 1U, 1U);
       });

    // ---- check_program: the refusals that stay (each one cause) ----
    rc("partp_payload_pointer_to_pointer_refused", "any other pointee is M8",
       [=](Kit& k)
       {
           pay_node(k, {{"pp", k.ptr(k.i32)}});
       });
    rc("partp_payload_pointee_void_refused", "any other pointee is M8",
       [=](Kit& k)
       {
           pay_node(k, {{"pv", k.vd}});
       });
    rc("partp_payload_with_a_marked_member_refused", "a payload whose structure has an owning or marked member",
       [=](Kit& k)
       {
           StructType* R {pay_record(k)};
           k.prog.add_member(R, "q", k.ptr(k.i32), k.at());
           R->members.back().ref_to_uninit = true;
           pay_node(k, {{"rec", k.st(R)}});
       });
    rc("partp_predicate_lists_a_payload_that_is_none", "does not list the payloads of its node exactly",
       [=](Kit& k)
       {
           const PayNode n {pay_node(k, {{"rec", k.st(pay_record(k))}})};
           n.P->pbody.payloads[0U].member = n.link;
       });
    rc("partp_payloads_listed_out_of_order", "does not list the payloads of its node exactly",
       [=](Kit& k)
       {
           StructType* R {pay_record(k)};
           StructType* O {k.strukt("other", {{"v", k.i32}})};
           const PayNode n {pay_node(k, {{"rec", k.st(R)}, {"oth", k.st(O)}})};
           std::swap(n.P->pbody.payloads[0U], n.P->pbody.payloads[1U]);
       });
    // a block site over a node with a payload is M4.8 (a node with a payload is handed over folded); the twin over a node without one is accepted
    rc("partp_block_site_over_a_node_with_a_payload_refused", "covers the payload 'rec' of a node",
       [=](Kit& k)
       {
           const PayNode n {pay_node(k, {{"rec", k.st(pay_record(k))}})};
           Function* f {k.fn("f", k.vd, {{"e", n.SP}})};
           k.req(f, k.land(k.b.atom(AtomKind::OwnsBlock, k.F(f, 0), -1, k.at()),
                           pay_inst(k, n, k.deref(k.mem(k.F(f, 0), n.link)), "e->next")));
           f->body = k.blk({});
           k.done(f);
       });
    lc("partp_block_site_over_a_node_without_a_payload_is_accepted",
       "the same site over a node whose only owning member is its link: the closure of `next` is the instance over `e->next`, accepted",
       [=](Kit& k)
       {
           const PayNode n {pay_node(k, {})};
           Function* f {k.fn("f", k.vd, {{"e", n.SP}})};
           k.req(f, k.land(k.b.atom(AtomKind::OwnsBlock, k.F(f, 0), -1, k.at()),
                           pay_inst(k, n, k.deref(k.mem(k.F(f, 0), n.link)), "e->next")));
           k.ens(f, k.land(k.b.atom(AtomKind::OwnsBlock, k.F(f, 0), -1, k.at()),
                           pay_inst(k, n, k.deref(k.mem(k.F(f, 0), n.link)), "e->next")));
           f->body = k.blk({});
           k.done(f);
       });
    // raw lowering (no check_program): a payload that names the node's LINK is no payload; the gate keeps its text prefix and every site that reads a payload stays fail-closed
    ru("partp_lower_payload_that_is_a_link", "has 1 links and 1 payloads, which this step does not lower",
       [=](Kit& k)
       {
           const PayNode n {pay_node(k, {{"rec", k.st(pay_record(k))}})};
           n.P->pbody.payloads[0U].member = n.link;
       });
    rc("partp_payload_with_an_array_member_refused", "a payload whose structure has an array member 'a'",
       [=](Kit& k)
       {
           pay_node(k, {{"rec", k.st(pay_record(k, true))}});
       });
    rc("partp_payload_with_a_structure_member_refused",
       "a payload whose structure has a structure member held by value 'in'",
       [=](Kit& k)
       {
           StructType* I {k.strukt("inner", {{"v", k.i32}})};
           StructType* R {k.strukt("record", {{"id", k.i32}})};
           k.prog.add_member(R, "in", k.st(I), k.at());
           pay_node(k, {{"rec", k.st(R)}});
       });
    // the payload of a node under a written permission atom (`owns(e->rec)`): M8 backstop (check_program's refusal; the reader refuses it first)
    rc("partp_owns_atom_over_a_payload_refused", "a permission atom over the payload 'rec' of a node",
       [=](Kit& k)
       {
           const PayNode n {pay_node(k, {{"rec", k.st(pay_record(k))}})};
           Function* f {k.fn("f", k.vd, {{"e", n.SP}})};
           k.req(f, pay_inst(k, n, k.F(f, 0), "e"));
           k.req(f, k.b.atom(AtomKind::Owns, k.mem(k.F(f, 0), n.member[0U]), -1, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
}

} // namespace
