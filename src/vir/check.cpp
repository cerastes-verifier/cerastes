// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#include "check.h"

#include <algorithm>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <vector>
#include <string>
#include <unordered_set>
#include <utility>

#include "dec.h"

namespace cerastes::vir {
namespace {

// A tiny constant evaluator for the condition of a `do ... while (0)` (LoopForm::DoOnce): lowering runs that body exactly
// once, so the checker refuses a condition that is not false.  Values are host integers, so only types of at most 64 bits
// are evaluated; anything it cannot evaluate exactly (division by zero, a result outside its type or an overflow of the
// host integer, a shift, a call, a variable) is "unknown".  A DoOnce is rejected only if its condition reads a variable or
// calls, or folds cleanly to a non-zero value; an unknown constant is accepted, because lowering asserts the condition's
// obligations after the body and then `assert !c` as an internal check.
struct ConstVal
{
    bool ok {false};
    bool is_bool {false};
    __int128 v {0};
};

ConstVal unknown()
{
    return ConstVal {};
}
ConstVal int_val(__int128 v)
{
    return ConstVal {true, false, v};
}
ConstVal bool_val(bool b)
{
    return ConstVal {true, true, b ? 1 : 0};
}

bool fits(__int128 v, const Type& t)
{
    // An enumeration's values are its value range, not its bits (decision 0018): left "unknown" here, which only makes a
    // `DoOnce` condition unknown (accepted, and guarded by lowering).
    // (nor has a pointer to a function a range: record 0076)
    if (!t.is_int() || t.int_type->bits > 64 || t.int_type->is_enum || t.int_type->is_fn)
    {
        return false;
    }
    const int bits {t.int_type->bits};
    const __int128 one {1};
    if (t.int_type->is_signed)
    {
        return v >= -(one << (bits - 1)) && v <= (one << (bits - 1)) - 1;
    }
    return v >= 0 && v <= (one << bits) - 1;
}

ConstVal eval_const(const Expr& e)
{
    auto sub = [&](const Expr* x)
    {
        return x != nullptr ? eval_const(*x) : unknown();
    };
    switch (e.kind)
    {
        case Expr::Kind::Const:
        {
            if (e.type.is_bool())
            {
                return bool_val(e.value == "true");
            }
            if (!e.type.is_int() || !dec::valid(e.value) || e.value.size() > 30U)
            {
                return unknown();
            }
            __int128 v {0};
            const bool neg {dec::negative(e.value)};
            for (size_t i {static_cast<size_t>(neg ? 1 : 0)}; i < e.value.size(); ++i)
            {
                v = v * 10 + (e.value[i] - '0');
            }
            v = neg ? -v : v;
            return fits(v, e.type) ? int_val(v) : unknown();
        }
        case Expr::Kind::ReportAt:
            return sub(e.a);
        case Expr::Kind::ToBool:
        {
            ConstVal a {sub(e.a)};
            return a.ok && !a.is_bool ? bool_val(a.v != 0) : unknown();
        }
        case Expr::Kind::BoolToInt:
        {
            ConstVal a {sub(e.a)};
            return a.ok && a.is_bool && fits(a.v, e.type) ? int_val(a.v) : unknown();
        }
        case Expr::Kind::Convert:
        {
            ConstVal a {sub(e.a)};
            return a.ok && !a.is_bool && fits(a.v, e.type) ? int_val(a.v) : unknown();
        }
        case Expr::Kind::Unary:
        {
            ConstVal a {sub(e.a)};
            if (!a.ok)
            {
                return unknown();
            }
            if (e.uop == UnaryOp::Not)
            {
                return a.is_bool ? bool_val(a.v == 0) : unknown();
            }
            if (a.is_bool)
            {
                return unknown();
            }
            if (e.uop == UnaryOp::BitNot)
            {
                // Decision 0023 item 6: -v - 1 (signed), hi - v (unsigned), never C++'s `~` on the __int128; 128-bit types are unknown.
                if (!e.type.is_int() || e.type.int_type->bits > 64 || e.type.int_type->is_enum)
                {
                    return unknown();
                }
                const __int128 one {1};
                const int bits {e.type.int_type->bits};
                const __int128 r {e.type.int_type->is_signed ? -a.v - 1 : ((one << bits) - 1) - a.v};
                return fits(r, e.type) ? int_val(r) : unknown();
            }
            const __int128 r {e.uop == UnaryOp::Neg ? -a.v : a.v};
            return fits(r, e.type) ? int_val(r) : unknown();
        }
        case Expr::Kind::Cond:
        {
            ConstVal c {sub(e.a)};
            if (!c.ok || !c.is_bool)
            {
                return unknown();
            }
            return sub(c.v != 0 ? e.b : e.c);
        }
        case Expr::Kind::Binary:
        {
            ConstVal a {sub(e.a)};
            if (!a.ok)
            {
                return unknown();
            }
            if (e.bop == BinaryOp::LAnd || e.bop == BinaryOp::LOr)
            {
                if (!a.is_bool)
                {
                    return unknown();
                }
                if (e.bop == BinaryOp::LAnd && a.v == 0)
                {
                    return bool_val(false);
                }
                if (e.bop == BinaryOp::LOr && a.v != 0)
                {
                    return bool_val(true);
                }
                ConstVal b {sub(e.b)};
                return b.ok && b.is_bool ? bool_val(b.v != 0) : unknown();
            }
            ConstVal b {sub(e.b)};
            if (!b.ok || a.is_bool != b.is_bool)
            {
                return unknown();
            }
            if (e.bop == BinaryOp::Eq)
            {
                return bool_val(a.v == b.v);
            }
            if (e.bop == BinaryOp::Ne)
            {
                return bool_val(a.v != b.v);
            }
            if (a.is_bool)
            {
                return unknown();
            }
            switch (e.bop)
            {
                case BinaryOp::Lt:
                    return bool_val(a.v < b.v);
                case BinaryOp::Le:
                    return bool_val(a.v <= b.v);
                case BinaryOp::Gt:
                    return bool_val(a.v > b.v);
                case BinaryOp::Ge:
                    return bool_val(a.v >= b.v);
                case BinaryOp::Add:
                    return fits(a.v + b.v, e.type) ? int_val(a.v + b.v) : unknown();
                case BinaryOp::Sub:
                    return fits(a.v - b.v, e.type) ? int_val(a.v - b.v) : unknown();
                case BinaryOp::Mul:
                {
                    __int128 r;
                    if (__builtin_mul_overflow(a.v, b.v, &r))
                    {
                        return unknown(); // two large unsigned 64-bit operands
                    }
                    return fits(r, e.type) ? int_val(r) : unknown();
                }
                case BinaryOp::Div:
                    return b.v != 0 && fits(a.v / b.v, e.type) ? int_val(a.v / b.v) : unknown();
                case BinaryOp::Rem:
                    return b.v != 0 && fits(a.v % b.v, e.type) ? int_val(a.v % b.v) : unknown();
                // Decision 0023 item 6: two's complement on the mathematical values of operands of one type (exact for signed values on
                // the __int128, and for unsigned ones up to 64 bits, which are never negative there); then the range check.
                case BinaryOp::BitAnd:
                    return fits(a.v & b.v, e.type) ? int_val(a.v & b.v) : unknown();
                case BinaryOp::BitOr:
                    return fits(a.v | b.v, e.type) ? int_val(a.v | b.v) : unknown();
                case BinaryOp::BitXor:
                    return fits(a.v ^ b.v, e.type) ? int_val(a.v ^ b.v) : unknown();
                default:
                    return unknown();
            }
        }
        default:
            return unknown();
    }
}

// Where an expression sits; decides which nodes are allowed.
enum class Ctx
{
    Body,  // code: Local, Call, AssignE, StoreE and Comma allowed (not Formal, Result, Old)
    Annot, // `check` and `invariant`: like Body, but no calls (0011 item 7) and no side effects (decision 0020 item 3)
    LoopCond, // a loop condition: Body, its effects and calls run at every evaluation (decisions 0020 and 0021)
    Assert,   // C's `assert(e)`: calls as in code, no side effects (decision 0015 item 6, 0020)
    Requires, // a `requires`: Formal only
    Ensures   // an `ensures`: Formal, Result, Old
};

// Whether a Block declares a cell directly (an address-taken variable's Decl): lowering allocates it at the Block's entry.
bool declares_cell(const Stmt& b)
{
    for (const Stmt* c : b.stmts)
    {
        if (c != nullptr && c->kind == Stmt::Kind::Decl && c->var != nullptr && c->var->address_taken)
        {
            return true;
        }
    }
    return false;
}

// A node that b1a keeps out of invariants, measures, named constants, case values and loops (decision 0032 items 9 and 10), and b1b out of
// all but the contract nodes of decision 0037 item 5: of pointer type, a Null/AddrOf/Deref/Atom, or a read of a cell.
bool pointer_node(const Expr& e)
{
    if (e.type.is_ptr())
    {
        return true;
    }
    switch (e.kind)
    {
        case Expr::Kind::Null:
        case Expr::Kind::AddrOf:
        case Expr::Kind::GlobalAddr:
        case Expr::Kind::MemberAddr:
        case Expr::Kind::ElemAddr:
        case Expr::Kind::Deref:
        case Expr::Kind::Atom:
        case Expr::Kind::StoreE:
            return true;
        case Expr::Kind::Local:
            return e.var != nullptr && e.var->address_taken;
        default:
            return false;
    }
}

// Decision 0037 item 12, "Amended in M4.6 session 9" (questions 662 and 663): a pointer `==` or `!=` in the contract of a function without a body.  The model reads the
// comparison as identity (the same object and offset) and C's reading is weaker (a pointer one past the end of one object may equal the start of the next), and nothing
// checks a trusted contract: so each occurrence is accepted only where C's reading of the contract implies the model's (WEAK: `!=` at positive polarity, `==` at negative),
// where both operands are shown not to be one past the end (STATED), or where the contract says what a result or a stored pointer designates (a DESIGNATION: STRONG, one
// operand an output, the other an input).  Everything else is refused (fail closed).  In a `requires` (the mirror) a STRONG or a STATED occurrence is accepted.
class TrustedPointerEq
{
public:
    using Report = std::function<void(const SrcLoc&, std::string)>;

    TrustedPointerEq(const Function& f, Report report) : f_(f), report_(std::move(report))
    {
        sites_ = contract_atoms(f);
        blocks_ = contract_block_atoms(f);
        for (const AtomSite& s : sites_)
        {
            if (s.in_ensures || !s.guards.empty() || s.atom == nullptr)
            {
                continue;
            }
            const Expr& a {*s.atom};
            const PlaceKey pk {atom_place(a)};
            if (!pk.valid() || pk.root < 0 || pk.root >= kGlobalSiteBase || !pk.via.empty())
            {
                continue;
            }
            if (a.atom == AtomKind::Owns || a.atom == AtomKind::Reads)
            {
                stated_.insert(pk.root);
                nonnull_.insert(pk.root);
            }
            else if (is_range_atom(a.atom))
            {
                // a range atom holds its pointer non-null whatever its count (the `requires` of its Viper method says `p != null`); one past the end needs a literal count of at least 1 as well
                if (a.string_atom || range_offset_is_zero(a))
                {
                    nonnull_.insert(pk.root);
                }
                if (a.string_atom || (range_offset_is_zero(a) && literal_at_least_one(a.b)))
                {
                    stated_.insert(pk.root);
                }
            }
        }
    }

    void run()
    {
        in_requires_ = true;
        clauses(f_.requires_);
        in_requires_ = false;
        // nothing is carried from one pass to the other: a node that both lists share is walked in each (Audit P's N2)
        seen_.clear();
        clauses(f_.ensures_);
    }

private:
    enum class Pol
    {
        Pos,
        Neg,
        Val
    };
    struct Step
    {
        const Expr* node; // null: the root conjunction of the clauses
        Pol pol;
        int child;
    };
    enum class Cls
    {
        Weak,
        Strong,
        Value
    };
    enum class Role
    {
        Unknown,
        Input,
        Output
    };

    // THE test of what the rule looks at: a binary node comparing two pointers, `==`, `!=` or an ordering (the operators of the rule are listed here, in `asserts` and in `eq_or_ne` only)
    static bool is_occurrence(const Expr& e)
    {
        if (e.kind != Expr::Kind::Binary || e.a == nullptr || e.b == nullptr || !e.a->type.is_ptr() ||
            !e.b->type.is_ptr())
        {
            return false;
        }
        switch (e.bop)
        {
            case BinaryOp::Eq:
            case BinaryOp::Ne:
            case BinaryOp::Lt:
            case BinaryOp::Le:
            case BinaryOp::Gt:
            case BinaryOp::Ge:
                return true;
            default:
                return false;
        }
    }
    // whether the operator, standing at positive polarity, asserts the relation (`==` and an ordering; `!=` states a difference); the classification by polarity depends on nothing else about the operator
    static bool asserts(const Expr& e)
    {
        return e.bop != BinaryOp::Ne;
    }
    // `==` and `!=`: the operators that a STATED occurrence can be of (atoms never state an ordering: not being one past the end is not being in one object)
    static bool eq_or_ne(const Expr& e)
    {
        return e.bop == BinaryOp::Eq || e.bop == BinaryOp::Ne;
    }
    // a comparison with a null constant: the lowering draws no row for it either
    static bool has_null_operand(const Expr& e)
    {
        return e.a->kind == Expr::Kind::Null || e.b->kind == Expr::Kind::Null;
    }

    static Pol flip(Pol p)
    {
        return p == Pol::Pos ? Pol::Neg : p == Pol::Neg ? Pol::Pos : Pol::Val;
    }

    // a literal count of at least 1 (a `Const`, through conversions only when the value survives any integer type)
    static bool literal_at_least_one(const Expr* n)
    {
        bool converted {false};
        while (n != nullptr && n->kind == Expr::Kind::Convert)
        {
            converted = true;
            n = n->a;
        }
        if (n == nullptr || n->kind != Expr::Kind::Const || !n->type.is_int() || n->value.empty() ||
            n->value.size() > 18U)
        {
            return false;
        }
        unsigned long long v {0U};
        for (const char c : n->value)
        {
            if (c < '0' || c > '9')
            {
                return false;
            }
            v = v * 10U + static_cast<unsigned long long>(c - '0');
        }
        return v >= 1U && (!converted || v <= 127U);
    }

    // whether the node a refusal stands at is an ordering (`<`, `<=`, `>`, `>=`) of two pointers
    static bool ordering_at(const Expr& at)
    {
        return is_occurrence(at) && !eq_or_ne(at);
    }

    // one text for the `ensures`, naming the accepted uses, and one for the `requires` (decision 0037 item 12, "Where"), each for `==` and `!=` and for an ordering; a tail follows
    std::string head(bool ordering) const
    {
        if (in_requires_)
        {
            if (ordering)
            {
                return "a comparison of two pointers in the `requires` of a function without a body must assert an ordering (`a <= b`): the caller proves the model's order and the function relies on C++'s, which is weaker (decision 0037 item 12) ";
            }
            return "a comparison of two pointers in the `requires` of a function without a body must assert an equality (`a == b`), or compare pointers that the contract shows are not one past the end of their objects or that lie in one array: the caller proves the model's identity and the function relies on C's equality, which is weaker (decision 0037 item 12) ";
        }
        if (ordering)
        {
            return "an ordering of two pointers in the `ensures` of a function without a body must say which object a result or a stored pointer designates (`p <= r`, with `p` a parameter that an `owns`, `reads`, string or range atom of the `requires` shows is not null), or only weaken the claim (`!(a < b)`); this one would read the model's order as C++'s (decision 0037 item 12) ";
        }
        return "a comparison of two pointers in the `ensures` of a function without a body must say which object a result or a stored pointer designates (`r == p`, `*pp == old(*pp)`), only weaken the claim (`!=`), or compare pointers that the contract shows are not one past the end of their objects or that lie in one array; this one would read the model's identity as C's equality (decision 0037 item 12) ";
    }

    void refuse(const Expr& at, const std::string& tail)
    {
        report_(at.loc, head(ordering_at(at)) + tail);
    }

    void clauses(const std::vector<Clause>& list)
    {
        list_ = &list;
        int index {0};
        for (const Clause& c : list)
        {
            if (!c.entry_args)
            {
                path_.clear();
                path_.push_back(Step {nullptr, Pol::Pos, index});
                walk(c.expr, Pol::Pos);
            }
            ++index;
        }
        path_.clear();
        list_ = nullptr;
    }

    void under(const Expr* node, Pol node_pol, int child, const Expr* e, Pol pol)
    {
        path_.push_back(Step {node, node_pol, child});
        walk(e, pol);
        path_.pop_back();
    }

    // every child of a node the walk has no rule for, at a value position (an atom's place, count and offset, a call's arguments, a quantifier's body included)
    void children(const Expr& e)
    {
        for (const Expr* x : {e.a, e.b, e.c})
        {
            walk(x, Pol::Val);
        }
        for (const Expr* x : e.args)
        {
            walk(x, Pol::Val);
        }
    }

    // C's `c ? l1 : l2` of two comparisons is an `int` conditional of `bool_to_int` arms (the encoder turns it into a Bool one only when the clause reads memory: contract_truth)
    static bool truth_shape(const Expr* x)
    {
        if (x == nullptr)
        {
            return false;
        }
        if (x->kind == Expr::Kind::BoolToInt)
        {
            return x->a != nullptr && x->a->type.is_bool();
        }
        if (x->kind == Expr::Kind::Const)
        {
            return x->type.is_int() && (x->value == "0" || x->value == "1");
        }
        return x->kind == Expr::Kind::Cond && x->type.is_int() && truth_shape(x->b) && truth_shape(x->c);
    }

    void truth(const Expr* x, Pol pol)
    {
        if (x->kind == Expr::Kind::BoolToInt)
        {
            walk(x->a, pol);
        }
        else if (x->kind == Expr::Kind::Cond)
        {
            walk(x->a, Pol::Val);
            path_.push_back(Step {x, pol, 1});
            truth(x->b, pol);
            path_.back().child = 2;
            truth(x->c, pol);
            path_.pop_back();
        }
    }

    void walk(const Expr* e, Pol pol)
    {
        e = bool_core(e);
        if (e == nullptr)
        {
            return;
        }
        switch (e->kind)
        {
            case Expr::Kind::Binary:
                if (e->bop == BinaryOp::LAnd || e->bop == BinaryOp::LOr)
                {
                    under(e, pol, 0, e->a, pol);
                    under(e, pol, 1, e->b, pol);
                    return;
                }
                if (is_occurrence(*e))
                {
                    occurrence(*e, pol);
                    return;
                }
                break;
            case Expr::Kind::Unary:
                if (e->uop == UnaryOp::Not)
                {
                    walk(e->a, flip(pol));
                    return;
                }
                break;
            case Expr::Kind::Cond:
                if (e->type.is_bool())
                {
                    walk(e->a, Pol::Val);
                    under(e, pol, 1, e->b, pol);
                    under(e, pol, 2, e->c, pol);
                    return;
                }
                break;
            case Expr::Kind::ToBool:
                if (e->a != nullptr && e->a->kind == Expr::Kind::Cond && truth_shape(e->a))
                {
                    truth(e->a, pol);
                    return;
                }
                break;
            case Expr::Kind::Old:
            case Expr::Kind::ReportAt:
                walk(e->a, pol);
                return;
            case Expr::Kind::Apply:
                if (applies_pointer_comparison(*e) && seen_.insert({e, Pol::Val}).second)
                {
                    refuse(*e, "(the `pure` function '" + e->callee->c_name + "' compares pointers)");
                }
                break;
            default:
                break;
        }
        children(*e);
    }

    // whether the body of the `pure` function applied at `e`, or of one it applies, holds an occurrence (a `pure` body compares by identity with no row)
    static bool applies_pointer_comparison(const Expr& e)
    {
        std::set<const Function*> seen;
        return pure_compares(e.callee, seen);
    }
    static bool pure_compares(const Function* g, std::set<const Function*>& seen)
    {
        return g != nullptr && g->pure_body != nullptr && seen.insert(g).second && compares(g->pure_body, seen);
    }
    static bool compares(const Expr* e, std::set<const Function*>& seen)
    {
        if (e == nullptr)
        {
            return false;
        }
        if (e->kind == Expr::Kind::Binary && is_occurrence(*e) && !has_null_operand(*e))
        {
            return true;
        }
        if (e->kind == Expr::Kind::Apply && pure_compares(e->callee, seen))
        {
            return true;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (compares(x, seen))
            {
                return true;
            }
        }
        for (const Expr* x : e->args)
        {
            if (compares(x, seen))
            {
                return true;
            }
        }
        return false;
    }

    // ---- the places ----
    // the place of the cell that `*x` reads, as the atom `owns(*x)` names it (one rule for both: atom_place of a stand-in atom)
    static PlaceKey cell_place(const Expr* x)
    {
        Expr stand_in;
        stand_in.kind = Expr::Kind::Atom;
        stand_in.atom = AtomKind::Owns;
        stand_in.a = x;
        return atom_place(stand_in);
    }

    // an unguarded `owns` atom of the `requires` whose place holds the cell at `pk` (the same root and steps, its member path a prefix: no further load)
    bool owned_cell(const PlaceKey& pk) const
    {
        if (!pk.valid() || pk.root < 0)
        {
            return false;
        }
        for (const AtomSite& s : sites_)
        {
            if (s.in_ensures || !s.guards.empty() || s.atom == nullptr || s.atom->atom != AtomKind::Owns)
            {
                continue;
            }
            const PlaceKey ak {atom_place(*s.atom)};
            if (ak.valid() && ak.root == pk.root && ak.via == pk.via && ak.path.size() <= pk.path.size() &&
                std::equal(ak.path.begin(), ak.path.end(), pk.path.begin()))
            {
                return true;
            }
        }
        return false;
    }

    // whether the `requires` holds, anywhere and under any guard, an atom that can write through the root `root` (the function may change what is read through it)
    bool may_write_through(int root) const
    {
        for (const std::vector<AtomSite>* list : {&sites_, &blocks_})
        {
            for (const AtomSite& s : *list)
            {
                if (s.in_ensures || s.atom == nullptr)
                {
                    continue;
                }
                const AtomKind k {s.atom->atom};
                if ((k == AtomKind::Owns || k == AtomKind::OwnsRange || k == AtomKind::OwnsBlock) &&
                    atom_place(*s.atom).root == root)
                {
                    return true;
                }
            }
        }
        return false;
    }

    // a read after the call (a `Deref` not under `old`) that the function cannot change: a place of a parameter or a global that no atom of the `requires` can write through
    bool read_is_input(const Expr& d) const
    {
        const PlaceKey pk {cell_place(d.a)};
        return pk.valid() && pk.root >= 0 && !may_write_through(pk.root);
    }

    // an expression that holds no result and no read through a place the function may change (an index, a `?:` condition)
    bool clean(const Expr* e) const
    {
        if (e == nullptr || e->kind == Expr::Kind::Old)
        {
            return true;
        }
        if (e->kind == Expr::Kind::Result || (e->kind == Expr::Kind::Deref && !read_is_input(*e)))
        {
            return false;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (!clean(x))
            {
                return false;
            }
        }
        for (const Expr* x : e->args)
        {
            if (!clean(x))
            {
                return false;
            }
        }
        return true;
    }

    bool input(const Expr* x) const
    {
        if (x == nullptr)
        {
            return false;
        }
        switch (x->kind)
        {
            case Expr::Kind::Formal:
            case Expr::Kind::Old:
            case Expr::Kind::GlobalAddr:
            case Expr::Kind::Null:
                return true;
            case Expr::Kind::Field:
            {
                const Expr* b {x};
                while (b != nullptr && b->kind == Expr::Kind::Field)
                {
                    b = b->a;
                }
                return b != nullptr &&
                       (b->kind == Expr::Kind::Formal ||
                        (b->kind == Expr::Kind::Old && b->a != nullptr && b->a->kind == Expr::Kind::Formal));
            }
            case Expr::Kind::ElemAddr:
                return input(x->a) && clean(x->b);
            case Expr::Kind::Cond:
                return x->type.is_ptr() && clean(x->a) && input(x->b) && input(x->c);
            case Expr::Kind::Deref:
                return read_is_input(*x);
            default:
                return false;
        }
    }

    // the key of an output term, the same for the same place (the result, a member of it, a cell the function owns)
    static void key_of(std::vector<int>& key, int tag, const PlaceKey& pk)
    {
        key.clear();
        key.push_back(tag);
        key.push_back(pk.root);
        key.push_back(static_cast<int>(pk.via.size()));
        key.insert(key.end(), pk.via.begin(), pk.via.end());
        key.insert(key.end(), pk.path.begin(), pk.path.end());
    }

    Role role(const Expr* x, std::vector<int>& key) const
    {
        if (x == nullptr)
        {
            return Role::Unknown;
        }
        if (x->kind == Expr::Kind::Result)
        {
            key.assign({0});
            return Role::Output;
        }
        if (x->kind == Expr::Kind::Field)
        {
            std::vector<int> members;
            const Expr* b {x};
            while (b != nullptr && b->kind == Expr::Kind::Field)
            {
                members.push_back(b->index);
                b = b->a;
            }
            if (b != nullptr && b->kind == Expr::Kind::Result)
            {
                key.assign({1});
                key.insert(key.end(), members.begin(), members.end());
                return Role::Output;
            }
        }
        else if (x->kind == Expr::Kind::Deref)
        {
            // an output's place holds NO loaded pointer (`*pp`, `p->q`, `g`; not `**ppp` under `owns(**ppp)`, not `a->b->x`): a function that re-points a pointer on the way makes two places
            // one cell, which two keys would not show (Audit P2's B3).  A place that holds a load is neither an output nor (the function may write it) an input: no accepted form.
            const PlaceKey pk {cell_place(x->a)};
            if (owned_cell(pk) && !steps_have_load(pk.via))
            {
                key_of(key, 2, pk);
                return Role::Output;
            }
        }
        return input(x) ? Role::Input : Role::Unknown;
    }

    bool stated(const Expr* x) const
    {
        if (x != nullptr && x->kind == Expr::Kind::Old)
        {
            x = x->a;
        }
        if (x == nullptr)
        {
            return false;
        }
        return x->kind == Expr::Kind::GlobalAddr || (x->kind == Expr::Kind::Formal && stated_.count(x->index) != 0U);
    }

    // ---- same-root operands (decision 0037 item 12 (ii')) ----
    // the parameter that `x` is a bare use of, with element offsets only (`p`, `old(p)`, `p + e`, `p - e`, `&p[e]`, chains of them), or -1: no member address, no load, no result, and an offset that
    // holds no result and no read through a place the function may change.  A parameter is its entry value: `old` is transparent.
    int same_root(const Expr* x) const
    {
        while (x != nullptr && x->kind == Expr::Kind::Old)
        {
            x = x->a;
        }
        if (x == nullptr || !x->type.is_ptr())
        {
            return -1;
        }
        if (x->kind == Expr::Kind::Formal)
        {
            return x->index;
        }
        if (x->kind == Expr::Kind::ElemAddr && clean(x->b))
        {
            return same_root(x->a);
        }
        return -1;
    }

    // ---- the frame tie (decision 0037 item 12 (iv)): `P == old(P)` ----
    // an offset of a place that a tie may hold: constants and parameters (values that no call changes) under arithmetic
    static bool tie_index(const Expr* x)
    {
        if (x == nullptr)
        {
            return false;
        }
        switch (x->kind)
        {
            case Expr::Kind::Const:
            case Expr::Kind::Formal:
                return true;
            case Expr::Kind::Convert:
                return tie_index(x->a);
            case Expr::Kind::Binary:
                return (x->bop == BinaryOp::Add || x->bop == BinaryOp::Sub || x->bop == BinaryOp::Mul) &&
                       tie_index(x->a) && tie_index(x->b);
            default:
                return false;
        }
    }
    // the place grammar of a tie: loads and member steps over a parameter or a global's address; no result, no `old`, no call
    static bool tie_place(const Expr* x)
    {
        if (x == nullptr)
        {
            return false;
        }
        switch (x->kind)
        {
            case Expr::Kind::Formal:
            case Expr::Kind::GlobalAddr:
                return true;
            case Expr::Kind::Deref:
            case Expr::Kind::MemberAddr:
            case Expr::Kind::Field:
                return tie_place(x->a);
            case Expr::Kind::ElemAddr:
                return tie_place(x->a) && tie_index(x->b);
            default:
                return false;
        }
    }
    // the same tree, over the nodes of `tie_index` and `tie_place` (the node's own fields; the type where a conversion or a constant has one of its own)
    static bool same_tree(const Expr* a, const Expr* b)
    {
        if (a == b)
        {
            return true;
        }
        if (a == nullptr || b == nullptr || a->kind != b->kind || a->type.str() != b->type.str())
        {
            return false;
        }
        switch (a->kind)
        {
            case Expr::Kind::Const:
                return a->value == b->value;
            case Expr::Kind::Formal:
                return a->index == b->index;
            case Expr::Kind::GlobalAddr:
                return a->global == b->global;
            case Expr::Kind::MemberAddr:
            case Expr::Kind::Field:
                return a->index == b->index && same_tree(a->a, b->a);
            case Expr::Kind::Deref:
            case Expr::Kind::Convert:
                return same_tree(a->a, b->a);
            case Expr::Kind::ElemAddr:
                return a->elem_form == b->elem_form && same_tree(a->a, b->a) && same_tree(a->b, b->b);
            case Expr::Kind::Binary:
                return a->bop == b->bop && same_tree(a->a, b->a) && same_tree(a->b, b->b);
            default:
                return false;
        }
    }
    // ---- the frame tie (decision 0037 item 12 (iv)) ----
    // `P == old(P)` by the two operands alone: one operand is `old(X)`, the other P, the same tree X as P, in either order and with either `==` or `!=` (the loose grammar of `tie_place`: whatever is a
    // tie in shape, so that a tie that is not accepted is refused as one).  Whether the occurrence asserts the tie is its polarity's (STRONG), decided by the caller, never by the spelling:
    // `P == old(P)`, `old(P) == P` and `!(P != old(P))` are one tie.  An ordering is no tie.
    bool tie_shape(const Expr& e, const Expr*& p) const
    {
        if (!eq_or_ne(e))
        {
            return false;
        }
        const Expr* o {e.a->kind == Expr::Kind::Old ? e.a : e.b};
        p = e.a->kind == Expr::Kind::Old ? e.b : e.a;
        return o->kind == Expr::Kind::Old && p->kind != Expr::Kind::Old && tie_place(p) && same_tree(o->a, p);
    }
    // the address of a cell of a canonical place: a parameter or a global, members of it (nested structure members included), and loads of pointer members, each marked owning and each followed by a member
    // selection of the pointee; `loaded` receives the loaded pointers, innermost first.  No subscript, no pointer arithmetic, no global, no load that is not an owning member's.
    static bool canon_addr(const Expr* a, std::vector<const Expr*>& loaded)
    {
        if (a == nullptr)
        {
            return false;
        }
        if (a->kind == Expr::Kind::Formal || a->kind == Expr::Kind::GlobalAddr)
        {
            return true;
        }
        if (a->kind != Expr::Kind::MemberAddr || a->a == nullptr)
        {
            return false;
        }
        const Expr* b {a->a};
        if (b->kind == Expr::Kind::Formal || b->kind == Expr::Kind::GlobalAddr || b->kind == Expr::Kind::MemberAddr)
        {
            return canon_addr(b, loaded);
        }
        if (b->kind != Expr::Kind::Deref || b->a == nullptr || b->a->kind != Expr::Kind::MemberAddr)
        {
            return false;
        }
        const Expr* c {b->a};
        if (!owning_member(*c) || !canon_addr(c, loaded))
        {
            return false;
        }
        loaded.push_back(b);
        return true;
    }
    // the member that the MemberAddr `m` selects is marked `[[cerastes::owning]]` (decision 0055)
    static bool owning_member(const Expr& m)
    {
        const Expr* base {m.a};
        if (base == nullptr || !base->type.is_ptr() || base->type.pointee == nullptr ||
            base->type.pointee->struct_type == nullptr || m.index < 0 ||
            static_cast<size_t>(m.index) >= base->type.pointee->struct_type->members.size())
        {
            return false;
        }
        return base->type.pointee->struct_type->members[static_cast<size_t>(m.index)].owning;
    }
    // `e`, standing at polarity `pol`, is a conjunct (through `&&`, and through `||` where a negation makes it one, and the position wrapper) that asserts the tie of `l`: a STRONG occurrence of
    // the shape of a tie, whatever its spelling (`l == old(l)`, `old(l) == l`, `!(l != old(l))`)
    bool is_tie_of(const Expr* e, const Expr* l, Pol pol) const
    {
        e = bool_core(e);
        while (e != nullptr && e->kind == Expr::Kind::ReportAt)
        {
            e = bool_core(e->a);
        }
        if (e == nullptr)
        {
            return false;
        }
        if (e->kind == Expr::Kind::Unary && e->uop == UnaryOp::Not)
        {
            return is_tie_of(e->a, l, flip(pol));
        }
        if (e->kind != Expr::Kind::Binary)
        {
            return false;
        }
        if ((e->bop == BinaryOp::LAnd && pol == Pol::Pos) || (e->bop == BinaryOp::LOr && pol == Pol::Neg))
        {
            return is_tie_of(e->a, l, pol) || is_tie_of(e->b, l, pol);
        }
        const Expr* p {nullptr};
        return is_occurrence(*e) && asserts(*e) == (pol == Pol::Pos) && tie_shape(*e, p) && same_tree(p, l);
    }
    // `l` is tied by a conjunct of a positive `&&` that is an ancestor of the occurrence being walked (the root conjunction of the clauses included): never one under `||`, a `?:` arm or `!`
    bool tied_above(const Expr* l) const
    {
        for (size_t i {path_.size()}; i-- > 0U;)
        {
            const Step& s {path_[i]};
            if (s.pol != Pol::Pos)
            {
                continue;
            }
            if (s.node == nullptr)
            {
                int index {0};
                for (const Clause& c : *list_)
                {
                    if (index != s.child && !c.entry_args && is_tie_of(c.expr, l, Pol::Pos))
                    {
                        return true;
                    }
                    ++index;
                }
            }
            else if (s.node->kind == Expr::Kind::Binary && s.node->bop == BinaryOp::LAnd &&
                     is_tie_of(s.child == 0 ? s.node->b : s.node->a, l, Pol::Pos))
            {
                return true;
            }
        }
        return false;
    }
    // a tie of a cell the function owns: P canonical, its first cell owned by an unguarded `owns` atom of the `requires`, every pointer loaded on the way tied above; the key is the place's, the
    // same as that of a designation of the cell, so the chain rule sees both
    bool canonical_tie(const Expr* p, std::vector<int>& key) const
    {
        std::vector<const Expr*> loaded;
        if (p->kind != Expr::Kind::Deref || !canon_addr(p->a, loaded))
        {
            return false;
        }
        const PlaceKey first {cell_place(loaded.empty() ? p->a : loaded.front()->a)};
        const PlaceKey whole {cell_place(p->a)};
        if (!owned_cell(first) || !whole.valid() || whole.root < 0)
        {
            return false;
        }
        for (const Expr* l : loaded)
        {
            if (!tied_above(l))
            {
                return false;
            }
        }
        key_of(key, 2, whole);
        return true;
    }

    // ---- the verdict ----
    void occurrence(const Expr& e, Pol pol)
    {
        walk(e.a, Pol::Val);
        walk(e.b, Pol::Val);
        if (has_null_operand(e))
        {
            return;
        }
        if (!seen_.insert({&e, pol}).second)
        {
            return;
        }
        // (ii') both operands lie in one array (or one past its end): C's answer is the model's, at any position, in either half; `==` and `!=` only (two null pointers satisfy `<=` in C++ and not in the model)
        const int root_a {eq_or_ne(e) ? same_root(e.a) : -1};
        if (root_a >= 0 && root_a == same_root(e.b))
        {
            return;
        }
        const Cls cls {pol == Pol::Val ? Cls::Value : asserts(e) == (pol == Pol::Pos) ? Cls::Strong : Cls::Weak};
        const bool both_stated {eq_or_ne(e) && stated(e.a) && stated(e.b)};
        if (in_requires_)
        {
            if (cls != Cls::Strong && !both_stated)
            {
                refuse(e, cls == Cls::Weak
                              ? (eq_or_ne(e) ? "(a trusted `requires` may assert an equality, not a difference)"
                                             : "(a trusted `requires` may assert an ordering, not its negation)")
                              : "(its answer is used as a value)");
            }
            return;
        }
        if (cls == Cls::Weak || both_stated)
        {
            return;
        }
        if (cls == Cls::Value)
        {
            refuse(e, "(its answer is used as a value)");
            return;
        }
        const Expr* tied {nullptr};
        if (tie_shape(e, tied))
        {
            std::vector<int> key;
            if (canonical_tie(tied, key))
            {
                designate(e, key, -1, true);
            }
            else
            {
                refuse(
                    e,
                    "(a tie `P == old(P)` is accepted only for a cell the function owns by an `owns` atom of the `requires`, named with no subscript and no arithmetic, reached through owning members, with every pointer loaded on the way tied in an enclosing `&&`)");
            }
            return;
        }
        std::vector<int> ka;
        std::vector<int> kb;
        const Role ra {role(e.a, ka)};
        const Role rb {role(e.b, kb)};
        if (ra == Role::Input && rb == Role::Input)
        {
            // the tails name only what the walk knows: two arguments, or two values that the contract does not name as set by the function (a cell it owns through another place, `g` beside `pp == &g`,
            // is read through `*pp` as an input, so "that the function does not set" would be false of it)
            refuse(
                e,
                both_arguments(e) ? (eq_or_ne(e) ? "(it asserts that two arguments are equal)"
                                                 : "(it orders two values that the function does not set)")
                : eq_or_ne(e)
                    ? "(it asserts that two values are equal, neither of which the contract names as set by the function)"
                    : "(it orders two values, neither of which the contract names as set by the function)");
        }
        else if (ra == Role::Output && rb == Role::Output)
        {
            refuse(e, "(it compares two results or stored pointers)");
        }
        else if (ra == Role::Unknown || rb == Role::Unknown)
        {
            refuse(e, "(an operand of no accepted form)");
        }
        else
        {
            const Expr* input {ra == Role::Output ? e.b : e.a};
            const int root {same_root(input)};
            if (!eq_or_ne(e) && !(root >= 0 && nonnull_.count(root) != 0U))
            {
                refuse(
                    e,
                    "(an ordering designates only against a parameter on which the `requires` holds an unguarded `owns`, `reads`, string or range atom: with a null argument C++'s answer is true and the model's false)");
                return;
            }
            designate(e, ra == Role::Output ? ka : kb, root, false);
        }
    }
    // both operands are parameters, their entry values, a global's address or an element offset of one (what the message calls arguments)
    bool both_arguments(const Expr& e) const
    {
        const auto arg = [this](const Expr* x)
        {
            return x != nullptr &&
                   (same_root(x) >= 0 || x->kind == Expr::Kind::GlobalAddr ||
                    (x->kind == Expr::Kind::Old && x->a != nullptr && x->a->kind == Expr::Kind::GlobalAddr));
        };
        return arg(e.a) && arg(e.b);
    }

    // two designations of one output are alternatives only under an `||` at positive polarity, an `&&` at negative polarity or the arms of a `?:`
    static bool alternatives(const std::vector<Step>& a, const std::vector<Step>& b)
    {
        for (size_t i {0U}; i < a.size() && i < b.size(); ++i)
        {
            if (a[i].node != b[i].node)
            {
                return false;
            }
            if (a[i].child == b[i].child)
            {
                continue;
            }
            const Expr* n {a[i].node};
            if (n == nullptr)
            {
                return false;
            }
            if (n->kind == Expr::Kind::Cond)
            {
                return true;
            }
            if (n->kind == Expr::Kind::Binary)
            {
                return (n->bop == BinaryOp::LOr && a[i].pol == Pol::Pos) ||
                       (n->bop == BinaryOp::LAnd && a[i].pol == Pol::Neg);
            }
            return false;
        }
        return false;
    }

    // `root`: the parameter the input of the designation is a same-root use of (-1: none).  Two designations of one output whose inputs are same-root of one parameter relate two pointers of one
    // array (`p <= r && r < p + n`): accepted wherever they stand; two ties of one place state one claim twice.
    void designate(const Expr& e, const std::vector<int>& key, int root, bool tie)
    {
        std::vector<Designation>& earlier {designations_[key]};
        for (const Designation& other : earlier)
        {
            if (tie && other.tie)
            {
                continue;
            }
            if (root >= 0 && root == other.root)
            {
                continue;
            }
            if (!alternatives(other.path, path_))
            {
                refuse(e, "(two designations of one result or stored pointer that are not alternatives of each other)");
                return;
            }
        }
        earlier.push_back(Designation {path_, root, tie});
    }

    const Function& f_;
    Report report_;
    std::vector<AtomSite> sites_;
    std::vector<AtomSite> blocks_;
    std::set<int> stated_;
    // the parameters that an unguarded atom of the `requires` shows are not null: `owns`, `reads`, a string or a range atom (of any count)
    std::set<int> nonnull_;
    bool in_requires_ {false};
    std::vector<Step> path_;
    std::set<std::pair<const Expr*, Pol>> seen_;
    struct Designation
    {
        std::vector<Step> path;
        int root;
        bool tie;
    };
    std::map<std::vector<int>, std::vector<Designation>> designations_;
    const std::vector<Clause>* list_ {nullptr};
};

// ---- function types (record 0076 items 2 to 7) ---------------------------------------------------------------------

// Whether `t` is a pointer to a function type: an `Int` of an IntType with `is_fn`
bool fn_int(const Type& t)
{
    return t.is_int() && t.int_type != nullptr && t.int_type->is_fn;
}

// Whether `t` is, or leads to (a pointee, an element), a pointer to a function type; a structure's members are checked where the structure is
bool holds_fn(const Type& t)
{
    if (t.is_int())
    {
        return fn_int(t);
    }
    if (t.is_ptr())
    {
        return t.pointee != nullptr && holds_fn(*t.pointee);
    }
    if (t.is_array() || t.is_seq())
    {
        return t.element != nullptr && holds_fn(*t.element);
    }
    return false;
}

// Whether a value of `t` holds a pointer to a function by value: the type itself, an element of an array or a member of a structure at any depth, never what a pointer leads to
bool holds_fn_value(const Type& t, int depth = 0)
{
    if (t.is_int())
    {
        return fn_int(t);
    }
    if (t.is_array() || t.is_seq())
    {
        return t.element != nullptr && holds_fn_value(*t.element, depth + 1);
    }
    if (!t.is_struct() || t.struct_type == nullptr)
    {
        return false;
    }
    // (a structure cannot hold itself by value: the depth bounds a defective program)
    if (depth > 64)
    {
        return true;
    }
    return std::any_of(t.struct_type->members.begin(), t.struct_type->members.end(),
                       [depth](const StructMember& m)
                       {
                           return holds_fn_value(m.type, depth + 1);
                       });
}

// The typing rule of pointers to functions and the shape of the two synthesized functions of a type (record 0076 items 3 and 5), checked before every other rule:
// the other rules read an `is_fn` value only in the positions accepted here.  Every rule names what it accepts.
class FnRules
{
public:
    FnRules(const Program& p, std::vector<Diag>& diags) : prog_(p), diags_(diags)
    {
        for (const Function& f : p.functions())
        {
            functions_.insert(&f);
        }
    }

    // Whether the program holds anything these rules are about
    static bool applies(const Program& p)
    {
        if (!p.fn_types().empty())
        {
            return true;
        }
        for (const Function& f : p.functions())
        {
            if (f.fn_dispatch != nullptr || f.fn_ext != nullptr)
            {
                return true;
            }
            for (const std::vector<Clause>* clauses : {&f.requires_, &f.ensures_, &f.decreases_})
            {
                for (const Clause& c : *clauses)
                {
                    if (c.fn_nonnull)
                    {
                        return true;
                    }
                }
            }
        }
        return false;
    }

    // A function declared here and defined in another unit: no body, its contract trusted, neither a specification function nor a method of a function type
    static bool declared_only(const Function& f)
    {
        return f.body == nullptr && !f.trusted_reason.empty() && !f.pure && !f.predicate && !f.lemma &&
               f.fn_dispatch == nullptr && f.fn_ext == nullptr;
    }

    void run()
    {
        types();
        if (!diags_.empty())
        {
            return;
        }
        for (const NamedConst& c : prog_.named_consts())
        {
            constant_rule(c);
        }
        for (const Global& g : prog_.globals())
        {
            global_rule(g);
        }
        for (const Function& f : prog_.functions())
        {
            function(f);
        }
        synthesized();
    }

private:
    enum class Mode
    {
        Code, // code, an annotation or a contract: a value may stand
        NoValues, // a measure, a constant, an initializer of static storage, a specification function: no value of a function type
        Getter // the value and the `ensures` of a getter that reads a callback, after `getter_shape` has accepted them (record 0076 item 24 (iii))
    };

    // ---- a getter that reads a callback (record 0076 item 24 (iii)) ----

    // Whether `f` is a getter whose value is a pointer to a function (`pg_` of it is `Int`)
    static bool fn_getter(const Function& f)
    {
        return is_getter(f) && !f.direct_form && fn_int(f.ret);
    }

    // Whether the contracts, loop invariants and `check`s of `f` may apply such a getter: a function with a body that is neither a specification function nor a method of a function type
    static bool states_callbacks(const Function& f)
    {
        return f.body != nullptr && !f.pure && !f.predicate && !f.lemma && f.fn_dispatch == nullptr &&
               f.fn_ext == nullptr;
    }

    // Whether `e` is an application of a getter of a callback, under `cerastes_old_value` or a report position: it stands only as an operand of `==` or `!=`
    static bool fn_application(const Expr* e)
    {
        for (; e != nullptr; e = e->a)
        {
            if (e->kind == Expr::Kind::Apply)
            {
                return fn_int(e->type);
            }
            if (e->kind != Expr::Kind::OldValue && e->kind != Expr::Kind::ReportAt)
            {
                break;
            }
        }
        return false;
    }

    // Whether `e` holds such an application anywhere (ghost code and the argument of a specification function hold none)
    static bool holds_fn_application(const Expr* e)
    {
        std::set<const Expr*> seen; // an expression is a DAG
        std::vector<const Expr*> work {e};
        while (!work.empty())
        {
            const Expr* x {work.back()};
            work.pop_back();
            if (x == nullptr || !seen.insert(x).second)
            {
                continue;
            }
            if (x->kind == Expr::Kind::Apply && fn_int(x->type))
            {
                return true;
            }
            work.insert(work.end(), {x->a, x->b, x->c});
            work.insert(work.end(), x->args.begin(), x->args.end());
        }
        return false;
    }

    // Whether `x` is the read `p->m` of a callback that is a member of the object the unfolded parameter `p` names; its address is remembered (`getter_cells_`), the one address of a cell of
    // a pointer to a function that a specification function may hold
    bool own_callback(const Expr* x, int unfolded)
    {
        if (x == nullptr || x->kind != Expr::Kind::Deref || !fn_int(x->type) || x->a == nullptr ||
            x->a->kind != Expr::Kind::MemberAddr || x->a->a == nullptr || x->a->a->kind != Expr::Kind::Formal ||
            x->a->a->index != unfolded)
        {
            return false;
        }
        getter_cells_.insert(x->a);
        return true;
    }

    // A condition, or a value that is no callback: a callback stands in it only as `p->m == f`, `!= f`, `== NULL`, `!= NULL`, either side first
    void getter_plain(const Expr* x, int unfolded)
    {
        if (x == nullptr)
        {
            return;
        }
        if (x->kind == Expr::Kind::Binary && (x->bop == BinaryOp::Eq || x->bop == BinaryOp::Ne) && x->a != nullptr &&
            x->b != nullptr && (fn_int(x->a->type) || fn_int(x->b->type)))
        {
            const bool left {own_callback(x->a, unfolded) && x->b->kind == Expr::Kind::Const};
            if (!left && !(x->a->kind == Expr::Kind::Const && own_callback(x->b, unfolded)))
            {
                err(x->loc,
                    "a getter compares a pointer to a function other than a member of the object its instance names with null or a function (record 0076 item 24)");
            }
            return;
        }
        if (fn_int(x->type))
        {
            err(x->loc,
                "a getter reads a pointer to a function other than in a comparison with null or a function (record 0076 item 24)");
            return;
        }
        for (const Expr* y : {x->a, x->b, x->c})
        {
            getter_plain(y, unfolded);
        }
        for (const Expr* y : x->args)
        {
            getter_plain(y, unfolded);
        }
    }

    // The value of a getter of a callback: the cell, null, or `?:` of two such
    void getter_value(const Expr* v, const Function& g, int unfolded)
    {
        if (v != nullptr && v->type == g.ret)
        {
            if (own_callback(v, unfolded) || (v->kind == Expr::Kind::Const && v->value == "0"))
            {
                return;
            }
            if (v->kind == Expr::Kind::Cond)
            {
                getter_plain(v->a, unfolded);
                getter_value(v->b, g, unfolded);
                getter_value(v->c, g, unfolded);
                return;
            }
        }
        err(v != nullptr ? v->loc : g.loc,
            "the value of the getter '" + g.c_name +
                "' of a pointer to a function that is no member of the object its instance names, null or `?:` of these (record 0076 item 24)");
    }

    // The value of a getter: `Mode::Getter` for a shape accepted here, else `Mode::NoValues` (the defects that the walk would report stand beside it)
    Mode getter_shape(const Function& f)
    {
        const Expr* u {f.pure_body};
        if (!is_getter(f) || f.direct_form || u == nullptr || u->kind != Expr::Kind::Unfolding || u->a == nullptr ||
            u->a->a == nullptr || u->a->a->kind != Expr::Kind::Formal || u->b == nullptr)
        {
            return Mode::NoValues;
        }
        const int unfolded {u->a->a->index};
        const size_t before {diags_.size()};
        if (fn_int(f.ret))
        {
            getter_value(u->b, f, unfolded);
        }
        else
        {
            getter_plain(u->b, unfolded);
        }
        return diags_.size() == before ? Mode::Getter : Mode::NoValues;
    }

    // The `ensures` of a getter of a callback: at most one clause, the comparison of the result with null
    bool getter_ensures(const Function& f)
    {
        if (!fn_getter(f) || f.ensures_.size() != 1U)
        {
            return false;
        }
        const Expr* e {f.ensures_.front().expr};
        if (e == nullptr || e->kind != Expr::Kind::Binary || (e->bop != BinaryOp::Eq && e->bop != BinaryOp::Ne) ||
            e->a == nullptr || e->b == nullptr)
        {
            return false;
        }
        const auto null {[](const Expr& x)
                         {
                             return x.kind == Expr::Kind::Const && x.value == "0";
                         }};
        return (e->a->kind == Expr::Kind::Result && null(*e->b)) || (null(*e->a) && e->b->kind == Expr::Kind::Result);
    }

    void err(const SrcLoc& loc, std::string reason)
    {
        diags_.push_back(Diag {loc, std::move(reason)});
    }

    // ---- the types ----

    // The K of the `is_fn` type `t`: a type of this program whose value type `t` is (null: a defect of the builder)
    const FnType* type_of(const IntType* t) const
    {
        for (const FnType& k : prog_.fn_types())
        {
            if (k.value_type == t)
            {
                return t->fn == &k ? &k : nullptr;
            }
        }
        return nullptr;
    }

    // Record 0076 item 21: whether `t` is `K2 **`, K2 a function type of this program other than `k`: the one shape through which a parameter of a function type may
    // lead to a pointer to a function (`K2 *const *` is the same VIR type, which carries no qualifier)
    bool table_parameter(const Type& t, const FnType& k) const
    {
        if (!t.is_ptr() || t.pointee == nullptr || !fn_int(*t.pointee))
        {
            return false;
        }
        const FnType* element {type_of(t.pointee->int_type)};
        return element != nullptr && element != &k;
    }

    void types()
    {
        int next {1};
        for (const FnType& k : prog_.fn_types())
        {
            if (k.id != next++ || k.c_name.empty() || !k.loc.known() || k.value_type == nullptr ||
                !k.value_type->is_fn || k.value_type->is_enum || k.value_type->fn != &k)
            {
                err(k.loc, "a function type whose number, name, position or value type is wrong (record 0076)");
                continue;
            }
            bool higher {holds_fn(k.ret)};
            for (const Param& p : k.params)
            {
                higher = higher || (holds_fn(p.type) && !table_parameter(p.type, k));
            }
            if (higher)
            {
                err(k.loc, "a function type whose signature mentions a pointer to a function (record 0076: M8)");
            }
            std::set<const Function*> seen;
            for (const FnType::Implementer& i : k.implementers)
            {
                if (i.f == nullptr || functions_.count(i.f) == 0U || i.number <= 0 || !i.site.known() ||
                    !seen.insert(i.f).second)
                {
                    err(k.loc,
                        "an implementer of `" + k.c_name +
                            "` that is no function of the program, twice listed, or without a number or a conversion site (record 0076)");
                    continue;
                }
                const Function& f {*i.f};
                if (f.fn_dispatch != nullptr || f.fn_ext != nullptr || f.pure || f.predicate || f.lemma ||
                    f.deallocates || f.noreturn || f.allocator != Allocator::Platform || i.f == prog_.entry() ||
                    (f.body == nullptr && f.trusted_reason.empty()))
                {
                    err(i.site,
                        "`" + f.c_name +
                            "` is converted to a pointer to a function and is no function a call through one can run (record 0076 item 4)");
                }
                bool same {f.ret == k.ret && f.params.size() == k.params.size()};
                for (size_t p {0U}; same && p < k.params.size(); ++p)
                {
                    same = f.params[p].type == k.params[p].type;
                }
                if (!same)
                {
                    err(i.site, "`" + f.c_name + "` is converted to a pointer to `" + k.c_name +
                                    "`, and its parameters and result are not that type's (record 0076 item 4)");
                }
                // one number per function, one function per number, whatever the types (record 0076 item 2)
                const auto by_f {number_of_.emplace(i.f, i.number)};
                const auto by_n {function_of_.emplace(i.number, i.f)};
                if (by_f.first->second != i.number || by_n.first->second != i.f)
                {
                    err(i.site, "two numbers for one function, or one number for two (record 0076 item 2)");
                }
            }
        }
    }

    // ---- where a pointer to a function may be stored (record 0076 items 9 and 10) ----
    // A member, a global, a `static` local, a local or parameter whose address is taken, a pointee and an element of an array (of them, of structures that hold one by value or of
    // arrays of them: item 10) are storage like any other.  A sequence holds none: `Program::seq_of` builds no sequence of a pointer to a function (or of a structure).

    void constant_rule(const NamedConst& c)
    {
        if (holds_fn(c.type))
        {
            err(c.loc, "the constant '" + c.c_name + "' is a pointer to a function (record 0076: M8)");
        }
        value_free(c.init);
    }

    // The initial value of one object of type pointer to a function (record 0076 item 9), a scalar global's or a leaf's: the number of a function converted to the type or null, as a
    // constant of exactly that type with `value` equal to it (nothing written: `value` "0"), or unknown (record 0041 item 3; what is written may stand).  Never `Null` or `Addr`.
    void fn_initial(const SrcLoc& loc, const std::string& name, const Type& type, GlobalInit kind, const Expr* init,
                    const std::string& value, const Global* target)
    {
        if ((kind != GlobalInit::Value && kind != GlobalInit::Unknown) || target != nullptr)
        {
            err(loc, "the initial value of " + name +
                         ", a pointer to a function, is neither a function, null nor unknown (record 0076 item 9)");
            return;
        }
        const bool known {kind == GlobalInit::Value};
        if (init == nullptr)
        {
            if (known && value != "0")
            {
                err(loc, name + " has no initializer but a value other than 0 (record 0076 item 9)");
            }
            return;
        }
        if (init->kind != Expr::Kind::Const || init->type != type)
        {
            err(init->loc, "the initializer of " + name +
                               " is no function converted to its own function type and no null (record 0076 item 9)");
            return;
        }
        value_rule(*init);
        if (known && init->value != value)
        {
            err(init->loc, "the value of " + name + " is not its initializer's (record 0076 item 9)");
        }
    }

    void global_rule(const Global& g)
    {
        const std::string name {std::string(g.owner != nullptr ? "the `static` local '" : "the global '") + g.c_name +
                                "'"};
        if (fn_int(g.type))
        {
            fn_initial(g.loc, name, g.type, g.init_kind, g.init, g.value, g.target);
        }
        else
        {
            value_free(g.init);
        }
        std::vector<StructLeaf> leaves;
        if (g.type.is_struct() && g.type.struct_type != nullptr)
        {
            leaves = struct_object_leaves(*g.type.struct_type);
        }
        for (size_t k {0U}; k < g.leaves.size(); ++k)
        {
            const GlobalLeaf& l {g.leaves[k]};
            if (k < leaves.size())
            {
                leaf_initial(l, leaves[k].type, l.loc.known() ? l.loc : g.loc,
                             "the member '" + leaves[k].text + "' of " + name, 0);
                continue;
            }
            leaf_value_free(l);
        }
        for (size_t i {0U}; i < g.elems.size(); ++i)
        {
            const GlobalLeaf& l {g.elems[i]};
            if (g.type.is_array() && g.type.element != nullptr)
            {
                leaf_initial(l, *g.type.element, l.loc.known() ? l.loc : g.loc,
                             "the element " + std::to_string(i) + " of " + name, 0);
                continue;
            }
            leaf_value_free(l);
        }
    }

    // The initial values of one object of type `t` that is a member or an element (records 0044 item 8, 0063 item 9, 0064 item 9; 0076 items 9 and 10): a pointer to a function by
    // fn_initial; an array's listed cells each by the element type; a structure element's `leaves` in struct_object_leaves order.  Every other value holds no pointer to a function
    // (the generic rules check the shape of `elems` and `leaves` against the type)
    void leaf_initial(const GlobalLeaf& l, const Type& t, const SrcLoc& loc, const std::string& name, int depth)
    {
        if (depth > 64)
        {
            err(loc, name + " is nested too deeply (record 0076)");
            return;
        }
        if (fn_int(t))
        {
            fn_initial(loc, name, t, l.kind, l.init, l.value, l.target);
            for (const GlobalLeaf& x : l.elems)
            {
                leaf_value_free(x);
            }
            for (const GlobalLeaf& x : l.leaves)
            {
                leaf_value_free(x);
            }
            return;
        }
        value_free(l.init);
        if (t.is_array() && t.element != nullptr)
        {
            for (size_t i {0U}; i < l.elems.size(); ++i)
            {
                const GlobalLeaf& x {l.elems[i]};
                leaf_initial(x, *t.element, x.loc.known() ? x.loc : loc,
                             "the element " + std::to_string(i) + " of " + name, depth + 1);
            }
            for (const GlobalLeaf& x : l.leaves)
            {
                leaf_value_free(x);
            }
            return;
        }
        std::vector<StructLeaf> leaves;
        if (t.is_struct() && t.struct_type != nullptr)
        {
            leaves = struct_object_leaves(*t.struct_type);
        }
        for (size_t i {0U}; i < l.leaves.size(); ++i)
        {
            const GlobalLeaf& x {l.leaves[i]};
            if (i < leaves.size())
            {
                leaf_initial(x, leaves[i].type, x.loc.known() ? x.loc : loc,
                             "the member '" + leaves[i].text + "' of " + name, depth + 1);
                continue;
            }
            leaf_value_free(x);
        }
        for (const GlobalLeaf& x : l.elems)
        {
            leaf_value_free(x);
        }
    }

    void leaf_value_free(const GlobalLeaf& l)
    {
        value_free(l.init);
        for (const GlobalLeaf& e : l.elems)
        {
            leaf_value_free(e);
        }
        for (const GlobalLeaf& e : l.leaves)
        {
            leaf_value_free(e);
        }
    }

    void value_free(const Expr* e)
    {
        if (e != nullptr)
        {
            visited_.clear();
            expr(*e, Mode::NoValues);
        }
    }

    // Whether `f` may return a pointer to a function (record 0076 items 8 and 11): a function with a verified body or one only declared; never a specification function or a method of a
    // function type (item 1: a function type with a function-pointer result is not built)
    static bool returns_fn(const Function& f)
    {
        return !f.pure && !f.predicate && !f.lemma && f.fn_dispatch == nullptr && f.fn_ext == nullptr &&
               (f.body != nullptr || declared_only(f));
    }

    void result_rule(const Function& f)
    {
        // A pointer TO a pointer to a function is a pointer like any other
        if (fn_int(f.ret) && !returns_fn(f) && !fn_getter(f))
        {
            err(f.loc,
                "the result of '" + f.c_name +
                    "' is a pointer to a function, which a specification function or a function type cannot return (record 0076: M8)");
        }
    }

    // A predicate over a cell of a pointer to a function itself (`K *p`): record 0076 item 9 (question 722) admits a STRUCTURE with such a member, not the cell.  A node predicate of an `owning`
    // structure is not one: its body is the cells.
    void predicate_rule(const Function& f)
    {
        if (!f.predicate || f.list_predicate)
        {
            return;
        }
        for (const Param& p : f.params)
        {
            if (p.type.is_ptr() && p.type.pointee != nullptr && fn_int(*p.type.pointee))
            {
                err(p.loc, "the predicate '" + f.c_name + "' is over a pointer to a function (record 0076: M8)");
            }
        }
    }

    // ---- functions ----

    void function(const Function& f)
    {
        cur_ = &f;
        getter_cells_.clear();
        const bool spec {f.pure || f.predicate || f.lemma};
        const Mode mode {spec ? Mode::NoValues : Mode::Code};
        result_rule(f);
        predicate_rule(f);
        for (const Param& p : f.params)
        {
            if (spec && holds_fn(p.type))
            {
                err(p.loc, "a parameter of the specification function '" + f.c_name +
                               "' is a pointer to a function (record 0076: M8)");
            }
        }
        for (const auto& v : f.locals())
        {
            if (fn_int(v->type) && (spec || v->ghost))
            {
                err(v->loc, "a ghost or specification variable '" + v->name +
                                "' that is a pointer to a function (record 0076: M8)");
            }
        }
        for (const Clause& c : f.requires_)
        {
            clause(c, mode);
        }
        const Mode ensures {getter_ensures(f) ? Mode::Getter : mode};
        for (const Clause& c : f.ensures_)
        {
            clause(c, ensures);
        }
        for (const Clause& c : f.decreases_)
        {
            clause(c, Mode::NoValues);
        }
        for (const NamedConst& c : f.local_consts())
        {
            constant_rule(c);
        }
        if (f.pure_body != nullptr)
        {
            const Mode value {getter_shape(f)};
            visited_.clear();
            expr(*f.pure_body, value);
        }
        if (f.body != nullptr)
        {
            stmt(*f.body, mode);
        }
    }

    // an application of a getter of a callback is no condition and no statement's value: it is compared
    void bare_application(const Expr& e)
    {
        if (fn_application(&e))
        {
            err(e.loc,
                "the value of a getter of a pointer to a function that is compared with nothing (record 0076 item 24)");
        }
    }

    void clause(const Clause& c, Mode mode)
    {
        if (c.expr != nullptr)
        {
            visited_.clear();
            bare_application(*c.expr);
            expr(*c.expr, mode);
        }
    }

    void full(const Expr* e, Mode mode)
    {
        if (e != nullptr)
        {
            visited_.clear();
            bare_application(*e);
            expr(*e, mode);
        }
    }

    void stmt(const Stmt& s, Mode mode)
    {
        // no value of a function type is switched on or held by ghost code
        const auto none_of = [&](const Expr* e, const char* what)
        {
            if (e != nullptr && holds_fn(e->type))
            {
                err(s.loc, std::string(what) + " a pointer to a function (record 0076: M8)");
            }
        };
        if (s.fn_impl != nullptr && (cur_ == nullptr || cur_->fn_dispatch == nullptr))
        {
            err(s.loc, "function pointers: a dispatcher branch outside a dispatcher (record 0076)");
        }
        switch (s.kind)
        {
            case Stmt::Kind::Return:
                // record 0076 item 11: a `return` of a pointer to a function gives the function's own result K (item 3: a value never changes its K)
                if (s.expr != nullptr && cur_ != nullptr && (fn_int(s.expr->type) || fn_int(cur_->ret)) &&
                    s.expr->type != cur_->ret)
                {
                    err(s.loc,
                        "returns a value that is not of the function's own pointer-to-function type (record 0076 item 3)");
                }
                break;
            case Stmt::Kind::Switch:
                none_of(s.expr, "a `switch` on");
                break;
            case Stmt::Kind::Case:
                none_of(s.expr, "a `case` value that is");
                break;
            case Stmt::Kind::GhostDecl:
            case Stmt::Kind::GhostAssign:
                none_of(s.expr, "ghost code holds");
                if (holds_fn_application(s.expr))
                {
                    err(s.loc,
                        "ghost code holds the value of a getter of a pointer to a function (record 0076 item 24)");
                }
                break;
            default:
                break;
        }
        full(s.expr, mode);
        full(s.addr, mode);
        for (const Clause& c : s.invariants)
        {
            clause(c, mode);
        }
        for (const Clause& c : s.measure)
        {
            clause(c, Mode::NoValues);
        }
        for (const Expr* c : keeps_conditions(s))
        {
            full(c, mode);
        }
        for (const Stmt* t : {s.then_body, s.else_body, s.body, s.step})
        {
            if (t != nullptr)
            {
                stmt(*t, mode);
            }
        }
        for (const Stmt* t : s.stmts)
        {
            if (t != nullptr)
            {
                stmt(*t, mode);
            }
        }
    }

    // ---- expressions ----

    // Whether the operand `c`, a pointer to a function, may stand as an operand of `e`
    static bool operand_accepted(const Expr& e, const Expr& c)
    {
        switch (e.kind)
        {
            case Expr::Kind::Binary:
                return (e.bop == BinaryOp::Eq || e.bop == BinaryOp::Ne) && e.a != nullptr && e.b != nullptr &&
                       fn_int(e.a->type) && fn_int(e.b->type) && e.a->type.int_type == e.b->type.int_type;
            case Expr::Kind::ToBool:
                return &c == e.a;
            case Expr::Kind::Cond:
                // the arms, never the condition; the arms and the value of one type
                return &c != e.a && e.b != nullptr && e.c != nullptr && fn_int(e.type) && e.b->type == e.type &&
                       e.c->type == e.type;
            case Expr::Kind::Call:
            {
                if (e.callee == nullptr || &c == e.a || &c == e.b || &c == e.c)
                {
                    return false;
                }
                // an argument, and each place it stands at is a parameter of exactly its type
                bool found {false};
                for (size_t k {0U}; k < e.args.size(); ++k)
                {
                    if (e.args[k] != &c)
                    {
                        continue;
                    }
                    if (k >= e.callee->params.size() || e.callee->params[k].type != c.type)
                    {
                        return false;
                    }
                    found = true;
                }
                return found;
            }
            case Expr::Kind::AssignE:
                return &c == e.a && e.var != nullptr && e.var->type == c.type;
            case Expr::Kind::Comma:
                return &c == e.a || (&c == e.b && e.type == c.type);
            // the value written through a pointer to a cell of its own type (never the old value: no `++` on one)
            case Expr::Kind::StoreE:
                return &c == e.a && &c != e.b && e.type == c.type && e.c != nullptr && e.c->type.is_ptr() &&
                       e.c->type.pointee != nullptr && *e.c->type.pointee == c.type;
            // a structure value's leaf of its own type
            case Expr::Kind::Aggregate:
            {
                if (!e.type.is_struct() || e.type.struct_type == nullptr || &c == e.a || &c == e.b || &c == e.c)
                {
                    return false;
                }
                const std::vector<StructLeaf> leaves {struct_value_leaves(*e.type.struct_type)};
                bool found {false};
                for (size_t k {0U}; k < e.args.size(); ++k)
                {
                    if (e.args[k] != &c)
                    {
                        continue;
                    }
                    if (k >= leaves.size() || leaves[k].type != c.type)
                    {
                        return false;
                    }
                    found = true;
                }
                return found;
            }
            case Expr::Kind::ReportAt:
            case Expr::Kind::Old:
                return &c == e.a && e.type == c.type;
            // record 0076 item 24: `cerastes_old_value(g(p))`, and the value of a getter of a callback under its `unfolding`
            case Expr::Kind::OldValue:
                return &c == e.a && e.type == c.type && fn_application(&c);
            case Expr::Kind::Unfolding:
                return &c == e.b && e.type == c.type;
            default:
                return false;
        }
    }

    void expr(const Expr& e, Mode mode)
    {
        if (!visited_.insert(&e).second)
        {
            return;
        }
        // a specification function holds nothing that leads to a pointer to a function, its address included, but the address a getter reads its own callback through
        if (holds_fn(e.type) && !fn_int(e.type) && cur_ != nullptr && (cur_->pure || cur_->predicate || cur_->lemma) &&
            getter_cells_.count(&e) == 0U)
        {
            err(e.loc, "a pointer to a pointer to a function in a specification function (record 0076: M8)");
        }
        // no counted block over such a pointer or over a structure that holds one (record 0076 "Not built"; a range over them is accepted, item 10)
        if (e.kind == Expr::Kind::Atom && e.a != nullptr && e.a->type.is_ptr() && e.a->type.pointee != nullptr &&
            e.atom == AtomKind::OwnsBlock && e.b != nullptr &&
            (holds_fn(*e.a->type.pointee) || holds_fn_value(*e.a->type.pointee)))
        {
            err(e.loc, "a counted block of pointers to functions, or of structures that hold one (record 0076: M8)");
        }
        if (fn_int(e.type))
        {
            if (mode == Mode::NoValues)
            {
                err(e.loc,
                    "a pointer to a function in a measure, a constant, an initializer of static storage or a specification function (record 0076: M8)");
            }
            else
            {
                value_rule(e);
            }
        }
        if (e.kind == Expr::Kind::Call && e.callee != nullptr)
        {
            for (size_t k {e.callee->params.size()}; k < e.args.size(); ++k)
            {
                if (e.args[k] != nullptr && holds_fn(e.args[k]->type))
                {
                    err(e.loc, "a pointer that is or leads to a pointer to a function passed to '" + e.callee->c_name +
                                   "' beyond its parameters (record 0076 item 3)");
                }
            }
        }
        std::vector<const Expr*> operands {e.a, e.b, e.c};
        operands.insert(operands.end(), e.args.begin(), e.args.end());
        for (const Expr* c : operands)
        {
            if (c == nullptr)
            {
                continue;
            }
            if (fn_int(c->type) && !operand_accepted(e, *c))
            {
                err(e.loc,
                    "an operation on a pointer to a function other than `==` and `!=` with a pointer of the same function type, a condition, `?:`, an assignment or a call argument of that type (record 0076 item 2)");
            }
            // record 0076 item 24: a getter's callback is compared, never a condition, an argument or a value of another operation
            if (fn_application(c) &&
                !(e.kind == Expr::Kind::ReportAt || e.kind == Expr::Kind::OldValue ||
                  (e.kind == Expr::Kind::Binary && (e.bop == BinaryOp::Eq || e.bop == BinaryOp::Ne))))
            {
                err(e.loc,
                    "the value of a getter of a pointer to a function other than as an operand of `==` or `!=` (record 0076 item 24)");
            }
            // record 0076 item 10: a quantifier's body reads an element only to compare it (the trailing arguments are values outside the binder)
            const bool outer {in_forall_};
            in_forall_ = in_forall_ || (e.kind == Expr::Kind::Forall && c == e.a);
            expr(*c, mode);
            in_forall_ = outer;
        }
        for (const StrArg& a : e.str_args)
        {
            if (a.root != nullptr)
            {
                expr(*a.root, mode);
            }
        }
        if (((e.kind == Expr::Kind::Apply) || (e.kind == Expr::Kind::Call && e.callee != nullptr && e.callee->lemma)) &&
            std::any_of(e.args.begin(), e.args.end(),
                        [](const Expr* x)
                        {
                            return holds_fn_application(x);
                        }))
        {
            err(e.loc,
                "the argument of a specification function holds the value of a getter of a pointer to a function (record 0076 item 24)");
        }
        if (e.kind == Expr::Kind::Call && e.callee != nullptr && e.callee->fn_ext != nullptr &&
            (cur_ == nullptr || cur_->fn_dispatch != e.callee->fn_ext))
        {
            err(e.loc, "a call of the trusted method of a function type outside its dispatcher (record 0076 item 5)");
        }
    }

    // A node whose value is a pointer to a function
    void value_rule(const Expr& e)
    {
        const FnType* k {type_of(e.type.int_type)};
        if (k == nullptr)
        {
            err(e.loc, "a pointer to a function type that is not in the program (record 0076)");
            return;
        }
        // record 0076 item 10: inside a quantifier's body a pointer to a function is an element read (of the site's state or under `old`) or the null constant, and `operand_accepted`
        // leaves it `==`, `!=` and a condition: no parameter, no designator (it would make a function an implementer inside a specification function), no `?:`, no other value
        if (in_forall_ && !(e.kind == Expr::Kind::Deref || e.kind == Expr::Kind::Old ||
                            e.kind == Expr::Kind::ReportAt || (e.kind == Expr::Kind::Const && e.value == "0")))
        {
            err(e.loc, "a pointer to `" + k->c_name +
                           "` in a quantifier that is no element read and no null constant (record 0076 item 10)");
            return;
        }
        switch (e.kind)
        {
            case Expr::Kind::Const:
            {
                // 0 or the number of an implementer of exactly this type (record 0076 item 2)
                bool found {e.value == "0"};
                for (const FnType::Implementer& i : k->implementers)
                {
                    found = found || e.value == std::to_string(i.number);
                }
                if (!found)
                {
                    err(e.loc, "the value " + e.value + " of a pointer to `" + k->c_name +
                                   "`, which no function converted to that type has (record 0076 item 2)");
                }
                break;
            }
            case Expr::Kind::Local:
            case Expr::Kind::Formal:
            case Expr::Kind::Old:
            case Expr::Kind::Cond:
            case Expr::Kind::AssignE:
            case Expr::Kind::Comma:
            case Expr::Kind::ReportAt:
                break;
            // record 0076 item 9: the load of a cell, whose type is the cell's own function type
            case Expr::Kind::StoreE:
            case Expr::Kind::Deref:
            {
                const Expr* address {e.kind == Expr::Kind::Deref ? e.a : e.c};
                if (address == nullptr || !address->type.is_ptr() || address->type.pointee == nullptr ||
                    *address->type.pointee != e.type)
                {
                    err(e.loc, "a load or a store of a pointer to `" + k->c_name +
                                   "` through a pointer that is not to that type (record 0076 item 3)");
                }
                break;
            }
            case Expr::Kind::Field:
                if (e.a == nullptr || !e.a->type.is_struct() || e.a->type.struct_type == nullptr || e.index < 0 ||
                    static_cast<size_t>(e.index) >= e.a->type.struct_type->members.size() ||
                    e.a->type.struct_type->members[static_cast<size_t>(e.index)].type != e.type)
                {
                    err(e.loc, "a member of a structure value that is not a pointer to `" + k->c_name +
                                   "` (record 0076 item 3)");
                }
                break;
            // record 0076 items 8 and 11: a function's result, at a call of it and in its `ensures`
            case Expr::Kind::Call:
                if (e.callee == nullptr || !returns_fn(*e.callee) || e.callee->ret != e.type)
                {
                    err(e.loc, "a call that does not give the callee's own pointer to `" + k->c_name +
                                   "` (record 0076 items 3 and 11)");
                }
                break;
            // record 0076 item 24: an application of a getter of the same function type, in a function that may state it
            case Expr::Kind::Apply:
                if (e.callee == nullptr || !fn_getter(*e.callee) || e.callee->ret != e.type || cur_ == nullptr ||
                    !states_callbacks(*cur_))
                {
                    err(e.loc,
                        "a value of a pointer to `" + k->c_name +
                            "` that is not the application of a getter of that type in the contract, the invariant or a `check` of a function with a body (record 0076 item 24)");
                }
                break;
            // record 0076 item 24: `cerastes_old_value(g(p))` of such a getter
            case Expr::Kind::OldValue:
                if (!fn_application(e.a))
                {
                    err(e.loc, "an old value of a pointer to `" + k->c_name +
                                   "` that is no application of a getter (record 0076 item 24)");
                }
                break;
            // record 0076 item 24: the one `unfolding` that is the value of a getter of a callback
            case Expr::Kind::Unfolding:
                if (cur_ == nullptr || !fn_getter(*cur_) || cur_->pure_body != &e)
                {
                    err(e.loc,
                        "a pointer to `" + k->c_name +
                            "` under an `unfolding` that is not the value of a getter of that type (record 0076 item 24)");
                }
                break;
            case Expr::Kind::Result:
                if (cur_ == nullptr || !(returns_fn(*cur_) || fn_getter(*cur_)) || cur_->ret != e.type)
                {
                    err(e.loc, "`cerastes_result` of a pointer to `" + k->c_name +
                                   "` outside the contract of a function that returns it (record 0076 item 11)");
                }
                break;
            // record 0076 item 10: an element of an array member of a structure value
            case Expr::Kind::ElemValue:
            {
                const Type* m {nullptr};
                if (e.a != nullptr && e.a->type.is_struct() && e.a->type.struct_type != nullptr && e.index >= 0 &&
                    static_cast<size_t>(e.index) < e.a->type.struct_type->members.size())
                {
                    m = &e.a->type.struct_type->members[static_cast<size_t>(e.index)].type;
                }
                if (m == nullptr || !m->is_array() || m->element == nullptr || *m->element != e.type)
                {
                    err(e.loc, "an element of a structure value's array that is not a pointer to `" + k->c_name +
                                   "` (record 0076 item 3)");
                }
                break;
            }
            default:
                err(e.loc,
                    "an expression of a pointer to `" + k->c_name +
                        "` that is no constant, variable, parameter, load, member, element, `?:`, comma, assignment or function result (record 0076 item 3)");
                break;
        }
    }

    // ---- the dispatcher and the trusted method (record 0076 item 5) ----

    void synthesized()
    {
        std::set<const Function*> claimed;
        for (const FnType& k : prog_.fn_types())
        {
            if (k.call == nullptr && k.ext == nullptr)
            {
                if (!k.implementers.empty())
                {
                    err(k.loc, "a function type with an implementer and no dispatcher (record 0076 item 5)");
                }
                continue;
            }
            if (k.call == nullptr || k.ext == nullptr || k.call == k.ext || functions_.count(k.call) == 0U ||
                functions_.count(k.ext) == 0U)
            {
                err(k.loc, "a function type without both its dispatcher and its trusted method (record 0076 item 5)");
                continue;
            }
            claimed.insert(k.call);
            claimed.insert(k.ext);
            const bool call_ok {k.call->fn_dispatch == &k && k.call->fn_ext == nullptr && signature(*k.call, k)};
            const bool ext_ok {k.ext->fn_ext == &k && k.ext->fn_dispatch == nullptr && signature(*k.ext, k)};
            if (!call_ok || !ext_ok)
            {
                err(k.loc, "the dispatcher or the trusted method of `" + k.c_name +
                               "` does not have the type's signature (record 0076 item 5)");
                continue;
            }
            synthesized_contracts(k);
            dispatcher_body(k);
        }
        for (const Function& f : prog_.functions())
        {
            if ((f.fn_dispatch != nullptr || f.fn_ext != nullptr) && claimed.count(&f) == 0U)
            {
                err(f.loc, "function pointers: a synthesized function without a function type (record 0076)");
            }
            if (f.fn_dispatch == nullptr)
            {
                for (const std::vector<Clause>* clauses : {&f.requires_, &f.ensures_, &f.decreases_})
                {
                    for (const Clause& c : *clauses)
                    {
                        if (c.fn_nonnull)
                        {
                            err(f.loc, "function pointers: the non-null clause outside a dispatcher (record 0076)");
                        }
                    }
                }
            }
        }
    }

    // K's parameters and result, then the pointer; neither pure, a predicate, a lemma, a heap view, `noreturn` nor the entry; no measure
    bool signature(const Function& f, const FnType& k) const
    {
        const size_t n {k.params.size()};
        if (f.ret != k.ret || f.params.size() != n + 1U || f.params[n].type != Type::integer(k.value_type) || f.pure ||
            f.predicate || f.lemma || f.list_predicate || f.noreturn || f.deallocates || f.pure_body != nullptr ||
            f.allocator != Allocator::Platform || f.result_init != InitMarker::None || !f.decreases_.empty() ||
            !f.local_consts().empty() || &f == prog_.entry() || f.locals().size() != n + 1U)
        {
            return false;
        }
        for (size_t i {0U}; i < n; ++i)
        {
            if (f.params[i].type != k.params[i].type)
            {
                return false;
            }
        }
        return true;
    }

public:
    // The atom record 0041 item 12 adds for a `static` local, or the clause that goes with one (its block site, its owning fields): no formal, result or local, and no global
    // but that one
    static const Global* implicit_atom_of(const Clause& c)
    {
        const Expr* e {c.expr};
        if (e == nullptr || e->kind != Expr::Kind::Atom || !e->implicit_atom || e->a == nullptr ||
            e->a->kind != Expr::Kind::GlobalAddr || e->a->global == nullptr || e->a->global->owner == nullptr ||
            e->c != nullptr || !e->args.empty() || e->string_atom || e->vlibc_block)
        {
            return nullptr;
        }
        const Global* g {e->a->global};
        // as `Builder::global_atom` writes it: `owns(g)` of an array is `owns_range` over the whole array, its count the literal number of elements (decision 0063 item 7)
        const bool whole {g->type.is_array()
                              ? e->atom == AtomKind::OwnsRange && e->b != nullptr && e->b->kind == Expr::Kind::Const &&
                                    e->b->type.is_int() && e->b->value == std::to_string(g->type.count)
                              : e->atom == AtomKind::Owns && e->b == nullptr};
        return whole ? g : nullptr;
    }

    static bool companion_of(const Expr* e, const std::set<const Global*>& held)
    {
        if (e == nullptr)
        {
            return true;
        }
        if (e->kind == Expr::Kind::Formal || e->kind == Expr::Kind::Result || e->kind == Expr::Kind::Local ||
            e->kind == Expr::Kind::Call || e->kind == Expr::Kind::Apply ||
            (e->kind == Expr::Kind::GlobalAddr && held.count(e->global) == 0U))
        {
            return false;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (!companion_of(x, held))
            {
                return false;
            }
        }
        for (const Expr* x : e->args)
        {
            if (!companion_of(x, held))
            {
                return false;
            }
        }
        return true;
    }

    // Whether `e` is what `add_static_local_atoms` writes after an implicit atom for the blocks a `static` local owns (decisions 0054 item 5, 0055 item 3): a conjunction of
    // `x == NULL || owns_block(x)`, a site possibly followed by the closure over the owning fields below it.  Positive: nothing else is a companion, so no other clause can
    // stand beside an implicit atom on the trusted method, whose `ensures` are assumed.  `sites` receives the places of the block sites, each of which stands once.
    static bool owned_closure(const Expr* e, std::vector<const Expr*>& sites)
    {
        if (e == nullptr || e->kind != Expr::Kind::Binary)
        {
            return false;
        }
        if (e->bop == BinaryOp::LAnd)
        {
            return owned_closure(e->a, sites) && owned_closure(e->b, sites);
        }
        const Expr* guard {e->a};
        const Expr* site {e->b};
        if (e->bop != BinaryOp::LOr || guard == nullptr || guard->kind != Expr::Kind::Binary ||
            guard->bop != BinaryOp::Eq || guard->b == nullptr || guard->b->kind != Expr::Kind::Null)
        {
            return false;
        }
        if (site != nullptr && site->kind == Expr::Kind::Binary && site->bop == BinaryOp::LAnd)
        {
            if (!owned_closure(site->b, sites))
            {
                return false;
            }
            site = site->a;
        }
        if (site == nullptr || site->kind != Expr::Kind::Atom || site->atom != AtomKind::OwnsBlock ||
            site->implicit_atom || site->vlibc_block || site->b != nullptr || site->c != nullptr ||
            !same_clause_expr(guard->a, site->a))
        {
            return false;
        }
        sites.push_back(site->a);
        return true;
    }

    // Splits a clause list of a function without a body, or of a synthesized function, into the implicit atoms of `static` locals with their companions, in their order
    // (`implicit`; they are a SET, record 0076 item 7: one `owns(s)` or one block twice makes the `requires` infeasible and every implementer's proof vacuous), and the
    // other clauses.  A literal's or a read-only object's group never stands as an atom on a method of a function type (`synthesized`), and as an implicit atom on no
    // function without a body (record 0076 item 8: they never change, so the caller's own hold is right).
    static std::vector<const Clause*> split_implicit(const Function& f, const std::vector<Clause>& clauses,
                                                     std::vector<const Clause*>& implicit, bool synthesized,
                                                     const std::function<void(const SrcLoc&, const std::string&)>& err)
    {
        std::set<const Global*> held;
        std::vector<const Expr*> sites;
        std::vector<const Clause*> rest;
        for (const Clause& c : clauses)
        {
            const Expr* a {c.expr != nullptr && c.expr->kind == Expr::Kind::Atom &&
                                   (synthesized || c.expr->implicit_atom)
                               ? c.expr->a
                               : nullptr};
            if (a != nullptr && (a->kind == Expr::Kind::LiteralAddr ||
                                 (a->kind == Expr::Kind::GlobalAddr && a->global != nullptr && a->global->read_only)))
            {
                err(c.loc,
                    "an atom of a string literal or a read-only object on '" + f.c_name +
                        "', a function without a body, which carries `static` locals' atoms only (record 0076 item 8)");
                continue;
            }
            std::vector<const Expr*> more;
            if (const Global* g {implicit_atom_of(c)})
            {
                if (!held.insert(g).second)
                {
                    err(c.loc, "two atoms of the `static` local '" + g->c_name + "' on '" + f.c_name +
                                   "' (record 0076 item 7: its implicit atoms are a set)");
                }
                implicit.push_back(&c);
            }
            else if (!held.empty() && !c.fn_nonnull && c.expr != nullptr && mentions_global(c.expr) &&
                     companion_of(c.expr, held) && owned_closure(c.expr, more))
            {
                for (const Expr* x : more)
                {
                    for (const Expr* y : sites)
                    {
                        if (same_clause_expr(x, y))
                        {
                            err(c.loc, "one block of a `static` local twice on '" + f.c_name +
                                           "' (record 0076 item 7: its implicit atoms are a set)");
                        }
                    }
                    sites.push_back(x);
                }
                implicit.push_back(&c);
            }
            else
            {
                rest.push_back(&c);
            }
        }
        return rest;
    }

    static bool mentions_global(const Expr* e)
    {
        if (e == nullptr)
        {
            return false;
        }
        if (e->kind == Expr::Kind::GlobalAddr)
        {
            return true;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (mentions_global(x))
            {
                return true;
            }
        }
        for (const Expr* x : e->args)
        {
            if (mentions_global(x))
            {
                return true;
            }
        }
        return false;
    }

    // Whether two clause expressions are one: the same tree, node for node (the source spelling apart).  The trusted method's contract is the dispatcher's, clause for clause
    // (record 0076 item 5): its `ensures` are assumed, so nothing may stand in one and not in the other.
    static bool same_clause_expr(const Expr* a, const Expr* b)
    {
        if (a == nullptr || b == nullptr)
        {
            return a == b;
        }
        if (a->kind != b->kind || !(a->type == b->type) || a->value != b->value || a->var != b->var ||
            a->index != b->index || a->uop != b->uop || a->bop != b->bop || a->atom != b->atom ||
            a->amount != b->amount || a->global != b->global || a->literal != b->literal || a->callee != b->callee ||
            a->implicit_atom != b->implicit_atom || a->vlibc_block != b->vlibc_block ||
            a->string_atom != b->string_atom || a->zero_line != b->zero_line || a->bound_id != b->bound_id ||
            a->bound_type != b->bound_type || a->arg_index != b->arg_index || a->elem_form != b->elem_form ||
            a->explicit_cast != b->explicit_cast || a->yields_old != b->yields_old || a->args.size() != b->args.size())
        {
            return false;
        }
        for (size_t i {0U}; i < a->args.size(); ++i)
        {
            if (!same_clause_expr(a->args[i], b->args[i]))
            {
                return false;
            }
        }
        return same_clause_expr(a->a, b->a) && same_clause_expr(a->b, b->b) && same_clause_expr(a->c, b->c);
    }

    static bool same_clauses(const std::vector<const Clause*>& a, const std::vector<const Clause*>& b)
    {
        if (a.size() != b.size())
        {
            return false;
        }
        for (size_t i {0U}; i < a.size(); ++i)
        {
            if (!same_clause_expr(a[i]->expr, b[i]->expr))
            {
                return false;
            }
        }
        return true;
    }

private:
    // The trusted method: bodiless, the record's reason, the type's contract (nothing for a plain type), and the dispatcher's implicit atoms of `static` locals (record 0076
    // item 8: those of every escaped function, which the encoder alone knows).  Its `ensures` are assumed, so both lists are compared node for node.
    void synthesized_contracts(const FnType& k)
    {
        const Function& ext {*k.ext};
        const Function& call {*k.call};
        if (ext.body != nullptr ||
            ext.trusted_reason != "a function this unit did not convert to `" + k.c_name + "`: another unit's proof")
        {
            err(ext.loc, "the trusted method of `" + k.c_name +
                             "` has a body or another reason than the record's (record 0076 item 5)");
        }
        if (call.body == nullptr || !call.trusted_reason.empty())
        {
            err(call.loc, "the dispatcher of `" + k.c_name + "` has no body (record 0076 item 5)");
        }
        std::vector<const Clause*> ext_req_implicit;
        std::vector<const Clause*> ext_ens_implicit;
        std::vector<const Clause*> req_implicit;
        std::vector<const Clause*> ens_implicit;
        const auto say = [this](const SrcLoc& at, const std::string& why)
        {
            err(at, why);
        };
        const std::vector<const Clause*> ext_req {split_implicit(ext, ext.requires_, ext_req_implicit, true, say)};
        const std::vector<const Clause*> ext_ens {split_implicit(ext, ext.ensures_, ext_ens_implicit, true, say)};
        std::vector<const Clause*> req {split_implicit(call, call.requires_, req_implicit, true, say)};
        const std::vector<const Clause*> ens {split_implicit(call, call.ensures_, ens_implicit, true, say)};
        if (!same_clauses(req_implicit, ext_req_implicit) || !same_clauses(ens_implicit, ext_ens_implicit))
        {
            err(call.loc, "the implicit atoms of the trusted method of `" + k.c_name +
                              "` are not the dispatcher's, clause for clause (record 0076 item 8)");
        }
        // the dispatcher's `requires`: the type's clauses, then `fp != NULL`
        const int fp {static_cast<int>(k.params.size())};
        const Clause* last {req.empty() ? nullptr : req.back()};
        const Expr* e {last == nullptr ? nullptr : last->expr};
        const bool nonnull {last != nullptr && last->fn_nonnull && e != nullptr && e->kind == Expr::Kind::Binary &&
                            e->bop == BinaryOp::Ne && e->a != nullptr && e->b != nullptr &&
                            e->a->kind == Expr::Kind::Formal && e->a->index == fp &&
                            e->a->type == Type::integer(k.value_type) && e->b->kind == Expr::Kind::Const &&
                            e->b->value == "0" && e->b->type == e->a->type};
        if (!nonnull)
        {
            err(call.loc, "the `requires` of the dispatcher of `" + k.c_name +
                              "` does not end with `fp != NULL` (record 0076 item 6)");
            return;
        }
        req.pop_back();
        if (!k.contracted && (!ext_req.empty() || !ext_ens.empty() || !req.empty() || !ens.empty()))
        {
            err(call.loc, "a clause on the dispatcher or the trusted method of `" + k.c_name +
                              "`, a plain type, whose contract is empty (record 0076 item 1)");
        }
        if (!same_clauses(req, ext_req) || !same_clauses(ens, ext_ens))
        {
            err(call.loc, "the contract of the trusted method of `" + k.c_name +
                              "` is not the dispatcher's, clause for clause (record 0076 item 5)");
        }
        for (const std::vector<const Clause*>* list :
             {static_cast<const std::vector<const Clause*>*>(&req), &ens, &ext_req, &ext_ens})
        {
            for (const Clause* c : *list)
            {
                if (c->fn_nonnull)
                {
                    err(c->loc, "the non-null clause of a dispatcher twice (record 0076 item 6)");
                }
            }
        }
    }

    // The argument of a call in a dispatcher that passes its parameter `i` on unchanged: the variable, or for a structure the aggregate of the reads of the copy's cells, each in
    // value order
    static bool passes_param(const Function& f, int i, const Expr* a)
    {
        const Var* v {f.param_var(i)};
        const Type& t {f.params[static_cast<size_t>(i)].type};
        if (a == nullptr || a->type != t)
        {
            return false;
        }
        if (!t.is_struct())
        {
            return a->kind == Expr::Kind::Local && a->var == v;
        }
        if (a->kind != Expr::Kind::Aggregate)
        {
            return false;
        }
        const std::vector<ValueCell> cells {value_cells(t)};
        if (a->args.size() != cells.size())
        {
            return false;
        }
        for (size_t c {0U}; c < cells.size(); ++c)
        {
            const Expr* x {a->args[c]};
            if (x == nullptr || x->kind != Expr::Kind::Deref)
            {
                return false;
            }
            const std::vector<ValueStep>& steps {cells[c].steps};
            size_t n {steps.size()};
            for (x = x->a; x != nullptr && (x->kind == Expr::Kind::MemberAddr || x->kind == Expr::Kind::ElemAddr);
                 x = x->a)
            {
                if (n == 0U)
                {
                    return false;
                }
                const ValueStep& s {steps[--n]};
                const bool member {x->kind == Expr::Kind::MemberAddr};
                if (s.index == member)
                {
                    return false;
                }
                if (member ? static_cast<unsigned long long>(x->index) != s.value
                           : (x->b == nullptr || x->b->kind != Expr::Kind::Const ||
                              x->b->value != std::to_string(s.value) || x->elem_form != ElemForm::Subscript))
                {
                    return false;
                }
            }
            if (n != 0U || x == nullptr || x->kind != Expr::Kind::AddrOf || x->var != v)
            {
                return false;
            }
        }
        return true;
    }

    // Whether `c` is the call of `callee` with the dispatcher's parameters, followed by the pointer when `with_fp`
    bool passes_on(const Function& f, const Expr* c, const Function* callee, size_t n, bool with_fp) const
    {
        if (c == nullptr || c->kind != Expr::Kind::Call || c->callee != callee ||
            c->args.size() != n + (with_fp ? 1U : 0U))
        {
            return false;
        }
        for (size_t i {0U}; i < c->args.size(); ++i)
        {
            if (!passes_param(f, static_cast<int>(i), c->args[i]))
            {
                return false;
            }
        }
        return true;
    }

    // Record 0076 item 5 ("A string in a contract type's contract"): the strings the call `c` of the dispatcher `f` passes on to `callee`.  One `StrArg` per string parameter of the callee, in
    // order, each the dispatcher's OWN string of the SAME parameter (case (ii) of record 0075 item 6 without an offset: the root is the formal itself), of the same kind of atom.  Nothing
    // else: a wrong pairing would give the callee another `cerastes_strlen` than the one the caller's proof spoke of
    static bool passes_strings(const Function& f, const Expr& c, const Function& callee, std::string& why)
    {
        const std::vector<int> sp {string_params(callee)};
        if (c.str_args.size() != sp.size())
        {
            why = "does not pass one string for each string parameter of `" + callee.c_name + "`";
            return false;
        }
        for (size_t i {0U}; i < sp.size(); ++i)
        {
            const int j {sp[i]};
            if (j < 0 || static_cast<size_t>(j) >= f.params.size())
            {
                why = "passes a string of a parameter that does not exist";
                return false;
            }
            const Expr* mine {string_atom_of(f, j)};
            if (mine == nullptr || mine->atom != string_atom_of(callee, j)->atom)
            {
                why = "calls `" + callee.c_name +
                      "`, which needs a string on a parameter on which the type gives none, or another kind of string";
                return false;
            }
            const StrArg& a {c.str_args[i]};
            const Expr* r {a.root};
            if (a.param != j || a.kind != StrRoot::OwnParam || r == nullptr || r->kind != Expr::Kind::Formal ||
                r->index != j || r->type != f.params[static_cast<size_t>(j)].type)
            {
                why = "passes another string than its own of the same parameter to `" + callee.c_name + "`";
                return false;
            }
        }
        return true;
    }

    // Record 0076 item 5: `if (fp == f1) return f1(args); ... if (fp == fN) return fN(args); return fnptr_ext_<k>(args, fp);`, one branch per implementer, in their order
    void dispatcher_body(const FnType& k)
    {
        const Function& f {*k.call};
        const size_t n {k.params.size()};
        const bool void_k {k.ret.is_void()};
        const Stmt* body {f.body};
        if (body == nullptr || body->kind != Stmt::Kind::Block || body->stmts.size() != k.implementers.size() + 1U)
        {
            err(f.loc,
                "the dispatcher of `" + k.c_name +
                    "` does not have one branch for each function converted to the type and the trusted call (record 0076 item 5)");
            return;
        }
        for (size_t i {0U}; i < k.implementers.size(); ++i)
        {
            const FnType::Implementer& impl {k.implementers[i]};
            const Stmt* s {body->stmts[i]};
            const Expr* c {s != nullptr && s->kind == Stmt::Kind::If ? s->expr : nullptr};
            bool ok {c != nullptr && s->else_body == nullptr && s->then_body != nullptr && s->fn_impl == impl.f &&
                     s->fn_site.file == impl.site.file && s->fn_site.line == impl.site.line &&
                     s->fn_site.column == impl.site.column && c->kind == Expr::Kind::Binary && c->bop == BinaryOp::Eq &&
                     c->a != nullptr && c->b != nullptr && c->a->kind == Expr::Kind::Local &&
                     c->a->var == f.param_var(static_cast<int>(n)) && c->b->kind == Expr::Kind::Const &&
                     c->b->type == Type::integer(k.value_type) && c->b->value == std::to_string(impl.number)};
            if (ok && !void_k)
            {
                const Stmt* r {s->then_body};
                ok = r->kind == Stmt::Kind::Return && passes_on(f, r->expr, impl.f, n, false);
            }
            else if (ok)
            {
                const Stmt* b {s->then_body};
                ok = b->kind == Stmt::Kind::Block && b->stmts.size() == 2U && b->stmts[0U] != nullptr &&
                     b->stmts[1U] != nullptr && b->stmts[0U]->kind == Stmt::Kind::ExprStmt &&
                     passes_on(f, b->stmts[0U]->expr, impl.f, n, false) && b->stmts[1U]->kind == Stmt::Kind::Return &&
                     b->stmts[1U]->expr == nullptr;
            }
            if (!ok)
            {
                err(f.loc, "a branch of the dispatcher of `" + k.c_name +
                               "` is not `if (fp == f) return f(...)` for its function (record 0076 item 5)");
                continue;
            }
            const Stmt* t {void_k ? s->then_body->stmts[0U] : s->then_body};
            std::string why;
            if (!passes_strings(f, *t->expr, *impl.f, why))
            {
                err(impl.site, "a branch of the dispatcher of `" + k.c_name + "` " + why + " (record 0076 item 5)");
            }
        }
        const Stmt* last {body->stmts.back()};
        const Stmt::Kind want {void_k ? Stmt::Kind::ExprStmt : Stmt::Kind::Return};
        if (last == nullptr || last->kind != want || !passes_on(f, last->expr, k.ext, n + 1U, false))
        {
            err(f.loc, "the dispatcher of `" + k.c_name +
                           "` does not end with the call of its trusted method (record 0076 item 5)");
            return;
        }
        std::string why;
        if (!passes_strings(f, *last->expr, *k.ext, why) || string_params(*k.ext) != string_params(f))
        {
            err(f.loc, "the trusted call of the dispatcher of `" + k.c_name + "` " +
                           (why.empty() ? std::string("has other string parameters than the dispatcher") : why) +
                           " (record 0076 item 5)");
        }
    }

    const Program& prog_;
    std::vector<Diag>& diags_;
    std::set<const Function*> functions_;
    std::map<const Function*, int> number_of_;
    std::map<int, const Function*> function_of_;
    std::set<const Expr*> visited_; // of the expression being walked (a DAG)
    std::set<const Expr*>
        getter_cells_; // of the current function: the addresses through which a getter reads its own callback (record 0076 item 24)
    const Function* cur_ {nullptr};
    bool in_forall_ {false}; // walking a quantifier's body (record 0076 item 10)
};

class Checker
{
public:
    explicit Checker(const Program& p) : prog_(p)
    {
        for (const Function& f : p.functions())
        {
            functions_.insert(&f);
        }
        for (const StructType& st : p.structs())
        {
            structs_.insert(&st);
        }
        for (const Function& f : p.functions())
        {
            has_list_predicate_ = has_list_predicate_ || f.list_predicate;
        }
    }

    std::vector<Diag> run()
    {
        // record 0076: the typing rule of function pointers and the shape of the synthesized functions, before every other rule (the rules below read an `is_fn` value only
        // where these accepted it)
        if (FnRules::applies(prog_))
        {
            FnRules(prog_, diags_).run();
            if (!diags_.empty())
            {
                return std::move(diags_);
            }
        }
        for (const StructType& st : prog_.structs())
        {
            struct_type(st);
        }
        for (const NamedConst& c : prog_.named_consts())
        {
            named_const(c, "the named constant");
        }
        for (const Global& g : prog_.globals())
        {
            global(g);
        }
        literal_table();
        entry();
        for (const Function& f : prog_.functions())
        {
            function(f);
        }
        literal_holder_rules();
        read_only_rules();
        application_graph();
        predicate_cycle_rule();
        node_predicate_rule();
        // record 0070 item 1 (question 7): a predicate met as the nested callee of a read predicate is read (its body is part of the program)
        for (bool grew {true}; grew;)
        {
            grew = false;
            for (const Function& f : prog_.functions())
            {
                if (!f.predicate || named_predicates_.count(&f) == 0U)
                {
                    continue;
                }
                for (const PredicateBody::Link& l : f.pbody.links)
                {
                    if (l.callee != nullptr && named_predicates_.insert(l.callee).second)
                    {
                        grew = true;
                    }
                }
            }
        }
        for (const Function& f : prog_.functions())
        {
            if (f.predicate && !f.list_predicate && named_predicates_.count(&f) == 0U)
            {
                err(f.loc,
                    "the predicate '" + f.c_name +
                        "' is not named by any instance, `fold` or `unfold` (record 0069 item 1: an unread predicate is not part of the program)");
            }
        }
        return std::move(diags_);
    }

private:
    void err(const SrcLoc& loc, std::string reason)
    {
        diags_.push_back(Diag {loc, std::move(reason)});
    }

    // The `owning` member that `e` reads through a pointer to its structure (`x->m`, `Deref(MemberAddr(x))`), or null.
    static const StructMember* owning_member_read(const Expr& e)
    {
        const Expr* cell {e.kind == Expr::Kind::Deref ? e.a : nullptr};
        if (cell == nullptr || cell->kind != Expr::Kind::MemberAddr || cell->a == nullptr || !cell->a->type.is_ptr() ||
            cell->a->type.pointee == nullptr || !cell->a->type.pointee->is_struct() ||
            cell->a->type.pointee->struct_type == nullptr || cell->index < 0 ||
            static_cast<size_t>(cell->index) >= cell->a->type.pointee->struct_type->members.size())
        {
            return nullptr;
        }
        const StructMember& m {cell->a->type.pointee->struct_type->members[static_cast<size_t>(cell->index)]};
        return m.owning ? &m : nullptr;
    }

    // Record 0087 item 4: `v->data`, where `v` is an `owning` pointer local whose address is taken (not a parameter's copy) and `data` an `owning` member of `v`'s own pointee.
    // The one shape `Deref(MemberAddr(Local v))` is matched (`(*v).data` is the same tree) and not a number of loads, which `v->a.data` would pass too.
    static bool taken_owner_field(const Expr& e)
    {
        if (owning_member_read(e) == nullptr)
        {
            return false;
        }
        const Expr& base {*e.a->a};
        return base.kind == Expr::Kind::Local && base.var != nullptr && base.var->address_taken && base.var->owning &&
               !base.var->is_param_copy;
    }

    static bool is_enum(const Type& t)
    {
        return t.is_int() && t.int_type != nullptr && t.int_type->is_enum;
    }

    static bool scalar_type(const Type& t)
    {
        if (t.is_bool())
        {
            return true;
        }
        // record 0076: a pointer to a function type (`is_fn`, no bits) is a value; `FnRules` has said where it may stand
        return t.is_int() && t.int_type != nullptr &&
               (t.int_type->is_fn || (t.int_type->bits >= 1 && t.int_type->bits <= 128));
    }

    // A pointer type decisions 0032 item 2, 0040 item 2 and 0043 item 2 accept: its innermost pointee is a bool, an integer type, an enumeration or a
    // struct of the program (validated once by struct_type, so a self-referential `struct node *next` is no recursion here), through any number of
    // pointer levels.
    bool accepted_pointer(const Type& t) const
    {
        if (!t.is_ptr() || t.pointee == nullptr)
        {
            return false;
        }
        if (t.pointee->is_ptr())
        {
            return accepted_pointer(*t.pointee);
        }
        if (t.pointee->is_struct())
        {
            return t.pointee->struct_type != nullptr && structs_.count(t.pointee->struct_type) != 0U;
        }
        return scalar_type(*t.pointee);
    }

    // Decision 0043 item 2: a struct of the program is a non-empty list of uniquely named members, each a bool, an integer or an enumeration, an
    // accepted pointer or a nested struct that does not contain the struct itself by value.
    // Decision 0064 item 4 (trap 5): the structure a member holds by value, through any number of array dimensions (`struct T a[2][3]` holds `struct T`), or null
    static const StructType* held_struct(const Type& t)
    {
        const Type* x {&t};
        for (int depth {0}; x->is_array() && x->element != nullptr && depth < 64; ++depth)
        {
            x = x->element;
        }
        return x->is_struct() ? x->struct_type : nullptr;
    }
    bool contains_by_value(const StructType& from, const StructType* target, int depth) const
    {
        if (depth > 64)
        {
            return true; // an absurd nesting is a cycle for our purposes
        }
        for (const StructMember& m : from.members)
        {
            const StructType* inner {held_struct(m.type)};
            if (inner == nullptr)
            {
                continue;
            }
            if (inner == target || contains_by_value(*inner, target, depth + 1))
            {
                return true;
            }
        }
        return false;
    }
    // Decision 0055 item 2: the owning-field graph has an edge from a structure to the pointee structure of each of its owning fields and to each by-value
    // member structure.  Whether `target` is reachable from `from`; `seen` holds the structures already expanded, so the walk ends on any graph.
    bool owning_reaches(const StructType& from, const StructType* target, std::set<const StructType*>& seen) const
    {
        for (const StructMember& m : from.members)
        {
            const StructType* next {nullptr};
            if (held_struct(m.type) != nullptr)
            {
                next = held_struct(m.type); // by value, or by value in an array (decision 0064 item 4, trap 5)
            }
            else if (m.owning && m.type.is_ptr() && m.type.pointee != nullptr && m.type.pointee->is_struct())
            {
                next = m.type.pointee->struct_type;
            }
            if (next != nullptr &&
                (next == target || (seen.insert(next).second && owning_reaches(*next, target, seen))))
            {
                return true;
            }
        }
        return false;
    }

    void struct_type(const StructType& st)
    {
        const std::string name {"the struct '" + st.c_name + "'"};
        array_with_marked(st);
        const auto& ss {prog_.structs()};
        if (st.id < 0 || static_cast<size_t>(st.id) >= ss.size() || &ss[static_cast<size_t>(st.id)] != &st)
        {
            err(st.loc, name + " has an id that is not its index");
        }
        if (st.name.empty())
        {
            err(st.loc, name + " has no display name");
        }
        if (!st.loc.known())
        {
            err(st.loc, name + " has no source position");
        }
        if (st.members.empty())
        {
            err(st.loc, name + " has no members (an empty struct, decision 0043 item 2)");
        }
        std::set<std::string> names;
        for (const StructMember& m : st.members)
        {
            if (m.name.empty())
            {
                err(m.loc.known() ? m.loc : st.loc, name + " has an unnamed member (decision 0043 item 2)");
            }
            else if (!names.insert(m.name).second)
            {
                err(m.loc.known() ? m.loc : st.loc, name + " has two members named '" + m.name + "'");
            }
            if (!m.loc.known())
            {
                err(st.loc, "the member '" + m.name + "' of " + name + " has no source position");
            }
            if (m.type.is_struct())
            {
                if (m.type.struct_type == nullptr || structs_.count(m.type.struct_type) == 0U)
                {
                    err(m.loc, "the member '" + m.name + "' of " + name + " is a struct that is not in the program");
                }
                else if (m.type.struct_type == &st || contains_by_value(*m.type.struct_type, &st, 0))
                {
                    err(m.loc, "the member '" + m.name + "' of " + name + " contains the struct itself by value");
                }
                else if (std::set<const StructType*> seen; owning_reaches(*m.type.struct_type, &st, seen))
                {
                    // record 0073 item 1 ("Not built"): a cycle through a by-value member, even one that also has owning edges (two structures that own each other, one of them held by value in the other), is M8
                    err(m.loc,
                        "the member '" + m.name + "' of " + name +
                            " makes the struct own itself through a by-value member (record 0073 item 1: a cycle through a by-value member is M8)");
                }
            }
            else if (m.type.is_ptr())
            {
                if (!accepted_pointer(m.type))
                {
                    err(m.loc, "the member '" + m.name + "' of " + name + " is " + pointer_reason(m.type));
                }
            }
            else if (m.type.is_array())
            {
                // decision 0063 items 2 and 3 (M4.5e1e1 part C): an array member is one dimension of at least one element of a scalar (the block `member(X, k)` of that length);
                // decision 0064 items 1 and 2 (Part C2): or of verified structures with no array member and no `owning` or `ref_to_uninit` member (local_array_type's rule)
                // decision 0064 items 3 and 13 (Part E, slice 3b): or a MATRIX of scalars (`int m[2][3]`: two dimensions, the cell a bool, an integer, an enumeration or an accepted pointer)
                // (slice 3c-4: a member array of structures may have array members of scalars in its element)
                if (!local_array_type(m.type, true) && !local_matrix_type(m.type))
                {
                    err(m.loc,
                        "the member '" + m.name + "' of " + name + " is " + automatic_array_reason(m.type, true));
                }
                else if (const StructType* inner {held_struct(m.type)};
                         inner != nullptr && (inner == &st || contains_by_value(*inner, &st, 0)))
                {
                    err(m.loc, "the member '" + m.name + "' of " + name + " contains the struct itself by value");
                }
                else if (std::set<const StructType*> seen; inner != nullptr && owning_reaches(*inner, &st, seen))
                {
                    err(m.loc,
                        "the member '" + m.name + "' of " + name +
                            " makes the struct own itself through a by-value member (record 0073 item 1: a cycle through a by-value member is M8)");
                }
            }
            else if (!scalar_type(m.type))
            {
                err(m.loc, "the member '" + m.name + "' of " + name +
                               " is not a bool, an integer, a pointer or a struct (decision 0043 item 2)");
            }
            if (m.owning)
            {
                // decision 0055 item 2: a pointer to an object, and no cycle (recursive ownership is M4.5f4's: the closure would not terminate)
                if (!m.type.is_ptr() || m.type.pointee == nullptr)
                {
                    err(m.loc,
                        "the owning member '" + m.name + "' of " + name + " is not a pointer (decision 0055 item 2)");
                }
                else if (pointee_has_aggregate_array(m.type))
                {
                    err(m.loc, "the owning member '" + m.name + "' of " + name +
                                   " points to a struct with an array member of structures or arrays (" + kItem15 +
                                   ")");
                }
                else if (m.type.pointee->is_struct() && m.type.pointee->struct_type != nullptr)
                {
                    // record 0073 item 1 (Parts C and P): a node is a structure on a cycle of the owning graph; an owning member of a node is a link when its pointee is a node, else a payload (an integer type, or a structure that is
                    // no node and has no owning or marked member at any by-value depth).  Refused: a node whose shape is not a node's (`list_node`), a payload structure with an owning or marked member (M8), and a cycle that needs
                    // a by-value edge (M8; the owning edges alone make a node cycle)
                    const bool link {is_node_link(st, m)};
                    std::set<const StructType*> seen;
                    if (link && !list_node(st))
                    {
                        err(m.loc,
                            "the owning member '" + m.name + "' of " + name +
                                " makes the struct own itself (decision 0055 item 2; a node's members are links, payloads, scalars and non-owning links to structures, record 0073 item 1)");
                    }
                    else if (!link && is_node(st))
                    {
                        if (const std::string why {payload_refusal(st, m)}; !why.empty())
                        {
                            err(m.loc, "the owning member '" + m.name + "' of " + name +
                                           " makes the struct own itself (decision 0055 item 2; " + why + ")");
                        }
                    }
                    else if (!link && owning_reaches(*m.type.pointee->struct_type, &st, seen))
                    {
                        err(m.loc,
                            "the owning member '" + m.name + "' of " + name +
                                " makes the struct own itself through a by-value member (decision 0055 item 2, record 0073 item 1: a cycle through a by-value member is M8)");
                    }
                }
                else if (is_node(st))
                {
                    // record 0073 item 1 (Part P): a payload that is no structure is one integer type (`bool`, an enumeration and `char` included); a pointer, an array, a `void` or a floating type is M8
                    if (const std::string why {payload_refusal(st, m)}; !why.empty())
                    {
                        err(m.loc, "the owning member '" + m.name + "' of " + name +
                                       " is not accepted (decision 0055 item 2; " + why + ")");
                    }
                }
            }
            if (m.ref_to_uninit && (!m.type.is_ptr() || m.type.pointee == nullptr || m.type.pointee->is_void()))
            {
                // decision 0058 item 4 (a backstop of the encoder): a pointer to an object type
                err(m.loc, "the `ref_to_uninit` member '" + m.name + "' of " + name +
                               " is not a pointer to an object (decision 0058 item 4)");
            }
            const_member_rules(m, name);
        }
    }

    // Record 0078 item 10, the member kinds a `const` member may have (positive identification): a bool, an integer (an enumeration and a pointer to a function included), a pointer, an array of
    // these of one dimension or of rows, and a structure by value.  A `const` member that is, or holds by value, an array of structures is none; one that is itself, or holds by value, an `owning`
    // or `ref_to_uninit` member is none; a `ref_to_uninit` member may not point to a type with a `const` leaf.  The other refusals (`volatile`, `_Atomic`, a bit-field, a reference, a union, C++'s
    // class features) have no spelling in the VIR.
    void const_member_rules(const StructMember& m, const std::string& name)
    {
        const std::string item {" (record 0078 item 10)"};
        if (m.ref_to_uninit && m.type.is_ptr() && m.type.pointee != nullptr && has_const_leaf(*m.type.pointee))
        {
            err(m.loc, "internal: the `ref_to_uninit` member '" + m.name + "' of " + name +
                           " points to a type with a `const` member" + item);
        }
        if (!m.is_const)
        {
            return;
        }
        const std::string who {"internal: the `const` member '" + m.name + "' of " + name};
        const bool kind_ok {frozen_scalar_type(m.type) ||
                            (m.type.is_array() && m.type.element != nullptr && m.type.count != 0U &&
                             frozen_element_problem(*m.type.element).empty()) ||
                            m.type.is_struct()};
        if (!kind_ok)
        {
            err(m.loc, who + " has a type that no `const` member has" + item);
        }
        if (holds_struct_array(m.type))
        {
            err(m.loc, who + " is, or holds, an array of structures" + item);
        }
        if (m.owning || m.ref_to_uninit || holds_marked(m.type))
        {
            err(m.loc, who + " is, or holds, an `owning` or `ref_to_uninit` member" + item);
        }
    }

    // Decision 0063 item 1 (question 293): a struct with both an array member and an `owning` or `ref_to_uninit` member, at any depth of its nest, is refused (M8 for an array member of structures or arrays, decision 0064 item 15)
    void array_with_marked(const StructType& st)
    {
        if (struct_has_aggregate_array(st) && struct_has_marked(st))
        {
            err(st.loc,
                "the struct '" + st.c_name +
                    "' has an array member of structures or arrays and an `owning` or `ref_to_uninit` member (" +
                    kItem15 + ")");
        }
    }

    // Why a pointer type is not accepted (empty when it is, or when `t` is no pointer).
    std::string pointer_reason(const Type& t) const
    {
        if (!t.is_ptr() || accepted_pointer(t))
        {
            return "";
        }
        const Type* in {&t};
        while (in->is_ptr() && in->pointee != nullptr)
        {
            in = in->pointee;
        }
        if (in->is_array())
        {
            // decision 0064 items 4 and 13 (Part E): `Ptr(Array)` is the type of a row PARAMETER (`T (*a)[M]`, Part E's slice 2 accepts it there) and of nothing else: not a local, a member, a
            // result, a cell (a pointer to it), a cast's type or a temporary; the address of an array object is the base of an element address, in `array_addr_ok_`, and no other value
            return "a pointer to " + in->str() +
                   " (decision 0064 item 13: a pointer to an array is the type of a row parameter and of nothing else)";
        }
        return "a pointer to " + (in->is_ptr() ? std::string("an unknown type") : in->str()) +
               " (decisions 0032 item 2, 0040 item 2, 0043 item 2)";
    }

    // Decision 0059 items 1 and 2: the type of an automatic array local, one dimension of at least one element of a bool, an integer, an enumeration or an
    // accepted pointer (a pointer to an object type; an array of arrays, of structures, of `void *` and every other element type is refused).
    bool array_local_type(const Type& t) const
    {
        if (!t.is_array() || t.element == nullptr || t.count == 0U)
        {
            return false;
        }
        const Type& e {*t.element};
        return e.is_ptr() ? accepted_pointer(e) : scalar_type(e);
    }
    // Decision 0064 item 13 (Part E, slice 2): the type of a ROW PARAMETER, a pointer to a row of scalars (`T (*a)[M]`, `T a[][M]`, `T a[N][M]`): `Ptr(Array(scalar, M))`, M >= 1, the row's cell a bool,
    // an integer, an enumeration or an accepted pointer (depth 2; a row of rows is slice 4's).  It is the type of a parameter and of that parameter's own copy, and of nothing else.
    bool row_param_type(const Type& t) const
    {
        return t.is_ptr() && t.pointee != nullptr && t.pointee->is_array() && array_local_type(*t.pointee);
    }
    // Decision 0064 item 13, "Three dimensions" (slice 2): the type of a MATRIX-ROW PARAMETER, a pointer to a matrix of scalars (`T (*a)[R][C]`, `T a[][R][C]`, `T a[N][R][C]`): `Ptr(Array(Array(scalar,
    // C), R))`, the cell as in row_param_type.  Beside row_param_type, never in it: row_param_type itself gates nothing today; the range-atom rule (range_atom_operands) and the pure-function rule gate by any_row_param_type, which covers both.
    bool matrix_param_type(const Type& t) const
    {
        return t.is_ptr() && t.pointee != nullptr && local_matrix_type(*t.pointee);
    }
    // a parameter that is a pointer to a row or to a matrix (the type of the parameter's own copy and of nothing else)
    bool any_row_param_type(const Type& t) const
    {
        return row_param_type(t) || matrix_param_type(t);
    }
    // The parameter's own copy of a row parameter, or its formal: the only two nodes whose value is a row pointer
    static bool row_param_node(const Expr& e)
    {
        return (e.kind == Expr::Kind::Local && e.var != nullptr && e.var->is_param_copy) ||
               e.kind == Expr::Kind::Formal;
    }
    std::string array_reason(const Type& t) const
    {
        if (!t.is_array() || t.element == nullptr)
        {
            return "an array without an element type";
        }
        if (t.count == 0U)
        {
            return "an array of no elements (decision 0059 item 2: the bound is at least 1)";
        }
        return "an array of " + t.element->str() +
               " (decision 0059 items 1 and 2: the element is a bool, an integer, an enumeration or a pointer to an object type)";
    }

    // Decision 0064 items 1 and 2 (Part B): the type of an AUTOMATIC array local, array_local_type's or one whose element is a verified structure.  (array_local_type itself
    // stays the one of members and globals: Part C.)  The element structure has no `owning` or `ref_to_uninit` member at any depth (M8) and no array member at any depth
    // (a depth-2 leaf path: Part E).
    bool local_array_type(const Type& t, bool elem_arrays = false) const
    {
        if (array_local_type(t))
        {
            return true;
        }
        if (!t.is_array() || t.element == nullptr || t.count == 0U || !t.element->is_struct() ||
            t.element->struct_type == nullptr || structs_.count(t.element->struct_type) == 0U)
        {
            return false;
        }
        // decision 0064 items 2, 3 and 13 (Part E, slice 3c-1): the element may have array members of SCALARS directly (`struct P { int n; int a[3]; }`, a leaf path with one member step and one index
        // step: `v[i].a[j]`); an array member of structures or arrays, a matrix, and an array member of a nested structure stay refused
        // (`elem_arrays`: an automatic local only, slice 3c-1; a global, a `static` local and a member keep the refusal until 3c-3 and 3c-4)
        return !struct_has_marked(*t.element->struct_type) &&
               (elem_arrays ? element_arrays_direct_scalars(*t.element->struct_type)
                            : !struct_has_array(*t.element->struct_type));
    }
    // Decision 0064 item 2 (Part E, slice 3c): whether every array member of `st` is an array of scalars standing directly in `st`, and no by-value nested structure has an array member at any depth
    bool element_arrays_direct_scalars(const StructType& st) const
    {
        for (const StructMember& m : st.members)
        {
            if (m.type.is_array())
            {
                if (!array_local_type(m.type))
                {
                    return false;
                }
            }
            else if (m.type.is_struct() && m.type.struct_type != nullptr && struct_has_array(*m.type.struct_type))
            {
                return false;
            }
        }
        return true;
    }
    std::string local_array_reason(const Type& t, bool elem_arrays = false) const
    {
        if (t.is_array() && t.element != nullptr && t.count != 0U && t.element->is_struct() &&
            t.element->struct_type != nullptr && structs_.count(t.element->struct_type) != 0U)
        {
            if (struct_has_marked(*t.element->struct_type))
            {
                return "an array of " + t.element->str() +
                       ", whose elements hold an `owning` or `ref_to_uninit` member (decision 0064 item 2: M8)";
            }
            if (struct_has_array(*t.element->struct_type))
            {
                if (elem_arrays && local_matrix_member_array_type(t))
                {
                    // a refusal of the PLACE, not of the element: every array member of the element is an array or a matrix of scalars, and the element is built as an automatic local array only
                    return "an array of " + t.element->str() +
                           ", whose elements hold an array member that is a matrix of scalars (decision 0064 item 13, three dimensions: an array of structures with a matrix member is built as an automatic local only; as a global, a `static` local, a member of a structure or the range of a pointer it is not built yet)";
                }
                return "an array of " + t.element->str() +
                       (elem_arrays
                            ? ", whose elements hold an array member that is neither an array of scalars nor a matrix of scalars standing directly in the element, for example an array member of structures, or a nested structure that holds an array (decision 0064 items 2 and 13: not built yet)"
                            : ", whose elements hold an array member (decision 0064 item 2)");
            }
        }
        return array_reason(t);
    }

    // Decision 0064 items 2, 5, 6 and 13 (Part E, slice 1): the type of an AUTOMATIC array of arrays of scalars (`int m[2][3]`): two dimensions of at least one element, the cell a bool, an
    // integer, an enumeration or an accepted pointer.  Only an automatic local has it: a member, a global, a `static` local, a parameter and every array of arrays of structures, a matrix of
    // three dimensions (only through local_cube_type and matrix_param_type) and of four (M8) keep array_reason's refusal.
    bool local_matrix_type(const Type& t) const
    {
        return t.is_array() && t.element != nullptr && t.count != 0U && t.element->is_array() &&
               array_local_type(*t.element);
    }
    // Decision 0064 item 13, "Three dimensions" (slice 1): the type of an AUTOMATIC array of matrices of scalars (`int c[2][3][4]`): an array of at least one element whose element is a matrix
    // (local_matrix_type).  Only an automatic local has it, through automatic_array_type: a member, a global, a `static` local, a parameter and every array of matrices of structures keep
    // array_reason's refusal (decision 0064 item 13: not built yet).
    bool local_cube_type(const Type& t) const
    {
        return t.is_array() && t.element != nullptr && t.count != 0U && local_matrix_type(*t.element);
    }
    // Decision 0064 item 13, "Three dimensions" (slice 1, shape (ii)): the type of an AUTOMATIC array of structures whose element has a MATRIX member of scalars (`struct W { int n; int m[2][3]; } v[2]`,
    // a leaf path of one index step, a member step and two index steps).  Every array member of the element is an array of scalars or a matrix of scalars standing directly in it; no by-value nested
    // structure has an array member and no member is `owning` or `ref_to_uninit`.  A cube member, a member array of structures and an array of matrices of structures keep the refusal.  Only an
    // automatic local has it, through automatic_array_type: element_arrays_direct_scalars and local_array_type (a member, a global, a `static` local, the range atoms and `p[i]` of a pointer to a
    // structure) are unchanged and refuse such an element at every other position (not built yet)
    bool local_matrix_member_array_type(const Type& t) const
    {
        if (!t.is_array() || t.element == nullptr || t.count == 0U || !t.element->is_struct() ||
            t.element->struct_type == nullptr || structs_.count(t.element->struct_type) == 0U ||
            struct_has_marked(*t.element->struct_type))
        {
            return false;
        }
        for (const StructMember& m : t.element->struct_type->members)
        {
            if (m.type.is_array())
            {
                if (!array_local_type(m.type) && !local_matrix_type(m.type))
                {
                    return false;
                }
            }
            else if (m.type.is_struct() && m.type.struct_type != nullptr && struct_has_array(*m.type.struct_type))
            {
                return false;
            }
        }
        return true;
    }
    // the type of an automatic array local: array_local_type's, a structure element's, an array of rows of scalars, an array of matrices of scalars or an array of structures with a matrix member
    bool automatic_array_type(const Type& t, bool elem_arrays = false) const
    {
        return local_array_type(t, elem_arrays) || local_matrix_type(t) || local_cube_type(t) ||
               local_matrix_member_array_type(t);
    }
    std::string automatic_array_reason(const Type& t, bool elem_arrays = false) const
    {
        if (t.is_array() && t.element != nullptr && t.count != 0U && t.element->is_array())
        {
            if (t.element->element != nullptr && t.element->element->is_array())
            {
                return "an array of " + t.element->str() +
                       " (decision 0064 items 2 and 13: depth 3, an array of arrays of arrays, is built as an automatic local and as a row parameter and is not built yet in any other place, and depth 4 or more is M8)";
            }
            return "an array of " + t.element->str() +
                   " (decision 0064 item 2: the cell of an array of arrays is a bool, an integer, an enumeration or a pointer to an object type)";
        }
        return local_array_reason(t, elem_arrays);
    }

    // `allow_ptr`: a pointer type counts (locals and expressions); parameters, results, named constants and the like pass false.
    bool value_type(const Type& t, bool allow_ptr = false) const
    {
        if (allow_ptr && t.is_ptr())
        {
            return accepted_pointer(t);
        }
        return scalar_type(t);
    }

    // A mutable global or `static` local (decision 0041 items 2-5, 12): a value type, a position, an owner that is a function of the program, and
    // an initial value of the right shape.  The initializer as written is checked like a named constant's (call-free, no variable, exactly the type).
    // A struct global (decision 0044 item 8) is a struct of the program with one initial value per leaf, in struct_object_leaves order (decision 0063), each checked as a
    // scalar global's is.
    void global(const Global& g)
    {
        const std::string name {"the global '" + g.c_name + "'"};
        if ((g.type.is_struct() || g.owning) && holds_node(g.type))
        {
            err(g.loc,
                name +
                    " holds a list (record 0071 item 3: a global or `static` local that holds a list, or an `owning` pointer to one, is M8)");
        }
        const auto& gs {prog_.globals()};
        if (g.id < 0 || static_cast<size_t>(g.id) >= gs.size() || &gs[static_cast<size_t>(g.id)] != &g)
        {
            err(g.loc, name + " has an id that is not its index");
        }
        if (g.c_name.empty())
        {
            err(g.loc, "a global without a name");
        }
        const_object_rules(g.type, g.loc, name);
        if (!g.read_only && !const_element_arrays_accepted(g.type, false))
        {
            err(g.loc, "internal: " + name +
                           " holds an array of structures with a `const` member of a form that is not built (record "
                           "0078 item 10)");
        }
        if (g.ref_to_uninit && g.type.is_ptr() && g.type.pointee != nullptr && has_const_leaf(*g.type.pointee))
        {
            err(g.loc, "internal: " + name +
                           " is `ref_to_uninit` and points to a type with a `const` member (record 0078 item 10)");
        }
        if (g.owning && pointee_has_aggregate_array(g.type))
        {
            err(g.loc, name + " is `owning` and points to a struct with an array member of structures or arrays (" +
                           kItem15 + ")");
        }
        if (g.owning && !(g.type.is_ptr() && g.type.pointee != nullptr && !g.type.pointee->is_void()))
        {
            err(g.loc, name + " is `owning` but is not a pointer to an object (decision 0054 item 5)");
        }
        if (!g.loc.known())
        {
            err(g.loc, name + " has no source position");
        }
        const bool is_struct {g.type.is_struct()};
        if (g.type.is_ptr())
        {
            if (!accepted_pointer(g.type))
            {
                err(g.loc, name + " is " + pointer_reason(g.type));
            }
        }
        else if (is_struct)
        {
            if (g.type.struct_type == nullptr || structs_.count(g.type.struct_type) == 0U)
            {
                err(g.loc, name + " is a struct that is not in the program");
            }
        }
        else if (g.type.is_array())
        {
            // decision 0063 items 2 and 3 (M4.5e1e1 part B): a global or `static` array of scalars is the block `GB_g()` of N slots; `owning` is refused on it
            // decision 0064 items 1, 2 and 9 (Part C2): or an array of verified structures (local_array_type's rule)
            // decision 0064 items 2 and 9 (Part E, slice 3a): or a matrix of scalars (`int gm[2][3]`: global_array's rows)
            // (slice 3c-3: a global array of structures may have array members of scalars in its element)
            if (!local_array_type(g.type, true) && !local_matrix_type(g.type))
            {
                err(g.loc, name + " is " + automatic_array_reason(g.type, true));
            }
            if (g.owning || g.ref_to_uninit)
            {
                err(g.loc, name + " is an array with `owning` or `ref_to_uninit` (decision 0063 item 2)");
            }
            global_array(name, g);
            return;
        }
        else if (!value_type(g.type))
        {
            err(g.loc, name + " is not a bool, an integer or a pointer to one");
        }
        if (!g.elems.empty() || g.rest != ArrayRest::Zero)
        {
            err(g.loc, name + " is not an array but carries array initial values (decision 0063 item 9)");
        }
        if (g.owner != nullptr && functions_.count(g.owner) == 0U)
        {
            err(g.loc, name + " is a `static` local of a function that is not in the program");
        }
        if (!is_struct)
        {
            if (!g.leaves.empty())
            {
                err(g.loc, name + " is not a struct but has initial values per member");
            }
            global_value(name, g.loc, g.type, g.init_kind, g.init, g.value, g.target);
            return;
        }
        if (g.init != nullptr || g.target != nullptr)
        {
            err(g.loc, name + " is a struct whose initial value is not given per member (decision 0044 item 8)");
        }
        if (g.type.struct_type == nullptr || structs_.count(g.type.struct_type) == 0U)
        {
            return;
        }
        const std::vector<StructLeaf> leaves {struct_object_leaves(*g.type.struct_type, g.c_name)};
        if (g.leaves.size() != leaves.size())
        {
            err(g.loc, name + " has " + std::to_string(g.leaves.size()) + " initial values for the " +
                           std::to_string(leaves.size()) + " leaves of " + g.type.str() + " (decision 0044 item 8)");
            return;
        }
        for (size_t k {0U}; k < leaves.size(); ++k)
        {
            const GlobalLeaf& l {g.leaves[k]};
            if (leaves[k].array)
            {
                // decision 0063 item 9 (part C): an array leaf of a struct global has the listed prefix `elems` (at most N entries, each a scalar initial value of the element type) and
                // a `rest` that is zero or unknown; the leaf's own kind mirrors the rest (Unknown iff the rest is unknown)
                const std::string ln {"the member '" + leaves[k].text + "' of the global '" + g.c_name + "'"};
                if (!local_array_type(leaves[k].type, true) && !local_matrix_type(leaves[k].type))
                {
                    err(g.loc, ln + " is " + automatic_array_reason(leaves[k].type, true));
                    continue;
                }
                if (l.elems.size() > static_cast<size_t>(leaves[k].count))
                {
                    err(g.loc, ln + " lists " + std::to_string(l.elems.size()) + " initial values for its " +
                                   std::to_string(leaves[k].count) + " elements (decision 0063 item 9)");
                    continue;
                }
                if ((l.kind == GlobalInit::Unknown) != (l.rest == ArrayRest::Unknown) || l.init != nullptr ||
                    l.target != nullptr)
                {
                    err(g.loc, ln + " has an array leaf whose kind does not mirror its rest (decision 0063 item 9)");
                }
                for (size_t i {0U}; i < l.elems.size(); ++i)
                {
                    const GlobalLeaf& el {l.elems[i]};
                    const std::string en {"the element " + std::to_string(i) + " of " + ln};
                    if (leaves[k].element.is_struct())
                    {
                        // decision 0064 item 9 (Part C2): an element that is a structure has one initial value per leaf of the structure
                        struct_element_values(en, g.loc, leaves[k].element, el, l.rest);
                        continue;
                    }
                    if (leaves[k].element.is_array())
                    {
                        // decision 0064 item 9 (Part E, slice 3b): the leaf is a MATRIX member: each listed element is a row with its listed cells and a rest that mirrors the matrix's
                        matrix_row_values(en, g.loc, leaves[k].element, el, l.rest);
                        continue;
                    }
                    if (!el.elems.empty() || el.rest != ArrayRest::Zero || !el.leaves.empty())
                    {
                        err(g.loc, en + " carries array initial values (an array of arrays is M8's)");
                    }
                    if ((el.kind == GlobalInit::Unknown) != (l.rest == ArrayRest::Unknown))
                    {
                        err(g.loc, en + " is known or unknown against the rest of its array (decision 0063 item 9)");
                    }
                    global_value(en, el.loc.known() ? el.loc : g.loc, leaves[k].element, el.kind, el.init, el.value,
                                 el.target);
                }
                continue;
            }
            if (!l.elems.empty() || l.rest != ArrayRest::Zero)
            {
                err(g.loc, "the member '" + leaves[k].text + "' of the global '" + g.c_name +
                               "' carries array initial values (decision 0063 item 9), which no check yet accepts");
            }
            global_value("the member '" + leaves[k].text + "' of the global '" + g.c_name + "'",
                         l.loc.known() ? l.loc : g.loc, leaves[k].type, l.kind, l.init, l.value, l.target);
        }
    }

    // A global or `static` array (decision 0063 items 3 and 9): no scalar initial value of its own, no per-member leaves; `elems` the listed prefix (at most N entries), each a
    // scalar initial value of the element type with no array values of its own, and `rest` what the elements past the prefix are.  A zero rest has every listed element known
    // (Value, Null or Addr); an unknown rest has them all unknown (the linkage and the escape cases: no element is stated).
    void global_array(const std::string& name, const Global& g)
    {
        if (g.owner != nullptr && functions_.count(g.owner) == 0U)
        {
            err(g.loc, name + " is a `static` local of a function that is not in the program");
        }
        if (!g.leaves.empty())
        {
            err(g.loc, name + " is an array but has initial values per member");
        }
        if (g.init != nullptr || g.target != nullptr)
        {
            err(g.loc,
                name +
                    " is an array whose initial values are given as a scalar's (decision 0063 item 4: `elems` and `rest`)");
        }
        if (g.type.element == nullptr)
        {
            return;
        }
        if (g.elems.size() > static_cast<size_t>(g.type.count))
        {
            err(g.loc, name + " lists " + std::to_string(g.elems.size()) + " initial values for the " +
                           std::to_string(g.type.count) + " elements of " + g.type.str() + " (decision 0063 item 9)");
            return;
        }
        for (size_t i {0U}; i < g.elems.size(); ++i)
        {
            const GlobalLeaf& l {g.elems[i]};
            const std::string en {"the element " + std::to_string(i) + " of the global '" + g.c_name + "'"};
            if (g.type.element->is_struct())
            {
                // decision 0064 item 9 (Part C2): an element that is a structure has one initial value per leaf of the structure
                struct_element_values(en, g.loc, *g.type.element, l, g.rest);
                continue;
            }
            if (g.type.element->is_array())
            {
                // decision 0064 item 9 (Part E, slice 3a): the element is a ROW of a matrix of scalars: its listed cells `elems` (at most M, each a scalar value of the cell's type) and
                // its own rest, which mirrors the matrix's (a zero rest has every listed cell known; an unknown rest has every cell unknown); no scalar value of its own
                matrix_row_values(en, g.loc, *g.type.element, l, g.rest);
                continue;
            }
            if (!l.elems.empty() || l.rest != ArrayRest::Zero || !l.leaves.empty())
            {
                err(g.loc, en + " carries array initial values (an array of arrays is M8's)");
            }
            if ((l.kind == GlobalInit::Unknown) != (g.rest == ArrayRest::Unknown))
            {
                err(g.loc,
                    en +
                        (g.rest == ArrayRest::Unknown
                             ? " has a known initial value although the rest of the array is not known (decision 0063 item 9)"
                             : " has an unknown initial value although the rest of the array is zero (decision 0063 item 9)"));
            }
            global_value(en, l.loc.known() ? l.loc : g.loc, *g.type.element, l.kind, l.init, l.value, l.target);
        }
    }

    // The initial values of one ROW of a global matrix of scalars (decision 0064 item 9, Part E slice 3a): `row.elems` the listed prefix of its cells (at most M; each a scalar value of the
    // cell's type with no array values of its own), `row.rest` what the cells past the prefix are (the matrix's rest), no scalar value of its own and no leaves; known cells against a zero
    // rest and unknown cells against an unknown rest
    void matrix_row_values(const std::string& en, const SrcLoc& loc, const Type& row, const GlobalLeaf& l,
                           ArrayRest rest)
    {
        if (row.element == nullptr || l.init != nullptr || l.target != nullptr || !l.leaves.empty() || l.rest != rest ||
            (l.kind == GlobalInit::Unknown) != (rest == ArrayRest::Unknown))
        {
            err(loc,
                en +
                    " is a row with values of its own or whose rest does not mirror the matrix's (decision 0064 item 9)");
            return;
        }
        if (l.elems.size() > static_cast<size_t>(row.count))
        {
            err(loc, en + " lists " + std::to_string(l.elems.size()) + " initial values for its " +
                         std::to_string(row.count) + " cells (decision 0064 item 9)");
            return;
        }
        for (size_t j {0U}; j < l.elems.size(); ++j)
        {
            const GlobalLeaf& c {l.elems[j]};
            const std::string cn {"the cell " + std::to_string(j) + " of " + en};
            if (!c.elems.empty() || c.rest != ArrayRest::Zero || !c.leaves.empty())
            {
                err(loc, cn + " carries array initial values (decision 0064 item 9)");
            }
            if ((c.kind == GlobalInit::Unknown) != (rest == ArrayRest::Unknown))
            {
                err(loc, cn + " is known or unknown against the rest of its matrix (decision 0064 item 9)");
            }
            global_value(cn, c.loc.known() ? c.loc : loc, *row.element, c.kind, c.init, c.value, c.target);
        }
    }

    // The initial values of one element of an array global of STRUCTURES (decision 0064 item 9, Part C2): `el.leaves` has one entry per leaf of the element structure in
    // struct_object_leaves order, each a scalar value of the leaf's type with no array values of its own, known against a zero rest and unknown against an unknown rest (the element's
    // own scalar fields are unused)
    void struct_element_values(const std::string& en, const SrcLoc& loc, const Type& element, const GlobalLeaf& el,
                               ArrayRest rest)
    {
        if (element.struct_type == nullptr || structs_.count(element.struct_type) == 0U)
        {
            err(loc, en + " is a structure that is not in the program");
            return;
        }
        if (!el.elems.empty() || el.rest != ArrayRest::Zero || el.init != nullptr || el.target != nullptr)
        {
            err(loc, en + " carries values of its own beside its leaves (decision 0064 item 9)");
        }
        const std::vector<StructLeaf> leaves {struct_object_leaves(*element.struct_type)};
        if (el.leaves.size() != leaves.size())
        {
            err(loc, en + " has " + std::to_string(el.leaves.size()) + " initial values for the " +
                         std::to_string(leaves.size()) + " leaves of " + element.str() + " (decision 0064 item 9)");
            return;
        }
        for (size_t i {0U}; i < leaves.size(); ++i)
        {
            const GlobalLeaf& gl {el.leaves[i]};
            const std::string ln {"the leaf '" + leaves[i].text + "' of " + en};
            if (leaves[i].array && !leaves[i].aggregate_element && local_array_type(leaves[i].type))
            {
                // decision 0064 items 3 and 9 (Part E, slice 3c-3): an array member of SCALARS of the element: its listed cells `elems` (at most N, each a scalar value of the cell's type) and a
                // `rest` that mirrors the array's (an unknown rest has every cell unknown, a zero rest every listed cell known)
                if (gl.elems.size() > static_cast<size_t>(leaves[i].count) || !gl.leaves.empty() ||
                    gl.init != nullptr || gl.target != nullptr ||
                    (gl.rest == ArrayRest::Unknown) != (rest == ArrayRest::Unknown) ||
                    (gl.kind == GlobalInit::Unknown) != (rest == ArrayRest::Unknown))
                {
                    err(loc,
                        ln +
                            " is an array member whose initial values do not mirror the rest of the array (decision 0064 item 9)");
                    continue;
                }
                for (size_t c {0U}; c < gl.elems.size(); ++c)
                {
                    const GlobalLeaf& cl {gl.elems[c]};
                    const std::string cn {"the cell " + std::to_string(c) + " of " + ln};
                    if (!cl.elems.empty() || cl.rest != ArrayRest::Zero || !cl.leaves.empty() ||
                        (cl.kind == GlobalInit::Unknown) != (rest == ArrayRest::Unknown))
                    {
                        err(loc, cn + " carries array initial values or does not mirror the rest of the array");
                        continue;
                    }
                    global_value(cn, cl.loc.known() ? cl.loc : loc, leaves[i].element, cl.kind, cl.init, cl.value,
                                 cl.target);
                }
                continue;
            }
            if (leaves[i].array || leaves[i].aggregate_element || !gl.elems.empty() || gl.rest != ArrayRest::Zero ||
                !gl.leaves.empty())
            {
                err(loc, ln + " is an array or carries array initial values (an element with an array member is M8's)");
                continue;
            }
            if ((gl.kind == GlobalInit::Unknown) != (rest == ArrayRest::Unknown))
            {
                err(loc,
                    ln +
                        (rest == ArrayRest::Unknown
                             ? " has a known initial value although the rest of the array is not known (decision 0064 item 9)"
                             : " has an unknown initial value although the rest of the array is zero (decision 0064 item 9)"));
            }
            global_value(ln, gl.loc.known() ? gl.loc : loc, leaves[i].type, gl.kind, gl.init, gl.value, gl.target);
        }
    }

    // The initial value of one scalar or pointer object of a global (decisions 0041 items 3-5, 0044 item 8): `kind` and the fields it names.
    void global_value(const std::string& name, const SrcLoc& loc, const Type& type, GlobalInit kind, const Expr* init,
                      const std::string& value, const Global* target)
    {
        const auto& gs {prog_.globals()};
        switch (kind)
        {
            case GlobalInit::Value:
                if (type.is_ptr())
                {
                    err(loc, name + " is a pointer with an integer initial value (use Null or Addr)");
                    break;
                }
                // (a pointer to a function has no range: `FnRules::fn_initial` has said what its value may be, record 0076 item 9)
                if (!fn_int(type) && !front_end_value_fits(value, type))
                {
                    err(loc, "the front end's value of " + name + " ('" + value + "') is not a value of " + type.str());
                }
                if (init == nullptr)
                {
                    if (value != "0")
                    {
                        err(loc, name + " has no initializer but a value other than 0");
                    }
                    break;
                }
                if (mentions_state(*init))
                {
                    err(init->loc, "the initializer of " + name +
                                       " mentions a variable, a parameter, the result, `old` or a call");
                    break;
                }
                no_ptr_ = true;
                // call-free, closed; a pointer node (a read of another global) is refused by no_ptr_
                expr(*init, Ctx::Annot, false);
                no_ptr_ = false;
                if (init->type != type)
                {
                    err(init->loc,
                        "the initializer of " + name + " has type " + init->type.str() + ", not " + type.str());
                }
                break;
            case GlobalInit::Null:
                if (!type.is_ptr())
                {
                    err(loc, name + " is not a pointer but has the initial value null");
                }
                break;
            case GlobalInit::Addr:
            {
                if (!type.is_ptr() || type.pointee == nullptr)
                {
                    err(loc, name + " is not a pointer but has the initial value `&target`");
                    break;
                }
                const Global* t {target};
                if (t == nullptr || t->id < 0 || static_cast<size_t>(t->id) >= gs.size() ||
                    &gs[static_cast<size_t>(t->id)] != t)
                {
                    err(loc, "the initial value of " + name + " is the address of a global that is not in the program");
                }
                else if (*type.pointee != t->type &&
                         !(t->type.is_array() && t->type.element != nullptr && *type.pointee == *t->type.element))
                {
                    // decision 0063 item 9: the decay of an array global (`int *gp = g;`) is the address of its element 0
                    err(loc, "the initial value of " + name + " is the address of '" + t->c_name + "', of type " +
                                 t->type.str() + ", not " + type.pointee->str() +
                                 " (a pointer conversion, decision 0040 item 2)");
                }
                break;
            }
            case GlobalInit::Unknown:
                // Decision 0041 item 5: an unknown initial value may still carry its initializer as written (a bool, integer or enumeration global): the
                // prologue checks its obligations at their positions; no value is stated (nothing to guard).
                if (init != nullptr)
                {
                    if (type.is_ptr())
                    {
                        err(init->loc,
                            "the initializer of " + name + " is an expression for a pointer (use Null or Addr)");
                        break;
                    }
                    if (mentions_state(*init))
                    {
                        err(init->loc, "the initializer of " + name +
                                           " mentions a variable, a parameter, the result, `old` or a call");
                        break;
                    }
                    no_ptr_ = true;
                    expr(*init, Ctx::Annot, false);
                    no_ptr_ = false;
                    if (init->type != type)
                    {
                        err(init->loc,
                            "the initializer of " + name + " has type " + init->type.str() + ", not " + type.str());
                    }
                }
                break;
        }
        if (kind != GlobalInit::Value && kind != GlobalInit::Unknown && init != nullptr)
        {
            err(loc, name + " has an initializer expression but a value that is not an integer or a bool");
        }
        if (kind != GlobalInit::Addr && target != nullptr)
        {
            err(loc, name + " names a target but its initial value is not an address");
        }
    }

    // Whether `e` mentions parameter `index` as passed in (a `Formal` node of that index, anywhere, under `Old` too)
    static bool mentions_formal(const Expr* e, int index)
    {
        if (e == nullptr)
        {
            return false;
        }
        if (e->kind == Expr::Kind::Formal && e->index == index)
        {
            return true;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (mentions_formal(x, index))
            {
                return true;
            }
        }
        for (const Expr* x : e->args)
        {
            if (mentions_formal(x, index))
            {
                return true;
            }
        }
        return false;
    }
    // Whether the clause is exactly the synthetic one `Builder::give_entry_args` builds, field by field (record 0075 item 17): `reads_range(argv, argc + 1)`, `Formal(1)` over `Formal(0) + 1`, no offset,
    // amount number 0, no string atom, not implicit, no guard (the clause's expression is the atom itself) and the field `entry_args` set
    bool entry_args_clause(const Clause& c) const
    {
        if (!c.entry_args || c.expr == nullptr)
        {
            return false;
        }
        const Expr& a {*c.expr};
        if (a.kind != Expr::Kind::Atom || a.atom != AtomKind::ReadsRange || a.c != nullptr || a.amount != 0 ||
            a.string_atom || a.implicit_atom)
        {
            return false;
        }
        if (a.a == nullptr || a.a->kind != Expr::Kind::Formal || a.a->index != 1 || a.b == nullptr ||
            a.b->kind != Expr::Kind::Binary || a.b->bop != BinaryOp::Add || a.b->a == nullptr ||
            a.b->a->kind != Expr::Kind::Formal || a.b->a->index != 0 || a.b->b == nullptr ||
            a.b->b->kind != Expr::Kind::Const || a.b->b->value != "1" || !(a.b->b->type == a.b->a->type) ||
            !(a.b->type == a.b->a->type))
        {
            return false;
        }
        return true;
    }
    // `Program::entry` (decision 0041 item 4; record 0075 item 17): the global-namespace `main`, a function of the program that is verified.  Positive identification of its two forms: no parameters and no
    // contract clause on the `requires` side (a contract on `main` and a call of `main` stay rejected, 0028 item 5); or exactly `(int, char **)` with the one synthetic clause `reads_range(argv, argc + 1)`
    // and nothing else (every failure here is an inconsistency of the encoder, which refuses the user's forms first, at their C lines).
    void entry()
    {
        const Function* m {prog_.entry()};
        // the field marks the synthetic clause of the entry and nothing else
        for (const Function& g : prog_.functions())
        {
            for (const std::vector<Clause>* list : {&g.requires_, &g.ensures_, &g.decreases_})
            {
                for (const Clause& c : *list)
                {
                    if (c.entry_args && (&g != m || list != &g.requires_))
                    {
                        err(g.loc, "the clause that gives the entry its arguments (record 0075 item 17) stands in '" +
                                       g.c_name + "', which is not the entry's `requires`");
                    }
                }
            }
        }
        if (m == nullptr)
        {
            return;
        }
        if (functions_.count(m) == 0U)
        {
            err(SrcLoc {}, "the entry function is not in the program");
            return;
        }
        // An `ensures` on `main` has always been accepted (checked at its returns, 0012 item 9; an atom in it has no `requires` partner and is refused by `atoms`);
        // a `requires` (the encoder's `contract_on_main`) and a measure are not.
        if (m->params.empty())
        {
            if (!m->requires_.empty() || !m->decreases_.empty())
            {
                err(m->loc, "a `requires` or a measure on the entry function '" + m->c_name +
                                "' (decision 0028 item 5: program_start is inhaled once)");
            }
            return;
        }
        const std::string form {
            "the entry function '" + m->c_name +
            "' has parameters other than `int argc, char **argv`, or does not hold the one `reads_range(argv, argc + 1)` clause (record 0075 item 17)"};
        bool ok {m->params.size() == 2U && m->body != nullptr && m->verified() && !m->lemma && !m->pure &&
                 !m->predicate && !m->noreturn && !m->deallocates && m->trusted_reason.empty() &&
                 m->result_init == InitMarker::None};
        if (ok)
        {
            const Type& t0 {m->params[0U].type};
            const Type& t1 {m->params[1U].type};
            const Type& rt {m->ret};
            ok = t0.is_int() && t0.int_type != nullptr && !t0.int_type->is_enum &&
                 t0.int_type->bits == prog_.c_int_bits() && t0.int_type->is_signed && t1.is_ptr() &&
                 t1.pointee != nullptr && t1.pointee->is_ptr() && t1.pointee->pointee != nullptr &&
                 t1.pointee->pointee->is_int() && t1.pointee->pointee->int_type != nullptr &&
                 !t1.pointee->pointee->int_type->is_enum && t1.pointee->pointee->int_type->bits == 8 &&
                 t1.pointee->pointee->int_type->is_signed && rt.is_int() && rt.int_type != nullptr &&
                 !rt.int_type->is_enum && rt.int_type->bits == prog_.c_int_bits() && rt.int_type->is_signed;
        }
        if (ok)
        {
            for (const Param& p : m->params)
            {
                if (p.init != InitMarker::None || p.not_invalidating || p.is_restrict)
                {
                    ok = false;
                }
            }
        }
        if (ok)
        {
            ok = m->requires_.size() == 1U && entry_args_clause(m->requires_[0U]) && m->decreases_.empty();
        }
        if (ok)
        {
            // `ensures`: no atom anywhere, and no mention of `argv` (an `ensures` over `argc`, the globals and the result stays)
            for (const AtomSite& site : contract_atoms(*m))
            {
                if (site.in_ensures)
                {
                    ok = false;
                }
            }
            for (const Clause& c : m->ensures_)
            {
                if (mentions_kind(c.expr, Expr::Kind::Atom) || mentions_formal(c.expr, 1))
                {
                    ok = false;
                }
            }
        }
        if (!ok)
        {
            err(m->loc, form);
        }
    }

    // ---- read predicates and their instances (record 0069 items 1, 2, 4 and 6; M4.5f1 Part A) ----

    // The pointee of a predicate's parameter: a bool, an integer, an enumeration, or a structure of the program whose every member is one of those (item 1)
    bool predicate_pointee_ok(const Type& pointee, bool node_predicate = false) const
    {
        if (scalar_type(pointee))
        {
            return true;
        }
        if (!pointee.is_struct() || pointee.struct_type == nullptr || structs_.count(pointee.struct_type) == 0U)
        {
            return false;
        }
        for (const StructMember& m : pointee.struct_type->members)
        {
            // record 0070 item 1: a member may also be a link, a pointer to a structure of the program (a pointer to anything else stays M8)
            const bool link {m.type.is_ptr() && m.type.pointee != nullptr && m.type.pointee->is_struct() &&
                             m.type.pointee->struct_type != nullptr &&
                             structs_.count(m.type.pointee->struct_type) != 0U};
            // record 0073 item 1 (Part P): a node predicate's node may also hold a payload, an owning pointer to an integer type (a payload structure is a link here)
            const bool payload {node_predicate && m.owning && is_node_payload(*pointee.struct_type, m) &&
                                payload_refusal(*pointee.struct_type, m).empty()};
            if (!scalar_type(m.type) && !link && !payload)
            {
                return false;
            }
        }
        return !pointee.struct_type->members.empty();
    }

    // Record 0073 item 1 (Part P): why the owning member `m` of the node `st`, which is no link, is no payload a node predicate is written for; empty when it is one.  A payload is an owning pointer to one integer type
    // (`bool`, an enumeration and `char` included: VIR has one Int kind) or to a structure that is no node and has no `owning` or `ref_to_uninit` member at any by-value depth and no array member and
    // no structure member held by value (the owner's amendment of item 1: M8); every other pointee is M8
    std::string payload_refusal(const StructType& st, const StructMember& m) const
    {
        if (!m.owning || is_node_link(st, m))
        {
            return {};
        }
        if (!m.type.is_ptr() || m.type.pointee == nullptr)
        {
            return "an owning member of a node that is no pointer";
        }
        const Type& pt {*m.type.pointee};
        if (pt.is_struct())
        {
            if (pt.struct_type == nullptr)
            {
                return "a payload whose structure is not a verified one";
            }
            if (is_node(*pt.struct_type))
            {
                return "a payload that is a node: not a link (a defect of the definitions)";
            }
            if (struct_has_marked(*pt.struct_type))
            {
                return "a payload whose structure has an owning or marked member is M8, record 0073 item 1";
            }
            for (const StructMember& pm : pt.struct_type->members)
            {
                // record 0073 item 1 as amended in session 3 (the owner: "Refuse both, M8"): a payload structure's members are integers, enumerations, `bool` and non-owning pointers (the kinds `Type` has: an
                // integer, `bool` and a pointer are admitted; an array member and a structure held by value keep their texts; every other kind is refused)
                if (pm.type.is_int() || pm.type.is_bool() || pm.type.is_ptr())
                {
                    continue;
                }
                return std::string("a payload whose structure has ") +
                       (pm.type.is_array()    ? "an array member"
                        : pm.type.is_struct() ? "a structure member held by value"
                                              : "a member that is no integer, `bool` or pointer") +
                       " '" + pm.name + "' is M8, record 0073 item 1";
            }
            return {};
        }
        if (pt.is_bool() || pt.is_int())
        {
            return {};
        }
        return "a payload is one integer type or one structure that is no node, record 0073 item 1: any other pointee is M8";
    }
    // Record 0071 item 1, record 0073 item 1 (Parts C and P): a node is a structure on a cycle of the owning graph (`is_node`); it has the shape a node predicate is written for when every owning member is a LINK (`is_node_link`:
    // its pointee is a node: its own type, another node of its cycle, a node of another cycle) or a PAYLOAD (`payload_refusal` is empty) and every other member is one a read predicate's pointee may hold (a scalar or a
    // non-owning link to a structure of the program).  An owning member that is neither, a pointer to anything else, an array and a structure by value make it none
    bool list_node(const StructType& st) const
    {
        int owning {0};
        for (const StructMember& m : st.members)
        {
            if (m.owning)
            {
                ++owning;
                if (!is_node_link(st, m) && !payload_refusal(st, m).empty())
                {
                    return false;
                }
                continue;
            }
            const bool link {m.type.is_ptr() && m.type.pointee != nullptr && m.type.pointee->is_struct() &&
                             m.type.pointee->struct_type != nullptr &&
                             structs_.count(m.type.pointee->struct_type) != 0U};
            if (!scalar_type(m.type) && !link)
            {
                return false;
            }
        }
        return owning >= 1;
    }

    // Record 0073 item 2 (Part P): `f`'s payloads are `node_payloads(node)`: the same count, each `member` indexing the node's members, in ascending order, with the member's name and pointee
    static bool payloads_listed(const Function& f, const StructType& node)
    {
        const std::vector<const StructMember*> want {node_payloads(node)};
        if (f.pbody.payloads.size() != want.size())
        {
            return false;
        }
        for (size_t k {0U}; k < want.size(); ++k)
        {
            const PredicateBody::Payload& p {f.pbody.payloads[k]};
            if (p.member < 0 || static_cast<size_t>(p.member) >= node.members.size() ||
                &node.members[static_cast<size_t>(p.member)] != want[k] || p.member_name != want[k]->name ||
                want[k]->type.pointee == nullptr || !(p.pointee == *want[k]->type.pointee))
            {
                return false;
            }
        }
        return true;
    }
    // Record 0071 item 2, record 0073 item 2: the NODE predicate (a list's or a tree's): its data are the reader's (one parameter `p` of type `S *` over a node `S`, the block atom as its one `requires`, nullable, one nested instance of itself
    // over each link, in member order, and one payload per owning member that is no link, no value clause); a `list_predicate` on a function that is no predicate is a defect of the builder; and it is added before every routine (trap 11: function ids are deque
    // positions, so one added later would shift the Viper names of the routines before it)
    void list_predicate_rules(const Function& f)
    {
        if (!f.list_predicate)
        {
            return;
        }
        const std::string who {"the node predicate '" + f.c_name + "'"};
        const StructType* node {f.params.size() == 1U && f.params[0U].type.is_ptr() &&
                                        f.params[0U].type.pointee != nullptr && f.params[0U].type.pointee->is_struct()
                                    ? f.params[0U].type.pointee->struct_type
                                    : nullptr};
        const std::vector<const StructMember*> node_link_members {
            node != nullptr ? node_links(*node) : std::vector<const StructMember*> {}};
        if (node == nullptr || node_link_members.empty() || !list_node(*node))
        {
            err(f.loc,
                who +
                    " is not over a list node or a tree node, or any other node (record 0073 item 1: a structure on a cycle of owning members, every owning member a link, every other member a scalar or a non-owning link)");
        }
        else if (!payloads_listed(f, *node))
        {
            // record 0073 item 2 (Part P): the payloads of a node predicate are exactly its node's owning members that are no link, in member order (a reader that drops one would leave an unowned block)
            err(f.loc,
                who +
                    " does not list the payloads of its node exactly (record 0073 item 2: one payload per owning member of the node that is no link, in member order)");
        }
        else
        {
            // record 0073 item 2: one nested unit per link of the node, in member order, each over the node predicate of the link's pointee (the predicate itself for a link to its own type)
            bool shaped {f.pbody.nullable && f.pbody.clauses.empty() &&
                         f.pbody.links.size() == node_link_members.size()};
            for (size_t k {0U}; shaped && k < node_link_members.size(); ++k)
            {
                const PredicateBody::Link& l {f.pbody.links[k]};
                shaped = l.callee != nullptr && functions_.count(l.callee) != 0U && l.callee->predicate &&
                         l.callee->list_predicate && l.member >= 0 &&
                         static_cast<size_t>(l.member) < node->members.size() &&
                         &node->members[static_cast<size_t>(l.member)] == node_link_members[k] &&
                         l.callee->params.size() == 1U && l.callee->params[0U].type.is_ptr() &&
                         l.callee->params[0U].type.pointee != nullptr &&
                         *l.callee->params[0U].type.pointee == *node_link_members[k]->type.pointee;
            }
            if (!shaped)
            {
                err(f.loc,
                    who +
                        " is not nullable, or does not nest itself over each owning member (or, over a link to another node, the node predicate of that node), or has a value clause (record 0071 item 2, record 0073 item 2)");
            }
        }
        for (const Function& g : prog_.functions())
        {
            if (&g == &f)
            {
                break;
            }
            if (!g.list_predicate)
            {
                err(f.loc,
                    "a list predicate is added after a routine that is not one (record 0071 item 2, trap 11: it comes before every routine, so that no id of an existing program moves)");
                break;
            }
        }
    }

    // The shape of a read predicate (item 2): one pointer parameter, a bool result, the block atom on that parameter as its only `requires`, nothing else
    void predicate_rules(const Function& f)
    {
        const std::string who {"the predicate '" + f.c_name + "'"};
        if (f.pure || f.body != nullptr || f.pure_body != nullptr || !f.trusted_reason.empty() || f.noreturn ||
            f.deallocates || f.allocator != Allocator::Platform || f.result_init != InitMarker::None)
        {
            err(f.loc,
                who +
                    " is also a `pure` function, has a body, a trusted reason, `noreturn`, a deallocation or an allocator mark (record 0069 item 2)");
        }
        if (!f.ret.is_bool())
        {
            err(f.loc, who + " does not return a bool (record 0069 item 2)");
        }
        if (!f.ensures_.empty() || !f.decreases_.empty() || !f.local_consts().empty())
        {
            err(f.loc,
                who +
                    " has an `ensures`, a measure or a local constant (a predicate has no contract: record 0006 item 8, record 0069 item 2)");
        }
        if (f.params.size() != 1U)
        {
            err(f.loc,
                who +
                    " does not have exactly one parameter (record 0069 item 1: a value parameter or a second pointer parameter is M8, question 576, no parameter at all is M8)");
            return;
        }
        const Param& p {f.params[0U]};
        if (!p.type.is_ptr() || p.type.pointee == nullptr || !predicate_pointee_ok(*p.type.pointee, f.list_predicate))
        {
            err(f.params[0U].loc,
                who +
                    " has a parameter that is not a pointer to a bool, an integer, an enumeration or a structure of those (record 0070 item 1: a pointer member that is not a link to a structure, an array or a structure member are M8)");
        }
        if (p.type.is_ptr() && p.type.pointee != nullptr && p.type.pointee->is_struct() &&
            p.type.pointee->struct_type != nullptr)
        {
            // record 0071 trap 9 (step A1): the checker's backstop of the encoder's refusal (`encode.cpp` `predicate_signature`): a read predicate holds no `owning` or `ref_to_uninit` member
            // (a node predicate over a node is the one exception)
            for (const StructMember& m : p.type.pointee->struct_type->members)
            {
                if ((m.owning || m.ref_to_uninit) && !f.list_predicate)
                {
                    err(p.loc, who + " reads a structure with the marked member '" + m.name +
                                   "' (`owning` or `ref_to_uninit`: record 0070 item 1, record 0071 item 1: M8)");
                    break;
                }
            }
        }
        if (p.init != InitMarker::None || p.is_restrict || p.not_invalidating)
        {
            err(p.loc, who + " has a marked parameter (record 0069 item 1)");
        }
        if (f.requires_.size() != 1U || f.requires_[0U].expr == nullptr)
        {
            err(f.loc, who + " does not have the block atom as its one `requires` (record 0069 item 2)");
            return;
        }
        const Expr& a {*f.requires_[0U].expr};
        if (a.kind != Expr::Kind::Atom || a.atom != AtomKind::OwnsBlock || a.vlibc_block || a.implicit_atom ||
            a.b != nullptr || a.a == nullptr || a.a->kind != Expr::Kind::Formal || a.a->index != 0)
        {
            err(a.loc,
                who +
                    " has a body that is not `cerastes_owns_block(p)` over its parameter (record 0070 item 1: any other condition or atom, `owns`, `reads`, `live` and ranges are M8)");
        }
    }

    // Record 0070 items 1 and 2 (M4.5f2): the data of a predicate's body beside its block atom (`Function::pbody`).  Positive identification: the structural rules of the nested instance are
    // stated here (the callee is a read predicate of the program, the predicate itself, a self-loop, included; the link is a member of the parameter's pointee structure that points to the callee's
    // pointee structure), a value clause needs the nested instance it reads, and each clause has `value_clause_rules`.  The cycle rule is `predicate_cycle_rule`.
    void predicate_body_rules(const Function& f)
    {
        const std::string who {"the predicate '" + f.c_name + "'"};
        const PredicateBody& b {f.pbody};
        if (!b.shaped)
        {
            err(f.loc,
                who + " has a body that was never read (record 0070 item 2: the reader sets `PredicateBody::shaped`)");
            return;
        }
        if (b.links.size() > 1U && !f.list_predicate)
        {
            err(f.loc,
                who + " nests " + std::to_string(b.links.size()) +
                    " instances (record 0070 item 1, record 0073 item 2 and question 565: a user's predicate keeps one nested instance; more are M8)");
        }
        if (!b.payloads.empty() && !f.list_predicate)
        {
            err(f.loc,
                who +
                    " has a payload (record 0073 item 2 and question 565: only the predicates cerastes writes have one; a user's predicate is M8)");
        }
        for (const PredicateBody::Link& link_data : b.links)
        {
            const SrcLoc at {link_data.loc.known() ? link_data.loc : f.loc};
            if (link_data.callee == nullptr)
            {
                err(at, who + " nests an instance without a predicate (record 0070 item 1)");
                continue;
            }
            const Function& q {*link_data.callee};
            bool structural {true};
            if (q.list_predicate && !f.list_predicate)
            {
                err(at,
                    who + " nests an instance of a node predicate (record 0073 item 2: no user's predicate nests one)");
            }
            if (functions_.count(&q) == 0U || !q.predicate)
            {
                err(at, who + " nests an instance of '" + q.c_name +
                            "', which is not a read predicate of the program (record 0070 item 1)");
                structural = false;
            }
            const Type* pointee {f.params.size() == 1U && f.params[0U].type.is_ptr() ? f.params[0U].type.pointee
                                                                                     : nullptr};
            const Type* link {nullptr};
            if (pointee != nullptr && pointee->is_struct() && pointee->struct_type != nullptr &&
                link_data.member >= 0 && static_cast<size_t>(link_data.member) < pointee->struct_type->members.size())
            {
                link = &pointee->struct_type->members[static_cast<size_t>(link_data.member)].type;
            }
            if (link == nullptr || !link->is_ptr() || link->pointee == nullptr)
            {
                err(at,
                    who +
                        " nests an instance over a member that is not a pointer (record 0070 item 1: the link `p->m` is a member of the parameter's structure)");
                structural = false;
            }
            // `Type::operator==` compares the pointee structure; VIR types carry no qualifier, so a link to a `const` structure reaches this rule as the structure itself: the encoder's reader
            // refuses a qualified pointee (record 0070 item 1; the pin is a front-end test, not a VIR case)
            else if (structural &&
                     (q.params.size() != 1U || !q.params[0U].type.is_ptr() || q.params[0U].type.pointee == nullptr ||
                      !(*link->pointee == *q.params[0U].type.pointee)))
            {
                err(at, who + " nests an instance of '" + q.c_name +
                            "' over a link that does not point to the structure '" + q.c_name +
                            "' is about (record 0070 item 1)");
            }
        }
        if (!b.clauses.empty() && !b.has_nested())
        {
            err(f.loc, who + " has a value clause but no nested instance to read (record 0070 item 1)");
        }
        for (const PredicateBody::ValueClause& c : b.clauses)
        {
            value_clause_rules(f, c);
        }
        member_clause_rules(f);
    }

    // Record 0076 items 9 and 24 (questions 722 (b) and 740): a member clause `p->m != NULL`, `== NULL`, `== f` or `!= f`.  Positive identification: a user's predicate over a structure, `m`
    // a member of it that is a pointer to a function, the name its own, the operator `==` or `!=`, `f` the constant of a function converted to exactly the member's type (never a bare
    // number), and one clause per member at most
    void member_clause_rules(const Function& f)
    {
        const std::string who {"a member clause of the predicate '" + f.c_name + "'"};
        const Type* pointee {f.params.size() == 1U && f.params[0U].type.is_ptr() ? f.params[0U].type.pointee : nullptr};
        const StructType* st {pointee != nullptr && pointee->is_struct() ? pointee->struct_type : nullptr};
        std::set<int> seen;
        for (const PredicateBody::MemberClause& c : f.pbody.member_clauses)
        {
            const SrcLoc at {c.loc.known() ? c.loc : f.loc};
            if (f.list_predicate)
            {
                err(at, who + " is in a node predicate (record 0076 item 9: a node holds no pointer to a function)");
            }
            if (st == nullptr || c.member < 0 || static_cast<size_t>(c.member) >= st->members.size())
            {
                err(at, who + " is over no member of the parameter's structure (record 0076 item 9)");
                continue;
            }
            const StructMember& m {st->members[static_cast<size_t>(c.member)]};
            if (!fn_int(m.type) || m.name != c.member_name)
            {
                err(at,
                    who +
                        " is over a member that is not the pointer to a function it names (record 0076 item 9: any other comparison of a member is M8)");
                continue;
            }
            if (c.op != BinaryOp::Eq && c.op != BinaryOp::Ne)
            {
                err(at, who + " compares with another operator than `==` and `!=` (record 0076 item 24)");
            }
            if (c.designator != nullptr)
            {
                // the function, never a number of the clause's own: a constant of the member's own type whose value is the number of an implementer of THAT type, so the
                // dispatcher has a branch and the proof for it
                const Expr& d {*c.designator};
                const FnType* k {m.type.int_type->fn};
                const bool converted {k != nullptr && d.kind == Expr::Kind::Const && d.type == m.type &&
                                      std::any_of(k->implementers.begin(), k->implementers.end(),
                                                  [&](const FnType::Implementer& i)
                                                  {
                                                      return d.value == std::to_string(i.number);
                                                  })};
                if (!converted)
                {
                    err(at, who + " compares the member with something other than a function converted to the member's "
                                  "own type (record 0076 item 24 (ii))");
                }
            }
            if (!seen.insert(c.member).second)
            {
                err(at, who + " repeats the clause of one member (record 0076 item 9)");
            }
        }
    }

    // Record 0070 item 1: a value clause `e1 op e2` of a predicate's body.  Positive identification: a comparison, each operand an integer constant (in the range of its type), a conversion of
    // one that never narrows, or the application of a getter to the link `p->m` of the nested instance; one operand at least applies a getter.  A clause holds no operation that has an
    // obligation, so a predicate has no definition check; the lowering reads each operand without one
    void value_clause_rules(const Function& f, const PredicateBody::ValueClause& c)
    {
        const std::string who {"a value clause of the predicate '" + f.c_name + "'"};
        const SrcLoc at {c.loc.known() ? c.loc : f.loc};
        if ((c.lhs != nullptr && fn_int(c.lhs->type)) || (c.rhs != nullptr && fn_int(c.rhs->type)))
        {
            err(at, who + " compares a pointer to a function (record 0076 item 24)");
            return;
        }
        if (c.op != BinaryOp::Lt && c.op != BinaryOp::Le && c.op != BinaryOp::Gt && c.op != BinaryOp::Ge &&
            c.op != BinaryOp::Eq && c.op != BinaryOp::Ne)
        {
            err(at, who + " is not a comparison (record 0070 item 1)");
            return;
        }
        if (c.lhs == nullptr || c.rhs == nullptr)
        {
            err(at, who + " has a missing operand (record 0070 item 1)");
            return;
        }
        // record 0074 item 3: a clause compares two integers of one type (the length of a sequence-valued getter's application is one: `cerastes_seq_len(g(p->m))`) or, with `==` or `!=`, two sequences of
        // one type, without `_at`, `_take`, `_drop` (a clause holds no operation with an obligation: record 0070 item 1)
        const bool seqs {c.lhs->type.is_seq() && c.rhs->type.is_seq()};
        if (seqs)
        {
            if (!seq_type_ok(c.lhs->type) || c.lhs->type != c.rhs->type ||
                (c.op != BinaryOp::Eq && c.op != BinaryOp::Ne))
            {
                err(at,
                    who +
                        " compares sequences that are not of one type of integers, or with an operator other than `==` and `!=` (record 0074 item 3)");
                return;
            }
        }
        else if (!c.lhs->type.is_int() || !c.rhs->type.is_int() || c.lhs->type != c.rhs->type)
        {
            err(at,
                who +
                    " compares operands that are not integers of one type (record 0070 item 1: C's conversions are written)");
            return;
        }
        bool applies {false};
        const std::function<void(const Expr&)> operand {
            [&](const Expr& x)
            {
                switch (x.kind)
                {
                    case Expr::Kind::Const:
                        if (!x.type.is_int() || x.type.int_type == nullptr || x.type.int_type->is_enum ||
                            !dec::valid(x.value) || !dec::in_range(x.value, dec::range_of(*x.type.int_type)))
                        {
                            err(at,
                                who +
                                    " has a constant that is not an integer in the range of its type (record 0070 item 1)");
                        }
                        return;
                    case Expr::Kind::Convert:
                        if (x.a == nullptr || !x.a->type.is_int() || !x.type.is_int() ||
                            x.a->type.int_type == nullptr || x.type.int_type == nullptr || x.type.int_type->is_enum ||
                            !dec::contains(dec::range_of(*x.type.int_type), dec::range_of(*x.a->type.int_type)))
                        {
                            err(at,
                                who +
                                    " has a conversion that is not a widening of an integer (record 0070 item 1: a conversion with an obligation is M8)");
                            return;
                        }
                        operand(*x.a);
                        return;
                    case Expr::Kind::SeqEmpty:
                        if (!seqs || x.a != nullptr || x.b != nullptr || x.type != c.lhs->type)
                        {
                            err(at,
                                who +
                                    " has an empty sequence that is no operand of a sequence comparison (record 0074 item 3)");
                        }
                        return;
                    case Expr::Kind::SeqLen:
                        // record 0074 item 3: the length of the application of a sequence-valued getter to the link, exact (a clause is a comparison: record 0074 item 6)
                        if (seqs || !x.len_exact || x.a == nullptr || x.a->kind != Expr::Kind::Apply ||
                            !x.a->type.is_seq())
                        {
                            err(at,
                                who +
                                    " has a length that is not the exact length of the application of a sequence-valued getter (record 0074 item 3: `_at`, `_take`, `_drop` and the rest are M8)");
                            return;
                        }
                        operand(*x.a);
                        return;
                    case Expr::Kind::Apply:
                    {
                        applies = true;
                        const Function* g {x.callee};
                        const std::vector<InstanceSite> sites {g != nullptr ? contract_instances(*g)
                                                                            : std::vector<InstanceSite> {}};
                        const PredicateBody::Link* one_link {f.pbody.only_link()};
                        const bool link {one_link != nullptr && x.args.size() == 1U && x.args[0U] != nullptr &&
                                         f.params.size() == 1U && x.args[0U]->kind == Expr::Kind::Deref &&
                                         x.args[0U]->a != nullptr && x.args[0U]->a->kind == Expr::Kind::MemberAddr &&
                                         x.args[0U]->a->index == one_link->member && x.args[0U]->a->a != nullptr &&
                                         x.args[0U]->a->a->kind == Expr::Kind::Formal && x.args[0U]->a->a->index == 0};
                        if (g == nullptr || functions_.count(g) == 0U || !is_single_instance_getter(*g) ||
                            sites.size() != 1U || sites[0U].in_ensures || sites[0U].instance->a == nullptr ||
                            sites[0U].instance->a->kind != Expr::Kind::Formal || !link ||
                            sites[0U].instance->callee != one_link->callee || x.type != g->ret)
                        {
                            err(at,
                                who +
                                    " applies something that is not a getter of the nested instance to the link `p->m` of the predicate's own structure (record 0070 item 1: `g(p->m)`, `g` a getter whose `requires` is exactly one instance of the nested predicate)");
                        }
                        return;
                    }
                    default:
                        err(at,
                            who +
                                " has an operand that is not an integer constant or an application of a getter (record 0070 item 1: a read of a member or an operation is M8)");
                        return;
                }
            }};
        operand(*c.lhs);
        operand(*c.rhs);
        if (!applies)
        {
            err(at, who + " applies no getter (record 0070 item 1: it compares constants only)");
        }
    }

    // Record 0073 item 3: the reader and the VIR agree on what a node is.  Every structure that is a node (`is_node`: it lies on a cycle of owning members; a list node, a tree, and a structure the reader
    // refuses at a member, which is then also refused by `struct_type`) has EXACTLY ONE node predicate: a read predicate with `list_predicate` over a pointer to it (lowering's `list_predicate_of` takes the
    // first, so a second would be silently ignored).  The converse (a node predicate is over a node) is `list_predicate_rules`
    void node_predicate_rule()
    {
        for (const StructType& st : prog_.structs())
        {
            if (is_node(st) == node_links(st).empty())
            {
                // record 0073 item 3: the two halves of the definition agree (a structure is a node exactly when it has a link); a defect of `vir.cpp`, never a program's
                err(st.loc, "the struct '" + st.c_name + "': `is_node` and `node_links` disagree (record 0073 item 3)");
            }
            if (!is_node(st))
            {
                continue;
            }
            size_t predicates {0U};
            for (const Function& f : prog_.functions())
            {
                if (f.predicate && f.list_predicate && f.params.size() == 1U && f.params[0U].type.is_ptr() &&
                    f.params[0U].type.pointee != nullptr && f.params[0U].type.pointee->is_struct() &&
                    f.params[0U].type.pointee->struct_type == &st)
                {
                    ++predicates;
                }
            }
            if (predicates != 1U)
            {
                err(st.loc, "the struct '" + st.c_name + "' is a node (it lies on a cycle of owning members) and has " +
                                std::to_string(predicates) +
                                " node predicates (record 0073 item 3: the reader gives every node exactly one)");
            }
        }
    }

    // Record 0070 item 1 (M4.5f2): the predicate graph has an edge per nested instance and no cycle but a self-loop.  Each predicate on another cycle is refused at its own definition, once, and so
    // is a predicate whose nested instance is a refused predicate (the encoder's reader states the same rule: mutual recursion among predicates is M8; a cycle among node predicates is admitted, record 0073 item 2).
    // A node predicate's self-loops, a tree's several included, are no cycle of the rule.
    void predicate_cycle_rule()
    {
        std::set<const Function*> refused;
        for (const Function* m : predicate_cycle_members(prog_))
        {
            if (m->list_predicate)
            {
                // record 0073 item 2: a cycle of predicates is admitted among node predicates (structures that own each other); `list_predicate_rules` makes every link of a node predicate a node predicate, so
                // a cycle through a node predicate has no user's predicate in it, and `predicate_body_rules` refuses a user's predicate that nests one
                continue;
            }
            refused.insert(m);
            err(m->loc,
                "the predicate '" + m->c_name +
                    "' is part of a cycle of predicates that is not a self-loop (record 0070 item 1: mutual recursion among predicates is M8)");
        }
        for (bool grew {true}; grew;)
        {
            grew = false;
            for (const Function& f : prog_.functions())
            {
                if (!f.predicate)
                {
                    continue;
                }
                for (const PredicateBody::Link& l : f.pbody.links)
                {
                    const Function* q {l.callee};
                    if (q != nullptr && q != &f && refused.count(q) != 0U && refused.insert(&f).second)
                    {
                        grew = true;
                        err(f.loc, "the predicate '" + f.c_name + "' nests an instance of the refused predicate '" +
                                       q->c_name + "' (record 0070 item 1)");
                    }
                }
            }
        }
    }

    // Record 0069 items 4 and 6 (audit A1, should-fix 2 and 3): the one test of a pointer variable that a `fold`, an `unfold` or a call of an instance holder may name: not address-taken, not
    // owning, not `ref_to_uninit`, not a compound literal, and, for a parameter's copy, a parameter that carries no marker, is not `restrict` or `not_invalidating`, and is no `owning`
    // parameter (its trace is the implicit `owns` atom on its Formal: a parameter copy never has `Var::owning`)
    bool pointer_var_unmarked(const Var& v) const
    {
        if (v.address_taken || v.owning || v.ref_to_uninit || v.compound_literal)
        {
            return false;
        }
        if (v.is_param_copy && fn_ != nullptr && v.param_index >= 0 &&
            static_cast<size_t>(v.param_index) < fn_->params.size())
        {
            const Param& p {fn_->params[static_cast<size_t>(v.param_index)]};
            if (p.init != InitMarker::None || p.not_invalidating || p.is_restrict)
            {
                return false;
            }
            for (const AtomSite& s : contract_atoms(*fn_))
            {
                if (s.atom->implicit_atom && s.atom->a != nullptr && s.atom->a->kind == Expr::Kind::Formal &&
                    s.atom->a->index == v.param_index)
                {
                    return false;
                }
            }
        }
        return true;
    }

    // The argument of an instance: a bare pointer parameter (its entry value in an `ensures`) or the result in a contract, a pointer variable in a fold or an unfold
    void instance_argument(const Expr& e, Ctx ctx, bool statement)
    {
        const bool loop_inv {ctx == Ctx::Annot && in_invariant_ && inv_loop_ != nullptr};
        const Expr* a {e.a};
        if (a == nullptr)
        {
            err(e.loc, "an instance without an argument");
            return;
        }
        if (statement && a->kind == Expr::Kind::Null && e.callee != nullptr && e.callee->list_predicate)
        {
            // record 0071 item 9: the written `fold` and `unfold` of a list take a pointer variable, no null constant (0070 item 6's argument rule)
            err(e.loc,
                "the argument of a `fold` or an `unfold` of a list is the null constant, not a pointer variable (record 0071 item 9)");
            return;
        }
        if (statement && a->kind == Expr::Kind::Null && fold_instances_.count(&e) != 0U)
        {
            // record 0070 item 6 (P88 (c)): a `fold` may take the null pointer constant (an `unfold` of one stays refused: M8); over a predicate that is not nullable the block atom's null row fails
        }
        else if (loop_inv && loop_carries_place(e))
        {
            // record 0076 item 23 (B2): over `*n`, carried by this loop (`predicate_loop_by_ref`; anything else is refused below and by `predicate_loop_rules`)
        }
        else if (statement || loop_inv)
        {
            // record 0073 item 18: the inserted `unfold` alone takes a chain of links, and then its root is the variable the rules below ask about
            LinkChain chain;
            const bool is_chain {statement && chain_instances_.count(&e) != 0U && link_chain(*a, chain)};
            const Var* v {is_chain ? chain.root : a->kind == Expr::Kind::Local ? a->var : nullptr};
            if (v == nullptr)
            {
                err(e.loc,
                    loop_inv
                        ? "the argument of an instance in a loop invariant is not a pointer variable (record 0070 item 10)"
                        : "the argument of a `fold` or an `unfold` is not a pointer variable (record 0069 item 6)");
                return;
            }
            // record 0076 item 23: a loop invariant's instance may stand over an item-17 local (`predicate_loop_rules` decides whether this loop may carry it)
            if (!pointer_var_unmarked(*v) && !(loop_inv && place_locals_.count(v->id) != 0U))
            {
                err(e.loc,
                    "the argument '" + v->name +
                        (loop_inv
                             ? "' of an instance in a loop invariant is address-taken, owning or marked (record 0070 item 10: M8)"
                             : "' of a `fold` or an `unfold` is address-taken, owning or marked (record 0069 item 6: M8)"));
            }
        }
        else if (a->kind == Expr::Kind::Formal)
        {
            if (fn_ != nullptr && a->index >= 0 && static_cast<size_t>(a->index) < fn_->params.size())
            {
                const Param& p {fn_->params[static_cast<size_t>(a->index)]};
                if (p.init != InitMarker::None || p.not_invalidating || p.is_restrict)
                {
                    err(e.loc, "an instance of a marked or `restrict` parameter (record 0069 item 4: M8)");
                }
            }
        }
        else if (a->kind == Expr::Kind::Result && ctx == Ctx::Ensures)
        {
            if (fn_ != nullptr && fn_->result_init != InitMarker::None)
            {
                err(e.loc, "an instance of a marked result (record 0069 item 4: M8)");
            }
        }
        else if (const int place {place_param(*a)}; place >= 0 && e.callee != nullptr && !e.callee->list_predicate &&
                                                    (ctx == Ctx::Requires || ctx == Ctx::Ensures))
        {
            // record 0076 item 13: a user predicate's instance over `*n`, the place of a parameter, in the contract of a function with a statement body (`instance_rules` asks the `owns(*n)` before it)
            if (fn_ == nullptr || !fn_->verified() || fn_->pure || fn_->lemma ||
                static_cast<size_t>(place) >= fn_->params.size())
            {
                err(e.loc,
                    "an instance over the place of a parameter outside the contract of a function with a statement body (record 0076 item 13)");
                return;
            }
            const Param& p {fn_->params[static_cast<size_t>(place)]};
            if (p.init != InitMarker::None || p.not_invalidating || p.is_restrict || p.type != a->a->type)
            {
                err(e.loc, "an instance over the place of a marked or `restrict` parameter (record 0076 item 13: M8)");
                return;
            }
        }
        else if (const Expr* root {list_leaf_root(e)}; root != nullptr)
        {
            // record 0071 item 4: the list instance over a loaded owning leaf `root->m` of a parameter or, in an `ensures`, the result
            if (root->kind == Expr::Kind::Result && ctx != Ctx::Ensures)
            {
                err(e.loc,
                    "the list instance over a leaf of the result stands in an `ensures` only (record 0071 item 4)");
                return;
            }
            if (root->kind == Expr::Kind::Formal && fn_ != nullptr && root->index >= 0 &&
                static_cast<size_t>(root->index) < fn_->params.size())
            {
                const Param& p {fn_->params[static_cast<size_t>(root->index)]};
                if (p.init != InitMarker::None || p.not_invalidating || p.is_restrict)
                {
                    err(e.loc,
                        "a list instance over a leaf of a marked or `restrict` parameter (record 0071 item 4: M8)");
                }
            }
            if (root->kind == Expr::Kind::Result && fn_ != nullptr && fn_->result_init != InitMarker::None)
            {
                err(e.loc, "a list instance over a leaf of a marked result (record 0071 item 4: M8)");
            }
        }
        else
        {
            err(e.loc,
                "the argument of an instance in a contract is neither a pointer parameter nor, in an `ensures`, the result (record 0069 item 4)");
            return;
        }
        if (!a->type.is_ptr() || e.callee == nullptr || e.callee->params.size() != 1U ||
            a->type != e.callee->params[0U].type)
        {
            err(e.loc,
                "the argument of an instance does not have the type of the predicate's parameter (record 0069 item 2)");
        }
    }

    // An Instance node met by `expr`: only where `instance_ok_` or a fold/unfold said so
    void instance_node(const Expr& e, Ctx ctx)
    {
        if (e.callee == nullptr || functions_.count(e.callee) == 0U || !e.callee->predicate)
        {
            err(e.loc, "an instance of something that is not a read predicate of the program (record 0069 item 2)");
            return;
        }
        if (e.callee->list_predicate && (fn_ == nullptr || !fn_->verified()))
        {
            // record 0071: a list instance stands in the `requires` or `ensures` of a function with a statement body (items 4 and 5), in the `fold` or `unfold` such a function holds (items 6 and 9, `Ctx::Body`,
            // where `instance_ok_` below says which instance is a statement's) and in the invariant of a `while` or `for` loop of one (items 5 and 10, Part C); a getter's or a bodiless contract's is refused (item 3: M8)
            err(e.loc,
                "an instance of a list predicate in the contract of a function with no statement body or a `pure` function (record 0071 item 3: M8)");
            return;
        }
        named_predicates_.insert(e.callee);
        if (!e.type.is_bool())
        {
            err(e.loc, "an instance is not a bool");
        }
        if (instance_ok_.count(&e) == 0U)
        {
            err(e.loc,
                "an instance of a predicate outside a top-level `&&` conjunct of the `requires` or `ensures` of a function with a statement body or of the invariant of a `while` or `for` loop, "
                "and outside a `fold` or an `unfold` (record 0069 item 4, record 0070 item 10: under `!`, `||`, `?:` or a guard, in a `check`, a measure, the invariant of a `do` loop or code, or in the contract of a function with no body: M8)");
            return;
        }
        const bool statement {ctx == Ctx::Body};
        const bool loop_inv {ctx == Ctx::Annot && in_invariant_ && inv_loop_ != nullptr};
        if (!statement && !loop_inv && ctx != Ctx::Requires && ctx != Ctx::Ensures)
        {
            err(e.loc,
                "an instance in a context that is neither a contract nor a `fold` or an `unfold` (record 0069 item 4)");
            return;
        }
        // (the `cur_forall_` half is a backstop: `expr()` refuses an instance in a quantifier body before this function runs)
        if (old_depth_ > 0 || (loop_inv && cur_forall_ != nullptr))
        {
            err(e.loc,
                "an instance under `old` or under a quantifier's binder (record 0069 item 4, record 0070 item 10)");
            return;
        }
        if (e.a != nullptr)
        {
            expr(*e.a, ctx, false);
        }
        instance_argument(e, ctx, statement);
    }

    // The getter's `requires` instance whose argument is parameter `k`, or null
    static const Expr* getter_instance_of(const Function& g, int k)
    {
        for (const InstanceSite& site : contract_instances(g))
        {
            if (!site.in_ensures && site.instance->a != nullptr && site.instance->a->kind == Expr::Kind::Formal &&
                site.instance->a->index == k)
            {
                return site.instance;
            }
        }
        return nullptr;
    }

    // Record 0069 item 8 (M4.5f1 Part B): the value read under an unfolding.  Every read of the value `b` of a getter is a read of the object an instance names: an address chain of members
    // (`p->m`, `p->s.m`) or the pointer itself (`*p`) rooted at a parameter that is an instance's argument; an application of a getter, an atom, an instance, an old value or a quantifier is
    // refused (`pure_body_rules` refuses the kinds that are refused in any `pure` value)
    void unfolding_value_rules(const Function& g, const Expr& e, const Expr& inst)
    {
        const int unfolded {inst.a->index};
        if (e.kind == Expr::Kind::Deref)
        {
            const Expr* root {member_root(e.a)};
            if (root == nullptr || root->kind != Expr::Kind::Formal || root->index != unfolded)
            {
                err(e.loc,
                    "a read in the value of the getter '" + g.c_name +
                        "' that is not a member of the object the unfolded instance names, or the object itself (record 0069 item 8, record 0070 item 8: the one read through a link that a getter's value holds is the argument of a nested application `g(p->m)`; any other is M8)");
                return;
            }
            return;
        }
        if (e.kind == Expr::Kind::Apply && e.callee != nullptr && is_getter(*e.callee) &&
            !is_nested_application(e, inst))
        {
            // record 0070 item 8: a getter's value applies a getter only to the NESTED instance of the predicate it unfolds (`g(p->m)`): an application to `p` itself would not decrease
            err(e.loc,
                "the getter '" + g.c_name + "' applies the getter '" + e.callee->c_name +
                    "' to something other than the link of the nested instance of the predicate it unfolds (record 0070 item 8: `g(p->m)` over the nested instance only; a getter applied to `p` itself, or to another instance, is M8)");
            return;
        }
        for (const Expr* x : {e.a, e.b, e.c})
        {
            if (x != nullptr)
            {
                unfolding_value_rules(g, *x, inst);
            }
        }
        for (const Expr* x : e.args)
        {
            if (x != nullptr)
            {
                unfolding_value_rules(g, *x, inst);
            }
        }
    }

    // Record 0069 item 8: `unfolding P(p) in E` is the whole value of a getter, nowhere else
    void unfolding_node(const Expr& e, Ctx ctx)
    {
        if (fn_ == nullptr || !is_getter(*fn_) || fn_->pure_body != &e)
        {
            err(e.loc,
                "an `unfolding` that is not the whole value of a getter (a `pure` function whose `requires` holds an instance) (record 0069 item 8; the direct form of a contract is the application of a synthesized getter)");
            return;
        }
        if (e.a == nullptr || e.b == nullptr || e.a->kind != Expr::Kind::Instance || e.a->a == nullptr ||
            e.a->a->kind != Expr::Kind::Formal || e.a->callee == nullptr)
        {
            err(e.loc, "an `unfolding` whose instance is not an instance over a parameter (record 0069 item 8)");
            return;
        }
        const Expr* named {getter_instance_of(*fn_, e.a->a->index)};
        if (named == nullptr || named->callee != e.a->callee)
        {
            err(e.loc, "an `unfolding` of an instance that is not one of the `requires` instances of the getter '" +
                           fn_->c_name + "' (record 0069 item 8)");
            return;
        }
        if (e.type != e.b->type)
        {
            err(e.loc, "an `unfolding` whose type is not its value's");
        }
        instance_ok_.insert(e.a);
        expr(*e.a, ctx, false);
        unfolded_inst_ = e.a;
        expr(*e.b, ctx, false);
        unfolded_inst_ = nullptr;
        unfolding_value_rules(*fn_, *e.b, *e.a);
        getter_measure_rules(*fn_, *e.a);
    }

    // Record 0070 item 8: the measure of a getter.  A getter that applies itself (to the nested instance of the predicate it unfolds, which is then a self-loop: the instance gets strictly smaller)
    // has exactly one measure, the instance it unfolds; a getter that applies itself nowhere has none.  The encoder writes the measure whether the C source wrote it or implied it
    void getter_measure_rules(const Function& g, const Expr& inst)
    {
        std::vector<const Function*> applied;
        collect_applications(g.pure_body, applied);
        const bool self {std::find(applied.begin(), applied.end(), &g) != applied.end()};
        const PredicateBody::Link* inst_link {inst.callee->pbody.only_link()};
        if (self && (inst_link == nullptr || inst_link->callee != inst.callee))
        {
            err(g.loc, "the getter '" + g.c_name + "' applies itself, but the predicate '" + inst.callee->c_name +
                           "' it unfolds is not recursive (record 0070 item 8)");
        }
        if (!self)
        {
            if (!g.decreases_.empty())
            {
                err(g.decreases_.front().loc.known() ? g.decreases_.front().loc : g.loc,
                    "a measure on the getter '" + g.c_name +
                        "', which applies no getter of its own kind (record 0070 item 8: only a getter that applies itself has a measure)");
            }
            return;
        }
        if (g.decreases_.size() != 1U)
        {
            err(g.loc, "the getter '" + g.c_name +
                           "' applies itself and does not have exactly one measure (record 0070 item 8: `decreases " +
                           inst.callee->c_name + "(p)`, written or implied)");
            return;
        }
        const Expr* m {g.decreases_.front().expr};
        if (m == nullptr || m->kind != Expr::Kind::Instance || m->callee != inst.callee || m->a == nullptr ||
            m->a->kind != Expr::Kind::Formal || m->a->index != inst.a->index)
        {
            err(g.decreases_.front().loc.known() ? g.decreases_.front().loc : g.loc,
                "the measure of the getter '" + g.c_name + "' is not the instance '" + inst.callee->c_name +
                    "(p)' its value unfolds (record 0070 item 8)");
        }
    }

    // Record 0070 item 8: the `ensures` of a getter states comparisons of the result and integer constants, joined by `&&` (an instance there is `instance_rules`'s refusal)
    void getter_ensures_rules(const Function& g, const Expr& e)
    {
        switch (e.kind)
        {
            case Expr::Kind::Const:
            case Expr::Kind::Result:
            case Expr::Kind::Instance:
                return;
            case Expr::Kind::Convert:
                if (e.a != nullptr)
                {
                    getter_ensures_rules(g, *e.a);
                }
                return;
            case Expr::Kind::Binary:
                if (e.bop == BinaryOp::LAnd || e.bop == BinaryOp::Lt || e.bop == BinaryOp::Le ||
                    e.bop == BinaryOp::Gt || e.bop == BinaryOp::Ge || e.bop == BinaryOp::Eq || e.bop == BinaryOp::Ne)
                {
                    if (e.a != nullptr)
                    {
                        getter_ensures_rules(g, *e.a);
                    }
                    if (e.b != nullptr)
                    {
                        getter_ensures_rules(g, *e.b);
                    }
                    return;
                }
                break;
            default:
                break;
        }
        err(e.loc,
            "an `ensures` of the getter '" + g.c_name +
                "' that is not a comparison of the result and integer constants (record 0070 item 8: `ensures(r, C)`; any other state of the value is M8)");
    }

    // Record 0069 item 10: `cerastes_old_value(g(args))` stands in the `ensures` of a function with a body; `g` is a getter and every argument a bare parameter
    void old_value_node(const Expr& e, Ctx ctx)
    {
        const bool loop_inv {ctx == Ctx::Annot && in_invariant_ && inv_loop_ != nullptr};
        if ((ctx != Ctx::Ensures && !loop_inv) || fn_ == nullptr || !fn_->verified())
        {
            err(e.loc,
                "`cerastes_old_value` outside the `ensures` of a function with a body (record 0069 item 10; the invariant of a `while` or `for` loop: record 0070 item 9; any other position is M8)");
            return;
        }
        if (old_depth_ > 0 || in_old_value_ || cur_forall_ != nullptr)
        {
            err(e.loc,
                "`cerastes_old_value` under `old`, under itself or under a quantifier's binder (record 0069 item 10)");
            return;
        }
        if (e.a == nullptr || e.a->kind != Expr::Kind::Apply || e.a->callee == nullptr || !is_getter(*e.a->callee))
        {
            err(e.loc,
                "`cerastes_old_value` of something that is not the application of a getter (record 0069 item 10)");
            return;
        }
        if (e.type != e.a->type)
        {
            err(e.loc, "a `cerastes_old_value` whose type is not its application's");
        }
        for (size_t j {0U}; j < e.a->args.size(); ++j)
        {
            const Expr* a {e.a->args[j]};
            // record 0076 item 13: `g(*n)` in an `ensures` where the `requires` holds the instance over `*n`
            const bool place {a != nullptr && place_param(*a) >= 0 && e.a->callee != nullptr &&
                              holds_place_instance(*fn_, false, place_param(*a),
                                                   getter_predicate_of(*e.a->callee, static_cast<int>(j)))};
            // record 0076 item 23 (B2): in a loop's invariant over `*n` only after this loop's own instance over `*n`
            if (loop_inv && place &&
                !loop_holds_place(place_param(*a), getter_predicate_of(*e.a->callee, static_cast<int>(j)), e))
            {
                err(e.loc,
                    "`cerastes_old_value` of a getter over `*n` in a loop invariant with no instance of this invariant over `*n` written before it (record 0076 item 23: M8)");
                return;
            }
            if (a == nullptr || (a->kind != Expr::Kind::Formal && !place))
            {
                err(e.loc,
                    "an argument of the application under `cerastes_old_value` is not a bare parameter (record 0069 item 10)");
                return;
            }
        }
        if (loop_inv)
        {
            // record 0070 item 9: the entry value of a parameter the function never assigns, of a getter whose instance the function's `requires` holds over that very parameter (so the application's guard is
            // never false and no framing row is owed)
            for (const Expr* a : e.a->args)
            {
                const int index {place_param(*a) >= 0 ? place_param(*a) : a->index};
                const size_t k {static_cast<size_t>(index)};
                const Var* copy {k < fn_->params.size() ? fn_->param_var(static_cast<int>(k)) : nullptr};
                if (index < 0 || k >= fn_->params.size() || assigned_params(*fn_).count(index) != 0U ||
                    (copy != nullptr && copy->address_taken))
                {
                    err(e.loc,
                        "`cerastes_old_value` in a loop invariant of a parameter that the function assigns or takes the address of (record 0070 item 9: 0065 item 14's rule; M8)");
                    return;
                }
            }
            for (const InstanceSite& need : contract_instances(*e.a->callee))
            {
                if (need.in_ensures || need.instance->a == nullptr || need.instance->a->kind != Expr::Kind::Formal ||
                    static_cast<size_t>(need.instance->a->index) >= e.a->args.size())
                {
                    continue;
                }
                const Expr* arg {e.a->args[static_cast<size_t>(need.instance->a->index)]};
                bool held {false};
                if (place_param(*arg) >= 0)
                {
                    held = holds_place_instance(*fn_, false, place_param(*arg), need.instance->callee);
                }
                else
                {
                    for (const InstanceSite& have : contract_instances(*fn_))
                    {
                        held = held || (!have.in_ensures && have.instance->callee == need.instance->callee &&
                                        have.instance->a != nullptr && have.instance->a->kind == Expr::Kind::Formal &&
                                        have.instance->a->index == arg->index);
                    }
                }
                if (!held)
                {
                    err(e.loc, "`cerastes_old_value` in a loop invariant of the getter '" + e.a->callee->c_name +
                                   "', whose instance the `requires` of '" + fn_->c_name +
                                   "' does not hold over that parameter (record 0070 item 9)");
                    return;
                }
            }
        }
        in_old_value_ = true;
        expr(*e.a, ctx, false);
        in_old_value_ = false;
    }

    // Record 0069 item 4: the call that is the whole of `e` (through the conversions the encoder wraps a value in) may be a call of a function whose contract holds an instance
    void mark_alone(const Expr* e)
    {
        while (e != nullptr && (e->kind == Expr::Kind::Convert || e->kind == Expr::Kind::ReportAt))
        {
            e = e->a;
        }
        if (e != nullptr && e->kind == Expr::Kind::Call)
        {
            call_alone_ok_.insert(e);
        }
    }

    // Record 0071 item 8 (Audit CL re-read, e6), amended by record 0073 item 14: a call inside a loop (any depth: its condition, body or step, `loop_depth_`) whose callee's `requires` holds a list instance over a
    // loaded owning leaf of a parameter (`list_leaf_root`: a block site over the parameter whose closure covers a list leaf, such as `cerastes_owns_block(s)` for `struct stack { owning struct node* head; }`)
    // is accepted when the argument of that parameter is a pointer variable that the INNERMOST loop holds (the argument of an instance of its invariants) or that its body or step declares: the fold on demand
    // stands over the loaded leaf, and the loop is a predicate loop by record 0071 item 8's trigger.  Every other argument (a constant, an outer variable the loop neither holds nor declares, a parameter) is
    // refused (M8).  Positive identification: the instance's argument is the leaf of a `Formal`; a callee whose list instances are over bare parameters (`consume(n)`) is not looked at
    void list_site_handover_in_loop(const Expr& e)
    {
        if (loop_depth_ == 0 || e.callee == nullptr)
        {
            return;
        }
        for (const InstanceSite& site : contract_instances(*e.callee))
        {
            if (site.in_ensures || site.instance == nullptr)
            {
                continue;
            }
            const Expr* root {list_leaf_root(*site.instance)};
            if (root == nullptr || root->kind != Expr::Kind::Formal)
            {
                continue;
            }
            const Expr* arg {root->index >= 0 && static_cast<size_t>(root->index) < e.args.size()
                                 ? e.args[static_cast<size_t>(root->index)]
                                 : nullptr};
            while (arg != nullptr && (arg->kind == Expr::Kind::Convert || arg->kind == Expr::Kind::ReportAt))
            {
                arg = arg->a;
            }
            bool ok {false};
            if (arg != nullptr && arg->kind == Expr::Kind::Local && arg->var != nullptr &&
                pointer_var_unmarked(*arg->var) && !loops_.empty() && loops_.back() != nullptr)
            {
                const Stmt& loop {*loops_.back()};
                for (const Var* h : loop_holders(loop))
                {
                    ok = ok || h == arg->var;
                }
                ok = ok || loop_declares(loop, arg->var);
            }
            if (!ok)
            {
                err(e.loc,
                    "a call of '" + e.callee->c_name +
                        "' inside a loop, whose `requires` holds a block site whose closure covers a list leaf of a parameter, with an argument that is not a pointer variable the innermost loop holds or declares: the fold on demand of that hand-over would stand over a loaded leaf in the loop (record 0073 item 14: M8; the loop neither holds nor declares the variable)");
                return;
            }
        }
    }

    // Record 0069 item 4 (0028 item 13 for predicates): a call of a function whose contract holds an instance is the whole of an expression statement, of the initializer of a local that
    // is not address-taken, of the right side of an assignment to one, or of a `return`'s operand; each argument is a constant or an unmarked variable that is not address-taken
    void instance_call_rules(const Expr& e)
    {
        if (e.callee == nullptr || !holds_instance(*e.callee))
        {
            return;
        }
        if (call_alone_ok_.count(&e) == 0U)
        {
            err(e.loc,
                "a call of '" + e.callee->c_name +
                    "', whose contract holds an instance, that is not a statement of its own (record 0069 item 4: M8)");
            return;
        }
        for (size_t i {0U}; i < e.args.size(); ++i)
        {
            const Expr* a {e.args[i]};
            while (a != nullptr && (a->kind == Expr::Kind::Convert || a->kind == Expr::Kind::ReportAt))
            {
                a = a->a;
            }
            const bool place {holds_place_parameter(*e.callee, static_cast<int>(i))};
            // a constant names no cell: at a position with an instance over the place it is refused as the encoder refuses it
            const bool ok {a != nullptr &&
                           (((a->kind == Expr::Kind::Const || a->kind == Expr::Kind::Null) && !place) ||
                            (a->kind == Expr::Kind::Local && a->var != nullptr && pointer_var_unmarked(*a->var)) ||
                            (place && (link_address(*a) || local_address(*a))))};
            if (ok && a->kind == Expr::Kind::AddrOf)
            {
                address_arguments_.insert(a);
            }
            if (!ok)
            {
                err(e.loc,
                    "an argument of the call of '" + e.callee->c_name +
                        "', whose contract holds an instance, is neither a constant nor an unmarked variable that is not address-taken (record 0069 item 4: M8)");
            }
            // record 0076 item 13: the pointee of the argument of an instance over a place is exactly the predicate's parameter type, a compiler-generated cast between pointer types is never read through
            else if (place &&
                     (a->kind == Expr::Kind::Local || a->kind == Expr::Kind::MemberAddr ||
                      a->kind == Expr::Kind::AddrOf) &&
                     (i >= e.callee->params.size() || a->type != e.callee->params[i].type))
            {
                err(e.loc,
                    "argument " + std::to_string(i + 1U) + " of the call of '" + e.callee->c_name +
                        "' is not exactly the parameter's type, and the callee holds an instance over its place (record 0076 item 13)");
            }
        }
    }

    // Record 0076 item 15: `&v->m` as an argument, `v` an unmarked pointer variable that is not address-taken and `m` a pointer member that is neither `owning` nor marked (positive identification: a
    // `MemberAddr` of a `Local`, nothing between them)
    bool link_address(const Expr& a) const
    {
        if (a.kind != Expr::Kind::MemberAddr || a.a == nullptr || a.a->kind != Expr::Kind::Local ||
            a.a->var == nullptr || !pointer_var_unmarked(*a.a->var))
        {
            return false;
        }
        const Type& vt {a.a->var->type};
        if (!vt.is_ptr() || vt.pointee == nullptr || !vt.pointee->is_struct() || vt.pointee->struct_type == nullptr ||
            a.index < 0 || static_cast<size_t>(a.index) >= vt.pointee->struct_type->members.size())
        {
            return false;
        }
        const StructMember& m {vt.pointee->struct_type->members[static_cast<size_t>(a.index)]};
        return m.type.is_ptr() && !m.owning && !m.ref_to_uninit;
    }

    // Record 0076 item 17: `&x` as an argument, `x` a pointer local that is a cell and carries no marker (positive identification: an `AddrOf` of a variable that is no parameter's copy, ghost, `owning`,
    // marked or compound literal)
    static bool local_address(const Expr& a)
    {
        if (a.kind != Expr::Kind::AddrOf || a.var == nullptr)
        {
            return false;
        }
        const Var& v {*a.var};
        return v.address_taken && v.type.is_ptr() && !v.is_param_copy && !v.ghost && !v.owning && !v.ref_to_uninit &&
               !v.compound_literal && !v.zero_filled;
    }

    // Record 0076 item 17: the address of a local that is such an argument is taken only as such an argument, over the whole body, annotations included
    void address_argument_rules()
    {
        std::set<const Var*> passed;
        for (const Expr* a : address_arguments_)
        {
            passed.insert(a->var);
        }
        for (const Expr* e : addresses_seen_)
        {
            if (passed.count(e->var) != 0U && address_arguments_.count(e) == 0U)
            {
                err(e->loc,
                    "the address of the local '" + e->var->name +
                        "', which is the argument for a parameter whose contract holds an instance over its place, is taken for something else (record 0076 item 17)");
            }
        }
    }

    // Record 0076 items 13 to 15: whether the contract of `f` holds an instance over the place of its parameter `k`
    static bool holds_place_parameter(const Function& f, int k)
    {
        for (const InstanceSite& site : contract_instances(f))
        {
            if (site.instance->a != nullptr && place_param(*site.instance->a) == k)
            {
                return true;
            }
        }
        return false;
    }

    // Record 0076 item 22: whether the `requires` (or the `ensures`) of `f` holds an instance of `pred` over the bare parameter or result `root`
    static bool holds_plain_instance(const Function& f, bool in_ensures, const Expr& root, const Function* pred)
    {
        for (const InstanceSite& site : contract_instances(f))
        {
            const Expr* a {site.instance->a};
            if (site.in_ensures == in_ensures && site.instance->callee == pred && a != nullptr &&
                a->kind == root.kind &&
                (root.kind == Expr::Kind::Result || (root.kind == Expr::Kind::Formal && a->index == root.index)))
            {
                return true;
            }
        }
        return false;
    }

    // Record 0076 item 13: whether the `requires` (or the `ensures`) of `f` holds an instance over a place
    static bool holds_any_place_instance(const Function& f, bool in_ensures)
    {
        for (const InstanceSite& site : contract_instances(f))
        {
            if (site.in_ensures == in_ensures && site.instance->a != nullptr && place_param(*site.instance->a) >= 0)
            {
                return true;
            }
        }
        return false;
    }

    // Record 0076 item 23 (B2): the parameter `k` when `a` is `*n` as a body reads it and the `requires` of this function holds an instance of `pred` over `*n`, else -1
    int loop_place_of(const Function& pred, const Expr& a) const
    {
        const int k {fn_ != nullptr && !pred.list_predicate ? loop_place_param(*fn_, a) : -1};
        return k >= 0 && holds_place_instance(*fn_, false, k, &pred) ? k : -1;
    }
    // Whether the `Instance` node `e` of the current loop's invariants stands over a place `*n` that the loop carries
    bool loop_carries_place(const Expr& e) const
    {
        if (inv_loop_ == nullptr || fn_ == nullptr)
        {
            return false;
        }
        const LoopByRef by_ref {predicate_loop_by_ref(*fn_, *inv_loop_)};
        return std::any_of(by_ref.cells.begin(), by_ref.cells.end(),
                           [&](const LoopRefCell& c)
                           {
                               return c.param >= 0 && c.instance == &e;
                           });
    }
    // Whether an instance of `pred` over `*n` (the parameter `k`) stands in the current loop's invariants before `at`
    bool loop_holds_place(int k, const Function* pred, const Expr& at) const
    {
        if (inv_loop_ == nullptr || fn_ == nullptr)
        {
            return false;
        }
        for (const LoopInstance& li : loop_instances(*inv_loop_))
        {
            if (li.instance->callee == pred && li.instance->a != nullptr &&
                loop_place_param(*fn_, *li.instance->a) == k && instance_before(*inv_loop_, li.instance, &at))
            {
                return true;
            }
        }
        return false;
    }

    // Record 0076 item 13: whether the `requires` (or the `ensures`) of `f` holds an instance of `pred` over the place of its parameter `k`
    static bool holds_place_instance(const Function& f, bool in_ensures, int k, const Function* pred)
    {
        for (const InstanceSite& site : contract_instances(f))
        {
            if (site.in_ensures == in_ensures && site.instance->callee == pred && site.instance->a != nullptr &&
                place_param(*site.instance->a) == k)
            {
                return true;
            }
        }
        return false;
    }

    // The predicate of the instance of the getter `g`'s `requires` over its parameter `j`, or null
    static const Function* getter_predicate_of(const Function& g, int j)
    {
        const Expr* inst {getter_instance_of(g, j)};
        return inst != nullptr ? inst->callee : nullptr;
    }

    // What a contract that holds an instance may hold (record 0069 item 4): every atom an instance (so none beside it), a pointer the argument of at most one instance per clause list, no
    // marker or `owning` on the parameters, the result or the function
    // Record 0071 item 4 (step A3 backstop): the reader closes every list leaf a plain block site covers with the list instance over it, in the same clause list; a site whose pointee holds a list
    // leaf and no such instance would hand the callee, or promise the caller, a block whose list nobody owns (a silent weakening), so it is refused here.  The refusal is user-reachable (a clause
    // the reader's own rules let through, such as audit A's m1.c, gets this diagnostic as `unsupported_expression`, exit 2), so its text is a user's (audit A, N5).  Only a function with a statement
    // body: a trusted view (`malloc`, `free`) keeps its guarded site and its list is the caller's
    void list_site_rules(const Function& f)
    {
        if (!f.verified())
        {
            return;
        }
        for (const AtomSite& b : contract_block_atoms(f))
        {
            if (!b.guards.empty() || b.atom == nullptr || b.atom->atom != AtomKind::OwnsBlock || b.atom->a == nullptr ||
                (b.atom->a->kind != Expr::Kind::Formal && (b.atom->a->kind != Expr::Kind::Result || !b.in_ensures)))
            {
                continue;
            }
            const Type& pt {b.atom->a->type};
            if (!pt.is_ptr() || pt.pointee == nullptr || !pt.pointee->is_struct() || pt.pointee->struct_type == nullptr)
            {
                continue;
            }
            const StructType& st {*pt.pointee->struct_type};
            for (size_t m {0U}; m < st.members.size(); ++m)
            {
                const StructMember& mem {st.members[m]};
                if (is_node_payload(st, mem))
                {
                    // record 0073 item 4 (Part P, M8; the reader refuses it first): a node with a payload is handed over folded, never under `cerastes_owns_block(p)` of the node itself
                    err(b.atom->loc,
                        "a block site in the contract of '" + f.c_name + "' covers the payload '" + mem.name +
                            "' of a node (record 0073 item 4: M8; hand the node over folded, as an instance)");
                    continue;
                }
                if (!mem.owning || !mem.type.is_ptr() || mem.type.pointee == nullptr ||
                    !mem.type.pointee->is_struct() || mem.type.pointee->struct_type == nullptr ||
                    !is_node(*mem.type.pointee->struct_type))
                {
                    continue;
                }
                bool closed {false};
                for (const InstanceSite& site : contract_instances(f))
                {
                    const Expr* root {list_leaf_root(*site.instance)};
                    closed = closed ||
                             (root != nullptr && site.in_ensures == b.in_ensures && root->kind == b.atom->a->kind &&
                              (root->kind == Expr::Kind::Result || root->index == b.atom->a->index) &&
                              static_cast<size_t>(site.instance->a->a->index) == m);
                }
                if (!closed)
                {
                    err(b.atom->loc,
                        "a block site in the contract of '" + f.c_name + "' covers the list leaf '" + mem.name +
                            "' and its clause list has no list instance over it (record 0071 item 4: the closure of a list leaf is its instance)");
                }
            }
        }
    }

    void instance_rules(const Function& f)
    {
        if (f.predicate)
        {
            // trap 11 (record 0070 item 2): the same-pointer rules below are the contract's; a predicate's contract holds no instance (`predicate_rules`: its one clause is the block atom) and its body's
            // pointers are `p` and `p->m` of ONE object `p` points to, which are one block only in a state that no fold can reach (the body would hold the block twice: infeasible, so the fold fails).
            // The body's own rules are `predicate_body_rules` and `predicate_cycle_rule`.
            return;
        }
        if (!holds_instance(f))
        {
            return;
        }
        if (!f.verified() && !is_getter(f))
        {
            return; // `instance_node` refuses each instance of a function with no statement body or a `pure` function that is no getter
        }
        if (is_getter(f))
        {
            for (const InstanceSite& site : contract_instances(f))
            {
                if (site.in_ensures)
                {
                    err(site.instance->loc,
                        "an instance in the `ensures` of the getter '" + f.c_name +
                            "' (record 0070 item 8: a getter's `ensures` states comparisons of the result and constants)");
                }
            }
        }
        // record 0071 item 4 (step A3): a LIST instance stands beside the plain block sites of its clause list; a user's instance stands beside no atom, and a permission atom stands beside none
        bool only_list {true};
        for (const InstanceSite& site : contract_instances(f))
        {
            only_list = only_list && site.instance->callee != nullptr && is_list_predicate(*site.instance->callee);
        }
        // record 0076 items 13 and 14: the one atom that may stand beside an instance is the unguarded `owns(*n)` of an instance's place `*n`: before that instance in
        // its own clause list, or in the other list when that list holds no instance at all (two lists are two states)
        bool has_instance[2] {false, false};
        for (const InstanceSite& site : contract_instances(f))
        {
            has_instance[site.in_ensures ? 1U : 0U] = true;
        }
        const auto owns_place = [](const AtomSite& s, const InstanceSite& site) -> bool
        {
            return site.instance->a != nullptr && site.instance->callee != nullptr &&
                   !site.instance->callee->list_predicate && s.atom != nullptr && s.atom->atom == AtomKind::Owns &&
                   s.atom->a != nullptr && s.atom->a->kind == Expr::Kind::Formal && s.guards.empty() &&
                   s.path.empty() && s.via.empty() && s.atom->a->index == place_param(*site.instance->a);
        };
        const auto licenses = [&](const AtomSite& s, const InstanceSite& site) -> bool
        {
            if (site.in_ensures != s.in_ensures || !owns_place(s, site))
            {
                return false;
            }
            const std::vector<Clause>& clauses {s.in_ensures ? f.ensures_ : f.requires_};
            return s.clause < site.clause ||
                   (s.clause == site.clause &&
                    met_before(clauses[static_cast<size_t>(s.clause)].expr, s.atom, site.instance));
        };
        const auto licenses_alone = [&](const AtomSite& s, const InstanceSite& site) -> bool
        {
            return site.in_ensures != s.in_ensures && !has_instance[s.in_ensures ? 1U : 0U] && owns_place(s, site);
        };
        size_t alone[2] {0U, 0U};
        for (const AtomSite& s : contract_atoms(f))
        {
            bool licensed {false};
            bool other_list {false};
            for (const InstanceSite& site : contract_instances(f))
            {
                licensed = licensed || licenses(s, site);
                other_list = other_list || licenses_alone(s, site);
            }
            if (!licensed && !other_list)
            {
                err(s.atom->loc, "an atom beside an instance in the contract of '" + f.c_name +
                                     "' (record 0069 item 4: M8; the liveness cell would be held twice)");
            }
            else if (other_list && ++alone[s.in_ensures ? 1U : 0U] > 1U)
            {
                err(s.atom->loc,
                    "an atom beside an instance: a second `owns` of the place of the instance in the contract of '" +
                        f.c_name + "' (record 0076 item 14)");
            }
        }
        // record 0076 items 13 and 22: each instance over a place has that atom before it; a clause list with such an instance holds at most one more instance, of the same user predicate, and two places
        // are those of two parameters
        const auto is_place = [](const InstanceSite& s)
        {
            return s.instance->a != nullptr && place_param(*s.instance->a) >= 0 && s.instance->callee != nullptr &&
                   !s.instance->callee->list_predicate;
        };
        for (const bool in_ensures : {false, true})
        {
            std::vector<InstanceSite> in_list;
            std::vector<InstanceSite> places;
            for (const InstanceSite& site : contract_instances(f))
            {
                if (site.in_ensures != in_ensures)
                {
                    continue;
                }
                in_list.push_back(site);
                if (is_place(site))
                {
                    places.push_back(site);
                    size_t held {0U};
                    for (const AtomSite& s : contract_atoms(f))
                    {
                        held += licenses(s, site) ? 1U : 0U;
                    }
                    if (held > 1U)
                    {
                        err(site.instance->loc,
                            "an atom beside an instance: a second `owns` of the place of the instance in the contract of '" +
                                f.c_name + "' (record 0076 item 14)");
                    }
                    if (held == 0U)
                    {
                        err(site.instance->loc,
                            "an instance over the place of a parameter without an unguarded `owns` of that place before it in the same clause list of '" +
                                f.c_name + "' (record 0076 item 13)");
                    }
                }
            }
            if (places.empty())
            {
                continue;
            }
            const bool pair_ok {in_list.size() == 1U ||
                                (in_list.size() == 2U &&
                                 in_list.front().instance->callee == in_list.back().instance->callee &&
                                 (places.size() == 1U || place_param(*places.front().instance->a) !=
                                                             place_param(*places.back().instance->a)))};
            if (!pair_ok)
            {
                err(places.front().instance->loc,
                    "instances beside an instance over a place in one clause list of '" + f.c_name +
                        "' that are not one more of its predicate over another place or pointer (record 0076 items 13 and 22: M8)");
            }
        }
        // record 0076 items 13 and 22: the two lists name the same places.  Where one holds an instance over a place, the other holds the instances over the same places (parameter and predicate) or no
        // instance at all (and then the lone `owns(*n)` or no atom, which the atoms' rule above reads); an instance over no place beside a place is free
        {
            std::set<std::pair<int, const Function*>> places[2];
            bool holds[2] {false, false};
            SrcLoc at[2];
            for (const InstanceSite& site : contract_instances(f))
            {
                const size_t list {site.in_ensures ? 1U : 0U};
                holds[list] = true;
                if (!at[list].known() || is_place(site))
                {
                    at[list] = site.instance->loc;
                }
                if (is_place(site))
                {
                    places[list].insert({place_param(*site.instance->a), site.instance->callee});
                }
            }
            if (holds[0] && holds[1] && places[0] != places[1])
            {
                err(at[1], "instances in the two clause lists of '" + f.c_name +
                               "' that do not name one place (record 0076 item 13: the two lists name one place, M8)");
            }
        }
        for (const AtomSite& s : contract_block_atoms(f))
        {
            const bool plain {
                only_list && s.guards.empty() && s.atom != nullptr && s.atom->atom == AtomKind::OwnsBlock &&
                s.atom->a != nullptr &&
                (s.atom->a->kind == Expr::Kind::Formal || (s.in_ensures && s.atom->a->kind == Expr::Kind::Result))};
            if (!plain)
            {
                err(s.atom->loc,
                    "a block atom beside an instance in the contract of '" + f.c_name +
                        "' (record 0069 item 4: M8; the liveness cell would be held twice; record 0071 item 4: a list instance stands beside an unguarded plain block site over a parameter or the result only)");
            }
        }
        for (size_t k {0U}; k < f.params.size(); ++k)
        {
            if (f.params[k].init != InitMarker::None || f.params[k].not_invalidating || f.params[k].is_restrict)
            {
                err(f.params[k].loc,
                    "parameter " + std::to_string(k + 1U) + " of '" + f.c_name +
                        "' is marked or `restrict` and the contract holds an instance (record 0069 item 4: M8)");
            }
        }
        if (f.result_init != InitMarker::None)
        {
            err(f.loc, "the result of '" + f.c_name +
                           "' is marked and the contract holds an instance (record 0069 item 4: M8)");
        }
        std::set<std::pair<int, int>> seen_requires;
        std::set<std::pair<int, int>> seen_ensures;
        for (const InstanceSite& site : contract_instances(f))
        {
            const Expr& i {*site.instance};
            if (i.a == nullptr)
            {
                continue;
            }
            if (const Expr* root {list_leaf_root(i)}; root != nullptr)
            {
                // record 0071 item 4 (trap 3): a loaded leaf is keyed by its root and member path, never by `index` alone; its source is an unguarded plain block site over the same root in the same list
                const int rkey {root->kind == Expr::Kind::Result ? -1 : root->index};
                if (!(site.in_ensures ? seen_ensures : seen_requires).insert({rkey, i.a->a->index}).second)
                {
                    err(i.loc, "a list leaf that is the argument of two instances in one clause list of '" + f.c_name +
                                   "' (record 0071 item 4: the liveness cell would be held twice)");
                }
                bool sourced {false};
                for (const AtomSite& b : contract_block_atoms(f))
                {
                    sourced = sourced || (b.in_ensures == site.in_ensures && b.guards.empty() &&
                                          b.atom->atom == AtomKind::OwnsBlock && b.atom->a != nullptr &&
                                          b.atom->a->kind == root->kind &&
                                          (root->kind == Expr::Kind::Result || b.atom->a->index == root->index));
                }
                if (!sourced)
                {
                    err(i.loc,
                        "a list instance over a leaf of a pointer that has no unguarded plain block site in the same clause list of '" +
                            f.c_name + "' (record 0071 item 4)");
                }
                continue;
            }
            if (place_param(*i.a) >= 0 && i.callee != nullptr && !i.callee->list_predicate)
            {
                // record 0076 item 13: a place has no key among the parameters' (two places in one list are those of two parameters: checked above)
                continue;
            }
            if (i.a->kind != Expr::Kind::Result && i.a->kind != Expr::Kind::Formal)
            {
                // record 0071 trap 3 (step A1): the key is the parameter's index or -1 for the result; any other argument would collide with parameter 0's (a loaded pointer is keyed by its root and member path: step A3)
                err(i.loc,
                    "an instance in the contract of '" + f.c_name +
                        "' whose argument is neither a parameter, nor the result, nor a list instance's loaded owning leaf (record 0071 trap 3: keyed by kind; the rule of any other loaded pointer is M8)");
                continue;
            }
            const std::pair<int, int> key {i.a->kind == Expr::Kind::Result ? -1 : i.a->index, -1};
            if (!(site.in_ensures ? seen_ensures : seen_requires).insert(key).second)
            {
                err(i.loc, "a pointer that is the argument of two instances in one clause list of '" + f.c_name +
                               "' (record 0069 item 4: the liveness cell would be held twice)");
            }
        }
    }

    // ---- members that are `const` (record 0078 item 10) ------------------------------------------------------------

    // The structures that `st` is, or holds by value
    static void held_structs(const StructType& st, std::set<const StructType*>& out)
    {
        if (!out.insert(&st).second)
        {
            return;
        }
        for (const StructMember& m : st.members)
        {
            if (const StructType* s {held_struct(m.type)}; s != nullptr)
            {
                held_structs(*s, out);
            }
        }
    }

    // Whether the address `a` goes through a `const` member of a structure and through a structure of `held`
    static bool const_address(const Expr* a, const std::set<const StructType*>& held, bool is_const = false,
                              bool in_held = false, int depth = 0)
    {
        if (a == nullptr || depth > 256)
        {
            return is_const && in_held;
        }
        if (a->kind == Expr::Kind::MemberAddr && a->a != nullptr && a->a->type.is_ptr() &&
            a->a->type.pointee != nullptr && a->a->type.pointee->is_struct() &&
            a->a->type.pointee->struct_type != nullptr)
        {
            const StructType& s {*a->a->type.pointee->struct_type};
            if (a->index >= 0 && static_cast<size_t>(a->index) < s.members.size())
            {
                is_const = is_const || s.members[static_cast<size_t>(a->index)].is_const;
                in_held = in_held || held.count(&s) != 0U;
            }
            return const_address(a->a, held, is_const, in_held, depth + 1);
        }
        if (a->kind == Expr::Kind::ElemAddr || a->kind == Expr::Kind::ReportAt)
        {
            return const_address(a->a, held, is_const, in_held, depth + 1);
        }
        if (a->kind == Expr::Kind::Cond)
        {
            return const_address(a->b, held, is_const, in_held, depth + 1) ||
                   const_address(a->c, held, is_const, in_held, depth + 1);
        }
        return is_const && in_held;
    }

    // A conversion under which two equal results are two equal values, whatever the operand is and with no `conversion` row to lean on: an integer conversion whose
    // target holds every value of its operand's REPRESENTATION (an enumeration counts by it, never by its value range) and for which the lowering writes no row.
    // Positive identification: a conversion that loses a bit is none, so `(unsigned char)L == (unsigned char)cerastes_old(L)` is a read like any other
    static bool whole_conversion(const Expr& e)
    {
        if (e.kind != Expr::Kind::Convert || e.a == nullptr || !e.type.is_int() || !e.a->type.is_int() ||
            e.type.int_type->is_fn || e.a->type.int_type->is_fn)
        {
            return false;
        }
        IntType to {*e.type.int_type};
        IntType from {*e.a->type.int_type};
        to.is_enum = false;
        from.is_enum = false;
        // the second: no row into an enumeration either (`lower.cpp`, `convert`)
        return dec::value_preserving(to, from) && dec::value_preserving(*e.type.int_type, *e.a->type.int_type);
    }

    // The read `L` of `L == cerastes_old(L)` (either side first; the same conversions on both), else null.  Passed on both sides, and nothing else: a conversion that
    // keeps the whole value, a `bool` as 0 or 1, and `ReportAt`.  Never `ToBool`: `(bool)L == (bool)cerastes_old(L)` keeps the truth value alone
    static const Expr* kept_read(const Expr& e)
    {
        const Expr* x {e.a};
        const Expr* y {e.b};
        while (x != nullptr && y != nullptr && x->kind == y->kind && x->type == y->type &&
               (whole_conversion(*x) || x->kind == Expr::Kind::BoolToInt || x->kind == Expr::Kind::ReportAt))
        {
            x = x->a;
            y = y->a;
        }
        if (x == nullptr || y == nullptr)
        {
            return nullptr;
        }
        if (y->kind == Expr::Kind::Old && x->kind == Expr::Kind::Deref && FnRules::same_clause_expr(x, y->a))
        {
            return x;
        }
        if (x->kind == Expr::Kind::Old && y->kind == Expr::Kind::Deref && FnRules::same_clause_expr(x->a, y))
        {
            return y;
        }
        return nullptr;
    }

    // The first read in `e` of a value of a `const` leaf of a structure of `held` that does not stand in `L == cerastes_old(L)`, else null.  The value under `old` is the entry's.  A `pure`
    // application and a quantifier are read through: their arguments and their bodies
    static const Expr* const_leaf_read(const Expr* e, const std::set<const StructType*>& held,
                                       std::set<const Function*>& callees, std::set<const Expr*>& seen)
    {
        if (e == nullptr || e->kind == Expr::Kind::Old || !seen.insert(e).second)
        {
            return nullptr;
        }
        if (e->kind == Expr::Kind::Binary && e->bop == BinaryOp::Eq)
        {
            if (const Expr* kept {kept_read(*e)}; kept != nullptr)
            {
                // the value compared is kept; what the address itself reads (a load, an index) is a read like any other
                return const_leaf_read(kept->a, held, callees, seen);
            }
        }
        if (e->kind == Expr::Kind::Deref &&
            (const_address(e->a, held) || (e->type.is_struct() && e->type.struct_type != nullptr &&
                                           held.count(e->type.struct_type) != 0U && has_const_leaf(e->type))))
        {
            return e;
        }
        if (e->kind == Expr::Kind::Apply || e->kind == Expr::Kind::Forall)
        {
            for (const Expr* x : e->args)
            {
                if (const_address(x, held))
                {
                    return e;
                }
            }
            if (e->kind == Expr::Kind::Apply && e->callee != nullptr && callees.insert(e->callee).second)
            {
                std::set<const Expr*> body_seen;
                if (const_leaf_read(e->callee->pure_body, held, callees, body_seen) != nullptr)
                {
                    return e;
                }
            }
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (const Expr* r {const_leaf_read(x, held, callees, seen)}; r != nullptr)
            {
                return r;
            }
        }
        for (const Expr* x : e->args)
        {
            if (const Expr* r {const_leaf_read(x, held, callees, seen)}; r != nullptr)
            {
                return r;
            }
        }
        for (const StrArg& s : e->str_args)
        {
            if (const Expr* r {const_leaf_read(s.root, held, callees, seen)}; r != nullptr)
            {
                return r;
            }
        }
        return nullptr;
    }

    // Record 0078 item 10, "A contract that nothing checks" (question 1547): a trusted contract's `ensures` reads a `const` leaf that its `requires` holds by a whole-object `owns` only as
    // `L == cerastes_old(L)`.  The encoder refuses first, `unsupported_annotation`
    void const_contract_rule(const Function& f)
    {
        if (f.body != nullptr || f.trusted_reason.empty() || f.pure || f.predicate || f.lemma)
        {
            return;
        }
        // record 0078 item 10 (question 1552): such a contract holds no `owns` over a `const` member of an element of an array of structures, since no `ensures` can say of every element
        // that it kept its value.  The encoder refuses first, `unsupported_annotation`
        bool element_refused {false};
        for (const AtomSite& s : contract_atoms(f))
        {
            if (!s.in_ensures && owns_const_element(*s.atom))
            {
                err(s.atom->loc,
                    "internal: the `requires` of '" + f.c_name +
                        "', a function without a body, holds `owns` over a `const` member of an element of an array of structures (record 0078 item 10)");
                element_refused = true;
            }
        }
        if (element_refused)
        {
            return;
        }
        const_restated_rule(f);
        std::set<const StructType*> held;
        for (const AtomSite& s : contract_atoms(f))
        {
            const Expr* a {s.atom->a};
            if (!s.in_ensures && s.atom->atom == AtomKind::Owns && a != nullptr && a->type.is_ptr() &&
                a->type.pointee != nullptr && a->type.pointee->is_struct() && a->type.pointee->struct_type != nullptr &&
                has_const_leaf(*a->type.pointee))
            {
                held_structs(*a->type.pointee->struct_type, held);
            }
        }
        if (held.empty())
        {
            return;
        }
        for (const Clause& c : f.ensures_)
        {
            std::set<const Function*> callees;
            std::set<const Expr*> seen;
            if (const Expr* r {const_leaf_read(c.expr, held, callees, seen)}; r != nullptr)
            {
                err(r->loc.known() ? r->loc : c.loc,
                    "internal: the `ensures` of '" + f.c_name +
                        "', a function without a body, reads a `const` member that an `owns` of its `requires` holds, other than as `L == cerastes_old(L)` (record 0078 item 10)");
            }
        }
    }

    // ---- a contract that nothing checks gives every `const` leaf back unchanged (record 0078 item 10; question 1549) ----

    // `e` without the conversions between a comparison and a condition
    static const Expr* bare_claim(const Expr* e)
    {
        while (e != nullptr &&
               (e->kind == Expr::Kind::ToBool || e->kind == Expr::Kind::BoolToInt || e->kind == Expr::Kind::ReportAt))
        {
            e = e->a;
        }
        return e;
    }

    struct Claim
    {
        const Expr* e {nullptr};
        std::vector<AtomGuard> guards;
    };

    // The conjuncts of a clause, each with the conditions of the `||` and `?:` around it (as `contract_atoms` reads an atom's)
    static void claims_of(const Expr* e, std::vector<AtomGuard>& guards, std::vector<Claim>& out)
    {
        e = bare_claim(e);
        if (e == nullptr)
        {
            return;
        }
        if (e->kind == Expr::Kind::Binary && e->bop == BinaryOp::LAnd)
        {
            claims_of(e->a, guards, out);
            claims_of(e->b, guards, out);
        }
        else if (e->kind == Expr::Kind::Binary && e->bop == BinaryOp::LOr)
        {
            guards.push_back(AtomGuard {e->a, false});
            claims_of(e->b, guards, out);
            guards.pop_back();
        }
        else if (e->kind == Expr::Kind::Cond)
        {
            guards.push_back(AtomGuard {e->a, true});
            claims_of(e->b, guards, out);
            guards.back().holds = false;
            claims_of(e->c, guards, out);
            guards.pop_back();
        }
        else
        {
            out.push_back(Claim {e, guards});
        }
    }

    // Whether what stands under `inner` holds wherever what stands under `outer` does; a condition that reads memory is none (it is read in another state)
    static bool guards_within(const std::vector<AtomGuard>& inner, const std::vector<AtomGuard>& outer)
    {
        return std::all_of(inner.begin(), inner.end(),
                           [&](const AtomGuard& g)
                           {
                               return g.cond != nullptr && !reads_heap(*g.cond) &&
                                      std::any_of(outer.begin(), outer.end(),
                                                  [&](const AtomGuard& h)
                                                  {
                                                      return g.holds == h.holds &&
                                                             FnRules::same_clause_expr(bare_claim(g.cond),
                                                                                       bare_claim(h.cond));
                                                  });
                           });
    }

    // Whether `e` is `L == cerastes_old(L)` for the leaf at the member path `path` of the object at `base`, a place that no store to memory moves
    static bool restates_leaf(const Expr& e, const Expr* base, const std::vector<int>& path)
    {
        if (e.kind != Expr::Kind::Binary || e.bop != BinaryOp::Eq)
        {
            return false;
        }
        const Expr* l {kept_read(e)};
        if (l == nullptr || l->kind != Expr::Kind::Deref)
        {
            return false;
        }
        const Expr* at {l->a};
        for (auto k {path.rbegin()}; k != path.rend(); ++k)
        {
            if (at == nullptr || at->kind != Expr::Kind::MemberAddr || at->index != *k)
            {
                return false;
            }
            at = at->a;
        }
        if (!FnRules::same_clause_expr(at, base))
        {
            return false;
        }
        while (at != nullptr && (at->kind == Expr::Kind::MemberAddr ||
                                 (at->kind == Expr::Kind::ElemAddr && at->b != nullptr && !reads_heap(*at->b))))
        {
            at = at->a;
        }
        return at != nullptr && (at->kind == Expr::Kind::Formal || at->kind == Expr::Kind::GlobalAddr);
    }

    // Every whole-object `owns` of the `requires` over a structure with a `const` leaf: the `ensures` holds `owns` of the same term and says of each such leaf that it
    // kept its value, under no condition that the `requires` atom does not stand under.  A `const` array member is never restated.  The encoder refuses first,
    // `unsupported_annotation`
    void const_restated_rule(const Function& f)
    {
        const std::vector<AtomSite> sites {contract_atoms(f)};
        std::vector<Claim> said;
        std::vector<AtomGuard> guards;
        for (const Clause& c : f.ensures_)
        {
            claims_of(c.expr, guards, said);
        }
        for (const AtomSite& s : sites)
        {
            const Expr* a {s.atom->a};
            if (s.in_ensures || s.atom->atom != AtomKind::Owns || a == nullptr || !a->type.is_ptr() ||
                a->type.pointee == nullptr || !a->type.pointee->is_struct() ||
                a->type.pointee->struct_type == nullptr || !has_const_leaf(*a->type.pointee))
            {
                continue;
            }
            const std::string who {"'" + f.c_name + "', a function without a body, "};
            const bool given {std::any_of(sites.begin(), sites.end(),
                                          [&](const AtomSite& t)
                                          {
                                              return t.in_ensures && t.atom->atom == AtomKind::Owns &&
                                                     FnRules::same_clause_expr(t.atom->a, a) &&
                                                     guards_within(t.guards, s.guards);
                                          })};
            if (!given)
            {
                err(s.atom->loc,
                    "internal: the contract of " + who +
                        "does not give back an object with a `const` member that it holds by `owns` (record 0078 item 10)");
                continue;
            }
            for (const LeafPath& leaf : object_leaf_paths(*a->type.pointee))
            {
                if (leaf.is_const && (leaf.indexes() != 0U || !std::any_of(said.begin(), said.end(),
                                                                           [&](const Claim& c)
                                                                           {
                                                                               return restates_leaf(*c.e, a,
                                                                                                    leaf.members()) &&
                                                                                      guards_within(c.guards, s.guards);
                                                                           })))
                {
                    err(s.atom->loc,
                        "internal: the `ensures` of " + who +
                            "does not say that a `const` member it holds by `owns` kept its value (record 0078 item 10)");
                    break;
                }
            }
        }
    }

    // Record 0078 item 10: a permission atom over elements, or over a type that holds an array of structures, with a `const` leaf.  Accepted: in a contract, where the elements
    // pass `const_element_supported` (a range atom, an element atom, the whole-array atom of a global, an `owns` or `reads` over a type that holds such an array).  Refused: a heap
    // block of more than one element or of a structure that holds such an array (no such block is built for any element type: question 1560), and in a loop clause every one of
    // these atoms
    void const_atom_rule(const AtomSite& s, bool in_loop)
    {
        const Expr* a {s.atom->a};
        if (a == nullptr || !a->type.is_ptr() || a->type.pointee == nullptr)
        {
            return;
        }
        const Type& pointee {*a->type.pointee};
        const std::string item {" (record 0078 item 10)"};
        if (is_range_atom(s.atom->atom) && has_const_leaf(pointee))
        {
            // the pointee of a global's whole-array atom is the array's type; of every other range atom, the element
            const bool accepted {global_array_base(a) ? const_element_arrays_accepted(pointee, false)
                                                      : const_element_supported(pointee)};
            if (in_loop || !accepted)
            {
                err(s.atom->loc, "internal: a range permission atom over elements with a `const` member" + item);
            }
        }
        else if (s.atom->atom == AtomKind::OwnsBlock && s.atom->b != nullptr && has_const_leaf(pointee))
        {
            err(s.atom->loc, "internal: a heap block of more than one element with a `const` member" + item);
        }
        else if (s.atom->atom != AtomKind::Live && has_const_element_array(pointee, false))
        {
            if (in_loop || s.atom->atom == AtomKind::OwnsBlock || !const_element_arrays_accepted(pointee, false))
            {
                err(s.atom->loc,
                    "internal: a permission atom over an array of structures with a `const` member" + item);
            }
        }
    }

    // Record 0078 item 10 (question 1552): whether `atom` is an `owns` over a `const` leaf of an element of an array of structures, decided by the pointee's type and not by the
    // spelling: an `OwnsRange` atom (a range, an element, a global's whole array) whose element has a `const` leaf, or an `Owns` atom whose pointee is an array of such elements or
    // a structure that holds one.  `owns(*p)` over one structure with a `const` scalar member is none
    static bool owns_const_element(const Expr& atom)
    {
        const Expr* a {atom.a};
        if (a == nullptr || !a->type.is_ptr() || a->type.pointee == nullptr)
        {
            return false;
        }
        const Type& pointee {*a->type.pointee};
        return (atom.atom == AtomKind::OwnsRange && has_const_leaf(pointee)) ||
               (atom.atom == AtomKind::Owns && has_const_element_array(pointee, false));
    }

    void const_member_function_rules(const Function& f)
    {
        const std::string item {" (record 0078 item 10)"};
        for (const auto& local : f.locals())
        {
            const Var& v {*local};
            const_object_rules(v.type, v.loc, "'" + v.name + "'");
            if (v.ref_to_uninit && v.type.is_ptr() && v.type.pointee != nullptr && has_const_leaf(*v.type.pointee))
            {
                err(v.loc,
                    "internal: '" + v.name + "' is `ref_to_uninit` and points to a type with a `const` member" + item);
            }
        }
        // a marker says that the object may hold no value, which no body can keep over a `const` leaf; a heap view and a library routine (`vlibc_routine`) are the program's own allocator's
        if (!f.vlibc_routine && !f.deallocates)
        {
            for (const Param& p : f.params)
            {
                if (p.init != InitMarker::None && p.type.is_ptr() && p.type.pointee != nullptr &&
                    has_const_leaf(*p.type.pointee))
                {
                    err(p.loc, "internal: a marked parameter of '" + f.c_name +
                                   "' points to a type with a `const` member" + item);
                }
            }
            if (f.result_init != InitMarker::None && f.ret.is_ptr() && f.ret.pointee != nullptr &&
                has_const_leaf(*f.ret.pointee))
            {
                err(f.loc,
                    "internal: the marked result of '" + f.c_name + "' points to a type with a `const` member" + item);
            }
        }
        for (const AtomSite& s : contract_atoms(f))
        {
            const_atom_rule(s, false);
        }
        for (const AtomSite& s : contract_block_atoms(f))
        {
            const_atom_rule(s, false);
        }
        std::vector<FreezePlace> all;
        freeze_places(f.body, nullptr, 0U, all);
        for (const FreezePlace& p : all)
        {
            if (p.stmt->kind != Stmt::Kind::While)
            {
                continue;
            }
            for (const AtomSite& s : loop_atoms(*p.stmt))
            {
                const_atom_rule(s, true);
            }
            for (const AtomSite& s : loop_block_atoms(*p.stmt))
            {
                const_atom_rule(s, true);
            }
        }
        const_contract_rule(f);
    }

    // ---- frozen locals (record 0078 item 2) ------------------------------------------------------------------------

    struct FreezePlace
    {
        const Stmt* stmt {nullptr};
        // the Block `stmt` is a direct statement of, and its index there; null: it stands in no Block
        const Stmt* block {nullptr};
        size_t index {0U};
    };

    static bool frozen_scalar_type(const Type& t)
    {
        return t.is_bool() || t.is_int() || t.is_ptr();
    }

    // The shapes whose every cell the lowering gives up (record 0078 items 2 and 7): a scalar; a one-dimensional array of scalars, of rows of scalars or of element structures; a structure of scalar
    // members and of such arrays.  An element structure has scalar members and one-dimensional arrays of scalars without pointers to functions.  A structure with an `owning` or `ref_to_uninit`
    // member at any depth is none of them: its leaf has an owner's ghost or a marker's closure that no freeze rule covers (record 0078 item 3 keeps such a `const` structure refused).  Empty when `t`
    // is such a shape, else what the message says about it.  `members_only` (record 0078 item 10; Var::frozen_members): only the `const` leaves of a structure, or of an array of
    // structures, are given up.  In a structure only they are judged, a member array of structures by its elements' `const` leaves; in an array of structures every leaf of the element
    // is, `const` or not
    static std::string frozen_type_problem(const Type& t, bool members_only)
    {
        const std::string other {"has a type whose const share is not given up"};
        if (members_only && !t.is_struct() && !(t.is_array() && t.element != nullptr && t.element->is_struct()))
        {
            return other;
        }
        if (frozen_scalar_type(t))
        {
            return {};
        }
        if (t.is_array())
        {
            return t.element != nullptr && t.count != 0U ? frozen_element_problem(*t.element) : other;
        }
        if (!t.is_struct() || t.struct_type == nullptr)
        {
            return other;
        }
        for (const StructLeaf& leaf : struct_object_leaves(*t.struct_type))
        {
            // a member array of structures has one leaf, whose `is_const` names only the members down to the array: the elements' own are asked beside it
            if (members_only && !leaf.is_const && !(leaf.aggregate_element && has_const_leaf(leaf.element)))
            {
                continue;
            }
            if (leaf.owning || leaf.ref_to_uninit)
            {
                return other;
            }
            if (!leaf.array)
            {
                if (!frozen_scalar_type(leaf.type))
                {
                    return other;
                }
                continue;
            }
            // a matrix member of pointers to functions is an array member of them (record 0078 item 7)
            if (leaf.element.is_array() && leaf.element.element != nullptr && fn_int(*leaf.element.element))
            {
                return other;
            }
            if (std::string why {frozen_element_problem(leaf.element)}; !why.empty())
            {
                return why;
            }
        }
        return {};
    }

    // the element of a frozen array: a scalar, a row of scalars or an element structure
    static std::string frozen_element_problem(const Type& e)
    {
        const std::string other {"has a type whose const share is not given up"};
        const std::string deep {"is an array of three or more dimensions (record 0078 item 7: M8)"};
        if (frozen_scalar_type(e))
        {
            return {};
        }
        if (e.is_array())
        {
            if (e.element != nullptr && e.element->is_array())
            {
                return deep;
            }
            return e.element != nullptr && e.count != 0U && frozen_scalar_type(*e.element) ? std::string {} : other;
        }
        if (!e.is_struct() || e.struct_type == nullptr || struct_object_leaves(*e.struct_type).empty())
        {
            return other;
        }
        for (const StructLeaf& leaf : struct_object_leaves(*e.struct_type))
        {
            if (leaf.owning || leaf.ref_to_uninit)
            {
                return other;
            }
            if (!leaf.array)
            {
                if (!frozen_scalar_type(leaf.type))
                {
                    return other;
                }
                continue;
            }
            if (leaf.element.is_array())
            {
                return "is an array of structures with a matrix member (record 0078 item 7: M8)";
            }
            if (leaf.aggregate_element || !frozen_scalar_type(leaf.element) || fn_int(leaf.element))
            {
                return other;
            }
        }
        return {};
    }

    // Whether a node of `e` is `v` by name: a read, its address or a write of it.
    static bool names_var(const Expr* e, const Var* v, std::set<const Expr*>& seen)
    {
        if (e == nullptr || !seen.insert(e).second)
        {
            return false;
        }
        if (e->var == v || names_var(e->a, v, seen) || names_var(e->b, v, seen) || names_var(e->c, v, seen))
        {
            return true;
        }
        for (const Expr* x : e->args)
        {
            if (names_var(x, v, seen))
            {
                return true;
            }
        }
        for (const StrArg& s : e->str_args)
        {
            if (names_var(s.root, v, seen))
            {
                return true;
            }
        }
        return false;
    }

    static bool names_var(const Expr* e, const Var* v)
    {
        std::set<const Expr*> seen;
        return names_var(e, v, seen);
    }

    // Whether `s` is a Store, ArrayZero or ArrayCopy into the object `v` (member and element steps from `&v`) that names `v` nowhere else.
    static bool writes_into(const Stmt& s, const Var* v)
    {
        if (s.kind != Stmt::Kind::Store && s.kind != Stmt::Kind::ArrayZero && s.kind != Stmt::Kind::ArrayCopy)
        {
            return false;
        }
        const Expr* a {s.addr};
        while (a != nullptr && (a->kind == Expr::Kind::MemberAddr || a->kind == Expr::Kind::ElemAddr))
        {
            if (a->kind == Expr::Kind::ElemAddr && names_var(a->b, v))
            {
                return false;
            }
            a = a->a;
        }
        return a != nullptr && a->kind == Expr::Kind::AddrOf && a->var == v && !names_var(s.expr, v);
    }

    // The kinds a variable's initialization is made of; a jump, a label or any control flow is none of them.
    static bool initialization_kind(const Stmt& s)
    {
        return s.kind == Stmt::Kind::Decl || s.kind == Stmt::Kind::Assign || s.kind == Stmt::Kind::ExprStmt ||
               s.kind == Stmt::Kind::Store || s.kind == Stmt::Kind::ArrayZero || s.kind == Stmt::Kind::ArrayCopy ||
               (s.kind == Stmt::Kind::Unfold && s.inserted) || s.kind == Stmt::Kind::GiveBack;
    }

    static void freeze_places(const Stmt* s, const Stmt* block, size_t index, std::vector<FreezePlace>& out)
    {
        if (s == nullptr)
        {
            return;
        }
        out.push_back(FreezePlace {s, block, index});
        for (const Stmt* c : {s->then_body, s->else_body, s->body, s->step})
        {
            freeze_places(c, nullptr, 0U, out);
        }
        for (size_t k {0U}; k < s->stmts.size(); ++k)
        {
            freeze_places(s->stmts[k], s, k, out);
        }
    }

    // Default deny: each frozen local is a cell of a type whose every cell the lowering gives half of up, exactly one statement of its declaring Block ends its
    // initialization, nothing between the declaration and that statement names it but a write into it, and no case label of a switch stands behind its declaration.  A `goto`
    // past the declaration is goto_problems'.  A store through the variable's address after that statement is not refused here: a write through a cast pointer is that very
    // statement, and the lowering's write row reports it.
    void frozen_rules(const Function& f)
    {
        const std::string item {" (record 0078 item 2)"};
        for (size_t k {0U}; k < f.params.size(); ++k)
        {
            const Var& copy {*f.param_var(static_cast<int>(k))};
            if (f.params[k].frozen != copy.frozen || f.params[k].frozen_members != copy.frozen_members)
            {
                err(f.params[k].loc,
                    "internal: the parameter '" + copy.name + "' and its copy disagree on being frozen" + item);
            }
            else if (copy.frozen && f.body == nullptr)
            {
                err(f.params[k].loc,
                    "internal: a frozen parameter '" + copy.name + "' of a function without a body" + item);
            }
        }
        std::vector<FreezePlace> all;
        freeze_places(f.body, nullptr, 0U, all);
        std::set<const Var*> frozen;
        for (const auto& local : f.locals())
        {
            const Var& v {*local};
            if (v.frozen_members && !v.frozen)
            {
                err(v.loc,
                    "internal: '" + v.name + "' is frozen in its members without being frozen (record 0078 item 10)");
            }
            if (!v.frozen)
            {
                // record 0078 item 10, default deny: an object with a `const` leaf that a body holds is frozen, whole or in its members.  A function type's dispatcher is no program text (its body
                // only reads its copies to pass them on: dispatcher_body), so its copies stay whole
                if (has_const_leaf(v.type) && (v.compound_literal || v.ghost))
                {
                    err(v.loc,
                        "internal: '" + v.name +
                            "' is a hidden object or a ghost of a type with a `const` member (record 0078 item 10)");
                }
                else if (has_const_leaf(v.type) && f.body != nullptr && f.fn_dispatch == nullptr)
                {
                    err(v.loc, "internal: the local '" + v.name +
                                   "' has a `const` member and is not frozen (record 0078 item 10)");
                }
                continue;
            }
            frozen.insert(&v);
            if (v.frozen_members && (!(v.type.is_struct() || (v.type.is_array() && v.type.element != nullptr &&
                                                              v.type.element->is_struct())) ||
                                     !has_const_leaf(v.type)))
            {
                err(v.loc,
                    "internal: '" + v.name +
                        "' is frozen in its members and is no structure with a `const` member, nor an array of such structures (record 0078 item 10)");
            }
            else if (v.frozen_members && !const_element_arrays_accepted(v.type, false))
            {
                err(v.loc,
                    "internal: '" + v.name +
                        "' holds an array of structures with a `const` member of a form that is not built (record 0078 item 10)");
            }
            if (!v.address_taken)
            {
                err(v.loc, "internal: the frozen local '" + v.name + "' is no cell" + item);
            }
            // an `owning` pointer local is frozen like any pointer: the half it gives up is of its own cell, never of the block it owns
            if (v.ghost || v.compound_literal)
            {
                err(v.loc, "internal: the frozen local '" + v.name + "' is a ghost or a compound literal" + item);
            }
            if (const std::string why {frozen_type_problem(v.type, v.frozen_members)}; !why.empty())
            {
                err(v.loc, "internal: the frozen local '" + v.name + "' " + why + item);
            }
        }
        std::map<const Var*, FreezePlace> declared;
        std::map<const Var*, std::vector<FreezePlace>> freezes;
        for (const FreezePlace& p : all)
        {
            const Stmt& s {*p.stmt};
            if (s.freezes != nullptr)
            {
                freezes[s.freezes].push_back(p);
                if (frozen.count(s.freezes) == 0U || s.freezes->is_param_copy)
                {
                    err(s.loc, "internal: a statement freezes '" + s.freezes->name +
                                   "', which is no frozen local declared before it in the same block" + item);
                }
            }
            if (s.kind == Stmt::Kind::Decl && s.var != nullptr && frozen.count(s.var) != 0U && !s.var->is_param_copy)
            {
                declared.emplace(s.var, p);
            }
        }
        if (frozen.empty())
        {
            return;
        }
        // no write by name but the declaration itself
        for (const FreezePlace& p : all)
        {
            const Stmt& s {*p.stmt};
            const auto written = [&](const Var* v, const SrcLoc& at)
            {
                err(at, "internal: a write by name to the frozen local '" + v->name + "' outside its initialization" +
                            item);
            };
            if ((s.kind == Stmt::Kind::Assign || s.kind == Stmt::Kind::Decl) && s.var != nullptr &&
                frozen.count(s.var) != 0U)
            {
                const auto d {declared.find(s.var)};
                if (s.kind == Stmt::Kind::Assign || d == declared.end() || d->second.stmt != &s)
                {
                    written(s.var, s.loc);
                }
            }
            std::vector<const Expr*> todo {s.expr, s.addr};
            std::set<const Expr*> seen;
            while (!todo.empty())
            {
                const Expr* e {todo.back()};
                todo.pop_back();
                if (e == nullptr || !seen.insert(e).second)
                {
                    continue;
                }
                if (e->kind == Expr::Kind::AssignE && e->var != nullptr && frozen.count(e->var) != 0U)
                {
                    written(e->var, e->loc);
                }
                todo.insert(todo.end(), {e->a, e->b, e->c});
                todo.insert(todo.end(), e->args.begin(), e->args.end());
            }
        }
        for (const auto& local : f.locals())
        {
            const Var* v {local.get()};
            if (frozen.count(v) == 0U || v->is_param_copy)
            {
                continue;
            }
            const auto at {freezes.find(v)};
            if (at == freezes.end())
            {
                err(v->loc, "internal: the frozen local '" + v->name + "' is declared and never frozen" + item);
                continue;
            }
            if (at->second.size() != 1U)
            {
                err(at->second[1U].stmt->loc, "internal: a second statement freezes '" + v->name + "'" + item);
                continue;
            }
            const FreezePlace& end {at->second[0U]};
            const auto d {declared.find(v)};
            if (d == declared.end() || end.block == nullptr || end.block != d->second.block ||
                end.index < d->second.index)
            {
                err(end.stmt->loc, "internal: a statement freezes '" + v->name +
                                       "', which is no frozen local declared before it in the same block" + item);
                continue;
            }
            if (end.stmt != d->second.stmt && !writes_into(*end.stmt, v))
            {
                err(end.stmt->loc, "internal: the statement that freezes '" + v->name +
                                       "' is neither its declaration nor a write into it" + item);
            }
            bool between {!names_var(d->second.stmt->expr, v)};
            for (size_t k {d->second.index + 1U}; between && k <= end.index; ++k)
            {
                const Stmt* s {end.block->stmts[k]};
                between = s != nullptr && initialization_kind(*s) &&
                          (writes_into(*s, v) || (s->var != v && !names_var(s->expr, v) && !names_var(s->addr, v)));
            }
            if (!between)
            {
                err(end.stmt->loc, "internal: a statement between the declaration of the frozen local '" + v->name +
                                       "' and its freeze is not of its initialization" + item);
            }
        }
        // the cells of a switch body are reached by every label: one behind the declaration enters past the freeze
        for (const FreezePlace& p : all)
        {
            if (p.stmt->kind != Stmt::Kind::Switch || p.stmt->body == nullptr)
            {
                continue;
            }
            std::vector<const Var*> passed;
            for (const Stmt* c : p.stmt->body->stmts)
            {
                if (c == nullptr)
                {
                    continue;
                }
                if (c->kind == Stmt::Kind::Decl && c->var != nullptr && frozen.count(c->var) != 0U)
                {
                    passed.push_back(c->var);
                }
                else if (c->kind == Stmt::Kind::Case)
                {
                    for (const Var* v : passed)
                    {
                        err(c->loc, "internal: a case label behind the declaration of the frozen local '" + v->name +
                                        "' in the body of its switch" + item);
                    }
                    passed.clear();
                }
            }
        }
    }

    void function(const Function& f)
    {
        if (f.ret.is_struct() && holds_node(f.ret))
        {
            err(f.loc, "the result of '" + f.c_name + "' holds a list by value (record 0071 item 3: M8)");
        }
        if (f.list_predicate && !f.predicate)
        {
            err(f.loc,
                "a list predicate flag on a function that is no predicate (record 0071 item 2: a defect of the builder)");
        }
        fn_ = &f;
        str_seen_.clear();
        declared_.clear();
        seen_effects_.clear();
        jump_ids_.clear();
        targets_.clear();
        scopes_.clear();
        no_ptr_ = false;
        old_depth_ = 0;
        loop_depth_ = 0;
        loops_.clear();
        ok_globals_.clear();
        instance_ok_.clear();
        neg_ok_nodes_.clear();
        accepted_neg_forall_ = nullptr;
        call_alone_ok_.clear();
        address_arguments_.clear();
        addresses_seen_.clear();
        place_locals_ = place_argument_locals(f);
        ok_members_.clear();
        array_addr_ok_.clear();
        contract_elem_ok_.clear();
        read_places_.clear();
        member_steps_.clear();
        contract_struct_elem_ok_.clear();
        forall_member_steps_.clear();
        loop_struct_elem_ok_.clear();
        struct_pos_.clear();
        field_base_.clear();
        literal_stores_.clear();
        scopes_.emplace_back();
        for (const auto& v : f.locals())
        {
            if (v->ghost && !ghost_var_ok(*v))
            {
                err(v->loc, "the ghost local '" + v->name +
                                "' has a type or a flag that no ghost local has (record 0074 item 15)");
            }
            if (v->is_param_copy)
            {
                scopes_.back().insert(v->id);
            }
            if ((v->type.is_struct() || v->owning) && holds_node(v->type))
            {
                // record 0071 item 3 (step A3): a named object that holds a list (a local, a by-value parameter, a compound literal) and an `owning` pointer to one are M8; the reader refuses them
                err(v->loc,
                    "'" + v->name +
                        "' holds a list (record 0071 item 3: a named object that holds a list, or an `owning` pointer to one, is M8)");
            }
            if (v->type.is_ptr() && v->type.pointee != nullptr && v->type.pointee->is_array() && v->is_param_copy &&
                (!any_row_param_type(v->type) || v->ref_to_uninit || v->owning || v->address_taken))
            {
                // decision 0064 item 13 (Part E, slice 2): a pointer to an array is the type of a row parameter's own copy and of nothing else, and that copy is no cell, owner or marked pointer
                err(v->loc, "'" + v->name + "' is " + pointer_reason(v->type) +
                                " (a row parameter's copy is read only as the base of an element)");
            }
            if (v->ref_to_uninit && pointee_has_aggregate_array(v->type))
            {
                err(v->loc,
                    "'" + v->name +
                        "' is marked `ref_to_uninit` and points to a struct with an array member of structures or arrays (" +
                        kItem15 + ")");
            }
            if (v->owning && pointee_has_aggregate_array(v->type))
            {
                err(v->loc,
                    "'" + v->name +
                        "' is marked owning and points to a struct with an array member of structures or arrays (" +
                        kItem15 + ")");
            }
            if (v->owning)
            {
                // decision 0052 item 3: an owning local is an automatic pointer to an object that is not a cell, a
                // parameter's copy or a compound literal
                // (decision 0054 item 6: an address-taken one is accepted, its owner kept in its cell)
                if (!v->type.is_ptr() || v->type.pointee == nullptr || v->type.pointee->is_void() || v->is_param_copy ||
                    v->compound_literal)
                {
                    err(v->loc,
                        "'" + v->name +
                            "' is marked owning but is not an automatic pointer variable to an object (decisions 0052 item 3, 0054 item 6)");
                }
            }
        }
        // Decision 0037 items 2-3: a parameter or a result may be a pointer to a bool, an integer or an enumeration.
        if (f.ret.is_ptr())
        {
            if (!accepted_pointer(f.ret))
            {
                err(f.loc, "the return type of '" + f.c_name + "' is " + pointer_reason(f.ret));
            }
        }
        else if (f.ret.is_struct())
        {
            // Decision 0044 item 4: a struct result is a tuple of the leaves of a struct of the program.
            if (f.ret.struct_type == nullptr || structs_.count(f.ret.struct_type) == 0U)
            {
                err(f.loc, "the return type of '" + f.c_name + "' is a struct that is not in the program");
            }
            else if (value_array_elems(*f.ret.struct_type) > kMaxByValueArrayElements)
            {
                err(f.loc,
                    "the return type of '" + f.c_name + "' is a struct with more than " +
                        std::to_string(kMaxByValueArrayElements) +
                        " array elements passed by value (decision 0063 item 13, question 309: array values: M8)");
            }
        }
        else if (f.ret.is_seq())
        {
            // record 0074 items 1 and 7: a sequence is the result of a `pure` function (a getter's too), of no other function
            if (!f.pure || !seq_type_ok(f.ret))
            {
                err(f.loc,
                    "the return type of '" + f.c_name + "' is " + f.ret.str() +
                        ", which only a `pure` function may return, over an integer type that is no enumeration (record 0074 item 1)");
            }
        }
        else if (!(f.ret.is_void() || value_type(f.ret)))
        {
            err(f.loc, "the return type of '" + f.c_name + "' is not void, bool, an integer type or a pointer to one");
        }
        for (size_t k {0U}; k < f.params.size(); ++k)
        {
            if (f.params[k].type.is_ptr())
            {
                if (any_row_param_type(f.params[k].type))
                {
                    // decision 0064 item 13 (Part E, slice 2): a row parameter carries no marker (an array of aggregates takes none: item 2)
                    if (f.params[k].init != InitMarker::None || f.params[k].not_invalidating)
                    {
                        err(f.params[k].loc,
                            "parameter " + std::to_string(k + 1U) + " of '" + f.c_name +
                                "' is a pointer to a row of an array of arrays and carries `ref_to_uninit`, `must_init` or `not_invalidating` (decision 0064 items 2 and 13)");
                    }
                }
                else if (!accepted_pointer(f.params[k].type))
                {
                    err(f.params[k].loc, "parameter " + std::to_string(k + 1U) + " of '" + f.c_name + "' is " +
                                             pointer_reason(f.params[k].type));
                }
            }
            else if (f.params[k].type.is_struct())
            {
                // Decision 0044 item 3: a by-value struct parameter's local copy is a struct block like every struct local (always address-taken).
                if (f.params[k].type.struct_type == nullptr || structs_.count(f.params[k].type.struct_type) == 0U)
                {
                    err(f.params[k].loc, "parameter " + std::to_string(k + 1U) + " of '" + f.c_name +
                                             "' is a struct that is not in the program");
                }
                else if (value_array_elems(*f.params[k].type.struct_type) > kMaxByValueArrayElements)
                {
                    err(f.params[k].loc,
                        "parameter " + std::to_string(k + 1U) + " of '" + f.c_name + "' is a struct with more than " +
                            std::to_string(kMaxByValueArrayElements) +
                            " array elements passed by value (decision 0063 item 13, question 309: array values: M8)");
                }
                else if (!f.param_var(static_cast<int>(k))->address_taken)
                {
                    err(f.params[k].loc, "internal: the copy of the struct parameter " + std::to_string(k + 1U) +
                                             " of '" + f.c_name +
                                             "' is not marked address-taken (decision 0044 item 3)");
                }
            }
            else if (f.params[k].type.is_seq())
            {
                // record 0074 items 1, 7 and 16: a sequence is the parameter of a `pure` function that is no getter (a getter's parameter is its instance: Part B) and of a lemma, of no other function
                if (!(f.lemma || (f.pure && !is_getter(f))) || !seq_type_ok(f.params[k].type))
                {
                    err(f.params[k].loc,
                        "parameter " + std::to_string(k + 1U) + " of '" + f.c_name + "' is " + f.params[k].type.str() +
                            ", which only a `pure` function that is no getter may take, over an integer type that is no enumeration (record 0074 item 1; a lemma takes one too, item 16)");
                }
            }
            else if (!value_type(f.params[k].type))
            {
                err(f.params[k].loc, "parameter " + std::to_string(k + 1U) + " of '" + f.c_name +
                                         "' is not a bool, an integer type or a pointer to one");
            }
            if (f.params[k].is_restrict && !f.params[k].type.is_ptr())
            {
                err(f.params[k].loc,
                    "parameter " + std::to_string(k + 1U) + " of '" + f.c_name + "' is `restrict` but not a pointer");
            }
        }
        if (!f.loc.known())
        {
            err(f.loc, "function '" + f.c_name + "' has no source position");
        }
        if (!f.end_loc.known() && f.body != nullptr)
        {
            err(f.loc, "function '" + f.c_name + "' has no closing-brace position");
        }
        if (f.pure)
        {
            // Record 0062 items 2 and 5: a read `pure` function is neither a verified method (it has no statement body) nor a trusted contract (no reason to
            // trust: its value `E` is what Viper's function defines).  Part A checks its shape only; part B adds the rules on `E` and on the contract.
            if (f.body != nullptr)
            {
                err(f.loc, "the `pure` function '" + f.c_name + "' has a statement body (record 0062 item 5)");
            }
            if (!f.trusted_reason.empty())
            {
                err(f.loc, "the `pure` function '" + f.c_name +
                               "' is trusted, which a defined function is not (record 0062 item 5)");
            }
            if (f.pure_body == nullptr)
            {
                err(f.loc, "the `pure` function '" + f.c_name + "' has no value expression (record 0062 item 5)");
            }
            else
            {
                // Record 0062 items 4 and 5 (M4.5e1d part B): an application may stand in the value of a `pure` function; an old value, an atom, a quantifier and a write may not
                apply_ok_ = true;
                expr(*f.pure_body, Ctx::Requires, false);
                apply_ok_ = false;
                if (is_getter(f))
                {
                    // record 0069 item 8: the value of a getter is one `unfolding` (checked by `unfolding_node`); its value `E` obeys the rules of any `pure` value
                    if (f.pure_body->kind != Expr::Kind::Unfolding)
                    {
                        err(f.pure_body->loc,
                            "the value of the getter '" + f.c_name +
                                "' is not an `unfolding` of one of its instances (record 0069 item 8)");
                    }
                    else if (f.pure_body->b != nullptr)
                    {
                        pure_body_rules(f, *f.pure_body->b);
                    }
                }
                else
                {
                    pure_body_rules(f, *f.pure_body);
                }
                if (f.pure_body->type != f.ret)
                {
                    err(f.pure_body->loc, "the value of the `pure` function '" + f.c_name + "' is a " +
                                              f.pure_body->type.str() + ", not its result type " + f.ret.str());
                }
            }
            if (!f.ret.is_int() && !f.ret.is_bool() && !f.ret.is_seq())
            {
                err(f.loc,
                    "the `pure` function '" + f.c_name +
                        "' does not return an integer, a bool or a sequence (record 0062 item 2, record 0074 item 7)");
            }
        }
        else if (f.predicate)
        {
            list_predicate_rules(f);
            predicate_rules(f);
            predicate_body_rules(f);
        }
        else if (f.body == nullptr && f.trusted_reason.empty())
        {
            err(f.loc, "function '" + f.c_name + "' has no body and no reason for trusting its contract");
        }
        else if (f.pure_body != nullptr)
        {
            err(f.loc,
                "the function '" + f.c_name + "' has a `pure` value expression but is not `pure` (record 0062 item 5)");
        }
        if (f.lemma)
        {
            lemma_rules(f);
        }
        for (const NamedConst& c : f.local_consts())
        {
            // a static assertion in the body of a read `pure` function is a local constant of it (record 0062 item 3): its `__wf` method's prologue checks it
            if (f.body == nullptr && !f.pure)
            {
                err(c.loc, "a local constant of '" + f.c_name + "', which has no body");
            }
            named_const(c, "the local constant");
        }
        // record 0069 item 4: the instances that may stand in this contract (a function with a statement body); `instance_rules` below refuses the rest of what a held instance forbids
        if (f.verified())
        {
            for (const InstanceSite& site : contract_instances(f))
            {
                instance_ok_.insert(site.instance);
            }
        }
        else if (is_getter(f))
        {
            // record 0069 item 8: the instances of a getter's `requires` (its `ensures` holds none: `instance_rules`)
            for (const InstanceSite& site : contract_instances(f))
            {
                if (!site.in_ensures)
                {
                    instance_ok_.insert(site.instance);
                }
            }
        }
        result_string_rules(f);
        // record 0062 item 4: an application stands in the `requires` and `ensures` of any function (M4.5e1d part C; a measure: never)
        apply_ok_ = true;
        for (const Clause& c : f.requires_)
        {
            clause(c, Ctx::Requires, "requires");
        }
        for (const Clause& c : f.ensures_)
        {
            clause(c, Ctx::Ensures, "ensures");
        }
        apply_ok_ = false;
        for (const Clause& c : f.decreases_)
        {
            if (is_getter(f))
            {
                continue; // record 0070 item 8: a getter's measure is the instance it unfolds (`getter_measure_rules`, from `unfolding_node`)
            }
            if (c.expr != nullptr && c.expr->kind == Expr::Kind::Instance)
            {
                instance_measure_rules(f,
                                       c); // record 0073 item 10: every refusal is made there, so `measure` is skipped
                continue;
            }
            getter_measure_rules(c, nullptr);
            measure(c, Ctx::Requires, "decreases", /*memory_ok=*/true);
        }
        if (is_getter(f))
        {
            for (const Clause& c : f.ensures_)
            {
                if (c.expr != nullptr)
                {
                    getter_ensures_rules(f, *c.expr);
                }
            }
        }
        atoms(f);
        marks(f);
        bodiless_statics(f);
        frozen_rules(f);
        const_member_function_rules(f);
        if (f.body == nullptr && !f.trusted_reason.empty() && !f.pure && !f.predicate && !f.lemma)
        {
            // decision 0037 item 12, amended in M4.6 session 9 (question 663): the pointer comparisons of a trusted contract
            TrustedPointerEq {f,
                              [this](const SrcLoc& at, std::string why)
                              {
                                  err(at, std::move(why));
                              }}
                .run();
        }
        instance_rules(f);
        list_site_rules(f);
        if (f.pure)
        {
            pure_contract_rules(f);
            if (holds_struct_range(f))
            {
                err(f.loc,
                    "the `pure` function '" + f.c_name +
                        "' reads a range of structures (decision 0064 item 7: the rows of a `pure` function over structures are M8's)");
            }
        }
        if (f.noreturn && !f.ensures_.empty())
        {
            err(f.ensures_.front().loc,
                "an `ensures` on '" + f.c_name + "', which is declared not to return (decision 0015 item 4)");
        }
        if (f.body != nullptr)
        {
            for (const GotoProblem& p : goto_problems(f))
            {
                const char* why {""};
                switch (p.kind)
                {
                    case GotoProblem::Kind::backward:
                        why = "goes backward to";
                        break;
                    case GotoProblem::Kind::enters:
                        why = "enters a block, branch, loop or switch to reach";
                        break;
                    case GotoProblem::Kind::skips_declaration:
                        why = "skips a declaration to reach";
                        break;
                    case GotoProblem::Kind::no_label:
                        why = "names a label that is not in the function:";
                        break;
                }
                err(p.go->loc,
                    std::string("a `goto` that ") + why + " label '" + p.label + "'" +
                        (p.kind == GotoProblem::Kind::skips_declaration ? " (past '" + p.variable + "')" : "") +
                        " (decision 0015 item 2)");
            }
            written_fold_ = holds_written_fold(f.body);
            stmt(*f.body);
            give_back_rules(f);
            address_argument_rules();
            // The backstop of the encoder's own report (decision 0020 item 4): a modification unsequenced with another access.
            for (const SequenceProblem& p : sequence_problems(f))
            {
                err(p.at != nullptr ? p.at->loc : f.loc,
                    "unsequenced modification of '" + p.variable +
                        "' (decision 0020: another access to it in the same expression is not sequenced after it)");
            }
        }
    }

    // A decimal literal of an Int type's range, or "0"/"1" of bool (a front-end value, decision 0017).
    static bool literal_fits(const std::string& v, const Type& t)
    {
        if (t.is_bool())
        {
            return v == "0" || v == "1";
        }
        if (!t.is_int() || t.int_type == nullptr)
        {
            return false;
        }
        return dec::valid(v) && dec::in_range(v, dec::range_of(*t.int_type));
    }
    // The front end's value of a named constant or a case label (decision 0017): a value of the type, except that for an
    // enumeration it need only be a value of the underlying type (decision 0018 item 5).  An enumeration value outside the value
    // range comes from a conversion into the enumeration in the initializer or the case value as written, whose closed
    // obligation the prologue asserts, and fails, before anything uses the value; the encoder never makes a Const of it.
    static bool front_end_value_fits(const std::string& v, const Type& t)
    {
        if (!is_enum(t))
        {
            return literal_fits(v, t);
        }
        IntType underlying;
        underlying.bits = t.int_type->bits;
        underlying.is_signed = t.int_type->is_signed;
        return dec::valid(v) && dec::in_range(v, dec::range_of(underlying));
    }

    // A named constant (decision 0017 item 4): the initializer as written is call-free, mentions no variable, parameter, result
    // or `old`, and has exactly the constant's type; `value` is a literal of that type.
    void named_const(const NamedConst& c, const char* what)
    {
        const bool assertion {c.kind == NamedConst::Kind::StaticAssertion};
        const std::string name {assertion ? std::string("the static assertion")
                                          : std::string(what) + " '" + c.c_name + "'"};
        if (!c.loc.known())
        {
            err(c.loc, name + " has no source position");
        }
        if (assertion)
        {
            // Decision 0024 item 2: a static assertion is a Bool condition, closed like an initializer, and EDG accepted it (value 1).
            if (!c.type.is_bool())
            {
                err(c.loc, name + " has a condition of type " + c.type.str() + ", not bool");
                return;
            }
            if (c.init == nullptr)
            {
                err(c.loc, name + " has no condition");
                return;
            }
            // The value is 1 (EDG accepted the assertion); only the encoder's perturbation hook (0017 item 9) sets 0, to see the guard fail.
            if (c.value != "0" && c.value != "1")
            {
                err(c.loc, "the front end's value of " + name + " ('" + c.value + "') is not a bool value");
            }
            if (mentions_state(*c.init))
            {
                err(c.init->loc,
                    "the condition of " + name + " mentions a variable, a parameter, the result, `old` or a call");
                return;
            }
            no_ptr_ = true;
            expr(*c.init, Ctx::Annot, false);
            no_ptr_ = false;
            if (c.init->type != c.type)
            {
                err(c.init->loc, "the condition of " + name + " has type " + c.init->type.str() + ", not bool");
            }
            return;
        }
        if (!value_type(c.type))
        {
            err(c.loc, name + " is not a bool or an integer");
            return;
        }
        if (!front_end_value_fits(c.value, c.type))
        {
            err(c.loc, "the front end's value of " + name + " ('" + c.value + "') is not a value of " + c.type.str());
        }
        if (c.init == nullptr)
        {
            if (c.value != "0")
            {
                err(c.loc, name + " has no initializer but a value other than 0");
            }
            return;
        }
        if (mentions_state(*c.init))
        {
            err(c.init->loc,
                "the initializer of " + name + " mentions a variable, a parameter, the result, `old` or a call");
            return;
        }
        no_ptr_ = true;
        expr(*c.init, Ctx::Annot, false);
        no_ptr_ = false;
        if (c.init->type != c.type)
        {
            err(c.init->loc,
                "the initializer of " + name + " has type " + c.init->type.str() + ", not " + c.type.str());
        }
    }

    // A statement of a Block: a Label is allowed here and only here (decision 0015 item 3).
    void child(const Stmt& c)
    {
        if (fn_ != nullptr && fn_->lemma && !lemma_stmt_kind_ok(c))
        {
            err(c.loc,
                "a statement that a lemma's body does not hold (record 0074 item 16: blocks, `if`, local declarations with an initializer, `check`, `fold`, `unfold`, `return;` and lemma calls)");
            return;
        }
        if (c.kind == Stmt::Kind::GhostCall)
        {
            // record 0074 item 16 (Part L): a lemma call is allowed here and only here (a direct statement of a Block or of a switch's body)
            if (!c.loc.known())
            {
                err(c.loc, "statement without a source position");
            }
            ghost_call(c);
            return;
        }
        if (c.kind == Stmt::Kind::GhostDecl || c.kind == Stmt::Kind::GhostAssign)
        {
            // record 0074 item 15 (Part G): a ghost statement is allowed here and only here (a direct statement of a Block or of a switch's body)
            if (!c.loc.known())
            {
                err(c.loc, "statement without a source position");
            }
            ghost_statement(c);
            return;
        }
        if (c.kind != Stmt::Kind::Label)
        {
            stmt(c);
            return;
        }
        if (!c.loc.known())
        {
            err(c.loc, "statement without a source position");
        }
        if (c.jump_id <= 0)
        {
            err(c.loc, "a label without an id");
        }
        else if (!jump_ids_.insert(c.jump_id).second)
        {
            err(c.loc,
                "label id " + std::to_string(c.jump_id) + " is used twice (by two labels, or by a loop or switch)");
        }
        if (c.label_name.empty())
        {
            err(c.loc, "a label without a name");
        }
    }

    // Decision 0037 items 5 and 6: the atoms of the contract stand in allowed positions, are numbered, and pair up; a parameter that carries the flag `restrict` is refused (decision 0064
    // item 19).
    static void collect_atoms(const Expr* e, std::set<const Expr*>& all)
    {
        if (e == nullptr)
        {
            return;
        }
        if (e->kind == Expr::Kind::Atom)
        {
            all.insert(e);
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            collect_atoms(x, all);
        }
        for (const Expr* x : e->args)
        {
            collect_atoms(x, all);
        }
    }

    // Decision 0064 item 7, Part C1: the pairing rows of a range over structures with the other atoms of its function (a cell, a structure atom, a range of any element type, per pair of
    // leaf paths of one field, Form P) are built in the calls' and the returns' rows.  What stays refused is an `owns_block` atom of the same function that holds a cell of one of the
    // range's leaf fields: the rows of a heap block beside a range over structures are Part D's (question 292).
    static std::vector<Type> held_leaf_types(const AtomSite& s)
    {
        std::vector<Type> out;
        if (s.atom == nullptr || s.atom->atom == AtomKind::Live || s.atom->a == nullptr || !s.atom->a->type.is_ptr() ||
            s.atom->a->type.pointee == nullptr)
        {
            return out;
        }
        for (const LeafPath& l : object_leaf_paths(*s.atom->a->type.pointee))
        {
            out.push_back(l.type);
        }
        return out;
    }
    void struct_range_neighbours(const Function& f, const std::vector<AtomSite>& sites,
                                 const std::vector<AtomSite>& block_sites)
    {
        // each `owns_block` atom is reported once, however many range atoms (one per clause list) share a leaf type with it
        for (const AtomSite& o : block_sites)
        {
            bool shares {false};
            const std::vector<Type> theirs {held_leaf_types(o)};
            for (const AtomSite& a : sites)
            {
                if (shares || !is_range_atom(a.atom->atom) || a.atom->a == nullptr || !a.atom->a->type.is_ptr() ||
                    a.atom->a->type.pointee == nullptr ||
                    !(a.atom->a->type.pointee->is_struct() || a.atom->a->type.pointee->is_array()))
                {
                    continue;
                }
                for (const Type& m : held_leaf_types(a))
                {
                    for (const Type& t : theirs)
                    {
                        shares = shares || t == m;
                    }
                }
            }
            if (shares)
            {
                err(o.atom->loc,
                    "an `owns_block` atom beside a range over structures or rows in '" + f.c_name +
                        "' that holds a cell of one of the same leaf fields (decision 0064 item 7: a heap block beside such a range is not built yet)");
            }
        }
    }

    // Record 0060 item 3, what the encoder refuses first and this repeats: a guard of a range atom reads no memory (its rows are pure `assert`s); one range atom
    // of a parameter (the same kind twice, `owns_range` beside `reads_range`) and no cell atom, `live` or `owns_block` beside it on the same parameter, in one clause
    // list or one in each (M8).
    void range_sites(const Function& f, const std::vector<AtomSite>& sites, const std::vector<AtomSite>& block_sites)
    {
        for (size_t i {0U}; i < sites.size(); ++i)
        {
            const AtomSite& a {sites[i]};
            if (!is_range_atom(a.atom->atom))
            {
                continue;
            }
            for (const AtomGuard& g : a.guards)
            {
                if (g.cond != nullptr && reads_heap(*g.cond))
                {
                    err(a.atom->loc, "the guard of a range permission atom reads memory (record 0060 item 4)");
                }
            }
            // decision 0064 item 13, "Three dimensions" (question 397): a range atom under a guard (`z == 0 || owns_range(a, n)`, an arm of `?:`) whose base is a matrix-row parameter, or a pointer
            // to structures with an array member that is not an array of scalars (a matrix member), is refused by TYPE.  The encoder reports it first (`unsupported_annotation`); this is the
            // backstop, since nothing else in the checker looks at the guard of such a range
            if (!a.guards.empty() && a.atom->a != nullptr && a.atom->a->type.is_ptr() &&
                a.atom->a->type.pointee != nullptr)
            {
                const Type& pointee {*a.atom->a->type.pointee};
                if (matrix_param_type(a.atom->a->type) || (pointee.is_struct() && pointee.struct_type != nullptr &&
                                                           !element_arrays_direct_scalars(*pointee.struct_type)))
                {
                    err(a.atom->loc,
                        "a range permission atom under a guard (`||` or `?:`) over the matrices of a row parameter or over structures with a matrix member (decision 0064 item 13, question 397: not built yet)");
                }
            }
            const PlaceKey pa {atom_place(*a.atom)};
            if (!pa.valid())
            {
                continue; // refused in expr()
            }
            for (size_t j {0U}; j < sites.size(); ++j)
            {
                const AtomSite& o {sites[j]};
                if (i == j || atom_place(*o.atom).root != pa.root || !atom_place(*o.atom).valid())
                {
                    continue;
                }
                if (!is_range_atom(o.atom->atom))
                {
                    err(a.atom->loc, "a range permission atom and a cell atom on the same parameter of '" + f.c_name +
                                         "' (record 0060 item 1: M8)");
                }
                else if (j < i && o.in_ensures == a.in_ensures)
                {
                    err(a.atom->loc,
                        std::string("two range permission atoms on one parameter in one clause list") +
                            (o.atom->atom == a.atom->atom ? " of one kind" : " (`owns_range` and `reads_range`)") +
                            " (record 0060 item 1: M8)");
                }
            }
            for (const AtomSite& o : block_sites)
            {
                const PlaceKey ob {atom_place(*o.atom)};
                if (ob.root == pa.root && ob.via.empty())
                {
                    err(a.atom->loc,
                        "a range permission atom beside `owns_block` of the same pointer (record 0060 item 1)");
                }
            }
        }
    }

    // Record 0076 item 19 (question 828): the encoder's marks against the shape of the function.  None of them can be shown right from the VIR (the file a routine is
    // declared in, the linkage of a function), so each is false unless the encoder sets it.
    void marks(const Function& f)
    {
        if (f.vlibc_routine && (f.body != nullptr || f.pure || f.predicate || f.lemma || f.fn_dispatch != nullptr ||
                                f.fn_ext != nullptr || f.trusted_reason.empty()))
        {
            err(f.loc,
                "'" + f.c_name +
                    "' is marked as a routine of the library, which has a trusted contract and no body (record 0076 item 19)");
        }
        if (f.all_calls_here && (f.body == nullptr || f.fn_dispatch != nullptr || f.fn_ext != nullptr ||
                                 std::any_of(prog_.fn_types().begin(), prog_.fn_types().end(),
                                             [&](const FnType& k)
                                             {
                                                 return std::any_of(k.implementers.begin(), k.implementers.end(),
                                                                    [&](const FnType::Implementer& i)
                                                                    {
                                                                        return i.f == &f;
                                                                    });
                                             })))
        {
            err(f.loc,
                "'" + f.c_name +
                    "' is marked as called only by the bodies of this unit, and it has no body or is converted to a function pointer (record 0076 item 19)");
        }
        if (f.definition_runs &&
            ((f.body == nullptr && f.pure_body == nullptr) || f.fn_dispatch != nullptr || f.fn_ext != nullptr))
        {
            err(f.loc,
                "'" + f.c_name +
                    "' is marked as running the definition converted here, and it has none of its own (record 0076 item 19)");
        }
    }

    // Record 0076 item 8: the `static` locals a function without a body counts as reaching (a declared-only function, `fnptr_ext_<k>`, a heap view or a library routine
    // never).  Its implicit atoms of storage are those of whole `static` locals (the shapes `Builder::global_atom` writes), one set, the same in `requires` and `ensures`
    // (a `noreturn` function has the `requires` alone, `atoms`), and a block site of such a local stands in the clause the encoder writes after an implicit atom and in no
    // other.  A HANDED-OUT local (`static_handed_out`: a function with a body can cover one of its output atoms with the local's implicit atom) is refused here in three
    // cases (`static_refused_on`): it brings a block (its address is then in other hands, and in another unit nothing proves the clause), its atom can hide a block of this
    // contract (the lowering does not give a block that a covering atom carries, record 0055 item 3), or an output atom, of any type, is not one that the cover lists exactly (item 19).
    void bodiless_statics(const Function& f)
    {
        if (f.body != nullptr || f.pure || f.predicate || f.lemma)
        {
            return;
        }
        const auto say = [this](const SrcLoc& at, const std::string& why)
        {
            err(at, why);
        };
        std::vector<const Clause*> req;
        std::vector<const Clause*> ens;
        FnRules::split_implicit(f, f.requires_, req, false, say);
        FnRules::split_implicit(f, f.ensures_, ens, false, say);
        const auto static_local = [this](const Expr& a) -> const Global*
        {
            const int root {atom_place(a).root};
            if (!is_global_site_key(root) || root - kGlobalSiteBase >= static_cast<int>(prog_.globals().size()))
            {
                return nullptr;
            }
            const Global& g {prog_.globals()[static_cast<size_t>(root - kGlobalSiteBase)]};
            return g.owner != nullptr ? &g : nullptr;
        };
        const auto split = [&](const std::vector<const Clause*>& list, const Clause* c)
        {
            return std::find(list.begin(), list.end(), c) != list.end();
        };
        for (const AtomSite& s : contract_atoms(f))
        {
            const Expr& a {*s.atom};
            const Clause* c {&(s.in_ensures ? f.ensures_ : f.requires_)[static_cast<size_t>(s.clause)]};
            if (a.implicit_atom && a.a != nullptr &&
                (a.a->kind == Expr::Kind::GlobalAddr || a.a->kind == Expr::Kind::LiteralAddr) &&
                (FnRules::implicit_atom_of(*c) == nullptr || !split(s.in_ensures ? ens : req, c)))
            {
                err(a.loc,
                    "an implicit atom on '" + f.c_name +
                        "', a function without a body, that is not the whole `static` local's (record 0076 item 8)");
            }
        }
        for (const AtomSite& s : contract_block_atoms(f))
        {
            const Clause* c {&(s.in_ensures ? f.ensures_ : f.requires_)[static_cast<size_t>(s.clause)]};
            const Global* g {static_local(*s.atom)};
            if (g != nullptr && !split(s.in_ensures ? ens : req, c))
            {
                err(s.atom->loc,
                    "a block of the `static` local '" + g->c_name + "' on '" + f.c_name +
                        "', a function without a body, outside the clause that follows its implicit atom (record 0076 item 8)");
            }
        }
        if (!f.noreturn && !FnRules::same_clauses(req, ens))
        {
            err(f.loc,
                "the implicit atoms of '" + f.c_name +
                    "', a function without a body, differ between its `requires` and its `ensures` (record 0076 item 8)");
        }
        // the refusals of a handed-out local (record 0076 item 8), recomputed behind the encoder by the tests it reports with (vir.h); a local nobody hands out has none
        for (const Clause* c : req)
        {
            const Global* g {FnRules::implicit_atom_of(*c)};
            if (g == nullptr || !handed_out(*g))
            {
                continue;
            }
            const char* why {nullptr};
            switch (static_refused_on(f, *g))
            {
                case StaticRefusal::Block:
                    why = "brings a block and is handed out";
                    break;
                case StaticRefusal::HidesBlock:
                    why = "can cover an output atom under which its contract holds a block";
                    break;
                case StaticRefusal::Unclear:
                    why =
                        "is handed out, and an output atom of its contract could give an address inside the local (also as a pointer of another type) where no cover lists it";
                    break;
                case StaticRefusal::ResultBlock:
                    why = "is handed out, and its contract gives a heap block that could be the local";
                    break;
                case StaticRefusal::Output:
                case StaticRefusal::None:
                    break;
            }
            if (why != nullptr)
            {
                err(c->loc, "the implicit atom of the `static` local '" + g->c_name + "' on '" + f.c_name +
                                "', a function without a body, " + why + " (record 0076 item 8)");
            }
        }
        // item 19 (question 828): a `static` local whose address leaves, beside a method without a body, with or without its atom
        if (!leaks_)
        {
            leaks_ = static_address_leaks(prog_);
            called_ = called_functions(prog_);
        }
        for (const Global& g : prog_.globals())
        {
            if (leaks_->count(&g) == 0U)
            {
                continue;
            }
            const bool carries {std::any_of(req.begin(), req.end(),
                                            [&](const Clause* c)
                                            {
                                                return FnRules::implicit_atom_of(*c) == &g;
                                            })};
            const Expr* atom {nullptr};
            if (static_leak_refused_on(f, g, carries, handed_out(g), called_.count(&f) != 0U, &atom) !=
                StaticRefusal::None)
            {
                err(f.loc, "the address of the `static` local '" + g.c_name + "' leaves this file and '" + f.c_name +
                               "', a function without a body, may hand it back (record 0076 item 19)");
            }
        }
    }

    // Whether the `static` local `g` is handed out (`static_handed_out`, computed once per local)
    bool handed_out(const Global& g)
    {
        const auto it {handed_out_.find(&g)};
        if (it != handed_out_.end())
        {
            return it->second;
        }
        return handed_out_.emplace(&g, static_handed_out(prog_, g) != nullptr).first->second;
    }

    void atoms(const Function& f)
    {
        std::set<const Expr*> all;
        for (const Clause& c : f.requires_)
        {
            collect_atoms(c.expr, all);
        }
        for (const Clause& c : f.ensures_)
        {
            collect_atoms(c.expr, all);
        }
        for (const Clause& c : f.decreases_)
        {
            collect_atoms(c.expr, all);
        }
        const std::vector<AtomSite> sites {contract_atoms(f)};
        // decision 0047 item 4: no ghost amount, no partner
        const std::vector<AtomSite> block_sites {contract_block_atoms(f)};
        range_sites(f, sites, block_sites);
        string_atom_rules(f, sites, block_sites, all);
        struct_range_neighbours(f, sites, block_sites);
        std::set<const Expr*> placed;
        for (const AtomSite& s : sites)
        {
            placed.insert(s.atom);
        }
        for (const AtomSite& s : block_sites)
        {
            placed.insert(s.atom);
        }
        for (const Expr* a : all)
        {
            if (placed.count(a) == 0U)
            {
                err(a->loc,
                    "a permission atom in a position decision 0037 item 5 does not allow (a top-level conjunct, the right of `||` or an arm of `?:` whose condition holds no atom, call or side effect)");
            }
        }
        if (placed.size() != sites.size() + block_sites.size())
        {
            err(f.loc, "a permission atom reachable twice in the contract of '" + f.c_name + "'");
        }
        block_atoms(f, sites, block_sites);
        // Requires atoms are numbered in evaluation order; no two of one kind on one parameter (the partner would be ambiguous).
        std::vector<const AtomSite*> req;
        for (const AtomSite& s : sites)
        {
            if (!s.in_ensures)
            {
                req.push_back(&s);
            }
        }
        for (size_t k {0U}; k < req.size(); ++k)
        {
            const Expr& a {*req[k]->atom};
            if (a.amount != static_cast<int>(k))
            {
                err(a.loc, "the permission atoms of the `requires` are not numbered in order (decision 0037 item 6)");
            }
            // a parameter's index or a global's key (decision 0041 item 8) and the member path (decision 0043 item 9)
            const PlaceKey place {atom_place(a)};
            if (!place.valid())
            {
                continue;
            }
            for (size_t j {0U}; j < k; ++j)
            {
                const Expr& b {*req[j]->atom};
                if (b.atom == a.atom && atom_place(b) == place)
                {
                    err(a.loc, "the same permission atom twice in a `requires` (decision 0037 item 6)");
                }
            }
        }
        // `owns(*p)` and `reads(*p)` of one parameter in one clause list: lowering asserts per path that they do not both hold (`f__wf`,
        // decision 0039 item 7), so only a same-kind pair is refused here.
        std::set<int> used;
        size_t outputs {0U};
        bool saw_output {false};
        for (const AtomSite& s : sites)
        {
            if (!s.in_ensures)
            {
                continue;
            }
            const Expr& a {*s.atom};
            if (is_range_atom(a.atom) && (a.amount < 0 || static_cast<size_t>(a.amount) >= req.size()))
            {
                err(a.loc,
                    "an `ensures` range permission atom without a `requires` range atom of its kind, parameter and count to return (record 0060 item 3: M8)");
                continue;
            }
            if (a.amount >= 0 && static_cast<size_t>(a.amount) >= req.size())
            {
                // Decision 0052 item 2: an atom without a partner carries the number of its OUTPUT amount, numbered
                // from the number of `requires` atoms in
                // evaluation order.  An `owns`, `reads` or `live`; an implicit atom always has its partner.
                if (a.implicit_atom || static_cast<size_t>(a.amount) != req.size() + outputs++)
                {
                    err(a.loc,
                        "an `ensures` atom without a `requires` atom to return, whose output amount is not the next one "
                        "(decision 0052 item 2)");
                }
                else if (!atom_place(a).valid())
                {
                    err(a.loc,
                        "an `ensures` atom without a `requires` atom on a place decision 0052 item 2 does not allow");
                }
                else if (a.atom != AtomKind::Live && a.a != nullptr &&
                         (member_array_is_aggregate(a.a) || pointee_has_aggregate_array(a.a->type)))
                {
                    // decision 0064 item 15 (question 348): an output atom has rows for an array member of SCALARS; an aggregate element stays rejected
                    err(a.loc,
                        std::string(
                            "an `ensures` atom without a `requires` atom on a structure with an array member of structures or arrays, or on such a member (") +
                            kItem15 + ")");
                }
                else if (f.body == nullptr && atom_place(a).root != kResultSiteKey)
                {
                    // item 2a: a bodiless contract is trusted; a partnerless atom on anything but the result gives the
                    // caller a permission it may already hold
                    err(a.loc,
                        "an `ensures` atom without a `requires` atom on something other than the result in a function without a body (decision 0052 item 2a)");
                }
                else
                {
                    for (const AtomSite& other : sites)
                    {
                        const Expr& b {*other.atom};
                        if (!other.in_ensures || &b == &a || b.amount < 0 ||
                            static_cast<size_t>(b.amount) >= req.size())
                        {
                            continue;
                        }
                        const PlaceKey pa {atom_place(a)};
                        const PlaceKey pb {atom_place(b)};
                        const size_t n {std::min(pa.path.size(), pb.path.size())};
                        if (pb.valid() && pa.root == pb.root && pa.via == pb.via &&
                            std::equal(pa.path.begin(), pa.path.begin() + static_cast<std::ptrdiff_t>(n),
                                       pb.path.begin()))
                        {
                            // N7: two atoms of one root, one inside the other, one of them without a partner
                            err(a.loc,
                                "an `ensures` atom without a `requires` atom on a place that also holds a partnered `ensures` atom of its root, one inside the other (decision 0052 item 2)");
                        }
                    }
                    saw_output = true;
                }
                continue;
            }
            if (a.implicit_atom && saw_output)
            {
                err(a.loc,
                    "an implicit `static` local atom after an `ensures` atom without a partner (decision 0052 item 2: the cover must come first)");
            }
            if (a.amount < 0)
            {
                err(a.loc, "an `ensures` atom without a `requires` atom to return (decision 0037 item 6)");
                continue;
            }
            const Expr& partner {*req[static_cast<size_t>(a.amount)]->atom};
            if (!atom_partners(a, partner))
            {
                if (is_range_atom(a.atom) && a.atom == partner.atom && !same_range_offset(a, partner))
                {
                    // record 0065 item 8 (Part C0): the same range at another offset is never a partner, whatever the counts (a pair is refused, never matched)
                    err(a.loc,
                        "an `ensures` range atom at another offset than its `requires` partner's (record 0065 item 8: write the pair at one offset)");
                }
                else
                {
                    err(a.loc,
                        "an `ensures` atom whose partner in the `requires` is of another kind or on another parameter or global (decisions 0037 item 6, 0041 item 8)");
                }
            }
            else if (partner.implicit_atom != a.implicit_atom)
            {
                err(a.loc,
                    "an `ensures` atom and its `requires` partner are not both the implicit atom of a `static` local (decision 0041 item 12)");
            }
            if (!used.insert(a.amount).second)
            {
                err(a.loc, "two `ensures` atoms return the same `requires` atom (decision 0037 item 6)");
            }
        }
        // Decision 0041 item 12: the implicit atoms of `static` locals go to no entry function (it holds them from `program_start`) and no `ensures`
        // of a `noreturn` function.
        for (const AtomSite& s : sites)
        {
            if (s.atom->implicit_atom && (&f == prog_.entry() || (s.in_ensures && f.noreturn)))
            {
                err(s.atom->loc, "an implicit `static` local atom on " +
                                     std::string(&f == prog_.entry() ? "the entry function"
                                                                     : "the `ensures` of a `noreturn` function") +
                                     " (decision 0041 item 12)");
            }
        }
        // decision 0064 item 19 (question 326), the backstop: cerastes does not model `restrict`, and the encoder refuses a parameter that carries it at the C line before a program
        // reaches this point.  A program that arrives here with the flag set is refused, so no code path can verify one.
        for (size_t k {0U}; k < f.params.size(); ++k)
        {
            if (f.params[k].is_restrict)
            {
                err(f.params[k].loc, "parameter " + std::to_string(k + 1U) + " of '" + f.c_name +
                                         "' is `restrict`, which cerastes does not model (decision 0064 item 19)");
            }
        }
        init_markers(f, sites, block_sites);
        not_invalidating_markers(f, sites, block_sites);
    }

    // Whether `e` holds one of the forms of `new_pointer_form`.
    static bool mentions_new_pointer_form(const Expr& e)
    {
        if (new_pointer_form(e))
        {
            return true;
        }
        for (const Expr* x : {e.a, e.b, e.c})
        {
            if (x != nullptr && mentions_new_pointer_form(*x))
            {
                return true;
            }
        }
        for (const Expr* x : e.args)
        {
            if (x != nullptr && mentions_new_pointer_form(*x))
            {
                return true;
            }
        }
        return false;
    }

    // Whether an expression is built of constants alone: its leaves are all `Const` and its nodes are the ones `eval_const` reads (no parameter, no variable, no memory, no call).
    static bool constants_only(const Expr* e)
    {
        if (e == nullptr)
        {
            return false;
        }
        switch (e->kind)
        {
            case Expr::Kind::Const:
                return true;
            case Expr::Kind::ReportAt:
            case Expr::Kind::ToBool:
            case Expr::Kind::BoolToInt:
            case Expr::Kind::Convert:
            case Expr::Kind::Unary:
                return constants_only(e->a);
            case Expr::Kind::Binary:
                return constants_only(e->a) && constants_only(e->b);
            case Expr::Kind::Cond:
                return constants_only(e->a) && constants_only(e->b) && constants_only(e->c);
            default:
                return false;
        }
    }
    // Whether `e` mentions a node of the kind `k`.
    static bool mentions_kind(const Expr* e, Expr::Kind k)
    {
        if (e == nullptr)
        {
            return false;
        }
        if (e->kind == k)
        {
            return true;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (mentions_kind(x, k))
            {
                return true;
            }
        }
        for (const Expr* x : e->args)
        {
            if (mentions_kind(x, k))
            {
                return true;
            }
        }
        return false;
    }

    // Record 0060 item 3, the operands of a range atom (the encoder reports each first with its own message; this is the backstop): the base is a bare pointer parameter to a
    // bool, an integer, an enumeration or a pointer (a structure is M4.5e1e2's, Part C), the count an integer expression (not a bool, an enumeration, a pointer or a float) that reads no memory
    // and names no result.  The atom is no implicit one and has no marker.
    void range_atom_operands(const Expr& e, Ctx ctx)
    {
        // Decision 0063 item 7: `owns(g)` / `reads(g)` of a global or `static` array is a range atom whose base is the array's address and whose count is the literal N (Builder::global_atom);
        // the implicit atom of a `static` local array is one too
        const bool array_atom {global_array_base(e.a)};
        if (e.implicit_atom && !(array_atom && e.a->global->owner != nullptr))
        {
            err(e.loc, "an implicit range permission atom (record 0060 item 3)");
        }
        if (e.a == nullptr || e.b == nullptr)
        {
            err(e.loc, "a range permission atom without its pointer and its count (record 0060 item 3)");
            return;
        }
        if (array_atom)
        {
            array_addr_ok_.insert(e.a);
            mark_contract_place(e.a);
        }
        // decision 0064 items 7 and 13 (Part E, slice 2c): the base of a range atom may be a row parameter (the range of `n` rows, `owns_range(a, n)`), position (iv) of the node's uses
        const bool row_atom {e.a->kind == Expr::Kind::Formal && any_row_param_type(e.a->type)};
        if (row_atom)
        {
            array_addr_ok_.insert(e.a);
        }
        if (e.string_atom && ctx == Ctx::Requires && e.a->kind == Expr::Kind::Formal)
        {
            str_seen_.insert(
                e.a->index); // record 0075 item 4: the ghost length stands after its atom (the atom's own count included)
        }
        expr(*e.a, ctx, false);
        const bool contract_atom {ctx == Ctx::Requires || ctx == Ctx::Ensures};
        const bool saved_count {in_count_};
        in_count_ = in_count_ || contract_atom;
        expr(*e.b, ctx, false);
        str_count_root(*e.b, "the count of a range permission atom");
        if (mentions_kind(e.c, Expr::Kind::StrLen))
        {
            err(e.c->loc, "`cerastes_strlen` in the offset of a range permission atom (record 0075 item 4: M8)");
        }
        if (e.c != nullptr)
        {
            // record 0065 item 8 (Part C0): the offset is the atom's third operand; the base stays the bare parameter, so the key is the parameter's as before
            expr(*e.c, ctx, false);
        }
        in_count_ = saved_count;
        if (e.c != nullptr)
        {
            // (a range atom outside a `requires` and an `ensures` is refused by `expr` before this function: a loop invariant's, at an offset or not, is Part D's)
            if (e.implicit_atom)
            {
                err(e.c->loc, "an implicit range permission atom at an offset (record 0065 item 8)");
            }
            if (array_atom || row_atom || e.a->kind != Expr::Kind::Formal)
            {
                err(e.c->loc,
                    "a range permission atom at an offset whose base is not a pointer parameter to a bool, an integer, an enumeration, a pointer or a structure (record 0065 items 1 and 8: a global, a member, a row, the result: M8)");
            }
            if (!e.c->type.is_int() || e.c->type.is_bool() || is_enum(e.c->type))
            {
                err(e.c->loc, "the offset of a range permission atom has the type " + e.c->type.str() +
                                  ", not an integer (record 0065 item 8)");
            }
            if (reads_heap(*e.c) || mentions_kind(e.c, Expr::Kind::Result) || mentions_kind(e.c, Expr::Kind::Old))
            {
                err(e.c->loc,
                    "the offset of a range permission atom reads memory, names the result or is under `old` (record 0065 item 8)");
            }
            // audit round C-b, W1: the front end does not fold an operator over constants in an attribute's argument, so `p + (0 - 1)`, `&p[0 - 1]` and `owns(p[0 - 1])` reach
            // here as `Sub(Const 0, Const 1)`: the value is the constant evaluator's (`eval_const`, the one the `do ... while (0)` rule uses; an expression it cannot fold, a
            // symbolic `k` or an overflow, is not a constant and stays accepted: its shape row states `0 <= k`)
            if (const ConstVal cv {eval_const(*e.c)}; cv.ok && !cv.is_bool && cv.v < 0)
            {
                err(e.c->loc,
                    "the offset of a range permission atom is a negative constant: a range based below its pointer is M8's (record 0065 items 1 and 8, question 512)");
            }
            else if (!cv.ok && constants_only(e.c))
            {
                // audit round C-c, V1: built of constants alone (no parameter, no variable, no memory) and `eval_const` cannot give its value (a shift, a 128-bit operand, a C++
                // enumerator inside an operator): the value might be negative, and a function that holds such an atom is vacuous.  A symbolic offset (`p + (k - 1)`) is not refused
                // an element atom (`owns(p[i])`, `reads(*(p + i))`) is the range of one element at that offset: the message names the element's index
                const bool element_atom {e.c_text.rfind("owns(", 0U) == 0U || e.c_text.rfind("reads(", 0U) == 0U};
                err(e.c->loc,
                    std::string {element_atom ? "the index of an element permission atom"
                                              : "the offset of a range permission atom"} +
                        " is built of constants but its value is not one the checker can compute: write a number, an arithmetic expression of numbers (`2 - 1`), a macro for one, or a `constexpr` or `const` integer object (a shift and a 128-bit operand are not computed, and in C++ an enumerator cannot be used in an offset) (record 0065 item 8; M8)");
            }
        }
        if (array_atom)
        {
            const Type& at {e.a->type};
            if (e.b->kind != Expr::Kind::Const || !e.b->type.is_int() ||
                e.b->value != std::to_string(at.pointee != nullptr ? at.pointee->count : 0U) ||
                (e.atom != AtomKind::OwnsRange && e.atom != AtomKind::ReadsRange))
            {
                err(e.loc,
                    "an atom on a global array whose count is not the literal number of its elements (decision 0063 item 7: a part of a global array is M8's)");
            }
            if (e.a->global->owner != nullptr && !e.implicit_atom)
            {
                err(e.loc, "a permission atom the user wrote on the `static` local '" + e.a->global->c_name +
                               "' (its name is not in scope in a contract, decision 0041 item 12)");
            }
            return;
        }
        if (e.a->kind != Expr::Kind::Formal || !e.a->type.is_ptr() || !(accepted_pointer(e.a->type) || row_atom) ||
            e.a->type.pointee == nullptr)
        {
            err(e.loc,
                "a range permission atom of something other than a pointer parameter to a bool, an integer, an enumeration, a pointer, a structure or a row (record 0060 item 3, decision 0064 item 7; other bases: M8, record 0065 item 1)");
        }
        else if (e.a->type.pointee->is_struct())
        {
            // decision 0064 item 7 (Part C1): a range over verified structures, per leaf path.  An element with an array member (arrays of arrays: Part E) or with an `owning` or
            // `ref_to_uninit` member (Part D) has no rows yet
            // decision 0064 items 7 and 13 (Part E, slice 3c-2): an element with array members of SCALARS standing directly in it has a leaf of `count` cells
            if (e.a->type.pointee->struct_type == nullptr ||
                !element_arrays_direct_scalars(*e.a->type.pointee->struct_type) ||
                struct_has_marked(*e.a->type.pointee->struct_type))
            {
                err(e.loc,
                    "a range permission atom over structures whose element holds an array member that is not an array of scalars standing directly in it (a matrix member, an array member of structures), or an `owning` or `ref_to_uninit` member (decision 0064 items 7 and 13: not built yet)");
            }
        }
        if (!e.b->type.is_int() || e.b->type.is_bool() || is_enum(e.b->type))
        {
            err(e.b->loc, "the count of a range permission atom has the type " + e.b->type.str() +
                              ", not an integer (record 0060 item 3)");
        }
        if (reads_heap(*e.b) || mentions_kind(e.b, Expr::Kind::Result) || mentions_kind(e.b, Expr::Kind::Old))
        {
            err(e.b->loc,
                "the count of a range permission atom reads memory, names the result or is under `old` (record 0060 item 3)");
        }
    }

    // Decision 0047 items 2, 4 and 5: the rules of the `owns_block` atoms (the encoder reports each first with its own message; this is the backstop).
    // An atom names a pointer parameter or the result; at most one per operand per clause list; none beside an `owns`/`reads`/`live` of the same
    // root; an `ensures` atom on a parameter needs one in the `requires` on the same parameter (it borrows and returns); none on the result in a
    // `requires` (an `Expr::Kind::Result` is not allowed there).  `result_init` and `deallocates` need the atoms they stand for.
    // Record 0065 items 16 and 21 (M4.5e2 Part H1, step A): where a COUNTED `owns_block` atom (an `OwnsBlock` atom whose `b` is set) may stand.  Only the `Result` of an `ensures` of a
    // bodiless, trusted, platform allocation view of a pointer to one of the eight integer types, `ref_to_uninit` on the result, with exactly one parameter (the count, an integer
    // `Formal`) and exactly one `ensures` clause that holds that one block atom and no other.  Everything else is M8 (`owns_block(p, n)` of a user function, items 21 and 22) or
    // a later milestone; the lowering's readers of a block site rest on this shape (build/m4.5e2/s5/ownsblock-readers.md)
    void counted_block_rule(const Function& f, const std::vector<AtomSite>& sites,
                            const std::vector<AtomSite>& block_sites, const AtomSite& s)
    {
        const Expr& a {*s.atom};
        const char* why {nullptr};
        const Type* pointee {a.a != nullptr && a.a->type.is_ptr() ? a.a->type.pointee : nullptr};
        if (!s.in_ensures)
        {
            why = "stands in a `requires`";
        }
        else if (a.a == nullptr || a.a->kind != Expr::Kind::Result)
        {
            why = "names something other than the result";
        }
        else if (f.body != nullptr || f.trusted_reason.empty() || f.pure)
        {
            why = "is in a function that is not a bodiless, trusted view";
        }
        else if (f.allocator != Allocator::Platform)
        {
            why = "is in a view of vlibc's allocator (a counted vlibc view is M8)";
        }
        else if (a.zero_line ? f.result_init != InitMarker::None : f.result_init != InitMarker::RefToUninit)
        {
            why = a.zero_line ? "is a zero-filling view (calloc's) whose result is `ref_to_uninit`"
                              : "is in a view whose result is not `ref_to_uninit`";
        }
        else if (f.deallocates || f.noreturn || !f.ret.is_ptr())
        {
            why = "is in a function that is not an allocation view";
        }
        else if (f.params.size() != 1U || !f.params[0U].type.is_int())
        {
            why = "is in a view that does not take exactly one integer parameter (the count)";
        }
        else if (f.ensures_.size() != 1U || !sites.empty() || block_sites.size() != 1U)
        {
            why = "is not the one `ensures` clause and the one permission atom of its view";
        }
        else if (a.b->kind != Expr::Kind::Formal || a.b->index != 0 || !a.b->type.is_int())
        {
            why = "has a count that is not the view's integer parameter";
        }
        else if (pointee == nullptr || !pointee->is_int() || pointee->int_type == nullptr ||
                 pointee->int_type->is_enum ||
                 !(pointee->int_type->bits == 8 || pointee->int_type->bits == 16 || pointee->int_type->bits == 32 ||
                   pointee->int_type->bits == 64))
        {
            why =
                "is of a pointer to something other than `short`, `int`, `long`, `long long`, a character type (`char`, `signed char`, `unsigned char`) or their unsigned forms (`bool`, an enumeration, a floating type, a pointer or a structure: M8)";
        }
        else if (a.zero_line && pointee->int_type->bits != 8)
        {
            // record 0075 item 16: calloc's zero line is built for a character element only (all bits zero is the value 0 of a type without padding bits; a wider calloc is M8)
            why =
                "carries the zero-fill mark on an element that is not a character type (`char`, `signed char`, `unsigned char`; a wider `calloc` is M8)";
        }
        if (why != nullptr)
        {
            err(a.loc.known() ? a.loc : f.loc,
                std::string("a counted `owns_block` atom ") + why + " (record 0065 items 16, 21)");
        }
    }

    void block_atoms(const Function& f, const std::vector<AtomSite>& sites, const std::vector<AtomSite>& block_sites)
    {
        for (const AtomSite& s : block_sites)
        {
            if (s.atom->b != nullptr)
            {
                counted_block_rule(f, sites, block_sites, s);
            }
        }
        // A block site's place is that of the pointer it names (decision 0054 item 2: `owns_block(*pp)` is (pp, [load], []), the place of `owns(**pp)`):
        // duplicates, "beside" and partners compare the whole place, not the root.  A place expr() refuses is keyless here.
        auto operand_place = [](const AtomSite& s)
        {
            return atom_place(*s.atom);
        };
        for (size_t i {0U}; i < block_sites.size(); ++i)
        {
            const AtomSite& a {block_sites[i]};
            const PlaceKey key {operand_place(a)};
            if (!key.valid())
            {
                continue; // refused in expr()
            }
            for (size_t j {0U}; j < i; ++j)
            {
                if (block_sites[j].in_ensures == a.in_ensures && operand_place(block_sites[j]) == key)
                {
                    err(a.atom->loc, "the same `owns_block` atom twice in one contract list (decision 0047 item 4)");
                }
            }
            for (const AtomSite& o : sites)
            {
                const PlaceKey ok {atom_place(*o.atom)};
                if (ok.root == key.root && ok.via == key.via)
                {
                    err(a.atom->loc,
                        "an `owns_block` atom beside `owns`, `reads` or `live` of the same pointer (decision 0047 item 4)");
                }
            }
            if (a.in_ensures && key.root != kResultSiteKey)
            {
                bool taken {false};
                for (const AtomSite& r : block_sites)
                {
                    if (!r.in_ensures && operand_place(r) == key)
                    {
                        taken = true;
                    }
                }
                if (!taken && f.body == nullptr)
                {
                    // decision 0052 item 2: in a function with a body a block site on a formal may be given (the callee
                    // holds the whole block)
                    err(a.atom->loc,
                        "an `ensures` `owns_block` of a parameter without one in the `requires` (it would return a block it never took; decision 0047 item 4)");
                }
            }
        }
        if (f.result_init != InitMarker::None)
        {
            bool on_result {false};
            for (const AtomSite& s : block_sites)
            {
                if (s.in_ensures && operand_place(s) == PlaceKey {kResultSiteKey, {}, {}})
                {
                    on_result = true;
                }
            }
            if (f.result_init != InitMarker::RefToUninit)
            {
                err(f.loc, "'" + f.c_name + "' has a result marker that is not `ref_to_uninit` (decision 0047 item 5)");
            }
            else if (!f.ret.is_ptr())
            {
                err(f.loc,
                    "'" + f.c_name +
                        "' is `ref_to_uninit` on its result but does not return a pointer (decision 0047 item 5)");
            }
            else if (!on_result)
            {
                err(f.loc,
                    "'" + f.c_name +
                        "' is `ref_to_uninit` on its result without `owns_block` of the result in its `ensures` (decision 0047 item 5)");
            }
        }
        if (f.deallocates)
        {
            bool taken {false};
            bool returned {false};
            for (const AtomSite& s : block_sites)
            {
                if (operand_place(s) != PlaceKey {0, {}, {}})
                {
                    continue;
                }
                (s.in_ensures ? returned : taken) = true;
            }
            if (!f.ret.is_void() || f.params.size() != 1U || !f.params[0U].type.is_ptr())
            {
                err(f.loc,
                    "'" + f.c_name +
                        "' deallocates but is not a void function of exactly one pointer parameter (decision 0047 item 2)");
            }
            else if (!taken || returned)
            {
                err(f.loc,
                    "'" + f.c_name +
                        "' deallocates but its `requires` does not take `owns_block` of its parameter, or its `ensures` returns it (decision 0047 item 2)");
            }
        }
        // Decision 0050 item 9: vlibc's allocator names only a bodiless, trusted typed view: an allocation (no parameter, a pointer result with an `ensures` `owns_block`
        // of it and `ref_to_uninit` or not) or a deallocation (`deallocates`).
        if (f.allocator == Allocator::Vlibc)
        {
            bool on_result {false};
            for (const AtomSite& s : block_sites)
            {
                if (s.in_ensures && operand_place(s) == PlaceKey {kResultSiteKey, {}, {}})
                {
                    on_result = true;
                }
            }
            if (f.body != nullptr || f.trusted_reason.empty())
            {
                err(f.loc,
                    "'" + f.c_name +
                        "' belongs to vlibc's allocator but is not a bodiless, trusted view (decision 0050 item 9)");
            }
            else if (f.deallocates ? on_result : !(f.ret.is_ptr() && on_result && f.params.empty()))
            {
                err(f.loc,
                    "'" + f.c_name +
                        "' belongs to vlibc's allocator but is neither a deallocation view nor an allocation view (a pointer result owned by its `ensures`, no parameter; decision 0050 item 9)");
            }
        }
    }

    // The reads `*p` (`Deref(Formal k)`) of a contract expression, each with whether it stands under `Old`.
    // `fq`: the quantifier whose body is walked (record 0061 item 4): a read through one of its pointer arguments is a read through the formal the argument is.
    static void marked_reads(const Expr* e, bool in_old, int k, std::vector<std::pair<const Expr*, bool>>& out,
                             const Expr* fq = nullptr)
    {
        if (e == nullptr)
        {
            return;
        }
        if (e->kind == Expr::Kind::Forall)
        {
            for (const Expr* x : e->args)
            {
                marked_reads(x, in_old, k, out, nullptr);
            }
            marked_reads(e->a, in_old, k, out, e);
            return;
        }
        if (e->kind == Expr::Kind::Deref && fq != nullptr)
        {
            // record 0082 item 4 (question 1963): a read with member steps (`p[i].x`, `p->x`) is marked by the argument's root, an offset argument included; a read without
            // them keeps its path, a bare parameter as the argument
            std::vector<int> member_path;
            const Expr* const at {member_root(e->a, &member_path)};
            const Expr* base {at != nullptr && at->kind == Expr::Kind::ElemAddr ? at->a : at};
            if (base != nullptr && base->kind == Expr::Kind::ForallArg && base->arg_index >= 0 &&
                static_cast<size_t>(base->arg_index) < fq->args.size())
            {
                const Expr* const arg {fq->args[static_cast<size_t>(base->arg_index)]};
                // record 0082 item 6: an array member as the argument (`p->a`) is read through the parameter its member chain starts at
                const Expr* const root {member_path.empty() ? member_chain_root(arg) : forall_arg_root(arg)};
                if (root != nullptr && root->kind == Expr::Kind::Formal && root->index == k)
                {
                    out.push_back({e, in_old});
                }
            }
        }
        else if (e->kind == Expr::Kind::Deref)
        { // `*p` and, decision 0043, a read of a member place of `p` (`p->x`)
            const Expr* root {member_root(e->a)};
            if (root != nullptr && root->kind == Expr::Kind::Formal && root->index == k)
            {
                out.push_back({e, in_old});
            }
            // record 0060 item 12: `p[e]` of a marked parameter (the element's address is an `ElemAddr` of the formal)
            else if (root != nullptr && root->kind == Expr::Kind::ElemAddr && root->a != nullptr &&
                     root->a->kind == Expr::Kind::Formal && root->a->index == k)
            {
                out.push_back({e, in_old});
            }
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            marked_reads(x, in_old || e->kind == Expr::Kind::Old, k, out, fq);
        }
        for (const Expr* x : e->args)
        {
            marked_reads(x, in_old || e->kind == Expr::Kind::Old, k, out, fq);
        }
    }

    // The initialization markers (decision 0042 item 4), repeated as a backstop of the encoder: a marker on a pointer parameter whose `requires`
    // owns `*p` (and, for `must_init`, whose `ensures` does), no `reads(*p)` beside it, `must_init` not on a `noreturn` function, and none of the
    // contract reads of item 6.
    void init_markers(const Function& f, const std::vector<AtomSite>& sites, const std::vector<AtomSite>& block_sites)
    {
        for (size_t i {0U}; i < f.params.size(); ++i)
        {
            const Param& pr {f.params[i]};
            if (pr.init == InitMarker::None)
            {
                continue;
            }
            const int k {static_cast<int>(i)};
            const std::string who {"parameter " + std::to_string(i + 1U) + " of '" + f.c_name + "'"};
            if (!pr.type.is_ptr())
            {
                err(pr.loc, who + " is marked `ref_to_uninit` or `must_init` but is not a pointer");
                continue;
            }
            if (pr.type.pointee != nullptr && pr.type.pointee->is_struct() && pr.type.pointee->struct_type != nullptr &&
                struct_has_aggregate_array(*pr.type.pointee->struct_type))
            {
                err(pr.loc,
                    who +
                        " is marked `ref_to_uninit` or `must_init` and points to a struct with an array member of structures or arrays (" +
                        kItem15 + ")");
                continue;
            }
            if (pr.init == InitMarker::MustInit && f.noreturn)
            {
                err(pr.loc, who + " is `must_init` on a `noreturn` function (decision 0042 item 4)");
                continue;
            }
            bool owns_in {false};
            bool owns_out {false};
            bool reads_any {false};
            bool reads_range_any {false};
            for (const AtomSite& s : sites)
            {
                const PlaceKey pk {atom_place(*s.atom)};
                if (pk.root != k || (s.atom->a != nullptr && member_root(s.atom->a)->kind != Expr::Kind::Formal))
                {
                    continue;
                }
                // Record 0060 item 12: `owns_range(p, n)` is the atom a marker over a range needs (as `owns(*p)` is for a cell); a `reads_range` of a marked parameter is refused
                // like a `reads(*p)` is.  Lowering has the rows of both (`site_marker`): a marked range never assumes its flags.
                if (is_range_atom(s.atom->atom))
                {
                    if (s.atom->atom == AtomKind::OwnsRange)
                    {
                        (s.in_ensures ? owns_out : owns_in) = true;
                    }
                    else
                    {
                        reads_range_any = true;
                    }
                    continue;
                }
                // `owns(*p)` (the whole pointee) is the atom a marker needs; a `reads` of the pointee or of any member of it beside a marker is refused.
                if (s.atom->atom == AtomKind::Owns && pk.path.empty())
                {
                    (s.in_ensures ? owns_out : owns_in) = true;
                }
                else if (s.atom->atom == AtomKind::Reads)
                {
                    reads_any = true;
                }
            }
            // Decision 0047 item 4: `owns_block(p)` is the whole block, with the flags unless the parameter is marked: it takes the place of `owns(*p)`.
            for (const AtomSite& s : block_sites)
            {
                if (atom_place(*s.atom) == PlaceKey {k, {}, {}})
                {
                    (s.in_ensures ? owns_out : owns_in) = true;
                }
            }
            if (!owns_in)
            {
                err(pr.loc,
                    who +
                        " is marked `ref_to_uninit` or `must_init` without `owns(*p)` in its `requires` (decision 0042 item 4)");
            }
            if (pr.init == InitMarker::MustInit && !owns_out)
            {
                err(pr.loc, who + " is `must_init` without `owns(*p)` in its `ensures` (decision 0042 item 4)");
            }
            if (reads_any)
            {
                err(pr.loc,
                    who + " is marked `ref_to_uninit` or `must_init` beside `reads(*p)` (decision 0042 item 4)");
            }
            if (reads_range_any)
            {
                err(pr.loc,
                    who +
                        " is marked `ref_to_uninit` or `must_init` beside `reads_range(p, n)` (decision 0042 item 4, record 0060 item 12)");
            }
            // The reads that decision 0042 item 6 refuses: in a `requires` or `decreases`, under `Old`, and in the `ensures` of a `RefToUninit` parameter.
            std::vector<std::pair<const Expr*, bool>> reads;
            for (const Clause& c : f.requires_)
            {
                marked_reads(c.expr, false, k, reads);
            }
            for (const Clause& c : f.decreases_)
            {
                marked_reads(c.expr, false, k, reads);
            }
            for (const auto& r : reads)
            {
                err(r.first->loc,
                    who + " is marked `ref_to_uninit` or `must_init` and a contract reads `*p` (decision 0042 item 6)");
            }
            reads.clear();
            for (const Clause& c : f.ensures_)
            {
                marked_reads(c.expr, false, k, reads);
            }
            for (const auto& r : reads)
            {
                if (r.second || pr.init == InitMarker::RefToUninit)
                {
                    err(r.first->loc,
                        who +
                            " is marked `ref_to_uninit` or `must_init` and an `ensures` reads `*p` where its flag is not promised (decision 0042 item 6)");
                }
            }
        }
    }

    // `cerastes::not_invalidating` (decision 0058 item 2), repeated as a backstop of the encoder: a pointer parameter, not beside an initialization
    // marker, whose contract returns every `requires` atom and block site rooted at it (an `ensures` site on the same place) and gives nothing it did not
    // take, on a function that returns.  The lowering's new `f__wf` row and the tie the encoder splices in rest on it.
    void not_invalidating_markers(const Function& f, const std::vector<AtomSite>& sites,
                                  const std::vector<AtomSite>& block_sites)
    {
        for (size_t i {0U}; i < f.params.size(); ++i)
        {
            const Param& pr {f.params[i]};
            if (!pr.not_invalidating)
            {
                continue;
            }
            const int k {static_cast<int>(i)};
            const std::string who {"parameter " + std::to_string(i + 1U) + " of '" + f.c_name + "'"};
            if (!pr.type.is_ptr())
            {
                err(pr.loc, who + " is marked `not_invalidating` but is not a pointer");
                continue;
            }
            if (pr.init != InitMarker::None)
            {
                err(pr.loc,
                    who + " is marked `not_invalidating` beside an initialization marker (decision 0058 item 2)");
                continue;
            }
            if (f.noreturn)
            {
                // a function that does not return has no `ensures` to return anything (as `must_init`, decision 0042 item 4)
                for (const std::vector<AtomSite>* list : {&sites, &block_sites})
                {
                    for (const AtomSite& s : *list)
                    {
                        if (atom_place(*s.atom).root == k)
                        {
                            err(s.atom->loc.known() ? s.atom->loc : pr.loc,
                                who +
                                    " is marked `not_invalidating` on a function declared not to return, whose contract takes an object through it (decision 0058 item 2)");
                        }
                    }
                }
                continue;
            }
            for (const std::vector<AtomSite>* list : {&sites, &block_sites})
            {
                const bool blocks {list == &block_sites};
                for (const AtomSite& s : *list)
                {
                    if (atom_place(*s.atom).root != k)
                    {
                        continue;
                    }
                    // the partner of an atom: a block site by place; a permission atom by kind and amount (an `ensures` atom with no partner has an output amount
                    // that no `requires` atom carries, decision 0052 item 2)
                    bool partner {false};
                    for (const AtomSite& o : *list)
                    {
                        if (o.in_ensures == s.in_ensures)
                        {
                            continue;
                        }
                        partner = partner || (blocks ? atom_place(*o.atom) == atom_place(*s.atom)
                                                     : (o.atom->atom == s.atom->atom && s.atom->amount >= 0 &&
                                                        o.atom->amount == s.atom->amount));
                    }
                    if (!partner)
                    {
                        err(s.atom->loc.known() ? s.atom->loc : pr.loc,
                            who + " is marked `not_invalidating` but its contract " +
                                (s.in_ensures ? "gives" : "takes") + " an object through it without " +
                                (s.in_ensures ? "taking" : "returning") + " it (decision 0058 item 2)");
                    }
                }
            }
        }
    }

    // Decision 0040 item 5: the atoms of a loop's invariant stand in the allowed positions (the same rule as a contract's) and no kind is
    // written twice on one variable.
    void loop_atom_sites(const Stmt& s)
    {
        std::set<const Expr*> all;
        for (const Clause& c : s.invariants)
        {
            collect_atoms(c.expr, all);
        }
        const std::vector<AtomSite> all_sites {loop_atoms(s)};
        std::vector<AtomSite> sites;
        const std::vector<AtomSite> bsites {loop_block_atoms(s)};
        std::set<const Expr*> placed;
        for (const AtomSite& st : all_sites)
        {
            placed.insert(st.atom);
            if (st.atom->atom != AtomKind::OwnsBlock)
            {
                sites.push_back(st);
            }
        }
        if (s.form == LoopForm::DoOnce)
        {
            return; // refused one by one in expr()
        }
        for (const Expr* a : all)
        {
            if (placed.count(a) == 0U)
            {
                err(a->loc,
                    "a permission atom in a position decision 0037 item 5 does not allow (a top-level conjunct, the right of `||` or an arm of `?:` whose condition holds no atom, call or side effect)");
            }
        }
        if (placed.size() != all_sites.size())
        {
            err(s.loc, "a permission atom of an invariant reachable twice");
        }
        // Decision 0064 item 15 (audit round D2, finding 2): a written `owns` atom with an array part (`owns(*c)` of a structure with an array member, `owns(c->a)`) whose guard reads memory
        // is refused: the part's rows take the guard as a constant there, never the guard's own read
        for (const AtomSite& st : sites)
        {
            const Expr& a {*st.atom};
            if (a.atom != AtomKind::Owns || a.a == nullptr || !(member_array_base(a.a) || pointee_has_array(a.a->type)))
            {
                continue;
            }
            for (const AtomGuard& g : st.guards)
            {
                if (g.cond != nullptr && reads_heap(*g.cond))
                {
                    err(a.loc,
                        "a written atom on a structure with an array member, or on an array member, under a guard that reads memory (decision 0064 item 15: a guard that reads no memory is accepted; M8's)");
                    break;
                }
            }
        }
        // Record 0087 item 4: beside the site `v->data` of an address-taken `v` the invariant writes no other permission through `v`.  The encoder adds that site as the closure
        // of a written `owns(*v)` or `owns(v->data)` too, and those stay refused.
        for (const AtomSite& block : bsites)
        {
            const Expr* cell {block.atom->a != nullptr && block.atom->a->kind == Expr::Kind::Deref ? block.atom->a->a
                                                                                                   : nullptr};
            if (cell == nullptr || cell->kind != Expr::Kind::MemberAddr || cell->a == nullptr ||
                cell->a->kind != Expr::Kind::Local || cell->a->var == nullptr || !cell->a->var->address_taken)
            {
                continue;
            }
            for (const AtomSite& st : sites)
            {
                const Expr* root {st.atom->a != nullptr ? place_root(st.atom->a) : nullptr};
                if (root != nullptr && root->kind == Expr::Kind::Local && root->var == cell->a->var)
                {
                    // (the site itself is accepted alone, so the refusal points at the other atom)
                    const std::string& v {cell->a->var->name};
                    err(st.atom->loc,
                        "a permission atom through `" + v + "` in a loop invariant, where the address of `" + v +
                            "` is taken: no other permission through `" + v +
                            "` may stand beside the `owns_block` of the pointer in its `owning` member" +
                            (block.atom->c_text.empty() ? std::string {} : ", `" + block.atom->c_text + "`") +
                            " (decision 0087 item 4)");
                    break;
                }
            }
        }
        // Decision 0054 item 4: an `owns_block` site names a pointer variable once, and no other atom of the invariant names the same variable or the cells of its
        // block (the block carrier holds them whole; the written atom would hold them twice).
        for (size_t k {0U}; k < bsites.size(); ++k)
        {
            const Expr& b {*bsites[k].atom};
            if (b.a == nullptr)
            {
                continue;
            }
            for (size_t j {0U}; j < k; ++j)
            {
                const Expr& o {*bsites[j].atom};
                if (o.a != nullptr && o.a->kind == Expr::Kind::Local && b.a->kind == Expr::Kind::Local &&
                    o.a->var == b.a->var)
                {
                    err(b.loc, "the same `owns_block` site twice in the invariant of a loop (decision 0054 item 4)");
                }
            }
            if (b.a->kind == Expr::Kind::Local)
            {
                for (const AtomSite& st : sites)
                {
                    if (st.atom->a != nullptr && st.atom->a->kind == Expr::Kind::Local && st.atom->a->var == b.a->var)
                    {
                        err(b.loc,
                            "an `owns_block` site and another permission atom on the same pointer variable in the invariant of a loop (decision 0054 item 4: the block site holds its cells whole)");
                    }
                }
            }
        }
        for (size_t k {0U}; k < sites.size(); ++k)
        {
            const Expr& a {*sites[k].atom};
            if (a.a == nullptr || a.a->kind != Expr::Kind::Local)
            {
                continue;
            }
            for (size_t j {0U}; j < k; ++j)
            {
                const Expr& b {*sites[j].atom};
                if (b.a != nullptr && b.a->kind == Expr::Kind::Local && b.atom == a.atom && b.a->var == a.a->var)
                {
                    err(a.loc, "the same permission atom twice in the invariant of a loop (decision 0040 item 5)");
                }
            }
        }
        // Decision 0045 item 2: the places with a key of their own (a cell, a member or a load; a plain pointer variable is compared above).
        for (size_t k {0U}; k < sites.size(); ++k)
        {
            const PlaceKey ka {atom_place(*sites[k].atom)};
            if (!ka.valid())
            {
                continue;
            }
            for (size_t j {0U}; j < k; ++j)
            {
                if (sites[j].atom->atom == sites[k].atom->atom && atom_place(*sites[j].atom) == ka)
                {
                    err(sites[k].atom->loc,
                        "the same permission atom twice in the invariant of a loop (decision 0040 item 5)");
                }
            }
        }
    }

    void clause(const Clause& c, Ctx ctx, const char* what)
    {
        if (c.expr == nullptr)
        {
            err(c.loc, std::string("a ") + what + " clause without an expression");
            return;
        }
        if (!c.loc.known())
        {
            err(c.loc, std::string("a ") + what + " clause has no source position");
        }
        // A `requires` or `ensures` may hold the pointer nodes of decision 0037 item 5 (a pointer parameter, the result, NULL, `*p` of a
        // parameter, the atoms); an invariant, a measure, a constant and a case value still hold none (decision 0032 item 10), which
        // `measure` and the loop and constant checks say by setting no_ptr_.
        const bool saved {no_ptr_};
        no_ptr_ = false;
        if (ctx == Ctx::Requires || ctx == Ctx::Ensures)
        {
            // record 0075 item 14 (question 597): the one position of a negated quantifier is the whole `ensures` clause of a read `pure` function that is no
            // predicate and no getter (a lemma is not `pure`); `mark_forall_positions` takes it only at the clause root
            const bool neg_ok {ctx == Ctx::Ensures && fn_ != nullptr && negated_forall_function(*fn_)};
            mark_forall_positions(c.expr, true, neg_ok);
        }
        // record 0086 item 8 (the encoder's refusal, repeated): the `requires` of a `pure` function takes a quantifier as a top-level `&&` conjunct only; lowering has no
        // line for another one
        if (ctx == Ctx::Requires && fn_ != nullptr && fn_->pure)
        {
            std::vector<const Expr*> parts;
            conjuncts_of(c.expr, parts);
            for (const Expr* part : parts)
            {
                if (part != nullptr && part->kind != Expr::Kind::Forall && mentions_forall(part))
                {
                    err(part->loc,
                        "a quantifier in the `requires` of a `pure` function other than as a top-level `&&` conjunct (under `||` or in a `?:` arm: M8, record 0062 item 3)");
                }
            }
        }
        expr(*c.expr, ctx, false);
        no_ptr_ = saved;
        if (!c.expr->type.is_bool())
        {
            err(c.expr->loc, std::string("the ") + what + " clause is not a bool");
        }
    }

    // ---- quantifiers (record 0061 items 3, 5, 6 and 8; M4.5e1c part B: contracts only) ----

    // whether every quantifier of `e` was marked as a position
    bool all_marked(const Expr* e) const
    {
        if (e == nullptr)
        {
            return true;
        }
        if (e->kind == Expr::Kind::Forall)
        {
            return forall_ok_.count(e) != 0U;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (!all_marked(x))
            {
                return false;
            }
        }
        for (const Expr* x : e->args)
        {
            if (!all_marked(x))
            {
                return false;
            }
        }
        return true;
    }
    // a permission atom or an instance anywhere in `e`
    static bool mentions_resource(const Expr* e)
    {
        if (e == nullptr)
        {
            return false;
        }
        if (e->kind == Expr::Kind::Atom || e->kind == Expr::Kind::Instance)
        {
            return true;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (mentions_resource(x))
            {
                return true;
            }
        }
        for (const Expr* x : e->args)
        {
            if (mentions_resource(x))
            {
                return true;
            }
        }
        return false;
    }

    // whether the body of a quantifier reads a pointer, to an object or to a function (encode.cpp's forall_reads_pointer, mirrored)
    static bool forall_reads_pointer(const Expr* e)
    {
        if (e == nullptr)
        {
            return false;
        }
        if ((e->kind == Expr::Kind::Deref || e->kind == Expr::Kind::Field) && (e->type.is_ptr() || fn_int(e->type)))
        {
            return true;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (forall_reads_pointer(x))
            {
                return true;
            }
        }
        for (const Expr* x : e->args)
        {
            if (forall_reads_pointer(x))
            {
                return true;
            }
        }
        return false;
    }

    // whether `x` compares, converts or passes on a pointer's value; `address`: it stands where a load takes it or is itself a pointer argument (encode.cpp's
    // forall_uses_pointer, mirrored)
    static bool forall_uses_pointer(const Expr* x, bool address)
    {
        if (x == nullptr || x->kind == Expr::Kind::Null || x->kind == Expr::Kind::Const)
        {
            return false;
        }
        if (!address && (x->type.is_ptr() || fn_int(x->type)))
        {
            return true;
        }
        switch (x->kind)
        {
            case Expr::Kind::Deref:
            case Expr::Kind::MemberAddr:
            case Expr::Kind::StrLen:
                return forall_uses_pointer(x->a, true);
            // `a` the result and `b` the parameter whose string it points into
            case Expr::Kind::StrRest:
                return forall_uses_pointer(x->a, true) || forall_uses_pointer(x->b, true);
            case Expr::Kind::ElemAddr:
                return forall_uses_pointer(x->a, true) || forall_uses_pointer(x->b, false);
            case Expr::Kind::Cond:
                return forall_uses_pointer(x->a, false) || forall_uses_pointer(x->b, address) ||
                       forall_uses_pointer(x->c, address);
            case Expr::Kind::Convert:
            case Expr::Kind::ReportAt:
            case Expr::Kind::Old:
                return forall_uses_pointer(x->a, address);
            default:
                break;
        }
        for (const Expr* y : {x->a, x->b, x->c})
        {
            if (forall_uses_pointer(y, false))
            {
                return true;
            }
        }
        for (const Expr* y : x->args)
        {
            if (forall_uses_pointer(y, false))
            {
                return true;
            }
        }
        return false;
    }

    // whether `x` or a node below it is of `kind` (encode.cpp's forall_argument_holds, mirrored)
    static bool forall_argument_holds(const Expr* x, Expr::Kind kind)
    {
        if (x == nullptr)
        {
            return false;
        }
        if (x->kind == kind)
        {
            return true;
        }
        for (const Expr* y : {x->a, x->b, x->c})
        {
            if (forall_argument_holds(y, kind))
            {
                return true;
            }
        }
        for (const Expr* y : x->args)
        {
            if (forall_argument_holds(y, kind))
            {
                return true;
            }
        }
        return false;
    }

    // whether a pointer argument is an array member of a structure reached through a pointer (encode.cpp's forall_argument_through_pointer, mirrored)
    static bool forall_argument_through_pointer(const Expr* x)
    {
        bool member {false};
        while (x != nullptr && (x->kind == Expr::Kind::MemberAddr || x->kind == Expr::Kind::ElemAddr ||
                                x->kind == Expr::Kind::ReportAt || x->kind == Expr::Kind::Convert))
        {
            member = member || x->kind == Expr::Kind::MemberAddr;
            x = x->a;
        }
        return member && x != nullptr && x->type.is_ptr() && x->kind != Expr::Kind::AddrOf &&
               x->kind != Expr::Kind::GlobalAddr;
    }

    static bool mentions_forall(const Expr* e)
    {
        if (e == nullptr)
        {
            return false;
        }
        if (e->kind == Expr::Kind::Forall)
        {
            return true;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (mentions_forall(x))
            {
                return true;
            }
        }
        for (const Expr* x : e->args)
        {
            if (mentions_forall(x))
            {
                return true;
            }
        }
        return false;
    }
    static bool mentions_old(const Expr* e)
    {
        if (e == nullptr)
        {
            return false;
        }
        if (e->kind == Expr::Kind::Old)
        {
            return true;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (mentions_old(x))
            {
                return true;
            }
        }
        for (const Expr* x : e->args)
        {
            if (mentions_old(x))
            {
                return true;
            }
        }
        return false;
    }
    // The positive positions of a clause (item 3, record 0086 item 8): the clause itself, a conjunct, an operand of `||`, an arm of `?:`.  A quantifier on the left of `||`
    // is admitted where the right operand holds no quantifier, permission atom or instance (the encoder writes `!g ==> forall ...`, the right operand being `g`) and every
    // quantifier of the left operand is itself in a positive position.  Every other `Forall` is refused where `expr` meets it.
    // Record 0075 item 14 (question 597): `neg_ok` is true only at the root of the `ensures` clause of a read `pure` function (and through a `ToBool(BoolToInt(.))` round trip, which is no
    // position); every recursive call below drops it, so the one extra position is "the clause itself is exactly `L || !forall(...)`", never a conjunct, an arm or a nested operand.
    // `contract`: the clause is a `requires` or an `ensures`.  `opened`: the position is one that record 0086 item 8 opens (on the left of `||` anywhere; outside a
    // contract also on the right of `||` and in an arm): such a quantifier goes into `forall_opened_` as well
    void mark_forall_positions(const Expr* e, bool contract, bool neg_ok = false, bool opened = false)
    {
        if (e == nullptr)
        {
            return;
        }
        switch (e->kind)
        {
            case Expr::Kind::Forall:
                forall_ok_.insert(e);
                if (opened)
                {
                    forall_opened_.insert(e);
                }
                return;
            case Expr::Kind::Binary:
                if (e->bop == BinaryOp::LAnd)
                {
                    mark_forall_positions(e->a, contract, false, opened);
                    mark_forall_positions(e->b, contract, false, opened);
                }
                else if (e->bop == BinaryOp::LOr)
                {
                    // the quantifier on one side of a disjunction is `!g ==> forall`, `g` the other side
                    if (mentions_forall(e->a))
                    {
                        if (!mentions_forall(e->b) && !mentions_resource(e->b))
                        {
                            mark_forall_positions(e->a, contract, false, true);
                        }
                        if (!all_marked(e->a))
                        {
                            err(e->loc,
                                "a quantifier on the left of `||` beside a second quantifier, an atom or an instance on the right, or under `!` or `==` on the left (record 0086 item 8: M8)");
                        }
                        return;
                    }
                    const Expr* not_node {nullptr};
                    if (neg_ok && negated_forall(e->b, &not_node) != nullptr)
                    {
                        // `L || !forall(...)`: the `!` node is the position (`forall_node` accepts the quantifier under exactly this node); the quantifier is not in `forall_ok_`
                        neg_ok_nodes_.insert(not_node);
                        return;
                    }
                    mark_forall_positions(e->b, contract, false, opened || !contract);
                }
                return;
            case Expr::Kind::Cond:
                mark_forall_positions(e->b, contract, false, opened || !contract);
                mark_forall_positions(e->c, contract, false, opened || !contract);
                return;
            case Expr::Kind::ToBool:
                // C's `&&` is an `int`: `ToBool(BoolToInt(x))` is `x`, in the same position
                if (e->a != nullptr && e->a->kind == Expr::Kind::BoolToInt && e->a->a != nullptr &&
                    e->a->a->type.is_bool())
                {
                    mark_forall_positions(e->a->a, contract, neg_ok, opened);
                }
                return;
            default:
                return;
        }
    }
    // A `T *` parameter given the decay of a named array of `T`: the argument `AddrOf(a)` has type `Ptr(Array(T, N))` (record 0061 item 3, Part C).
    bool array_decay_of(const Type& param, const Expr& arg) const
    {
        const Type* at {arg.kind == Expr::Kind::MemberAddr ? array_of_member(arg) : array_of_named(&arg)};
        return param.is_ptr() && param.pointee != nullptr && at != nullptr && at->element != nullptr &&
               *at->element == *param.pointee;
    }
    // The array type a named array's address names: `AddrOf` of an array local, or (decision 0063 item 7) `GlobalAddr` of a global or `static` array; null for anything else
    static const Type* array_of_named(const Expr* a)
    {
        if (a == nullptr)
        {
            return nullptr;
        }
        if (a->kind == Expr::Kind::AddrOf && a->var != nullptr && a->var->type.is_array())
        {
            return &a->var->type;
        }
        if (a->kind == Expr::Kind::GlobalAddr && a->global != nullptr && a->global->type.is_array())
        {
            return &a->global->type;
        }
        return nullptr;
    }
    // The base a quantifier's body subscripts in a loop invariant or a `check` (record 0061 item 3): a pointer variable that is not address-taken, or the address of a named local
    // array (its decay).
    static bool forall_loop_base(const Expr* a)
    {
        if (a == nullptr)
        {
            return false;
        }
        if (a->kind == Expr::Kind::Local)
        {
            return a->var != nullptr && a->type.is_ptr() && !a->var->address_taken;
        }
        return array_of_named(a) != nullptr;
    }
    // The root of a quantifier's pointer argument (record 0065 item 10): `p + c` and `&p[c]` (an element address of the Add or Subscript form) are `p` at an offset, anything else is its own root.
    static const Expr* forall_arg_root(const Expr* x)
    {
        return x != nullptr && x->kind == Expr::Kind::ElemAddr && x->elem_form != ElemForm::Sub && x->a != nullptr
                   ? x->a
                   : x;
    }
    // Record 0082 item 6: the array type of the address of an array member of scalars (`MemberAddr` of an array of bools, integers, enumerations or pointers), or null.
    const Type* array_of_member(const Expr& a) const
    {
        if (!member_array_base(&a) || a.type.pointee->element == nullptr)
        {
            return nullptr;
        }
        const Type& element {*a.type.pointee->element};
        return element.is_bool() || element.is_int() || accepted_pointer(element) ? &*a.type.pointee : nullptr;
    }
    // A named global or local array, not `const` as a whole, of structures with a `const` leaf (record 0078 item 10): the forms Part E opens.  A `const` array is none
    bool mutable_const_member_array(const Expr& a) const
    {
        const Type* t {array_of_named(&a)};
        if (t == nullptr || t->element == nullptr || !t->element->is_struct() || !has_const_leaf(*t->element))
        {
            return false;
        }
        if (a.kind == Expr::Kind::GlobalAddr)
        {
            return a.global != nullptr && !a.global->read_only;
        }
        return a.var != nullptr && (!a.var->frozen || a.var->frozen_members);
    }

    // Record 0082 item 6: whether `root`, the node under the member steps of an array member, is an object whose member array a contract or a loop invariant and a
    // `check` (`contract` false) takes.  Each root by name: a loaded pointer, the result, an element of an array and any other node is none.
    static bool member_array_root(const Expr& root, bool contract)
    {
        const bool struct_pointer {root.type.is_ptr() && root.type.pointee != nullptr &&
                                   root.type.pointee->is_struct()};
        switch (root.kind)
        {
            case Expr::Kind::Formal:
                return contract && struct_pointer;
            case Expr::Kind::GlobalAddr:
                // a `static` local structure has no name in a contract
                return root.global != nullptr && root.global->type.is_struct() && !root.global->read_only &&
                       (!contract || root.global->owner == nullptr);
            case Expr::Kind::AddrOf:
                // a local whose `const` members alone are frozen (record 0078 item 10) holds its other cells at `write`; a whole-frozen one is no root
                return !contract && root.var != nullptr && root.var->type.is_struct() &&
                       (!root.var->frozen || root.var->frozen_members);
            case Expr::Kind::Local:
                return !contract && root.var != nullptr && struct_pointer && !root.var->address_taken;
            default:
                return false;
        }
    }
    // Record 0078 item 10: whether some member step of the chain `a` names a `const` member (the leaf stands at the half, so it is no array argument: record 0082 item 6).  True too
    // where a step's structure or number cannot be read (fail closed)
    static bool through_const_member(const Expr& a)
    {
        for (const Expr* x {&a}; x != nullptr && x->kind == Expr::Kind::MemberAddr; x = x->a)
        {
            const Expr* const b {x->a};
            if (b == nullptr || !b->type.is_ptr() || b->type.pointee == nullptr || !b->type.pointee->is_struct() ||
                x->index < 0 || static_cast<size_t>(x->index) >= b->type.pointee->struct_type->members.size() ||
                b->type.pointee->struct_type->members[static_cast<size_t>(x->index)].is_const)
            {
                return true;
            }
        }
        return false;
    }
    // Record 0082 items 6 and 7 (M4.5e3 session 4): whether `a` is a whole array that a quantifier or a `pure` application takes in `ctx` beyond the named arrays of code
    // (`array_of_named`).  Positive identification, each root by name, in a function that is no `pure` function and no predicate, in a `requires`, an `ensures`, a loop
    // invariant or a `check` (no `CERASTES_KEEPS` condition and no `do ... while (0)` invariant).  An array member of scalars (item 6): `member_array_root`.  A named
    // global array (item 7): in a `requires` or an `ensures`, not `const`, of scalars or of structures.  The argument is the array's own address: an offset (`&g[1]`,
    // `p->a + 1`) is no such argument.
    bool array_argument(const Expr& a, Ctx ctx) const
    {
        const bool contract {ctx == Ctx::Requires || ctx == Ctx::Ensures};
        const bool code {ctx == Ctx::Annot && ((in_invariant_ && !in_keeps_) || in_check_)};
        if (fn_ == nullptr || fn_->pure || fn_->predicate || (!contract && !code))
        {
            return false;
        }
        if (a.kind == Expr::Kind::MemberAddr)
        {
            const Expr* const root {member_chain_root(&a)};
            return array_of_member(a) != nullptr && root != nullptr && member_array_root(*root, contract) &&
                   !through_const_member(a);
        }
        if (!contract || a.kind != Expr::Kind::GlobalAddr || a.global == nullptr || !a.global->type.is_array() ||
            a.global->read_only || a.global->owner != nullptr || !a.type.is_ptr() || a.type.pointee == nullptr ||
            !a.type.pointee->is_array() || a.type.pointee->element == nullptr)
        {
            return false;
        }
        const Type& element {*a.type.pointee->element};
        return element.is_bool() || element.is_int() || element.is_struct() || accepted_pointer(element);
    }
    // Record 0082 item 10: how the quantified `requires` clauses of `g` take its parameter `k`, which an application gives a whole array.  The clause is the quantifier
    // it would be at the site (nothing walks it again there): `Bare` where each argument of such a quantifier that mentions the parameter is the parameter itself and no
    // read of it in the body is one that a written quantifier over such an array refuses.  Refused: `*a` and `a->m`; in a `check` (`in_check`), also every read at an
    // index that leaves the bound variable out (`a[0]`: record 0061 item 10, the rows are per read class).
    enum class WholeArrayUse
    {
        Bare,
        Computed,
        Dereferenced,
        Unindexed,
    };
    // How a subtree of the body of the quantifier `bound_id` reads its pointer argument `j`: `Bare` where each read of it is one the site takes.
    static WholeArrayUse whole_array_reads(const Expr* e, int bound_id, int j, bool in_check)
    {
        if (e == nullptr)
        {
            return WholeArrayUse::Bare;
        }
        if (const BoundRead read {bound_read(*e, bound_id)};
            read.arg != nullptr && read.arg->arg_index == j && read_not_indexed_by_bound(read))
        {
            if (read.elem == nullptr)
            {
                return WholeArrayUse::Dereferenced;
            }
            if (in_check)
            {
                return WholeArrayUse::Unindexed;
            }
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (const WholeArrayUse use {whole_array_reads(x, bound_id, j, in_check)}; use != WholeArrayUse::Bare)
            {
                return use;
            }
        }
        for (const Expr* x : e->args)
        {
            if (const WholeArrayUse use {whole_array_reads(x, bound_id, j, in_check)}; use != WholeArrayUse::Bare)
            {
                return use;
            }
        }
        return WholeArrayUse::Bare;
    }
    // every quantifier anywhere under `e`, one clause of the callee
    static WholeArrayUse whole_array_use_in(const Expr* e, int k, bool in_check)
    {
        if (e == nullptr)
        {
            return WholeArrayUse::Bare;
        }
        if (e->kind == Expr::Kind::Forall)
        {
            for (size_t j {0U}; j < e->args.size(); ++j)
            {
                const Expr* const x {e->args[j]};
                if (!mentions_formal(x, k))
                {
                    continue;
                }
                if (x->kind != Expr::Kind::Formal)
                {
                    return WholeArrayUse::Computed;
                }
                if (const WholeArrayUse use {whole_array_reads(e->a, e->bound_id, static_cast<int>(j), in_check)};
                    use != WholeArrayUse::Bare)
                {
                    return use;
                }
            }
            return WholeArrayUse::Bare;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (const WholeArrayUse use {whole_array_use_in(x, k, in_check)}; use != WholeArrayUse::Bare)
            {
                return use;
            }
        }
        for (const Expr* x : e->args)
        {
            if (const WholeArrayUse use {whole_array_use_in(x, k, in_check)}; use != WholeArrayUse::Bare)
            {
                return use;
            }
        }
        return WholeArrayUse::Bare;
    }
    static WholeArrayUse whole_array_use(const Function& g, int k, bool in_check)
    {
        for (const Clause& c : g.requires_)
        {
            if (const WholeArrayUse use {whole_array_use_in(c.expr, k, in_check)}; use != WholeArrayUse::Bare)
            {
                return use;
            }
        }
        return WholeArrayUse::Bare;
    }
    // Record 0065 item 10's rule on a quantifier body whose pointer argument is at an offset (`p + c`, `&p[c]`): a read of the argument that the bound variable does not index
    // (`*a`, `a[0]`) is refused.  `read` is the matcher's answer for the read (`bound_read`); the rule of a written quantifier (`forall_shape`).  A callee's quantified
    // clause at a `pure` application is not walked: an application at an offset of a function whose contract holds one is refused whole (`apply`, question 543).
    static bool read_not_indexed_by_bound(const BoundRead& read)
    {
        return read.kind == BoundRead::Kind::Unindexed;
    }
    // Record 0082 items 1 and 2: whether `e`, a `Deref` under a quantifier's binder that is no `p[e]` and no `*p`, reads a member of an element of a pointer argument (`p[i].x`,
    // `p[i - 1].t.x`, `p[r].x`, `p->x`), where this is built: the `requires` and `ensures`, a loop invariant and a `check` of a function that is no `pure` function and no predicate.  Positive identification:
    // a class read or an unindexed read of the matcher behind member steps; the argument a pointer to a structure that decision 0064 item 2 accepts as a range's element
    // (array members of scalars standing directly in it, no `owning` or `ref_to_uninit` member); each step but the last a structure nested by value, the last a leaf (a bool,
    // an integer, an enumeration or a pointer) of the read's own type.  The pointer argument itself is `forall_shape`'s.
    bool forall_member_read(const Expr& e, Ctx ctx) const
    {
        // a loop invariant (not a `CERASTES_KEEPS` condition, which is checked as one) or a `check`
        const bool loop_or_check {ctx == Ctx::Annot && ((in_invariant_ && !in_keeps_) || in_check_)};
        if ((ctx != Ctx::Requires && ctx != Ctx::Ensures && !loop_or_check) || fn_ == nullptr || fn_->pure ||
            fn_->predicate)
        {
            return false;
        }
        const BoundRead read {bound_read(e, cur_forall_->bound_id)};
        if ((read.kind != BoundRead::Kind::Class && read.kind != BoundRead::Kind::Unindexed) || read.path.empty())
        {
            return false;
        }
        const Type& pointer {read.arg->type};
        if (!pointer.is_ptr() || pointer.pointee == nullptr || !pointer.pointee->is_struct())
        {
            return false;
        }
        const StructType* st {pointer.pointee->struct_type};
        if (st == nullptr || structs_.count(st) == 0U || !element_arrays_direct_scalars(*st) || struct_has_marked(*st))
        {
            return false;
        }
        const Type* member {nullptr};
        for (const int step : read.path)
        {
            if (member != nullptr)
            {
                st = member->is_struct() ? member->struct_type : nullptr;
            }
            if (st == nullptr || step < 0 || static_cast<size_t>(step) >= st->members.size())
            {
                return false;
            }
            member = &st->members[static_cast<size_t>(step)].type;
        }
        return (member->is_bool() || member->is_int() || member->is_ptr()) && *member == e.type;
    }
    // The leaf paths the class reads of a subtree hold, by read class (record 0082 item 3; an element read of a scalar has the empty path).
    void forall_leaves_in(const Expr& q, const Expr* e,
                          std::map<std::pair<int, long long>, std::set<std::vector<int>>>& out) const
    {
        if (e == nullptr)
        {
            return;
        }
        if (const BoundRead read {bound_read(*e, q.bound_id)}; read.kind == BoundRead::Kind::Class)
        {
            out[{read.arg->arg_index, read.c}].insert(read.path);
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            forall_leaves_in(q, x, out);
        }
        for (const Expr* x : e->args)
        {
            forall_leaves_in(q, x, out);
        }
    }
    // Record 0082 item 3 (question 1970): a clause carries one trigger set for each choice of one leaf for each binder, at most 8 (the states are not counted).  The encoder
    // reports it first (`unsupported_annotation`); this is the backstop.
    void forall_trigger_sets(const Expr& q)
    {
        std::map<std::pair<int, long long>, std::set<std::vector<int>>> leaves;
        forall_leaves_in(q, q.a, leaves);
        size_t sets {1U};
        for (const auto& cls : leaves)
        {
            sets *= cls.second.size();
            if (sets > 8U)
            {
                err(q.loc,
                    "a quantifier whose clause needs more than 8 trigger sets, one for each choice of a member read for each of its read classes (record 0082 item 3; M8)");
                return;
            }
        }
    }
    // The shape rules of items 3 and 6 on the body of `q` (the read classes), after `expr` checked every node.  `loop_site`: a loop invariant or a `check`, whose bases are variables.
    void forall_shape(const Expr& q, const Expr* e, std::set<std::pair<int, long long>>& classes, bool loop_site)
    {
        if (e == nullptr)
        {
            return;
        }
        if (loop_site && e->kind == Expr::Kind::ElemAddr)
        {
            err(e->loc,
                "the address of an element used as a value in the body of a quantifier (record 0061 item 4: only `p[e]` is read there)");
            return;
        }
        if (e->kind == Expr::Kind::ForallArg && e->type.is_ptr() && e->bound_id == q.bound_id && e->arg_index >= 0 &&
            static_cast<size_t>(e->arg_index) < q.args.size() && q.args[static_cast<size_t>(e->arg_index)] != nullptr &&
            forall_arg_root(q.args[static_cast<size_t>(e->arg_index)]) != q.args[static_cast<size_t>(e->arg_index)])
        {
            err(e->loc,
                "a pointer argument at an offset (`p + c`, `&p[c]`) used as a value in the body of a quantifier (record 0065 item 10: a pointer argument is only read through, `a[i + c]`; M8)");
            return;
        }
        if (loop_site && e->kind == Expr::Kind::ForallArg && e->type.is_ptr())
        {
            err(e->loc,
                "a pointer argument used as a value in the body of a quantifier (record 0061 item 4: a pointer is only read through; M8, record 0065 item 1)");
            return;
        }
        // the invariant of a `do ... while (0)` is lowered as a `check` is and has its refusals (record 0086 item 8 (c))
        if (loop_site && e->kind == Expr::Kind::Deref && e->type.is_ptr() && (in_check_ || in_once_invariant_))
        {
            err(e->loc,
                e->a != nullptr && e->a->kind == Expr::Kind::MemberAddr
                    ? "a pointer member (`p[i].next`) read under a quantifier in a `check` (record 0082 item 2: the check's rows read integers and booleans; M8)"
                    : "a quantifier in a `check` over pointer elements (record 0061 item 10: the check's rows read integers and booleans; M8)");
            return;
        }
        if (e->kind == Expr::Kind::Deref && e->a != nullptr)
        {
            // record 0082 item 3: what the read is comes from the one matcher; `read.arg` is set for a read through a pointer argument of `q` (`Class`, `Unindexed`,
            // `BadIndex`).  An address that names the bound variable and is none of those is refused where `expr` meets the read.
            const BoundRead read {bound_read(*e, q.bound_id)};
            if (read.arg != nullptr)
            {
                const size_t k {static_cast<size_t>(read.arg->arg_index)};
                // record 0065 item 10 (Part C4): the argument may be `&p[c]` or `p + c` over a base the position accepts; the base is its ROOT (`forall_arg_root`)
                const Expr* const root {k < q.args.size() ? forall_arg_root(q.args[k]) : nullptr};
                const bool array_arg {k < q.args.size() && forall_array_args_.count(q.args[k]) != 0U};
                const bool bad_base {
                    k >= q.args.size() || q.args[k] == nullptr ||
                    (!array_arg && (loop_site ? !forall_loop_base(root) : root->kind != Expr::Kind::Formal))};
                const bool at_offset {!bad_base && root != q.args[k]};
                if (at_offset && read_not_indexed_by_bound(read))
                {
                    err(e->loc,
                        "a read the bound variable does not index (`*a` or `a[c]`), under a quantifier whose pointer argument is at an offset (`p + c`, `&p[c]`: record 0065 item 10 builds the reads the bound variable indexes; M8)");
                }
                // record 0082 items 6 and 7: `*a` of a whole array that the contract takes is refused as in code
                else if ((loop_site || array_arg) && read.elem == nullptr && !bad_base &&
                         root->kind != Expr::Kind::Local)
                {
                    err(e->loc,
                        "`*p` in the body of a quantifier of an array argument (record 0061 item 3: write `p[0]`; M8, record 0065 item 1)");
                }
                else if (bad_base)
                {
                    err(e->loc,
                        loop_site
                            ? "an element read under a quantifier whose pointer argument is not a pointer variable or parameter, a named array or an array member of scalars, or `&a[c]` or `a + c` over one of them (record 0061 item 3, record 0065 item 10, record 0082 items 6 and 7; a loaded pointer is M8's)"
                            : "an element read under a quantifier whose pointer argument is not a pointer parameter, or `&p[c]` or `p + c` over one (record 0061 item 1, record 0065 item 10; any other base that is not a pointer parameter is M8's, item 1)");
                }
                // record 0082 item 1: in a loop invariant an element of a pointer VARIABLE is framed by the places of a range over structures that the function holds, so the
                // variable is a parameter's copy with such a range in `requires` (the predicate of the unquantified `p[e].x`, decision 0064 item 10).  A heap array of
                // structures, and a local alias of a parameter, are not framed.  A `check` asks Silicon for the permission itself and takes every pointer a scalar element does.
                else if (in_invariant_ && !read.path.empty() && read.elem != nullptr &&
                         root->kind == Expr::Kind::Local &&
                         !(root->var->is_param_copy && fn_ != nullptr &&
                           holds_struct_range_on(*fn_, root->var->param_index)))
                {
                    err(e->loc,
                        "a member read under a quantifier in a loop invariant through a pointer that is no parameter with a range over structures in the function's `requires` (record 0082 item 1: a heap array of structures is not framed in a loop; M8)");
                }
                else if (loop_site && (in_check_ || in_once_invariant_) && read.kind == BoundRead::Kind::Unindexed)
                {
                    err(e->loc,
                        in_once_invariant_
                            ? "a read the bound variable does not index, in a quantifier of the invariant of a `do ... while (0)` (record 0061 item 10: the rows are per read class; M8)"
                            : "a read the bound variable does not index, in a quantifier of a `check` (record 0061 item 10: the rows are per read class; M8)");
                }
                else if (read.kind == BoundRead::Kind::BadIndex)
                {
                    err(read.elem->b->loc,
                        "an index that names the bound variable in another form than `i`, `i + c` or `i - c` (record 0061 item 6; M8)");
                }
                else if (read.kind == BoundRead::Kind::Class)
                {
                    classes.insert({read.arg->arg_index, read.c});
                }
                // the element address is this read's own, and so are the member steps over it: walk the index, not the nodes
                if (read.elem != nullptr)
                {
                    forall_shape(q, read.elem->b, classes, loop_site);
                }
                return;
            }
            if (e->a->kind == Expr::Kind::ElemAddr)
            {
                // the element address is this read's own: walk its parts, not the node
                if (e->a->a == nullptr || e->a->a->kind != Expr::Kind::ForallArg)
                {
                    forall_shape(q, e->a->a, classes, loop_site);
                }
                forall_shape(q, e->a->b, classes, loop_site);
                return;
            }
            if (e->a->kind == Expr::Kind::ForallArg)
            {
                return; // `*p` of a pointer argument: its base is this read's own
            }
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            forall_shape(q, x, classes, loop_site);
        }
        for (const Expr* x : e->args)
        {
            forall_shape(q, x, classes, loop_site);
        }
    }
    // The read classes a subtree mentions (record 0061 item 6): the (pointer argument, constant) of every read the bound variable indexes.  A class is a SLOT class
    // (record 0082 item 3): the leaf path of a read is no part of the key, so two leaves of one element are one class.
    void forall_classes_in(const Expr& q, const Expr* e, std::set<std::pair<int, long long>>& out) const
    {
        if (e == nullptr)
        {
            return;
        }
        if (const BoundRead read {bound_read(*e, q.bound_id)}; read.kind == BoundRead::Kind::Class)
        {
            out.insert({read.arg->arg_index, read.c});
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            forall_classes_in(q, x, out);
        }
        for (const Expr* x : e->args)
        {
            forall_classes_in(q, x, out);
        }
    }
    // A quantifier with several read classes: the rows of `f__wf` are one per class over that class's own binder, so no obligation may mention two classes (item 7).  The path of
    // an obligation (the left operand of `&&`, `||`, the condition of `?:`) reads no memory, and a node that computes a value (arithmetic, a conversion) holds the reads of one class.
    // The first read class in the lowering's traversal order (`fq_collect`): the class whose binder the untagged obligations of a loop invariant or a `check` are rows of.
    void forall_first_class(const Expr& q, const Expr* e, std::pair<int, long long>& out, bool& found) const
    {
        if (e == nullptr || found)
        {
            return;
        }
        if (const BoundRead read {bound_read(*e, q.bound_id)}; read.kind == BoundRead::Kind::Class)
        {
            out = {read.arg->arg_index, read.c};
            found = true;
            return;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            forall_first_class(q, x, out, found);
        }
        for (const Expr* x : e->args)
        {
            forall_first_class(q, x, out, found);
        }
    }
    // Record 0075 item 1's exception (F1): a conversion that keeps every value (`dec::value_preserving`, the condition under which the lowering emits no `conversion` row and lowers the
    // conversion to its operand) whose operand is itself a plain element read of a pointer argument at an index `forall_classes_in` counts (`b[k]`, `b[k + 1]`): C's promotion of a
    // character or `short` element to `int`.  The operand must be the read node: a conversion of a conversion, of arithmetic or of a `ReportAt` is not this shape.
    bool forall_widened_read(const Expr& q, const Expr& e) const
    {
        if (e.kind != Expr::Kind::Convert || e.a == nullptr || !e.type.is_int() || !e.a->type.is_int() ||
            e.type.int_type == nullptr || e.a->type.int_type == nullptr ||
            !dec::value_preserving(*e.type.int_type, *e.a->type.int_type))
        {
            return false;
        }
        return bound_read(*e.a, q.bound_id).kind == BoundRead::Kind::Class;
    }
    // `loop_site` (a loop invariant or a `check`, question 261): the obligations of arithmetic are rows of the first class's binder, so arithmetic over the read of any other class
    // is refused there (contracts route each obligation to its class by its ghost applications); a value-preserving conversion of a plain read is not arithmetic (`forall_widened_read`).
    void forall_multi_class(const Expr& q, const Expr* e, bool loop_site = false)
    {
        if (e == nullptr)
        {
            return;
        }
        const char* why {nullptr};
        std::set<std::pair<int, long long>> in;
        std::pair<int, long long> first {-1, 0};
        bool have_first {false};
        if (loop_site)
        {
            forall_first_class(q, q.a, first, have_first);
        }
        const auto other_class = [&]()
        {
            return loop_site && in.size() == 1U && *in.begin() != first;
        };
        switch (e->kind)
        {
            case Expr::Kind::Binary:
                if (e->bop == BinaryOp::LAnd || e->bop == BinaryOp::LOr)
                {
                    if (reads_heap(*e->a))
                    {
                        why = "a guard that reads memory";
                    }
                }
                else if (e->bop != BinaryOp::Lt && e->bop != BinaryOp::Le && e->bop != BinaryOp::Gt &&
                         e->bop != BinaryOp::Ge && e->bop != BinaryOp::Eq && e->bop != BinaryOp::Ne)
                {
                    forall_classes_in(q, e, in);
                    if (in.size() > 1U)
                    {
                        why = "arithmetic over the reads of two classes";
                    }
                    else if (other_class())
                    {
                        why =
                            "arithmetic over the read of a class other than the first, in a loop invariant or a `check`";
                    }
                }
                break;
            case Expr::Kind::Cond:
                if (reads_heap(*e->a))
                {
                    why = "a `?:` condition that reads memory";
                }
                break;
            case Expr::Kind::Unary:
            case Expr::Kind::Convert:
                forall_classes_in(q, e, in);
                if (in.size() > 1U)
                {
                    why = "a computation over the reads of two classes";
                }
                else if (other_class() && !forall_widened_read(q, *e))
                {
                    why =
                        "a computation over the read of a class other than the first, in a loop invariant or a `check`";
                }
                break;
            default:
                break;
        }
        if (why != nullptr)
        {
            err(e->loc,
                std::string(why) +
                    " in a quantifier with several read classes (record 0061 item 7: each obligation row is over one class's binder; M8)");
            return;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            forall_multi_class(q, x, loop_site);
        }
        for (const Expr* x : e->args)
        {
            forall_multi_class(q, x, loop_site);
        }
    }
    // ---- a trailing argument of a quantifier that reads memory (record 0082 item 8; M4.5e3 Part A1) ----

    // Where one is taken: the `requires` and `ensures` of a function, a loop invariant and a `check`; not in a `pure` function or a predicate, not in the contract of a
    // function-pointer type (its two synthesized functions), not in a `CERASTES_KEEPS` condition.
    bool memory_argument_site(Ctx ctx) const
    {
        if (fn_ == nullptr || fn_->pure || fn_->predicate || fn_->fn_dispatch != nullptr || fn_->fn_ext != nullptr)
        {
            return false;
        }
        return ctx == Ctx::Requires || ctx == Ctx::Ensures ||
               (ctx == Ctx::Annot && ((in_invariant_ && !in_keeps_) || in_check_));
    }
    // What such an argument is made of: a value computed from reads and the other values of the site.  Each kind by name, any other is refused.  Which addresses
    // the reads may have, and which of these nodes the site takes at all, are `expr`'s rules, the same as outside a quantifier.
    static bool memory_argument_nodes(const Expr* e)
    {
        if (e == nullptr)
        {
            return true;
        }
        switch (e->kind)
        {
            // values
            case Expr::Kind::Const:
            case Expr::Kind::Local:
            case Expr::Kind::Formal:
            case Expr::Kind::Result:
            case Expr::Kind::Unary:
            case Expr::Kind::Binary:
            case Expr::Kind::Cond:
            case Expr::Kind::Convert:
            case Expr::Kind::ToBool:
            case Expr::Kind::BoolToInt:
            case Expr::Kind::ReportAt:
            case Expr::Kind::Field:
            // a read, and the parts of its address
            case Expr::Kind::Deref:
            case Expr::Kind::MemberAddr:
            case Expr::Kind::ElemAddr:
            case Expr::Kind::AddrOf:
            case Expr::Kind::GlobalAddr:
            case Expr::Kind::Null:
                break;
            default:
                return false;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (!memory_argument_nodes(x))
            {
                return false;
            }
        }
        return std::all_of(e->args.begin(), e->args.end(),
                           [](const Expr* x)
                           {
                               return memory_argument_nodes(x);
                           });
    }
    // Whether the address `a` is computed from a value the site has without a load: a pointer parameter's own value, the own value of a pointer variable whose address is not
    // taken, the result, or a named object; member and element steps over one of them, and a `?:` between two of them, load nothing.  Each by name, any other base
    // is taken for a load.
    static bool own_address(const Expr* a)
    {
        while (a != nullptr && (a->kind == Expr::Kind::MemberAddr || a->kind == Expr::Kind::ElemAddr ||
                                a->kind == Expr::Kind::ReportAt))
        {
            a = a->a;
        }
        if (a == nullptr)
        {
            return false;
        }
        switch (a->kind)
        {
            case Expr::Kind::Cond:
                return own_address(a->b) && own_address(a->c);
            case Expr::Kind::Formal:
            case Expr::Kind::Result:
            case Expr::Kind::AddrOf:
            case Expr::Kind::GlobalAddr:
                return true;
            case Expr::Kind::Local:
                return a->var != nullptr && !a->var->address_taken;
            default:
                return false;
        }
    }
    // Whether a read in `e`, at any depth, goes through a loaded pointer (question 1987): the address of one of its `Deref`s is not `own_address`.
    static bool reads_through_load(const Expr* e)
    {
        if (e == nullptr)
        {
            return false;
        }
        if (e->kind == Expr::Kind::Deref && !own_address(e->a))
        {
            return true;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (reads_through_load(x))
            {
                return true;
            }
        }
        return std::any_of(e->args.begin(), e->args.end(),
                           [](const Expr* x)
                           {
                               return reads_through_load(x);
                           });
    }
    // Whether the address of a `const` object of static storage stands anywhere in `e` (question 1971).
    static bool names_read_only_object(const Expr* e)
    {
        if (e == nullptr)
        {
            return false;
        }
        if (e->kind == Expr::Kind::GlobalAddr && e->global != nullptr && e->global->read_only)
        {
            return true;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            if (names_read_only_object(x))
            {
                return true;
            }
        }
        return std::any_of(e->args.begin(), e->args.end(),
                           [](const Expr* x)
                           {
                               return names_read_only_object(x);
                           });
    }
    // Why the argument `x`, which reads memory and holds no `old`, is not taken in `ctx`; null where it is.
    const char* memory_argument_problem(const Expr& x, Ctx ctx) const
    {
        if (x.type.is_ptr())
        {
            return "a pointer argument of a quantifier that reads memory (record 0082 item 8: only an argument that is no pointer may read memory; M8)";
        }
        if (!memory_argument_site(ctx))
        {
            return "a trailing argument of a quantifier that reads memory in the contract of a `pure` function, a predicate or a function-pointer type, or in a `CERASTES_KEEPS` condition (record 0082 item 8; M8)";
        }
        if (!memory_argument_nodes(&x))
        {
            return "a trailing argument of a quantifier that reads memory and holds an application, a call, an atom, a quantifier or another specification form (record 0082 item 8; M8)";
        }
        if (reads_through_load(&x))
        {
            return "a trailing argument of a quantifier that reads through a loaded pointer (`s->hdr->len`, `*s->np`, `**pp`, a global pointer's `gp->n`: record 0082 item 8, question 1987; M8)";
        }
        if (names_read_only_object(&x))
        {
            return "a trailing argument of a quantifier that reads a `const` object of static storage (record 0082 item 8, question 1971; M8)";
        }
        return nullptr;
    }
    // The body uses a parameter whose argument reads memory as a value only: never in an index (the offset of an element address, at any depth and through whatever
    // stands between) and never under `old`, so no place, no tie and no entry read is formed over it.  Each node of a body by name, any other is refused.
    void memory_argument_uses(const Expr& q, const Expr* e, const std::set<int>& memory, bool index, bool old)
    {
        if (e == nullptr)
        {
            return;
        }
        switch (e->kind)
        {
            case Expr::Kind::ForallArg:
                if (e->bound_id != q.bound_id || memory.count(e->arg_index) == 0U)
                {
                    return;
                }
                if (index)
                {
                    err(e->loc,
                        "a trailing argument of a quantifier reads memory for a parameter that the body uses in an index (record 0082 item 8; M8)");
                }
                else if (old)
                {
                    err(e->loc,
                        "a trailing argument of a quantifier reads memory for a parameter that the body uses under `cerastes_old` (record 0082 item 8; M8)");
                }
                return;
            case Expr::Kind::ElemAddr:
                memory_argument_uses(q, e->a, memory, index, old);
                memory_argument_uses(q, e->b, memory, true, old);
                return;
            case Expr::Kind::Old:
                memory_argument_uses(q, e->a, memory, index, true);
                return;
            case Expr::Kind::Const:
            case Expr::Kind::Bound:
            case Expr::Kind::Null:
            case Expr::Kind::Unary:
            case Expr::Kind::Binary:
            case Expr::Kind::Cond:
            case Expr::Kind::Convert:
            case Expr::Kind::ToBool:
            case Expr::Kind::BoolToInt:
            case Expr::Kind::ReportAt:
            case Expr::Kind::Deref:
            case Expr::Kind::MemberAddr:
                break;
            default:
                err(e->loc,
                    "a construct in the body of a quantifier with an argument that reads memory whose uses of that argument are not judged (record 0082 item 8)");
                return;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            memory_argument_uses(q, x, memory, index, old);
        }
        for (const Expr* x : e->args)
        {
            memory_argument_uses(q, x, memory, index, old);
        }
    }

    void forall_node(const Expr& e, Ctx ctx)
    {
        if (cur_forall_ != nullptr)
        {
            err(e.loc, "a quantifier inside a quantifier (record 0061 item 3: a nested `forall` is M8's)");
            return;
        }
        const bool loop_site {ctx == Ctx::Annot && (in_invariant_ || in_once_invariant_ || in_check_)};
        if (ctx != Ctx::Requires && ctx != Ctx::Ensures && !loop_site)
        {
            err(e.loc,
                "a quantifier outside the `requires` and `ensures` of a function, a loop invariant and a `check` (record 0061 item 3: not in a measure, a constant or code)");
            return;
        }
        // record 0075 item 14: the quantifier under the one accepted `!` (`accepted_neg_forall_`, set by `expr` at the `Unary` node `mark_forall_positions` recorded), in an `ensures` only
        const bool neg_accepted {ctx == Ctx::Ensures && &e == accepted_neg_forall_ && cur_forall_ == nullptr};
        if (forall_ok_.count(&e) == 0U && !neg_accepted)
        {
            if (loop_site)
            {
                err(e.loc,
                    "a quantifier in a loop invariant or a `check` that is not a top-level conjunct, an operand of `||` or an arm of `?:` (record 0086 item 8: under `!`, as an operand of `==` or of arithmetic, in a condition, in a guard or in a measure: M8)");
                return;
            }
            err(e.loc,
                "a quantifier in a position that is not positive (record 0086 item 8: a conjunct of a clause, an operand of `||`, an arm of `?:`; under `!`, as an operand of `==` or arithmetic, in a `?:` condition, in a guard, under `old`, in a measure: M8)");
            return;
        }
        // record 0086 item 8 (question 2235; the encoder's refusal, repeated): in a position that the item opens, and so in the invariant of a `do ... while (0)` as a whole,
        // the body reads no pointer.  It may only compare one, and a loop invariant accepts that comparison with a pointer whose object has ended
        if ((in_once_invariant_ || forall_opened_.count(&e) != 0U) && forall_reads_pointer(e.a))
        {
            err(e.loc,
                loop_site
                    ? "a quantifier over pointer elements under `||`, in a `?:` arm or in the invariant of a `do ... while (0)` (record 0086 item 8: M8)"
                    : "a quantifier over pointer elements on the left of `||` (record 0086 item 8: M8)");
            return;
        }
        // record 0086 item 8 (question 2239; the encoder's refusals, repeated): in such a position no argument compares or converts a pointer, and on the left of `||` in a
        // contract the body uses no pointer argument's value (in a loop invariant and a `check` `forall_shape` refuses that in every position)
        if (in_once_invariant_ || forall_opened_.count(&e) != 0U)
        {
            for (const Expr* x : e.args)
            {
                if (x != nullptr && forall_uses_pointer(x, x->type.is_ptr()))
                {
                    err(e.loc,
                        loop_site
                            ? "a quantifier under `||`, in a `?:` arm or in the invariant of a `do ... while (0)` with an argument that compares or converts a pointer (record 0086 item 8: M8)"
                            : "a quantifier on the left of `||` with an argument that compares or converts a pointer (record 0086 item 8: M8)");
                    return;
                }
            }
            if (!loop_site && forall_uses_pointer(e.a, false))
            {
                err(e.loc,
                    "a quantifier on the left of `||` whose body uses a pointer argument's value or an element's address (record 0086 item 8: M8)");
                return;
            }
            // question 2243: no pointer argument computed from a pointer's value (an element's address, a member array reached through a pointer) and no
            // `cerastes_strlen` in an argument
            for (const Expr* x : e.args)
            {
                if (x != nullptr && x->type.is_ptr() &&
                    (forall_argument_holds(x, Expr::Kind::ElemAddr) || forall_argument_through_pointer(x)))
                {
                    err(e.loc,
                        loop_site
                            ? "a quantifier under `||`, in a `?:` arm or in the invariant of a `do ... while (0)` with a pointer argument that is an element's address or an array member reached through a pointer (record 0086 item 8: M8)"
                            : "a quantifier on the left of `||` with a pointer argument that is an element's address or an array member reached through a pointer (record 0086 item 8: M8)");
                    return;
                }
                if (forall_argument_holds(x, Expr::Kind::StrLen) || forall_argument_holds(x, Expr::Kind::StrRest))
                {
                    err(e.loc,
                        loop_site
                            ? "a quantifier under `||`, in a `?:` arm or in the invariant of a `do ... while (0)` with `cerastes_strlen` in an argument (record 0086 item 8: M8)"
                            : "a quantifier on the left of `||` with `cerastes_strlen` in an argument (record 0086 item 8: M8)");
                    return;
                }
            }
        }
        if (!e.type.is_bool() || e.bound_type == nullptr || e.bound_type->is_enum || e.bound_type->is_fn ||
            e.bound_type->bits <= 0 || e.a == nullptr || !e.a->type.is_bool() || e.bound_id < 0)
        {
            err(e.loc,
                "a quantifier that is ill-formed: a bool over a bound variable of an integer type other than bool and an enumeration, with a bool body");
            return;
        }
        forall_array_args_.clear();
        // the parameters whose argument reads memory (record 0082 item 8): the body's uses of each are judged below
        std::set<int> memory;
        for (size_t k {0U}; k < e.args.size(); ++k)
        {
            const Expr* const x {e.args[k]};
            if (x == nullptr)
            {
                err(e.loc, "a quantifier with a missing argument");
                return;
            }
            if (x->kind == Expr::Kind::ElemAddr && x->type.is_ptr())
            {
                // record 0065 item 10 (Part C4): the pointer argument at an offset is `p + c` or `&p[c]` with a constant `c`; `p - c`, a variable offset and a negative constant stay refused
                if (x->elem_form == ElemForm::Sub)
                {
                    err(x->loc,
                        "`p - c` as the pointer argument of a quantifier (record 0065 item 10: `p + c` and `&p[c]`; an element below the pointer is M8)");
                    return;
                }
                if (x->b == nullptr || x->b->kind != Expr::Kind::Const ||
                    x->b->value.find_first_not_of("-0123456789") != std::string::npos || x->b->value.size() > 16U)
                {
                    err(x->loc,
                        "a pointer argument of a quantifier at an offset that is not written as an integer constant (a number or a named constant, as in `p + 1`; not `p + k`, `p + (2 - 1)` or `p + true`: record 0065 item 10, `p + c` with a constant `c`; a variable offset is M8)");
                    return;
                }
                if (x->b->value.front() == '-')
                {
                    err(x->loc,
                        "a pointer argument of a quantifier at a negative constant offset (`&p[-1]`, `p + -1`: an element below the pointer, record 0065 items 1 and 10, question 512; M8)");
                    return;
                }
            }
            if (loop_site && array_of_named(x) != nullptr)
            {
                array_addr_ok_.insert(
                    x); // the decay of a named array, the base its element reads subscript (checked by `forall_shape`)
            }
            // record 0082 items 6 and 7: a whole array as the argument (`array_argument`), which `forall_shape` then takes as a base; in a contract every other argument over
            // a global array is refused (an offset, a `const` or `static` array, the contract of a `pure` function)
            if (array_argument(*x, ctx))
            {
                forall_array_args_.insert(x);
                array_addr_ok_.insert(x);
                mark_contract_place(x);
            }
            else if (!loop_site && global_array_base(forall_arg_root(x)))
            {
                err(x->loc,
                    "a global array as the argument of a quantifier in a contract that is not taken here (record 0082 item 7: the `requires` and `ensures` of a function that is no `pure` function take a global array that is not `const`, named itself; M8)");
            }
            else if (member_array_base(x))
            {
                err(x->loc,
                    "an array member as the argument of a quantifier that is not taken here (record 0082 item 6: an array member of scalars, reached by member steps from a pointer parameter or a global structure that is not `const` in the `requires` and `ensures` of a function that is no `pure` function, and also from a local structure or a pointer variable in a loop invariant and a `check`; M8)");
            }
            // record 0065 items 7 and 10 (Part C0): a trailing argument of a contract's quantifier (an argument that is no pointer) is held to the count's rule
            const bool saved_count {in_count_};
            in_count_ = in_count_ || ((ctx == Ctx::Requires || ctx == Ctx::Ensures) && !x->type.is_ptr());
            expr(*x, ctx, false);
            in_count_ = saved_count;
            if (!x->type.is_ptr())
            {
                str_count_root(*x, "a trailing argument of a quantifier");
            }
            if (mentions_old(x))
            {
                err(x->loc,
                    "a trailing argument of a quantifier that reads memory or holds `old` (record 0061 item 3, question 248; M8)");
            }
            else if (reads_heap(*x) || reads_cell(*x))
            {
                if (const char* const why {memory_argument_problem(*x, ctx)}; why != nullptr)
                {
                    err(x->loc, why);
                }
                else
                {
                    memory.insert(static_cast<int>(k));
                }
            }
        }
        cur_forall_ = &e;
        expr(*e.a, ctx, false);
        cur_forall_ = nullptr;
        std::set<std::pair<int, long long>> classes;
        forall_shape(e, e.a, classes, loop_site);
        if (!memory.empty())
        {
            memory_argument_uses(e, e.a, memory, false, false);
        }
        if (classes.empty())
        {
            err(e.loc,
                "a quantifier whose body has no element read indexed by the bound variable (record 0061 item 6; M8)");
        }
        else if (classes.size() > 1U)
        {
            forall_multi_class(e, e.a, loop_site);
        }
        forall_trigger_sets(e);
    }

    // One component of a termination measure: an Int expression (decision 0013 item 1), evaluated like a contract
    // clause (function) or like an invariant (loop).
    // `memory_ok`: a loop's measure and a function's `decreases` may read memory (decision 0038 item 6, 0039 item 8); an atom in either is
    // refused (the atoms check).
    void measure(const Clause& c, Ctx ctx, const char* what, bool memory_ok = false)
    {
        if (c.expr == nullptr)
        {
            err(c.loc, std::string("a ") + what + " component without an expression");
            return;
        }
        if (!c.loc.known())
        {
            err(c.loc, std::string("a ") + what + " component has no source position");
        }
        const bool saved {no_ptr_};
        no_ptr_ = !memory_ok;
        in_measure_ = true;
        expr(*c.expr, ctx, false);
        in_measure_ = false;
        no_ptr_ = saved;
        if (!c.expr->type.is_int())
        {
            err(c.expr->loc,
                std::string("a ") + what + " component of type " + c.expr->type.str() + " (a measure is an integer)");
        }
    }

    // ---- statements ----

    void declare(const Var& v, const SrcLoc& loc)
    {
        if (!owned(v))
        {
            err(loc, "variable '" + v.name + "' does not belong to function '" + fn_->c_name + "'");
            return;
        }
        if (v.type.is_ptr())
        {
            if (!accepted_pointer(v.type))
            {
                err(loc, "variable '" + v.name + "' is " + pointer_reason(v.type));
            }
        }
        else if (v.type.is_array())
        {
            // Decision 0059 item 2: an automatic array local is a block of `count` slots of a scalar or accepted-pointer element, always a cell.
            if (!automatic_array_type(v.type, true))
            {
                err(loc, "variable '" + v.name + "' is " + automatic_array_reason(v.type, true));
            }
            if (v.compound_literal && v.type.element != nullptr && v.type.element->is_array())
            {
                err(loc, "the hidden object of an array compound literal of arrays '" + v.name +
                             "' (decision 0064 item 13: an array compound literal of arrays is not built)");
            }
            // decision 0064 item 13, "Three dimensions": an array compound literal of structures that have a matrix member is no array local of this shape either (its hidden object is not built)
            if (v.compound_literal && !local_array_type(v.type, true) && local_matrix_member_array_type(v.type))
            {
                err(loc, "the hidden object of an array compound literal of structures with a matrix member '" +
                             v.name + "' (decision 0064 item 13, three dimensions: not built yet)");
            }
            if (!v.address_taken)
            {
                err(loc,
                    "internal: the array local '" + v.name + "' is not marked address-taken (decision 0059 item 2)");
            }
            // decision 0063 item 12: an array compound literal's hidden object is an array local (`compound_literal`: named by the literal's spelling in messages)
            if (v.owning || v.ref_to_uninit || v.is_param_copy)
            {
                err(loc, "the array local '" + v.name +
                             "' is marked owning, ref_to_uninit or a parameter copy (decision 0059 item 2)");
            }
        }
        else if (v.type.is_struct())
        {
            // Decision 0043 item 4: a struct local is always a cell of a block of its struct type.
            if (v.type.struct_type == nullptr || structs_.count(v.type.struct_type) == 0U)
            {
                err(loc, "variable '" + v.name + "' is a struct that is not in the program");
            }
            if (!v.address_taken)
            {
                err(loc,
                    "internal: the struct local '" + v.name + "' is not marked address-taken (decision 0043 item 4)");
            }
        }
        else if (v.type.is_seq())
        {
            // record 0074 item 16 (Part L): a sequence local is a lemma's, of no other function (a ghost local is declared by a GhostDecl and never reaches here)
            if (fn_ == nullptr || !fn_->lemma || !seq_type_ok(v.type))
            {
                err(loc,
                    "variable '" + v.name +
                        "' is not a bool or an integer (a sequence local is a ghost local's or a lemma's: record 0074 items 15 and 16)");
            }
        }
        else if (!value_type(v.type))
        {
            err(loc, "variable '" + v.name + "' is not a bool or an integer");
        }
        if (v.zero_filled && !v.type.is_array())
        {
            err(loc, "variable '" + v.name + "' is marked zero-filled but is not an array (decision 0059 item 3)");
        }
        if (!declared_.insert(v.id).second)
        {
            err(loc, "variable '" + v.name + "' is declared twice");
        }
        scopes_.back().insert(v.id);
    }

    bool owned(const Var& v) const
    {
        const auto& ls {fn_->locals()};
        return v.id >= 0 && static_cast<size_t>(v.id) < ls.size() && ls[static_cast<size_t>(v.id)].get() == &v;
    }

    bool visible(const Var& v) const
    {
        for (const auto& s : scopes_)
        {
            if (s.count(v.id) != 0U)
            {
                return true;
            }
        }
        return false;
    }

    // record 0074 items 13 (b) and 15 (Part G): a ghost local's declaration or assignment.  The expression is an annotation expression checked as a `check`'s (`Ctx::Annot`, `in_check_`; no
    // quantifier position is marked, so a quantifier in it is refused); the variable is a ghost local of an integer (no enumeration) or sequence type that no code names (`expr`'s `Local` rule).
    void ghost_statement(const Stmt& s)
    {
        const bool decl {s.kind == Stmt::Kind::GhostDecl};
        if (fn_ == nullptr || !fn_->verified())
        {
            err(s.loc, "a ghost statement in a function that is not verified (record 0074 item 15)");
            return;
        }
        if (s.var == nullptr || s.expr == nullptr)
        {
            err(s.loc,
                "a ghost statement without a variable or a value (record 0074 item 15: a ghost local always has its initializer)");
            return;
        }
        const Var& v {*s.var};
        if (!v.ghost)
        {
            err(s.loc,
                "a ghost statement on the variable '" + v.name + "', which is no ghost local (record 0074 item 15)");
            return;
        }
        if (!owned(v))
        {
            err(s.loc, "variable '" + v.name + "' does not belong to function '" + fn_->c_name + "'");
            return;
        }
        if (!ghost_var_ok(v))
        {
            err(s.loc,
                "the ghost local '" + v.name + "' has the type " + v.type.str() +
                    " (or a flag) that no ghost local has: an integer type that is no enumeration, or a sequence of one, a plain variable (record 0074 item 15)");
            return;
        }
        if (!decl && !visible(v))
        {
            err(s.loc, "assignment to the ghost local '" + v.name + "', which is not declared here");
        }
        const bool saved {in_check_};
        in_check_ = true;
        expr(*s.expr, Ctx::Annot, false);
        in_check_ = saved;
        if (v.type != s.expr->type)
        {
            err(s.expr->loc, "the value of the ghost local '" + v.name + "' has type " + s.expr->type.str() + ", not " +
                                 v.type.str());
        }
        if (decl)
        {
            // declared after its initializer, as a code local is
            if (!declared_.insert(v.id).second)
            {
                err(s.loc, "variable '" + v.name + "' is declared twice");
            }
            scopes_.back().insert(v.id);
        }
    }

    // The shape of a ghost local (record 0074 item 15): an integer type that is no enumeration (1 to 128 bits) or a sequence of one; no cell, owner, parameter copy, compound literal or array fill
    static bool ghost_var_ok(const Var& v)
    {
        const bool int_ok {v.type.is_int() && v.type.int_type != nullptr && !v.type.int_type->is_enum &&
                           v.type.int_type->bits >= 1 && v.type.int_type->bits <= 128};
        return (int_ok || seq_type_ok(v.type)) && !v.address_taken && !v.owning && !v.ref_to_uninit &&
               !v.is_param_copy && !v.compound_literal && !v.zero_filled;
    }

    // ---- lemmas (record 0074 items 16 and 18; M4.5f3 Part L) ----

    // Positive identification of a lemma's statements: a Block, an If, a Decl (its own rules: `lemma_decl`), a Check, a Fold, an Unfold, a Return and a GhostCall; nothing else (no assignment of a
    // local, a parameter or memory, no loop, `goto`, `switch`, call of a non-lemma, ghost declaration or ghost assignment)
    static bool lemma_stmt_kind_ok(const Stmt& s)
    {
        switch (s.kind)
        {
            case Stmt::Kind::Block:
            case Stmt::Kind::If:
            case Stmt::Kind::Decl:
            case Stmt::Kind::Check:
            case Stmt::Kind::Fold:
            case Stmt::Kind::Unfold:
            case Stmt::Kind::Return:
            case Stmt::Kind::GhostCall:
                return true;
            case Stmt::Kind::GiveBack:
            case Stmt::Kind::Assign:
            case Stmt::Kind::ExprStmt:
            case Stmt::Kind::While:
            case Stmt::Kind::Switch:
            case Stmt::Kind::Case:
            case Stmt::Kind::Break:
            case Stmt::Kind::Continue:
            case Stmt::Kind::Goto:
            case Stmt::Kind::Label:
            case Stmt::Kind::Store:
            case Stmt::Kind::ArrayZero:
            case Stmt::Kind::ArrayCopy:
            case Stmt::Kind::GhostDecl:
            case Stmt::Kind::GhostAssign:
                return false;
        }
        return false;
    }

    // An expression of a lemma's body is an annotation expression, checked as a `check`'s is
    void lemma_annotation(const Expr& e)
    {
        const bool saved {in_check_};
        in_check_ = true;
        expr(e, Ctx::Annot, false);
        in_check_ = saved;
    }

    // The type of a lemma's parameter or local: an integer type that is no enumeration (1 to 128 bits), an accepted pointer that is no row pointer, or a sequence of an integer type
    bool lemma_type_ok(const Type& t) const
    {
        const bool int_ok {t.is_int() && t.int_type != nullptr && !t.int_type->is_enum && t.int_type->bits >= 1 &&
                           t.int_type->bits <= 128};
        const bool ptr_ok {t.is_ptr() && accepted_pointer(t) && !any_row_param_type(t)};
        return int_ok || ptr_ok || seq_type_ok(t);
    }

    // A lemma's local (item 16 (c)): an ordinary declaration with an initializer of the local's own type, an integer, a sequence or a pointer; a pointer's initializer is a pointer variable, the null constant
    // or a pointer-typed member read `v->m` of a pointer variable (an address `&x` and pointer arithmetic are M8); never marked, never a cell, never ghost
    void lemma_decl(const Stmt& s)
    {
        const Var& v {*s.var};
        if (!lemma_type_ok(v.type))
        {
            err(s.loc,
                "the lemma local '" + v.name + "' has the type " + v.type.str() +
                    ", which a lemma's local does not have (an integer type that is no enumeration, an accepted pointer or a sequence of integers: record 0074 item 16)");
        }
        if (v.address_taken || v.owning || v.ref_to_uninit || v.compound_literal || v.zero_filled || v.is_param_copy)
        {
            err(s.loc,
                "the lemma local '" + v.name +
                    "' is a cell, marked, `owning`, a compound literal or a parameter copy (record 0074 item 16 (f))");
        }
        if (s.expr == nullptr)
        {
            err(s.loc, "the lemma local '" + v.name +
                           "' has no initializer (record 0074 item 16: a local of a lemma always has one)");
        }
        else
        {
            lemma_annotation(*s.expr);
            if (v.type != s.expr->type)
            {
                err(s.expr->loc, "the initializer of the lemma local '" + v.name + "' has type " + s.expr->type.str() +
                                     ", not " + v.type.str());
            }
            if (v.type.is_ptr())
            {
                const Expr* x {s.expr};
                while (x != nullptr && (x->kind == Expr::Kind::Convert || x->kind == Expr::Kind::ReportAt))
                {
                    x = x->a;
                }
                const bool member_read {x != nullptr && x->kind == Expr::Kind::Deref && x->a != nullptr &&
                                        x->a->kind == Expr::Kind::MemberAddr && x->a->a != nullptr &&
                                        x->a->a->kind == Expr::Kind::Local && x->a->a->var != nullptr &&
                                        x->a->a->var->type.is_ptr()};
                const bool ok {x != nullptr &&
                               (x->kind == Expr::Kind::Null ||
                                (x->kind == Expr::Kind::Local && x->var != nullptr && x->type.is_ptr()) ||
                                member_read)};
                if (!ok)
                {
                    err(s.expr->loc,
                        "the initializer of the lemma local '" + v.name +
                            "' is none of a pointer variable, the null constant and a member read of a pointer variable (record 0074 item 16 (c): an address and pointer arithmetic are M8)");
                }
            }
        }
        declare(v, s.loc);
    }

    // What `check_program` accepts of a lemma behind the reader (record 0074 items 16 and 18; positive identification: exactly this shape, else an error)
    void lemma_rules(const Function& f)
    {
        auto bad = [&](const std::string& why)
        {
            err(f.loc, "the lemma '" + f.c_name + "' " + why + " (record 0074 items 16 and 18)");
        };
        if (f.body == nullptr)
        {
            bad("has no body (no lemma's method prints `decreases _`)");
        }
        if (f.pure || f.predicate || f.direct_form || f.list_predicate || f.pure_body != nullptr)
        {
            bad("is a `pure` function or a predicate");
        }
        if (!f.trusted_reason.empty() || f.noreturn || f.deallocates || f.allocator != Allocator::Platform ||
            f.result_init != InitMarker::None)
        {
            bad("is trusted, `noreturn`, a deallocation, an allocator view or has a marked result");
        }
        if (!f.ret.is_void())
        {
            bad("returns a value (a lemma returns void)");
        }
        if (&f == prog_.entry())
        {
            bad("is the entry function");
        }
        if (!f.loc.known() || !f.end_loc.known())
        {
            bad("has no source position or no closing-brace position");
        }
        if (!f.local_consts().empty())
        {
            bad("holds a local constant or a static assertion (a lemma has no `switch`)");
        }
        if (holds_list_instance(f))
        {
            bad("holds an instance of a node predicate cerastes writes (item 16 (f): M8)");
        }
        for (size_t k {0U}; k < f.params.size(); ++k)
        {
            const Param& p {f.params[k]};
            if (!lemma_type_ok(p.type))
            {
                err(p.loc,
                    "parameter " + std::to_string(k + 1U) + " of the lemma '" + f.c_name + "' is " + p.type.str() +
                        ", which no lemma parameter is (an integer type that is no enumeration, an accepted pointer or a sequence of integers: record 0074 item 16)");
            }
            if (p.init != InitMarker::None || p.not_invalidating || p.is_restrict)
            {
                err(p.loc, "parameter " + std::to_string(k + 1U) + " of the lemma '" + f.c_name +
                               "' is marked or `restrict` (record 0074 item 16 (f))");
            }
        }
        for (const auto& v : f.locals())
        {
            if (v->ghost)
            {
                err(v->loc, "the lemma '" + f.c_name + "' holds the ghost local '" + v->name +
                                "' (record 0074 item 16: a lemma's locals are plain declarations)");
            }
        }
        // the call graph (record 0013): a lemma calls only itself (with a measure) and lemmas defined before it
        const auto& cycles {call_cycles_of_program()};
        const auto mine {cycles.find(&f)};
        if (mine != cycles.end())
        {
            size_t size {0U};
            for (const auto& [g, comp] : cycles)
            {
                size += comp == mine->second ? 1U : 0U;
            }
            if (size > 1U)
            {
                bad("is in a recursion cycle of more than one function (mutual recursion among lemmas: M8)");
            }
            else if (f.decreases_.empty())
            {
                bad("calls itself and has no `decreases` (a recursive lemma has no measure)");
            }
        }
    }

    // A lemma call (record 0074 items 16 and 18): a direct statement of a Block in a verified function.  The call node is checked here and `call()` is never run on it, so each rule `call()` and
    // `instance_call_rules` apply to a call is restated: the callee is a lemma, the count, the arguments' types and the pointer arguments
    void ghost_call(const Stmt& s)
    {
        if (fn_ == nullptr || !fn_->verified())
        {
            err(s.loc, "a lemma call in a function that is not verified (record 0074 item 16)");
            return;
        }
        const Expr* e {s.expr};
        if (s.var != nullptr || s.addr != nullptr || !s.invariants.empty() || !s.measure.empty() || e == nullptr ||
            e->kind != Expr::Kind::Call || !e->type.is_void())
        {
            err(s.loc,
                "a lemma call that is not a statement holding a call of a function returning void (record 0074 item 16)");
            return;
        }
        if (!e->loc.known())
        {
            err(e->loc, "expression without a source position");
        }
        if (!seen_effects_.insert(e).second)
        {
            err(e->loc, "a call that is reachable twice (it would run twice)");
        }
        const Function* callee {e->callee};
        if (callee == nullptr || functions_.count(callee) == 0U)
        {
            err(e->loc, "a call of a function that is not in the program");
            return;
        }
        if (!callee->lemma)
        {
            err(e->loc, "a lemma call whose callee '" + callee->c_name +
                            "' is no lemma (record 0074 item 16: a ghost statement calls a lemma)");
            return;
        }
        if (!callee->verified() || callee == prog_.entry())
        {
            err(e->loc, "a call of the lemma '" + callee->c_name +
                            "', which has no body or is the entry function (record 0074 item 18)");
            return;
        }
        if (e->args.size() != callee->params.size())
        {
            err(e->loc, "call of '" + callee->c_name + "' with " + std::to_string(e->args.size()) + " arguments, " +
                            std::to_string(callee->params.size()) + " expected");
            return;
        }
        list_site_handover_in_loop(*e);
        for (size_t k {0U}; k < e->args.size(); ++k)
        {
            const Expr* a {e->args[k]};
            if (a == nullptr)
            {
                err(e->loc, "a missing argument");
                continue;
            }
            lemma_annotation(*a);
            if (a->type != callee->params[k].type)
            {
                err(a->loc, "argument " + std::to_string(k + 1U) + " of '" + callee->c_name + "' is " + a->type.str() +
                                ", the parameter is " + callee->params[k].type.str() + " (convert it)");
                continue;
            }
            if (a->type.is_ptr())
            {
                // record 0074 item 16 (d), 0069 item 4's rule as the encoder implements it (`instance_call_argument_ok`): the null constant or an unmarked pointer variable that is not address-taken,
                // for EVERY pointer argument, whether or not the lemma's contract holds an instance
                const Expr* x {a};
                while (x != nullptr && (x->kind == Expr::Kind::Convert || x->kind == Expr::Kind::ReportAt))
                {
                    x = x->a;
                }
                const bool ok {x != nullptr &&
                               (x->kind == Expr::Kind::Null ||
                                (x->kind == Expr::Kind::Local && x->var != nullptr && pointer_var_unmarked(*x->var)))};
                if (!ok)
                {
                    err(a->loc,
                        "the pointer argument " + std::to_string(k + 1U) + " of the lemma call '" + callee->c_name +
                            "' is neither the null constant nor an unmarked pointer variable that is not address-taken (record 0074 item 16 (d), record 0069 item 4: M8)");
                }
            }
        }
    }

    // Record 0073 item 19: the condition in front of a chain's inserted `unfold` (`Stmt::when`) of the statement `u` of the block `s`, checked where `u` stands (its locals are the ones in scope there)
    void chain_condition_rules(const Stmt& s, const Stmt& u)
    {
        when_seen_.insert(&u);
        LinkChain chain;
        if (u.kind != Stmt::Kind::Unfold || !u.inserted || u.at_head || u.expr == nullptr || u.expr->a == nullptr ||
            u.expr->a->kind == Expr::Kind::Local || !link_chain(*u.expr->a, chain))
        {
            err(u.loc,
                "a condition on a statement that is no inserted `unfold` over a chain of links (record 0073 item 19)");
            return;
        }
        if (!written_fold_)
        {
            err(u.loc,
                "a condition in front of an inserted `unfold` in a function whose body holds no written `fold` or `unfold` of a node predicate (record 0073 item 19)");
            return;
        }
        if (!u.when->type.is_bool() || !chain_condition(*u.when))
        {
            err(u.loc,
                "the condition of an inserted `unfold` is not one that reads plain locals and constants only, by `!`, `&&`, `||` and comparisons (record 0073 item 19)");
            return;
        }
        const size_t at {static_cast<size_t>(std::find(s.stmts.begin(), s.stmts.end(), &u) - s.stmts.begin())};
        if (u.when_extent < 1 || static_cast<size_t>(u.when_extent) >= s.stmts.size() - at)
        {
            err(u.loc, "the range of an inserted `unfold`'s condition does not lie in its block (record 0073 item 19)");
            return;
        }
        const size_t last {at + static_cast<size_t>(u.when_extent)};
        for (size_t k {at + 1U}; k <= last; ++k)
        {
            if (s.stmts[k] == nullptr)
            {
                err(u.loc,
                    "the range of an inserted `unfold`'s condition holds a null statement (record 0073 item 19)");
                return;
            }
        }
        const Stmt& end {*s.stmts[last]};
        if (end.kind == Stmt::Kind::Unfold && end.inserted)
        {
            err(u.loc, "the range of an inserted `unfold`'s condition ends before its statement (record 0073 item 19)");
            return;
        }
        if (u.when_head_only && end.kind != Stmt::Kind::If && end.kind != Stmt::Kind::Switch)
        {
            err(u.loc,
                "the range of an inserted `unfold`'s condition counts a controlling expression, and its last statement is no `if` and no `switch` (record 0073 item 19)");
            return;
        }
        std::vector<const Var*> locals;
        condition_locals(*u.when, locals);
        for (const Var* v : locals)
        {
            if (!owned(*v) || !visible(*v))
            {
                err(u.loc, "the condition of an inserted `unfold` reads '" + v->name +
                               "', which is not declared where it stands (record 0073 item 19)");
                continue;
            }
            for (size_t k {at + 1U}; k <= last; ++k)
            {
                if (stmt_writes(*s.stmts[k], v, u.when_head_only && k == last))
                {
                    err(u.loc, "the condition of an inserted `unfold` reads '" + v->name +
                                   "', which the statement behind it writes or declares (record 0073 item 19)");
                    break;
                }
            }
        }
    }

    void stmt(const Stmt& s)
    {
        if (s.fn_impl != nullptr && (fn_ == nullptr || fn_->fn_dispatch == nullptr))
        {
            err(s.loc, "function pointers: a dispatcher branch outside a dispatcher (record 0076)");
        }
        if (!s.loc.known())
        {
            err(s.loc, "statement without a source position");
        }
        if (fn_ != nullptr && fn_->lemma && !lemma_stmt_kind_ok(s))
        {
            err(s.loc,
                "a statement that a lemma's body does not hold (record 0074 item 16: blocks, `if`, local declarations with an initializer, `check`, `fold`, `unfold`, `return;` and lemma calls)");
            return;
        }
        if (s.at_head && head_ok_.count(&s) == 0U)
        {
            err(s.loc,
                "a statement marked as standing before a loop's test that is no first statement of a kept walk's body (record 0077 item 10)");
        }
        if (s.when == nullptr && (s.when_extent != 0 || s.when_head_only))
        {
            err(s.loc, "a range of a condition on a statement that has no condition (record 0073 item 19)");
        }
        if (s.when != nullptr && when_seen_.count(&s) == 0U)
        {
            err(s.loc, "a condition on a statement that is no direct statement of a block (record 0073 item 19)");
        }
        // record 0069 item 4: the statements whose whole value may be a call of an instance-holding function
        if (s.kind == Stmt::Kind::ExprStmt || s.kind == Stmt::Kind::Return ||
            ((s.kind == Stmt::Kind::Decl || s.kind == Stmt::Kind::Assign) && s.var != nullptr && !s.var->address_taken))
        {
            mark_alone(s.expr);
        }
        switch (s.kind)
        {
            // record 0069 items 2 and 6: `fold` / `unfold` of an instance over a pointer variable, in a function with a statement body
            case Stmt::Kind::Fold:
            case Stmt::Kind::Unfold:
                if (s.expr == nullptr || s.expr->kind != Expr::Kind::Instance)
                {
                    err(s.loc, "a `fold` or an `unfold` that does not hold an instance (record 0069 item 6)");
                    return;
                }
                if (fn_ == nullptr || !fn_->verified())
                {
                    err(s.loc, "a `fold` or an `unfold` in a function that is not verified (record 0069 item 6)");
                    return;
                }
                if (fn_->lemma && s.expr->callee != nullptr && is_list_predicate(*s.expr->callee))
                {
                    err(s.loc,
                        "a `fold` or an `unfold` of a node predicate cerastes writes in the body of a lemma (record 0074 item 16 (f): M8)");
                    return;
                }
                if (s.inserted)
                {
                    // record 0071 item 6 (Part B): the reader's own statement is exactly an `unfold` of a LIST instance over a pointer variable (an unmarked local or a parameter's copy: the argument rules
                    // of a written one, `instance_argument`, apply to it too); an inserted `fold` is never built (a fold on demand is lowering's, item 8), and neither is an inserted `unfold` of anything else
                    if (s.kind == Stmt::Kind::Fold)
                    {
                        err(s.loc,
                            "an inserted `fold` (record 0071 item 6: only the `unfold` is inserted; the fold on demand is lowering's, item 8)");
                        return;
                    }
                    LinkChain chain;
                    if (s.expr->callee == nullptr || !is_list_predicate(*s.expr->callee) || s.expr->a == nullptr ||
                        !s.expr->a->type.is_ptr() ||
                        !(s.expr->a->kind == Expr::Kind::Local ? s.expr->a->var != nullptr
                                                               : link_chain(*s.expr->a, chain)))
                    {
                        err(s.loc,
                            "an inserted `unfold` that is not of a list instance over a pointer variable or a chain of links (record 0071 item 6, record 0073 item 18)");
                        return;
                    }
                    if (s.expr->a->kind != Expr::Kind::Local)
                    {
                        // record 0073 item 18: a chain from a holder is not opened inside a loop (`loop_depth_`: a `while`, `for` or `do` loop's condition, body and step)
                        if (chain.holder && loop_depth_ > 0)
                        {
                            err(s.loc,
                                "an inserted `unfold` over a chain from a holder inside a loop (record 0073 item 18)");
                            return;
                        }
                        chain_instances_.insert(s.expr);
                    }
                }
                instance_ok_.insert(s.expr);
                if (s.kind == Stmt::Kind::Fold)
                {
                    fold_instances_.insert(s.expr);
                }
                expr(*s.expr, Ctx::Body, false);
                break;
            case Stmt::Kind::Decl:
            {
                if (s.var == nullptr)
                {
                    err(s.loc, "a declaration without a variable");
                    return;
                }
                if (s.var->ghost)
                {
                    err(s.loc, "a code declaration of the ghost local '" + s.var->name + "' (record 0074 item 15)");
                    return;
                }
                if (fn_->lemma)
                {
                    lemma_decl(s);
                    break;
                }
                if (s.var->type.is_array() && s.expr != nullptr)
                {
                    err(s.loc,
                        "an array local '" + s.var->name +
                            "' declared with an initializer value (decision 0059 item 3: initializers are element stores)");
                }
                if (s.var->type.is_struct() && s.expr != nullptr)
                {
                    err(s.loc,
                        "a struct local '" + s.var->name +
                            "' declared with an initializer value (decision 0043: initializers are leaf stores)");
                }
                if (s.expr != nullptr)
                { // no initializer: declared only (decision 0019)
                    expr(*s.expr, Ctx::Body, false);
                    if (s.var->type != s.expr->type)
                    {
                        err(s.expr->loc, "the initializer of '" + s.var->name + "' has type " + s.expr->type.str() +
                                             ", not " + s.var->type.str());
                    }
                }
                declare(*s.var, s.loc); // declared after its initializer: `int x = x;` reads an undeclared x
                break;
            }
            case Stmt::Kind::Assign:
            {
                if (s.var == nullptr || s.expr == nullptr)
                {
                    err(s.loc, "an assignment without a variable or a value");
                    return;
                }
                if (s.var->ghost)
                {
                    err(s.loc, "a code assignment to the ghost local '" + s.var->name + "' (record 0074 item 15)");
                    return;
                }
                if (!owned(*s.var))
                {
                    err(s.loc, "variable '" + s.var->name + "' does not belong to function '" + fn_->c_name + "'");
                }
                else if (!visible(*s.var))
                {
                    err(s.loc, "assignment to '" + s.var->name + "', which is not declared here");
                }
                if (s.var->type.is_struct())
                {
                    err(s.loc, "an assignment of a struct value to '" + s.var->name +
                                   "' (decision 0043: copies are leaf stores)");
                }
                if (s.var->type.is_ptr() && s.var->type.pointee != nullptr && s.var->type.pointee->is_array())
                {
                    err(s.loc,
                        "an assignment to the row parameter '" + s.var->name +
                            "' (decision 0064 item 13: a row parameter is read only as the base of an element, a range atom's base or a whole argument)");
                }
                expr(*s.expr, Ctx::Body, false);
                if (s.var->type != s.expr->type)
                {
                    err(s.expr->loc, "assignment to '" + s.var->name + "' of a " + s.expr->type.str() + " where " +
                                         s.var->type.str() + " is required");
                }
                break;
            }
            case Stmt::Kind::ExprStmt:
            {
                if (s.expr == nullptr)
                {
                    err(s.loc, "an expression statement without an expression");
                    return;
                }
                if (s.expr->type.is_struct() && s.expr->kind == Expr::Kind::Call)
                {
                    struct_pos_.insert(s.expr); // a discarded `f();` of a struct-returning function
                }
                expr(*s.expr, Ctx::Body, true);
                break;
            }
            case Stmt::Kind::If:
            {
                if (s.expr == nullptr)
                {
                    err(s.loc, "an `if` without a condition");
                    return;
                }
                if (fn_->lemma)
                {
                    lemma_annotation(
                        *s.expr); // record 0074 item 16: every expression of a lemma's body is an annotation expression
                }
                else
                {
                    expr(*s.expr, Ctx::Body, false);
                }
                if (!s.expr->type.is_bool())
                {
                    err(s.expr->loc, "an `if` condition of type " + s.expr->type.str() + " (convert it with to_bool)");
                }
                scoped(s.then_body);
                scoped(s.else_body);
                break;
            }
            case Stmt::Kind::While:
            {
                if (s.expr == nullptr || s.body == nullptr)
                {
                    err(s.loc, "a loop without a condition or a body");
                    return;
                }
                if (s.jump_id < 0)
                {
                    err(s.loc, "a loop with a negative jump id");
                }
                else if (s.jump_id > 0)
                {
                    register_id(s.jump_id, s.loc);
                }
                if (s.form == LoopForm::DoWhile && s.jump_id <= 0)
                {
                    err(s.loc, "a `do` loop without a jump id (its exit test jumps to a label named by it)");
                }

                // A side effect or a call in a loop condition runs at every evaluation (decisions 0020 and 0021), except in the condition of a
                // `do ... while (0)`, which is no loop: there a call is refused (Ctx::Annot).
                kept_unfolds(s);
                if (s.form != LoopForm::DoOnce)
                {
                    ++loop_depth_; // the condition, the body and the step of a loop run at each iteration (`list_site_handover_in_loop`)
                    loops_.push_back(&s);
                }
                expr(*s.expr, s.form == LoopForm::DoOnce ? Ctx::Annot : Ctx::LoopCond, false);
                if (has_effect(*s.expr) && s.form == LoopForm::While && s.jump_id <= 0)
                {
                    err(s.expr->loc,
                        "a loop whose condition has a side effect or a call and no jump id (it is lowered with an exit jump, decisions 0020 and 0021)");
                }
                if (!s.expr->type.is_bool())
                {
                    err(s.expr->loc, "a loop condition of type " + s.expr->type.str() + " (convert it with to_bool)");
                }
                const bool once {s.form == LoopForm::DoOnce};
                if (once)
                {
                    const ConstVal cv {eval_const(*s.expr)};
                    // Rejected: a condition that reads a variable or calls, or that folds cleanly to a non-zero value.  A constant the
                    // evaluator cannot fold (a shift, an inexact conversion, an overflow) is accepted: lowering asserts its obligations
                    // after the body, so the user sees that error, and the internal `assert !c` stops any value that is not zero.
                    if (mentions_result_or_local(*s.expr) || (cv.ok && !(cv.is_bool && cv.v == 0)))
                    {
                        err(s.expr->loc,
                            "a `do ... while` loop lowered as running once whose condition is not a constant zero (decision 0014 item 5)");
                    }
                }
                if (!once)
                {
                    // record 0070 items 10 and 11: the instances that stand as conjuncts of this loop's invariants are the positions `instance_node` admits
                    inv_loop_ = &s;
                    for (const LoopInstance& li : loop_instances(s))
                    {
                        instance_ok_.insert(li.instance);
                    }
                    if (is_predicate_loop(s))
                    {
                        predicate_loop_rules(s);
                    }
                }
                for (const Clause& c : s.invariants)
                {
                    if (c.expr == nullptr)
                    {
                        err(c.loc, "an invariant without an expression");
                        continue;
                    }
                    if (!c.loc.known())
                    {
                        err(c.loc, "an invariant has no source position");
                    }
                    // Decision 0038 item 6: an invariant may hold pointer nodes, cells by name, `&x` and `*q` (read like code, with the framing
                    // lowering gives them), so no_ptr_ stays false.  A permission atom is accepted in a loop's invariant (decision 0040 item 5), not in
                    // that of a `do ... while (0)`: it is asserted once like a `check`.
                    in_invariant_ = !once;
                    in_once_invariant_ = once;
                    mark_forall_positions(c.expr, false);
                    expr(*c.expr, Ctx::Annot, false);
                    in_invariant_ = false;
                    in_once_invariant_ = false;
                    if (!c.expr->type.is_bool())
                    {
                        err(c.expr->loc, "an invariant is not a bool");
                    }
                }
                if (s.measure.empty() && !once)
                {
                    err(s.loc, "a loop without a termination measure (decreases, decision 0013)");
                }
                loop_atom_sites(s);
                for (const Clause& c : s.measure)
                {
                    if (list_measure_rules(c, s, once))
                    {
                        continue; // record 0071 item 10: the measure that is a list instance (checked whole there)
                    }
                    in_loop_measure_ = true;
                    getter_measure_rules(c, once ? nullptr : &s);
                    measure(c, Ctx::Annot, "decreases", /*memory_ok=*/true);
                    in_loop_measure_ = false;
                }
                if (s.keeps)
                {
                    keeps_clause(s);
                }
                inv_loop_ = nullptr;
                targets_.push_back(Target {s.jump_id, true});
                scoped(s.body);
                targets_.pop_back();
                if (s.step != nullptr)
                {
                    if (s.form != LoopForm::While)
                    {
                        err(s.step->loc, "a loop step on a `do` loop");
                    }
                    else if (!step_shape(*s.step) && !kept_step_shape(*s.step))
                    {
                        err(s.step->loc,
                            "a loop step that is not an assignment or an expression statement (or a block of them, or an if with both arms such steps)");
                    }
                    else
                    {
                        scoped(s.step);
                    }
                }
                if (s.form != LoopForm::DoOnce)
                {
                    --loop_depth_;
                    loops_.pop_back();
                }
                break;
            }
            case Stmt::Kind::Switch:
            {
                if (s.expr == nullptr || s.body == nullptr)
                {
                    err(s.loc, "a switch without a controlling expression or a body");
                    return;
                }
                if (s.jump_id <= 0)
                {
                    err(s.loc, "a switch without a jump id");
                }
                else
                {
                    register_id(s.jump_id, s.loc);
                }
                expr(*s.expr, Ctx::Body, false); // evaluated once; a call is hoisted like a declaration's initializer
                if (!s.expr->type.is_int())
                {
                    err(s.expr->loc,
                        "a switch on a " + s.expr->type.str() + " (the controlling expression is a promoted integer)");
                }
                if (s.body->kind != Stmt::Kind::Block)
                {
                    err(s.body->loc, "the body of a switch is not a compound statement");
                    return;
                }
                if (!s.body->loc.known())
                {
                    err(s.body->loc, "statement without a source position");
                }
                targets_.push_back(Target {s.jump_id, false});
                scopes_.emplace_back();
                if (declares_cell(*s.body) && !s.body->end_loc.known())
                {
                    err(s.body->loc,
                        "the body of a switch declares a cell but has no closing-brace position (decision 0032 item 8)");
                }
                std::set<std::string> values;
                int defaults {0};
                bool declaration_seen {false};
                bool seen_case {false}; // a case label has come
                for (const Stmt* c : s.body->stmts)
                {
                    if (c == nullptr)
                    {
                        err(s.body->loc, "a null statement in a block");
                        continue;
                    }
                    // record 0073 item 19: the body of a switch is a block too: its statements are judged where they stand, as a Block's are
                    if (c->when != nullptr)
                    {
                        chain_condition_rules(*s.body, *c);
                    }
                    if (c->kind == Stmt::Kind::Case)
                    {
                        seen_case = true;
                        if (!c->loc.known())
                        {
                            err(c->loc, "statement without a source position");
                        }
                        if (declaration_seen)
                        {
                            err(c->loc, "a declaration in the body of a switch that this case label jumps over");
                        }
                        if (c->expr == nullptr)
                        {
                            if (++defaults > 1)
                            {
                                err(c->loc, "a second `default` label in one switch");
                            }
                        }
                        else
                        {
                            // The value is any call-free integer expression of the scrutinee's type (the encoder uses the case constant's
                            // original expression, 0010 item 12); EDG guarantees that the folded values are distinct.
                            no_ptr_ = true;
                            expr(*c->expr, Ctx::Annot, false);
                            no_ptr_ = false;
                            if (!c->expr->type.is_int())
                            {
                                err(c->loc, "a case value that is not an integer");
                            }
                            else if (c->expr->type != s.expr->type)
                            {
                                err(c->loc, "a case value of type " + c->expr->type.str() + " in a switch on " +
                                                s.expr->type.str());
                            }
                            else if (mentions_result_or_local(*c->expr))
                            {
                                err(c->loc, "a case value that is not a constant expression");
                            }
                            if (c->folded.empty())
                            {
                                err(c->loc, "internal: a case without its front-end value");
                            }
                            else if (!front_end_value_fits(c->folded, s.expr->type))
                            {
                                err(c->loc, "the front end's case value '" + c->folded + "' is not a value of " +
                                                s.expr->type.str());
                            }
                            else if (!values.insert(c->folded).second)
                            {
                                err(c->loc, "the case value " + c->folded + " appears twice in one switch");
                            }
                        }
                    }
                    else
                    {
                        // A declaration without an initializer is not executed, but its variable is in scope in the cases (decision 0019 item 6).
                        if (!seen_case && !(c->kind == Stmt::Kind::Decl && c->expr == nullptr))
                        {
                            err(c->loc, "a statement before the first case label of a switch (it is unreachable)");
                        }
                        if ((c->kind == Stmt::Kind::Decl && c->expr != nullptr) || c->kind == Stmt::Kind::GhostDecl)
                        {
                            declaration_seen =
                                true; // a ghost local's initializer is jumped over by a later label too (record 0074 item 15)
                        }
                        child(*c);
                    }
                }
                scopes_.pop_back();
                targets_.pop_back();
                break;
            }
            case Stmt::Kind::Case:
                err(s.loc, "a case label that is not directly in the body of its switch");
                break;
            case Stmt::Kind::Break:
            case Stmt::Kind::Continue:
            {
                const bool is_break {s.kind == Stmt::Kind::Break};
                // The target is the INNERMOST loop or switch for a break, the innermost loop for a continue (a switch in between is
                // skipped): anything else would leave or continue the wrong construct, so it is an inconsistency of the encoder.
                const Target* t {nullptr};
                for (auto it {targets_.rbegin()}; it != targets_.rend(); ++it)
                {
                    if (is_break || it->is_loop)
                    {
                        t = &*it;
                        break;
                    }
                }
                if (t == nullptr)
                {
                    err(s.loc, std::string("a `") + (is_break ? "break" : "continue") + "` outside any " +
                                   (is_break ? "loop or switch" : "loop"));
                }
                else if (s.jump_id <= 0 || t->id != s.jump_id)
                {
                    err(s.loc, std::string("a `") + (is_break ? "break" : "continue") +
                                   "` that does not name the innermost enclosing " +
                                   (is_break ? "loop or switch" : "loop"));
                }
                break;
            }
            case Stmt::Kind::Return:
            {
                if (fn_->ret.is_void())
                {
                    if (s.expr != nullptr)
                    {
                        err(s.expr->loc, "a value returned from void function '" + fn_->c_name + "'");
                    }
                }
                else if (s.expr == nullptr)
                {
                    err(s.loc, "`return;` in non-void function '" + fn_->c_name + "'");
                }
                else
                {
                    if (fn_->ret.is_struct() && s.expr->type.is_struct())
                    {
                        struct_pos_.insert(s.expr); // `return f();`, `return (S){...};`, `return s;` as an Aggregate
                    }
                    expr(*s.expr, Ctx::Body, false);
                    if (s.expr->type != fn_->ret)
                    {
                        err(s.expr->loc,
                            "return of a " + s.expr->type.str() + " from a function returning " + fn_->ret.str());
                    }
                }
                break;
            }
            case Stmt::Kind::Check:
            {
                if (s.expr == nullptr)
                {
                    err(s.loc, "a check without an expression");
                    return;
                }
                if (fn_->lemma && s.from_assert)
                {
                    err(s.loc, "a C `assert` in a lemma's body (record 0074 item 16: `CERASTES_CHECK` only)");
                    return;
                }
                in_check_ = !s.from_assert;
                if (in_check_)
                {
                    mark_forall_positions(s.expr, false);
                }
                expr(*s.expr, s.from_assert ? Ctx::Assert : Ctx::Annot, false);
                in_check_ = false;
                if (!s.expr->type.is_bool())
                {
                    err(s.expr->loc, "a check of type " + s.expr->type.str() + " (it must be a bool)");
                }
                break;
            }
            case Stmt::Kind::Block:
            {
                scopes_.emplace_back();
                if (declares_cell(s) && !s.end_loc.known())
                {
                    err(s.loc,
                        "a block that declares a variable whose address is taken has no closing-brace position (decision 0032 item 8)");
                }
                for (const Stmt* c : s.stmts)
                {
                    if (c == nullptr)
                    {
                        err(s.loc, "a null statement in a block");
                        continue;
                    }
                    if (c->when != nullptr)
                    {
                        chain_condition_rules(s, *c);
                    }
                    child(*c);
                }
                scopes_.pop_back();
                break;
            }
            case Stmt::Kind::Store:
            {
                if (s.addr == nullptr || s.expr == nullptr)
                {
                    err(s.loc, "a store without an address or a value");
                    return;
                }
                // Decision 0044 item 2: a struct Store's value is a Call, an Aggregate or a Field chain over one of them (the other copy sources are expanded into
                // leaf stores by the encoder, decision 0043 item 7); any other struct value there is refused by `expr` as a struct in a position it does not allow.
                if (s.expr->type.is_struct() && s.addr->type.is_ptr() && s.addr->type.pointee != nullptr &&
                    s.addr->type.pointee->is_struct() && struct_source(*s.expr))
                {
                    struct_pos_.insert(s.expr);
                }
                expr(*s.addr, Ctx::Body, false);
                // A compound store's value reads a Deref that shares the address node (decision 0039 item 5): the address is checked once.
                shared_addrs_.insert(s.addr);
                expr(*s.expr, Ctx::Body, false);
                shared_addrs_.erase(s.addr);
                if (!s.addr->type.is_ptr())
                {
                    err(s.addr->loc, "a store through a " + s.addr->type.str() + ", not a pointer");
                }
                else if (s.addr->type.pointee != nullptr && s.addr->type.pointee->is_struct())
                {
                    if (!accepted_pointer(s.addr->type))
                    {
                        err(s.addr->loc,
                            "a store through a " + s.addr->type.str() + ", " + pointer_reason(s.addr->type));
                    }
                    else if (s.expr->type != *s.addr->type.pointee)
                    {
                        err(s.expr->loc, "a store of a " + s.expr->type.str() + " through a " + s.addr->type.str() +
                                             " (the pointee is " + s.addr->type.pointee->str() + ")");
                    }
                    else if (type_index_depth(*s.addr->type.pointee) >= 2U && place_through_index(*s.addr))
                    {
                        // decision 0064 item 13, "Three dimensions" (question 396, shape (ii)): a structure whose type has two index steps (a matrix member) is never written as a whole into a place
                        // reached through an index step (`v[i] = (struct W){...}`, `v[i] = f();`): the leaf path of its matrix would have three index steps from the root object.  The encoder writes
                        // such a copy cell by cell and never produces this store; this is the backstop, by type and by path (a place through a pointer, `*p`, has no index step above it)
                        err(s.loc,
                            "a whole-structure write of " + s.addr->type.pointee->str() +
                                ", whose type has a matrix member, into an element of an array of structures (decision 0064 item 13, three dimensions: a structure is never written as a whole when a leaf path through it, counted from the root object of its place, has three index steps)");
                    }
                }
                else if (accepted_pointer(s.addr->type) && s.expr->type != *s.addr->type.pointee)
                {
                    err(s.expr->loc, "a store of a " + s.expr->type.str() + " through a " + s.addr->type.str() +
                                         " (the pointee is " + s.addr->type.pointee->str() + ")");
                }
                break;
            }
            case Stmt::Kind::Goto:
                if (s.jump_id <= 0)
                {
                    err(s.loc, "a `goto` without a label id");
                }
                break;
            case Stmt::Kind::Label:
                err(s.loc, "a label that is not directly in a block (decision 0015 item 3)");
                break;
            case Stmt::Kind::GhostDecl:
            case Stmt::Kind::GhostAssign:
                err(s.loc, "a ghost statement that is not directly in a block (record 0074 item 15)");
                break;
            case Stmt::Kind::GhostCall:
                err(s.loc, "a lemma call that is not directly in a block (record 0074 item 16)");
                break;
            // record 0077 item 7: `G` of a kept walk; where it may stand is `give_back_rules`'
            case Stmt::Kind::GiveBack:
                if (s.walk == nullptr || s.walk->kind != Stmt::Kind::While || s.var != nullptr || s.expr != nullptr ||
                    s.addr != nullptr)
                {
                    err(s.loc, "a give-back that names no loop, or holds an operand (record 0077 item 7)");
                }
                break;
            // decision 0063 item 4 (M4.5e1e1 part A): built by the Builder; the zero fill of an array member came with part C, the copy with part E
            case Stmt::Kind::ArrayZero:
            {
                // decision 0063 items 4 and 6 (part C): C's zero fill of the array member at `addr` (the address of an array member of a structure local or object; code only)
                if (s.addr == nullptr || !member_array_base(s.addr))
                {
                    err(s.loc,
                        "an array zero-fill of something other than the address of an array member (decision 0063 item 6)");
                    break;
                }
                array_addr_ok_.insert(s.addr);
                expr(*s.addr, Ctx::Body, false);
                break;
            }
            case Stmt::Kind::ArrayCopy:
            {
                // decision 0063 items 4 and 13 (part E): the copy of the array member at `expr` into the one at `addr` (code only): two addresses of array members of one array type
                if (s.addr == nullptr || s.expr == nullptr || !member_array_base(s.addr) || !member_array_base(s.expr))
                {
                    err(s.loc,
                        "an array copy of something other than the addresses of two array members (decision 0063 item 13)");
                    break;
                }
                if (s.addr->type != s.expr->type)
                {
                    err(s.loc, "an array copy between two array members of different types: " + s.expr->type.str() +
                                   " into " + s.addr->type.str() + " (decision 0063 item 13)");
                    break;
                }
                if (s.addr->type.pointee != nullptr && s.addr->type.pointee->element != nullptr &&
                    s.addr->type.pointee->element->is_struct())
                {
                    err(s.loc,
                        "an array copy of a member that is an array of structures (decision 0064 item 12: the copy of such a member is leaf stores per element, Part C2's slice 3, not yet lifted)");
                    break;
                }
                if (arith_form_in_chain(s.expr))
                {
                    // record 0065 item 2 (question 480): the copy of an array member whose SOURCE is reached through `p + i` or `p - i`, at any depth of the address chain, is not built: its Viper
                    // names the source slot `loc(block_of(..), offset_of(..) +- i)`, a term outside the canonical chain the lint reads.  (A structure with no array member copies by leaf reads
                    // and stays built; so does a destination reached through such an element.)
                    err(s.loc,
                        "a copy of an array member from a place reached through `p + i` or `p - i` is not accepted (record 0065 item 2, question 480: copy the structure from `p[i]`, or by its members)");
                    break;
                }
                array_addr_ok_.insert(s.addr);
                array_addr_ok_.insert(s.expr);
                expr(*s.addr, Ctx::Body, false);
                expr(*s.expr, Ctx::Body, false);
                break;
            }
        }
    }

    void register_id(int id, const SrcLoc& loc)
    {
        if (!jump_ids_.insert(id).second)
        {
            err(loc, "jump id " + std::to_string(id) +
                         " is used by two loops or switches, or by a loop or switch and a label");
        }
    }

    void scoped(const Stmt* s)
    {
        if (s == nullptr)
        {
            return;
        }
        scopes_.emplace_back();
        stmt(*s);
        scopes_.pop_back();
    }

    // ---- expressions ----

    // Decision 0021 item 6: no rule about the number or the placement of calls is checked here (a call in a guarded operand, a loop
    // condition or next to another call); lowering decides the order of calls exactly and reports what it cannot place.
    // `void_ok`: a Call of a void function is allowed here (an expression statement).
    struct PathGuard
    {
        std::vector<const Expr*>& path;
        PathGuard(std::vector<const Expr*>& p, const Expr& e) : path {p}
        {
            path.push_back(&e);
        }
        ~PathGuard()
        {
            path.pop_back();
        }
        PathGuard(const PathGuard&) = delete;
        PathGuard& operator=(const PathGuard&) = delete;
    };

    void expr(const Expr& e, Ctx ctx, bool void_ok)
    {
        const PathGuard path_guard {expr_path_, e};
        if (!e.loc.known())
        {
            err(e.loc, "expression without a source position");
        }
        new_form_rules(e, ctx);
        if (cur_forall_ != nullptr)
        {
            // record 0061 items 3-4: the body of a quantifier holds a value computed from the bound variable, the trailing arguments and element reads
            // through pointer arguments, and `old` of one read; no atom, call, write, global, comma or local
            switch (e.kind)
            {
                case Expr::Kind::Const:
                case Expr::Kind::Unary:
                case Expr::Kind::Binary:
                case Expr::Kind::Cond:
                case Expr::Kind::Convert:
                case Expr::Kind::ToBool:
                case Expr::Kind::BoolToInt:
                case Expr::Kind::Old:
                case Expr::Kind::Deref:
                case Expr::Kind::ElemAddr:
                case Expr::Kind::Bound:
                case Expr::Kind::ForallArg:
                case Expr::Kind::Null:
                case Expr::Kind::Forall: // refused as nested by `forall_node`
                    break;
                case Expr::Kind::MemberAddr:
                    // record 0082 item 2: a member step of a read the `Deref` rule admitted; `&p[i].x` and `&p->x` as values are refused with the default's text
                    if (forall_member_steps_.count(&e) != 0U)
                    {
                        break;
                    }
                    [[fallthrough]];
                default:
                    err(e.loc,
                        "a construct in the body of a quantifier that the quantifier does not admit (record 0061 item 4: no atom, call, write, global, local, comma, or the address of a parameter of the function)");
                    return;
            }
        }
        if (e.type.is_void())
        {
            if (e.kind != Expr::Kind::Call)
            {
                err(e.loc, "an expression of type void that is not a call");
            }
            else if (!void_ok)
            {
                err(e.loc, "the value of a void call is used");
            }
        }
        else if (e.type.is_ptr())
        {
            // the address of an array local, the base of an element address, is a pointer to an array (checked by its own case)
            if (!accepted_pointer(e.type) && array_addr_ok_.count(&e) == 0U)
            {
                err(e.loc, "an expression of type " + e.type.str() + ", " + pointer_reason(e.type));
            }
        }
        else if (e.type.is_struct())
        {
            struct_value(e, ctx);
        }
        else if (e.type.is_array())
        {
            err(e.loc,
                "an expression of the array type " + e.type.str() + " (decision 0059 item 2: an array has no value)");
        }
        else if (e.type.is_seq())
        {
            seq_type_gate(e, ctx);
        }
        else if (!value_type(e.type))
        {
            err(e.loc, "an expression of an unsupported type");
        }
        if (pointer_node(e))
        {
            const bool contract {ctx == Ctx::Requires || ctx == Ctx::Ensures};
            if (no_ptr_)
            {
                err(e.loc,
                    "a pointer (or a variable whose address is taken) in an invariant, a measure, a constant or a case value (decision 0032 item 10)");
            }
            else if (contract && e.kind == Expr::Kind::AddrOf)
            {
                err(e.loc,
                    "an address in a contract (decision 0037 item 5: a contract names a pointer parameter, never `&x`)");
            }
            else if (contract && e.kind == Expr::Kind::MemberAddr && ok_members_.count(&e) == 0U)
            {
                err(e.loc,
                    "the address of a member in a contract outside the place of a read or of an atom (decision 0043 item 9: `p->x`, `owns(p->x)`)");
            }
            else if (contract && e.kind == Expr::Kind::GlobalAddr && e.global != nullptr &&
                     e.global->owner != nullptr && ok_globals_.count(&e) == 0U)
            {
                err(e.loc, "the address of the `static` local '" + e.global->c_name +
                               "' in a contract (its name is not in scope there, decision 0041 item 12)");
            }
        }
        if (e.var != nullptr && e.var->ghost && e.kind != Expr::Kind::Local)
        {
            err(e.loc, "a node other than a read of the ghost local '" + e.var->name +
                           "' (its address, an assignment to it: record 0074 item 15)");
            return;
        }
        auto sub = [&](const Expr* x)
        {
            if (x == nullptr)
            {
                err(e.loc, "a missing operand");
                return false;
            }
            expr(*x, ctx, false);
            return true;
        };
        switch (e.kind)
        {
            case Expr::Kind::Const:
                if (e.type.is_bool())
                {
                    if (e.value != "true" && e.value != "false")
                    {
                        err(e.loc, "a bool constant that is not true or false");
                    }
                }
                else if (e.type.is_int())
                {
                    if (!dec::valid(e.value))
                    {
                        err(e.loc, "malformed integer constant '" + e.value + "'");
                    }
                    else if (!e.type.int_type->is_fn && !dec::in_range(e.value, dec::range_of(*e.type.int_type)))
                    {
                        err(e.loc, "constant " + e.value + " does not fit " + e.type.str());
                    }
                }
                break;
            case Expr::Kind::Local:
                if (ctx == Ctx::Requires || ctx == Ctx::Ensures)
                {
                    err(e.loc, "a local variable in a contract (contracts read the formals)");
                    break;
                }
                if (e.var == nullptr || !owned(*e.var) || !visible(*e.var))
                {
                    err(e.loc, "use of a variable that is not declared here");
                    break;
                }
                if (e.type != e.var->type)
                {
                    err(e.loc, "a use of '" + e.var->name + "' with the wrong type");
                }
                // record 0074 item 15: a ghost local is named by ghost statements and annotation expressions only (a `check`, a loop invariant), never by code
                if (e.var->ghost &&
                    !(ctx == Ctx::Annot && !in_loop_measure_ && (in_check_ || in_invariant_ || in_once_invariant_)))
                {
                    err(e.loc,
                        "the ghost local '" + e.var->name +
                            "' named by code, a loop condition, a measure, a constant or an `assert` (record 0074 item 15: a ghost local is named only by ghost statements, a `check` and a loop invariant)");
                }
                break;
            case Expr::Kind::Formal:
                // record 0070 item 9: the argument of the getter under `cerastes_old_value` in a loop invariant is the parameter's entry value
                if (ctx != Ctx::Requires && ctx != Ctx::Ensures &&
                    !(ctx == Ctx::Annot && in_invariant_ && in_old_value_))
                {
                    err(e.loc, "a formal parameter outside a contract");
                    break;
                }
                if (e.index < 0 || static_cast<size_t>(e.index) >= fn_->params.size())
                {
                    err(e.loc, "a formal parameter index out of range");
                    break;
                }
                if (e.type != fn_->params[static_cast<size_t>(e.index)].type)
                {
                    err(e.loc, "a formal parameter with the wrong type");
                }
                break;
            case Expr::Kind::Result:
                if (ctx != Ctx::Ensures)
                {
                    err(e.loc, "the result outside an `ensures`");
                }
                else if (fn_->ret.is_void())
                {
                    err(e.loc, "the result of a void function");
                }
                else if (e.type != fn_->ret)
                {
                    err(e.loc, "the result with the wrong type");
                }
                break;
            case Expr::Kind::Old:
            {
                // record 0065 item 14 (D3, decided in session 4): `old(a[k])` is also accepted in the body of a quantifier of a loop INVARIANT, in exactly one shape (see `old_in_invariant`)
                const bool in_loop_quantifier {ctx == Ctx::Annot && in_invariant_ && cur_forall_ != nullptr};
                if (ctx != Ctx::Ensures && !in_loop_quantifier)
                {
                    err(e.loc, "`old` outside an `ensures`");
                    break;
                }
                if (in_loop_quantifier && !old_in_invariant(e))
                {
                    break;
                }
                if (e.a != nullptr && mentions_result_or_local(*e.a))
                {
                    err(e.loc, "`old` of the result (it has no value on entry)");
                }
                // `old(*(p + i))` is `old` of the element READ (a scalar), which item 7 builds; `old(p + i)` of the pointer VALUE, a difference and an ordering stay refused
                if (e.a != nullptr && mentions_new_pointer_form(*e.a) &&
                    !(e.a->kind == Expr::Kind::Deref && contract_arith_element(*e.a) &&
                      !mentions_new_pointer_form(*e.a->a->b)))
                {
                    err(e.loc,
                        "`old` of a pointer value formed by arithmetic, a pointer difference or an ordering of pointers (record 0065 item 7: C1; `old(*(p + i))`, the read of one element, is accepted)");
                }
                if (cur_forall_ != nullptr && (e.a == nullptr || e.a->kind != Expr::Kind::Deref))
                {
                    err(e.loc,
                        "`old` in the body of a quantifier of anything but the read of one element or cell (record 0061 item 8)");
                    break;
                }
                if (e.type.is_struct() && e.a != nullptr)
                { // `old(s).x` under a Field (decision 0044 item 3): the operand is a struct value in the same position
                    struct_pos_.insert(e.a);
                    field_base_.insert(e.a);
                }
                ++old_depth_;
                if (sub(e.a) && e.a->type != e.type)
                {
                    err(e.loc, "`old` changes the type");
                }
                --old_depth_;
                break;
            }
            case Expr::Kind::Unary:
            {
                // record 0075 item 14: this `!` is the recorded position of a negated quantifier only if `negated_forall` finds its quantifier here, exactly this node
                accepted_neg_forall_ = nullptr;
                if (e.uop == UnaryOp::Not && neg_ok_nodes_.count(&e) != 0U)
                {
                    const Expr* not_node {nullptr};
                    const Expr* f {negated_forall(&e, &not_node)};
                    accepted_neg_forall_ = not_node == &e ? f : nullptr;
                }
                const bool operand_ok {sub(e.a)};
                accepted_neg_forall_ = nullptr;
                if (!operand_ok)
                {
                    break;
                }
                if (e.uop == UnaryOp::Not)
                {
                    if (!e.a->type.is_bool())
                    {
                        err(e.loc, "operand of `!` is " + e.a->type.str() + ", not bool (convert it with to_bool)");
                    }
                    if (!e.type.is_bool())
                    {
                        err(e.loc, "`!` has a non-bool type");
                    }
                }
                else
                {
                    if (!e.a->type.is_int())
                    {
                        err(e.loc, "operand of unary arithmetic is " + e.a->type.str() + ", not an integer");
                    }
                    else if (is_enum(e.a->type))
                    {
                        err(e.loc, "unary arithmetic on a value of the enumeration " + e.a->type.str() +
                                       " (decision 0018 item 6)");
                    }
                    if (e.type != e.a->type)
                    {
                        err(e.loc, "unary arithmetic changes the type");
                    }
                }
                break;
            }
            case Expr::Kind::Binary:
                binary(e, ctx);
                break;
            case Expr::Kind::Cond:
                if (e.a == nullptr || e.b == nullptr || e.c == nullptr)
                {
                    err(e.loc, "a conditional with a missing operand");
                    break;
                }
                expr(*e.a, ctx, false);
                expr(*e.b, ctx, false);
                expr(*e.c, ctx, false);
                if (!e.a->type.is_bool())
                {
                    err(e.loc, "the condition of `?:` is " + e.a->type.str() + ", not bool (convert it with to_bool)");
                }
                {
                    // A Null arm takes the other arm's pointer type (decision 0032 item 7).
                    const bool b_null {e.b->kind == Expr::Kind::Null && e.c->type.is_ptr()};
                    const bool c_null {e.c->kind == Expr::Kind::Null && e.b->type.is_ptr()};
                    if (e.b->type != e.c->type && !b_null && !c_null)
                    {
                        err(e.loc,
                            "the branches of `?:` have different types " + e.b->type.str() + " and " + e.c->type.str());
                    }
                    if (e.type != (b_null ? e.c->type : e.b->type))
                    {
                        err(e.loc, "`?:` has the wrong type");
                    }
                }
                break;
            case Expr::Kind::Null:
                if (!e.type.is_ptr())
                {
                    err(e.loc, "a null pointer constant of type " + e.type.str());
                }
                break;
            case Expr::Kind::AddrOf:
                if (e.var == nullptr || !owned(*e.var) || !visible(*e.var))
                {
                    err(e.loc, "the address of a variable that is not declared here");
                    break;
                }
                if (!e.var->address_taken)
                {
                    err(e.loc, "internal: the address of '" + e.var->name +
                                   "', which is not marked address-taken (decision 0032 item 4)");
                }
                addresses_seen_.push_back(
                    &e); // record 0076 item 17: `address_argument_rules` reads them after the body
                if (e.var->type.is_array())
                {
                    // Decision 0059 item 4: the address of an array local is the base of an element address, nothing else (the decay as a value is part D's).
                    if (array_addr_ok_.count(&e) == 0U)
                    {
                        err(e.loc,
                            "the address of the array '" + e.var->name +
                                "' outside an element address (decision 0059 item 10: the decay of an array is Part D)");
                    }
                    else if (!automatic_array_type(e.var->type, true))
                    {
                        err(e.loc, "the address of '" + e.var->name + "', which is " +
                                       automatic_array_reason(e.var->type, true));
                    }
                    else if (!e.type.is_ptr() || e.type.pointee == nullptr || *e.type.pointee != e.var->type)
                    {
                        err(e.loc, "the address of '" + e.var->name + "' has the wrong type");
                    }
                    break;
                }
                if (!scalar_type(e.var->type) && !accepted_pointer(e.var->type) &&
                    !(e.var->type.is_struct() && structs_.count(e.var->type.struct_type) != 0U))
                {
                    err(e.loc, "the address of '" + e.var->name + "', whose type " + e.var->type.str() +
                                   " is not a bool, an integer, a struct or a pointer to one");
                }
                else if (!e.type.is_ptr() || e.type.pointee == nullptr || *e.type.pointee != e.var->type)
                {
                    err(e.loc, "the address of '" + e.var->name + "' has the wrong type");
                }
                break;
            case Expr::Kind::LiteralAddr:
                literal_addr_rules(e, ctx);
                break;
            case Expr::Kind::StrResult:
            case Expr::Kind::StrRest:
                // record 0078 item 12: `result_string_rules` has read every one of a contract
                if (result_string_seen_.count(&e) == 0U)
                {
                    err(e.loc, "a result's string outside a contract (record 0078 item 12)");
                }
                sub(e.a);
                sub(e.b);
                break;
            case Expr::Kind::GlobalAddr:
            {
                const Global* g {e.global};
                const auto& gs {prog_.globals()};
                if (g == nullptr || g->id < 0 || static_cast<size_t>(g->id) >= gs.size() ||
                    &gs[static_cast<size_t>(g->id)] != g)
                {
                    err(e.loc, "the address of a global that is not in the program");
                    break;
                }
                if (!e.type.is_ptr() || e.type.pointee == nullptr || *e.type.pointee != g->type)
                {
                    err(e.loc, "the address of '" + g->c_name + "' has the wrong type");
                }
                // A `static` local is named only by its function's body (decision 0041 item 12); a contract of any function may hold its implicit atom.
                if (g->owner != nullptr && ctx != Ctx::Requires && ctx != Ctx::Ensures && g->owner != fn_)
                {
                    err(e.loc, "the `static` local '" + g->c_name + "' of '" + g->owner->c_name + "' used in '" +
                                   fn_->c_name + "'");
                }
                break;
            }
            case Expr::Kind::Deref:
                mark_read_places(e.a);
                // record 0065 item 7 (Part C1): `*(p ± i)` and `(p ± i)->m` as a READ of a contract or a loop invariant (a measure: Part D's) are the element read `p[±i]` (items 3 and 7's
                // amendment), a later sub-step of Part C; a `check` reads like code, which builds it (Part A).  Until then they are refused where the blanket refused them
                // Record 0065 items 3 and 7 (Part C, the element read): the read `*(p + i)`, `*(p - i)` of a pointer PARAMETER with a scalar pointee in a `requires` or an `ensures` outside a
                // quantifier is the element read `p[±i]` of record 0060 item 5 (the form is carried by the node, so that its slot, its key and its framing read the sign); every other read
                // through the forms (a member of the element, a loop invariant, a quantifier's body) stays refused
                if (!in_measure_ &&
                    (ctx == Ctx::Requires || ctx == Ctx::Ensures || (ctx == Ctx::Annot && in_invariant_)) &&
                    arith_form_read_chain(e.a) &&
                    !((ctx == Ctx::Requires || ctx == Ctx::Ensures) && cur_forall_ == nullptr &&
                      contract_arith_element(e)))
                {
                    err(e.loc,
                        "a read through `p + i` or `p - i` in an annotation is not accepted yet (record 0065 items 3 and 7: the element read `*(p + i)`, `*(p - i)` is built in a `requires` and an `ensures` over a pointer parameter; a member of the element, a loop invariant and a quantifier's body are not)");
                    break;
                }
                if (cur_forall_ != nullptr)
                {
                    const bool element {e.a != nullptr && (e.a->kind == Expr::Kind::ForallArg ||
                                                           (e.a->kind == Expr::Kind::ElemAddr && e.a->a != nullptr &&
                                                            e.a->a->kind == Expr::Kind::ForallArg))};
                    // `p[i]`, `p[r]` and `*p` over structures: the matcher answers `Class` or `Unindexed` with an empty path, so no rule by the path refuses them
                    if (element && e.type.is_struct())
                    {
                        err(e.loc,
                            "a whole structure read as a value in the body of a quantifier (record 0082 item 2: only a member of the element, `p[i].x`, is read there; M8)");
                        break;
                    }
                    if (!element && !forall_member_read(e, ctx))
                    {
                        err(e.loc,
                            "a read in the body of a quantifier that is not `p[e]`, `*p` or a member of one, of a pointer argument (record 0061 item 4, record 0082 item 2: other members and globals under a binder are M8's, 0041 item 12)");
                        break;
                    }
                    for (const Expr* step {e.a}; !element && step->kind == Expr::Kind::MemberAddr; step = step->a)
                    {
                        forall_member_steps_.insert(step);
                    }
                    // record 0082 items 1 and 4: in a loop invariant the element address of an admitted read is a place of that read (the leaf's place frames it); which
                    // pointers it may stand on is `forall_shape`'s
                    if (const Expr* el {!element && in_invariant_ ? member_chain_root(e.a) : nullptr};
                        el != nullptr && el->kind == Expr::Kind::ElemAddr)
                    {
                        loop_struct_elem_ok_.insert(el);
                    }
                }
                if (ctx == Ctx::Requires || ctx == Ctx::Ensures)
                {
                    mark_contract_place(e.a); // the read of `g`, of `p->x` (decision 0043)
                    if (e.a != nullptr && e.a->kind == Expr::Kind::ElemAddr)
                    {
                        contract_elem_ok_.insert(e.a); // record 0060 item 5: `p[e]` read in a contract
                        // decision 0064 item 7 (Part E, slice 3c-2): `p[e1].a[e2]`, an array member of scalars of an element of a pointer parameter's range (slice 3c-4: or of an array member of structures, `p->v[e1].a[e2]`): the element is read as a structure
                        if (const Expr* mb {e.a->a != nullptr && e.a->a->kind == Expr::Kind::MemberAddr
                                                ? member_chain_root(e.a->a)
                                                : nullptr};
                            mb != nullptr && mb->kind == Expr::Kind::ElemAddr && mb->a != nullptr &&
                            (mb->a->kind == Expr::Kind::Formal || global_array_base(mb->a) || member_array_base(mb->a)))
                        {
                            contract_elem_ok_.insert(mb);
                            contract_struct_elem_ok_.insert(mb);
                        }
                        // decision 0064 items 5 and 13 (Part E, slice 2b): `a[e][e2]` of a row parameter: the row `a[e]` is the base of the element read and nothing else
                        // decision 0064 items 7 and 13 (Part E, slice 3b-4; question 362): the row of a matrix MEMBER (`p->m[e][e2]`, `gt.m[e][e2]`, `r->m[e][e2]`) is that base too
                        if (const RowBase rb {row_base(e.a->a)};
                            ((rb.kind == RowBase::Kind::Param && rb.root != nullptr &&
                              !matrix_param_type(rb.root->type)) ||
                             rb.kind == RowBase::Kind::Global || rb.kind == RowBase::Kind::Member) &&
                            rb.indexes.size() == 1U)
                        {
                            contract_elem_ok_.insert(e.a->a);
                        }
                        // decision 0064 item 13, "Three dimensions" (slice 2b): `a[e][e2][e3]` of a MATRIX-ROW parameter: the row `a[e][e2]` is the base of the element read and the matrix `a[e]` the base
                        // of that row, nothing else; the chain must be exactly as long as the parameter's pointee is deep (a shorter chain is an array-valued read, which stays refused where it stands)
                        else if (rb.kind == RowBase::Kind::Param && rb.root != nullptr &&
                                 rb.root->kind == Expr::Kind::Formal && matrix_param_type(rb.root->type) &&
                                 rb.indexes.size() == 2U)
                        {
                            for (const Expr* step : rb.indexes)
                            {
                                contract_elem_ok_.insert(step);
                            }
                        }
                    }
                    if (const Expr* el {contract_struct_element(e.a)}; el != nullptr)
                    {
                        // decision 0064 item 7 (Part C1): `p[e].x` of a pointer parameter to structures, read as the leaf of the element's slot
                        contract_elem_ok_.insert(el);
                        contract_struct_elem_ok_.insert(el);
                    }
                }
                else if (ctx == Ctx::Annot && (in_invariant_ || in_loop_measure_))
                {
                    // decision 0064 item 10 (Part C1): `p[e].x` of a pointer VARIABLE to structures in a loop invariant or measure (a parameter's local copy; the loop's places frame it by
                    // the slot of the pointer's current value).  A global array's or an array member's element is C2's, `p[e].q[i]` and `*p[e].q` are refused where they stand.
                    if (through_element_pointer(e.a))
                    {
                        err(e.loc,
                            "a read through a pointer loaded from a member of an element of a pointer to structures in a loop invariant or measure (decision 0064 item 10: the range holds the member, not its pointee)");
                        break;
                    }
                    // Only a parameter's own local copy whose function holds a range over structures on that parameter in its `requires` (the encoder's predicate, `struct_range_carried`): a
                    // pointer with only a structure atom is the encoder's rejection ("write `p->x`"), and this is its backstop.
                    if (const Expr* el {member_chain_root(e.a)};
                        e.a != nullptr && e.a->kind == Expr::Kind::MemberAddr && el != nullptr &&
                        el->kind == Expr::Kind::ElemAddr && el->a != nullptr && el->a->kind == Expr::Kind::Local &&
                        el->a->var != nullptr && el->a->var->is_param_copy && fn_ != nullptr &&
                        holds_struct_range_on(*fn_, el->a->var->param_index))
                    {
                        loop_struct_elem_ok_.insert(el);
                    }
                }
                if (e.a != nullptr && shared_addrs_.count(e.a) != 0U)
                { // the address of the enclosing store, already checked (decision 0039 item 5)
                    if (!e.a->type.is_ptr())
                    {
                        err(e.loc, "a dereference of a " + e.a->type.str() + ", not a pointer");
                    }
                    else if (e.a->type.pointee == nullptr || e.type != *e.a->type.pointee)
                    {
                        err(e.loc, "a dereference whose type is not the pointee's");
                    }
                    break;
                }
                if (!sub(e.a))
                {
                    break;
                }
                if (!e.a->type.is_ptr())
                {
                    err(e.loc, "a dereference of a " + e.a->type.str() + ", not a pointer");
                }
                else if (e.a->type.pointee == nullptr || e.type != *e.a->type.pointee)
                {
                    err(e.loc, "a dereference whose type is not the pointee's");
                }
                {
                    // In a contract the place is `*p`, `*result`, `g` or, decision 0043 item 9, a member of one of them (`p->x`, `r->t.y`) or, decision 0045 item 2,
                    // any of those reached through loads and pointer leaves (`**pp`, `*gp`, `p->q->x`, `*s.q`, `*r.q`): the root under MemberAddr, Deref and Field nodes.
                    // record 0060 item 5: the element `p[e]` of a pointer parameter (its ElemAddr is checked where it stands) is rooted at that parameter
                    // decision 0064 item 13 (Part E, slice 2b): `a[e][e2]` of a row parameter is rooted at the parameter's formal under its row
                    const Expr* root {
                        e.a->kind == Expr::Kind::ElemAddr && e.a->a != nullptr
                            ? (member_array_base(e.a->a)
                                   ? (member_chain_root(e.a->a) != nullptr &&
                                              member_chain_root(e.a->a)->kind == Expr::Kind::ElemAddr &&
                                              member_chain_root(e.a->a)->a != nullptr &&
                                              (member_chain_root(e.a->a)->a->kind == Expr::Kind::Formal ||
                                               global_array_base(member_chain_root(e.a->a)->a))
                                          ? member_chain_root(e.a->a)->a
                                      // decision 0064 item 7 (Part E, slice 3c-4): `p->v[e1].a[e2]`: the root of the array member `v` of the structure that holds the element
                                      : (member_chain_root(e.a->a) != nullptr &&
                                         member_chain_root(e.a->a)->kind == Expr::Kind::ElemAddr &&
                                         member_chain_root(e.a->a)->a != nullptr &&
                                         member_array_base(member_chain_root(e.a->a)->a) &&
                                         member_chain_root(member_chain_root(e.a->a)->a) != nullptr)
                                          ? member_chain_root(member_chain_root(e.a->a)->a)
                                          : place_root(e.a->a))
                               : (row_base(e.a->a).kind == RowBase::Kind::Param ||
                                  row_base(e.a->a).kind == RowBase::Kind::Global)
                                   ? row_base(e.a->a).root
                               : row_base(e.a->a).kind == RowBase::Kind::Member ? place_root(row_base(e.a->a).root)
                                                                                : e.a->a)
                        : contract_struct_element(e.a) != nullptr ? contract_struct_root(contract_struct_element(e.a))
                                                                  : place_root(e.a)};
                    if ((ctx == Ctx::Requires || ctx == Ctx::Ensures) && root->kind != Expr::Kind::Formal &&
                        root->kind != Expr::Kind::GlobalAddr && root->kind != Expr::Kind::ForallArg &&
                        !(ctx == Ctx::Ensures && root->kind == Expr::Kind::Result))
                    {
                        err(e.loc,
                            "a dereference in a contract of something other than a pointer parameter, a global or, in an `ensures`, the result, or a member of one of them, "
                            "or a place reached from one of them through loads (decisions 0037 item 5, 0040 items 4 and 6, 0041 item 7, 0043 item 9, 0045 item 2)");
                    }
                    else if ((ctx == Ctx::Requires || ctx == Ctx::Ensures) && root->kind == Expr::Kind::GlobalAddr &&
                             root->global != nullptr && root->global->owner != nullptr && !root->global->owning &&
                             !owning_leaf_place(e.a))
                    {
                        // an owning `static` local is read only by the deep atom the encoder adds (decision 0054 item 5), and an owning leaf of a `static`
                        // struct local only by the closure clause of its implicit `owns(s)` (decision 0055 item 3)
                        err(e.loc, "a read of the `static` local '" + root->global->c_name +
                                       "' in a contract (its name is not in scope there, decision 0041 item 12)");
                    }
                }
                break;
            case Expr::Kind::Atom:
            {
                // Record 0060 item 3: a range atom stands in a function's `requires` and `ensures` and nowhere else (a loop invariant is M8's, record 0065 items 1 and 14, question 237).
                if (is_range_atom(e.atom) && ctx != Ctx::Requires && ctx != Ctx::Ensures)
                {
                    err(e.loc,
                        "a range permission atom (`owns_range`, `reads_range`) outside the `requires` and `ensures` of a function (record 0060 item 3; in a loop invariant: M8, record 0065 items 1 and 14, question 237)");
                    break;
                }
                // Decision 0037 item 5: owns(*p), reads(*p) and live(p) of a pointer parameter p, in a contract, outside `old`.  Where it may
                // stand and how it pairs with its partner is checked by `atoms`.  Decision 0040 item 5: the same of a pointer variable (a Local) in the
                // invariant of a loop (not a `do ... while (0)`); `loop_atom_sites` checks the positions.  A measure, a `check` and code hold none
                // (decision 0038 item 10): refused here, the backstop of the encoder's rejection.
                if (ctx != Ctx::Requires && ctx != Ctx::Ensures && !(ctx == Ctx::Annot && in_invariant_))
                {
                    err(e.loc,
                        "a permission atom outside a contract and a loop invariant (decision 0038 item 10: a measure, a `check` and code hold none; a `do ... while (0)` invariant, never)");
                    break;
                }
                if (old_depth_ > 0)
                {
                    err(e.loc, "a permission atom under `old`");
                    break;
                }
                if (!e.type.is_bool())
                {
                    err(e.loc, "a permission atom is not a bool");
                }
                if (e.zero_line && (e.atom != AtomKind::OwnsBlock || e.b == nullptr))
                {
                    err(e.loc,
                        "the zero-fill mark on a permission atom that is not a counted `owns_block` (record 0075 item 16)");
                }
                if (e.vlibc_block && e.atom != AtomKind::OwnsBlock)
                {
                    err(e.loc,
                        "the vlibc mark on a permission atom that is not an `owns_block` (decision 0052 item 7)");
                }
                if (is_range_atom(e.atom))
                {
                    range_atom_operands(e, ctx);
                    break;
                }
                if (e.atom != AtomKind::OwnsBlock)
                {
                    // the operand of `owns`, `reads` and `live` is a PLACE (`p[e].x`, `v[e]`), not a value: its element steps are places, as a read's are (`read_places_`)
                    mark_read_places(e.a);
                }
                if (e.atom == AtomKind::OwnsBlock)
                {
                    // Decision 0047 item 4 and decision 0054 item 2: `owns_block(E)` of a pointer VALUE `E`: a pointer parameter or, in an `ensures`, the result, or
                    // a pointer reached from a parameter, a global or the result through loads, members and pointer leaves (`*pp`, `p->q`, `g`, `*gp`, `r->q`, `s.q`):
                    // the whole heap block, with no ghost amount.  In an invariant (d2b) or under `old` it is refused.
                    if (e.implicit_atom || e.amount != -1)
                    {
                        err(e.loc,
                            "an `owns_block` atom with a ghost amount or marked implicit (decision 0047 item 4)");
                    }
                    if (e.b != nullptr)
                    {
                        // Record 0065 items 16 and 21 (M4.5e2 Part H1): `owns_block(p, n)` carries its count in `b`.  Where the atom may stand is `counted_block_rule`'s (per function,
                        // from `block_atoms`); here only that it is in an `ensures` and that the count is a well-formed expression
                        if (ctx != Ctx::Ensures || in_invariant_)
                        {
                            err(e.loc,
                                "a counted `owns_block` atom outside the `ensures` of an allocation view (record 0065 items 16, 21: `owns_block(p, n)` of a user function is M8)");
                            break;
                        }
                        if (!sub(e.b))
                        {
                            break;
                        }
                    }
                    if (e.a == nullptr || !sub(e.a))
                    {
                        break;
                    }
                    // The pointer is a value: the parameter or the result itself, or a load or a pointer leaf (`Deref`, `Field`); the address of a member or of a
                    // global is no block's start.
                    const Expr* broot {place_root(e.a)};
                    // In a loop invariant (decision 0054 item 4) the pointer is a pointer variable (a plain local; a cell by name is an owner in memory, M4.5d2b2a Part C)
                    // or a place reached from one, or from a global, through loads and members; a parameter is its local copy there.
                    const bool value_form {e.a->kind == Expr::Kind::Formal || e.a->kind == Expr::Kind::Result ||
                                           e.a->kind == Expr::Kind::Deref || e.a->kind == Expr::Kind::Field ||
                                           (in_invariant_ && e.a->kind == Expr::Kind::Local)};
                    // Record 0087 item 4: in an invariant, the one value read through an address-taken variable that is admitted is `v->data` (taken_owner_field)
                    const bool taken_owner_member {taken_owner_field(*e.a)};
                    // two `owning` members below such a `v` (`v->data->x`): the encoder also adds this atom by itself to `owns_block(v->data)`, so the text names it
                    const Expr* above {in_invariant_ && owning_member_read(*e.a) != nullptr ? e.a->a->a : nullptr};
                    const bool below_taken_owner {above != nullptr && taken_owner_field(*above)};
                    const bool rooted {
                        broot != nullptr &&
                        (in_invariant_
                             ? ((broot->kind == Expr::Kind::Local && broot->var != nullptr &&
                                 !broot->var->address_taken) ||
                                taken_owner_member ||
                                (broot->kind == Expr::Kind::GlobalAddr && e.a->kind != Expr::Kind::GlobalAddr) ||
                                // decision 0055 item 7: the leaf of a struct local (`s.q`, `s.t.q`: a load through a member of its cell)
                                (broot->kind == Expr::Kind::AddrOf && broot->var != nullptr &&
                                 broot->var->type.is_struct() && e.a->kind == Expr::Kind::Deref))
                             : (broot->kind == Expr::Kind::Formal || broot->kind == Expr::Kind::GlobalAddr ||
                                (broot->kind == Expr::Kind::Result && ctx == Ctx::Ensures)))};
                    if (below_taken_owner)
                    {
                        const std::string v {above->a->a->var->name};
                        const std::string outer {owning_member_read(*above)->name};
                        const std::string inner {owning_member_read(*e.a)->name};
                        err(e.loc, "an `owns_block` atom of `" + v + "->" + outer + "->" + inner +
                                       "` in a loop invariant, where the address of `" + v + "` is taken (where `*" +
                                       v + "->" + outer + "` has the `owning` member `" + inner +
                                       "`, cerastes also adds this atom by itself to `owns_block(" + v + "->" + outer +
                                       ")`; do not take the address of `" + v + "`) (decision 0087 item 4)");
                    }
                    else if (!value_form || !rooted)
                    {
                        err(e.loc,
                            "an `owns_block` atom of something other than a pointer parameter, a pointer reached from a parameter or a global through loads and members or, in an `ensures`, the result (decisions 0047 item 4, 0054 item 2)");
                    }
                    else if (!accepted_pointer(e.a->type))
                    {
                        err(e.loc,
                            "an `owns_block` atom of something that is not a pointer to a bool, an integer, a struct or a pointer");
                    }
                    else if (e.a->type.pointee != nullptr && e.a->type.pointee->is_struct() &&
                             e.a->type.pointee->struct_type != nullptr &&
                             struct_has_aggregate_array(*e.a->type.pointee->struct_type))
                    {
                        err(e.loc,
                            std::string(
                                "an `owns_block` atom of a pointer to a struct with an array member of structures or arrays (") +
                                kItem15 + ")");
                    }
                    break;
                }
                if (e.a != nullptr && !in_invariant_)
                {
                    mark_contract_place(e.a); // `owns(g)` / `reads(g)` / `owns(p->x)` of a contract
                }
                // record 0073 "Not built" (Part P, M8; the reader refuses it first): a permission atom over the PAYLOAD member of a node (`owns(e->rec)`): a node with a payload is handed over folded, as an instance
                if (e.a != nullptr && e.a->kind == Expr::Kind::MemberAddr && e.a->a != nullptr &&
                    e.a->a->type.is_ptr() && e.a->a->type.pointee != nullptr && e.a->a->type.pointee->is_struct() &&
                    e.a->a->type.pointee->struct_type != nullptr && e.a->index >= 0 &&
                    static_cast<size_t>(e.a->index) < e.a->a->type.pointee->struct_type->members.size() &&
                    is_node_payload(*e.a->a->type.pointee->struct_type,
                                    e.a->a->type.pointee->struct_type->members[static_cast<size_t>(e.a->index)]))
                {
                    err(e.loc,
                        "a permission atom over the payload '" +
                            e.a->a->type.pointee->struct_type->members[static_cast<size_t>(e.a->index)].name +
                            "' of a node (record 0073 \"Not built\": M8; hand the node over folded, as an instance)");
                    break;
                }
                // decision 0063 item 7 (part C): `owns(p->a)` / `reads(p->a)` of a whole array member: the atom's place is the address of the member, a pointer to an array type
                const bool member_array_atom {member_array_base(e.a)};
                if (member_array_atom)
                {
                    if (e.atom != AtomKind::Owns && e.atom != AtomKind::Reads)
                    {
                        err(e.loc,
                            "a permission atom on an array member in a loop invariant, or a `live` of one (decision 0063 item 7: a written atom on a structure place with an array member is M8's)");
                        break;
                    }
                    if (in_invariant_)
                    {
                        // decision 0064 item 15 (Part D, step B): a written `owns(p->a)` of an array member of scalars, read from a pointer variable; `reads` has no fixture (S48 (k)) and
                        // an aggregate element stays rejected (question 348)
                        if (e.atom == AtomKind::Reads)
                        {
                            err(e.loc,
                                "a `reads` atom on an array member in a loop invariant (decision 0064 item 15: S48 (k) covers `owns` only; a written `reads` of an array part is M8's)");
                            break;
                        }
                        // the member's own element, or any aggregate-element array member of the structure it belongs to (audit round D2, finding 3: question 348 is about the structure)
                        if (member_array_is_aggregate(e.a) ||
                            (e.a->a != nullptr && pointee_has_aggregate_array(e.a->a->type)))
                        {
                            err(e.loc,
                                std::string(
                                    "a permission atom on an array member of structures or arrays in a loop invariant (") +
                                    kItem15 + ")");
                            break;
                        }
                        if (e.a->a == nullptr || e.a->a->kind != Expr::Kind::Local || e.a->a->var == nullptr ||
                            e.a->a->var->address_taken || !e.a->a->type.is_ptr())
                        {
                            err(e.loc,
                                "a written `owns` atom on an array member reached other than directly from a pointer variable (decision 0064 item 15: only `owns(p->a)` of a pointer variable `p` is built)");
                            break;
                        }
                    }
                    array_addr_ok_.insert(e.a);
                }
                // decision 0064 item 4 (a backstop gap closed in part A): a written `owns(*q)` or `reads(*q)` of a loop invariant on a structure with an array member has no rows yet (its
                // array parts are a written atom's: M4.5e1e2 Part D; lowering reports an internal error through its guarded leaf walk)
                if (in_invariant_ && !member_array_atom && (e.atom == AtomKind::Owns || e.atom == AtomKind::Reads) &&
                    pointee_has_array(e.a->type))
                {
                    // decision 0064 item 15 (Part D, step B): a written `owns(*p)` of a pointer variable `p` whose structure has array members of scalars is built; `reads` (S48 (k) did not
                    // cover it), an aggregate element (question 348) and a pointer read through memory are refused
                    if (e.atom == AtomKind::Reads)
                    {
                        err(e.loc,
                            "a `reads` atom on a structure with an array member in a loop invariant (decision 0064 item 15: S48 (k) covers `owns` only; a written `reads` of an array part is M8's)");
                        break;
                    }
                    if (pointee_has_aggregate_array(e.a->type))
                    {
                        err(e.loc,
                            std::string(
                                "a permission atom on a structure with an array member of structures or arrays in a loop invariant (") +
                                kItem15 + ")");
                        break;
                    }
                    if (e.a->kind != Expr::Kind::Local || e.a->var == nullptr || e.a->var->address_taken)
                    {
                        err(e.loc,
                            "a written `owns` atom on a structure with an array member reached other than directly from a pointer variable (decision 0064 item 15: only `owns(*p)` of a pointer variable `p` is built)");
                        break;
                    }
                }
                if (!sub(e.a))
                {
                    break;
                }
                {
                    // The place of the atom (decision 0043 item 9): the pointer `a` itself (`owns(*p)`, `live(p)`) or a member address under it (`owns(p->x)`).
                    // Decision 0045 item 2: the place of the atom is `member_root(a)` (the base pointer) under any number of loads and pointer leaves; `steps` are
                    // the steps from the root to the base (the member tail comes last in place_root's steps and is not one of them).
                    const Expr* root {member_root(e.a)};
                    const bool member {root != e.a};
                    std::vector<int> steps;
                    const Expr* place {place_root(e.a, &steps)};
                    // the base pointer is reached through a load or a pointer leaf
                    const bool stepped {steps.size() > atom_place(e).path.size()};
                    if (e.implicit_atom && e.a->kind == Expr::Kind::Formal && pointee_has_aggregate_array(e.a->type))
                    {
                        err(e.loc,
                            std::string(
                                "the implicit atom of an `owning` pointer to a struct with an array member of structures or arrays (") +
                                kItem15 + ")");
                    }
                    if (e.implicit_atom && !(e.atom == AtomKind::Owns && !member &&
                                             ((e.a->kind == Expr::Kind::GlobalAddr && e.a->global != nullptr &&
                                               e.a->global->owner != nullptr) ||
                                              e.a->kind == Expr::Kind::Formal)))
                    {
                        err(e.loc,
                            "an implicit atom that is not the `owns` of a `static` local or of an `owning` parameter (decisions 0041 item 12, 0052 item 2)");
                    }
                    if (in_invariant_ && place->kind == Expr::Kind::GlobalAddr && !stepped)
                    {
                        err(e.loc,
                            "a permission atom on a global in a loop invariant (decision 0041 item 10: the globals the function holds are in every loop's invariant already)");
                        break;
                    }
                    // A contract's place has a Formal, a global or (an `ensures`; decision 0052 item 2) the result for
                    // its root; an
                    // invariant's a pointer variable, the address of a cell or (through a load) a global.
                    const bool root_ok {
                        in_invariant_ ? (place->kind == Expr::Kind::Local || place->kind == Expr::Kind::AddrOf ||
                                         (place->kind == Expr::Kind::GlobalAddr && stepped))
                                      : (place->kind == Expr::Kind::Formal || place->kind == Expr::Kind::GlobalAddr ||
                                         (ctx == Ctx::Ensures && place->kind == Expr::Kind::Result))};
                    // A load that is not of a pointer (`owns(*(*p))` of an `int *p`) is no place's address: the operand must be a pointer unless it is the root itself.
                    if (!root_ok || (place != e.a && !e.a->type.is_ptr()))
                    {
                        err(e.loc,
                            in_invariant_
                                ? "a permission atom of an invariant of something other than a pointer variable, a cell or a place reached from one (decisions 0040 item 5, 0045 item 2)"
                                : "a permission atom of something other than a pointer parameter or a global, or a member of one, or a place reached from one through loads "
                                  "(decisions 0037 item 5, 0041 item 7, 0043 item 9, 0045 item 2)");
                    }
                    else if (!accepted_pointer(e.a->type) && !member_array_atom)
                    {
                        err(e.loc,
                            "a permission atom of something that is not a pointer to a bool, an integer, a struct or a pointer");
                    }
                    else if (member_array_atom && stepped && member_array_is_aggregate(e.a))
                    {
                        err(e.loc,
                            std::string(
                                "a permission atom on an array member of structures or arrays of a place reached through a heap read (") +
                                kItem15 + ")");
                    }
                    else if (stepped && !member_array_atom && pointee_has_aggregate_array(e.a->type))
                    {
                        // decision 0064 item 15 (question 348): `owns(*p->q)` of a structure with an array member of aggregates behind a load stays rejected; an array member of scalars is built
                        err(e.loc,
                            std::string(
                                "a permission atom on a structure with an aggregate array member of a place reached through a heap read (") +
                                kItem15 + ")");
                    }
                    else if (member && e.atom == AtomKind::Live)
                    {
                        err(e.loc,
                            "`live` of the address of a member (decision 0043 item 9: `live(p)` names the pointer)");
                    }
                    else if (place->kind == Expr::Kind::GlobalAddr && !stepped && e.atom == AtomKind::Live)
                    {
                        err(e.loc,
                            "`live` of the address of a global (decision 0041 item 7: a global's liveness is never in doubt)");
                    }
                    else if (place->kind == Expr::Kind::GlobalAddr && place->global != nullptr &&
                             place->global->owner != nullptr && !e.implicit_atom)
                    {
                        err(e.loc, "a permission atom the user wrote on the `static` local '" + place->global->c_name +
                                       "' (its name is not in scope in a contract, decision 0041 item 12)");
                    }
                }
                break;
            }
            case Expr::Kind::MemberAddr:
            {
                // Decision 0043 item 5: `&a->m` of a pointer `a` to a struct and a member index of it; the node is a place or a value by its context
                // (Expr::Kind::MemberAddr), and in a contract only a place rooted at a parameter, a global or, in an `ensures`, the result.
                if (const Expr* step {e.a}; step != nullptr)
                {
                    while (step->kind == Expr::Kind::ReportAt && step->a != nullptr)
                    {
                        step = step->a;
                    }
                    if (step->kind == Expr::Kind::ElemAddr)
                    {
                        member_steps_.insert(step);
                    }
                }
                if (!sub(e.a))
                {
                    break;
                }
                const Type& at {e.a->type};
                if (!at.is_ptr() || at.pointee == nullptr || !at.pointee->is_struct() ||
                    at.pointee->struct_type == nullptr)
                {
                    err(e.loc, "the address of a member of a " + at.str() + ", not a pointer to a struct");
                    break;
                }
                const StructType& st {*at.pointee->struct_type};
                if (e.index < 0 || static_cast<size_t>(e.index) >= st.members.size())
                {
                    err(e.loc, "the address of member " + std::to_string(e.index) + " of " + st.c_name +
                                   ", which has " + std::to_string(st.members.size()) + " members");
                    break;
                }
                if (!e.type.is_ptr() || e.type.pointee == nullptr ||
                    *e.type.pointee != st.members[static_cast<size_t>(e.index)].type)
                {
                    err(e.loc, "the address of the member '" + st.members[static_cast<size_t>(e.index)].name + "' of " +
                                   st.c_name + " has the wrong type");
                }
                if (ctx == Ctx::Requires || ctx == Ctx::Ensures)
                {
                    // decision 0045 item 2: under loads and pointer leaves too (`p->q->x`)
                    const Expr* sel {contract_struct_element(&e)};
                    const Expr* root {sel != nullptr && contract_struct_elem_ok_.count(sel) != 0U
                                          ? contract_struct_root(sel)
                                          : place_root(&e)};
                    if (root->kind != Expr::Kind::Formal && root->kind != Expr::Kind::GlobalAddr &&
                        !(ctx == Ctx::Ensures && root->kind == Expr::Kind::Result) &&
                        // record 0082 item 2: a member step of an admitted read is rooted at the quantifier's pointer argument
                        !(root->kind == Expr::Kind::ForallArg && forall_member_steps_.count(&e) != 0U))
                    {
                        err(e.loc,
                            "a member address in a contract that is not rooted at a pointer parameter, a global or, in an `ensures`, the result, or reached from one through loads "
                            "(decisions 0043 item 9, 0045 item 2)");
                    }
                }
                break;
            }
            case Expr::Kind::Convert:
                if (!sub(e.a))
                {
                    break;
                }
                if (e.a->type.is_ptr() || e.type.is_ptr())
                {
                    err(e.loc,
                        "a conversion between " + e.a->type.str() + " and " + e.type.str() + " (decision 0032 item 3)");
                    break;
                }
                if (!e.a->type.is_int() || !e.type.is_int())
                {
                    err(e.loc, "a conversion between " + e.a->type.str() + " and " + e.type.str() +
                                   " (use to_bool / bool_to_int for bool)");
                }
                break;
            case Expr::Kind::ToBool:
                if (!sub(e.a))
                {
                    break;
                }
                if (!e.a->type.is_int() && !e.a->type.is_ptr())
                {
                    err(e.loc, "to_bool of a " + e.a->type.str());
                }
                if (!e.type.is_bool())
                {
                    err(e.loc, "to_bool does not give a bool");
                }
                break;
            case Expr::Kind::BoolToInt:
                if (!sub(e.a))
                {
                    break;
                }
                if (!e.a->type.is_bool())
                {
                    err(e.loc, "bool_to_int of a " + e.a->type.str());
                }
                if (!e.type.is_int())
                {
                    err(e.loc, "bool_to_int does not give an integer");
                }
                else if (is_enum(e.type))
                {
                    err(e.loc, "bool_to_int to the enumeration " + e.type.str() + " (decision 0018 item 5)");
                }
                break;
            case Expr::Kind::ReportAt:
                if (sub(e.a) && e.type != e.a->type)
                {
                    err(e.loc, "report_at changes the type");
                }
                break;
            case Expr::Kind::Field:
                field_value(e, ctx);
                break;
            case Expr::Kind::Aggregate:
                aggregate_value(e, ctx);
                break;
            case Expr::Kind::Call:
                call(e, ctx);
                break;
            case Expr::Kind::Apply:
                apply(e, ctx);
                break;
            // record 0069 item 2: an instance of a read predicate; only the positions of `instance_ok_`
            case Expr::Kind::Instance:
                instance_node(e, ctx);
                break;
            // record 0069 items 8 and 10 (M4.5f1 Part B)
            case Expr::Kind::Unfolding:
                unfolding_node(e, ctx);
                break;
            case Expr::Kind::OldValue:
                old_value_node(e, ctx);
                break;
            // record 0074 items 2, 3, 6 and 11 (M4.5f3 Part A3)
            case Expr::Kind::SeqEmpty:
            case Expr::Kind::SeqOne:
            case Expr::Kind::SeqLen:
            case Expr::Kind::SeqAt:
            case Expr::Kind::SeqCat:
            case Expr::Kind::SeqTake:
            case Expr::Kind::SeqDrop:
            case Expr::Kind::SeqEq:
                seq_node_rules(e, ctx);
                break;
            // record 0075 item 4 (rules S6 and S8)
            case Expr::Kind::StrLen:
                str_len_node(e, ctx);
                break;
            case Expr::Kind::AssignE:
                assign_value(e, ctx);
                break;
            case Expr::Kind::StoreE:
                store_value(e, ctx);
                break;
            case Expr::Kind::Comma:
                comma(e, ctx);
                break;
            case Expr::Kind::Forall:
                forall_node(e, ctx);
                break;
            case Expr::Kind::Bound:
                if (cur_forall_ == nullptr || cur_forall_->bound_id != e.bound_id)
                {
                    err(e.loc, "a quantifier's bound variable outside its quantifier (record 0061 item 5)");
                }
                else if (!e.type.is_int() || e.type.int_type != cur_forall_->bound_type)
                {
                    err(e.loc, "a bound variable whose type is not its quantifier's");
                }
                break;
            case Expr::Kind::ForallArg:
                if (cur_forall_ == nullptr || cur_forall_->bound_id != e.bound_id)
                {
                    err(e.loc, "an argument of a quantifier outside its quantifier (record 0061 item 5)");
                }
                else if (e.arg_index < 0 || static_cast<size_t>(e.arg_index) >= cur_forall_->args.size())
                {
                    err(e.loc, "an argument of a quantifier past its arguments");
                }
                else if (cur_forall_->args[static_cast<size_t>(e.arg_index)] == nullptr ||
                         (e.type != cur_forall_->args[static_cast<size_t>(e.arg_index)]->type &&
                          !array_decay_of(e.type, *cur_forall_->args[static_cast<size_t>(e.arg_index)])))
                {
                    err(e.loc, "an argument of a quantifier whose type is not the argument's");
                }
                break;
            case Expr::Kind::ElemValue:
                elem_value(e, ctx);
                break;
            case Expr::Kind::PtrDiff:
            {
                // record 0065 item 4 (Part A, sub-step A2): two pointers of one accepted type, a signed result; in an annotation (item 7, Part C1d) a requires, an ensures, a loop invariant and a
                // `check` take it, and `new_form_rules` refuses it in a measure, a `pure` function's contract, a count, an offset, an index and a trailing quantifier argument
                if (!sub(e.a) || !sub(e.b))
                {
                    break;
                }
                pointer_pair_rules(e, "a pointer difference");
                if (!e.type.is_int() || e.type.int_type == nullptr || e.type.int_type->is_enum ||
                    !e.type.int_type->is_signed)
                {
                    err(e.loc, "a pointer difference gives " + e.type.str() +
                                   ", not a signed integer type (record 0065 item 4)");
                }
                break;
            }
            case Expr::Kind::ElemAddr:
            {
                // record 0065 items 1 and 7 (Part C0): in a contract the address of an element as a VALUE (`&p[e]`, `p + i`; the operand of `p[e]` is a read and in `contract_elem_ok_`) is
                // taken over a pointer PARAMETER alone, and never over a row pointer; the refusals that follow are the ones that were there
                if ((ctx == Ctx::Requires || ctx == Ctx::Ensures) && contract_elem_ok_.count(&e) == 0U)
                {
                    if (e.type.is_ptr() && e.type.pointee != nullptr && e.type.pointee->is_array())
                    {
                        err(e.loc,
                            "the address of a row of an array of arrays in a contract (`&m[k]`, `m + k`) is not accepted (record 0065 item 1, question 492: no arithmetic and no atom on a row pointer)");
                    }
                    else if (e.a == nullptr || e.a->kind != Expr::Kind::Formal)
                    {
                        err(e.loc,
                            "the address of an element in a contract over a base that is not a pointer parameter (a global or `static` array, an array member, the result) is M8's (record 0065 items 1 and 7, question 491)");
                    }
                }
                // Decision 0063 item 4: the address of an array member is the base of an element in the Builder and refused here until part C accepts it, whatever the
                // position; the address of a global or `static` array (part B) is a named base, as an array local's is.
                // Part C: the address of an array member (`MemberAddr` of a pointer to an array type) is the named base of an element too (`s.a[i]`, `p->a[i]`, `t.s.a[i]`): its block is
                // its structure's, so it is no pointer value but the place of the array.
                if (e.elem_form != ElemForm::Subscript && e.type.is_ptr() && e.type.pointee != nullptr &&
                    e.type.pointee->is_array())
                {
                    // record 0065 item 2 (question 479): no arithmetic on a row pointer, `m + i` included, and `m - i` (the row `-i`) least of all: no position takes the address of a row as a value
                    // and no reader of a row's indexes takes either form.  (`a + i` over a named array of scalars has the element's pointer type and is not this.)  The encoder rejects it
                    // at its C line; this is the backstop.
                    err(e.loc,
                        "the address `" +
                            (e.c_text.empty() ? std::string(e.elem_form == ElemForm::Sub ? "m - i" : "m + i")
                                              : e.c_text) +
                            "` of a row of an array of arrays is not accepted (record 0065 item 2, question 479: no arithmetic on a row pointer)");
                    break;
                }
                const bool member_base {member_array_base(e.a)};
                if (member_base)
                {
                    array_addr_ok_.insert(e.a);
                    if (ctx == Ctx::Requires || ctx == Ctx::Ensures)
                    {
                        mark_contract_place(e.a);
                    }
                }
                // Decision 0059 item 4: the address of element `b` of the array local whose address is `a`; a pointer base is part D's.
                // Record 0060 item 5: in a contract the element is a READ (`p[e]`, the operand of a Deref) of a pointer parameter, with an index that reads no memory;
                // its address as a value (`&p[e]`, `p + i`) is M8's where the base is not a pointer parameter (record 0065 items 1 and 7, question 236).
                if (ctx == Ctx::Requires || ctx == Ctx::Ensures)
                {
                    // record 0065 item 7 (Part C2): the address as a VALUE (`&p[e]`, `p + i`, `p - i`) over a pointer parameter whose pointee is no array (the top of this case refused every other base
                    // and a row pointer); an element atom is item 9's and stays refused where it is read
                    const bool value_form {contract_elem_ok_.count(&e) == 0U && e.a != nullptr &&
                                           e.a->kind == Expr::Kind::Formal && !member_base};
                    if (contract_elem_ok_.count(&e) == 0U && !value_form)
                    {
                        err(e.loc,
                            "the address of an array element in a contract is a read only as the operand of `p[e]`; used as a value over a base that is not a pointer parameter (`&g[1]`, `s.a + 1`) it is M8's (record 0065 items 1 and 7, question 491)");
                        break;
                    }
                    if (e.a == nullptr || e.b == nullptr ||
                        (e.a->kind != Expr::Kind::Formal && !global_array_base(e.a) && !member_base &&
                         row_base(e.a).kind != RowBase::Kind::Param && row_base(e.a).kind != RowBase::Kind::Global &&
                         row_base(e.a).kind != RowBase::Kind::Member &&
                         !(cur_forall_ != nullptr && e.a->kind == Expr::Kind::ForallArg)))
                    {
                        err(e.loc,
                            "an element read in a contract of anything but a pointer parameter or a global array (record 0060 item 5, decision 0063 item 7)");
                        break;
                    }
                    if (row_base(e.a).kind == RowBase::Kind::Global && row_base(e.a).root->global->owner != nullptr)
                    {
                        err(e.loc, "a read of the `static` local '" + row_base(e.a).root->global->c_name +
                                       "' in a contract (its name is not in scope there, decision 0041 item 12)");
                        break;
                    }
                    if (global_array_base(e.a) && e.a->global->owner != nullptr)
                    {
                        err(e.loc, "a read of the `static` local '" + e.a->global->c_name +
                                       "' in a contract (its name is not in scope there, decision 0041 item 12)");
                        break;
                    }
                    if (member_base)
                    {
                        // the member chain of the element read in a contract is pure members over a parameter, the result (an `ensures`) or a global: a heap read on the way (`p->q->a[i]`) is
                        // question 306's (M4.5e1e2), and the `static` local of another function has no name here
                        const Expr* root {member_chain_root(e.a)};
                        if (root == nullptr ||
                            !(root->kind == Expr::Kind::Formal || root->kind == Expr::Kind::GlobalAddr ||
                              (ctx == Ctx::Ensures && root->kind == Expr::Kind::Result) ||
                              // decision 0064 item 7 (Part E, slice 3c-2): the member of an element of a pointer parameter's range (`p[e1].a`)
                              (root->kind == Expr::Kind::ElemAddr && root->a != nullptr &&
                               (root->a->kind == Expr::Kind::Formal ||
                                (global_array_base(root->a) && root->a->global->owner == nullptr) ||
                                // decision 0064 item 7 (Part E, slice 3c-4): or of an array MEMBER of structures (`p->v[e1].a`) whose structure is reached by pure members from a parameter, a
                                // global or, in an `ensures`, the result
                                (member_array_base(root->a) &&
                                 [&]
                                 {
                                     const Expr* r2 {member_chain_root(root->a)};
                                     return r2 != nullptr && (r2->kind == Expr::Kind::Formal ||
                                                              (r2->kind == Expr::Kind::GlobalAddr &&
                                                               r2->global != nullptr && r2->global->owner == nullptr) ||
                                                              (ctx == Ctx::Ensures && r2->kind == Expr::Kind::Result));
                                 }())) &&
                               !member_array_is_aggregate(e.a))))
                        {
                            // decision 0064 item 15 (question 306 built for an array member of SCALARS): the structure is reached through loads; an array member of aggregates stays rejected
                            if (member_array_is_aggregate(e.a) || !heap_read_member_chain_ok(e.a, ctx))
                            {
                                err(e.loc,
                                    std::string(
                                        "an element read in a contract of an array member whose structure is not a pointer parameter, a global or, in an `ensures`, the result, reached by members alone, or whose elements are structures or arrays, through a heap read (") +
                                        kItem15 + ")");
                                break;
                            }
                        }
                        if (root->kind == Expr::Kind::GlobalAddr && root->global != nullptr &&
                            root->global->owner != nullptr)
                        {
                            err(e.loc, "a read of the `static` local '" + root->global->c_name +
                                           "' in a contract (its name is not in scope there, decision 0041 item 12)");
                            break;
                        }
                    }
                    if (reads_heap(*e.b))
                    {
                        err(e.b->loc, "an element read in a contract whose index reads memory (record 0060 item 5)");
                        break;
                    }
                }
                const bool array_base {(e.a != nullptr && e.a->kind == Expr::Kind::AddrOf && e.a->var != nullptr &&
                                        e.a->var->type.is_array()) ||
                                       global_array_base(e.a) || member_base ||
                                       row_base(e.a).kind != RowBase::Kind::None};
                // decision 0064 item 13 (Part E, slice 2), position (i): the row parameter (its own copy in code, its formal in a contract) is the base of an element address, whose type is the
                // ROW's address; the element is a slot of the pointer's block, as `p[i]`'s is
                const bool row_param_base {!array_base && e.a != nullptr && row_param_node(*e.a) &&
                                           any_row_param_type(e.a->type)};
                if (array_base || row_param_base)
                {
                    array_addr_ok_.insert(e.a);
                }
                const bool base_ok {sub(e.a)};
                // record 0065 items 7 and 8 (Part C0): the index of an element read in a contract is held to the count's rule
                const bool saved_count {in_count_};
                in_count_ = in_count_ || ctx == Ctx::Requires || ctx == Ctx::Ensures;
                const bool index_ok {sub(e.b)};
                in_count_ = saved_count;
                if (!base_ok || !index_ok)
                {
                    break;
                }
                if (row_param_base)
                {
                    if (!e.b->type.is_int() || is_enum(e.b->type))
                    {
                        err(e.b->loc,
                            "an array index of type " + e.b->type.str() + ", not an integer (decision 0059 item 4)");
                    }
                    if (e.type != e.a->type)
                    {
                        err(e.loc, "the address of a row of a row parameter does not have the parameter's type");
                    }
                    break;
                }
                if (!array_base)
                {
                    // Decision 0059 item 10: any accepted pointer is a base (`p[i]`, `&p[i]`); a pointer to a structure is M4.5e1e2's (Part B), and the type is the pointer's own.
                    if (!e.a->type.is_ptr() || !accepted_pointer(e.a->type) || e.a->type.pointee == nullptr)
                    {
                        err(e.loc,
                            "the address of an element of anything but a local array or a pointer to a bool, an integer, an enumeration, a structure or a pointer (decision 0059 item 10, decision 0064 item 5)");
                        break;
                    }
                    if (e.a->type.pointee->is_struct())
                    {
                        // decision 0064 item 5 (Part B): `p[i]` of a pointer to a verified structure in code; the element of a pointer in a contract is Part C's, and one whose
                        // structure holds an array member is an array of arrays (Part E)
                        // record 0065 item 7 (audit round C-a, finding 6; question 530): the VALUE form (`p + i`, `&p[e]`: an element address that is no place of a read) over a pointer to structures
                        // is item 7's term and is not this rule's; a read of the element that is not a member read stays refused
                        if ((ctx == Ctx::Requires || ctx == Ctx::Ensures) && contract_struct_elem_ok_.count(&e) == 0U &&
                            !elem_value_form(e))
                        {
                            err(e.loc,
                                "the element of a pointer to a structure in a contract other than the read of one of its members, `p[e].x` (decision 0064 item 7)");
                            break;
                        }
                        // a loop invariant or measure reads memory through the loop's places (item 10): `v[e].x` of a named local array is framed by the leaf's place, `p[e].x` through
                        // a pointer is Part C's (the framing of an element of a pointer's range), refused here until then
                        if ((in_invariant_ || in_loop_measure_) && loop_struct_elem_ok_.count(&e) == 0U &&
                            !elem_value_form(e))
                        {
                            err(e.loc,
                                "the element of a pointer to a structure in a loop invariant or measure other than the read of one of its members through a local pointer, `p[e].x` (decision 0064 item 10)");
                            break;
                        }
                        if (e.a->type.pointee->struct_type == nullptr ||
                            !element_arrays_direct_scalars(*e.a->type.pointee->struct_type) ||
                            struct_has_marked(*e.a->type.pointee->struct_type))
                        {
                            err(e.loc,
                                "the element of a pointer to a structure with an array member that is not an array of scalars standing directly in it (a matrix member, an array member of structures), or an `owning` or `ref_to_uninit` member (decision 0064 items 2 and 13: not built yet)");
                            break;
                        }
                    }
                    if (!e.b->type.is_int() || is_enum(e.b->type))
                    {
                        err(e.b->loc,
                            "an array index of type " + e.b->type.str() + ", not an integer (decision 0059 item 4)");
                    }
                    if (e.type != e.a->type)
                    {
                        err(e.loc, "the address of an element of a pointer does not have the pointer's type");
                    }
                    break;
                }
                if (!e.b->type.is_int() || is_enum(e.b->type))
                {
                    err(e.b->loc,
                        "an array index of type " + e.b->type.str() + ", not an integer (decision 0059 item 4)");
                }
                if (!e.type.is_ptr() || e.type.pointee == nullptr || e.a->type.pointee == nullptr ||
                    e.a->type.pointee->element == nullptr || *e.type.pointee != *e.a->type.pointee->element)
                {
                    err(e.loc, "the address of an element does not have a pointer to the array's element type");
                }
                break;
            }
        }
    }

    // Whether the place `a` (an address) is reached through an index step: an `ElemAddr` on its chain of member steps (`v[i]`, `v[i].t`, `z.v[i]`); a pointer variable's own place `*p` is not
    static bool place_through_index(const Expr& a)
    {
        // (a `ReportAt` node, which the encoder wraps around a macro's text, is looked through here as the walkers near it do)
        const Expr* x {&a};
        while (x != nullptr && (x->kind == Expr::Kind::MemberAddr || x->kind == Expr::Kind::ReportAt))
        {
            x = x->a;
        }
        return x != nullptr && x->kind == Expr::Kind::ElemAddr;
    }
    // Whether a struct value is a legal source of a struct Store (decision 0044 item 2): a Call, an Aggregate, or a Field chain over one of them.
    static bool struct_source(const Expr& e)
    {
        const Expr* x {&e};
        while (x != nullptr && x->kind == Expr::Kind::Field)
        {
            x = x->a;
        }
        return x != nullptr && (x->kind == Expr::Kind::Call || x->kind == Expr::Kind::Aggregate);
    }

    // A struct-typed expression (decision 0044 item 2).  It stands only where a consumer registered it (`struct_pos_`: a call argument, a return, a
    // struct Store, an expression statement, the operand of a Field) and is itself a producer: a Call, an Aggregate (code only), a Field, or, in a
    // contract, a Formal, the Result or an Old directly under a Field (`field_base_`).  Anything else, a struct `?:`, comma or assignment value
    // included (M8), is refused.
    void struct_value(const Expr& e, Ctx ctx)
    {
        const bool contract {ctx == Ctx::Requires || ctx == Ctx::Ensures};
        if (e.type.struct_type == nullptr || structs_.count(e.type.struct_type) == 0U)
        {
            err(e.loc, "an expression of the struct type " + e.type.str() + ", which is not in the program");
            return;
        }
        if (value_array_elems(*e.type.struct_type) > kMaxByValueArrayElements)
        {
            err(e.loc, "a struct value of " + e.type.str() + ", which holds more than " +
                           std::to_string(kMaxByValueArrayElements) +
                           " array elements (decision 0063 item 13, question 309: array values: M8)");
            return;
        }
        if (struct_pos_.count(&e) == 0U)
        {
            err(e.loc,
                "an expression of struct type " + e.type.str() +
                    " in a position decision 0044 item 2 does not allow (a struct value is a call argument, a return, "
                    "a struct store, an expression statement or the operand of a member; a struct `?:`, comma or assignment value is M8)");
            return;
        }
        switch (e.kind)
        {
            case Expr::Kind::Call:
            case Expr::Kind::Field:
                break;
            case Expr::Kind::StoreE: // only a compound literal's own store (registered by the Comma that holds it)
                if (literal_stores_.count(&e) == 0U)
                {
                    err(e.loc,
                        "a write of a struct value used as a value (decision 0044 item 5: a struct assignment used as a value is M8)");
                }
                break;
            case Expr::Kind::Aggregate:
                if (contract)
                {
                    err(e.loc,
                        "an aggregate in a contract (decision 0044 item 2: a contract reads the members of a struct parameter or result)");
                }
                break;
            case Expr::Kind::Formal:
            case Expr::Kind::Result:
            case Expr::Kind::Old:
                if (!contract || field_base_.count(&e) == 0U)
                {
                    err(e.loc,
                        "a struct parameter, result or `old` used as a whole in a contract (decision 0044 item 3: only a member of it, `s.x`, is a value)");
                }
                break;
            default:
                err(e.loc, "a struct value that is not a call, an aggregate or a member (decision 0044 item 2)");
                break;
        }
    }

    // `a.m` (decision 0044 item 2): member `index` of a struct value; in a contract the operand may be a Formal, the Result or an Old of one.
    void field_value(const Expr& e, Ctx ctx)
    {
        if (e.a == nullptr)
        {
            err(e.loc, "a member of a missing operand");
            return;
        }
        const Type& at {e.a->type};
        const bool valid {at.is_struct() && at.struct_type != nullptr && structs_.count(at.struct_type) != 0U};
        if (at.is_struct())
        {
            struct_pos_.insert(e.a);
            if (ctx == Ctx::Requires || ctx == Ctx::Ensures)
            {
                field_base_.insert(e.a);
            }
        }
        expr(*e.a, ctx, false);
        if (!valid)
        {
            err(e.loc, "a member of a " + at.str() + ", not a struct value");
            return;
        }
        const StructType& st {*at.struct_type};
        if (e.index < 0 || static_cast<size_t>(e.index) >= st.members.size())
        {
            err(e.loc, "member " + std::to_string(e.index) + " of " + st.c_name + ", which has " +
                           std::to_string(st.members.size()) + " members");
            return;
        }
        if (st.members[static_cast<size_t>(e.index)].type.is_array())
        {
            err(e.loc,
                "the array member '" + st.members[static_cast<size_t>(e.index)].name + "' of " + st.c_name +
                    " read as a value: an array is never a value, its elements are read one by one (decision 0063 item 13)");
            return;
        }
        if (e.type != st.members[static_cast<size_t>(e.index)].type)
        {
            err(e.loc, "the member '" + st.members[static_cast<size_t>(e.index)].name + "' of " + st.c_name +
                           " has the wrong type");
        }
    }

    // `a.m[b]` (decision 0063 items 4 and 13): element `b` of the array member `index` of the struct value `a` (a Call, an Aggregate, a Field, or in a contract a Formal, the Result or an
    // Old of one, as for a Field); `b` an Int expression (outside [0, count) is the lowering's `out-of-bounds` row); the type is the element type.
    void elem_value(const Expr& e, Ctx ctx)
    {
        if (e.a == nullptr || e.b == nullptr)
        {
            err(e.loc, "an element of a struct value's array member with a missing operand");
            return;
        }
        const Type& at {e.a->type};
        const bool valid {at.is_struct() && at.struct_type != nullptr && structs_.count(at.struct_type) != 0U};
        if (at.is_struct())
        {
            struct_pos_.insert(e.a);
            if (ctx == Ctx::Requires || ctx == Ctx::Ensures)
            {
                field_base_.insert(e.a);
            }
        }
        expr(*e.a, ctx, false);
        expr(*e.b, ctx, false);
        if (!valid)
        {
            err(e.loc, "an element of a " + at.str() + ", not a struct value");
            return;
        }
        const StructType& st {*at.struct_type};
        if (e.index < 0 || static_cast<size_t>(e.index) >= st.members.size() ||
            !st.members[static_cast<size_t>(e.index)].type.is_array() ||
            st.members[static_cast<size_t>(e.index)].type.element == nullptr)
        {
            err(e.loc, "member " + std::to_string(e.index) + " of " + st.c_name + " is not an array member");
            return;
        }
        const Type& el {*st.members[static_cast<size_t>(e.index)].type.element};
        if (el.is_array())
        {
            // question 364 (decision 0064 item 12): a row of a matrix member of a structure VALUE is not a value (array values: M8); `v.m[i][j]` of a by-value parameter or a result is refused
            err(e.loc,
                "an element of the matrix member '" + st.members[static_cast<size_t>(e.index)].name + "' of " +
                    st.c_name +
                    " is a row, and an array is never a value: a cell of a matrix member of a structure value is not read (decision 0064 item 12, question 364: array values: M8)");
            return;
        }
        if (e.type != el)
        {
            err(e.loc, "an element of the array member '" + st.members[static_cast<size_t>(e.index)].name + "' of " +
                           st.c_name + " has the wrong type");
        }
        if (!e.b->type.is_int())
        {
            err(e.b->loc, "the index of an element of a struct value's array member is not an integer");
        }
    }

    // A struct value built from its leaves (decision 0044 item 2): one argument per leaf, in struct_value_leaves order (decision 0063), exactly the leaf's type.  Code only.
    void aggregate_value(const Expr& e, Ctx ctx)
    {
        if (!e.type.is_struct() || e.type.struct_type == nullptr || structs_.count(e.type.struct_type) == 0U)
        {
            err(e.loc, "an aggregate of the type " + e.type.str() + ", not a struct of the program");
            return;
        }
        if (value_array_elems(*e.type.struct_type) > kMaxByValueArrayElements)
        {
            err(e.loc, "an aggregate of " + e.type.str() + ", which holds more than " +
                           std::to_string(kMaxByValueArrayElements) +
                           " array elements (decision 0063 item 13, question 309: array values: M8)");
            return;
        }
        const std::vector<StructLeaf> leaves {struct_value_leaves(*e.type.struct_type)};
        if (e.args.size() != leaves.size())
        {
            err(e.loc, "an aggregate of " + e.type.str() + " with " + std::to_string(e.args.size()) + " arguments, " +
                           std::to_string(leaves.size()) + " leaves expected");
            return;
        }
        for (size_t k {0U}; k < e.args.size(); ++k)
        {
            if (e.args[k] == nullptr)
            {
                err(e.loc, "a missing aggregate argument");
                continue;
            }
            expr(*e.args[k], ctx, false);
            if (e.args[k]->type != leaves[k].type)
            {
                err(e.args[k]->loc, "leaf " + std::to_string(k + 1U) + " ('" +
                                        (leaves[k].text.empty() ? std::string("?") : leaves[k].text) +
                                        "') of an aggregate of " + e.type.str() + " is given a " +
                                        e.args[k]->type.str() + ", not a " + leaves[k].type.str());
            }
        }
    }

    // The address of an array member (decision 0063 items 4 and 5): a `MemberAddr` whose type is a pointer to an array type.
    static bool member_array_base(const Expr* a)
    {
        return a != nullptr && a->kind == Expr::Kind::MemberAddr && a->type.is_ptr() && a->type.pointee != nullptr &&
               a->type.pointee->is_array();
    }
    // The root of a chain of `MemberAddr` nodes and nothing else (no load, no pointer leaf), or null when the chain meets another node first.
    static const Expr* member_chain_root(const Expr* a)
    {
        while (a != nullptr && a->kind == Expr::Kind::MemberAddr)
        {
            a = a->a;
        }
        return a;
    }
    // Decision 0064 item 15 (question 306): the member chain `a` of an array member is reached from a pointer parameter, a global or (an `ensures`) the result through loads (a place of 0045)
    static bool heap_read_member_chain_ok(const Expr* a, Ctx ctx)
    {
        const Expr* r {place_root(a)};
        if (r == nullptr)
        {
            return false;
        }
        if (r->kind == Expr::Kind::GlobalAddr)
        {
            return r->global != nullptr && r->global->owner == nullptr;
        }
        return r->kind == Expr::Kind::Formal || (ctx == Ctx::Ensures && r->kind == Expr::Kind::Result);
    }
    // Decision 0064 item 7 (Part C1): the element of a pointer parameter under at least one member step of a pure chain (`p[e].x`, `p[e].t.y`): its `ElemAddr`, or null.
    static const Expr* contract_struct_element(const Expr* a)
    {
        if (a == nullptr || a->kind != Expr::Kind::MemberAddr)
        {
            return nullptr;
        }
        const Expr* r {member_chain_root(a)};
        // decision 0064 item 7 (Part C2): the base of the element may also be a global array of structures (`g[e].x`) or an array member of structures (`p->v[e].x`, `r->v[e].x`; its
        // chain must be pure members over a parameter, a global or the result: the ElemAddr case checks it where it stands).  Record 0082 item 2: or the pointer argument
        // of a quantifier, in a read the `Deref` rule admitted (it stops at every other)
        return r != nullptr && r->kind == Expr::Kind::ElemAddr && r->a != nullptr &&
                       (r->a->kind == Expr::Kind::Formal || r->a->kind == Expr::Kind::ForallArg ||
                        global_array_base(r->a) || member_array_base(r->a))
                   ? r
                   : nullptr;
    }
    // The root object of the element `el` that contract_struct_element found: the parameter or global the array's chain starts at (the ElemAddr's own base for a pointer parameter)
    static const Expr* contract_struct_root(const Expr* el)
    {
        if (el->a->kind == Expr::Kind::Formal || global_array_base(el->a))
        {
            return el->a;
        }
        return member_chain_root(el->a);
    }
    // Decision 0064 item 10 (Part C1): the address `a` is reached through a pointer that was READ from a member of an element of a pointer to structures (`p[e].q[i]`, `*p[e].q`, `p[e].q->x`):
    // the range holds the leaf `q`, not what it points to, so a loop invariant or measure reading the pointee is refused here rather than left to a framing assert that always fails
    static bool through_element_pointer(const Expr* a)
    {
        while (a != nullptr)
        {
            if (a->kind == Expr::Kind::MemberAddr || a->kind == Expr::Kind::ElemAddr)
            {
                a = a->a;
            }
            else if (a->kind == Expr::Kind::Deref)
            {
                const Expr* r {member_chain_root(a->a)};
                if (a->a != nullptr && a->a->kind == Expr::Kind::MemberAddr && r != nullptr &&
                    r->kind == Expr::Kind::ElemAddr && r->a != nullptr && r->a->type.is_ptr() &&
                    r->a->type.pointee != nullptr && r->a->type.pointee->is_struct())
                {
                    return true;
                }
                a = a->a;
            }
            else
            {
                break;
            }
        }
        return false;
    }
    // Whether a struct type has an array member anywhere in its nest (decision 0063 item 4): a struct VALUE of one is part E's.
    static bool struct_has_array(const StructType& st, int depth = 0)
    {
        for (const StructMember& m : st.members)
        {
            if (m.type.is_array() || (depth < 64 && m.type.is_struct() && m.type.struct_type != nullptr &&
                                      struct_has_array(*m.type.struct_type, depth + 1)))
            {
                return true;
            }
        }
        return false;
    }
    // Decision 0064 item 15 (question 348): whether a struct type has an array member whose ELEMENT is a structure or an array, anywhere in its by-value nest (an array member of
    // scalars is Part D's; an aggregate element stays rejected at the six positions of item 15)
    static bool struct_has_aggregate_array(const StructType& st, int depth = 0)
    {
        for (const StructMember& m : st.members)
        {
            if ((m.type.is_array() && m.type.element != nullptr &&
                 (m.type.element->is_struct() || m.type.element->is_array())) ||
                (depth < 64 && m.type.is_struct() && m.type.struct_type != nullptr &&
                 struct_has_aggregate_array(*m.type.struct_type, depth + 1)))
            {
                return true;
            }
        }
        return false;
    }
    // Whether `t` is a pointer to a structure with an aggregate array member anywhere in its nest
    static bool pointee_has_aggregate_array(const Type& t)
    {
        return t.is_ptr() && t.pointee != nullptr && t.pointee->is_struct() && t.pointee->struct_type != nullptr &&
               struct_has_aggregate_array(*t.pointee->struct_type);
    }
    // Whether the address `a` of an array member (a `MemberAddr` of array pointer type) is an array of aggregates
    static bool member_array_is_aggregate(const Expr* a)
    {
        return a != nullptr && a->type.is_ptr() && a->type.pointee != nullptr && a->type.pointee->is_array() &&
               a->type.pointee->element != nullptr &&
               (a->type.pointee->element->is_struct() || a->type.pointee->element->is_array());
    }
    // Decision 0064 item 12 (Part E, slice 4, question 353): a structure VALUE of depth 2 or more (a matrix member; an element structure with an array member in a member array of structures) is
    // the tuple of vir::value_cells: struct_value_leaves is that list, the aggregate's arguments, a parameter's and a result's formals and a call's targets are read over it, and the limit of 7
    // counts the cells reached through an index step (value_index_cells).  What stays rejected: a value past the limit (below) and a read of a matrix member's cell of a value (elem_value).
    static constexpr const char* kItem15 =
        "decision 0064 item 15, question 348: a structure whose array member holds structures or arrays is not accepted here";
    // Whether `t` is a pointer to a structure that has an array member anywhere in its nest (decision 0064 item 4)
    static bool pointee_has_array(const Type& t)
    {
        return t.is_ptr() && t.pointee != nullptr && t.pointee->is_struct() && t.pointee->struct_type != nullptr &&
               struct_has_array(*t.pointee->struct_type);
    }
    // The number of array elements a struct VALUE of this type holds (decision 0063 item 13: the width of the value view's tuple beyond its other leaves): the cells reached through an index
    // step.  A value of more than kMaxByValueArrayElements (vir.h) is M8 (array values; questions 295, 309).  Decision 0064 item 12 (Part E): one definition, vir::value_index_cells, over the leaf paths.
    static unsigned long long value_array_elems(const StructType& st)
    {
        return value_index_cells(Type::structure(&st));
    }
    // Whether a struct type has an `owning` or `ref_to_uninit` member anywhere in its nest (decision 0063 item 1, question 293: beside an array member of structures or arrays it is refused, M8)
    static bool struct_has_marked(const StructType& st, int depth = 0)
    {
        for (const StructMember& m : st.members)
        {
            if (m.owning || m.ref_to_uninit ||
                (depth < 64 && held_struct(m.type) != nullptr && struct_has_marked(*held_struct(m.type), depth + 1)))
            {
                return true;
            }
        }
        return false;
    }
    // Record 0078 item 10: the objects of static and automatic storage.  One whose type has both a `const` leaf and an `owning` or `ref_to_uninit` member (nested, or as an element) is refused
    static bool holds_marked(const Type& t)
    {
        const StructType* s {held_struct(t)};
        return s != nullptr && struct_has_marked(*s);
    }
    void const_object_rules(const Type& t, const SrcLoc& at, const std::string& who)
    {
        if (has_const_leaf(t) && holds_marked(t))
        {
            err(at,
                "internal: " + who +
                    " is an object with a `const` member and an `owning` or `ref_to_uninit` member (record 0078 item 10)");
        }
    }
    // An array of structures whose cells include a `const` leaf, at any depth of `t`; `under_const`: a member above `t` is `const`
    static bool has_const_element_array(const Type& t, bool under_const, int depth = 0)
    {
        if (depth > 64)
        {
            return true; // a by-value cycle is a check_program error
        }
        if (t.is_array())
        {
            return held_struct(t) != nullptr && (under_const || has_const_leaf(t));
        }
        if (!t.is_struct() || t.struct_type == nullptr)
        {
            return false;
        }
        for (const StructMember& m : t.struct_type->members)
        {
            if (has_const_element_array(m.type, under_const || m.is_const, depth + 1))
            {
                return true;
            }
        }
        return false;
    }

    // Record 0078 item 10, the element of an array of structures with a `const` leaf that is accepted (positive identification): a structure every leaf of which, `const` or not,
    // is a cell or lies in a one-dimensional array member of cells, with no `owning` or `ref_to_uninit` member and no array of function pointers
    static bool const_element_supported(const Type& e)
    {
        return e.is_struct() && e.struct_type != nullptr && frozen_element_problem(e).empty();
    }
    // Whether every array of structures at any depth of `t` whose cells include a `const` leaf is of the accepted form: one dimension, under no `const` member, its element
    // `const_element_supported`.  `under_const`: a member above `t` is `const`
    static bool const_element_arrays_accepted(const Type& t, bool under_const, int depth = 0)
    {
        if (depth > 64)
        {
            return false; // a by-value cycle is a check_program error
        }
        if (t.is_array())
        {
            if (held_struct(t) == nullptr || (!under_const && !has_const_leaf(t)))
            {
                return true;
            }
            return !under_const && t.element != nullptr && t.count != 0U && const_element_supported(*t.element);
        }
        if (!t.is_struct() || t.struct_type == nullptr)
        {
            return true;
        }
        for (const StructMember& m : t.struct_type->members)
        {
            if (!const_element_arrays_accepted(m.type, under_const || m.is_const, depth + 1))
            {
                return false;
            }
        }
        return true;
    }
    // Whether `t` is, or holds by value, an array of structures
    static bool holds_struct_array(const Type& t, int depth = 0)
    {
        if (depth > 64)
        {
            return true; // a by-value cycle is a check_program error
        }
        if (t.is_array())
        {
            return held_struct(t) != nullptr;
        }
        if (!t.is_struct() || t.struct_type == nullptr)
        {
            return false;
        }
        for (const StructMember& m : t.struct_type->members)
        {
            if (holds_struct_array(m.type, depth + 1))
            {
                return true;
            }
        }
        return false;
    }

    // The address of a global or `static` array (decision 0063 item 5): the named base of an element, `GlobalAddr` of a global of an array type.
    static bool global_array_base(const Expr* a)
    {
        return a != nullptr && a->kind == Expr::Kind::GlobalAddr && a->global != nullptr && a->global->type.is_array();
    }

    // Decision 0055 item 3: whether `a`, the address a Deref reads, is the cell of an owning leaf of a global: a MemberAddr whose member is owning, over
    // by-value members of a global, or over the value an owning leaf holds (`cache.q`, `cache.t.q`, `cache.b->z`); the reads the closure clause of a `static`
    // struct local's implicit `owns(s)` makes, and no other.
    bool owning_leaf_place(const Expr* a) const
    {
        if (a == nullptr || a->kind != Expr::Kind::MemberAddr || a->a == nullptr || !a->a->type.is_ptr() ||
            a->a->type.pointee == nullptr || !a->a->type.pointee->is_struct() ||
            a->a->type.pointee->struct_type == nullptr || a->index < 0 ||
            static_cast<size_t>(a->index) >= a->a->type.pointee->struct_type->members.size() ||
            !a->a->type.pointee->struct_type->members[static_cast<size_t>(a->index)].owning)
        {
            return false;
        }
        const Expr* b {a->a};
        while (b != nullptr && b->kind == Expr::Kind::MemberAddr)
        {
            b = b->a; // by-value struct members
        }
        if (b == nullptr)
        {
            return false;
        }
        return b->kind == Expr::Kind::GlobalAddr || (b->kind == Expr::Kind::Deref && owning_leaf_place(b->a));
    }

    // In a contract: the place expression `a` of a Deref or an Atom, a chain of MemberAddr nodes over a root, is allowed (decision 0043 item 9); a
    // GlobalAddr root is the read of `g` (decision 0041 item 7).
    // Decision 0045 item 2: the chain runs through loads (Deref) and pointer leaves (Field) too, so every MemberAddr of it is marked (`p->q->x`).
    void mark_contract_place(const Expr* a)
    {
        while (a != nullptr &&
               (a->kind == Expr::Kind::MemberAddr || a->kind == Expr::Kind::Deref || a->kind == Expr::Kind::Field))
        {
            if (a->kind == Expr::Kind::MemberAddr)
            {
                ok_members_.insert(a);
            }
            a = a->a;
        }
        if (a != nullptr && a->kind == Expr::Kind::GlobalAddr)
        {
            ok_globals_.insert(a);
        }
    }

    static bool effects_allowed(Ctx ctx)
    {
        return ctx == Ctx::Body || ctx == Ctx::LoopCond;
    }

    static bool contains_node(const Expr& root, const Expr* needle)
    {
        if (&root == needle)
        {
            return true;
        }
        for (const Expr* x : {root.a, root.b, root.c})
        {
            if (x != nullptr && contains_node(*x, needle))
            {
                return true;
            }
        }
        for (const Expr* x : root.args)
        {
            if (x != nullptr && contains_node(*x, needle))
            {
                return true;
            }
        }
        return false;
    }

    // An effect used as a value (decision 0020): in code and in a loop condition only; once per function; of a visible local; the
    // stored value has the local's type; the old value, if any, is the one `Local` node that the stored value reads.
    void assign_value(const Expr& e, Ctx ctx)
    {
        if (!effects_allowed(ctx))
        {
            err(e.loc,
                "a side effect (an assignment, increment or decrement used as a value) in a contract, an annotation or an `assert`");
            return;
        }
        if (!seen_effects_.insert(&e).second)
        {
            err(e.loc, "an assignment used as a value that is reachable twice (its effect would run twice)");
        }
        if (e.var == nullptr || e.a == nullptr)
        {
            err(e.loc, "an assignment used as a value without a variable or a value");
            return;
        }
        if (!owned(*e.var))
        {
            err(e.loc, "variable '" + e.var->name + "' does not belong to function '" + fn_->c_name + "'");
        }
        else if (!visible(*e.var))
        {
            err(e.loc, "assignment to '" + e.var->name + "', which is not declared here");
        }
        if (e.type != e.var->type)
        {
            err(e.loc,
                "an assignment used as a value has type " + e.type.str() + ", not the variable's " + e.var->type.str());
        }
        expr(*e.a, ctx, false);
        if (e.a->type != e.var->type)
        {
            err(e.a->loc, "assignment to '" + e.var->name + "' of a " + e.a->type.str() + " where " +
                              e.var->type.str() + " is required");
        }
        if (e.yields_old && e.b == nullptr)
        {
            err(e.loc, "an assignment that yields the old value without one");
        }
        if (e.b != nullptr)
        {
            if (e.b->kind != Expr::Kind::Local || e.b->var != e.var)
            {
                err(e.b->loc, "the old value of an assignment is not a read of its own variable");
            }
            else if (!contains_node(*e.a, e.b))
            {
                err(e.b->loc, "the old value of an assignment is not the node its stored value reads");
            }
            if (!e.yields_old)
            {
                err(e.loc, "an assignment with an old value that does not yield it");
            }
        }
    }

    // A write through a pointer used as a value (decision 0039 item 2): like an AssignE, with the address `c` in place of the variable.  The
    // stored value has the pointee's type; the old value, if any, is the one `Deref` node of `c` that the stored value reads.
    void store_value(const Expr& e, Ctx ctx)
    {
        if (!effects_allowed(ctx))
        {
            err(e.loc,
                "a side effect (a write through a pointer used as a value) in a contract, an annotation or an `assert`");
            return;
        }
        if (!seen_effects_.insert(&e).second)
        {
            err(e.loc,
                "a write through a pointer used as a value that is reachable twice (its effect would run twice)");
        }
        if (e.c == nullptr || e.a == nullptr)
        {
            err(e.loc, "a write through a pointer used as a value without an address or a value");
            return;
        }
        expr(*e.c, ctx, false);
        shared_addrs_.insert(e.c);
        expr(*e.a, ctx, false);
        shared_addrs_.erase(e.c);
        if (!e.c->type.is_ptr())
        {
            err(e.c->loc, "a store through a " + e.c->type.str() + ", not a pointer");
            return;
        }
        if (e.c->type.pointee != nullptr && e.c->type.pointee->is_struct())
        {
            if (literal_stores_.count(&e) != 0U)
            { // a compound literal's object (decision 0044 item 7)
                if (e.type != *e.c->type.pointee || e.a->type != *e.c->type.pointee)
                {
                    err(e.loc, "a compound literal's store whose value is not of the literal's struct type");
                }
                return;
            }
            err(e.loc, "a write of a struct value through a " + e.c->type.str() +
                           " used as a value (decision 0044 item 5: a struct assignment used as a value is M8)");
            return;
        }
        if (!accepted_pointer(e.c->type) || e.c->type.pointee == nullptr)
        {
            return;
        }
        if (e.type != *e.c->type.pointee)
        {
            err(e.loc, "a write through a pointer used as a value has type " + e.type.str() + ", not the pointee's " +
                           e.c->type.pointee->str());
        }
        if (e.a->type != *e.c->type.pointee)
        {
            err(e.a->loc, "a store of a " + e.a->type.str() + " through a " + e.c->type.str() + " (the pointee is " +
                              e.c->type.pointee->str() + ")");
        }
        if (e.yields_old && e.b == nullptr)
        {
            err(e.loc, "a store that yields the old value without one");
        }
        if (e.b != nullptr)
        {
            if (e.b->kind != Expr::Kind::Deref || e.b->a != e.c)
            {
                err(e.b->loc, "the old value of a store is not a read of its own address");
            }
            else if (!contains_node(*e.a, e.b))
            {
                err(e.b->loc, "the old value of a store is not the node its stored value reads");
            }
            if (!e.yields_old)
            {
                err(e.loc, "a store with an old value that does not yield it");
            }
        }
    }

    // The comma operator (decision 0020): the left operand is evaluated first and its value dropped (it may be a void call); a call
    // in it is sequenced before every call of the right operand, but not before a call elsewhere in the enclosing expression
    // (lowering's floor, decision 0021).
    void comma(const Expr& e, Ctx ctx)
    {
        if (!effects_allowed(ctx))
        {
            err(e.loc, "the comma operator in a contract, an annotation or an `assert`");
            return;
        }
        if (e.a == nullptr || e.b == nullptr)
        {
            err(e.loc, "a comma with a missing operand");
            return;
        }
        if (!seen_effects_.insert(&e).second)
        {
            err(e.loc, "a comma that is reachable twice (its effects would run twice)");
        }
        // Decision 0044 item 7: the discarded left operand may be a compound literal's struct store, `StoreE(&cl, Aggregate)` of its hidden object.
        if (e.a->kind == Expr::Kind::StoreE && e.a->type.is_struct() && e.a->c != nullptr &&
            e.a->c->kind == Expr::Kind::AddrOf && e.a->c->var != nullptr && e.a->c->var->compound_literal &&
            e.a->a != nullptr && e.a->a->kind == Expr::Kind::Aggregate)
        {
            literal_stores_.insert(e.a);
            struct_pos_.insert(e.a);
            struct_pos_.insert(e.a->a);
        }
        expr(*e.a, ctx, true);
        expr(*e.b, ctx, false);
        if (e.type != e.b->type)
        {
            err(e.loc, "a comma has the wrong type");
        }
        if (e.type.is_void())
        {
            err(e.loc, "a comma of type void (a discarded comma is two statements)");
        }
    }

    // Whether the expression holds an AssignE, a Comma or a Call (the same question as lower.cpp's has_effect): the loop condition then
    // needs the exit jump of the top-test shape (decisions 0020 and 0021).
    static bool has_effect(const Expr& e)
    {
        if (e.kind == Expr::Kind::AssignE || e.kind == Expr::Kind::StoreE || e.kind == Expr::Kind::Comma ||
            e.kind == Expr::Kind::Call)
        {
            return true;
        }
        for (const Expr* x : {e.a, e.b, e.c})
        {
            if (x != nullptr && has_effect(*x))
            {
                return true;
            }
        }
        for (const Expr* x : e.args)
        {
            if (x != nullptr && has_effect(*x))
            {
                return true;
            }
        }
        return false;
    }

    // A loop step: an Assign or ExprStmt, a Block of steps (a discarded comma `i++, j--`, decision 0020), or an If whose two arms are both
    // present and each a step (a `void` `?:` in a `for` step is an `if`, decision 0025 item 3: the encoder always builds both arms, an empty
    // block for `(void)0`).  A one-armed If stays refused.
    // Record 0077 item 10: a kept walk's `for` step with its inserted `unfold`s: a Block whose direct statements are inserted `unfold`s (not marked `at_head`) or step shapes.  `kept_unfolds` has
    // checked that the loop is a kept walk and each `unfold` is over its cursor.
    static bool kept_step_shape(const Stmt& s)
    {
        if (s.kind != Stmt::Kind::Block)
        {
            return false;
        }
        for (const Stmt* c : s.stmts)
        {
            if (c == nullptr || !((c->kind == Stmt::Kind::Unfold && c->inserted && !c->at_head) || step_shape(*c)))
            {
                return false;
            }
        }
        return true;
    }

    // What `body` holds of record 0077 items 5 and 7: each give-back under the statement it stands right behind (the last one before it in its Block that is none), and each statement's marks
    void collect_give_backs(const Function& f, const Stmt& s, std::map<const Stmt*, std::vector<const Stmt*>>& behind,
                            std::map<const Stmt*, std::vector<KeptAction>>& jumps)
    {
        if (!s.kept_actions.empty())
        {
            if (s.kind != Stmt::Kind::Break && s.kind != Stmt::Kind::Continue && s.kind != Stmt::Kind::Return)
            {
                err(s.loc, "marks of a kept walk on a statement that is no jump (record 0077 item 5)");
            }
            jumps.emplace(&s, s.kept_actions);
        }
        const Stmt* last {nullptr};
        for (const Stmt* c : s.stmts)
        {
            if (c == nullptr)
            {
                continue;
            }
            if (c->kind != Stmt::Kind::GiveBack)
            {
                last = c;
                collect_give_backs(f, *c, behind, jumps);
                continue;
            }
            if (s.kind != Stmt::Kind::Block || last == nullptr)
            {
                err(c->loc, "a give-back that does not stand behind a statement of a block (record 0077 item 7)");
                continue;
            }
            behind[last].push_back(c->walk);
            const SrcLoc at {give_back_loc(*last)};
            if (c->loc.line != at.line || c->loc.column != at.column || c->loc.file != at.file)
            {
                err(c->loc,
                    "a give-back that does not take the position of the statement it stands behind (record 0077 item 7)");
            }
        }
        for (const Stmt* c : {s.then_body, s.else_body, s.body, s.step})
        {
            if (c == nullptr)
            {
                continue;
            }
            if (c->kind == Stmt::Kind::GiveBack)
            {
                err(c->loc, "a give-back that is no direct statement of a block (record 0077 item 7)");
                continue;
            }
            collect_give_backs(f, *c, behind, jumps);
        }
    }

    // Record 0077 items 5 and 7: the give-backs and the marks of `f` are exactly what `plan_give_backs` computes with them ignored (so also: `place_give_backs` ran)
    void give_back_rules(const Function& f)
    {
        std::map<const Stmt*, std::vector<const Stmt*>> behind;
        std::map<const Stmt*, std::vector<KeptAction>> jumps;
        collect_give_backs(f, *f.body, behind, jumps);
        const GiveBackPlan plan {plan_give_backs(f)};
        if (!plan.problem.empty())
        {
            err(f.loc, plan.problem + " (record 0077 item 7)");
        }
        if (behind != plan.behind)
        {
            err(f.loc, "the give-backs of '" + f.c_name +
                           "' do not stand where record 0077 item 7 puts them (place_give_backs)");
        }
        if (jumps != plan.jumps)
        {
            err(f.loc, "the jumps of '" + f.c_name +
                           "' do not carry the marks of record 0077 items 5 and 7 (place_give_backs)");
        }
    }

    // Record 0077 item 10: an `unfold` before a loop's test (Stmt::at_head: the first statements of the body Block) or in its `for` step is cerastes's own, of a kept walk, over the walking
    // pointer.  Positive identification; the other statements of a step are `step_shape`'s.
    void kept_unfolds(const Stmt& loop)
    {
        std::vector<const Stmt*> found;
        if (loop.form == LoopForm::While && loop.body != nullptr && loop.body->kind == Stmt::Kind::Block)
        {
            for (const Stmt* c : loop.body->stmts)
            {
                if (c == nullptr || !c->at_head)
                {
                    break;
                }
                head_ok_.insert(c);
                found.push_back(c);
            }
        }
        if (loop.step != nullptr && loop.step->kind == Stmt::Kind::Block)
        {
            for (const Stmt* c : loop.step->stmts)
            {
                if (c != nullptr && c->kind == Stmt::Kind::Unfold)
                {
                    found.push_back(c);
                }
            }
        }
        if (found.empty())
        {
            return;
        }
        const std::optional<KeptWalk> w {fn_ != nullptr ? kept_walk(*fn_, loop) : std::nullopt};
        if (!w)
        {
            err(loop.loc,
                "an `unfold` before a loop's test or in its step, and the loop is no kept walk (record 0077 item 10)");
            return;
        }
        for (const Stmt* u : found)
        {
            if (u->when != nullptr)
            {
                err(u->loc,
                    "a condition on an `unfold` before a kept walk's test or in its step (record 0073 item 19: the walk's `unfold`s have none)");
            }
            const Var* root {nullptr};
            if (u->kind == Stmt::Kind::Unfold && u->inserted && u->expr != nullptr && u->expr->a != nullptr)
            {
                LinkChain chain;
                if (u->expr->a->kind == Expr::Kind::Local)
                {
                    root = u->expr->a->var;
                }
                else if (link_chain(*u->expr->a, chain))
                {
                    root = chain.root;
                }
            }
            if (root == nullptr || root != w->cursor)
            {
                err(u->loc,
                    "a statement before a loop's test or in its step that is no inserted `unfold` over the walking pointer (record 0077 item 10)");
            }
        }
    }

    // ---- the clause `CERASTES_KEEPS` of a kept walk over a user's predicate (record 0077 items 1 and 11) -------------------------------------------

    // What `keeps_part` collects from the two conditions of one clause
    struct KeepsNodes
    {
        const Function* predicate {nullptr}; // the walked predicate
        const Var* cursor {nullptr};
        std::vector<const Expr*> ghosts; // the maximal getter-free parts that are no literal, in the order of reading
    };

    static bool getter_application(const Expr& e)
    {
        return e.kind == Expr::Kind::Apply && e.callee != nullptr && is_getter(*e.callee);
    }

    static bool holds_getter_application(const Expr& e)
    {
        if (getter_application(e))
        {
            return true;
        }
        for (const Expr* x : {e.a, e.b, e.c})
        {
            if (x != nullptr && holds_getter_application(*x))
            {
                return true;
            }
        }
        for (const Expr* x : e.args)
        {
            if (x != nullptr && holds_getter_application(*x))
            {
                return true;
            }
        }
        return false;
    }

    // the node kinds of a part that applies no getter and reads no memory (`Encoder::keeps_part_problem`)
    static bool keeps_part_shape(const Expr& e)
    {
        switch (e.kind)
        {
            case Expr::Kind::Local:
                if (e.var == nullptr || e.var->address_taken)
                {
                    return false;
                }
                break;
            case Expr::Kind::Const:
            case Expr::Kind::Unary:
            case Expr::Kind::Binary:
            case Expr::Kind::Cond:
            case Expr::Kind::Convert:
            case Expr::Kind::ToBool:
            case Expr::Kind::BoolToInt:
            case Expr::Kind::ReportAt:
            case Expr::Kind::Null:
            case Expr::Kind::SeqEmpty:
            case Expr::Kind::SeqOne:
            case Expr::Kind::SeqLen:
            case Expr::Kind::SeqAt:
            case Expr::Kind::SeqCat:
            case Expr::Kind::SeqTake:
            case Expr::Kind::SeqDrop:
            case Expr::Kind::SeqEq:
                break;
            default:
                return false;
        }
        for (const Expr* x : {e.a, e.b, e.c})
        {
            if (x != nullptr && !keeps_part_shape(*x))
            {
                return false;
            }
        }
        return e.args.empty();
    }

    // One condition of the clause, by positive identification.  Appends what it finds to `out`; false (with a report) on anything else
    bool keeps_part(const Expr& e, const SrcLoc& at, KeepsNodes& out)
    {
        if (getter_application(e))
        {
            const Function& g {*e.callee};
            const Expr* a {e.args.size() == 1U ? e.args[0U] : nullptr};
            if (!is_single_instance_getter(g) || g.requires_[0U].expr->callee != out.predicate || a == nullptr ||
                a->kind != Expr::Kind::Local || a->var != out.cursor)
            {
                err(at,
                    "a `CERASTES_KEEPS` with an application that is no getter of the walked predicate over the walking pointer (record 0077 item 11)");
                return false;
            }
            return true;
        }
        if (!holds_getter_application(e))
        {
            if (e.kind == Expr::Kind::Const)
            {
                return true;
            }
            // a pointer to a function is an `Int` in VIR (record 0076 item 2) and no integer type in C
            const bool integer {e.type.is_int() && !e.type.int_type->is_fn};
            if (!keeps_part_shape(e) || !(e.type.is_bool() || integer || e.type.is_seq()))
            {
                err(at,
                    "a `CERASTES_KEEPS` with a part that applies no getter and reads memory, or is of no integer, `bool` or sequence type (record 0077 item 11)");
                return false;
            }
            out.ghosts.push_back(&e);
            return true;
        }
        switch (e.kind)
        {
            case Expr::Kind::Unary:
            case Expr::Kind::Binary:
            case Expr::Kind::Cond:
            case Expr::Kind::Convert:
            case Expr::Kind::ToBool:
            case Expr::Kind::BoolToInt:
            case Expr::Kind::ReportAt:
            case Expr::Kind::SeqOne:
            case Expr::Kind::SeqLen:
            case Expr::Kind::SeqAt:
            case Expr::Kind::SeqCat:
            case Expr::Kind::SeqTake:
            case Expr::Kind::SeqDrop:
            case Expr::Kind::SeqEq:
                break;
            default:
                err(at,
                    "a `CERASTES_KEEPS` with an operation on a getter's value that it does not take (record 0077 item 11)");
                return false;
        }
        for (const Expr* x : {e.a, e.b, e.c})
        {
            if (x != nullptr && !keeps_part(*x, at, out))
            {
                return false;
            }
        }
        if (!e.args.empty())
        {
            err(at, "a `CERASTES_KEEPS` with an operation that has arguments (record 0077 item 11)");
            return false;
        }
        return true;
    }

    // every node of `e`, `e` first
    static void expression_nodes(const Expr& e, std::vector<const Expr*>& out)
    {
        out.push_back(&e);
        for (const Expr* x : {e.a, e.b, e.c})
        {
            if (x != nullptr)
            {
                expression_nodes(*x, out);
            }
        }
        for (const Expr* x : e.args)
        {
            if (x != nullptr)
            {
                expression_nodes(*x, out);
            }
        }
    }

    // Item 11's backstops: the clause stands only on a kept walk over a user's predicate, `when` and `then` are Bool conditions of the shapes above, `ghosts` are exactly the maximal getter-free parts
    // (each once), and `whole`, a list of node addresses that a copy of the expression would lose silently, names each application under `cerastes_whole` once in `then` and nowhere in `when`
    void keeps_clause(const Stmt& s)
    {
        const KeepsClause& k {*s.keeps};
        const SrcLoc at {k.loc.known() ? k.loc : s.loc};
        const std::optional<KeptWalk> w {fn_ != nullptr ? kept_walk(*fn_, s) : std::nullopt};
        if (!w || !w->user_predicate)
        {
            err(at,
                "a `CERASTES_KEEPS` on a loop that is no kept walk over a user's predicate (record 0077 items 1 and 11)");
            return;
        }
        if (k.when == nullptr || k.then == nullptr || !k.when->type.is_bool() || !k.then->type.is_bool())
        {
            err(at, "a `CERASTES_KEEPS` without two `bool` conditions (record 0077 item 11)");
            return;
        }
        KeepsNodes nodes;
        nodes.predicate = w->predicate;
        nodes.cursor = w->cursor;
        if (!keeps_part(*k.when, at, nodes) || !keeps_part(*k.then, at, nodes))
        {
            return;
        }
        if (nodes.ghosts != k.ghosts ||
            std::set<const Expr*>(k.ghosts.begin(), k.ghosts.end()).size() != k.ghosts.size())
        {
            err(at,
                "a `CERASTES_KEEPS` whose ghosts are not its maximal parts without a getter, each once (record 0077 item 11)");
            return;
        }
        std::vector<const Expr*> in_when;
        std::vector<const Expr*> in_then;
        expression_nodes(*k.when, in_when);
        expression_nodes(*k.then, in_then);
        std::set<const Expr*> seen;
        for (const Expr* x : k.whole)
        {
            if (x == nullptr || !seen.insert(x).second || !getter_application(*x) ||
                std::count(in_then.begin(), in_then.end(), x) != 1 ||
                std::count(in_when.begin(), in_when.end(), x) != 0)
            {
                err(at,
                    "a `CERASTES_KEEPS` whose `cerastes_whole` marks are not applications of a getter, each once in its second condition and none in its first (record 0077 item 11)");
                return;
            }
        }
        // the conditions are checked as an invariant's (their getters over the walking pointer's instance, which the rules above have named)
        in_invariant_ = true;
        in_keeps_ = true;
        for (const Expr* e : {k.when, k.then})
        {
            expr(*e, Ctx::Annot, false);
        }
        in_keeps_ = false;
        in_invariant_ = false;
    }

    static bool step_shape(const Stmt& s)
    {
        switch (s.kind)
        {
            case Stmt::Kind::Assign:
            case Stmt::Kind::ExprStmt:
                return true;
            case Stmt::Kind::Block:
                for (const Stmt* c : s.stmts)
                {
                    if (c == nullptr || !step_shape(*c))
                    {
                        return false;
                    }
                }
                return true;
            case Stmt::Kind::If:
                return s.then_body != nullptr && s.else_body != nullptr && step_shape(*s.then_body) &&
                       step_shape(*s.else_body);
            case Stmt::Kind::Decl:
            case Stmt::Kind::While:
            case Stmt::Kind::Return:
            case Stmt::Kind::Check:
            case Stmt::Kind::Switch:
            case Stmt::Kind::Case:
            case Stmt::Kind::Break:
            case Stmt::Kind::Continue:
            case Stmt::Kind::Goto:
            case Stmt::Kind::Label:
            case Stmt::Kind::Store:
            case Stmt::Kind::ArrayZero:
            case Stmt::Kind::ArrayCopy:
            case Stmt::Kind::Fold:
            case Stmt::Kind::Unfold:
            case Stmt::Kind::GhostDecl:
            case Stmt::Kind::GhostAssign:
            case Stmt::Kind::GhostCall: // record 0074 item 16: a lemma call is never a loop's step
            case Stmt::Kind::GiveBack:
                return false;
        }
        // Never reached: the switch above lists every Stmt::Kind; a kind it lacks is not a step.
        return false;
    }

    static bool mentions_state(const Expr& e)
    {
        if (e.kind == Expr::Kind::Result || e.kind == Expr::Kind::Local || e.kind == Expr::Kind::Call ||
            e.kind == Expr::Kind::Formal || e.kind == Expr::Kind::Old || e.kind == Expr::Kind::AssignE ||
            e.kind == Expr::Kind::StoreE || e.kind == Expr::Kind::Comma)
        {
            return true;
        }
        for (const Expr* x : {e.a, e.b, e.c})
        {
            if (x != nullptr && mentions_state(*x))
            {
                return true;
            }
        }
        for (const Expr* x : e.args) // an Aggregate's leaves (a Call returned above)
        {
            if (x != nullptr && mentions_state(*x))
            {
                return true;
            }
        }
        return false;
    }

    static bool mentions_result_or_local(const Expr& e)
    {
        if (e.kind == Expr::Kind::Result || e.kind == Expr::Kind::Local || e.kind == Expr::Kind::Call ||
            e.kind == Expr::Kind::AssignE || e.kind == Expr::Kind::StoreE || e.kind == Expr::Kind::Comma)
        {
            return true;
        }
        for (const Expr* x : {e.a, e.b, e.c})
        {
            if (x != nullptr && mentions_result_or_local(*x))
            {
                return true;
            }
        }
        for (const Expr* x : e.args) // an Aggregate's leaves (a Call returned above)
        {
            if (x != nullptr && mentions_result_or_local(*x))
            {
                return true;
            }
        }
        return false;
    }

    // Whether an address chain (member steps, element steps, looked through `ReportAt`) holds an element of the form `p + i` or `p - i`, at any depth.
    static bool arith_form_in_chain(const Expr* a)
    {
        while (a != nullptr && (a->kind == Expr::Kind::ElemAddr || a->kind == Expr::Kind::MemberAddr ||
                                a->kind == Expr::Kind::ReportAt))
        {
            if (a->kind == Expr::Kind::ElemAddr && a->elem_form != ElemForm::Subscript)
            {
                return true;
            }
            a = a->a;
        }
        return false;
    }
    // Record 0065 items 3 and 7: whether the read `e` (a Deref) is `*(p + i)` or `*(p - i)` with `p` a pointer parameter and a scalar element (no structure, no array): the element read of a contract
    static bool contract_arith_element(const Expr& e)
    {
        return e.kind == Expr::Kind::Deref && e.a != nullptr && e.a->kind == Expr::Kind::ElemAddr &&
               e.a->elem_form != ElemForm::Subscript && e.a->a != nullptr && e.a->a->kind == Expr::Kind::Formal &&
               e.a->b != nullptr && !e.type.is_struct() && !e.type.is_array() && !arith_form_read_chain(e.a->a);
    }
    // Whether the address chain `a` of a read (element and member steps) holds an element address of the form `p + i` or `p - i`
    static bool arith_form_read_chain(const Expr* a)
    {
        while (a != nullptr && (a->kind == Expr::Kind::ElemAddr || a->kind == Expr::Kind::MemberAddr ||
                                a->kind == Expr::Kind::ReportAt))
        {
            if (a->kind == Expr::Kind::ElemAddr && a->elem_form != ElemForm::Subscript)
            {
                return true;
            }
            a = a->a;
        }
        return false;
    }
    // Whether the element address `e` is a VALUE (`p + i`, `&p[e]`): neither a place of a read or of an atom nor the base of a member step
    bool elem_value_form(const Expr& e) const
    {
        return read_places_.count(&e) == 0U && member_steps_.count(&e) == 0U;
    }
    // The element addresses on the address chain `a` of a read (element and member steps) are places of that read, not values (see `read_places_`)
    void mark_read_places(const Expr* a)
    {
        while (a != nullptr)
        {
            if (a->kind == Expr::Kind::ElemAddr)
            {
                read_places_.insert(a);
            }
            else if (a->kind != Expr::Kind::MemberAddr && a->kind != Expr::Kind::ReportAt)
            {
                return;
            }
            a = a->a;
        }
    }
    // Record 0065 items 2 to 5 and 7: the forms M4.5e2 adds to pointer values, which an annotation takes only where Part C1 built them (a requires, an ensures, a loop invariant and a `check`; `new_form_rules` refuses the rest): `p + i` and `p - i` (an element address of the Add or
    // Sub form), a pointer difference and an ordering of two pointers (an `==` is an identity and old).
    static bool new_pointer_form(const Expr& e)
    {
        switch (e.kind)
        {
            case Expr::Kind::PtrDiff:
                return true;
            case Expr::Kind::ElemAddr:
                return e.elem_form != ElemForm::Subscript;
            case Expr::Kind::Binary:
                return (e.bop == BinaryOp::Lt || e.bop == BinaryOp::Le || e.bop == BinaryOp::Gt ||
                        e.bop == BinaryOp::Ge) &&
                       e.a != nullptr && e.b != nullptr && (e.a->type.is_ptr() || e.b->type.is_ptr());
            default:
                return false;
        }
    }
    // The place where each of the rules of Part C's first sub-step (C0) stands before the refusal of an annotation's pointer forms that the blanket made before Part C1: each says what
    // the construct will be when Part C lifts that refusal, so the refusal that is left when it is lifted is the rule's and not the blanket's.  None accepts anything: every form
    // below is refused today in an annotation, and `expr` goes on to the refusal that was there.
    void new_form_rules(const Expr& e, Ctx ctx)
    {
        // record 0065 item 7 (audit round C-a, finding 4): `&p[e]` as a VALUE (a Subscript element address that is not on the address chain of a read) is refused wherever `p + i` is
        // (over a POINTER base: the address of an element of a named array, `&a[1]` in a loop invariant or measure, is older and stays)
        const bool value_subscript {e.kind == Expr::Kind::ElemAddr && e.elem_form == ElemForm::Subscript &&
                                    elem_value_form(e) && e.a != nullptr && e.a->type.is_ptr() &&
                                    e.a->type.pointee != nullptr && !e.a->type.pointee->is_array()};
        if (!new_pointer_form(e) && !value_subscript)
        {
            return;
        }
        const std::string what {
            e.kind == Expr::Kind::PtrDiff ? "a pointer difference"
            : e.kind == Expr::Kind::ElemAddr
                ? "the address `" + (e.c_text.empty() ? std::string(value_subscript ? "&p[e]" : "p + i") : e.c_text) +
                      "`"
                : "an ordering of pointers"};
        if (in_measure_)
        {
            err(e.loc,
                what +
                    " in a measure (a `decreases`) is Part D's (record 0065 item 7, question 490: `p[e]` and `*p` are built there, these forms are not)");
        }
        if (fn_ != nullptr && fn_->pure && (ctx == Ctx::Requires || ctx == Ctx::Ensures))
        {
            err(e.loc, what + " in the body, the `requires` or the `ensures` of the `pure` function '" + fn_->c_name +
                           "' is M8's (record 0065 items 1 and 7, questions 451 and 493)");
        }
        if (in_count_)
        {
            err(e.loc,
                what +
                    " in the count, the offset, the index of an element or a trailing quantifier argument of a contract is not accepted (record 0065 item 7)");
        }
    }
    // The operands of a pointer difference and of a pointer ordering (record 0065 items 4 and 5): two pointers of ONE type, an accepted pointer (so never `void *`, a function pointer or a
    // pointer to an array: those are rejected by the encoder and this is the backstop), neither of them the null constant (an ordering against `NULL` is rejected: item 5; a difference of
    // `NULL` is no object's).  A row pointer is no operand: the record states no rule for one.
    void pointer_pair_rules(const Expr& e, const char* what)
    {
        const Type& a {e.a->type};
        const Type& b {e.b->type};
        if (!a.is_ptr() || !b.is_ptr())
        {
            err(e.loc, std::string(what) + " of operands of type " + a.str() + " and " + b.str() +
                           ": both must be pointers (record 0065 items 4 and 5)");
        }
        else if (a != b)
        {
            err(e.loc, std::string(what) + " of pointers of different types " + a.str() + " and " + b.str() +
                           " (record 0065 items 4 and 5)");
        }
        else if (!accepted_pointer(a))
        {
            err(e.loc,
                std::string(what) + " over " + a.str() + ", " + pointer_reason(a) +
                    " (record 0065 item 2: no arithmetic, difference or ordering on `void *`, a function pointer or a pointer to an array)");
        }
        else if (e.a->kind == Expr::Kind::Null || e.b->kind == Expr::Kind::Null)
        {
            err(e.loc, std::string(what) + " with the null constant as an operand (record 0065 items 4 and 5)");
        }
    }

    void binary(const Expr& e, Ctx ctx)
    {
        if (e.a == nullptr || e.b == nullptr)
        {
            err(e.loc, "a binary operation with a missing operand");
            return;
        }
        // record 0078 item 11 (b): the address of an array block beside the pointer global that designates it is a value a contract names, read nowhere
        if (const Expr* address {ro_designation(e)}; address != nullptr && address->kind == Expr::Kind::ElemAddr)
        {
            contract_elem_ok_.insert(address);
        }
        expr(*e.a, ctx, false);
        expr(*e.b, ctx, false);
        const Type& a {e.a->type};
        const Type& b {e.b->type};
        // Record 0065 trap 1 and 2 (Part A, sub-step A0): arithmetic with a pointer operand is no `Binary`; `p + i` and `p - i` are an ElemAddr, `p - q` a PtrDiff, and a pointer
        // update (`p++`, `p += i`) is Part B's.  A `Binary` of that shape is a builder fallback or a mistake of the encoder, refused here by name.
        if ((a.is_ptr() || b.is_ptr()) &&
            (e.bop == BinaryOp::Add || e.bop == BinaryOp::Sub || e.bop == BinaryOp::Mul || e.bop == BinaryOp::Div ||
             e.bop == BinaryOp::Rem || e.bop == BinaryOp::Shl || e.bop == BinaryOp::Shr || e.bop == BinaryOp::BitAnd ||
             e.bop == BinaryOp::BitOr || e.bop == BinaryOp::BitXor))
        {
            err(e.loc,
                "arithmetic on a pointer operand (" + a.str() + " and " + b.str() +
                    ") is not a binary operation: `p + i` and `p - i` are an element address, `p - q` a pointer difference, and a pointer update is not built yet (record 0065 items 2, 4 and 6)");
            return;
        }
        switch (e.bop)
        {
            case BinaryOp::Add:
            case BinaryOp::Sub:
            case BinaryOp::Mul:
            case BinaryOp::Div:
            case BinaryOp::Rem:
            case BinaryOp::Shl:
            case BinaryOp::Shr:
            case BinaryOp::BitAnd:
            case BinaryOp::BitOr:
            case BinaryOp::BitXor:
                // Arithmetic, shifts and bitwise operators (decision 0023 item 4) are computed in the promoted type, which differs between C and C++ for an enumeration
                // (decision 0018 item 6): the encoder converts or rejects first; this is the backstop.
                if (is_enum(a) || is_enum(b))
                {
                    err(e.loc, e.bop == BinaryOp::BitAnd || e.bop == BinaryOp::BitOr || e.bop == BinaryOp::BitXor
                                   ? "a bitwise operator on a value of an enumeration (decision 0023 item 4)"
                                   : "arithmetic or a shift on a value of an enumeration (decision 0018 item 6)");
                }
                break;
            default:
                break;
        }
        switch (e.bop)
        {
            case BinaryOp::Add:
            case BinaryOp::Sub:
            case BinaryOp::Mul:
            case BinaryOp::Div:
            case BinaryOp::Rem:
                if (!a.is_int() || a != b)
                {
                    err(e.loc, "arithmetic operands have types " + a.str() + " and " + b.str() +
                                   ": both must be the same integer type (EDG's conversions are explicit)");
                }
                if (e.type != a)
                {
                    err(e.loc, "arithmetic gives " + e.type.str() + ", not " + a.str());
                }
                break;
            case BinaryOp::BitAnd:
            case BinaryOp::BitOr:
            case BinaryOp::BitXor:
                if (!a.is_int() || a != b)
                {
                    err(e.loc, "bitwise operands have types " + a.str() + " and " + b.str() +
                                   ": both must be the same integer type (the conversions are explicit)");
                }
                if (e.type != a)
                {
                    err(e.loc, "a bitwise operation gives " + e.type.str() + ", not " + a.str());
                }
                break;
            case BinaryOp::Shl:
            case BinaryOp::Shr:
                if (!a.is_int() || !b.is_int())
                {
                    err(e.loc, "shift operands have types " + a.str() + " and " + b.str() + ": both must be integers");
                }
                if (e.type != a)
                {
                    err(e.loc, "a shift gives " + e.type.str() + ", not the type of its left operand " + a.str());
                }
                break;
            case BinaryOp::Lt:
            case BinaryOp::Le:
            case BinaryOp::Gt:
            case BinaryOp::Ge:
                if (a.is_ptr() || b.is_ptr())
                {
                    // record 0065 item 5 (Part A, sub-step A2): an ordering of two pointers of one type; in an annotation (item 7, Part C1c) it is a statement, not a check
                    pointer_pair_rules(e, "an ordering of pointers");
                    if (!e.type.is_bool())
                    {
                        err(e.loc,
                            "a comparison gives " + e.type.str() + ", not bool (wrap it with bool_to_int for C)");
                    }
                    break;
                }
                if (!a.is_int() || a != b)
                {
                    err(e.loc, "comparison operands have types " + a.str() + " and " + b.str() +
                                   ": both must be the same integer type");
                }
                if (!e.type.is_bool())
                {
                    err(e.loc, "a comparison gives " + e.type.str() + ", not bool (wrap it with bool_to_int for C)");
                }
                break;
            case BinaryOp::Eq:
            case BinaryOp::Ne:
                if (a.is_ptr() && b.is_ptr())
                {
                    // Two pointers of one type; a Null takes the other side's type (decision 0032 item 7).
                    if (a != b && e.a->kind != Expr::Kind::Null && e.b->kind != Expr::Kind::Null)
                    {
                        err(e.loc, "equality operands have types " + a.str() + " and " + b.str() +
                                       ": pointers of different types (decision 0032 item 3)");
                    }
                }
                else if (a != b || !(a.is_int() || a.is_bool()))
                {
                    err(e.loc, "equality operands have types " + a.str() + " and " + b.str() +
                                   ": both must be the same integer type, both bool or both pointers of one type");
                }
                if (!e.type.is_bool())
                {
                    err(e.loc, "an equality gives " + e.type.str() + ", not bool (wrap it with bool_to_int for C)");
                }
                break;
            case BinaryOp::LAnd:
            case BinaryOp::LOr:
                if (!a.is_bool() || !b.is_bool())
                {
                    err(e.loc, "logical operands have types " + a.str() + " and " + b.str() +
                                   ": both must be bool (convert with to_bool)");
                }
                if (!e.type.is_bool())
                {
                    err(e.loc, "a logical operation gives " + e.type.str() + ", not bool");
                }
                break;
        }
    }

    // Whether `f`'s contract holds a range atom over structures (decision 0064 item 7, Part C1).  What is not lifted yet for such a function is refused where it appears: a loop in
    // it (the range places of item 10) and a `pure` function that holds one (Part F).  Its calls and returns are lifted (slice 2a: the call rows of item 8; the pairing rows of item 7
    // stay refused by `struct_range_neighbours` until 2b).
    // Whether `f`'s `requires` holds a range atom over structures on its parameter number `param` (the pointer is the formal itself)
    // whether the contract of `f` holds a range atom over the matrices of a matrix-row parameter (decision 0064 item 13, three dimensions)
    // UNUSED: nothing calls it since the loop refusal was lifted; it is kept for the planning that follows this session
    bool holds_matrix_range(const Function& f) const
    {
        for (const AtomSite& s : contract_atoms(f))
        {
            if (s.atom != nullptr && is_range_atom(s.atom->atom) && s.atom->a != nullptr &&
                s.atom->a->kind == Expr::Kind::Formal && matrix_param_type(s.atom->a->type))
            {
                return true;
            }
        }
        return false;
    }
    // Whether `f`'s `requires` holds a range atom on its parameter number `param` (the pointer is the formal itself, at an offset or not)
    static bool holds_range_on(const Function& f, int param)
    {
        for (const AtomSite& s : contract_atoms(f))
        {
            if (!s.in_ensures && s.atom != nullptr && is_range_atom(s.atom->atom) && s.atom->a != nullptr &&
                s.atom->a->kind == Expr::Kind::Formal && s.atom->a->index == param)
            {
                return true;
            }
        }
        return false;
    }
    // Record 0065 item 14 (D3, decided in session 4): `old(e)` in the body of a quantifier of a loop invariant, where `e` is exactly the read `a[k]`, `Deref(ElemAddr(ForallArg, Bound))`, of a scalar,
    // or (record 0082 item 9) of a member of the element, `a[k].m...`: member steps over that element address to a `bool` or integer leaf of a structure the quantifier reads members of
    // (`forall_member_read`); a pointer leaf has its own text.  The quantifier's argument for `a` is a pointer PARAMETER of the verified function that the function never assigns and never takes the address of, and whose `requires` holds a range
    // atom.  Why: in the loop the invariant names the parameter by its local, so Viper's unlabeled `old(...)` of a read through it is the entry value of `a[k]` only while that local still holds
    // the entry pointer (an ensures names the immutable formal, which is why record 0061 item 12 lets it take an assigned parameter); the encoder meets the invariant before the body's
    // assignments, so the test is made here.  Another shape keeps the message of an `old` that is not in an `ensures`; the right shape through anything but such a parameter (a local pointer, a named array, a parameter the function assigns or takes the address of, one whose `requires` holds no range atom) has one text naming M8.  Returns whether the node may go on to be checked as an `old`.
    bool old_in_invariant(const Expr& e)
    {
        const Expr* read {e.a};
        const Expr* addr {read != nullptr && read->kind == Expr::Kind::Deref ? read->a : nullptr};
        // the element address under the member steps; a read of the element itself has none
        const Expr* element {member_chain_root(addr)};
        const bool member {element != addr};
        if (element == nullptr || element->kind != Expr::Kind::ElemAddr || element->a == nullptr ||
            element->a->kind != Expr::Kind::ForallArg || element->a->bound_id != cur_forall_->bound_id ||
            element->b == nullptr || element->b->kind != Expr::Kind::Bound ||
            element->b->bound_id != cur_forall_->bound_id || read->type.is_struct() || read->type.is_array() ||
            (member && !forall_member_read(*read, Ctx::Annot)))
        {
            err(e.loc, "`old` outside an `ensures`");
            return false;
        }
        if (member && read->type.is_ptr())
        {
            err(e.loc,
                "`cerastes_old` of a pointer member under a quantifier in a loop invariant: the entry value of a `bool` or integer member, `cerastes_old(p[k].m)`, is the one read there (record 0082 item 9; M8)");
            return false;
        }
        const int index {element->a->arg_index};
        if (index < 0 || static_cast<size_t>(index) >= cur_forall_->args.size() ||
            cur_forall_->args[static_cast<size_t>(index)] == nullptr)
        {
            err(e.loc, "`old` of an argument of a quantifier past its arguments");
            return false;
        }
        const Expr& arg {*cur_forall_->args[static_cast<size_t>(index)]};
        int param {-1};
        if (arg.kind == Expr::Kind::Local && arg.var != nullptr && fn_ != nullptr)
        {
            for (size_t k {0U}; k < fn_->params.size(); ++k)
            {
                if (fn_->param_var(static_cast<int>(k)) == arg.var)
                {
                    param = static_cast<int>(k);
                }
            }
        }
        // the read has the accepted shape; the pointer it goes through must be a parameter the function never assigns or takes the address of, whose range (for a member: a range over
        // structures) its `requires` owns (one text for each way it is not)
        if (param < 0 || arg.var->address_taken || assigned_params(*fn_).count(param) != 0U ||
            !(member ? holds_struct_range_on(*fn_, param) : holds_range_on(*fn_, param)))
        {
            const std::string spelled {!arg.c_text.empty() ? arg.c_text
                                       : (arg.kind == Expr::Kind::Local && arg.var != nullptr)
                                           ? arg.var->name
                                           : std::string("the pointer")};
            err(e.loc,
                "`cerastes_old` in a loop invariant reads the entry value through `" + spelled +
                    "`, which is not a pointer parameter that the function never assigns or takes the address of and whose range its `requires` owns (M8, record 0065 items 12 and 14)");
            return false;
        }
        return true;
    }
    static bool holds_struct_range_on(const Function& f, int param)
    {
        for (const AtomSite& s : contract_atoms(f))
        {
            if (!s.in_ensures && s.atom != nullptr && is_range_atom(s.atom->atom) && s.atom->a != nullptr &&
                s.atom->a->kind == Expr::Kind::Formal && s.atom->a->index == param && s.atom->a->type.is_ptr() &&
                s.atom->a->type.pointee != nullptr && s.atom->a->type.pointee->is_struct())
            {
                return true;
            }
        }
        return false;
    }
    static bool holds_struct_range(const Function& f)
    {
        for (const AtomSite& s : contract_atoms(f))
        {
            if (s.atom != nullptr && is_range_atom(s.atom->atom) && s.atom->a != nullptr && s.atom->a->type.is_ptr() &&
                s.atom->a->type.pointee != nullptr && s.atom->a->type.pointee->is_struct())
            {
                return true;
            }
        }
        return false;
    }
    // Decision 0064 item 13: a node that may be the whole argument for a row parameter: the parameter's own copy of a row parameter, or the address of row 0 of an automatic array local of arrays
    // (`ElemAddr(AddrOf m, 0)`, the decay of the matrix `m`)
    bool row_whole_argument(const Expr& x) const
    {
        if (x.kind == Expr::Kind::Local && x.var != nullptr && x.var->is_param_copy && any_row_param_type(x.type))
        {
            return true;
        }
        if (x.kind != Expr::Kind::ElemAddr || x.a == nullptr || x.b == nullptr || x.b->kind != Expr::Kind::Const ||
            !x.b->type.is_int() || x.b->value != "0")
        {
            return false;
        }
        // decision 0064 item 13 (Part E, slices 3a and 3b), position (iii): the row 0 address of a matrix that is an automatic local (`g(m)`), a global or `static` local (`g(gm)`) or a structure's
        // MATRIX MEMBER (`g(u.m)`, `g(p->m)`)
        if (x.a->kind == Expr::Kind::AddrOf)
        {
            return x.a->var != nullptr && x.a->var->type.is_array() && x.a->var->type.element != nullptr &&
                   x.a->var->type.element->is_array();
        }
        if (x.a->kind == Expr::Kind::GlobalAddr)
        {
            return x.a->global != nullptr && x.a->global->type.is_array() && x.a->global->type.element != nullptr &&
                   x.a->global->type.element->is_array();
        }
        if (x.a->kind == Expr::Kind::ElemAddr)
        {
            // decision 0064 item 13, "Three dimensions" (slice 1c): the row 0 address of a MATRIX that is an element of an automatic local array of matrices (`g(c[i])` passes `el(c[i], 0)`):
            // `x.a` is the matrix's address, an `ElemAddr` typed pointer to an array of arrays whose base chain ends in the address of the array local.  The matrices of a global, of a member and
            // of a structure's element are later slices'.
            return x.a->type.is_ptr() && x.a->type.pointee != nullptr && x.a->type.pointee->is_array() &&
                   x.a->type.pointee->element != nullptr && x.a->type.pointee->element->is_array() &&
                   row_base(x.a).kind == RowBase::Kind::Named;
        }
        return x.a->kind == Expr::Kind::MemberAddr && x.a->type.is_ptr() && x.a->type.pointee != nullptr &&
               x.a->type.pointee->is_array() && x.a->type.pointee->element != nullptr &&
               x.a->type.pointee->element->is_array();
    }
    void call(const Expr& e, Ctx ctx)
    {
        if (!seen_effects_.insert(&e).second)
        {
            err(e.loc, "a call that is reachable twice (it would run twice)");
        }
        if (ctx == Ctx::Annot)
        {
            err(e.loc,
                "a call in a loop condition or in a `check`, `invariant` or `decreases` clause (a call is hoisted before its statement, "
                "where C/C++ does not evaluate these)");
        }
        else if (ctx != Ctx::Body && ctx != Ctx::LoopCond && ctx != Ctx::Assert)
        {
            err(e.loc, "a call in a contract");
        }
        if (e.callee == nullptr || functions_.count(e.callee) == 0U)
        {
            err(e.loc, "a call of a function that is not in the program");
            return;
        }
        const Function& f {*e.callee};
        if (f.lemma)
        {
            err(e.loc,
                "a call of the lemma '" + f.c_name +
                    "' outside a ghost statement (record 0074 items 16 and 18: a lemma is called by `CERASTES_GHOST(f(...));` and nothing else)");
            return;
        }
        if (f.predicate)
        {
            err(e.loc,
                "a call of the predicate '" + f.c_name + "' (a predicate is not callable code: record 0069 item 2)");
            return;
        }
        instance_call_rules(e);
        list_site_handover_in_loop(e);
        if (&f == prog_.entry())
        {
            err(e.loc, "a call of '" + f.c_name +
                           "', the entry function (decision 0028 item 5: a call of `main` is rejected)");
        }
        if (e.args.size() != f.params.size())
        {
            err(e.loc, "call of '" + f.c_name + "' with " + std::to_string(e.args.size()) + " arguments, " +
                           std::to_string(f.params.size()) + " expected");
        }
        for (size_t k {0U}; k < e.args.size(); ++k)
        {
            if (e.args[k] == nullptr)
            {
                err(e.loc, "a missing argument");
                continue;
            }
            if (k < f.params.size() && f.params[k].type.is_struct() && e.args[k]->type.is_struct())
            {
                struct_pos_.insert(e.args[k]); // decision 0044 item 5
            }
            // decision 0064 item 13 (Part E, slice 2), position (iii): the WHOLE argument of a call whose parameter is a pointer to a row of the same row type: a local matrix's row 0 address
            // (`g(m)` passes `el(&m, 0)`) or a row parameter forwarded whole (`g(a)`, question 361).  Any other node typed pointer to an array stays refused.
            if (k < f.params.size() && any_row_param_type(f.params[k].type) && e.args[k]->type == f.params[k].type &&
                row_whole_argument(*e.args[k]))
            {
                array_addr_ok_.insert(e.args[k]);
            }
            expr(*e.args[k], ctx, false);
            if (k < f.params.size() && e.args[k]->type != f.params[k].type)
            {
                err(e.args[k]->loc, "argument " + std::to_string(k + 1U) + " of '" + f.c_name + "' is " +
                                        e.args[k]->type.str() + ", the parameter is " + f.params[k].type.str() +
                                        " (convert it)");
            }
        }
        if (e.type != f.ret)
        {
            err(e.loc, "a call of '" + f.c_name + "' with the wrong result type");
        }
        string_call_rules(e, f);
    }

    // ---- strings (record 0075 items 3 to 7; M4.6 Part B): the backstop of the encoder's refusals ----

    // `x` without the integer conversions that keep every value
    static const Expr* strip_widening(const Expr* x)
    {
        while (x != nullptr && x->kind == Expr::Kind::Convert && x->a != nullptr && x->a->type.is_int() &&
               x->type.is_int() && x->a->type.int_type != nullptr && x->type.int_type != nullptr &&
               !x->a->type.int_type->is_enum && !x->type.int_type->is_enum &&
               dec::value_preserving(*x->type.int_type, *x->a->type.int_type))
        {
            x = x->a;
        }
        return x;
    }

    // Rule S7 (record 0075 item 4): the ghost length stands in a range's or a quantifier's count alone or with a constant or an integer parameter added or subtracted.  `root` is the count
    // (or a trailing argument of a quantifier); it may hold `cerastes_strlen` only in these forms
    void str_count_root(const Expr& root, const char* what)
    {
        if (!mentions_kind(&root, Expr::Kind::StrLen))
        {
            return;
        }
        const auto is_len = [](const Expr* y)
        {
            y = strip_widening(y);
            return y != nullptr && y->kind == Expr::Kind::StrLen;
        };
        const auto is_term = [](const Expr* y)
        {
            y = strip_widening(y);
            return y != nullptr && y->type.is_int() && (y->kind == Expr::Kind::Const || y->kind == Expr::Kind::Formal);
        };
        const Expr* x {strip_widening(&root)};
        bool ok {is_len(x)};
        if (!ok && x != nullptr && x->kind == Expr::Kind::Binary && x->a != nullptr && x->b != nullptr)
        {
            if (x->bop == BinaryOp::Add)
            {
                ok = (is_len(x->a) && is_term(x->b)) || (is_term(x->a) && is_len(x->b));
            }
            else if (x->bop == BinaryOp::Sub)
            {
                ok = is_len(x->a) && is_term(x->b);
            }
        }
        if (!ok)
        {
            err(root.loc,
                std::string("`cerastes_strlen` in ") + what +
                    " other than alone or with a constant or a parameter added or subtracted (record 0075 item 4: M8)");
        }
    }

    // Rules S6 and S8: where `cerastes_strlen(p)` may stand and what it names
    void str_len_node(const Expr& e, Ctx ctx)
    {
        if (e.a == nullptr || e.a->kind != Expr::Kind::Formal || fn_ == nullptr || e.a->index < 0 ||
            static_cast<size_t>(e.a->index) >= fn_->params.size())
        {
            err(e.loc, "`cerastes_strlen` of something other than a parameter (record 0075 item 4)");
            return;
        }
        const int k {e.a->index};
        if (e.a->type != fn_->params[static_cast<size_t>(k)].type)
        {
            err(e.loc, "`cerastes_strlen` of a formal parameter with the wrong type (record 0075 item 4)");
        }
        if (!e.type.is_int() || e.type.int_type == nullptr || e.type.int_type->is_signed || e.type.int_type->is_enum)
        {
            err(e.loc, "`cerastes_strlen` of a type that is no unsigned integer type (record 0075 item 4)");
        }
        const Expr* atom {string_atom_of(*fn_, k)};
        if (atom == nullptr)
        {
            err(e.loc, "`cerastes_strlen` of a parameter whose `requires` holds no string atom (record 0075 item 4)");
        }
        else if (atom->b == nullptr || atom->b->type != e.type)
        {
            err(e.loc, "`cerastes_strlen` of a type other than its string atom's count (record 0075 item 4)");
        }
        if (fn_->pure || fn_->predicate || fn_->lemma || cur_forall_ != nullptr)
        {
            err(e.loc,
                "`cerastes_strlen` in a `pure` function, a predicate, a lemma or the body of a quantifier (record 0075 item 4: M8)");
        }
        if (old_depth_ > 0 || in_old_value_)
        {
            err(e.loc, "`cerastes_strlen` under `old` (record 0075 item 4: the ghost length is the entry's already)");
        }
        const bool contract {ctx == Ctx::Requires || ctx == Ctx::Ensures};
        const bool annotation {ctx == Ctx::Annot &&
                               (in_check_ || in_invariant_ || in_loop_measure_ || in_once_invariant_)};
        if (!contract && !annotation)
        {
            err(e.loc,
                "`cerastes_strlen` in code, a loop condition or C's `assert` (record 0075 item 4: only an annotation names the ghost length)");
        }
        if (ctx == Ctx::Requires && str_seen_.count(k) == 0U)
        {
            err(e.loc,
                "`cerastes_strlen` in a `requires` before the string atom of its parameter (record 0075 item 4)");
        }
    }

    // Rules S1 to S5: the string atoms of `f`'s contract
    void string_atom_rules(const Function& f, const std::vector<AtomSite>& sites,
                           const std::vector<AtomSite>& block_sites, const std::set<const Expr*>& all)
    {
        for (const Expr* a : all)
        {
            if (a->string_atom && (a->kind != Expr::Kind::Atom || !is_range_atom(a->atom)))
            {
                err(a->loc, "a string atom that is not a range permission atom (record 0075 item 3)");
            }
        }
        for (size_t i {0U}; i < sites.size(); ++i)
        {
            const AtomSite& s {sites[i]};
            const Expr& a {*s.atom};
            if (!a.string_atom)
            {
                continue;
            }
            const char* who {a.atom == AtomKind::OwnsRange ? "`cerastes_owns_string`" : "`cerastes_string`"};
            if (f.pure || f.predicate || f.lemma || &f == prog_.entry())
            {
                err(a.loc,
                    std::string(who) +
                        " in a `pure` function, a predicate, a lemma or the entry function (record 0075 item 3: M8)");
            }
            if (!s.guards.empty() || a.implicit_atom || a.c != nullptr)
            {
                err(a.loc, std::string(who) + " under a guard, implicit or at an offset (record 0075 item 3: M8)");
            }
            // S1: the shape
            const bool pointer_ok {a.a != nullptr && a.a->kind == Expr::Kind::Formal && a.a->type.is_ptr() &&
                                   a.a->type.pointee != nullptr && a.a->type.pointee->is_int() &&
                                   a.a->type.pointee->int_type != nullptr && a.a->type.pointee->int_type->bits == 8 &&
                                   !a.a->type.pointee->int_type->is_enum};
            if (!pointer_ok)
            {
                err(a.loc,
                    std::string(who) +
                        " of something other than a parameter that points to `char`, `signed char` or `unsigned char` (record 0075 item 3)");
                continue;
            }
            const Expr* b {a.b};
            const bool count_ok {b != nullptr && b->kind == Expr::Kind::Binary && b->bop == BinaryOp::Add &&
                                 b->a != nullptr && b->b != nullptr && b->a->kind == Expr::Kind::StrLen &&
                                 b->a->a != nullptr && b->a->a->kind == Expr::Kind::Formal &&
                                 b->a->a->index == a.a->index && b->b->kind == Expr::Kind::Const &&
                                 b->b->value == "1" && b->type.is_int() && b->type.int_type != nullptr &&
                                 !b->type.int_type->is_signed && !b->type.int_type->is_enum && b->a->type == b->type &&
                                 b->b->type == b->type};
            if (!count_ok)
            {
                err(a.loc,
                    std::string(who) +
                        " whose count is not `cerastes_strlen(p) + 1` of one unsigned type (record 0075 item 3)");
            }
            const int param {a.a->index};
            if (param < 0 || static_cast<size_t>(param) >= f.params.size())
            {
                err(a.loc, std::string(who) + " of a parameter that does not exist (record 0075 item 3)");
                continue;
            }
            // S3: alone on its parameter
            for (size_t j {0U}; j < sites.size(); ++j)
            {
                const AtomSite& o {sites[j]};
                if (j == i || atom_place(*o.atom).root != param || !atom_place(*o.atom).valid())
                {
                    continue;
                }
                // the one other atom a string atom may meet on its parameter is its partner in the other clause list: the same kind of string atom
                const bool partner {o.in_ensures != s.in_ensures && o.atom->string_atom && o.atom->atom == a.atom};
                if (!partner)
                {
                    err(a.loc,
                        std::string(who) +
                            " beside another permission atom on the same parameter, or twice in one clause list (record 0075 item 3: one atom per parameter and no other)");
                }
            }
            for (const AtomSite& o : block_sites)
            {
                const PlaceKey ob {atom_place(*o.atom)};
                if (ob.root == param)
                {
                    err(a.loc, std::string(who) + " beside `owns_block` of the same pointer (record 0075 item 3)");
                }
            }
            const Param& pr {f.params[static_cast<size_t>(param)]};
            if (pr.init != InitMarker::None || pr.not_invalidating || pr.is_restrict)
            {
                err(a.loc,
                    std::string(who) +
                        " on a parameter with `must_init`, `ref_to_uninit`, `not_invalidating` or `restrict` (record 0075 item 3)");
            }
            if (f.body != nullptr)
            {
                if (assigned_params(f).count(param) != 0U)
                {
                    err(a.loc,
                        std::string(who) +
                            " on a parameter the function assigns (record 0075 item 3: the ghost length is the entry string's)");
                }
                const Var* copy {f.param_var(param)};
                if (copy != nullptr && copy->address_taken)
                {
                    err(a.loc,
                        std::string(who) + " on a parameter whose address the function takes (record 0075 item 3)");
                }
            }
        }
    }

    // ---- the string of a result (record 0078 item 12, S15 Part S): the backstop of the encoder's refusals ----

    // `x` without what changes no value of it: a `ReportAt` (where a message points) and the round trip C's `int` puts over a `bool`, `ToBool(BoolToInt(y))`
    static const Expr* past_report_at(const Expr* x)
    {
        while (x != nullptr && x->kind == Expr::Kind::ReportAt)
        {
            x = x->a;
        }
        return x;
    }
    static const Expr* plain_part(const Expr* x)
    {
        for (x = past_report_at(x); x != nullptr && x->kind == Expr::Kind::ToBool; x = past_report_at(x))
        {
            const Expr* b {past_report_at(x->a)};
            if (b == nullptr || b->kind != Expr::Kind::BoolToInt)
            {
                return x;
            }
            const Expr* y {past_report_at(b->a)};
            if (y == nullptr || !y->type.is_bool())
            {
                return x;
            }
            x = y;
        }
        return x;
    }

    // The conjuncts of one `&&` chain, left to right (the whole expression when it is no `&&`)
    static void conjuncts_of(const Expr* e, std::vector<const Expr*>& out)
    {
        e = plain_part(e);
        if (e != nullptr && e->kind == Expr::Kind::Binary && e->bop == BinaryOp::LAnd)
        {
            conjuncts_of(e->a, out);
            conjuncts_of(e->b, out);
            return;
        }
        out.push_back(e);
    }

    // The right side of `result == NULL || X` (the two operands of `==` in either order), else null
    static const Expr* right_of_null_test(const Expr* e)
    {
        if (e == nullptr || e->kind != Expr::Kind::Binary || e->bop != BinaryOp::LOr)
        {
            return nullptr;
        }
        const Expr* c {plain_part(e->a)};
        if (c == nullptr || c->kind != Expr::Kind::Binary || c->bop != BinaryOp::Eq)
        {
            return nullptr;
        }
        const Expr* x {plain_part(c->a)};
        const Expr* y {plain_part(c->b)};
        const bool null_test {x != nullptr && y != nullptr &&
                              ((x->kind == Expr::Kind::Result && y->kind == Expr::Kind::Null) ||
                               (x->kind == Expr::Kind::Null && y->kind == Expr::Kind::Result))};
        return null_test ? e->b : nullptr;
    }

    // `Formal(j)`, the pointer parameter `j`
    static bool is_formal(const Expr* x, int j)
    {
        x = plain_part(x);
        return x != nullptr && x->kind == Expr::Kind::Formal && x->index == j;
    }

    // `s + cerastes_strlen(s)` as the encoder builds it: the element address of the form `Add` over `Formal(j)` at `StrLen(Formal(j))`
    static bool is_string_end(const Expr* x, int j)
    {
        x = plain_part(x);
        if (x == nullptr || x->kind != Expr::Kind::ElemAddr || x->elem_form != ElemForm::Add || !is_formal(x->a, j))
        {
            return false;
        }
        const Expr* len {plain_part(x->b)};
        return len != nullptr && len->kind == Expr::Kind::StrLen && is_formal(len->a, j);
    }

    // Whether the conjuncts before `end` hold both orderings that place the result in parameter `j`'s string: `s <= r` and `r <= s + cerastes_strlen(s)` (`<` too, and `>=` and `>` with the sides exchanged)
    static bool string_ordered(const std::vector<const Expr*>& chain, size_t end, int j)
    {
        bool low {false};
        bool high {false};
        for (size_t k {0U}; k < end; ++k)
        {
            const Expr* c {chain[k]};
            if (c == nullptr || c->kind != Expr::Kind::Binary || c->a == nullptr || c->b == nullptr)
            {
                continue;
            }
            const bool up {c->bop == BinaryOp::Le || c->bop == BinaryOp::Lt};
            const bool down {c->bop == BinaryOp::Ge || c->bop == BinaryOp::Gt};
            if (!up && !down)
            {
                continue;
            }
            const Expr* x {plain_part(up ? c->a : c->b)};
            const Expr* y {plain_part(up ? c->b : c->a)};
            if (x == nullptr || y == nullptr)
            {
                continue;
            }
            low = low || (is_formal(x, j) && y->kind == Expr::Kind::Result);
            high = high || (x->kind == Expr::Kind::Result && is_string_end(y, j));
        }
        return low && high;
    }

    // The character string rows of the two nodes: `a` is the `Result`, `b` a `Formal` of the same type, a pointer to an 8-bit type that is no enumeration, and `b` a parameter of `f`.  The parameter's number, or -1
    int result_string_param(const Function& f, const Expr& e)
    {
        if (e.a == nullptr || e.a->kind != Expr::Kind::Result || e.b == nullptr || e.b->kind != Expr::Kind::Formal ||
            e.b->index < 0 || static_cast<size_t>(e.b->index) >= f.params.size())
        {
            err(e.loc, "a result's string over something other than the result and a parameter (record 0078 item 12)");
            return -1;
        }
        const Type& t {f.params[static_cast<size_t>(e.b->index)].type};
        if (e.b->type != t || e.a->type != f.ret || f.ret != t || !t.is_ptr() || t.pointee == nullptr ||
            !t.pointee->is_int() || t.pointee->int_type == nullptr || t.pointee->int_type->bits != 8 ||
            t.pointee->int_type->is_enum)
        {
            err(e.loc,
                "a result's string whose result and parameter are not pointers to one character type (record 0078 item 12)");
            return -1;
        }
        return e.b->index;
    }

    // The atom `cerastes_string(r)`: an ordinary function, the two orderings before it in its chain for this parameter and for no other that holds a string, and the parameter's string atom in the `requires` and, unguarded, in the `ensures`
    int result_string_atom(const Function& f, const Expr& e, const std::vector<const Expr*>& chain, size_t at)
    {
        if (f.pure || f.predicate || f.lemma || &f == prog_.entry() || f.fn_dispatch != nullptr || f.fn_ext != nullptr)
        {
            err(e.loc,
                "a result's string in a `pure` function, a predicate, a lemma, the entry function or a function-pointer type's contract (record 0078 item 12)");
            return -1;
        }
        const int j {result_string_param(f, e)};
        if (j < 0)
        {
            return -1;
        }
        if (!e.type.is_bool())
        {
            err(e.loc, "a result's string that is not a bool (record 0078 item 12)");
            return -1;
        }
        if (!string_ordered(chain, at, j))
        {
            err(e.loc,
                "a result's string without `s <= r` and `r <= s + cerastes_strlen(s)` before it in the same chain (record 0078 item 12)");
            return -1;
        }
        for (const int k : string_params(f))
        {
            if (k != j && string_ordered(chain, at, k))
            {
                err(e.loc, "a result's string with the result ordered into two strings (record 0078 item 12)");
                return -1;
            }
        }
        bool partner {false};
        for (const AtomSite& s : contract_atoms(f))
        {
            partner = partner ||
                      (s.in_ensures && s.guards.empty() && is_string_atom(*s.atom) && atom_place(*s.atom).root == j);
        }
        if (string_atom_of(f, j) == nullptr || !partner)
        {
            err(e.loc,
                "a result's string over a parameter whose string atom does not stand in the `requires` and, unguarded, in the `ensures` (record 0078 item 12)");
            return -1;
        }
        return j;
    }

    // `cerastes_strlen(r)` behind the atom over parameter `j`, in a conjunct `x` of its chain: an operand of a comparison or of arithmetic (integer conversions between), never a count, an argument or under `old`
    void result_rest_nodes(const Function& f, const Expr* x, int j, bool operand)
    {
        if (x == nullptr)
        {
            return;
        }
        if (x->kind == Expr::Kind::StrRest)
        {
            if (!operand)
            {
                return; // refused by result_string_rules as a node no chain accepted
            }
            result_string_seen_.insert(x);
            const int p {result_string_param(f, *x)};
            const Expr* atom {p >= 0 ? string_atom_of(f, p) : nullptr};
            if (p >= 0 && (p != j || atom == nullptr || atom->b == nullptr || atom->b->type != x->type))
            {
                err(x->loc,
                    "`cerastes_strlen` of the result over another parameter than the result's string, or of another type than its count (record 0078 item 12)");
            }
            return;
        }
        if (x->kind == Expr::Kind::Binary)
        {
            const bool logical {x->bop == BinaryOp::LAnd || x->bop == BinaryOp::LOr};
            result_rest_nodes(f, x->a, j, !logical);
            result_rest_nodes(f, x->b, j, !logical);
        }
        else if (x->kind == Expr::Kind::Unary)
        {
            result_rest_nodes(f, x->a, j, x->uop != UnaryOp::Not);
        }
        else if (x->kind == Expr::Kind::Convert)
        {
            result_rest_nodes(f, x->a, j, operand);
        }
        else if (x->kind == Expr::Kind::ReportAt)
        {
            result_rest_nodes(f, x->a, j, operand);
        }
        else if (x->kind == Expr::Kind::ToBool || x->kind == Expr::Kind::BoolToInt)
        {
            result_rest_nodes(f, x->a, j, false);
        }
        else if (x->kind == Expr::Kind::Cond)
        {
            result_rest_nodes(f, x->a, j, false);
            result_rest_nodes(f, x->b, j, false);
            result_rest_nodes(f, x->c, j, false);
        }
        // every other node: nothing under it is accepted
    }

    // One `&&` chain of an `ensures`: the atom, then what stands behind it.  `atoms` counts the function's atoms
    void result_string_chain(const Function& f, const std::vector<const Expr*>& chain, int& atoms)
    {
        int j {-1};
        for (size_t k {0U}; k < chain.size(); ++k)
        {
            const Expr* c {chain[k]};
            if (c != nullptr && c->kind == Expr::Kind::StrResult)
            {
                result_string_seen_.insert(c);
                if (++atoms > 1)
                {
                    err(c->loc, "a second result's string in one contract (record 0078 item 12)");
                }
                j = result_string_atom(f, *c, chain, k);
            }
            else if (j >= 0)
            {
                result_rest_nodes(f, c, j, false);
            }
        }
    }

    static void result_string_nodes(const Expr* e, std::vector<const Expr*>& out)
    {
        if (e == nullptr)
        {
            return;
        }
        if (e->kind == Expr::Kind::StrResult || e->kind == Expr::Kind::StrRest)
        {
            out.push_back(e);
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            result_string_nodes(x, out);
        }
        for (const Expr* x : e->args)
        {
            result_string_nodes(x, out);
        }
    }

    // Record 0078 item 12, "Where the atom stands": the two nodes are accepted in one chain of an `ensures`, or in the chain right of `r == NULL ||` that is a conjunct of one; every other node of the two kinds in the contract is refused.  `expr` refuses one that no contract holds
    void result_string_rules(const Function& f)
    {
        result_string_seen_.clear();
        std::vector<const Expr*> all;
        for (const std::vector<Clause>* list : {&f.requires_, &f.ensures_, &f.decreases_})
        {
            for (const Clause& c : *list)
            {
                result_string_nodes(c.expr, all);
            }
        }
        if (all.empty())
        {
            return;
        }
        int atoms {0};
        for (const Clause& c : f.ensures_)
        {
            std::vector<const Expr*> chain;
            conjuncts_of(c.expr, chain);
            result_string_chain(f, chain, atoms);
            for (const Expr* x : chain)
            {
                if (const Expr* rest {right_of_null_test(x)}; rest != nullptr)
                {
                    std::vector<const Expr*> inner;
                    conjuncts_of(rest, inner);
                    result_string_chain(f, inner, atoms);
                }
            }
        }
        for (const Expr* x : all)
        {
            if (result_string_seen_.insert(x).second)
            {
                err(x->loc,
                    "a result's string outside the positions of record 0078 item 12 (the atom in a chain of an `ensures`, `cerastes_strlen` of the result behind it in an operand)");
            }
        }
    }

    // ---- string literals (record 0075 items 8 to 10, "Amended before C1's code"; M4.6 Part C1; rules L1 to L5) ----

    // L1: the table.  Ids are 1 .. L consecutive; each byte 0 .. 255; the element is exactly the 8-bit signed `char` Int type (not an enumeration, not unsigned: C1 builds only the `schar` cell);
    // the first value site is known.  Equal contents are allowed (one block per occurrence).
    void literal_table()
    {
        int want {1};
        for (const Literal& l : prog_.literals())
        {
            if (l.id != want)
            {
                err(l.loc, "the string literals' ids are not 1, 2, 3, ... in order (record 0075 item 8)");
            }
            ++want;
            for (const int b : l.bytes)
            {
                if (b < 0 || b > 255)
                {
                    err(l.loc, "a string literal with a byte outside 0 .. 255 (record 0075 item 8)");
                    break;
                }
            }
            if (!l.element.is_int() || l.element.int_type == nullptr || l.element.int_type->bits != 8 ||
                !l.element.int_type->is_signed || l.element.int_type->is_enum)
            {
                err(l.loc, "a string literal whose element is not the 8-bit signed `char` (record 0075 item 8)");
            }
            if (!l.loc.known())
            {
                err(l.loc, "a string literal without a source position (record 0075 item 8)");
            }
        }
    }

    // L2 and L3: a `LiteralAddr` node, and where it may stand: code only (a statement's expression, a loop condition, C's `assert`) of a function that is no `pure` function, predicate or lemma;
    // never in a contract, a loop clause, a `check`, ghost code, a quantifier, under `Old`, a named constant, a case value or a global's initializer (the other users of `Ctx::Annot`)
    void literal_addr_rules(const Expr& e, Ctx ctx)
    {
        const Literal* l {e.literal};
        const auto& ls {prog_.literals()};
        if (l == nullptr || l->id < 1 || static_cast<size_t>(l->id) > ls.size() ||
            &ls[static_cast<size_t>(l->id) - 1U] != l)
        {
            err(e.loc, "a string literal that is not in the program (record 0075 item 8)");
            return;
        }
        if (!e.type.is_ptr() || e.type.pointee == nullptr || *e.type.pointee != l->element)
        {
            err(e.loc, "the address of a string literal has the wrong type (a pointer to the literal's element)");
        }
        if (e.a != nullptr || e.b != nullptr || e.c != nullptr || !e.args.empty())
        {
            err(e.loc, "a string literal node with operands (record 0075 item 8)");
        }
        const bool code {ctx == Ctx::Body || ctx == Ctx::LoopCond || ctx == Ctx::Assert};
        if (!code || fn_ == nullptr || fn_->pure || fn_->predicate || fn_->lemma || cur_forall_ != nullptr)
        {
            err(e.loc,
                "a string literal outside the code of an ordinary function (in a contract, a loop clause, a `check`, ghost code, a quantifier, a `pure` function, a predicate or a lemma: record 0075 item 9, M8)");
        }
    }

    // ---- Record 0075 item 11 (b) (M4.6 Part C2) and record 0078 item 4: the read-only blocks, K1 to K13 (design part-c2-vir.md section 1.2) ----
    // K1 is a rule over each read-only global; K2 to K9 and K12 are one positive walk of every expression of the program (`ro_walk`): the address of a read-only block stands only where K2 lists it,
    // every other node over it is refused with the rule's text.  A block is an ARRAY (a read `K[e]`, a call argument or a string argument's root, a pointer local's value), a SCALAR, one cell
    // named by the bare `GlobalAddr` (a read through it, a call argument, a pointer local's value, a null test in code), or (record 0078 item 5) a STRUCTURE.  What a use names inside a block (record 0078
    // items 5 and 7) is a PLACE, `ro_place`: the block's address, a member of a structure place, or an element of an array place (the block itself, an array member, a row).  Where a place may stand is
    // decided by what it points to: a scalar is read, any place is a call argument or a pointer local's value, and a null test and the source of a whole-array copy are members only.

    enum class RoAllow
    {
        No,   // no position
        Read, // the operand of a Deref: a place of a bool, an integer or a data pointer (a structure or a row is never read whole), or a scalar's bare `GlobalAddr(K)`
        Arg, // a call argument, a pointer local's initial or assigned value: any place but the bare `GlobalAddr` of an array block
        Root, // the root of a string argument: the bare `GlobalAddr(K)` of a one-dimensional array of characters only
        NullCmp, // an operand of `==` or `!=` whose other is the null constant, outside a `requires` and an `ensures`: a scalar's or a structure's bare `GlobalAddr(K)`, or `M(K)`
        CopySrc // the source of a whole-array copy (`Stmt::ArrayCopy`): a member place of a one-dimensional array of scalars
    };

    struct RoCx
    {
        const Function* f {nullptr};
        bool old {false};       // under `Old` (K7)
        bool quant {false};     // inside a quantifier (K7)
        bool apply_arg {false}; // an argument of an `Apply` (K7)
        bool contract {false};  // a `requires` or an `ensures` (K8, K9)
        bool decreases {false}; // a function's `decreases` (K7)
    };

    static const Expr* ro_peel(const Expr* x)
    {
        while (x != nullptr && x->kind == Expr::Kind::ReportAt)
        {
            x = x->a;
        }
        return x;
    }

    static bool ro_global(const Expr* x)
    {
        x = ro_peel(x);
        return x != nullptr && x->kind == Expr::Kind::GlobalAddr && x->global != nullptr && x->global->read_only;
    }

    // a read-only block that is an array (record 0075 item 11), and one that is a single cell, a bool, an integer or a pointer to a function (record 0078 item 4); `x`: the block's address
    static bool ro_array(const Expr* x)
    {
        return ro_global(x) && ro_peel(x)->global->type.is_array();
    }
    static bool ro_scalar(const Expr* x)
    {
        return ro_global(x) && (ro_peel(x)->global->type.is_bool() || ro_peel(x)->global->type.is_int());
    }
    static bool ro_struct(const Expr* x)
    {
        return ro_global(x) && ro_peel(x)->global->type.is_struct();
    }
    // whether `x` is the address of a read-only block that is a one-dimensional array of characters: the one block a string argument's root names
    static bool ro_character_array(const Expr* x)
    {
        if (!ro_array(x))
        {
            return false;
        }
        const Type* e {ro_peel(x)->global->type.element};
        return e != nullptr && e->is_int() && e->int_type != nullptr && !e->int_type->is_enum && !e->int_type->is_fn &&
               e->int_type->bits == 8;
    }

    // whether `x` is the constant index 0
    static bool ro_zero(const Expr* x)
    {
        x = ro_peel(x);
        return x != nullptr && x->kind == Expr::Kind::Const && x->value == "0";
    }

    // The PLACE `x` of a read-only block (record 0078 items 5 and 7): the block's address; a member of a structure place (`MemberAddr`); an element of an array place, `ElemAddr(A, e)` in its
    // Subscript or Add form where `A` points to an array (the block itself, an array member, a row); or the decay then the index, `ElemAddr(ElemAddr(A, 0), e)`, both by subscript.  The block's
    // `GlobalAddr` when `x` is one, with the index expressions in `indexes`; null for everything else.  No load stands in a place.
    static const Expr* ro_place(const Expr* x, std::vector<const Expr*>& indexes)
    {
        x = ro_peel(x);
        if (x == nullptr)
        {
            return nullptr;
        }
        if (x->kind == Expr::Kind::GlobalAddr)
        {
            return ro_global(x) ? x : nullptr;
        }
        if (x->kind != Expr::Kind::MemberAddr && x->kind != Expr::Kind::ElemAddr)
        {
            return nullptr;
        }
        const Expr* base {ro_peel(x->a)};
        if (base == nullptr || !base->type.is_ptr() || base->type.pointee == nullptr)
        {
            return nullptr;
        }
        if (x->kind == Expr::Kind::MemberAddr)
        {
            return base->type.pointee->is_struct() ? ro_place(base, indexes) : nullptr;
        }
        if (x->elem_form != ElemForm::Subscript && x->elem_form != ElemForm::Add)
        {
            return nullptr;
        }
        if (base->type.pointee->is_array())
        {
            indexes.push_back(x->b);
            return ro_place(base, indexes);
        }
        // the decay then the index: `base` is element 0 of an array place
        if (x->elem_form != ElemForm::Subscript || base->kind != Expr::Kind::ElemAddr ||
            base->elem_form != ElemForm::Subscript || !ro_zero(base->b))
        {
            return nullptr;
        }
        const Expr* array {ro_peel(base->a)};
        if (array == nullptr || !array->type.is_ptr() || array->type.pointee == nullptr ||
            !array->type.pointee->is_array())
        {
            return nullptr;
        }
        indexes.push_back(x->b);
        return ro_place(array, indexes);
    }

    // `M(K)` (record 0078 item 5): the block's address under one or more `MemberAddr` and nothing else but `ReportAt`, when `x` is that and `K` is a structure; null otherwise
    static const Expr* ro_member_of(const Expr* x)
    {
        x = ro_peel(x);
        if (x == nullptr || x->kind != Expr::Kind::MemberAddr)
        {
            return nullptr;
        }
        do
        {
            x = ro_peel(x->a);
        } while (x != nullptr && x->kind == Expr::Kind::MemberAddr);
        return ro_struct(x) ? x : nullptr;
    }

    // whether the place `x`, a `MemberAddr` or an `ElemAddr` of a block, may stand in the position `allow`: what it points to decides
    static bool ro_place_ok(const Expr* x, RoAllow allow)
    {
        x = ro_peel(x);
        if (x == nullptr || !x->type.is_ptr() || x->type.pointee == nullptr)
        {
            return false;
        }
        const Type& to {*x->type.pointee};
        if (allow == RoAllow::Read)
        {
            return to.is_bool() || to.is_int() || to.is_ptr();
        }
        if (allow == RoAllow::NullCmp)
        {
            // a member of a structure block; never an element's address
            return ro_member_of(x) != nullptr;
        }
        if (allow == RoAllow::CopySrc)
        {
            return x->kind == Expr::Kind::MemberAddr && to.is_array() && to.element != nullptr &&
                   (to.element->is_bool() || to.element->is_int() || to.element->is_ptr());
        }
        return allow == RoAllow::Arg;
    }

    // whether the bare `GlobalAddr(K)` may stand in the position `allow`
    static bool ro_bare_ok(const Expr* x, RoAllow allow)
    {
        if (ro_array(x))
        {
            return allow == RoAllow::Root && ro_character_array(x);
        }
        if (ro_struct(x))
        {
            return allow == RoAllow::Arg || allow == RoAllow::NullCmp;
        }
        return ro_scalar(x) && (allow == RoAllow::Read || allow == RoAllow::Arg || allow == RoAllow::NullCmp);
    }

    // K2's text: an array's positions, a structure's, and (every other block) the positions of a scalar
    static std::string ro_position_text(const Expr* x)
    {
        if (ro_struct(x))
        {
            return "the address of a read-only block outside a read of a member or an element, a call argument, a pointer local's value, a null test or a copy of an array member (record 0078 item 5: M8)";
        }
        return ro_array(x)
                   ? "the address of a read-only block outside a read, a call argument or a pointer local's value (record 0075 item 11: M8)"
                   : "the address of a read-only block outside a read, a call argument, a pointer local's value or a null test (record 0078 item 4: M8)";
    }

    // the node a place or an address is rooted at, peeling `ReportAt`, `ElemAddr` and `MemberAddr`, when it is a read-only block's address; null otherwise
    static const Expr* ro_root(const Expr* x)
    {
        for (;;)
        {
            x = ro_peel(x);
            if (x == nullptr)
            {
                return nullptr;
            }
            if (x->kind == Expr::Kind::ElemAddr || x->kind == Expr::Kind::MemberAddr)
            {
                x = x->a;
                continue;
            }
            return ro_global(x) ? x : nullptr;
        }
    }

    // K1: what a read-only block is
    void ro_k1(const Global& g)
    {
        if (!g.read_only)
        {
            return;
        }
        const std::string name {"the read-only block '" + g.c_name + "'"};
        if (g.type.is_struct())
        {
            ro_k1_struct(g, name);
            return;
        }
        if (!g.type.is_array())
        {
            ro_k1_scalar(g, name);
            return;
        }
        auto bad = [&](const std::string& why)
        {
            err(g.loc,
                name + " is " + why +
                    ": a read-only block that is not a one-dimensional array of scalars, rows or structures with known values (record 0075 item 11, record 0078 item 7)");
        };
        if (g.type.element == nullptr || g.type.count < 1U)
        {
            bad("not an array with at least one element");
            return;
        }
        // the element's TYPE first: an array of zeros lists no element, so the values below would not see it
        const Type& el {*g.type.element};
        if (const std::string why {ro_element_type_problem(el)}; !why.empty())
        {
            bad(why);
            return;
        }
        if (g.elems.size() > static_cast<size_t>(g.type.count))
        {
            bad("an array with more listed values than elements");
            return;
        }
        if (g.rest != ArrayRest::Zero || !g.leaves.empty() || g.init != nullptr || g.target != nullptr || g.owning ||
            g.ref_to_uninit)
        {
            bad("an array whose rest is not zero, or that carries a scalar's or a member's initial value, a target or an ownership marker");
            return;
        }
        for (size_t i {0U}; i < g.elems.size(); ++i)
        {
            // a leaf's `init` is the literal of the leaf's own value (every array global's, mutable or not: the prologue checks it, decision 0041 item 5); the value rows read `value`
            const std::string why {ro_element_problem(el, g.elems[i])};
            if (!why.empty())
            {
                bad("an array whose element " + std::to_string(i) + " " + why);
                return;
            }
        }
    }

    // ---- what a read-only block holds (record 0078 items 5 and 7).  A CELL is a bool, an integer (an enumeration and a pointer to a function included) or a data pointer; a ROW is a one-dimensional
    // array of cells; an ELEMENT STRUCTURE has cells and one-dimensional arrays of cells without pointers to functions.  The `_type_problem` functions say what is wrong with a type, the others what is
    // wrong with the initial value of a type that passed; empty: nothing.

    static bool ro_cell_type(const Type& t)
    {
        return t.is_bool() || (t.is_int() && t.int_type != nullptr) || t.is_ptr();
    }

    // the element of a read-only array: a cell, a row or a structure
    std::string ro_element_type_problem(const Type& el) const
    {
        if (el.is_array())
        {
            if (el.element != nullptr && el.element->is_array())
            {
                return "an array of three or more dimensions (record 0078 item 7: M8)";
            }
            return el.element != nullptr && el.count >= 1U && ro_cell_type(*el.element)
                       ? std::string {}
                       : "an array of rows whose cells are not scalars";
        }
        if (el.is_struct())
        {
            const std::string why {ro_element_struct_problem(el)};
            return why.empty() ? why : "an array of structures " + why;
        }
        return ro_cell_type(el) ? std::string {} : "an array whose element is not a scalar, a row or a structure";
    }

    // an element structure (of a read-only array, or of an array member of a read-only structure); the text continues "an array of structures "
    std::string ro_element_struct_problem(const Type& t) const
    {
        if (t.struct_type == nullptr || structs_.count(t.struct_type) == 0U)
        {
            return "that are not in the program";
        }
        const std::vector<StructLeaf> leaves {struct_object_leaves(*t.struct_type)};
        if (leaves.empty())
        {
            return "without a member";
        }
        for (const StructLeaf& m : leaves)
        {
            const std::string member {"whose member '" + m.text + "' "};
            if (m.owning || m.ref_to_uninit)
            {
                return member + "carries `owning` or `ref_to_uninit`";
            }
            if (!m.array)
            {
                if (!ro_cell_type(m.type))
                {
                    return member + "has the type " + m.type.str();
                }
                continue;
            }
            const Type& e {m.element};
            if (e.is_array())
            {
                return member + "is a matrix inside an element structure (record 0078 item 7: M8)";
            }
            if (e.is_struct())
            {
                return member + "is an array of structures inside an element structure (record 0078 item 7: M8)";
            }
            if (fn_int(e))
            {
                return member + "is an array of pointers to functions";
            }
            if (!ro_cell_type(e) || m.aggregate_element)
            {
                return member + "is an array of an element type that is not a scalar";
            }
        }
        return {};
    }

    // an array member of a read-only structure that is no element: cells (no pointer to a function: record 0078 item 5), a matrix, or an array of element structures; the text continues "a structure
    // whose member 'm' "
    std::string ro_member_array_type_problem(const StructLeaf& m) const
    {
        const Type& el {m.element};
        if (el.is_array())
        {
            if (el.element != nullptr && el.element->is_array())
            {
                return "is an array of three or more dimensions (record 0078 item 7: M8)";
            }
            if (el.element == nullptr || el.count < 1U || !ro_cell_type(*el.element))
            {
                return "is a matrix whose cells are not scalars";
            }
            return fn_int(*el.element) ? "is an array of pointers to functions" : std::string {};
        }
        if (el.is_struct())
        {
            const std::string why {ro_element_struct_problem(el)};
            return why.empty() ? why : "is an array of structures " + why;
        }
        if (fn_int(el))
        {
            return "is an array of pointers to functions";
        }
        return ro_cell_type(el) && !m.aggregate_element ? std::string {}
                                                        : "is an array of an element type that is not a scalar";
    }

    enum class RoValue
    {
        Good,
        Unknown,
        OutOfRange,
        NoPointer
    };

    // the initial value of one cell of the type `t`: KNOWN, in range (a pointer to a function has none), a data pointer null or a global's address (K12 refuses one of a read-only block)
    static RoValue ro_cell_value(const Type& t, const GlobalLeaf& l)
    {
        if (l.kind == GlobalInit::Unknown || !l.elems.empty() || !l.leaves.empty() || l.rest != ArrayRest::Zero)
        {
            return RoValue::Unknown;
        }
        if (t.is_ptr())
        {
            const bool null {l.kind == GlobalInit::Null && l.target == nullptr};
            const bool address {l.kind == GlobalInit::Addr && l.target != nullptr};
            return (null || address) && l.init == nullptr ? RoValue::Good : RoValue::NoPointer;
        }
        if (l.kind != GlobalInit::Value || l.target != nullptr)
        {
            return RoValue::Unknown;
        }
        return dec::valid(l.value) && (fn_int(t) || front_end_value_fits(l.value, t)) ? RoValue::Good
                                                                                      : RoValue::OutOfRange;
    }

    // the element `l` of an array whose element type `el` passed; the text continues "an array whose element i "
    std::string ro_element_problem(const Type& el, const GlobalLeaf& l) const
    {
        if (el.is_array())
        {
            return ro_row_problem(el, l);
        }
        if (el.is_struct())
        {
            return ro_element_value_problem(el, l);
        }
        switch (ro_cell_value(el, l))
        {
            case RoValue::Good:
                return {};
            case RoValue::OutOfRange:
                return "has the value '" + l.value + "', outside the element type";
            case RoValue::NoPointer:
                return "is a pointer that is neither null nor the address of a global";
            case RoValue::Unknown:
                break;
        }
        return "has no known value";
    }

    // a row of the type `row`: no value of its own, the listed prefix of its cells known, the rest zero
    static std::string ro_row_problem(const Type& row, const GlobalLeaf& l)
    {
        if (l.kind != GlobalInit::Value || l.init != nullptr || l.target != nullptr || !l.leaves.empty() ||
            l.rest != ArrayRest::Zero)
        {
            return "has no known value";
        }
        if (l.elems.size() > static_cast<size_t>(row.count))
        {
            return "lists more values than it has cells";
        }
        for (size_t j {0U}; j < l.elems.size(); ++j)
        {
            const std::string cell {"has a cell " + std::to_string(j) + " "};
            switch (ro_cell_value(*row.element, l.elems[j]))
            {
                case RoValue::Good:
                    break;
                case RoValue::OutOfRange:
                    return cell + "with the value '" + l.elems[j].value + "', outside the element type";
                case RoValue::NoPointer:
                    return cell + "with a pointer that is neither null nor the address of a global";
                case RoValue::Unknown:
                    return cell + "without a known value";
            }
        }
        return {};
    }

    // one element structure's initial values: one entry per leaf of the structure, in struct_object_leaves order
    std::string ro_element_value_problem(const Type& t, const GlobalLeaf& l) const
    {
        if (l.kind != GlobalInit::Value || l.init != nullptr || l.target != nullptr || !l.elems.empty() ||
            l.rest != ArrayRest::Zero)
        {
            return "has no known value";
        }
        const std::vector<StructLeaf> leaves {struct_object_leaves(*t.struct_type)};
        if (l.leaves.size() != leaves.size())
        {
            return "has not exactly one initial value for each member";
        }
        for (size_t k {0U}; k < leaves.size(); ++k)
        {
            const std::string why {ro_leaf_problem(leaves[k], l.leaves[k])};
            if (!why.empty())
            {
                return "has a member '" + leaves[k].text + "' which " + why;
            }
        }
        return {};
    }

    // the initial value of the leaf `m` of a structure whose type passed
    std::string ro_leaf_problem(const StructLeaf& m, const GlobalLeaf& l) const
    {
        if (l.kind == GlobalInit::Unknown || l.rest != ArrayRest::Zero)
        {
            return "has no known value";
        }
        if (!l.leaves.empty())
        {
            return "carries the initial values of a structure element's members";
        }
        if (m.array)
        {
            return ro_array_member_problem(m, l);
        }
        if (!l.elems.empty())
        {
            return "carries array initial values";
        }
        switch (ro_cell_value(m.type, l))
        {
            case RoValue::Good:
                return {};
            case RoValue::OutOfRange:
                return "has the value '" + l.value + "', outside its type";
            case RoValue::NoPointer:
                return "is a pointer that is neither null nor the address of a global";
            case RoValue::Unknown:
                break;
        }
        return "has no known value";
    }

    // K1 of a scalar (record 0078 item 4): one cell, a bool, an integer (an enumeration included) or a pointer to a function, with a KNOWN value.  `init` and its value are `global_value`'s and
    // `FnRules::fn_initial`'s to check (a null `init` only beside the value 0).  A data pointer is no such block (record 0078 item 11).
    void ro_k1_scalar(const Global& g, const std::string& name)
    {
        auto bad = [&](const std::string& why)
        {
            err(g.loc,
                name + " is " + why +
                    ": a read-only block that is not a bool, an integer or a pointer to a function with a known value (record 0078 item 4)");
        };
        if (!(g.type.is_bool() || (g.type.is_int() && g.type.int_type != nullptr)))
        {
            bad("of the type " + g.type.str());
            return;
        }
        if (g.init_kind != GlobalInit::Value)
        {
            bad("a scalar without a known value");
            return;
        }
        if (g.target != nullptr || !g.leaves.empty() || !g.elems.empty() || g.rest != ArrayRest::Zero || g.owning ||
            g.ref_to_uninit)
        {
            bad("a scalar that carries a target, a member's or an element's initial value or an ownership marker");
            return;
        }
        if (!dec::valid(g.value) || (!fn_int(g.type) && !front_end_value_fits(g.value, g.type)))
        {
            bad("a scalar with the value '" + g.value + "', outside its type");
        }
    }

    // K1 of a structure (record 0078 item 5): one GlobalLeaf per leaf of struct_object_leaves (nested structures flattened, an array member one leaf), every value KNOWN.  A leaf is a bool, an
    // integer (an enumeration included), a pointer to a function, a data pointer (null or a global's address: K12 refuses one of a read-only block), or an array member of integers or characters.
    // What the values and the initializers as written are is `global`'s, `global_value`'s and `FnRules::fn_initial`'s to check.
    void ro_k1_struct(const Global& g, const std::string& name)
    {
        auto bad = [&](const std::string& why)
        {
            err(g.loc,
                name + " is " + why +
                    ": a read-only block that is not a structure of accepted members with known values (record 0078 item 5)");
        };
        if (g.type.struct_type == nullptr || structs_.count(g.type.struct_type) == 0U)
        {
            bad("a structure that is not in the program");
            return;
        }
        if (g.init_kind != GlobalInit::Value || g.value != "0" || g.init != nullptr || g.target != nullptr ||
            !g.elems.empty() || g.rest != ArrayRest::Zero || g.owning || g.ref_to_uninit)
        {
            bad("a structure that carries a scalar's or an element's initial value, a target or an ownership marker");
            return;
        }
        const std::vector<StructLeaf> leaves {struct_object_leaves(*g.type.struct_type)};
        if (leaves.empty() || g.leaves.size() != leaves.size())
        {
            bad("a structure without a member, or without exactly one initial value for each");
            return;
        }
        for (size_t k {0U}; k < leaves.size(); ++k)
        {
            const StructLeaf& m {leaves[k]};
            const GlobalLeaf& l {g.leaves[k]};
            const std::string member {"a structure whose member '" + m.text + "' "};
            if (m.owning || m.ref_to_uninit)
            {
                bad(member + "carries `owning` or `ref_to_uninit`");
                return;
            }
            // the member's TYPE first: an array member of zeros lists no element
            if (m.array)
            {
                if (const std::string why {ro_member_array_type_problem(m)}; !why.empty())
                {
                    bad(member + why);
                    return;
                }
            }
            else if (!ro_cell_type(m.type))
            {
                bad(member + "has the type " + m.type.str());
                return;
            }
            if (const std::string why {ro_leaf_problem(m, l)}; !why.empty())
            {
                bad(member + why);
                return;
            }
        }
    }

    // what is wrong with the initial values of the array member `m`, whose type passed: the listed prefix known and the rest zero
    std::string ro_array_member_problem(const StructLeaf& m, const GlobalLeaf& l) const
    {
        const Type& el {m.element};
        if (l.kind != GlobalInit::Value || l.init != nullptr || l.target != nullptr)
        {
            return "carries a scalar's initial value or a target beside its elements'";
        }
        if (l.elems.size() > static_cast<size_t>(m.count))
        {
            return "lists more values than it has elements";
        }
        for (size_t i {0U}; i < l.elems.size(); ++i)
        {
            const GlobalLeaf& x {l.elems[i]};
            const std::string element {"has an element " + std::to_string(i) + " "};
            if (el.is_array() || el.is_struct())
            {
                const std::string why {ro_element_problem(el, x)};
                if (!why.empty())
                {
                    return element + "which " + why;
                }
                continue;
            }
            switch (ro_cell_value(el, x))
            {
                case RoValue::Good:
                    break;
                case RoValue::OutOfRange:
                    return element + "with the value '" + x.value + "', outside the element type";
                case RoValue::NoPointer:
                    return element + "with a pointer that is neither null nor the address of a global";
                case RoValue::Unknown:
                    return element + "without a known value";
            }
        }
        return {};
    }

    // Report a use of a read-only block's address that its function or its clause cannot hold (K6 to K9, K7): false when reported
    bool ro_use_ok(const Expr& e, const RoCx& cx)
    {
        const Function* f {cx.f};
        if (f != nullptr && (f->pure || f->predicate || f->lemma))
        {
            err(e.loc,
                "'" + f->c_name +
                    "', a `pure` function, a predicate or a lemma, names a read-only block (record 0075 item 9: M8)");
            return false;
        }
        if (f != nullptr && cx.contract && f->body == nullptr)
        {
            err(e.loc, "the contract of '" + f->c_name +
                           "', which has no body, names a read-only block (record 0075 item 9: M8)");
            return false;
        }
        if (f != nullptr && cx.contract && f == prog_.entry())
        {
            err(e.loc, "the contract of '" + f->c_name +
                           "', the entry function, names a read-only block (record 0075 item 9: M8)");
            return false;
        }
        if (cx.decreases || cx.old || cx.quant || cx.apply_arg)
        {
            err(e.loc,
                "a read-only block under `old`, in a quantifier, as the argument of a `pure` application or in a `decreases` (record 0075 item 11: M8)");
            return false;
        }
        return true;
    }

    // whether the callee's contract holds an owning atom of the kind K5 lists over its parameter `j`
    static bool ro_owns_param(const Expr* x, int j)
    {
        if (x == nullptr)
        {
            return false;
        }
        if (x->kind == Expr::Kind::Atom &&
            (x->atom == AtomKind::Owns || x->atom == AtomKind::OwnsRange || x->atom == AtomKind::OwnsBlock))
        {
            // the atom's subject, through member and element addresses down to the formal (`owns(*p)`, `owns(p->x)`); a load stops it (`owns(*p->next)` is another object)
            const Expr* a {ro_peel(x->a)};
            while (a != nullptr && (a->kind == Expr::Kind::MemberAddr || a->kind == Expr::Kind::ElemAddr))
            {
                a = ro_peel(a->a);
            }
            if (a != nullptr && a->kind == Expr::Kind::Formal && a->index == j)
            {
                return true;
            }
        }
        for (const Expr* c : {x->a, x->b, x->c})
        {
            if (ro_owns_param(c, j))
            {
                return true;
            }
        }
        for (const Expr* c : x->args)
        {
            if (ro_owns_param(c, j))
            {
                return true;
            }
        }
        return false;
    }

    void ro_walk(const Expr* e, RoAllow allow, RoCx cx)
    {
        if (e == nullptr)
        {
            return;
        }
        switch (e->kind)
        {
            case Expr::Kind::ReportAt:
                ro_walk(e->a, allow, cx);
                return;
            case Expr::Kind::GlobalAddr:
                if (ro_global(e) && ro_use_ok(*e, cx) && !ro_bare_ok(e, allow))
                {
                    err(e->loc, ro_position_text(e));
                }
                return;
            case Expr::Kind::ElemAddr:
            case Expr::Kind::MemberAddr:
            {
                std::vector<const Expr*> indexes;
                if (const Expr* block {ro_place(e, indexes)}; block != nullptr)
                {
                    if (ro_use_ok(*e, cx) && !ro_place_ok(e, allow))
                    {
                        err(e->loc, ro_position_text(block));
                    }
                    for (const Expr* x : indexes)
                    {
                        ro_walk(x, RoAllow::No, cx);
                    }
                    return;
                }
                // no place of a block: whatever address of one stands below is in no position (the walk below)
                break;
            }
            case Expr::Kind::Deref:
                ro_walk(e->a, RoAllow::Read, cx);
                return;
            case Expr::Kind::Binary:
            {
                // record 0078 item 11 (b): the designation `gp == K` or `!=`, in code and in contracts, between a pointer global and its own block's address (where `ro_use_ok` lets a block be named)
                if (ro_designation(*e) != nullptr)
                {
                    ro_use_ok(*e, cx);
                    return;
                }
                // the null test (record 0078 item 4): `==` or `!=` with the null constant, in code; every other binary operand is no position
                const Expr* l {ro_peel(e->a)};
                const Expr* r {ro_peel(e->b)};
                const bool test {!cx.contract && (e->bop == BinaryOp::Eq || e->bop == BinaryOp::Ne) && l != nullptr &&
                                 r != nullptr};
                ro_walk(e->a, test && r->kind == Expr::Kind::Null ? RoAllow::NullCmp : RoAllow::No, cx);
                ro_walk(e->b, test && l->kind == Expr::Kind::Null ? RoAllow::NullCmp : RoAllow::No, cx);
                return;
            }
            case Expr::Kind::Old:
                cx.old = true;
                ro_walk(e->a, RoAllow::No, cx);
                return;
            case Expr::Kind::Forall:
                cx.quant = true;
                for (const Expr* x : {e->a, e->b, e->c})
                {
                    ro_walk(x, RoAllow::No, cx);
                }
                for (const Expr* x : e->args)
                {
                    ro_walk(x, RoAllow::No, cx);
                }
                return;
            case Expr::Kind::Apply:
            {
                RoCx inner {cx};
                inner.apply_arg = true;
                for (const Expr* x : {e->a, e->b, e->c})
                {
                    ro_walk(x, RoAllow::No, inner);
                }
                for (const Expr* x : e->args)
                {
                    ro_walk(x, RoAllow::No, inner);
                }
                return;
            }
            case Expr::Kind::Atom:
                if (ro_root(e->a) != nullptr)
                {
                    err(e->loc,
                        "a permission atom on a read-only block, which a function holds implicitly (record 0075 item 9)");
                }
                else
                {
                    ro_walk(e->a, RoAllow::No, cx);
                }
                ro_walk(e->b, RoAllow::No, cx);
                ro_walk(e->c, RoAllow::No, cx);
                return;
            case Expr::Kind::StoreE:
                if (ro_root(e->c) != nullptr)
                {
                    err(e->loc, "a write to a read-only block (record 0075 item 11)");
                }
                else
                {
                    ro_walk(e->c, RoAllow::No, cx);
                }
                ro_walk(e->a, RoAllow::No, cx);
                ro_walk(e->b, RoAllow::No, cx);
                return;
            case Expr::Kind::Call:
            {
                for (size_t k {0U}; k < e->args.size(); ++k)
                {
                    ro_walk(e->args[k], RoAllow::Arg, cx);
                    if (e->callee != nullptr && ro_root(e->args[k]) != nullptr)
                    {
                        const Function& g {*e->callee};
                        bool owned {false};
                        for (const Clause& c : g.requires_)
                        {
                            owned = owned || ro_owns_param(c.expr, static_cast<int>(k));
                        }
                        for (const Clause& c : g.ensures_)
                        {
                            owned = owned || ro_owns_param(c.expr, static_cast<int>(k));
                        }
                        if (owned)
                        {
                            err(e->loc, "a read-only block passed to '" + g.c_name +
                                            "', which owns what it is passed (record 0075 item 11)");
                        }
                    }
                }
                for (const StrArg& sa : e->str_args)
                {
                    ro_walk(sa.root, RoAllow::Root, cx);
                }
                for (const Expr* x : {e->a, e->b, e->c})
                {
                    ro_walk(x, RoAllow::No, cx);
                }
                return;
            }
            default:
                break;
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            ro_walk(x, RoAllow::No, cx);
        }
        for (const Expr* x : e->args)
        {
            ro_walk(x, RoAllow::No, cx);
        }
        for (const StrArg& sa : e->str_args)
        {
            ro_walk(sa.root, RoAllow::No, cx);
        }
    }

    void ro_clauses(const std::vector<Clause>& cs, const RoCx& cx)
    {
        for (const Clause& c : cs)
        {
            ro_walk(c.expr, RoAllow::No, cx);
        }
    }

    void ro_stmt(const Stmt* s, const RoCx& cx)
    {
        if (s == nullptr)
        {
            return;
        }
        switch (s->kind)
        {
            case Stmt::Kind::Decl:
            case Stmt::Kind::Assign:
                // K2 (c): the value of a pointer local that is not a cell
                ro_walk(s->expr,
                        s->var != nullptr && s->var->type.is_ptr() && !s->var->address_taken && !s->var->ghost
                            ? RoAllow::Arg
                            : RoAllow::No,
                        cx);
                break;
            case Stmt::Kind::Store:
            case Stmt::Kind::ArrayZero:
            case Stmt::Kind::ArrayCopy:
                if (ro_root(s->addr) != nullptr)
                {
                    err(s->loc, "a write to a read-only block (record 0075 item 11)");
                }
                else
                {
                    ro_walk(s->addr, RoAllow::No, cx);
                }
                // record 0078 item 5: an array member of a read-only structure as the source of a whole-array copy
                ro_walk(s->expr, s->kind == Stmt::Kind::ArrayCopy ? RoAllow::CopySrc : RoAllow::No, cx);
                break;
            default:
                ro_walk(s->expr, RoAllow::No, cx);
                ro_walk(s->addr, RoAllow::No, cx);
                break;
        }
        ro_clauses(s->invariants, cx);
        ro_clauses(s->measure, cx);
        for (const Expr* c : keeps_conditions(*s))
        {
            ro_walk(c, RoAllow::No, cx);
        }
        ro_stmt(s->then_body, cx);
        ro_stmt(s->else_body, cx);
        ro_stmt(s->body, cx);
        ro_stmt(s->step, cx);
        for (const Stmt* c : s->stmts)
        {
            ro_stmt(c, cx);
        }
    }

    // Record 0078 item 11 (b): the one global whose initial value may be a read-only block's address: a mutable pointer GLOBAL (no `static` local, no ownership marker) to the block's own type, or, of an
    // array block, to its element (the decay): `&K` of an array, a pointer to an array, is no such form
    static bool ro_pointer_object(const Global& g)
    {
        if (g.read_only || g.owner != nullptr || !g.type.is_ptr() || g.type.pointee == nullptr ||
            g.init_kind != GlobalInit::Addr || g.owning || g.ref_to_uninit || g.target == nullptr)
        {
            return false;
        }
        const Type& k {g.target->type};
        return !g.type.pointee->is_array() &&
               (k.is_array() ? k.element != nullptr && *g.type.pointee == *k.element : *g.type.pointee == k);
    }

    // The pointer global `gp` whose initial value is a read-only block, read by `x` (`Deref(GlobalAddr(gp))`), else null
    static const Global* ro_pointer_read(const Expr* x)
    {
        const Expr* d {ro_peel(x)};
        if (d == nullptr || d->kind != Expr::Kind::Deref)
        {
            return nullptr;
        }
        const Expr* at {ro_peel(d->a)};
        if (at == nullptr || at->kind != Expr::Kind::GlobalAddr || at->global == nullptr ||
            !ro_pointer_object(*at->global) || !at->global->target->read_only)
        {
            return nullptr;
        }
        return at->global;
    }

    // Whether `x` is the address of the whole block `k` as the designation `gp == K` writes it: `&K` of a scalar or a structure, `&K[0]` (the decay) of an array
    static bool ro_whole_address(const Expr* x, const Global& k)
    {
        const Expr* a {ro_peel(x)};
        if (a == nullptr)
        {
            return false;
        }
        if (!k.type.is_array())
        {
            return a->kind == Expr::Kind::GlobalAddr && a->global == &k;
        }
        if (a->kind != Expr::Kind::ElemAddr || a->elem_form != ElemForm::Subscript)
        {
            return false;
        }
        const Expr* base {ro_peel(a->a)};
        const Expr* index {ro_peel(a->b)};
        return base != nullptr && base->kind == Expr::Kind::GlobalAddr && base->global == &k && index != nullptr &&
               index->kind == Expr::Kind::Const && index->value == "0";
    }

    // The address side of the designation `gp == K` (or `!=`, either way round) that `e` is: a pointer global with a read-only target beside the address of that whole block; else null
    static const Expr* ro_designation(const Expr& e)
    {
        if (e.kind != Expr::Kind::Binary || (e.bop != BinaryOp::Eq && e.bop != BinaryOp::Ne))
        {
            return nullptr;
        }
        for (const bool left : {true, false})
        {
            const Expr* pointer {left ? e.a : e.b};
            const Expr* address {left ? e.b : e.a};
            const Global* gp {ro_pointer_read(pointer)};
            if (gp != nullptr && ro_whole_address(address, *gp->target))
            {
                return ro_peel(address);
            }
        }
        return nullptr;
    }

    // K12: no global's initial address is a read-only block (but a pointer global's own, record 0078 item 11 (b))
    void ro_target(const Global& g, const GlobalLeaf& l)
    {
        if (l.target != nullptr && l.target->read_only)
        {
            err(l.loc.known() ? l.loc : g.loc, "'" + g.c_name +
                                                   "' is initialized with the address of the read-only block '" +
                                                   l.target->c_name + "' (record 0075 item 11: M8)");
        }
        for (const GlobalLeaf& x : l.elems)
        {
            ro_target(g, x);
        }
        for (const GlobalLeaf& x : l.leaves)
        {
            ro_target(g, x);
        }
    }

    // the initializers as written of a global's leaf, at every depth (a row's cells, an element structure's members)
    void ro_initializers(const GlobalLeaf& l, const RoCx& cx)
    {
        ro_walk(l.init, RoAllow::No, cx);
        for (const GlobalLeaf& x : l.elems)
        {
            ro_initializers(x, cx);
        }
        for (const GlobalLeaf& x : l.leaves)
        {
            ro_initializers(x, cx);
        }
    }

    void read_only_rules()
    {
        if (!prog_.has_read_only())
        {
            return;
        }
        for (const Global& g : prog_.globals())
        {
            ro_k1(g);
            if (g.target != nullptr && g.target->read_only && !ro_pointer_object(g))
            {
                err(g.loc, "'" + g.c_name + "' is initialized with the address of the read-only block '" +
                               g.target->c_name + "' (record 0075 item 11: M8)");
            }
            for (const GlobalLeaf& l : g.elems)
            {
                ro_target(g, l);
            }
            for (const GlobalLeaf& l : g.leaves)
            {
                ro_target(g, l);
            }
            RoCx cx;
            ro_walk(g.init, RoAllow::No, cx);
            for (const GlobalLeaf& l : g.elems)
            {
                ro_initializers(l, cx);
            }
            for (const GlobalLeaf& l : g.leaves)
            {
                ro_initializers(l, cx);
            }
        }
        for (const NamedConst& c : prog_.named_consts())
        {
            ro_walk(c.init, RoAllow::No, RoCx {});
        }
        for (const Function& f : prog_.functions())
        {
            RoCx cx;
            cx.f = &f;
            RoCx cc {cx};
            cc.contract = true;
            ro_clauses(f.requires_, cc);
            ro_clauses(f.ensures_, cc);
            RoCx cd {cx};
            cd.decreases = true;
            ro_clauses(f.decreases_, cd);
            ro_walk(f.pure_body, RoAllow::No, cx);
            for (const PredicateBody::ValueClause& v : f.pbody.clauses)
            {
                ro_walk(v.lhs, RoAllow::No, cx);
                ro_walk(v.rhs, RoAllow::No, cx);
            }
            for (const NamedConst& c : f.local_consts())
            {
                ro_walk(c.init, RoAllow::No, cx);
            }
            ro_stmt(f.body, cx);
        }
        // K6: a `pure` function, a predicate and a lemma hold no read-only block: none names one (the walk above) and none calls a function that holds one
        const std::map<const Function*, std::vector<int>> holders {read_only_holders(prog_)};
        for (const Function& f : prog_.functions())
        {
            if (f.body == nullptr || !(f.pure || f.predicate || f.lemma))
            {
                continue;
            }
            std::vector<const Function*> callees;
            calls_in_stmt(f.body, callees, false, true);
            for (const Function* c : callees)
            {
                if (holders.count(c) != 0U)
                {
                    err(f.loc, "'" + f.c_name + "', a `pure` function, a predicate or a lemma, calls '" + c->c_name +
                                   "', which names or reaches a read-only block (record 0075 item 9: M8)");
                }
            }
        }
    }

    // L4: a `pure` function, a predicate and a lemma hold no literal: none names one (L3) and none calls a function that holds one (the lemma's call is a statement of its body).  The entry holds all
    // the literals and is exempt (it is none of the three).
    void literal_holder_rules()
    {
        if (!prog_.has_literals())
        {
            return;
        }
        const std::map<const Function*, std::vector<int>> holders {literal_holders(prog_)};
        for (const Function& f : prog_.functions())
        {
            if (f.body == nullptr || !(f.pure || f.predicate || f.lemma))
            {
                continue;
            }
            std::vector<const Function*> callees;
            calls_in_stmt(f.body, callees, false, true);
            for (const Function* c : callees)
            {
                if (holders.count(c) != 0U)
                {
                    err(f.loc, "'" + f.c_name + "', a `pure` function, a predicate or a lemma, calls '" + c->c_name +
                                   "', which names or reaches a string literal (record 0075 item 9: M8)");
                }
            }
        }
    }

    // L5: the literal forms of a string argument (StrRoot::LiteralConst and LiteralBlock)
    void literal_str_arg(const Expr& e, const StrArg& a, const Type& pt)
    {
        const Expr& r {*a.root};
        const Literal* l {r.kind == Expr::Kind::LiteralAddr ? r.literal : nullptr};
        if (l == nullptr || prog_.literals().size() < static_cast<size_t>(l->id) || l->id < 1 ||
            &prog_.literals()[static_cast<size_t>(l->id) - 1U] != l)
        {
            err(e.loc, "a string argument whose root is not a string literal of this program (record 0075 item 6 (i))");
            return;
        }
        if (*pt.pointee != l->element)
        {
            err(e.loc,
                "a string argument that is a literal for a parameter that does not point to `char` (record 0075 item 6)");
            return;
        }
        // a node a macro made is wrapped in `ReportAt` (it keeps the macro's positions for its rows): peel that wrapper only, as Part B's string shape does
        auto peel = [](const Expr* x)
        {
            while (x != nullptr && x->kind == Expr::Kind::ReportAt)
            {
                x = x->a;
            }
            return x;
        };
        const Expr& arg {*peel(e.args[static_cast<size_t>(a.param)])};
        if (a.kind == StrRoot::LiteralBlock)
        {
            return; // any pointer of the callee's type; the lowering reads the literal's extent
        }
        if (&arg == &r)
        {
            return;
        }
        const bool shape {arg.kind == Expr::Kind::ElemAddr && peel(arg.a) == &r && peel(arg.b) != nullptr &&
                          peel(arg.b)->kind == Expr::Kind::Const &&
                          (arg.elem_form == ElemForm::Subscript || arg.elem_form == ElemForm::Add)};
        if (!shape)
        {
            err(e.loc,
                "a string argument that is neither the literal nor `literal + c` (a constant offset) for the literal's root (record 0075 item 6 (i))");
            return;
        }
        const std::string& v {peel(arg.b)->value};
        bool digits {!v.empty() && v.size() <= 9U};
        for (const char ch : v)
        {
            digits = digits && ch >= '0' && ch <= '9';
        }
        if (!digits || static_cast<size_t>(std::stoul(v)) > l->bytes.size())
        {
            err(e.loc,
                "a string argument at a constant offset past the literal's terminator, or not a non-negative constant (record 0075 item 6 (i))");
        }
    }

    // Rules S9 and S10: the string arguments of a call
    void string_call_rules(const Expr& e, const Function& f)
    {
        const std::vector<int> sp {string_params(f)};
        if (e.str_args.size() != sp.size())
        {
            err(e.loc, "a call of '" + f.c_name +
                           "' whose string arguments are not one per string parameter (record 0075 item 6)");
            return;
        }
        for (size_t i {0U}; i < sp.size(); ++i)
        {
            const StrArg& a {e.str_args[i]};
            if (a.param != sp[i] || static_cast<size_t>(a.param) >= e.args.size() ||
                e.args[static_cast<size_t>(a.param)] == nullptr || a.root == nullptr)
            {
                err(e.loc,
                    "a string argument of '" + f.c_name + "' out of order or without its root (record 0075 item 6)");
                continue;
            }
            const Type& pt {f.params[static_cast<size_t>(a.param)].type};
            if (!pt.is_ptr() || pt.pointee == nullptr || e.args[static_cast<size_t>(a.param)]->type != pt)
            {
                err(e.loc, "a string argument that is not a pointer of the parameter's type (record 0075 item 6)");
                continue;
            }
            const Expr& r {*a.root};
            switch (a.kind)
            {
                case StrRoot::OwnParam:
                {
                    if (r.kind != Expr::Kind::Formal || fn_ == nullptr || r.index < 0 ||
                        static_cast<size_t>(r.index) >= fn_->params.size() ||
                        string_atom_of(*fn_, r.index) == nullptr || assigned_params(*fn_).count(r.index) != 0U ||
                        fn_->param_var(r.index) == nullptr || fn_->param_var(r.index)->address_taken ||
                        fn_->params[static_cast<size_t>(r.index)].type != pt)
                    {
                        err(e.loc,
                            "a string argument whose root is not a string parameter of this function that it never assigns, of the callee's pointer type (record 0075 item 6 (ii))");
                    }
                    break;
                }
                case StrRoot::Array:
                {
                    const Type* elem {
                        r.kind == Expr::Kind::AddrOf && r.var != nullptr && r.var->type.is_array() ? r.var->type.element
                        : r.kind == Expr::Kind::GlobalAddr && r.global != nullptr && r.global->type.is_array()
                            ? r.global->type.element
                            : nullptr};
                    if (elem == nullptr || !elem->is_int() || elem->int_type == nullptr || elem->int_type->bits != 8 ||
                        elem->int_type->is_enum || *elem != *pt.pointee)
                    {
                        err(e.loc,
                            "a string argument whose root is not an array of the callee's character type (record 0075 item 6 (iii))");
                    }
                    break;
                }
                case StrRoot::RangeParam:
                {
                    bool found {false};
                    if (fn_ != nullptr)
                    {
                        for (const AtomSite& s : contract_atoms(*fn_))
                        {
                            if (s.atom == &r && !s.in_ensures && s.guards.empty() && is_range_atom(r.atom) &&
                                !r.string_atom && r.c == nullptr && r.a != nullptr && r.a->kind == Expr::Kind::Formal &&
                                r.a->type.is_ptr() && r.a->type.pointee != nullptr && *r.a->type.pointee == *pt.pointee)
                            {
                                found = true;
                            }
                        }
                    }
                    if (!found)
                    {
                        err(e.loc,
                            "a string argument whose root is not an unguarded range atom of this function's `requires` over the callee's character type (record 0075 item 6 (iii))");
                    }
                    break;
                }
                case StrRoot::LiteralConst:
                case StrRoot::LiteralBlock:
                    literal_str_arg(e, a, pt);
                    break;
                case StrRoot::HeapBlock:
                {
                    // record 0075 items 6 (iii) and 16: the root is the call of the counted view that made the block: a bodiless, trusted allocation view of the platform's allocator whose `ensures`
                    // holds a counted atom on the result, of a pointer to the callee's character type (never an enumeration, 8 bits)
                    bool view {false};
                    if (r.kind == Expr::Kind::Call && r.callee != nullptr && r.callee->body == nullptr &&
                        !r.callee->trusted_reason.empty() && r.callee->allocator == Allocator::Platform &&
                        r.callee->ret == pt)
                    {
                        for (const AtomSite& s : contract_block_atoms(*r.callee))
                        {
                            view = view || (s.in_ensures && s.atom->b != nullptr && s.atom->a != nullptr &&
                                            s.atom->a->kind == Expr::Kind::Result);
                        }
                    }
                    const Type* elem {pt.pointee};
                    if (!view || elem == nullptr || !elem->is_int() || elem->int_type == nullptr ||
                        elem->int_type->bits != 8 || elem->int_type->is_enum)
                    {
                        err(e.loc,
                            "a string argument whose root is not the call of a counted allocation view of the callee's character type (record 0075 items 6 (iii), 16)");
                    }
                    break;
                }
            }
        }
    }

    // ---- sequences (record 0074 items 1 to 3, 6 and 11; M4.5f3 Part A3) ----

    // A sequence type this checker accepts: the element is an integer type that is not an enumeration (bool is no integer type here)
    static bool seq_type_ok(const Type& t)
    {
        return t.is_seq() && t.element != nullptr && t.element->is_int() && t.element->int_type != nullptr &&
               !t.element->int_type->is_enum && t.element->int_type->bits >= 1 && t.element->int_type->bits <= 128;
    }

    // Where a sequence expression may stand (item 3): the `requires`, `ensures`, measure and value of a `pure` function (`Ctx::Requires` and `Ctx::Ensures`), a loop's invariant and measure, a `check`.
    // Never code, a loop's condition, C's `assert`, a named constant, a case value or a global's initializer (the other uses of `Ctx::Annot` set none of these flags).
    bool seq_position_ok(Ctx ctx) const
    {
        return ctx == Ctx::Requires || ctx == Ctx::Ensures ||
               (ctx == Ctx::Annot && (in_check_ || in_invariant_ || in_once_invariant_ || in_loop_measure_));
    }

    // Every node of a sequence type (the check of `expr`): a kind that may produce one, in a position that may hold one, over a sequence of integers
    void seq_type_gate(const Expr& e, Ctx ctx)
    {
        if (!seq_type_ok(e.type))
        {
            err(e.loc, "an expression of the type " + e.type.str() +
                           ", which is not a sequence of an integer type that is no enumeration (record 0074 item 1)");
            return;
        }
        switch (e.kind)
        {
            case Expr::Kind::SeqEmpty:
            case Expr::Kind::SeqOne:
            case Expr::Kind::SeqCat:
            case Expr::Kind::SeqTake:
            case Expr::Kind::SeqDrop:
            case Expr::Kind::Cond:
            case Expr::Kind::Formal:
            case Expr::Kind::Result:
            case Expr::Kind::Apply:
                break;
            // record 0074 item 15 (Part G): the read of a ghost local of a sequence type (where it may stand is the `Local` rule's)
            case Expr::Kind::Local:
                if (e.var == nullptr || !(e.var->ghost || (fn_ != nullptr && fn_->lemma && owned(*e.var))))
                {
                    err(e.loc,
                        "a sequence value from a node that is none of the operations, a conditional, a parameter, the result, an application of a `pure` function, a getter's `unfolding` or an entry value (record 0074 items 1, 2 and 8)");
                    return;
                }
                break;
            // record 0074 item 8 (Part B): the `unfolding` that is a sequence-valued getter's whole value and the entry value of a sequence-valued getter application; where each may stand is `unfolding_node`'s
            // and `old_value_node`'s rule, which run on the node itself
            case Expr::Kind::Unfolding:
            case Expr::Kind::OldValue:
                break;
            default:
                err(e.loc,
                    "a sequence value from a node that is none of the operations, a conditional, a parameter, the result, an application of a `pure` function, a getter's `unfolding` or an entry value (record 0074 items 1, 2 and 8)");
                return;
        }
        if (!seq_position_ok(ctx))
        {
            err(e.loc,
                "a sequence expression in code, a loop condition, a constant or a case value (record 0074 item 3: it stands in a contract, a `pure` function, a loop invariant or measure and a `check`)");
        }
        else if (old_depth_ > 0)
        {
            err(e.loc, "a sequence under `old` (record 0074 item 3: M8)");
        }
    }

    // A sequence operation node (item 2): its operands are checked by `expr` (so each is itself in a position that may hold one), their types against the node's, and no operand but `a` and `b`
    void seq_node_rules(const Expr& e, Ctx ctx)
    {
        if (e.c != nullptr || !e.args.empty())
        {
            err(e.loc, "a sequence operation with an operand other than its first two (record 0074 item 11)");
            return;
        }
        const bool unary_op {e.kind == Expr::Kind::SeqOne || e.kind == Expr::Kind::SeqLen};
        const bool nullary {e.kind == Expr::Kind::SeqEmpty};
        if ((nullary && (e.a != nullptr || e.b != nullptr)) || (unary_op && (e.a == nullptr || e.b != nullptr)) ||
            (!nullary && !unary_op && (e.a == nullptr || e.b == nullptr)))
        {
            err(e.loc, "a sequence operation with the wrong number of operands (record 0074 item 11)");
            return;
        }
        if (e.a != nullptr)
        {
            expr(*e.a, ctx, false);
        }
        if (e.b != nullptr)
        {
            expr(*e.b, ctx, false);
        }
        const auto is_seq_of = [](const Expr& x)
        {
            return seq_type_ok(x.type);
        };
        const auto integer = [](const Expr& x)
        {
            return x.type.is_int() && x.type.int_type != nullptr && !x.type.int_type->is_enum;
        };
        switch (e.kind)
        {
            case Expr::Kind::SeqEmpty:
                if (!seq_type_ok(e.type))
                {
                    err(e.loc, "an empty sequence whose type is not a sequence of integers");
                }
                break;
            case Expr::Kind::SeqOne:
                if (!seq_type_ok(e.type) || !integer(*e.a) || e.a->type != *e.type.element)
                {
                    err(e.loc,
                        "a sequence of one element whose element is not exactly of the element type of the sequence (" +
                            e.type.str() + "; the element is converted first, with its row)");
                }
                break;
            case Expr::Kind::SeqLen:
                if (!is_seq_of(*e.a))
                {
                    err(e.loc, "the length of something that is not a sequence of integers");
                }
                if (!e.type.is_int() || e.type.int_type == nullptr || e.type.int_type->is_enum ||
                    e.type.int_type->is_signed)
                {
                    err(e.loc, "the length of a sequence has type " + e.type.str() +
                                   ", not an unsigned integer type (`size_t`)");
                }
                if (e.len_exact)
                {
                    // item 6: exact only as a direct operand of a comparison or as the whole of a measure; everywhere else the lowering writes the `conversion` row, and an exact length
                    // there would reach a place that assumes the range of `size_t`
                    const Expr* parent {expr_path_.size() >= 2U ? expr_path_[expr_path_.size() - 2U] : nullptr};
                    bool ok {false};
                    if (parent != nullptr)
                    {
                        // a comparison's operand, or the index or the count of `at`, `take`, `drop` (`take(s, len(s))`): their values go only into the row `0 <= n <= len(s)` (record 0074 item 5) and the
                        // total prelude function, and no place assumes the range of the operand's type
                        ok = (parent->kind == Expr::Kind::Binary &&
                              (parent->bop == BinaryOp::Lt || parent->bop == BinaryOp::Le ||
                               parent->bop == BinaryOp::Gt || parent->bop == BinaryOp::Ge ||
                               parent->bop == BinaryOp::Eq || parent->bop == BinaryOp::Ne) &&
                              (parent->a == &e || parent->b == &e)) ||
                             ((parent->kind == Expr::Kind::SeqAt || parent->kind == Expr::Kind::SeqTake ||
                               parent->kind == Expr::Kind::SeqDrop) &&
                              parent->b == &e);
                    }
                    else
                    {
                        ok = in_measure_ && expr_path_.size() == 1U;
                    }
                    if (!ok)
                    {
                        err(e.loc,
                            "the length of a sequence marked exact outside an operand of a comparison, the index or count of `at`, `take`, `drop`, and a measure (record 0074 item 6: anywhere else it gets a `conversion` row)");
                    }
                }
                break;
            case Expr::Kind::SeqAt:
                if (!is_seq_of(*e.a) || !integer(*e.b) || e.type != *e.a->type.element)
                {
                    err(e.loc,
                        "an element of a sequence whose operands are not a sequence of integers and an integer, or whose type is not the element type");
                }
                break;
            case Expr::Kind::SeqCat:
                if (!is_seq_of(*e.a) || e.a->type != e.b->type || e.type != e.a->type)
                {
                    err(e.loc, "a concatenation of operands that are not two sequences of one type " + e.a->type.str() +
                                   " and " + e.b->type.str());
                }
                break;
            case Expr::Kind::SeqTake:
            case Expr::Kind::SeqDrop:
                if (!is_seq_of(*e.a) || !integer(*e.b) || e.type != e.a->type)
                {
                    err(e.loc,
                        "a take or a drop whose operands are not a sequence of integers and an integer count, or whose type is not the sequence's");
                }
                break;
            case Expr::Kind::SeqEq:
                if (!is_seq_of(*e.a) || e.a->type != e.b->type || !e.type.is_bool())
                {
                    err(e.loc, "an equality of sequences whose operands are not two sequences of one type " +
                                   e.a->type.str() + " and " + e.b->type.str() + ", or that is no bool");
                }
                break;
            default:
                err(e.loc, "a node that is no sequence operation reached the rules of one");
                break;
        }
    }

    // ---- applications of `pure` functions (record 0062 items 4 and 5; M4.5e1d part B) ----

    // An application `g(args)`: in a `check`, in a loop's invariant (a `do ... while (0)` one in the check form), in the `requires` and `ensures` of any function and in the body of a `pure` function, never under a quantifier's
    // binder, in a measure or under `old`.  The callee is a `pure` function with a value expression, with
    // the arity and parameter types of the arguments.  A pointer argument that an atom of the callee names is, in a contract or a `pure` function, a parameter of the function and, in a
    // `check`, a pointer variable or the decay of a named array: the rows of the application name that pointer as a variable (item 4).
    void apply(const Expr& e, Ctx ctx)
    {
        const bool in_check {ctx == Ctx::Annot && (in_check_ || in_invariant_ || in_once_invariant_)};
        // record 0070 item 12: the getter application that is the whole of a loop's or a function's measure (`getter_measure_rules` said so)
        const bool measure_getter {measure_getters_.count(&e) != 0U};
        const bool fn_measure {measure_getter && ctx == Ctx::Requires};
        const bool loop_measure {measure_getter && ctx == Ctx::Annot && in_loop_measure_};
        const bool in_pure {(apply_ok_ || fn_measure) && (ctx == Ctx::Requires || ctx == Ctx::Ensures)};
        if (!in_check && !in_pure && !loop_measure)
        {
            err(e.loc,
                "an application of a `pure` function outside a `check`, a loop invariant, a `requires` and an `ensures` and the body of a `pure` function (record 0062 item 4: a guard and code never; a measure never but the application of a getter alone, record 0070 item 12)");
            return;
        }
        if (cur_forall_ != nullptr)
        {
            err(e.loc, "an application of a `pure` function under a quantifier's binder (record 0062 item 1: M8)");
            return;
        }
        if (old_depth_ > 0)
        {
            err(e.loc, "an application of a `pure` function under `old` (record 0062 item 4: M8)");
            return;
        }
        if (e.callee == nullptr || functions_.count(e.callee) == 0U)
        {
            err(e.loc, "an application of a function that is not in the program");
            return;
        }
        const Function& g {*e.callee};
        if (!g.pure || g.pure_body == nullptr)
        {
            err(e.loc, "an application of '" + g.c_name +
                           "', which is not a `pure` function with a value expression (record 0062 item 5)");
            return;
        }
        // record 0069 item 8: a getter is applied in the `requires` and `ensures` of a function with a body, and (record 0070 item 8) in a getter's own value on the nested instance; nowhere else
        const bool getter {is_getter(g)};
        // record 0070 item 8: the application on the nested instance of the instance a getter's value opens is the one application that stands in a getter's value
        const bool nested {getter && unfolded_inst_ != nullptr && is_nested_application(e, *unfolded_inst_)};
        // record 0070 item 10: a getter in the invariant of a `while` or `for` loop, over an instance of that invariant written before it
        const bool inv_getter {getter && ctx == Ctx::Annot && in_invariant_ && inv_loop_ != nullptr && fn_ != nullptr &&
                               fn_->verified()};
        // record 0074 item 17 (Part G): a getter in a `check` and in a ghost statement's expression (`in_check_`), of a function with a body, over an instance held at that point (the lowering's held row)
        const bool check_getter {getter && ctx == Ctx::Annot && in_check_ && !in_invariant_ && !in_once_invariant_ &&
                                 fn_ != nullptr && fn_->verified()};
        if (getter && !nested && !loop_measure && !inv_getter && !check_getter &&
            (!in_pure || fn_ == nullptr || !fn_->verified()))
        {
            err(e.loc,
                "an application of the getter '" + g.c_name +
                    "' outside the `requires` and `ensures` of a function with a body, the invariant of a `while` or `for` loop and a measure that is the application alone (record 0069 item 8, record 0070 items 8, 10 and 12: the body of a `pure` function that is no getter, a function with no body and a getter inside a measure's arithmetic are M8; in a getter's value only the application on the nested instance stands)");
            return;
        }
        if (inv_getter && !in_old_value_ && !in_keeps_)
        {
            if (!invariant_getter_rules(e, g))
            {
                return;
            }
        }
        if (e.args.size() != g.params.size())
        {
            err(e.loc, "an application of '" + g.c_name + "' with " + std::to_string(e.args.size()) + " arguments, " +
                           std::to_string(g.params.size()) + " expected");
            return;
        }
        if (e.type != g.ret)
        {
            err(e.loc, "an application of '" + g.c_name + "' with the wrong result type");
        }
        // the parameters the callee's atoms name
        std::set<int> named;
        for (const AtomSite& s : contract_atoms(g))
        {
            if (!s.in_ensures && s.atom->a != nullptr && s.atom->a->kind == Expr::Kind::Formal)
            {
                named.insert(s.atom->a->index);
            }
        }
        if (getter)
        {
            // record 0069 item 8: the object of each instance of the getter is a pointer the callee names (its argument is a parameter of the caller, or the result in an `ensures`)
            for (const InstanceSite& site : contract_instances(g))
            {
                if (!site.in_ensures && site.instance->a != nullptr && site.instance->a->kind == Expr::Kind::Formal)
                {
                    named.insert(site.instance->a->index);
                }
            }
        }
        // the parameters the trailing arguments of a quantified clause of the callee mention (record 0062 item 7): a pointer among them is a base the quantifier subscripts, and every one
        // reads no memory (the quantifier is lowered at the site with the arguments in their place, and its trailing arguments are evaluated once, outside the binder: record 0061 item 3)
        std::set<int> quantified;
        for (const Clause& c : g.requires_)
        {
            collect_quantified_formals(c.expr, quantified);
        }
        for (int k : quantified)
        {
            if (k >= 0 && static_cast<size_t>(k) < e.args.size() && e.args[static_cast<size_t>(k)] != nullptr)
            {
                if (g.params[static_cast<size_t>(k)].type.is_ptr())
                {
                    named.insert(k);
                }
                if (reads_heap(*e.args[static_cast<size_t>(k)]) || mentions_old(e.args[static_cast<size_t>(k)]) ||
                    reads_cell(*e.args[static_cast<size_t>(k)]))
                {
                    err(e.args[static_cast<size_t>(k)]->loc,
                        "argument " + std::to_string(k + 1) + " of the application of '" + g.c_name +
                            "' reads memory and is a trailing argument of a quantified clause of the callee (record 0062 item 7: M8)");
                }
            }
        }
        bool arg_refused_any {false};
        for (size_t k {0U}; k < e.args.size(); ++k)
        {
            const Expr* a {e.args[k]};
            if (a == nullptr)
            {
                err(e.loc, "an application with a missing argument");
                arg_refused_any = true;
                continue;
            }
            if (in_check && named.count(static_cast<int>(k)) != 0U && array_of_named(a) != nullptr)
            {
                array_addr_ok_.insert(a); // the decay of a named array: the base the callee's rows subscript
            }
            // record 0082 items 6, 7 and 10: a whole array for a parameter the callee names (`array_argument`; a getter takes none)
            const bool array_arg {!getter && !in_old_value_ && named.count(static_cast<int>(k)) != 0U &&
                                  array_argument(*a, ctx)};
            // record 0078 item 10: a whole array of structures with a `const` member, mutable otherwise, is no argument of an application (a `pure` function over structures is M8)
            if (named.count(static_cast<int>(k)) != 0U && mutable_const_member_array(*a))
            {
                err(a->loc,
                    "internal: a whole array of structures with a `const` member as the argument of an application (record 0078 item 10)");
            }
            if (array_arg)
            {
                array_addr_ok_.insert(a);
                mark_contract_place(a);
            }
            // record 0082 item 10: a quantified `requires` clause of the callee at such an argument is the quantifier it would be at the site, which is not checked again
            bool whole_array_refused {false};
            if (array_arg && quantified.count(static_cast<int>(k)) != 0U)
            {
                const WholeArrayUse use {whole_array_use(g, static_cast<int>(k), ctx == Ctx::Annot && in_check_)};
                if (use != WholeArrayUse::Bare)
                {
                    whole_array_refused = true;
                    err(a->loc,
                        "argument " + std::to_string(k + 1U) + " of the application of '" + g.c_name +
                            "' is a whole array, and a quantified clause of the callee " +
                            (use == WholeArrayUse::Computed
                                 ? "takes that parameter otherwise than by itself (`a + 1`, `&a[1]`)"
                                 : (use == WholeArrayUse::Dereferenced
                                        ? "reads it with no index (`*a`, `a->m`)"
                                        : "reads it, at an application in a `check`, at an index that does not name the bound variable (`a[0]`)")) +
                            " (record 0082 item 10: M8)");
                }
            }
            // record 0086 item 7 (the encoder's refusal, repeated): in a `check`, a ghost value and the invariant of a `do ... while (0)`, a quantified clause of the callee that reads a
            // pointer parameter at no index of the quantified variable has no rows at the application, whatever pointer the argument is (an element address is the rule's below)
            if (!whole_array_refused && ctx == Ctx::Annot && (in_check_ || in_once_invariant_) &&
                quantified.count(static_cast<int>(k)) != 0U && a->type.is_ptr() && a->kind != Expr::Kind::ElemAddr)
            {
                if (const WholeArrayUse use {whole_array_use(g, static_cast<int>(k), true)};
                    use == WholeArrayUse::Unindexed || use == WholeArrayUse::Dereferenced)
                {
                    err(a->loc,
                        "argument " + std::to_string(k + 1U) + " of the application of '" + g.c_name +
                            "' is a pointer that a quantified clause of the callee reads at no index of the quantified variable (`a[0]`, `a[r]`, `*a`), in a `check`, a ghost value or the invariant of a `do ... while (0)` (record 0086 item 7: M8)");
                }
            }
            // record 0065 item 10 (Part C4): the pointer argument a callee's atom or quantified clause names may be `p + c` or `&p[c]` (an element address of the Add or Subscript form) with a
            // constant `c >= 0`; its base is the ROOT `p`, and the callee's read interval moves by `c`.  `p - c`, a variable offset and a negative constant stay refused (M8)
            bool arg_refused {false};
            if (named.count(static_cast<int>(k)) != 0U && a->kind == Expr::Kind::ElemAddr && a->type.is_ptr())
            {
                if (a->elem_form == ElemForm::Sub)
                {
                    err(a->loc,
                        "`p - c` as the pointer argument of a `pure` application that reads through it (record 0065 item 10: `p + c` and `&p[c]`; an element below the pointer is M8)");
                    arg_refused = true;
                }
                else if (a->b == nullptr || a->b->kind != Expr::Kind::Const ||
                         a->b->value.find_first_not_of("-0123456789") != std::string::npos || a->b->value.size() > 16U)
                {
                    err(a->loc,
                        "a pointer argument of a `pure` application at an offset that is not written as an integer constant (a number or a named constant, as in `p + 1`; not `p + k`, `p + (2 - 1)` or `p + true`: record 0065 item 10, `p + c` with a constant `c`; a variable offset is M8)");
                    arg_refused = true;
                }
                else if (a->b->value.front() == '-')
                {
                    err(a->loc,
                        "a pointer argument of a `pure` application at a negative constant offset (`&p[-1]`, `p + -1`: an element below the pointer, record 0065 items 1 and 10, question 512; M8)");
                    arg_refused = true;
                }
            }
            arg_refused_any = arg_refused_any || arg_refused;
            expr(*a, ctx, false);
            // a named array passed for a pointer to its element type is the decay (as e1c's quantifier argument is)
            const Type* named_array {array_of_named(a)};
            const Type* const passed {array_arg ? a->type.pointee : (in_check ? named_array : nullptr)};
            const bool decay {passed != nullptr && g.params[k].type.is_ptr() && g.params[k].type.pointee != nullptr &&
                              passed->element != nullptr && *passed->element == *g.params[k].type.pointee};
            if (a->type != g.params[k].type && !decay)
            {
                err(a->loc, "argument " + std::to_string(k + 1U) + " of the application of '" + g.c_name + "' is " +
                                a->type.str() + ", the parameter is " + g.params[k].type.str() + " (convert it)");
            }
            if (named.count(static_cast<int>(k)) != 0U && !arg_refused)
            {
                // the root of an argument at an offset (record 0065 item 10); any other argument is its own root
                const Expr* const root {a->kind == Expr::Kind::ElemAddr && a->type.is_ptr() && a->a != nullptr ? a->a
                                                                                                               : a};
                // record 0069 item 8: the argument of a getter's instance may be the result in an `ensures` (`ensures cell(r) && cell_value(r) == 0`), never under `cerastes_old_value`
                const bool result_arg {getter && root->kind == Expr::Kind::Result && ctx == Ctx::Ensures &&
                                       !in_old_value_ && a == root};
                // record 0082 item 5 (M4.5e3 Part K): and only for a parameter that no quantified clause of the callee names: that clause is lowered over the argument, and a
                // quantifier's ghost has a formal or a global for its root, never the result
                const bool result_ok {result_arg && quantified.count(static_cast<int>(k)) == 0U};
                const bool link_arg {nested && is_nested_link_read(*a, *unfolded_inst_)};
                // record 0076 item 13: a getter applied to `*n` where the list of the application holds the instance over `*n` (the `requires` under `cerastes_old_value` and in a measure)
                const bool place_arg {getter && a == root && place_param(*root) >= 0 && fn_ != nullptr &&
                                      holds_place_instance(*fn_, ctx == Ctx::Ensures && !in_old_value_,
                                                           place_param(*root),
                                                           getter_predicate_of(g, static_cast<int>(k)))};
                const bool old_inv {in_old_value_ && ctx == Ctx::Annot &&
                                    (root->kind == Expr::Kind::Formal || place_param(*root) >= 0) && a == root};
                // record 0076 item 23: a getter in a loop's invariant over an item-17 local (`invariant_getter_rules` asks this loop's instance before it)
                const bool cell_arg {inv_getter && !in_old_value_ && a == root && root->kind == Expr::Kind::Local &&
                                     root->var != nullptr && place_locals_.count(root->var->id) != 0U};
                // record 0076 item 23 (B2): and over `*n` (`invariant_getter_rules` asked this loop's instance before it)
                const Function* const inst_pred {getter_predicate_of(g, static_cast<int>(k))};
                const bool cell_place {inv_getter && !in_old_value_ && a == root && inst_pred != nullptr &&
                                       loop_place_of(*inst_pred, *root) >= 0};
                // record 0076 items 13 and 22: beside an instance over a place a getter is applied to `*n`, or to a bare parameter or the result over which that list holds an instance of the getter's
                // predicate (under `cerastes_old_value` and in a measure the `requires` decides)
                if (getter && in_pure && fn_ != nullptr && place_param(*root) < 0 &&
                    getter_predicate_of(g, static_cast<int>(k)) != nullptr &&
                    holds_any_place_instance(*fn_, ctx == Ctx::Ensures && !in_old_value_) &&
                    !holds_plain_instance(*fn_, ctx == Ctx::Ensures && !in_old_value_, *root,
                                          getter_predicate_of(g, static_cast<int>(k))))
                {
                    err(a->loc, "argument " + std::to_string(k + 1U) + " of the application of '" + g.c_name +
                                    "' is not the place `*n`, beside an instance over a place (record 0076 item 13: `" +
                                    g.c_name + "(*n)`, or a pointer with an instance of its own beside the place; M8)");
                }
                const bool ok {old_inv     ? true
                               : array_arg ? true
                               : in_pure ? ((root->kind == Expr::Kind::Formal && (!getter || a == root)) || result_ok ||
                                            link_arg || place_arg)
                                         : ((root->kind == Expr::Kind::Local && root->var != nullptr &&
                                             (!root->var->address_taken || cell_arg)) ||
                                            cell_place || array_of_named(root) != nullptr)};
                if (result_arg && !result_ok)
                {
                    err(a->loc, "argument " + std::to_string(k + 1U) + " of the application of '" + g.c_name +
                                    "' is the result, and is a trailing argument of a quantified clause of the callee "
                                    "(record 0082 item 5: M8)");
                }
                else if (!ok)
                {
                    err(a->loc,
                        "argument " + std::to_string(k + 1U) + " of the application of '" + g.c_name +
                            "' is a pointer the callee's `reads` names, and is not " +
                            (in_pure
                                 ? "a parameter of the function, or `p + c` or `&p[c]` over one, or a whole global array that is not `const` or array member of scalars (record 0082 items 6 and 7)"
                                 : "a pointer variable that is not address-taken or a named array, or `p + c` or `&p[c]` over one, or an array member of scalars (record 0082 item 6)") +
                            " (record 0062 item 4, record 0065 item 10; any other argument: M8)");
                }
            }
        }
        // record 0065 item 10 (question 543, audit round C-e finding S1): a `pure` application whose callee's contract holds a quantified clause is refused when an argument is an element address
        // (`p + c`, `&p[c]`, `a + c`, `&a[c]`) for a parameter that an atom or a quantified clause of the callee names (the set called `named` above), or for any other pointer parameter unless it is
        // the decay of a matrix row.  A row for a parameter the callee does not name is accepted as before this milestone; (ii) is NOT "what the tree before this milestone did not accept" (its encoder refused
        // `p + c` and `&p[c]` at the argument's top node, and the check above refused an element address for a named parameter): it also rejects an array's or an element's address under a written pointer cast
        // (`(const int *)b`, `(const int *)&b[1]`), which that tree verified, because such a cast leaves no node in VIR, so the rule cannot tell `(const int *)b` from `&b[0]`, nor `(const int *)&b[1]` from `&b[1]` (record 0065 item 10, "Decided", option (3); M8).  The lowering instantiates a callee's quantified clauses of its `requires` at an application
        // (`apply_site_forall`, from `apply_node`, `apply_inv` and `apply_check`) over the arguments, and its read classes would have to take the argument's offset; two rounds of repairs for the
        // shapes that stopped it left two more that did.  The test is `quantified_callee_offset` (vir.h), which lower.cpp's guard in `apply_site_forall` calls too
        if (!arg_refused_any)
        {
            if (const QuantifiedCalleeOffset q {quantified_callee_offset(g, e.args)}; q.arg != nullptr)
            {
                err(e.loc,
                    "the application of '" + g.c_name +
                        "' passes an element address (`p + c`, `&p[c]`, `a + c`, `&a[c]`, or an array or an element under a pointer cast: `(const int *)b`), and the contract of '" +
                        g.c_name + "' holds a `cerastes_forall` (line " + std::to_string(q.clause->loc.line) +
                        "): a function whose contract holds a quantified clause cannot be applied to an element address (record 0065 item 10; M8). Apply it to a pointer parameter or variable that holds the address instead (in a contract `q == p + 1 && " +
                        g.c_name +
                        "(q, ...)`; in a `check` or an invariant a pointer variable `q`: `const int *q = b; " +
                        g.c_name + "(..., q, ...)`)");
            }
        }
    }

    // Record 0070 item 10: an application of a getter in the invariant of the loop `inv_loop_`: for each instance of the getter's `requires` the argument is a pointer variable (a `Local`, no
    // wrapper) that an instance of the same predicate in this loop's invariants holds, written before the application (the unit is inhaled first, so the application reads it)
    bool invariant_getter_rules(const Expr& e, const Function& g)
    {
        for (const InstanceSite& need : contract_instances(g))
        {
            if (need.in_ensures || need.instance->a == nullptr || need.instance->a->kind != Expr::Kind::Formal ||
                static_cast<size_t>(need.instance->a->index) >= e.args.size())
            {
                continue;
            }
            const Expr* a {e.args[static_cast<size_t>(need.instance->a->index)]};
            bool held {false};
            for (const LoopInstance& li : loop_instances(*inv_loop_))
            {
                held = held ||
                       (a != nullptr && a->kind == Expr::Kind::Local && a->var != nullptr &&
                        li.instance->callee == need.instance->callee && li.instance->a != nullptr &&
                        li.instance->a->kind == Expr::Kind::Local && li.instance->a->var == a->var &&
                        instance_before(*inv_loop_, li.instance, &e)) ||
                       (a != nullptr && loop_place_param(*fn_, *a) >= 0 &&
                        loop_holds_place(loop_place_param(*fn_, *a), need.instance->callee, e));
            }
            if (!held)
            {
                err(e.loc, "an application of the getter '" + g.c_name +
                               "' in a loop invariant over a pointer variable that no instance of '" +
                               need.instance->callee->c_name +
                               "' written before it in this invariant holds (record 0070 item 10: M8)");
                return false;
            }
        }
        return true;
    }

    // Record 0071 item 10: the measure of a loop over a list is the list instance itself, alone: `decreases P(v)`, `v` the argument of the one list instance of the loop's invariants (the implied measure
    // and the written `CERASTES_DECREASES(v == NULL || cerastes_owns_block(v))` are this one node).  True when `c` is an instance (every refusal is made here, so the caller skips `measure`).  Positive
    // identification: the loop is a `while` or `for` of the checked kind (not a `do ... while (0)`), its one measure component is this instance, over a pointer variable that the loop's invariants hold
    // an instance of the same predicate for (a holder), and the predicate is a list's (a user's instance as a measure is M8: record 0070 item 12 is the getter's)
    bool list_measure_rules(const Clause& c, const Stmt& loop, bool once)
    {
        if (c.expr == nullptr || c.expr->kind != Expr::Kind::Instance)
        {
            return false;
        }
        const Expr& e {*c.expr};
        if (!c.loc.known())
        {
            err(c.loc, "a decreases component has no source position");
        }
        if (once || loop.form != LoopForm::While)
        {
            err(c.loc, "a measure that is an instance on a `do` loop (record 0071 item 10: `while` and `for` loops)");
            return true;
        }
        if (e.callee == nullptr || !is_list_predicate(*e.callee))
        {
            err(c.loc,
                "a measure that is an instance of a predicate that is no list's (record 0071 item 10: a user's predicate as a measure is M8)");
            return true;
        }
        if (loop.measure.size() != 1U)
        {
            err(c.loc, "a list measure beside another component of a loop's `decreases` (record 0071 item 10: M8)");
            return true;
        }
        bool held {false};
        if (e.a != nullptr && e.a->kind == Expr::Kind::Local && e.a->var != nullptr)
        {
            for (const LoopInstance& li : loop_instances(loop))
            {
                held = held || (li.instance->callee == e.callee && li.instance->a != nullptr &&
                                li.instance->a->kind == Expr::Kind::Local && li.instance->a->var == e.a->var);
            }
        }
        if (!held)
        {
            err(c.loc,
                "a measure that is a list instance over something that is not the argument of an instance of the loop's invariants (record 0071 item 10)");
        }
        return true;
    }

    // The functions of the program that lie on a cycle of calls (a self-call included), each with its component (computed once)
    const std::map<const Function*, int>& call_cycles_of_program()
    {
        if (!cycles_done_)
        {
            cycles_ = call_cycles(prog_);
            cycles_done_ = true;
        }
        return cycles_;
    }

    // Record 0073 item 10: the measure of a function in a recursion cycle may be an instance of a node predicate, `decreases P(p)`.  The reader puts it into `decreases_` (written or implied) and nothing
    // else makes one; Silicon's termination check on it is all that stands between a recursion that does not get smaller and "verified", so every shape but this one is refused (positive identification):
    // a verified function (a body, not `pure`, no predicate), the instance its one and only measure, of a node predicate, over a bare parameter whose instance (of that predicate) the `requires` holds as a
    // top-level conjunct, the function in a recursion cycle, and every function of that cycle with exactly such a measure (a cycle never mixes kinds: M8).  A getter's measure is `getter_measure_rules`'.
    void instance_measure_rules(const Function& f, const Clause& c)
    {
        const Expr& e {*c.expr};
        const SrcLoc at {c.loc.known() ? c.loc : f.loc};
        if (!c.loc.known())
        {
            err(f.loc, "a decreases component has no source position");
        }
        if (!f.verified())
        {
            err(at,
                "a measure that is an instance on '" + f.c_name +
                    "', which is not a function with a statement body (record 0073 item 10: only a function in a recursion cycle takes one)");
            return;
        }
        if (f.decreases_.size() != 1U)
        {
            err(at, "a measure that is an instance beside another component of the `decreases` of '" + f.c_name +
                        "' (record 0073 item 10: an instance measure stands alone)");
            return;
        }
        if (e.callee == nullptr || functions_.count(e.callee) == 0U || !is_list_predicate(*e.callee))
        {
            err(at,
                "a measure of '" + f.c_name +
                    "' that is an instance of a predicate that is no node predicate's (record 0073 item 10: a user's predicate as a measure is M8)");
            return;
        }
        if (e.a == nullptr || e.a->kind != Expr::Kind::Formal || e.a->index < 0 ||
            static_cast<size_t>(e.a->index) >= f.params.size() || !e.a->type.is_ptr() ||
            e.callee->params.size() != 1U || e.a->type != e.callee->params[0U].type)
        {
            err(at,
                "the measure of '" + f.c_name +
                    "' is an instance over something that is not a pointer parameter of the type of the predicate's (record 0073 item 10)");
            return;
        }
        named_predicates_.insert(e.callee);
        bool held {false};
        for (const InstanceSite& site : contract_instances(f))
        {
            held = held || (!site.in_ensures && site.instance->callee == e.callee && site.instance->a != nullptr &&
                            site.instance->a->kind == Expr::Kind::Formal && site.instance->a->index == e.a->index);
        }
        if (!held)
        {
            err(at,
                "the measure of '" + f.c_name +
                    "' is an instance of a parameter whose instance the `requires` does not hold (record 0073 item 10: the `requires` holds the instance as a top-level conjunct; any other is M8)");
        }
        const auto& cycles {call_cycles_of_program()};
        const auto mine {cycles.find(&f)};
        if (mine == cycles.end())
        {
            err(at,
                "an instance measure on '" + f.c_name +
                    "', which is in no recursion cycle (record 0073 item 10: a function in no cycle gets no measure)");
            return;
        }
        for (const auto& [g, comp] : cycles)
        {
            if (comp != mine->second)
            {
                continue;
            }
            const bool instance {g->decreases_.size() == 1U && g->decreases_.front().expr != nullptr &&
                                 g->decreases_.front().expr->kind == Expr::Kind::Instance &&
                                 g->decreases_.front().expr->callee != nullptr &&
                                 is_list_predicate(*g->decreases_.front().expr->callee)};
            if (!instance)
            {
                err(at,
                    "the recursion cycle of '" + f.c_name + "' holds '" + g->c_name +
                        "', whose measure is not an instance of a node predicate (record 0073 item 10: a cycle's functions all take instance measures or all integer ones; M8)");
                return;
            }
        }
    }

    // Record 0070 item 12: a component of a measure that is exactly the application of a getter (nothing around it).  A loop's: over a pointer variable that an instance of the loop's invariant holds;
    // a function's: over a bare parameter that its `requires` holds an instance of, which the function never assigns.  The application is then admitted by `apply`.
    // Record 0074 item 9: the length of a sequence-valued getter's application is a component too, `cerastes_seq_len(g(p))` (the whole component, the length exact: `seq_node_rules` identifies the flag
    // positively), the application under it admitted as the application alone is
    void getter_measure_rules(const Clause& c, const Stmt* loop)
    {
        const Expr* app {c.expr != nullptr && c.expr->kind == Expr::Kind::SeqLen && c.expr->len_exact &&
                                 c.expr->a != nullptr && c.expr->a->type.is_seq()
                             ? c.expr->a
                             : c.expr};
        if (app == nullptr || app->kind != Expr::Kind::Apply || app->callee == nullptr || !is_getter(*app->callee) ||
            fn_ == nullptr || !fn_->verified())
        {
            return;
        }
        const Expr& e {*app};
        for (const InstanceSite& need : contract_instances(*e.callee))
        {
            if (need.in_ensures || need.instance->a == nullptr || need.instance->a->kind != Expr::Kind::Formal ||
                static_cast<size_t>(need.instance->a->index) >= e.args.size() ||
                e.args[static_cast<size_t>(need.instance->a->index)] == nullptr)
            {
                continue;
            }
            const Expr* a {e.args[static_cast<size_t>(need.instance->a->index)]};
            bool held {false};
            if (loop != nullptr)
            {
                for (const LoopInstance& li : loop_instances(*loop))
                {
                    // record 0076 item 23: a getter over a cell is no loop measure (M8)
                    held = held || (a->kind == Expr::Kind::Local && a->var != nullptr && !a->var->address_taken &&
                                    li.instance->callee == need.instance->callee && li.instance->a != nullptr &&
                                    li.instance->a->kind == Expr::Kind::Local && li.instance->a->var == a->var);
                }
            }
            else if (place_param(*a) >= 0 && assigned_params(*fn_).count(place_param(*a)) == 0U)
            {
                // record 0076 item 13: the measure `len(g(*n))` where the `requires` holds the instance over `*n`
                held = holds_place_instance(*fn_, false, place_param(*a), need.instance->callee);
            }
            else if (a->kind == Expr::Kind::Formal && assigned_params(*fn_).count(a->index) == 0U)
            {
                for (const InstanceSite& have : contract_instances(*fn_))
                {
                    held = held || (!have.in_ensures && have.instance->callee == need.instance->callee &&
                                    have.instance->a != nullptr && have.instance->a->kind == Expr::Kind::Formal &&
                                    have.instance->a->index == a->index);
                }
            }
            if (!held)
            {
                return; // not admitted: `apply` refuses the application with its text
            }
        }
        measure_getters_.insert(&e);
    }

    // Record 0070 item 11: what a predicate loop (`is_predicate_loop`) may hold.  Positive identification: the form is `while`/`for`; every pointer variable the loop uses and that is declared
    // before it is the argument of an instance of its invariants (a HOLDER: no snapshot, no place of its own); nothing else the loop could carry (a parameter's atom, an atom of its invariants,
    // an owner, no cell local anywhere in the function and, in the entry function, no global variable in the program) exists: nothing else is carried (record 0070 item 11 as amended in session 2).
    void predicate_loop_rules(const Stmt& s)
    {
        if (s.form != LoopForm::While)
        {
            err(s.loc,
                "a `do ... while` loop whose invariant holds an instance, or that holds a `fold` or an `unfold` (record 0070 item 10: `while` and `for` loops; M8)");
            return;
        }
        std::set<int> held;
        for (const Var* v : loop_holders(s))
        {
            if (!held.insert(v->id).second)
            {
                err(s.loc,
                    "a pointer variable '" + v->name +
                        "' that is the argument of two instances of one loop's invariants (record 0070 item 10: the liveness cell would be held twice)");
            }
        }
        // record 0076 item 23: what the loop carries by reference (the reader and the lowering read it too)
        const LoopByRef by_ref {predicate_loop_by_ref(*fn_, s)};
        // record 0076 item 23 (B2): the parameters `n` whose `requires` holds `owns(*n)` beside its instance: their copies are no holders (`by_ref` refuses every other naming)
        std::set<int> pair_params;
        for (const AtomSite& site : contract_atoms(*fn_))
        {
            if (requires_place_pair_atom(*fn_, site))
            {
                pair_params.insert(site.atom->a->index);
            }
        }
        std::set<int> used;
        collect_local_uses(&s, used);
        std::set<int> declared;
        const std::function<void(const Stmt*)> decls {[&](const Stmt* x)
                                                      {
                                                          if (x == nullptr)
                                                          {
                                                              return;
                                                          }
                                                          if (x->kind == Stmt::Kind::Decl && x->var != nullptr)
                                                          {
                                                              declared.insert(x->var->id);
                                                          }
                                                          for (const Stmt* c :
                                                               {x->then_body, x->else_body, x->body, x->step})
                                                          {
                                                              decls(c);
                                                          }
                                                          for (const Stmt* c : x->stmts)
                                                          {
                                                              decls(c);
                                                          }
                                                      }};
        decls(s.body);
        decls(s.step);
        for (const auto& vp : fn_->locals())
        {
            const Var& v {*vp};
            if (used.count(v.id) == 0U || declared.count(v.id) != 0U || !v.type.is_ptr() || v.type.pointee == nullptr ||
                v.type.pointee->is_void() || v.address_taken || v.compound_literal || held.count(v.id) != 0U ||
                (v.is_param_copy && pair_params.count(v.param_index) != 0U))
            {
                continue;
            }
            err(s.loc,
                "the pointer variable '" + v.name +
                    "' is used in a loop whose invariant holds an instance, or that holds a `fold` or an `unfold`, and is not the argument of an instance of its invariant (record 0070 item 11: M8)");
        }
        for (const AtomSite& site : contract_atoms(*fn_))
        {
            // record 0076 item 23 (B2): item 13's `owns(*n)` beside its instance is left in the frame or carried (`by_ref`)
            if (!site.in_ensures && !requires_place_pair_atom(*fn_, site))
            {
                err(s.loc,
                    "a loop whose invariant holds an instance, or that holds a `fold` or an `unfold`, in a function whose `requires` holds a permission atom, which the loop would carry beside the instance (record 0070 item 11: M8)");
                break;
            }
        }
        for (const AtomSite& site : contract_block_atoms(*fn_))
        {
            // record 0071 item 11 (questions 555 and 561): a `requires` block site stays in the frame when it is exactly the plain site of a pointer PARAMETER whose closure holds nothing but list instances; any
            // other (a counted site, a guarded one, a member path or a load, an implicit atom, a closure with a leaf that is no list) is carried beside the instance
            if (!site.in_ensures && !requires_site_stays_in_frame(*fn_, site))
            {
                err(s.loc,
                    "a loop whose invariant holds an instance, or that holds a `fold` or an `unfold`, in a function whose `requires` holds a block atom that is not the plain site of a pointer parameter whose closure holds nothing but list instances, which the loop would carry beside the instance (record 0070 item 11, record 0071 item 11: M8)");
                break;
            }
        }
        if (!requires_sites_loop_ok(*fn_) && contract_atoms(*fn_).empty() && contract_block_atoms(*fn_).empty())
        {
            err(s.loc,
                "a loop whose invariant holds an instance, or that holds a `fold` or an `unfold`, in a function whose `requires` holds an atom in a position that no contract site lists (record 0071 item 11: M8)");
        }
        // record 0076 item 23 (B2): the written `owns(*n)` of a place the loop carries is the one atom of its invariants
        std::set<const Expr*> place_atoms;
        for (const LoopRefCell& c : by_ref.cells)
        {
            if (c.atom != nullptr)
            {
                place_atoms.insert(c.atom);
            }
        }
        const std::function<bool(const Expr*)> has_atom {[&](const Expr* x)
                                                         {
                                                             if (x == nullptr)
                                                             {
                                                                 return false;
                                                             }
                                                             if (x->kind == Expr::Kind::Atom)
                                                             {
                                                                 return place_atoms.count(x) == 0U;
                                                             }
                                                             for (const Expr* y : {x->a, x->b, x->c})
                                                             {
                                                                 if (has_atom(y))
                                                                 {
                                                                     return true;
                                                                 }
                                                             }
                                                             for (const Expr* y : x->args)
                                                             {
                                                                 if (has_atom(y))
                                                                 {
                                                                     return true;
                                                                 }
                                                             }
                                                             return false;
                                                         }};
        for (const Clause& c : s.invariants)
        {
            if (has_atom(c.expr))
            {
                err(c.loc,
                    "a permission atom in the invariant of a loop whose invariant holds an instance, or that holds a `fold` or an `unfold` (record 0070 item 11: no other carrier of heap memory; M8)");
            }
        }
        // Record 0070 item 11 (amended, M4.5f2 session 2, audit D item 1) and record 0076 item 23: a predicate loop carries nothing but its holders and an item-17 local that it names, so no other
        // CELL of an open scope is beside it (`predicate_loop_by_ref`, which the reader and the lowering read too): every address-taken variable, a structure or an array local (which
        // check_program requires to be marked) and an address-taken parameter's copy, declared anywhere in the function; or it is the entry function and the program has a global
        // variable of any kind (the entry function holds every global from `program_start`: a place of the loop)
        if (by_ref.kind == LoopRefKind::other_cell)
        {
            err(s.loc,
                "a loop whose invariant holds an instance, or that holds a `fold` or an `unfold`, in a function with the cell local '" +
                    by_ref.name +
                    "' (an address-taken variable, a structure or array local, or an address-taken parameter), which the loop would carry beside the instance (record 0070 item 11: M8)");
        }
        else if (by_ref.kind == LoopRefKind::refused)
        {
            err(s.loc, "a loop whose invariant holds an instance, or that holds a `fold` or an `unfold`, " +
                           by_ref.phrase + " (record 0076 item 23: M8)");
        }
        // Record 0075 item 9 (M4.6 Part C1): a string literal's group is one more carrier beside the instance: refused in a function that holds a literal (it names one or calls a holder) and in
        // the entry function of a program with literals (it holds every one from `program_start`)
        if (prog_.has_literals() && fn_ != nullptr)
        {
            const std::map<const Function*, std::vector<int>> holders {literal_holders(prog_)};
            if (holders.count(fn_) != 0U)
            {
                err(s.loc,
                    "a loop whose invariant holds an instance, or that holds a `fold` or an `unfold`, in a function that holds a string literal (it names one, calls a function that does, or is the entry function of a program with string literals), which the loop would carry beside the instance (record 0070 item 11, record 0075 item 9: M8)");
            }
        }
        // Record 0075 item 11 (M4.6 Part C2): a read-only block's group is the same kind of carrier: refused in a function that holds one (the entry function is refused below)
        if (prog_.has_read_only() && fn_ != nullptr && fn_ != prog_.entry())
        {
            const std::map<const Function*, std::vector<int>> holders {read_only_holders(prog_)};
            if (holders.count(fn_) != 0U)
            {
                err(s.loc,
                    "a loop whose invariant holds an instance, or that holds a `fold` or an `unfold`, in a function that holds a read-only block (it names one or calls a function that does), which the loop would carry beside the instance (record 0070 item 11, record 0075 item 9: M8)");
            }
        }
        if (fn_ == prog_.entry() && !prog_.globals().empty())
        {
            err(s.loc,
                "a loop whose invariant holds an instance, or that holds a `fold` or an `unfold`, in the entry function of a program with the global variable '" +
                    prog_.globals().front().c_name +
                    "', which the loop would carry beside the instance (record 0070 item 11: M8)");
        }
        bool owner {false};
        for (const auto& vp : fn_->locals())
        {
            owner = owner || vp->owning ||
                    (vp->type.is_struct() && vp->type.struct_type != nullptr &&
                     struct_has_owning_member(*vp->type.struct_type));
        }
        for (const Global& g : prog_.globals())
        {
            owner =
                owner || g.owning ||
                (g.type.is_struct() && g.type.struct_type != nullptr && struct_has_owning_member(*g.type.struct_type));
        }
        if (owner)
        {
            err(s.loc,
                "a loop whose invariant holds an instance, or that holds a `fold` or an `unfold`, in a program with an `owning` local or global, which the loop would carry beside the instance (record 0070 item 11: M8)");
        }
    }

    // The value `E` of a `pure` function holds no old value, atom, quantifier or write (record 0062 item 5; the encoder rejects each first).
    void pure_body_rules(const Function& f, const Expr& e)
    {
        const char* what {nullptr};
        switch (e.kind)
        {
            case Expr::Kind::Old:
                what = "an old value";
                break;
            case Expr::Kind::Atom:
                what = "a permission atom";
                break;
            case Expr::Kind::Forall:
            case Expr::Kind::Bound:
            case Expr::Kind::ForallArg:
                what = "a quantifier";
                break;
            case Expr::Kind::AssignE:
            case Expr::Kind::StoreE:
            case Expr::Kind::Comma:
            case Expr::Kind::Call:
                what = "a write or a call";
                break;
            case Expr::Kind::Result:
                what = "the result";
                break;
            // record 0069: an unfolding is the whole value of a getter (`unfolding_node`), an instance is its argument; neither stands inside a value
            case Expr::Kind::Unfolding:
                what = "an unfolding inside the value";
                break;
            case Expr::Kind::Instance:
                what = "an instance";
                break;
            case Expr::Kind::OldValue:
                what = "an old value";
                break;
            // record 0075 item 4: the ghost length of a string parameter is not part of a `pure` function's value
            case Expr::Kind::StrLen:
                what = "the ghost length of a string";
                break;
            // record 0074 items 3 and 11: a sequence expression stands in a `pure` body (its operands are walked below); listed so that the deny list names the kinds it admits
            case Expr::Kind::SeqEmpty:
            case Expr::Kind::SeqOne:
            case Expr::Kind::SeqLen:
            case Expr::Kind::SeqAt:
            case Expr::Kind::SeqCat:
            case Expr::Kind::SeqTake:
            case Expr::Kind::SeqDrop:
            case Expr::Kind::SeqEq:
                break;
            default:
                break;
        }
        if (what != nullptr)
        {
            err(e.loc, std::string("the value of the `pure` function '") + f.c_name + "' holds " + what +
                           " (record 0062 item 5)");
            return;
        }
        for (const Expr* x : {e.a, e.b, e.c})
        {
            if (x != nullptr)
            {
                pure_body_rules(f, *x);
            }
        }
        for (const Expr* x : e.args)
        {
            if (x != nullptr)
            {
                pure_body_rules(f, *x);
            }
        }
    }

    // The contract of a `pure` function (record 0062 items 3 and 5): the atoms of its `requires` are `reads(*p)` and `reads_range(p, n)` on a parameter of its own, each a top-level
    // conjunct (no guard), the count reading no memory; its `ensures` holds no atom and no old value; no parameter is marked or `restrict`.
    void pure_contract_rules(const Function& f)
    {
        for (const AtomSite& s : contract_atoms(f))
        {
            const Expr& a {*s.atom};
            if (is_getter(f))
            {
                err(a.loc, "an atom in the contract of the getter '" + f.c_name +
                               "' (record 0069 item 8: every atom of a getter's `requires` is an instance)");
                continue;
            }
            if (is_range_atom(a.atom) && !range_offset_is_zero(a))
            {
                err(a.loc, "a range atom at an offset in the contract of the `pure` function '" + f.c_name +
                               "' (record 0065 item 1: M8)");
            }
            if (s.in_ensures)
            {
                err(a.loc, "a permission atom in the `ensures` of the `pure` function '" + f.c_name +
                               "' (record 0062 item 3: M8)");
                continue;
            }
            if ((a.atom != AtomKind::Reads && a.atom != AtomKind::ReadsRange) || !s.guards.empty() || !s.path.empty() ||
                !s.via.empty() || a.a == nullptr || a.a->kind != Expr::Kind::Formal ||
                (a.b != nullptr && reads_heap(*a.b)))
            {
                err(a.loc,
                    "an atom in the `requires` of the `pure` function '" + f.c_name +
                        "' other than `reads(*p)` or `reads_range(p, n)` on a parameter as a top-level conjunct with a count that reads no memory (record 0062 item 3: M8, a place reached through a loaded pointer included)");
            }
        }
        for (const Clause& c : f.ensures_)
        {
            if (mentions_old(c.expr))
            {
                err(c.loc, "an old value in the `ensures` of the `pure` function '" + f.c_name +
                               "' (a function has one state; record 0062 item 3)");
            }
        }
        for (size_t k {0U}; k < f.params.size(); ++k)
        {
            if (f.params[k].init != InitMarker::None || f.params[k].is_restrict || f.params[k].not_invalidating)
            {
                err(f.params[k].loc, "parameter " + std::to_string(k + 1U) + " of the `pure` function '" + f.c_name +
                                         "' is marked, `restrict` or owning (record 0062 item 3: M8)");
            }
            if (any_row_param_type(f.params[k].type))
            {
                err(f.params[k].loc, "parameter " + std::to_string(k + 1U) + " of the `pure` function '" + f.c_name +
                                         "' is a pointer to a row (decision 0064 item 14: M8)");
            }
        }
    }

    static void collect_applications(const Expr* e, std::vector<const Function*>& out)
    {
        if (e == nullptr)
        {
            return;
        }
        if (e->kind == Expr::Kind::Apply && e->callee != nullptr)
        {
            out.push_back(e->callee);
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            collect_applications(x, out);
        }
        for (const Expr* x : e->args)
        {
            collect_applications(x, out);
        }
    }

    // The graph of applications over bodies and contracts (record 0062 items 5 and 10): no cycle but a function's application of itself in its own body.  A function that applies
    // itself in its `requires` or `ensures`, and every cycle of two or more functions, is refused (a cycle through a contract would escape the termination check, and the facts of item 8
    // would rest on themselves); the encoder rejects each first, so this is the backstop.
    void application_graph()
    {
        std::map<const Function*, std::set<const Function*>> edges;
        for (const Function& f : prog_.functions())
        {
            if (!f.pure)
            {
                continue;
            }
            std::vector<const Function*> from_body;
            std::vector<const Function*> from_contract;
            collect_applications(f.pure_body, from_body);
            for (const Clause& c : f.requires_)
            {
                collect_applications(c.expr, from_contract);
            }
            for (const Clause& c : f.ensures_)
            {
                collect_applications(c.expr, from_contract);
            }
            for (const Function* g : from_contract)
            {
                if (g == &f)
                {
                    err(f.loc, "the `pure` function '" + f.c_name +
                                   "' applies itself in its `requires` or `ensures` (record 0062 item 10: M8)");
                }
                edges[&f].insert(g);
            }
            for (const Function* g : from_body)
            {
                if (g != &f)
                {
                    edges[&f].insert(g);
                }
            }
        }
        std::map<const Function*, int> color; // 0 white, 1 on the stack, 2 done
        std::function<bool(const Function*)> cyclic {[&](const Function* f)
                                                     {
                                                         color[f] = 1;
                                                         for (const Function* g : edges[f])
                                                         {
                                                             if (g == f)
                                                             {
                                                                 continue; // reported above
                                                             }
                                                             if (color[g] == 1 || (color[g] == 0 && cyclic(g)))
                                                             {
                                                                 return true;
                                                             }
                                                         }
                                                         color[f] = 2;
                                                         return false;
                                                     }};
        for (const Function& f : prog_.functions())
        {
            if (f.pure && color[&f] == 0 && cyclic(&f))
            {
                err(f.loc, "the `pure` functions applying each other in a cycle through '" + f.c_name +
                               "' (record 0062 item 10: mutual recursion is M8's)");
                return;
            }
        }
    }

    const Program& prog_;
    std::unordered_set<const Function*> functions_;
    const Function* fn_ {nullptr};
    // record 0076 item 8: whether a `static` local is handed out (`handed_out`)
    std::map<const Global*, bool> handed_out_;
    // record 0076 item 19 (question 828): `static_address_leaks` and `called_functions`, once
    std::optional<std::map<const Global*, AddressLeak>> leaks_;
    std::set<const Function*> called_;
    std::set<int> declared_;
    // the AssignE, StoreE, Comma and Call nodes met in the current function (each may be reachable once)
    std::set<const Expr*> seen_effects_;
    // checking a loop invariant clause: a permission atom of a pointer variable is accepted (decision 0040 item 5)
    bool in_invariant_ {false};
    // the conditions of a loop's `CERASTES_KEEPS` are being checked (`keeps_clause`, which has checked its getter applications)
    bool in_keeps_ {false};
    // a loop's `decreases` (Ctx::Annot, memory read like an invariant's; decision 0064 item 10)
    bool in_loop_measure_ {false};
    // the `while`, `for` and `do` loops (not a `do ... while (0)`) around the statement being checked (`list_site_handover_in_loop`)
    int loop_depth_ {0};
    // the loops themselves, the innermost last (`list_site_handover_in_loop`, record 0073 item 14)
    std::vector<const Stmt*> loops_;
    // Record 0065 items 7 and 8 (M4.5e2, Part C0): a function's `decreases` or a loop's measure is being checked (`measure`): the new pointer forms are Part D's there
    bool in_measure_ {false};
    // record 0074 item 6: the chain of `expr` calls being made, root first (each node pushed on entry, popped on exit): the immediate parent of the node being checked is the one before the
    // last.  A structural test of a position, never a walk that an intervening node could fool
    std::vector<const Expr*> expr_path_;
    // Record 0065 items 7 and 8 (Part C0): the count, the offset, the index of an element read or a trailing quantifier argument of a CONTRACT is being checked: the new pointer forms are refused there
    bool in_count_ {false};
    // record 0075 item 4: the parameters whose string atom the `requires` has already walked (`cerastes_strlen` stands after its atom)
    std::set<int> str_seen_;
    // record 0078 item 12: the nodes of a result's string that `result_string_rules` has judged, for the current function
    std::set<const Expr*> result_string_seen_;
    // the invariant of a `do ... while (0)` loop is asserted once like a `check`: an application there takes the check form (owner, question 284)
    bool in_once_invariant_ {false};
    bool in_check_ {false}; // a `check` statement's expression (not C's `assert`): a quantifier may stand there
    // Record 0062 item 4: the body, `requires` and `ensures` of a `pure` function are being checked (a measure never is): an application may stand there
    bool apply_ok_ {false};
    // Record 0069 item 10: the application under a `cerastes_old_value` is being checked (its arguments are bare parameters; the result is not among them)
    bool in_old_value_ {false};
    // record 0070 items 10 to 12 (Part D): the loop whose invariants or measure are being walked, and the getter applications that stand alone as a measure (a loop's or a function's)
    const Stmt* inv_loop_ {nullptr};
    std::set<const Expr*> measure_getters_;
    // record 0061 (M4.5e1c part B): the quantifier whose body is being checked, the quantifiers at a positive position of a contract clause
    const Expr* cur_forall_ {nullptr};
    std::set<const Expr*> forall_ok_;
    // record 0086 item 8: those of `forall_ok_` in a position that the item opens (`mark_forall_positions`)
    std::set<const Expr*> forall_opened_;
    // record 0075 item 14 (question 597): the `Unary(Not, ...)` nodes that are the right operand of the `||` that is a read `pure` function's whole `ensures` clause and whose operand is a quantifier
    // (`negated_forall`), and the quantifier under the one such `!` that `expr` is walking (`forall_node` accepts it, once)
    std::set<const Expr*> neg_ok_nodes_;
    const Expr* accepted_neg_forall_ {nullptr};
    // Record 0069 item 4: the Instance nodes that stand where an instance may (the top-level `&&` conjuncts of the contract of a function with a body, and the `expr` of a
    // Fold or an Unfold in one); every other Instance that `expr` meets is refused
    std::set<const Expr*> instance_ok_;
    // record 0073 item 10: the functions on a cycle of calls, with their component (`call_cycles_of_program`)
    std::map<const Function*, int> cycles_;
    bool cycles_done_ {false};
    // the instances of a `fold` statement (record 0070 item 6: the only instance whose argument may be the null pointer constant)
    std::set<const Expr*> fold_instances_;
    // the instances of the inserted `unfold`s over a chain of links (record 0073 item 18): `instance_argument` reads the chain for these alone
    std::set<const Expr*> chain_instances_;
    // record 0077 item 10: the statements marked `at_head` that stand where one may (the first statements of a kept walk's body Block)
    std::set<const Stmt*> head_ok_;
    // record 0073 item 19: the statements with a condition that the walk of their block has judged
    std::set<const Stmt*> when_seen_;
    // record 0073 item 19: `holds_written_fold` of the body being walked
    bool written_fold_ {false};
    // Record 0070 item 8: the instance the `unfolding` being checked opens (an application in its value may stand on the nested instance)
    const Expr* unfolded_inst_ {nullptr};
    // Record 0069 item 1 (audit A1, should-fix 1): the predicates some Instance names; a predicate Function that none names is refused (an unread predicate is as before: the encoder
    // makes no Function for it)
    std::set<const Function*> named_predicates_;
    // the program declares a list predicate (record 0071 item 2): the loops over predicates are Part C's
    bool has_list_predicate_ {false};
    // Record 0069 item 4 (its calls stand alone): the Call nodes that are the whole of a statement's value (see `mark_alone`)
    std::set<const Expr*> call_alone_ok_;
    // record 0076 item 17: the `AddrOf` nodes of a body that are an argument for a parameter whose contract holds an instance over its place, and every `AddrOf` node of the body
    std::set<const Expr*> address_arguments_;
    std::vector<const Expr*> addresses_seen_;
    // record 0076 item 23: the ids of the function's item-17 locals (`place_argument_locals`), the cells a predicate loop's instance may stand over
    std::set<int> place_locals_;
    // the GlobalAddr nodes that stand under a Deref or an Atom of a contract: where a `static` local's address may
    // appear (its implicit atom; decision 0041 items 7, 12)
    std::set<const Expr*> ok_globals_;
    // the MemberAddr nodes that stand in the place of a Deref or an Atom of a contract (decision 0043 item 9)
    std::set<const Expr*> ok_members_;
    // the `AddrOf` nodes of array locals that stand as the base of an ElemAddr (decision 0059 item 4)
    std::set<const Expr*> array_addr_ok_;
    // the arguments of the quantifier `forall_node` is checking that `array_argument` admits
    std::set<const Expr*> forall_array_args_;
    // the ElemAddr nodes that are the operand of a Deref in a contract (record 0060 item 5: `p[e]` is a read there, `&p[e]` is not)
    std::set<const Expr*> contract_elem_ok_;
    // the ElemAddr nodes on the address chain of a Deref in any position (`p[e]`, `p[e].x`, `p[e][f]`): the place of a READ, which record 0065 item 7's value-form rules do not touch
    std::set<const Expr*> read_places_;
    // the ElemAddr nodes that are the base of a member step (`&p[e].x`): the address of a member, no element address as a value
    std::set<const Expr*> member_steps_;
    // the ElemAddr nodes of a pointer parameter to structures that stand under member steps in the place of a read in a contract (`p[e].x`, decision 0064 item 7)
    std::set<const Expr*> contract_struct_elem_ok_;
    // record 0082 item 2: the MemberAddr nodes of the reads of an element's member that the `Deref` rule admitted under a quantifier's binder
    std::set<const Expr*> forall_member_steps_;
    // the same in a loop invariant or measure: the ElemAddr nodes of a local pointer to structures under member steps (`p[e].x`, decision 0064 item 10)
    std::set<const Expr*> loop_struct_elem_ok_;
    std::unordered_set<const StructType*> structs_; // the program's struct types
    // the struct-typed nodes a consumer allows (call argument, return, struct Store, expression statement, Field
    // operand; decision 0044 item 2)
    std::set<const Expr*> struct_pos_;
    // the struct StoreE nodes of a compound literal's object: `Comma(StoreE(&cl, Aggregate), &cl)` (decision 0044 item
    // 7)
    std::set<const Expr*> literal_stores_;
    // the struct-typed nodes that are the operand of a Field (or of an Old under one) in a contract: a Formal, the
    // Result or an Old may stand there
    std::set<const Expr*> field_base_;
    // the address nodes of the stores being checked: a compound store's Deref shares its address (0039 item 5)
    std::set<const Expr*> shared_addrs_;
    struct Target
    {
        int id;
        bool is_loop;
    };
    std::set<int> jump_ids_;
    std::vector<Target> targets_; // the loops and switches around the statement being checked, innermost last
    std::vector<std::set<int>> scopes_;
    // checking a function's measure, a constant or a case value: no pointer node (a contract clause or a loop's
    // invariant or measure may hold some, decisions 0037 and 0038)
    bool no_ptr_ {false};
    int old_depth_ {0}; // inside an `Old`
    std::vector<Diag> diags_;
};

} // namespace

std::vector<Diag> check_program(const Program& program)
{
    return Checker(program).run();
}

std::vector<const Clause*> type_clauses(const Function& f, const std::vector<Clause>& clauses)
{
    std::vector<const Clause*> implicit;
    // `check_program` has reported whatever `split_implicit` would report here
    std::vector<const Clause*> rest {
        FnRules::split_implicit(f, clauses, implicit, true, [](const SrcLoc&, const std::string&) {})};
    rest.erase(std::remove_if(rest.begin(), rest.end(),
                              [](const Clause* c)
                              {
                                  return c->fn_nonnull;
                              }),
               rest.end());
    return rest;
}

namespace {

// One statement as the pre-order walk of goto_problems sees it.
struct GotoWalk
{
    struct Pos
    {
        const Stmt* block;
        size_t index;
    };
    struct Info
    {
        const Stmt* stmt {nullptr};
        int order {0};
        // the enclosing Blocks, outermost first, with the index of the child holding the statement
        std::vector<Pos> path;
        const Stmt* parent_block {nullptr}; // Label: the Block it is a direct statement of (null: not direct)
        size_t index {0U};
    };
    std::vector<Info> gotos;
    std::vector<Info> labels;
    std::vector<Pos> path;
    int counter {0};

    void walk(const Stmt* s, const Stmt* parent_block, size_t index)
    {
        if (s == nullptr)
        {
            return;
        }
        const int order {counter++};
        if (s->kind == Stmt::Kind::Goto || s->kind == Stmt::Kind::Label)
        {
            Info i;
            i.stmt = s;
            i.order = order;
            i.path = path;
            i.parent_block = parent_block;
            i.index = index;
            (s->kind == Stmt::Kind::Goto ? gotos : labels).push_back(std::move(i));
        }
        switch (s->kind)
        {
            case Stmt::Kind::Block:
                for (size_t k {0U}; k < s->stmts.size(); ++k)
                {
                    path.push_back(Pos {s, k});
                    walk(s->stmts[k], s, k);
                    path.pop_back();
                }
                break;
            case Stmt::Kind::If:
                walk(s->then_body, nullptr, 0U);
                walk(s->else_body, nullptr, 0U);
                break;
            case Stmt::Kind::While:
                walk(s->body, nullptr, 0U);
                walk(s->step, nullptr, 0U);
                break;
            case Stmt::Kind::Switch:
                walk(s->body, nullptr, 0U);
                break;
            case Stmt::Kind::Decl:
            case Stmt::Kind::Assign:
            case Stmt::Kind::ExprStmt:
            case Stmt::Kind::Return:
            case Stmt::Kind::Check:
            case Stmt::Kind::Case:
            case Stmt::Kind::Break:
            case Stmt::Kind::Continue:
            case Stmt::Kind::Goto:
            case Stmt::Kind::Label:
            case Stmt::Kind::Store:
            case Stmt::Kind::ArrayZero:
            case Stmt::Kind::ArrayCopy:
            case Stmt::Kind::Fold:
            case Stmt::Kind::Unfold:
            case Stmt::Kind::GhostDecl:
            case Stmt::Kind::GhostAssign:
            case Stmt::Kind::GhostCall: // record 0074 item 16: no label, jump or declaration
            case Stmt::Kind::GiveBack:
                break;
        }
    }
};

} // namespace

std::vector<GotoProblem> goto_problems(const Function& f)
{
    std::vector<GotoProblem> out;
    if (f.body == nullptr)
    {
        return out;
    }
    GotoWalk w;
    w.walk(f.body, nullptr, 0U);
    for (const GotoWalk::Info& g : w.gotos)
    {
        const GotoWalk::Info* target {nullptr};
        for (const GotoWalk::Info& l : w.labels)
        {
            if (l.stmt->jump_id == g.stmt->jump_id)
            {
                target = &l;
                break;
            }
        }
        GotoProblem p;
        p.go = g.stmt;
        if (target == nullptr)
        {
            p.kind = GotoProblem::Kind::no_label;
            out.push_back(std::move(p));
            continue;
        }
        p.label = target->stmt->label_name;
        bool accepted {false};
        if (target->parent_block != nullptr)
        {
            for (const GotoWalk::Pos& pos : g.path)
            {
                if (pos.block != target->parent_block || target->index <= pos.index)
                {
                    continue;
                }
                const Stmt* skipped {nullptr};
                for (size_t k {pos.index + 1U}; k < target->index && skipped == nullptr; ++k)
                {
                    const Stmt* c {pos.block->stmts[k]};
                    // a frozen local's declaration counts with or without an initializer: the freeze stands behind it (record 0078 item 2)
                    if (c != nullptr && ((c->kind == Stmt::Kind::Decl &&
                                          (c->expr != nullptr || (c->var != nullptr && c->var->frozen))) ||
                                         c->kind == Stmt::Kind::GhostDecl))
                    {
                        skipped =
                            c; // a ghost local's declaration is a declaration with an initializer (record 0074 item 15)
                    }
                }
                if (skipped != nullptr)
                {
                    p.kind = GotoProblem::Kind::skips_declaration;
                    p.variable = skipped->var != nullptr ? skipped->var->name : "";
                    out.push_back(p);
                }
                accepted = true; // handled: either fine or reported as skips_declaration
                break;
            }
        }
        if (accepted)
        {
            continue;
        }
        p.kind = target->order < g.order ? GotoProblem::Kind::backward : GotoProblem::Kind::enters;
        out.push_back(std::move(p));
    }
    return out;
}

namespace {

// The sequencing rule (decision 0020 item 4; the comment at SequenceProblem in vir.h): the objects each operand writes and reads.  An object
// is a local (key: its var id; a cell by name counts as its variable, and `*&x` is `x`) or, decision 0039 item 3, `*v` for a pointer variable
// `v` as written, whether or not the full expression also writes `v` (key: -(id + 1), one object per `v`).
struct Wr
{
    std::map<int, const Expr*> w;  // object -> an AssignE or StoreE writing it, anywhere inside
    std::map<int, const Expr*> wu; // the same for the writes no sequence point shields from the expression's value
    std::set<int> r;               // objects read
};

class Sequencer
{
public:
    explicit Sequencer(const Function& f) : f_(f) {}

    std::vector<SequenceProblem> run()
    {
        if (f_.body != nullptr)
        {
            stmt(f_.body);
        }
        return std::move(out_);
    }

private:
    // An object key: a local's id (>= 0), or, for the place `*v`, `**v`, ... of a pointer variable `v` (decision 0039 item 3, 0040 A8: each depth is its
    // own object), `-(id + 1) - stride * (depth - 1)`.
    static constexpr int kDepthStride {1 << 20U};
    static int deref_key(int var_id, int depth)
    {
        return -(var_id + 1) - kDepthStride * (depth - 1);
    }
    // A global or `static` local (decision 0041 item 11) is its own object: key `kGlobalKeyBase + id`, above every local's id; a Wr map and the reports
    // decode it through `gnames_`, which `expr` fills when it meets the GlobalAddr (every access to the object contains one).
    static constexpr int kGlobalKeyBase {1 << 28U};

    // A MEMBER object (decision 0043 item 12): a leaf or a nested struct of a struct place, keyed by its base object's key (`s` for the struct local, `*v` for
    // the pointer variable `v`, ...) and the member path, so `s.x` and `s.y` are two objects and `s.x` twice is one.  Keys are interned above every other
    // kind (`kMemberKeyBase + n`, n the order of first sight); `mnames_` spells them.  An address with no object (any other root) has none: lowering's
    // path-precise check covers it.
    static constexpr int kMemberKeyBase {1 << 29U};
    int member_key(int base, const std::vector<int>& path, const std::string& text)
    {
        const auto it {member_keys_.find({base, path})};
        if (it != member_keys_.end())
        {
            return it->second;
        }
        const int key {kMemberKeyBase + static_cast<int>(member_keys_.size())};
        member_keys_.emplace(std::make_pair(base, path), key);
        mnames_[key] = text;
        return key;
    }

    void report(const Expr* at, int var_id)
    {
        if (!reported_.insert({at, var_id}).second)
        {
            return;
        }
        const auto& ls {f_.locals()};
        if (var_id >= kMemberKeyBase)
        {
            const auto m {mnames_.find(var_id)};
            out_.push_back(SequenceProblem {at, m != mnames_.end() ? m->second : "?"});
            return;
        }
        if (var_id >= kGlobalKeyBase)
        {
            const auto g {gnames_.find(var_id)};
            out_.push_back(SequenceProblem {at, g != gnames_.end() ? g->second : "?"});
            return;
        }
        int id {var_id};
        int depth {0};
        if (var_id < 0)
        { // `*v`, `**v`, ...: the pointer variable's id and the depth
            const int m {-var_id - 1};
            id = m % kDepthStride;
            depth = m / kDepthStride + 1;
        }
        std::string name {static_cast<size_t>(id) < ls.size() ? ls[static_cast<size_t>(id)]->name : "?"};
        name.insert(0U, static_cast<size_t>(depth), '*');
        out_.push_back(SequenceProblem {at, name});
    }

    // The object a place `*addr` is: `x` for `&x`, `*v` for a pointer variable `v` as written (decision 0039 item 3, audit S9), and `**v`, `***v`, ... when
    // the address is itself a read through `v` (`addr` = `*v`, `**v`: decision 0040, P62 A8); none for any other address (the path-precise check of
    // lowering covers it).
    // The key path of the element `x` = ElemAddr of a NAMED array (a local, a global, an array member: decision 0059 item 9, 0063 item 11): the array's own key `*base` and the steps
    // `{-2, c}` (a constant index) or `{-3, id}` (a local index).  Decision 0064 item 11: the same for an element of an array of structures; a pointer base has no key (lowering's
    // path-precise row decides).  False for anything else.
    bool elem_key(const Expr* x, int* base, std::vector<int>* path)
    {
        while (x != nullptr && x->kind == Expr::Kind::ReportAt)
        {
            x = x->a;
        }
        if (x == nullptr || x->kind != Expr::Kind::ElemAddr)
        {
            return false;
        }
        if (x->elem_form == ElemForm::Sub)
        {
            return false; // record 0065 item 2: `a - i` is the slot `-i`; the key's constant or local index is the offset's sign, so lowering's path-precise row decides
        }
        const Expr* b {x->a};
        const Expr* index {x->b};
        while (index != nullptr && index->kind == Expr::Kind::ReportAt)
        {
            index = index->a;
        }
        // decision 0063 item 11: the element of a global or `static` array by name is its own object (`g[0]` and `g[1]` differ), keyed by the global's key
        const bool global_base {b != nullptr && b->kind == Expr::Kind::GlobalAddr && b->global != nullptr};
        // decision 0063 item 11 (part C): the element of an array member is its own object, keyed by the member object (the structure's base object and the member path)
        const bool member_base {b != nullptr && b->kind == Expr::Kind::MemberAddr};
        // decision 0064 item 11 (Part E, slice 1): the cell `m[i][j]` of a named array of arrays is keyed by the row's key and then its own index (EVERY index is in the key: two cells of one
        // matrix with one index equal differ), so that `m[1][2]` and `m[1][3]` are two objects and `m[1][2]` named twice with a write is `unsequenced_modification`
        const bool named_row {b != nullptr && b->kind == Expr::Kind::ElemAddr && named_local_row(b)};
        if (b == nullptr || index == nullptr ||
            (!global_base && !member_base && !named_row && (b->kind != Expr::Kind::AddrOf || b->var == nullptr)))
        {
            return false;
        }
        std::vector<int> steps;
        if (index->kind == Expr::Kind::Const && index->type.is_int() && dec::valid(index->value) &&
            index->value.size() < 9U)
        {
            steps = {-2, std::stoi(index->value)};
        }
        else if (index->kind == Expr::Kind::Local && index->var != nullptr)
        {
            steps = {-3, index->var->id};
        }
        else
        {
            return false;
        }
        if (named_row)
        {
            int row_obj {0};
            std::vector<int> row_path;
            if (!elem_key(b, &row_obj, &row_path))
            {
                return false; // the row's own index has no key: the path-precise row of lowering decides
            }
            row_path.insert(row_path.end(), steps.begin(), steps.end());
            *base = row_obj;
            *path = std::move(row_path);
            return true;
        }
        if (member_base)
        {
            std::vector<int> mpath;
            const Expr* root {member_root(b, &mpath)};
            int obj {0};
            if (mpath.empty())
            {
                return false;
            }
            if (root != nullptr && root->kind == Expr::Kind::ElemAddr)
            {
                // decision 0064 item 11 (Part E, slice 3e; question 378): the cell `v[i].a[j]` of an array member of an element of a named array (or `p->v[i].a[j]`): the element's key (the array's
                // object and its index step), then the member path, then the cell's own index.  A non-constant, non-local index of the element has no key: lowering's row decides
                std::vector<int> prefix;
                if (!elem_key(root, &obj, &prefix))
                {
                    return false;
                }
                mpath.insert(mpath.begin(), prefix.begin(), prefix.end());
            }
            else if (!object_of_root(root, &obj))
            {
                return false;
            }
            mpath.insert(mpath.end(), steps.begin(), steps.end());
            *base = obj;
            *path = std::move(mpath);
            return true;
        }
        *base = global_base ? kGlobalKeyBase + b->global->id : b->var->id;
        *path = std::move(steps);
        return true;
    }

    bool object_of(const Expr* addr, int* key)
    {
        // An element `a[i]` of an array local whose index is a constant or a local read, named as written (decision 0059 item 9): the array's id and the index.  Two
        // accesses with the same key name one element; any other index has no key (lowering's path-precise row decides).
        {
            const Expr* x {addr};
            while (x != nullptr && x->kind == Expr::Kind::ReportAt)
            {
                x = x->a;
            }
            if (x != nullptr && x->kind == Expr::Kind::ElemAddr)
            {
                int base {0};
                std::vector<int> path;
                if (!elem_key(x, &base, &path))
                {
                    return false;
                }
                *key = member_key(base, path, place_text(*x));
                return true;
            }
        }
        // A member place `&s.x`, `&p->x`, `&s.t.x`: the base object of the root (as below, for the address the MemberAddrs stand on) and the member path.  Decision 0064 item 11: a member
        // of an element of a named array (`v[i].x`, `v[i].t.x`) is the element's key and the member steps.
        std::vector<int> path;
        const Expr* root {member_root(addr, &path)};
        if (root != addr)
        {
            int base {0};
            if (path.empty())
            {
                return false;
            }
            if (root != nullptr && root->kind == Expr::Kind::ElemAddr)
            {
                std::vector<int> prefix;
                if (!elem_key(root, &base, &prefix))
                {
                    return false;
                }
                path.insert(path.begin(), prefix.begin(), prefix.end());
            }
            else if (!object_of_root(root, &base))
            {
                return false;
            }
            *key = member_key(base, path, place_text(*addr));
            return true;
        }
        return object_of_root(addr, key);
    }

    static bool object_of_root(const Expr* addr, int* key)
    {
        int depth {0}; // the reads through the variable that the address is made of
        for (;;)
        {
            while (addr != nullptr && addr->kind == Expr::Kind::ReportAt)
            {
                addr = addr->a;
            }
            if (addr == nullptr)
            {
                return false;
            }
            if (addr->kind == Expr::Kind::Deref && depth < 16)
            {
                ++depth;
                addr = addr->a;
                continue;
            }
            break;
        }
        if (addr->kind == Expr::Kind::GlobalAddr && depth == 0 && addr->global != nullptr)
        { // `g`; `*gp` through a pointer global is the path-precise check
            *key = kGlobalKeyBase + addr->global->id;
            return true;
        }
        if (addr->var == nullptr)
        {
            return false;
        }
        if (addr->kind == Expr::Kind::AddrOf && depth == 0)
        {
            *key = addr->var->id;
            return true;
        }
        if (addr->kind == Expr::Kind::Local && addr->var->type.is_ptr())
        {
            *key = deref_key(addr->var->id, depth + 1);
            return true;
        }
        return false;
    }

    // Two unsequenced operands: a write of one meets a write or a read of the other.
    void pair(const Wr& p, const Wr& q)
    {
        for (const auto& [id, node] : p.w)
        {
            const auto qw {q.w.find(id)};
            if (qw != q.w.end())
            {
                report(qw->second, id);
            }
            else if (q.r.count(id) != 0U)
            {
                report(node, id);
            }
        }
        for (const auto& [id, node] : q.w)
        {
            if (p.r.count(id) != 0U && p.w.count(id) == 0U)
            {
                report(node, id);
            }
        }
    }

    static void absorb(Wr& into, const Wr& from, bool shielded)
    {
        for (const auto& [id, node] : from.w)
        {
            into.w.emplace(id, node);
        }
        for (const auto& id : from.r)
        {
            into.r.insert(id);
        }
        if (!shielded)
        {
            for (const auto& [id, node] : from.wu)
            {
                into.wu.emplace(id, node);
            }
        }
    }

    Wr expr(const Expr* e)
    {
        Wr out;
        if (e == nullptr)
        {
            return out;
        }
        switch (e->kind)
        {
            case Expr::Kind::Const:
            case Expr::Kind::Formal:
            case Expr::Kind::StrLen: // record 0075 item 4: an annotation's term (a leaf)
            case Expr::Kind::Result:
            case Expr::Kind::Atom:
            // record 0078 item 12: an annotation's terms over the result and a parameter's ghost length, leaves of this walk
            case Expr::Kind::StrResult:
            case Expr::Kind::StrRest:
                break; // an atom is contract-only
            case Expr::Kind::Null:
            case Expr::Kind::AddrOf:
            case Expr::Kind::LiteralAddr: // record 0075 item 8: a constant address, no access
                break;                    // an address is no access to the object (decision 0032)
            // an address of a member is no access to it either; the operand's own reads and writes count (`(*pp)->x`,
            // `(p = q)->x`)
            case Expr::Kind::MemberAddr:
                absorb(out, expr(e->a), false);
                break;
            // Decision 0059 item 9, M4.5e1a part A: the operands are unsequenced siblings.  check_program (Checker::expr) refuses the node itself, so no
            // program that reaches the encoder's walk holds one; part B adds the element keys.
            // Decision 0063 (M4.5e1e1 part A): an element of a struct VALUE's array member, the same two unsequenced operands (the value, the index); refused by
            // check_program until part E
            case Expr::Kind::ElemAddr:
            case Expr::Kind::ElemValue:
            // record 0065 item 4: the two pointers of a difference are unsequenced operands, as an element's base and index are
            case Expr::Kind::PtrDiff:
            {
                const Wr base {expr(e->a)};
                const Wr index {expr(e->b)};
                pair(base, index);
                absorb(out, base, false);
                absorb(out, index, false);
                break;
            }
            // Record 0061 item 5, M4.5e1c part A: check_program refuses both nodes, so none reaches this walk.  The body's accesses are the
            // quantifier's own (a read or write inside it counts as the site's), the bound variable touches no object.
            case Expr::Kind::Forall:
                for (const Expr* x : e->args)
                {
                    absorb(out, expr(x), false);
                }
                absorb(out, expr(e->a), false);
                break;
            case Expr::Kind::Bound:
            case Expr::Kind::ForallArg:
                break;
            // record 0069: an instance of a `fold` or an `unfold` reads its pointer variable and nothing else (it is no access of C's)
            case Expr::Kind::Instance:
                absorb(out, expr(e->a), false);
                break;
            // record 0069 items 8 and 10: the operands of an `unfolding` and of an `old_value` (contract-only nodes, refused in code by `expr`)
            case Expr::Kind::Unfolding:
                absorb(out, expr(e->a), false);
                absorb(out, expr(e->b), false);
                break;
            case Expr::Kind::OldValue:
                absorb(out, expr(e->a), false);
                break;
            // record 0074 item 11 (Part A1): a sequence expression stands in annotations only (item 3), so it reaches here never; its operands are unsequenced siblings, like a
            // non-lazy `Binary`'s (`SeqEmpty` has none)
            case Expr::Kind::SeqEmpty:
            case Expr::Kind::SeqOne:
            case Expr::Kind::SeqLen:
            case Expr::Kind::SeqAt:
            case Expr::Kind::SeqCat:
            case Expr::Kind::SeqTake:
            case Expr::Kind::SeqDrop:
            case Expr::Kind::SeqEq:
            {
                const Wr a {expr(e->a)};
                const Wr b {expr(e->b)};
                pair(a, b);
                absorb(out, a, false);
                absorb(out, b, false);
                break;
            }
            case Expr::Kind::GlobalAddr:
                if (e->global != nullptr)
                {
                    gnames_[kGlobalKeyBase + e->global->id] = e->global->c_name;
                }
                break;
            case Expr::Kind::Deref:
            {
                // A compound store's value reads a Deref that shares the store's address node: the address counts once (decision 0039 item 5).
                if (shared_.count(e->a) == 0U)
                {
                    absorb(out, expr(e->a), false);
                }
                int key {0};
                if (object_of(e->a, &key))
                {
                    out.r.insert(key);
                }
                break;
            }
            case Expr::Kind::Local:
                if (e->var != nullptr)
                {
                    out.r.insert(e->var->id);
                }
                break;
            case Expr::Kind::Old:
            case Expr::Kind::Unary:
            case Expr::Kind::Convert:
            case Expr::Kind::ToBool:
            case Expr::Kind::BoolToInt:
            case Expr::Kind::ReportAt:
            case Expr::Kind::Field: // a member of a struct value inherits the value's accesses (decision 0044 item 5)
                absorb(out, expr(e->a), false);
                break;
            case Expr::Kind::Aggregate:
            {
                // The leaves of an aggregate are unsequenced siblings (decision 0044 item 5), like the arguments of a call but with no sequence point after them.
                std::vector<Wr> leaves;
                for (const Expr* a : e->args)
                {
                    leaves.push_back(expr(a));
                }
                for (size_t i {0U}; i < leaves.size(); ++i)
                {
                    for (size_t j {i + 1U}; j < leaves.size(); ++j)
                    {
                        pair(leaves[i], leaves[j]);
                    }
                }
                for (const Wr& a : leaves)
                {
                    absorb(out, a, false);
                }
                break;
            }
            case Expr::Kind::Binary:
            {
                const Wr a {expr(e->a)};
                const Wr b {expr(e->b)};
                const bool lazy {e->bop == BinaryOp::LAnd || e->bop == BinaryOp::LOr};
                if (!lazy)
                {
                    pair(a, b);
                }
                absorb(out, a, lazy); // the first operand of && and || is sequenced before the value of the whole
                absorb(out, b, false);
                break;
            }
            case Expr::Kind::Cond:
            {
                const Wr c {expr(e->a)};
                const Wr x {expr(e->b)};
                const Wr y {expr(e->c)}; // the arms are not checked against each other: at most one runs
                absorb(out, c, true);
                absorb(out, x, false);
                absorb(out, y, false);
                break;
            }
            case Expr::Kind::Comma:
            {
                const Wr a {expr(e->a)};
                const Wr b {expr(e->b)};
                absorb(out, a, true);
                absorb(out, b, false);
                break;
            }
            // Record 0062 item 5, part A: check_program refuses the node, so none reaches this walk.  An application is a value of its arguments, which are
            // unsequenced siblings like a call's, with no sequence point after them (it writes nothing; what it reads is the callee's own places, part B's key).
            case Expr::Kind::Apply:
            {
                std::vector<Wr> args;
                for (const Expr* a : e->args)
                {
                    args.push_back(expr(a));
                }
                for (size_t i {0U}; i < args.size(); ++i)
                {
                    for (size_t j {i + 1U}; j < args.size(); ++j)
                    {
                        pair(args[i], args[j]);
                    }
                }
                for (const Wr& a : args)
                {
                    absorb(out, a, false);
                }
                break;
            }
            case Expr::Kind::Call:
            {
                std::vector<Wr> args;
                for (const Expr* a : e->args)
                {
                    args.push_back(expr(a));
                }
                for (size_t i {0U}; i < args.size(); ++i)
                {
                    for (size_t j {i + 1U}; j < args.size(); ++j)
                    {
                        pair(args[i], args[j]);
                    }
                }
                for (const Wr& a : args)
                {
                    absorb(out, a, true); // a call is a sequence point after its arguments
                }
                break;
            }
            case Expr::Kind::AssignE:
            {
                const Wr a {expr(e->a)};
                if (e->var != nullptr)
                {
                    const auto hit {a.wu.find(e->var->id)};
                    if (hit != a.wu.end())
                    {
                        report(hit->second, e->var->id); // a write of the target inside the stored value
                    }
                }
                absorb(out, a, false);
                if (e->var != nullptr)
                {
                    out.w[e->var->id] = e;
                    out.wu[e->var->id] = e;
                }
                break;
            }
            case Expr::Kind::StoreE:
            {
                // `*c := a` as a value: the address and the stored value are unsequenced operands (as for Stmt::Store); a write of the target
                // object inside the stored value is a conflict; the node writes the object `*c` (when it is one).
                const Wr ad {expr(e->c)};
                shared_.insert(e->c);
                const Wr v {expr(e->a)};
                shared_.erase(e->c);
                pair(ad, v);
                int key {0};
                const bool obj {object_of(e->c, &key)};
                if (obj)
                {
                    const auto hit {v.wu.find(key)};
                    if (hit != v.wu.end())
                    {
                        report(hit->second, key);
                    }
                }
                absorb(out, ad, false);
                absorb(out, v, false);
                if (obj)
                {
                    out.w[key] = e;
                    out.wu[key] = e;
                }
                break;
            }
        }
        return out;
    }

    // A struct Store writes every leaf of its destination (decision 0044 item 5): a write of any of those objects inside the stored value is a conflict.
    void struct_store_leaves(const Expr* addr, const Wr& v)
    {
        if (addr == nullptr || !addr->type.is_ptr() || addr->type.pointee == nullptr ||
            !addr->type.pointee->is_struct() || addr->type.pointee->struct_type == nullptr)
        {
            return;
        }
        std::vector<int> path;
        const Expr* root {member_root(addr, &path)};
        int base {0};
        if (root != nullptr && root->kind == Expr::Kind::ElemAddr)
        {
            // decision 0064 items 4 and 11 (audit round 1, issue 9): the destination is an element of a named array of structures, or a member of one (`v[i] = f();`,
            // `v[i].t = f();`): its leaves are the element's key steps, the member steps and the leaf's own
            std::vector<int> prefix;
            if (!elem_key(root, &base, &prefix))
            {
                return;
            }
            path.insert(path.begin(), prefix.begin(), prefix.end());
        }
        else if (!object_of_root(root, &base))
        {
            return;
        }
        // Only objects some access has already named have a key (member_key interns on sight), and only those can be written inside the value.
        for (const StructLeaf& l : struct_object_leaves(*addr->type.pointee->struct_type))
        {
            std::vector<int> leaf_path {path};
            leaf_path.insert(leaf_path.end(), l.path.begin(), l.path.end());
            if (l.array)
            {
                // decision 0063 items 11 and 13: an array leaf is written element by element; an element is its own object, keyed `{leaf path, -2, i}` or `{leaf path, -3, variable}`.
                // Decision 0064 items 4 and 11 (audit round 1, issue 9): for an array member of structures or arrays (`aggregate_element`) every object below that member is such an
                // element, or a leaf of one, keyed by the member's path, an index step and the steps after it (`{leaf path, -2, i, member...}`), so the keys are matched by the prefix: a
                // store of the structure writes every one of them.  For an array of scalars the key is exactly `{leaf path, -2 or -3, i}`, as before.
                for (const auto& [mk, key] : member_keys_)
                {
                    if (mk.first != base || mk.second.size() < leaf_path.size() + 2U ||
                        (!l.aggregate_element && mk.second.size() != leaf_path.size() + 2U) ||
                        !std::equal(leaf_path.begin(), leaf_path.end(), mk.second.begin()) ||
                        (mk.second[leaf_path.size()] != -2 && mk.second[leaf_path.size()] != -3))
                    {
                        continue;
                    }
                    const auto hit {v.wu.find(key)};
                    if (hit != v.wu.end())
                    {
                        report(hit->second, key);
                    }
                }
                continue;
            }
            const auto it {member_keys_.find({base, leaf_path})};
            if (it == member_keys_.end())
            {
                continue;
            }
            const auto hit {v.wu.find(it->second)};
            if (hit != v.wu.end())
            {
                report(hit->second, it->second);
            }
        }
    }

    // A plain store of `value` to `target` (an Assign or a Decl).
    void store(const Var* target, const Expr* value)
    {
        const Wr v {expr(value)};
        if (target == nullptr)
        {
            return;
        }
        const auto hit {v.wu.find(target->id)};
        if (hit != v.wu.end())
        {
            report(hit->second, target->id);
        }
    }

    void stmt(const Stmt* s)
    {
        if (s == nullptr)
        {
            return;
        }
        switch (s->kind)
        {
            case Stmt::Kind::Decl:
            case Stmt::Kind::Assign:
                if (s->expr != nullptr)
                {
                    store(s->var, s->expr);
                }
                break;
            case Stmt::Kind::ExprStmt:
            case Stmt::Kind::Return:
            case Stmt::Kind::Check:
            // record 0069: the instance of a `fold` or an `unfold`
            case Stmt::Kind::Fold:
            case Stmt::Kind::Unfold:
                expr(s->expr);
                break;
            // record 0074 item 15 (Part G): an annotation expression (`Ctx::Annot` refuses every write in it); the ghost variable is written, no object of the sequencing rule
            case Stmt::Kind::GhostDecl:
            case Stmt::Kind::GhostAssign:
                expr(s->expr);
                break;
            // record 0074 item 16 (Part L): a lemma call's arguments are annotation expressions (no write exists in them): its operands are unsequenced siblings like any call's
            case Stmt::Kind::GhostCall:
                expr(s->expr);
                break;
            case Stmt::Kind::GiveBack:
                break;
            case Stmt::Kind::Store:
            {
                // `*addr = value`: the two are unsequenced operands (decision 0032 item 9), as the operands of a Binary are, so `*p = (p = q, 1)`
                // is a conflict like any other Viper-local one; and the stored value may not write a local the address reads.
                const Wr a {expr(s->addr)};
                // a compound store's value reads a Deref sharing the address node (decision 0039 item 5)
                shared_.insert(s->addr);
                const Wr v {expr(s->expr)};
                shared_.erase(s->addr);
                pair(a, v);
                int key {0};
                if (object_of(s->addr, &key))
                { // the target object: a write of it inside the stored value is a conflict (`*p = (*p)++`)
                    const auto hit {v.wu.find(key)};
                    if (hit != v.wu.end())
                    {
                        report(hit->second, key);
                    }
                }
                struct_store_leaves(s->addr, v);
                break;
            }
            // Decision 0063 (M4.5e1e1 part A; refused by check_program until parts C and E): the two addresses are unsequenced operands like a Store's; the
            // element keys of the written array are part B's and part C's
            case Stmt::Kind::ArrayZero:
            case Stmt::Kind::ArrayCopy:
            {
                const Wr a {expr(s->addr)};
                const Wr v {expr(s->expr)};
                pair(a, v);
                break;
            }
            case Stmt::Kind::If:
                expr(s->expr);
                stmt(s->then_body);
                stmt(s->else_body);
                break;
            case Stmt::Kind::While:
                expr(s->expr);
                stmt(s->body);
                stmt(s->step);
                break;
            case Stmt::Kind::Switch:
                expr(s->expr);
                stmt(s->body);
                break;
            case Stmt::Kind::Block:
                for (const Stmt* c : s->stmts)
                {
                    stmt(c);
                }
                break;
            case Stmt::Kind::Case:
            case Stmt::Kind::Break:
            case Stmt::Kind::Continue:
            case Stmt::Kind::Goto:
            case Stmt::Kind::Label:
                break;
        }
    }

    const Function& f_;
    // the address nodes of the stores being walked: their Deref reads count the address once
    std::set<const Expr*> shared_;
    std::vector<SequenceProblem> out_;
    std::map<int, std::string> gnames_; // a global's object key -> its name
    // (base object key, member path) -> the member object's key
    std::map<std::pair<int, std::vector<int>>, int> member_keys_;
    std::map<int, std::string> mnames_; // a member object's key -> its spelling (`s.x`, `p->t.y`)
    std::set<std::pair<const Expr*, int>> reported_;
};

} // namespace

std::vector<SequenceProblem> sequence_problems(const Function& f)
{
    return Sequencer(f).run();
}

} // namespace cerastes::vir
