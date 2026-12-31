// (included by selftest.cpp) record 0078 item 10: a loop clause's `owns(*c)` over a structure with a `const` leaf.  The loop takes of such a leaf what the function holds at its entry, at least
// the const share, and asks that amount at every back edge; an array member that is `const` takes the amount of its first slot.  `const_mem_written_*` cases: a program that verifies beside a
// twin that fails at its own row.
namespace {

enum class CmWritten
{
    Local,      // a local: `c->count` is written
    LocalStore, // `c->id` is written
    Vacuity,    // `check false` behind the loop fails
    Param,      // a parameter held by `owns(*p)`
    Restated,   // a call of the loop takes the half and says `p->id == old(p->id)`
    Forgets,    // the call does not say it: the value is not known behind the loop
    Reads,      // the function holds `reads(p->id) && owns(p->count)`: less than the const share of the member
    Same        // two atoms on one object of a type whose one member is `const`
};

// `struct one { const int x; }`
StructType* cm_one(Kit& k)
{
    StructType* s {k.strukt("one", {{"x", k.i32}})};
    s->members[0U].is_const = true;
    return s;
}

// `for (i = 0; i < 2; i++) <body>` with `owns(*c) && c == <home> && 0 <= i && i <= 2`; `owned` is the atom, for a row that is reported at it
std::vector<const Stmt*> cm_written_loop(Kit& k, Function* f, const Expr* c, const Expr* home,
                                         std::vector<const Stmt*> round, const Expr** owned,
                                         const std::function<const Expr*(const Var*)>& more = nullptr)
{
    Var* i {k.local(f, "i", k.i32)};
    *owned = k.b.atom(AtomKind::Owns, c, 0, k.at());
    const Expr* inv {k.land(*owned, k.eq(c, home))};
    if (more)
    {
        inv = k.land(inv, more(i));
    }
    inv = k.land(inv, k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "2"))));
    round.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
    return {k.decl(i, k.num(k.i32, "0")), k.whl(k.lt(k.v(i), k.num(k.i32, "2")), {k.cl(inv)},
                                                {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))}, k.blk(std::move(round)))};
}

void cm_written_program(Kit& k, CmWritten mode)
{
    const bool param {mode == CmWritten::Param || mode == CmWritten::Reads || mode == CmWritten::Same};
    const bool call {mode == CmWritten::Restated || mode == CmWritten::Forgets};
    StructType* S {mode == CmWritten::Same ? cm_one(k) : cm_item(k)};
    Function* bump {call ? cm_bump(k, S, mode == CmWritten::Restated) : nullptr};
    const Type pt {k.ptr(k.st(S))};
    Function* f {param ? k.fn("walk", k.vd, {{"p", pt}}) : k.fn("f", k.vd)};
    if (param)
    {
        const auto atom = [&]() -> const Expr*
        {
            if (mode != CmWritten::Reads)
            {
                return cm_owns(k, f, 0, 0);
            }
            return k.land(k.b.atom(AtomKind::Reads, k.mem(k.F(f, 0), 0), 0, k.at()),
                          k.b.atom(AtomKind::Owns, k.mem(k.F(f, 0), 1), 1, k.at()));
        };
        k.req(f, atom());
        k.ens(f, atom());
    }
    std::vector<const Stmt*> body;
    Var* s {param ? nullptr : cm_local(k, f, "s", S)};
    if (s != nullptr)
    {
        cm_init(k, body, s, "1", "2");
    }
    Var* c {k.local(f, "c", pt)};
    body.push_back(k.decl(c, param ? k.pv(f, 0) : k.addr(s)));
    std::vector<const Stmt*> round;
    if (mode == CmWritten::LocalStore)
    {
        const Stmt* w {k.lstore(k.pn(c), 0, k.num(k.i32, "9"))};
        k.fail("permission", w->loc);
        round.push_back(w);
    }
    if (call)
    {
        round.push_back(k.es(k.call(bump, {k.pn(c)})));
    }
    else if (mode != CmWritten::Same && mode != CmWritten::Reads)
    {
        round.push_back(k.lstore(k.pn(c), 1, k.num(k.i32, "3")));
    }
    // the second atom of `Same`, and what a call of `bump` needs: the count that the calls made, under its `count < 100`
    std::function<const Expr*(const Var*)> more;
    const Expr* second {nullptr};
    if (mode == CmWritten::Same)
    {
        second = k.b.atom(AtomKind::Owns, k.b.text(k.pv(f, 0), "p"), 0, k.at());
        more = [second](const Var*)
        {
            return second;
        };
    }
    if (call)
    {
        more = [&k, c](const Var* i)
        {
            return k.eq(k.leaf(k.pn(c), 1), k.add(k.num(k.i32, "2"), k.v(i)));
        };
    }
    const Expr* owned {nullptr};
    for (const Stmt* st :
         cm_written_loop(k, f, k.pn(c), param ? k.pv(f, 0) : k.addr(s), std::move(round), &owned, more))
    {
        body.push_back(st);
    }
    if (mode == CmWritten::Reads)
    {
        // of the entry rows of `c->id`, the one that asks the const share of the value
        k.fail_only("permission", owned->loc, 10U, 3U, "`c->id`");
    }
    if (mode == CmWritten::Same)
    {
        k.fail("permission", second->loc, 1U, "", "may be one object");
    }
    if (call)
    {
        const Stmt* ck {k.chk(k.eq(k.leaf(k.addr(s), 0), k.num(k.i32, "1")))};
        if (mode == CmWritten::Forgets)
        {
            k.fail("check", ck->loc);
        }
        body.push_back(ck);
    }
    if (mode == CmWritten::Vacuity)
    {
        const Stmt* ck {k.chk(k.no())};
        k.fail("check", ck->loc);
        body.push_back(ck);
    }
    f->body = k.blkc(std::move(body));
    k.done(f);
}

// `struct tagged { const int tag[3]; int n; }`: a local, `c = &s`, the loop writes `c->n`, or an element of `c->tag`
void cm_written_array_program(Kit& k, bool store)
{
    StructType* T {k.strukt("tagged", {{"tag", k.prog.array_of(k.i32, 3U)}, {"n", k.i32}})};
    T->members[0U].is_const = true;
    Function* f {k.fn("f", k.vd)};
    Var* s {cm_local(k, f, "s", T)};
    std::vector<const Stmt*> body;
    body.push_back(k.decl(s, nullptr));
    for (const char* i : {"0", "1", "2"})
    {
        body.push_back(k.store(k.b.elem_addr(k.mem(k.addr(s), 0), k.num(k.i32, i), k.at(), ElemForm::Subscript),
                               k.num(k.i32, "2")));
    }
    body.push_back(cm_set(k, k.addr(s), 1, "0", s));
    Var* c {k.local(f, "c", k.ptr(k.st(T)))};
    body.push_back(k.decl(c, k.addr(s)));
    std::vector<const Stmt*> round;
    if (store)
    {
        const Stmt* w {k.store(k.b.elem_addr(k.mem(k.pn(c), 0), k.num(k.i32, "1"), k.at(), ElemForm::Subscript),
                               k.num(k.i32, "9"))};
        k.fail("permission", w->loc);
        round.push_back(w);
    }
    round.push_back(k.lstore(k.pn(c), 1, k.num(k.i32, "3")));
    const Expr* owned {nullptr};
    for (const Stmt* st : cm_written_loop(k, f, k.pn(c), k.addr(s), std::move(round), &owned))
    {
        body.push_back(st);
    }
    f->body = k.blkc(std::move(body));
    k.done(f);
}

// A local of a structure whose every member is an array (`struct bare { const int tag[3]; }`, and without the `const`): no cell of its own carries the object's liveness, which the place of the
// member array holds, so the atom states none of its own where `c` points to the local
void cm_written_bare_program(Kit& k, bool is_const, bool store)
{
    StructType* T {k.strukt("bare", {{"tag", k.prog.array_of(k.i32, 3U)}})};
    T->members[0U].is_const = is_const;
    Function* f {k.fn("f", k.vd)};
    Var* s {is_const ? cm_local(k, f, "s", T) : k.scell(f, "s", T)};
    std::vector<const Stmt*> body;
    body.push_back(k.decl(s, nullptr));
    for (const char* i : {"0", "1", "2"})
    {
        const Stmt* w {k.store(k.b.elem_addr(k.mem(k.addr(s), 0), k.num(k.i32, i), k.at(), ElemForm::Subscript),
                               k.num(k.i32, "2"))};
        // the store of the last element ends the initialization
        body.push_back(is_const && std::string(i) == "2" ? k.b.with_freezes(w, s) : w);
    }
    Var* c {k.local(f, "c", k.ptr(k.st(T)))};
    body.push_back(k.decl(c, k.addr(s)));
    std::vector<const Stmt*> round;
    if (store)
    {
        const Stmt* w {k.store(k.b.elem_addr(k.mem(k.pn(c), 0), k.num(k.i32, "1"), k.at(), ElemForm::Subscript),
                               k.num(k.i32, "9"))};
        k.fail("permission", w->loc);
        round.push_back(w);
    }
    const Expr* owned {nullptr};
    for (const Stmt* st : cm_written_loop(k, f, k.pn(c), k.addr(s), std::move(round), &owned))
    {
        body.push_back(st);
    }
    f->body = k.blkc(std::move(body));
    k.done(f);
}

// An atom behind a guard that is false at the entry.  `void walk(struct one* p)` with `i == 0 || owns(*c)`: the loop takes its amount at the entry, whatever the guard says, and the back edge asks
// the const share besides, which `reads(p->x)` does not give
void cm_written_guard_program(Kit& k, bool reads)
{
    StructType* S {cm_one(k)};
    Function* f {k.fn("walk", k.vd, {{"p", k.ptr(k.st(S))}})};
    const auto atom = [&]() -> const Expr*
    {
        return reads ? k.b.atom(AtomKind::Reads, k.mem(k.F(f, 0), 0), 0, k.at()) : cm_owns(k, f, 0, 0);
    };
    k.req(f, atom());
    k.ens(f, atom());
    Var* c {k.local(f, "c", k.ptr(k.st(S)))};
    Var* i {k.local(f, "i", k.i32)};
    std::vector<const Stmt*> body;
    body.push_back(k.decl(c, k.pv(f, 0)));
    body.push_back(k.decl(i, k.num(k.i32, "0")));
    const Expr* owned {k.b.atom(AtomKind::Owns, k.pn(c), 0, k.at())};
    const Expr* inv {k.land(k.implies(k.ne(k.v(i), k.num(k.i32, "0")), owned), k.eq(k.pn(c), k.pv(f, 0)))};
    inv = k.land(inv, k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "2"))));
    const Stmt* loop {k.whl(k.lt(k.v(i), k.num(k.i32, "2")), {k.cl(inv)}, {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))},
                            k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))};
    if (reads)
    {
        // of the back edge's rows of `c->x`, the first that asks the const share of the value
        k.fail_only("permission", loop->loc, 12U, 5U, "an iteration of this loop ends without owning");
    }
    body.push_back(loop);
    f->body = k.blkc(std::move(body));
    k.done(f);
}

// A null pointer at the entry that the body moves onto a local: `c == NULL || owns(*c)`.  The cells verify, since the local's place holds them; a `const` array member asks the const share of the
// entry's amount, which is nothing, and fails at the back edge
void cm_written_null_program(Kit& k, bool array)
{
    StructType* S {nullptr};
    if (array)
    {
        S = k.strukt("tagged", {{"tag", k.prog.array_of(k.i32, 3U)}, {"n", k.i32}});
        S->members[0U].is_const = true;
    }
    else
    {
        S = cm_item(k);
    }
    const Type pt {k.ptr(k.st(S))};
    Function* f {k.fn("f", k.vd)};
    Var* s {cm_local(k, f, "s", S)};
    std::vector<const Stmt*> body;
    if (array)
    {
        body.push_back(k.decl(s, nullptr));
        for (const char* i : {"0", "1", "2"})
        {
            body.push_back(k.store(k.b.elem_addr(k.mem(k.addr(s), 0), k.num(k.i32, i), k.at(), ElemForm::Subscript),
                                   k.num(k.i32, "2")));
        }
        body.push_back(cm_set(k, k.addr(s), 1, "0", s));
    }
    else
    {
        cm_init(k, body, s, "1", "2");
    }
    Var* c {k.local(f, "c", pt)};
    Var* i {k.local(f, "i", k.i32)};
    body.push_back(k.decl(c, k.nul(pt)));
    body.push_back(k.decl(i, k.num(k.i32, "0")));
    const Expr* owned {k.b.atom(AtomKind::Owns, k.pn(c), 0, k.at())};
    const Expr* inv {k.implies(k.ne(k.pn(c), k.nul(pt)), owned)};
    inv = k.land(inv, k.implies(k.ne(k.pn(c), k.nul(pt)), k.eq(k.pn(c), k.addr(s))));
    inv = k.land(inv, k.land(k.le(k.num(k.i32, "0"), k.v(i)), k.le(k.v(i), k.num(k.i32, "2"))));
    const Stmt* loop {k.whl(k.lt(k.v(i), k.num(k.i32, "2")), {k.cl(inv)}, {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))},
                            k.blk({k.asg(c, k.addr(s)), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))};
    if (array)
    {
        // of the back edge's rows, the one that asks the const share of the amounts of `c->tag`
        k.fail_only("permission", loop->loc, 15U, 10U, "an iteration of this loop ends without owning");
    }
    body.push_back(loop);
    f->body = k.blkc(std::move(body));
    k.done(f);
}

void define_const_mem_written_cases()
{
    const auto prog = [](const char* name, const char* doc, CmWritten mode)
    {
        lc(name, doc,
           [=](Kit& k)
           {
               cm_written_program(k, mode);
           });
    };
    prog("const_mem_written_local", "a loop's written `owns` over a local takes the half of its `const` member",
         CmWritten::Local);
    prog("const_mem_written_local_store", "a store into the `const` member in the body has no `write`",
         CmWritten::LocalStore);
    prog("const_mem_written_vacuity", "`check false` behind the loop fails", CmWritten::Vacuity);
    prog("const_mem_written_param", "a parameter held by `owns(*p)`", CmWritten::Param);
    prog("const_mem_written_call", "a call of the loop takes the half and restates the member: the value is kept",
         CmWritten::Restated);
    prog("const_mem_written_call_forgets", "without the clause the value is forgotten", CmWritten::Forgets);
    prog("const_mem_written_reads", "the function holds less than the const share of the member: the loop's entry",
         CmWritten::Reads);
    prog("const_mem_written_same", "two atoms on one object whose every member is `const`", CmWritten::Same);
    lc("const_mem_written_guard", "an atom behind a guard that is false at the entry, the object held by `owns`",
       [](Kit& k)
       {
           cm_written_guard_program(k, false);
       });
    lc("const_mem_written_guard_reads", "the same held by `reads`: the back edge asks the const share",
       [](Kit& k)
       {
           cm_written_guard_program(k, true);
       });
    lc("const_mem_written_null", "a null pointer at the entry that is moved onto a local, over cells",
       [](Kit& k)
       {
           cm_written_null_program(k, false);
       });
    lc("const_mem_written_null_array", "the same over a `const` array member fails at the back edge",
       [](Kit& k)
       {
           cm_written_null_program(k, true);
       });
    lc("const_mem_written_array", "a `const` array member takes the amount of its first slot",
       [](Kit& k)
       {
           cm_written_array_program(k, false);
       });
    lc("const_mem_written_array_store", "a store into an element of it has no `write`",
       [](Kit& k)
       {
           cm_written_array_program(k, true);
       });
    lc("const_mem_written_bare", "a local whose only member is a `const` array",
       [](Kit& k)
       {
           cm_written_bare_program(k, true, false);
       });
    lc("const_mem_written_bare_store", "a store into an element of it has no `write`",
       [](Kit& k)
       {
           cm_written_bare_program(k, true, true);
       });
    lc("const_mem_written_bare_plain", "the same without the `const`",
       [](Kit& k)
       {
           cm_written_bare_program(k, false, false);
       });
}

} // namespace
