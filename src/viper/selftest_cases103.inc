// (included by selftest.cpp) S14 Part F, record 0077 items 3 to 7, 11, 12 and 14: a loop that walks a user's predicate and keeps it, with `CERASTES_KEEPS(when, then)`.  `s14f_*` cases: the
// emitted order of the wrapper and the getter over it, the ghosts, the entry package, the step (link row, the script's two marked rows, the `package` that only a changed ghost asks for),
// the leak rows and the give-back; the shapes of walk (`break`, `return`, a walk inside a loop that holds the list); a getter of each result type; the twins that fail at each row; and
// `check_program`'s refusals of a clause.
namespace {

// `nodes(n)` and `nodes_count` of `list_make`, and `int walk(struct node *h) requires nodes(h) ensures nodes(h) [&& result == nodes_count(h)] { n = h; i = 0; while (n != NULL) invariant
// nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) measure nodes_count(n) keeps(when, then) { unfold nodes(n); nx = n->next; n = nx; i = i + 1; } return i; }`
struct KeepsKit
{
    ListKit l;
    Function* f {nullptr};
    const Var* h {nullptr};
    const Var* n {nullptr};
    const Var* i {nullptr};
    SrcLoc clause;
    int id {0}; // the loop's, for a `break`
    const Stmt* body {nullptr};
    const Stmt* loop {nullptr};
    Function* g {nullptr}; // a further getter of `nodes`, for the clause
};

const Expr* keeps_count(Kit& k, const KeepsKit& c, const Expr* over)
{
    return k.b.apply(c.l.count, {over}, "nodes_count(n)", k.at());
}
const Expr* keeps_int_max(Kit& k)
{
    return k.num(k.i32, "2147483647");
}

// The parts a case changes: the two conditions (and the ghosts and the marks they hold) and what the body does after the cursor moved
struct KeepsShape
{
    const Expr* when {nullptr};
    const Expr* then {nullptr};
    std::vector<const Expr*> ghosts;
    std::vector<const Expr*> whole;
};

using KeepsBuild = std::function<KeepsShape(Kit&, const KeepsKit&)>;
using KeepsBody = std::function<std::vector<const Stmt*>(Kit&, const KeepsKit&)>;
using KeepsGetter = std::function<Function*(Kit&, const ListKit&)>;

// the getter `name` of type `ret` over `nodes(n)`: `unfolding nodes(n) in value(n)`
Function* keeps_getter(Kit& k, const ListKit& l, const std::string& name, Type ret,
                       const std::function<const Expr*(Function*)>& value)
{
    Function* g {k.fn(name, ret, {{"n", l.SP}})};
    g->pure = true;
    k.req(g, pred_inst(k, l.nodes, k.F(g, 0)));
    g->pure_body = k.b.unfolding(pred_inst(k, l.nodes, k.F(g, 0)), value(g), name + "(n)", k.at());
    k.done(g);
    return g;
}

// `nodes_count(n) <= INT_MAX - i` and `cerastes_whole(nodes_count(n)) == i + nodes_count(n) + plus`
KeepsShape keeps_counting(Kit& k, const KeepsKit& c)
{
    KeepsShape s;
    const Expr* max {k.sub(keeps_int_max(k), k.v(c.i))};
    s.when = k.le(keeps_count(k, c, k.pn(c.n)), max);
    const Expr* whole {keeps_count(k, c, k.pn(c.n))};
    const Expr* passed {k.v(c.i)};
    s.then = k.eq(whole, k.add(passed, keeps_count(k, c, k.pn(c.n))));
    s.ghosts = {max, passed};
    s.whole = {whole};
    return s;
}

// `keeps_counting` with one more fact in `then`, `more(whole)`, and the ghosts that fact adds
KeepsShape keeps_counting_and(Kit& k, const KeepsKit& c,
                              const std::function<const Expr*(Kit&, const KeepsKit&, KeepsShape&)>& more)
{
    KeepsShape s {keeps_counting(k, c)};
    const Expr* counted {s.then};
    s.then = k.land(counted, more(k, c, s));
    return s;
}
const Expr* keeps_apply(Kit& k, const KeepsKit& c)
{
    return k.b.apply(c.g, {k.pn(c.n)}, c.g->c_name + "(n)", k.at());
}

// `value`: the walk returns its count and the `ensures` says so; `more`: what stands after `n = nx; i = i + 1;` in the body; `drop`: no `ensures nodes(h)`
KeepsKit keeps_walk(Kit& k, const KeepsBuild& build, bool value = true, const KeepsBody& more = {}, bool drop = false,
                    const KeepsGetter& getter = {})
{
    KeepsKit c;
    c.l = list_make(k);
    list_main(k);
    if (getter)
    {
        c.g = getter(k, c.l);
    }
    Function* f {k.fn("walk", k.i32, {{"h", c.l.SP}})};
    c.f = f;
    c.id = k.jid();
    c.h = f->param_var(0);
    k.req(f, pred_inst(k, c.l.nodes, k.F(f, 0)));
    if (!drop)
    {
        k.ens(f, value ? k.land(pred_inst(k, c.l.nodes, k.F(f, 0)), k.eq(k.R(f), keeps_count(k, c, k.F(f, 0))))
                       : pred_inst(k, c.l.nodes, k.F(f, 0)));
    }
    Var* n {k.local(f, "n", c.l.SP)};
    Var* i {k.local(f, "i", k.i32)};
    Var* nx {k.local(f, "nx", c.l.SP)};
    c.n = n;
    c.i = i;
    const std::vector<Clause> inv {
        k.cl(k.land(k.land(pred_inst(k, c.l.nodes, k.pn(n)), k.le(k.num(k.i32, "0"), k.v(i))),
                    k.le(k.v(i), k.sub(keeps_int_max(k), keeps_count(k, c, k.pn(n))))))};
    const Clause measure {k.cl(keeps_count(k, c, k.pn(n)))};
    std::vector<const Stmt*> body {k.b.unfold_stmt(pred_inst(k, c.l.nodes, k.pn(n)), k.at()),
                                   k.decl(nx, k.leaf(k.pn(n), 1)), k.asg(n, k.pn(nx)),
                                   k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))};
    if (more)
    {
        const std::vector<const Stmt*> m {more(k, c)};
        body.insert(body.end(), m.begin(), m.end());
    }
    c.body = k.blkc(body);
    c.loop = k.loop(k.ne(k.pn(n), k.nul(c.l.SP)), inv, {measure}, c.body, nullptr, LoopForm::While, c.id);
    KeepsShape s {build(k, c)};
    KeepsClause keeps;
    keeps.when = s.when;
    keeps.then = s.then;
    keeps.ghosts = s.ghosts;
    keeps.whole = s.whole;
    keeps.loc = k.at();
    c.clause = keeps.loc;
    k.b.with_keeps(c.loop, std::move(keeps));
    f->body = k.blk({k.decl(n, k.pn(c.h)), k.decl(i, k.num(k.i32, "0")), c.loop, k.ret(k.v(i))});
    k.done(f);
    return c;
}

// ---- ghosts in the guard of an obligation on a getter's value: each stands by itself in the wand, whatever its sign and whatever stands between two of them (question 1424's family) ----

// `nodes_count(n) - 1 >= -1`: its range is an obligation on the getter's value, which stands behind the guard of where it is written
const Expr* keeps_below(Kit& k, const KeepsKit& c)
{
    return k.ge(k.sub(keeps_count(k, c, k.pn(c.n)), k.num(k.i32, "1")), k.num(k.i32, "-1"));
}
// the ghost `i == v`, appended to the clause's ghosts
const Expr* keeps_at(Kit& k, const KeepsKit& c, KeepsShape& s, const char* v)
{
    const Expr* g {k.eq(k.v(c.i), k.num(k.i32, v))};
    s.ghosts.push_back(g);
    return g;
}
// `keeps_counting` whose `when` is `first(s) && nodes_count(n) <= INT_MAX - i` (`first` true of every state the walk is in), the condition last: in front of the ghosts, a term over
// the list would make any conjunction with them one over the list
KeepsShape keeps_guarded(Kit& k, const KeepsKit& c,
                         const std::function<const Expr*(Kit&, const KeepsKit&, KeepsShape&)>& first)
{
    KeepsShape s;
    const Expr* front {first(k, c, s)};
    const Expr* max {k.sub(keeps_int_max(k), k.v(c.i))};
    s.when = k.land(front, k.le(keeps_count(k, c, k.pn(c.n)), max));
    s.ghosts.push_back(max);
    const Expr* whole {keeps_count(k, c, k.pn(c.n))};
    const Expr* passed {k.v(c.i)};
    s.then = k.eq(whole, k.add(passed, keeps_count(k, c, k.pn(c.n))));
    s.ghosts.push_back(passed);
    s.whole = {whole};
    return s;
}

void s14f_count_text(Kit& k)
{
    in_order(k, {"predicate PW_nodes__0(x: Ref) {",
                 "function pgw_nodes_count__2(x: Ref): Int",
                 "requires acc(PW_nodes__0(x), wildcard)",
                 "unfolding acc(PW_nodes__0(x), wildcard) in pg_nodes_count__2(x)",
                 "var w_h_0: Ref",
                 "var w_r_0: Bool",
                 "var w_g0_0: Int",
                 "var w_n1_0: Int",
                 "w_r_0 := false",
                 "w_g0_0 := 0",
                 "w_r_0 := true",
                 "w_g0_0 := 2147483647 - v_i__",
                 "w_g1_0 := v_i__",
                 "package (acc(PW_nodes__0(",
                 "invariant (acc(PW_nodes__0(",
                 "invariant w_g0_0 == (2147483647 - v_i__",
                 "invariant w_g1_0 == v_i__",
                 "w_p_0 := ",
                 "w_n0_0 := 2147483647 - v_i__",
                 "!= w_p_0) {",
                 "assert (w_p_0 != null) && ((perm(",
                 "package (acc(PW_nodes__0(",
                 "unfold acc(PW_nodes__0(",
                 "fold acc(P_nodes__0(w_p_0), write)",
                 "fold acc(PW_nodes__0(w_p_0), write)",
                 "apply (acc(PW_nodes__0(w_p_0), write)",
                 "} else {",
                 "if ((w_n0_0 != w_g0_0) || (w_n1_0 != w_g1_0)) {",
                 "w_g0_0 := w_n0_0",
                 "w_g1_0 := w_n1_0",
                 "assert forperm a: Ref, b: Ref, e0: Int, e1: Int [(acc(PW_nodes__0(a), write)",
                 "assert forperm x: Ref [PW_nodes__0(x)] :: false",
                 "w_c_0 := ",
                 "if ((w_r_0 && (perm((acc(PW_nodes__0(w_c_0), write)",
                 "assert pg_nodes_count__2(w_c_0) <= w_g0_0",
                 "fold acc(PW_nodes__0(w_c_0), write)",
                 "apply (acc(PW_nodes__0(w_c_0), write)",
                 "unfold acc(PW_nodes__0(w_h_0), write)",
                 "assert w_r_0 ==> (perm((acc(PW_nodes__0(w_c_0), write)",
                 "assert forperm a: Ref, b: Ref, e0: Int, e1: Int [(acc(PW_nodes__0(a), write)",
                 "assert forperm x: Ref [PW_nodes__0(x)] :: false"});
    // the `then` side: the range of `i + nodes_count(n)` is a conjunct, the whole is `pgw(b)`, the rest is `old[lhs]`
    pb_has(k, "(pgw_nodes_count__2(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__2(", 1U, 100U);
    pb_has(k, "(!(((w_g1_0 + old[lhs](pgw_nodes_count__2(", 1U, 100U);
    // the passed node's `fold` is the script's alone, and its line has the two marked rows
    pb_has(k, "fold acc(P_nodes__0(w_p_0), write)", 1U, 1U);
}

void define_s14f_cases()
{
    lc("s14f_count_walk",
       "a walk over `nodes(n)` that counts: the list is handed back after it, and the count of the whole is the walk's counter",
       [](Kit& k)
       {
           keeps_walk(k, keeps_counting);
           s14f_count_text(k);
       });
    lc("s14f_count_dropped", "the same walk in a function that does not hand the list back: it leaks at the end",
       [](Kit& k)
       {
           const KeepsKit c {keeps_walk(k, keeps_counting, false, {}, true)};
           // (the given-back list stands in its function's `nodes` row)
           k.fail("leak", c.f->end_loc, 1U, "", "it still holds a `nodes`");
       });
    lc("s14f_then_not_at_entry", "a `then` that does not hold where the loop begins",
       [](Kit& k)
       {
           const KeepsKit c {keeps_walk(
               k,
               [](Kit& k, const KeepsKit& c)
               {
                   KeepsShape s {keeps_counting(k, c)};
                   const Expr* whole {keeps_count(k, c, k.pn(c.n))};
                   s.then = k.lt(keeps_count(k, c, k.pn(c.n)), whole);
                   s.ghosts.pop_back();
                   s.whole = {whole};
                   return s;
               },
               false)};
           k.fail("invariant-entry", c.clause);
       });
    lc("s14f_then_not_preserved", "a `then` that says the whole is what is left: one iteration and it is false",
       [](Kit& k)
       {
           const KeepsKit c {keeps_walk(
               k,
               [](Kit& k, const KeepsKit& c)
               {
                   KeepsShape s {keeps_counting(k, c)};
                   const Expr* whole {keeps_count(k, c, k.pn(c.n))};
                   s.then = k.eq(whole, keeps_count(k, c, k.pn(c.n)));
                   s.ghosts.pop_back();
                   s.whole = {whole};
                   return s;
               },
               false)};
           // (the step's `package` where the cursor moved, the first of the two)
           k.fail_only("invariant-preserved", c.clause, 2U, 0U, "when an iteration ends");
       });
    lc("s14f_when_too_weak", "a `when` that the list one node back does not meet",
       [](Kit& k)
       {
           const KeepsKit c {keeps_walk(k,
                                        [](Kit& k, const KeepsKit& c)
                                        {
                                            KeepsShape s {keeps_counting(k, c)};
                                            s.when = k.le(keeps_count(k, c, k.pn(c.n)), k.num(k.i32, "2147483646"));
                                            s.ghosts.erase(s.ghosts.begin());
                                            return s;
                                        })};
           // (the script's `apply`, the first of the two)
           k.fail_only("invariant-preserved", c.clause, 2U, 0U, "for the list one node back");
       });
    lc("s14f_when_missing", "no `when`: the node the walk passed may not be folded back (the predicate's value clause)",
       [](Kit& k)
       {
           const KeepsKit c {keeps_walk(k,
                                        [](Kit& k, const KeepsKit& c)
                                        {
                                            KeepsShape s {keeps_counting(k, c)};
                                            s.when = k.yes();
                                            s.ghosts.erase(s.ghosts.begin());
                                            return s;
                                        })};
           k.fail("fold", c.clause);
           pb_has(k, "function pgw_nodes_count__2(x: Ref): Int", 1U, 1U);
       });
    lc("s14f_two_nodes", "a walk that passes two nodes in one iteration fails at the link row of the step",
       [](Kit& k)
       {
           const KeepsKit c {keeps_walk(k, keeps_counting, false,
                                        [](Kit& k, const KeepsKit& c)
                                        {
                                            Var* m {k.local(c.f, "m", c.l.SP)};
                                            return std::vector<const Stmt*> {k.iff(
                                                k.ne(k.pn(c.n), k.nul(c.l.SP)),
                                                k.blk({k.b.unfold_stmt(pred_inst(k, c.l.nodes, k.pn(c.n)), k.at()),
                                                       k.decl(m, k.leaf(k.pn(c.n), 1)), k.asg(c.n, k.pn(m)),
                                                       k.asg(c.i, k.add(k.v(c.i), k.num(k.i32, "1")))}))};
                                        })};
           k.fail_only("leak", c.body->end_loc, 1U, 0U, "that node must still point to the next");
       });
    // (a `break` behind the cursor's move: the step stands before it, and after the loop the give-back makes the list whole)
    lc("s14f_walk_break", "a `break` after the cursor moved: the step before it, the give-back after the loop",
       [](Kit& k)
       {
           keeps_walk(k, keeps_counting, false,
                      [](Kit& k, const KeepsKit& c)
                      {
                          return std::vector<const Stmt*> {
                              k.iff(k.eq(k.v(c.i), k.num(k.i32, "3")), k.blk({k.brk(c.id)}))};
                      });
       });
    // ---- a `bool` getter and a callback getter in the clause (item 11: `pgw_` has the type of `pg_`; no `pure` function returns a pointer, record 0062 item 2) ----
    lc("s14f_getter_bool", "a `bool` getter in the clause: the whole is empty only where the walk passed nothing",
       [](Kit& k)
       {
           keeps_walk(
               k,
               [](Kit& k, const KeepsKit& c)
               {
                   return keeps_counting_and(k, c,
                                             [](Kit& k, const KeepsKit& c, KeepsShape& s)
                                             {
                                                 const Expr* whole {keeps_apply(k, c)};
                                                 const Expr* first {k.eq(k.v(c.i), k.num(k.i32, "0"))};
                                                 s.ghosts.push_back(first);
                                                 s.whole.push_back(whole);
                                                 return k.eq(whole, k.land(first, keeps_apply(k, c)));
                                             });
               },
               true, {}, false,
               [](Kit& k, const ListKit& l)
               {
                   return keeps_getter(k, l, "nodes_empty", k.bl,
                                       [&](Function* g)
                                       {
                                           return k.eq(k.F(g, 0), k.nul(l.SP));
                                       });
               });
           pb_has(k, "function pgw_nodes_empty__", 1U, 1U);
       });
    lc("s14f_getter_callback", "a getter of a callback in the clause: an `Int`, and no arithmetic obligation",
       [](Kit& k)
       {
           FnType* t {nullptr};
           keeps_walk(
               k,
               [&](Kit& k, const KeepsKit& c)
               {
                   return keeps_counting_and(k, c,
                                             [&](Kit& k, const KeepsKit& c, KeepsShape& s)
                                             {
                                                 const Expr* whole {keeps_apply(k, c)};
                                                 s.whole.push_back(whole);
                                                 return k.eq(whole, k.b.fn_null(t, k.at()));
                                             });
               },
               true, {}, false,
               [&](Kit& k, const ListKit& l)
               {
                   t = FnSel::type(k, "int (int)", k.i32, {k.i32});
                   Function* g {keeps_getter(k, l, "nodes_cb", FnSel::ptr(t),
                                             [&](Function*)
                                             {
                                                 return k.b.fn_null(t, k.at());
                                             })};
                   FnSel::body(k, t);
                   return g;
               });
           pb_has(k, "function pgw_nodes_cb__", 1U, 1U);
       });
    // ---- the guard of an obligation on a getter's value holds ghosts (item 11; Audit F, finding 1) ----
    lc("s14f_guard_negated", "two and three negated ghosts in one guard: `i == 0 || (i == 1 || (i == 2 || ..))`",
       [](Kit& k)
       {
           keeps_walk(k,
                      [](Kit& k, const KeepsKit& c)
                      {
                          return keeps_guarded(k, c,
                                               [](Kit& k, const KeepsKit& c, KeepsShape& s)
                                               {
                                                   const Expr* a {keeps_at(k, c, s, "0")};
                                                   const Expr* b {keeps_at(k, c, s, "1")};
                                                   const Expr* d {keeps_at(k, c, s, "2")};
                                                   return k.lor(a, k.lor(b, k.lor(d, keeps_below(k, c))));
                                               });
                      });
           pb_has(k, "(e0 || (e1 || (e2 || (", 1U, 100U);
       });
    lc("s14f_guard_positive", "two and three ghosts in one guard: `i == 0 && (i == 1 && (i == 2 && ..))`",
       [](Kit& k)
       {
           keeps_walk(k,
                      [](Kit& k, const KeepsKit& c)
                      {
                          return keeps_guarded(k, c,
                                               [](Kit& k, const KeepsKit& c, KeepsShape& s)
                                               {
                                                   const Expr* a {keeps_at(k, c, s, "0")};
                                                   const Expr* b {keeps_at(k, c, s, "1")};
                                                   const Expr* d {keeps_at(k, c, s, "2")};
                                                   return k.lor(k.land(a, k.land(b, k.land(d, keeps_below(k, c)))),
                                                                k.yes());
                                               });
                      });
           pb_has(k, "(e0 ==> (e1 ==> (e2 ==> (", 1U, 100U);
       });
    lc("s14f_guard_mixed", "ghosts of both signs and a term over the list between them, in a `?:` as well",
       [](Kit& k)
       {
           keeps_walk(k,
                      [](Kit& k, const KeepsKit& c)
                      {
                          return keeps_guarded(
                              k, c,
                              [](Kit& k, const KeepsKit& c, KeepsShape& s)
                              {
                                  const Expr* a {keeps_at(k, c, s, "0")};
                                  const Expr* b {keeps_at(k, c, s, "1")};
                                  const Expr* between {keeps_below(k, c)};
                                  const Expr* d {keeps_at(k, c, s, "2")};
                                  const Expr* last {keeps_below(k, c)};
                                  return k.cond(a, k.yes(),
                                                k.cond(b, k.yes(), k.lor(k.land(between, k.land(d, last)), k.yes())));
                              });
                      });
           pb_has(k, "(e0 || (e1 || (", 1U, 100U);
       });
    // (a guard part that is defined only where the ghost in front of it is false stays behind it: at the empty list the division has no value)
    lc("s14f_guard_defined_under_ghost", "`n == NULL || (10 / nodes_count(n) >= 0 && ..)`",
       [](Kit& k)
       {
           keeps_walk(k,
                      [](Kit& k, const KeepsKit& c)
                      {
                          return keeps_guarded(
                              k, c,
                              [](Kit& k, const KeepsKit& c, KeepsShape& s)
                              {
                                  const Expr* empty {k.eq(k.pn(c.n), k.nul(c.l.SP))};
                                  s.ghosts.push_back(empty);
                                  const Expr* parts {
                                      k.ge(k.div(k.num(k.i32, "10"), keeps_count(k, c, k.pn(c.n))), k.num(k.i32, "0"))};
                                  return k.lor(empty, k.land(parts, keeps_below(k, c)));
                              });
                      });
           // the ghost stands in front of the part that is defined only where it is false
           pb_has(k, "(e0 || ((c_div(10, ", 1U, 100U);
       });
    // (an operator with a literal operand has an obligation on that operand alone, `2 != 0`: behind a ghost it would be a term of ghosts and literals, so it is left out where it holds)
    lc("s14f_guard_literal_operand",
       "`i == 0 || (nodes_count(n) / 2 >= 0 && nodes_count(n) % 3 >= 0 && ..)`: a literal divisor and shift count",
       [](Kit& k)
       {
           keeps_walk(k,
                      [](Kit& k, const KeepsKit& c)
                      {
                          return keeps_guarded(
                              k, c,
                              [](Kit& k, const KeepsKit& c, KeepsShape& s)
                              {
                                  const auto lit = [&](const char* v)
                                  {
                                      return k.num(k.i32, v);
                                  };
                                  const Expr* a {keeps_at(k, c, s, "0")};
                                  const Expr* half {k.ge(k.div(keeps_count(k, c, k.pn(c.n)), lit("2")), lit("0"))};
                                  const Expr* third {k.ge(k.rem(keeps_count(k, c, k.pn(c.n)), lit("3")), lit("0"))};
                                  const Expr* right {k.ge(k.shr(keeps_count(k, c, k.pn(c.n)), lit("1")), lit("0"))};
                                  return k.lor(a, k.land(half, k.land(third, right)));
                              });
                      });
           pb_has(k, "(e0 || ((c_div(", 1U, 100U);
           pb_has(k, "(2 != 0)", 0U, 0U);
           pb_has(k, "(3 != 0)", 0U, 0U);
       });
    // ---- the rules of `check_program` over the clause (item 11) ----
    rc("s14f_reject_keeps_getter_over_another_pointer", "no getter of the walked predicate over the walking pointer",
       [](Kit& k)
       {
           keeps_walk(k,
                      [](Kit& k, const KeepsKit& c)
                      {
                          KeepsShape s {keeps_counting(k, c)};
                          s.when = k.le(keeps_count(k, c, k.pn(c.h)), k.sub(keeps_int_max(k), k.v(c.i)));
                          return s;
                      });
       });
    rc("s14f_reject_keeps_reads_memory", "and reads memory",
       [](Kit& k)
       {
           keeps_walk(k,
                      [](Kit& k, const KeepsKit& c)
                      {
                          KeepsShape s {keeps_counting(k, c)};
                          const Expr* read {k.eq(k.leaf(k.pn(c.n), 0), k.num(k.i32, "0"))};
                          s.when = read;
                          s.ghosts = {read, s.ghosts[1U]};
                          return s;
                      });
       });
    rc("s14f_reject_keeps_ghosts_missing", "whose ghosts are not its maximal parts",
       [](Kit& k)
       {
           keeps_walk(k,
                      [](Kit& k, const KeepsKit& c)
                      {
                          KeepsShape s {keeps_counting(k, c)};
                          s.ghosts.pop_back();
                          return s;
                      });
       });
    rc("s14f_reject_keeps_whole_twice", "`cerastes_whole` marks",
       [](Kit& k)
       {
           keeps_walk(k,
                      [](Kit& k, const KeepsKit& c)
                      {
                          KeepsShape s {keeps_counting(k, c)};
                          s.whole.push_back(s.whole.front());
                          return s;
                      });
       });
    rc("s14f_reject_keeps_whole_not_in_then", "`cerastes_whole` marks",
       [](Kit& k)
       {
           keeps_walk(k,
                      [](Kit& k, const KeepsKit& c)
                      {
                          KeepsShape s {keeps_counting(k, c)};
                          s.whole = {keeps_count(k, c, k.pn(c.n))};
                          return s;
                      });
       });
}

} // namespace
