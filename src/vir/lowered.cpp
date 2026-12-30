// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#include "lowered.h"

#include <cctype>
#include <stdexcept>

#include "dec.h"

namespace cerastes::low {

namespace {
std::shared_ptr<LExpr> make(LExpr::Kind k)
{
    auto e {std::make_shared<LExpr>()};
    e->kind = k;
    return e;
}
} // namespace

E int_lit(std::string decimal)
{
    auto e {make(LExpr::Kind::IntLit)};
    e->text = std::move(decimal);
    return e;
}

E bool_lit(bool v)
{
    auto e {make(LExpr::Kind::BoolLit)};
    e->bool_value = v;
    return e;
}

E var(std::string name)
{
    auto e {make(LExpr::Kind::Var)};
    e->text = std::move(name);
    return e;
}

E neg(E a)
{
    auto e {make(LExpr::Kind::Un)};
    e->un = UnOp::Neg;
    e->a = std::move(a);
    return e;
}

E not_(E a)
{
    auto e {make(LExpr::Kind::Un)};
    e->un = UnOp::Not;
    e->a = std::move(a);
    return e;
}

E bin(BinOp op, E a, E b)
{
    auto e {make(LExpr::Kind::Bin)};
    e->bin = op;
    e->a = std::move(a);
    e->b = std::move(b);
    return e;
}

E ite(E c, E a, E b)
{
    auto e {make(LExpr::Kind::Ite)};
    e->a = std::move(c);
    e->b = std::move(a);
    e->c = std::move(b);
    return e;
}

E fn(std::string prelude_name, std::vector<E> args)
{
    auto e {make(LExpr::Kind::Fn)};
    e->text = std::move(prelude_name);
    e->args = std::move(args);
    return e;
}

E null_()
{
    return make(LExpr::Kind::Null);
}

E field(E recv, std::string field_name)
{
    auto e {make(LExpr::Kind::Field)};
    e->text = std::move(field_name);
    e->a = std::move(recv);
    return e;
}

E perm_of(E recv, std::string field_name)
{
    auto e {make(LExpr::Kind::PermOf)};
    e->text = std::move(field_name);
    e->a = std::move(recv);
    return e;
}

E write_perm()
{
    return make(LExpr::Kind::Write);
}
E no_perm()
{
    return make(LExpr::Kind::NoPerm);
}

E acc(E recv, std::string field_name)
{
    auto e {make(LExpr::Kind::Acc)};
    e->text = std::move(field_name);
    e->a = std::move(recv);
    return e;
}

E acc(E recv, std::string field_name, E amount)
{
    auto e {make(LExpr::Kind::Acc)};
    e->text = std::move(field_name);
    e->a = std::move(recv);
    e->b = std::move(amount);
    return e;
}

E old_(E a)
{
    auto e {make(LExpr::Kind::Old)};
    e->a = std::move(a);
    return e;
}

E old_(E a, std::string label)
{
    auto e {make(LExpr::Kind::Old)};
    e->text = std::move(label);
    e->a = std::move(a);
    return e;
}

namespace {
bool is_identifier(const std::string& n)
{
    if (n.empty() || (std::isdigit(static_cast<unsigned char>(n[0U])) != 0))
    {
        return false;
    }
    for (char ch : n)
    {
        if (std::isalnum(static_cast<unsigned char>(ch)) == 0 && ch != '_')
        {
            return false;
        }
    }
    return true;
}
} // namespace

E forall_(std::string binder, std::vector<E> triggers, E body)
{
    if (!is_identifier(binder))
    {
        throw std::logic_error("`" + binder + "` is not a Viper identifier for a quantifier's binder");
    }
    if (triggers.empty())
    {
        throw std::logic_error("a quantifier has at least one trigger");
    }
    auto e {make(LExpr::Kind::Forall)};
    e->text = binder;
    e->binders.push_back(LVar {std::move(binder), LType::Int});
    e->args = std::move(triggers);
    e->a = std::move(body);
    return e;
}

E forall_(std::vector<LVar> binders, std::vector<std::vector<E>> trigger_sets, E body)
{
    if (binders.empty())
    {
        throw std::logic_error("a quantifier has at least one binder");
    }
    for (size_t i {0U}; i < binders.size(); ++i)
    {
        if (!is_identifier(binders[i].name))
        {
            throw std::logic_error("`" + binders[i].name + "` is not a Viper identifier for a quantifier's binder");
        }
        for (size_t j {0U}; j < i; ++j)
        {
            if (binders[j].name == binders[i].name)
            {
                throw std::logic_error("a quantifier binds `" + binders[i].name + "` twice");
            }
        }
    }
    if (trigger_sets.empty())
    {
        throw std::logic_error("a quantifier has at least one trigger");
    }
    auto e {make(LExpr::Kind::Forall)};
    e->text = binders.front().name;
    e->binders = std::move(binders);
    for (std::vector<E>& set : trigger_sets)
    {
        if (set.empty())
        {
            throw std::logic_error("a quantifier's trigger set has at least one term");
        }
        e->trigger_sizes.push_back(set.size());
        for (E& t : set)
        {
            e->args.push_back(std::move(t));
        }
    }
    e->a = std::move(body);
    return e;
}

E for_perm(E body)
{
    auto e {make(LExpr::Kind::ForPerm)};
    e->text = "t";
    e->a = std::move(body);
    return e;
}

bool is_predicate_name(const std::string& name)
{
    // record 0071 item 2: `P_<name>__<id>` (a user's read predicate) or `PL_<name>__<id>` (a list predicate cerastes writes); record 0077 item 2: `PW_<name>__<id>` (the wrapper
    // of one of them)
    return ((name.compare(0U, 2U, "P_") == 0 && name.size() > 2U) ||
            (name.compare(0U, 3U, "PL_") == 0 && name.size() > 3U) ||
            (name.compare(0U, 3U, "PW_") == 0 && name.size() > 3U)) &&
           is_identifier(name);
}

namespace {
// a side of a wand (record 0077 item 2): the wrapper's instance, then conjuncts
bool is_wand_side(const E& side)
{
    const LExpr* at {side.get()};
    while (at != nullptr && at->kind == LExpr::Kind::Bin && at->bin == BinOp::And)
    {
        at = at->a.get();
    }
    return at != nullptr && at->kind == LExpr::Kind::PredAcc && at->text.compare(0U, 3U, "PW_") == 0;
}
} // namespace

E wand(E lhs, E rhs)
{
    if (!is_wand_side(lhs) || !is_wand_side(rhs))
    {
        throw std::logic_error("a side of a wand is an instance of a `PW_` predicate, then conjuncts");
    }
    auto e {make(LExpr::Kind::Wand)};
    e->a = std::move(lhs);
    e->b = std::move(rhs);
    return e;
}

E perm_of_wand(E w)
{
    if (!w || w->kind != LExpr::Kind::Wand)
    {
        throw std::logic_error("`perm` of something that is no wand");
    }
    auto e {make(LExpr::Kind::PermOfWand)};
    e->a = std::move(w);
    return e;
}

E for_perm_wand(std::vector<LVar> binders, E w, E body)
{
    if (!w || w->kind != LExpr::Kind::Wand)
    {
        throw std::logic_error("a `forperm` over something that is no wand");
    }
    std::set<std::string> names;
    for (const LVar& v : binders)
    {
        if (!is_identifier(v.name) || !names.insert(v.name).second)
        {
            throw std::logic_error("`" + v.name + "` is no binder of a `forperm` over a wand");
        }
    }
    if (binders.empty())
    {
        throw std::logic_error("a `forperm` over a wand has at least one binder");
    }
    auto e {make(LExpr::Kind::ForPermWand)};
    e->binders = std::move(binders);
    e->a = std::move(w);
    e->b = std::move(body);
    return e;
}

E pred_acc(const std::string& pred, E recv, E amount)
{
    if (!is_predicate_name(pred))
    {
        throw std::logic_error("`" + pred + "` is not a Viper predicate name (P_<name>__<id> or PL_<name>__<id>)");
    }
    auto e {make(LExpr::Kind::PredAcc)};
    e->text = pred;
    e->a = std::move(recv);
    e->b = std::move(amount);
    return e;
}

E perm_of_pred(const std::string& pred, E recv)
{
    if (!is_predicate_name(pred))
    {
        throw std::logic_error("`" + pred + "` is not a Viper predicate name (P_<name>__<id> or PL_<name>__<id>)");
    }
    auto e {make(LExpr::Kind::PermOfPred)};
    e->text = pred;
    e->a = std::move(recv);
    return e;
}

E for_perm_pred(const std::string& pred, E body)
{
    if (!is_predicate_name(pred))
    {
        throw std::logic_error("`" + pred + "` is not a Viper predicate name (P_<name>__<id> or PL_<name>__<id>)");
    }
    auto e {make(LExpr::Kind::ForPermPred)};
    e->text = pred;
    e->a = std::move(body);
    return e;
}

E unfolding_(const std::string& pred, E recv, E body)
{
    if (!is_predicate_name(pred))
    {
        throw std::logic_error("`" + pred + "` is not a Viper predicate name (P_<name>__<id> or PL_<name>__<id>)");
    }
    auto e {make(LExpr::Kind::Unfolding)};
    e->text = pred;
    e->a = std::move(recv);
    e->b = std::move(body);
    return e;
}

E perm_div(E a, int divisor)
{
    if (divisor <= 0)
    {
        throw std::logic_error("a permission is divided by a positive literal");
    }
    return bin(BinOp::PermDiv, std::move(a), int_lit(std::to_string(divisor)));
}

E perm_twice(E a)
{
    return bin(BinOp::Mul, int_lit("2"), std::move(a));
}

bool is_domain_function(const std::string& name)
{
    for (const char* n :
         {"loc", "len", "block_of", "offset_of", "member", "parent_of", "index_of", "lvloc", "ARGV_LIVE", "rank"})
    {
        if (name == n)
        {
            return true;
        }
    }
    // `ARGV_LIVE` (record 0075 item 17): the uninterpreted liveness of an argument string's block, declared only in a program whose entry takes `(argc, argv)`
    // a global's block constant (decision 0041 item 4), or a string literal's pointer constant `LIT_<k>` (record 0075 item 8)
    return name.compare(0U, 3U, "GB_") == 0 || name.compare(0U, 4U, "LIT_") == 0;
}

E dom(const std::string& domain_function, std::vector<E> args)
{
    if (!is_domain_function(domain_function))
    {
        throw std::logic_error("`" + domain_function + "` is not a function of the Block domain");
    }
    auto e {make(LExpr::Kind::Dom)};
    e->text = domain_function;
    e->args = std::move(args);
    return e;
}

E mod_pow2(E a, int k)
{
    auto e {make(LExpr::Kind::ModPow2)};
    e->text = vir::dec::pow2(k);
    e->a = std::move(a);
    return e;
}

E div_pow2(E a, int k)
{
    auto e {make(LExpr::Kind::DivPow2)};
    e->text = vir::dec::pow2(k);
    e->a = std::move(a);
    return e;
}

E and_(E a, E b)
{
    if (!a)
    {
        return b;
    }
    if (!b)
    {
        return a;
    }
    return bin(BinOp::And, std::move(a), std::move(b));
}

E implies(E guard, E c)
{
    if (!guard)
    {
        return c;
    }
    return bin(BinOp::Implies, std::move(guard), std::move(c));
}

E in_range(E e, const std::string& lo, const std::string& hi)
{
    return bin(BinOp::And, bin(BinOp::Le, int_lit(lo), e), bin(BinOp::Le, e, int_lit(hi)));
}

E in_range_atomic(E e, const std::string& lo, const std::string& hi)
{
    return not_(bin(BinOp::Or, bin(BinOp::Lt, e, int_lit(lo)), bin(BinOp::Lt, int_lit(hi), e)));
}

} // namespace cerastes::low
