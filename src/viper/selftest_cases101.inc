// (included by selftest.cpp) S14 Part K, record 0077 items 1 to 7 and 9: a loop that walks a list or tree and keeps it.  `s14k_*` cases: the emitted order of the entry
// package, the ghosts, the step and its rows, the leak rows, the give-back; the shapes of walk (list, tree, `break`, `continue`, `return`, a `return` in an ordinary loop
// inside, two walks, a walk inside a loop that holds the list, a walk inside a walk over the other subtree, the place before `p = h;`); and the twins that fail.
namespace {

// `if` statements' loops and the walking statement: `unfold P(p); <before>; unfold P(p); next = p->m; p = next;`
std::vector<const Stmt*> walk_body(Kit& k, const Deep& d, Function* f, const Var* p, int member,
                                   const std::string& next_name, std::vector<const Stmt*> before = {})
{
    Var* next {k.local(f, next_name, d.SP)};
    std::vector<const Stmt*> s {deep_unfold(k, d, p)};
    s.insert(s.end(), before.begin(), before.end());
    s.push_back(deep_unfold(k, d, p));
    s.push_back(k.decl(next, k.leaf(k.pn(p), member)));
    s.push_back(k.asg(p, k.pn(next)));
    return s;
}

// `while (p != NULL) invariant P(p) measure P(p) { <body> }` with the id of a `break` or `continue`; `body` is one block with a closing brace
const Stmt* walk_loop(Kit& k, const Deep& d, const Var* p, const std::vector<const Stmt*>& body, int id,
                      const Stmt** out_body = nullptr)
{
    const Stmt* b {k.blkc(body)};
    if (out_body != nullptr)
    {
        *out_body = b;
    }
    return k.loop(k.ne(k.pn(p), k.nul(d.SP)), {k.cl(deep_inst(k, d, k.pn(p), "p"))},
                  {k.cl(deep_inst(k, d, k.pn(p), "p"))}, b, nullptr, LoopForm::While, id);
}

// `void walk(T *n) requires P(n) ensures P(n)`, the parameter `n` the list
Function* walk_fn(Kit& k, const Deep& d, const std::string& name, bool hands_back = true)
{
    Function* f {k.fn(name, k.vd, {{"n", d.SP}})};
    k.req(f, deep_inst(k, d, k.F(f, 0), "n"));
    if (hands_back)
    {
        k.ens(f, deep_inst(k, d, k.F(f, 0), "n"));
    }
    return f;
}

// `needles` occur in the emitted text in this order
void in_order(Kit& k, const std::vector<std::string>& needles)
{
    k.text_checks.push_back(
        [needles](const std::string& t) -> std::string
        {
            size_t at {0U};
            for (const std::string& n : needles)
            {
                const size_t hit {t.find(n, at)};
                if (hit == std::string::npos)
                {
                    return "missing after the earlier ones: `" + n + "`";
                }
                at = hit + n.size();
            }
            return std::string {};
        });
}

// The rules of `check_program` over give-backs and jump marks (record 0077 items 5 and 7).  Each case builds a walk, lets `place_give_backs` place it as the driver does, then changes what was placed
// (`Kit::after_place`); `check_program` recomputes the placement and refuses the difference.
std::vector<const Stmt*>& stmts_of(const Stmt* block)
{
    return const_cast<Stmt*>(block)->stmts;
}

// the give-back among `block`'s direct statements
std::vector<const Stmt*>::iterator give_back_in(std::vector<const Stmt*>& block)
{
    return std::find_if(block.begin(), block.end(),
                        [](const Stmt* c)
                        {
                            return c->kind == Stmt::Kind::GiveBack;
                        });
}

// `void walk(T *n) { <the walk over n>; int i = 0; while (i < 3) { i = i + 1; } }`: the placed block is the walk, its give-back, the declaration, the ordinary loop
struct Placed
{
    const Stmt* body {nullptr};
    const Stmt* walk {nullptr};
    const Stmt* decl {nullptr};
    const Stmt* other {nullptr};
};

Placed placed_walk(Kit& k)
{
    const Deep d {deep_kit(k, 1U)};
    Function* f {walk_fn(k, d, "walk")};
    const Var* n {f->param_var(0)};
    Var* i {k.local(f, "i", k.i32)};
    Placed p;
    p.walk = walk_loop(k, d, n, walk_body(k, d, f, n, 1, "nx"), k.jid());
    p.decl = k.decl(i, k.num(k.i32, "0"));
    const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
    p.other = k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(range)}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                    k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}));
    p.body = k.blk({p.walk, p.decl, p.other});
    f->body = p.body;
    k.done(f);
    return p;
}

// `void walk(T *n) { <a walk over n with `if (p->x != 0) return;` in it>; return; }`
struct Jumping
{
    const Stmt* jump {nullptr};
    const Stmt* inside {nullptr}; // a statement of the walk's body that is no jump
};

Jumping returning_walk(Kit& k)
{
    const Deep d {deep_kit(k, 1U)};
    Function* f {walk_fn(k, d, "walk")};
    const Var* n {f->param_var(0)};
    Jumping j;
    j.jump = k.ret(nullptr);
    std::vector<const Stmt*> body {
        walk_body(k, d, f, n, 1, "nx", {k.iff(k.ne(k.leaf(k.pn(n), 0), k.num(k.i32, "0")), k.blk({j.jump}))})};
    j.inside = body.back();
    f->body = k.blk({walk_loop(k, d, n, body, k.jid()), k.ret(nullptr)});
    k.done(f);
    return j;
}

void s14k_list_text(Kit& k)
{
    // the wrapper, the ghosts, the entry package, the invariant, the ghost `w_p`, the step under `v != w_p` with its rows before the `package` and its script, the wand
    // row after the token and list rows, the give-back and the backstops at the end
    in_order(k, {"predicate PW_node__0(x: Ref) {",
                 "var w_h_0: Ref",
                 "var w_c_0: Ref",
                 "var w_r_0: Bool",
                 "w_h_0 := null",
                 "w_r_0 := false",
                 "w_r_0 := true",
                 "package acc(PW_node__0(",
                 "invariant acc(PW_node__0(",
                 "decreases PL_node__0(",
                 "w_p_0 := ",
                 "!= w_p_0) {",
                 "assert (w_p_0 != null) ==>",
                 "package acc(PW_node__0(",
                 "unfold acc(PW_node__0(",
                 "fold acc(PL_node__0(w_p_0), write)",
                 "fold acc(PW_node__0(w_p_0), write)",
                 "apply acc(PW_node__0(w_p_0), write) --* acc(PW_node__0(w_h_0), write)",
                 "assert forperm a: Ref, b: Ref [acc(PW_node__0(a), write) --* acc(PW_node__0(b), write)] :: (a == ",
                 "w_c_0 := ",
                 "if (w_r_0 && (perm(acc(PW_node__0(w_c_0), write) --* acc(PW_node__0(w_h_0), write)) > none)) {",
                 "fold acc(PW_node__0(w_c_0), write)",
                 "apply acc(PW_node__0(w_c_0), write) --* acc(PW_node__0(w_h_0), write)",
                 "unfold acc(PW_node__0(w_h_0), write)",
                 "==> (perm(PL_node__0(w_h_0)) < write)",
                 "assert forperm a: Ref, b: Ref [acc(PW_node__0(a), write) --* acc(PW_node__0(b), write)] :: false",
                 "assert forperm x: Ref [PW_node__0(x)] :: false"});
    // the root's own `fold` of the passed node is the script's alone
    pb_has(k, "fold acc(PL_node__0(w_p_0), write)", 1U, 1U);
}

void define_s14k_cases()
{
    lc("s14k_walk_list", "a walk over a list keeps it: the function hands the list back after the loop",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           f->body = k.blk({walk_loop(k, d, n, walk_body(k, d, f, n, 1, "nx"), k.jid())});
           k.done(f);
           s14k_list_text(k);
       });
    lc("s14k_walk_list_dropped", "a walk whose list nobody takes: one leak at the loop's closing brace (item 6's row)",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk", false)};
           const Var* n {f->param_var(0)};
           const Stmt* body {nullptr};
           f->body = k.blk({walk_loop(k, d, n, walk_body(k, d, f, n, 1, "nx"), k.jid(), &body)});
           k.done(f);
           k.fail_only("leak", body->end_loc, 1U, 0U, "which its `ensures` does not hand back");
       });
    lc("s14k_walk_two_nodes", "a walk that passes two nodes in one iteration fails at the link row of the step",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           Var* nx {k.local(f, "nx", d.SP)};
           Var* nn {k.local(f, "nn", d.SP)};
           const Stmt* body {nullptr};
           f->body = k.blk(
               {walk_loop(k, d, n,
                          {deep_unfold(k, d, n), k.decl(nx, k.leaf(k.pn(n), 1)), k.asg(n, k.pn(nx)),
                           k.iff(k.ne(k.pn(n), k.nul(d.SP)),
                                 k.blk({deep_unfold(k, d, n), k.decl(nn, k.leaf(k.pn(n), 1)), k.asg(n, k.pn(nn))}))},
                          k.jid(), &body)});
           k.done(f);
           k.fail_only("leak", body->end_loc, 1U, 0U, "that node must still point to the next");
       });
    lc("s14k_walk_tree", "a descent of a tree keeps it, by whichever link it goes",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 2U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           Var* nx {k.local(f, "nx", d.SP)};
           Var* ny {k.local(f, "ny", d.SP)};
           f->body = k.blk(
               {walk_loop(k, d, n,
                          {deep_unfold(k, d, n), k.decl(nx, k.leaf(k.pn(n), 1)),
                           k.iff(k.ne(k.leaf(k.pn(n), 0), k.num(k.i32, "0")), k.blk({k.asg(n, k.pn(nx))}),
                                 k.blk({deep_unfold(k, d, n), k.decl(ny, k.leaf(k.pn(n), 2)), k.asg(n, k.pn(ny))}))},
                          k.jid())});
           k.done(f);
           pb_has(k, "fold acc(PL_node__0(w_p_0), write)", 1U, 1U);
       });
    lc("s14k_walk_break", "a search with `break`: the step before the `break` and the give-back after the loop",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           const int id {k.jid()};
           f->body = k.blk({walk_loop(
               k, d, n,
               walk_body(k, d, f, n, 1, "nx", {k.iff(k.ne(k.leaf(k.pn(n), 0), k.num(k.i32, "0")), k.blk({k.brk(id)}))}),
               id)});
           k.done(f);
           pb_has(k, "goto l_brk__", 2U, 2U);
           pb_has(k, "package acc(PW_node__0(", 3U, 3U);
       });
    lc("s14k_walk_continue", "a `continue` reaches the step at the back edge",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           const int id {k.jid()};
           Var* nx {k.local(f, "nx", d.SP)};
           f->body = k.blk({walk_loop(k, d, n,
                                      {deep_unfold(k, d, n), k.decl(nx, k.leaf(k.pn(n), 1)), k.asg(n, k.pn(nx)),
                                       k.iff(k.eq(k.pn(n), k.nul(d.SP)), k.blk({k.cnt(id)}))},
                                      id)});
           k.done(f);
       });
    lc("s14k_walk_return",
       "a search with `return` in the loop: the step before the jump, the give-back before the return's rows",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           f->body = k.blk(
               {walk_loop(k, d, n,
                          walk_body(k, d, f, n, 1, "nx",
                                    {k.iff(k.ne(k.leaf(k.pn(n), 0), k.num(k.i32, "0")), k.blk({k.ret(nullptr)}))}),
                          k.jid()),
                k.ret(nullptr)});
           k.done(f);
           in_order(k, {"w_c_0 := ", "goto l_ret__1", "label l_ret__1",
                        "apply acc(PW_node__0(w_c_0), write) --* acc(PW_node__0(w_h_0), write)"});
       });
    lc("s14k_walk_return_from_inner_loop",
       "a `return` in an ordinary loop inside a walk: the walk's step stands in the landing, where the walk's state is back",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
           const Stmt* inner {k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(range)},
                                    {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                                    k.blk({k.iff(k.eq(k.v(i), k.num(k.i32, "2")), k.blk({k.ret(nullptr)})),
                                           k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))};
           f->body = k.blk(
               {walk_loop(k, d, n, walk_body(k, d, f, n, 1, "nx", {k.decl(i, k.num(k.i32, "0")), inner}), k.jid())});
           k.done(f);
           in_order(k, {"goto l_ret__1", "label l_ret__1", "!= w_p_0) {", "apply acc(PW_node__0(w_c_0)"});
       });
    lc("s14k_walk_two_walks", "two walks in a row over one list: each is given back before the next begins",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           Var* p {k.local(f, "p", d.SP)};
           const Stmt* first {walk_loop(k, d, n, walk_body(k, d, f, n, 1, "nx"), k.jid())};
           f->body = k.blk({k.decl(p, k.pn(n)), walk_loop(k, d, p, walk_body(k, d, f, p, 1, "py"), k.jid()), first});
           k.done(f);
           pb_has(k, "var w_h_1: Ref", 1U, 1U);
       });
    lc("s14k_walk_restart_before_assignment",
       "a walk whose cursor is assigned again from the head: the list is given back before that assignment, so a second walk may begin",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           Var* p {k.local(f, "p", d.SP)};
           const Stmt* a {walk_loop(k, d, p, walk_body(k, d, f, p, 1, "nx"), k.jid())};
           const Stmt* b {walk_loop(k, d, p, walk_body(k, d, f, p, 1, "ny"), k.jid())};
           f->body = k.blk({k.decl(p, k.pn(n)), a, k.asg(p, k.pn(n)), b});
           k.done(f);
       });
    lc("s14k_walk_nested_in_loop",
       "a walk inside a loop that holds the list: the walk's ghosts are reset at the top of the outer body, the give-back stands in it",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           Var* p {k.local(f, "p", d.SP)};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
           const Stmt* walk {walk_loop(k, d, p, walk_body(k, d, f, p, 1, "nx"), k.jid())};
           const Stmt* outer {k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(range), k.cl(deep_inst(k, d, k.pn(n), "n"))},
                                    {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                                    k.blkc({k.decl(p, k.pn(n)), walk, k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))};
           f->body = k.blk({k.decl(i, k.num(k.i32, "0")), outer});
           k.done(f);
           pb_has(k, "w_h_0 := null", 2U, 2U);
           pb_has(k, "w_r_0 := false", 2U, 2U);
       });
    lc("s14k_walk_in_walk_other_subtree",
       "a walk inside a walk over the other subtree: both are kept, each has its own ghosts and give-back",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 2U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           Var* p {k.local(f, "p", d.SP)};
           Var* r {k.local(f, "r", d.SP)};
           const Stmt* inner {walk_loop(k, d, p, walk_body(k, d, f, p, 1, "px"), k.jid())};
           f->body = k.blk({walk_loop(
               k, d, n, walk_body(k, d, f, n, 1, "nx", {k.decl(r, k.leaf(k.pn(n), 2)), k.decl(p, k.pn(r)), inner}),
               k.jid())});
           k.done(f);
           pb_has(k, "var w_h_1: Ref", 1U, 1U);
       });
    lc("s14k_walk_nested_did_not_run",
       "a walk under an `if` inside a walk whose body runs with a null cursor: the walk that did not run gives nothing back, so it leaves the outer walk's wand over the null cursor alone",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {k.fn("walk", k.vd, {{"n", d.SP}, {"c", k.i32}})};
           k.req(f, deep_inst(k, d, k.F(f, 0), "n"));
           k.req(f, k.land(k.le(k.num(k.i32, "0"), k.F(f, 1)), k.le(k.F(f, 1), k.num(k.i32, "10"))));
           k.ens(f, deep_inst(k, d, k.F(f, 0), "n"));
           const Var* n {f->param_var(0)};
           const Var* c {f->param_var(1)};
           Var* p {k.local(f, "p", d.SP)};
           const Stmt* inner {walk_loop(k, d, p, walk_body(k, d, f, p, 1, "px"), k.jid())};
           const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(c)), k.le(k.v(c), k.num(k.i32, "10")))};
           Var* nx {k.local(f, "nx", d.SP)};
           f->body = k.blk(
               {k.whl(k.lt(k.v(c), k.num(k.i32, "10")), {k.cl(deep_inst(k, d, k.pn(n), "n")), k.cl(range)},
                      {k.cl(k.sub(k.num(k.i32, "10"), k.v(c)))},
                      k.blkc({k.decl(p, k.nul(d.SP)),
                              k.iff(k.ne(k.pn(n), k.nul(d.SP)),
                                    k.blk({deep_unfold(k, d, n), k.asg(p, k.leaf(k.pn(n), 1)), inner})),
                              k.iff(k.ne(k.pn(p), k.nul(d.SP)), k.blk({k.asg(c, k.num(k.i32, "9"))})),
                              k.iff(k.ne(k.pn(n), k.nul(d.SP)),
                                    k.blk({deep_unfold(k, d, n), k.decl(nx, k.leaf(k.pn(n), 1)), k.asg(n, k.pn(nx))})),
                              k.asg(c, k.add(k.v(c), k.num(k.i32, "1")))}))});
           k.done(f);
           pb_has(k, "var w_r_1: Bool", 1U, 1U);
           pb_has(k, "if (w_r_1 && (perm(acc(PW_node__0(w_c_1)", 1U, 1U);
       });
    lc("s14k_walk_freed_cursor",
       "the node the walk stopped at is freed before the list is given back: the give-back's rows fail",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           const int id {k.jid()};
           const Stmt* loop {walk_loop(
               k, d, n,
               walk_body(k, d, f, n, 1, "nx", {k.iff(k.ne(k.leaf(k.pn(n), 0), k.num(k.i32, "0")), k.blk({k.brk(id)}))}),
               id)};
           const Stmt* drop {
               k.iff(k.ne(k.pn(n), k.nul(d.SP)), k.blk({deep_unfold(k, d, n), k.es(k.call(d.frn, {k.pn(n)}))}))};
           f->body = k.blk({loop, drop});
           k.done(f);
           k.fail_only("permission", drop->loc, 28U, 1U, "cannot put the list back together after the loop");
       });
    rc("s14k_reject_give_back_missing", "do not stand where record 0077 item 7 puts them",
       [](Kit& k)
       {
           const Placed p {placed_walk(k)};
           k.after_place = [p]
           {
               std::vector<const Stmt*>& s {stmts_of(p.body)};
               s.erase(give_back_in(s));
           };
       });
    rc("s14k_reject_give_back_extra", "do not stand where record 0077 item 7 puts them",
       [](Kit& k)
       {
           placed_walk(k);
           k.after_place = [&k]
           {
               place_give_backs(k.prog);
           };
       });
    rc("s14k_reject_give_back_moved", "do not stand where record 0077 item 7 puts them",
       [](Kit& k)
       {
           const Placed p {placed_walk(k)};
           k.after_place = [p]
           {
               std::vector<const Stmt*>& s {stmts_of(p.body)};
               const auto g {give_back_in(s)};
               std::iter_swap(g, g + 1);
           };
       });
    rc("s14k_reject_give_back_over_an_ordinary_loop", "do not stand where record 0077 item 7 puts them",
       [](Kit& k)
       {
           const Placed p {placed_walk(k)};
           k.after_place = [p]
           {
               const_cast<Stmt*>(*give_back_in(stmts_of(p.body)))->walk = p.other;
           };
       });
    rc("s14k_reject_give_back_over_no_loop", "a give-back that names no loop, or holds an operand",
       [](Kit& k)
       {
           const Placed p {placed_walk(k)};
           k.after_place = [p]
           {
               const_cast<Stmt*>(*give_back_in(stmts_of(p.body)))->walk = p.decl;
           };
       });
    rc("s14k_reject_give_back_with_an_operand", "a give-back that names no loop, or holds an operand",
       [](Kit& k)
       {
           const Placed p {placed_walk(k)};
           const Expr* e {k.num(k.i32, "0")};
           k.after_place = [p, e]
           {
               const_cast<Stmt*>(*give_back_in(stmts_of(p.body)))->expr = e;
           };
       });
    rc("s14k_reject_give_back_position",
       "a give-back that does not take the position of the statement it stands behind",
       [](Kit& k)
       {
           const Placed p {placed_walk(k)};
           const SrcLoc elsewhere {k.at()};
           k.after_place = [p, elsewhere]
           {
               const_cast<Stmt*>(*give_back_in(stmts_of(p.body)))->loc = elsewhere;
           };
       });
    rc("s14k_reject_give_back_first_in_a_block", "a give-back that does not stand behind a statement of a block",
       [](Kit& k)
       {
           const Placed p {placed_walk(k)};
           k.after_place = [p]
           {
               std::vector<const Stmt*>& s {stmts_of(p.body)};
               const auto g {give_back_in(s)};
               std::rotate(s.begin(), g, g + 1);
           };
       });
    rc("s14k_reject_give_back_as_an_if_arm", "a give-back that is no direct statement of a block",
       [](Kit& k)
       {
           const Placed p {placed_walk(k)};
           const Stmt* host {k.iff(k.yes(), k.blk({}))};
           k.after_place = [p, host]
           {
               std::vector<const Stmt*>& s {stmts_of(p.body)};
               const auto g {give_back_in(s)};
               const_cast<Stmt*>(host)->then_body = *g;
               *g = host;
           };
       });
    rc("s14k_reject_give_back_twice", "a statement stands twice in a function with a kept walk",
       [](Kit& k)
       {
           const Placed p {placed_walk(k)};
           k.after_place = [p]
           {
               // (the give-backs themselves are ignored by the placement, so it is a statement of the program that stands twice)
               std::vector<const Stmt*>& s {stmts_of(p.body)};
               s.push_back(p.decl);
           };
       });
    rc("s14k_reject_jump_marks_missing", "do not carry the marks of record 0077 items 5 and 7",
       [](Kit& k)
       {
           const Jumping j {returning_walk(k)};
           k.after_place = [j]
           {
               const_cast<Stmt*>(j.jump)->kept_actions.clear();
           };
       });
    rc("s14k_reject_jump_marks_order", "do not carry the marks of record 0077 items 5 and 7",
       [](Kit& k)
       {
           const Jumping j {returning_walk(k)};
           k.after_place = [j]
           {
               std::vector<KeptAction>& a {const_cast<Stmt*>(j.jump)->kept_actions};
               std::reverse(a.begin(), a.end());
           };
       });
    rc("s14k_reject_marks_on_no_jump", "marks of a kept walk on a statement that is no jump",
       [](Kit& k)
       {
           const Jumping j {returning_walk(k)};
           k.after_place = [j]
           {
               const_cast<Stmt*>(j.inside)->kept_actions = j.jump->kept_actions;
           };
       });
    rc("s14k_reject_give_back_in_a_lemma", "a statement that a lemma's body does not hold",
       [](Kit& k)
       {
           Function* lem {lemma_fn(k, "lem", {})};
           Stmt* g {k.prog.new_stmt()};
           g->kind = Stmt::Kind::GiveBack;
           g->loc = k.at();
           lem->body = k.blk({g});
           k.done(lem);
       });
}

// Record 0077 item 10 (Part C): a kept walk whose condition or `for` step dereferences its cursor.  `walk_c_loop`: `while (<c>) invariant P(p) && <more> measure P(p) { <body> }` with
// the condition's inserted `unfold`s in front of the body (`Builder::with_head_unfolds`)
const Stmt* walk_c_loop(Kit& k, const Deep& d, const Var* p, const Expr* c, std::vector<Clause> more,
                        const std::vector<const Stmt*>& body, std::vector<const Stmt*> head, int id,
                        const Stmt** out_body = nullptr)
{
    const Stmt* b {k.blkc(body)};
    if (out_body != nullptr)
    {
        *out_body = b;
    }
    std::vector<Clause> inv {k.cl(deep_inst(k, d, k.pn(p), "p"))};
    inv.insert(inv.end(), more.begin(), more.end());
    const Stmt* loop {
        k.loop(c, std::move(inv), {k.cl(deep_inst(k, d, k.pn(p), "p"))}, b, nullptr, LoopForm::While, id)};
    return k.b.with_head_unfolds(loop, std::move(head));
}

// `unfold P(p->m)`, the inserted `unfold` of a chain of one link
const Stmt* chain_unfold(Kit& k, const Deep& d, const Var* p, int member)
{
    return k.b.unfold_stmt(pred_inst(k, d.P, k.leaf(k.pn(p), member)), k.at(), true);
}

// the walking statement of a list without the `unfold`s of the condition: `unfold P(p); next = p->next; p = next;`
std::vector<const Stmt*> step_body(Kit& k, const Deep& d, Function* f, const Var* p, const std::string& next_name)
{
    Var* next {k.local(f, next_name, d.SP)};
    return {deep_unfold(k, d, p), k.decl(next, k.leaf(k.pn(p), 1)), k.asg(p, k.pn(next))};
}

// `for (<p already at the head>; <c>; p = p->next) invariant P(p) && <more> measure P(p) { <body> }`: the step's `unfold` in the step, the condition's in front of the body
const Stmt* walk_for_loop(Kit& k, const Deep& d, const Var* p, const Expr* c, std::vector<Clause> more,
                          const std::vector<const Stmt*>& body, std::vector<const Stmt*> head, int id,
                          const Stmt** out_body = nullptr)
{
    const Stmt* b {k.blkc(body)};
    if (out_body != nullptr)
    {
        *out_body = b;
    }
    std::vector<Clause> inv {k.cl(deep_inst(k, d, k.pn(p), "p"))};
    inv.insert(inv.end(), more.begin(), more.end());
    const Stmt* step {k.asg(p, k.leaf(k.pn(p), 1))};
    const Stmt* loop {k.loop(c, std::move(inv), {k.cl(deep_inst(k, d, k.pn(p), "p"))}, b, step, LoopForm::While, id)};
    k.b.with_step_unfolds(loop, {deep_unfold(k, d, p)});
    return k.b.with_head_unfolds(loop, std::move(head));
}

// `void walk(T *n) requires P(n) && n != NULL ensures P(n)`
Function* walk_nn_fn(Kit& k, const Deep& d, const std::string& name)
{
    Function* f {walk_fn(k, d, name)};
    k.req(f, k.ne(k.F(f, 0), k.nul(d.SP)));
    return f;
}

void define_s14c_cases()
{
    lc("s14c_walk_cond_next",
       "a walk to the last node (`while (n->next != NULL)`): the `unfold` at the top of the iteration before the test; the give-back closes the node the test left open",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_nn_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           const Expr* c {k.ne(k.leaf(k.pn(n), 1), k.nul(d.SP))};
           f->body = k.blk({walk_c_loop(k, d, n, c, {k.cl(k.ne(k.pn(n), k.nul(d.SP)))}, step_body(k, d, f, n, "nx"),
                                        {deep_unfold(k, d, n)}, k.jid())});
           k.done(f);
           in_order(k, {"w_p_0 := ", "unfold acc(PL_node__0(", "if (!", "goto l_brk__", "!= w_p_0) {", "label l_brk__",
                        "w_c_0 := ", "if (perm(PL_node__0(w_c_0)) < write) {", "apply acc(PW_node__0(w_c_0)"});
       });
    lc("s14c_walk_cond_chain",
       "a condition that reads through the next node (`n->next != NULL && n->next->x != 0`): the chain's `unfold` stands after the cursor's, both before the test",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_nn_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           const Expr* c {
               k.land(k.ne(k.leaf(k.pn(n), 1), k.nul(d.SP)), k.ne(k.leaf(k.leaf(k.pn(n), 1), 0), k.num(k.i32, "0")))};
           f->body = k.blk({walk_c_loop(k, d, n, c, {k.cl(k.ne(k.pn(n), k.nul(d.SP)))}, step_body(k, d, f, n, "nx"),
                                        {deep_unfold(k, d, n), chain_unfold(k, d, n, 1)}, k.jid())});
           k.done(f);
           in_order(k, {"w_p_0 := ", "unfold acc(PL_node__0(", "unfold acc(PL_node__0(", "goto l_brk__"});
       });
    lc("s14c_walk_for_step",
       "`for (p = n; p != NULL; p = p->next)` with a `continue`: the step's `unfold` stands in the step, after the continue label",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           Var* p {k.local(f, "p", d.SP)};
           const int id {k.jid()};
           const Stmt* skip {k.iff(k.ne(k.leaf(k.pn(p), 0), k.num(k.i32, "0")), k.blk({k.cnt(id)}))};
           f->body = k.blk({k.decl(p, k.pn(n)), walk_for_loop(k, d, p, k.ne(k.pn(p), k.nul(d.SP)), {},
                                                              {deep_unfold(k, d, p), skip}, {}, id)});
           k.done(f);
           in_order(k, {"label l_cont__", "unfold acc(PL_node__0(", "!= w_p_0) {", "label l_brk__",
                        "apply acc(PW_node__0(w_c_0)"});
       });
    lc("s14c_walk_for_append",
       "`for (p = n; p->next != NULL; p = p->next) {}`: the cursor is read in the condition and in the step of one walk",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_nn_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           Var* p {k.local(f, "p", d.SP)};
           f->body = k.blk({k.decl(p, k.pn(n)),
                            walk_for_loop(k, d, p, k.ne(k.leaf(k.pn(p), 1), k.nul(d.SP)),
                                          {k.cl(k.ne(k.pn(p), k.nul(d.SP)))}, {}, {deep_unfold(k, d, p)}, k.jid())});
           k.done(f);
           in_order(k,
                    {"w_p_0 := ", "unfold acc(PL_node__0(", "goto l_brk__", "unfold acc(PL_node__0(", "!= w_p_0) {"});
       });
    lc("s14c_walk_cond_null_cursor",
       "the condition dereferences a cursor that may be null: the `unfold` is guarded and the read is a null dereference",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           const Expr* read {k.leaf(k.pn(n), 1)};
           const Expr* c {k.ne(read, k.nul(d.SP))};
           f->body = k.blk({walk_c_loop(k, d, n, c, {}, step_body(k, d, f, n, "nx"), {deep_unfold(k, d, n)}, k.jid())});
           k.done(f);
           k.fail("null-dereference", read->loc);
       });
    rc("s14c_reject_head_unfold_no_kept_walk", "and the loop is no kept walk",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
           const Stmt* loop {k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(range), k.cl(deep_inst(k, d, k.pn(n), "n"))},
                                   {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                                   k.blkc({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))};
           k.b.with_head_unfolds(loop, {deep_unfold(k, d, n)});
           f->body = k.blk({k.decl(i, k.num(k.i32, "0")), loop});
           k.done(f);
       });
    rc("s14c_reject_step_unfold_no_kept_walk", "and the loop is no kept walk",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* range {k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3")))};
           const Stmt* loop {k.loop(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(range), k.cl(deep_inst(k, d, k.pn(n), "n"))},
                                    {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blkc({}),
                                    k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))), LoopForm::While, k.jid())};
           k.b.with_step_unfolds(loop, {deep_unfold(k, d, n)});
           f->body = k.blk({k.decl(i, k.num(k.i32, "0")), loop});
           k.done(f);
       });
    rc("s14c_reject_head_unfold_over_another_pointer", "no inserted `unfold` over the walking pointer",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           Var* p {k.local(f, "p", d.SP)};
           f->body = k.blk(
               {k.decl(p, k.nul(d.SP)), walk_c_loop(k, d, n, k.ne(k.pn(n), k.nul(d.SP)), {},
                                                    step_body(k, d, f, n, "nx"), {deep_unfold(k, d, p)}, k.jid())});
           k.done(f);
       });
    rc("s14c_reject_step_unfold_over_another_pointer", "no inserted `unfold` over the walking pointer",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           Var* p {k.local(f, "p", d.SP)};
           Var* r {k.local(f, "r", d.SP)};
           const Stmt* loop {
               walk_for_loop(k, d, p, k.ne(k.pn(p), k.nul(d.SP)), {}, {deep_unfold(k, d, p)}, {}, k.jid())};
           stmts_of(loop->step)[0U] = deep_unfold(k, d, r);
           f->body = k.blk({k.decl(r, k.nul(d.SP)), k.decl(p, k.pn(n)), loop});
           k.done(f);
       });
    rc("s14c_reject_head_unfold_not_leading", "is no first statement of a kept walk's body",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           const Stmt* loop {walk_c_loop(k, d, n, k.ne(k.pn(n), k.nul(d.SP)), {}, step_body(k, d, f, n, "nx"),
                                         {deep_unfold(k, d, n)}, k.jid())};
           std::vector<const Stmt*>& s {stmts_of(loop->body)};
           std::iter_swap(s.begin(), s.begin() + 1);
           f->body = k.blk({loop});
           k.done(f);
       });
    // (kept_walk refuses a written `unfold` of the walked instance, so the loop is no kept walk before the statement's own `inserted` is asked)
    rc("s14c_reject_head_unfold_not_inserted", "and the loop is no kept walk",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           const Stmt* u {deep_unfold(k, d, n)};
           const Stmt* loop {
               walk_c_loop(k, d, n, k.ne(k.pn(n), k.nul(d.SP)), {}, step_body(k, d, f, n, "nx"), {u}, k.jid())};
           const_cast<Stmt*>(u)->inserted = false;
           f->body = k.blk({loop});
           k.done(f);
       });
    // Record 0077 items 1 and 11: the clause stands on a kept walk over a user's predicate alone.  The program is the walk of `s14c_walk_cond_next` without its condition's read, with a clause on its loop:
    // `check_program` refuses the loop (so it never reaches lowering), and `kept_walk` does not name it (`KeptReject::keeps_clause`), which the second case sees through the rule about an `unfold`
    // before a test.
    rc("s14c_reject_loop_with_a_keeps_clause",
       "a `CERASTES_KEEPS` on a loop that is no kept walk over a user's predicate",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           const Stmt* loop {walk_loop(k, d, n, walk_body(k, d, f, n, 1, "nx"), k.jid())};
           KeepsClause keeps;
           keeps.when = k.yes();
           keeps.then = k.yes();
           k.b.with_keeps(loop, std::move(keeps));
           f->body = k.blk({loop});
           k.done(f);
       });
    rc("s14c_reject_head_unfold_in_a_loop_with_a_keeps_clause", "and the loop is no kept walk",
       [](Kit& k)
       {
           const Deep d {deep_kit(k, 1U)};
           Function* f {walk_fn(k, d, "walk")};
           const Var* n {f->param_var(0)};
           const Stmt* loop {walk_c_loop(k, d, n, k.ne(k.pn(n), k.nul(d.SP)), {}, step_body(k, d, f, n, "nx"),
                                         {deep_unfold(k, d, n)}, k.jid())};
           KeepsClause keeps;
           keeps.when = k.yes();
           keeps.then = k.yes();
           k.b.with_keeps(loop, std::move(keeps));
           f->body = k.blk({loop});
           k.done(f);
       });
}

} // namespace
