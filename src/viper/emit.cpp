// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#include "emit.h"

#include <map>
#include <set>
#include <stdexcept>

#include "posmap.h"
#include "prelude.h"

namespace cerastes::viper {

namespace {

using low::BinOp;
using low::E;
using low::LExpr;

const char* bin_text(BinOp op)
{
    switch (op)
    {
        case BinOp::Add:
            return "+";
        case BinOp::Sub:
            return "-";
        case BinOp::Mul:
            return "*";
        case BinOp::Lt:
            return "<";
        case BinOp::Le:
            return "<=";
        case BinOp::Gt:
            return ">";
        case BinOp::Ge:
            return ">=";
        case BinOp::Eq:
            return "==";
        case BinOp::Ne:
            return "!=";
        case BinOp::And:
            return "&&";
        case BinOp::Or:
            return "||";
        case BinOp::Implies:
            return "==>";
        case BinOp::PermDiv:
            return "/";
    }
    return "?";
}

// Fully parenthesized; a negative literal is parenthesized too.
const char* type_name(low::LType t);

// The name of the Viper function whose body is being printed (record 0062 item 6), or null: a `Fn` of that name is printed after a line-break marker, so that
// every application of the function itself begins a line of its own (the position map is keyed by line).  Set only by `function()`.
const std::string* g_break_before {nullptr};
constexpr char kBreakMarker {'\x01'};

std::string expr(const E& e, bool top = false)
{
    if (!e)
    {
        return "true";
    }
    switch (e->kind)
    {
        case LExpr::Kind::IntLit:
            return (!e->text.empty() && e->text[0U] == '-') ? "(" + e->text + ")" : e->text;
        case LExpr::Kind::BoolLit:
            return e->bool_value ? "true" : "false";
        case LExpr::Kind::Var:
            return e->text;
        case LExpr::Kind::Un:
        {
            std::string s {std::string(e->un == low::UnOp::Neg ? "-" : "!") + expr(e->a)};
            return top ? s : "(" + s + ")";
        }
        case LExpr::Kind::Bin:
        {
            std::string s {expr(e->a) + " " + bin_text(e->bin) + " " + expr(e->b)};
            return top ? s : "(" + s + ")";
        }
        case LExpr::Kind::Ite:
        {
            std::string s {expr(e->a) + " ? " + expr(e->b) + " : " + expr(e->c)};
            return top ? s : "(" + s + ")";
        }
        case LExpr::Kind::ModPow2:
        { // decision 0026 item 7: `a % 2^k`, the divisor a positive power-of-two literal
            std::string s {expr(e->a) + " % " + e->text};
            return top ? s : "(" + s + ")";
        }
        case LExpr::Kind::DivPow2:
        { // decision 0026 item 7: `a \ 2^k`, the divisor a positive power-of-two literal
            std::string s {expr(e->a) + " \\ " + e->text};
            return top ? s : "(" + s + ")";
        }
        case LExpr::Kind::Fn:
        case LExpr::Kind::Dom:
        { // a prelude function, or a function of the Block domain (decision 0028 item 2)
            std::string s {(g_break_before != nullptr && e->kind == LExpr::Kind::Fn && e->text == *g_break_before
                                ? std::string(1U, kBreakMarker)
                                : std::string()) +
                           e->text + "("};
            for (size_t i {0U}; i < e->args.size(); ++i)
            {
                s += (i != 0U ? ", " : "") + expr(e->args[i], true);
            }
            return s + ")";
        }
        case LExpr::Kind::Null:
            return "null";
        case LExpr::Kind::Field:
            return expr(e->a) + "." + e->text;
        case LExpr::Kind::PermOf:
            return "perm(" + expr(e->a) + "." + e->text + ")";
        case LExpr::Kind::Write:
            return "write";
        case LExpr::Kind::NoPerm:
            return "none";
        case LExpr::Kind::Acc:
            return "acc(" + expr(e->a) + "." + e->text + (e->b ? ", " + expr(e->b, true) : std::string()) + ")";
        case LExpr::Kind::Old:
            // decision 0059 item 8: `old[label](e)` names the state at a labeled statement; no label is today's `old(e)`
            return (e->text.empty() ? std::string("old(") : "old[" + e->text + "](") + expr(e->a, true) + ")";
        case LExpr::Kind::Forall:
        {
            // decision 0059 items 3, 7 and 8: the body extends as far as it can, so a quantifier that is not the whole condition is parenthesized
            std::string s {"forall "};
            for (size_t i {0U}; i < e->binders.size(); ++i)
            {
                s += (i != 0U ? ", " : "") + e->binders[i].name + ": " + type_name(e->binders[i].type);
            }
            s += " :: ";
            size_t next {0U};
            for (size_t set {0U}; next < e->args.size(); ++set)
            {
                // a set of several terms is `{ t1, t2 }`; without `trigger_sizes` every term is a set of its own
                const size_t size {e->trigger_sizes.empty() ? 1U : e->trigger_sizes[set]};
                s += "{ ";
                for (size_t k {0U}; k < size; ++k)
                {
                    s += (k != 0U ? ", " : "") + expr(e->args[next + k], true);
                }
                s += " } ";
                next += size;
            }
            s += expr(e->a, true);
            return top ? s : "(" + s + ")";
        }
        case LExpr::Kind::ForPerm:
            // decision 0047 item 7: only ever the whole condition of an assert
            return "forperm " + e->text + ": Ref [" + e->text + ".tok] :: " + expr(e->a, true);
        // record 0069: the resources of a read predicate
        case LExpr::Kind::PredAcc:
            return "acc(" + e->text + "(" + expr(e->a, true) + ")" + (e->b ? ", " + expr(e->b, true) : std::string()) +
                   ")";
        case LExpr::Kind::PermOfPred:
            return "perm(" + e->text + "(" + expr(e->a, true) + "))";
        case LExpr::Kind::ForPermPred:
            // item 7: only ever the whole condition of an assert
            return "forperm x: Ref [" + e->text + "(x)] :: " + expr(e->a, true);
        case LExpr::Kind::Unfolding:
        {
            // record 0069 item 8: the body of a getter's function (the whole of it)
            std::string s {"unfolding acc(" + e->text + "(" + expr(e->a, true) + "), wildcard) in " + expr(e->b, true)};
            return top ? s : "(" + s + ")";
        }
        // record 0077 (S14): magic wands
        case LExpr::Kind::Wand:
        {
            std::string s {expr(e->a) + " --* " + expr(e->b)};
            return top ? s : "(" + s + ")";
        }
        case LExpr::Kind::PermOfWand:
            return "perm(" + expr(e->a, true) + ")";
        case LExpr::Kind::ForPermWand:
        {
            // only ever the whole condition of an assert
            std::string s {"forperm "};
            for (size_t i {0U}; i < e->binders.size(); ++i)
            {
                s += (i != 0U ? ", " : "") + e->binders[i].name + ": " + type_name(e->binders[i].type);
            }
            return s + " [" + expr(e->a, true) + "] :: " + expr(e->b, true);
        }
    }
    return "?";
}

class Printer
{
public:
    explicit Printer(const EmitOptions& o)
    {
        raw(o.header);
    }

    void raw(const std::string& text)
    {
        for (char c : text)
        {
            out_ += c;
            if (c == '\n')
            {
                ++line_;
            }
        }
    }

    // One line of Viper, with the checks that a failure on it can mean.
    void line(int indent, const std::string& text, const std::vector<low::Check>& checks = {})
    {
        out_ += std::string(static_cast<size_t>(indent) * 2U, ' ') + text + "\n";
        for (const low::Check& c : checks)
        {
            MapEntry m;
            m.vpr_line = line_;
            m.viper_id = c.viper_id;
            m.expected_reason = c.expected_reason;
            m.category = c.meta.category;
            m.file = c.meta.loc.file;
            m.line = c.meta.loc.line;
            m.column = c.meta.loc.column;
            m.message = c.meta.message;
            if (c.meta.has_note)
            {
                m.has_note = true;
                m.note_file = c.meta.note_loc.file;
                m.note_line = c.meta.note_loc.line;
                m.note_text = c.meta.note_text;
            }
            map_.push_back(std::move(m));
        }
        ++line_;
    }

    std::string& vpr()
    {
        return out_;
    }
    // an inconsistency found while printing (reported by `emit` in `Emitted::problems`)
    void problem(std::string what)
    {
        problems_.push_back(std::move(what));
    }
    // Record 0081 item 1: whether the method being printed has no least statement with the local `name` yet (it is then noted)
    bool new_least(const std::string& name)
    {
        return least_.insert(name).second;
    }
    void start_method()
    {
        least_.clear();
    }
    const std::vector<std::string>& problems() const
    {
        return problems_;
    }
    const std::vector<MapEntry>& map() const
    {
        return map_;
    }

private:
    std::string out_;
    int line_ {1};
    std::vector<MapEntry> map_;
    std::vector<std::string> problems_;
    std::set<std::string> least_;
};

const char* type_name(low::LType t)
{
    switch (t)
    {
        case low::LType::Bool:
            return "Bool";
        case low::LType::Ref:
            return "Ref";
        case low::LType::Perm:
            return "Perm";
        case low::LType::Int:
            return "Int";
        case low::LType::SeqInt:
            return "Seq[Int]";
    }
    // fail closed (record 0074 item 11, T5): never print a type the switch does not name
    throw std::logic_error("type_name: an LType outside the switch");
}

std::string decl(const low::LVar& v)
{
    return v.name + ": " + type_name(v.type);
}

void stmts(Printer& p, const std::vector<low::LStmt>& body, int indent);

// Record 0081 item 1: the term `e` of a marked row with each binder replaced by its witness local.  Only the node kinds a marked row's receiver and bounds are built of
E witnessed(Printer& p, const E& e, const std::map<std::string, std::string>& names)
{
    switch (e ? e->kind : LExpr::Kind::BoolLit)
    {
        case LExpr::Kind::IntLit:
            return e;
        case LExpr::Kind::Var:
        {
            const auto it {names.find(e->text)};
            return it == names.end() ? e : low::var(it->second);
        }
        case LExpr::Kind::Bin:
            return low::bin(e->bin, witnessed(p, e->a, names), witnessed(p, e->b, names));
        case LExpr::Kind::Dom:
        {
            std::vector<E> args;
            for (const E& a : e->args)
            {
                args.push_back(witnessed(p, a, names));
            }
            return low::dom(e->text, std::move(args));
        }
        default:
            p.problem("a least statement holds a term that no marked row is built of");
            return e;
    }
}

// Whether `t` is a canonical decimal number of at least 1: `[1-9][0-9]*`
bool least_positive(const std::string& t)
{
    return !t.empty() && t[0U] != '0' && t.find_first_not_of("0123456789") == std::string::npos;
}

// Whether the local `name` may be an operand of a least statement (a count, an offset, a block): no binder, which would capture it in the bound, and no local of a least statement
bool least_local(const std::string& name)
{
    for (const char* other : {"lm__", "lw__", "lwj__", "lwl__"})
    {
        if (name.rfind(other, 0U) == 0U)
        {
            return false;
        }
    }
    return !name.empty() && name != "k" && name != "j" && name != "l";
}

// Record 0081 item 1: whether `e` is `(0 <= x) && (x < N)` over the inner binder `x` with `N` a literal of at least 1
bool least_inner_bound(const E& e, const std::string& x)
{
    auto is_binder = [&](const E& v)
    {
        return v && v->kind == LExpr::Kind::Var && v->text == x;
    };
    if (!e || e->kind != LExpr::Kind::Bin || e->bin != BinOp::And || !e->a || !e->b)
    {
        return false;
    }
    const E& lo {e->a};
    const E& hi {e->b};
    return lo->kind == LExpr::Kind::Bin && lo->bin == BinOp::Le && lo->a && lo->a->kind == LExpr::Kind::IntLit &&
           lo->a->text == "0" && is_binder(lo->b) && hi->kind == LExpr::Kind::Bin && hi->bin == BinOp::Lt &&
           is_binder(hi->a) && hi->b && hi->b->kind == LExpr::Kind::IntLit && least_positive(hi->b->text);
}

// Whether `e` is the application of the Block domain's function `name` to `n` terms
bool least_dom(const E& e, const char* name, size_t n)
{
    return e && e->kind == LExpr::Kind::Dom && e->text == name && e->args.size() == n && e->args[0U] &&
           (n < 2U || e->args[1U]);
}

// Record 0081 item 1: whether `e`, the range under the inner bounds, is `(X <= k) && (k < U)` in one of its two forms, with the count of the range the very term `count` of the guard `C > 0`:
// were they two terms, the guard could hold over an empty range, where no witness exists.  A call's: `X` is `offset_of(B)` or `(offset_of(B) + T)`, the same term in both places, and `U` is
// `(X + C)`.  A copy's: `X` is 0 and `U` is `C`.  `block` receives `B` (empty for a copy's)
bool least_outer_range(const E& e, const E& count, std::string& block)
{
    auto is_k = [](const E& v)
    {
        return v && v->kind == LExpr::Kind::Var && v->text == "k";
    };
    auto local_or_literal = [](const E& v)
    {
        return v && ((v->kind == LExpr::Kind::Var && least_local(v->text)) || v->kind == LExpr::Kind::IntLit);
    };
    // the count is a local or a positive literal
    if (!local_or_literal(count) || (count->kind == LExpr::Kind::IntLit && !least_positive(count->text)) || !e ||
        e->kind != LExpr::Kind::Bin || e->bin != BinOp::And || !e->a || !e->b)
    {
        return false;
    }
    if (e->a->kind != LExpr::Kind::Bin || e->a->bin != BinOp::Le || !e->a->a || !is_k(e->a->b) ||
        e->b->kind != LExpr::Kind::Bin || e->b->bin != BinOp::Lt || !is_k(e->b->a) || !e->b->b)
    {
        return false;
    }
    const E& lower {e->a->a};
    const E& upper {e->b->b};
    if (lower->kind == LExpr::Kind::IntLit)
    {
        block.clear();
        return lower->text == "0" && expr(upper) == expr(count);
    }
    E first {lower};
    if (lower->kind == LExpr::Kind::Bin && lower->bin == BinOp::Add)
    {
        if (!local_or_literal(lower->b))
        {
            return false;
        }
        first = lower->a;
    }
    if (!least_dom(first, "offset_of", 1U) || first->args[0U]->kind != LExpr::Kind::Var ||
        !least_local(first->args[0U]->text))
    {
        return false;
    }
    block = first->args[0U]->text;
    return upper->kind == LExpr::Kind::Bin && upper->bin == BinOp::Add && upper->a && upper->b &&
           expr(upper->a) == expr(lower) && expr(upper->b) == expr(count);
}

// Record 0081 item 1: whether `r` is a marked row's receiver over the binders of a statement of `n`: `loc(block_of(B), k)` under `loc(member(R, m), 0|j|l)` steps, `j` inside `l`, each inner
// binder exactly once, `B` the block of the range (`block`; a copy's range names none).  A receiver that ignored a binder would be harmless for soundness; it is refused all the same
bool least_receiver(E r, const std::string& block, size_t n)
{
    static const char* const binder_names[] {"k", "j", "l"};
    // the inner binders still expected, from the outermost step in: `l`, then `j`
    size_t want {n - 1U};
    while (least_dom(r, "loc", 2U))
    {
        const E& head {r->args[0U]};
        const E& index {r->args[1U]};
        if (least_dom(head, "block_of", 1U))
        {
            return want == 0U && index->kind == LExpr::Kind::Var && index->text == "k" &&
                   head->args[0U]->kind == LExpr::Kind::Var && least_local(head->args[0U]->text) &&
                   (block.empty() || head->args[0U]->text == block);
        }
        if (!least_dom(head, "member", 2U) || head->args[1U]->kind != LExpr::Kind::IntLit)
        {
            return false;
        }
        if (want > 0U && index->kind == LExpr::Kind::Var && index->text == binder_names[want])
        {
            --want;
        }
        else if (index->kind != LExpr::Kind::IntLit || index->text != "0")
        {
            return false;
        }
        r = head->args[0U];
    }
    return false;
}

// Record 0081 item 1: whether the locals of `s` are `lm__<n>` and, one per binder, `lw__<n>`, `lwj__<n>`, `lwl__<n>` over the same canonical number `<n>`: two witnesses of one name, or one
// another statement's, would make a formula with no model
bool least_names(const low::LStmt& s)
{
    static const char* const witness_names[] {"lw__", "lwj__", "lwl__"};
    if (s.name.rfind("lm__", 0U) != 0U)
    {
        return false;
    }
    const std::string number {s.name.substr(4U)};
    if (number != "0" && !least_positive(number))
    {
        return false;
    }
    for (size_t i {0U}; i < s.targets.size(); ++i)
    {
        if (s.targets[i] != witness_names[i] + number)
        {
            return false;
        }
    }
    return true;
}

// Record 0081 item 1: the least statement.  The bound and the witness are composed here from one set of parts, so that neither can be written without the other; the witness locals stand in
// no other line.  A statement whose locals are not named over one number, with a number the method has already used, an inner bound below 1, an operand named as a binder or as a local of a
// least statement, a range over another count than its guard's, or a receiver that is no marked row's, is an internal error: no lint runs on a user's program, so the single writer alone holds
// these
void least(Printer& p, const low::LStmt& s, int indent)
{
    static const char* const binder_names[] {"k", "j", "l"};
    const size_t n {s.targets.size()};
    if (n == 0U || n > 3U || s.args.size() != 3U || s.name.empty() || s.field.empty())
    {
        p.problem("a least statement without its parts");
        return;
    }
    if (!least_names(s))
    {
        p.problem("a least statement whose locals are not `lm__<n>` and `lw__<n>`, `lwj__<n>`, `lwl__<n>`");
        return;
    }
    if (!p.new_least(s.name))
    {
        p.problem("a second least statement with the local `" + s.name + "` in one method");
        return;
    }
    const E& count {s.args[0U]};
    const E& recv {s.args[1U]};
    const E& range {s.args[2U]};
    // the inner bounds, from the innermost out: `((in && in_j) && in_l)`
    E rest {range};
    for (size_t i {n - 1U}; i > 0U; --i)
    {
        if (!rest || rest->kind != LExpr::Kind::Bin || rest->bin != BinOp::And ||
            !least_inner_bound(rest->b, binder_names[i]))
        {
            p.problem("a least statement over a range whose inner bound is not from 0 to a literal of at least 1");
            return;
        }
        rest = rest->a;
    }
    std::string block;
    if (!least_outer_range(rest, count, block))
    {
        p.problem("a least statement whose range is not the one lower bound and the count of its guard");
        return;
    }
    if (!least_receiver(recv, block, n))
    {
        p.problem("a least statement whose receiver is not a marked row's over its binders");
        return;
    }
    std::vector<low::LVar> binders;
    std::map<std::string, std::string> witnesses;
    for (size_t i {0U}; i < n; ++i)
    {
        binders.push_back(low::LVar {binder_names[i], low::LType::Int});
        witnesses[binder_names[i]] = s.targets[i];
    }
    const E lm {low::var(s.name)};
    const E bound {low::forall_(binders, {{recv}},
                                low::bin(BinOp::Implies, range, low::bin(BinOp::Le, lm, low::perm_of(recv, s.field))))};
    const E witness {low::and_(witnessed(p, range, witnesses),
                               low::bin(BinOp::Eq, lm, low::perm_of(witnessed(p, recv, witnesses), s.field)))};
    const E formula {
        low::bin(BinOp::Implies, low::bin(BinOp::Gt, count, low::int_lit("0")), low::and_(bound, witness))};
    p.line(indent, "var " + s.name + ": Perm");
    for (const std::string& w : s.targets)
    {
        p.line(indent, "var " + w + ": Int");
    }
    p.line(indent, "inhale " + expr(formula, true) +
                       " // cerastes:inhale-ok the least share over a range (record 0081 item 1)");
}

void stmt(Printer& p, const low::LStmt& s, int indent)
{
    using K = low::LStmt::Kind;
    switch (s.kind)
    {
        case K::Assign:
            // record 0075 item 6: the binding of a string argument's ghost length is the application of `str_fz_<field>`, whose precondition failure the position map names
            // (`application.precondition`); every other assignment carries no check, as before
            p.line(indent, s.name + " := " + expr(s.expr, true),
                   s.check.viper_id.empty() ? std::vector<low::Check> {} : std::vector<low::Check> {s.check});
            break;
        case K::Assert:
            p.line(indent, "assert " + expr(s.expr, true), {s.check});
            break;
        case K::Call:
        {
            std::string args;
            for (size_t i {0U}; i < s.args.size(); ++i)
            {
                args += (i != 0U ? ", " : "") + expr(s.args[i], true);
            }
            std::vector<low::Check> checks {s.check};
            if (s.has_termination)
            {
                checks.push_back(s.termination);
            }
            std::string lhs {s.target.empty() ? "" : s.target + " := "};
            if (!s.targets.empty())
            { // a struct result: one target per leaf (decision 0044 item 4)
                lhs.clear();
                for (size_t i {0U}; i < s.targets.size(); ++i)
                {
                    lhs += (i != 0U ? ", " : "") + s.targets[i];
                }
                lhs += " := ";
            }
            p.line(indent, lhs + s.name + "(" + args + ")", checks);
            break;
        }
        case K::If:
            p.line(indent, "if (" + expr(s.expr, true) + ") {");
            stmts(p, s.then_body, indent + 1);
            if (!s.else_body.empty())
            {
                p.line(indent, "} else {");
                stmts(p, s.else_body, indent + 1);
            }
            p.line(indent, "}");
            break;
        case K::While:
            p.line(indent, "while (" + expr(s.expr, true) + ")");
            for (const low::LInvariant& inv : s.invariants)
            {
                p.line(indent + 1, "invariant " + expr(inv.expr, true), inv.checks);
            }
            {
                std::string measure;
                for (size_t i {0U}; i < s.decreases.size(); ++i)
                {
                    measure += (i != 0U ? ", " : "") + expr(s.decreases[i], true);
                }
                // one line: Silicon reports it at the measure
                std::vector<low::Check> measure_checks {s.decreases_check};
                if (!s.decreases_instance.viper_id.empty())
                {
                    measure_checks.push_back(s.decreases_instance);
                }
                p.line(indent + 1, "decreases " + measure, measure_checks);
            }
            p.line(indent, "{");
            stmts(p, s.then_body, indent + 1);
            p.line(indent, "}");
            break;
        case K::FieldAssign:
            p.line(indent, s.name + "." + s.field + " := " + expr(s.expr, true));
            break;
        case K::Exhale:
            p.line(indent, "exhale " + expr(s.expr, true));
            break;
        // record 0069 item 6: one line each, with the map entry of Silicon's own fold.failed / unfold.failed (`internal`)
        case K::Fold:
        case K::Unfold:
        {
            std::vector<low::Check> checks {s.check};
            if (!s.more_checks.empty())
            {
                // record 0077 item 12 (K2's script `fold acc(P(w_p))`): two marked rows of `fold.failed`, told apart by Silicon's reason, and no other line has a second entry.  The first is the value clause
                // (`fold`), the second the passed node's permissions (`leak`)
                const low::Check* other {s.more_checks.size() == 1U ? &s.more_checks[0U] : nullptr};
                if (s.kind != K::Fold || other == nullptr || s.check.viper_id != "fold.failed" ||
                    s.check.expected_reason != "assertion.false" || s.check.meta.category != "fold" ||
                    other->viper_id != "fold.failed" || other->expected_reason != "insufficient.permission" ||
                    other->meta.category != "leak")
                {
                    p.problem(
                        "the map entries of a `fold` or `unfold` line with a second entry are not K2's two marked "
                        "rows of `fold.failed`");
                }
                checks.insert(checks.end(), s.more_checks.begin(), s.more_checks.end());
                p.line(indent, std::string(s.kind == K::Fold ? "fold " : "unfold ") + expr(s.expr, true), checks);
                break;
            }
            // the map entry of the line is Silicon's own `fold.failed` / `unfold.failed`, category `internal` (record 0069 item 6: every row of a fold is explicit, so Viper's own check
            // is a backstop; audit A1, should-fix 4)
            const char* id {s.kind == K::Fold ? "fold.failed" : "unfold.failed"};
            if (s.check.viper_id != id || !s.check.expected_reason.empty() || s.check.meta.category != "internal")
            {
                p.problem(std::string("the check of a `") + (s.kind == K::Fold ? "fold" : "unfold") +
                          "` line is not `" + id + "` with category internal");
            }
            p.line(indent, std::string(s.kind == K::Fold ? "fold " : "unfold ") + expr(s.expr, true), checks);
            break;
        }
        // record 0077: a `package` with its script, and an `apply`; the line's first map entry is Silicon's own `package.failed` / `apply.failed`
        case K::Package:
        case K::Apply:
        {
            const bool package {s.kind == K::Package};
            const char* word {package ? "package" : "apply"};
            if (!s.expr || s.expr->kind != LExpr::Kind::Wand)
            {
                p.problem(std::string("a `") + word + "` line without a wand");
            }
            if (s.check.viper_id != (package ? "package.failed" : "apply.failed"))
            {
                p.problem(std::string("the check of a `") + word + "` line is not `" + word + ".failed`");
            }
            std::vector<low::Check> checks {s.check};
            checks.insert(checks.end(), s.more_checks.begin(), s.more_checks.end());
            if (!package || s.then_body.empty())
            {
                if (!package && !s.then_body.empty())
                {
                    p.problem("an `apply` line with a script");
                }
                p.line(indent, std::string(word) + " " + expr(s.expr, true), checks);
                break;
            }
            for (const low::LStmt& t : s.then_body)
            {
                if (t.kind != K::Fold && t.kind != K::Unfold && t.kind != K::Apply)
                {
                    p.problem("a script of a `package` holds a statement that is no `fold`, `unfold` or `apply`");
                }
            }
            p.line(indent, std::string(word) + " " + expr(s.expr, true) + " {", checks);
            stmts(p, s.then_body, indent + 1);
            p.line(indent, "}");
            break;
        }
        case K::CaseSplit:
            p.line(indent, "if (" + expr(s.expr, true) + ") { }");
            break;
        case K::Goto:
            p.line(indent, "goto " + s.name);
            break;
        case K::Label:
            p.line(indent, "label " + s.name);
            break;
        case K::Comment:
            p.line(indent, "// " + s.name);
            break;
        case K::Block:
            stmts(p, s.stmts, indent);
            break;
        case K::Least:
            least(p, s, indent);
            break;
    }
}

void stmts(Printer& p, const std::vector<low::LStmt>& body, int indent)
{
    for (const low::LStmt& s : body)
    {
        stmt(p, s, indent);
    }
}

void method(Printer& p, const low::LMethod& m)
{
    p.start_method();
    if (!m.ghost_fns.empty())
    {
        // record 0061 item 7 (variant M): the ghost functions of a `__wf` method that reads under a quantifier, in a domain of their own with no axiom
        p.line(0, "");
        p.line(0, "// cerastes:domain-ok 0061");
        p.line(0, "domain " + m.ghost_domain + " {");
        for (const low::LGhostFn& g : m.ghost_fns)
        {
            std::string params;
            for (size_t i {0U}; i < g.params.size(); ++i)
            {
                params += (i != 0U ? ", " : "") + decl(g.params[i]);
            }
            p.line(1, "function " + g.name + "(" + params + "): " + type_name(g.result));
        }
        p.line(0, "}");
    }
    p.line(0, "");
    if (!m.comment.empty())
    {
        p.line(0, "// " + m.comment);
    }
    if (!m.has_body)
    {
        p.line(0, "// cerastes:trusted-contract " + m.trusted_reason);
    }
    std::string head {"method " + m.name + "("};
    for (size_t i {0U}; i < m.formals.size(); ++i)
    {
        head += (i != 0U ? ", " : "") + decl(m.formals[i]);
    }
    head += ")";
    if (!m.results.empty())
    {
        head += " returns (";
        for (size_t i {0U}; i < m.results.size(); ++i)
        {
            head += (i != 0U ? ", " : "") + decl(m.results[i]);
        }
        head += ")";
    }
    if (!m.head_comment.empty())
    {
        // record 0064 item 17: the type witness ends the head line (it adds no line, so no position map moves)
        head += " // " + m.head_comment;
    }
    p.line(0, head);
    for (const std::string& t : m.tags)
    {
        p.line(1, "// " + t);
    }
    // record 0076 item 5: the mark the lint reads a function type's own clauses by (the whole comment of the line, so no position map moves)
    const auto mark = [](const low::LClause& c)
    {
        return std::string {c.type_clause ? " // cerastes:type-clause" : ""};
    };
    for (const low::LClause& c : m.requires_)
    {
        p.line(1, "requires " + expr(c.expr, true) + mark(c), c.checks);
    }
    for (const low::LClause& c : m.ensures_)
    {
        p.line(1, "ensures " + expr(c.expr, true) + mark(c), c.checks);
    }
    // Every method has a `decreases` clause (decision 0013): Silicon checks termination only where one is present.
    if (m.decreases_assumed)
    {
        p.line(1, "decreases _"); // a trusted contract is assumed to terminate (the trusted-contract tag above says so)
    }
    else
    {
        std::string measure;
        for (size_t i {0U}; i < m.decreases_.size(); ++i)
        {
            measure += (i != 0U ? ", " : " ") + expr(m.decreases_[i], true);
        }
        std::vector<low::Check> checks;
        if (!m.decreases_.empty())
        {
            checks.push_back(m.decreases_check);
            if (!m.decreases_instance.viper_id.empty())
            {
                checks.push_back(m.decreases_instance);
            }
        }
        p.line(1, "decreases" + measure, checks);
    }
    if (!m.has_body)
    {
        return;
    }
    p.line(0, "{");
    for (const low::LVar& v : m.locals)
    {
        p.line(1, "var " + decl(v));
    }
    stmts(p, m.body, 1);
    p.line(0, "}");
}

// A Viper predicate (record 0069 item 3): one head line, the body on a line of its own between braces
void predicate(Printer& p, const low::LPredicate& d)
{
    p.line(0, "");
    if (!d.comment.empty())
    {
        p.line(0, "// " + d.comment);
    }
    for (const std::string& t : d.tags)
    {
        p.line(0, "// " + t);
    }
    if (d.head_comment.empty())
    {
        p.line(0, "predicate " + d.name + "(" + decl(d.formal) + ") {");
    }
    else
    {
        // the type witness ends the head line (record 0064 item 17), so the brace goes on the next one
        p.line(0, "predicate " + d.name + "(" + decl(d.formal) + ") // " + d.head_comment);
        p.line(0, "{");
    }
    p.line(1, expr(d.body, true));
    p.line(0, "}");
}

// A Viper function (record 0062 item 6).  The body prints on lines that each begin with an application of the function itself, except possibly the
// first (see LFunction); a count that does not match `body_calls` is reported in `problems`.
void function(Printer& p, const low::LFunction& f, std::vector<std::string>& problems)
{
    p.line(0, "");
    if (!f.comment.empty())
    {
        p.line(0, "// " + f.comment);
    }
    for (const std::string& t : f.tags)
    {
        p.line(0, "// " + t);
    }
    std::string head {"function " + f.name + "("};
    for (size_t i {0U}; i < f.formals.size(); ++i)
    {
        head += (i != 0U ? ", " : "") + decl(f.formals[i]);
    }
    head += std::string("): ") + type_name(f.result);
    if (!f.result_tag.empty())
    {
        head += " // cerastes:result " + f.result_tag;
    }
    p.line(0, head);
    for (const low::LClause& c : f.requires_)
    {
        p.line(1, "requires " + expr(c.expr, true), c.checks);
    }
    for (const low::LClause& c : f.ensures_)
    {
        p.line(1, "ensures " + expr(c.expr, true), c.checks);
    }
    {
        // a function always has a `decreases` line: an empty one for a function that does not call itself, never `_` (item 6)
        std::string measure;
        for (size_t i {0U}; i < f.decreases_.size(); ++i)
        {
            measure += (i != 0U ? ", " : " ") + expr(f.decreases_[i], true);
        }
        std::vector<low::Check> checks;
        if (!f.decreases_.empty())
        {
            checks.push_back(f.decreases_check);
        }
        p.line(1, "decreases" + measure, checks);
    }
    if (!f.body)
    {
        problems.push_back("the function " + f.name + " has no body");
    }
    const std::string* saved {g_break_before};
    g_break_before = &f.name;
    const std::string text {expr(f.body, true)};
    g_break_before = saved;
    std::vector<std::string> pieces;
    {
        size_t from {0U};
        for (size_t at {text.find(kBreakMarker)}; at != std::string::npos; at = text.find(kBreakMarker, from))
        {
            pieces.push_back(text.substr(from, at - from));
            from = at + 1U;
        }
        pieces.push_back(text.substr(from));
    }
    // pieces[0] is what comes before the first self-application (empty when the body begins with one)
    if (pieces.size() - 1U != f.body_calls.size())
    {
        problems.push_back("the function " + f.name + " applies itself " + std::to_string(pieces.size() - 1U) +
                           " times in its body, and " + std::to_string(f.body_calls.size()) + " map entries are given");
    }
    p.line(0, "{");
    for (size_t k {0U}; k < pieces.size(); ++k)
    {
        if (k == 0U && pieces[0U].empty() && pieces.size() > 1U)
        {
            continue;
        }
        std::vector<low::Check> checks;
        if (k != 0U && k - 1U < f.body_calls.size())
        {
            checks.push_back(f.body_calls[k - 1U]);
        }
        p.line(1, pieces[k], checks);
    }
    p.line(0, "}");
}

} // namespace

Emitted emit(const low::LProgram& program, const EmitOptions& options)
{
    Printer p(options);
    p.line(0, "// cerastes: Viper emitted from VIR (internal/encoding.md); do not edit");
    if (program.memory)
    {
        std::map<std::string, std::string> cells;
        for (const auto& [suffix, t] : program.cell_types)
        {
            cells[suffix] = type_name(t);
        }
        p.raw(memory_prelude_text(cells, program.globals, program.heap, program.literals, program.argv_live,
                                  program.rank));
    }
    // a program that holds a `pf_` function prints an empty `decreases` on each prelude function (record 0062 item 6); no other program's Viper changes
    const std::string prelude {prelude_text(program.prelude_used, !program.functions.empty())};
    p.raw(prelude);
    std::vector<std::string> function_problems;
    for (const low::LPredicate& d : program.predicates)
    {
        predicate(p, d);
    }
    for (const low::LFunction& f : program.functions)
    {
        function(p, f, function_problems);
    }
    for (const low::LMethod& m : program.methods)
    {
        method(p, m);
    }
    Emitted e;
    e.vpr = std::move(p.vpr());
    e.map = render_map(p.map(), &e.problems);
    e.problems.insert(e.problems.end(), function_problems.begin(), function_problems.end());
    e.problems.insert(e.problems.end(), p.problems().begin(), p.problems().end());
    return e;
}

} // namespace cerastes::viper
