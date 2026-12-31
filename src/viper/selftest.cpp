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

void define_arithmetic()
{
    lc("add_i32_unbounded", "a + b on int: may overflow",
       [](Kit& k)
       {
           binop_fn(k, k.i32, BinaryOp::Add, "", "", false, true, "overflow");
       });
    lc("add_i32_bounded", "a + b on int with both in [0, 1000]: cannot overflow",
       [](Kit& k)
       {
           binop_fn(k, k.i32, BinaryOp::Add, "0", "1000", true, false, "");
       });
    lc("sub_i32_unbounded", "a - b on int: may overflow",
       [](Kit& k)
       {
           binop_fn(k, k.i32, BinaryOp::Sub, "", "", false, true, "overflow");
       });
    lc("sub_i32_bounded", "a - b with both in [-1000, 1000]",
       [](Kit& k)
       {
           binop_fn(k, k.i32, BinaryOp::Sub, "-1000", "1000", true, false, "");
       });
    lc("mul_i32_unbounded", "a * b on int: may overflow",
       [](Kit& k)
       {
           binop_fn(k, k.i32, BinaryOp::Mul, "", "", false, true, "overflow");
       });
    lc("mul_i32_bounded", "a * b with both in [-40000, 40000]: fits (1.6e9 < 2^31)",
       [](Kit& k)
       {
           binop_fn(k, k.i32, BinaryOp::Mul, "-40000", "40000", true, false, "");
       });
    lc("mul_i32_just_too_big", "a * b with both in [-46341, 46341]: 46341^2 > INT_MAX",
       [](Kit& k)
       {
           binop_fn(k, k.i32, BinaryOp::Mul, "-46341", "46341", true, true, "overflow");
       });
    lc("add_i64_unbounded", "a + b on long",
       [](Kit& k)
       {
           binop_fn(k, k.i64, BinaryOp::Add, "", "", false, true, "overflow");
       });
    lc("add_i128_unbounded", "a + b on __int128",
       [](Kit& k)
       {
           binop_fn(k, k.i128, BinaryOp::Add, "", "", false, true, "overflow");
       });
    lc("add_i128_bounded", "a + b on __int128 with both below 2^100",
       [](Kit& k)
       {
           binop_fn(k, k.i128, BinaryOp::Add, "0", "1267650600228229401496703205376", true, false, "");
       });
    lc("neg_i32_unbounded", "-a on int: overflows for INT_MIN",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}})};
           const Expr* e {k.neg(k.pv(f, 0))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("overflow", e->loc);
       });
    lc("neg_i32_bounded", "-a on int with a > INT_MIN",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}})};
           k.req(f, k.ge_c(k.F(f, 0), k.i32, "-2147483647"));
           f->body = k.blk({k.ret(k.neg(k.pv(f, 0)))});
           k.done(f);
       });
    // Unsigned arithmetic does not wrap (decision 0022 item 1): every result that does not fit is an error, as for signed types.
    lc("u32_exact_arithmetic",
       "unsigned arithmetic with exact results: a + 1 for a < UINT_MAX, 5 - 3, -0, 65535 * 65537 == UINT_MAX",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.u32, {{"a", k.u32}})};
           k.req(f, k.lt(k.F(f, 0), k.num(k.u32, "4294967295")));
           k.ens(f, k.eq(k.cv(k.u64, k.R(f)), k.add(k.cv(k.u64, k.F(f, 0)), k.num(k.u64, "1"))));
           f->body = k.blk({k.chk(k.eq_c(k.sub(k.num(k.u32, "5"), k.num(k.u32, "3")), k.u32, "2")),
                            k.chk(k.eq_c(k.neg(k.num(k.u32, "0")), k.u32, "0")),
                            k.chk(k.eq_c(k.mul(k.num(k.u32, "65535"), k.num(k.u32, "65537")), k.u32, "4294967295")),
                            k.ret(k.add(k.pv(f, 0), k.num(k.u32, "1")))});
           k.done(f);
       });
    lc("u32_add_unbounded", "a + b on unsigned int: may overflow (it does not wrap)",
       [](Kit& k)
       {
           binop_fn(k, k.u32, BinaryOp::Add, "", "", false, true, "overflow");
       });
    lc("u32_add_bounded", "a + b on unsigned int with both in [0, 1000]",
       [](Kit& k)
       {
           binop_fn(k, k.u32, BinaryOp::Add, "0", "1000", true, false, "");
       });
    lc("u32_add_at_max", "UINT_MAX + 1u is an overflow, not 0",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Expr* e {k.add(k.num(k.u32, "4294967295"), k.num(k.u32, "1"))};
           f->body = k.blk({k.es(e)});
           k.done(f);
           k.fail("overflow", e->loc, 1U, "", "unsigned `unsigned int` addition may overflow (cerastes does not wrap)");
       });
    lc("u32_sub_unbounded", "a - b on unsigned int: a < b is an overflow (it does not wrap)",
       [](Kit& k)
       {
           binop_fn(k, k.u32, BinaryOp::Sub, "", "", false, true, "overflow");
       });
    lc("u32_sub_bounded", "a - b on unsigned int with b <= a",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.u32, {{"a", k.u32}, {"b", k.u32}})};
           k.req(f, k.le(k.F(f, 1), k.F(f, 0)));
           k.ens(f, k.le(k.R(f), k.F(f, 0)));
           f->body = k.blk({k.ret(k.sub(k.pv(f, 0), k.pv(f, 1)))});
           k.done(f);
       });
    lc("u32_sub_below_zero", "0u - 1u is an overflow, not UINT_MAX",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Expr* e {k.sub(k.num(k.u32, "0"), k.num(k.u32, "1"))};
           f->body = k.blk({k.es(e)});
           k.done(f);
           k.fail("overflow", e->loc, 1U, "",
                  "unsigned `unsigned int` subtraction may overflow (cerastes does not wrap)");
       });
    lc("u32_mul_unbounded", "a * b on unsigned int: may overflow (it does not wrap)",
       [](Kit& k)
       {
           binop_fn(k, k.u32, BinaryOp::Mul, "", "", false, true, "overflow");
       });
    lc("u32_mul_bounded", "a * b on unsigned int with both in [0, 65535]: at most 4294836225",
       [](Kit& k)
       {
           binop_fn(k, k.u32, BinaryOp::Mul, "0", "65535", true, false, "");
       });
    lc("u32_mul_65536_squared", "65536u * 65536u is an overflow, not 0",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Expr* e {k.mul(k.num(k.u32, "65536"), k.num(k.u32, "65536"))};
           f->body = k.blk({k.es(e)});
           k.done(f);
           k.fail("overflow", e->loc, 1U, "",
                  "unsigned `unsigned int` multiplication may overflow (cerastes does not wrap)");
       });
    lc("u32_neg_nonzero", "-a on unsigned int: a != 0 is an overflow, not 2^32 - a",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.u32, {{"a", k.u32}})};
           const Expr* e {k.neg(k.pv(f, 0))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("overflow", e->loc, 1U, "",
                  "negating a nonzero `unsigned int` value overflows (cerastes does not wrap)");
       });
    lc("u32_neg_zero", "-a on unsigned int with a == 0 is 0",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.u32, {{"a", k.u32}})};
           k.req(f, k.eq_c(k.F(f, 0), k.u32, "0"));
           k.ens(f, k.eq_c(k.R(f), k.u32, "0"));
           f->body = k.blk({k.ret(k.neg(k.pv(f, 0)))});
           k.done(f);
       });
    lc("u32_neg_one", "-1u is an overflow, not UINT_MAX",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Expr* e {k.neg(k.num(k.u32, "1"))};
           f->body = k.blk({k.es(e)});
           k.done(f);
           k.fail("overflow", e->loc);
       });
    lc("u128_exact_arithmetic", "unsigned __int128 with exact results: (2^128 - 2) + 1 and 2^128 - 1 - (2^128 - 1)",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const std::string max {"340282366920938463463374607431768211455"};
           const std::string below {"340282366920938463463374607431768211454"};
           f->body = k.blk({k.chk(k.eq_c(k.add(k.num(k.u128, below), k.num(k.u128, "1")), k.u128, max)),
                            k.chk(k.eq_c(k.sub(k.num(k.u128, max), k.num(k.u128, max)), k.u128, "0"))});
           k.done(f);
       });
    lc("u128_add_at_max", "unsigned __int128: (2^128 - 1) + 1 is an overflow, not 0",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Expr* e {k.add(k.num(k.u128, "340282366920938463463374607431768211455"), k.num(k.u128, "1"))};
           f->body = k.blk({k.es(e)});
           k.done(f);
           k.fail("overflow", e->loc);
       });
    lc("u128_sub_below_zero", "unsigned __int128: 0 - 1 is an overflow, not 2^128 - 1",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Expr* e {k.sub(k.num(k.u128, "0"), k.num(k.u128, "1"))};
           f->body = k.blk({k.es(e)});
           k.done(f);
           k.fail("overflow", e->loc);
       });
    lc("signed_does_not_wrap", "int + 1 at INT_MAX is an overflow, not INT_MIN",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Expr* e {k.add(k.num(k.i32, "2147483647"), k.num(k.i32, "1"))};
           const Stmt* s {k.es(e)};
           f->body = k.blk({s});
           k.done(f);
           k.fail("overflow", e->loc);
       });

    lc("div_unbounded", "a / b on int: b may be zero, and INT_MIN / -1 overflows",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}, {"b", k.i32}})};
           const Expr* e {k.div(k.pv(f, 0), k.pv(f, 1))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("division-by-zero", e->loc);
           k.fail("overflow", e->loc);
       });
    lc("div_bounded", "a / b with b > 0 cannot fail",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}, {"b", k.i32}})};
           k.req(f, k.gt(k.F(f, 1), k.num(k.i32, "0")));
           f->body = k.blk({k.ret(k.div(k.pv(f, 0), k.pv(f, 1)))});
           k.done(f);
       });
    lc("div_min_by_minus_one", "a / b with b != 0 still overflows for INT_MIN / -1",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}, {"b", k.i32}})};
           k.req(f, k.ne(k.F(f, 1), k.num(k.i32, "0")));
           const Expr* e {k.div(k.pv(f, 0), k.pv(f, 1))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("overflow", e->loc);
       });
    lc("rem_unbounded", "a % b on int: zero divisor and INT_MIN % -1",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}, {"b", k.i32}})};
           const Expr* e {k.rem(k.pv(f, 0), k.pv(f, 1))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("division-by-zero", e->loc);
           k.fail("overflow", e->loc);
       });
    lc("rem_bounded", "a % b with b > 0",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}, {"b", k.i32}})};
           k.req(f, k.gt(k.F(f, 1), k.num(k.i32, "0")));
           k.ens(f, k.land(k.gt(k.R(f), k.neg(k.F(f, 1))), k.lt(k.R(f), k.F(f, 1))));
           f->body = k.blk({k.ret(k.rem(k.pv(f, 0), k.pv(f, 1)))});
           k.done(f);
       });
    lc("u32_div_zero", "a / b on unsigned: only the zero divisor",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.u32, {{"a", k.u32}, {"b", k.u32}})};
           const Expr* e {k.div(k.pv(f, 0), k.pv(f, 1))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("division-by-zero", e->loc);
       });
    lc("u32_div_rem_values",
       "unsigned / and % values: 7u / 2u == 3u, 7u % 2u == 1u, 4000000000u / 3u, 4000000000u % 3u",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           auto u = [&](const char* v)
           {
               return k.num(k.u32, v);
           };
           f->body = k.blk(
               {k.chk(k.eq_c(k.div(u("7"), u("2")), k.u32, "3")), k.chk(k.eq_c(k.rem(u("7"), u("2")), k.u32, "1")),
                k.chk(k.eq_c(k.div(u("4000000000"), u("3")), k.u32, "1333333333")),
                k.chk(k.eq_c(k.rem(u("4000000000"), u("3")), k.u32, "1")),
                k.chk(k.eq_c(k.div(u("0"), u("5")), k.u32, "0")), k.chk(k.eq_c(k.rem(u("5"), u("5")), k.u32, "0")),
                k.chk(k.eq_c(k.div(u("4294967295"), u("1")), k.u32, "4294967295"))});
           k.done(f);
       });
    lc("u32_div_value_wrong", "7u / 2u is 3u, not 4u",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Stmt* s {k.chk(k.eq_c(k.div(k.num(k.u32, "7"), k.num(k.u32, "2")), k.u32, "4"))};
           f->body = k.blk({s});
           k.done(f);
           k.fail("check", s->loc);
       });
    lc("u32_rem_value_wrong", "7u % 2u is 1u, not 0u",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Stmt* s {k.chk(k.eq_c(k.rem(k.num(k.u32, "7"), k.num(k.u32, "2")), k.u32, "0"))};
           f->body = k.blk({s});
           k.done(f);
           k.fail("check", s->loc);
       });
    lc("div_rem_semantics", "C division truncates toward zero and % takes the sign of the dividend",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           auto c = [&](const char* a, const char* b)
           {
               return std::make_pair(k.num(k.i32, a), k.num(k.i32, b));
           };
           auto p1 {c("-7", "2")};
           auto p2 {c("7", "-2")};
           auto p3 {c("-7", "2")};
           auto p4 {c("7", "-2")};
           auto p5 {c("-7", "-2")};
           auto p6 {c("7", "2")};
           auto p7 {c("-1", "2")};
           f->body = k.blk({k.chk(k.eq_c(k.div(p1.first, p1.second), k.i32, "-3")),
                            k.chk(k.eq_c(k.div(p2.first, p2.second), k.i32, "-3")),
                            k.chk(k.eq_c(k.rem(p3.first, p3.second), k.i32, "-1")),
                            k.chk(k.eq_c(k.rem(p4.first, p4.second), k.i32, "1")),
                            k.chk(k.eq_c(k.div(p5.first, p5.second), k.i32, "3")),
                            k.chk(k.eq_c(k.rem(p5.first, p5.second), k.i32, "-1")),
                            k.chk(k.eq_c(k.div(p6.first, p6.second), k.i32, "3")),
                            k.chk(k.eq_c(k.rem(p6.first, p6.second), k.i32, "1")),
                            k.chk(k.eq_c(k.div(p7.first, p7.second), k.i32, "0")),
                            k.chk(k.eq_c(k.rem(p7.first, p7.second), k.i32, "-1"))});
           k.done(f);
       });
    lc("div_semantics_wrong", "-7 / 2 is -3, not -4 (that would be floor division)",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Stmt* s {k.chk(k.eq_c(k.div(k.num(k.i32, "-7"), k.num(k.i32, "2")), k.i32, "-4"))};
           f->body = k.blk({s});
           k.done(f);
           k.fail("check", s->loc);
       });
    lc("rem_semantics_wrong", "-7 % 2 is -1, not 1",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Stmt* s {k.chk(k.eq_c(k.rem(k.num(k.i32, "-7"), k.num(k.i32, "2")), k.i32, "1"))};
           f->body = k.blk({s});
           k.done(f);
           k.fail("check", s->loc);
       });
}

void define_shifts()
{
    lc("shl_unbounded", "a << n on int: bad count, negative operand, and overflow of the result",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}, {"n", k.i32}})};
           const Expr* e {k.shl(k.pv(f, 0), k.pv(f, 1))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("shift", e->loc, 3U);
       });
    lc("shl_bounded", "a << n with 0 <= a <= 1000 and 0 <= n <= 10",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}, {"n", k.i32}})};
           k.req(f, k.range(k.F(f, 0), k.i32, "0", "1000"));
           k.req(f, k.range(k.F(f, 1), k.i32, "0", "10"));
           f->body = k.blk({k.ret(k.shl(k.pv(f, 0), k.pv(f, 1)))});
           k.done(f);
       });
    lc("shl_negative_operand", "a << n with a possibly negative",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}, {"n", k.i32}})};
           k.req(f, k.range(k.F(f, 0), k.i32, "-5", "5"));
           k.req(f, k.range(k.F(f, 1), k.i32, "0", "3"));
           const Expr* e {k.shl(k.pv(f, 0), k.pv(f, 1))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("shift", e->loc, 1U, "", "left operand");
       });
    lc("shl_result_does_not_fit", "a << n with a >= 0 but a * 2^n too big",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}, {"n", k.i32}})};
           k.req(f, k.ge_c(k.F(f, 0), k.i32, "0"));
           k.req(f, k.range(k.F(f, 1), k.i32, "0", "31"));
           const Expr* e {k.shl(k.pv(f, 0), k.pv(f, 1))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("shift", e->loc, 1U, "", "may not fit");
       });
    lc("shl_into_sign_bit", "1 << 31 does not fit int (C23 6.5.8, used for C++ too)",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Expr* e {k.shl(k.num(k.i32, "1"), k.num(k.i32, "31"))};
           f->body = k.blk({k.es(e)});
           k.done(f);
           k.fail("shift", e->loc, 1U, "", "may not fit");
       });
    lc("shl_30_fits", "1 << 30 fits int, and means 2^30",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.chk(k.eq_c(k.shl(k.num(k.i32, "1"), k.num(k.i32, "30")), k.i32, "1073741824"))});
           k.done(f);
       });
    lc("shl_count_too_big", "1 << 32 on int: the count is out of range",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Expr* e {k.shl(k.num(k.i32, "1"), k.num(k.i32, "32"))};
           f->body = k.blk({k.es(e)});
           k.done(f);
           k.fail("shift", e->loc, 1U, "", "shift count");
       });
    lc("shr_semantics", "a >> n is floor(a / 2^n): -7 >> 1 == -4, 7 >> 1 == 3, -1 >> 31 == -1",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.chk(k.eq_c(k.shr(k.num(k.i32, "-7"), k.num(k.i32, "1")), k.i32, "-4")),
                            k.chk(k.eq_c(k.shr(k.num(k.i32, "7"), k.num(k.i32, "1")), k.i32, "3")),
                            k.chk(k.eq_c(k.shr(k.num(k.i32, "-1"), k.num(k.i32, "31")), k.i32, "-1")),
                            k.chk(k.eq_c(k.shr(k.num(k.u32, "4294967295"), k.num(k.i32, "31")), k.u32, "1"))});
           k.done(f);
       });
    lc("shr_wrong", "-7 >> 1 is -4, not -3",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Stmt* s {k.chk(k.eq_c(k.shr(k.num(k.i32, "-7"), k.num(k.i32, "1")), k.i32, "-3"))};
           f->body = k.blk({s});
           k.done(f);
           k.fail("check", s->loc);
       });
    lc("shr_count_unbounded", "a >> n with an unconstrained count",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}, {"n", k.i32}})};
           const Expr* e {k.shr(k.pv(f, 0), k.pv(f, 1))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("shift", e->loc, 1U);
       });
    lc("shr_in_range", "a >> n stays within int for any a and 0 <= n < 32",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}, {"n", k.i32}})};
           k.req(f, k.range(k.F(f, 1), k.i32, "0", "31"));
           k.ens(f, k.le(k.R(f), k.cond(k.ge_c(k.F(f, 0), k.i32, "0"), k.F(f, 0), k.num(k.i32, "0"))));
           f->body = k.blk({k.ret(k.shr(k.pv(f, 0), k.pv(f, 1)))});
           k.done(f);
       });
    lc("shl_u32_fits", "unsigned << whose result fits: 1u << 31 == 2^31, 3u << 30 == 3 * 2^30",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.chk(k.eq_c(k.shl(k.num(k.u32, "1"), k.num(k.i32, "31")), k.u32, "2147483648")),
                            k.chk(k.eq_c(k.shl(k.num(k.u32, "3"), k.num(k.i32, "30")), k.u32, "3221225472"))});
           k.done(f);
       });
    lc("shl_u32_loses_bits", "3u << 31 does not fit unsigned int (it does not wrap to 2^31)",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Expr* e {k.shl(k.num(k.u32, "3"), k.num(k.i32, "31"))};
           f->body = k.blk({k.es(e)});
           k.done(f);
           k.fail("shift", e->loc, 1U, "", "the result of `<<` may not fit in `unsigned int`");
       });
    lc("shl_u32_unbounded", "a << 1 on unsigned int: the result may not fit",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.u32, {{"a", k.u32}})};
           const Expr* e {k.shl(k.pv(f, 0), k.num(k.i32, "1"))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("shift", e->loc, 1U, "", "the result of `<<` may not fit");
       });
    lc("shl_u32_bounded", "a << 1 on unsigned int with a <= 2147483647",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.u32, {{"a", k.u32}})};
           k.req(f, k.le_c(k.F(f, 0), k.u32, "2147483647"));
           k.ens(f, k.eq(k.cv(k.u64, k.R(f)), k.mul(k.cv(k.u64, k.F(f, 0)), k.num(k.u64, "2"))));
           f->body = k.blk({k.ret(k.shl(k.pv(f, 0), k.num(k.i32, "1")))});
           k.done(f);
       });
    // Retired and replaced (decision 0022): an unsigned `<<` also checks its result, so the line has two `shift` rows and the old single
    // expectation cannot hold.  The new case pins the count row; shl_u32_loses_bits pins the result row.
    lc("shl_u32_count_32", "1u << 32: the count is out of range",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Expr* e {k.shl(k.num(k.u32, "1"), k.num(k.i32, "32"))};
           f->body = k.blk({k.es(e)});
           k.done(f);
           k.fail("shift", e->loc, 1U, "", "shift count");
       });
    lc("shl_u64_count_type_differs", "the count has its own type: 1ul << (unsigned char)40",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.chk(k.eq_c(k.shl(k.num(k.u64, "1"), k.num(k.u8, "40")), k.u64, "1099511627776"))});
           k.done(f);
       });
}

void define_conversions()
{
    lc("conv_i32_to_i8_unbounded", "(signed char)a: may not fit",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i8, {{"a", k.i32}})};
           const Expr* e {k.cv(k.i8, k.pv(f, 0))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("conversion", e->loc);
       });
    lc("conv_i32_to_i8_bounded", "(signed char)a with a in [-128, 127]",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i8, {{"a", k.i32}})};
           k.req(f, k.range(k.F(f, 0), k.i32, "-128", "127"));
           k.ens(f, k.eq(k.cv(k.i32, k.R(f)), k.F(f, 0)));
           f->body = k.blk({k.ret(k.cv(k.i8, k.pv(f, 0)))});
           k.done(f);
       });
    lc("conv_i32_to_i8_off_by_one", "(signed char)a with a in [-128, 128]",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i8, {{"a", k.i32}})};
           k.req(f, k.range(k.F(f, 0), k.i32, "-128", "128"));
           const Expr* e {k.cv(k.i8, k.pv(f, 0))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("conversion", e->loc);
       });
    // Conversions into an unsigned type are exact (decision 0022 item 1), implicit or explicit; a constant that fits needs no
    // obligation (item 4).
    lc("conv_to_unsigned_exact", "(unsigned)a for an int a >= 0: exact",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.u32, {{"a", k.i32}})};
           k.req(f, k.ge_c(k.F(f, 0), k.i32, "0"));
           k.ens(f, k.eq(k.cv(k.i64, k.R(f)), k.cv(k.i64, k.F(f, 0))));
           f->body = k.blk({k.ret(k.cv(k.u32, k.pv(f, 0)))});
           k.done(f);
       });
    lc("conv_negative_to_unsigned",
       "(unsigned)a for an unconstrained int a: a < 0 is a conversion error (it does not wrap to 2^32 + a)",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.u32, {{"a", k.i32}})};
           const Expr* e {k.cv(k.u32, k.pv(f, 0))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("conversion", e->loc, 1U, "", "the value may not fit in `unsigned int` (a conversion must be exact)");
       });
    lc("conv_negative_to_unsigned_explicit", "(unsigned)a written in the program: the same error",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.u32, {{"a", k.i32}})};
           const Expr* e {k.b.convert(k.u32, k.pv(f, 0), true, k.at())};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("conversion", e->loc, 1U, "", "the value may not fit in `unsigned int`");
       });
    lc("conv_const_minus_one_to_unsigned", "unsigned u = -1: the constant -1 is outside unsigned int",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* u {k.local(f, "u", k.u32)};
           const Expr* e {k.cv(k.u32, k.num(k.i32, "-1"))};
           f->body = k.blk({k.decl(u, e)});
           k.done(f);
           k.fail("conversion", e->loc);
       });
    lc("conv_const_fits_unsigned_needs_no_check",
       "(unsigned)5 and (unsigned char)255: constants inside the target emit no obligation (item 4)",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Expr* a {k.cv(k.u32, k.num(k.i32, "5"))};
           const Expr* b {k.cv(k.u8, k.num(k.i32, "255"))};
           f->body = k.blk({k.chk(k.eq_c(a, k.u32, "5")), k.chk(k.eq_c(b, k.u8, "255"))});
           k.done(f);
           k.rows("conversion", a->loc, 0U);
           k.rows("conversion", b->loc, 0U);
       });
    lc("conv_const_300_to_unsigned_char", "(unsigned char)300: the constant is outside unsigned char (it is not 44)",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Expr* e {k.cv(k.u8, k.num(k.i32, "300"))};
           f->body = k.blk({k.es(e)});
           k.done(f);
           k.fail("conversion", e->loc, 1U, "", "the value may not fit in `unsigned char`");
       });
    lc("conv_u32_to_u8_unbounded", "(unsigned char)u for an unsigned int u: may not fit",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.u8, {{"u", k.u32}})};
           const Expr* e {k.cv(k.u8, k.pv(f, 0))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("conversion", e->loc);
       });
    lc("conv_u32_to_u8_bounded", "(unsigned char)u with u <= 255",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.u8, {{"u", k.u32}})};
           k.req(f, k.le_c(k.F(f, 0), k.u32, "255"));
           k.ens(f, k.eq(k.cv(k.u32, k.R(f)), k.F(f, 0)));
           f->body = k.blk({k.ret(k.cv(k.u8, k.pv(f, 0)))});
           k.done(f);
       });
    lc("conv_u32_to_i32_unbounded", "(int)u: may exceed INT_MAX",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"u", k.u32}})};
           const Expr* e {k.cv(k.i32, k.pv(f, 0))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("conversion", e->loc);
       });
    lc("conv_u32_to_i32_bounded", "(int)u with u <= INT_MAX",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"u", k.u32}})};
           k.req(f, k.le_c(k.F(f, 0), k.u32, "2147483647"));
           f->body = k.blk({k.ret(k.cv(k.i32, k.pv(f, 0)))});
           k.done(f);
       });
    lc("conv_widening_is_free", "int -> long, signed char -> int, unsigned -> long long: no obligation",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i64, {{"a", k.i32}, {"c", k.i8}, {"u", k.u32}})};
           k.ens(f, k.eq(k.R(f), k.add(k.add(k.cv(k.i64, k.F(f, 0)), k.cv(k.i64, k.cv(k.i32, k.F(f, 1)))),
                                       k.cv(k.i64, k.F(f, 2)))));
           f->body = k.blk({k.ret(
               k.add(k.add(k.cv(k.i64, k.pv(f, 0)), k.cv(k.i64, k.cv(k.i32, k.pv(f, 1)))), k.cv(k.i64, k.pv(f, 2))))});
           k.done(f);
       });
    lc("conv_u64_to_i64_unbounded", "(long)u on 64 bits",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i64, {{"u", k.u64}})};
           const Expr* e {k.cv(k.i64, k.pv(f, 0))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("conversion", e->loc);
       });
    lc("conv_i128_to_u128_negative",
       "(unsigned __int128)a for an unconstrained __int128 a: a < 0 is a conversion error",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.u128, {{"a", k.i128}})};
           const Expr* e {k.cv(k.u128, k.pv(f, 0))};
           f->body = k.blk({k.ret(e)});
           k.done(f);
           k.fail("conversion", e->loc);
       });
    lc("conv_i128_to_u128_nonnegative", "(unsigned __int128)a for an __int128 a >= 0",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.u128, {{"a", k.i128}})};
           k.req(f, k.ge_c(k.F(f, 0), k.i128, "0"));
           f->body = k.blk({k.ret(k.cv(k.u128, k.pv(f, 0)))});
           k.done(f);
       });
    lc("conv_same_shape_is_identity", "unsigned -> unsigned of the same width needs nothing",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.u32, {{"u", k.u32}})};
           k.ens(f, k.eq(k.R(f), k.F(f, 0)));
           f->body = k.blk({k.ret(k.cv(k.u32, k.pv(f, 0)))});
           k.done(f);
       });
}

void define_bool_and_guards()
{
    lc("bool_conversions", "to_bool(a) is a != 0; bool_to_int(c) is 0 or 1",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}, {"b", k.i32}})};
           k.ens(f, k.lor(k.eq_c(k.R(f), k.i32, "0"), k.eq_c(k.R(f), k.i32, "1")));
           k.ens(f, k.eq(k.ne(k.R(f), k.num(k.i32, "0")), k.lt(k.F(f, 0), k.F(f, 1))));
           f->body = k.blk({k.chk(k.tb(k.num(k.i32, "5"))), k.chk(k.lnot(k.tb(k.num(k.i32, "0")))),
                            k.ret(k.bi(k.i32, k.lt(k.pv(f, 0), k.pv(f, 1))))});
           k.done(f);
       });
    lc("bool_to_int_wrong", "bool_to_int(true) is 1, not 2",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Stmt* s {k.chk(k.eq_c(k.bi(k.i32, k.yes()), k.i32, "2"))};
           f->body = k.blk({s});
           k.done(f);
           k.fail("check", s->loc);
       });
    lc("bool_params_and_results", "bool formals, locals and results",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.bl, {{"a", k.bl}, {"b", k.bl}})};
           k.ens(f, k.eq(k.R(f), k.lor(k.F(f, 0), k.F(f, 1))));
           Var* t {k.local(f, "t", k.bl)};
           f->body = k.blk({k.decl(t, k.lor(k.pv(f, 0), k.pv(f, 1))), k.ret(k.v(t))});
           k.done(f);
       });
    lc("and_guards_division", "a != 0 && 100 / a > 1: the division is evaluated only when a != 0",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.bl, {{"a", k.i32}})};
           f->body = k.blk({k.ret(k.land(k.ne(k.pv(f, 0), k.num(k.i32, "0")),
                                         k.gt(k.div(k.num(k.i32, "100"), k.pv(f, 0)), k.num(k.i32, "1"))))});
           k.done(f);
       });
    lc("or_guards_division", "a == 0 || 100 / a > 1",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.bl, {{"a", k.i32}})};
           f->body = k.blk({k.ret(k.lor(k.eq_c(k.pv(f, 0), k.i32, "0"),
                                        k.gt(k.div(k.num(k.i32, "100"), k.pv(f, 0)), k.num(k.i32, "1"))))});
           k.done(f);
       });
    lc("and_wrong_order", "100 / a > 1 && a != 0: the division comes first and is unguarded",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.bl, {{"a", k.i32}})};
           const Expr* d {k.div(k.num(k.i32, "100"), k.pv(f, 0))};
           f->body = k.blk({k.ret(k.land(k.gt(d, k.num(k.i32, "1")), k.ne(k.pv(f, 0), k.num(k.i32, "0"))))});
           k.done(f);
           k.fail("division-by-zero", d->loc);
       });
    lc("and_chain_guards", "a > 0 && a < 10 && 100 / a > 1",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.bl, {{"a", k.i32}})};
           const Expr* g {k.land(k.land(k.gt(k.pv(f, 0), k.num(k.i32, "0")), k.lt(k.pv(f, 0), k.num(k.i32, "10"))),
                                 k.gt(k.div(k.num(k.i32, "100"), k.pv(f, 0)), k.num(k.i32, "1")))};
           f->body = k.blk({k.ret(g)});
           k.done(f);
       });
    lc("cond_guards_branches", "a != 0 ? 100 / a : 0",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}})};
           f->body = k.blk({k.ret(k.cond(k.ne(k.pv(f, 0), k.num(k.i32, "0")), k.div(k.num(k.i32, "100"), k.pv(f, 0)),
                                         k.num(k.i32, "0")))});
           k.done(f);
       });
    lc("cond_wrong_branch", "a == 0 ? 100 / a : 0 divides in the wrong branch",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}})};
           const Expr* d {k.div(k.num(k.i32, "100"), k.pv(f, 0))};
           f->body = k.blk({k.ret(k.cond(k.eq_c(k.pv(f, 0), k.i32, "0"), d, k.num(k.i32, "0")))});
           k.done(f);
           k.fail("division-by-zero", d->loc);
       });
    lc("cond_else_branch_guard", "a == 0 ? 0 : 100 / a: the else branch is guarded by !c",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.i32, {{"a", k.i32}})};
           f->body = k.blk({k.ret(
               k.cond(k.eq_c(k.pv(f, 0), k.i32, "0"), k.num(k.i32, "0"), k.div(k.num(k.i32, "100"), k.pv(f, 0))))});
           k.done(f);
       });
    lc("unguarded_division_in_comparison", "100 / a > 1 alone",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.bl, {{"a", k.i32}})};
           const Expr* d {k.div(k.num(k.i32, "100"), k.pv(f, 0))};
           f->body = k.blk({k.ret(k.gt(d, k.num(k.i32, "1")))});
           k.done(f);
           k.fail("division-by-zero", d->loc);
       });
    lc("or_guard_does_not_cover_left", "100 / a > 1 || a == 0: the left operand is unguarded",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.bl, {{"a", k.i32}})};
           const Expr* d {k.div(k.num(k.i32, "100"), k.pv(f, 0))};
           f->body = k.blk({k.ret(k.lor(k.gt(d, k.num(k.i32, "1")), k.eq_c(k.pv(f, 0), k.i32, "0")))});
           k.done(f);
           k.fail("division-by-zero", d->loc);
       });
    lc("comparison_semantics", "signed and unsigned comparisons and equality",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.chk(k.lt(k.num(k.i32, "-1"), k.num(k.i32, "0"))),
                            k.chk(k.gt(k.num(k.u32, "4294967295"), k.num(k.u32, "0"))),
                            k.chk(k.le(k.num(k.i8, "-128"), k.num(k.i8, "-128"))),
                            k.chk(k.ge(k.num(k.i8, "127"), k.num(k.i8, "126"))),
                            k.chk(k.ne(k.num(k.i32, "1"), k.num(k.i32, "2"))), k.chk(k.eq(k.yes(), k.yes())),
                            k.chk(k.ne(k.yes(), k.no()))});
           k.done(f);
       });
    lc("comparison_wrong", "-1 < 0 is true, so check(-1 >= 0) fails",
       [](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           const Stmt* s {k.chk(k.ge(k.num(k.i32, "-1"), k.num(k.i32, "0")))};
           f->body = k.blk({s});
           k.done(f);
           k.fail("check", s->loc);
       });
}

} // namespace

// The rest of the cases are in selftest_cases2.inc, included here so that this file stays one translation unit.
namespace {
void define_calls_loops_and_more();
void define_rejections();
void define_side_effects();
void define_side_effect_rejections();
void define_calls_in_expressions();
void define_calls_in_expressions_rejections();
void define_bitwise();
void define_bitwise_or_xor_masks();
void define_bitwise_rejections();
void define_static_assertions();
void define_static_assertion_rejections();
void define_memory();
void define_memory_rejections();
void define_pointer_contracts();
void define_pointer_contract_rejections();
void define_loops_and_jumps();
void define_loops_and_jumps_rejections();
void define_sequencing();
void define_sequencing_rejections();
void define_pointer_cells();
void define_written_atoms();
void define_globals();
void define_init_markers();
void define_struct_objects();
void define_struct_values();
void define_struct_literals();
void define_struct_globals();
void define_heap_read_places();
void define_heap();
void define_heap_rejections();
void define_heap_memory();
void define_partnerless_atoms();
void define_owning_locals();
void define_owning_loops();
void define_owning_loops_audit2();
void define_block_guards_and_vlibc_sites();
void define_owning_fields();
void define_owning_leaves();
void define_loop_limits_l1();
void define_loop_limits_f();
void define_loop_limits_l2();
void define_not_invalidating();
void define_not_invalidating_rejections();
void define_marked_fields();
void define_arrays_rejected_until_part_b();
void define_arrays_lowering();
void define_ranges_lowering();
void define_range_calls();
void define_range_loops();
void define_range_markers();
void define_quantifiers();
void define_quantifier_loops();
} // namespace

#include "selftest_cases2.inc"
#include "selftest_cases3.inc"
#include "selftest_cases4.inc"
#include "selftest_cases5.inc"
#include "selftest_cases6.inc"
#include "selftest_cases7.inc"
#include "selftest_cases8.inc"
#include "selftest_cases9.inc"
#include "selftest_cases10.inc"
#include "selftest_cases11.inc"
#include "selftest_cases12.inc"
#include "selftest_cases13.inc"
#include "selftest_cases14.inc"
#include "selftest_cases15.inc"
#include "selftest_cases16.inc"
#include "selftest_cases17.inc"
#include "selftest_cases18.inc"
#include "selftest_cases19.inc"
#include "selftest_cases20.inc"
#include "selftest_cases21.inc"
#include "selftest_cases22.inc"
#include "selftest_cases23.inc"
#include "selftest_cases24.inc"
#include "selftest_cases25.inc"
#include "selftest_cases26.inc"
#include "selftest_cases27.inc"
#include "selftest_cases28.inc"
#include "selftest_cases29.inc"
#include "selftest_cases30.inc"
#include "selftest_cases31.inc"
#include "selftest_cases32.inc"
#include "selftest_cases33.inc"
#include "selftest_cases34.inc"
#include "selftest_cases35.inc"
#include "selftest_cases36.inc"
#include "selftest_cases37.inc"
#include "selftest_cases38.inc"
#include "selftest_cases39.inc"
#include "selftest_cases40.inc"
#include "selftest_cases41.inc"
#include "selftest_cases42.inc"
#include "selftest_cases43.inc"
#include "selftest_cases44.inc"
#include "selftest_cases45.inc"
#include "selftest_cases46.inc"
#include "selftest_cases47.inc"
#include "selftest_cases48.inc"
#include "selftest_cases49.inc"
#include "selftest_cases50.inc"
#include "selftest_cases51.inc"
#include "selftest_cases52.inc"
#include "selftest_cases53.inc"
#include "selftest_cases54.inc"
#include "selftest_cases55.inc"
#include "selftest_cases56.inc"
#include "selftest_cases57.inc"
#include "selftest_cases58.inc"
#include "selftest_cases59.inc"
#include "selftest_cases60.inc"
#include "selftest_cases61.inc"
#include "selftest_cases62.inc"
#include "selftest_cases63.inc"
#include "selftest_cases64.inc"
#include "selftest_cases65.inc"
#include "selftest_cases66.inc"
#include "selftest_cases67.inc"
#include "selftest_cases68.inc"
#include "selftest_cases69.inc"
#include "selftest_cases70.inc"
#include "selftest_cases71.inc"
#include "selftest_cases72.inc"
#include "selftest_cases73.inc"
#include "selftest_cases74.inc"
#include "selftest_cases75.inc"
#include "selftest_cases76.inc"
#include "selftest_cases77.inc"
#include "selftest_cases78.inc"
#include "selftest_cases79.inc"
#include "selftest_cases80.inc"
#include "selftest_cases81.inc"
#include "selftest_cases82.inc"
#include "selftest_cases83.inc"
#include "selftest_cases84.inc"
#include "selftest_cases85.inc"
#include "selftest_cases86.inc"
#include "selftest_cases90.inc"
#include "selftest_cases91.inc"
#include "selftest_cases92.inc"
#include "selftest_cases95.inc"
#include "selftest_cases96.inc"
#include "selftest_cases97.inc"
#include "selftest_cases100.inc"
#include "selftest_cases101.inc"
#include "selftest_cases102.inc"
#include "selftest_cases103.inc"
#include "selftest_cases104.inc"
#include "selftest_cases105.inc"
#include "selftest_cases106.inc"
#include "selftest_cases107.inc"
#include "selftest_cases108.inc"
#include "selftest_cases109.inc"
#include "selftest_cases110.inc"
#include "selftest_cases111.inc"
#include "selftest_cases112.inc"
#include "selftest_cases114.inc"
#include "selftest_cases118.inc"
#include "selftest_cases113.inc"
#include "selftest_cases115.inc"
#include "selftest_cases116.inc"
#include "selftest_cases117.inc"
#include "selftest_cases125.inc"
#include "selftest_cases119.inc"
#include "selftest_cases120.inc"
#include "selftest_cases121.inc"
#include "selftest_cases122.inc"
#include "selftest_cases123.inc"
#include "selftest_cases124.inc"

namespace {

// ---- running ------------------------------------------------------------------------------------------------------

struct MapRow
{
    int vpr_line {0};
    std::string id;
    std::string category;
    std::string file;
    std::string msg;
    int line {0};
    int note_line {-1}; // -1: no note
};

std::vector<MapRow> parse_map(const std::string& text)
{
    std::vector<MapRow> rows;
    std::istringstream in(text);
    std::string l;
    while (std::getline(in, l))
    {
        std::vector<std::string> f;
        size_t p {0U};
        while (true)
        {
            size_t q {l.find('\t', p)};
            f.push_back(l.substr(p, q == std::string::npos ? std::string::npos : q - p));
            if (q == std::string::npos)
            {
                break;
            }
            p = q + 1U;
        }
        if (f.size() < 7U)
        {
            continue;
        }
        MapRow r;
        r.vpr_line = std::stoi(f[0U]);
        r.id = f[1U];
        r.category = f[2U];
        r.file = f[3U];
        r.line = std::stoi(f[4U]);
        r.msg = f[6U];
        if (f.size() >= 8U)
        {
            const size_t a {f[7U].find(':')};
            const size_t b {a == std::string::npos ? a : f[7U].find(':', a + 1U)};
            if (b != std::string::npos)
            {
                r.note_line = std::stoi(f[7U].substr(a + 1U, b - a - 1U));
            }
        }
        rows.push_back(r);
    }
    return rows;
}

const char* harness_category(const std::string& viper_id)
{
    static const std::map<std::string, const char*> t {
        {"assert.failed", "assert"},
        {"call.precondition", "precondition"},
        // record 0075 item 6: the application of `str_fz_<field>` that binds a string argument's ghost length (scripts/run_tests.py's `_VIPER_ERRORS`: "Precondition of function ... might not hold.")
        {"application.precondition", "precondition"},
        {"postcondition.violated", "postcondition"},
        {"invariant.not.established", "invariant-entry"},
        {"invariant.not.preserved", "invariant-preserved"},
        {"not.wellformed", "wellformedness"},
        // record 0077 item 12 (K2): the rows that Silicon's own error of a `fold`, a `package` and an `apply` carries (scripts/run_tests.py's `_VIPER_ERRORS`)
        {"fold.failed", "fold"},
        {"package.failed", "package"},
        {"apply.failed", "apply"},
        {"termination.failed", "termination"},
        // record 0074 item 20: the second row of an instance measure's `decreases` line
        {"predicateinstance.no.access", "termination"}};
    // a marked range row's id is written `<id>[<reason>]` (decision 0059 item 7): the harness category is the id's
    auto it {t.find(viper_id.substr(0U, viper_id.find('[')))};
    return it == t.end() ? nullptr : it->second;
}

// Record 0065 item 11 (Part X): the `permission` row before a call that passes, or a `return` that returns, a structure pointer.  The row holds in every case written before it (the pointer
// the case passes is well-formed: it verified before the row existed, where Silicon's own check stood in its place), so an expectation that names no message does not count it: the
// older cases' `fail(...)` counts are the rows that were there.  A case that expects the row names its message.
bool is_struct_pointer_row(const MapRow& r)
{
    // the row's two messages are `passes <pointer>, which may ...` and `returns <pointer>, which may ...`: the key is the whole shape, so a later row that only holds the phrase is counted
    static const std::string tail {", which may point outside the structures this function holds"};
    return r.category == "permission" && (r.msg.rfind("passes ", 0U) == 0U || r.msg.rfind("returns ", 0U) == 0U) &&
           r.msg.size() >= tail.size() && r.msg.compare(r.msg.size() - tail.size(), tail.size(), tail) == 0;
}

// A lowering case's description is the first line of its `.vpr` (`// <description>`), and scripts/run_tests.py reads every comment line of a test's leading
// block that starts with a header key as a header line (its `_EXPECT_RE`, `_MODE_RE`, `_TWIN_RE`, `_TWIN_EXEMPT_RE`, `_FE_OPTIONS_RE`, `_C_ONLY_RE`, `_VERIFY_OPTIONS_RE`,
// `_TIMEOUT_RE`, and `_VERIFY_OPTIONS_NEAR_RE` for a line that nearly spells `verify-options:`): a description that begins with a key made 18 cases refuse to run in
// Silicon (`twin:` does not apply to .vpr files; the Linux nightly 50490091122).  Returns the problem, or "".
std::string description_problem(const std::string& doc)
{
    if (doc.find_first_of("\r\n") != std::string::npos)
    {
        return "the description has a line break: only its first line would be a comment in the .vpr";
    }
    static const std::vector<std::string> keys {
        "expect", "mode", "twin", "twin-exempt", "cerastes-fe-options", "c-only", "verify-options", "timeout"};
    // the harness strips the line and matches `//\s*<key>:`; the description follows `// `, so its leading blanks are the key's `\s*`
    const size_t first {doc.find_first_not_of(" \t")};
    const std::string rest {first == std::string::npos ? std::string {} : doc.substr(first)};
    for (const std::string& key : keys)
    {
        if (rest.compare(0U, key.size() + 1U, key + ":") == 0)
        {
            return "the description starts with the header key `" + key +
                   ":`, which scripts/run_tests.py reads as a header line of the .vpr; reword it (for example `the twin: ...`)";
        }
    }
    static const std::regex nearly {R"(^verify[-_ ]?options?\b)", std::regex::icase};
    if (std::regex_search(rest, nearly))
    {
        return "the description starts like the `verify-options:` directive, which scripts/run_tests.py reads as a header error in a .vpr";
    }
    return {};
}

bool run_lowering_case(const Case& c, const std::string& dir, std::string& problem)
{
    if (const std::string why {description_problem(c.doc)}; !why.empty())
    {
        problem = why;
        return false;
    }
    Kit k;
    c.build(k);
    // record 0077 item 7: as the driver does, before check_program (nothing is placed in a program without a kept walk)
    place_give_backs(k.prog);
    std::vector<Diag> diags {check_program(k.prog)};
    if (!diags.empty())
    {
        problem = "check_program rejected the program: " + diags[0U].reason + " (line " +
                  std::to_string(diags[0U].loc.line) + ")";
        return false;
    }
    LowerResult lr {lower_program(k.prog, k.lower_options)};
    if (!lr.errors.empty())
    {
        problem = "lowering reported: " + lr.errors[0U].reason;
        return false;
    }
    cerastes::viper::Emitted first {cerastes::viper::emit(lr.program)};
    const std::vector<MapRow> rows {parse_map(first.map)};
    // mutation testing (record 0065 Part C): with CERASTES_SELFTEST_SKIP_TEXT the emitted text is not checked, so that the case is written and Silicon gives the verdict of a mutant
    for (const auto& check : k.text_checks)
    {
        const char* skip {std::getenv("CERASTES_SELFTEST_SKIP_TEXT")};
        if (skip != nullptr && *skip != '\0')
        {
            break;
        }
        if (const std::string why {check(first.vpr)}; !why.empty())
        {
            problem = "the emitted Viper: " + why;
            return false;
        }
    }
    if (std::getenv("CERASTES_SELFTEST_DUMP") != nullptr)
    { // debugging aid: keep the program of a case whose expectations do not match
        std::ofstream(dir + "/" + c.name + ".dump.vpr", std::ios::binary | std::ios::trunc) << first.vpr;
        std::ofstream(dir + "/" + c.name + ".dump.map", std::ios::binary | std::ios::trunc) << first.map;
    }
    // Which Viper lines must fail.
    // (relative vpr line, the expectation text `<harness category>:<Silicon reason>`)
    std::vector<std::pair<int, std::string>> fails;
    for (const Expect& e : k.expects)
    {
        std::vector<const MapRow*> hits;
        for (const MapRow& r : rows)
        {
            if (r.category == e.category && r.line == e.line && (e.viper_id.empty() || r.id == e.viper_id) &&
                (e.msg.empty() || r.msg.find(e.msg) != std::string::npos) &&
                (e.note_line < 0 || r.note_line == e.note_line) && (!e.msg.empty() || !is_struct_pointer_row(r)))
            {
                hits.push_back(&r);
            }
        }
        if (hits.size() != e.count)
        {
            problem = "expected " + std::to_string(e.count) + " check(s) of category " + e.category + " at line " +
                      std::to_string(e.line) + " in the position map, found " + std::to_string(hits.size());
            for (size_t hi {0U}; hi < hits.size() && hi < 40U; ++hi)
            {
                problem += "\n    [" + std::to_string(hi) + "] vpr line " + std::to_string(hits[hi]->vpr_line) + " " +
                           hits[hi]->id + ": " + hits[hi]->msg;
            }
            return false;
        }
        for (size_t hi {0U}; hi < hits.size(); ++hi)
        {
            const MapRow* r {hits[hi]};
            if (e.only_hit >= 0 && static_cast<size_t>(e.only_hit) != hi)
            {
                continue;
            }
            const char* hc {harness_category(r->id)};
            if (hc == nullptr)
            {
                problem = "no harness category for Viper error id " + r->id;
                return false;
            }
            // The reason Silicon gives: a marked range row's own (decision 0059 item 7, written in its id as `<id>[<reason>]`), else the failed assertion's.
            const size_t open {r->id.find('[')};
            std::string reason {"assertion.false"};
            if (open != std::string::npos && r->id.back() == ']')
            {
                reason = r->id.substr(open + 1U, r->id.size() - open - 2U);
            }
            else if (r->id == "predicateinstance.no.access")
            {
                reason = "insufficient.permission";
            }
            else if (std::string(hc) == "termination")
            {
                reason = "tuple.false";
            }
            if (const auto given {k.reasons.find({e.category, e.line})}; given != k.reasons.end())
            {
                reason = given->second;
            }
            for (size_t rep {0U}; rep < e.repeat; ++rep)
            {
                fails.emplace_back(r->vpr_line, std::string(hc) + ":" + reason);
            }
        }
    }
    for (const Kit::RowCount& want : k.row_counts)
    {
        size_t n {0U};
        for (const MapRow& r : rows)
        {
            if (r.category == want.category && r.line == want.line)
            {
                ++n;
            }
        }
        if (n != want.count)
        {
            problem = "expected " + std::to_string(want.count) + " position-map row(s) of category " + want.category +
                      " at line " + std::to_string(want.line) + ", found " + std::to_string(n);
            return false;
        }
    }
    for (const auto& [msg, note] : k.map_notes)
    {
        bool found {false};
        for (const MapRow& r : rows)
        {
            if (r.msg.find(msg) == std::string::npos)
            {
                continue;
            }
            found = true;
            if (r.note_line != note)
            {
                problem = "a message containing \"" + msg + "\" has its note at line " + std::to_string(r.note_line) +
                          ", not " + std::to_string(note);
                return false;
            }
        }
        if (!found)
        {
            problem = "the position map has no message containing \"" + msg + "\"";
            return false;
        }
    }
    for (const std::string& msg : k.map_forbids)
    {
        for (const MapRow& r : rows)
        {
            if (r.msg.find(msg) != std::string::npos)
            {
                problem = "the position map has a message containing \"" + msg + "\"";
                return false;
            }
        }
    }
    for (const auto& [category, msg] : k.map_requires)
    {
        bool found {false};
        for (const MapRow& r : rows)
        {
            found = found || (r.category == category && r.msg.find(msg) != std::string::npos);
        }
        if (!found)
        {
            problem =
                "the position map has no row of category " + category + " with a message containing \"" + msg + "\"";
            return false;
        }
    }
    std::sort(fails.begin(), fails.end());
    // The header: one doc line, then the expectations; its length shifts every line.
    const size_t header_lines {1U + std::max<size_t>(fails.size(), 1U)};
    std::string header {"// " + c.doc + "\n"};
    if (fails.empty())
    {
        header += "// expect: verified\n";
    }
    for (const auto& f : fails)
    {
        header +=
            "// expect: error " + f.second + " @ L" + std::to_string(f.first + static_cast<int>(header_lines)) + "\n";
    }
    // `// expect:` lines must come first in the leading comment block? The harness reads the whole block.
    cerastes::viper::EmitOptions eo;
    eo.header = header;
    cerastes::viper::Emitted out {cerastes::viper::emit(lr.program, eo)};
    for (const auto& [suffix, text] : {std::pair<const char*, const std::string&> {".vpr", out.vpr},
                                       std::pair<const char*, const std::string&> {".vpr.map", out.map}})
    {
        const std::string path {dir + "/" + c.name + suffix};
        std::ofstream f(path, std::ios::binary | std::ios::trunc);
        f << text;
        f.flush();
        if (!f)
        {
            problem = "cannot write " + path;
            return false;
        }
    }
    return true;
}

} // namespace

int main(int argc, char** argv)
{
    if (argc != 2)
    {
        std::fprintf(stderr, "usage: cerastes-vir-selftest <output-dir>\n");
        return 2;
    }
    const std::string dir {argv[1]};
    // record 0086 item 10 (e): an option is no directory name, and this program takes none
    if (!dir.empty() && dir.front() == '-')
    {
        std::fprintf(
            stderr,
            "cerastes-vir-selftest: the output directory %s starts with `-`; this program takes no option (write ./%s "
            "for a directory of that name)\n",
            dir.c_str(), dir.c_str());
        return 2;
    }
    {
        std::error_code ec;
        std::filesystem::create_directories(dir, ec);
        if (ec || !std::filesystem::is_directory(dir))
        {
            std::fprintf(stderr, "cerastes-vir-selftest: cannot create the output directory %s\n", dir.c_str());
            return 2;
        }
    }
    define_arithmetic();
    define_shifts();
    define_conversions();
    define_bool_and_guards();
    define_calls_loops_and_more();
    define_rejections();
    define_side_effects();
    define_side_effect_rejections();
    define_calls_in_expressions();
    define_calls_in_expressions_rejections();
    define_bitwise();
    define_bitwise_or_xor_masks();
    define_bitwise_rejections();
    define_static_assertions();
    define_static_assertion_rejections();
    define_memory();
    define_memory_rejections();
    define_pointer_contracts();
    define_pointer_contract_rejections();
    define_loops_and_jumps();
    define_loops_and_jumps_rejections();
    define_sequencing();
    define_sequencing_rejections();
    define_pointer_cells();
    define_written_atoms();
    define_globals();
    define_init_markers();
    define_struct_objects();
    define_struct_values();
    define_struct_literals();
    define_struct_globals();
    define_heap_read_places();
    define_heap();
    define_heap_rejections();
    define_heap_memory();
    define_partnerless_atoms();
    define_owning_locals();
    define_owning_loops();
    define_owning_loops_audit2();
    define_block_guards_and_vlibc_sites();
    define_vlibc_heap();
    define_owning_fields();
    define_owning_leaves();
    define_loop_limits_l1();
    define_loop_limits_f();
    define_loop_limits_l2();
    define_not_invalidating();
    define_not_invalidating_rejections();
    define_marked_fields();
    define_arrays_rejected_until_part_b();
    define_arrays_lowering();
    define_ranges_lowering();
    define_range_calls();
    define_range_loops();
    define_range_markers();
    define_quantifiers();
    define_quantifier_loops();
    define_pure_functions();
    define_pure_contract_applications();
    define_pure_loop_applications();
    define_pure_function_rejections();
    define_arrays_in_storage_rejections();
    define_array_globals();
    define_member_arrays();
    define_struct_array_values();
    define_array_literals();
    define_aggregate_element_guards();
    define_restrict_backstop_cases();
    define_struct_range_cases();
    define_member_struct_array_cases();
    define_global_struct_array_cases();
    define_audit_c1_cases();
    define_audit_c1_site_cases();
    define_audit_c2c_binder_cases();
    define_part_d_load_cases();
    define_part_d_heap_cases();
    define_part_d_reject_cases();
    define_part_d_marker_cases();
    define_array_of_structures_lowering();
    define_array_of_structures_loops();
    define_array_of_structures_pairs_and_copies();
    define_part_e_pointer_to_array_rejections();
    define_part_e_value_rejections();
    define_part_e_local_matrix_cases();
    define_part_e_local_matrix_rejections();
    define_part_e_row_guard_cases();
    define_part_e_row_parameter_code_cases();
    define_part_e_row_parameter_contract_cases();
    define_part_e_row_range_cases();
    define_part_e_row_pairing_cases();
    define_part_e_row_body_cases();
    define_part_e_loop_cases();
    define_part_e_global_matrix_cases();
    define_part_e_matrix_member_cases();
    define_part_e_matrix_member_refusals();
    define_part_e_matrix_member_contract_cases();
    define_part_e_struct_array_leaf_cases();
    define_part_e_struct_array_leaf_range_cases();
    define_part_e_nested_matrix_cases();
    define_part_e_struct_array_leaf_global_cases();
    define_part_e_member_struct_array_leaf_cases();
    define_part_e_member_struct_array_leaf_refusals();
    define_part_e_global_member_struct_array_leaf_cases();
    define_part_e_struct_array_leaf_unreached_cases();
    define_part_e_struct_array_leaf_copy_cases();
    define_part_e_member_struct_array_leaf_copy_cases();
    define_part_e_struct_array_leaf_sequencer_cases();
    define_part_e_audit_e3a_cases();
    define_part_e_deep_value_cases();
    define_part_e_deep_copy_cases();
    define_part_e_reads_reads_call_cases();
    define_part_e_split_matrix_cases();
    define_three_dim_local_cube_cases();
    define_three_dim_local_cube_call_cases();
    define_three_dim_local_cube_loop_cases();
    define_three_dim_local_cube_sequencing_cases();
    define_three_dim_local_wmat_cases();
    define_three_dim_local_wmat_call_cases();
    define_three_dim_wmat_refusals();
    define_three_dim_wmat_value_refusals();
    define_three_dim_matrix_parameter_code_cases();
    define_three_dim_matrix_parameter_contract_cases();
    define_three_dim_matrix_parameter_range_cases();
    define_three_dim_matrix_parameter_loop_cases();
    define_three_dim_wmat_other_shape_cases();
    define_three_dim_matrix_parameter_pairing_cases();
    define_three_dim_matrices_against_rows_cases();
    define_three_dim_local_wmat_loop_cases();
    define_three_dim_cell_in_loop_invariant_cases();
    define_three_dim_cell_type_cases();
    define_three_dim_wmat_family_cases();
    define_three_dim_wmat_sequencing_cases();
    define_three_dim_wmat_use_refusals();
    define_part_w_witness_cases();
    define_e2a_cases();
    define_e2b_cases();
    define_e2x_cases();
    define_e2x2_cases();
    define_e2d3_cases();
    define_e2c0_check_cases();
    define_e2c0b_cases();
    define_e2c1_cases();
    define_e2c3b1_cases();
    define_e2c3r_cases();
    define_e2c3b2_cases();
    define_e2c3g1_cases();
    define_e2c3b3_cases();
    define_e2c3b4_cases();
    define_e2c4_cases();
    define_e2c4b_cases();
    define_e2cb_cases();
    define_e2cf_cases();
    define_h1a_cases();
    define_h1c_cases();
    define_s11a_cases();
    define_s11b_cases();
    define_s16a_cases();
    define_s16b_cases();
    define_predicate_cases();
    define_getter_cases();
    define_predicate_body_cases();
    define_recursive_getter_cases();
    define_predicate_loop_cases();
    define_list_plumbing_cases();
    define_list_end_to_end_cases();
    define_list_part_b_cases();
    define_list_part_c_cases();
    define_node_plumbing_cases();
    define_tree_recursion_cases();
    define_tree_recursion_check_cases();
    define_part_l_cases();
    define_node_definition_cases();
    define_part_c_cases();
    define_part_p_cases();
    define_seq_plumbing_cases();
    define_seq_a3_cases();
    define_seqb_cases();
    define_ghost_cases();
    define_lemma_cases();
    define_part_m_cases();
    define_str_cases();
    define_negq_cases();
    define_lit_cases();
    define_ro_cases();
    define_hc_cases();
    define_ma_cases();
    define_mb_cases();
    define_pe_cases();
    define_mc_cases();
    define_s16c_cases();
    define_fnptr_cases();
    define_fnptr_predicate_cases();
    define_fnptr_str_cases();
    define_fnptr_array_cases();
    define_fnptr_kconst_cases();
    define_place_instance_cases();
    define_local_instance_cases();
    define_ref_loop_cases();
    define_ref_place_loop_cases();
    define_s12_cases();
    define_fnptr_table_param_cases();
    define_two_instance_cases();
    define_static_leaks();
    define_s13f_cases();
    define_s13v_cases();
    define_s14k_cases();
    define_s14c_cases();
    define_s14f_cases();
    define_s1421_cases();
    define_sq_cases();
    define_cof_cases();
    define_cstl_cases();
    define_rosg1_cases();
    define_ro7_cases();
    define_least_cases();
    define_fqk_cases();
    define_fqm_cases();
    define_fqm_code_cases();
    define_s18u_cases();
    define_s18u_check_rejections();
    define_const_mem_written_cases();
    define_s15s4_str_cases();
    define_s15s4_ptr_cases();
    define_const_mem_cases();
    define_const_arr_cases();
    define_loop_keep_cases();
    define_const_arr_rejections();
    define_fqg_cases();
    define_fqc_cases();
    define_looplst_cases();
    define_order_of_members_cases();
    define_order_of_members_rejections();
    define_lend_cases();
    define_quantifier_position_cases();
    define_loop_below_cases();
    define_loopshare_cases();
    define_taken_owner_sites();
    define_owner_field_site_rejections();
    define_loopshare_heap_cases();
    define_siteread_cases();
    int bad {0};
    for (const Case& c : lowering_cases())
    {
        std::string problem;
        if (!run_lowering_case(c, dir, problem))
        {
            std::fprintf(stderr, "FAIL (lowering) %s: %s\n", c.name.c_str(), problem.c_str());
            ++bad;
        }
    }
    for (const Reject& r : reject_cases())
    {
        Kit k;
        if (std::getenv("CERASTES_CASE_TRACE") != nullptr)
        {
            std::fprintf(stderr, "CASE %s\n", r.name.c_str());
        } // TRACE-TEMP
        r.build(k);
        // record 0077 item 7: as the driver does
        place_give_backs(k.prog);
        if (k.after_place)
        {
            k.after_place();
        }
        const std::vector<Diag> d {check_program(k.prog)};
        if (r.where == Reject::Where::Raw)
        {
            if (d.empty())
            {
                std::fprintf(
                    stderr, "FAIL (raw lowering) %s: check_program accepts the program, so it is not a backstop case\n",
                    r.name.c_str());
                ++bad;
                continue;
            }
            k.lower_options.skip_check = true;
            const LowerResult lr {lower_program(k.prog, k.lower_options)};
            bool ok {false};
            for (const Diag& x : lr.errors)
            {
                if (x.reason.find(r.must_contain) != std::string::npos)
                {
                    ok = true;
                }
            }
            if (!ok)
            {
                std::fprintf(stderr,
                             "FAIL (raw lowering) %s: expected an internal error containing \"%s\", got %zu: %s\n",
                             r.name.c_str(), r.must_contain.c_str(), lr.errors.size(),
                             lr.errors.empty() ? "(none)" : lr.errors[0U].reason.c_str());
                ++bad;
            }
            continue;
        }
        if (r.where == Reject::Where::Check)
        {
            bool ok {false};
            for (const Diag& x : d)
            {
                if (x.reason.find(r.must_contain) != std::string::npos)
                {
                    ok = true;
                }
            }
            if (!ok)
            {
                std::fprintf(stderr, "FAIL (rejection) %s: expected a diagnostic containing \"%s\", got %zu: %s\n",
                             r.name.c_str(), r.must_contain.c_str(), d.size(),
                             d.empty() ? "(none)" : d[0U].reason.c_str());
                ++bad;
            }
            continue;
        }
        if (!d.empty())
        {
            std::fprintf(stderr, "FAIL (rejection) %s: check_program rejected the program: %s\n", r.name.c_str(),
                         d[0U].reason.c_str());
            ++bad;
            continue;
        }
        const LowerResult lr {lower_program(k.prog, k.lower_options)};
        const std::vector<Diag>& got {r.where == Reject::Where::Lower ? lr.rejections : lr.errors};
        bool ok {false};
        for (const Diag& x : got)
        {
            if (x.reason.find(r.must_contain) != std::string::npos)
            {
                ok = true;
            }
        }
        // A refused program is refused for that reason alone: a rejection leaves no internal error behind, and an internal error no rejection.
        const std::vector<Diag>& other {r.where == Reject::Where::Lower ? lr.errors : lr.rejections};
        if (!ok || !other.empty())
        {
            // every message, so that a case that reaches a later site than it names shows which
            std::string all {got.empty() ? "(none)" : ""};
            for (const Diag& x : got)
            {
                all += (all.empty() ? "" : " || ") + x.reason;
            }
            std::fprintf(stderr, "FAIL (%s) %s: expected a %s containing \"%s\", got %zu: %s%s\n",
                         r.where == Reject::Where::Lower ? "lowering rejection" : "lowering hook", r.name.c_str(),
                         r.where == Reject::Where::Lower ? "rejection" : "internal error", r.must_contain.c_str(),
                         got.size(), all.c_str(), other.empty() ? "" : " (and the other kind too)");
            ++bad;
        }
    }
    bad += check_array_views();
    bad += check_leaf_paths();
    bad += check_value_cells();
    bad += check_pointer_update_assigned_params();
    bad += check_range_offsets();
    bad += check_predicate_emit();
    bad += check_sequence_plumbing();
    // audit round C-b, F3: a run with the emitted-text checks skipped is a mutation run, never a pass
    const char* skipped {std::getenv("CERASTES_SELFTEST_SKIP_TEXT")};
    const bool text_skipped {skipped != nullptr && *skipped != '\0'};
    std::printf("cerastes-vir-selftest: %zu lowering cases written to %s, %zu rejection cases checked, %d problems%s\n",
                lowering_cases().size(), dir.c_str(), reject_cases().size(), bad,
                text_skipped
                    ? "; THE TEXT CHECKS WERE SKIPPED (CERASTES_SELFTEST_SKIP_TEXT is set): this run is NOT a pass"
                    : "");
    return bad == 0 && !text_skipped ? 0 : 1;
}
