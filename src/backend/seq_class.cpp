// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The identification of `cerastes::seq<T>` and of its members (record 0074 item 12, M4.5f3 Part X; seq_class.h).  Every rule is
// positive: the IL entity must be, field by field, what <cerastes.h>'s block declares (P92 and P92b: internal/il-inventory.md,
// chapter M4.5f3); a user's own `seq`, an explicit or partial specialization, a member with a body and a class derived from the
// class are never read as the header's.
#include "seq_class.h"

#include <cstring>
#include <map>
#include <string>

#include "annotation_il.h"
#include "il_query.h"
#include "verify_config.h"

#ifndef CERASTES_SOURCE_INCLUDE_DIR
#error "CERASTES_SOURCE_INCLUDE_DIR is defined by src/backend/CMakeLists.txt"
#endif

namespace cerastes {

namespace {

// The canonical path of <cerastes.h>: the verify run's own, else this checkout's (the annotation checks run without a verify run).
const std::string& header_path()
{
    const std::string& h {verify_config().cerastes_header};
    if (!h.empty())
    {
        return h;
    }
    static const std::string source {canonical_path(std::string(CERASTES_SOURCE_INCLUDE_DIR) + "/cerastes.h")};
    return source;
}

bool declared_in_header(const a_source_position& p)
{
    const std::string& h {header_path()};
    return p.seq != 0U && !h.empty() && physical_path(p) == h;
}

// `ns` (an alias resolved) is the namespace `cerastes` declared in the global namespace (as annotation_checks.cpp's test of the same name).
bool is_cerastes_namespace(a_namespace_ptr ns)
{
    for (int guard {0}; ns != nullptr && ns->is_namespace_alias && guard < 64; ++guard)
    {
        ns = ns->variant.assoc_namespace;
    }
    if (ns == nullptr || ns->source_corresp.name == nullptr || std::strcmp(ns->source_corresp.name, "cerastes") != 0)
    {
        return false;
    }
    a_scope_ptr parent {ns->source_corresp.parent_scope};
    return parent == nullptr || parent->kind == sck_file;
}

bool in_cerastes_namespace(a_scope_ptr sp)
{
    return sp != nullptr && (sp->kind == sck_namespace || sp->kind == sck_namespace_extension) &&
           is_cerastes_namespace(sp->variant.assoc_namespace);
}

// The template `t` is the header's class template `seq` in namespace cerastes: its definition (the canonical entry's definition_template,
// the first declaration when none) is declared in <cerastes.h> in that namespace.  A declaration of the user's before the header's
// does not change which template it is.
bool is_header_seq_template(a_template_ptr t)
{
    static std::map<a_template_ptr, bool> cache;
    if (t == nullptr || t->kind != templk_class)
    {
        return false;
    }
    const auto found {cache.find(t)};
    if (found != cache.end())
    {
        return found->second;
    }
    bool ok {false};
    a_template_ptr c {t->canonical_template != nullptr ? t->canonical_template : t};
    a_template_ptr d {c->definition_template != nullptr ? c->definition_template : c};
    if (d->kind == templk_class && d->source_corresp.name != nullptr &&
        std::strcmp(d->source_corresp.name, "seq") == 0 && declared_in_header(d->source_corresp.decl_position) &&
        in_cerastes_namespace(d->source_corresp.parent_scope))
    {
        ok = true;
    }
    cache[t] = ok;
    return ok;
}

a_type_ptr class_type_of(a_type_ptr t)
{
    if (t == nullptr)
    {
        return nullptr;
    }
    a_type_ptr s {skip_typerefs(t)};
    return s != nullptr && s->kind == tk_class ? s : nullptr;
}

// The class a class scope belongs to.
a_type_ptr scope_class(a_scope_ptr sp)
{
    if (sp == nullptr || sp->kind != sck_class_struct_union)
    {
        return nullptr;
    }
    return class_type_of(sp->variant.assoc_type);
}

// The routine's function type and its parameter list.
a_routine_type_supplement_ptr routine_supplement(a_routine_ptr r)
{
    a_type_ptr rt {r->type != nullptr ? skip_typerefs(r->type) : nullptr};
    if (rt == nullptr || rt->kind != tk_routine)
    {
        return nullptr;
    }
    return rt->variant.routine.extra_info;
}

int param_count(a_routine_type_supplement_ptr x)
{
    int n {0};
    for (a_param_type_ptr p {x->param_type_list}; p != nullptr; p = p->next)
    {
        ++n;
    }
    return n;
}

bool param_is_integer(a_param_type_ptr p)
{
    a_type_ptr t {p->type != nullptr ? skip_typerefs(p->type) : nullptr};
    return t != nullptr && t->kind == tk_integer;
}

bool all_params_integer(a_routine_type_supplement_ptr x)
{
    for (a_param_type_ptr p {x->param_type_list}; p != nullptr; p = p->next)
    {
        if (!param_is_integer(p))
        {
            return false;
        }
    }
    return true;
}

// The parameter `p` is the class `cls` by value (a sequence argument or operand).
bool param_is_class_by_value(a_param_type_ptr p, a_type_ptr cls)
{
    a_type_ptr t {p->type != nullptr ? skip_typerefs(p->type) : nullptr};
    return t != nullptr && t == cls && t->kind == tk_class;
}

// The parameter `p` is `const cls&` (the copy members' one parameter, an lvalue reference).
bool param_is_const_class_ref(a_param_type_ptr p, a_type_ptr cls)
{
    a_type_ptr t {p->type != nullptr ? skip_typerefs(p->type) : nullptr};
    if (t == nullptr || t->kind != tk_pointer || !t->variant.pointer.is_reference ||
        t->variant.pointer.is_rvalue_reference || t->variant.pointer.type == nullptr)
    {
        return false;
    }
    a_type_ptr pointee {t->variant.pointer.type};
    return skip_typerefs(pointee) == cls && (f_get_type_qualifiers(pointee, TRUE) & TQ_CONST) != 0U &&
           (f_get_type_qualifiers(pointee, TRUE) & ~TQ_CONST) == 0U;
}

// The member the routine's NAME says it is (the root's, which the header declares), before its shape is checked.
SeqMember member_by_name(a_routine_ptr root)
{
    const char* n {root->source_corresp.name};
    if (root->special_kind == sfk_constructor)
    {
        // the constructors are told apart by shape
        return n != nullptr && std::strcmp(n, "seq") == 0 ? SeqMember::ctor_default : SeqMember::none;
    }
    if (root->special_kind == sfk_operator)
    {
        switch (root->variant.opname_kind)
        {
            case onk_subscript:
                return SeqMember::subscript;
            case onk_plus:
                return SeqMember::plus;
            case onk_eq:
                return SeqMember::eq;
            case onk_assign:
                return SeqMember::assign;
            default:
                return SeqMember::none;
        }
    }
    if (root->special_kind != sfk_none || n == nullptr)
    {
        return SeqMember::none;
    }
    static const struct
    {
        const char* name;
        SeqMember member;
    } kNames[] {{"c_seq", SeqMember::c_seq}, {"size", SeqMember::size},    {"empty", SeqMember::empty},
                {"front", SeqMember::front}, {"back", SeqMember::back},    {"first", SeqMember::first},
                {"last", SeqMember::last},   {"subseq", SeqMember::subseq}};
    for (const auto& k : kNames)
    {
        if (std::strcmp(n, k.name) == 0)
        {
            return k.member;
        }
    }
    return SeqMember::none;
}

} // namespace

SeqClass seq_class_of(a_type_ptr type)
{
    SeqClass r;
    a_type_ptr t {class_type_of(type)};
    if (t == nullptr)
    {
        return r;
    }
    const auto& cs {t->variant.class_struct_union};
    a_class_type_supplement_ptr x {cs.extra_info};
    if (x == nullptr || x->assoc_template == nullptr || !is_header_seq_template(x->assoc_template))
    {
        // a user's own class (a partial specialization of the header's template is the user's template: its entity is in the user's file)
        return r;
    }
    // an instance of the header's template from here on: `sequence`, or a lookalike that the reader refuses
    r.kind = SeqClassKind::lookalike;
    a_template_arg_ptr a {x->template_arg_list};
    if (a != nullptr && a->kind == tak_type && a->variant.type != nullptr && a->next == nullptr &&
        a->pack_expansion_descr == nullptr)
    {
        r.element = a->variant.type;
    }
    if (x->partial_spec_template_arg_list != nullptr)
    {
        r.why = "an instance of a partial specialization of cerastes::seq";
    }
    else if (cs.is_specialized)
    {
        r.why = "an explicit specialization of cerastes::seq";
    }
    else if (cs.is_prototype_instantiation || cs.is_nonreal_class)
    {
        r.why = "an instance of cerastes::seq that depends on a template parameter";
    }
    else if (r.element == nullptr)
    {
        r.why = "an instance of cerastes::seq whose argument is not one type";
    }
    else if (f_get_type_qualifiers(r.element, TRUE) != 0U)
    {
        // record 0074 item 12 (c): `cerastes::seq<const int>` is refused (unlike C's `cerastes_seq(const int)`)
        r.why = "a sequence of a qualified element type (cerastes::seq<const T>)";
    }
    else if (!t->incomplete && (cs.field_list != nullptr || x->base_classes != nullptr || !cs.is_empty_class))
    {
        r.why = "a class cerastes::seq that is not the header's empty class";
    }
    else
    {
        r.kind = SeqClassKind::sequence;
    }
    return r;
}

bool is_seq_class(a_type_ptr type)
{
    return seq_class_of(type).kind == SeqClassKind::sequence;
}

SeqMember seq_class_routine(a_routine_ptr r, a_type_ptr* cls)
{
    if (cls != nullptr)
    {
        *cls = nullptr;
    }
    if (r == nullptr || !r->source_corresp.is_class_member)
    {
        return SeqMember::none;
    }
    a_type_ptr c {scope_class(r->source_corresp.parent_scope)};
    if (c == nullptr || !is_seq_class(c))
    {
        return SeqMember::none;
    }
    // an instance of the header's own member: not defined (no body anywhere), not specialized, with a root routine declared in the header
    // in the class template's own scope
    if (r->defined || r->is_specialized || r->function_def_number != NULL_function_def_number)
    {
        return SeqMember::none;
    }
    a_routine_ptr root {root_routine(r)};
    if (root == nullptr || root->defined || root->is_specialized ||
        !declared_in_header(root->source_corresp.decl_position) || !root->source_corresp.is_class_member)
    {
        return SeqMember::none;
    }
    a_type_ptr rc {scope_class(root->source_corresp.parent_scope)};
    if (rc == nullptr || rc->variant.class_struct_union.extra_info == nullptr ||
        !is_header_seq_template(rc->variant.class_struct_union.extra_info->assoc_template))
    {
        return SeqMember::none;
    }
    if (r->special_kind != root->special_kind)
    {
        return SeqMember::none;
    }
    if (r->special_kind == sfk_operator && r->variant.opname_kind != root->variant.opname_kind)
    {
        return SeqMember::none;
    }
    SeqMember m {member_by_name(root)};
    a_routine_type_supplement_ptr x {routine_supplement(r)};
    if (m == SeqMember::none || x == nullptr || x->has_ellipsis || !x->prototyped)
    {
        return SeqMember::none;
    }
    const int n {param_count(x)};
    bool ok {false};
    switch (m)
    {
        case SeqMember::ctor_default:
            // by shape: the default, the copy, the elements and the conversion in
            if (n == 0)
            {
                ok = true;
            }
            else if (n == 1 && param_is_const_class_ref(x->param_type_list, c))
            {
                m = SeqMember::ctor_copy;
                ok = true;
            }
            else if (r->is_explicit_constructor && root->is_explicit_constructor && n >= 1 && all_params_integer(x) &&
                     r->template_arg_list != nullptr)
            {
                m = SeqMember::ctor_elements;
                ok = true;
            }
            else if (!r->is_explicit_constructor && !root->is_explicit_constructor && n == 1 &&
                     r->template_arg_list != nullptr)
            {
                // the one parameter is the type of `cerastes_seq(T)` (the header's constraint says so; the reader checks the argument's type)
                a_type_ptr pt {x->param_type_list->type != nullptr ? skip_typerefs(x->param_type_list->type) : nullptr};
                if (pt != nullptr && pt->kind == tk_pointer && !pt->variant.pointer.is_reference)
                {
                    m = SeqMember::ctor_conversion;
                    ok = true;
                }
            }
            break;
        case SeqMember::assign:
            ok = n == 1 && param_is_const_class_ref(x->param_type_list, c);
            break;
        case SeqMember::c_seq:
        case SeqMember::size:
        case SeqMember::empty:
        case SeqMember::front:
        case SeqMember::back:
            ok = n == 0;
            break;
        case SeqMember::subscript:
        case SeqMember::first:
        case SeqMember::last:
            ok = n == 1 && all_params_integer(x) && r->template_arg_list != nullptr;
            break;
        case SeqMember::subseq:
            // the two members of the name differ by arity: subseq(i, j) and subseq(i) (from i to the end)
            if (n == 1 && all_params_integer(x) && r->template_arg_list != nullptr)
            {
                m = SeqMember::subseq_from;
                ok = true;
            }
            else
            {
                ok = n == 2 && all_params_integer(x) && r->template_arg_list != nullptr;
            }
            break;
        case SeqMember::plus:
        case SeqMember::eq:
            ok = n == 1 && param_is_class_by_value(x->param_type_list, c);
            break;
        default:
            break;
    }
    if (!ok)
    {
        return SeqMember::none;
    }
    if (cls != nullptr)
    {
        *cls = c;
    }
    return m;
}

const char* seq_member_text(SeqMember m)
{
    switch (m)
    {
        case SeqMember::ctor_default:
            return "the default constructor";
        case SeqMember::ctor_elements:
            return "the element constructor";
        case SeqMember::ctor_conversion:
            return "the conversion from cerastes_seq(T)";
        case SeqMember::ctor_copy:
            return "the copy constructor";
        case SeqMember::assign:
            return "operator=";
        case SeqMember::c_seq:
            return "c_seq";
        case SeqMember::size:
            return "size";
        case SeqMember::empty:
            return "empty";
        case SeqMember::subscript:
            return "operator[]";
        case SeqMember::front:
            return "front";
        case SeqMember::back:
            return "back";
        case SeqMember::first:
            return "first";
        case SeqMember::last:
            return "last";
        case SeqMember::subseq:
        case SeqMember::subseq_from:
            return "subseq";
        case SeqMember::plus:
            return "operator+";
        case SeqMember::eq:
            return "operator==";
        case SeqMember::none:
            break;
    }
    return "a member";
}

bool is_seq_class_constructor(SeqMember m)
{
    return m == SeqMember::ctor_default || m == SeqMember::ctor_elements || m == SeqMember::ctor_conversion ||
           m == SeqMember::ctor_copy;
}

bool seq_class_assignment(an_expr_node_ptr n, an_expr_node_ptr* target, an_expr_node_ptr* argument)
{
    if (n == nullptr || n->kind != enk_operation || n->variant.operation.kind != eok_ref_indirect ||
        !n->compiler_generated)
    {
        return false;
    }
    an_expr_node_ptr call {n->variant.operation.operands};
    if (call == nullptr || call->next != nullptr || call->kind != enk_operation ||
        call->variant.operation.kind != eok_dot_member_call)
    {
        return false;
    }
    if (seq_class_routine(direct_callee(call)) != SeqMember::assign)
    {
        return false;
    }
    // operands: the routine, the target object, the argument
    an_expr_node_ptr callee {call->variant.operation.operands};
    an_expr_node_ptr obj {callee != nullptr ? callee->next : nullptr};
    an_expr_node_ptr arg {obj != nullptr ? obj->next : nullptr};
    if (obj == nullptr || arg == nullptr || arg->next != nullptr)
    {
        return false;
    }
    if (target != nullptr)
    {
        *target = obj;
    }
    if (argument != nullptr)
    {
        *argument = arg;
    }
    return true;
}

an_expr_node_ptr seq_class_assignment_value(an_expr_node_ptr n)
{
    an_expr_node_ptr arg {nullptr};
    if (!seq_class_assignment(n, nullptr, &arg))
    {
        return nullptr;
    }
    if (arg->kind != enk_operation || arg->variant.operation.kind != eok_reference_to || !arg->compiler_generated ||
        arg->variant.operation.operands == nullptr || arg->variant.operation.operands->next != nullptr)
    {
        return nullptr;
    }
    an_expr_node_ptr v {arg->variant.operation.operands};
    if (v->kind == enk_operation && v->variant.operation.kind == eok_lvalue_adjust && v->compiler_generated &&
        v->variant.operation.operands != nullptr && v->variant.operation.operands->next == nullptr)
    {
        v = v->variant.operation.operands;
    }
    return v;
}

} // namespace cerastes
