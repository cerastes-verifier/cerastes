// (included by selftest.cpp) S14 question 1421, record 0071 item 6, last bullet: a function that holds the whole list opens its first node again before the rows of a block site of the `ensures` over a node, on a
// parameter (its value on entry) or the result, each program in a shape the reader accepts (the `requires` asks for the node, the list is closed again by a written `fold`, a call or a walk).  `s1421_*` cases: the parameter and the result of a list and a tree, a `return` in a loop (the landing) and in the middle of a body, two sites, after a call
// that takes the list and gives it back, after a kept walk; a site over no node has no such line; and the twins that fail.
namespace {

// `owns_block(p)` over a node of `d` as the reader writes it: the site and, right behind it, the instance over every link leaf of the node (`p` builds the pointer anew for each use)
const Expr* s1421_site(Kit& k, const Deep& d, const std::function<const Expr*()>& p, const std::string& name)
{
    const Expr* c {k.b.atom(AtomKind::OwnsBlock, k.b.text(p(), name), -1, k.at())};
    for (size_t i {1U}; i < d.S->members.size(); ++i)
    {
        c = k.land(
            c,
            pred_inst(k, d.P, k.b.text(k.deref(k.mem(p(), static_cast<int>(i))), name + "->" + d.S->members[i].name)));
    }
    return c;
}

// `requires h != NULL && owns_block(h)` over parameter `i` of `f`: the node open, the list behind it closed
void s1421_takes_node(Kit& k, const Deep& d, Function* f, int i, const std::string& name)
{
    k.req(f, k.land(k.ne(k.F(f, i), k.nul(d.SP)), s1421_site(
                                                      k, d,
                                                      [&k, f, i]
                                                      {
                                                          return k.F(f, i);
                                                      },
                                                      name)));
}

void s1421_gives_node(Kit& k, const Deep& d, Function* f, int i, const std::string& name)
{
    k.ens(f, k.land(k.ne(k.F(f, i), k.nul(d.SP)), s1421_site(
                                                      k, d,
                                                      [&k, f, i]
                                                      {
                                                          return k.F(f, i);
                                                      },
                                                      name)));
}

// `void <name>(T *h) requires h != NULL && owns_block(h) ensures h != NULL && owns_block(h)`
Function* s1421_fn(Kit& k, const Deep& d, const std::string& name)
{
    Function* f {k.fn(name, k.vd, {{"h", d.SP}})};
    s1421_takes_node(k, d, f, 0, "h");
    s1421_gives_node(k, d, f, 0, "h");
    return f;
}

// a written `fold` of the list `v` points to: from the node open to the whole list closed, which the site does not take
const Stmt* s1421_fold(Kit& k, const Deep& d, const Var* v)
{
    return k.b.fold_stmt(pred_inst(k, d.P, k.pn(v)), k.at());
}

// `void touch(T *x) requires P(x) ensures P(x) {}`: takes the list and gives it back
Function* s1421_touch(Kit& k, const Deep& d)
{
    Function* f {k.fn("touch", k.vd, {{"x", d.SP}})};
    k.req(f, deep_inst(k, d, k.F(f, 0), "x"));
    k.ens(f, deep_inst(k, d, k.F(f, 0), "x"));
    f->body = k.blk({});
    k.done(f);
    return f;
}

// `T *f(T *h) ensures r != NULL && owns_block(r)`: `h` goes to a call that gives it back closed and is returned
void s1421_result(Kit& k, size_t links)
{
    const Deep d {deep_kit(k, links)};
    Function* touch {s1421_touch(k, d)};
    Function* f {k.fn("f", d.SP, {{"h", d.SP}})};
    s1421_takes_node(k, d, f, 0, "h");
    k.ens(f, k.land(k.ne(k.R(f), k.nul(d.SP)), s1421_site(
                                                   k, d,
                                                   [&k, f]
                                                   {
                                                       return k.R(f);
                                                   },
                                                   "r")));
    f->body = k.blk({k.es(k.call(touch, {k.pn(f->param_var(0))})), k.ret(k.pn(f->param_var(0)))});
    k.done(f);
    pb_has(k, "unfold acc(PL_node__0(", 1U, 1U);
}

// `void drop(T *x) requires P(x) { abort(); }`: the list is handed away
Function* s1421_drop(Kit& k, const Deep& d)
{
    Function* f {k.fn("drop", k.vd, {{"x", d.SP}})};
    k.req(f, deep_inst(k, d, k.F(f, 0), "x"));
    f->body = k.blk({k.es(k.call(d.ab, {}))});
    k.done(f);
    return f;
}

// `void f(T *h, T *q)`: `requires` the node `h` with its list and `h->next == q` (the link a contract can read while `h` is open), the body folds the list closed (the values stay), and the `ensures` asks for the block of both, `h`'s
// first unless `swapped`.  Whichever order, both sites cannot be had: with `h` first the second exchange opens `q` and the list behind `h->member` no longer stands (the separation row of that leaf against `q`
// fails, before the fold on demand); with `q` first nothing opens `q`, which lies inside the list, and `q`'s own rows fail
void s1421_two_sites_of_one_list(Kit& k, size_t links, bool swapped)
{
    const Deep d {deep_kit(k, links)};
    Function* f {k.fn("f", k.vd, {{"h", d.SP}, {"q", d.SP}})};
    k.req(f, k.land(k.ne(k.F(f, 0), k.nul(d.SP)), s1421_site(
                                                      k, d,
                                                      [&k, f]
                                                      {
                                                          return k.F(f, 0);
                                                      },
                                                      "h")));
    k.req(f, k.land(k.eq(k.deref(k.mem(k.F(f, 0), 1)), k.F(f, 1)), k.ne(k.F(f, 1), k.nul(d.SP))));
    const auto first {[&k, &d, f]
                      {
                          return k.land(k.ne(k.F(f, 0), k.nul(d.SP)), s1421_site(
                                                                          k, d,
                                                                          [&k, f]
                                                                          {
                                                                              return k.F(f, 0);
                                                                          },
                                                                          "h"));
                      }};
    const auto second {[&k, &d, f]
                       {
                           return k.land(k.ne(k.F(f, 1), k.nul(d.SP)), s1421_site(
                                                                           k, d,
                                                                           [&k, f]
                                                                           {
                                                                               return k.F(f, 1);
                                                                           },
                                                                           "q"));
                       }};
    if (swapped)
    {
        k.ens(f, k.land(second(), first()));
    }
    else
    {
        k.ens(f, k.land(first(), second()));
    }
    f->body = k.blk({k.b.fold_stmt(pred_inst(k, d.P, k.pn(f->param_var(0))), k.at())});
    k.done(f);
    pb_has(k, "unfold acc(PL_node__0(", 2U, 2U);
    if (swapped)
    {
        k.fail_only("permission", f->end_loc, links == 1U ? 6U : 7U, 1U,
                    "returns without owning the whole allocation `q` points to");
    }
    else
    {
        const std::string leaf {"`h->" + d.S->members[1U].name +
                                "` owns on return, but it may share a block with a block site"};
        k.fail_only("permission", f->end_loc, 2U, 1U, leaf);
    }
}

// the block of an item or a folder of `m` as the reader writes it: the site and the instance over every link leaf behind it
const Expr* s1421_mut_site(Kit& k, const MutKit& m, const std::function<const Expr*()>& p, const std::string& name,
                           bool folder)
{
    const Expr* c {k.b.atom(AtomKind::OwnsBlock, k.b.text(p(), name), -1, k.at())};
    if (folder)
    {
        return k.land(c, mut_inst(k, m.PI, k.deref(k.mem(p(), 0)), (name + "->items").c_str()));
    }
    c = k.land(c, mut_inst(k, m.PI, k.deref(k.mem(p(), 0)), (name + "->next").c_str()));
    return k.land(c, mut_inst(k, m.PF, k.deref(k.mem(p(), 1)), (name + "->sub").c_str()));
}

// the same over two structures that own each other: a folder `h` and its first item `q`
void s1421_two_sites_of_a_pair(Kit& k, bool swapped)
{
    const MutKit m {mut_kit(k)};
    Function* f {k.fn("f", k.vd, {{"h", m.FP}, {"q", m.IP}})};
    k.req(f, k.land(k.ne(k.F(f, 0), k.nul(m.FP)), s1421_mut_site(
                                                      k, m,
                                                      [&k, f]
                                                      {
                                                          return k.F(f, 0);
                                                      },
                                                      "h", true)));
    k.req(f, k.land(k.eq(k.deref(k.mem(k.F(f, 0), 0)), k.F(f, 1)), k.ne(k.F(f, 1), k.nul(m.IP))));
    const auto first {[&k, &m, f]
                      {
                          return k.land(k.ne(k.F(f, 0), k.nul(m.FP)), s1421_mut_site(
                                                                          k, m,
                                                                          [&k, f]
                                                                          {
                                                                              return k.F(f, 0);
                                                                          },
                                                                          "h", true));
                      }};
    const auto second {[&k, &m, f]
                       {
                           return k.land(k.ne(k.F(f, 1), k.nul(m.IP)), s1421_mut_site(
                                                                           k, m,
                                                                           [&k, f]
                                                                           {
                                                                               return k.F(f, 1);
                                                                           },
                                                                           "q", false));
                       }};
    if (swapped)
    {
        k.ens(f, k.land(second(), first()));
    }
    else
    {
        k.ens(f, k.land(first(), second()));
    }
    f->body = k.blk({k.b.fold_stmt(pred_inst(k, m.PF, k.pn(f->param_var(0))), k.at())});
    k.done(f);
    if (swapped)
    {
        k.fail_only("permission", f->end_loc, 7U, 1U, "returns without owning the whole allocation `q` points to");
    }
    else
    {
        k.fail_only("permission", f->end_loc, 2U, 1U,
                    "`h->items` owns on return, but it may share a block with a block site");
    }
}

// `T *make(void) ensures P(r) { return NULL; }` and `T *f(void) ensures r != NULL && owns_block(r)` returning its result: the list may be empty, the site's rows fail
void s1421_may_be_empty(Kit& k)
{
    const Deep d {deep_kit(k, 1U)};
    Function* make {k.fn("make", d.SP)};
    k.ens(make, deep_inst(k, d, k.R(make), "r"));
    make->body = k.blk({k.ret(k.nul(d.SP))});
    k.done(make);
    Function* f {k.fn("f", d.SP)};
    k.ens(f, k.land(k.ne(k.R(f), k.nul(d.SP)), s1421_site(
                                                   k, d,
                                                   [&k, f]
                                                   {
                                                       return k.R(f);
                                                   },
                                                   "r")));
    const Stmt* ret {k.ret(k.call(make, {}))};
    f->body = k.blk({ret});
    k.done(f);
    k.fail_only("permission", ret->loc, 6U, 0U, "returns without owning the whole allocation `r` points to");
}

void define_s1421_cases()
{
    lc("s1421_list_end",
       "the closed list is handed back under a block site of the `ensures`: the first node is opened at the end",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {s1421_fn(k, d, "f")};
           f->body = k.blk({s1421_fold(k, d, f->param_var(0))});
           k.done(f);
           in_order(k, {"perm(PL_node__0(", ">= write", "unfold acc(PL_node__0("});
           pb_has(k, "unfold acc(PL_node__0(", 1U, 1U);
       });
    lc("s1421_tree_end", "the same for a tree node, whose two subtrees stay closed",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 2U)};
           Function* f {s1421_fn(k, d, "f")};
           f->body = k.blk({s1421_fold(k, d, f->param_var(0))});
           k.done(f);
           pb_has(k, "unfold acc(PL_node__0(", 1U, 1U);
       });
    lc("s1421_list_result", "a site over the result of a returned list",
       [](Kit& k)
       {
           s1421_result(k, 1U);
       });
    lc("s1421_tree_result", "a site over the result of a returned tree",
       [](Kit& k)
       {
           s1421_result(k, 2U);
       });
    lc("s1421_list_param_reassigned",
       "the site is on the parameter's value on entry, not on the copy the body assigns: the entry's list is opened",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {s1421_fn(k, d, "f")};
           const Var* h {f->param_var(0)};
           f->body = k.blk({s1421_fold(k, d, h), k.asg(h, k.nul(d.SP))});
           k.done(f);
       });
    lc("s1421_list_return_and_end", "a `return` in the middle of a body and the end: each has its own line",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {k.fn("f", k.vd, {{"h", d.SP}, {"c", k.i32}})};
           s1421_takes_node(k, d, f, 0, "h");
           s1421_gives_node(k, d, f, 0, "h");
           const Var* c {f->param_var(1)};
           f->body = k.blk(
               {s1421_fold(k, d, f->param_var(0)), k.iff(k.ne(k.v(c), k.num(k.i32, "0")), k.blk({k.ret(nullptr)}))});
           k.done(f);
           pb_has(k, "unfold acc(PL_node__0(", 2U, 2U);
       });
    lc("s1421_list_return_in_loop", "a `return` in a loop that holds the list: the line stands in the landing",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {s1421_fn(k, d, "f")};
           const Var* h {f->param_var(0)};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
           const Stmt* loop {k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(range), k.cl(deep_inst(k, d, k.pn(h), "h"))},
                                   {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                                   k.blkc({k.iff(k.eq(k.v(i), k.num(k.i32, "1")), k.blk({k.ret(nullptr)})),
                                           k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))};
           f->body = k.blk({k.decl(i, k.num(k.i32, "0")), loop});
           k.done(f);
           in_order(k, {"label l_ret__1", "unfold acc(PL_node__0("});
           pb_has(k, "unfold acc(PL_node__0(", 2U, 2U);
       });
    lc("s1421_list_two_sites", "two sites: each node is opened, in the order of the `ensures`",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {k.fn("f", k.vd, {{"g", d.SP}, {"h", d.SP}})};
           s1421_takes_node(k, d, f, 0, "g");
           s1421_takes_node(k, d, f, 1, "h");
           s1421_gives_node(k, d, f, 0, "g");
           s1421_gives_node(k, d, f, 1, "h");
           f->body = k.blk({s1421_fold(k, d, f->param_var(0)), s1421_fold(k, d, f->param_var(1))});
           k.done(f);
           in_order(k, {"unfold acc(PL_node__0(", "unfold acc(PL_node__0("});
           pb_has(k, "unfold acc(PL_node__0(", 2U, 2U);
       });
    lc("s1421_list_after_call", "after a call that takes the list and gives it back",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* take {k.fn("take", k.vd, {{"x", d.SP}})};
           k.req(take, deep_inst(k, d, k.F(take, 0), "x"));
           k.ens(take, deep_inst(k, d, k.F(take, 0), "x"));
           take->body = k.blk({});
           k.done(take);
           Function* f {s1421_fn(k, d, "f")};
           f->body = k.blk({k.es(k.call(take, {k.pn(f->param_var(0))}))});
           k.done(f);
       });
    lc("s1421_list_after_walk",
       "after a kept walk over the parameter: the give-back returns the list, the site opens its first node",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {s1421_fn(k, d, "f")};
           const Var* h {f->param_var(0)};
           f->body = k.blk({walk_loop(k, d, h, walk_body(k, d, f, h, 1, "nx"), k.jid())});
           k.done(f);
           in_order(k, {"apply acc(PW_node__0(w_c_0)", "unfold acc(PL_node__0("});
       });
    lc("s1421_list_return_in_walk",
       "a `return` inside a kept walk: the line stands behind the give-back in the landing",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {s1421_fn(k, d, "f")};
           const Var* n {f->param_var(0)};
           Var* p {k.local(f, "p", d.SP)};
           f->body = k.blk(
               {k.decl(p, k.pn(n)),
                walk_loop(k, d, p,
                          walk_body(k, d, f, p, 1, "nx",
                                    {k.iff(k.ne(k.leaf(k.pn(p), 0), k.num(k.i32, "0")), k.blk({k.ret(nullptr)}))}),
                          k.jid()),
                k.ret(nullptr)});
           k.done(f);
           in_order(k, {"label l_ret__1", "apply acc(PW_node__0(w_c_0)", "unfold acc(PL_node__0("});
       });
    lc("s1421_no_node_site", "a block site over a structure that is no node (a stack that holds a list) has no line",
       [](Kit& k)
       {
           StructType* S {list_node(k)};
           Function* P {list_pred(k, S)};
           StructType* T {list_header(k, S)};
           T->members[1U].owning = true;
           Function* f {k.fn("f", k.vd, {{"s", k.ptr(k.st(T))}, {"q", k.ptr(k.i32)}})};
           const auto contract = [&](bool ens)
           {
               const Expr* c {k.land(k.land(k.b.atom(AtomKind::OwnsBlock, k.b.text(k.F(f, 0), "s"), -1, k.at()),
                                            pred_inst(k, P, k.b.text(k.deref(k.mem(k.F(f, 0), 1)), "s->head"))),
                                     k.b.atom(AtomKind::OwnsBlock, k.b.text(k.F(f, 1), "q"), -1, k.at()))};
               if (ens)
               {
                   k.ens(f, c);
               }
               else
               {
                   k.req(f, c);
               }
           };
           contract(false);
           contract(true);
           f->body = k.blk({});
           k.done(f);
           pb_has(k, "unfold acc(", 0U, 0U);
       });
    lc("s1421_list_handed_away", "the list is handed away before the end: the site's rows still fail",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* drop {s1421_drop(k, d)};
           Function* f {s1421_fn(k, d, "f")};
           f->body = k.blk({k.es(k.call(drop, {k.pn(f->param_var(0))}))});
           k.done(f);
           k.fail_only("permission", f->end_loc, 6U, 1U, "returns without owning the whole allocation `h` points to");
       });
    lc("s1421_list_node_freed", "the first node is freed before the end: the site's rows fail",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {s1421_fn(k, d, "f")};
           const Var* h {f->param_var(0)};
           f->body = k.blk({deep_unfold(k, d, h), k.es(k.call(d.frn, {k.pn(h)}))});
           k.done(f);
           k.fail_only("permission", f->end_loc, 6U, 1U, "returns without owning the whole allocation `h` points to");
       });
    lc("s1421_list_param_reassigned_dropped",
       "the entry's list is handed away and the parameter given a new node: the site is on the entry's value",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* drop {s1421_drop(k, d)};
           Function* f {s1421_fn(k, d, "f")};
           const Var* h {f->param_var(0)};
           f->body = k.blk({k.es(k.call(drop, {k.pn(h)})), k.asg(h, k.call(d.mn, {})),
                            k.iff(k.eq(k.pn(h), k.nul(d.SP)), k.blk({k.es(k.call(d.ab, {}))})),
                            k.lstore(k.pn(h), 0, k.num(k.i32, "0")), k.lstore(k.pn(h), 1, k.nul(d.SP))});
           k.done(f);
           k.fail_only("permission", f->end_loc, 6U, 1U, "returns without owning the whole allocation `h` points to");
       });
    lc("s1421_list_two_sites_of_one_list",
       "two sites, `h` and the node `h->next`: the second node's block leaves the list behind `h` short of its place",
       [](Kit& k)
       {
           s1421_two_sites_of_one_list(k, 1U, false);
       });
    lc("s1421_list_two_sites_of_one_list_swapped", "the same, the result's site first",
       [](Kit& k)
       {
           s1421_two_sites_of_one_list(k, 1U, true);
       });
    lc("s1421_tree_two_sites_of_one_tree", "the same over a tree and its left subtree",
       [](Kit& k)
       {
           s1421_two_sites_of_one_list(k, 2U, false);
       });
    lc("s1421_tree_two_sites_of_one_tree_swapped", "the same, the result's site first",
       [](Kit& k)
       {
           s1421_two_sites_of_one_list(k, 2U, true);
       });
    lc("s1421_pair_two_sites", "the same over a folder and its first item",
       [](Kit& k)
       {
           s1421_two_sites_of_a_pair(k, false);
       });
    lc("s1421_pair_two_sites_swapped", "the same, the item's site first",
       [](Kit& k)
       {
           s1421_two_sites_of_a_pair(k, true);
       });
    // ---- the leak rows behind the exchange (Audit E): they alone report what the function still holds beside the list its `ensures` asks for; no row of a block site does ----
    lc("s1421_list_rest_dropped",
       "`h->next = NULL` and the node folded again: the list that was behind `h` is still held at the end",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {s1421_fn(k, d, "f")};
           const Var* h {f->param_var(0)};
           f->body = k.blk({k.lstore(k.pn(h), 1, k.nul(d.SP)), s1421_fold(k, d, h)});
           k.done(f);
           pb_has(k, "unfold acc(PL_node__0(", 1U, 1U);
           k.fail_only("leak", f->end_loc, 1U, 0U, "may return while it still owns a list");
       });
    lc("s1421_list_second_node_folded", "a second node, made and folded by the function, is not handed back",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {s1421_fn(k, d, "f")};
           const Var* h {f->param_var(0)};
           Var* x {k.local(f, "x", d.SP)};
           f->body =
               k.blk({k.decl(x, k.call(d.mn, {})), k.iff(k.eq(k.pn(x), k.nul(d.SP)), k.blk({k.es(k.call(d.ab, {}))})),
                      k.lstore(k.pn(x), 0, k.num(k.i32, "1")), k.lstore(k.pn(x), 1, k.nul(d.SP)), s1421_fold(k, d, x),
                      s1421_fold(k, d, h)});
           k.done(f);
           pb_has(k, "unfold acc(PL_node__0(", 1U, 1U);
           k.fail_only("leak", f->end_loc, 1U, 0U, "may return while it still owns a list");
       });
    lc("s1421_tree_right_replaced",
       "a tree's right subtree replaced by the empty one: the old subtree is still held at the end",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 2U)};
           Function* f {s1421_fn(k, d, "f")};
           const Var* h {f->param_var(0)};
           f->body = k.blk({k.lstore(k.pn(h), 2, k.nul(d.SP)), s1421_fold(k, d, h)});
           k.done(f);
           pb_has(k, "unfold acc(PL_node__0(", 1U, 1U);
           k.fail_only("leak", f->end_loc, 1U, 0U, "may return while it still owns a tree");
       });
    lc("s1421_list_may_be_empty", "the list may be empty and the `ensures` asks for a node: the site's rows fail",
       [](Kit& k)
       {
           s1421_may_be_empty(k);
       });
}

} // namespace
