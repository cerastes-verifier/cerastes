// (included by selftest.cpp) S21 session 1, record 0087 item 5: the group's share at a loop.  Cases `loopshare_*`: a function that holds a `const` array or a string literal has a loop that touches memory; where
// a callee may have kept a share the group's rows are asserted before the loop and at the end of its body (`permission`), elsewhere not.  The programs that keep nothing verify and have no row.
// `least_keep` and `least_fx` are selftest_cases108.inc's.
namespace {

// `int i = 0; while (i < 3) invariant(0 <= i && i <= 3) decreases(3 - i) { <round>; ++i; }`, appended to `st`; the loop's and its body's closing brace's positions
struct ShareLoop
{
    SrcLoc loop;
    SrcLoc end;
};
ShareLoop share_loop(Kit& k, Function* f, std::vector<const Stmt*>& st, std::vector<const Stmt*> round)
{
    Var* i {k.local(f, "i", k.i32)};
    st.push_back(k.decl(i, k.num(k.i32, "0")));
    round.push_back(k.incS(i));
    const Stmt* body {k.blkc(std::move(round))};
    const Stmt* loop {k.whl(k.lt(k.v(i), k.num(k.i32, "3")),
                            {k.cl(k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "3"))))},
                            {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, body)};
    st.push_back(loop);
    return ShareLoop {loop->loc, body->end_loc};
}

// `static const int K[4] = {1, 2, 3, 4};`
Global* share_array(Kit& k)
{
    Global* g {k.prog.add_global("K", k.prog.array_of(k.i32, 4U), k.at(), nullptr)};
    for (const char* v : {"1", "2", "3", "4"})
    {
        GlobalLeaf l;
        l.kind = GlobalInit::Value;
        l.value = v;
        l.init = k.num(k.i32, v);
        g->elems.push_back(l);
    }
    g->rest = ArrayRest::Zero;
    g->read_only = true;
    return g;
}

// `static const char K2[4] = "abc";`
Global* share_chars(Kit& k)
{
    Global* g {k.prog.add_global("K2", k.prog.array_of(k.i8, 4U), k.at(), nullptr)};
    for (const char* v : {"97", "98", "99", "0"})
    {
        GlobalLeaf l;
        l.kind = GlobalInit::Value;
        l.value = v;
        l.init = k.num(k.i8, v);
        g->elems.push_back(l);
    }
    g->rest = ArrayRest::Zero;
    g->read_only = true;
    return g;
}

// `void <name>(int *x) requires(A) [ensures(B)] {}`: the atoms' kinds; `after` is skipped when `none`.  `reads` in the `ensures` of an `owns` has an amount of its own
Function* share_callee(Kit& k, const char* name, Type ptr, AtomKind before, const AtomKind* after)
{
    Function* f {k.fn(name, k.vd, {{"x", ptr}})};
    k.req(f, k.b.atom(before, least_fx(k, f, 0), 0, k.at()));
    if (after != nullptr)
    {
        const int amount {before == AtomKind::Owns && *after == AtomKind::Reads ? 1 : 0};
        k.ens(f, k.b.atom(*after, least_fx(k, f, 0), amount, k.at()));
    }
    f->body = k.blk({});
    k.done(f);
    return f;
}

enum class ShareCall
{
    Reads,     // keeps a read share, returns the liveness (`least_keep`)
    Live,      // `requires(live(x))` alone
    ReadsBack, // gives its `reads` back
    LiveBack,  // gives its `live` back
    OwnsGone,  // consumes `owns`
    OwnsReads  // returns `owns` as `reads`
};
Function* share_call(Kit& k, Type ptr, ShareCall c)
{
    const AtomKind reads {AtomKind::Reads};
    const AtomKind live {AtomKind::Live};
    switch (c)
    {
        case ShareCall::Reads:
            return least_keep(k, ptr);
        case ShareCall::Live:
            return share_callee(k, "keep_live", ptr, live, nullptr);
        case ShareCall::ReadsBack:
            return share_callee(k, "look", ptr, reads, &reads);
        case ShareCall::LiveBack:
            return share_callee(k, "touch", ptr, live, &live);
        case ShareCall::OwnsGone:
            return share_callee(k, "eat", ptr, AtomKind::Owns, nullptr);
        case ShareCall::OwnsReads:
            return share_callee(k, "demote", ptr, AtomKind::Owns, &reads);
    }
    return nullptr;
}

// `void f([int *p requires(owns(*p))]) { callee(&K[1] or p); [loop] { [callee(&K[1]);] int x = K[i]; } }`.  A callee that takes `owns` is called on `p` (a `const` object gives no `owns`)
struct ShareConst
{
    ShareCall call {ShareCall::Reads};
    bool inside {false}; // the call stands in the loop's body
};
ShareLoop share_const(Kit& k, const ShareConst& s)
{
    Global* g {share_array(k)};
    const Type ip {k.ptr(k.i32)};
    Function* c {share_call(k, ip, s.call)};
    const bool on_param {s.call == ShareCall::OwnsGone || s.call == ShareCall::OwnsReads};
    Function* f {on_param ? k.fn("f", k.vd, {{"p", ip}}) : k.fn("f", k.vd)};
    if (on_param)
    {
        k.req(f, k.b.atom(AtomKind::Owns, least_fx(k, f, 0), 0, k.at()));
    }
    const auto call = [&]
    {
        const Expr* arg {on_param ? k.pn(f->param_var(0))
                                  : k.b.elem_addr(k.b.global_addr(g, k.at()), least_n(k, "1"), k.at())};
        return k.es(k.call(c, {arg}));
    };
    std::vector<const Stmt*> st;
    std::vector<const Stmt*> round;
    if (s.inside)
    {
        round.push_back(call());
    }
    else
    {
        st.push_back(call());
    }
    Var* x {k.local(f, "x", k.i32)};
    round.push_back(k.decl(x, k.deref(k.b.elem_addr(k.b.global_addr(g, k.at()), least_n(k, "0"), k.at()))));
    const ShareLoop at {share_loop(k, f, st, std::move(round))};
    f->body = k.blkc(std::move(st));
    k.done(f);
    return at;
}

// `void f() { const char *q = "abc"; callee(q); loop { char x = *q; } }`
ShareLoop share_literal(Kit& k, ShareCall call)
{
    const Type ip {k.ptr(k.i8)};
    Function* c {share_call(k, ip, call)};
    Function* f {k.fn("f", k.vd)};
    const Literal* lit {k.prog.add_literal({'a', 'b', 'c'}, k.i8, k.at())};
    Var* q {k.local(f, "q", ip)};
    std::vector<const Stmt*> st {k.decl(q, k.b.literal_addr(lit, k.at())), k.es(k.call(c, {k.pn(q)}))};
    Var* x {k.local(f, "x", k.i8)};
    const ShareLoop at {share_loop(k, f, st, {k.decl(x, k.deref(k.pn(q)))})};
    f->body = k.blkc(std::move(st));
    k.done(f);
    return at;
}

// `void f() { const char *p = "abc"; const char *q = "xbc"; keep_live(p); loop { char x = *q; } }`: two groups, and a callee kept the liveness share of the first
ShareLoop share_two_literals(Kit& k)
{
    const Type ip {k.ptr(k.i8)};
    Function* c {share_call(k, ip, ShareCall::Live)};
    Function* f {k.fn("f", k.vd)};
    const Literal* kept {k.prog.add_literal({'a', 'b', 'c'}, k.i8, k.at())};
    const Literal* read {k.prog.add_literal({'x', 'b', 'c'}, k.i8, k.at())};
    Var* p {k.local(f, "p", ip)};
    Var* q {k.local(f, "q", ip)};
    std::vector<const Stmt*> st {k.decl(p, k.b.literal_addr(kept, k.at())), k.decl(q, k.b.literal_addr(read, k.at())),
                                 k.es(k.call(c, {k.pn(p)}))};
    Var* x {k.local(f, "x", k.i8)};
    const ShareLoop at {share_loop(k, f, st, {k.decl(x, k.deref(k.pn(q)))})};
    f->body = k.blkc(std::move(st));
    k.done(f);
    return at;
}

// `void f() { const char *p = "abc"; const char *q = "abc"; [const char *r = "xyz";] if (p == q) { [callee(p);] loop { char x = *q; [char y = *r; callee(p);] } } }`: the blocks of the first two
// literals may be one.  With the third literal the keep stands in the body
struct ShareEqual
{
    ShareCall call {ShareCall::Live};
    bool three {false};
};
ShareLoop share_equal(Kit& k, const ShareEqual& s)
{
    const Type ip {k.ptr(k.i8)};
    Function* c {share_call(k, ip, s.call)};
    Function* f {k.fn("f", k.vd)};
    std::vector<const Stmt*> st;
    std::vector<const Var*> ptrs;
    std::vector<std::vector<int>> texts {{'a', 'b', 'c'}, {'a', 'b', 'c'}};
    if (s.three)
    {
        texts.push_back({'x', 'y', 'z'});
    }
    const std::vector<std::string> names {"p", "q", "r"};
    for (size_t j {0U}; j < texts.size(); ++j)
    {
        const Literal* lit {k.prog.add_literal(texts[j], k.i8, k.at())};
        Var* v {k.local(f, names[j], ip)};
        st.push_back(k.decl(v, k.b.literal_addr(lit, k.at())));
        ptrs.push_back(v);
    }
    std::vector<const Stmt*> then;
    std::vector<const Stmt*> round;
    if (!s.three)
    {
        then.push_back(k.es(k.call(c, {k.pn(ptrs[0U])})));
    }
    Var* x {k.local(f, "x", k.i8)};
    round.push_back(k.decl(x, k.deref(k.pn(ptrs[1U]))));
    if (s.three)
    {
        Var* y {k.local(f, "y", k.i8)};
        round.push_back(k.decl(y, k.deref(k.pn(ptrs[2U]))));
        round.push_back(k.es(k.call(c, {k.pn(ptrs[0U])})));
    }
    const ShareLoop at {share_loop(k, f, then, std::move(round))};
    st.push_back(k.iff(k.eq(k.pn(ptrs[0U]), k.pn(ptrs[1U])), k.blkc(std::move(then))));
    f->body = k.blkc(std::move(st));
    k.done(f);
    return at;
}

// `void f() { const char *p = "abc"; const char *q = K2; if (p == q) { keep_live(p); loop { char x = K2[0]; } } }`: a `const` array's block may be the literal's
ShareLoop share_const_literal(Kit& k)
{
    Global* g {share_chars(k)};
    const Type ip {k.ptr(k.i8)};
    Function* c {share_call(k, ip, ShareCall::Live)};
    Function* f {k.fn("f", k.vd)};
    const Literal* lit {k.prog.add_literal({'a', 'b', 'c'}, k.i8, k.at())};
    Var* p {k.local(f, "p", ip)};
    Var* q {k.local(f, "q", ip)};
    std::vector<const Stmt*> st {k.decl(p, k.b.literal_addr(lit, k.at())),
                                 k.decl(q, k.b.elem_addr(k.b.global_addr(g, k.at()), least_n(k, "0"), k.at()))};
    std::vector<const Stmt*> then {k.es(k.call(c, {k.pn(p)}))};
    Var* x {k.local(f, "x", k.i8)};
    const ShareLoop at {share_loop(
        k, f, then, {k.decl(x, k.deref(k.b.elem_addr(k.b.global_addr(g, k.at()), least_n(k, "0"), k.at())))})};
    st.push_back(k.iff(k.eq(k.pn(p), k.pn(q)), k.blkc(std::move(then))));
    f->body = k.blkc(std::move(st));
    k.done(f);
    return at;
}

void define_loopshare_cases()
{
    // the three rows of a group at one place (value, flag, liveness), in that order
    lc("loopshare_const_after_keep",
       "a callee kept a read share of a slot of a `const` array: the loop's rows are asserted before it, and the value row fails",
       [](Kit& k)
       {
           const ShareLoop at {share_const(k, {ShareCall::Reads})};
           k.rows("permission", at.loop, 3U);
           k.rows("permission", at.end, 3U);
           k.fail_only("permission", at.loop, 3U, 0U);
       });
    lc("loopshare_const_after_live_keep",
       "a callee kept the liveness share alone: the liveness row fails, the value and flag rows hold",
       [](Kit& k)
       {
           const ShareLoop at {share_const(k, {ShareCall::Live})};
           k.fail_only("permission", at.loop, 3U, 2U);
       });
    lc("loopshare_const_keep_inside",
       "the keep stands in the loop's body: the rows before the loop hold, those at the body's closing brace fail",
       [](Kit& k)
       {
           const ShareLoop at {share_const(k, {ShareCall::Reads, true})};
           k.fail_only("permission", at.end, 3U, 0U);
       });
    lc("loopshare_const_reads_back", "the callee gives its `reads` back: no row at the loop",
       [](Kit& k)
       {
           const ShareLoop at {share_const(k, {ShareCall::ReadsBack})};
           k.rows("permission", at.loop, 0U);
           k.rows("permission", at.end, 0U);
       });
    lc("loopshare_const_live_back", "the callee gives its `live` back: no row at the loop",
       [](Kit& k)
       {
           const ShareLoop at {share_const(k, {ShareCall::LiveBack})};
           k.rows("permission", at.loop, 0U);
           k.rows("permission", at.end, 0U);
       });
    lc("loopshare_const_owns_gone", "an `owns` that does not come back is no keep: no row at the loop",
       [](Kit& k)
       {
           const ShareLoop at {share_const(k, {ShareCall::OwnsGone})};
           k.rows("permission", at.loop, 0U);
           // the body's end has the two rows of the place `*p` of its own, and none of the group
           k.rows("permission", at.end, 2U);
       });
    lc("loopshare_const_owns_as_read",
       "an `owns` that comes back as `reads` is a keep: the rows stand, and hold for the array, which was not lent",
       [](Kit& k)
       {
           const ShareLoop at {share_const(k, {ShareCall::OwnsReads})};
           k.rows("permission", at.loop, 3U);
           // the body's end has the two rows of the place `*p` of its own beside the group's three
           k.rows("permission", at.end, 5U);
       });
    lc("loopshare_literal_after_keep",
       "a callee kept a read share of a string literal: the rows before the loop, the value row fails",
       [](Kit& k)
       {
           const ShareLoop at {share_literal(k, ShareCall::Reads)};
           k.rows("permission", at.end, 3U);
           k.fail_only("permission", at.loop, 3U, 0U);
       });
    lc("loopshare_literal_after_live_keep", "a callee kept the literal's liveness share alone: the liveness row fails",
       [](Kit& k)
       {
           const ShareLoop at {share_literal(k, ShareCall::Live)};
           k.fail_only("permission", at.loop, 3U, 2U);
       });
    lc("loopshare_two_literals_after_live_keep",
       "two groups, the first one's liveness share kept: its liveness row fails alone, and the invariant's exhale reports nothing beside it",
       [](Kit& k)
       {
           const ShareLoop at {share_two_literals(k)};
           k.rows("permission", at.end, 9U);
           k.fail_only("permission", at.loop, 9U, 2U);
       });
    lc("loopshare_equal_literals_after_live_keep",
       "two equal literals compared, one's liveness share kept: the joined liveness row, which asks for both shares, fails alone",
       [](Kit& k)
       {
           const ShareLoop at {share_equal(k, {ShareCall::Live})};
           k.rows("permission", at.end, 9U);
           k.fail_only("permission", at.loop, 9U, 8U);
           // equal literals have one name: the joined row's message is the plain row's
           k.forbid_map("together that `f` holds");
       });
    lc("loopshare_equal_literals_after_keep",
       "two equal literals compared, a read share of one kept: the joined value row, which asks for both shares, fails alone",
       [](Kit& k)
       {
           const ShareLoop at {share_equal(k, {ShareCall::Reads})};
           k.rows("permission", at.end, 9U);
           k.fail_only("permission", at.loop, 9U, 6U);
       });
    lc("loopshare_three_literals_keep_inside",
       "three groups, two of equal literals compared, the keep in the loop's body: the joined liveness row fails at the closing brace",
       [](Kit& k)
       {
           const ShareLoop at {share_equal(k, {ShareCall::Live, true})};
           k.rows("permission", at.loop, 12U);
           k.fail_only("permission", at.end, 12U, 11U);
           k.require_map(
               "permission",
               "the loop needs the share of each string literal \"abc\" and of the string literal \"xyz\" together "
               "that `f` holds, but a callee may have kept part of it");
       });
    lc("loopshare_const_literal_after_live_keep",
       "a `const` array compared with a literal, the liveness share kept: the joined liveness row, over both groups, fails alone",
       [](Kit& k)
       {
           const ShareLoop at {share_const_literal(k)};
           k.rows("permission", at.end, 9U);
           k.fail_only("permission", at.loop, 9U, 8U);
           k.require_map(
               "permission",
               "the loop needs the share of the read-only array `K2` and of the string literal \"abc\" together "
               "that `f` holds, but a callee may have kept part of it");
       });
    lc("loopshare_literal_reads_back", "the callee gives its `reads` of the literal back: no row at the loop",
       [](Kit& k)
       {
           const ShareLoop at {share_literal(k, ShareCall::ReadsBack)};
           k.rows("permission", at.loop, 0U);
           k.rows("permission", at.end, 0U);
       });
}

} // namespace

namespace {

// ---- record 0087 item 5, "Once": `loopshare_heap_*`, a heap place beside a carried group subtracts the group's share once.  The views are selftest_cases17.inc's ----

// `void u_heap() { int *p = malloc(1); free(p); }` and `void f() { const T *c = "abc" or &K[1]; loop { [*(T *)c = 0;] T x = *c; } }`: the loop's place is a heap place beside the group; returns the
// store's position
SrcLoc share_heap(Kit& k, bool literal, bool store)
{
    Global* g {literal ? nullptr : share_array(k)};
    const Literal* lit {literal ? k.prog.add_literal({'a', 'b', 'c'}, k.i8, k.at()) : nullptr};
    const Type t {literal ? k.i8 : k.i32};
    const Type pt {k.ptr(t)};
    Function* make {heap_alloc_counted_view(k, "malloc", k.i32)};
    Function* release {heap_free_view(k, k.i32)};
    Function* u {k.fn("u_heap", k.vd)};
    Var* p {k.local(u, "p", k.ptr(k.i32))};
    u->body = k.blkc({k.decl(p, k.call(make, {k.num(k.i32, "1")})), k.es(k.call(release, {k.pn(p)}))});
    k.done(u);
    Function* f {k.fn("f", k.vd)};
    Var* c {k.local(f, "c", pt)};
    std::vector<const Stmt*> st {k.decl(c, literal
                                               ? k.b.literal_addr(lit, k.at())
                                               : k.b.elem_addr(k.b.global_addr(g, k.at()), least_n(k, "1"), k.at()))};
    std::vector<const Stmt*> round;
    SrcLoc stored;
    if (store)
    {
        const Stmt* w {k.store(k.pn(c), k.num(t, "1"))};
        stored = w->loc;
        round.push_back(w);
    }
    Var* x {k.local(f, "x", t)};
    round.push_back(k.decl(x, k.deref(k.pn(c))));
    share_loop(k, f, st, std::move(round));
    f->body = k.blkc(std::move(st));
    k.done(f);
    return stored;
}

void define_loopshare_heap_cases()
{
    lc("loopshare_heap_literal", "a pointer into a literal read in a loop of a program with a heap: a heap place",
       [](Kit& k)
       {
           share_heap(k, true, false);
       });
    lc("loopshare_heap_literal_store", "a write through it has no permission",
       [](Kit& k)
       {
           const SrcLoc w {share_heap(k, true, true)};
           k.fail("permission", w);
       });
    lc("loopshare_heap_const", "the same into a `const` array",
       [](Kit& k)
       {
           share_heap(k, false, false);
       });
    lc("loopshare_heap_const_store", "a write through it has no permission",
       [](Kit& k)
       {
           const SrcLoc w {share_heap(k, false, true)};
           k.fail("permission", w);
       });
}

} // namespace
