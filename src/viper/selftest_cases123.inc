// (included by selftest.cpp) Record 0087 items 2 and 4 (S21): a written `owns_block` site on a field of an address-taken `owning` local.  The owner's own site resolves
// first and its cells are places, under the entry's ghosts where the loop writes nothing that may move the owner and under the ghosts the loop carries (`lpb_`, `lob_`)
// where it may.  `lown_taken_*`: the programs.
namespace {

// The assignments `<prefix><digits>__<digits> := ` in the emitted text.
size_t lown_assignments(const std::string& vpr, const std::string& prefix)
{
    size_t n {0U};
    for (size_t at {vpr.find(prefix)}; at != std::string::npos; at = vpr.find(prefix, at + 1U))
    {
        size_t q {at + prefix.size()};
        while (q < vpr.size() && (std::isdigit(static_cast<unsigned char>(vpr[q])) != 0 || vpr[q] == '_'))
        {
            ++q;
        }
        if (vpr.compare(q, 4U, " := ") == 0)
        {
            ++n;
        }
    }
    return n;
}

// Exactly two assignments of each carried ghost (the entry and the back edge), no ghost of the entry and no value clause; or, `live` false, the other way round.
void lown_ghosts(Kit& k, bool live)
{
    k.text_checks.push_back(
        [live](const std::string& vpr) -> std::string
        {
            const size_t lp {lown_assignments(vpr, "lpb_")};
            const size_t lo {lown_assignments(vpr, "lob_")};
            const size_t ep {lown_assignments(vpr, "epb_")};
            const size_t eo {lown_assignments(vpr, "eob_")};
            const bool value {vpr.find("vsb_") != std::string::npos};
            if (live ? lp == 2U && lo == 2U && ep == 0U && eo == 0U && !value
                     : lp == 0U && lo == 0U && ep == 1U && eo == 1U)
            {
                return std::string();
            }
            return "record 0087 item 2: lpb " + std::to_string(lp) + ", lob " + std::to_string(lo) + ", epb " +
                   std::to_string(ep) + ", eob " + std::to_string(eo) + (value ? ", a value clause" : "");
        });
}

// Record 0087 item 4: a written block site on a field of an address-taken `owning` local.
enum class Ltaken
{
    Replace, // the loop frees `v->data` and `v` and stores a new block through `pv`: verified
    Kept,    // the loop does not write `v`: the places are the entry's
    Unset,   // the new block's `n` gets no value and the first one was zeroed: verified, `v`'s site has no fill flag
    Freed,   // `free(v); v = NULL;` before the loop: verified
    ReplaceTwice, // a second `free(v->data)` before `free(v)`: the row at that call
    ReplaceLeak,  // `free(v->data)` is left out: the block is dropped
    Peer, // Replace, with a member `peer` of `v`'s own type beside `data`: the site waits for `v`'s by the variable, although the two pointers lower differently
    PeerDangling, // the same, `v` freed and not replaced: the row at the end of the body, never a read of the freed block
    Goto, // the loop writes nothing by name and leaves by `goto` after `free(v)`: the splits after the loop stand under the permission of what they read
    DoExit // the same, leaving at the condition of a `do` loop
};

// `struct B { int *data (owning); int n; }`
// void f() { owning struct B *v = calloc(); if (v == NULL) return; struct B **pv = &v; int i = 0;
//   while (i < 3) invariant(v == NULL || v->data == NULL || owns_block(v->data))
//   { if (v != NULL) { free(v->data); free(v); } struct B *t = malloc(); if (t != NULL) { t->data = NULL; t->n = i; } *pv = t; i++; }
//   if (v != NULL) { free(v->data); free(v); } }
void ltaken_program(Kit& k, Ltaken mode)
{
    const bool peer {mode == Ltaken::Peer || mode == Ltaken::PeerDangling};
    const bool leaves {mode == Ltaken::Goto || mode == Ltaken::DoExit};
    StructType* B {k.strukt("B", {{"data", k.ptr(k.i32)}, {"n", k.i32}})};
    B->members[0U].owning = true;
    if (peer)
    {
        k.prog.add_member(B, "peer", k.ptr(k.st(B)), k.at());
    }
    const Type pb {k.ptr(k.st(B))};
    Function* mz {heap_alloc_view(k, "calloc", k.st(B), true)};
    Function* mb {heap_alloc_view(k, "malloc", k.st(B), false)};
    Function* fb {heap_free_view(k, k.st(B))};
    Function* fi {heap_free_view(k, k.i32)};
    Function* f {k.fn("f", k.vd)};
    Var* v {k.cell(f, "v", pb)};
    v->owning = true;
    Var* pv {k.local(f, "pv", k.ptr(pb))};
    Var* t {k.local(f, "t", pb)};
    Var* i {k.local(f, "i", k.i32)};
    auto notnull = [&](const Expr* p)
    {
        return k.ne(p, k.nul(pb));
    };
    auto data = [&]()
    {
        return k.leaf(k.pn(v), 0);
    };
    std::vector<const Stmt*> top {k.decl(v, k.call(mz, {})), k.iff(k.eq(k.pn(v), k.nul(pb)), k.blk({k.ret(nullptr)})),
                                  k.decl(pv, k.addr(v))};
    if (mode == Ltaken::Freed)
    {
        top.push_back(k.es(k.call(fb, {k.pn(v)})));
        top.push_back(k.asg(v, k.nul(pb)));
    }
    std::vector<const Stmt*> body;
    std::vector<const Stmt*> old;
    SrcLoc where;
    if (mode != Ltaken::ReplaceLeak)
    {
        old.push_back(k.es(k.call(fi, {data()})));
    }
    if (mode == Ltaken::ReplaceTwice)
    {
        const Expr* again {k.call(fi, {data()})};
        where = again->loc;
        old.push_back(k.es(again));
    }
    const int out {k.jid()};
    const int whole {k.jid()};
    if (leaves)
    {
        old.push_back(k.es(k.call(fb, {k.pn(v)})));
        if (mode == Ltaken::Goto)
        {
            old.push_back(k.go(out));
        }
        body.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
        body.push_back(
            k.iff(k.land(k.eq(k.v(i), k.num(k.i32, mode == Ltaken::Goto ? "2" : "3")), notnull(k.pn(v))), k.blk(old)));
    }
    else if (mode == Ltaken::PeerDangling)
    {
        old.push_back(k.es(k.call(fb, {k.pn(v)})));
        body.push_back(k.iff(notnull(k.pn(v)), k.blk(old)));
        // never taken: a store of the owner's type, so that the loop may write `v` and the places stand under the ghosts it carries
        body.push_back(k.iff(k.lt(k.v(i), k.num(k.i32, "0")), k.blk({k.store(k.pn(pv), k.nul(pb))})));
    }
    else if (mode == Ltaken::Kept)
    {
        old.push_back(k.lstore(k.pn(v), 0, k.nul(k.ptr(k.i32))));
        old.push_back(k.lstore(k.pn(v), 1, k.v(i)));
        body.push_back(k.iff(notnull(k.pn(v)), k.blk(old)));
    }
    else
    {
        old.push_back(k.es(k.call(fb, {k.pn(v)})));
        body.push_back(k.iff(notnull(k.pn(v)), k.blk(old)));
        body.push_back(k.decl(t, k.call(mb, {})));
        std::vector<const Stmt*> set {k.lstore(k.pn(t), 0, k.nul(k.ptr(k.i32)))};
        if (mode != Ltaken::Unset)
        {
            set.push_back(k.lstore(k.pn(t), 1, k.v(i)));
        }
        if (peer)
        {
            set.push_back(k.lstore(k.pn(t), 2, k.nul(pb)));
        }
        body.push_back(k.iff(notnull(k.pn(t)), k.blk(set)));
        body.push_back(k.store(k.pn(pv), k.pn(t)));
    }
    if (!leaves)
    {
        body.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
    }
    const Stmt* bs {k.blkc(body)};
    if (mode == Ltaken::ReplaceLeak || mode == Ltaken::PeerDangling)
    {
        where = bs->end_loc;
    }
    top.push_back(k.decl(i, k.num(k.i32, "0")));
    std::vector<Clause> invs {k.cl(k.range(k.v(i), k.i32, "0", "3")),
                              k.cl(k.lor(k.lor(k.eq(k.pn(v), k.nul(pb)), k.eq(data(), k.nul(k.ptr(k.i32)))),
                                         k.b.atom(AtomKind::OwnsBlock, data(), -1, k.at())))};
    std::vector<Clause> measure {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))};
    const Expr* more {k.lt(k.v(i), k.num(k.i32, "3"))};
    top.push_back(mode == Ltaken::DoExit
                      ? k.loop(more, std::move(invs), std::move(measure), bs, nullptr, LoopForm::DoWhile, whole)
                      : k.whl(more, std::move(invs), std::move(measure), bs));
    // (the exits that free `v` leave it dangling: nothing after them reads it)
    if (mode != Ltaken::DoExit)
    {
        top.push_back(k.iff(notnull(k.pn(v)), k.blk({k.es(k.call(fi, {data()})), k.es(k.call(fb, {k.pn(v)}))})));
    }
    if (mode == Ltaken::Goto)
    {
        top.push_back(k.lab(out, "out"));
    }
    f->body = k.blkc(std::move(top));
    // the owner stays dangling after the `do` loop: the leak row of the function's end, as without the site
    const SrcLoc fend {f->body->end_loc};
    k.done(f);
    if (mode == Ltaken::ReplaceTwice)
    {
        // record 0087 item 2: the block is gone at the second call (the four rows of the `free` of an `int` block)
        k.fail_only("invalid-free", where, 4U, 0U);
    }
    if (mode == Ltaken::ReplaceLeak)
    {
        k.fail("leak", where);
    }
    if (mode == Ltaken::PeerDangling)
    {
        // the block row of `v`'s own site at the back edge, one of the 29 checks of that position
        k.fail_only("permission", where, 29U, 8U);
    }
    if (mode == Ltaken::DoExit)
    {
        k.fail("leak", fend);
    }
    // record 0087 item 4: `v`'s own site has no fill flag
    k.text_checks.push_back(
        [](const std::string& vpr) -> std::string
        {
            return vpr.find("wef_") == std::string::npos ? std::string() : "record 0087 item 4: a fill flag";
        });
}

void define_taken_owner_sites()
{
    struct Taken
    {
        const char* name;
        const char* doc;
        Ltaken mode;
        bool live;
    };
    const Taken taken[] {
        {"lown_taken_replace", "the owner replaced through an alias: its cells are places under the carried ghosts",
         Ltaken::Replace, true},
        {"lown_taken_kept", "the loop does not write the owner: its cells are places under the entry's ghosts",
         Ltaken::Kept, false},
        {"lown_taken_unset", "a zeroed block replaced by one with a cell that has no value", Ltaken::Unset, true},
        {"lown_taken_freed", "the owner freed and set to NULL before the loop", Ltaken::Freed, true},
        {"lown_taken_double_free", "the field's block freed twice in an iteration", Ltaken::ReplaceTwice, true},
        {"lown_taken_leak", "the owner replaced with the field's block still held", Ltaken::ReplaceLeak, true},
        {"lown_taken_peer", "a member of the owner's own type beside the field: the order is by the variable",
         Ltaken::Peer, true},
        {"lown_taken_peer_dangling", "the same, the owner freed and left so: the row at the end of the body",
         Ltaken::PeerDangling, true},
        {"lown_taken_goto", "a `goto` out after `free(v)`: the splits after the loop are read-guarded", Ltaken::Goto,
         false},
        {"lown_taken_do_exit",
         "a `do` loop's exit after `free(v)`: the splits are read-guarded, the dangling owner is a leak",
         Ltaken::DoExit, false},
    };
    for (const Taken& c : taken)
    {
        lc(c.name, c.doc,
           [c](Kit& k)
           {
               ltaken_program(k, c.mode);
               lown_ghosts(k, c.live);
           });
    }
}

} // namespace

// Record 0087 item 7 (S21): a written atom's own reads are framed by the places its site is lowered with.  Cases `siteread_range_*`: the pointer or guard reads through a range,
// which the site sees (the read's value is the cell's, not the default).  Cases `siteread_order_*`: the read is held only by an atom written after, which is a `permission` row.  Cases `siteread_owner_*`: the read is through an owner whose own site is the
// encoder's and would come later.  Cases `siteread_behind_*`: two user's atoms read through that owner; both wait for its entry rows.
// Cases `siteread_chain_*`: the second atom reads the cells of the first, not the owner's; it waits too (its ghosts are computed from the first one's).
namespace {

// void f(const int *a) requires(reads_range(a, 1) && a[0] == 1) ensures(reads_range(a, 1)) { int *q = malloc(); if (q == NULL) return; *q = 0; [free(q);] int i = 0;
//   while (i < 3) invariant(a[0] == 0 || owns_block(q)) decreases(3 - i) { ++i; }  [free(q);] }
void siteread_range(Kit& k, bool freed)
{
    Function* mb {heap_alloc_view(k, "malloc", k.i32, false)};
    Function* fb {heap_free_view(k, k.i32)};
    Function* f {k.fn("f", k.vd, {{"a", k.ptr(k.i32)}})};
    k.req(f, k.b.range_atom(AtomKind::ReadsRange, least_fx(k, f, 0), k.num(k.u64, "1"), 0, k.at()));
    k.req(f, k.eq(k.deref(least_fx(k, f, 0)), k.num(k.i32, "1")));
    k.ens(f, k.b.range_atom(AtomKind::ReadsRange, least_fx(k, f, 0), k.num(k.u64, "1"), 0, k.at()));
    Var* q {k.local(f, "q", k.ptr(k.i32))};
    Var* i {k.local(f, "i", k.i32)};
    std::vector<const Stmt*> st {k.decl(q, k.call(mb, {})),
                                 k.iff(k.eq(k.v(q), k.nul(q->type)), k.blk({k.ret(nullptr)})),
                                 k.store(k.v(q), k.num(k.i32, "0"))};
    if (freed)
    {
        st.push_back(k.es(k.call(fb, {k.v(q)})));
    }
    st.push_back(k.decl(i, k.num(k.i32, "0")));
    const Expr* claim {k.eq(k.deref(k.pv(f, 0)), k.num(k.i32, "0"))};
    const Expr* owns {k.b.atom(AtomKind::OwnsBlock, k.v(q), -1, k.at())};
    const SrcLoc where {owns->loc};
    st.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.lor(claim, owns))},
                       {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blkc({k.incS(i)})));
    if (!freed)
    {
        st.push_back(k.es(k.call(fb, {k.v(q)})));
    }
    f->body = k.blkc(std::move(st));
    k.done(f);
    if (freed)
    {
        k.fail_only("permission", where, 5U, 1U, "needs to own the whole allocation");
    }
}

// `struct S { int n; int *x (owning); }`
// void f() { struct S *w = calloc(); int *q = malloc(); if (w == NULL || q == NULL) { free(w); free(q); return; } w->n = 1; *q = 0; int i = 0;
//   while (i < 3) invariant(owns_block(w) && (w->n == 0 || owns_block(q))) decreases(3 - i) { ++i; }  free(q); free(w); }      `after`: the two conjuncts in the other order
void siteread_order(Kit& k, bool after)
{
    StructType* S {k.strukt("S", {{"n", k.i32}, {"x", k.ptr(k.i32)}})};
    S->members[1U].owning = true;
    Function* mz {heap_alloc_view(k, "calloc", k.st(S), true)};
    Function* mb {heap_alloc_view(k, "malloc", k.i32, false)};
    Function* fs {heap_free_view(k, k.st(S))};
    Function* fb {heap_free_view(k, k.i32)};
    Function* f {k.fn("f", k.vd)};
    Var* w {k.local(f, "w", k.ptr(k.st(S)))};
    Var* q {k.local(f, "q", k.ptr(k.i32))};
    Var* i {k.local(f, "i", k.i32)};
    std::vector<const Stmt*> st {k.decl(w, k.call(mz, {})),
                                 k.decl(q, k.call(mb, {})),
                                 k.iff(k.lor(k.eq(k.v(w), k.nul(w->type)), k.eq(k.v(q), k.nul(q->type))),
                                       k.blk({k.es(k.call(fs, {k.v(w)})), k.es(k.call(fb, {k.v(q)})), k.ret(nullptr)})),
                                 k.lstore(k.v(w), 0, k.num(k.i32, "1")),
                                 k.store(k.v(q), k.num(k.i32, "0")),
                                 k.decl(i, k.num(k.i32, "0"))};
    const Expr* held {k.b.atom(AtomKind::OwnsBlock, k.v(w), -1, k.at())};
    const Expr* read {k.leaf(k.v(w), 0)};
    const SrcLoc where {read->loc};
    const Expr* other {k.lor(k.eq(read, k.num(k.i32, "0")), k.b.atom(AtomKind::OwnsBlock, k.v(q), -1, k.at()))};
    st.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(after ? k.land(other, held) : k.land(held, other))},
                       {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blkc({k.incS(i)})));
    st.push_back(k.es(k.call(fb, {k.v(q)})));
    st.push_back(k.es(k.call(fs, {k.v(w)})));
    f->body = k.blkc(std::move(st));
    k.done(f);
    if (after)
    {
        // The row at the end of the body is behind an unconditional `assert false`, so it is never reported here: the C tests loop_atom_read_order_iteration_freed.c
        // and its _false_alarm twin hold it.
        k.fail_only("permission", where, 2U, 0U, "before that atom");
    }
}

// `struct S { int n; int *x (owning); }`
// void f() { owning struct S *w = calloc(); if (w == NULL) return; w->n = 1; struct S **pw = &w; int *q = malloc(); if (q == NULL) { free(w); return; } *q = 0;
//   [free(q);] int i = 0; while (i < 3) invariant(w == NULL || w->n == 0 || owns_block(q)) decreases(3 - i) { ++i; }  [free(q);] free(w); }
// `w`'s own site is the encoder's, and it goes before the user's site, whose guard reads `w->n` (`order_read_through_sites`).
void siteread_owner(Kit& k, bool freed)
{
    StructType* S {k.strukt("S", {{"n", k.i32}, {"x", k.ptr(k.i32)}})};
    S->members[1U].owning = true;
    Function* mz {heap_alloc_view(k, "calloc", k.st(S), true)};
    Function* mb {heap_alloc_view(k, "malloc", k.i32, false)};
    Function* fs {heap_free_view(k, k.st(S))};
    Function* fb {heap_free_view(k, k.i32)};
    Function* f {k.fn("f", k.vd)};
    Var* w {k.cell(f, "w", k.ptr(k.st(S)))};
    w->owning = true;
    Var* pw {k.local(f, "pw", k.ptr(w->type))};
    Var* q {k.local(f, "q", k.ptr(k.i32))};
    Var* i {k.local(f, "i", k.i32)};
    std::vector<const Stmt*> st {
        k.decl(w, k.call(mz, {})),
        k.iff(k.eq(k.pn(w), k.nul(w->type)), k.blk({k.ret(nullptr)})),
        k.lstore(k.pn(w), 0, k.num(k.i32, "1")),
        k.decl(pw, k.addr(w)),
        k.decl(q, k.call(mb, {})),
        k.iff(k.eq(k.v(q), k.nul(q->type)), k.blk({k.es(k.call(fs, {k.pn(w)})), k.ret(nullptr)})),
        k.store(k.v(q), k.num(k.i32, "0"))};
    if (freed)
    {
        st.push_back(k.es(k.call(fb, {k.v(q)})));
    }
    st.push_back(k.decl(i, k.num(k.i32, "0")));
    const Expr* null {k.eq(k.pn(w), k.nul(w->type))};
    const Expr* zero {k.eq(k.leaf(k.pn(w), 0), k.num(k.i32, "0"))};
    const Expr* owns {k.b.atom(AtomKind::OwnsBlock, k.v(q), -1, k.at())};
    const SrcLoc where {owns->loc};
    st.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.lor(null, k.lor(zero, owns)))},
                       {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blkc({k.incS(i)})));
    if (!freed)
    {
        st.push_back(k.es(k.call(fb, {k.v(q)})));
    }
    st.push_back(k.es(k.call(fs, {k.pn(w)})));
    f->body = k.blkc(std::move(st));
    k.done(f);
    if (freed)
    {
        k.fail_only("permission", where, 5U, 1U, "needs to own the whole allocation");
    }
}

// `struct S { int n; int *x (owning); }`
// void f() { owning struct S *w = calloc(); if (w == NULL) return; w->n = 1; struct S **pw = &w; struct S *t = calloc(); if (t == NULL) { free(w); return; }
//   [free(w);] int i = 0; while (i < 3) invariant((w == NULL || w->n == 0 || owns_block(t)) && (w == NULL || w->n == 0 || t->x == NULL || owns_block(t->x))) decreases(3 - i) { ++i; }  free(t); [free(w);] }
// The owner's site moves in front of the atom on `t`; the atom on `t->x` reads `w->n` too and waits for the same entry rows.
void siteread_behind(Kit& k, bool freed)
{
    StructType* S {k.strukt("S", {{"n", k.i32}, {"x", k.ptr(k.i32)}})};
    S->members[1U].owning = true;
    Function* mz {heap_alloc_view(k, "calloc", k.st(S), true)};
    Function* fs {heap_free_view(k, k.st(S))};
    Function* f {k.fn("f", k.vd)};
    Var* w {k.cell(f, "w", k.ptr(k.st(S)))};
    w->owning = true;
    Var* pw {k.local(f, "pw", k.ptr(w->type))};
    Var* t {k.local(f, "t", k.ptr(k.st(S)))};
    Var* i {k.local(f, "i", k.i32)};
    std::vector<const Stmt*> st {
        k.decl(w, k.call(mz, {})),
        k.iff(k.eq(k.pn(w), k.nul(w->type)), k.blk({k.ret(nullptr)})),
        k.lstore(k.pn(w), 0, k.num(k.i32, "1")),
        k.decl(pw, k.addr(w)),
        k.decl(t, k.call(mz, {})),
        k.iff(k.eq(k.v(t), k.nul(t->type)), k.blk({k.es(k.call(fs, {k.pn(w)})), k.ret(nullptr)}))};
    if (freed)
    {
        st.push_back(k.es(k.call(fs, {k.pn(w)})));
    }
    st.push_back(k.decl(i, k.num(k.i32, "0")));
    const auto guarded = [&](const Expr* claim)
    {
        return k.lor(k.eq(k.pn(w), k.nul(w->type)), k.lor(k.eq(k.leaf(k.pn(w), 0), k.num(k.i32, "0")), claim));
    };
    const Expr* first {guarded(k.b.atom(AtomKind::OwnsBlock, k.v(t), -1, k.at()))};
    const Expr* none {k.eq(k.leaf(k.v(t), 1), k.nul(k.ptr(k.i32)))};
    const Expr* second {guarded(k.lor(none, k.b.atom(AtomKind::OwnsBlock, k.leaf(k.v(t), 1), -1, k.at())))};
    const Stmt* loop {k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.land(first, second))},
                            {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blkc({k.incS(i)}))};
    st.push_back(loop);
    st.push_back(k.es(k.call(fs, {k.v(t)})));
    if (!freed)
    {
        st.push_back(k.es(k.call(fs, {k.pn(w)})));
    }
    f->body = k.blkc(std::move(st));
    k.done(f);
    if (freed)
    {
        k.fail_only("permission", loop->loc, 6U, 1U, "the whole allocation `w` points to");
    }
}

// `struct S { int n; int *x (owning); int *peek; }`
// void f() { owning struct S *w = calloc(); if (w == NULL) return; struct S **pw = &w; struct S *t = calloc(); if (t == NULL) { free(w); return; } int *q = malloc(); if (q == NULL) { free(t); free(w); return; }
//   *q = 0; t->peek = q; [free(q);] int i = 0; while (i < 3) invariant((w == NULL || w->n != 0 || owns_block(t)) && (t->peek == NULL || owns_block(t->peek))) decreases(3 - i) { ++i; }  [free(q);] free(t); free(w); }
void siteread_chain(Kit& k, bool freed)
{
    StructType* S {k.strukt("S", {{"n", k.i32}, {"x", k.ptr(k.i32)}, {"peek", k.ptr(k.i32)}})};
    S->members[1U].owning = true;
    Function* mz {heap_alloc_view(k, "calloc", k.st(S), true)};
    Function* mb {heap_alloc_view(k, "malloc", k.i32, false)};
    Function* fs {heap_free_view(k, k.st(S))};
    Function* fb {heap_free_view(k, k.i32)};
    Function* f {k.fn("f", k.vd)};
    Var* w {k.cell(f, "w", k.ptr(k.st(S)))};
    w->owning = true;
    Var* pw {k.local(f, "pw", k.ptr(w->type))};
    Var* t {k.local(f, "t", k.ptr(k.st(S)))};
    Var* q {k.local(f, "q", k.ptr(k.i32))};
    Var* i {k.local(f, "i", k.i32)};
    std::vector<const Stmt*> st {
        k.decl(w, k.call(mz, {})),
        k.iff(k.eq(k.pn(w), k.nul(w->type)), k.blk({k.ret(nullptr)})),
        k.decl(pw, k.addr(w)),
        k.decl(t, k.call(mz, {})),
        k.iff(k.eq(k.v(t), k.nul(t->type)), k.blk({k.es(k.call(fs, {k.pn(w)})), k.ret(nullptr)})),
        k.decl(q, k.call(mb, {})),
        k.iff(k.eq(k.v(q), k.nul(q->type)),
              k.blk({k.es(k.call(fs, {k.v(t)})), k.es(k.call(fs, {k.pn(w)})), k.ret(nullptr)})),
        k.store(k.v(q), k.num(k.i32, "0")),
        k.lstore(k.v(t), 2, k.v(q))};
    if (freed)
    {
        st.push_back(k.es(k.call(fb, {k.v(q)})));
    }
    st.push_back(k.decl(i, k.num(k.i32, "0")));
    const Expr* first {k.lor(k.eq(k.pn(w), k.nul(w->type)), k.lor(k.ne(k.leaf(k.pn(w), 0), k.num(k.i32, "0")),
                                                                  k.b.atom(AtomKind::OwnsBlock, k.v(t), -1, k.at())))};
    const Expr* none {k.eq(k.leaf(k.v(t), 2), k.nul(k.ptr(k.i32)))};
    const Expr* claim {k.b.atom(AtomKind::OwnsBlock, k.leaf(k.v(t), 2), -1, k.at())};
    const SrcLoc where {claim->loc};
    const Expr* second {k.lor(none, claim)};
    const Stmt* loop {k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(k.land(first, second))},
                            {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))}, k.blkc({k.incS(i)}))};
    st.push_back(loop);
    if (!freed)
    {
        st.push_back(k.es(k.call(fb, {k.v(q)})));
    }
    st.push_back(k.es(k.call(fs, {k.v(t)})));
    st.push_back(k.es(k.call(fs, {k.pn(w)})));
    f->body = k.blkc(std::move(st));
    k.done(f);
    if (freed)
    {
        k.fail_only("permission", where, 5U, 1U, "the whole allocation the pointer points to");
    }
}

void define_siteread_cases()
{
    lc("siteread_range_ok", "a guard that reads through the loop's range keeps the block",
       [](Kit& k)
       {
           siteread_range(k, false);
       });
    lc("siteread_range_freed", "the same with the block freed before the loop: the claim is false",
       [](Kit& k)
       {
           siteread_range(k, true);
       });
    lc("siteread_order_ok", "a guard that reads a cell of the block held by the atom written before it",
       [](Kit& k)
       {
           siteread_order(k, false);
       });
    lc("siteread_order_after", "the holding atom written after: the guard's read is a row",
       [](Kit& k)
       {
           siteread_order(k, true);
       });
    lc("siteread_owner_ok", "a guard that reads through an address-taken owner: the owner's own site goes first",
       [](Kit& k)
       {
           siteread_owner(k, false);
       });
    lc("siteread_owner_freed", "the same with the block freed before the loop: the claim is false",
       [](Kit& k)
       {
           siteread_owner(k, true);
       });
    lc("siteread_behind_ok", "two atoms read through one moved owner",
       [](Kit& k)
       {
           siteread_behind(k, false);
       });
    lc("siteread_behind_freed",
       "the same with the owner's block freed before the loop: the user's error, no internal failure",
       [](Kit& k)
       {
           siteread_behind(k, true);
       });
    lc("siteread_chain_ok", "an atom that reads the cells of the atom a moved owner stands before",
       [](Kit& k)
       {
           siteread_chain(k, false);
       });
    lc("siteread_chain_freed",
       "the same with the second block freed before the loop: the user's error, no internal failure",
       [](Kit& k)
       {
           siteread_chain(k, true);
       });
}

} // namespace
