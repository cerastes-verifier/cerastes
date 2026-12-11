// (included by selftest.cpp) M4.5f3 session 3, Part G (record 0074 items 13 (b), 15, 17, 18): ghost locals, ghost assignments and a getter application in a `check` and in ghost code.  Cases `ghost_*`; additions only.
// The lowering cases build the programs of `internal/pending/m4.5f3/s3/il-analyst/g-vir-form.md` (kept in the session's build directory): a ghost local is a Viper local (`var v_g__k: Int` or `Seq[Int]`) written by
// one assignment, a ghost assignment in a loop is a write of the loop (the invariant states it; an automatic `sq_in` invariant keeps a sequence's range), and the rejections pin each rule of `check_program`'s `ghost_statement`.
namespace {

Var* ghost_local(Kit& k, Function* f, const std::string& name, Type t)
{
    return f->new_ghost_local(name, t, k.at());
}
const Stmt* gdecl(Kit& k, const Var* g, const Expr* e)
{
    return k.b.ghost_decl(g, e, k.at());
}
const Stmt* gasg(Kit& k, const Var* g, const Expr* e)
{
    return k.b.ghost_assign(g, e, k.at());
}
// `cerastes_seq_at(s, i)` of int
const Expr* ghost_at(Kit& k, const Expr* s, const char* i)
{
    return k.b.seq_at(s, k.num(k.i32, i), "cerastes_seq_at(s, i)", k.at());
}
// a needle in the emitted text, at least `min` and at most `max` times (the shapes the lint must read: section 7 of the note)
void ghost_has(Kit& k, const std::string& needle, size_t min, size_t max)
{
    pb_has(k, needle, min, max);
}

// `void f(void) { ghost int g = 3; check(g == <claim>); }`
void ghost_int_decl(Kit& k, const char* claim, bool fails)
{
    Function* f {k.fn("f", k.vd)};
    Var* g {ghost_local(k, f, "g", k.i32)};
    const Stmt* c {k.chk(k.eq(k.v(g), k.num(k.i32, claim)))};
    f->body = k.blk({gdecl(k, g, k.num(k.i32, "3")), c});
    k.done(f);
    if (fails)
    {
        k.fail("check", c->loc);
    }
    else
    {
        ghost_has(k, "var v_g__0: Int", 1U, 1U);
        ghost_has(k, "v_g__0 := 3", 1U, 1U);
    }
}

// `ghost int g = 1; g = g + 2; check(g == claim)`
void ghost_int_assign(Kit& k, const char* claim, bool fails)
{
    Function* f {k.fn("f", k.vd)};
    Var* g {ghost_local(k, f, "g", k.i32)};
    const Stmt* c {k.chk(k.eq(k.v(g), k.num(k.i32, claim)))};
    f->body = k.blk({gdecl(k, g, k.num(k.i32, "1")), gasg(k, g, k.add(k.v(g), k.num(k.i32, "2"))), c});
    k.done(f);
    if (fails)
    {
        k.fail("check", c->loc);
    }
}

// `ghost cerastes_seq(int) g = of(1, 2); check(len(g) == 2 && at(g, 1) == <elem>)`
void ghost_seq_decl(Kit& k, const char* elem, bool fails)
{
    Function* f {k.fn("f", k.vd)};
    Var* g {ghost_local(k, f, "g", k.prog.seq_of(k.i32))};
    const Stmt* c {k.chk(k.land(seq_a3_len_is(k, k.v(g), "2"), k.eq(ghost_at(k, k.v(g), "1"), k.num(k.i32, elem))))};
    f->body = k.blk({gdecl(k, g, seq_a3_of(k, k.i32, {"1", "2"})), c});
    k.done(f);
    if (fails)
    {
        k.fail("check", c->loc);
    }
    else
    {
        ghost_has(k, "var v_g__0: Seq[Int]", 1U, 1U);
        ghost_has(k, "v_g__0 := sq_cat(sq_one(1), sq_one(2))", 1U, 1U);
    }
}

// `ghost seq g = empty; g = g ++ [5]; check(len(g) == 1 && at(g, 0) == <elem>)`
void ghost_seq_assign(Kit& k, const char* elem, bool fails)
{
    Function* f {k.fn("f", k.vd)};
    Var* g {ghost_local(k, f, "g", k.prog.seq_of(k.i32))};
    const Stmt* c {k.chk(k.land(seq_a3_len_is(k, k.v(g), "1"), k.eq(ghost_at(k, k.v(g), "0"), k.num(k.i32, elem))))};
    f->body =
        k.blk({gdecl(k, g, seq_a1_empty(k, k.i32)),
               gasg(k, g, k.b.seq_concat(k.v(g), seq_a3_of(k, k.i32, {"5"}), "cerastes_seq_concat(s, t)", k.at())), c});
    k.done(f);
    if (fails)
    {
        k.fail("check", c->loc);
    }
    else
    {
        ghost_has(k, "v_g__0 := sq_cat(v_g__0, sq_one(5))", 1U, 1U);
    }
}

// An integer ghost local assigned in a loop: `i = 0; ghost int g = 0; while (i < 3) { g = 7; i = i + 1 } check(g == after)`.  `mode`: 0 the invariant states `i == 0 ? g == 0 : g == 7` (verifies);
// 1 it does not state g (the check after the loop fails: the loop's havoc); 2 it states `i == 0 ? g == 1 : g == 7` (fails at the entry); 3 it states `i != 0 ? g == 8` (fails at the back edge; the check
// asks `g == 8`, which the invariant gives)
void ghost_int_loop(Kit& k, int mode)
{
    Function* f {k.fn("f", k.vd)};
    Var* i {k.local(f, "i", k.i32)};
    Var* g {ghost_local(k, f, "g", k.i32)};
    const Expr* range {k.land(k.ge(k.v(i), k.num(k.i32, "0")), k.le(k.v(i), k.num(k.i32, "3")))};
    const char* first {mode == 2 ? "1" : "0"};
    const char* later {mode == 3 ? "8" : "7"};
    const Expr* inv {range};
    if (mode != 1)
    {
        inv = k.land(range, k.land(k.implies(k.eq(k.v(i), k.num(k.i32, "0")), k.eq(k.v(g), k.num(k.i32, first))),
                                   k.implies(k.ne(k.v(i), k.num(k.i32, "0")), k.eq(k.v(g), k.num(k.i32, later)))));
    }
    const Clause inv_clause {k.cl(inv)};
    const Stmt* loop {k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {inv_clause}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                            k.blk({gasg(k, g, k.num(k.i32, "7")), k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))};
    const Stmt* c {k.chk(k.eq(k.v(g), k.num(k.i32, mode == 3 ? "8" : "7")))};
    f->body = k.blk({k.decl(i, k.num(k.i32, "0")), gdecl(k, g, k.num(k.i32, "0")), loop, c});
    k.done(f);
    if (mode == 1)
    {
        k.fail("check", c->loc);
    }
    else if (mode == 2)
    {
        k.fail("invariant-entry", inv_clause.loc);
    }
    else if (mode == 3)
    {
        k.fail("invariant-preserved", inv_clause.loc);
    }
    else
    {
        // the automatic range invariant of the ghost integer, like a code local's
        ghost_has(k, "invariant (", 1U, 100U);
    }
}

// A prefix sequence kept by a loop (S60 (d)'s `fill_ones`): `ghost seq g = empty; i = 0; while (i < 3) { g = g ++ [1]; i = i + 1 } check(len(g) == 3)`.  `mode`: 0 the invariant states
// `len(g) == i` (verifies; the automatic `sq_in(g, lo, hi)` is the loop's); 1 it does not (the check after the loop fails)
void ghost_seq_loop(Kit& k, int mode)
{
    Function* f {k.fn("f", k.vd)};
    Var* i {k.local(f, "i", k.i32)};
    Var* g {ghost_local(k, f, "g", k.prog.seq_of(k.i32))};
    const Expr* range {k.land(k.ge(k.v(i), k.num(k.i32, "0")), k.le(k.v(i), k.num(k.i32, "3")))};
    const Expr* inv {mode == 0 ? k.land(range, k.eq(seq_a3_len(k, k.v(g), true), k.cv(k.u64, k.v(i)))) : range};
    const Stmt* loop {k.whl(
        k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(inv)}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
        k.blk({gasg(k, g, k.b.seq_concat(k.v(g), seq_a3_of(k, k.i32, {"1"}), "cerastes_seq_concat(s, t)", k.at())),
               k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))};
    const Stmt* c {k.chk(seq_a3_len_is(k, k.v(g), "3"))};
    f->body = k.blk({k.decl(i, k.num(k.i32, "0")), gdecl(k, g, seq_a1_empty(k, k.i32)), loop, c});
    k.done(f);
    if (mode == 1)
    {
        k.fail("check", c->loc);
    }
    else
    {
        // the shapes of the note's section 7: the local, the assignments, the automatic range invariant and the user's invariant naming the ghost
        ghost_has(k, "var v_g__1: Seq[Int]", 1U, 1U);
        ghost_has(k, "v_g__1 := sq_empty()", 1U, 1U);
        ghost_has(k, "v_g__1 := sq_cat(v_g__1, sq_one(1))", 1U, 1U);
        ghost_has(k, "invariant sq_in(v_g__1, (-2147483648), 2147483647)", 1U, 1U);
        ghost_has(k, "sq_len(v_g__1)", 2U, 20U);
    }
}

// A ghost local declared in a loop body is initialized by every iteration: `while (i < 3) { ghost int h = i; check(h == <claim>); i = i + 1 }`
void ghost_decl_in_loop(Kit& k, bool fails)
{
    Function* f {k.fn("f", k.vd)};
    Var* i {k.local(f, "i", k.i32)};
    Var* h {ghost_local(k, f, "h", k.i32)};
    const Expr* range {k.land(k.ge(k.v(i), k.num(k.i32, "0")), k.le(k.v(i), k.num(k.i32, "3")))};
    const Expr* claim {fails ? k.add(k.v(i), k.num(k.i32, "1")) : k.v(i)};
    const Stmt* c {k.chk(k.eq(k.v(h), claim))};
    f->body = k.blk({k.decl(i, k.num(k.i32, "0")),
                     k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(range)}, {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                           k.blk({gdecl(k, h, k.v(i)), c, k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
    k.done(f);
    if (fails)
    {
        k.fail("check", c->loc);
    }
}

// Two nested loops: the inner assigns `g = 7`; the outer invariant states it (`mode` 0, verifies) or does not (1: the check after the outer loop fails: both loops havoc `g`)
void ghost_nested_loops(Kit& k, int mode)
{
    Function* f {k.fn("f", k.vd)};
    Var* i {k.local(f, "i", k.i32)};
    Var* j {k.local(f, "j", k.i32)};
    Var* g {ghost_local(k, f, "g", k.i32)};
    const auto in_range {[&](const Var* x, const char* hi)
                         {
                             return k.land(k.ge(k.v(x), k.num(k.i32, "0")), k.le(k.v(x), k.num(k.i32, hi)));
                         }};
    const Expr* inner_inv {
        k.land(in_range(j, "2"), k.implies(k.ne(k.v(j), k.num(k.i32, "0")), k.eq(k.v(g), k.num(k.i32, "7"))))};
    const Stmt* inner {k.whl(k.lt(k.v(j), k.num(k.i32, "2")), {k.cl(inner_inv)},
                             {k.cl(k.sub(k.num(k.i32, "2"), k.v(j)))},
                             k.blk({gasg(k, g, k.num(k.i32, "7")), k.asg(j, k.add(k.v(j), k.num(k.i32, "1")))}))};
    const Expr* outer_inv {in_range(i, "3")};
    if (mode == 0)
    {
        outer_inv =
            k.land(outer_inv, k.land(k.implies(k.eq(k.v(i), k.num(k.i32, "0")), k.eq(k.v(g), k.num(k.i32, "0"))),
                                     k.implies(k.ne(k.v(i), k.num(k.i32, "0")), k.eq(k.v(g), k.num(k.i32, "7")))));
    }
    const Stmt* outer {k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {k.cl(outer_inv)},
                             {k.cl(k.sub(k.num(k.i32, "3"), k.v(i)))},
                             k.blk({k.asg(j, k.num(k.i32, "0")), inner, k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))};
    const Stmt* c {k.chk(k.eq(k.v(g), k.num(k.i32, "7")))};
    f->body =
        k.blk({k.decl(i, k.num(k.i32, "0")), k.decl(j, k.num(k.i32, "0")), gdecl(k, g, k.num(k.i32, "0")), outer, c});
    k.done(f);
    if (mode == 1)
    {
        k.fail("check", c->loc);
    }
}

// The rows of the expression are the statement's: `ghost int g = at(of(1, 2), <idx>)` (an `out-of-bounds` row at the operation when `idx` is 2) and a `conversion` row of an initializer
void ghost_rows(Kit& k, int mode)
{
    Function* f {k.fn("f", k.vd)};
    if (mode <= 1)
    {
        Var* g {ghost_local(k, f, "g", k.i32)};
        const Expr* at {ghost_at(k, seq_a3_of(k, k.i32, {"1", "2"}), mode == 0 ? "1" : "2")};
        f->body = k.blk({gdecl(k, g, at)});
        k.done(f);
        if (mode == 1)
        {
            k.fail("out-of-bounds", at->loc);
        }
        return;
    }
    Var* g {ghost_local(k, f, "g", k.i8)};
    const Expr* conv {k.cv(k.i8, k.num(k.i32, mode == 2 ? "100" : "300"))};
    f->body = k.blk({gdecl(k, g, conv)});
    k.done(f);
    if (mode == 3)
    {
        k.fail("conversion", conv->loc);
    }
}

// Item 17 (a getter in a `check` and in ghost code): `f(n)` over `requires nodes(n)`, `ensures nodes(n)`; `lose`: an `unfold nodes(n)` first (and a `fold` last), so that the instance is not held where the getter is applied.
// `mode` 0: `ghost seq g = node_values(n); check(g == node_values(n))`; 1: a getter in a plain `check`
void ghost_getter(Kit& k, int mode, bool lose)
{
    const SeqListKit l {seqb_list_make(k)};
    list_main(k);
    Function* f {k.fn("f", k.vd, {{"n", l.SP}})};
    k.req(f, pred_inst(k, l.nodes, k.F(f, 0)));
    k.ens(f, pred_inst(k, l.nodes, k.F(f, 0)));
    const auto app {[&]()
                    {
                        return k.b.apply(l.values, {k.pn(f->param_var(0))}, "node_values(n)", k.at());
                    }};
    std::vector<const Stmt*> st;
    if (lose)
    {
        // the instance is unfolded: not held where the getter is applied, folded again before the end
        st.push_back(k.b.unfold_stmt(pred_inst(k, l.nodes, k.pn(f->param_var(0))), k.at()));
    }
    const Expr* held_app {app()};
    if (mode == 0)
    {
        Var* g {ghost_local(k, f, "g", l.seq)};
        st.push_back(gdecl(k, g, held_app));
        st.push_back(k.chk(k.b.seq_eq(k.v(g), lose ? k.v(g) : app(), "s == t", k.at())));
    }
    else
    {
        st.push_back(k.chk(k.ge(seq_a3_len(k, held_app, true), k.num(k.u64, "0"))));
    }
    if (lose)
    {
        st.push_back(k.b.fold_stmt(pred_inst(k, l.nodes, k.pn(f->param_var(0))), k.at()));
    }
    f->body = k.blk(st);
    k.done(f);
    if (lose)
    {
        k.fail("permission", held_app->loc);
    }
    else
    {
        ghost_has(k, "assert perm(", 1U, 20U);
    }
}

void define_ghost_cases()
{
    // ---- lowering and verdicts ----
    lc("ghost_int_decl",
       "`ghost int g = 3; check(g == 3)`: a ghost integer is a Viper local, written by one assignment",
       [](Kit& k)
       {
           ghost_int_decl(k, "3", false);
       });
    lc("ghost_int_decl_wrong_fails", "`check(g == 4)` fails at the check",
       [](Kit& k)
       {
           ghost_int_decl(k, "4", true);
       });
    lc("ghost_int_assign", "`ghost int g = 1; g = g + 2; check(g == 3)`",
       [](Kit& k)
       {
           ghost_int_assign(k, "3", false);
       });
    lc("ghost_int_assign_wrong_fails", "the same with `check(g == 1)`: the assignment took effect, the check fails",
       [](Kit& k)
       {
           ghost_int_assign(k, "1", true);
       });
    lc("ghost_seq_decl",
       "`ghost cerastes_seq(int) g = of(1, 2)`: a `Seq[Int]` local, length and element read by a check",
       [](Kit& k)
       {
           ghost_seq_decl(k, "2", false);
       });
    lc("ghost_seq_decl_wrong_fails", "the element claimed is 3: the check fails",
       [](Kit& k)
       {
           ghost_seq_decl(k, "3", true);
       });
    lc("ghost_seq_assign", "`g = empty; g = g ++ [5]`: the assignment reads the old value",
       [](Kit& k)
       {
           ghost_seq_assign(k, "5", false);
       });
    lc("ghost_seq_assign_wrong_fails", "the element claimed is 6: the check fails",
       [](Kit& k)
       {
           ghost_seq_assign(k, "6", true);
       });
    lc("ghost_int_loop",
       "a ghost integer assigned in a loop and stated by the invariant (`i == 0 ? g == 0 : g == 7`): a write of the loop, havocked at its head, verifies",
       [](Kit& k)
       {
           ghost_int_loop(k, 0);
       });
    lc("ghost_int_loop_invariant_omitted_fails",
       "the invariant does not state `g`: the loop havocs it and the check after the loop fails",
       [](Kit& k)
       {
           ghost_int_loop(k, 1);
       });
    lc("ghost_int_loop_invariant_false_at_entry_fails",
       "the invariant says `g == 1` at i == 0 and `g` is 0: fails at the entry",
       [](Kit& k)
       {
           ghost_int_loop(k, 2);
       });
    lc("ghost_int_loop_invariant_not_preserved_fails",
       "the invariant says `g == 8` after an iteration and the body writes 7: fails at the back edge",
       [](Kit& k)
       {
           ghost_int_loop(k, 3);
       });
    lc("ghost_seq_loop",
       "a prefix sequence kept by a loop (S60 (d)): `len(g) == i` in the invariant, the automatic `sq_in` invariant, the check after the loop",
       [](Kit& k)
       {
           ghost_seq_loop(k, 0);
       });
    lc("ghost_seq_loop_invariant_omitted_fails",
       "the invariant does not state the length: the check `len(g) == 3` after the loop fails",
       [](Kit& k)
       {
           ghost_seq_loop(k, 1);
       });
    lc("ghost_decl_in_loop",
       "a ghost local declared in the loop body: initialized by every iteration, no automatic invariant, read by a check in the same iteration",
       [](Kit& k)
       {
           ghost_decl_in_loop(k, false);
       });
    lc("ghost_decl_in_loop_wrong_fails", "the claim `h == i + 1` fails",
       [](Kit& k)
       {
           ghost_decl_in_loop(k, true);
       });
    lc("ghost_nested_loops",
       "an inner loop's ghost assignment is a write of the outer loop too: both invariants state it, verifies",
       [](Kit& k)
       {
           ghost_nested_loops(k, 0);
       });
    lc("ghost_nested_loops_outer_invariant_omitted_fails",
       "the outer invariant does not state `g`: the check after the outer loop fails",
       [](Kit& k)
       {
           ghost_nested_loops(k, 1);
       });
    lc("ghost_rows_at_in_range", "`ghost int g = at(of(1, 2), 1)`: the row of `_at` holds",
       [](Kit& k)
       {
           ghost_rows(k, 0);
       });
    lc("ghost_rows_at_out_of_range_fails",
       "`ghost int g = at(of(1, 2), 2)`: the `out-of-bounds` row at the operation fails (the ghost statement has no row of its own)",
       [](Kit& k)
       {
           ghost_rows(k, 1);
       });
    lc("ghost_rows_conversion_holds", "`ghost signed char g = (signed char)100`: the `conversion` row holds",
       [](Kit& k)
       {
           ghost_rows(k, 2);
       });
    lc("ghost_rows_conversion_fails", "`ghost signed char g = (signed char)300`: the `conversion` row fails",
       [](Kit& k)
       {
           ghost_rows(k, 3);
       });
    lc("ghost_getter_in_ghost_initializer",
       "item 17: `ghost seq g = node_values(n); check(g == node_values(n))` over `requires nodes(n)`: the held row holds, the application is the bare getter",
       [](Kit& k)
       {
           ghost_getter(k, 0, false);
       });
    lc("ghost_getter_in_ghost_initializer_not_held_fails",
       "the instance was consumed by a call: the held row `perm(nodes(n)) > none` fails at the application (a `permission` row, the one error)",
       [](Kit& k)
       {
           ghost_getter(k, 0, true);
       });
    lc("ghost_getter_in_check", "item 17: a getter in a plain `check` over a held instance verifies",
       [](Kit& k)
       {
           ghost_getter(k, 1, false);
       });
    lc("ghost_getter_in_check_not_held_fails",
       "the same after the instance is consumed: the held row fails at the application",
       [](Kit& k)
       {
           ghost_getter(k, 1, true);
       });

    // ---- check_program: the rules of `ghost_statement` and of the reads ----
    // `f` with one ghost local declared in an `if`'s branch directly (not in a block), declared plainly, assigned by code, read by code, ...
    const auto prog_f {[](Kit& k, std::function<std::vector<const Stmt*>(Kit&, Function*, Var*)> body, Type t)
                       {
                           Function* f {k.fn("f", k.i32)};
                           Var* g {ghost_local(k, f, "g", t)};
                           std::vector<const Stmt*> st {body(k, f, g)};
                           f->body = k.blk(st);
                           k.done(f);
                       }};
    rc("ghost_rej_decl_not_in_a_block", "a ghost statement that is not directly in a block",
       [=](Kit& k)
       {
           prog_f(
               k,
               [](Kit& k2, Function*, Var* g)
               {
                   return std::vector<const Stmt*> {k2.iff(k2.yes(), gdecl(k2, g, k2.num(k2.i32, "1"))),
                                                    k2.ret(k2.num(k2.i32, "0"))};
               },
               k.i32);
       });
    rc("ghost_rej_assign_not_in_a_block", "a ghost statement that is not directly in a block",
       [=](Kit& k)
       {
           prog_f(
               k,
               [](Kit& k2, Function*, Var* g)
               {
                   return std::vector<const Stmt*> {gdecl(k2, g, k2.num(k2.i32, "1")),
                                                    k2.iff(k2.yes(), gasg(k2, g, k2.num(k2.i32, "2"))),
                                                    k2.ret(k2.num(k2.i32, "0"))};
               },
               k.i32);
       });
    rc("ghost_rej_decl_of_a_plain_local", "which is no ghost local",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* x {k.local(f, "x", k.i32)};
           f->body = k.blk({gdecl(k, x, k.num(k.i32, "1"))});
           k.done(f);
       });
    rc("ghost_rej_code_decl_of_a_ghost", "a code declaration of the ghost local",
       [=](Kit& k)
       {
           prog_f(
               k,
               [](Kit& k2, Function*, Var* g)
               {
                   return std::vector<const Stmt*> {k2.decl(g, k2.num(k2.i32, "1")), k2.ret(k2.num(k2.i32, "0"))};
               },
               k.i32);
       });
    rc("ghost_rej_code_assign_to_a_ghost", "a code assignment to the ghost local",
       [=](Kit& k)
       {
           prog_f(
               k,
               [](Kit& k2, Function*, Var* g)
               {
                   return std::vector<const Stmt*> {gdecl(k2, g, k2.num(k2.i32, "1")), k2.asg(g, k2.num(k2.i32, "2")),
                                                    k2.ret(k2.num(k2.i32, "0"))};
               },
               k.i32);
       });
    rc("ghost_rej_read_by_a_return", "named by code",
       [=](Kit& k)
       {
           prog_f(
               k,
               [](Kit& k2, Function*, Var* g)
               {
                   return std::vector<const Stmt*> {gdecl(k2, g, k2.num(k2.i32, "1")), k2.ret(k2.v(g))};
               },
               k.i32);
       });
    rc("ghost_rej_read_by_an_if_condition", "named by code",
       [=](Kit& k)
       {
           prog_f(
               k,
               [](Kit& k2, Function*, Var* g)
               {
                   return std::vector<const Stmt*> {gdecl(k2, g, k2.num(k2.i32, "1")),
                                                    k2.iff(k2.tb(k2.v(g)), k2.blk({})), k2.ret(k2.num(k2.i32, "0"))};
               },
               k.i32);
       });
    rc("ghost_rej_read_by_a_loop_condition", "named by code",
       [=](Kit& k)
       {
           prog_f(
               k,
               [](Kit& k2, Function*, Var* g)
               {
                   return std::vector<const Stmt*> {gdecl(k2, g, k2.num(k2.i32, "1")),
                                                    k2.whl(k2.lt(k2.v(g), k2.num(k2.i32, "3")), {},
                                                           {k2.cl(k2.sub(k2.num(k2.i32, "3"), k2.v(g)))}, k2.blk({})),
                                                    k2.ret(k2.num(k2.i32, "0"))};
               },
               k.i32);
       });
    rc("ghost_rej_read_by_a_measure", "named by code",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* i {k.local(f, "i", k.i32)};
           Var* g {ghost_local(k, f, "g", k.i32)};
           f->body = k.blk({k.decl(i, k.num(k.i32, "0")), gdecl(k, g, k.num(k.i32, "3")),
                            k.whl(k.lt(k.v(i), k.num(k.i32, "3")), {}, {k.cl(k.sub(k.v(g), k.v(i)))},
                                  k.blk({k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))}))});
           k.done(f);
       });
    rc("ghost_rej_read_by_an_assert", "named by code",
       [=](Kit& k)
       {
           prog_f(
               k,
               [](Kit& k2, Function*, Var* g)
               {
                   return std::vector<const Stmt*> {gdecl(k2, g, k2.num(k2.i32, "1")),
                                                    k2.asrt(k2.eq(k2.v(g), k2.num(k2.i32, "1"))),
                                                    k2.ret(k2.num(k2.i32, "0"))};
               },
               k.i32);
       });
    rc("ghost_rej_read_by_a_code_local_initializer", "named by code",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* g {ghost_local(k, f, "g", k.i32)};
           Var* x {k.local(f, "x", k.i32)};
           f->body = k.blk({gdecl(k, g, k.num(k.i32, "1")), k.decl(x, k.v(g))});
           k.done(f);
       });
    rc("ghost_rej_bool_ghost", "that no ghost local has",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* g {ghost_local(k, f, "g", k.bl)};
           f->body = k.blk({gdecl(k, g, k.yes())});
           k.done(f);
       });
    rc("ghost_rej_pointer_ghost", "that no ghost local has",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* g {ghost_local(k, f, "g", k.ptr(k.i32))};
           f->body = k.blk({gdecl(k, g, k.nul(k.ptr(k.i32)))});
           k.done(f);
       });
    rc("ghost_rej_enum_ghost", "that no ghost local has",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Type e {k.en("E", 32, true, "0", "2")};
           Var* g {ghost_local(k, f, "g", e)};
           f->body = k.blk({gdecl(k, g, k.num(e, "1"))});
           k.done(f);
       });
    rc("ghost_rej_address_taken_ghost", "that no ghost local has",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* g {ghost_local(k, f, "g", k.i32)};
           f->mark_address_taken(g);
           f->body = k.blk({gdecl(k, g, k.num(k.i32, "1"))});
           k.done(f);
       });
    rc("ghost_rej_value_of_another_type", "the value of the ghost local",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* g {ghost_local(k, f, "g", k.i32)};
           f->body = k.blk({gdecl(k, g, k.num(k.i64, "1"))});
           k.done(f);
       });
    rc("ghost_rej_assign_before_its_declaration", "which is not declared here",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* g {ghost_local(k, f, "g", k.i32)};
           f->body = k.blk({gasg(k, g, k.num(k.i32, "1")), gdecl(k, g, k.num(k.i32, "1"))});
           k.done(f);
       });
    rc("ghost_rej_declared_twice", "is declared twice",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* g {ghost_local(k, f, "g", k.i32)};
           f->body = k.blk({gdecl(k, g, k.num(k.i32, "1")), gdecl(k, g, k.num(k.i32, "2"))});
           k.done(f);
       });
    rc("ghost_rej_address_of_a_ghost", "other than a read of the ghost local",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* g {ghost_local(k, f, "g", k.i32)};
           Var* p {k.local(f, "p", k.ptr(k.i32))};
           f->body = k.blk({gdecl(k, g, k.num(k.i32, "1")), k.decl(p, k.b.addr_of(g, k.at()))});
           k.done(f);
       });
    rc("ghost_rej_assignment_expression_to_a_ghost", "other than a read of the ghost local",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* g {ghost_local(k, f, "g", k.i32)};
           Var* x {k.local(f, "x", k.i32)};
           f->body = k.blk({gdecl(k, g, k.num(k.i32, "1")), k.decl(x, k.asgE(g, k.num(k.i32, "2")))});
           k.done(f);
       });
    rc("ghost_rej_call_in_the_initializer", "a call in a loop condition or in a `check`",
       [=](Kit& k)
       {
           Function* h {k.fn("h", k.i32)};
           h->body = k.blk({k.ret(k.num(k.i32, "1"))});
           k.done(h);
           Function* f {k.fn("f", k.vd)};
           Var* g {ghost_local(k, f, "g", k.i32)};
           f->body = k.blk({gdecl(k, g, k.call(h, {}))});
           k.done(f);
       });
    rc("ghost_rej_side_effect_in_the_initializer", "a side effect",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* g {ghost_local(k, f, "g", k.i32)};
           Var* x {k.local(f, "x", k.i32)};
           f->body = k.blk({k.decl(x, k.num(k.i32, "0")), gdecl(k, g, k.incE(x))});
           k.done(f);
       });
    rc("ghost_rej_goto_past_a_ghost_declaration", "skips a declaration to reach",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* g {ghost_local(k, f, "g", k.i32)};
           const int id {k.jid()};
           f->body = k.blk({k.go(id), gdecl(k, g, k.num(k.i32, "1")), k.lab(id)});
           k.done(f);
       });
    rc("ghost_rej_case_label_after_a_ghost_declaration",
       "a declaration in the body of a switch that this case label jumps over",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"x", k.i32}})};
           Var* g {ghost_local(k, f, "g", k.i32)};
           const int id {k.jid()};
           f->body = k.blk({k.sw(
               k.pv(f, 0),
               k.blk({k.cs(k.num(k.i32, "1")), gdecl(k, g, k.num(k.i32, "1")), k.cs(k.num(k.i32, "2")), k.brk(id)}),
               id)});
           k.done(f);
       });
    rc("ghost_rej_ghost_declaration_before_the_first_case", "a statement before the first case label",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"x", k.i32}})};
           Var* g {ghost_local(k, f, "g", k.i32)};
           const int id {k.jid()};
           f->body = k.blk(
               {k.sw(k.pv(f, 0), k.blk({gdecl(k, g, k.num(k.i32, "1")), k.cs(k.num(k.i32, "1")), k.brk(id)}), id)});
           k.done(f);
       });
    rc("ghost_rej_real_sequence_local", "is not a bool or an integer",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* s {k.local(f, "s", k.prog.seq_of(k.i32))};
           f->body = k.blk({k.decl(s, seq_a1_empty(k, k.i32))});
           k.done(f);
       });
    rc("ghost_rej_sequence_read_by_code", "named by code",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* g {ghost_local(k, f, "g", k.prog.seq_of(k.i32))};
           f->body = k.blk({gdecl(k, g, seq_a1_empty(k, k.i32)), k.es(k.v(g))});
           k.done(f);
       });
    // lowering's backstop: a ghost statement over a variable that is no ghost local reaches it only past check_program
    ru("ghost_raw_assign_to_a_plain_local", "a ghost statement that check_program refuses reached lowering",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* x {k.local(f, "x", k.i32)};
           f->body = k.blk({k.decl(x, k.num(k.i32, "0")), k.b.ghost_assign(x, k.num(k.i32, "1"), k.at())});
           k.done(f);
       });
}

} // namespace
