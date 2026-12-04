// (included by selftest.cpp) M4.5e2 session 4 (record 0065 item 14, D3, "Decided before the code"): `cerastes_old(a[k])` under a binder in a loop INVARIANT.  The read's value (and the flag line's condition) is
// wrapped in Viper's unlabeled `old(...)`; its framing row is the obligation line "OLDFRAME" (`permission`; audit A4 issue 1: the read's value chain, flag chain and framing range over the ENTRY places
// only, the `requires` range atoms over the formals, never over the loop's places).  check_program accepts exactly `Deref(ElemAddr(ForallArg, Bound))` of a scalar whose quantifier argument is an unassigned, address-free pointer parameter with a `requires` range atom.  The
// cases are named `e2d3_*`.
namespace {

void define_e2d3_cases()
{
    auto N = [](Kit& k, const char* v)
    {
        return k.b.text(k.num(k.i32, v), v);
    };
    auto PI = [](Kit& k)
    {
        return k.ptr(k.i32);
    };
    auto inc = [](Kit& k, Var* i)
    {
        return k.asg(i, k.add(k.v(i), k.num(k.i32, "1")));
    };
    // A positive case and its vacuity twin: the same program with `check(false)` after everything, which must fail.
    auto lcv = [](const char* name, const char* doc, const std::function<void(Kit&)>& build)
    {
        lc(name, doc, build);
        lc(std::string(name) + "_vacuity",
           "the same with check(false) after everything: it fails (the assumed facts are not inconsistent)",
           [build](Kit& k)
           {
               k.vac_tail = true;
               build(k);
               k.fail("check", k.vac_loc);
           });
    };
    auto mkq = [=](Kit& k, int id, const char* fname, const std::vector<const Expr*>& args,
                   const std::vector<Type>& ptypes,
                   const std::function<const Expr*(const Expr*, const std::vector<const Expr*>&)>& body)
    {
        const Expr* i {k.b.bound(id, k.i32.int_type, "i", k.at())};
        std::vector<const Expr*> a;
        for (size_t j {0U}; j < args.size(); ++j)
        {
            a.push_back(k.b.forall_arg(id, static_cast<int>(j), ptypes[j],
                                       args[j]->c_text.empty() ? "x" : args[j]->c_text, k.at()));
        }
        const Expr* b {body(i, a)};
        return k.b.forall(id, k.i32.int_type, b, args, std::string("forall(") + fname + ")", fname, k.at());
    };
    auto brd = [=](Kit& k, const Expr* p, const Expr* idx)
    {
        return k.deref(k.b.elem_addr(p, idx, k.at()));
    };
    auto in_range = [=](Kit& k, const Expr* i, const Expr* n)
    {
        return k.land(k.ge_c(i, k.i32, "0"), k.lt(i, n));
    };
    auto vac_fn = [=](Kit& k)
    {
        if (k.vac_tail)
        {
            Function* g {k.fn("vac", k.vd)};
            const Stmt* v {k.chk(k.no())};
            g->body = k.blk({v});
            k.done(g);
            k.vac_loc = v->loc;
        }
    };
    auto fx = [](Kit& k, Function* f, int i)
    {
        return k.b.text(k.F(f, i), f->params[static_cast<size_t>(i)].name);
    };
    auto RO = [=](Kit& k, Function* f)
    {
        return k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 0), fx(k, f, 1), 0, k.at());
    };
    auto bat = [](Kit& k, Function* f, int p, const Expr* idx)
    {
        return k.b.elem_addr(k.pn(f->param_var(p)), idx, k.at());
    };
    auto prd = [=](Kit& k, Function* f, int p, const Expr* idx)
    {
        return k.deref(bat(k, f, p, idx));
    };
    auto pwr = [=](Kit& k, Function* f, int p, const Expr* idx, const Expr* v)
    {
        return k.store(bat(k, f, p, idx), v);
    };
    // forall small(a, n): every element below n is in [0, 100)
    auto small = [=](Kit& k, int id, const Expr* a, const Expr* n)
    {
        return mkq(k, id, "small", {a, n}, {PI(k), k.i32},
                   [&](const Expr* j, const std::vector<const Expr*>& x)
                   {
                       const Expr* e {brd(k, x[0], j)};
                       return k.lor(k.lnot(in_range(k, j, x[1])),
                                    k.land(k.ge_c(e, k.i32, "0"), k.lt(brd(k, x[0], j), N(k, "100"))));
                   });
    };
    // forall added_one(a, n): a[j] == old(a[j]) + 1 for j < n
    auto added_one = [=](Kit& k, int id, const Expr* a, const Expr* n)
    {
        return mkq(k, id, "added_one", {a, n}, {PI(k), k.i32},
                   [&](const Expr* j, const std::vector<const Expr*>& x)
                   {
                       return k.lor(k.lnot(in_range(k, j, x[1])),
                                    k.eq(brd(k, x[0], j), k.add(k.old(brd(k, x[0], j)), N(k, "1"))));
                   });
    };
    // forall unchanged_from(a, n, i): a[j] == old(a[j]) for i <= j < n
    auto unchanged_from = [=](Kit& k, int id, const Expr* a, const Expr* n, const Expr* i)
    {
        return mkq(k, id, "unchanged_from", {a, n, i}, {PI(k), k.i32, k.i32},
                   [&](const Expr* j, const std::vector<const Expr*>& x)
                   {
                       return k.lor(k.lnot(k.land(k.ge(j, x[2]), k.lt(j, x[1]))),
                                    k.eq(brd(k, x[0], j), k.old(brd(k, x[0], j))));
                   });
    };
    // forall old_nonneg(a, n): old(a[j]) >= 0 for j < n (the entry value alone: no current read)
    auto old_nonneg = [=](Kit& k, int id, const Expr* a, const Expr* n)
    {
        return mkq(k, id, "old_nonneg", {a, n}, {PI(k), k.i32},
                   [&](const Expr* j, const std::vector<const Expr*>& x)
                   {
                       return k.lor(k.lnot(in_range(k, j, x[1])), k.ge_c(k.old(brd(k, x[0], j)), k.i32, "0"));
                   });
    };
    // forall old_same(a, n): old(a[j]) == old(a[j]) for j < n (a fact that needs no value: only the framing and the flag rows of the entry read decide it)
    auto old_same = [=](Kit& k, int id, const Expr* a, const Expr* n)
    {
        return mkq(k, id, "old_same", {a, n}, {PI(k), k.i32},
                   [&](const Expr* j, const std::vector<const Expr*>& x)
                   {
                       return k.lor(k.lnot(in_range(k, j, x[1])), k.eq(k.old(brd(k, x[0], j)), k.old(brd(k, x[0], j))));
                   });
    };
    struct Inc
    {
        const Expr* first {nullptr};
        const Expr* second {nullptr};
        SrcLoc first_clause;
        SrcLoc second_clause;
    };
    // The tutorial's `inc_all`:
    //   void inc_all(int *a, int n) requires(owns_range(a, n) && n >= 0 [&& n >= 1] && forall small(a, n)) ensures(owns_range(a, n) && forall added_one(a, n))
    //   { int i = 0; while (i < n) inv 0 <= i <= n && forall added_one(a, i) inv forall unchanged_from(a, n, i) decreases n - i { a[i] = a[i] + 1; i++; } }
    // `mode`: 0 the tutorial's; 1 the off-by-one twin (it requires n >= 1, the first invariant names i + 1 elements); 2 the second invariant names n + 1 elements (the entry value of a[n], which the requires
    // does not own); 3 the first invariant is `forall unchanged_from(a, i, 0)` (a[j] == old(a[j]) for j < i), false after one iteration, and the ensures is the range alone
    const auto inc_all = [=](Kit& k, int mode, Inc* info = nullptr)
    {
        Function* f {k.fn("inc_all", k.vd, {{"a", PI(k)}, {"n", k.i32}})};
        const Expr* base {k.land(RO(k, f), k.ge_c(fx(k, f, 1), k.i32, "0"))};
        if (mode == 1)
        {
            base = k.land(base, k.ge_c(fx(k, f, 1), k.i32, "1"));
        }
        if (mode == 2)
        {
            // the `n + 1` of the second invariant must not overflow: the case is about the framing alone
            base = k.land(base, k.lt(fx(k, f, 1), N(k, "1000")));
        }
        k.req(f, k.land(base, small(k, 0, fx(k, f, 0), fx(k, f, 1))));
        k.ens(f, mode == 3 ? RO(k, f) : k.land(RO(k, f), added_one(k, 0, fx(k, f, 0), fx(k, f, 1))));
        Var* i {k.local(f, "i", k.i32)};
        const Expr* pa {k.pn(f->param_var(0))};
        const Expr* first {mode == 3 ? unchanged_from(k, 0, pa, k.v(i), N(k, "0"))
                                     : added_one(k, 0, pa, mode == 1 ? k.add(k.v(i), N(k, "1")) : k.v(i))};
        const Expr* second {
            unchanged_from(k, 1, k.pn(f->param_var(0)), mode == 2 ? k.add(k.pv(f, 1), N(k, "1")) : k.pv(f, 1), k.v(i))};
        const Clause c1 {k.cl(k.land(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pv(f, 1))), first))};
        const Clause c2 {k.cl(second)};
        const Stmt* w {pwr(k, f, 0, k.v(i), k.add(prd(k, f, 0, k.v(i)), N(k, "1")))};
        const Stmt* lp {
            k.whl(k.lt(k.v(i), k.pv(f, 1)), {c1, c2}, {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, k.blkc({w, inc(k, i)}))};
        f->body = k.blk({k.decl(i, N(k, "0")), lp});
        k.done(f);
        if (info != nullptr)
        {
            *info = Inc {first, second, c1.loc, c2.loc};
        }
    };
    // The lowered text of the invariants holds Viper's unlabeled `old(...)`: at least `min` invariant lines of the loop (a line that begins `invariant`) carry it
    const auto old_in_invariants = [](Kit& k, size_t min)
    {
        k.text_checks.push_back(
            [=](const std::string& t) -> std::string
            {
                size_t n {0U};
                size_t pos {0U};
                while (pos < t.size())
                {
                    size_t end {t.find('\n', pos)};
                    if (end == std::string::npos)
                    {
                        end = t.size();
                    }
                    const std::string line {t.substr(pos, end - pos)};
                    const size_t first {line.find_first_not_of(' ')};
                    if (first != std::string::npos && line.compare(first, 10U, "invariant ") == 0 &&
                        line.find("old(") != std::string::npos)
                    {
                        ++n;
                    }
                    pos = end + 1U;
                }
                return n >= min ? std::string {}
                                : "expected " + std::to_string(min) + " invariant lines with `old(`, found " +
                                      std::to_string(n);
            });
    };
    lcv("e2d3_inc_all",
        "the tutorial's inc_all: both quantified invariants read the entry value of a[k] under `old(...)` (the lowered text shows it), and the ensures follows at i == n",
        [=](Kit& k)
        {
            inc_all(k, 0);
            old_in_invariants(k, 2U);
            vac_fn(k);
        });
    lc("e2d3_inc_all_off_by_one",
       "the first invariant names i + 1 elements (the function requires n >= 1): it does not hold on entry (invariant-entry at the clause)",
       [=](Kit& k)
       {
           Inc info;
           inc_all(k, 1, &info);
           // the clause is split into its range line and the quantifier's line: the quantifier's line (the second) fails on entry
           k.fail_only("invariant-entry", info.first_clause, 2U, 1U);
       });
    lc("e2d3_unchanged_past_range",
       "the second invariant names n + 1 elements: its plain read of a[n] is no place the loop holds (the plain read's framing row, permission, \"which this loop does not hold\"; the entry read's own row, OLDFRAME, follows it with the same condition and is not the one reported)",
       [=](Kit& k)
       {
           Inc info;
           inc_all(k, 2, &info);
           // the plain read's row (the first of the two reads, at entry and at the back edge; the entry read's row follows it with the same condition): the one at entry fails and ends the path
           k.fail_only("permission", info.second->loc, 2U, 0U, "which this loop does not hold");
       });
    // void f(int *a, int n) [a: must_init] requires(owns_range(a, n) && n >= 0 && forall small(a, n)) ensures(owns_range(a, n)) { int i = 0; while (i < n) inv 0 <= i <= n && forall OLDFACT(a, n) { a[i] = 0; i++; } }
    // `mode`: 0 the entry values alone (`old(a[j]) >= 0`: the requires' `small` says it); 1 it names n + 1 elements; 2 a fact that needs no value (`old(a[j]) == old(a[j])`) over elements the loop
    // initializes, with the parameter a must_init: its entry flags are false, the loop's are not
    const auto old_only = [=](Kit& k, int mode, Inc* info = nullptr)
    {
        Function* f {k.fn("f", k.vd, {{"a", PI(k)}, {"n", k.i32}})};
        if (mode == 2)
        {
            f->params[0U].init = InitMarker::MustInit;
        }
        const Expr* req {k.land(RO(k, f), k.ge_c(fx(k, f, 1), k.i32, "0"))};
        if (mode == 1)
        {
            // the `n + 1` of the invariant must not overflow: the case is about the framing alone
            req = k.land(req, k.lt(fx(k, f, 1), N(k, "1000")));
        }
        k.req(f, mode == 2 ? req : k.land(req, small(k, 0, fx(k, f, 0), fx(k, f, 1))));
        k.ens(f, RO(k, f));
        Var* i {k.local(f, "i", k.i32)};
        const Expr* pa {k.pn(f->param_var(0))};
        const Expr* bound {mode == 1 ? k.add(k.pv(f, 1), N(k, "1")) : mode == 2 ? k.v(i) : k.pv(f, 1)};
        const Expr* q {mode == 2 ? old_same(k, 0, pa, bound) : old_nonneg(k, 0, pa, bound)};
        const Clause c1 {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pv(f, 1))))};
        const Clause c2 {k.cl(q)};
        const Stmt* w {pwr(k, f, 0, k.v(i), N(k, "0"))};
        const Stmt* lp {
            k.whl(k.lt(k.v(i), k.pv(f, 1)), {c1, c2}, {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, k.blkc({w, inc(k, i)}))};
        f->body = k.blk({k.decl(i, N(k, "0")), lp});
        k.done(f);
        if (info != nullptr)
        {
            *info = Inc {q, nullptr, c2.loc, c2.loc};
        }
    };
    lcv("e2d3_old_only",
        "an invariant that reads only the entry value of a[j] (old(a[j]) >= 0 for j < n; the requires' `small` states it): the entry read is framed by the requires' range, its flag holds at entry",
        [=](Kit& k)
        {
            old_only(k, 0);
            old_in_invariants(k, 1U);
            vac_fn(k);
        });
    lc("e2d3_old_only_past_range",
       "the entry values of n + 1 elements: a[n] is not owned by the requires, the framing row of the entry read reports it (permission, the OLDFRAME wording)",
       [=](Kit& k)
       {
           Inc info;
           old_only(k, 1, &info);
           // two rows (entry, back edge): the one at entry fails and ends the path
           k.fail_only("permission", info.first->loc, 2U, 0U, "reads the entry value of");
       });
    lc("e2d3_old_entry_flag",
       "the parameter is must_init (its elements are not initialized on entry) and the loop initializes a[0..i): the entry value of a[j] is not defined, so the entry flag row fails although the current flag holds",
       [=](Kit& k)
       {
           Inc info;
           old_only(k, 2, &info);
           // two flag lines (the entry read's twice), each checked at entry and at the back edge: the first line, at the back edge, fails
           k.fail_only("uninitialized", info.first->loc, 4U, 1U, "does not initialize");
       });

    lc("e2d3_unchanged_below_i_fail",
       "a loop invariant that claims a[j] == old(a[j]) for j < i while the loop increments a[j]: it fails at the back edge BECAUSE OF THE ENTRY VALUE alone (read as the current value, a[j] == a[j] would hold: the tautology the wrap prevents)",
       [=](Kit& k)
       {
           Inc info;
           inc_all(k, 3, &info);
           // one iteration writes a[i] = a[i] + 1 and steps i: the clause no longer holds for j == the old i
           k.fail_only("invariant-preserved", info.first_clause, 2U, 1U);
       });
    // void f(int *a, int n, int *b) requires(owns_range(a, n) && n >= 0 && n < 1000 && owns_range(b, 1) && b == a + n) { int i = 0; while (i < n) inv 0 <= i <= n && forall old_same(a, n + 1) { i++; } b = a; }
    // `mode`: 0 the function assigns b after the loop (the loop has no place for the slot a[n]: the entry places do, through b's atom); 1 it does not (the loop has the place)
    const auto old_by_other_atom = [=](Kit& k, int mode)
    {
        Function* f {k.fn("f", k.vd, {{"a", PI(k)}, {"n", k.i32}, {"b", PI(k)}})};
        const Expr* ro {RO(k, f)}; // the atoms are numbered in the order they are built
        const Expr* atom_b {k.b.range_atom(AtomKind::OwnsRange, fx(k, f, 2), N(k, "1"), 1, k.at())};
        const Expr* at_end {k.eq(fx(k, f, 2), k.b.elem_addr(fx(k, f, 0), fx(k, f, 1), k.at()))};
        k.req(f, k.land(k.land(k.land(ro, k.ge_c(fx(k, f, 1), k.i32, "0")), k.lt(fx(k, f, 1), N(k, "1000"))),
                        k.land(atom_b, at_end)));
        Var* i {k.local(f, "i", k.i32)};
        const Expr* pa {k.pn(f->param_var(0))};
        const Expr* q {old_same(k, 0, pa, k.add(k.pv(f, 1), N(k, "1")))};
        const Clause c1 {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pv(f, 1))))};
        const Clause c2 {k.cl(q)};
        const Stmt* lp {
            k.whl(k.lt(k.v(i), k.pv(f, 1)), {c1, c2}, {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, k.blkc({inc(k, i)}))};
        if (mode == 0)
        {
            f->body = k.blk({k.decl(i, N(k, "0")), lp, k.asg(f->param_var(2), k.pn(f->param_var(0)))});
        }
        else
        {
            f->body = k.blk({k.decl(i, N(k, "0")), lp});
        }
        k.done(f);
    };
    lcv("e2d3_old_owned_by_assigned_param_atom",
        "the entry value of a[n] is owned by the requires through b's range atom (b == a + n), and the function assigns b after the loop (the loop has no place for the slot): the entry places include b's atom, so it verifies (audit A4 f15)",
        [=](Kit& k)
        {
            old_by_other_atom(k, 0);
            old_in_invariants(k, 1U);
            vac_fn(k);
        });
    lcv("e2d3_old_owned_by_param_atom",
        "the same without the assignment of b: the loop has the place and the entry places have it too (audit A4 f15n)",
        [=](Kit& k)
        {
            old_by_other_atom(k, 1);
            old_in_invariants(k, 1U);
            vac_fn(k);
        });
    // void f(int *a, int n, int *q) requires(owns_range(a, n) && n >= 0 && n < 1000 && owns(*q) && q == a + n) { int i = 0; while (i < n) inv 0 <= i <= n && forall old_same(a, n + 1) { i++; } }
    lc("e2d3_old_owned_by_cell_atom_false_alarm",
       "the entry value of a[n] is owned by the requires only through a cell atom (owns(*q), q == a + n): the entry places are the range atoms, so the framing row reports it (permission, OLDFRAME wording; a listed false alarm, fail closed: M8)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"a", PI(k)}, {"n", k.i32}, {"q", PI(k)}})};
           const Expr* ro {RO(k, f)}; // the atoms are numbered in the order they are built
           const Expr* atom_q {k.b.atom(AtomKind::Owns, fx(k, f, 2), 1, k.at())};
           const Expr* at_end {k.eq(fx(k, f, 2), k.b.elem_addr(fx(k, f, 0), fx(k, f, 1), k.at()))};
           k.req(f, k.land(k.land(k.land(ro, k.ge_c(fx(k, f, 1), k.i32, "0")), k.lt(fx(k, f, 1), N(k, "1000"))),
                           k.land(atom_q, at_end)));
           Var* i {k.local(f, "i", k.i32)};
           const Expr* pa {k.pn(f->param_var(0))};
           const Expr* q {old_same(k, 0, pa, k.add(k.pv(f, 1), N(k, "1")))};
           const Clause c1 {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pv(f, 1))))};
           const Clause c2 {k.cl(q)};
           const Stmt* lp {
               k.whl(k.lt(k.v(i), k.pv(f, 1)), {c1, c2}, {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, k.blkc({inc(k, i)}))};
           f->body = k.blk({k.decl(i, N(k, "0")), lp});
           k.done(f);
           // two reads (old_same), each checked at entry and at the back edge: the first at entry fails and ends the path
           k.fail_only("permission", q->loc, 4U, 0U, "reads the entry value of");
       });
    // A trusted `int *get_at(int *a, int n)` with `requires(reads_range(a, n) && n >= 0) ensures(reads_range(a, n) && r == a + n && owns(r))` hands over the cell after a range the function owns; the loop's invariant holds it (`owns(*q)`, `q == a + n`), the
    // requires does not own it (audit A4 f12b: the loop's place for the slot is not an entry place; before the fix: Silicon's own well-formedness failure of the invariant's `old(...)`)
    lc("e2d3_old_slot_held_by_loop_only_fail",
       "the loop holds the slot a[n] through a cell a trusted callee handed over, the requires does not own it: the entry read's framing row (permission, OLDFRAME wording) reports it, in place of Silicon's own well-formedness failure of the `old(...)`",
       [=](Kit& k)
       {
           Function* g {k.fn("get_at", PI(k), {{"a", PI(k)}, {"n", k.i32}})};
           k.req(g, k.land(k.b.range_atom(AtomKind::ReadsRange, fx(k, g, 0), fx(k, g, 1), 0, k.at()),
                           k.ge_c(fx(k, g, 1), k.i32, "0")));
           const Expr* back {k.b.range_atom(AtomKind::ReadsRange, fx(k, g, 0), fx(k, g, 1), 0, k.at())};
           k.ens(g, k.land(k.land(back, k.eq(k.R(g), k.b.elem_addr(fx(k, g, 0), fx(k, g, 1), k.at()))),
                           k.b.atom(AtomKind::Owns, k.b.text(k.R(g), "r"), 1, k.at())));
           k.trusted(g);
           Function* f {k.fn("f", k.vd, {{"a", PI(k)}, {"n", k.i32}})};
           k.req(f, k.land(k.land(RO(k, f), k.ge_c(fx(k, f, 1), k.i32, "0")), k.lt(fx(k, f, 1), N(k, "1000"))));
           Var* q {k.local(f, "q", PI(k))};
           Var* i {k.local(f, "i", k.i32)};
           const Expr* pa {k.pn(f->param_var(0))};
           const Expr* qf {old_same(k, 0, pa, k.add(k.pv(f, 1), N(k, "1")))};
           const Expr* held {k.land(k.eq(k.pn(q), k.b.elem_addr(pa, k.pv(f, 1), k.at())),
                                    k.b.atom(AtomKind::Owns, k.pn(q), 0, k.at()))};
           const Clause c1 {k.cl(k.land(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pv(f, 1))), held))};
           const Clause c2 {k.cl(qf)};
           const Stmt* lp {
               k.whl(k.lt(k.v(i), k.pv(f, 1)), {c1, c2}, {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, k.blkc({inc(k, i)}))};
           f->body = k.blk({k.decl(q, k.call(g, {pa, k.pv(f, 1)})), k.decl(i, N(k, "0")), lp});
           k.done(f);
           // two reads (old_same), each checked at entry and at the back edge: the first at entry fails and ends the path
           k.fail_only("permission", qf->loc, 4U, 0U, "reads the entry value of");
       });

    // ---- check_program: every other `old` in an invariant keeps today's message the right shape through anything but an unassigned, address-free parameter with a `requires` range atom has one text naming M8 ----
    // The loop `while (i < n) inv forall <q>(...) { i++; }` of `void f(int *a, int n) [requires]`; `shape` picks the quantifier's body read: 0 old(a[j + 1]) (an offset index), 1 old(n') (a by-value
    // trailing argument, not a read), 2 old(a[j]) over a pointer the function assigns, 3 old(a[j]) over a local pointer, 4 old(a[j]) with no `requires` range atom, 5 old(a[j]) over a pointer
    // parameter whose address is taken
    const auto invariant_old = [=](Kit& k, int shape)
    {
        Function* f {k.fn("f", k.vd, {{"a", PI(k)}, {"n", k.i32}})};
        if (shape == 4)
        {
            k.req(f, k.ge_c(fx(k, f, 1), k.i32, "0"));
        }
        else
        {
            k.req(f, k.land(RO(k, f), k.ge_c(fx(k, f, 1), k.i32, "0")));
            k.ens(f, RO(k, f));
        }
        Var* i {k.local(f, "i", k.i32)};
        Var* q {shape == 3 ? k.local(f, "q", PI(k)) : nullptr};
        const Expr* arg {shape == 3 ? k.pn(q) : k.pn(f->param_var(0))};
        const Expr* quant {nullptr};
        if (shape == 0)
        {
            quant = mkq(k, 0, "old_next", {arg, k.pv(f, 1)}, {PI(k), k.i32},
                        [&](const Expr* j, const std::vector<const Expr*>& x)
                        {
                            return k.lor(k.lnot(in_range(k, j, x[1])),
                                         k.ge_c(k.old(brd(k, x[0], k.add(j, N(k, "1")))), k.i32, "0"));
                        });
        }
        else if (shape == 1)
        {
            quant = mkq(k, 0, "old_n", {arg, k.pv(f, 1)}, {PI(k), k.i32},
                        [&](const Expr* j, const std::vector<const Expr*>& x)
                        {
                            return k.lor(k.lnot(in_range(k, j, x[1])), k.eq(brd(k, x[0], j), k.old(x[1])));
                        });
        }
        else
        {
            quant = old_nonneg(k, 0, arg, k.pv(f, 1));
        }
        const Clause c1 {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pv(f, 1))))};
        const Clause c2 {k.cl(quant)};
        std::vector<const Stmt*> body;
        if (shape == 2)
        {
            body.push_back(k.asg(f->param_var(0), k.b.elem_addr(k.pn(f->param_var(0)), N(k, "1"), k.at())));
        }
        body.push_back(inc(k, i));
        const Stmt* lp {k.whl(k.lt(k.v(i), k.pv(f, 1)), {c1, c2}, {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, k.blkc(body))};
        std::vector<const Stmt*> top;
        if (shape == 3)
        {
            top.push_back(k.decl(q, k.pn(f->param_var(0))));
        }
        top.push_back(k.decl(i, N(k, "0")));
        top.push_back(lp);
        f->body = k.blk(top);
        k.done(f);
        if (shape == 5)
        {
            f->mark_address_taken(f->param_var(0));
        }
    };
    const char* const through_q {"reads the entry value through `q`, which is not a pointer parameter"};
    const char* const through_a {"reads the entry value through `a`, which is not a pointer parameter"};
    const char* const outside {"`old` outside an `ensures`"};
    rc("e2d3_old_offset_index_refused", outside,
       [=](Kit& k)
       {
           invariant_old(k, 0);
       });
    rc("e2d3_old_by_value_argument_refused", outside,
       [=](Kit& k)
       {
           invariant_old(k, 1);
       });
    rc("e2d3_old_assigned_pointer_refused", through_a,
       [=](Kit& k)
       {
           invariant_old(k, 2);
       });
    rc("e2d3_old_address_taken_pointer_refused", through_a,
       [=](Kit& k)
       {
           invariant_old(k, 5);
       });
    rc("e2d3_old_local_pointer_refused", through_q,
       [=](Kit& k)
       {
           invariant_old(k, 3);
       });
    rc("e2d3_old_no_requires_range_refused", through_a,
       [=](Kit& k)
       {
           invariant_old(k, 4);
       });
    // `old` written directly in a loop invariant (not in a quantifier's body) keeps today's message
    rc("e2d3_old_direct_in_invariant_refused", outside,
       [=](Kit& k)
       {
           // void f(int *p, int n) requires(owns_range(p, n) && n >= 1) ensures(owns_range(p, n)) { int i = 0; while (i < n) inv 0 <= i <= n && p[0] == old(p[0]) { i++; } }
           Function* f {k.fn("f", k.vd, {{"p", PI(k)}, {"n", k.i32}})};
           k.req(f, k.land(RO(k, f), k.ge_c(fx(k, f, 1), k.i32, "1")));
           k.ens(f, RO(k, f));
           Var* i {k.local(f, "i", k.i32)};
           const Expr* now {prd(k, f, 0, N(k, "0"))};
           const Expr* was {k.old(prd(k, f, 0, N(k, "0")))};
           const Stmt* lp {
               k.whl(k.lt(k.v(i), k.pv(f, 1)),
                     {k.cl(k.land(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le(k.v(i), k.pv(f, 1))), k.eq(now, was)))},
                     {k.cl(k.sub(k.pv(f, 1), k.v(i)))}, k.blkc({inc(k, i)}))};
           f->body = k.blk({k.decl(i, N(k, "0")), lp});
           k.done(f);
       });
    // The backstop: a program check_program refuses (`old(a[j + 1])` under a binder in an invariant) that reaches lowering anyway must give an internal error, never the plain read (that would make
    // `a[j + 1] == old(a[j + 1])` a tautology)
    ru("e2d3_old_offset_index_backstop", "`old` in a loop invariant other than the entry value of one element",
       [=](Kit& k)
       {
           invariant_old(k, 0);
       });
    // Invariant 2 for Flips X2's bound row (`bl__<n>`, audit A2's issue 3; this file holds it, being session 4's for D3).  The row cannot be made to fail ALONE at any level: a leaf outside the
    // structures the function holds is first a leaf whose ADDRESS is formed out of bounds (`&v[3]`: the `out-of-bounds` row, which ends the path), and `&v[2]` (one past) verifies by design (the member
    // blocks of a slot are the model's for any slot).  So the case fails at the address row (Silicon: one error, at it) and requires the row over `bl__0`, with its `permission` message, to be in the
    // position map and the lowered text to bind the leaf to `bl__0`: the row is emitted, and it is the next row of the path.
    // struct W { int n; int m[2][2]; };  struct HW { struct W *q; };  void g(struct HW h) { }
    // void f(void) { struct W v[2] = {0}; g((struct HW){&v[3]}); }
    lc("e2d3_x2_bound_row_matrix_leaf_past_fail",
       "g((struct HW){&v[3]}) over struct W v[2], W holding a matrix member (a quantified shape): the address is formed out of bounds (fails there), and the leaf's row over the local `bl__0` follows it",
       [=](Kit& k)
       {
           StructType* W {k.strukt("W", {{"n", k.i32}, {"m", e1e2f_wmatrix(k, k.i32)}})};
           StructType* HW {k.strukt("HW", {{"q", k.ptr(k.st(W))}})};
           Function* g {k.fn("g", k.vd, {{"h", k.st(HW)}})};
           g->mark_address_taken(g->param_var(0));
           g->body = k.blkc({});
           k.done(g);
           Function* f {k.fn("f", k.vd)};
           Var* v {f->new_local("v", k.prog.array_of(k.st(W), 2U), k.at())};
           f->mark_address_taken(v);
           v->zero_filled = true;
           const Expr* addr {k.b.elem_addr(k.addr(v), N(k, "3"), k.at())};
           const Expr* leaf {k.b.aggregate(k.st(HW), {addr}, k.at())};
           const Expr* call {k.call(g, {leaf})};
           f->body = k.blkc({k.decl(v, nullptr), k.es(call)});
           k.done(f);
           k.fail("out-of-bounds", addr->loc);
           k.require_map("permission", "passes a pointer, which may point outside the structures this function holds");
           k.text_checks.push_back(
               [=](const std::string& t) -> std::string
               {
                   return t.find("bl__0 := ") != std::string::npos
                              ? std::string {}
                              : "expected the leaf bound to the local `bl__0` in the lowered text";
               });
       });
    ru("e2d3_old_by_value_backstop", "`old` in a loop invariant other than the entry value of one element",
       [=](Kit& k)
       {
           invariant_old(k, 1);
       });
}

} // namespace
