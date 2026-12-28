// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#include "vir.h"
#include "dec.h"
#include <algorithm>
#include <cctype>
#include <functional>
#include <map>
#include <set>
#include <stdexcept>

namespace cerastes::vir {

std::string Type::view_name() const
{
    if (kind == Kind::Int && int_type != nullptr && !int_type->is_enum && int_type->bits == 8)
    {
        return int_type->is_signed ? "signed char" : "unsigned char";
    }
    return str();
}

std::string Type::str() const
{
    switch (kind)
    {
        case Kind::Void:
            return "void";
        case Kind::Bool:
            return "bool";
        case Kind::Int:
            return int_type != nullptr ? int_type->name : "<int>";
        case Kind::Ptr:
            return (pointee != nullptr ? pointee->str() : std::string("<?>")) + "*";
        case Kind::Struct:
            return struct_type != nullptr
                       ? (struct_type->c_name.empty() ? "struct " + struct_type->tag : struct_type->c_name)
                       : "<struct>";
        case Kind::Array:
            return (element != nullptr ? element->str() : std::string("<?>")) + "[" + std::to_string(count) + "]";
        case Kind::Seq:
            return "cerastes_seq(" + (element != nullptr ? element->str() : std::string("<?>")) + ")";
    }
    return "?";
}

namespace {
// Which view of the leaves of a struct (decision 0063 item 4): Old is struct_leaves (an array member one leaf of the array's type, the poison), Object is
// struct_object_leaves (an array member one array leaf), Value is struct_value_leaves (an array member one leaf per element).
enum class LeafView
{
    Old,
    Object,
    Value
};

// `under_const`: a member above `m` on the way from the root is `const` (record 0078 item 10)
StructLeaf make_leaf(const std::vector<int>& path, const Type& type, std::string text, const StructMember& m,
                     bool under_const)
{
    StructLeaf l;
    l.path = path;
    l.type = type;
    l.text = std::move(text);
    l.owning = m.owning;
    l.ref_to_uninit = m.ref_to_uninit;
    l.is_const = under_const || m.is_const;
    return l;
}

void collect_leaves(const StructType& s, std::vector<int>& path, const std::string& text, bool first_arrow,
                    std::vector<StructLeaf>& out, int depth, LeafView view, bool under_const)
{
    if (depth > 64)
    {
        return; // a by-value cycle is a check_program error; do not recurse forever
    }
    for (size_t k {0U}; k < s.members.size(); ++k)
    {
        const StructMember& m {s.members[k]};
        const std::string name {m.name.empty() ? "<" + std::to_string(k) + ">" : m.name};
        std::string t {text.empty() ? name : text + (first_arrow ? "->" : ".") + name};
        path.push_back(static_cast<int>(k));
        if (m.type.is_struct() && m.type.struct_type != nullptr)
        {
            collect_leaves(*m.type.struct_type, path, t, false, out, depth + 1, view, under_const || m.is_const);
        }
        else if (m.type.is_array() && m.type.element != nullptr &&
                 (m.type.element->is_struct() || m.type.element->is_array()))
        {
            // decision 0064 item 4: an array of structures or of arrays has no leaf in any of the three views (object_leaf_paths has them): one flagged leaf, of the array's type, that every
            // consumer reports (the object view keeps `array` and `element` so that a consumer that ignores the flag still sees an aggregate element, never a cell)
            // (decision 0064 item 12, Part E: the value view expands only an element whose own leaves are cells, the leaf paths of depth 1.  An element structure with an array leaf makes the
            // member's leaf paths depth 2: such a member is the one flagged leaf here too, never two cells with one (path, elem) key; value_cells is the enumeration of such a value)
            if (view == LeafView::Value && m.type.element->is_struct() && m.type.element->struct_type != nullptr &&
                type_index_depth(*m.type.element) == 0U)
            {
                // decision 0064 item 12 (Part C2): the value view of a member that is an array of structures: every leaf of every element is a leaf of its own, element by element, each
                // element's leaves in declaration order (`path` through the array member to the leaf, `elem` the index, `index_after` where the index step stands)
                const int after {static_cast<int>(path.size())};
                for (unsigned long long i {0U}; i < m.type.count && i < 1048576U; ++i)
                {
                    std::vector<StructLeaf> inner;
                    collect_leaves(*m.type.element->struct_type, path, t + "[" + std::to_string(i) + "]", false, inner,
                                   depth + 1, view, under_const || m.is_const);
                    for (StructLeaf& l : inner)
                    {
                        l.elem = static_cast<int>(i);
                        l.index_after = after;
                        out.push_back(std::move(l));
                    }
                }
                path.pop_back();
                continue;
            }
            StructLeaf l {make_leaf(path, m.type, std::move(t), m, under_const)};
            l.aggregate_element = true;
            if (view == LeafView::Object)
            {
                l.array = true;
                l.count = m.type.count;
                l.element = *m.type.element;
            }
            out.push_back(std::move(l));
        }
        else if (m.type.is_array() && view == LeafView::Object)
        {
            StructLeaf l {make_leaf(path, m.type, std::move(t), m, under_const)};
            l.array = true;
            l.count = m.type.count;
            if (m.type.element != nullptr)
            {
                l.element = *m.type.element;
            }
            out.push_back(std::move(l));
        }
        else if (m.type.is_array() && view == LeafView::Value && m.type.element != nullptr)
        {
            // every element is a leaf of its own, in index order (a count that is absurd is a check_program error: the member is refused there first)
            for (unsigned long long i {0U}; i < m.type.count && i < 1048576U; ++i)
            {
                StructLeaf l {make_leaf(path, *m.type.element, t + "[" + std::to_string(i) + "]", m, under_const)};
                l.elem = static_cast<int>(i);
                out.push_back(std::move(l));
            }
        }
        else
        {
            out.push_back(make_leaf(path, m.type, std::move(t), m, under_const));
        }
        path.pop_back();
    }
}

void collect_slots(const StructType& a, const StructType& b, std::vector<int>& path, std::vector<std::vector<int>>& out,
                   int depth)
{
    if (depth > 64)
    {
        return;
    }
    if (&a == &b)
    {
        out.push_back(path);
    }
    for (size_t k {0U}; k < a.members.size(); ++k)
    {
        const Type& t {a.members[k].type};
        if (!t.is_struct() || t.struct_type == nullptr)
        {
            continue;
        }
        path.push_back(static_cast<int>(k));
        collect_slots(*t.struct_type, b, path, out, depth + 1);
        path.pop_back();
    }
}
} // namespace

namespace {
std::vector<StructLeaf> leaves_in_view(const StructType& s, const std::string& root_text, bool arrow, LeafView view)
{
    std::vector<StructLeaf> out;
    std::vector<int> path;
    collect_leaves(s, path, root_text, arrow, out, 0, view, false);
    return out;
}
} // namespace

std::vector<StructLeaf> struct_leaves(const StructType& s, const std::string& root_text, bool arrow)
{
    return leaves_in_view(s, root_text, arrow, LeafView::Old);
}

std::vector<StructLeaf> struct_object_leaves(const StructType& s, const std::string& root_text, bool arrow)
{
    return leaves_in_view(s, root_text, arrow, LeafView::Object);
}

// Decision 0064 item 12 (Part E, slice 4): the value view of a type of depth 2 or more IS value_cells, cell for cell (one enumeration, defined once: the encoder reads the same list).  Each leaf
// carries the cell's `steps`; `path` is its member steps, `elem` its first index step; the flags are those of the last member on the way (as the leaves of depth 1 have them).
std::vector<StructLeaf> struct_value_leaves(const StructType& s, const std::string& root_text, bool arrow)
{
    const Type self {Type::structure(&s)};
    if (type_index_depth(self) < 2U)
    {
        return leaves_in_view(s, root_text, arrow, LeafView::Value);
    }
    std::vector<StructLeaf> out;
    for (const ValueCell& c : value_cells(self, root_text, arrow))
    {
        StructLeaf l;
        l.type = c.type;
        l.text = c.text;
        l.steps = c.steps;
        l.is_const = c.is_const;
        Type cur {self};
        const StructMember* last {nullptr};
        for (const ValueStep& st : c.steps)
        {
            if (!st.index)
            {
                l.path.push_back(static_cast<int>(st.value));
                last = cur.struct_type != nullptr && st.value < cur.struct_type->members.size()
                           ? &cur.struct_type->members[static_cast<size_t>(st.value)]
                           : nullptr;
                cur = last != nullptr ? last->type : Type::void_type();
            }
            else
            {
                if (l.elem < 0)
                {
                    l.elem = static_cast<int>(st.value);
                }
                cur = cur.element != nullptr ? *cur.element : Type::void_type();
            }
        }
        if (last != nullptr)
        {
            l.owning = last->owning;
            l.ref_to_uninit = last->ref_to_uninit;
        }
        out.push_back(std::move(l));
    }
    return out;
}

unsigned long long LeafPath::cells() const
{
    unsigned long long n {1U};
    for (const LeafStep& st : steps)
    {
        if (st.kind == LeafStep::Kind::Index)
        {
            n *= st.count;
        }
    }
    return n;
}

size_t LeafPath::indexes() const
{
    size_t n {0U};
    for (const LeafStep& st : steps)
    {
        n += st.kind == LeafStep::Kind::Index ? 1U : 0U;
    }
    return n;
}

std::vector<int> LeafPath::members() const
{
    std::vector<int> out;
    for (const LeafStep& st : steps)
    {
        if (st.kind == LeafStep::Kind::Member)
        {
            out.push_back(st.member);
        }
    }
    return out;
}

namespace {
// The leaf paths below `t` (decision 0064 item 4): `steps` and `text` are the way to `t`.  `pending_index` is an index step's spelling `[]` that a following step writes (the trailing index
// step is not spelled, as struct_object_leaves does not spell it).  `owning` and `ref_to_uninit` are the flags of the member that holds `t`.
void collect_paths(const Type& t, std::vector<LeafStep>& steps, const std::string& text, bool first_arrow, bool owning,
                   bool ref_to_uninit, bool is_const, bool pending_index, std::vector<LeafPath>& out, int depth)
{
    if (depth > 64)
    {
        return; // a by-value cycle is a check_program error
    }
    const std::string spelled {text + (pending_index ? "[]" : "")};
    if (t.is_struct() && t.struct_type != nullptr)
    {
        const StructType& s {*t.struct_type};
        for (size_t k {0U}; k < s.members.size(); ++k)
        {
            const StructMember& m {s.members[k]};
            const std::string name {m.name.empty() ? "<" + std::to_string(k) + ">" : m.name};
            const std::string next {spelled.empty() ? name : spelled + (first_arrow ? "->" : ".") + name};
            steps.push_back(LeafStep {LeafStep::Kind::Member, static_cast<int>(k), 0U});
            collect_paths(m.type, steps, next, false, m.owning, m.ref_to_uninit, is_const || m.is_const, false, out,
                          depth + 1);
            steps.pop_back();
        }
        return;
    }
    if (t.is_array() && t.element != nullptr)
    {
        steps.push_back(LeafStep {LeafStep::Kind::Index, 0, t.count});
        collect_paths(*t.element, steps, spelled, first_arrow, owning, ref_to_uninit, is_const, true, out, depth + 1);
        steps.pop_back();
        return;
    }
    LeafPath p;
    p.steps = steps;
    p.type = t;
    p.text = text;
    p.owning = owning;
    p.ref_to_uninit = ref_to_uninit;
    p.is_const = is_const;
    out.push_back(std::move(p));
}
} // namespace

std::vector<LeafPath> object_leaf_paths(const Type& t, const std::string& root_text, bool arrow)
{
    std::vector<LeafPath> out;
    std::vector<LeafStep> steps;
    collect_paths(t, steps, root_text, arrow, false, false, false, false, out, 0);
    return out;
}

namespace {
// One walk for value_cells: `steps` and `text` are the way to `t`.  `after_index` is set once an index step has been taken, and `aggregate` once an index step is followed by another step.
void collect_cells(const Type& t, std::vector<ValueStep>& steps, const std::string& text, bool first_arrow,
                   unsigned indexes, bool aggregate, bool is_const, std::vector<ValueCell>& out, bool& complete,
                   size_t max_cells, int depth)
{
    if (!complete)
    {
        return;
    }
    if (depth > 64)
    {
        complete = false; // a by-value cycle is a check_program error
        return;
    }
    if (t.is_struct() && t.struct_type != nullptr)
    {
        const StructType& s {*t.struct_type};
        for (size_t k {0U}; k < s.members.size() && complete; ++k)
        {
            const StructMember& m {s.members[k]};
            const std::string name {m.name.empty() ? "<" + std::to_string(k) + ">" : m.name};
            const std::string next {text.empty() ? name : text + (first_arrow ? "->" : ".") + name};
            steps.push_back(ValueStep {false, k});
            // a step after an index step makes the cells below it cells of an array OF aggregates
            collect_cells(m.type, steps, next, false, indexes, aggregate || indexes > 0U, is_const || m.is_const, out,
                          complete, max_cells, depth + 1);
            steps.pop_back();
        }
        return;
    }
    if (t.is_array() && t.element != nullptr)
    {
        for (unsigned long long i {0U}; i < t.count && complete; ++i)
        {
            steps.push_back(ValueStep {true, i, t.element->is_array()});
            collect_cells(*t.element, steps, text + "[" + std::to_string(i) + "]", false, indexes + 1U,
                          aggregate || indexes > 0U, is_const, out, complete, max_cells, depth + 1);
            steps.pop_back();
        }
        return;
    }
    if (out.size() >= max_cells)
    {
        complete = false;
        return;
    }
    ValueCell c;
    c.steps = steps;
    c.type = t;
    c.text = text;
    c.indexes = indexes;
    c.aggregate_below = aggregate;
    c.is_const = is_const;
    out.push_back(std::move(c));
}
} // namespace

std::vector<ValueCell> value_cells(const Type& t, const std::string& root_text, bool arrow, bool* complete,
                                   size_t max_cells)
{
    std::vector<ValueCell> out;
    std::vector<ValueStep> steps;
    bool whole {true};
    collect_cells(t, steps, root_text, arrow, 0U, false, false, out, whole, max_cells, 0);
    if (complete != nullptr)
    {
        *complete = whole;
    }
    return out;
}

unsigned type_index_depth(const Type& t)
{
    unsigned most {0U};
    for (const LeafPath& p : object_leaf_paths(t))
    {
        most = std::max(most, static_cast<unsigned>(p.indexes()));
    }
    return most;
}

unsigned long long value_index_cells(const Type& t)
{
    unsigned long long n {0U};
    for (const LeafPath& p : object_leaf_paths(t))
    {
        if (p.indexes() >= 1U)
        {
            n += p.cells();
        }
    }
    return n;
}

unsigned long long copied_index_cells(const Type& t)
{
    unsigned long long n {0U};
    for (const LeafPath& p : object_leaf_paths(t))
    {
        // an index step that is not the path's last step: the cells below it are in an array of aggregates
        bool inside {false};
        for (size_t k {0U}; k + 1U < p.steps.size(); ++k)
        {
            inside = inside || p.steps[k].kind == LeafStep::Kind::Index;
        }
        if (inside)
        {
            n += p.cells();
        }
    }
    return n;
}

namespace {
bool has_const_leaf_at(const Type& t, int depth)
{
    if (depth > 64)
    {
        return false; // a by-value cycle is a check_program error
    }
    if (t.is_array() && t.element != nullptr)
    {
        return has_const_leaf_at(*t.element, depth + 1);
    }
    if (!t.is_struct() || t.struct_type == nullptr)
    {
        return false;
    }
    for (const StructMember& m : t.struct_type->members)
    {
        if (m.is_const || has_const_leaf_at(m.type, depth + 1))
        {
            return true;
        }
    }
    return false;
}
} // namespace

bool has_const_leaf(const Type& t)
{
    return has_const_leaf_at(t, 0);
}

std::vector<std::vector<int>> struct_slots_of(const StructType& a, const StructType& b)
{
    std::vector<std::vector<int>> out;
    std::vector<int> path;
    collect_slots(a, b, path, out, 0);
    return out;
}

Type struct_member_type(const StructType& s, const std::vector<int>& path)
{
    Type cur {Type::structure(&s)};
    for (int k : path)
    {
        if (!cur.is_struct() || cur.struct_type == nullptr || k < 0 ||
            static_cast<size_t>(k) >= cur.struct_type->members.size())
        {
            return Type::void_type();
        }
        cur = cur.struct_type->members[static_cast<size_t>(k)].type;
    }
    return cur;
}

void scan_assigned_expr(const Expr* e, std::set<int>& assigned)
{
    if (e == nullptr)
    {
        return;
    }
    if (e->kind == Expr::Kind::AssignE && e->var != nullptr)
    {
        assigned.insert(e->var->id);
    }
    for (const Expr* x : {e->a, e->b, e->c})
    {
        scan_assigned_expr(x, assigned);
    }
    for (const Expr* x : e->args)
    {
        scan_assigned_expr(x, assigned);
    }
}

void scan_assigned(const Stmt& s, std::set<int>& assigned, std::set<int>& declared)
{
    switch (s.kind)
    {
        case Stmt::Kind::Decl:
            declared.insert(s.var->id);
            scan_assigned_expr(s.expr, assigned);
            break;
        case Stmt::Kind::Assign:
            assigned.insert(s.var->id);
            scan_assigned_expr(s.expr, assigned);
            break;
        // record 0074 item 15 (Part G): a ghost local's declaration and assignment are a local's: a GhostAssign is a write of the loop (Viper havocs the local at the loop head, the invariant states it)
        case Stmt::Kind::GhostDecl:
            declared.insert(s.var->id);
            scan_assigned_expr(s.expr, assigned);
            break;
        case Stmt::Kind::GhostAssign:
            assigned.insert(s.var->id);
            scan_assigned_expr(s.expr, assigned);
            break;
        // record 0074 items 16 and 18 (Part L): a lemma call writes no local (its arguments are annotation expressions), scanned as an expression statement's call is
        case Stmt::Kind::GhostCall:
        case Stmt::Kind::ExprStmt:
        case Stmt::Kind::Return:
        case Stmt::Kind::Check:
            scan_assigned_expr(s.expr, assigned);
            break;
        // record 0077 item 7: a give-back writes no VIR variable
        case Stmt::Kind::GiveBack:
            break;
        case Stmt::Kind::If:
            scan_assigned_expr(s.expr, assigned);
            if (s.then_body != nullptr)
            {
                scan_assigned(*s.then_body, assigned, declared);
            }
            if (s.else_body != nullptr)
            {
                scan_assigned(*s.else_body, assigned, declared);
            }
            break;
        case Stmt::Kind::While:
            scan_assigned_expr(s.expr, assigned);
            if (s.body != nullptr)
            {
                scan_assigned(*s.body, assigned, declared);
            }
            if (s.step != nullptr)
            {
                scan_assigned(*s.step, assigned, declared);
            }
            break;
        case Stmt::Kind::Switch:
            scan_assigned_expr(s.expr, assigned);
            if (s.body != nullptr)
            {
                scan_assigned(*s.body, assigned, declared);
            }
            break;
        case Stmt::Kind::Block:
            for (const Stmt* c : s.stmts)
            {
                scan_assigned(*c, assigned, declared);
            }
            break;
        // `*addr = expr`: either operand may hold an assignment (`*(p = q) = 1`, `*p = (q = r, 1)`)
        case Stmt::Kind::Store:
            scan_assigned_expr(s.addr, assigned);
            scan_assigned_expr(s.expr, assigned);
            break;
        // decision 0063: the two addresses of an array statement (check_program refuses them until part B); scanned like a Store's operands
        case Stmt::Kind::ArrayZero:
        case Stmt::Kind::ArrayCopy:
            scan_assigned_expr(s.addr, assigned);
            scan_assigned_expr(s.expr, assigned);
            break;
        // a constant (or none): no assignment, scanned so that every Stmt kind with an expression is covered
        case Stmt::Kind::Case:
            scan_assigned_expr(s.expr, assigned);
            break;
        // record 0069 item 2: the instance (a pointer variable's value): no assignment, scanned as every Stmt kind with an expression is
        case Stmt::Kind::Fold:
        case Stmt::Kind::Unfold:
            scan_assigned_expr(s.expr, assigned);
            break;
        case Stmt::Kind::Break:
        case Stmt::Kind::Continue:
        case Stmt::Kind::Goto:
        case Stmt::Kind::Label:
            break; // no expression
    }
}

std::set<int> assigned_params(const Function& f)
{
    std::set<int> out;
    if (f.body == nullptr)
    {
        return out;
    }
    std::set<int> assigned;
    std::set<int> declared;
    scan_assigned(*f.body, assigned, declared);
    for (size_t k {0U}; k < f.params.size(); ++k)
    {
        if (f.params[k].type.is_ptr() && assigned.count(f.param_var(static_cast<int>(k))->id) != 0U)
        {
            out.insert(static_cast<int>(k));
        }
    }
    return out;
}

std::set<int> assigned_vars(const Function& f)
{
    std::set<int> assigned;
    if (f.body == nullptr)
    {
        return assigned;
    }
    std::set<int> declared;
    scan_assigned(*f.body, assigned, declared);
    return assigned;
}

int Function::add_param(std::string name, Type type, SrcLoc loc)
{
    const int k {static_cast<int>(params.size())};
    params.push_back(Param {name, type, loc, std::string()});
    Var* v {new_local(name.empty() ? "arg" + std::to_string(k) : name, type, std::move(loc))};
    v->is_param_copy = true;
    v->param_index = k;
    param_vars_.push_back(locals_.size() - 1U);
    return k;
}

Var* Function::new_local(std::string name, Type type, SrcLoc loc)
{
    auto v {std::make_unique<Var>()};
    v->id = static_cast<int>(locals_.size());
    v->name = std::move(name);
    v->type = type;
    v->loc = std::move(loc);
    locals_.push_back(std::move(v));
    return locals_.back().get();
}

Var* Function::new_ghost_local(std::string name, Type type, SrcLoc loc)
{
    Var* v {new_local(std::move(name), type, std::move(loc))};
    v->ghost = true;
    return v;
}

void Function::mark_address_taken(const Var* v)
{
    if (v == nullptr || v->id < 0 || static_cast<size_t>(v->id) >= locals_.size() ||
        locals_[static_cast<size_t>(v->id)].get() != v)
    {
        return;
    }
    locals_[static_cast<size_t>(v->id)]->address_taken = true;
}

void Function::mark_frozen(const Var* v, bool members_only)
{
    if (v == nullptr || v->id < 0 || static_cast<size_t>(v->id) >= locals_.size() ||
        locals_[static_cast<size_t>(v->id)].get() != v)
    {
        return;
    }
    Var& local {*locals_[static_cast<size_t>(v->id)]};
    local.frozen_members = members_only && (!local.frozen || local.frozen_members);
    local.frozen = true;
    if (local.is_param_copy && local.param_index >= 0 && static_cast<size_t>(local.param_index) < params.size() &&
        param_var(local.param_index) == v)
    {
        params[static_cast<size_t>(local.param_index)].frozen = true;
        params[static_cast<size_t>(local.param_index)].frozen_members = local.frozen_members;
    }
}

Global* Program::add_global(std::string c_name, Type type, SrcLoc loc, const Function* owner)
{
    Global& g {globals_.emplace_back()};
    g.id = static_cast<int>(globals_.size()) - 1;
    g.c_name = std::move(c_name);
    g.type = type;
    g.loc = std::move(loc);
    g.owner = owner;
    return &g;
}

Literal* Program::add_literal(std::vector<int> bytes, Type element, SrcLoc loc)
{
    Literal& l {literals_.emplace_back()};
    l.id = static_cast<int>(literals_.size());
    l.bytes = std::move(bytes);
    l.element = std::move(element);
    l.loc = std::move(loc);
    return &l;
}

int literal_cell(const Literal& l, size_t i)
{
    // the signed 8-bit reading of the byte (record 0075 item 8: plain `char` is signed in the model, as Part A's array initializers read it); the terminator is the cell after the bytes
    if (i >= l.bytes.size())
    {
        return 0;
    }
    const int b {l.bytes[i]};
    return b >= 128 ? b - 256 : b;
}

std::string Global::viper_name() const
{
    auto ident = [](const std::string& s)
    {
        std::string r;
        for (char ch : s)
        {
            r += (std::isalnum(static_cast<unsigned char>(ch)) != 0 || ch == '_') ? ch : '_';
        }
        return r;
    };
    std::string n {"GB_"};
    if (owner != nullptr)
    {
        n += ident(owner->c_name) + "__";
    }
    return n + ident(c_name) + "__" + std::to_string(id);
}

Type Program::pointer_to(const Type& pointee)
{
    for (const Type& t : pointees_)
    {
        if (t == pointee)
        {
            return Type {Type::Kind::Ptr, nullptr, &t, nullptr, nullptr, 0U};
        }
    }
    pointees_.push_back(pointee);
    return Type {Type::Kind::Ptr, nullptr, &pointees_.back(), nullptr, nullptr, 0U};
}

Type Program::array_of(const Type& element, unsigned long long count)
{
    for (const Type& t : pointees_)
    {
        if (t == element)
        {
            return Type {Type::Kind::Array, nullptr, nullptr, nullptr, &t, count};
        }
    }
    pointees_.push_back(element);
    return Type {Type::Kind::Array, nullptr, nullptr, nullptr, &pointees_.back(), count};
}

Type Program::seq_of(const Type& element)
{
    if (!element.is_int() || element.int_type == nullptr || element.int_type->is_enum || element.int_type->is_fn)
    {
        throw std::logic_error(
            "Program::seq_of: the element of a sequence is an integer type that is no enumeration (record 0074 item 1)");
    }
    for (const Type& t : pointees_)
    {
        if (t == element)
        {
            return Type {Type::Kind::Seq, nullptr, nullptr, nullptr, &t, 0U};
        }
    }
    pointees_.push_back(element);
    return Type {Type::Kind::Seq, nullptr, nullptr, nullptr, &pointees_.back(), 0U};
}

StructType* Program::add_struct(const std::string& tag, const std::string& c_name, SrcLoc loc)
{
    StructType& st {structs_.emplace_back()};
    st.id = static_cast<int>(structs_.size()) - 1;
    st.tag = tag;
    std::string clean;
    for (char ch : tag)
    {
        clean += (std::isalnum(static_cast<unsigned char>(ch)) != 0 || ch == '_') ? ch : '_';
    }
    st.name = "struct_" + std::to_string(st.id) + "_" + (clean.empty() ? "anon" : clean);
    st.c_name = c_name;
    st.loc = std::move(loc);
    return &st;
}

int Program::add_member(StructType* s, std::string name, Type type, SrcLoc loc)
{
    s->members.push_back(StructMember {std::move(name), type, std::move(loc)});
    return static_cast<int>(s->members.size()) - 1;
}

const IntType* Program::int_type(const std::string& name, int bits, bool is_signed)
{
    for (const auto& t : int_types_)
    {
        if (t->bits == bits && t->is_signed == is_signed)
        {
            return t.get();
        }
    }
    auto t {std::make_unique<IntType>()};
    t->name = name;
    t->bits = bits;
    t->is_signed = is_signed;
    int_types_.push_back(std::move(t));
    return int_types_.back().get();
}

const IntType* Program::int_type_of(int bits, bool is_signed)
{
    return int_type((is_signed ? "int" : "uint") + std::to_string(bits), bits, is_signed);
}

const IntType* Program::enum_type(const std::string& name, int bits, bool is_signed, bool is_scoped,
                                  const std::string& lo, const std::string& hi)
{
    auto t {std::make_unique<IntType>()};
    t->name = name;
    t->bits = bits;
    t->is_signed = is_signed;
    t->is_enum = true;
    t->is_scoped = is_scoped;
    t->lo = lo;
    t->hi = hi;
    enum_types_.push_back(std::move(t));
    return enum_types_.back().get();
}

FnType* Program::add_fn_type(const std::string& c_name, Type ret, std::vector<Param> params, SrcLoc loc)
{
    auto v {std::make_unique<IntType>()};
    v->name = "pointer to `" + c_name + "`";
    v->is_fn = true;
    FnType& k {fn_types_.emplace_back()};
    k.id = static_cast<int>(fn_types_.size());
    k.c_name = c_name;
    k.ret = ret;
    k.params = std::move(params);
    k.loc = std::move(loc);
    v->fn = &k;
    k.value_type = v.get();
    fn_int_types_.push_back(std::move(v));
    return &k;
}

int Program::fn_convert(FnType* k, const Function* f, SrcLoc site)
{
    const auto n {fn_numbers_.find(f)};
    const int number {n != fn_numbers_.end() ? n->second : static_cast<int>(fn_numbers_.size()) + 1};
    const auto sealed {
        [this, k, f]
        {
            if (fn_types_sealed_)
            {
                throw std::logic_error("Program::fn_convert: `" + f->c_name + "` is converted to a pointer to `" +
                                       k->c_name +
                                       "` after the function types were sealed, and no dispatcher would have its "
                                       "branch (record 0076 item 24)");
            }
        }};
    for (FnType::Implementer& i : k->implementers)
    {
        if (i.f == f)
        {
            // the earlier position in source order (the encoder may reach a later conversion first)
            if (site.file == i.site.file &&
                (site.line < i.site.line || (site.line == i.site.line && site.column < i.site.column)))
            {
                sealed();
                i.site = std::move(site);
            }
            return number;
        }
    }
    sealed();
    fn_numbers_.emplace(f, number);
    k->implementers.push_back(FnType::Implementer {f, number, std::move(site)});
    return number;
}

Function* Program::add_function(std::string c_name, Type ret, SrcLoc loc, SrcLoc end_loc)
{
    Function& f {functions_.emplace_back()};
    f.id = static_cast<int>(functions_.size()) - 1;
    f.c_name = std::move(c_name);
    f.ret = ret;
    f.loc = std::move(loc);
    f.end_loc = std::move(end_loc);
    return &f;
}

NamedConst* Program::add_named_const(std::string c_name, Type type, SrcLoc loc, const Expr* init, std::string value)
{
    NamedConst& c {named_consts_.emplace_back()};
    c.id = static_cast<int>(named_consts_.size()) - 1;
    c.c_name = std::move(c_name);
    c.type = type;
    c.loc = std::move(loc);
    c.init = init;
    c.value = std::move(value);
    return &c;
}

NamedConst* Program::add_static_assertion(SrcLoc loc, const Expr* condition)
{
    NamedConst& c {named_consts_.emplace_back()};
    c.id = static_cast<int>(named_consts_.size()) - 1;
    c.c_name = "static_assert";
    c.type = Type::bool_type();
    c.loc = std::move(loc);
    c.init = condition;
    c.value = "1";
    c.kind = NamedConst::Kind::StaticAssertion;
    return &c;
}

NamedConst* Function::add_local_static_assertion(SrcLoc loc, const Expr* condition)
{
    NamedConst& c {local_consts_.emplace_back()};
    c.id = static_cast<int>(local_consts_.size()) - 1;
    c.c_name = "static_assert";
    c.type = Type::bool_type();
    c.loc = std::move(loc);
    c.init = condition;
    c.value = "1";
    c.kind = NamedConst::Kind::StaticAssertion;
    return &c;
}

NamedConst* Function::add_local_const(std::string c_name, Type type, SrcLoc loc, const Expr* init, std::string value)
{
    NamedConst& c {local_consts_.emplace_back()};
    c.id = static_cast<int>(local_consts_.size()) - 1;
    c.c_name = std::move(c_name);
    c.type = type;
    c.loc = std::move(loc);
    c.init = init;
    c.value = std::move(value);
    return &c;
}

const IntType* promoted(Program& p, const IntType* t)
{
    if (t->bits < p.c_int_bits())
    {
        return p.int_type_of(p.c_int_bits(), true);
    }
    return t;
}

const IntType* usual_arithmetic(Program& p, const IntType* a, const IntType* b)
{
    if (a->is_signed == b->is_signed)
    {
        return a->bits >= b->bits ? a : b;
    }
    const IntType* s {a->is_signed ? a : b};
    const IntType* u {a->is_signed ? b : a};
    if (u->bits >= s->bits)
    {
        return p.int_type_of(u->bits, false);
    }
    return s;
}

// ---- Builder ------------------------------------------------------------------------------------------------

namespace {
Expr* fresh(Program& p, Expr::Kind k, Type t, SrcLoc loc)
{
    Expr* e {p.new_expr()};
    e->kind = k;
    e->type = t;
    e->loc = std::move(loc);
    return e;
}
Stmt* fresh_stmt(Program& p, Stmt::Kind k, SrcLoc loc)
{
    Stmt* s {p.new_stmt()};
    s->kind = k;
    s->loc = std::move(loc);
    return s;
}
} // namespace

const Expr* Builder::int_const(Type t, std::string decimal, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Const, t, std::move(loc))};
    e->value = std::move(decimal);
    return e;
}

const Expr* Builder::bool_const(bool value, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Const, Type::bool_type(), std::move(loc))};
    e->value = value ? "true" : "false";
    return e;
}

const Expr* Builder::fn_value(FnType* k, const Function* f, SrcLoc loc)
{
    const int number {p_.fn_convert(k, f, loc)};
    Expr* e {fresh(p_, Expr::Kind::Const, Type::integer(k->value_type), std::move(loc))};
    e->value = std::to_string(number);
    e->c_text = f->c_name;
    return e;
}

const Expr* Builder::fn_null(const FnType* k, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Const, Type::integer(k->value_type), std::move(loc))};
    e->value = "0";
    return e;
}

const Expr* Builder::local(const Var* v, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Local, v->type, std::move(loc))};
    e->var = v;
    return e;
}

const Expr* Builder::formal(const Function& f, int k, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Formal, f.params[static_cast<size_t>(k)].type, std::move(loc))};
    e->index = k;
    return e;
}

const Expr* Builder::result(const Function& f, SrcLoc loc)
{
    return fresh(p_, Expr::Kind::Result, f.ret, std::move(loc));
}

const Expr* Builder::old(const Expr* a, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Old, a->type, std::move(loc))};
    e->a = a;
    return e;
}

const Expr* Builder::unary(UnaryOp op, const Expr* a, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Unary, op == UnaryOp::Not ? Type::bool_type() : a->type, std::move(loc))};
    e->uop = op;
    e->a = a;
    return e;
}

const Expr* Builder::binary(BinaryOp op, const Expr* a, const Expr* b, SrcLoc loc)
{
    Type t {a->type};
    switch (op)
    {
        case BinaryOp::Lt:
        case BinaryOp::Le:
        case BinaryOp::Gt:
        case BinaryOp::Ge:
        case BinaryOp::Eq:
        case BinaryOp::Ne:
        case BinaryOp::LAnd:
        case BinaryOp::LOr:
            t = Type::bool_type();
            break;
        default:
            break;
    }
    Expr* e {fresh(p_, Expr::Kind::Binary, t, std::move(loc))};
    e->bop = op;
    e->a = a;
    e->b = b;
    return e;
}

const Expr* Builder::cond(const Expr* c, const Expr* a, const Expr* b, SrcLoc loc)
{
    // A Null arm takes the other arm's pointer type (decision 0032 item 7).
    const Type t {a->kind == Expr::Kind::Null && b->type.is_ptr() ? b->type : a->type};
    Expr* e {fresh(p_, Expr::Kind::Cond, t, std::move(loc))};
    e->a = c;
    e->b = a;
    e->c = b;
    return e;
}

const Expr* Builder::convert(Type to, const Expr* a, bool explicit_cast, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Convert, to, std::move(loc))};
    e->a = a;
    e->explicit_cast = explicit_cast;
    return e;
}

const Expr* Builder::to_bool(const Expr* a, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::ToBool, Type::bool_type(), std::move(loc))};
    e->a = a;
    return e;
}

const Expr* Builder::bool_to_int(Type to, const Expr* a, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::BoolToInt, to, std::move(loc))};
    e->a = a;
    return e;
}

const Expr* Builder::call(const Function* callee, std::vector<const Expr*> args, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Call, callee->ret, std::move(loc))};
    e->callee = callee;
    e->args = std::move(args);
    return e;
}

const Expr* Builder::call(const Function* callee, std::vector<const Expr*> args, SrcLoc loc,
                          std::vector<StrArg> str_args)
{
    Expr* e {const_cast<Expr*>(call(callee, std::move(args), std::move(loc)))};
    e->str_args = std::move(str_args);
    return e;
}

const Expr* Builder::apply(const Function* callee, std::vector<const Expr*> args, std::string text, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Apply, callee->ret, std::move(loc))};
    e->callee = callee;
    e->args = std::move(args);
    e->c_text = std::move(text);
    return e;
}

const Expr* Builder::report_at(const Expr* a, SrcLoc loc, std::string note)
{
    Expr* e {fresh(p_, Expr::Kind::ReportAt, a->type, std::move(loc))};
    e->a = a;
    e->value = std::move(note);
    return e;
}

const Expr* Builder::spelled(const Expr* e, std::string c_type_name)
{
    const_cast<Expr*>(e)->c_type_name = std::move(c_type_name);
    return e;
}

const Expr* Builder::text(const Expr* e, std::string c_text)
{
    const_cast<Expr*>(e)->c_text = std::move(c_text);
    return e;
}

const Expr* Builder::atom(AtomKind kind, const Expr* ptr, int amount, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Atom, Type::bool_type(), std::move(loc))};
    e->atom = kind;
    e->a = ptr;
    e->amount = amount;
    if (ptr != nullptr && ptr->kind == Expr::Kind::MemberAddr)
    { // decision 0043: `owns(p->x)`, `reads(p->t)`
        const std::string place {place_text(*ptr)};
        if (!place.empty())
        {
            e->c_text = std::string(kind == AtomKind::Owns ? "owns(" : "reads(") + place + ")";
        }
    }
    else if (ptr != nullptr && !ptr->c_text.empty())
    {
        switch (kind)
        {
            case AtomKind::Owns:
                e->c_text = "owns(*" + ptr->c_text + ")";
                break;
            case AtomKind::Reads:
                e->c_text = "reads(*" + ptr->c_text + ")";
                break;
            case AtomKind::Live:
                e->c_text = "live(" + ptr->c_text + ")";
                break;
            case AtomKind::OwnsBlock:
                e->c_text = "owns_block(" + ptr->c_text + ")";
                break;
            case AtomKind::OwnsRange:
            case AtomKind::ReadsRange:
                break; // built by range_atom, which has the count; a range atom made here has no spelling and check_program refuses it (no count)
        }
    }
    return e;
}

const Expr* Builder::counted_block_atom(const Expr* ptr, const Expr* count, SrcLoc loc, bool zero_line)
{
    const Expr* atom_node {atom(AtomKind::OwnsBlock, ptr, -1, std::move(loc))};
    Expr* e {const_cast<Expr*>(atom_node)};
    // record 0065 item 16: the count is the block's length
    e->b = count;
    // record 0075 item 16: calloc's zero line
    e->zero_line = zero_line;
    if (ptr != nullptr && count != nullptr && !ptr->c_text.empty() && !count->c_text.empty())
    {
        e->c_text = "owns_block(" + ptr->c_text + ", " + count->c_text + ")";
    }
    return e;
}

const Expr* Builder::range_atom(AtomKind kind, const Expr* ptr, const Expr* count, int amount, SrcLoc loc,
                                const Expr* offset)
{
    Expr* e {fresh(p_, Expr::Kind::Atom, Type::bool_type(), std::move(loc))};
    e->atom = kind;
    e->a = ptr;
    e->b = count; // record 0060 item 3: the count is the atom's second operand
    // record 0065 item 8: the offset is the third operand (null = zero); a constant 0 is dropped to absent, so `owns_range(p + 0, n)` and `owns_range(&p[0], n)` are `owns_range(p, n)`
    // in VIR and in the emitted text
    e->c = offset != nullptr && offset->kind == Expr::Kind::Const && offset->type.is_int() && offset->value == "0"
               ? nullptr
               : offset;
    e->amount = amount;
    if (e->c == nullptr && ptr != nullptr && count != nullptr && !ptr->c_text.empty() && !count->c_text.empty())
    {
        e->c_text = std::string(kind == AtomKind::OwnsRange ? "owns_range(" : "reads_range(") + ptr->c_text + ", " +
                    count->c_text + ")";
    }
    return e;
}

void Builder::give_entry_args(Function& entry, SrcLoc loc)
{
    if (entry.params.size() != 2U || !entry.requires_.empty() || !entry.params[0U].type.is_int())
    {
        throw std::logic_error(
            "Builder::give_entry_args: the entry has exactly two parameters, the first an integer, and no requires yet (record 0075 item 17)");
    }
    const Expr* argc {formal(entry, 0, loc)};
    text(argc, entry.params[0U].name.empty() ? std::string {"argc"} : entry.params[0U].name);
    const Expr* argv {formal(entry, 1, loc)};
    text(argv, entry.params[1U].name.empty() ? std::string {"argv"} : entry.params[1U].name);
    const Expr* one {int_const(entry.params[0U].type, "1", loc)};
    const Expr* count {binary(BinaryOp::Add, argc, one, loc)};
    text(count, argc->c_text + " + 1");
    const Expr* atom {range_atom(AtomKind::ReadsRange, argv, count, 0, loc)};
    Clause c;
    c.expr = atom;
    c.loc = loc;
    c.entry_args = true;
    entry.requires_.push_back(std::move(c));
}

const Expr* Builder::str_len(const Expr* formal, Type size_t_type, SrcLoc loc)
{
    if (formal == nullptr || formal->kind != Expr::Kind::Formal || !size_t_type.is_int())
    {
        throw std::logic_error(
            "Builder::str_len: the operand is a Formal and the type an integer type (record 0075 item 4)");
    }
    Expr* e {fresh(p_, Expr::Kind::StrLen, size_t_type, std::move(loc))};
    e->a = formal;
    if (!formal->c_text.empty())
    {
        e->c_text = "cerastes_strlen(" + formal->c_text + ")";
    }
    return e;
}

const Expr* Builder::str_result(const Expr* result, const Expr* formal, SrcLoc loc)
{
    if (result == nullptr || result->kind != Expr::Kind::Result || formal == nullptr ||
        formal->kind != Expr::Kind::Formal || !result->type.is_ptr() || !(result->type == formal->type))
    {
        throw std::logic_error("Builder::str_result: the operands are a Result and a Formal of one pointer type "
                               "(record 0078 item 12)");
    }
    Expr* e {fresh(p_, Expr::Kind::StrResult, Type::bool_type(), std::move(loc))};
    e->a = result;
    e->b = formal;
    if (!result->c_text.empty())
    {
        e->c_text = "cerastes_string(" + result->c_text + ")";
    }
    return e;
}

const Expr* Builder::str_rest(const Expr* result, const Expr* formal, Type size_t_type, SrcLoc loc)
{
    if (result == nullptr || result->kind != Expr::Kind::Result || formal == nullptr ||
        formal->kind != Expr::Kind::Formal || !result->type.is_ptr() || !(result->type == formal->type) ||
        !size_t_type.is_int())
    {
        throw std::logic_error("Builder::str_rest: the operands are a Result and a Formal of one pointer type and "
                               "the type an integer type (record 0078 item 12)");
    }
    Expr* e {fresh(p_, Expr::Kind::StrRest, size_t_type, std::move(loc))};
    e->a = result;
    e->b = formal;
    if (!result->c_text.empty())
    {
        e->c_text = "cerastes_strlen(" + result->c_text + ")";
    }
    return e;
}

const Expr* Builder::string_atom(AtomKind kind, const Expr* formal, Type size_t_type, int amount, SrcLoc loc)
{
    if (!is_range_atom(kind))
    {
        throw std::logic_error("Builder::string_atom: the kind is OwnsRange or ReadsRange (record 0075 item 3)");
    }
    const Expr* len {str_len(formal, size_t_type, loc)};
    const Expr* one {int_const(size_t_type, "1", loc)};
    const Expr* count {binary(BinaryOp::Add, len, one, loc)};
    const Expr* node {range_atom(kind, formal, count, amount, loc)};
    Expr* e {const_cast<Expr*>(node)};
    e->string_atom = true;
    e->c_text = formal != nullptr && !formal->c_text.empty()
                    ? std::string(kind == AtomKind::OwnsRange ? "cerastes_owns_string(" : "cerastes_string(") +
                          formal->c_text + ")"
                    : std::string();
    return e;
}

const Expr* Builder::global_atom(AtomKind kind, const Expr* global_addr, int amount, SrcLoc loc, bool implicit)
{
    Expr* e {fresh(p_, Expr::Kind::Atom, Type::bool_type(), loc)};
    e->atom = kind;
    e->a = global_addr;
    e->amount = amount;
    e->implicit_atom = implicit;
    // Decision 0063 item 7: `owns(g)` and `reads(g)` of a global or `static` array of N elements is the range atom over the whole array, `owns_range`/`reads_range` of its first slot with
    // the literal count N (the atom's `a` is the array's address, `GlobalAddr`, a pointer to the array; the lowering reads its place as the global's key and its elements by slot).  Its
    // spelling is the user's (`owns(g)`).
    if (global_addr != nullptr && global_addr->kind == Expr::Kind::GlobalAddr && global_addr->global != nullptr &&
        global_addr->global->type.is_array() && (kind == AtomKind::Owns || kind == AtomKind::Reads))
    {
        e->atom = kind == AtomKind::Owns ? AtomKind::OwnsRange : AtomKind::ReadsRange;
        Expr* n {fresh(p_, Expr::Kind::Const, Type::integer(p_.int_type_of(64, true)), std::move(loc))};
        n->value = std::to_string(global_addr->global->type.count);
        n->c_text = n->value;
        e->b = n;
        e->c_text = std::string(kind == AtomKind::Owns ? "owns(" : "reads(") + global_addr->global->c_name + ")";
        return e;
    }
    if (global_addr != nullptr && global_addr->global != nullptr)
    {
        const std::string& n {global_addr->global->c_name};
        switch (kind)
        {
            case AtomKind::Owns:
                e->c_text = "owns(" + n + ")";
                break;
            case AtomKind::Reads:
                e->c_text = "reads(" + n + ")";
                break;
            case AtomKind::Live:
                e->c_text = "live(&" + n + ")";
                break;
            case AtomKind::OwnsBlock:
            case AtomKind::OwnsRange:
            case AtomKind::ReadsRange:
                break; // never on a global (decision 0047 item 4: d2b; record 0060 item 3: a range's base is a parameter); check_program refuses it
        }
    }
    return e;
}

const Expr* Builder::null_const(Type ptr_type, SrcLoc loc)
{
    return fresh(p_, Expr::Kind::Null, ptr_type, std::move(loc));
}

const Expr* Builder::addr_of(const Var* v, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::AddrOf, p_.pointer_to(v->type), std::move(loc))};
    e->var = v;
    e->c_text = "&" + v->name;
    return e;
}

const Expr* Builder::global_addr(const Global* g, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::GlobalAddr, p_.pointer_to(g->type), std::move(loc))};
    e->global = g;
    e->c_text = "&" + g->c_name;
    return e;
}

const Expr* Builder::literal_addr(const Literal* l, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::LiteralAddr, p_.pointer_to(l->element), std::move(loc))};
    e->literal = l;
    e->c_text = "\"literal\"";
    return e;
}

const Expr* Builder::deref(const Expr* addr, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Deref,
                   addr->type.is_ptr() && addr->type.pointee != nullptr ? *addr->type.pointee : addr->type,
                   std::move(loc))};
    e->a = addr;
    if (addr->kind == Expr::Kind::GlobalAddr && addr->global != nullptr)
    {
        e->c_text = addr->global->c_name; // `*&g` is `g`
    }
    else if (addr->kind == Expr::Kind::MemberAddr)
    {
        e->c_text = place_text(*addr); // `*&p->x` is `p->x`
    }
    else if (addr->kind == Expr::Kind::ElemAddr)
    {
        e->c_text = place_text(*addr); // `*&a[i]` is `a[i]`
    }
    else if (!addr->c_text.empty())
    {
        e->c_text = "*" + addr->c_text;
    }
    return e;
}

namespace {
std::string elem_place(const Expr& ea);
// The place spelling of a MemberAddr (decision 0043 item 14): `p->x` for a pointer operand, `s.x` for the address of a struct local, `s.t.x` for a
// nested member, `g.x` for a global.  Empty when the operand has no spelling.
std::string member_place(const Expr& ma)
{
    if (ma.user_spelling && ma.c_text.size() > 1U && ma.c_text[0U] == '&')
    {
        return ma.c_text.substr(1U); // decision 0045 item 12
    }
    const Expr* op {ma.a};
    if (op == nullptr || !op->type.is_ptr() || op->type.pointee == nullptr || !op->type.pointee->is_struct() ||
        op->type.pointee->struct_type == nullptr)
    {
        return "";
    }
    const StructType& st {*op->type.pointee->struct_type};
    const size_t k {ma.index >= 0 ? static_cast<size_t>(ma.index) : st.members.size()};
    if (k >= st.members.size())
    {
        return "";
    }
    const std::string name {st.members[k].name.empty() ? "<" + std::to_string(k) + ">" : st.members[k].name};
    if (op->kind == Expr::Kind::MemberAddr)
    {
        const std::string base {member_place(*op)};
        return base.empty() ? std::string() : base + "." + name;
    }
    if (op->kind == Expr::Kind::ElemAddr && op->elem_form != ElemForm::Subscript)
    {
        // record 0065 item 3: a member of the element `p + i` is `(p + i)->x`, as written; no spelling of its own when the node has none
        return op->c_text.empty() ? std::string() : "(" + op->c_text + ")->" + name;
    }
    if (op->kind == Expr::Kind::ElemAddr)
    {
        // decision 0064 item 4: an element that is a structure: `v[i].x`, `p[i].x`, `m[i][j].x` (never `(&p[i])->x`)
        const std::string base {elem_place(*op)};
        return base.empty() ? std::string() : base + "." + name;
    }
    if (op->kind == Expr::Kind::AddrOf && op->var != nullptr)
    {
        return op->var->name + "." + name;
    }
    if (op->kind == Expr::Kind::GlobalAddr && op->global != nullptr)
    {
        return op->global->c_name + "." + name;
    }
    if (op->c_text.empty())
    {
        return "";
    }
    bool simple {true};
    for (char ch : op->c_text)
    {
        simple = simple && (std::isalnum(static_cast<unsigned char>(ch)) != 0 || ch == '_' || ch == ':');
    }
    return (simple ? op->c_text : "(" + op->c_text + ")") + "->" + name;
}

// The spelling of an element address's index: its `c_text`, or its value when it is a constant; empty when it has neither
std::string elem_index_text(const Expr* index)
{
    std::string idx {index->c_text};
    if (idx.empty() && index->kind == Expr::Kind::Const)
    {
        idx = index->value;
    }
    return idx;
}

// The spelling of the base of an element address: `a` for the address of a local array, `p` for a pointer operand, `g` for a global, `s.a` for an array member, `m[i]` for a row;
// empty when the base has no spelling.
std::string elem_root(const Expr* base)
{
    std::string root;
    if (base->kind == Expr::Kind::ElemAddr && base->elem_form != ElemForm::Subscript)
    {
        // record 0065 item 3: the base is itself `p + i` or `p - i`: its value's text, parenthesized (`(p + 1)[2]`, `(a + 1) + 1`)
        root = postfix_operand_text(base->c_text);
    }
    else if (base->kind == Expr::Kind::AddrOf && base->var != nullptr)
    {
        root = base->var->name;
    }
    else if (base->kind == Expr::Kind::GlobalAddr && base->global != nullptr)
    {
        root = base->global->c_name;
    }
    else if (base->kind == Expr::Kind::MemberAddr)
    {
        root = member_place(*base);
    }
    else if (base->kind == Expr::Kind::ElemAddr && base->type.is_ptr() && base->type.pointee != nullptr &&
             base->type.pointee->is_array())
    {
        // decision 0064 item 4: the row of an array of arrays: `m[i][j]`, `v[i].a[j]` through the member (a base that is an element of an array typed pointer to an array)
        root = elem_place(*base);
    }
    else if (!base->c_text.empty())
    {
        root = postfix_operand_text(base->c_text);
    }
    return root;
}

// The place spelling of an ElemAddr (decision 0059 item 4): `a[i]` for the address of a local array, `p[i]` for a pointer operand, `g[i]` for a global.
// The index is spelled by its `c_text`, or by its value when it is a constant.  Empty when the operand or the index has no spelling.
// Record 0065 item 3: the place of `p + i` or `p - i` is `*(p + i)`, as written (from the node's own c_text, which the Builder derives or the encoder sets).
std::string elem_place(const Expr& ea)
{
    if (ea.elem_form != ElemForm::Subscript)
    {
        return ea.c_text.empty() ? std::string() : "*(" + ea.c_text + ")";
    }
    if (ea.user_spelling && ea.c_text.size() > 1U && ea.c_text[0U] == '&')
    {
        return ea.c_text.substr(1U);
    }
    const Expr* base {ea.a};
    const Expr* index {ea.b};
    if (base == nullptr || index == nullptr)
    {
        return "";
    }
    const std::string idx {elem_index_text(index)};
    if (idx.empty())
    {
        return "";
    }
    const std::string root {elem_root(base)};
    return root.empty() ? std::string() : root + "[" + idx + "]";
}

// The value text of `p + i` / `p - i` (record 0065 item 2): `p + i`, the index parenthesized unless it is a name, a number or a postfix expression; empty when either has no spelling
std::string elem_arith_text(const Expr& ea)
{
    if (ea.a == nullptr || ea.b == nullptr)
    {
        return "";
    }
    const std::string root {elem_root(ea.a)};
    const std::string idx {elem_index_text(ea.b)};
    if (root.empty() || idx.empty())
    {
        return "";
    }
    return root + (ea.elem_form == ElemForm::Sub ? " - " : " + ") + postfix_operand_text(idx);
}
} // namespace

const Expr* Builder::member_addr(const Expr* a, int index, SrcLoc loc)
{
    Type t {a->type}; // ill-typed on purpose when `a` is no pointer to a struct or the index is out of range
    if (a->type.is_ptr() && a->type.pointee != nullptr && a->type.pointee->is_struct() &&
        a->type.pointee->struct_type != nullptr && index >= 0 &&
        static_cast<size_t>(index) < a->type.pointee->struct_type->members.size())
    {
        t = p_.pointer_to(a->type.pointee->struct_type->members[static_cast<size_t>(index)].type);
    }
    Expr* e {fresh(p_, Expr::Kind::MemberAddr, t, std::move(loc))};
    e->a = a;
    e->index = index;
    const std::string place {member_place(*e)};
    if (!place.empty())
    {
        e->c_text = "&" + place;
    }
    return e;
}

RowBase row_base(const Expr* a)
{
    RowBase out;
    int guard {0};
    while (a != nullptr && a->kind == Expr::Kind::ElemAddr && a->type.is_ptr() && a->type.pointee != nullptr &&
           a->type.pointee->is_array() && guard++ < 8)
    {
        // record 0065 item 2: the readers of a row's indexes (`indexes[n]->b`) take each as the slot `+ b`; a row `m - i` is none, so a chain through one is no row (lowering reports
        // the flat reading of a row's address as an internal error, and check_program refuses a row of the form earlier)
        if (a->elem_form == ElemForm::Sub)
        {
            break;
        }
        out.indexes.push_back(a);
        a = a->a;
        if (a != nullptr && a->kind == Expr::Kind::AddrOf && a->var != nullptr && a->var->type.is_array())
        {
            out.kind = RowBase::Kind::Named;
            out.root = a;
            return out;
        }
        // decision 0064 items 9 and 13 (Part E, slice 3a): the address of a global or `static` local matrix
        if (a != nullptr && a->kind == Expr::Kind::GlobalAddr && a->global != nullptr && a->global->type.is_array() &&
            a->global->type.element != nullptr && a->global->type.element->is_array())
        {
            out.kind = RowBase::Kind::Global;
            out.root = a;
            return out;
        }
        // decision 0064 items 3 and 13 (Part E, slice 3b): the address of a matrix MEMBER (`u.m`, `p->m`): a `MemberAddr` typed pointer to an array of arrays
        if (a != nullptr && a->kind == Expr::Kind::MemberAddr && a->type.is_ptr() && a->type.pointee != nullptr &&
            a->type.pointee->is_array() && a->type.pointee->element != nullptr && a->type.pointee->element->is_array())
        {
            out.kind = RowBase::Kind::Member;
            out.root = a;
            return out;
        }
        if (a != nullptr &&
            ((a->kind == Expr::Kind::Local && a->var != nullptr && a->var->is_param_copy) ||
             a->kind == Expr::Kind::Formal) &&
            a->type.is_ptr() && a->type.pointee != nullptr && a->type.pointee->is_array())
        {
            out.kind = RowBase::Kind::Param;
            out.root = a;
            return out;
        }
    }
    out.indexes.clear();
    return out;
}

bool named_local_row(const Expr* a)
{
    // (decision 0064 item 5, Part E slice 3a: the row of a global or `static` local matrix is as named as that of an automatic one: its block never ends / was entered and has not been left)
    const RowBase::Kind k {row_base(a).kind};
    return k == RowBase::Kind::Named || k == RowBase::Kind::Global || k == RowBase::Kind::Member;
}

bool array_object_address(const Expr& e)
{
    switch (e.kind)
    {
        case Expr::Kind::AddrOf:
        case Expr::Kind::GlobalAddr:
        case Expr::Kind::MemberAddr:
        case Expr::Kind::ElemAddr:
            return true;
        default:
            return false;
    }
}

const Expr* Builder::elem_addr(const Expr* base, const Expr* index, SrcLoc loc, ElemForm form)
{
    // A pointer to an array (`AddrOf` of an array local) is the address of its first element: the element's pointer type.  Any other base keeps its own
    // type, ill-typed on purpose when `base` is no pointer or `index` no integer (check_program refuses it).
    // Decision 0064 items 4 and 13 (Part E): that holds for the four nodes that ARE the address of an array object, a named array's place (`AddrOf` of a local, `GlobalAddr`, `MemberAddr` of an
    // array member) and the address of a ROW (an `ElemAddr` that is itself typed pointer to an array): their element is the array's element.  A pointer VALUE of a pointer-to-row type, the
    // parameter `T (*a)[M]` (a `Local` or a `Formal`), is no array object: element `i` of it is the ROW `i`, whose address has the pointer's own type.
    Type t {base->type};
    if (base->type.is_ptr() && base->type.pointee != nullptr && base->type.pointee->is_array() &&
        base->type.pointee->element != nullptr && array_object_address(*base))
    {
        t = p_.pointer_to(*base->type.pointee->element);
    }
    Expr* e {fresh(p_, Expr::Kind::ElemAddr, t, std::move(loc))};
    e->a = base;
    e->b = index;
    e->elem_form = form;
    if (form != ElemForm::Subscript)
    {
        // record 0065 item 2: the value's spelling is the expression, `p + i` (no `&`); the encoder may replace it (`i + p`)
        e->c_text = elem_arith_text(*e);
        return e;
    }
    const std::string place {elem_place(*e)};
    if (!place.empty())
    {
        e->c_text = "&" + place;
    }
    return e;
}

const Expr* Builder::ptr_diff(const Expr* a, const Expr* b, Type result, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::PtrDiff, std::move(result), std::move(loc))};
    e->a = a;
    e->b = b;
    if (!a->c_text.empty() && !b->c_text.empty())
    {
        e->c_text = postfix_operand_text(a->c_text) + " - " + postfix_operand_text(b->c_text);
    }
    return e;
}

const Expr* Builder::instance(const Function* predicate, const Expr* arg, std::string text, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Instance, Type::bool_type(), std::move(loc))};
    e->callee = predicate;
    e->a = arg;
    e->c_text = std::move(text);
    return e;
}

const Expr* Builder::unfolding(const Expr* instance, const Expr* value, std::string text, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Unfolding, value->type, std::move(loc))};
    e->a = instance;
    e->b = value;
    e->c_text = std::move(text);
    return e;
}

const Expr* Builder::old_value(const Expr* apply, std::string text, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::OldValue, apply->type, std::move(loc))};
    e->a = apply;
    e->c_text = std::move(text);
    return e;
}

namespace {

const Expr& seq_operand(const Expr* e, const char* what)
{
    if (e == nullptr)
    {
        throw std::logic_error(std::string("Builder: a missing operand of ") + what);
    }
    return *e;
}

const Expr& seq_operand_seq(const Expr* e, const char* what)
{
    const Expr& x {seq_operand(e, what)};
    if (!x.type.is_seq() || x.type.element == nullptr)
    {
        throw std::logic_error(std::string("Builder: an operand of ") + what +
                               " that is not a sequence (record 0074 item 2)");
    }
    return x;
}

} // namespace

const Expr* Builder::seq_empty(Type seq_type, std::string text, SrcLoc loc)
{
    if (!seq_type.is_seq() || seq_type.element == nullptr)
    {
        throw std::logic_error("Builder::seq_empty: not a sequence type (record 0074 item 2)");
    }
    Expr* e {fresh(p_, Expr::Kind::SeqEmpty, seq_type, std::move(loc))};
    e->c_text = std::move(text);
    return e;
}

const Expr* Builder::seq_one(const Expr* v, std::string text, SrcLoc loc)
{
    const Expr& x {seq_operand(v, "seq_one")};
    Expr* e {fresh(p_, Expr::Kind::SeqOne, p_.seq_of(x.type), std::move(loc))};
    e->a = v;
    e->c_text = std::move(text);
    return e;
}

const Expr* Builder::seq_len(const Expr* s, Type size_type, std::string text, SrcLoc loc, bool exact)
{
    seq_operand_seq(s, "seq_len");
    if (!size_type.is_int())
    {
        throw std::logic_error("Builder::seq_len: the length's type is an integer type (record 0074 item 6)");
    }
    Expr* e {fresh(p_, Expr::Kind::SeqLen, size_type, std::move(loc))};
    e->a = s;
    e->c_text = std::move(text);
    e->len_exact = exact;
    return e;
}

const Expr* Builder::seq_at(const Expr* s, const Expr* i, std::string text, SrcLoc loc)
{
    const Expr& x {seq_operand_seq(s, "seq_at")};
    seq_operand(i, "seq_at");
    Expr* e {fresh(p_, Expr::Kind::SeqAt, *x.type.element, std::move(loc))};
    e->a = s;
    e->b = i;
    e->c_text = std::move(text);
    return e;
}

const Expr* Builder::seq_concat(const Expr* s, const Expr* t, std::string text, SrcLoc loc)
{
    const Expr& x {seq_operand_seq(s, "seq_concat")};
    seq_operand(t, "seq_concat");
    Expr* e {fresh(p_, Expr::Kind::SeqCat, x.type, std::move(loc))};
    e->a = s;
    e->b = t;
    e->c_text = std::move(text);
    return e;
}

const Expr* Builder::seq_take(const Expr* s, const Expr* n, std::string text, SrcLoc loc)
{
    const Expr& x {seq_operand_seq(s, "seq_take")};
    seq_operand(n, "seq_take");
    Expr* e {fresh(p_, Expr::Kind::SeqTake, x.type, std::move(loc))};
    e->a = s;
    e->b = n;
    e->c_text = std::move(text);
    return e;
}

const Expr* Builder::seq_drop(const Expr* s, const Expr* n, std::string text, SrcLoc loc)
{
    const Expr& x {seq_operand_seq(s, "seq_drop")};
    seq_operand(n, "seq_drop");
    Expr* e {fresh(p_, Expr::Kind::SeqDrop, x.type, std::move(loc))};
    e->a = s;
    e->b = n;
    e->c_text = std::move(text);
    return e;
}

const Expr* Builder::seq_eq(const Expr* s, const Expr* t, std::string text, SrcLoc loc)
{
    seq_operand_seq(s, "seq_eq");
    seq_operand(t, "seq_eq");
    Expr* e {fresh(p_, Expr::Kind::SeqEq, Type::bool_type(), std::move(loc))};
    e->a = s;
    e->b = t;
    e->c_text = std::move(text);
    return e;
}

const Expr* Builder::elem_value(const Expr* a, int member, const Expr* index, SrcLoc loc)
{
    Type t {
        a->type}; // ill-typed on purpose when `a` is no struct value, the member is no array or the index is out of range
    std::string text;
    if (a->type.is_struct() && a->type.struct_type != nullptr && member >= 0 &&
        static_cast<size_t>(member) < a->type.struct_type->members.size())
    {
        const StructMember& m {a->type.struct_type->members[static_cast<size_t>(member)]};
        if (m.type.is_array() && m.type.element != nullptr)
        {
            t = *m.type.element;
        }
        std::string idx {index != nullptr ? index->c_text : std::string()};
        if (idx.empty() && index != nullptr && index->kind == Expr::Kind::Const)
        {
            idx = index->value;
        }
        if (!a->c_text.empty() && !idx.empty())
        {
            text = a->c_text + "." + (m.name.empty() ? "<" + std::to_string(member) + ">" : m.name) + "[" + idx + "]";
        }
    }
    Expr* e {fresh(p_, Expr::Kind::ElemValue, t, std::move(loc))};
    e->a = a;
    e->b = index;
    e->index = member;
    e->c_text = std::move(text);
    return e;
}

const Expr* Builder::forall(int id, const IntType* t, const Expr* body, std::vector<const Expr*> args, std::string text,
                            std::string f_name, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Forall, Type::bool_type(), std::move(loc))};
    e->bound_id = id;
    e->bound_type = t;
    e->a = body;
    e->args = std::move(args);
    e->c_text = std::move(text);
    e->forall_name = std::move(f_name);
    return e;
}

const Expr* Builder::bound(int id, const IntType* t, std::string text, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Bound, Type::integer(t), std::move(loc))};
    e->bound_id = id;
    e->bound_type = t;
    e->c_text = std::move(text);
    return e;
}

const Expr* Builder::forall_arg(int id, int k, Type type, std::string text, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::ForallArg, type, std::move(loc))};
    e->bound_id = id;
    e->arg_index = k;
    e->c_text = std::move(text);
    return e;
}

const Expr* Builder::field(const Expr* a, int index, SrcLoc loc)
{
    Type t {a->type}; // ill-typed on purpose when `a` is no struct value or the index is out of range
    std::string text;
    if (a->type.is_struct() && a->type.struct_type != nullptr && index >= 0 &&
        static_cast<size_t>(index) < a->type.struct_type->members.size())
    {
        const StructMember& m {a->type.struct_type->members[static_cast<size_t>(index)]};
        t = m.type;
        if (!a->c_text.empty())
        {
            text = a->c_text + "." + (m.name.empty() ? "<" + std::to_string(index) + ">" : m.name);
        }
    }
    Expr* e {fresh(p_, Expr::Kind::Field, t, std::move(loc))};
    e->a = a;
    e->index = index;
    e->c_text = std::move(text);
    return e;
}

const Expr* Builder::aggregate(Type struct_type, std::vector<const Expr*> args, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Aggregate, struct_type, std::move(loc))};
    e->args = std::move(args);
    return e;
}

const Stmt* Builder::decl(const Var* v, const Expr* init, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::Decl, std::move(loc))};
    s->var = v;
    s->expr = init;
    return s;
}

const Stmt* Builder::assign(const Var* v, const Expr* value, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::Assign, std::move(loc))};
    s->var = v;
    s->expr = value;
    return s;
}

const Stmt* Builder::expr_stmt(const Expr* e, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::ExprStmt, std::move(loc))};
    s->expr = e;
    return s;
}

const Stmt* Builder::if_stmt(const Expr* c, const Stmt* then_body, const Stmt* else_body, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::If, std::move(loc))};
    s->expr = c;
    s->then_body = then_body;
    s->else_body = else_body;
    return s;
}

const Stmt* Builder::while_stmt(const Expr* c, std::vector<Clause> invariants, std::vector<Clause> measure,
                                const Stmt* body, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::While, std::move(loc))};
    s->expr = c;
    s->invariants = std::move(invariants);
    s->measure = std::move(measure);
    s->body = body;
    return s;
}

const Stmt* Builder::loop(const Expr* c, std::vector<Clause> invariants, std::vector<Clause> measure, const Stmt* body,
                          const Stmt* step, LoopForm form, int jump_id, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::While, std::move(loc))};
    s->expr = c;
    s->invariants = std::move(invariants);
    s->measure = std::move(measure);
    s->body = body;
    s->step = step;
    s->form = form;
    s->jump_id = jump_id;
    return s;
}

const Stmt* Builder::with_keyword_loc(const Stmt* loop, SrcLoc keyword)
{
    const_cast<Stmt*>(loop)->keyword_loc = std::move(keyword);
    return loop;
}

namespace {
// the `unfolds` of record 0077 item 10 as a Stmt list in front of those of `block` (a new Block around `block` when it is none); `block` belongs to one loop only
const Stmt* in_front(Builder& b, const Stmt* block, std::vector<const Stmt*> unfolds)
{
    for (const Stmt* u : unfolds)
    {
        if (u == nullptr || u->kind != Stmt::Kind::Unfold || !u->inserted)
        {
            throw std::logic_error("only an inserted `unfold` stands before a loop's test or in its step");
        }
    }
    if (block->kind == Stmt::Kind::Block)
    {
        std::vector<const Stmt*>& stmts {const_cast<Stmt*>(block)->stmts};
        stmts.insert(stmts.begin(), unfolds.begin(), unfolds.end());
        return block;
    }
    unfolds.push_back(block);
    return b.block(std::move(unfolds), block->loc);
}
} // namespace

const Stmt* Builder::with_head_unfolds(const Stmt* loop, std::vector<const Stmt*> unfolds)
{
    if (unfolds.empty())
    {
        return loop;
    }
    if (loop == nullptr || loop->kind != Stmt::Kind::While || loop->body == nullptr)
    {
        throw std::logic_error("an `unfold` before the test of something that is no loop with a body");
    }
    for (const Stmt* u : unfolds)
    {
        if (u != nullptr)
        {
            const_cast<Stmt*>(u)->at_head = true;
        }
    }
    const_cast<Stmt*>(loop)->body = in_front(*this, loop->body, std::move(unfolds));
    return loop;
}

const Stmt* Builder::with_step_unfolds(const Stmt* loop, std::vector<const Stmt*> unfolds)
{
    if (unfolds.empty())
    {
        return loop;
    }
    if (loop == nullptr || loop->kind != Stmt::Kind::While || loop->step == nullptr)
    {
        throw std::logic_error("an `unfold` in the step of something that is no loop with a step");
    }
    const_cast<Stmt*>(loop)->step = in_front(*this, loop->step, std::move(unfolds));
    return loop;
}

const Stmt* Builder::with_freezes(const Stmt* s, const Var* v)
{
    if (s == nullptr || v == nullptr || (s->freezes != nullptr && s->freezes != v))
    {
        throw std::logic_error("with_freezes: no statement, no variable, or a statement that freezes another variable");
    }
    const_cast<Stmt*>(s)->freezes = v;
    return s;
}

const Stmt* Builder::with_keeps(const Stmt* loop, KeepsClause keeps)
{
    if (loop == nullptr || loop->kind != Stmt::Kind::While)
    {
        throw std::logic_error("`CERASTES_KEEPS` on something that is no loop");
    }
    const_cast<Stmt*>(loop)->keeps = std::move(keeps);
    return loop;
}

const Stmt* Builder::switch_stmt(const Expr* scrutinee, const Stmt* body, int jump_id, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::Switch, std::move(loc))};
    s->expr = scrutinee;
    s->body = body;
    s->jump_id = jump_id;
    return s;
}

const Stmt* Builder::case_label(const Expr* value, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::Case, std::move(loc))};
    s->expr = value;
    return s;
}

const Stmt* Builder::case_label(const Expr* value, std::string folded, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::Case, std::move(loc))};
    s->expr = value;
    s->folded = std::move(folded);
    return s;
}

const Stmt* Builder::break_stmt(int target, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::Break, std::move(loc))};
    s->jump_id = target;
    return s;
}

const Stmt* Builder::continue_stmt(int target, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::Continue, std::move(loc))};
    s->jump_id = target;
    return s;
}

const Stmt* Builder::return_stmt(const Expr* value, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::Return, std::move(loc))};
    s->expr = value;
    return s;
}

const Stmt* Builder::check(const Expr* e, SrcLoc loc, bool from_assert)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::Check, std::move(loc))};
    s->expr = e;
    s->from_assert = from_assert;
    return s;
}

const Stmt* Builder::fold_stmt(const Expr* instance, SrcLoc loc, bool inserted)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::Fold, std::move(loc))};
    s->expr = instance;
    s->inserted = inserted;
    return s;
}

const Stmt* Builder::unfold_stmt(const Expr* instance, SrcLoc loc, bool inserted)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::Unfold, std::move(loc))};
    s->expr = instance;
    s->inserted = inserted;
    return s;
}

const Stmt* Builder::chain_unfold_stmt(const Expr* instance, SrcLoc loc, const Expr* when, int extent, bool head_only)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::Unfold, std::move(loc))};
    s->expr = instance;
    s->inserted = true;
    if (when != nullptr)
    {
        s->when = when;
        s->when_extent = extent;
        s->when_head_only = head_only;
    }
    return s;
}

const Stmt* Builder::ghost_decl(const Var* v, const Expr* init, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::GhostDecl, std::move(loc))};
    s->var = v;
    s->expr = init;
    return s;
}

const Stmt* Builder::ghost_assign(const Var* v, const Expr* value, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::GhostAssign, std::move(loc))};
    s->var = v;
    s->expr = value;
    return s;
}

const Stmt* Builder::ghost_call(const Expr* call, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::GhostCall, std::move(loc))};
    s->expr = call;
    return s;
}

const Stmt* Builder::goto_stmt(int label_id, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::Goto, std::move(loc))};
    s->jump_id = label_id;
    return s;
}

const Stmt* Builder::label_stmt(int label_id, std::string name, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::Label, std::move(loc))};
    s->jump_id = label_id;
    s->label_name = std::move(name);
    return s;
}

const Stmt* Builder::block(std::vector<const Stmt*> stmts, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::Block, std::move(loc))};
    s->stmts = std::move(stmts);
    return s;
}

const Stmt* Builder::block(std::vector<const Stmt*> stmts, SrcLoc loc, SrcLoc end_loc)
{
    Stmt* s {const_cast<Stmt*>(block(std::move(stmts), std::move(loc)))};
    s->end_loc = std::move(end_loc);
    return s;
}

const Stmt* Builder::store(const Expr* addr, const Expr* value, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::Store, std::move(loc))};
    s->addr = addr;
    s->expr = value;
    return s;
}

const Stmt* Builder::array_zero(const Expr* addr, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::ArrayZero, std::move(loc))};
    s->addr = addr;
    return s;
}

const Stmt* Builder::array_copy(const Expr* dest, const Expr* source, SrcLoc loc)
{
    Stmt* s {fresh_stmt(p_, Stmt::Kind::ArrayCopy, std::move(loc))};
    s->addr = dest;
    s->expr = source;
    return s;
}

const Stmt* Builder::compound_store(const Expr* addr, BinaryOp op, const Expr* rhs, SrcLoc loc)
{
    const Expr* cur {deref(addr, loc)}; // shares `addr`
    return store(addr, compound_value(cur->type, cur, op, rhs, loc), loc);
}

const Stmt* Builder::inc_dec_store(const Expr* addr, bool increment, SrcLoc loc)
{
    const IntType* c_int {p_.int_type_of(p_.c_int_bits(), true)};
    const Expr* one {int_const(Type::integer(c_int), "1", loc)};
    return compound_store(addr, increment ? BinaryOp::Add : BinaryOp::Sub, one, std::move(loc));
}

const Expr* Builder::compound_value(const Type& xt, const Expr* xval, BinaryOp op, const Expr* rhs, SrcLoc loc)
{
    // Record 0065 trap 2 (M4.5e2 Part A, sub-step A0): a pointer target is NOT given the right-hand side (`p++` would be `p = 1`).  Record 0065 item 6 (Part B, sub-step B1): the value of
    // `p += i`, `p -= i`, `p++`, `p--` is item 2's, the element address `p + i` or `p - i` of the current value, built over the very node `xval` that the caller shares with the node's
    // old value (a postfix form yields it): an `ElemAddr` of the form `Add` or `Sub`, the offset the operand as it is (no usual arithmetic conversion, no conversion back).  Every
    // other operator on a pointer, and an operand that is no integer, stays the ill-typed `Binary` (check_program refuses it by name and lowering reports an internal error): such a
    // node is built loud.  The caller wraps the value as an `Assign`, an `AssignE`, a `Store` or a `StoreE` and nothing else (trap 6: `assigned_params` sees no other kind).
    if (xt.is_ptr())
    {
        if ((op == BinaryOp::Add || op == BinaryOp::Sub) && rhs->type.is_int())
        {
            return elem_addr(xval, rhs, loc, op == BinaryOp::Add ? ElemForm::Add : ElemForm::Sub);
        }
        return binary(op, xval, rhs, loc);
    }
    if (!xt.is_int() || !rhs->type.is_int())
    {
        return rhs; // ill-typed on purpose
    }
    // An enumeration operand (decision 0018 item 8), or a pointer to a function (record 0076): the arithmetic on it, which check_program rejects; never promoted here.
    if (xt.int_type->is_enum || rhs->type.int_type->is_enum || xt.int_type->is_fn || rhs->type.int_type->is_fn)
    {
        return binary(op, xval, rhs, loc);
    }
    const IntType* tx {xt.int_type};
    const IntType* px {promoted(p_, tx)};
    const Expr* left;
    const Expr* right;
    const IntType* c;
    if (op == BinaryOp::Shl || op == BinaryOp::Shr)
    {
        c = px;
        left = convert(Type::integer(c), xval, false, loc);
        right = rhs;
    }
    else
    {
        c = usual_arithmetic(p_, px, promoted(p_, rhs->type.int_type));
        left = convert(Type::integer(c), xval, false, loc);
        right = convert(Type::integer(c), rhs, false, loc);
    }
    const Expr* v {binary(op, left, right, loc)};
    return convert(xt, v, false, loc);
}

const Stmt* Builder::compound_assign(const Var* x, BinaryOp op, const Expr* rhs, SrcLoc loc)
{
    if (!x->type.is_ptr() && (!x->type.is_int() || !rhs->type.is_int()))
    {
        return assign(x, rhs, loc); // ill-typed on purpose
    }
    // An enumeration operand: compound_value gives the ill-typed `x op rhs`, which check_program rejects.
    const Expr* xval {local(x, loc)};
    if (x->type.is_ptr())
    {
        text(xval, x->name); // the pointer's name, for the rows of `p + i` (`adds to `p`, which may be null`)
    }
    return assign(x, compound_value(x->type, xval, op, rhs, loc), loc);
}

const Stmt* Builder::inc_dec(const Var* x, bool increment, SrcLoc loc)
{
    const IntType* c_int {p_.int_type_of(p_.c_int_bits(), true)};
    const Expr* one {int_const(Type::integer(c_int), "1", loc)};
    return compound_assign(x, increment ? BinaryOp::Add : BinaryOp::Sub, one, std::move(loc));
}

const Expr* Builder::assign_expr(const Var* v, const Expr* value, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::AssignE, v->type, std::move(loc))};
    e->var = v;
    e->a = value;
    return e;
}

const Expr* Builder::compound_assign_expr(const Var* x, BinaryOp op, const Expr* rhs, SrcLoc loc)
{
    const Expr* xval {local(x, loc)};
    if (x->type.is_ptr())
    {
        text(xval, x->name);
    }
    // The value first, in its own statement: as one argument list beside `std::move(loc)`, the order is unspecified, and
    // GCC moved `loc` out before the value's nodes copied it (their positions lost the file; decision 0053 item 10).
    const Expr* value {compound_value(x->type, xval, op, rhs, loc)};
    return assign_expr(x, value, std::move(loc));
}

const Expr* Builder::inc_dec_expr(const Var* x, bool increment, bool post, SrcLoc loc)
{
    const IntType* c_int {p_.int_type_of(p_.c_int_bits(), true)};
    const Expr* one {int_const(Type::integer(c_int), "1", loc)};
    const Expr* old_value {local(x, loc)}; // one node: the stored value and (for x++) the node's value share it
    if (x->type.is_ptr())
    {
        text(old_value, x->name);
    }
    const Expr* value {compound_value(x->type, old_value, increment ? BinaryOp::Add : BinaryOp::Sub, one, loc)};
    Expr* e {const_cast<Expr*>(assign_expr(x, value, std::move(loc)))};
    if (post)
    {
        e->b = old_value;
        e->yields_old = true;
    }
    return e;
}

const Expr* Builder::store_expr(const Expr* addr, const Expr* value, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::StoreE, value->type, std::move(loc))};
    e->c = addr;
    e->a = value;
    return e;
}

const Expr* Builder::compound_store_expr(const Expr* addr, BinaryOp op, const Expr* rhs, SrcLoc loc)
{
    const Expr* cur {deref(addr, loc)}; // shares `addr`
    // the value first, as in compound_assign_expr: `loc` is moved only after it is copied
    const Expr* value {compound_value(cur->type, cur, op, rhs, loc)};
    return store_expr(addr, value, std::move(loc));
}

const Expr* Builder::inc_dec_store_expr(const Expr* addr, bool increment, bool post, SrcLoc loc)
{
    const IntType* c_int {p_.int_type_of(p_.c_int_bits(), true)};
    const Expr* one {int_const(Type::integer(c_int), "1", loc)};
    // one node: the stored value and (for (*p)++) the node's value share it; it shares `addr`
    const Expr* old_value {deref(addr, loc)};
    const Expr* value {compound_value(old_value->type, old_value, increment ? BinaryOp::Add : BinaryOp::Sub, one, loc)};
    Expr* e {const_cast<Expr*>(store_expr(addr, value, std::move(loc)))};
    if (post)
    {
        e->b = old_value;
        e->yields_old = true;
    }
    return e;
}

const Expr* Builder::comma(const Expr* a, const Expr* b, SrcLoc loc)
{
    Expr* e {fresh(p_, Expr::Kind::Comma, b->type, std::move(loc))};
    e->a = a;
    e->b = b;
    return e;
}

// ---- permissions in contracts (decision 0037 items 5-7) -----------------------------------------------------------------------

namespace {

// Whether `e` may be an atom's guard (decision 0045 item 9, owner question 109, amending 0037 item 5): it holds no `Atom`, no call and no side effect.  It
// may read memory (`*pp == NULL`, `p->q == NULL`): a read through a pointer is framed per path like any contract read, by the atoms before it, and
// check_program refuses a read outside the place grammar.
bool guard_ok(const Expr& e)
{
    switch (e.kind)
    {
        case Expr::Kind::Atom:
        case Expr::Kind::Call:
        case Expr::Kind::AssignE:
        case Expr::Kind::StoreE:
        // record 0061 item 7: a quantifier is no guard (`forall(...) || owns(*p)` would make it the guard of an atom)
        case Expr::Kind::Forall:
        // record 0062 item 4: an application is no guard either (a guard is evaluated before the atoms, where the callee's own `requires` could not be shown)
        case Expr::Kind::Apply:
        // record 0069 item 4: an instance is a resource, never a guard (an instance under a guard is refused by check_program)
        case Expr::Kind::Instance:
            return false;
        default:
            break;
    }
    for (const Expr* x : {e.a, e.b, e.c})
    {
        if (x != nullptr && !guard_ok(*x))
        {
            return false;
        }
    }
    for (const Expr* x : e.args)
    {
        if (x != nullptr && !guard_ok(*x))
        {
            return false;
        }
    }
    return true;
}

// Walks one clause in evaluation order and collects the atoms in the positions decision 0037 item 5 allows: the clause itself, an operand of
// `&&` (no guard), the right operand of `||` whose left operand is a guard (guard_ok; the guard is: the left is false), an arm of `?:` whose condition
// is a guard (guard: the condition is true / false).  The walk goes on through the right operand of `||` and the arms of `?:`, so that a
// conjunction of atoms may stand there.
class AtomCollector
{
public:
    AtomCollector(std::vector<AtomSite>& out, bool in_ensures, int clause)
        : out_(out), in_ensures_(in_ensures), clause_(clause)
    {}

    void walk(const Expr* e)
    {
        if (e == nullptr)
        {
            return;
        }
        switch (e->kind)
        {
            case Expr::Kind::Atom:
            {
                AtomSite s;
                s.atom = e;
                s.in_ensures = in_ensures_;
                s.clause = clause_;
                s.guards = guards_;
                const PlaceKey pk {atom_place(*e)};
                s.path = pk.path;
                s.via = pk.via;
                s.base = e->a != nullptr ? (e->atom == AtomKind::OwnsBlock ? e->a : member_root(e->a)) : nullptr;
                out_.push_back(std::move(s));
                break;
            }
            // record 0069 item 2: an instance is NOT an atom (an `AtomKind` would make it a cell site: traps, section 2).  It is listed by contract_instances; here it
            // is skipped on purpose, so `contract_atoms` never returns it and no atom-keyed table (ghost amounts, partners, cell sites) ever sees one.
            case Expr::Kind::Instance:
                break;
            case Expr::Kind::Binary:
                if (e->bop == BinaryOp::LAnd)
                {
                    walk(e->a);
                    walk(e->b);
                }
                else if (e->bop == BinaryOp::LOr && e->a != nullptr && guard_ok(*e->a))
                {
                    guards_.push_back(AtomGuard {e->a, false});
                    walk(e->b);
                    guards_.pop_back();
                }
                break;
            case Expr::Kind::Cond:
                if (e->a != nullptr && guard_ok(*e->a))
                {
                    guards_.push_back(AtomGuard {e->a, true});
                    walk(e->b);
                    guards_.pop_back();
                    guards_.push_back(AtomGuard {e->a, false});
                    walk(e->c);
                    guards_.pop_back();
                }
                break;
            default:
                break;
        }
    }

private:
    std::vector<AtomSite>& out_;
    bool in_ensures_;
    int clause_;
    std::vector<AtomGuard> guards_;
};

} // namespace

const Expr* bool_core(const Expr* e)
{
    while (e != nullptr && e->kind == Expr::Kind::ToBool && e->a != nullptr && e->a->kind == Expr::Kind::BoolToInt &&
           e->a->a != nullptr && e->a->a->type.is_bool())
    {
        e = e->a->a;
    }
    return e;
}

const Expr* negated_forall(const Expr* e, const Expr** not_node)
{
    const Expr* n {bool_core(e)};
    if (n == nullptr || n->kind != Expr::Kind::Unary || n->uop != UnaryOp::Not || n->a == nullptr)
    {
        return nullptr;
    }
    const Expr* f {bool_core(n->a)};
    if (f == nullptr || f->kind != Expr::Kind::Forall)
    {
        return nullptr;
    }
    if (not_node != nullptr)
    {
        *not_node = n;
    }
    return f;
}

bool negated_forall_function(const Function& f)
{
    return f.pure && !f.predicate && !f.lemma && !is_getter(f);
}

bool reads_heap(const Expr& e)
{
    // record 0062 item 4: an application counts as a read of memory, whatever its callee reads (`old` over one would otherwise be read in the post-state)
    // decision 0063 (M4.5e1e1 part A): an ElemValue reads no heap of its own (a struct VALUE's element; its operands are walked below), nor does an ElemAddr (an address)
    // record 0069 item 2: an instance names the heap (the resource it stands for), so it counts as a read of memory too
    // record 0074 item 11: the eight sequence kinds (SeqEmpty .. SeqEq) keep their operands in `a` and `b`, so they read memory exactly when an operand does: the walk below
    if (e.kind == Expr::Kind::Deref || e.kind == Expr::Kind::Atom || e.kind == Expr::Kind::Apply ||
        e.kind == Expr::Kind::Instance)
    {
        return true;
    }
    for (const Expr* x : {e.a, e.b, e.c})
    {
        if (x != nullptr && reads_heap(*x))
        {
            return true;
        }
    }
    for (const Expr* x : e.args)
    {
        if (x != nullptr && reads_heap(*x))
        {
            return true;
        }
    }
    return false;
}

bool reads_cell(const Expr& e)
{
    if (e.kind == Expr::Kind::Local && e.var != nullptr && e.var->address_taken)
    {
        return true;
    }
    for (const Expr* x : {e.a, e.b, e.c})
    {
        if (x != nullptr && reads_cell(*x))
        {
            return true;
        }
    }
    for (const Expr* x : e.args)
    {
        if (x != nullptr && reads_cell(*x))
        {
            return true;
        }
    }
    return false;
}

namespace {

bool same_pure_operand(const Expr* a, const Expr* b)
{
    if (a == nullptr || b == nullptr)
    {
        return a == b;
    }
    return same_pure_expr(*a, *b);
}

} // namespace

bool same_pure_expr(const Expr& a, const Expr& b)
{
    if (a.kind != b.kind || !(a.type == b.type))
    {
        return false;
    }
    switch (a.kind)
    {
        case Expr::Kind::Const:
            return a.value == b.value;
        case Expr::Kind::Local:
            return a.var != nullptr && a.var == b.var;
        case Expr::Kind::Formal:
            return a.index == b.index;
        // record 0075 item 4: the ghost length of one parameter is the same term wherever it stands
        case Expr::Kind::StrLen:
            return a.a != nullptr && b.a != nullptr && a.a->kind == Expr::Kind::Formal &&
                   b.a->kind == Expr::Kind::Formal && a.a->index == b.a->index;
        // record 0078 item 12: the result is one value of the clause; the parameter says which string
        case Expr::Kind::StrResult:
        case Expr::Kind::StrRest:
            return a.b != nullptr && b.b != nullptr && a.b->kind == Expr::Kind::Formal &&
                   b.b->kind == Expr::Kind::Formal && a.b->index == b.b->index;
        case Expr::Kind::Unary:
            return a.uop == b.uop && same_pure_operand(a.a, b.a);
        case Expr::Kind::Binary:
            return a.bop == b.bop && same_pure_operand(a.a, b.a) && same_pure_operand(a.b, b.b);
        case Expr::Kind::Cond:
            return same_pure_operand(a.a, b.a) && same_pure_operand(a.b, b.b) && same_pure_operand(a.c, b.c);
        case Expr::Kind::Convert:
        case Expr::Kind::ToBool:
        case Expr::Kind::BoolToInt:
        case Expr::Kind::Old:
            return same_pure_operand(a.a, b.a);
        // record 0061 item 5: the same binder and the same body (a body that reads memory is never equal, as above)
        case Expr::Kind::Forall:
        {
            if (a.bound_id != b.bound_id || a.bound_type != b.bound_type || a.args.size() != b.args.size() ||
                !same_pure_operand(a.a, b.a))
            {
                return false;
            }
            for (size_t k {0U}; k < a.args.size(); ++k)
            {
                if (!same_pure_operand(a.args[k], b.args[k]))
                {
                    return false;
                }
            }
            return true;
        }
        case Expr::Kind::Bound:
            return a.bound_id == b.bound_id;
        case Expr::Kind::ForallArg:
            return a.bound_id == b.bound_id && a.arg_index == b.arg_index;
        // an application reads memory (record 0062 item 4): never "equal", as a read of memory is not; nor is an instance (record 0069 item 2)
        case Expr::Kind::Apply:
        case Expr::Kind::Instance:
            return false;
        // decision 0063: a struct VALUE's element: only a struct-typed producer (a Call, an Aggregate, a Field of one) sits under it, none of which this compares
        case Expr::Kind::ElemValue:
            return false;
        // record 0074 item 11: the sequence kinds (SeqEmpty .. SeqEq) are never "equal" here either (fail closed; Part A3 may give a term it wants proved equal its own arm)
        default:
            return false; // a call, a read of memory, an atom, an assignment, ...: never "equal"
    }
}

const Expr* member_root(const Expr* e, std::vector<int>* path)
{
    std::vector<int> rev;
    while (e != nullptr && e->kind == Expr::Kind::MemberAddr)
    {
        rev.push_back(e->index);
        e = e->a;
    }
    if (path != nullptr)
    {
        path->assign(rev.rbegin(), rev.rend());
    }
    return e;
}

bool steps_have_load(const std::vector<int>& via)
{
    return std::find(via.begin(), via.end(), kLoadStep) != via.end();
}

const Expr* place_root(const Expr* e, std::vector<int>* steps)
{
    std::vector<int> rev;
    // the node above `e` is a Field: only there is an `Old` of a Formal the Formal (decision 0044 item 3: `old(s).x`)
    bool under_field {false};
    while (e != nullptr)
    {
        if (e->kind == Expr::Kind::MemberAddr)
        {
            rev.push_back(e->index);
        }
        else if (e->kind == Expr::Kind::Deref)
        {
            rev.push_back(kLoadStep);
        }
        else if (e->kind == Expr::Kind::Field)
        {
            rev.push_back(field_step(e->index));
        }
        else if (under_field && e->kind == Expr::Kind::Old && e->a != nullptr && e->a->kind == Expr::Kind::Formal)
        {
            e = e->a;
            break;
        }
        else
        {
            break;
        }
        under_field = e->kind == Expr::Kind::Field;
        e = e->a;
    }
    if (e != nullptr && e->kind == Expr::Kind::Local && e->var != nullptr && e->var->address_taken)
    {
        rev.push_back(kLoadStep); // a cell read by name
    }
    if (steps != nullptr)
    {
        steps->assign(rev.rbegin(), rev.rend());
    }
    return e;
}

PlaceKey atom_place(const Expr& atom)
{
    PlaceKey k;
    if (atom.a == nullptr)
    {
        return k;
    }
    // Record 0060 item 3: a range atom names the pointer parameter `p` it is written on (a bare `Formal`; any other base has no place, `valid()` false, which the
    // checker refuses), with no steps and no member path.  The count is not part of the place: two range atoms of one kind on one parameter are duplicates
    // whatever their counts, and `atom_partners` adds the counts for the `requires`/`ensures` partner rule.
    if (is_range_atom(atom.atom))
    {
        if (atom.a->kind == Expr::Kind::Formal)
        {
            k.root = atom.a->index;
        }
        else if (atom.a->kind == Expr::Kind::GlobalAddr && atom.a->global != nullptr && atom.a->global->type.is_array())
        {
            // decision 0063 item 7: `owns(g)` / `reads(g)` of an array global: the place of the global, no steps and no path
            k.root = kGlobalSiteBase + atom.a->global->id;
        }
        return k;
    }
    // Decision 0054 item 2: an `owns_block` atom names a pointer VALUE, `atom.a` itself, and its place is that pointer's: the root and the steps of `atom.a`
    // (`p`: the Formal, no steps; `*pp`: root `pp`, one load; `g`: `Deref(GlobalAddr g)`), with no member tail (the pointer is the base).
    const Expr* base {atom.atom == AtomKind::OwnsBlock ? atom.a : member_root(atom.a, &k.path)};
    std::vector<int> steps;
    const Expr* root {place_root(base, &steps)};
    if (root == nullptr)
    {
        return k;
    }
    // The steps of the base pointer only: `base` is `atom.a` without its outermost MemberAddr nodes (the member tail), so `place_root(base)` has none of them.
    k.via = std::move(steps);
    switch (root->kind)
    {
        case Expr::Kind::Formal:
            k.root = root->index;
            break;
        case Expr::Kind::GlobalAddr:
            if (root->global != nullptr)
            {
                k.root = kGlobalSiteBase + root->global->id;
            }
            break;
        case Expr::Kind::Result:
            // The place `*r`, `r->x`, `*r.q`, `**r` (decision 0052 item 2: an atom on the result has no `requires`
            // partner, its ghost amount is an output).
            k.root = kResultSiteKey;
            break;
        case Expr::Kind::Local:
            // A plain pointer variable (`owns(*q)` of an invariant) stays keyless, as before decision 0045; a cell read or a member of a variable gets its own key.
            if (root->var != nullptr && !(k.via.empty() && k.path.empty()))
            {
                k.root = kLocalSiteBase + root->var->id;
            }
            break;
        case Expr::Kind::AddrOf:
            if (root->var != nullptr)
            {
                k.root = kLocalSiteBase + root->var->id;
            }
            break;
        default:
            break;
    }
    return k;
}

bool atom_partners(const Expr& a, const Expr& b)
{
    if (a.atom != b.atom)
    {
        return false;
    }
    const PlaceKey pa {atom_place(a)};
    const PlaceKey pb {atom_place(b)};
    if (!pa.valid() || !pb.valid() || pa != pb)
    {
        return false;
    }
    if (a.atom == AtomKind::OwnsBlock)
    {
        // record 0065 item 21: a counted site and an uncounted one never partner; two counted ones partner on equal counts
        return (a.b == nullptr) == (b.b == nullptr) && (a.b == nullptr || same_pure_expr(*a.b, *b.b));
    }
    // record 0075 item 3: a string atom never partners a plain range atom of its kind, nor the reverse
    return !is_range_atom(a.atom) || (a.string_atom == b.string_atom && a.b != nullptr && b.b != nullptr &&
                                      same_pure_expr(*a.b, *b.b) && same_range_offset(a, b));
}

bool range_offset_is_zero(const Expr& atom)
{
    const Expr* o {range_offset(atom)};
    return o == nullptr || (o->kind == Expr::Kind::Const && o->value == "0");
}

bool same_range_offset(const Expr& a, const Expr& b)
{
    const Expr* oa {range_offset(a)};
    const Expr* ob {range_offset(b)};
    if (range_offset_is_zero(a) || range_offset_is_zero(b))
    {
        return range_offset_is_zero(a) && range_offset_is_zero(b);
    }
    return same_pure_expr(*oa, *ob);
}

int atom_place_key(const Expr& atom)
{
    const PlaceKey k {atom_place(atom)};
    return k.path.empty() && k.via.empty() ? k.root : kNoPlaceKey;
}

std::string postfix_operand_text(const std::string& text)
{
    if (text.empty())
    {
        return text;
    }
    // a name or a postfix expression: it starts with a letter, a digit, `_` or `::`, and holds no operator outside brackets and parentheses (`->` and `.` aside)
    bool postfix {std::isalnum(static_cast<unsigned char>(text[0U])) != 0 || text[0U] == '_' || text[0U] == ':'};
    int depth {0};
    for (size_t k {0U}; postfix && k < text.size(); ++k)
    {
        const char ch {text[k]};
        if (ch == '[' || ch == '(')
        {
            ++depth;
        }
        else if (ch == ']' || ch == ')')
        {
            --depth;
        }
        else if (depth == 0 &&
                 !(std::isalnum(static_cast<unsigned char>(ch)) != 0 || ch == '_' || ch == ':' || ch == '.') &&
                 !(ch == '-' && k + 1U < text.size() && text[k + 1U] == '>') &&
                 !(ch == '>' && k > 0U && text[k - 1U] == '-'))
        {
            postfix = false;
        }
    }
    return postfix && depth == 0 ? text : "(" + text + ")";
}

std::string place_text(const Expr& addr)
{
    if (addr.kind == Expr::Kind::GlobalAddr && addr.global != nullptr)
    {
        return addr.global->c_name;
    }
    if (addr.kind == Expr::Kind::MemberAddr)
    {
        return member_place(addr);
    }
    if (addr.kind == Expr::Kind::ElemAddr)
    {
        return elem_place(addr);
    }
    return addr.c_text.empty() ? std::string() : "*" + addr.c_text;
}

namespace {
std::vector<AtomSite> collect_contract_atoms(const Function& f, bool blocks)
{
    std::vector<AtomSite> all;
    for (size_t k {0U}; k < f.requires_.size(); ++k)
    {
        AtomCollector(all, false, static_cast<int>(k)).walk(f.requires_[k].expr);
    }
    for (size_t k {0U}; k < f.ensures_.size(); ++k)
    {
        AtomCollector(all, true, static_cast<int>(k)).walk(f.ensures_[k].expr);
    }
    std::vector<AtomSite> out;
    for (AtomSite& s : all)
    {
        if ((s.atom->atom == AtomKind::OwnsBlock) == blocks)
        {
            out.push_back(std::move(s));
        }
    }
    return out;
}
} // namespace

std::vector<AtomSite> contract_atoms(const Function& f)
{
    return collect_contract_atoms(f, false);
}

std::vector<AtomSite> contract_block_atoms(const Function& f)
{
    return collect_contract_atoms(f, true);
}

const Expr* string_atom_of(const Function& f, int param)
{
    for (const AtomSite& s : contract_atoms(f))
    {
        if (!s.in_ensures && is_string_atom(*s.atom) && atom_place(*s.atom).root == param)
        {
            return s.atom;
        }
    }
    return nullptr;
}

std::vector<int> string_params(const Function& f)
{
    std::vector<int> out;
    for (size_t k {0U}; k < f.params.size(); ++k)
    {
        if (string_atom_of(f, static_cast<int>(k)) != nullptr)
        {
            out.push_back(static_cast<int>(k));
        }
    }
    return out;
}

namespace {
// The instances of one clause that stand where record 0069 item 4 admits them: the clause itself or an operand of a top-level `&&` chain.
// Record 0070 (trap 5): an instance under a guard or a `||` is still not listed (check_program refuses it).  The NESTED instance of a predicate's body is never an `Expr` (it is
// `Function::pbody.links`, records of data), so no enumeration of expressions can miss it; every consumer of it reads the data and says so.
void collect_instances(const Expr* e, bool in_ensures, int clause, std::vector<InstanceSite>& out)
{
    if (e == nullptr)
    {
        return;
    }
    if (e->kind == Expr::Kind::Instance)
    {
        out.push_back(InstanceSite {e, in_ensures, clause});
    }
    else if (e->kind == Expr::Kind::Binary && e->bop == BinaryOp::LAnd)
    {
        collect_instances(e->a, in_ensures, clause, out);
        collect_instances(e->b, in_ensures, clause, out);
    }
}
} // namespace

std::vector<InstanceSite> contract_instances(const Function& f)
{
    std::vector<InstanceSite> out;
    for (size_t k {0U}; k < f.requires_.size(); ++k)
    {
        collect_instances(f.requires_[k].expr, false, static_cast<int>(k), out);
    }
    for (size_t k {0U}; k < f.ensures_.size(); ++k)
    {
        collect_instances(f.ensures_[k].expr, true, static_cast<int>(k), out);
    }
    return out;
}

bool contains_instance(const Expr* e)
{
    if (e == nullptr)
    {
        return false;
    }
    if (e->kind == Expr::Kind::Instance)
    {
        return true;
    }
    for (const Expr* x : {e->a, e->b, e->c})
    {
        if (contains_instance(x))
        {
            return true;
        }
    }
    for (const Expr* x : e->args)
    {
        if (contains_instance(x))
        {
            return true;
        }
    }
    return false;
}

bool holds_instance(const Function& f)
{
    for (const Clause& c : f.requires_)
    {
        if (contains_instance(c.expr))
        {
            return true;
        }
    }
    for (const Clause& c : f.ensures_)
    {
        if (contains_instance(c.expr))
        {
            return true;
        }
    }
    return false;
}

bool is_list_predicate(const Function& f)
{
    return f.predicate && f.list_predicate;
}

bool holds_list_instance(const Function& f)
{
    for (const InstanceSite& site : contract_instances(f))
    {
        if (site.instance != nullptr && site.instance->callee != nullptr && is_list_predicate(*site.instance->callee))
        {
            return true;
        }
    }
    return false;
}

namespace {
// Whether `st` holds a node (record 0071 item 3, record 0073 item 3): it is a node, or an owning member of it points to one, or a by-value member (or the element of an array member) does, to a depth of 16.  This is ONE
// level through owning members, where the reader's own definition (encode.cpp `holds_list`) is recursive through them: a holder of a holder of a list (`holder` owns `stack` owns `node`) is refused by
// the reader alone, and never reaches `check_program`.  That is enough here because this is the checker's backstop for what the reader let through (a named object, an `owning` pointer, a result of
// a structure that holds a list), not a second definition of the refusal: the reader refuses every form this tests, and more (audit A, N3)
bool struct_holds_node(const StructType& st, int depth)
{
    if (is_node(st))
    {
        return true;
    }
    for (const StructMember& m : st.members)
    {
        if (m.owning && m.type.is_ptr() && m.type.pointee != nullptr && m.type.pointee->is_struct() &&
            m.type.pointee->struct_type != nullptr && is_node(*m.type.pointee->struct_type))
        {
            return true;
        }
        const Type* by_value {m.type.is_array() ? m.type.element : &m.type};
        if (depth < 16 && by_value != nullptr && by_value->is_struct() && by_value->struct_type != nullptr &&
            struct_holds_node(*by_value->struct_type, depth + 1))
        {
            return true;
        }
    }
    return false;
}
} // namespace

// A pointer, an array or a structure whose structure holds a node, at `struct_holds_node`'s depth (one level through owning members: the reader's recursive definition is the one that refuses a deeper holder)
bool holds_node(const Type& t)
{
    if (t.is_ptr() && t.pointee != nullptr)
    {
        return holds_node(*t.pointee);
    }
    if (t.is_array() && t.element != nullptr)
    {
        return holds_node(*t.element);
    }
    return t.is_struct() && t.struct_type != nullptr && struct_holds_node(*t.struct_type, 0);
}

const Expr* list_leaf_root(const Expr& inst)
{
    const Expr* a {inst.a};
    if (inst.callee == nullptr || !is_list_predicate(*inst.callee) || a == nullptr || a->kind != Expr::Kind::Deref ||
        a->a == nullptr || a->a->kind != Expr::Kind::MemberAddr || a->a->a == nullptr ||
        (a->a->a->kind != Expr::Kind::Formal && a->a->a->kind != Expr::Kind::Result))
    {
        return nullptr;
    }
    const Expr* root {a->a->a};
    if (!root->type.is_ptr() || root->type.pointee == nullptr || !root->type.pointee->is_struct() ||
        root->type.pointee->struct_type == nullptr || a->a->index < 0 ||
        static_cast<size_t>(a->a->index) >= root->type.pointee->struct_type->members.size())
    {
        return nullptr;
    }
    const StructMember& m {root->type.pointee->struct_type->members[static_cast<size_t>(a->a->index)]};
    return m.owning && m.type == a->type ? root : nullptr;
}

int place_param(const Expr& arg)
{
    if (arg.kind != Expr::Kind::Deref || arg.a == nullptr || arg.a->kind != Expr::Kind::Formal || arg.a->index < 0 ||
        !arg.a->type.is_ptr() || arg.a->type.pointee == nullptr || !(*arg.a->type.pointee == arg.type))
    {
        return -1;
    }
    return arg.a->index;
}

int loop_place_param(const Function& f, const Expr& arg)
{
    if (arg.kind != Expr::Kind::Deref || arg.a == nullptr || arg.a->kind != Expr::Kind::Local || arg.a->var == nullptr)
    {
        return -1;
    }
    const Var& v {*arg.a->var};
    if (!v.is_param_copy || v.param_index < 0 || static_cast<size_t>(v.param_index) >= f.params.size() ||
        !v.type.is_ptr() || v.type.pointee == nullptr || !(*v.type.pointee == arg.type))
    {
        return -1;
    }
    return v.param_index;
}

bool requires_place_pair_atom(const Function& f, const AtomSite& site)
{
    const Expr& a {*site.atom};
    if (site.in_ensures || a.atom != AtomKind::Owns || a.implicit_atom || !site.guards.empty() || !site.path.empty() ||
        !site.via.empty() || a.a == nullptr || a.a->kind != Expr::Kind::Formal)
    {
        return false;
    }
    for (const InstanceSite& i : contract_instances(f))
    {
        if (!i.in_ensures && i.instance->callee != nullptr && !i.instance->callee->list_predicate &&
            i.instance->a != nullptr && place_param(*i.instance->a) == a.a->index)
        {
            return true;
        }
    }
    return false;
}

bool stmt_holds_inserted_fold(const Stmt* s)
{
    if (s == nullptr)
    {
        return false;
    }
    if ((s->kind == Stmt::Kind::Fold || s->kind == Stmt::Kind::Unfold) && s->inserted)
    {
        return true;
    }
    for (const Stmt* c : {s->then_body, s->else_body, s->body, s->step})
    {
        if (stmt_holds_inserted_fold(c))
        {
            return true;
        }
    }
    for (const Stmt* c : s->stmts)
    {
        if (stmt_holds_inserted_fold(c))
        {
            return true;
        }
    }
    return false;
}

namespace {
// The ONE edge of the owning graph (record 0073 item 1): the pointee structure of an owning pointer member, else null.  A by-value member and a non-owning pointer are no edge
const StructType* owning_edge(const StructMember& m)
{
    return m.owning && m.type.is_ptr() && m.type.pointee != nullptr && m.type.pointee->is_struct()
               ? m.type.pointee->struct_type
               : nullptr;
}
} // namespace

bool is_node(const StructType& st)
{
    // `st` lies on a cycle of the owning graph: a path of one or more owning edges leads from it back to it.  Each structure is expanded at most once (`seen`), so the walk ends on any graph and a cycle of any length
    // (record 0073 item 3, Part C); there is no recursion
    std::set<const StructType*> seen;
    std::vector<const StructType*> todo {&st};
    while (!todo.empty())
    {
        const StructType* at {todo.back()};
        todo.pop_back();
        for (const StructMember& m : at->members)
        {
            const StructType* t {owning_edge(m)};
            if (t == nullptr)
            {
                continue;
            }
            if (t == &st)
            {
                return true;
            }
            if (seen.insert(t).second)
            {
                todo.push_back(t);
            }
        }
    }
    return false;
}

bool is_node_link(const StructType& st, const StructMember& m)
{
    // an owning member of a node whose pointee is a node: its own type, another node of its cycle, or a node of another cycle (record 0073 item 1).  A holder (not a node) has link LEAVES, tested as `owning_edge` and `is_node` of the pointee,
    // never as links
    const StructType* t {owning_edge(m)};
    return t != nullptr && is_node(st) && is_node(*t);
}

std::vector<const StructMember*> node_links(const StructType& st)
{
    std::vector<const StructMember*> out;
    for (const StructMember& m : st.members)
    {
        if (is_node_link(st, m))
        {
            out.push_back(&m);
        }
    }
    return out;
}

bool link_chain(const Expr& e, LinkChain& out)
{
    out = LinkChain {};
    std::vector<int> steps; // from the outermost step to the root's
    const Expr* at {&e};
    while (at->kind == Expr::Kind::Deref)
    {
        const Expr* place {at->a};
        if (place == nullptr || place->kind != Expr::Kind::MemberAddr || place->a == nullptr)
        {
            return false;
        }
        const Expr* base {place->a};
        if (!base->type.is_ptr() || base->type.pointee == nullptr || !base->type.pointee->is_struct() ||
            base->type.pointee->struct_type == nullptr)
        {
            return false;
        }
        const StructType& st {*base->type.pointee->struct_type};
        if (place->index < 0 || static_cast<size_t>(place->index) >= st.members.size())
        {
            return false;
        }
        const StructMember& m {st.members[static_cast<size_t>(place->index)]};
        // the value of the step is a pointer to the node the member points to
        if (!at->type.is_ptr() || at->type.pointee == nullptr || !at->type.pointee->is_struct() || !m.type.is_ptr() ||
            m.type.pointee == nullptr || !m.type.pointee->is_struct() ||
            at->type.pointee->struct_type != m.type.pointee->struct_type)
        {
            return false;
        }
        const bool from_variable {base->kind == Expr::Kind::Local};
        const bool node {is_node(st)};
        if (node ? !is_node_link(st, m)
                 : !from_variable || !m.owning || m.ref_to_uninit || m.type.pointee->struct_type == nullptr ||
                       !is_node(*m.type.pointee->struct_type))
        {
            return false;
        }
        steps.push_back(place->index);
        if (from_variable)
        {
            if (base->var == nullptr)
            {
                return false;
            }
            out.root = base->var;
            out.holder = !node;
            out.members.assign(steps.rbegin(), steps.rend());
            return true;
        }
        at = base;
    }
    return false;
}

namespace {
// The value of an initializer or an assignment, seen through the wrappers that keep it: a conversion, a report position, the right side of a comma and an assignment used as a value
const Expr* kept_value(const Expr* e)
{
    while (e != nullptr)
    {
        if (e->kind == Expr::Kind::Convert || e->kind == Expr::Kind::ReportAt)
        {
            e = e->a;
        }
        else if (e->kind == Expr::Kind::Comma)
        {
            e = e->b;
        }
        else if (e->kind == Expr::Kind::AssignE && !e->yields_old)
        {
            e = e->a;
        }
        else
        {
            break;
        }
    }
    return e;
}

bool is_node_pointer(const Type& t)
{
    return t.is_ptr() && t.pointee != nullptr && t.pointee->is_struct() && t.pointee->struct_type != nullptr &&
           is_node(*t.pointee->struct_type);
}

bool result_has_block_site(const Function& callee)
{
    for (const AtomSite& s : contract_block_atoms(callee))
    {
        if (s.in_ensures && s.via.empty() && s.atom->a != nullptr && s.atom->a->kind == Expr::Kind::Result)
        {
            return true;
        }
    }
    return false;
}

// The variables a `free(v)` anywhere in an expression or a statement frees (record 0073 item 17: a definition of `v` inside a loop that does so counts nothing)
void freed_by(const Expr* e, std::set<const Var*>& out)
{
    if (e == nullptr)
    {
        return;
    }
    if (e->kind == Expr::Kind::Call && e->callee != nullptr && e->callee->deallocates && e->args.size() == 1U)
    {
        const Expr* a {kept_value(e->args.front())};
        if (a != nullptr && a->kind == Expr::Kind::Local && a->var != nullptr)
        {
            out.insert(a->var);
        }
    }
    for (const Expr* x : {e->a, e->b, e->c})
    {
        freed_by(x, out);
    }
    for (const Expr* x : e->args)
    {
        freed_by(x, out);
    }
}

void freed_by(const Stmt* s, std::set<const Var*>& out)
{
    if (s == nullptr)
    {
        return;
    }
    freed_by(s->expr, out);
    freed_by(s->addr, out);
    for (const Stmt* c : {s->then_body, s->else_body, s->body, s->step})
    {
        freed_by(c, out);
    }
    for (const Stmt* c : s->stmts)
    {
        freed_by(c, out);
    }
}

struct OpenerWalk
{
    std::set<const Var*> opened;               // the variables of (i) and (iii)
    std::map<const Var*, int> definitions;     // those that count
    std::vector<std::set<const Var*>> freeing; // one per loop around the statement: what its body and step free
    std::set<const Expr*> seen;                // a node that two places share is one
    int link_stores {0};                       // (iv)
    std::set<std::pair<const Var*, std::vector<int>>> chains; // item 18: the distinct chains of the inserted `unfold`s

    void define(const Var* v, const Expr* value)
    {
        if (v == nullptr || !is_node_pointer(v->type))
        {
            return;
        }
        const Expr* x {kept_value(value)};
        if (x != nullptr && x->kind == Expr::Kind::Call && x->callee != nullptr && result_has_block_site(*x->callee))
        {
            opened.insert(v);
        }
        for (const std::set<const Var*>& loop : freeing)
        {
            if (loop.count(v) != 0U)
            {
                return;
            }
        }
        ++definitions[v];
    }

    void link_store(const Expr* addr, const Expr* value)
    {
        const Expr* x {kept_value(value)};
        if (addr == nullptr || addr->kind != Expr::Kind::MemberAddr || addr->a == nullptr ||
            !is_node_pointer(addr->a->type) || x == nullptr || x->kind != Expr::Kind::Call)
        {
            return;
        }
        const StructType& st {*addr->a->type.pointee->struct_type};
        if (addr->index >= 0 && static_cast<size_t>(addr->index) < st.members.size() &&
            is_node_link(st, st.members[static_cast<size_t>(addr->index)]))
        {
            ++link_stores;
        }
    }

    void expr(const Expr* e)
    {
        if (e == nullptr || !seen.insert(e).second)
        {
            return;
        }
        if (e->kind == Expr::Kind::AssignE)
        {
            define(e->var, e->a);
        }
        else if (e->kind == Expr::Kind::StoreE)
        {
            link_store(e->c, e->a);
        }
        for (const Expr* x : {e->a, e->b, e->c})
        {
            expr(x);
        }
        for (const Expr* x : e->args)
        {
            expr(x);
        }
    }

    void stmt(const Stmt* s)
    {
        if (s == nullptr)
        {
            return;
        }
        const bool loop {s->kind == Stmt::Kind::While && s->form != LoopForm::DoOnce};
        if (loop)
        {
            freeing.emplace_back();
            freed_by(s->body, freeing.back());
            freed_by(s->step, freeing.back());
        }
        if ((s->kind == Stmt::Kind::Decl && s->expr != nullptr) || s->kind == Stmt::Kind::Assign)
        {
            define(s->var, s->expr);
        }
        else if (s->kind == Stmt::Kind::Store)
        {
            link_store(s->addr, s->expr);
        }
        else if (s->kind == Stmt::Kind::Unfold && s->expr != nullptr && s->expr->callee != nullptr &&
                 is_list_predicate(*s->expr->callee) && s->expr->a != nullptr)
        {
            LinkChain chain;
            if (s->expr->a->kind == Expr::Kind::Local && s->expr->a->var != nullptr)
            {
                opened.insert(s->expr->a->var);
            }
            else if (s->inserted && link_chain(*s->expr->a, chain))
            {
                chains.insert({chain.root, chain.members});
            }
        }
        expr(s->expr);
        expr(s->addr);
        for (const Stmt* c : {s->then_body, s->else_body, s->body, s->step})
        {
            stmt(c);
        }
        for (const Stmt* c : s->stmts)
        {
            stmt(c);
        }
        if (loop)
        {
            freeing.pop_back();
        }
    }
};
} // namespace

int open_nodes(const Function& f)
{
    if (f.body == nullptr)
    {
        return 0;
    }
    OpenerWalk w;
    // a parameter's entry is a definition of its copy
    for (const std::unique_ptr<Var>& v : f.locals())
    {
        if (v->is_param_copy && is_node_pointer(v->type))
        {
            ++w.definitions[v.get()];
        }
    }
    w.stmt(f.body);
    // (ii)
    for (const AtomSite& s : contract_block_atoms(f))
    {
        if (!s.in_ensures && s.via.empty() && s.atom->a != nullptr && s.atom->a->kind == Expr::Kind::Formal &&
            s.atom->a->index >= 0 && static_cast<size_t>(s.atom->a->index) < f.params.size())
        {
            w.opened.insert(f.param_var(s.atom->a->index));
        }
    }
    int n {w.link_stores + static_cast<int>(w.chains.size())};
    for (const Var* v : w.opened)
    {
        if (is_node_pointer(v->type))
        {
            const auto d {w.definitions.find(v)};
            n += d == w.definitions.end() ? 1 : std::max(1, d->second);
        }
    }
    return n;
}

bool is_node_payload(const StructType& st, const StructMember& m)
{
    // an owning member of a node that is no link: a pointer to an integer type or to a structure that is no node (record 0073 item 1).  `owning_edge` is null for an integer pointee, so it is no edge
    return m.owning && is_node(st) && !is_node_link(st, m);
}

std::vector<const StructMember*> node_payloads(const StructType& st)
{
    std::vector<const StructMember*> out;
    for (const StructMember& m : st.members)
    {
        if (is_node_payload(st, m))
        {
            out.push_back(&m);
        }
    }
    return out;
}

std::vector<LoopInstance> loop_instances(const Stmt& loop)
{
    std::vector<LoopInstance> out;
    for (size_t k {0U}; k < loop.invariants.size(); ++k)
    {
        std::vector<InstanceSite> sites;
        collect_instances(loop.invariants[k].expr, false, static_cast<int>(k), sites);
        for (const InstanceSite& site : sites)
        {
            out.push_back(LoopInstance {site.instance, site.clause});
        }
    }
    return out;
}

namespace {
// Record 0071 item 8 (step A3): a call, anywhere in `e`, of a function whose contract holds a list instance
bool calls_list_holder(const Expr* e)
{
    if (e == nullptr)
    {
        return false;
    }
    if (e->kind == Expr::Kind::Call && e->callee != nullptr && holds_list_instance(*e->callee))
    {
        return true;
    }
    for (const Expr* x : {e->a, e->b, e->c})
    {
        if (calls_list_holder(x))
        {
            return true;
        }
    }
    for (const Expr* x : e->args)
    {
        if (calls_list_holder(x))
        {
            return true;
        }
    }
    return false;
}
} // namespace

bool loop_holds_list_instance(const Stmt& loop)
{
    for (const LoopInstance& li : loop_instances(loop))
    {
        if (li.instance != nullptr && li.instance->callee != nullptr && is_list_predicate(*li.instance->callee))
        {
            return true;
        }
    }
    return false;
}

bool requires_site_stays_in_frame(const Function& f, const AtomSite& site)
{
    const Expr& a {*site.atom};
    if (site.in_ensures || a.atom != AtomKind::OwnsBlock || a.implicit_atom || a.vlibc_block || a.b != nullptr ||
        !site.guards.empty() || !site.path.empty() || !site.via.empty() || a.a == nullptr ||
        a.a->kind != Expr::Kind::Formal || a.a->index < 0 || static_cast<size_t>(a.a->index) >= f.params.size())
    {
        return false;
    }
    const Param& p {f.params[static_cast<size_t>(a.a->index)]};
    if (p.init != InitMarker::None || p.not_invalidating || p.is_restrict || !p.type.is_ptr() ||
        p.type.pointee == nullptr)
    {
        return false;
    }
    const Type& pointee {*p.type.pointee};
    if (pointee.is_bool() || (pointee.is_int() && pointee.int_type != nullptr))
    {
        return true; // `owns_block(q)` over an `int *`: the closure is empty
    }
    if (!pointee.is_struct() || pointee.struct_type == nullptr)
    {
        return false;
    }
    for (const StructMember& m : pointee.struct_type->members)
    {
        const Type* by_value {&m.type};
        while (by_value->is_array() && by_value->element != nullptr)
        {
            by_value = by_value->element;
        }
        if (m.owning)
        {
            if (!(m.type.is_ptr() && m.type.pointee != nullptr && m.type.pointee->is_struct() &&
                  m.type.pointee->struct_type != nullptr && is_node(*m.type.pointee->struct_type)))
            {
                return false;
            }
        }
        else if (by_value->is_struct() && by_value->struct_type != nullptr &&
                 struct_has_owning_member(*by_value->struct_type))
        {
            return false;
        }
    }
    return true;
}

namespace {
// the operands of the top-level `&&` chain of `e`, left to right
void top_conjuncts(const Expr* e, std::vector<const Expr*>& out)
{
    if (e != nullptr && e->kind == Expr::Kind::Binary && e->bop == BinaryOp::LAnd)
    {
        top_conjuncts(e->a, out);
        top_conjuncts(e->b, out);
    }
    else if (e != nullptr)
    {
        out.push_back(e);
    }
}
void collect_atom_nodes(const Expr* e, std::vector<const Expr*>& out)
{
    if (e == nullptr)
    {
        return;
    }
    if (e->kind == Expr::Kind::Atom)
    {
        out.push_back(e);
    }
    for (const Expr* x : {e->a, e->b, e->c})
    {
        collect_atom_nodes(x, out);
    }
    for (const Expr* x : e->args)
    {
        collect_atom_nodes(x, out);
    }
}
} // namespace

bool requires_sites_loop_ok(const Function& f)
{
    std::set<const Expr*> stays;
    for (const AtomSite& site : contract_block_atoms(f))
    {
        if (!site.in_ensures && requires_site_stays_in_frame(f, site))
        {
            stays.insert(site.atom);
        }
    }
    // record 0076 item 23 (B2): item 13's `owns(*n)` beside its instance is left in the frame or carried (`predicate_loop_by_ref`)
    for (const AtomSite& site : contract_atoms(f))
    {
        if (requires_place_pair_atom(f, site))
        {
            stays.insert(site.atom);
        }
    }
    std::vector<const Expr*> atoms;
    for (const Clause& c : f.requires_)
    {
        collect_atom_nodes(c.expr, atoms);
    }
    for (const Expr* a : atoms)
    {
        if (stays.count(a) == 0U)
        {
            return false;
        }
    }
    return true;
}

bool stmt_holds_fold(const Stmt* s)
{
    if (s == nullptr)
    {
        return false;
    }
    // record 0071 item 8: a statement that calls a function whose contract holds a list instance counts as holding a `fold` (the call folds one node back, on demand), so a loop that holds
    // one is a predicate loop for the reader, the checker and the lowering alike
    if (calls_list_holder(s->expr) || calls_list_holder(s->addr))
    {
        return true;
    }
    if (s->kind == Stmt::Kind::Fold || s->kind == Stmt::Kind::Unfold)
    {
        return true;
    }
    // record 0074 item 16 (Part L): a lemma call whose contract holds an instance (any predicate, a user's included) makes the loop that holds it a predicate loop (0070 item 11): the call
    // exhales and inhales the instance, which the loop must carry
    if (s->kind == Stmt::Kind::GhostCall && s->expr != nullptr && s->expr->kind == Expr::Kind::Call &&
        s->expr->callee != nullptr && holds_instance(*s->expr->callee))
    {
        return true;
    }
    // record 0071 item 8 (Part C): a loop whose invariants hold a list instance counts as holding a `fold` (it folds a node back at its entry and its back edge, on demand), so a loop that holds one
    // is a predicate loop too, at any depth; a user's predicate instance in an inner invariant does not (0070 as built: its loops stay as they were, byte for byte)
    if (s->kind == Stmt::Kind::While && s->form != LoopForm::DoOnce && loop_holds_list_instance(*s))
    {
        return true;
    }
    for (const Stmt* c : {s->then_body, s->else_body, s->body, s->step})
    {
        if (stmt_holds_fold(c))
        {
            return true;
        }
    }
    for (const Stmt* c : s->stmts)
    {
        if (stmt_holds_fold(c))
        {
            return true;
        }
    }
    return false;
}

// It does not read the loop's own condition for a call that holds a list instance: record 0071 item 8 holds there through record 0069 item 4's stand-alone rule (a call whose contract holds an
// instance must be a statement of its own, and the check of calls, check.cpp near `call_alone_ok_`, refuses any other place), so no condition holds one (Audit C, N1)
bool is_predicate_loop(const Stmt& loop)
{
    if (loop.kind != Stmt::Kind::While || loop.form == LoopForm::DoOnce)
    {
        return false;
    }
    for (const Clause& c : loop.invariants)
    {
        if (contains_instance(c.expr))
        {
            return true;
        }
    }
    return stmt_holds_fold(loop.body) || stmt_holds_fold(loop.step);
}

std::vector<const Var*> loop_holders(const Stmt& loop)
{
    std::vector<const Var*> out;
    for (const LoopInstance& i : loop_instances(loop))
    {
        if (i.instance->a != nullptr && i.instance->a->kind == Expr::Kind::Local && i.instance->a->var != nullptr)
        {
            out.push_back(i.instance->a->var);
        }
    }
    return out;
}

int link_leaf_count(const StructType& st)
{
    int n {0};
    for (const StructMember& m : st.members)
    {
        if (m.owning && m.type.is_ptr() && m.type.pointee != nullptr && m.type.pointee->is_struct() &&
            m.type.pointee->struct_type != nullptr && is_node(*m.type.pointee->struct_type))
        {
            ++n;
        }
    }
    return n;
}

namespace {
bool expr_reads_member(const Expr* e, const Var* copy, int member)
{
    if (e == nullptr)
    {
        return false;
    }
    if (e->kind == Expr::Kind::Deref && e->a != nullptr && e->a->kind == Expr::Kind::MemberAddr &&
        e->a->index == member && e->a->a != nullptr && e->a->a->kind == Expr::Kind::Local && e->a->a->var == copy)
    {
        return true;
    }
    for (const Expr* x : {e->a, e->b, e->c})
    {
        if (expr_reads_member(x, copy, member))
        {
            return true;
        }
    }
    for (const Expr* x : e->args)
    {
        if (expr_reads_member(x, copy, member))
        {
            return true;
        }
    }
    return false;
}

bool stmt_reads_member(const Stmt* s, const Var* copy, int member)
{
    if (s == nullptr)
    {
        return false;
    }
    if (expr_reads_member(s->expr, copy, member) || expr_reads_member(s->addr, copy, member))
    {
        return true;
    }
    for (const Stmt* c : {s->then_body, s->else_body, s->body, s->step})
    {
        if (stmt_reads_member(c, copy, member))
        {
            return true;
        }
    }
    for (const Stmt* c : s->stmts)
    {
        if (stmt_reads_member(c, copy, member))
        {
            return true;
        }
    }
    return false;
}

bool stmt_declares(const Stmt* s, const Var* v)
{
    if (s == nullptr)
    {
        return false;
    }
    if (s->kind == Stmt::Kind::Decl && s->var == v)
    {
        return true;
    }
    for (const Stmt* c : {s->then_body, s->else_body, s->body, s->step})
    {
        if (stmt_declares(c, v))
        {
            return true;
        }
    }
    for (const Stmt* c : s->stmts)
    {
        if (stmt_declares(c, v))
        {
            return true;
        }
    }
    return false;
}
} // namespace

bool loop_reads_member(const Stmt& loop, const Var* copy, int member)
{
    return expr_reads_member(loop.expr, copy, member) || stmt_reads_member(loop.body, copy, member) ||
           stmt_reads_member(loop.step, copy, member);
}

bool loop_declares(const Stmt& loop, const Var* v)
{
    return stmt_declares(loop.body, v) || stmt_declares(loop.step, v);
}

bool met_before(const Expr* root, const Expr* x, const Expr* y)
{
    int ix {-1};
    int iy {-1};
    int n {0};
    const std::function<void(const Expr*)> walk {[&](const Expr* e)
                                                 {
                                                     if (e == nullptr)
                                                     {
                                                         return;
                                                     }
                                                     if (e == x)
                                                     {
                                                         ix = n;
                                                     }
                                                     if (e == y)
                                                     {
                                                         iy = n;
                                                     }
                                                     ++n;
                                                     walk(e->a);
                                                     walk(e->b);
                                                     walk(e->c);
                                                     for (const Expr* a : e->args)
                                                     {
                                                         walk(a);
                                                     }
                                                 }};
    walk(root);
    return ix >= 0 && iy >= 0 && ix < iy;
}

bool instance_before(const Stmt& loop, const Expr* inst, const Expr* app)
{
    int ci {-1};
    int ca {-1};
    for (size_t k {0U}; k < loop.invariants.size(); ++k)
    {
        const Expr* root {loop.invariants[k].expr};
        const std::function<bool(const Expr*, const Expr*)> has {[&](const Expr* e, const Expr* t)
                                                                 {
                                                                     if (e == nullptr)
                                                                     {
                                                                         return false;
                                                                     }
                                                                     if (e == t)
                                                                     {
                                                                         return true;
                                                                     }
                                                                     for (const Expr* x : {e->a, e->b, e->c})
                                                                     {
                                                                         if (has(x, t))
                                                                         {
                                                                             return true;
                                                                         }
                                                                     }
                                                                     for (const Expr* x : e->args)
                                                                     {
                                                                         if (has(x, t))
                                                                         {
                                                                             return true;
                                                                         }
                                                                     }
                                                                     return false;
                                                                 }};
        if (ci < 0 && has(root, inst))
        {
            ci = static_cast<int>(k);
        }
        if (ca < 0 && has(root, app))
        {
            ca = static_cast<int>(k);
        }
    }
    if (ci < 0 || ca < 0)
    {
        return false;
    }
    if (ci != ca)
    {
        return ci < ca;
    }
    return met_before(loop.invariants[static_cast<size_t>(ci)].expr, inst, app);
}

void collect_local_uses_expr(const Expr* e, std::set<int>& out)
{
    if (e == nullptr)
    {
        return;
    }
    if (e->var != nullptr)
    {
        out.insert(e->var->id);
    }
    for (const Expr* x : {e->a, e->b, e->c})
    {
        collect_local_uses_expr(x, out);
    }
    for (const Expr* x : e->args)
    {
        collect_local_uses_expr(x, out);
    }
}

std::array<const Expr*, 2> keeps_conditions(const Stmt& s)
{
    return s.keeps ? std::array<const Expr*, 2> {s.keeps->when, s.keeps->then}
                   : std::array<const Expr*, 2> {nullptr, nullptr};
}

void collect_local_uses(const Stmt* s, std::set<int>& out)
{
    if (s == nullptr)
    {
        return;
    }
    if (s->var != nullptr)
    {
        out.insert(s->var->id);
    }
    collect_local_uses_expr(s->expr, out);
    collect_local_uses_expr(s->addr, out);
    for (const Clause& c : s->invariants)
    {
        collect_local_uses_expr(c.expr, out);
    }
    for (const Clause& c : s->measure)
    {
        collect_local_uses_expr(c.expr, out);
    }
    for (const Expr* c : keeps_conditions(*s))
    {
        collect_local_uses_expr(c, out);
    }
    collect_local_uses(s->then_body, out);
    collect_local_uses(s->else_body, out);
    collect_local_uses(s->body, out);
    collect_local_uses(s->step, out);
    for (const Stmt* c : s->stmts)
    {
        collect_local_uses(c, out);
    }
}

namespace {
// every node of `e` in turn, `e` first
void each_expr(const Expr* e, const std::function<void(const Expr&)>& f)
{
    if (e == nullptr)
    {
        return;
    }
    f(*e);
    for (const Expr* x : {e->a, e->b, e->c})
    {
        each_expr(x, f);
    }
    for (const Expr* x : e->args)
    {
        each_expr(x, f);
    }
}

// every expression node of the statement `s` and of those inside it, the invariants' and the measures' included
void each_stmt_expr(const Stmt* s, const std::function<void(const Expr&)>& f)
{
    if (s == nullptr)
    {
        return;
    }
    each_expr(s->expr, f);
    each_expr(s->addr, f);
    for (const Clause& c : s->invariants)
    {
        each_expr(c.expr, f);
    }
    for (const Clause& c : s->measure)
    {
        each_expr(c.expr, f);
    }
    for (const Expr* c : keeps_conditions(*s))
    {
        each_expr(c, f);
    }
    for (const Stmt* c : {s->then_body, s->else_body, s->body, s->step})
    {
        each_stmt_expr(c, f);
    }
    for (const Stmt* c : s->stmts)
    {
        each_stmt_expr(c, f);
    }
}

void each_stmt(const Stmt* s, const std::function<void(const Stmt&)>& f)
{
    if (s == nullptr)
    {
        return;
    }
    f(*s);
    for (const Stmt* c : {s->then_body, s->else_body, s->body, s->step})
    {
        each_stmt(c, f);
    }
    for (const Stmt* c : s->stmts)
    {
        each_stmt(c, f);
    }
}

// Whether every label of `jumps` is a statement of `s`
bool holds_labels(const Stmt& s, const std::set<int>& jumps)
{
    std::set<int> labels;
    each_stmt(&s,
              [&](const Stmt& x)
              {
                  if (x.kind == Stmt::Kind::Label)
                  {
                      labels.insert(x.jump_id);
                  }
              });
    return std::includes(labels.begin(), labels.end(), jumps.begin(), jumps.end());
}

// The labels that a `goto` of `loop` jumps to and that are no statement of the loop
std::set<int> jumps_out_of(const Stmt& loop)
{
    std::set<int> labels;
    std::set<int> targets;
    each_stmt(&loop,
              [&](const Stmt& x)
              {
                  if (x.kind == Stmt::Kind::Label)
                  {
                      labels.insert(x.jump_id);
                  }
                  if (x.kind == Stmt::Kind::Goto)
                  {
                      targets.insert(x.jump_id);
                  }
              });
    for (int l : labels)
    {
        targets.erase(l);
    }
    return targets;
}

// Whether `target` stands in `s`; when it does, the variables of the scopes around it that a jump from it to the labels `jumps` is judged by: in each enclosing block the declarations ahead of the way
// to `target`, and every declaration of a block that does not hold those labels (the jump leaves it, and a block's cells live from its opening brace to its closing one, so its exit covers a cell
// declared after `target` too)
bool declared_around(const Stmt* s, const Stmt& target, const std::set<int>& jumps, std::set<int>& out)
{
    if (s == nullptr)
    {
        return false;
    }
    if (s == &target)
    {
        return true;
    }
    if (s->kind == Stmt::Kind::Block)
    {
        const auto declares = [](const Stmt* c)
        {
            return c != nullptr && (c->kind == Stmt::Kind::Decl || c->kind == Stmt::Kind::GhostDecl) &&
                   c->var != nullptr;
        };
        std::set<int> here;
        for (const Stmt* c : s->stmts)
        {
            if (declared_around(c, target, jumps, out))
            {
                out.insert(here.begin(), here.end());
                if (!holds_labels(*s, jumps))
                {
                    for (const Stmt* d : s->stmts)
                    {
                        if (declares(d))
                        {
                            out.insert(d->var->id);
                        }
                    }
                }
                return true;
            }
            if (declares(c))
            {
                here.insert(c->var->id);
            }
        }
        return false;
    }
    for (const Stmt* c : {s->then_body, s->else_body, s->body, s->step})
    {
        if (declared_around(c, target, jumps, out))
        {
            return true;
        }
    }
    return false;
}
} // namespace

// ---- the condition in front of a chain's inserted `unfold` (record 0073 item 19) --------------------------------------------

namespace {

const Expr* past_report(const Expr* e)
{
    while (e != nullptr && e->kind == Expr::Kind::ReportAt)
    {
        e = e->a;
    }
    return e;
}

bool no_operand(const Expr& e)
{
    return e.a == nullptr && e.b == nullptr && e.c == nullptr && e.args.empty();
}

bool one_operand(const Expr& e)
{
    return e.a != nullptr && e.b == nullptr && e.c == nullptr && e.args.empty();
}

// A local that the lowering reads as one Viper local of the method, of a scalar type (vir.h, chain_condition)
bool plain_local(const Expr& e)
{
    const Var* v {e.var};
    return e.kind == Expr::Kind::Local && v != nullptr && no_operand(e) &&
           (e.type.is_bool() || e.type.is_int() || e.type.is_ptr()) && e.type == v->type && !v->address_taken &&
           !v->owning && !v->ref_to_uninit && !v->compound_literal && !v->frozen && !v->zero_filled;
}

// an integer type with a range: no pointer to a function (record 0076)
bool ranged(const Type& t)
{
    return t.is_int() && t.int_type != nullptr && !t.int_type->is_fn;
}

bool in_type(const std::string& v, const Type& t)
{
    return ranged(t) && dec::valid(v) && dec::in_range(v, dec::range_of(*t.int_type));
}

// The value of `e` when it is an integer constant in the range of its type, or the negation of one with the result in that range
std::optional<std::string> int_constant(const Expr& e)
{
    const Expr* x {past_report(&e)};
    if (x == nullptr)
    {
        return std::nullopt;
    }
    if (x->kind == Expr::Kind::Const && no_operand(*x) && in_type(x->value, x->type))
    {
        return x->value;
    }
    if (x->kind == Expr::Kind::Unary && x->uop == UnaryOp::Neg && one_operand(*x))
    {
        const Expr* a {past_report(x->a)};
        if (a != nullptr && a->kind == Expr::Kind::Const && no_operand(*a) && a->type == x->type &&
            in_type(a->value, a->type))
        {
            std::string n {dec::neg(a->value)};
            if (in_type(n, x->type))
            {
                return n;
            }
        }
    }
    return std::nullopt;
}

// An integer term (vir.h, chain_condition): no obligation, no memory
bool condition_int(const Expr& e)
{
    const Expr* x {past_report(&e)};
    if (x == nullptr || !x->type.is_int() || x->type.int_type == nullptr)
    {
        return false;
    }
    if (int_constant(*x))
    {
        return true;
    }
    if (x->kind == Expr::Kind::Local)
    {
        return plain_local(*x);
    }
    if (x->kind != Expr::Kind::Convert || !one_operand(*x) || !ranged(x->type) || !ranged(x->a->type))
    {
        return false;
    }
    // the rule by which the lowering writes no `conversion` row
    if (dec::value_preserving(*x->type.int_type, *x->a->type.int_type))
    {
        return condition_int(*x->a);
    }
    const std::optional<std::string> value {int_constant(*x->a)};
    return value && in_type(*value, x->type);
}

bool pointer_against_null(const Expr& p, const Expr& n)
{
    return p.type.is_ptr() && n.type.is_ptr() && plain_local(p) && n.kind == Expr::Kind::Null && no_operand(n);
}

} // namespace

bool chain_condition(const Expr& e)
{
    const Expr* x {past_report(&e)};
    if (x == nullptr || !x->type.is_bool())
    {
        return false;
    }
    switch (x->kind)
    {
        case Expr::Kind::Const:
            return no_operand(*x) && (x->value == "true" || x->value == "false");
        case Expr::Kind::Local:
            return plain_local(*x);
        case Expr::Kind::Unary:
            return x->uop == UnaryOp::Not && one_operand(*x) && chain_condition(*x->a);
        case Expr::Kind::ToBool:
        {
            const Expr* a {one_operand(*x) ? past_report(x->a) : nullptr};
            if (a == nullptr)
            {
                return false;
            }
            if (a->type.is_ptr())
            {
                return plain_local(*a);
            }
            if (a->kind == Expr::Kind::BoolToInt)
            {
                return one_operand(*a) && chain_condition(*a->a);
            }
            return condition_int(*a);
        }
        case Expr::Kind::Binary:
            break;
        default:
            return false;
    }
    if (x->a == nullptr || x->b == nullptr || x->c != nullptr || !x->args.empty())
    {
        return false;
    }
    const Expr* l {past_report(x->a)};
    const Expr* r {past_report(x->b)};
    if (l == nullptr || r == nullptr)
    {
        return false;
    }
    switch (x->bop)
    {
        case BinaryOp::LAnd:
        case BinaryOp::LOr:
            return chain_condition(*l) && chain_condition(*r);
        case BinaryOp::Lt:
        case BinaryOp::Le:
        case BinaryOp::Gt:
        case BinaryOp::Ge:
            return l->type == r->type && condition_int(*l) && condition_int(*r);
        case BinaryOp::Eq:
        case BinaryOp::Ne:
            break;
        default:
            return false;
    }
    if (l->type.is_ptr() || r->type.is_ptr())
    {
        return pointer_against_null(*l, *r) || pointer_against_null(*r, *l);
    }
    if (l->type.is_bool() && r->type.is_bool())
    {
        return chain_condition(*l) && chain_condition(*r);
    }
    // two truth values as `int`s are equal iff the truth values are
    if (l->kind == Expr::Kind::BoolToInt && r->kind == Expr::Kind::BoolToInt)
    {
        return one_operand(*l) && one_operand(*r) && chain_condition(*l->a) && chain_condition(*r->a);
    }
    return l->type == r->type && condition_int(*l) && condition_int(*r);
}

bool stmt_writes(const Stmt& s, const Var* v, bool head_only)
{
    bool found {false};
    const auto assigned = [&](const Expr& e)
    {
        if (e.kind == Expr::Kind::AssignE && e.var == v)
        {
            found = true;
        }
    };
    if (head_only && (s.kind == Stmt::Kind::If || s.kind == Stmt::Kind::Switch))
    {
        each_expr(s.expr, assigned);
        return found;
    }
    each_stmt(&s,
              [&](const Stmt& x)
              {
                  if ((x.kind == Stmt::Kind::Decl || x.kind == Stmt::Kind::Assign || x.kind == Stmt::Kind::GhostDecl ||
                       x.kind == Stmt::Kind::GhostAssign) &&
                      x.var == v)
                  {
                      found = true;
                  }
              });
    each_stmt_expr(&s, assigned);
    return found;
}

void condition_locals(const Expr& e, std::vector<const Var*>& out)
{
    each_expr(&e,
              [&](const Expr& x)
              {
                  if (x.kind == Expr::Kind::Local && x.var != nullptr &&
                      std::find(out.begin(), out.end(), x.var) == out.end())
                  {
                      out.push_back(x.var);
                  }
              });
}

bool holds_written_fold(const Stmt* body)
{
    bool found {false};
    each_stmt(body,
              [&](const Stmt& s)
              {
                  if ((s.kind == Stmt::Kind::Fold || s.kind == Stmt::Kind::Unfold) && !s.inserted &&
                      s.expr != nullptr && s.expr->kind == Expr::Kind::Instance && s.expr->callee != nullptr &&
                      is_list_predicate(*s.expr->callee))
                  {
                      found = true;
                  }
              });
    return found;
}

void Builder::settle_chain_conditions(const Function* f)
{
    if (f == nullptr || holds_written_fold(f->body))
    {
        return;
    }
    each_stmt(f->body,
              [](const Stmt& s)
              {
                  if (s.kind == Stmt::Kind::Unfold && s.inserted)
                  {
                      Stmt& x {const_cast<Stmt&>(s)};
                      x.when = nullptr;
                      x.when_extent = 0;
                      x.when_head_only = false;
                  }
              });
}

std::set<int> place_argument_locals(const Function& f)
{
    std::set<const Expr*> passed;
    std::vector<const Expr*> taken;
    each_stmt_expr(f.body,
                   [&](const Expr& e)
                   {
                       if (e.kind == Expr::Kind::AddrOf && e.var != nullptr)
                       {
                           taken.push_back(&e);
                       }
                       if (e.kind != Expr::Kind::Call || e.callee == nullptr)
                       {
                           return;
                       }
                       for (const InstanceSite& site : contract_instances(*e.callee))
                       {
                           const int k {site.instance->a != nullptr ? place_param(*site.instance->a) : -1};
                           if (k < 0 || static_cast<size_t>(k) >= e.args.size())
                           {
                               continue;
                           }
                           const Expr* a {e.args[static_cast<size_t>(k)]};
                           while (a != nullptr && (a->kind == Expr::Kind::Convert || a->kind == Expr::Kind::ReportAt))
                           {
                               a = a->a;
                           }
                           if (a != nullptr && a->kind == Expr::Kind::AddrOf)
                           {
                               passed.insert(a);
                           }
                       }
                   });
    std::set<int> yes;
    std::set<int> no;
    for (const Expr* a : taken)
    {
        const Var& v {*a->var};
        const bool local {v.address_taken && v.type.is_ptr() && !v.is_param_copy && !v.ghost && !v.owning &&
                          !v.ref_to_uninit && !v.compound_literal && !v.zero_filled};
        (local && passed.count(a) != 0U ? yes : no).insert(v.id);
    }
    for (int id : no)
    {
        yes.erase(id);
    }
    return yes;
}

LoopByRef predicate_loop_by_ref(const Function& f, const Stmt& loop)
{
    LoopByRef out;
    const std::set<int> locals {place_argument_locals(f)};
    for (const auto& vp : f.locals())
    {
        if (vp->address_taken && locals.count(vp->id) == 0U)
        {
            out.kind = LoopRefKind::other_cell;
            out.name = vp->name;
            return out;
        }
    }
    const auto refuse = [&](const std::string& name, const std::string& phrase)
    {
        out.kind = LoopRefKind::refused;
        out.name = name;
        out.phrase = phrase;
        out.cells.clear();
        return out;
    };
    // B2: the parameters with item 13's pair, and the predicate of the `requires` instance over `*n`
    std::map<int, const Function*> pairs;
    for (const AtomSite& site : contract_atoms(f))
    {
        if (!requires_place_pair_atom(f, site))
        {
            continue;
        }
        for (const InstanceSite& i : contract_instances(f))
        {
            if (!i.in_ensures && i.instance->a != nullptr && place_param(*i.instance->a) == site.atom->a->index)
            {
                pairs.emplace(site.atom->a->index, i.instance->callee);
            }
        }
    }
    // every instance over a place in the loop's invariants is over a place whose pair the `requires` holds: any other is no cell, and no loop carries it
    for (const LoopInstance& li : loop_instances(loop))
    {
        const int k {li.instance->a != nullptr ? loop_place_param(f, *li.instance->a) : -1};
        if (k >= 0 && pairs.count(k) == 0U)
        {
            const std::string& n {f.param_var(k)->name};
            return refuse(n, "and whose invariant holds an instance over `*" + n +
                                 "`, which the `requires` of this function does not hold with `cerastes_owns(*" + n +
                                 ")`");
        }
    }
    if (locals.empty() && pairs.empty())
    {
        return out;
    }
    std::set<int> used;
    collect_local_uses(&loop, used);
    // the variables declared inside the loop, and those of a scope that is open where the loop stands
    std::set<int> inside;
    each_stmt(&loop,
              [&](const Stmt& x)
              {
                  if ((x.kind == Stmt::Kind::Decl || x.kind == Stmt::Kind::GhostDecl) && x.var != nullptr)
                  {
                      inside.insert(x.var->id);
                  }
              });
    const std::set<int> jumps {jumps_out_of(loop)};
    std::set<int> around;
    declared_around(f.body, loop, jumps, around);
    const std::vector<LoopInstance> instances {loop_instances(loop)};
    for (const auto& vp : f.locals())
    {
        const Var& x {*vp};
        if (locals.count(x.id) == 0U || inside.count(x.id) != 0U)
        {
            continue;
        }
        if (used.count(x.id) == 0U)
        {
            out.framed.insert(x.id);
            continue;
        }
        LoopRefCell cell;
        cell.var = &x;
        for (const LoopInstance& li : instances)
        {
            const Expr* a {li.instance->a};
            if (a != nullptr && a->kind == Expr::Kind::Local && a->var == &x)
            {
                if (cell.instance != nullptr)
                {
                    return refuse(x.name, "and whose invariant holds two instances over the local '" + x.name + "'");
                }
                cell.instance = li.instance;
            }
        }
        if (cell.instance != nullptr && cell.instance->callee != nullptr && is_list_predicate(*cell.instance->callee))
        {
            return refuse(x.name, "and whose invariant holds a list instance of `owning` fields over the local '" +
                                      x.name + "'");
        }
        if (cell.instance == nullptr)
        {
            return refuse(
                x.name,
                "and names the local '" + x.name +
                    "', whose address is passed for a list held by reference, without an instance over it in its invariant (write the predicate over `" +
                    x.name + "` there)");
        }
        out.cells.push_back(cell);
    }
    for (const auto& [k, pred] : pairs)
    {
        const Var& n {*f.param_var(k)};
        if (used.count(n.id) == 0U)
        {
            out.framed_params.insert(k);
            continue;
        }
        const std::string write {"`cerastes_owns(*" + n.name + ") && " + pred->c_name + "(*" + n.name + ")`"};
        // the invariant's `*n` must name the cell the contract names, over the whole body
        if (n.address_taken || assigned_params(f).count(k) != 0U)
        {
            return refuse(n.name, "and names the parameter '" + n.name +
                                      "', which the function assigns or takes the address of, so `*" + n.name +
                                      "` in the loop may not be the cell that the contract names");
        }
        LoopRefCell cell;
        cell.var = &n;
        cell.param = k;
        for (const LoopInstance& li : instances)
        {
            if (li.instance->a != nullptr && loop_place_param(f, *li.instance->a) == k)
            {
                if (cell.instance != nullptr)
                {
                    return refuse(n.name, "and whose invariant holds two instances over `*" + n.name + "`");
                }
                cell.instance = li.instance;
            }
        }
        if (cell.instance == nullptr)
        {
            return refuse(n.name, "and names the parameter '" + n.name +
                                      "', whose list is held by reference, without an instance over `*" + n.name +
                                      "` in its invariant (write " + write + " there)");
        }
        if (cell.instance->callee != pred)
        {
            return refuse(n.name, "and whose invariant holds over `*" + n.name +
                                      "` an instance of another predicate than the `requires` (write " + write +
                                      " there)");
        }
        // the atoms of the invariants over `*n`: exactly one, the unguarded `owns(*n)` as a top-level conjunct before the instance
        std::vector<std::pair<const Expr*, size_t>> over;
        for (size_t c {0U}; c < loop.invariants.size(); ++c)
        {
            std::vector<const Expr*> atoms;
            collect_atom_nodes(loop.invariants[c].expr, atoms);
            for (const Expr* a : atoms)
            {
                if (a->a != nullptr && a->a->kind == Expr::Kind::Local && a->a->var == &n)
                {
                    over.emplace_back(a, c);
                }
            }
        }
        bool fits {over.size() == 1U && over.front().first->atom == AtomKind::Owns};
        if (fits)
        {
            const size_t c {over.front().second};
            std::vector<const Expr*> conjuncts;
            top_conjuncts(loop.invariants[c].expr, conjuncts);
            size_t at {0U};
            for (const LoopInstance& li : instances)
            {
                if (li.instance == cell.instance)
                {
                    at = static_cast<size_t>(li.clause);
                }
            }
            fits = std::find(conjuncts.begin(), conjuncts.end(), over.front().first) != conjuncts.end() &&
                   (c < at || (c == at && met_before(loop.invariants[c].expr, over.front().first, cell.instance)));
        }
        if (!fits)
        {
            return refuse(n.name, "and whose invariant does not hold `cerastes_owns(*" + n.name +
                                      ")`, unguarded and once, before the instance over `*" + n.name +
                                      "`, or holds another atom over it (write " + write + " there)");
        }
        cell.atom = over.front().first;
        out.cells.push_back(cell);
    }
    // the cell as the program spells it: `x`, or `*n`
    const auto spelled = [](const LoopRefCell& c)
    {
        return c.param < 0 ? c.var->name : "*" + c.var->name;
    };
    if (out.cells.size() > 1U)
    {
        return refuse(out.cells[1U].var->name, "and whose invariant holds instances over two cells, '" +
                                                   spelled(out.cells[0U]) + "' and '" + spelled(out.cells[1U]) +
                                                   "' (a loop carries one)");
    }
    // beside an instance over a cell at most one more, of the same predicate, over a pointer variable that is not address-taken
    if (!out.cells.empty())
    {
        const Var& x {*out.cells.front().var};
        bool fits {instances.size() <= 2U};
        for (const LoopInstance& li : instances)
        {
            if (li.instance != out.cells.front().instance)
            {
                const Expr* a {li.instance->a};
                fits = fits && li.instance->callee == out.cells.front().instance->callee && a != nullptr &&
                       a->kind == Expr::Kind::Local && a->var != nullptr && !a->var->address_taken;
            }
        }
        if (!fits)
        {
            const std::string over {out.cells.front().param < 0 ? "the local '" + x.name + "'" : "`*" + x.name + "`"};
            return refuse(x.name, "and whose invariant holds, beside the instance over " + over +
                                      ", other than one more instance of the same predicate over a pointer variable");
        }
    }
    // a `goto` out of the loop runs its scope's exit inside the loop, where a cell left in the frame has no permission
    if (!jumps.empty())
    {
        for (const auto& vp : f.locals())
        {
            if (out.framed.count(vp->id) != 0U && around.count(vp->id) != 0U)
            {
                return refuse(vp->name, "with a `goto` to a label outside it, while the local '" + vp->name +
                                            "' stays in the frame");
            }
        }
        if (!out.framed_params.empty())
        {
            const std::string& n {f.param_var(*out.framed_params.begin())->name};
            return refuse(n, "with a `goto` to a label outside it, while `*" + n + "` stays in the frame");
        }
    }
    return out;
}

bool struct_has_owning_member(const StructType& st)
{
    std::set<const StructType*> seen;
    const std::function<bool(const StructType&)> walk {
        [&](const StructType& t)
        {
            if (!seen.insert(&t).second)
            {
                return false;
            }
            for (const StructMember& m : t.members)
            {
                if (m.owning)
                {
                    return true;
                }
                const Type* ty {&m.type};
                while (ty->is_array() && ty->element != nullptr)
                {
                    ty = ty->element;
                }
                if (ty->is_struct() && ty->struct_type != nullptr && walk(*ty->struct_type))
                {
                    return true;
                }
            }
            return false;
        }};
    return walk(st);
}

bool is_getter(const Function& f)
{
    return f.pure && holds_instance(f);
}

const Expr* predicate_block_atom(const Function& f)
{
    if (!f.predicate || f.requires_.size() != 1U || f.requires_[0U].expr == nullptr)
    {
        return nullptr;
    }
    const Expr& a {*f.requires_[0U].expr};
    if (a.kind != Expr::Kind::Atom || a.atom != AtomKind::OwnsBlock || a.vlibc_block || a.implicit_atom ||
        a.b != nullptr || a.a == nullptr || a.a->kind != Expr::Kind::Formal || a.a->index != 0)
    {
        return nullptr;
    }
    return &a;
}

Type predicate_block_pointer(const Function& f)
{
    const Expr* a {predicate_block_atom(f)};
    return a != nullptr ? a->a->type : Type::void_type();
}

std::vector<const Function*> predicate_cycle_members(const Program& p)
{
    // a predicate is on a cycle that is not a self-loop iff a path of links that starts with a link to ANOTHER predicate comes back to it (record 0073 item 2: any number of links; a self-loop,
    // a tree's two included, is not a cycle of the rule)
    std::vector<const Function*> out;
    for (const Function& f : p.functions())
    {
        if (!f.predicate)
        {
            continue;
        }
        std::set<const Function*> seen;
        std::vector<const Function*> todo;
        for (const PredicateBody::Link& l : f.pbody.links)
        {
            if (l.callee != nullptr && l.callee != &f && seen.insert(l.callee).second)
            {
                todo.push_back(l.callee);
            }
        }
        bool on_cycle {false};
        while (!todo.empty() && !on_cycle)
        {
            const Function* at {todo.back()};
            todo.pop_back();
            if (at == &f)
            {
                on_cycle = true;
                break;
            }
            if (!at->predicate)
            {
                continue;
            }
            for (const PredicateBody::Link& l : at->pbody.links)
            {
                if (l.callee != nullptr && seen.insert(l.callee).second)
                {
                    todo.push_back(l.callee);
                }
            }
        }
        if (on_cycle)
        {
            out.push_back(&f);
        }
    }
    return out;
}

bool is_nested_link_read(const Expr& x, const Expr& inst)
{
    if (inst.kind != Expr::Kind::Instance || inst.callee == nullptr || inst.a == nullptr ||
        inst.a->kind != Expr::Kind::Formal || inst.callee->pbody.only_link() == nullptr)
    {
        // `only_link()` is null for no link and for several: "no" is right for a predicate with none; a predicate with SEVERAL links (a user's: check.cpp `predicate_body_rules` refuses it; lowering's
        // `node_predicate_gate` raises an internal error for it before any getter is lowered) never gets an answer from here that lowering acts on
        return false;
    }
    return x.kind == Expr::Kind::Deref && x.a != nullptr && x.a->kind == Expr::Kind::MemberAddr &&
           x.a->index == inst.callee->pbody.only_link()->member && x.a->a != nullptr &&
           x.a->a->kind == Expr::Kind::Formal && x.a->a->index == inst.a->index;
}

bool is_single_instance_getter(const Function& g)
{
    return is_getter(g) && g.params.size() == 1U && g.requires_.size() == 1U && g.requires_[0U].expr != nullptr &&
           g.requires_[0U].expr->kind == Expr::Kind::Instance && g.requires_[0U].expr->a != nullptr &&
           g.requires_[0U].expr->a->kind == Expr::Kind::Formal && g.requires_[0U].expr->a->index == 0;
}

bool is_nested_application(const Expr& app, const Expr& inst)
{
    if (app.kind != Expr::Kind::Apply || app.callee == nullptr || !is_single_instance_getter(*app.callee) ||
        inst.kind != Expr::Kind::Instance || inst.callee == nullptr || inst.callee->pbody.only_link() == nullptr)
    {
        // false for no link and, upstream-refused as in `is_nested_link_read`, for several links (see there)
        return false;
    }
    const std::vector<InstanceSite> sites {contract_instances(*app.callee)};
    if (sites.size() != 1U || sites[0U].in_ensures || sites[0U].instance->a == nullptr ||
        sites[0U].instance->a->kind != Expr::Kind::Formal ||
        sites[0U].instance->callee != inst.callee->pbody.only_link()->callee)
    {
        return false;
    }
    const size_t j {static_cast<size_t>(sites[0U].instance->a->index)};
    return j < app.args.size() && app.args[j] != nullptr && is_nested_link_read(*app.args[j], inst);
}

namespace {

// Whether `e` holds the bound variable of the quantifier `id` anywhere.
bool names_bound(const Expr* e, int id)
{
    if (e == nullptr)
    {
        return false;
    }
    if (e->kind == Expr::Kind::Bound && e->bound_id == id)
    {
        return true;
    }
    for (const Expr* x : {e->a, e->b, e->c})
    {
        if (names_bound(x, id))
        {
            return true;
        }
    }
    for (const Expr* x : e->args)
    {
        if (names_bound(x, id))
        {
            return true;
        }
    }
    return false;
}

} // namespace

bool bound_index_form(const Expr* index, int bound_id, long long* c)
{
    const auto is_bound = [&](const Expr* x)
    {
        return x != nullptr && x->kind == Expr::Kind::Bound && x->bound_id == bound_id;
    };
    if (is_bound(index))
    {
        *c = 0;
        return true;
    }
    if (index != nullptr && index->kind == Expr::Kind::Binary &&
        (index->bop == BinaryOp::Add || index->bop == BinaryOp::Sub) && is_bound(index->a) && index->b != nullptr &&
        index->b->kind == Expr::Kind::Const && index->b->type.is_int() && dec::valid(index->b->value) &&
        index->b->value.size() < 17U)
    {
        const long long v {std::stoll(index->b->value)};
        *c = index->bop == BinaryOp::Add ? v : -v;
        return true;
    }
    return false;
}

BoundRead bound_read_at(const Expr& address, int bound_id)
{
    BoundRead r;
    const bool indexed {names_bound(&address, bound_id)};
    std::vector<int> path;
    const Expr* const base {member_root(&address, &path)};
    const Expr* const elem {base != nullptr && base->kind == Expr::Kind::ElemAddr ? base : nullptr};
    const Expr* const arg {elem != nullptr ? elem->a : base};
    const bool through_arg {arg != nullptr && arg->kind == Expr::Kind::ForallArg && arg->bound_id == bound_id};
    // positive identification: an element or the pointer of an argument, then member steps.  An address that names the bound variable is a class read only where the
    // index of that one element does, and behind member steps only where the value is a leaf
    const Type* const value {address.type.is_ptr() ? address.type.pointee : nullptr};
    const bool leaf {value != nullptr && (value->is_bool() || value->is_int() || value->is_ptr())};
    if (!through_arg || (indexed && (elem == nullptr || !names_bound(elem->b, bound_id) || (!path.empty() && !leaf))))
    {
        r.kind = indexed ? BoundRead::Kind::Unmatched : BoundRead::Kind::None;
        return r;
    }
    r.arg = arg;
    r.elem = elem;
    r.path = std::move(path);
    if (!indexed)
    {
        r.kind = BoundRead::Kind::Unindexed;
    }
    else if (elem->elem_form != ElemForm::Sub && bound_index_form(elem->b, bound_id, &r.c))
    {
        r.kind = BoundRead::Kind::Class;
    }
    else
    {
        r.kind = BoundRead::Kind::BadIndex;
    }
    return r;
}

BoundRead bound_read(const Expr& deref, int bound_id)
{
    if (deref.kind != Expr::Kind::Deref || deref.a == nullptr)
    {
        return {};
    }
    return bound_read_at(*deref.a, bound_id);
}

void collect_quantified_formals(const Expr* e, std::set<int>& out)
{
    if (e == nullptr)
    {
        return;
    }
    if (e->kind == Expr::Kind::Forall)
    {
        const std::function<void(const Expr*)> walk {[&](const Expr* x)
                                                     {
                                                         if (x == nullptr)
                                                         {
                                                             return;
                                                         }
                                                         if (x->kind == Expr::Kind::Formal)
                                                         {
                                                             out.insert(x->index);
                                                         }
                                                         for (const Expr* y : {x->a, x->b, x->c})
                                                         {
                                                             walk(y);
                                                         }
                                                         for (const Expr* y : x->args)
                                                         {
                                                             walk(y);
                                                         }
                                                     }};
        for (const Expr* x : e->args)
        {
            walk(x);
        }
        return;
    }
    for (const Expr* x : {e->a, e->b, e->c})
    {
        collect_quantified_formals(x, out);
    }
    for (const Expr* x : e->args)
    {
        collect_quantified_formals(x, out);
    }
}

bool matrix_row_decay(const Expr* a)
{
    return a != nullptr && a->kind == Expr::Kind::ElemAddr && a->type.is_ptr() && a->elem_form == ElemForm::Subscript &&
           a->b != nullptr && a->b->kind == Expr::Kind::Const && a->b->value == "0" &&
           row_base(a->a).kind != RowBase::Kind::None;
}

QuantifiedCalleeOffset quantified_callee_offset(const Function& g, const std::vector<const Expr*>& args)
{
    // the first quantifier anywhere in a `requires` or an `ensures` of `g` (a presence test: no clause is classified)
    const std::function<const Expr*(const Expr*)> find_quantifier {
        [&](const Expr* x) -> const Expr*
        {
            if (x == nullptr)
            {
                return nullptr;
            }
            if (x->kind == Expr::Kind::Forall)
            {
                return x;
            }
            for (const Expr* y : {x->a, x->b, x->c})
            {
                if (const Expr* const r {find_quantifier(y)}; r != nullptr)
                {
                    return r;
                }
            }
            for (const Expr* y : x->args)
            {
                if (const Expr* const r {find_quantifier(y)}; r != nullptr)
                {
                    return r;
                }
            }
            return nullptr;
        }};
    QuantifiedCalleeOffset out;
    for (const Clause& c : g.requires_)
    {
        out.clause = out.clause != nullptr ? out.clause : find_quantifier(c.expr);
    }
    for (const Clause& c : g.ensures_)
    {
        out.clause = out.clause != nullptr ? out.clause : find_quantifier(c.expr);
    }
    if (out.clause == nullptr)
    {
        return {};
    }
    // the parameters `g`'s contract NAMES: the base of a `requires` atom (a formal), and a pointer formal among the trailing arguments of a quantified clause of a `requires`.  This is the set
    // `apply` in check.cpp calls `named`
    std::set<int> named;
    for (const AtomSite& s : contract_atoms(g))
    {
        if (!s.in_ensures && s.atom->a != nullptr && s.atom->a->kind == Expr::Kind::Formal)
        {
            named.insert(s.atom->a->index);
        }
    }
    std::set<int> quantified;
    for (const Clause& c : g.requires_)
    {
        collect_quantified_formals(c.expr, quantified);
    }
    for (int k : quantified)
    {
        if (k >= 0 && static_cast<size_t>(k) < args.size() && args[static_cast<size_t>(k)] != nullptr &&
            static_cast<size_t>(k) < g.params.size() && g.params[static_cast<size_t>(k)].type.is_ptr())
        {
            named.insert(k);
        }
    }
    for (size_t k {0U}; k < args.size(); ++k)
    {
        const Expr* const a {args[k]};
        if (a == nullptr || a->kind != Expr::Kind::ElemAddr || !a->type.is_ptr())
        {
            continue;
        }
        // (i) an element address for a parameter the contract names; (ii) any other, but the decay of a matrix row, which the tree before this milestone accepted for a parameter nothing reads (this also refuses an array or an element address under a written pointer cast, which that tree accepted too: record 0065 item 10, option (3); M8)
        if (named.count(static_cast<int>(k)) != 0U || !matrix_row_decay(a))
        {
            out.arg = a;
            return out;
        }
    }
    out.clause = nullptr;
    return out;
}

std::vector<AtomSite> loop_atoms(const Stmt& s)
{
    std::vector<AtomSite> out;
    if (s.kind != Stmt::Kind::While || s.form == LoopForm::DoOnce)
    {
        return out;
    }
    for (size_t k {0U}; k < s.invariants.size(); ++k)
    {
        AtomCollector(out, false, static_cast<int>(k)).walk(s.invariants[k].expr);
    }
    return out;
}

std::vector<AtomSite> loop_block_atoms(const Stmt& s)
{
    std::vector<AtomSite> out;
    for (AtomSite& a : loop_atoms(s))
    {
        if (a.atom->atom == AtomKind::OwnsBlock)
        {
            out.push_back(std::move(a));
        }
    }
    return out;
}

GuardShape atom_guard_shape(const AtomSite& s, int q)
{
    if (s.guards.empty())
    {
        return GuardShape::None;
    }
    if (s.guards.size() != 1U || s.guards[0U].holds)
    {
        return GuardShape::Other;
    }
    const Expr* c {s.guards[0U].cond};
    // The condition is `q == NULL` as the encoder builds it in either language: C wraps the comparison's value in `bool_to_int`/`to_bool`.
    while (c != nullptr && (c->kind == Expr::Kind::ToBool || c->kind == Expr::Kind::BoolToInt))
    {
        c = c->a;
    }
    if (c == nullptr || c->kind != Expr::Kind::Binary || c->bop != BinaryOp::Eq)
    {
        return GuardShape::Other;
    }
    const Expr* l {c->a};
    const Expr* r {c->b};
    if (l != nullptr && l->kind == Expr::Kind::Null)
    {
        std::swap(l, r);
    }
    return l != nullptr && r != nullptr && l->kind == Expr::Kind::Formal && l->index == q && r->kind == Expr::Kind::Null
               ? GuardShape::NullCheck
               : GuardShape::Other;
}

int requires_atom_count(const Function& f)
{
    int n {0};
    for (const AtomSite& s : contract_atoms(f))
    {
        if (!s.in_ensures)
        {
            ++n;
        }
    }
    return n;
}

bool static_brings_block(const Global& s)
{
    if (s.owning)
    {
        return true;
    }
    if (!s.type.is_struct() || s.type.struct_type == nullptr)
    {
        return false;
    }
    const std::vector<StructLeaf> leaves {struct_object_leaves(*s.type.struct_type)};
    return std::any_of(leaves.begin(), leaves.end(),
                       [](const StructLeaf& l)
                       {
                           return !l.array && l.owning;
                       });
}

const Type& atom_pointee(const Expr& atom)
{
    const Type& t {*atom.a->type.pointee};
    // decision 0064 item 13: a row parameter's atom has the ROW as its element, whatever the row's own element is
    if (t.is_array() && atom.a->kind == Expr::Kind::Formal)
    {
        return t;
    }
    return t.is_array() && t.element != nullptr ? *t.element : t;
}

bool cover_leaf(const StructLeaf& l, const Type& pointee)
{
    return !l.array && l.type == pointee;
}

Cover implicit_cover(const AtomSite& out, const AtomSite& imp)
{
    // a place reached through a step is never covered
    if (!out.via.empty() || !imp.via.empty())
    {
        return Cover::None;
    }
    const AtomKind kk {out.atom->atom};
    const AtomKind jk {imp.atom->atom};
    if (kk == AtomKind::Live)
    {
        return Cover::Live;
    }
    if (!(jk == AtomKind::Owns || (jk == AtomKind::Reads && kk == AtomKind::Reads)))
    {
        return Cover::None;
    }
    const Type& j {atom_pointee(*imp.atom)};
    const Type& k {atom_pointee(*out.atom)};
    if (j == k)
    {
        return Cover::Same;
    }
    if (!j.is_struct() || j.struct_type == nullptr || k.is_struct() || !imp.path.empty())
    {
        return Cover::None;
    }
    const std::vector<StructLeaf> leaves {struct_object_leaves(*j.struct_type)};
    return std::any_of(leaves.begin(), leaves.end(),
                       [&](const StructLeaf& l)
                       {
                           return cover_leaf(l, k);
                       })
               ? Cover::Leaf
               : Cover::None;
}

const Global* static_of_implicit(const Expr& atom)
{
    if (atom.kind != Expr::Kind::Atom || !atom.implicit_atom || atom.a == nullptr ||
        atom.a->kind != Expr::Kind::GlobalAddr || atom.a->global == nullptr || atom.a->global->owner == nullptr)
    {
        return nullptr;
    }
    return atom.a->global;
}

namespace {

// The output atoms of `f` with their places: the `ensures` atoms without a `requires` atom to return (their ghost amounts are numbered from the number of `requires` atoms)
std::vector<AtomSite> output_sites(const Function& f)
{
    std::vector<AtomSite> out;
    const int n {requires_atom_count(f)};
    for (AtomSite& s : contract_atoms(f))
    {
        if (s.in_ensures && s.atom->amount >= n)
        {
            out.push_back(std::move(s));
        }
    }
    return out;
}

// The implicit `ensures` atoms of the `static` local `s` on `f`
std::vector<AtomSite> implicit_sites(const Function& f, const Global& s)
{
    std::vector<AtomSite> out;
    const int n {requires_atom_count(f)};
    for (AtomSite& a : contract_atoms(f))
    {
        if (a.in_ensures && a.atom->amount < n && static_of_implicit(*a.atom) == &s)
        {
            out.push_back(std::move(a));
        }
    }
    return out;
}

// (C)'s as-one type test (record 0076 items 8 and 19: it only words the message, nothing is accepted by it): the types a function of another unit can hand a pointer to one
// out as a pointer to the other without a cast.  That is `==`, two integer types of one width, enumerations included (gcc takes `int *` for `unsigned *` with no diagnostic by default, and an
// `enum *` for its compatible type; `bool` stays apart), two function types of such result types (question 743), and two structures that C calls
// compatible across files (C 6.2.7p1, question 736), each at any pointer depth and as elements; and two arrays of such elements whatever their counts, since a flexible array member of the other file is
// compatible with an array of any count (C 6.7.6.2p6), so one structure there matches two here that differ only in that count.  A C++ unit is read the same way, whatever the linkage: the other side of an `extern "C"`
// declaration may be a C file, which sees one type.  Nowhere else: `==`, `cov_of`, "handed out", (A) and (B) keep exact types.
// The pairs of structures whose members are being compared, or were: every step below is a conjunction, so a pair met again (a cycle through a pointer) counts as one.
using StructPairs = std::vector<std::pair<const StructType*, const StructType*>>;

bool same_for_output(const Type& a, const Type& b, StructPairs& met);

// Both without a tag or both with the same unqualified one (two namespaces' `struct P` are one here), and members that correspond: the same number, in order, each pair with one name and types
// that the test reads as one (VIR has no bit-field, so no width to compare)
bool same_struct_for_output(const StructType& a, const StructType& b, StructPairs& met)
{
    if (a.untagged != b.untagged || (!a.untagged && a.tag != b.tag) || a.members.size() != b.members.size())
    {
        return false;
    }
    const std::pair<const StructType*, const StructType*> pair {&a, &b};
    if (std::find(met.begin(), met.end(), pair) != met.end())
    {
        return true;
    }
    met.push_back(pair);
    return std::equal(a.members.begin(), a.members.end(), b.members.begin(),
                      [&](const StructMember& m, const StructMember& n)
                      {
                          return m.name == n.name && same_for_output(m.type, n.type, met);
                      });
}

bool same_for_output(const Type& a, const Type& b, StructPairs& met)
{
    if (a == b)
    {
        return true;
    }
    if (a.kind != b.kind)
    {
        return false;
    }
    if (a.is_ptr())
    {
        return a.pointee != nullptr && b.pointee != nullptr && same_for_output(*a.pointee, *b.pointee, met);
    }
    if (a.is_array())
    {
        return a.element != nullptr && b.element != nullptr && same_for_output(*a.element, *b.element, met);
    }
    if (a.is_struct())
    {
        return a.struct_type != nullptr && b.struct_type != nullptr &&
               same_struct_for_output(*a.struct_type, *b.struct_type, met);
    }
    if (!a.is_int())
    {
        return false;
    }
    if (a.int_type->is_fn || b.int_type->is_fn)
    {
        // Question 743: two function types are one where their result types are one by this test, whatever their parameter lists (each prototyped type is compatible with the
        // `T (*)()` of a C17 file, and gcc returns one as the other without a word).  A function pointer and an integer stay apart.
        return a.int_type->is_fn && b.int_type->is_fn && a.int_type->fn != nullptr && b.int_type->fn != nullptr &&
               same_for_output(a.int_type->fn->ret, b.int_type->fn->ret, met);
    }
    return a.int_type->bits == b.int_type->bits;
}

bool same_for_output(const Type& a, const Type& b)
{
    StructPairs met;
    return same_for_output(a, b, met);
}

// Whether `test` holds of `type` or of a sub-object of it, at any depth
template <typename Test>
bool any_sub_object(const Type& type, const Test& test)
{
    if (test(type))
    {
        return true;
    }
    if (type.is_array())
    {
        return type.element != nullptr && any_sub_object(*type.element, test);
    }
    if (!type.is_struct() || type.struct_type == nullptr)
    {
        return false;
    }
    return std::any_of(type.struct_type->members.begin(), type.struct_type->members.end(),
                       [&](const StructMember& m)
                       {
                           return any_sub_object(m.type, test);
                       });
}

// Whether a pointer to `t` may be a pointer to `type` or to a sub-object of it
bool has_sub_object(const Type& type, const Type& t)
{
    return any_sub_object(type,
                          [&](const Type& s)
                          {
                              return same_for_output(s, t);
                          });
}

// A scalar: `bool`, an integer (an enumeration or a function pointer included) or a pointer
bool is_scalar(const Type& t)
{
    return t.kind == Type::Kind::Bool || t.kind == Type::Kind::Int || t.kind == Type::Kind::Ptr;
}

// Question 823: the types whose local has ONE address that a pointer to the local's own type may hold: a scalar, or a structure with exactly one leaf, nested or not, that is a scalar
// and lies in no array
bool has_one_address(const Type& t)
{
    if (is_scalar(t))
    {
        return true;
    }
    if (!t.is_struct() || t.struct_type == nullptr)
    {
        return false;
    }
    const std::vector<StructLeaf> leaves {struct_object_leaves(*t.struct_type)};
    return leaves.size() == 1U && !leaves.front().array && is_scalar(leaves.front().type);
}

// Question 827: whether the place of the atom `atom` is the result itself: an `owns`, `reads` or `live` atom whose pointer operand is the `Result` node (the root is the result, under no member
// step and no load) and whose pointee is no array.  The cover compares places, so it can only compare the result with the local: the place of a member of the result is never equal to that of
// a member of the local, whatever address the other file returns, and an array pointee is read as its element's type (`atom_pointee`).
bool on_the_result_itself(const Expr& atom)
{
    const AtomKind kind {atom.atom};
    return (kind == AtomKind::Owns || kind == AtomKind::Reads || kind == AtomKind::Live) && atom.a != nullptr &&
           atom.a->kind == Expr::Kind::Result && atom.a->type.pointee != nullptr && !atom.a->type.pointee->is_array();
}

// Whether the implicit atoms `imps` of the `static` local `s` list the output atom `k` exactly (record 0076 item 19): the atom's place is the result itself (`on_the_result_itself`, question
// 827), and its pointee type is exactly the type of `s` where `s` has one address (`has_one_address`, question 823) or exactly the type of EVERY scalar leaf of `s`, nested ones included,
// none of them in an array (question 821).  Positive identification: every other atom is not listed.
bool output_listed(const AtomSite& k, const std::vector<AtomSite>& imps, const Global& s)
{
    if (!on_the_result_itself(*k.atom))
    {
        return false;
    }
    const Type& t {atom_pointee(*k.atom)};
    return std::any_of(imps.begin(), imps.end(),
                       [&](const AtomSite& j)
                       {
                           switch (implicit_cover(k, j))
                           {
                               case Cover::Same:
                               case Cover::Live:
                                   // The whole local (a member has a block and a liveness cell of its own), listed only where it has one address: otherwise a `void *` of the other file
                                   // brings back under its own type the address of a later member, which `res == &s` does not list (question 823)
                                   return s.type == t && has_one_address(s.type);
                               case Cover::Leaf:
                               {
                                   // For the result itself (question 827), with one type the address of `s` and of each of its sub-objects is a leaf that the cover lists.  With a leaf of
                                   // another type, or in an array, a `void *` of the other file brings back under this output an address that the cover does not list: `s` itself, or that
                                   // leaf (question 821)
                                   if (!s.type.is_struct() || s.type.struct_type == nullptr)
                                   {
                                       return false;
                                   }
                                   const std::vector<StructLeaf> leaves {struct_object_leaves(*s.type.struct_type)};
                                   return std::all_of(leaves.begin(), leaves.end(),
                                                      [&](const StructLeaf& l)
                                                      {
                                                          return cover_leaf(l, t);
                                                      });
                               }
                               case Cover::None:
                                   break;
                           }
                           return false;
                       });
}

} // namespace

const Function* static_handed_out(const Program& p, const Global& s)
{
    for (const Function& f : p.functions())
    {
        // the dispatcher hands nothing out: an implementer's own body does
        if (f.body == nullptr || f.fn_dispatch != nullptr)
        {
            continue;
        }
        const std::vector<AtomSite> imps {implicit_sites(f, s)};
        if (imps.empty())
        {
            continue;
        }
        for (const AtomSite& k : output_sites(f))
        {
            if (std::any_of(imps.begin(), imps.end(),
                            [&](const AtomSite& j)
                            {
                                return implicit_cover(k, j) != Cover::None;
                            }))
            {
                return &f;
            }
        }
    }
    return nullptr;
}

bool static_can_hide_block(const Function& f, const Global& s)
{
    const std::vector<AtomSite> imps {implicit_sites(f, s)};
    const std::vector<AtomSite> blocks {contract_block_atoms(f)};
    for (const AtomSite& a : output_sites(f))
    {
        // the lowering's `closure_cover` closes over `owns` output atoms only
        if (a.atom->atom != AtomKind::Owns || std::none_of(imps.begin(), imps.end(),
                                                           [&](const AtomSite& j)
                                                           {
                                                               return implicit_cover(a, j) != Cover::None;
                                                           }))
        {
            continue;
        }
        // as the lowering's `closure_cover` matches a block site with the output atom: one root, a path through the atom's place that ends in a load
        const PlaceKey pa {atom_place(*a.atom)};
        for (const AtomSite& b : blocks)
        {
            const PlaceKey pb {atom_place(*b.atom)};
            if (b.in_ensures && pa.root != kNoPlaceKey && pb.root == pa.root && !pb.via.empty() &&
                pb.via.back() == kLoadStep && pb.via.size() > pa.path.size() &&
                std::equal(pa.path.begin(), pa.path.end(), pb.via.begin()))
            {
                return true;
            }
        }
    }
    return false;
}

const Expr* static_unclear_output(const Function& f, const Global& s)
{
    const std::vector<AtomSite> imps {implicit_sites(f, s)};
    if (imps.empty())
    {
        return nullptr;
    }
    for (const AtomSite& k : output_sites(f))
    {
        if (!output_listed(k, imps, s))
        {
            return k.atom;
        }
    }
    return nullptr;
}

bool static_output_type_differs(const Expr& atom, const Global& s)
{
    return atom.a != nullptr && atom.a->type.pointee != nullptr && !has_sub_object(s.type, atom_pointee(atom));
}

bool static_output_address_unlisted(const Function& f, const Global& s)
{
    const std::vector<AtomSite> imps {implicit_sites(f, s)};
    if (imps.empty())
    {
        return false;
    }
    // the atom `static_unclear_output` returns
    for (const AtomSite& k : output_sites(f))
    {
        if (output_listed(k, imps, s))
        {
            continue;
        }
        // the wording speaks of an address that the result could be: a member of the result, a load or an array pointee gets one of the other two (question 827)
        if (!on_the_result_itself(*k.atom))
        {
            return false;
        }
        const Type& t {atom_pointee(*k.atom)};
        // a type the cover lists: the local's own, or a scalar leaf's
        return std::any_of(imps.begin(), imps.end(),
                           [&](const AtomSite& j)
                           {
                               const Cover how {implicit_cover(k, j)};
                               return how == Cover::Leaf || (how != Cover::None && s.type == t);
                           });
    }
    return false;
}

StaticRefusal static_refused_on(const Function& f, const Global& s)
{
    if (static_brings_block(s))
    {
        return StaticRefusal::Block;
    }
    if (static_can_hide_block(f, s))
    {
        return StaticRefusal::HidesBlock;
    }
    if (static_unclear_output(f, s) != nullptr)
    {
        return StaticRefusal::Unclear;
    }
    return static_unplaced_block(f) != nullptr ? StaticRefusal::ResultBlock : StaticRefusal::None;
}

const Expr* static_unplaced_block(const Function& f)
{
    for (const AtomSite& b : contract_block_atoms(f))
    {
        if (!b.in_ensures)
        {
            continue;
        }
        // Record 0076 item 19 (question 824): the harmless roots, named: a parameter, or a global (a `static` local's block on a method is the encoder's, and rule (A)
        // or `static_leak_refused_on` refuses that local where its address can be elsewhere)
        const int root {atom_place(*b.atom).root};
        if ((root >= 0 && root < kGlobalSiteBase) || is_global_site_key(root))
        {
            continue;
        }
        return b.atom;
    }
    return nullptr;
}

namespace {

// Record 0076 item 19 (question 828): one walk over the bodies of the program for every `static` local at once.  A SOURCE is what may hold such an address: the local
// itself (its `GlobalAddr`), a pointer variable or the result of a function (`keeps_result`).  `walk` returns the source whose address the value of an expression may be, and gives each consumer on the way to
// `leave` (the address is out) or to `flow` (a variable keeps it).  Every node that is not named lets every address among its operands out.  Annotations and ghost code
// are erased and are not walked.
class AddressFlow
{
public:
    std::map<const Global*, AddressLeak> run(const Program& p)
    {
        for (const Function& f : p.functions())
        {
            // the dispatcher only passes its arguments on, and it is no function with a body (`keeper`); a lemma is erased
            if (f.body != nullptr && f.fn_dispatch == nullptr && !f.lemma)
            {
                in_ = &f;
                stmt(f.body);
            }
        }
        // the initial value of a global is a store in memory (unreachable today: record 0041 item 2)
        for (const Global& g : p.globals())
        {
            in_ = g.owner;
            initial(g.target, g.init, g.loc);
            initial_leaves(g.leaves, g.loc);
            initial_leaves(g.elems, g.loc);
        }
        // the least fixpoint: a variable lets the address out if some use of it does, or if a variable that takes its value does
        for (size_t i {0U}; i < out_.size(); ++i)
        {
            const AddressLeak leak {leaks_.at(out_[i])};
            const auto from {into_.find(out_[i])};
            if (from == into_.end())
            {
                continue;
            }
            for (const Source s : from->second)
            {
                if (leaks_.emplace(s, leak).second)
                {
                    out_.push_back(s);
                }
            }
        }
        std::map<const Global*, AddressLeak> result;
        for (const Global& g : p.globals())
        {
            if (const auto it {leaks_.find(&g)}; g.owner != nullptr && !g.read_only && it != leaks_.end())
            {
                result.emplace(&g, it->second);
            }
        }
        return result;
    }

private:
    using Source = const void*;

    void leave(Source s, const SrcLoc& at)
    {
        if (s != nullptr && leaks_.emplace(s, AddressLeak {in_, at}).second)
        {
            out_.push_back(s);
        }
    }

    // The third point of the list (question 831): the variable that keeps an address it is given, or null.  Without that point this returns null.
    static const Var* keeper(const Var* v)
    {
        return v != nullptr && v->type.is_ptr() && !v->address_taken && !v->ghost ? v : nullptr;
    }

    // The fourth point of the list: whether the result of `f`, a function that only bodies of this program call, is one more variable, which keeps an address that `f`
    // returns.  Without that point this returns false.
    static bool keeps_result(const Function* f)
    {
        return f != nullptr && f->all_calls_here && f->definition_runs && f->body != nullptr &&
               f->fn_dispatch == nullptr && f->ret.is_ptr();
    }

    void flow(Source s, const Var* v, const SrcLoc& at)
    {
        if (s == nullptr)
        {
            return;
        }
        if (const Var* k {keeper(v)})
        {
            into_[k].push_back(s);
            return;
        }
        leave(s, at);
    }

    void out(const Expr* e)
    {
        if (e != nullptr)
        {
            leave(walk(e), e->loc);
        }
    }

    static bool comparison(const Expr& e)
    {
        return (e.bop == BinaryOp::Eq || e.bop == BinaryOp::Ne || e.bop == BinaryOp::Lt || e.bop == BinaryOp::Le ||
                e.bop == BinaryOp::Gt || e.bop == BinaryOp::Ge) &&
               e.a != nullptr && e.a->type.is_ptr();
    }

    // A result that cannot be an address: none, a `bool` or an integer that is no function pointer
    static bool no_pointer(const Type& t)
    {
        return t.is_void() || t.is_bool() || (t.is_int() && t.int_type != nullptr && !t.int_type->is_fn);
    }

    // `whole`: the call is a whole expression statement, so its result is not used
    void call(const Expr& e, bool whole)
    {
        const Function* f {e.callee};
        for (size_t i {0U}; i < e.args.size(); ++i)
        {
            const Source s {walk(e.args[i])};
            if (s == nullptr)
            {
                continue;
            }
            // item 8: a routine of the library keeps nothing, and it can hand back only what it was given, in its result
            if (f != nullptr && f->vlibc_routine && (whole || no_pointer(f->ret)))
            {
                continue;
            }
            if (f != nullptr && f->pure && f->definition_runs && !f->ret.is_void() && no_pointer(f->ret))
            {
                continue;
            }
            if (f != nullptr && f->body != nullptr && f->definition_runs && f->fn_dispatch == nullptr &&
                i < f->params.size())
            {
                flow(s, f->param_var(static_cast<int>(i)), e.args[i]->loc);
                continue;
            }
            leave(s, e.args[i]->loc);
        }
    }

    // `whole`: `e` is a whole expression statement
    Source walk(const Expr* e, bool whole = false)
    {
        if (e == nullptr)
        {
            return nullptr;
        }
        switch (e->kind)
        {
            case Expr::Kind::GlobalAddr:
                return e->global != nullptr && e->global->owner != nullptr ? e->global : nullptr;
            case Expr::Kind::Local:
                return e->var != nullptr && e->var->type.is_ptr() ? e->var : nullptr;
            case Expr::Kind::AddrOf:
                // a variable whose address is taken keeps nothing
                leave(e->var, e->loc);
                return nullptr;
            case Expr::Kind::MemberAddr:
            case Expr::Kind::ReportAt:
                return walk(e->a, whole);
            case Expr::Kind::ElemAddr:
            {
                const Source base {walk(e->a)};
                out(e->b);
                return base;
            }
            case Expr::Kind::Deref:
            // a pointer as a condition is compared with null (decision 0032 item 7)
            case Expr::Kind::ToBool:
                // the operand of a read, or of a comparison, is used in place
                walk(e->a);
                return nullptr;
            case Expr::Kind::Atom:
                walk(e->a);
                out(e->b);
                out(e->c);
                return nullptr;
            case Expr::Kind::PtrDiff:
                // the difference of two pointers is an integer: both operands are used in place
                walk(e->a);
                walk(e->b);
                return nullptr;
            case Expr::Kind::Binary:
                if (comparison(*e))
                {
                    walk(e->a);
                    walk(e->b);
                }
                else
                {
                    out(e->a);
                    out(e->b);
                }
                return nullptr;
            case Expr::Kind::Comma:
                // the left value is discarded; the right one is the value
                walk(e->a);
                return walk(e->b);
            case Expr::Kind::AssignE:
            {
                // `v = a` keeps `a`, and its value is the address again: the new one, or `b`, the old one (`v++`)
                const Source value {walk(e->a)};
                flow(value, e->var, e->loc);
                if (e->yields_old)
                {
                    return walk(e->b);
                }
                out(e->b);
                return value;
            }
            case Expr::Kind::StoreE:
                // the target of a write is in place; the stored value is in memory
                walk(e->c);
                out(e->a);
                out(e->b);
                return nullptr;
            case Expr::Kind::Call:
            case Expr::Kind::Apply:
                call(*e, whole);
                // the value of the call is what `f` returned, and its own consumer is asked
                return keeps_result(e->callee) ? e->callee : nullptr;
            default:
                out(e->a);
                out(e->b);
                out(e->c);
                for (const Expr* x : e->args)
                {
                    out(x);
                }
                return nullptr;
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
                    flow(walk(s->expr), s->var, s->expr->loc);
                }
                break;
            case Stmt::Kind::Store:
                walk(s->addr);
                out(s->expr);
                break;
            case Stmt::Kind::ArrayZero:
                walk(s->addr);
                break;
            case Stmt::Kind::ArrayCopy:
                walk(s->addr);
                walk(s->expr);
                break;
            case Stmt::Kind::ExprStmt:
                // a discarded value goes nowhere
                walk(s->expr, true);
                break;
            case Stmt::Kind::Check:
                // C's `assert` is code unless `NDEBUG` is defined; a `check` is erased
                if (s->from_assert)
                {
                    out(s->expr);
                }
                break;
            case Stmt::Kind::If:
            case Stmt::Kind::While:
            case Stmt::Kind::Switch:
            case Stmt::Kind::Case:
                out(s->expr);
                break;
            case Stmt::Kind::Return:
                if (keeps_result(in_))
                {
                    if (const Source value {walk(s->expr)}; value != nullptr)
                    {
                        into_[in_].push_back(value);
                    }
                }
                else
                {
                    out(s->expr);
                }
                break;
            case Stmt::Kind::Block:
            case Stmt::Kind::Break:
            case Stmt::Kind::Continue:
            case Stmt::Kind::Goto:
            case Stmt::Kind::Label:
            case Stmt::Kind::Fold:
            case Stmt::Kind::Unfold:
            case Stmt::Kind::GhostDecl:
            case Stmt::Kind::GhostAssign:
            case Stmt::Kind::GhostCall:
            case Stmt::Kind::GiveBack:
                break;
        }
        stmt(s->then_body);
        stmt(s->else_body);
        stmt(s->body);
        stmt(s->step);
        for (const Stmt* x : s->stmts)
        {
            stmt(x);
        }
    }

    void initial(const Global* target, const Expr* init, const SrcLoc& at)
    {
        if (target != nullptr && target->owner != nullptr)
        {
            leave(target, at);
        }
        out(init);
    }

    void initial_leaves(const std::vector<GlobalLeaf>& leaves, const SrcLoc& at)
    {
        for (const GlobalLeaf& l : leaves)
        {
            initial(l.target, l.init, at);
            initial_leaves(l.elems, at);
            initial_leaves(l.leaves, at);
        }
    }

    const Function* in_ {nullptr};
    std::map<Source, AddressLeak> leaks_;        // the sources whose address is out
    std::vector<Source> out_;                    // the same, in the order found: the reports are the same every run
    std::map<Source, std::vector<Source>> into_; // for a variable, the sources that flow into it
};

} // namespace

std::map<const Global*, AddressLeak> static_address_leaks(const Program& p)
{
    return AddressFlow {}.run(p);
}

StaticRefusal static_leak_refused_on(const Function& f, const Global& s, bool carries, bool handed_out, bool called,
                                     const Expr** atom)
{
    *atom = nullptr;
    // only a method without a body hands back something that no body proves; where `s` is handed out and `f` carries its atom, the cover is there
    if (f.body != nullptr || f.pure || f.predicate || f.lemma || f.vlibc_routine || (handed_out && carries))
    {
        return StaticRefusal::None;
    }
    if (carries && static_brings_block(s))
    {
        return StaticRefusal::Block;
    }
    // case (2): a method that no body calls gives this program nothing
    if (!called)
    {
        return StaticRefusal::None;
    }
    if (const std::vector<AtomSite> outputs {output_sites(f)}; !outputs.empty())
    {
        *atom = outputs.front().atom;
        return StaticRefusal::Output;
    }
    *atom = static_unplaced_block(f);
    return *atom != nullptr ? StaticRefusal::ResultBlock : StaticRefusal::None;
}

// The functions a statement or expression calls (every Call node, dead code included: Silicon's call graph has an edge for every
// MethodCall of a body, silver's MethodCheck.scala).  `skip_nested`: the self-test hook that forgets the calls inside an `if`, a loop
// or a block (an under-approximation, which the check against the emitted methods must catch).
void calls_in_expr(const Expr* e, std::vector<const Function*>& out)
{
    if (e == nullptr)
    {
        return;
    }
    if (e->kind == Expr::Kind::Call && e->callee != nullptr)
    {
        out.push_back(e->callee);
    }
    for (const Expr* x : {e->a, e->b, e->c})
    {
        calls_in_expr(x, out);
    }
    for (const Expr* x : e->args)
    {
        calls_in_expr(x, out);
    }
}

void calls_in_stmt(const Stmt* s, std::vector<const Function*>& out, bool skip_nested, bool top)
{
    if (s == nullptr)
    {
        return;
    }
    calls_in_expr(s->expr, out);
    calls_in_expr(s->addr, out); // a Store's address (decision 0032)
    for (const Clause& c : s->invariants)
    {
        calls_in_expr(c.expr, out);
    }
    for (const Clause& c : s->measure)
    {
        calls_in_expr(c.expr, out);
    }
    for (const Expr* c : keeps_conditions(*s))
    {
        calls_in_expr(c, out);
    }
    if (skip_nested && !top)
    {
        return;
    }
    calls_in_stmt(s->then_body, out, skip_nested, false);
    calls_in_stmt(s->else_body, out, skip_nested, false);
    calls_in_stmt(s->body, out, skip_nested, false);
    calls_in_stmt(s->step, out, skip_nested, false);
    for (const Stmt* c : s->stmts)
    {
        calls_in_stmt(c, out, skip_nested, false);
    }
}

std::set<const Function*> called_functions(const Program& p)
{
    std::vector<const Function*> callees;
    for (const Function& f : p.functions())
    {
        calls_in_stmt(f.body, callees, false, true);
    }
    return {callees.begin(), callees.end()};
}

void literals_in_expr(const Expr* e, std::vector<int>& out)
{
    if (e == nullptr)
    {
        return;
    }
    if (e->kind == Expr::Kind::LiteralAddr && e->literal != nullptr)
    {
        out.push_back(e->literal->id);
    }
    for (const Expr* x : {e->a, e->b, e->c})
    {
        literals_in_expr(x, out);
    }
    for (const Expr* x : e->args)
    {
        literals_in_expr(x, out);
    }
    for (const StrArg& sa : e->str_args)
    {
        literals_in_expr(sa.root, out);
    }
}

void literals_in_stmt(const Stmt* s, std::vector<int>& out)
{
    if (s == nullptr)
    {
        return;
    }
    literals_in_expr(s->expr, out);
    literals_in_expr(s->addr, out);
    for (const Clause& c : s->invariants)
    {
        literals_in_expr(c.expr, out);
    }
    for (const Clause& c : s->measure)
    {
        literals_in_expr(c.expr, out);
    }
    for (const Expr* c : keeps_conditions(*s))
    {
        literals_in_expr(c, out);
    }
    literals_in_stmt(s->then_body, out);
    literals_in_stmt(s->else_body, out);
    literals_in_stmt(s->body, out);
    literals_in_stmt(s->step, out);
    for (const Stmt* c : s->stmts)
    {
        literals_in_stmt(c, out);
    }
}

void read_only_in_expr(const Expr* e, std::vector<int>& out, bool through_pointers)
{
    if (e == nullptr)
    {
        return;
    }
    if (e->kind == Expr::Kind::GlobalAddr && e->global != nullptr && e->global->read_only)
    {
        out.push_back(e->global->id);
    }
    else if (through_pointers && e->kind == Expr::Kind::GlobalAddr && e->global != nullptr &&
             e->global->init_kind == GlobalInit::Addr && e->global->target != nullptr && e->global->target->read_only)
    {
        // record 0078 item 11 (b): a function that names the pointer holds the block's group, whatever the pointer holds by then
        out.push_back(e->global->target->id);
    }
    for (const Expr* x : {e->a, e->b, e->c})
    {
        read_only_in_expr(x, out, through_pointers);
    }
    for (const Expr* x : e->args)
    {
        read_only_in_expr(x, out, through_pointers);
    }
    for (const StrArg& sa : e->str_args)
    {
        read_only_in_expr(sa.root, out, through_pointers);
    }
}

void read_only_in_stmt(const Stmt* s, std::vector<int>& out, bool through_pointers)
{
    if (s == nullptr)
    {
        return;
    }
    read_only_in_expr(s->expr, out, through_pointers);
    read_only_in_expr(s->addr, out, through_pointers);
    for (const Clause& c : s->invariants)
    {
        read_only_in_expr(c.expr, out, through_pointers);
    }
    for (const Clause& c : s->measure)
    {
        read_only_in_expr(c.expr, out, through_pointers);
    }
    for (const Expr* c : keeps_conditions(*s))
    {
        read_only_in_expr(c, out, through_pointers);
    }
    read_only_in_stmt(s->then_body, out, through_pointers);
    read_only_in_stmt(s->else_body, out, through_pointers);
    read_only_in_stmt(s->body, out, through_pointers);
    read_only_in_stmt(s->step, out, through_pointers);
    for (const Stmt* c : s->stmts)
    {
        read_only_in_stmt(c, out, through_pointers);
    }
}

namespace {

// The least fixed point shared by both kinds of held block: holders(f) = named(f) union holders(c) for every callee c (recursion and mutual recursion need nothing more).  `named` holds only the functions
// that can hold (a body, not `pure`, not a predicate, not a lemma); `calls` the callees of each of them.
void holder_closure(std::map<const Function*, std::set<int>>& named,
                    const std::map<const Function*, std::vector<const Function*>>& calls)
{
    for (bool changed {true}; changed;)
    {
        changed = false;
        for (auto& [f, set] : named)
        {
            for (const Function* c : calls.at(f))
            {
                const auto it {named.find(c)};
                if (it == named.end() || &it->second == &set)
                {
                    continue;
                }
                for (const int id : it->second)
                {
                    changed = set.insert(id).second || changed;
                }
            }
        }
    }
}

} // namespace

std::map<const Function*, Held> held_blocks(const Program& p)
{
    std::map<const Function*, std::set<int>> lits;
    std::map<const Function*, std::set<int>> globs;
    std::map<const Function*, std::vector<const Function*>> calls;
    for (const Function& f : p.functions())
    {
        // a function with no body, a `pure` function, a predicate and a lemma hold nothing (check_program refuses a literal or a read-only block in the last three)
        if (f.body == nullptr || f.pure || f.predicate || f.lemma)
        {
            continue;
        }
        std::vector<int> ids;
        literals_in_stmt(f.body, ids);
        lits[&f].insert(ids.begin(), ids.end());
        std::vector<int> gids;
        read_only_in_stmt(f.body, gids, true);
        for (const Clause& c : f.requires_)
        {
            read_only_in_expr(c.expr, gids, true);
        }
        for (const Clause& c : f.ensures_)
        {
            read_only_in_expr(c.expr, gids, true);
        }
        globs[&f].insert(gids.begin(), gids.end());
        std::vector<const Function*> callees;
        calls_in_stmt(f.body, callees, false, true);
        calls[&f] = std::move(callees);
    }
    if (p.entry() != nullptr && p.entry()->body != nullptr)
    {
        std::set<int>& all {lits[p.entry()]};
        for (const Literal& l : p.literals())
        {
            all.insert(l.id);
        }
        std::set<int>& allg {globs[p.entry()]};
        for (const Global& g : p.globals())
        {
            if (g.read_only)
            {
                allg.insert(g.id);
            }
        }
    }
    holder_closure(lits, calls);
    holder_closure(globs, calls);
    std::map<const Function*, Held> out;
    for (const auto& [f, set] : lits)
    {
        if (!set.empty())
        {
            out[f].literals = std::vector<int>(set.begin(), set.end());
        }
    }
    for (const auto& [f, set] : globs)
    {
        if (!set.empty())
        {
            out[f].globals = std::vector<int>(set.begin(), set.end());
        }
    }
    return out;
}

std::map<const Function*, std::vector<int>> literal_holders(const Program& p)
{
    std::map<const Function*, std::vector<int>> out;
    for (auto& [f, h] : held_blocks(p))
    {
        if (!h.literals.empty())
        {
            out[f] = std::move(h.literals);
        }
    }
    return out;
}

std::map<const Function*, std::vector<int>> read_only_holders(const Program& p)
{
    std::map<const Function*, std::vector<int>> out;
    for (auto& [f, h] : held_blocks(p))
    {
        if (!h.globals.empty())
        {
            out[f] = std::move(h.globals);
        }
    }
    return out;
}

// The strongly connected components of a graph (Tarjan): the component number of each vertex.
std::vector<int> strongly_connected(const std::vector<std::vector<int>>& adj)
{
    const size_t n {adj.size()};
    std::vector<int> number(n, -1);
    std::vector<int> low(n, 0);
    std::vector<int> comp(n, -1);
    std::vector<char> on_stack(n, 0);
    std::vector<int> stack;
    int counter {0};
    int ncomp {0};
    std::function<void(int)> visit = [&](int v)
    {
        number[static_cast<size_t>(v)] = low[static_cast<size_t>(v)] = counter++;
        stack.push_back(v);
        on_stack[static_cast<size_t>(v)] = 1;
        for (int w : adj[static_cast<size_t>(v)])
        {
            if (number[static_cast<size_t>(w)] < 0)
            {
                visit(w);
                low[static_cast<size_t>(v)] = std::min(low[static_cast<size_t>(v)], low[static_cast<size_t>(w)]);
            }
            else if (on_stack[static_cast<size_t>(w)] != 0)
            {
                low[static_cast<size_t>(v)] = std::min(low[static_cast<size_t>(v)], number[static_cast<size_t>(w)]);
            }
        }
        if (low[static_cast<size_t>(v)] == number[static_cast<size_t>(v)])
        {
            int w;
            do
            {
                w = stack.back();
                stack.pop_back();
                on_stack[static_cast<size_t>(w)] = 0;
                comp[static_cast<size_t>(w)] = ncomp;
            } while (w != v);
            ++ncomp;
        }
    };
    for (size_t v {0U}; v < n; ++v)
    {
        if (number[v] < 0)
        {
            visit(static_cast<int>(v));
        }
    }
    return comp;
}

std::map<const Function*, int> call_cycles(const Program& p)
{
    const std::deque<Function>& fns {p.functions()};
    std::map<const Function*, int> index;
    for (const Function& f : fns)
    {
        index[&f] = static_cast<int>(index.size());
    }
    std::vector<std::vector<int>> adj(fns.size());
    std::vector<char> self(fns.size(), 0);
    for (const Function& f : fns)
    {
        std::vector<const Function*> callees;
        calls_in_stmt(f.body, callees, false, true);
        for (const Function* c : callees)
        {
            const auto it {index.find(c)};
            if (it != index.end())
            {
                adj[static_cast<size_t>(index[&f])].push_back(it->second);
                if (it->second == index[&f])
                {
                    self[static_cast<size_t>(it->second)] = 1;
                }
            }
        }
    }
    const std::vector<int> comp {strongly_connected(adj)};
    std::map<int, int> size;
    for (int c : comp)
    {
        ++size[c];
    }
    std::map<const Function*, int> out;
    for (const Function& f : fns)
    {
        const size_t i {static_cast<size_t>(index[&f])};
        if (size[comp[i]] > 1 || self[i] != 0)
        {
            out[&f] = comp[i];
        }
    }
    return out;
}

// ---- kept walks (record 0077 item 1) ----------------------------------------------------------------------------------------

namespace {

// the structure a pointer type points to, else null
const StructType* pointed_struct(const Type& t)
{
    return t.is_ptr() && t.pointee != nullptr && t.pointee->is_struct() ? t.pointee->struct_type : nullptr;
}

// `v->m` over the node `node`, one link to the same node: the member index of `m`, -1 for anything else
int kept_link_step(const Expr* e, const Var* v, const StructType& node)
{
    LinkChain chain;
    if (e == nullptr || !link_chain(*e, chain) || chain.holder || chain.root != v || chain.members.size() != 1U)
    {
        return -1;
    }
    return pointed_struct(node.members[static_cast<size_t>(chain.members[0U])].type) == &node ? chain.members[0U] : -1;
}

// the structures an owning path of one or more edges leads to from `st`
std::set<const StructType*> owned_below(const StructType& st)
{
    std::set<const StructType*> seen;
    std::vector<const StructType*> todo {&st};
    while (!todo.empty())
    {
        const StructType* at {todo.back()};
        todo.pop_back();
        for (const StructMember& m : at->members)
        {
            const StructType* t {owning_edge(m)};
            if (t != nullptr && seen.insert(t).second)
            {
                todo.push_back(t);
            }
        }
    }
    return seen;
}

bool shares_a_cycle(const StructType& st)
{
    for (const StructType* t : owned_below(st))
    {
        if (t != &st && owned_below(*t).count(&st) != 0U)
        {
            return true;
        }
    }
    return false;
}

// Whether a statement of `s` or an expression in it writes the local `v`
bool writes_local(const Stmt* s, const Var* v)
{
    bool found {false};
    each_stmt(s,
              [&](const Stmt& x)
              {
                  if ((x.kind == Stmt::Kind::Assign || x.kind == Stmt::Kind::Decl) && x.var == v)
                  {
                      found = true;
                  }
              });
    each_stmt_expr(s,
                   [&](const Expr& e)
                   {
                       if (e.kind == Expr::Kind::AssignE && e.var == v)
                       {
                           found = true;
                       }
                   });
    return found;
}

// K2: `v->m` over the structure `node` with `m` the walked predicate's one link `link` (the member index); -1 for anything else.  A user's structure has no `owning` member, so `link_chain` (the owning graph) names
// no link of it
int kept_user_step(const Expr* e, const Var* v, const StructType& node, int link)
{
    if (e == nullptr || e->kind != Expr::Kind::Deref || e->a == nullptr || e->a->kind != Expr::Kind::MemberAddr ||
        e->a->index != link || e->a->a == nullptr || e->a->a->kind != Expr::Kind::Local || e->a->a->var != v ||
        pointed_struct(e->type) != &node)
    {
        return -1;
    }
    return link;
}

// the link an assignment's value passes: K1 (`link` < 0) a link of the node, K2 the predicate's one link
int kept_step(const Expr* e, const Var* v, const StructType& node, int link)
{
    return link < 0 ? kept_link_step(e, v, node) : kept_user_step(e, v, node, link);
}

// `v = x`: `x` an unmarked local that the body declares with the initializer `v->m` and that nothing in the loop writes again
int kept_via_local(const Stmt& loop, const Var* x, const Var* v, const StructType& node, int user_link)
{
    if (x == nullptr || x == v || x->owning || x->ref_to_uninit || x->address_taken || x->ghost)
    {
        return -1;
    }
    int link {-1};
    int definitions {0};
    for (const Stmt* part : {loop.body, loop.step})
    {
        each_stmt(part,
                  [&](const Stmt& d)
                  {
                      if ((d.kind == Stmt::Kind::Decl || d.kind == Stmt::Kind::Assign) && d.var == x)
                      {
                          ++definitions;
                          link = d.kind == Stmt::Kind::Decl && part == loop.body ? kept_step(d.expr, v, node, user_link)
                                                                                 : -1;
                      }
                  });
        each_stmt_expr(part,
                       [&](const Expr& e)
                       {
                           if (e.kind == Expr::Kind::AssignE && e.var == x)
                           {
                               definitions += 2;
                           }
                       });
    }
    return definitions == 1 ? link : -1;
}

// whether `t` is a pointer to the structure `node`, or a structure or an array that holds such a pointer in itself (not through a further pointer)
bool holds_pointer_to(const Type& t, const StructType& node)
{
    if (t.is_ptr())
    {
        return pointed_struct(t) == &node;
    }
    if (t.is_array())
    {
        return t.element != nullptr && holds_pointer_to(*t.element, node);
    }
    return t.is_struct() && t.struct_type != nullptr &&
           std::any_of(t.struct_type->members.begin(), t.struct_type->members.end(),
                       [&](const StructMember& m)
                       {
                           return holds_pointer_to(m.type, node);
                       });
}

// record 0077 item 1: whether a value or a cell of type `t` is, or holds, a pointer to a node.  `node` is the structure the walked predicate is over (for a user's predicate no node of
// `holds_node`, and the only one)
bool holds_a_node_pointer(const Type& t, const StructType& node)
{
    return holds_node(t) || holds_pointer_to(t, node);
}

// no block atom of `g`'s contract may cover a node: each is over a `bool`, an integer or a structure that holds no pointer to one (`void` is refused)
bool block_atoms_cover_no_node(const Function& g, const StructType& node)
{
    for (const AtomSite& site : contract_block_atoms(g))
    {
        const Expr* p {site.atom->a};
        if (p == nullptr || !p->type.is_ptr() || p->type.pointee == nullptr)
        {
            return false;
        }
        const Type& t {*p->type.pointee};
        if (!(t.is_bool() || t.is_int() || (t.is_struct() && !holds_a_node_pointer(t, node))))
        {
            return false;
        }
    }
    return true;
}

// no permission atom or range of `g`'s contract has a pointee that is, or holds, a pointer to a node: through such a cell the callee could write a link
bool permission_atoms_reach_no_link(const Function& g, const StructType& node)
{
    for (const AtomSite& site : contract_atoms(g))
    {
        if (site.atom->atom == AtomKind::Live)
        {
            continue;
        }
        const Expr* p {site.atom->a};
        if (p == nullptr || !p->type.is_ptr() || p->type.pointee == nullptr || p->type.pointee->is_void() ||
            holds_a_node_pointer(*p->type.pointee, node))
        {
            return false;
        }
    }
    return true;
}

bool kept_calls_ok(const Stmt& loop, const StructType& node)
{
    std::vector<const Function*> callees;
    calls_in_stmt(&loop, callees, false);
    return std::all_of(callees.begin(), callees.end(),
                       [&](const Function* g)
                       {
                           return !g->deallocates && !holds_instance(*g) && block_atoms_cover_no_node(*g, node) &&
                                  permission_atoms_reach_no_link(*g, node);
                       });
}

bool kept_stores_ok(const Stmt& loop, const StructType& node)
{
    bool ok {true};
    each_stmt(&loop,
              [&](const Stmt& x)
              {
                  if (x.kind == Stmt::Kind::Store && (x.expr == nullptr || holds_a_node_pointer(x.expr->type, node)))
                  {
                      ok = false;
                  }
                  if ((x.kind == Stmt::Kind::ArrayZero || x.kind == Stmt::Kind::ArrayCopy) &&
                      (x.addr == nullptr || x.addr->type.pointee == nullptr ||
                       holds_a_node_pointer(*x.addr->type.pointee, node)))
                  {
                      ok = false;
                  }
              });
    each_stmt_expr(&loop,
                   [&](const Expr& e)
                   {
                       if (e.kind == Expr::Kind::StoreE && holds_a_node_pointer(e.type, node))
                       {
                           ok = false;
                       }
                   });
    return ok;
}

// whether the statement `x` (a `Fold` or an `Unfold`) is over an instance of `pred` on a `Local`, else null
const Var* fold_local(const Stmt& x, const Function* pred)
{
    const Expr* e {x.expr};
    return e != nullptr && e->kind == Expr::Kind::Instance && e->callee == pred && e->a != nullptr &&
                   e->a->kind == Expr::Kind::Local
               ? e->a->var
               : nullptr;
}

// K1 (`user` null): no written `fold` or `unfold`.  K2 (`user`: the walked predicate): every `fold` and `unfold` of the loop, an inner loop's too, is written by the user: an `unfold` of `user` over the cursor or
// over a local that the loop's body or step declares, a `fold` of `user` over the cursor
bool kept_folds_ok(const Stmt& loop, const Function* user, const Var* v)
{
    bool ok {true};
    each_stmt(&loop,
              [&](const Stmt& x)
              {
                  if (x.kind != Stmt::Kind::Fold && x.kind != Stmt::Kind::Unfold)
                  {
                      return;
                  }
                  if (user == nullptr)
                  {
                      ok = ok && x.kind == Stmt::Kind::Unfold && x.inserted;
                      return;
                  }
                  const Var* at {fold_local(x, user)};
                  ok = ok && !x.inserted && at != nullptr &&
                       (at == v || (x.kind == Stmt::Kind::Unfold && loop_declares(loop, at)));
              });
    return ok;
}

bool kept_jumps_ok(const Function& f, const Stmt& loop)
{
    bool ok {true};
    each_stmt(&loop,
              [&](const Stmt& x)
              {
                  if (x.kind == Stmt::Kind::Goto || x.kind == Stmt::Kind::Label)
                  {
                      ok = false;
                  }
              });
    each_stmt(f.body,
              [&](const Stmt& x)
              {
                  if (x.kind == Stmt::Kind::Goto)
                  {
                      ok = false;
                  }
              });
    return ok;
}

bool kept_inner_loops_ok(const Function& f, const Stmt& loop)
{
    bool ok {true};
    for (const Stmt* part : {loop.body, loop.step})
    {
        each_stmt(part,
                  [&](const Stmt& x)
                  {
                      if (x.kind == Stmt::Kind::While && x.form != LoopForm::DoOnce && is_predicate_loop(x) &&
                          !kept_walk(f, x))
                      {
                          ok = false;
                      }
                  });
    }
    return ok;
}

} // namespace

const char* kept_reject_name(KeptReject why)
{
    switch (why)
    {
        case KeptReject::kept:
            return "kept";
        case KeptReject::form:
            return "form";
        case KeptReject::no_instance:
            return "no_instance";
        case KeptReject::instances:
            return "instances";
        case KeptReject::cursor:
            return "cursor";
        case KeptReject::predicate:
            return "predicate";
        case KeptReject::mutual:
            return "mutual";
        case KeptReject::keeps_clause:
            return "keeps_clause";
        case KeptReject::assigned_in_condition:
            return "assigned_in_condition";
        case KeptReject::assigned_in_inner_loop:
            return "assigned_in_inner_loop";
        case KeptReject::assignment:
            return "assignment";
        case KeptReject::no_assignment:
            return "no_assignment";
        case KeptReject::call:
            return "call";
        case KeptReject::node_store:
            return "node_store";
        case KeptReject::written_fold:
            return "written_fold";
        case KeptReject::jump:
            return "jump";
        case KeptReject::inner_loop:
            return "inner_loop";
    }
    return "?";
}

bool is_walkable_user_predicate(const Function& p)
{
    if (!p.predicate || p.list_predicate || !p.pbody.nullable || p.params.size() != 1U)
    {
        return false;
    }
    const PredicateBody::Link* link {p.pbody.only_link()};
    const StructType* node {pointed_struct(p.params[0U].type)};
    return link != nullptr && link->callee == &p && node != nullptr && link->member >= 0 &&
           static_cast<size_t>(link->member) < node->members.size() &&
           pointed_struct(node->members[static_cast<size_t>(link->member)].type) == node;
}

std::optional<KeptWalk> kept_walk(const Function& f, const Stmt& loop, KeptReject* why)
{
    const auto no = [why](KeptReject r) -> std::optional<KeptWalk>
    {
        if (why != nullptr)
        {
            *why = r;
        }
        return std::nullopt;
    };
    if (loop.kind != Stmt::Kind::While || loop.form != LoopForm::While)
    {
        return no(KeptReject::form);
    }
    const std::vector<LoopInstance> instances {loop_instances(loop)};
    if (instances.empty())
    {
        return no(KeptReject::no_instance);
    }
    if (instances.size() != 1U)
    {
        return no(KeptReject::instances);
    }
    const Expr* inst {instances[0U].instance};
    const Var* v {inst->a != nullptr && inst->a->kind == Expr::Kind::Local ? inst->a->var : nullptr};
    if (v == nullptr || v->owning || v->ref_to_uninit || v->address_taken || v->ghost || v->compound_literal ||
        v->zero_filled)
    {
        return no(KeptReject::cursor);
    }
    const Function* pred {inst->callee};
    const StructType* node {pointed_struct(v->type)};
    if (pred == nullptr || pred->params.size() != 1U || node == nullptr ||
        pointed_struct(pred->params[0U].type) != node)
    {
        return no(KeptReject::predicate);
    }
    // K1: a node predicate (no clause).  K2: a user's predicate that a walk may be over, and the loop has the clause (question 1408)
    const bool user {loop.keeps && is_walkable_user_predicate(*pred)};
    if (!user && !is_list_predicate(*pred))
    {
        return no(KeptReject::predicate);
    }
    if (!user && shares_a_cycle(*node))
    {
        return no(KeptReject::mutual);
    }
    if (!user && loop.keeps)
    {
        return no(KeptReject::keeps_clause);
    }
    // K2: the one link an assignment may pass; K1: -1
    const int user_link {user ? pred->pbody.only_link()->member : -1};
    bool in_condition {false};
    each_expr(loop.expr,
              [&](const Expr& e)
              {
                  if (e.kind == Expr::Kind::AssignE && e.var == v)
                  {
                      in_condition = true;
                  }
              });
    if (in_condition)
    {
        return no(KeptReject::assigned_in_condition);
    }
    bool in_inner {false};
    for (const Stmt* part : {loop.body, loop.step})
    {
        each_stmt(part,
                  [&](const Stmt& x)
                  {
                      if (x.kind == Stmt::Kind::While && x.form != LoopForm::DoOnce && writes_local(&x, v))
                      {
                          in_inner = true;
                      }
                  });
    }
    if (in_inner)
    {
        return no(KeptReject::assigned_in_inner_loop);
    }
    std::set<int> links;
    bool other {false};
    for (const Stmt* part : {loop.body, loop.step})
    {
        each_stmt(part,
                  [&](const Stmt& x)
                  {
                      if (x.var != v || (x.kind != Stmt::Kind::Assign && x.kind != Stmt::Kind::Decl))
                      {
                          return;
                      }
                      int m {-1};
                      if (x.kind == Stmt::Kind::Assign && x.expr != nullptr)
                      {
                          m = x.expr->kind == Expr::Kind::Local ? kept_via_local(loop, x.expr->var, v, *node, user_link)
                                                                : kept_step(x.expr, v, *node, user_link);
                      }
                      if (m < 0)
                      {
                          other = true;
                      }
                      else
                      {
                          links.insert(m);
                      }
                  });
        // an assignment used as a value is no shape of the rule
        each_stmt_expr(part,
                       [&](const Expr& e)
                       {
                           if (e.kind == Expr::Kind::AssignE && e.var == v)
                           {
                               other = true;
                           }
                       });
    }
    if (other)
    {
        return no(KeptReject::assignment);
    }
    if (links.empty())
    {
        return no(KeptReject::no_assignment);
    }
    if (!kept_calls_ok(loop, *node))
    {
        return no(KeptReject::call);
    }
    if (!kept_stores_ok(loop, *node))
    {
        return no(KeptReject::node_store);
    }
    if (!kept_folds_ok(loop, user ? pred : nullptr, v))
    {
        return no(KeptReject::written_fold);
    }
    if (!kept_jumps_ok(f, loop))
    {
        return no(KeptReject::jump);
    }
    if (!kept_inner_loops_ok(f, loop))
    {
        return no(KeptReject::inner_loop);
    }
    KeptWalk w;
    w.loop = &loop;
    w.cursor = v;
    w.instance = inst;
    w.clause = instances[0U].clause;
    w.predicate = pred;
    w.user_predicate = user;
    w.links.assign(links.begin(), links.end());
    w.loc = loop.keyword_loc.known() ? loop.keyword_loc : loop.loc;
    if (why != nullptr)
    {
        *why = KeptReject::kept;
    }
    return w;
}

namespace {
void kept_walks_in(const Function& f, const Stmt* s, std::vector<const Stmt*>& around, std::vector<KeptWalk>& out)
{
    if (s == nullptr)
    {
        return;
    }
    const bool loop {s->kind == Stmt::Kind::While && s->form != LoopForm::DoOnce};
    if (loop)
    {
        if (std::optional<KeptWalk> w {kept_walk(f, *s)})
        {
            w->number = static_cast<int>(out.size());
            w->enclosing = around;
            out.push_back(std::move(*w));
        }
        around.push_back(s);
    }
    for (const Stmt* c : {s->then_body, s->else_body, s->body, s->step})
    {
        kept_walks_in(f, c, around, out);
    }
    for (const Stmt* c : s->stmts)
    {
        kept_walks_in(f, c, around, out);
    }
    if (loop)
    {
        around.pop_back();
    }
}
} // namespace

std::vector<KeptWalk> kept_walks(const Function& f)
{
    std::vector<KeptWalk> out;
    std::vector<const Stmt*> around;
    kept_walks_in(f, f.body, around, out);
    return out;
}

// ---- the give-back of a kept walk (record 0077 items 5 and 7) ------------------------------------------------------------------

namespace {

// a pre-order over the statements of a body, GiveBack statements left out: each statement's parent and the interval of the numbers of its subtree
struct StmtTree
{
    struct Node
    {
        const Stmt* parent {nullptr};
        int enter {0};
        int exit {0};
    };
    std::map<const Stmt*, Node> nodes;
    // a statement stands twice: no position is one position, so nothing is placed
    bool shared {false};
    int count {0};

    void add(const Stmt* s, const Stmt* parent)
    {
        if (s == nullptr || s->kind == Stmt::Kind::GiveBack)
        {
            return;
        }
        const auto [at, fresh] = nodes.emplace(s, Node {parent, count, 0});
        if (!fresh)
        {
            shared = true;
            return;
        }
        ++count;
        for (const Stmt* c : {s->then_body, s->else_body, s->body, s->step})
        {
            add(c, s);
        }
        for (const Stmt* c : s->stmts)
        {
            add(c, s);
        }
        at->second.exit = count;
    }

    // whether `t` is `s` or a statement around it
    bool around(const Stmt* t, const Stmt* s) const
    {
        for (const Stmt* at {s}; at != nullptr; at = nodes.at(at).parent)
        {
            if (at == t)
            {
                return true;
            }
        }
        return false;
    }
};

bool mentions(const Stmt& s, const Var* v)
{
    std::set<int> used;
    collect_local_uses(&s, used);
    return used.count(v->id) != 0U;
}

// whether the first statement of `s` that mentions `v` assigns it without reading it (`p = h;`, a `for` initialization `p = h`): a second walk may begin there
bool starts_over(const Stmt& s, const Var* v)
{
    if (s.kind == Stmt::Kind::Assign)
    {
        std::set<int> read;
        collect_local_uses_expr(s.expr, read);
        return s.var == v && read.count(v->id) == 0U;
    }
    if (s.kind == Stmt::Kind::Block)
    {
        for (const Stmt* c : s.stmts)
        {
            if (c != nullptr && mentions(*c, v))
            {
                return starts_over(*c, v);
            }
        }
    }
    return false;
}

// the statement the give-back of `w` stands right behind (record 0077 item 7)
const Stmt* give_back_anchor(const Function& f, const KeptWalk& w, const StmtTree& tree)
{
    const Stmt* bound {w.enclosing.empty() ? f.body : w.enclosing.back()->body};
    const Stmt* behind {w.loop};
    const Stmt* child {w.loop};
    while (child != bound)
    {
        const Stmt* up {tree.nodes.at(child).parent};
        if (up == nullptr)
        {
            break;
        }
        if (up->kind == Stmt::Kind::Block)
        {
            const auto from {std::find(up->stmts.begin(), up->stmts.end(), child)};
            const Stmt* last {child};
            for (auto it {from == up->stmts.end() ? from : from + 1}; it != up->stmts.end(); ++it)
            {
                const Stmt* s {*it};
                if (s == nullptr || s->kind == Stmt::Kind::GiveBack)
                {
                    continue;
                }
                if (starts_over(*s, w.cursor))
                {
                    // `G` stands before this statement, and no outer block is looked at
                    return last;
                }
                last = s;
                if (mentions(*s, w.cursor))
                {
                    behind = s;
                }
            }
        }
        child = up;
    }
    return behind;
}

} // namespace

SrcLoc give_back_loc(const Stmt& behind)
{
    if (behind.kind == Stmt::Kind::While && behind.form != LoopForm::DoOnce)
    {
        if (behind.body != nullptr && behind.body->end_loc.known())
        {
            return behind.body->end_loc;
        }
        return behind.keyword_loc.known() ? behind.keyword_loc : behind.loc;
    }
    if (behind.kind == Stmt::Kind::Block)
    {
        if (behind.end_loc.known())
        {
            return behind.end_loc;
        }
        for (auto it {behind.stmts.rbegin()}; it != behind.stmts.rend(); ++it)
        {
            if (*it != nullptr && (*it)->kind != Stmt::Kind::GiveBack)
            {
                return give_back_loc(**it);
            }
        }
    }
    return behind.loc;
}

GiveBackPlan plan_give_backs(const Function& f)
{
    GiveBackPlan plan;
    const std::vector<KeptWalk> walks {kept_walks(f)};
    if (walks.empty())
    {
        return plan;
    }
    StmtTree tree;
    tree.add(f.body, nullptr);
    if (tree.shared)
    {
        plan.problem = "a statement stands twice in a function with a kept walk";
        return plan;
    }
    std::vector<const Stmt*> anchors;
    for (const KeptWalk& w : walks)
    {
        anchors.push_back(give_back_anchor(f, w, tree));
    }
    // the later walk first at one place (record 0077 item 7)
    for (size_t i {walks.size()}; i-- > 0U;)
    {
        plan.behind[anchors[i]].push_back(walks[i].loop);
    }
    for (const auto& [s, node] : tree.nodes)
    {
        const bool is_break {s->kind == Stmt::Kind::Break};
        const bool is_return {s->kind == Stmt::Kind::Return};
        if (!is_break && !is_return && s->kind != Stmt::Kind::Continue)
        {
            continue;
        }
        // the construct a `break` or `continue` names
        const Stmt* target {nullptr};
        for (const Stmt* at {node.parent}; !is_return && at != nullptr; at = tree.nodes.at(at).parent)
        {
            if ((at->kind == Stmt::Kind::While || at->kind == Stmt::Kind::Switch) && at->jump_id == s->jump_id)
            {
                target = at;
                break;
            }
        }
        std::vector<KeptAction> actions;
        // innermost first: a walk inside another has the higher number
        for (size_t i {walks.size()}; i-- > 0U;)
        {
            const Stmt* loop {walks[i].loop};
            const StmtTree::Node& l {tree.nodes.at(loop)};
            const bool inside {l.enter < node.enter && node.enter < l.exit};
            // the statement stands between where the loop begins and the give-back's place
            const bool passed {l.enter <= node.enter && node.enter < tree.nodes.at(anchors[i]).exit};
            if (is_return)
            {
                if (inside)
                {
                    actions.push_back(KeptAction {KeptAction::Kind::Step, loop});
                }
                if (passed)
                {
                    actions.push_back(KeptAction {KeptAction::Kind::GiveBack, loop});
                }
            }
            else if (inside)
            {
                // a `break` of the walk itself takes its step; a `continue` of it is the back edge
                if (is_break && target == loop)
                {
                    actions.push_back(KeptAction {KeptAction::Kind::Step, loop});
                }
            }
            else if (passed && target != nullptr && target != anchors[i] && tree.around(target, anchors[i]))
            {
                // a jump of a construct that holds the place leaves the place behind
                actions.push_back(KeptAction {KeptAction::Kind::GiveBack, loop});
            }
        }
        if (!actions.empty())
        {
            plan.jumps.emplace(s, std::move(actions));
        }
    }
    return plan;
}

void place_give_backs(Program& p)
{
    for (Function& f : p.functions())
    {
        if (f.body == nullptr)
        {
            continue;
        }
        const GiveBackPlan plan {plan_give_backs(f)};
        for (const auto& [jump, actions] : plan.jumps)
        {
            const_cast<Stmt*>(jump)->kept_actions = actions;
        }
        if (plan.behind.empty())
        {
            continue;
        }
        StmtTree tree;
        tree.add(f.body, nullptr);
        for (const auto& [behind, walks] : plan.behind)
        {
            std::vector<const Stmt*> gives;
            for (const Stmt* loop : walks)
            {
                Stmt* g {p.new_stmt()};
                g->kind = Stmt::Kind::GiveBack;
                g->loc = give_back_loc(*behind);
                g->walk = loop;
                gives.push_back(g);
            }
            Stmt* parent {const_cast<Stmt*>(tree.nodes.at(behind).parent)};
            if (parent == nullptr)
            {
                throw std::logic_error("a give-back behind a function's whole body");
            }
            if (parent->kind == Stmt::Kind::Block)
            {
                const auto at {std::find(parent->stmts.begin(), parent->stmts.end(), behind)};
                parent->stmts.insert(at + 1, gives.begin(), gives.end());
                continue;
            }
            // the slot is no Block (`if (c) while (..) ..;`): a new Block of the statement and its give-backs
            gives.insert(gives.begin(), behind);
            Stmt* block {p.new_stmt()};
            block->kind = Stmt::Kind::Block;
            block->loc = behind->loc;
            block->stmts = std::move(gives);
            bool placed {false};
            for (const Stmt** slot : {&parent->then_body, &parent->else_body, &parent->body})
            {
                if (*slot == behind)
                {
                    *slot = block;
                    placed = true;
                }
            }
            if (!placed)
            {
                throw std::logic_error("a give-back behind a statement in a slot that takes no block");
            }
        }
    }
}

} // namespace cerastes::vir
