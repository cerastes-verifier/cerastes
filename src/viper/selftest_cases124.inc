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

// S21 session 1, record 0087 item 4: the written `owns_block` sites of a loop invariant that stay refused beside the one that is admitted, `v->q` with `v` an address-taken
// `owning` pointer local and `q` an `owning` member of its pointee.  Each case `ownsite_*` differs from that shape in one thing.
namespace {

constexpr const char* kOwnSiteRefused {
    "an `owns_block` atom of something other than a pointer parameter, a pointer reached from a parameter or a global through loads and members"};
// (where the other atom is what stands beside the admitted shape, the refusal is at that atom)
constexpr const char* kOwnSiteBeside {
    "no other permission through `v` may stand beside the `owns_block` of the pointer in its `owning` member"};

// `struct S { int *q [[owning]]; int n; };` (`owning`: whether `q` is)
StructType* own_site_struct(Kit& k, bool owning)
{
    StructType* S {k.strukt("S", {{"q", k.ptr(k.i32)}, {"n", k.i32}})};
    S->members[0U].owning = owning;
    return S;
}

// `struct T { struct S m; };` or, with `by_pointer`, `struct T { struct S *m; };`, `m` `owning` unless `plain`
StructType* own_site_outer(Kit& k, bool by_pointer, bool plain = false)
{
    const StructType* S {own_site_struct(k, true)};
    StructType* T {k.strukt("T", {{"m", by_pointer ? k.ptr(k.st(S)) : k.st(S)}})};
    T->members[0U].owning = by_pointer && !plain;
    return T;
}

// `struct S *v [[owning]] = NULL; void *pv = &v;` (`owning`: whether `v` is)
Var* own_site_local(Kit& k, Function* f, std::vector<const Stmt*>& st, const StructType* S, bool owning)
{
    Var* v {k.cell(f, "v", k.ptr(k.st(S)))};
    v->owning = owning;
    Var* pv {k.local(f, "pv", k.ptr(v->type))};
    st.push_back(k.decl(v, k.nul(v->type)));
    st.push_back(k.decl(pv, k.addr(v)));
    return v;
}

// `int i = 0; while (i < 3) invariant(<written>) invariant(<value> == NULL || owns_block(<value>)) decreases(3 - i) { ++i; }`, appended to `st`, which becomes the body of
// `f`.  `value` builds the pointer anew for each of its two uses; `written` is left out when null; with `owner` the second clause stands under `<owner> == NULL ||`
void own_site_loop(Kit& k, Function* f, std::vector<const Stmt*>& st, const std::function<const Expr*()>& value,
                   const Expr* written = nullptr, const Var* owner = nullptr)
{
    Var* i {k.local(f, "i", k.i32)};
    st.push_back(k.decl(i, k.num(k.i32, "0")));
    const Expr* first {value()};
    const Expr* null {k.eq(first, k.nul(first->type))};
    const Expr* owns {k.b.atom(AtomKind::OwnsBlock, value(), -1, k.at())};
    const Expr* site {k.lor(null, owns)};
    if (owner != nullptr)
    {
        site = k.lor(k.eq(k.v(owner), k.nul(owner->type)), site);
    }
    std::vector<Clause> clauses;
    if (written != nullptr)
    {
        clauses.push_back(k.cl(written));
    }
    clauses.push_back(k.cl(site));
    st.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "3")), std::move(clauses), {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                       k.blkc({k.incS(i)})));
    f->body = k.blkc(std::move(st));
    k.done(f);
}

void define_owner_field_site_rejections()
{
    rc("ownsite_nested_member", kOwnSiteRefused,
       [](Kit& k)
       {
           // `v->m.q`: one load, and a member of a member
           const StructType* T {own_site_outer(k, false)};
           Function* f {k.fn("f", k.vd)};
           std::vector<const Stmt*> st;
           Var* v {own_site_local(k, f, st, T, true)};
           own_site_loop(k, f, st,
                         [&]
                         {
                             return k.leaf(k.mem(k.v(v), 0), 0);
                         });
       });
    // `v->m->q` with both members `owning` is the atom the encoder adds to `owns_block(v->m)`: the text names it
    rc("ownsite_two_loads",
       "an `owns_block` atom of `v->m->q` in a loop invariant, where the address of `v` is taken (where `*v->m` has the `owning` member `q`",
       [](Kit& k)
       {
           const StructType* T {own_site_outer(k, true)};
           Function* f {k.fn("f", k.vd)};
           std::vector<const Stmt*> st;
           Var* v {own_site_local(k, f, st, T, true)};
           own_site_loop(k, f, st,
                         [&]
                         {
                             return k.leaf(k.leaf(k.v(v), 0), 0);
                         });
       });
    rc("ownsite_two_loads_plain_middle", kOwnSiteRefused,
       [](Kit& k)
       {
           // `v->m->q` where `m` is no owner: a longer path
           const StructType* T {own_site_outer(k, true, true)};
           Function* f {k.fn("f", k.vd)};
           std::vector<const Stmt*> st;
           Var* v {own_site_local(k, f, st, T, true)};
           own_site_loop(k, f, st,
                         [&]
                         {
                             return k.leaf(k.leaf(k.v(v), 0), 0);
                         });
       });
    rc("ownsite_local_not_owning", kOwnSiteRefused,
       [](Kit& k)
       {
           const StructType* S {own_site_struct(k, true)};
           Function* f {k.fn("f", k.vd)};
           std::vector<const Stmt*> st;
           Var* v {own_site_local(k, f, st, S, false)};
           own_site_loop(k, f, st,
                         [&]
                         {
                             return k.leaf(k.v(v), 0);
                         });
       });
    rc("ownsite_member_not_owning", kOwnSiteRefused,
       [](Kit& k)
       {
           const StructType* S {own_site_struct(k, false)};
           Function* f {k.fn("f", k.vd)};
           std::vector<const Stmt*> st;
           Var* v {own_site_local(k, f, st, S, true)};
           own_site_loop(k, f, st,
                         [&]
                         {
                             return k.leaf(k.v(v), 0);
                         });
       });
    rc("ownsite_parameter_copy", kOwnSiteRefused,
       [](Kit& k)
       {
           // `void f(struct S *v)`: the parameter's copy, marked `owning` and address-taken
           const StructType* S {own_site_struct(k, true)};
           Function* f {k.fn("f", k.vd, {{"v", k.ptr(k.st(S))}})};
           const Var* v {f->param_var(0)};
           const_cast<Var*>(v)->owning = true;
           f->mark_address_taken(v);
           std::vector<const Stmt*> st;
           Var* pv {k.local(f, "pv", k.ptr(v->type))};
           st.push_back(k.decl(pv, k.addr(v)));
           own_site_loop(k, f, st,
                         [&]
                         {
                             return k.leaf(k.v(v), 0);
                         });
       });
    rc("ownsite_the_owner_itself", kOwnSiteRefused,
       [](Kit& k)
       {
           // `owns_block(v)`
           const StructType* S {own_site_struct(k, true)};
           Function* f {k.fn("f", k.vd)};
           std::vector<const Stmt*> st;
           Var* v {own_site_local(k, f, st, S, true)};
           own_site_loop(k, f, st,
                         [&]
                         {
                             return k.v(v);
                         });
       });
    // The encoder adds the admitted site as the closure of a written `owns(*v)` or `owns(v->q)` too (decision 0055 item 7): those stay refused (question 2307)
    rc("ownsite_closure_of_owns_of_the_pointee", kOwnSiteBeside,
       [](Kit& k)
       {
           // `v == NULL || owns(*v)`, with the closure `v == NULL || v->q == NULL || owns_block(v->q)`
           const StructType* S {own_site_struct(k, true)};
           Function* f {k.fn("f", k.vd)};
           std::vector<const Stmt*> st;
           Var* v {own_site_local(k, f, st, S, true)};
           const Expr* null {k.eq(k.v(v), k.nul(v->type))};
           const Expr* written {k.lor(null, k.b.atom(AtomKind::Owns, k.v(v), 0, k.at()))};
           own_site_loop(
               k, f, st,
               [&]
               {
                   return k.leaf(k.v(v), 0);
               },
               written, v);
       });
    rc("ownsite_closure_of_owns_of_the_member", kOwnSiteBeside,
       [](Kit& k)
       {
           // `v == NULL || owns(v->q)`, with the same closure
           const StructType* S {own_site_struct(k, true)};
           Function* f {k.fn("f", k.vd)};
           std::vector<const Stmt*> st;
           Var* v {own_site_local(k, f, st, S, true)};
           const Expr* null {k.eq(k.v(v), k.nul(v->type))};
           const Expr* written {k.lor(null, k.b.atom(AtomKind::Owns, k.mem(k.v(v), 0), 0, k.at()))};
           own_site_loop(
               k, f, st,
               [&]
               {
                   return k.leaf(k.v(v), 0);
               },
               written, v);
       });
    lc("ownsite_beside_an_unrelated_owns",
       "the admitted site beside `owns` of another variable, a parameter's object: accepted, and it verifies",
       [](Kit& k)
       {
           const StructType* S {own_site_struct(k, true)};
           Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.i32)}})};
           k.req(f, k.b.atom(AtomKind::Owns, k.b.formal(*f, 0, k.at()), 0, k.at()));
           k.ens(f, k.b.atom(AtomKind::Owns, k.b.formal(*f, 0, k.at()), 0, k.at()));
           std::vector<const Stmt*> st;
           Var* v {own_site_local(k, f, st, S, true)};
           const Expr* written {k.b.atom(AtomKind::Owns, k.pv(f, 0), 0, k.at())};
           own_site_loop(
               k, f, st,
               [&]
               {
                   return k.leaf(k.v(v), 0);
               },
               written, v);
       });
}

} // namespace
