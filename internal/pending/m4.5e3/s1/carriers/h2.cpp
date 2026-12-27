// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// cerastes-vir-selftest <dir>: the self-test of VIR, its lowering and the Viper emitter, before any C/C++ front
// end is involved (internal/encoding.md).
//
//  * Every LOWERING case builds a VIR program by hand, checks and lowers it, emits `<dir>/<name>.vpr` and
//    `<dir>/<name>.vpr.map`, and writes at the top of the .vpr the `// expect:` header the harness understands
//    (`verified`, or one `error <category> @ L<n>` per check that must fail).  `python3 scripts/run_tests.py
//    <dir>` then runs Silicon on all of them.  The expected failures are named in terms of the VIR program (a
//    category and the source line of the node) and translated to Viper lines through the position map, so a
//    case also tests the map.
//  * Every REJECTION case builds an ill-typed program and requires check_program to fail with a given reason.
//    These are checked in-process (exit status 1 on a mismatch).
//
// Each lowering rule has at least one case that must verify and one that must fail (invariant 2).
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <stdexcept>
#include <iostream>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

#include "check.h"
#include "emit.h"
#include "prelude.h"
#include "lower.h"
#include "vir.h"

namespace {

using namespace cerastes::vir;

struct Expect
{
    std::string category; // the position-map category (a driver category, or "internal")
    int line {0};         // the source line of the node (SrcLoc::line)
    size_t count {1U};    // how many emitted checks must match (and must fail)
    std::string viper_id; // restrict to one Viper error id ("" = any)
    std::string msg;      // restrict to checks whose message contains this ("" = any)
    int note_line {-1};   // when >= 0, the map entry must carry a note at this source line
    int only_hit {-1};    // when >= 0: of the `count` matching checks (in Viper line order) only this one must fail
    // How many errors Silicon reports for each failing check: a check that asserts a conjunction whose conjuncts all fail is reported once per
    // failed conjunct, at the one line (the harness matches the multiset of (category, line)); 1 for a check that is one assertion.
    size_t repeat {1U};
};

// A kit for building programs: every node gets a fresh source line, so an expectation can name a node.
class Kit
{
public:
    Program prog;
    Builder b {prog};
    Type bl {Type::bool_type()};
    Type i8 {Type::integer(prog.int_type("signed char", 8, true))};
    Type u8 {Type::integer(prog.int_type("unsigned char", 8, false))};
    Type i16 {Type::integer(prog.int_type("short", 16, true))};
    Type u16 {Type::integer(prog.int_type("unsigned short", 16, false))};
    Type i32 {Type::integer(prog.int_type("int", 32, true))};
    Type u32 {Type::integer(prog.int_type("unsigned int", 32, false))};
    Type i64 {Type::integer(prog.int_type("long", 64, true))};
    Type u64 {Type::integer(prog.int_type("unsigned long", 64, false))};
    Type i128 {Type::integer(prog.int_type("__int128", 128, true))};
    Type u128 {Type::integer(prog.int_type("unsigned __int128", 128, false))};
    Type vd {Type::void_type()};
    // An enumeration type (decision 0018): `bits`/`is_signed` are the underlying (C++) or compatible (C) type's, [lo, hi] the
    // value range.  Every call makes a distinct type.
    Type en(const std::string& name, int bits, bool is_signed, const std::string& lo, const std::string& hi,
            bool scoped = false)
    {
        return Type::integer(prog.enum_type(name, bits, is_signed, scoped, lo, hi));
    }
    std::vector<Expect> expects;
    // The Silicon reason an expectation line names when the row's id does not give it (a call's precondition that lacks a permission is `insufficient.permission`, not `assertion.false`): (category, source line) -> reason
    std::map<std::pair<std::string, int>, std::string> reasons;
    // Position-map rows that must exist without failing (category, message substring): for the checks that cannot be made
    // to fail from VIR (an internal backstop).
    std::vector<std::pair<std::string, std::string>> map_requires;
    std::vector<std::string> map_forbids; // no position-map message may contain any of these
    std::vector<std::pair<std::string, int>>
        map_notes; // every position-map message that contains the first has a note at the line of the second, and one does
    // How many position-map rows of a category sit at a line (decision 0021: whether an explicit check was written), without failing.
    struct RowCount
    {
        std::string category;
        int line;
        size_t count;
    };
    std::vector<RowCount> row_counts;
    LowerOptions lower_options;
    // Checks on the emitted Viper of a lowering case: each returns the problem, or "" (decision 0064 item 6, audit round 1 issue 8: the scope exits give up what the allocation gave)
    std::vector<std::function<std::string(const std::string&)>> text_checks;
    // A rejection case's change of the program after its give-backs were placed (record 0077: `check_program` compares them with what `place_give_backs` computes)
    std::function<void()> after_place;
    // A vacuity twin (record 0060 Part C): the builders of the range-call cases end their caller with `check(false)` and record its position here
    bool vac_tail {false};
    SrcLoc vac_loc;

    SrcLoc at()
    {
        return SrcLoc {"t.c", ++line_, 3};
    }

    void fail(const std::string& category, const SrcLoc& l, size_t count = 1U, const std::string& id = "",
              const std::string& msg = "")
    {
        expects.push_back(Expect {category, l.line, count, id, msg});
    }

    // One check at the node fails, and Silicon's reason for it is `reason` (the row's id does not give it: a call's precondition that lacks a permission).
    void fail_reason(const std::string& category, const SrcLoc& l, const std::string& reason)
    {
        fail(category, l);
        reasons[{category, l.line}] = reason;
    }

    // `count` checks match; only the `index`-th (Viper line order) must fail (the others sit on paths a contract makes vacuous).
    void fail_only(const std::string& category, const SrcLoc& l, size_t count, size_t index,
                   const std::string& msg = "")
    {
        Expect e {category, l.line, count, "", msg, -1};
        e.only_hit = static_cast<int>(index);
        expects.push_back(e);
    }

    // The failing check is a conjunction (`a && b`) whose `times` conjuncts all fail for the program: Silicon reports one error for each, at the check's line.
    void fail_each_conjunct(const std::string& category, const SrcLoc& l, size_t times)
    {
        Expect e {category, l.line, 1U, "", "", -1};
        e.repeat = times;
        expects.push_back(e);
    }

    // The same, and the entry's note (the position of the obligation inside a report_at node) must be at `note_line`.
    void fail_with_note(const std::string& category, const SrcLoc& l, int note_line)
    {
        expects.push_back(Expect {category, l.line, 1U, "", "", note_line});
    }

    struct P
    {
        std::string name;
        Type type;
    };
    Function* fn(const std::string& name, Type ret, const std::vector<P>& params = {})
    {
        Function* f {prog.add_function(name, ret, at(), SrcLoc {})};
        for (const P& p : params)
        {
            f->add_param(p.name, p.type, at());
        }
        return f;
    }
    // Fill the closing-brace position; call after the body is built.
    void done(Function* f)
    {
        f->end_loc = at();
    }

    // ---- expressions (each with a fresh line) ----
    const Expr* num(Type t, const std::string& v)
    {
        return b.int_const(t, v, at());
    }
    const Expr* yes()
    {
        return b.bool_const(true, at());
    }
    const Expr* no()
    {
        return b.bool_const(false, at());
    }
    const Expr* v(const Var* x)
    {
        return b.local(x, at());
    }
    const Expr* pv(Function* f, int k)
    {
        return v(f->param_var(k));
    } // a parameter's local copy
    const Expr* F(Function* f, int k)
    {
        return b.formal(*f, k, at());
    }
    const Expr* R(Function* f)
    {
        return b.result(*f, at());
    }
    const Expr* old(const Expr* e)
    {
        return b.old(e, at());
    }
    const Expr* neg(const Expr* a)
    {
        return b.unary(UnaryOp::Neg, a, at());
    }
    const Expr* lnot(const Expr* a)
    {
        return b.unary(UnaryOp::Not, a, at());
    }
    const Expr* bin(BinaryOp op, const Expr* a, const Expr* c)
    {
        return b.binary(op, a, c, at());
    }
    const Expr* add(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::Add, a, c);
    }
    const Expr* sub(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::Sub, a, c);
    }
    const Expr* mul(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::Mul, a, c);
    }
    const Expr* div(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::Div, a, c);
    }
    const Expr* rem(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::Rem, a, c);
    }
    const Expr* shl(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::Shl, a, c);
    }
    const Expr* shr(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::Shr, a, c);
    }
    // Bitwise operators (decision 0023): operands of one integer type, the result of that type.
    const Expr* band(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::BitAnd, a, c);
    }
    const Expr* bor(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::BitOr, a, c);
    }
    const Expr* bxor(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::BitXor, a, c);
    }
    const Expr* bnot(const Expr* a)
    {
        return b.unary(UnaryOp::BitNot, a, at());
    }
    const Expr* lt(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::Lt, a, c);
    }
    const Expr* le(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::Le, a, c);
    }
    const Expr* gt(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::Gt, a, c);
    }
    const Expr* ge(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::Ge, a, c);
    }
    const Expr* eq(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::Eq, a, c);
    }
    const Expr* ne(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::Ne, a, c);
    }
    const Expr* land(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::LAnd, a, c);
    }
    const Expr* lor(const Expr* a, const Expr* c)
    {
        return bin(BinaryOp::LOr, a, c);
    }
    const Expr* cond(const Expr* c, const Expr* a, const Expr* e)
    {
        return b.cond(c, a, e, at());
    }
    const Expr* cv(Type t, const Expr* a)
    {
        return b.convert(t, a, false, at());
    }
    const Expr* tb(const Expr* a)
    {
        return b.to_bool(a, at());
    }
    const Expr* bi(Type t, const Expr* a)
    {
        return b.bool_to_int(t, a, at());
    }
    const Expr* call(const Function* f, std::vector<const Expr*> args)
    {
        return b.call(f, std::move(args), at());
    }
    const Expr* implies(const Expr* a, const Expr* c)
    {
        return lor(lnot(a), c);
    }
    // A comparison with a constant.
    const Expr* ge_c(const Expr* a, Type t, const std::string& k)
    {
        return ge(a, num(t, k));
    }
    const Expr* le_c(const Expr* a, Type t, const std::string& k)
    {
        return le(a, num(t, k));
    }
    const Expr* eq_c(const Expr* a, Type t, const std::string& k)
    {
        return eq(a, num(t, k));
    }
    const Expr* range(const Expr* a, Type t, const std::string& lo, const std::string& hi)
    {
        return land(ge_c(a, t, lo), le_c(a, t, hi));
    }

    // ---- statements ----
    const Stmt* decl(const Var* x, const Expr* e)
    {
        return b.decl(x, e, at());
    }
    const Stmt* asg(const Var* x, const Expr* e)
    {
        return b.assign(x, e, at());
    }
    const Stmt* es(const Expr* e)
    {
        return b.expr_stmt(e, at());
    }
    const Stmt* ret(const Expr* e)
    {
        return b.return_stmt(e, at());
    }
    const Stmt* chk(const Expr* e)
    {
        return b.check(e, at());
    }
    const Stmt* blk(std::vector<const Stmt*> s)
    {
        return b.block(std::move(s), at());
    }
    const Stmt* iff(const Expr* c, const Stmt* t, const Stmt* e = nullptr)
    {
        return b.if_stmt(c, t, e, at());
    }
    // A loop with its invariants and its termination measure (decision 0013): the measure is required by check_program.
    const Stmt* whl(const Expr* c, std::vector<Clause> inv, std::vector<Clause> measure, const Stmt* body)
    {
        return b.while_stmt(c, std::move(inv), std::move(measure), body, at());
    }
    void require_map(const std::string& category, const std::string& msg)
    {
        map_requires.emplace_back(category, msg);
    }
    void require_note(const std::string& msg, int line)
    {
        map_notes.emplace_back(msg, line);
    }
    void forbid_map(const std::string& msg)
    {
        map_forbids.push_back(msg);
    }
    void rows(const std::string& category, const SrcLoc& l, size_t n)
    {
        row_counts.push_back(RowCount {category, l.line, n});
    }

    // Effects used as values (decision 0020).  `x++` is incE(x), `++x` incE(x, false), `x--` decE(x), `x op= rhs` cmpE(x, op, rhs).
    const Expr* asgE(const Var* x, const Expr* value)
    {
        return b.assign_expr(x, value, at());
    }
    const Expr* cmpE(const Var* x, BinaryOp op, const Expr* rhs)
    {
        return b.compound_assign_expr(x, op, rhs, at());
    }
    const Expr* incE(const Var* x, bool post = true)
    {
        return b.inc_dec_expr(x, true, post, at());
    }
    const Expr* decE(const Var* x, bool post = true)
    {
        return b.inc_dec_expr(x, false, post, at());
    }
    const Expr* comma(const Expr* a, const Expr* c)
    {
        return b.comma(a, c, at());
    }
    const Stmt* incS(const Var* x)
    {
        return b.inc_dec(x, true, at());
    }
    const Stmt* decS(const Var* x)
    {
        return b.inc_dec(x, false, at());
    }

    // Control flow (decision 0014).  A loop in any form; `id` is from jid().
    int jid()
    {
        return b.jump_id();
    }
    const Stmt* loop(const Expr* c, std::vector<Clause> inv, std::vector<Clause> measure, const Stmt* body,
                     const Stmt* step, LoopForm form, int id)
    {
        return b.loop(c, std::move(inv), std::move(measure), body, step, form, id, at());
    }
    const Stmt* sw(const Expr* scrutinee, const Stmt* body, int id)
    {
        return b.switch_stmt(scrutinee, body, id, at());
    }
    // `case value:`; `folded` is the front end's value (decision 0017 item 5).  Empty: a bare Const folds to itself; any other
    // value folds to "0" (the cases that give a non-constant value test the rejections of other rules).
    const Stmt* cs(const Expr* value, const std::string& folded = "")
    {
        std::string f {folded};
        if (f.empty())
        {
            f = value->kind == Expr::Kind::Const ? value->value : "0";
        }
        return b.case_label(value, f, at());
    }
    // Named constants (decision 0017): a program's, or a function's own (the `const` locals that case values name).
    NamedConst* nc(const std::string& name, Type t, const Expr* init, const std::string& value)
    {
        return prog.add_named_const(name, t, at(), init, value);
    }
    NamedConst* lnc(Function* f, const std::string& name, Type t, const Expr* init, const std::string& value)
    {
        return f->add_local_const(name, t, at(), init, value);
    }
    // Static assertions (decision 0024 item 2): a program's (file or namespace scope) or a function's own (block scope), `cond` a closed
    // Bool expression; the front end's value is 1.
    NamedConst* sa(const Expr* cond)
    {
        return prog.add_static_assertion(at(), cond);
    }
    NamedConst* lsa(Function* f, const Expr* cond)
    {
        return f->add_local_static_assertion(at(), cond);
    }
    const Stmt* dflt()
    {
        return b.case_label(nullptr, at());
    }
    const Stmt* brk(int id)
    {
        return b.break_stmt(id, at());
    }
    const Stmt* cnt(int id)
    {
        return b.continue_stmt(id, at());
    }
    // User gotos and labels, assert and functions that do not return (decision 0015).
    const Stmt* go(int id)
    {
        return b.goto_stmt(id, at());
    }
    const Stmt* lab(int id, const std::string& name = "L")
    {
        return b.label_stmt(id, name, at());
    }
    const Stmt* asrt(const Expr* e)
    {
        return b.check(e, at(), true);
    }
    // A bodyless trusted function that does not return (what `abort` becomes).
    Function* abort_fn()
    {
        Function* a {fn("abort", vd)};
        a->noreturn = true;
        trusted(a, "libc: abort never returns");
        return a;
    }
    // `(long)a - (long)b`: a measure that cannot overflow.
    const Expr* gap(const Expr* a, const Expr* c)
    {
        return sub(cv(i64, a), cv(i64, c));
    }
    Clause cl(const Expr* e)
    {
        return Clause {e, at()};
    }
    Var* local(Function* f, const std::string& n, Type t)
    {
        return f->new_local(n, t, at());
    }

    // ---- pointers and cells (decision 0032) ----
    Type ptr(Type pointee)
    {
        return prog.pointer_to(pointee);
    }
    // A cell: a local whose address is taken (an object in a one-slot block).
    Var* cell(Function* f, const std::string& n, Type t)
    {
        Var* x {f->new_local(n, t, at())};
        f->mark_address_taken(x);
        return x;
    }
    const Expr* nul(Type ptr_type)
    {
        return b.null_const(ptr_type, at());
    }
    const Expr* addr(const Var* x)
    {
        return b.addr_of(x, at());
    }
    const Expr* deref(const Expr* a)
    {
        return b.deref(a, at());
    }
    // ---- structures (decision 0043) ----
    // A C structure with the members (name, type) in declaration order; a member may be a pointer or another struct's type.
    StructType* strukt(const std::string& tag, const std::vector<P>& members)
    {
        StructType* s {prog.add_struct(tag, "struct " + tag, at())};
        for (const P& m : members)
        {
            prog.add_member(s, m.name, m.type, at());
        }
        return s;
    }
    Type st(const StructType* s)
    {
        return Type::structure(s);
    }
    // A struct local: always a cell, declared without an initializer (its leaves are written by stores).
    Var* scell(Function* f, const std::string& n, const StructType* s)
    {
        return cell(f, n, Type::structure(s));
    }
    // `&a->m` / `&s.m`: the address of member `index` of the struct `a` points to (a nested struct member: a pointer to that struct).
    const Expr* mem(const Expr* a, int index)
    {
        return b.member_addr(a, index, at());
    }
    // `s.m`, `p->m` as a read of the leaf, and `p->m = value` as a store (`base_ptr` is `&s` or the pointer `p`).
    const Expr* leaf(const Expr* base_ptr, int index)
    {
        return deref(mem(base_ptr, index));
    }
    const Stmt* lstore(const Expr* base_ptr, int index, const Expr* value)
    {
        return store(mem(base_ptr, index), value);
    }
    // A read of a variable with its source spelling for messages (a pointer variable `p`).
    const Expr* pn(const Var* x)
    {
        return b.text(b.local(x, at()), x->name);
    }
    const Stmt* store(const Expr* a, const Expr* value)
    {
        return b.store(a, value, at());
    }
    const Stmt* cstore(const Expr* a, BinaryOp op, const Expr* rhs)
    {
        return b.compound_store(a, op, rhs, at());
    }
    const Stmt* idstore(const Expr* a, bool increment)
    {
        return b.inc_dec_store(a, increment, at());
    }
    // A block with the position of its closing brace (needed when it declares a cell, decision 0032 item 8).
    const Stmt* blkc(std::vector<const Stmt*> s)
    {
        const SrcLoc open {at()};
        const SrcLoc close {at()};
        return b.block(std::move(s), open, close);
    }

    void req(Function* f, const Expr* e)
    {
        f->requires_.push_back(cl(e));
    }
    void ens(Function* f, const Expr* e)
    {
        f->ensures_.push_back(cl(e));
    }
    void dec(Function* f, const Expr* e)
    {
        f->decreases_.push_back(cl(e));
    }
    void trusted(Function* f, const std::string& why = "declared here, defined in another unit")
    {
        f->trusted_reason = why;
    }

private:
    int line_ {0};
};

struct Case
{
    std::string name;
    std::string doc;
    std::function<void(Kit&)> build;
};

std::vector<Case>& lowering_cases()
{
    static std::vector<Case> c;
    return c;
}
struct Reject
{
    std::string name;
    std::string must_contain;
    std::function<void(Kit&)> build;
    // Where the refusal comes from: check_program, a rejection of lowering (decision 0021), or an internal error of lowering (a self-test hook).
    enum class Where
    {
        Check,
        Lower,
        Hook,
        // lowering runs on a program check_program REFUSES (the guards behind the refusal: decision 0063 item 4), and must report an internal error that contains `must_contain`
        Raw
    } where {Where::Check};
};
std::vector<Reject>& reject_cases()
{
    static std::vector<Reject> c;
    return c;
}

void lc(std::string name, std::string doc, std::function<void(Kit&)> build)
{
    lowering_cases().push_back(Case {std::move(name), std::move(doc), std::move(build)});
}
[[maybe_unused]] void rc(std::string name, std::string must_contain, std::function<void(Kit&)> build)
{
    reject_cases().push_back(Reject {std::move(name), std::move(must_contain), std::move(build)});
}

// A program that lowering refuses (`LowerResult::rejections`): the reason must contain `must_contain`.
[[maybe_unused]] void rl(std::string name, std::string must_contain, std::function<void(Kit&)> build)
{
    reject_cases().push_back(Reject {std::move(name), std::move(must_contain), std::move(build), Reject::Where::Lower});
}
// A program that check_program refuses (so the driver never lowers it), lowered anyway: the backstop in lowering must report an internal error that contains `must_contain`
// (and must not crash).
[[maybe_unused]] void ru(std::string name, std::string must_contain, std::function<void(Kit&)> build)
{
    reject_cases().push_back(Reject {std::move(name), std::move(must_contain), std::move(build), Reject::Where::Raw});
}
// A program for which lowering, with a hook set, reports an internal error that contains `must_contain`.
[[maybe_unused]] void rh(std::string name, std::string must_contain, std::function<void(Kit&)> build)
{
    reject_cases().push_back(Reject {std::move(name), std::move(must_contain), std::move(build), Reject::Where::Hook});
}

// ---- the cases ------------------------------------------------------------------------------------------------

// `name(a: T, b: T) returns T { return a OP b; }` with an optional `requires`.
void binop_fn(Kit& k, Type t, BinaryOp op, const std::string& lo, const std::string& hi, bool bounded, bool want_fail,
              const char* category)
{
    Function* f {k.fn("f", t, {{"a", t}, {"b", t}})};
    if (bounded)
    {
        k.req(f, k.range(k.F(f, 0), t, lo, hi));
        k.req(f, k.range(k.F(f, 1), t, lo, hi));
    }
    const Expr* e {k.bin(op, k.pv(f, 0), k.pv(f, 1))};
    f->body = k.blk({k.ret(e)});
    k.done(f);
    if (want_fail)
    {
        k.fail(category, e->loc);
    }
}

Function* pmk(Kit& k, const std::string& name, Type pt)
{
    Function* p {k.fn(name, k.bl, {{"n", pt}})};
    p->predicate = true;
    p->pbody.shaped = true;
    k.req(p, k.b.atom(AtomKind::OwnsBlock, k.F(p, 0), -1, k.at()));
    k.done(p);
    return p;
}
const Expr* inst(Kit& k, const Function* p, const Expr* arg) { return k.b.instance(p, arg, p->c_name + "(p)", k.at()); }
const Expr* N(Kit& k, const char* v) { return k.b.text(k.num(k.i32, v), v); }
using Body = std::function<const Expr*(Kit&, const Expr*, const std::vector<const Expr*>&)>;
const Expr* mkq(Kit& k, int id, const std::vector<const Expr*>& args, const std::vector<Type>& pt, const Body& body)
{
    const Expr* i {k.b.bound(id, k.i32.int_type, "i", k.at())};
    std::vector<const Expr*> a;
    for (size_t j {0U}; j < args.size(); ++j) { a.push_back(k.b.forall_arg(id, int(j), pt[j], "x", k.at())); }
    return k.b.forall(id, k.i32.int_type, body(k, i, a), args, "forall(q)", "q", k.at());
}
const Expr* guard(Kit& k, const Expr* i, const char* n, const Expr* e) { return k.lor(k.lnot(k.land(k.ge_c(i, k.i32, "0"), k.lt(i, N(k, n)))), e); }
void run(const char* name, const std::function<void(Kit&)>& build)
{
    Kit k;
    build(k);
    place_give_backs(k.prog);
    std::vector<Diag> d {check_program(k.prog)};
    if (!d.empty()) { std::printf("%-34s REFUSED %zu: %s\n", name, d.size(), d[0U].reason.substr(0U, 170U).c_str()); return; }
    LowerResult lr;
    try { lr = lower_program(k.prog, k.lower_options); } catch (const std::logic_error& x) { std::printf("%-34s THROWN: %s\n", name, x.what()); return; }
    if (!lr.errors.empty()) { std::printf("%-34s INTERNAL %zu: %s\n", name, lr.errors.size(), lr.errors[0U].reason.substr(0U, 200U).c_str()); return; }
    std::printf("%-34s LOWERED\n", name);
    cerastes::viper::Emitted o {cerastes::viper::emit(lr.program)};
    std::ofstream(std::string(std::getenv("OUT")) + "/" + name + ".vpr") << o.vpr;
}
}
int main()
{
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    const auto at_check = [](const Body& b, bool ptr_elems = false) { return [=](Kit& k) {
        Function* f {k.fn("f", k.vd)};
        (void)ptr_elems;
        Var* a {f->new_local("a", k.prog.array_of(k.i32, 4U), k.at())};
        f->mark_address_taken(a);
        std::vector<const Stmt*> st {k.decl(a, nullptr)};
        for (int j {0}; j < 4; ++j) { st.push_back(k.store(k.b.elem_addr(k.addr(a), N(k, std::to_string(j).c_str()), k.at()), N(k, "1"))); }
        st.push_back(k.chk(mkq(k, 0, {k.addr(a)}, {k.ptr(k.i32)}, b)));
        f->body = k.blkc(std::move(st));
        k.done(f); }; };
    const auto at_req = [](const Body& b, int where) { return [=](Kit& k) {
        Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.i32)}, {"n", k.i32}})};
        const auto rr = [&] { return k.b.range_atom(AtomKind::ReadsRange, k.b.text(k.F(f, 0), "p"), N(k, "4"), 0, k.at()); };
        if (where == 0) { k.req(f, k.land(rr(), mkq(k, 0, {k.b.text(k.F(f, 0), "p")}, {k.ptr(k.i32)}, b))); f->body = k.blkc({}); }
        if (where == 1) { k.req(f, rr()); f->body = k.blkc({k.chk(mkq(k, 0, {k.pn(f->param_var(0))}, {k.ptr(k.i32)}, b))}); }
        if (where == 2)
        {
            k.req(f, rr());
            Var* i {k.local(f, "j", k.i32)};
            f->body = k.blkc({k.decl(i, N(k, "0")), k.whl(k.lt(k.v(i), N(k, "3")), {k.cl(mkq(k, 0, {k.pn(f->param_var(0))}, {k.ptr(k.i32)}, b))}, {k.cl(k.sub(N(k, "3"), k.v(i)))}, k.blkc({k.incS(i)}))});
        }
        k.done(f); }; };
    const auto rd = [](ElemForm fm, const char* c) { return [=](Kit& k, const Expr* i, const std::vector<const Expr*>& a) {
        const Expr* ix {c == nullptr ? i : k.add(i, N(k, c))};
        return guard(k, i, "2", k.ge_c(k.deref(k.b.elem_addr(a[0U], ix, k.at(), fm)), k.i32, "0")); }; };
    for (const auto& [n, fm] : std::vector<std::pair<std::string, ElemForm>> {{"subscript", ElemForm::Subscript}, {"add", ElemForm::Add}, {"sub", ElemForm::Sub}})
    {
        run(("check_local_" + n).c_str(), at_check(rd(fm, nullptr)));
        run(("check_local_c_" + n).c_str(), at_check(rd(fm, "1")));
        run(("requires_" + n).c_str(), at_req(rd(fm, nullptr), 0));
        run(("check_param_" + n).c_str(), at_req(rd(fm, nullptr), 1));
        run(("invariant_" + n).c_str(), at_req(rd(fm, nullptr), 2));
    }
    // members, a second index, a load in the chain, under the binder and beside it
    for (int where {0}; where < 3; ++where)
    {
        for (int form {0}; form < 6; ++form)
        {
            run(("struct_" + std::to_string(where) + "_" + std::to_string(form)).c_str(), [=](Kit& k) {
                StructType* s {k.strukt("s", {{"x", k.i32}, {"q", k.ptr(k.i32)}, {"t", k.prog.array_of(k.i32, 3U)}})};
                const Type sp {k.ptr(k.st(s))};
                Function* f {k.fn("f", k.vd, {{"p", sp}})};
                const auto rr = [&] { return k.b.range_atom(AtomKind::ReadsRange, k.b.text(k.F(f, 0), "p"), N(k, "4"), 0, k.at()); };
                const Body b = [=](Kit& kk, const Expr* i, const std::vector<const Expr*>& a) -> const Expr* {
                    const Expr* el {kk.b.elem_addr(a[0U], i, kk.at())};
                    const Expr* e {nullptr};
                    if (form == 0) { e = kk.deref(kk.mem(el, 0)); }
                    if (form == 1) { e = kk.deref(kk.deref(kk.mem(el, 1))); }
                    if (form == 2) { e = kk.deref(kk.b.elem_addr(kk.mem(el, 2), N(kk, "1"), kk.at())); }
                    if (form == 3) { e = kk.deref(kk.b.elem_addr(kk.mem(el, 2), i, kk.at())); }
                    if (form == 4) { e = kk.deref(kk.mem(a[0U], 0)); }
                    if (form == 5) { e = kk.deref(kk.b.elem_addr(kk.mem(a[0U], 2), i, kk.at())); }
                    return guard(kk, i, "2", kk.ge_c(e, kk.i32, "0")); };
                if (where == 0) { k.req(f, k.land(rr(), mkq(k, 0, {k.b.text(k.F(f, 0), "p")}, {sp}, b))); f->body = k.blkc({}); }
                if (where == 1) { k.req(f, rr()); f->body = k.blkc({k.chk(mkq(k, 0, {k.pn(f->param_var(0))}, {sp}, b))}); }
                if (where == 2) { k.req(f, rr()); Var* i {k.local(f, "j", k.i32)};
                    f->body = k.blkc({k.decl(i, N(k, "0")), k.whl(k.lt(k.v(i), N(k, "3")), {k.cl(mkq(k, 0, {k.pn(f->param_var(0))}, {sp}, b))}, {k.cl(k.sub(N(k, "3"), k.v(i)))}, k.blkc({k.incS(i)}))}); }
                k.done(f); });
        }
    }
    // a getter whose contract holds a quantified clause over its instance's pointer, applied to the result
    for (int res {0}; res < 2; ++res)
    {
        run(res != 0 ? "getter_forall_result" : "getter_forall_param", [=](Kit& k) {
            const Type ip {k.ptr(k.i32)};
            Function* P {pmk(k, "cell", ip)};
            const Body b = [](Kit& kk, const Expr* i, const std::vector<const Expr*>& a) { return guard(kk, i, "0", kk.ge_c(kk.deref(kk.b.elem_addr(a[0U], i, kk.at())), kk.i32, "0")); };
            Function* g {k.fn("get", k.i32, {{"h", ip}})};
            g->pure = true;
            k.req(g, k.land(inst(k, P, k.F(g, 0)), mkq(k, 0, {k.b.text(k.F(g, 0), "h")}, {ip}, b)));
            g->pure_body = k.b.unfolding(inst(k, P, k.F(g, 0)), k.num(k.i32, "1"), "get(h)", k.at());
            k.done(g);
            Function* f {k.fn("f", ip, {{"z", ip}, {"p", ip}})};
            k.req(f, inst(k, P, k.F(f, 1)));
            const Expr* arg {res != 0 ? k.R(f) : k.F(f, 1)};
            k.ens(f, k.land(inst(k, P, res != 0 ? k.R(f) : k.F(f, 1)), k.eq(k.b.apply(g, {arg}, "get(r)", k.at()), N(k, "1"))));
            f->body = k.blk({k.ret(k.pn(f->param_var(1)))});
            k.done(f); });
    }
    return 0;
}
