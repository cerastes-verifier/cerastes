// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// Checks of annotations that are made on the IL, not by EDG (0006 item 10):
//  * placement of requires/ensures (al_post_func only);
//  * annotation arguments: side effects, statement expressions, `old` outside
//    `ensures`, a loop invariant shadowed by the loop's own variable;
//  * fold/unfold: a direct call of a [[cerastes::predicate]] function;
//  * predicate/pure/contract combinations and return types;
//  * defense in depth: a parameter after a pack, a result name on a void
//    function, a contract that did not reach an instance, a contract on a lambda;
//  * C++20 modules;
//  * calls of specification functions from ordinary code.
//
// A construct whose meaning depends on template arguments is checked in each
// instance (and where it can already be decided, in the prototype); one in a
// template that is never instantiated is not checked (0006 item 10, "Known
// gap").  The diagnostics found in an instance say so.
#include "annotation_checks.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>
#include <vector>

#include "annotation_il.h"
#include "attribute.h"
#include "config_macros.h"
#include "decls.h"
#include "diagnostics.h"
#include "expr_tree.h"
#include "il_names.h"
#include "il_query.h"
#include "macro_channel.h"
#include "options.h"
#include "pp_reasons.h"
#include "pp_scan.h"
#include "render.h"
#include "seq_class.h"
#include "verify_config.h"

namespace cerastes {
namespace {

// ---- Collection ---------------------------------------------------------------

struct Collected
{
    std::vector<a_routine_ptr> routines;
    std::set<a_routine_ptr> routine_set;
    std::vector<a_template_ptr> templates;
    std::vector<a_variable_ptr> variables; // declared outside any routine
    std::vector<a_field_ptr> fields;
    std::vector<a_statement_ptr> annotated_statements; // statements with a cerastes attribute
    // R4a/R4b/R4d: every expression node that names a routine, every class type that is an instance of a class
    // template, and every registered cerastes attribute, each once, wherever the IL keeps it.
    std::vector<an_expr_node_ptr> routine_nodes;
    std::vector<a_type_ptr> class_instances;
    std::vector<a_constant_ptr> address_constants; // the address of a routine, or a pointer to a member function
    std::vector<a_variable_ptr> all_variables;     // every variable, local ones included
    std::vector<an_attribute_ptr> cerastes_attributes;
    // record 0076 item 1: the `requires` and `ensures` of contract types, on the routine type entry a typedef names (no routine carries them)
    std::vector<an_attribute_ptr> type_contracts;
    // Decision 0074 item 18 (M4.5f3 Part E): the spec-only variables (a ghost local's declaration statement is unmarked: the variable is
    // what is marked) and the marked expression statements, each once, by every route that reaches one (the IL entry walk and the bodies'
    // statement walk); the routines are `routines` above.
    std::set<a_variable_ptr> ghost_variables;
    std::set<a_statement_ptr> ghost_statements;
    // ... the declaration statement of each spec-only variable (its place), and the expression nodes that name a spec-only variable or a spec-only operator new or delete
    // (the references of item 18's reverse sweep; the nodes that name a spec-only routine are `routine_nodes`)
    std::map<a_variable_ptr, a_statement_ptr> ghost_decl_statement;
    std::vector<an_expr_node_ptr> spec_only_nodes;
};
Collected g_c;
// Prototype routine -> the template that owns it.
std::map<a_routine_ptr, a_template_ptr> g_proto_owner;

// A statement that carries the series' mark, or the declaration of a spec-only variable (decision 0074 item 18): recorded, with the declaration statement of each variable.
void note_ghost_statement(a_statement_ptr st)
{
    if (attributes_are_spec_only(st->attributes))
    {
        g_c.ghost_statements.insert(st);
    }
    if (st->kind == stmk_decl)
    {
        for (an_il_entity_list_entry_ptr en {st->variant.decl.entities}; en != nullptr; en = en->next)
        {
            if (en->entity.kind != iek_variable)
            {
                continue;
            }
            auto v {reinterpret_cast<a_variable_ptr>(en->entity.ptr)};
            if (variable_is_spec_only(v))
            {
                g_c.ghost_variables.insert(v);
                g_c.ghost_decl_statement[v] = st;
            }
        }
    }
}

void collect(char* entry, an_il_entry_kind kind)
{
    if (kind == iek_routine)
    {
        auto r {reinterpret_cast<a_routine_ptr>(entry)};
        if (g_c.routine_set.insert(r).second)
        {
            g_c.routines.push_back(r);
        }
    }
    else if (kind == iek_template)
    {
        g_c.templates.push_back(reinterpret_cast<a_template_ptr>(entry));
    }
    else if (kind == iek_variable)
    {
        auto v {reinterpret_cast<a_variable_ptr>(entry)};
        g_c.all_variables.push_back(v);
        if (variable_is_spec_only(v))
        {
            g_c.ghost_variables.insert(v);
        }
        if (v->source_corresp.enclosing_routine == nullptr)
        {
            g_c.variables.push_back(v);
        }
    }
    else if (kind == iek_field)
    {
        g_c.fields.push_back(reinterpret_cast<a_field_ptr>(entry));
    }
    else if (kind == iek_expr_node)
    {
        auto e {reinterpret_cast<an_expr_node_ptr>(entry)};
        if (e->kind == enk_routine)
        {
            g_c.routine_nodes.push_back(e);
        }
        else if (e->kind == enk_variable && e->variant.variable.ptr != nullptr &&
                 variable_is_spec_only(e->variant.variable.ptr))
        {
            g_c.spec_only_nodes.push_back(e);
        }
        else if (e->kind == enk_new_delete && e->variant.new_delete != nullptr &&
                 e->variant.new_delete->routine != nullptr && routine_is_spec_only(e->variant.new_delete->routine))
        {
            g_c.spec_only_nodes.push_back(e);
        }
    }
    else if (kind == iek_type)
    {
        auto t {reinterpret_cast<a_type_ptr>(entry)};
        for (an_attribute_ptr a : type_contracts_of(t))
        {
            g_c.type_contracts.push_back(a);
        }
        if ((t->kind == tk_struct || t->kind == tk_class || t->kind == tk_union) &&
            t->variant.class_struct_union.extra_info != nullptr &&
            t->variant.class_struct_union.extra_info->template_arg_list != nullptr)
        {
            g_c.class_instances.push_back(t);
        }
    }
    else if (kind == iek_constant)
    {
        auto c {reinterpret_cast<a_constant_ptr>(entry)};
        if ((c->kind == ck_address && c->variant.address.kind == abk_routine) ||
            (c->kind == ck_ptr_to_member && c->variant.ptr_to_member.is_function_ptr))
        {
            g_c.address_constants.push_back(c);
        }
    }
    else if (kind == iek_attribute)
    {
        auto a {reinterpret_cast<an_attribute_ptr>(entry)};
        if (is_registered_cerastes(a))
        {
            g_c.cerastes_attributes.push_back(a);
        }
    }
    else if (kind == iek_statement)
    {
        auto st {reinterpret_cast<a_statement_ptr>(entry)};
        note_ghost_statement(st);
        for (an_attribute_ptr a {st->attributes}; a; a = a->next)
        {
            if (is_registered_cerastes(a))
            {
                g_c.annotated_statements.push_back(st);
                break;
            }
        }
    }
}

bool has_cerastes_attribute(a_routine_ptr r)
{
    for (an_attribute_ptr a {r->source_corresp.attributes}; a; a = a->next)
    {
        if (is_registered_cerastes(a))
        {
            return true;
        }
    }
    return false;
}

// The constant that names the callee of a dependent call (a template-parameter
// constant of kind tpck_unknown_function, or tpck_template_ref for `f<T>(x)`, which
// holds the unknown function in its `con`), or null.
a_constant_ptr unknown_callee_constant(a_constant_ptr c)
{
    if (c == nullptr || c->kind != ck_template_param)
    {
        return nullptr;
    }
    const auto& tp {c->variant.template_param};
    if (tp.kind == tpck_unknown_function)
    {
        return c;
    }
    if (tp.kind == tpck_template_ref)
    {
        return tp.variant.template_ref.con;
    }
    return nullptr;
}

// The specification functions of <cerastes.h> (namespace cerastes).
bool is_spec_name(const char* n)
{
    return n != nullptr &&
           (std::strcmp(n, "old") == 0 || std::strcmp(n, "owns") == 0 || std::strcmp(n, "reads") == 0 ||
            std::strcmp(n, "live") == 0 || std::strcmp(n, "forall") == 0 || std::strcmp(n, "owns_range") == 0 ||
            std::strcmp(n, "reads_range") == 0 || std::strcmp(n, "owns_block") == 0 ||
            // record 0075 item 3: `owns_string` only; the bare `string` and `strlen` stay out (an unqualified `strlen(p)` in a template body is ordinary code)
            std::strcmp(n, "owns_string") == 0);
}

// Whether `ns` (an alias resolved) is the namespace cerastes declared in the
// global namespace.
a_namespace_ptr resolve_alias(a_namespace_ptr ns)
{
    for (int guard {0}; ns != nullptr && ns->is_namespace_alias && guard < 64; ++guard)
    {
        ns = ns->variant.assoc_namespace;
    }
    return ns;
}

bool is_cerastes_namespace(a_namespace_ptr ns)
{
    ns = resolve_alias(ns);
    if (ns == nullptr || ns->source_corresp.name == nullptr || std::strcmp(ns->source_corresp.name, "cerastes") != 0)
    {
        return false;
    }
    a_scope_ptr parent {ns->source_corresp.parent_scope};
    return parent == nullptr || parent->kind == sck_file;
}

bool scope_is_cerastes_namespace(a_scope_ptr sp)
{
    return sp != nullptr && (sp->kind == sck_namespace || sp->kind == sck_namespace_extension) &&
           is_cerastes_namespace(sp->variant.assoc_namespace);
}

// Whether the translation unit declares namespace cerastes at all (that is,
// <cerastes.h> or an equivalent declaration is visible).  Without it no name can
// denote a specification function.
bool cerastes_namespace_in_tu()
{
    static int cached {-1};
    if (cached < 0)
    {
        cached = 0;
        a_scope_ptr file {il_header.region_scope_entry[FILE_SCOPE_REGION_NUMBER]};
        for (a_namespace_ptr ns {file ? file->namespaces : nullptr}; ns; ns = ns->next)
        {
            if (is_cerastes_namespace(ns))
            {
                cached = 1;
                break;
            }
        }
    }
    return cached == 1;
}

// Whether qualified lookup of `name` in namespace `ns` can find a function of
// namespace cerastes: `ns` is cerastes, or (transitively) has a using-directive
// for it, or a using-declaration of `name` from it.
// `visited` holds the namespaces already searched (CP8: without it, chains of
// directives took exponential time, and a cycle reached the depth limit).
bool namespace_reaches_cerastes(a_namespace_ptr ns, const char* name, int depth, std::set<a_namespace_ptr>& visited)
{
    ns = resolve_alias(ns);
    if (ns == nullptr || depth > 64)
    {
        return ns != nullptr; // too deep: fail closed
    }
    if (!visited.insert(ns).second)
    {
        return false; // searched already
    }
    if (is_cerastes_namespace(ns))
    {
        return true;
    }
    a_scope_ptr sp {ns->variant.assoc_scope};
    if (sp == nullptr)
    {
        return true; // unknown: fail closed
    }
    for (a_using_decl_ptr u {sp->using_directives}; u; u = u->next)
    {
        if (u->entity.kind == iek_namespace &&
            namespace_reaches_cerastes(reinterpret_cast<a_namespace_ptr>(u->entity.ptr), name, depth + 1, visited))
        {
            return true;
        }
    }
    for (a_using_decl_ptr u {sp->using_declarations}; u; u = u->next)
    {
        a_source_correspondence* scp {nullptr};
        if (u->entity.kind == iek_routine)
        {
            scp = &reinterpret_cast<a_routine_ptr>(u->entity.ptr)->source_corresp;
        }
        else if (u->entity.kind == iek_template)
        {
            scp = &reinterpret_cast<a_template_ptr>(u->entity.ptr)->source_corresp;
        }
        if (scp && scp->name && std::strcmp(scp->name, name) == 0 && scope_is_cerastes_namespace(scp->parent_scope))
        {
            return true;
        }
    }
    return false;
}

// The specification function that a dependent callee names, or null.  This
// fails CLOSED (CP7 audit): once namespace cerastes is declared in the
// translation unit,
// - an UNQUALIFIED `old(x)` (or owns, reads, forall, owns_range) is taken to be
//   the specification function, whatever using-directives are in effect where
//   it is written (argument-dependent lookup of a user function with the same
//   name is a documented limitation: qualify it);
// - a QUALIFIED name is the specification function unless its qualifier is a
//   namespace from which qualified lookup cannot reach cerastes (`mine::old`),
//   or a class (`S::old`, a member).
// Without namespace cerastes in the translation unit nothing is one.
const char* dependent_spec_callee(a_constant_ptr c)
{
    a_constant_ptr k {unknown_callee_constant(c)};
    if (k == nullptr || !is_spec_name(k->source_corresp.name))
    {
        return nullptr;
    }
    if (!cerastes_namespace_in_tu())
    {
        return nullptr;
    }
    const char* name {k->source_corresp.name};
    // A template_ref's `con` need not be a template-parameter constant (CP7 #11):
    // read is_qualified_name only when it is; otherwise treat it as qualified and
    // let the qualifier decide (failing closed when it is unknown).
    const bool qualified {
        static_cast<bool>(k->kind == ck_template_param ? k->variant.template_param.is_qualified_name : true)};
    if (!qualified)
    {
        return name;
    }
    a_scope_ptr scope {k->source_corresp.parent_scope};
    if (scope == nullptr)
    {
        return name; // unknown qualifier: fail closed
    }
    if (scope->kind == sck_namespace || scope->kind == sck_namespace_extension)
    {
        std::set<a_namespace_ptr> visited;
        return namespace_reaches_cerastes(scope->variant.assoc_namespace, name, 0, visited) ? name : nullptr;
    }
    if (scope->kind == sck_file)
    {
        return name; // `::old`: fail closed
    }
    return nullptr; // a class member
}

bool is_function_template(a_template_ptr t)
{
    return t->kind == templk_function || t->kind == templk_member_function;
}

// ---- Helpers -----------------------------------------------------------------

bool is_instance(a_routine_ptr r)
{
    return !r->is_prototype_instantiation && (r->is_template_function || r->assoc_template != nullptr);
}

// `detected during instantiation of "inc<int>"`, for a diagnostic found in an
// instance; empty otherwise.
std::string instance_name(a_routine_ptr r)
{
    std::string args;
    for (a_template_arg_ptr a {r->template_arg_list}; a; a = a->next)
    {
        if (a->kind == tak_start_of_pack_expansion)
        {
            continue;
        }
        if (!args.empty())
        {
            args += ", ";
        }
        args += render_template_arg(a);
    }
    std::string n {rname(r)};
    if (!args.empty())
    {
        n += "<" + args + ">";
    }
    return n;
}

std::string instance_context(a_routine_ptr r)
{
    if (r == nullptr || !is_instance(r))
    {
        return "";
    }
    return "detected during instantiation of \"" + instance_name(r) + "\"";
}

a_type_ptr return_type_of(a_routine_ptr r)
{
    a_type_ptr rt {r->type ? skip_typerefs(r->type) : nullptr};
    return (rt && rt->kind == tk_routine) ? rt->variant.routine.return_type : nullptr;
}

void add_scope_variables(a_scope_ptr sp, std::set<std::string>* names, std::set<a_variable_ptr>* vars)
{
    auto each = [&](a_variable_ptr list)
    {
        for (a_variable_ptr v {list}; v; v = v->next)
        {
            if (names && v->source_corresp.name)
            {
                names->insert(v->source_corresp.name);
            }
            if (vars)
            {
                vars->insert(v);
            }
        }
    };
    each(sp->nonstatic_variables);
    each(sp->variables);
    if (sp->kind == sck_function)
    {
        each(sp->variant.routine.parameters);
    }
    for (a_scope_ptr c {sp->scopes}; c; c = c->next)
    {
        if (c->kind == sck_block || c->kind == sck_condition)
        {
            add_scope_variables(c, names, vars);
        }
    }
}

bool is_member_of_class(a_scope_ptr sp)
{
    return sp != nullptr && sp->kind == sck_class_struct_union;
}

// Whether the class has a member named `name`: a data member, a static data
// member, a member function, a type or an enumerator declared in its scope.
bool class_has_member(a_type_ptr cls, const char* name)
{
    if (cls == nullptr || name == nullptr)
    {
        return false;
    }
    a_type_ptr t {skip_typerefs(cls)};
    if (!is_immediate_class_type(t))
    {
        return false;
    }
    for (a_field_ptr f {t->variant.class_struct_union.field_list}; f; f = f->next)
    {
        if (f->source_corresp.name && std::strcmp(f->source_corresp.name, name) == 0)
        {
            return true;
        }
    }
    a_class_type_supplement_ptr x {t->variant.class_struct_union.extra_info};
    a_scope_ptr sp {x ? x->assoc_scope : nullptr};
    if (sp == nullptr)
    {
        return false;
    }
    for (a_variable_ptr v {sp->variables}; v; v = v->next)
    {
        if (v->source_corresp.name && std::strcmp(v->source_corresp.name, name) == 0)
        {
            return true;
        }
    }
    for (a_routine_ptr r {sp->routines}; r; r = r->next)
    {
        if (r->source_corresp.name && std::strcmp(r->source_corresp.name, name) == 0)
        {
            return true;
        }
    }
    for (a_constant_ptr c {sp->constants}; c; c = c->next)
    {
        if (c->source_corresp.name && std::strcmp(c->source_corresp.name, name) == 0)
        {
            return true;
        }
    }
    for (a_type_ptr ty {sp->types}; ty; ty = ty->next)
    {
        if (ty->source_corresp.name && std::strcmp(ty->source_corresp.name, name) == 0)
        {
            return true;
        }
    }
    return false;
}

// The position of the first member of `cls` named `name` (as class_has_member
// finds it), or a null position.
a_source_position first_member_position(a_type_ptr cls, const char* name)
{
    a_source_position none {null_source_position};
    if (cls == nullptr || name == nullptr)
    {
        return none;
    }
    a_type_ptr t {skip_typerefs(cls)};
    if (!is_immediate_class_type(t))
    {
        return none;
    }
    a_source_position best {none};
    auto consider = [&](const a_source_correspondence& sc)
    {
        if (sc.name && std::strcmp(sc.name, name) == 0 && sc.decl_position.seq != 0U &&
            (best.seq == 0U || sc.decl_position.seq < best.seq ||
             (sc.decl_position.seq == best.seq && sc.decl_position.column < best.column)))
        {
            best = sc.decl_position;
        }
    };
    for (a_field_ptr f {t->variant.class_struct_union.field_list}; f; f = f->next)
    {
        consider(f->source_corresp);
    }
    a_class_type_supplement_ptr x {t->variant.class_struct_union.extra_info};
    a_scope_ptr sp {x ? x->assoc_scope : nullptr};
    if (sp != nullptr)
    {
        for (a_variable_ptr v {sp->variables}; v; v = v->next)
        {
            consider(v->source_corresp);
        }
        for (a_routine_ptr r {sp->routines}; r; r = r->next)
        {
            consider(r->source_corresp);
        }
        for (a_constant_ptr c {sp->constants}; c; c = c->next)
        {
            consider(c->source_corresp);
        }
        for (a_type_ptr ty {sp->types}; ty; ty = ty->next)
        {
            consider(ty->source_corresp);
        }
    }
    return best;
}

// Whether the class declares a member named `name` that the name written at
// `at` could not see (contract_name_hides_member): one declared at or after
// `at`.  A member declared before `at` was visible there, so the name was
// written qualified (`::limit`, CP7).  The position compared is the name's own
// (CP8: not the routine's, which is the definition's for a member defined
// outside its class); equal or unknown positions fail closed.
bool class_declares_member_later(a_type_ptr cls, const char* name, const a_source_position& at)
{
    if (!class_has_member(cls, name))
    {
        return false;
    }
    a_source_position m {first_member_position(cls, name)};
    if (m.seq == 0U || at.seq == 0U)
    {
        return true; // unknown: fail closed
    }
    return m.seq > at.seq || (m.seq == at.seq && m.column >= at.column);
}

// The object of a member access with casts (the implicit `const S *` of `this`
// in a const member function), conversions to a base class (an inherited
// member, CP7), `*` (`(*this).i`), `&` (the copy of `*this` captured by a
// `[*this]` lambda, CP8b) and the accesses to anonymous members
// (`this-><unnamed>.i`, and a lambda's capture fields, CP8) peeled off.
an_expr_node_ptr peel_member_object(an_expr_node_ptr obj)
{
    for (int guard {0}; obj != nullptr && obj->kind == enk_operation && guard < 1024; ++guard)
    {
        const auto& o {obj->variant.operation};
        if (o.operands == nullptr)
        {
            break;
        }
        const bool anonymous_member {(o.kind == eok_dot_field || o.kind == eok_points_to_field) &&
                                     o.operands->next != nullptr && o.operands->next->kind == enk_field &&
                                     o.operands->next->variant.field.ptr != nullptr &&
                                     o.operands->next->variant.field.ptr->source_corresp.name == nullptr};
        if (o.kind != eok_cast && o.kind != eok_base_class_cast && o.kind != eok_indirect && o.kind != eok_address_of &&
            !anonymous_member)
        {
            break;
        }
        obj = o.operands;
    }
    return obj;
}

// Whether a member reached through `obj` (peeled) is named unqualified: the
// object is `this`, or an unnamed object (the members of an anonymous union).
bool object_named_unqualified(an_expr_node_ptr obj)
{
    obj = peel_member_object(obj);
    if (obj == nullptr)
    {
        return false;
    }
    if (obj->kind == enk_param_ref)
    {
        return obj->variant.param_ref.param_num == 0U;
    }
    if (obj->kind == enk_variable && obj->variant.variable.ptr != nullptr)
    {
        return obj->variant.variable.ptr->is_this_parameter ||
               obj->variant.variable.ptr->source_corresp.name == nullptr;
    }
    return false;
}

// The routine a constant names by address: `&f` (ck_address) or `&S::f`, a pointer to a member function
// (ck_ptr_to_member, R4b), or null.
a_routine_ptr address_constant_routine(a_constant_ptr c)
{
    if (c == nullptr)
    {
        return nullptr;
    }
    if (c->kind == ck_address && c->variant.address.kind == abk_routine)
    {
        return c->variant.address.variant.routine;
    }
    if (c->kind == ck_ptr_to_member && c->variant.ptr_to_member.is_function_ptr)
    {
        return c->variant.ptr_to_member.variant.routine;
    }
    return nullptr;
}

// ---- R4d, R4e: where the specification functions are declared, and `old` -------------------------------

// R4d (cerastes_header_in_namespace): a specification function declared in a namespace `cerastes` that is not
// the global one (`namespace foo { #include <cerastes.h> }`).  Its callers name `foo::cerastes::owns`, which
// no check of this file recognizes as a specification function, so the call would be read as ordinary code.
// Reported where such a function is named.
bool is_spec_name_in_nested_cerastes_namespace(a_routine_ptr callee)
{
    if (callee == nullptr || !is_spec_name(callee->source_corresp.name))
    {
        return false;
    }
    a_scope_ptr sp {callee->source_corresp.parent_scope};
    if (sp == nullptr || (sp->kind != sck_namespace && sp->kind != sck_namespace_extension))
    {
        return false;
    }
    a_namespace_ptr ns {resolve_alias(sp->variant.assoc_namespace)};
    if (ns == nullptr || ns->source_corresp.name == nullptr || std::strcmp(ns->source_corresp.name, "cerastes") != 0)
    {
        return false;
    }
    a_scope_ptr parent {ns->source_corresp.parent_scope};
    return parent != nullptr && parent->kind != sck_file;
}

void check_namespaced_spec(an_expr_node_ptr e)
{
    if (e->kind != enk_routine)
    {
        return;
    }
    a_routine_ptr callee {e->variant.routine.ptr};
    if (is_spec_name_in_nested_cerastes_namespace(callee))
    {
        report(Diag::cerastes_header_in_namespace, e->position, {rname(callee)});
    }
}

// R4e (old_outside_ensures): `cerastes::old` is for `ensures` only.  In the body of a predicate or pure
// function it is meaningless too (there is no entry state to name): a call, its address, or a dependent
// name that may turn out to be it.
void check_old_in_spec_body(an_expr_node_ptr e)
{
    if (e->kind == enk_routine)
    {
        a_routine_ptr callee {e->variant.routine.ptr};
        if (callee != nullptr && rname(callee) == "cerastes::old")
        {
            report(Diag::old_outside_ensures, e->position);
        }
    }
    else if (e->kind == enk_constant)
    {
        const char* callee {dependent_spec_callee(e->variant.constant.ptr)};
        if (callee != nullptr && std::strcmp(callee, "old") == 0)
        {
            report(Diag::old_outside_ensures, e->position);
        }
        a_routine_ptr by_address {address_constant_routine(e->variant.constant.ptr)};
        if (by_address != nullptr && rname(by_address) == "cerastes::old")
        {
            report(Diag::old_outside_ensures, e->position);
        }
    }
}

// ---- Scanning an annotation argument -----------------------------------------

struct Scan
{
    a_type_ptr member_class {nullptr};              // contract of a member function: its class
    std::set<std::pair<int, std::string>> reported; // one diagnostic per kind and text per attribute
    Annot annot {Annot::none};
    a_routine_ptr owner {nullptr};
    std::string context;
    std::set<std::string> loop_names;     // invariant: names the loop declares
    std::set<a_variable_ptr> lambda_vars; // variables declared in lambdas of the argument
    std::set<an_expr_node_ptr> seen;
    std::set<a_lambda_ptr> lambdas;
    // Member functions called through an object other than `this` (`v.size()`):
    // named after `.`/`->`, never unqualified (CP7), so no shadowing check.
    std::set<an_expr_node_ptr> object_member_callees;
};
Scan* g_scan {nullptr};
bool g_error_injected {false}; // --cerastes_checks_selftest
bool g_type_injected {false};
bool g_signature_injected {false};
// Lambdas written in annotation arguments: their bodies are annotation code,
// not ordinary code (spec_call_in_code).
std::set<a_routine_ptr> g_annotation_lambda_routines;
std::set<a_lambda_ptr> g_lambdas_checked;
// The call operators of every lambda seen: a contract cannot be written on one,
// so its attributes are reported once, as annotation_on_lambda.
std::set<a_routine_ptr> g_lambda_routines;
// R4a: the expression nodes that may name a specification function: those of the argument trees of registered
// attributes (lambdas in them included) and of the bodies of specification functions.  Every other node that
// names one is ordinary code.
std::set<an_expr_node_ptr> g_exempt_nodes;
// The nodes of the values of ghost locals and ghost assignments (decision 0074 item 15): exempt from R4a and from the body walk's record of specification calls.
std::set<an_expr_node_ptr> g_ghost_value_nodes;
// Nodes that a body walk already recorded as a use of a specification function (reported or, for the body of a
// lambda in an annotation, excused).
std::set<an_expr_node_ptr> g_handled_nodes;
// The same for constants (`&cerastes::old<int>` in a specification body or an annotation).
std::set<a_constant_ptr> g_exempt_constants;

void note_lambda(a_lambda_ptr l);

// Reports from inside a scan: once per (diagnostic, text) per attribute, so that
// `0 <= i && i <= n && c == i` is one diagnostic about `i`, not three.
void scan_report(Scan& sc, Diag d, const a_source_position& at, std::vector<std::string> args = {})
{
    std::string key;
    for (const std::string& a : args)
    {
        key += a + "\x01";
    }
    if (!sc.reported.insert({static_cast<int>(d), key}).second)
    {
        return;
    }
    report(d, at, args, sc.context);
}

const char* side_effect_of(an_expr_operator_kind k)
{
    switch (k)
    {
        case eok_post_incr:
        case eok_post_decr:
        case eok_pre_incr:
        case eok_pre_decr:
            return "an increment or decrement";
        case eok_assign:
        case eok_add_assign:
        case eok_subtract_assign:
        case eok_multiply_assign:
        case eok_divide_assign:
        case eok_remainder_assign:
        case eok_shiftl_assign:
        case eok_shiftr_assign:
        case eok_and_assign:
        case eok_or_assign:
        case eok_xor_assign:
        case eok_padd_assign:
        case eok_psubtract_assign:
        case eok_bassign:
            return "an assignment";
        default:
            return nullptr;
    }
}

constexpr unsigned long kBudget {1000000U};
// The budget of shared expressions a traversal may follow.  The self-test lowers
// it to one, so that the first folded constant (an unnamed constant that records
// the expression it came from, such as `1 + 1`) exhausts it and the limit is
// reported (analysis_limit_reached).
unsigned long budget()
{
    return options().checks_selftest ? 1U : kBudget;
}

void scan_lambda_body(a_lambda_ptr l, an_expr_or_stmt_traversal_block_ptr tb, const a_source_position& at)
{
    a_routine_ptr r {l ? l->lambda_routine : nullptr};
    if (r == nullptr)
    {
        return;
    }
    a_scope_ptr sp {body_scope(r)};
    if (sp != nullptr)
    {
        add_scope_variables(sp, nullptr, &g_scan->lambda_vars);
        if (sp->assoc_block)
        {
            traverse_statement(sp->assoc_block, tb);
        }
    }
    // The lambda's own signature, a second net: the rescan of a lambda in a template's contract (fork series L/M)
    // could leave an error type in a parameter written `decltype(<function parameter>)` without any diagnostic (the
    // front end now reports that shape itself), and a body that does not use the parameter has no node of that type.
    // So the return type and every parameter type are checked too, not only the nodes of the body.  The body is scanned
    // first: when it already reported a substitution error for this attribute (an erroneous node or type), that error is
    // the one reported (once per attribute).
    bool reported_substitution_error {false};
    for (const auto& rep : g_scan->reported)
    {
        if (rep.first == static_cast<int>(Diag::annotation_substitution_error))
        {
            reported_substitution_error = true;
        }
    }
    if (reported_substitution_error)
    {
        return;
    }
    a_type_ptr rt {r->type ? skip_typerefs(r->type) : nullptr};
    if (rt == nullptr || rt->kind != tk_routine)
    {
        return;
    }
    bool bad {rt->variant.routine.return_type != nullptr && is_error_type(rt->variant.routine.return_type)};
    a_routine_type_supplement_ptr x {rt->variant.routine.extra_info};
    for (a_param_type_ptr p {x ? x->param_type_list : nullptr}; p; p = p->next)
    {
        a_type_ptr pt {p->type};
        if (options().checks_selftest && !g_signature_injected)
        {
            // self-test: the first parameter type that this check reads is an error type (no source reaches it)
            g_signature_injected = true;
            pt = error_type();
        }
        if (pt != nullptr && is_error_type(pt))
        {
            bad = true;
        }
    }
    if (bad)
    {
        scan_report(*g_scan, Diag::annotation_substitution_error, at, {"error type"});
    }
}

void scan_on_expr(an_expr_node_ptr e, an_expr_or_stmt_traversal_block_ptr tb)
{
    Scan& sc {*g_scan};
    if (!sc.seen.insert(e).second)
    {
        tb->suppress_subtree_walk = TRUE;
        return;
    }
    g_exempt_nodes.insert(e);
    check_namespaced_spec(e);
    // An erroneous node: the front end gives up on an argument it cannot
    // substitute (for example a lambda in an instance's contract) without always
    // reporting it.  Never read such an annotation as meaning anything.
    an_expr_node_kind seen_kind {static_cast<an_expr_node_kind>(e->kind)};
    if (options().checks_selftest && !g_error_injected)
    {
        // Self-test: the first node of the first annotation is read as an error node,
        // to prove that the check fires (no source reaches it).
        g_error_injected = true;
        seen_kind = enk_error;
    }
    if (seen_kind == enk_error)
    {
        scan_report(sc, Diag::annotation_substitution_error, e->position, {"error expression"});
    }
    else if (options().checks_selftest && !g_type_injected && g_error_injected)
    {
        g_type_injected = true; // self-test: the second node has an error type
        scan_report(sc, Diag::annotation_substitution_error, e->position, {"error type"});
    }
    else if (e->type != nullptr && is_error_type(e->type))
    {
        scan_report(sc, Diag::annotation_substitution_error, e->position, {"error type"});
    }
    // A read of a volatile object: the glvalue-to-prvalue conversion clears
    // is_lvalue and keeps the glvalue's type in orig_lvalue_type (il_def.h:15003).
    if (e->orig_lvalue_type != nullptr && !e->is_lvalue && !e->is_xvalue &&
        is_volatile_qualified_type(e->orig_lvalue_type))
    {
        scan_report(sc, Diag::annotation_side_effect, e->position, {"a read of a volatile object"});
    }
    switch (e->kind)
    {
        case enk_operation:
        {
            const auto& op {e->variant.operation};
            if (const char* what = side_effect_of(op.kind))
            {
                scan_report(sc, Diag::annotation_side_effect, e->position, {what});
            }
            else if (op.kind == eok_dot_member_call && seq_class_routine(direct_callee(e)) == SeqMember::assign)
            {
                // the class's assignment, nested in an annotation (the ghost statement's own is its root and is not scanned)
                scan_report(sc, Diag::annotation_side_effect, e->position, {"an assignment"});
            }
            // A member named through `this` (implicitly or not) that has the name of a
            // variable the loop declares: the loop's variable cannot be what it names.
            if ((op.kind == eok_dot_field || op.kind == eok_points_to_field) && op.operands != nullptr &&
                op.operands->next != nullptr && op.operands->next->kind == enk_field)
            {
                a_field_ptr f {op.operands->next->variant.field.ptr};
                if (f && f->source_corresp.name && sc.loop_names.count(f->source_corresp.name) &&
                    object_named_unqualified(op.operands))
                {
                    scan_report(sc, Diag::invariant_shadowed_by_loop_variable, e->position, {f->source_corresp.name});
                }
            }
            if ((op.kind == eok_dot_member_call || op.kind == eok_points_to_member_call) && op.operands != nullptr &&
                op.operands->next != nullptr && !object_named_unqualified(op.operands->next))
            {
                an_expr_node_ptr callee {op.operands};
                if (callee->kind == enk_operation && callee->variant.operation.operands != nullptr)
                {
                    callee = callee->variant.operation.operands; // an address of the routine
                }
                if (callee->kind == enk_routine)
                {
                    sc.object_member_callees.insert(callee);
                }
            }
            if (is_call_kind(op.kind) && sc.annot != Annot::ensures)
            {
                a_routine_ptr callee {direct_callee(e)};
                if (callee && rname(callee) == "cerastes::old")
                {
                    scan_report(sc, Diag::old_outside_ensures, e->position);
                }
            }
            break;
        }
        case enk_new_delete:
            scan_report(sc, Diag::annotation_side_effect, e->position, {"a new or delete expression"});
            break;
        case enk_throw:
            scan_report(sc, Diag::annotation_side_effect, e->position, {"a throw expression"});
            break;
        case enk_statement:
            scan_report(sc, Diag::statement_expression_in_annotation, e->position);
            break;
        case enk_routine:
        {
            a_routine_ptr r {e->variant.routine.ptr};
            const char* n {r ? r->source_corresp.name : nullptr};
            if (sc.object_member_callees.count(e))
            {
                break;
            }
            if (n && sc.loop_names.count(n))
            {
                scan_report(sc, Diag::invariant_shadowed_by_loop_variable, e->position, {n});
            }
            if (n && sc.member_class && !is_member_of_class(r->source_corresp.parent_scope) &&
                class_declares_member_later(sc.member_class, n, e->position))
            {
                scan_report(sc, Diag::contract_name_hides_member, e->position, {n, n});
            }
            break;
        }
        case enk_constant:
        {
            a_constant_ptr nc {e->variant.constant.ptr};
            // A named constant (an enumerator, a named constant) with the name of a
            // variable the loop declares, or of a member the class declares later.
            if (nc != nullptr && nc->kind != ck_template_param && nc->source_corresp.name != nullptr)
            {
                const char* n {nc->source_corresp.name};
                if (sc.loop_names.count(n))
                {
                    scan_report(sc, Diag::invariant_shadowed_by_loop_variable, e->position, {n});
                }
                if (sc.member_class && !is_member_of_class(nc->source_corresp.parent_scope) &&
                    class_declares_member_later(sc.member_class, n, e->position))
                {
                    scan_report(sc, Diag::contract_name_hides_member, e->position, {n, n});
                }
            }
            // A call of `cerastes::old` that depends on a template parameter is a
            // constant that names the callee (tpck_unknown_function, or tpck_template_ref
            // for old<T>(x)); in an instance the call is resolved and found above.
            const char* callee {dependent_spec_callee(e->variant.constant.ptr)};
            if (sc.annot != Annot::ensures && callee != nullptr && std::strcmp(callee, "old") == 0)
            {
                scan_report(sc, Diag::old_outside_ensures, e->position);
            }
            break;
        }
        case enk_variable:
        {
            a_variable_ptr v {e->variant.variable.ptr};
            if (v && v->source_corresp.name && sc.loop_names.count(v->source_corresp.name) && !sc.lambda_vars.count(v))
            {
                scan_report(sc, Diag::invariant_shadowed_by_loop_variable, e->position, {v->source_corresp.name});
            }
            if (v && v->source_corresp.name && sc.member_class && !sc.lambda_vars.count(v) &&
                !is_member_of_class(v->source_corresp.parent_scope) && v->source_corresp.enclosing_routine == nullptr &&
                class_declares_member_later(sc.member_class, v->source_corresp.name, e->position))
            {
                scan_report(sc, Diag::contract_name_hides_member, e->position,
                            {v->source_corresp.name, v->source_corresp.name});
            }
            break;
        }
        case enk_lambda:
        {
            a_lambda_ptr l {e->variant.init.source.lambda};
            if (l && (l->is_generic || l->has_template_param_list))
            {
                scan_report(sc, Diag::generic_lambda_in_annotation, e->position);
            }
            if (l && sc.lambdas.insert(l).second)
            {
                if (l->lambda_routine)
                {
                    g_annotation_lambda_routines.insert(l->lambda_routine);
                }
                note_lambda(l);
                scan_lambda_body(l, tb, e->position);
            }
            break;
        }
        default:
            break;
    }
}

// Follow the expression a folded constant records: `({ ... })` or `x = 1, 2`
// may have been folded to a constant, and the front end keeps what it came
// from.  Named constants (enumerators) are written elsewhere.
void scan_on_constant(a_constant_ptr c, an_expr_or_stmt_traversal_block_ptr tb)
{
    g_exempt_constants.insert(c);
    if (c->expr != nullptr && c->source_corresp.name == nullptr)
    {
        if (tb->shared_expr_budget != 0U && --tb->shared_expr_budget == 0U)
        {
            tb->terminate = TRUE;
            return;
        }
        traverse_expr(c->expr, tb);
        if (c->kind == ck_template_param && c->variant.template_param.kind == tpck_expression &&
            c->variant.template_param.variant.expr != nullptr && c->variant.template_param.variant.expr != c->expr)
        {
            traverse_expr(c->variant.template_param.variant.expr, tb);
        }
        tb->suppress_subtree_walk = TRUE;
    }
}

void scan_expression(an_expr_node_ptr root, Scan& sc)
{
    if (root == nullptr)
    {
        return;
    }
    Scan* saved {g_scan};
    g_scan = &sc;
    an_expr_or_stmt_traversal_block tb;
    clear_expr_or_stmt_traversal_block(&tb);
    tb.process_expr = scan_on_expr;
    tb.process_constant = scan_on_constant;
    tb.process_non_dynamic_constants = TRUE;
    tb.process_template_parameter_constants_and_expressions = TRUE;
    tb.process_expressions_for_constants = FALSE;
    tb.shared_expr_budget = budget();
    traverse_expr(root, &tb);
    if (tb.terminate && tb.shared_expr_budget == 0U)
    {
        scan_report(sc, Diag::analysis_limit_reached, root->position, {"the budget of shared expressions"});
    }
    g_scan = saved;
}

// ---- fold / unfold -----------------------------------------------------------

an_expr_node_ptr strip_to_call_candidate(an_expr_node_ptr e)
{
    for (int guard {0}; e && guard < 32; ++guard)
    {
        if (e->kind == enk_operation && e->variant.operation.kind == eok_parens && e->variant.operation.operands)
        {
            e = e->variant.operation.operands;
        }
        else if (e->kind == enk_constant && e->variant.constant.ptr && e->variant.constant.ptr->expr &&
                 e->variant.constant.ptr->source_corresp.name == nullptr &&
                 e->variant.constant.ptr->kind != ck_template_param)
        {
            e = e->variant.constant.ptr->expr; // a call of a constexpr predicate, folded
        }
        else
        {
            break;
        }
    }
    return e;
}

bool dependent(an_expr_node_ptr e)
{
    if (e == nullptr)
    {
        return false;
    }
    if (e->type != nullptr && is_template_dependent_type(e->type))
    {
        return true;
    }
    return e->kind == enk_constant && e->variant.constant.ptr && e->variant.constant.ptr->kind == ck_template_param;
}

const std::string& real_cerastes_header();

// Record 0071 item 9 (F4): the one callee besides a predicate that `cerastes::fold` and `cerastes::unfold` admit, `cerastes_owns_block` of <cerastes.h> (the C spelling, both languages) with
// exactly one argument: `CERASTES_FOLD(cerastes_owns_block(v))` is the fold of the list instance over `v` when the reader finds `v` a pointer variable to a list node (any other argument:
// `unsupported_annotation` there, M8).  Positive identification: the name, the one argument, and the declaration in the real <cerastes.h> of this checkout (a function the program declares
// with that name is a callee that is not a predicate).
bool is_list_fold_callee(a_routine_ptr callee, an_expr_node_ptr call)
{
    if (rname(callee) != "cerastes_owns_block")
    {
        return false;
    }
    a_routine_ptr root {root_routine(callee)};
    const std::string& header {real_cerastes_header()};
    if (header.empty() || physical_path((root != nullptr ? root : callee)->source_corresp.decl_position) != header)
    {
        return false;
    }
    size_t operands {0U};
    for (an_expr_node_ptr o {call->variant.operation.operands}; o != nullptr; o = o->next)
    {
        ++operands;
    }
    return operands == 2U; // the callee and its one argument
}

void check_fold(an_attribute_ptr a, an_expr_node_ptr root, const std::string& context)
{
    const std::string what {a->name ? a->name : "fold"};
    an_expr_node_ptr e {strip_to_call_candidate(root)};
    if (e == nullptr)
    {
        return;
    }
    const bool is_call {e->kind == enk_operation && is_call_kind(e->variant.operation.kind) &&
                        !e->variant.operation.call_uses_operator_syntax};
    if (!is_call)
    {
        if (dependent(e))
        {
            return; // decided in each instance
        }
        report(Diag::fold_argument_not_call, e->position, {what}, context);
        return;
    }
    a_routine_ptr callee {direct_callee(e)};
    if (callee == nullptr)
    {
        an_expr_node_ptr first {e->variant.operation.operands};
        if (dependent(e) || dependent(first))
        {
            return; // a dependent callee: decided in each instance
        }
        report(Diag::fold_argument_not_call, e->position, {what}, context);
        return;
    }
    if (!marked(callee, Annot::predicate) && !is_list_fold_callee(callee, e))
    {
        report(Diag::fold_callee_not_predicate, e->position, {rname(callee), what}, context);
    }
}

// ---- Attributes ----------------------------------------------------------------

void check_attribute(an_attribute_ptr a, a_routine_ptr owner, a_statement_ptr stmt)
{
    Annot k {classify(a)};
    if (k == Annot::none)
    {
        return;
    }
    if (k == Annot::owning && arguments_of(a).empty())
    {
        // a parameter's marker (decision 0040 item 3): the encoder reads it
        return;
    }
    // `owning(n)` (decision 0060 item 13): its argument, the count, is an annotation expression over the earlier parameters and is checked like one
    // The initialization markers (decision 0042): no argument list; the encoder reads them on the parameter or the local.
    if (k == Annot::uninit || k == Annot::ref_to_uninit || k == Annot::must_init || k == Annot::not_invalidating)
    {
        return;
    }
    const std::string context {instance_context(owner)};
    // `decreases` before a loop is the loop's measure (like `invariant`); on a function it is a contract.
    const bool function_form {is_contract(k) && stmt == nullptr};
    if (function_form && a->syntactic_location != al_post_func)
    {
        report(Diag::contract_not_after_parameters, a->position, {a->name}, context);
    }

    Scan sc;
    sc.annot = k;
    sc.owner = owner;
    sc.context = context;
    if (function_form && owner != nullptr && is_member_of_class(owner->source_corresp.parent_scope))
    {
        sc.member_class = owner->source_corresp.parent_scope->variant.assoc_type;
    }
    if ((k == Annot::invariant || k == Annot::decreases || k == Annot::keeps) && stmt != nullptr)
    {
        // A variable declared in the condition of a while or for loop.
        if ((stmt->kind == stmk_while || stmt->kind == stmk_for) && stmt->expr != nullptr &&
            stmt->expr->kind == enk_condition && stmt->expr->variant.condition != nullptr &&
            stmt->expr->variant.condition->scope != nullptr)
        {
            add_scope_variables(stmt->expr->variant.condition->scope, &sc.loop_names, nullptr);
        }
        if (stmt->kind == stmk_for)
        {
            a_for_loop_ptr f {stmt->variant.for_loop.extra_info};
            if (f && f->for_init_scope)
            {
                add_scope_variables(f->for_init_scope, &sc.loop_names, nullptr);
            }
        }
        else if (stmt->kind == stmk_range_based_for)
        {
            a_range_based_for_loop_ptr f {stmt->variant.range_based_for_loop.extra_info};
            if (f && f->iterator && f->iterator->source_corresp.name)
            {
                sc.loop_names.insert(f->iterator->source_corresp.name);
            }
            if (f && f->range_based_for_scope)
            {
                std::set<std::string> names;
                add_scope_variables(f->range_based_for_scope, &names, nullptr);
                for (const std::string& n : names)
                {
                    if (n != "__range" && n != "__begin" && n != "__end")
                    {
                        sc.loop_names.insert(n);
                    }
                }
            }
        }
    }
    for (const AnnotArg& g : arguments_of(a))
    {
        if (g.kind != AnnotArg::Kind::expression)
        {
            continue;
        }
        if (g.expr == nullptr)
        {
            scan_report(sc, Diag::annotation_substitution_error, g.raw->position, {"no expression"});
            continue;
        }
        scan_expression(g.expr, sc);
        if (k == Annot::fold || k == Annot::unfold)
        {
            check_fold(a, g.expr, context);
        }
    }
    // Fail closed (invariant 3): a part of the tree that the printer has no line
    // for, a parameter reference that the convention does not explain, a shared
    // node, a tree too deep, a lambda that is not a single return.
    bool side_effect_reported {false};
    for (const auto& r : sc.reported)
    {
        if (r.first == static_cast<int>(Diag::annotation_side_effect))
        {
            side_effect_reported = true;
        }
    }
    for (const TreeProblem& p : annotation_tree(a, owner, TreeMode::check, nullptr, 0).problems)
    {
        if (p.explained_by_side_effect && side_effect_reported)
        {
            continue;
        }
        scan_report(sc, Diag::unsupported_annotation_expression, p.at, {p.what});
    }
}

// ---- Lambdas -------------------------------------------------------------------

// A cerastes attribute written on a lambda (`[] [[cerastes::requires(..)]] () {}`
// attaches to the closure's operator()): a lambda cannot carry a contract.
void note_lambda(a_lambda_ptr l)
{
    if (!g_lambdas_checked.insert(l).second)
    {
        return;
    }
    a_routine_ptr r {l->lambda_routine};
    if (r == nullptr)
    {
        return;
    }
    g_lambda_routines.insert(r);
    for (an_attribute_ptr a {r->source_corresp.attributes}; a; a = a->next)
    {
        if (is_registered_cerastes(a))
        {
            report(Diag::annotation_on_lambda, a->position, {a->name ? a->name : "?"});
        }
    }
}

// ---- Routines ------------------------------------------------------------------

// Whether a parameter pack of `r` is followed by another parameter.  The
// self-test perturbs the data, not the test: it appends a parameter to the list.
bool has_pack_before_last(a_routine_ptr r)
{
    a_type_ptr rt {r->type ? skip_typerefs(r->type) : nullptr};
    if (rt == nullptr || rt->kind != tk_routine)
    {
        return false;
    }
    a_routine_type_supplement_ptr x {rt->variant.routine.extra_info};
    std::vector<bool> is_pack;
    for (a_param_type_ptr p {x ? x->param_type_list : nullptr}; p; p = p->next)
    {
        is_pack.push_back(p->is_parameter_pack);
    }
    if (options().checks_selftest && !is_pack.empty())
    {
        is_pack.push_back(false);
    }
    for (size_t i {0U}; i + 1U < is_pack.size(); ++i)
    {
        if (is_pack[i])
        {
            return true;
        }
    }
    return false;
}

// The line and column of the first `module` declaration of the primary source
// file (`module m;`, `export module m;`, `module m:p;`).  The front end drops
// the declaration's position before the back end runs, so the text is read
// again; line 1 if it cannot be found.
DiagPos module_declaration_position()
{
    DiagPos p;
    a_source_file_ptr f {il_header.primary_source_file};
    if (f == nullptr || f->full_name == nullptr)
    {
        return p;
    }
    p.known = true;
    p.file = f->file_name ? f->file_name : f->full_name;
    p.full_name = f->full_name;
    p.line = 1U;
    p.col = 0U;
    std::ifstream in(f->full_name);
    std::string line;
    auto word = [&](size_t& i, const char* w)
    {
        size_t n {std::strlen(w)};
        if (line.compare(i, n, w) != 0)
        {
            return false;
        }
        if (i + n < line.size() && (std::isalnum(static_cast<unsigned char>(line[i + n])) || line[i + n] == '_'))
        {
            return false;
        }
        i += n;
        return true;
    };
    for (unsigned long n {1U}; std::getline(in, line); ++n)
    {
        size_t i {0U};
        while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i])))
        {
            ++i;
        }
        const size_t start {i};
        if (word(i, "export"))
        {
            while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i])))
            {
                ++i;
            }
        }
        if (!word(i, "module"))
        {
            continue;
        }
        while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i])))
        {
            ++i;
        }
        if (i < line.size() && (std::isalpha(static_cast<unsigned char>(line[i])) || line[i] == '_'))
        {
            p.line = n;
            p.col = start + 1U;
            break;
        }
    }
    return p;
}

// C++20 modules (0006 item 10): contracts on imported entities are not carried
// through module files, so a module unit or an import is rejected.  A module
// unit is recognised by trans_unit_module (trans_unit.h:257), which the front
// end sets once it has seen a module declaration.
void check_modules()
{
    if (trans_unit_module != nullptr &&
        (trans_unit_module->kind == mk_unit || trans_unit_module->kind == mk_unit_partition))
    {
        report_at(Diag::modules_unsupported, module_declaration_position());
    }
    for (a_module_import_decl_ptr i {il_header.imported_modules}; i; i = i->next)
    {
        if (!i->impl_unit_importing_self)
        {
            report(Diag::modules_unsupported, i->position);
        }
    }
}

// A source-level `#undef __CERASTES__` or `#define __CERASTES__` in any file read
// (decision 0008): the front end defines the macro itself, and user code that
// tests it would see another value.  (<cerastes.h> does not depend on it, so no
// annotation is lost; this is about the macro the program sees.)  The macro table
// is gone when the back end runs, so the text of the files is read: logical lines
// (line splices removed), comments blanked, the digraph `%:` read as `#`; a
// directive of that shape is an error even in a skipped #if block.  A file that
// cannot be read, or an include tree deeper than the cap, is an error too (the
// check could not be made).
constexpr int kIncludeDepthCap {256};

void report_scan_incomplete(const std::string& why, a_source_file_ptr f)
{
    DiagPos p;
    p.known = true;
    p.line = 1U;
    p.col = 0U;
    p.file = f && f->file_name ? f->file_name : "";
    p.full_name = f && f->full_name ? f->full_name : "";
    report_at(Diag::source_scan_incomplete, p, {why});
}

void scan_file_for_macro_change(a_source_file_ptr f)
{
    if (f == nullptr)
    {
        return;
    }
    if (f->full_name == nullptr)
    {
        return; // a generated entry (#line): no file of its own
    }
    std::ifstream in(f->full_name, std::ios::binary);
    if (!in)
    {
        report_scan_incomplete(std::string("cannot read \"") + f->full_name + "\"", f);
        return;
    }
    const std::string raw((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

    // Translation phase 2: backslash-newline splices are removed.
    std::string spliced;
    spliced.reserve(raw.size());
    for (size_t i {0U}; i < raw.size(); ++i)
    {
        if (raw[i] == '\\' && i + 1U < raw.size() && raw[i + 1U] == '\n')
        {
            ++i;
            continue;
        }
        if (raw[i] == '\\' && i + 2U < raw.size() && raw[i + 1U] == '\r' && raw[i + 2U] == '\n')
        {
            i += 2U;
            continue;
        }
        spliced += raw[i];
    }
    if (spliced.find("__CERASTES__") == std::string::npos)
    {
        return; // the common case
    }

    // The same text with the position (line, column) of every character in the
    // original file, so that a directive is reported where it is written.
    std::vector<std::pair<unsigned long, unsigned long>> where;
    std::string text;
    {
        unsigned long line {1U};
        unsigned long col {1U};
        where.reserve(raw.size());
        for (size_t i {0U}; i < raw.size(); ++i)
        {
            if (raw[i] == '\\' && i + 1U < raw.size() && raw[i + 1U] == '\n')
            {
                ++line;
                col = 1U;
                ++i;
                continue;
            }
            if (raw[i] == '\\' && i + 2U < raw.size() && raw[i + 1U] == '\r' && raw[i + 2U] == '\n')
            {
                ++line;
                col = 1U;
                i += 2U;
                continue;
            }
            text += raw[i];
            where.push_back({line, col});
            if (raw[i] == '\n')
            {
                ++line;
                col = 1U;
            }
            else
            {
                ++col;
            }
        }
    }
    // Translation phase 3: comments become one space (a block comment may span
    // lines: the directive continues after it); the newlines inside it go.
    std::string code;
    std::vector<std::pair<unsigned long, unsigned long>> cwhere;
    for (size_t i {0U}; i < text.size(); ++i)
    {
        if (text.compare(i, 2U, "/*") == 0)
        {
            size_t end {text.find("*/", i + 2U)};
            code += ' ';
            cwhere.push_back(where[i]);
            i = end == std::string::npos ? text.size() : end + 1U;
        }
        else if (text.compare(i, 2U, "//") == 0)
        {
            while (i < text.size() && text[i] != '\n')
            {
                ++i;
            }
            --i; // the newline stays
        }
        else
        {
            code += text[i];
            cwhere.push_back(where[i]);
        }
    }
    // Directives: logical lines of the comment-free text.
    size_t pos {0U};
    while (pos < code.size())
    {
        size_t eol {code.find('\n', pos)};
        if (eol == std::string::npos)
        {
            eol = code.size();
        }
        const std::string line {code.substr(pos, eol - pos)};
        const size_t base {pos};
        pos = eol + 1U;
        if (line.find("__CERASTES__") == std::string::npos)
        {
            continue;
        }
        size_t i {0U};
        auto skip_ws = [&]
        {
            while (i < line.size() &&
                   (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\f' || line[i] == '\v'))
            {
                ++i;
            }
        };
        skip_ws();
        const size_t hash {i};
        if (i < line.size() && line[i] == '#')
        {
            ++i;
        }
        else if (line.compare(i, 2U, "%:") == 0)
        {
            i += 2U;
        }
        else
        {
            continue;
        }
        skip_ws();
        const char* what {nullptr};
        if (line.compare(i, 5U, "undef") == 0)
        {
            what = "undefined";
            i += 5U;
        }
        else if (line.compare(i, 6U, "define") == 0)
        {
            what = "redefined";
            i += 6U;
        }
        if (what == nullptr || i >= line.size() || !std::isspace(static_cast<unsigned char>(line[i])))
        {
            continue;
        }
        skip_ws();
        if (line.compare(i, 12U, "__CERASTES__") != 0)
        {
            continue;
        }
        if (i + 12U < line.size() && (std::isalnum(static_cast<unsigned char>(line[i + 12U])) || line[i + 12U] == '_'))
        {
            continue;
        }
        DiagPos p;
        p.known = true;
        p.file = f->file_name ? f->file_name : f->full_name;
        p.full_name = f->full_name;
        p.line = cwhere[base + hash].first;
        p.col = cwhere[base + hash].second;
        report_at(Diag::cerastes_macro_changed, p, {what});
    }
}

void scan_files_for_macro_change(a_source_file_ptr f, int depth)
{
    for (; f != nullptr; f = f->next)
    {
        if (depth >= kIncludeDepthCap)
        {
            report_scan_incomplete("the include tree is deeper than " + std::to_string(kIncludeDepthCap) + " levels",
                                   f);
            return;
        }
        scan_file_for_macro_change(f);
        scan_files_for_macro_change(f->first_child_file, depth + 1);
    }
}

void check_macro_unchanged()
{
    a_source_file_ptr primary {il_header.primary_source_file};
    if (primary == nullptr)
    {
        return;
    }
    scan_file_for_macro_change(primary);
    scan_files_for_macro_change(primary->first_child_file, 0);
}

// ---- R4c: a #define or #undef of a name the annotations depend on (decision 0008 item 2) -----------
// The preprocessor's own record (RECORD_MACROS_IN_IL): every #define and #undef that was in an active
// group, with its position.  A directive outside the real <cerastes.h> of this checkout that defines or
// undefines
//  * `cerastes`, an attribute name, a specification-function name, `CERASTES_H` or a `CERASTES_*` macro
//    (the header's own macros),
//  * or any predefined macro (`#define ensures requires` turned postconditions into preconditions;
//    `#undef __cplusplus` made the header expand to nothing).  That includes `__has_cpp_attribute` in C++
//    and `__has_c_attribute` in C, the feature tests that decide whether the header expands the macros.
//    They are protected by being predefined, not by name: in the other language a system header
//    (sys/cdefs.h) defines the one that is not (`#ifndef __has_cpp_attribute`) and it means nothing there,
// is an error.  A macro of the command line has no position: it is reported at none (the drivers refuse
// such options themselves; this keeps the front end honest when run directly).
const std::string& real_cerastes_header()
{
    static const std::string path {canonical_path(std::string(CERASTES_SOURCE_INCLUDE_DIR) + "/cerastes.h")};
    return path;
}

bool is_protected_macro_name(const std::string& n, const std::set<std::string>& predefined)
{
    static const char* const fixed[] {
        "cerastes", "requires", "ensures", "invariant", "check", "fold", "unfold", "predicate", "pure", "decreases",
        "old", "owns", "reads", "live", "forall", "owns_range", "reads_range", "CERASTES_H", "owning", "uninit",
        "ref_to_uninit", "must_init", "not_invalidating", "cerastes_owns", "cerastes_reads", "cerastes_live",
        "cerastes_old_", "cerastes_old", "owns_block", "cerastes_owns_block", "cerastes_owns_vlibc_block",
        "cerastes_zeroed", "cerastes_owns_range", "cerastes_reads_range", "cerastes_forall",
        // record 0075 items 3 and 4
        "cerastes_string", "cerastes_owns_string", "cerastes_strlen", "owns_string",
        // decision 0069 item 11
        "cerastes_unfolding", "cerastes_unfolding_", "cerastes_old_value", "cerastes_old_value_",
        // record 0077 item 11: the loop clause's attribute name and `cerastes_whole`
        "keeps", "cerastes_whole", "cerastes_whole_",
        // decision 0074 item 13 (M4.5f3 Part E): the attribute name `ghost` of `CERASTES_GHOST` and `CERASTES_LEMMA`
        "ghost",
        // decision 0074 items 1 and 2 (`CERASTES_GHOST` and `CERASTES_LEMMA` are protected by their prefix)
        "cerastes_seq", "cerastes_seq_empty", "cerastes_seq_of", "cerastes_seq_len", "cerastes_seq_at",
        "cerastes_seq_concat", "cerastes_seq_take", "cerastes_seq_drop", "cerastes_seq_tag_", "cerastes_seq_any_",
        "cerastes_seq_new_", "cerastes_seq_op_", "cerastes_seq_at_", "cerastes_seq_len_",
        // the guard of <cerastes.h> in C is this declaration (0008 item 2): a macro of the name would take it away
        "_Static_assert"};
    for (const char* f : fixed)
    {
        if (n == f)
        {
            return true;
        }
    }
    if (n.compare(0U, 9U, "CERASTES_") == 0)
    {
        return true;
    }
    return predefined.count(n) != 0U;
}

std::string macro_name(a_macro_ptr m)
{
    if (m->source_corresp.name != nullptr)
    {
        return m->source_corresp.name;
    }
    // from the text: "#define NAME..." or "#undef NAME"
    if (m->text == nullptr)
    {
        return "";
    }
    const char* t {m->text};
    t += std::strncmp(t, "#undef", 6U) == 0 ? 6 : std::strncmp(t, "#define", 7U) == 0 ? 7 : 0;
    while (*t == ' ' || *t == '\t')
    {
        ++t;
    }
    const char* e {t};
    while (std::isalnum(static_cast<unsigned char>(*e)) || *e == '_')
    {
        ++e;
    }
    return std::string(t, e);
}

// The logical file record of a directive (a `#pragma GCC system_header` starts a record of its own), or null.
a_source_file_ptr directive_file(a_macro_ptr m)
{
    if (m->is_command_line_definition || m->source_corresp.decl_position.seq == 0U)
    {
        return nullptr;
    }
    a_const_char* file {nullptr};
    a_const_char* full {nullptr};
    a_line_number line {0U};
    a_boolean at_end {FALSE};
    return conv_seq_to_file_and_line(m->source_corresp.decl_position.seq, &file, &full, &line, &at_end);
}

// A directive in a system file: EDG's flag on its file record (a --sys_include directory, or the pragma from its line
// on), which is what walk mode calls a system file everywhere (render.cpp); verify mode also requires 0011 item 4's rule
// by path, under which /usr/local/include, the -I directories and a user file that a system header includes are user
// files (audit, S5).
bool directive_in_system_file(a_macro_ptr m)
{
    a_source_file_ptr f {directive_file(m)};
    if (f == nullptr || !f->from_system_include_dir)
    {
        return false;
    }
    return !verify_config().on || !in_verified_file(m->source_corresp.decl_position);
}

// Whether a file record (an inclusion, or a pragma's record) starts strictly between two positions of the unit.
bool file_starts_between(a_source_file_ptr f, a_seq_number after, a_seq_number before)
{
    for (; f != nullptr; f = f->next)
    {
        if (f->first_seq_number > after && f->first_seq_number < before)
        {
            return true;
        }
        if (file_starts_between(f->first_child_file, after, before))
        {
            return true;
        }
    }
    return false;
}

// The first sequence number of <cerastes.h> in the list of files and their children; 0 when the unit does not include it.
a_seq_number header_start(a_source_file_ptr f, const std::string& header)
{
    a_seq_number first {0U};
    for (; f != nullptr; f = f->next)
    {
        const a_seq_number here {f->full_name != nullptr && canonical_path(f->full_name) == header
                                     ? f->first_seq_number
                                     : header_start(f->first_child_file, header)};
        if (here != 0U && (first == 0U || here < first))
        {
            first = here;
        }
    }
    return first;
}

// The guard of <cerastes.h> in C++ is a `static_assert` declaration (and C23's lemma anchor is one).  The name cannot be
// protected as the others are: C's <assert.h> defines it as a macro, and a program may define it after the header (decision
// 0074 item 13, rule R10, refuses its lemmas then).  So the program's own definition counts in front of the header, where it
// reaches the guard.
bool replaces_guard(a_macro_ptr m, const std::string& n, a_seq_number header)
{
    return n == "static_assert" && !m->is_undef && header != 0U && !directive_in_system_file(m) &&
           (m->is_command_line_definition || m->source_corresp.decl_position.seq < header);
}

void check_macros_in_il()
{
    std::set<std::string> predefined;
    // the last predefinition of each name: the state user code starts in
    std::map<std::string, a_macro_ptr> predefinition;
    for (a_macro_ptr m {il_header.macros}; m != nullptr; m = m->next)
    {
        if (m->is_predefined && !m->is_undef)
        {
            const std::string n {macro_name(m)};
            if (!n.empty())
            {
                predefined.insert(n), predefinition[n] = m;
            }
        }
    }
    // S5 (decision 0008 item 2, amended by record 0031 item 9): in a system file, an #undef of a predefined macro whose
    // next directive for that name is a #define of exactly the predefinition's text, in the same inclusion and with no
    // file included in between, is no change, and neither is that #define.  glibc's <stdint.h> undefines __INT64_C and
    // __UINT64_C and defines them again as the compiler did.  EDG's text is normalized (`c##L` and `c ## L` both read
    // "c ## L"; string literals are kept as written), so the comparison is exact.
    auto is_predefinition_text = [&](a_macro_ptr m, const std::string& n)
    {
        auto p {predefinition.find(n)};
        return p != predefinition.end() && !m->is_undef && m->object_like == p->second->object_like &&
               m->text != nullptr && p->second->text != nullptr && p->second->text[0] != '\0' &&
               std::strcmp(m->text, p->second->text) == 0;
    };
    std::set<a_macro_ptr> no_change;
    for (a_macro_ptr m {il_header.macros}; m != nullptr; m = m->next)
    {
        if (m->is_predefined || !m->is_undef || !directive_in_system_file(m))
        {
            continue;
        }
        const std::string n {macro_name(m)};
        if (n.empty() || predefinition.count(n) == 0U)
        {
            continue;
        }
        a_macro_ptr next {m->next};
        while (next != nullptr && macro_name(next) != n)
        {
            next = next->next;
        }
        if (next == nullptr || !is_predefinition_text(next, n) || !directive_in_system_file(next))
        {
            continue;
        }
        a_source_file_ptr f {directive_file(m)};
        if (f == nullptr || directive_file(next) != f)
        {
            continue; // the same inclusion, the same record
        }
        const a_seq_number from {m->source_corresp.decl_position.seq};
        const a_seq_number to {next->source_corresp.decl_position.seq};
        if (to <= from || file_starts_between(il_header.primary_source_file, from, to))
        {
            continue;
        }
        no_change.insert(m);
        no_change.insert(next);
    }
    const std::string& header {real_cerastes_header()};
    const a_seq_number guard {header_start(il_header.primary_source_file, header)};
    for (a_macro_ptr m {il_header.macros}; m != nullptr; m = m->next)
    {
        if (m->is_predefined && !m->is_undef)
        {
            continue; // the predefinition itself
        }
        const std::string n {macro_name(m)};
        if (n.empty() || (!is_protected_macro_name(n, predefined) && !replaces_guard(m, n, guard)))
        {
            continue;
        }
        // `-D__CERASTES__` (the front end's own definition) has its own check.
        if (n == "__CERASTES__")
        {
            continue;
        }
        if (no_change.count(m) != 0U)
        {
            continue;
        }
        if (!m->is_command_line_definition)
        {
            const std::string where {physical_path(m->source_corresp.decl_position)};
            if (!header.empty() && where == header)
            {
                continue;
            }
        }
        report(Diag::annotation_macro_changed, m->source_corresp.decl_position,
               {n, m->is_undef ? "undefined" : "defined"});
    }
}

// ---- R4d: the preprocessor channel (decision 0074 item 18, Audit G; the owner's rule, question Q-s3-4) -------------------------
// Every macro of <cerastes.h> expands its argument under cerastes and is empty for another compiler, so an operation that changes
// the preprocessor's state, written in an annotation's argument or reached from it through a macro, changes the program cerastes
// reads and not the one that is built.  Two operations do: `__COUNTER__` (each expansion increments it) and the `_Pragma`
// operator (`push_macro` and `pop_macro` redefine a macro for the rest of the file).  A program whose own files (the main file and
// every header that is not a system file) hold either as an identifier anywhere (code, an annotation, a macro definition; not in a
// comment, an ordinary string literal or a header name; the content of a raw string literal and of a character literal counts) is refused at the token.  The files are read again (the macro table is gone when the back end
// runs) with pp_scan.h's reading of the preprocessing tokens.  Two more spellings reach the same operations, and are refused too
// (positive identification of what the preprocessor can form, never a search of the text):
//  * a macro of any origin (an own file, a system file, the command line, predefined: the IL's macro list) whose replacement list
//    holds either, or names a macro that does (`_PSTL_PRAGMA`, `_LIBCPP_PUSH_MACROS`, glibc's `__glibc_macro_warning1`, a `-D`
//    macro): a tainted macro, refused by name where an own file writes it (a name all of whose reaching definitions are own is
//    refused at its definitions instead);
//  * token pasting, in the one rule below: the preprocessor forms an identifier by pasting tokens, and also by lexing again the text
//    of a paste that is not one valid token (the front end only warns, #1665, and lexes the joined text again: `X ## 1e+_Pragma`
//    yields `X1e`, `+` and `_Pragma`, and `X ## R"x(") _Pragma("p") )x"` yields `XR`, the ordinary string `"x("` and then live tokens,
//    a `_Pragma` that sat inside a raw string, and `0x1 ## 'a _Pragma("p") Q \'x'` yields the pp-number `0x1'a` and live tokens; premises that rounds 1 to 5 got wrong).  Three closures: the driver
//    makes #1665 an error; the reader reports every identifier run inside a pp-number, inside a raw string literal and inside a character literal, so the scan does
//    not depend on that error; and a `##` whose right operand is `__VA_OPT__`, `__VA_ARGS__` or a named variadic parameter (the
//    front end records no paste for #1665 there, so no diagnostic covers it; the GNU `, ## __VA_ARGS__` is no paste) is refused.  Round 7
//    (Audit G7, the owner's Q-s4-1) adds two refusals for what remains unchecked: a parameter between two pastes, `## p ##`, since the
//    front end records a paste only after a non-empty operand section (macro.c `prev_sect_len != 0`), so with an empty argument for `p`
//    the paste onto the right operand is unchecked and the joined text is lexed again, and a quote that opens no literal can then re-split
//    an ordinary string (the exception: both outer operands identifiers written in the list, which join into one identifier); and an
//    unterminated character or string literal, the second guard.
//    The set of identifiers the preprocessor can form is computed as a fixpoint (the pool: the own files' tokens, and the
//    replacement lists of every macro that is reachable, that is whose name is in the pool or is a concatenation of two or more
//    tokens of it), and a target or the name of a tainted macro that is a concatenation of two or more tokens of the pool is refused,
//    at the first own-file place that supplies one of its pieces.  `CAT(__COUN, TER__)`, `CAT(__glibc_macro_, warning1)(...)`,
//    `CAT(XY, ZW)` with `-DXYZW=__COUNTER__` and `CAT(__REPB_, PREFIX)(COUNTER__)` (glibc's `__##name`) are all that rule;
//  * (`__pragma` is no operator in the modes cerastes runs: a probe of this session reads it as a function name.)
// What the fixpoint and the reader do not model (open, fail closed where they are wrong): stringizing (`#x` makes a string literal, no
// identifier), the text of a file that changes on disk between the front end's read and ours, a macro the front end defines but the IL's
// list does not record (none known: the list is the preprocessor's own), a text-forming operator of the front end that this file does
// not list (none known), and the precise rule for which lexemes a failed paste lexes again differently (the reader reads every
// identifier character of the raw string literals, character literals and pp-numbers, over-approximating, and reads an ordinary string
// literal as one token: that holds only when the text before it is a complete token, and Audit G7 found it false after an unterminated
// literal or a stray quote that an unchecked paste joins to it, `a ## b ## c` with `b` empty (round 7 refuses the `## p ##` shape and every
// unterminated literal; a route this reading still misses is recorded open, and the precise rule would be the front end
// reporting a `__COUNTER__` expansion and a `_Pragma` execution itself, fork work, M5b).
const char* const kPpTargets[] {"__COUNTER__", "_Pragma"};
std::string unchecked_paste_what(const std::string& operand)
{
    return "a paste whose right operand is " + operand +
           " (the front end does not check that it forms one token, so it can form tokens that hide a _Pragma or "
           "__COUNTER__ written inside a raw string literal)";
}

// Round 7 (record 0074 item 18, "The unchecked paste"; Audit G7 finding 1).
std::string empty_middle_what(const std::string& parameter)
{
    return "the parameter \"" + parameter + "\" between two pastes (\"## " + parameter +
           " ##\": the front end checks that a paste forms one token only after a non-empty operand, so with an empty "
           "argument for \"" +
           parameter +
           "\" the paste onto the next operand is not checked and the joined text is lexed again, which can re-split a "
           "literal into live tokens that hide a _Pragma or __COUNTER__)";
}

std::string unterminated_literal_what(const std::string& opening)
{
    return "an unterminated character or string literal (" + opening +
           ") (a paste that the front end does not check makes it lex the joined text again, and a quote that opens no "
           "literal can re-split an ordinary string literal after it into live tokens that hide a _Pragma or "
           "__COUNTER__)";
}

// Decision 0011 item 7 (questions 1042 and 1603): the front end's type-transforming builtins (symbol_tbl.c,
// `type_transform_names`), each with the trait of <type_traits> to write instead.  The front end accepts them as type
// specifiers, in C++ only.  The IL's type reference of one is lost in an array bound, a `static_assert` or a `case` label and
// stands behind the library's trait too, so the text of the verified files is read.
struct TypeTransformBuiltin
{
    std::string_view name;
    const char* trait; // null: the library has none
};

constexpr TypeTransformBuiltin kTypeTransformBuiltins[] {
    {"__add_lvalue_reference", "std::add_lvalue_reference_t"},
    {"__add_pointer", "std::add_pointer_t"},
    {"__add_rvalue_reference", "std::add_rvalue_reference_t"},
    {"__decay", "std::decay_t"},
    {"__make_signed", "std::make_signed_t"},
    {"__make_unsigned", "std::make_unsigned_t"},
    {"__remove_all_extents", "std::remove_all_extents_t"},
    {"__remove_const", "std::remove_const_t"},
    {"__remove_cv", "std::remove_cv_t"},
    {"__remove_cvref", "std::remove_cvref_t"},
    {"__remove_extent", "std::remove_extent_t"},
    {"__remove_pointer", "std::remove_pointer_t"},
    {"__remove_reference", "std::remove_reference_t"},
    {"__remove_reference_t", "std::remove_reference_t"},
    {"__remove_restrict", nullptr},
    {"__remove_volatile", "std::remove_volatile_t"},
};

// The first place of each of the names in each verified file, for report_type_transform_builtins.
struct TypeTransformUse
{
    DiagPos at;
    const TypeTransformBuiltin* builtin;
};

std::vector<TypeTransformUse> g_type_transform_uses;

void note_type_transform_builtins(a_source_file_ptr f, const std::vector<PpIdentifier>& ids)
{
    for (const TypeTransformBuiltin& b : kTypeTransformBuiltins)
    {
        const PpIdentifier* first {nullptr};
        for (const PpIdentifier& id : ids)
        {
            if (id.name == b.name &&
                (first == nullptr || std::tie(id.line, id.col) < std::tie(first->line, first->col)))
            {
                first = &id;
            }
        }
        if (first != nullptr)
        {
            DiagPos p;
            p.known = true;
            p.file = f->file_name ? f->file_name : f->full_name;
            p.full_name = f->full_name;
            p.line = first->line;
            p.col = first->col;
            g_type_transform_uses.push_back({p, &b});
        }
    }
}

bool own_source_file(a_source_file_ptr f)
{
    if (f->full_name == nullptr)
    {
        return false; // a generated entry (#line): no file of its own
    }
    // verify mode: 0011 item 4's rule by path (a library file and a user file under /usr/local/include are the program's); walk mode: the front end's
    // flag, which is what that mode calls a system file everywhere (render.cpp)
    if (verify_config().on)
    {
        return !is_system_file(f->full_name);
    }
    return !f->from_system_include_dir;
}

void report_pp_scan_incomplete(const std::string& why, a_source_file_ptr f)
{
    DiagPos p;
    p.known = true;
    p.line = 1U;
    p.col = 0U;
    p.file = f && f->file_name ? f->file_name : "";
    p.full_name = f && f->full_name ? f->full_name : "";
    report_at(Diag::preprocessor_scan_incomplete, p, {why});
}

void collect_own_files(a_source_file_ptr f, int depth, std::vector<a_source_file_ptr>& out)
{
    for (; f != nullptr; f = f->next)
    {
        if (depth >= kIncludeDepthCap)
        {
            report_pp_scan_incomplete("the include tree is deeper than " + std::to_string(kIncludeDepthCap) + " levels",
                                      f);
            return;
        }
        if (own_source_file(f))
        {
            out.push_back(f);
        }
        collect_own_files(f->first_child_file, depth + 1, out);
    }
}

// Every macro the unit defined or the command line or the compiler predefined (the IL's macro list: no filter by origin), as the
// reader sees it: its name, the identifiers and the identifier-like numbers of its replacement list (a function-like macro's
// parameter names are left out: each is replaced by an argument, a token of the program or of another macro's list), and whether its
// directive is in an own file (the same predicate as the scan's: `own_source_file`; a command-line or predefined macro has no
// file, so it is never one).
struct PpMacro
{
    std::string name;
    std::vector<std::string> body;
    std::vector<std::string> numbers;
    bool own {false};
    std::string
        unchecked_paste; // the right operand of a `##` that the front end does not check (`__VA_OPT__`, `__VA_ARGS__`, a named variadic parameter), or empty
    std::string
        empty_middle; // the first parameter between two pastes that the rule refuses (`## p ##`; round 7), or empty
    std::string unterminated;  // the first unterminated character or string literal of the list (round 7), or empty
    bool command_line {false}; // defined on the command line (`-D`)
    std::string unreadable; // why the reader could not read the replacement-list text exactly (Audit A3's B1), or empty
    DiagPos
        where; // the `#define`'s place (known for a macro with a position, not for the command line or the compiler's)
    bool paste {false}; // the replacement-list text holds `##` or `%:%:` in its raw bytes (pp_raw_scan)
    std::vector<std::string>
        raw_body; // every raw run of identifier characters of the replacement-list text (parameters included)
    std::string comma_paste; // the variadic parameter after a `, ##` of the list (decision 0011 item 4), or empty
    std::string
        constant; // the first constant of the list that the front end evaluates otherwise (`PpHazards::constants`), or empty
    // of a system list, each constant of `PpHazards::constants` that starts with a digit and is not above 2^64 - 1, with the
    // macro of which it is the one argument (`M(n)`), or empty: not in `constant`, judged where a condition reaches the list
    std::vector<std::pair<std::string, std::string>> system_numbers;
    std::vector<PpNumberUse> number_uses; // the uses `M(n)` of the list (`PpHazards::number_calls`)
    bool joins_parameters {false};        // the list pastes two of its parameters to each other
    bool text_paste {false};              // the list has a paste whose left operand is no parameter
    bool predefined {false};              // one of the front end's own predefinitions
    std::string list;                     // the replacement-list text, blanks around it removed
    PpDefined defined;                    // the `defined`s of the list
    std::vector<PpIdentifier> strings;    // the string literals of the list (`PpHazards::strings`)
    bool object_like {false};
    std::string definition; // the IL's text after `define`: the name, the parameter list and the replacement list
    a_macro_ptr il {nullptr};
};

// The place of a macro's `#define`, unknown for one of the command line or the compiler (no file holds it).
DiagPos macro_definition_position(a_macro_ptr m)
{
    DiagPos where;
    a_const_char* file_name {nullptr};
    a_const_char* full_name {nullptr};
    a_line_number line {0U};
    a_boolean at_end {FALSE};
    if (conv_seq_to_file_and_line(m->source_corresp.decl_position.seq, &file_name, &full_name, &line, &at_end) !=
        nullptr)
    {
        where.known = true;
        where.file = file_name != nullptr ? file_name : (full_name != nullptr ? full_name : "");
        where.full_name = full_name != nullptr ? full_name : "";
        where.line = line;
        where.col = 0U;
    }
    return where;
}

// The IL's text of a macro is "#define NAME(p1,p2) body" or "#define NAME body" (macro.c, make_definition_string; a variadic
// parameter is `...` or `name...`): the index in `t` after the parameter list, and the parameter names.
size_t pp_macro_parameters(const std::string& t, bool object_like, std::set<std::string>& params, std::string& variadic)
{
    size_t i {t.find("define")};
    if (i == std::string::npos)
    {
        return 0U;
    }
    i += 6U;
    while (i < t.size() && (t[i] == ' ' || t[i] == '\t'))
    {
        ++i;
    }
    while (i < t.size() && (std::isalnum(static_cast<unsigned char>(t[i])) != 0 || t[i] == '_' || t[i] == '$' ||
                            static_cast<unsigned char>(t[i]) >= 0x80U))
    {
        ++i;
    }
    if (object_like || i >= t.size() || t[i] != '(')
    {
        return i;
    }
    const size_t close {t.find(')', i)};
    if (close == std::string::npos)
    {
        return i;
    }
    std::string cur;
    for (size_t k {i + 1U}; k <= close; ++k)
    {
        const char c {k == close ? ',' : t[k]};
        if (std::isalnum(static_cast<unsigned char>(c)) != 0 || c == '_' || c == '$' ||
            static_cast<unsigned char>(c) >= 0x80U)
        {
            cur += c;
        }
        else
        {
            if (!cur.empty())
            {
                params.insert(cur);
                if (t.compare(k, 3U, "...") == 0)
                {
                    variadic = cur; // `name...`, the GNU named variadic parameter
                }
            }
            cur.clear();
        }
    }
    params.insert("__VA_ARGS__");
    return close + 1U;
}

std::vector<PpMacro> pp_macro_definitions(bool cplusplus)
{
    std::vector<PpMacro> out;
    for (a_macro_ptr m {il_header.macros}; m != nullptr; m = m->next)
    {
        if (m->is_undef)
        {
            continue;
        }
        PpMacro d;
        d.name = macro_name(m);
        if (d.name.empty())
        {
            continue;
        }
        d.il = m;
        d.object_like = m->object_like != 0;
        if (m->text != nullptr && m->text[0] != '\0')
        {
            const std::string text {m->text};
            const size_t keyword {text.find("define")};
            // the whole text where it has no `define` and name after it (no text of the IL's)
            const size_t from_name {keyword == std::string::npos ? std::string::npos
                                                                 : text.find_first_not_of(" \t", keyword + 6U)};
            d.definition = from_name == std::string::npos ? text : text.substr(from_name);
            std::set<std::string> params;
            std::string variadic;
            const size_t from {pp_macro_parameters(text, m->object_like != 0, params, variadic)};
            std::vector<PpIdentifier> ids;
            std::vector<PpIdentifier> nums;
            std::vector<PpIdentifier> unchecked;
            PpHazards hazards;
            std::string why;
            // the "( " keeps a leading `#` of the body from reading as a directive.  A text the reader cannot read exactly is not read up to the failure
            // (Audit A3's B1): `unreadable` makes the callers refuse the program
            if (!pp_identifiers("( " + text.substr(from), cplusplus, ids, why, &nums, &unchecked, variadic, &hazards,
                                &params))
            {
                d.unreadable = why.empty() ? "the replacement list cannot be read exactly" : why;
            }
            if (!unchecked.empty())
            {
                d.unchecked_paste = unchecked.front().name;
            }
            if (!hazards.empty_middle.empty())
            {
                d.empty_middle = hazards.empty_middle.front().name;
            }
            if (!hazards.unterminated.empty())
            {
                d.unterminated = hazards.unterminated.front().name;
            }
            if (!hazards.comma_pastes.empty())
            {
                d.comma_paste = hazards.comma_pastes.front().name;
            }
            d.joins_parameters = !hazards.parameter_pastes.empty();
            d.text_paste = !hazards.text_pastes.empty();
            d.strings = hazards.strings;
            d.number_uses = hazards.number_calls;
            d.list = text.substr(from);
            d.list.erase(0U, d.list.find_first_not_of(" \t\r\n"));
            d.list.erase(d.list.find_last_not_of(" \t\r\n") + 1U);
            d.defined = pp_defined_uses(d.list, 0U, cplusplus);
            // A system file's or the front end's own list writes an unsuffixed decimal above 2^63 - 1 as the argument of a macro
            // that pastes a suffix onto it (`__UINT64_C(18446744073709551615)`): such a number is kept with that macro's name
            // and judged by `reached_causes`, which has every macro's definitions
            const a_source_file_ptr origin {directive_file(m)};
            const bool program {m->is_command_line_definition != 0 || (origin != nullptr && own_source_file(origin))};
            for (const PpIdentifier& k : hazards.constants)
            {
                if (program || std::isdigit(static_cast<unsigned char>(k.name[0])) == 0 || pp_above_u64(k.name))
                {
                    if (d.constant.empty())
                    {
                        d.constant = k.name;
                    }
                    continue;
                }
                const auto use {std::find_if(hazards.number_calls.begin(), hazards.number_calls.end(),
                                             [&](const PpNumberUse& c)
                                             {
                                                 return c.line == k.line && c.col == k.col;
                                             })};
                d.system_numbers.emplace_back(k.name, use == hazards.number_calls.end() ? std::string() : use->name);
            }
            // the raw bytes of the replacement-list text, not the reader's tokens (Audit A2's B1)
            d.paste = pp_raw_scan(text).paste;
            for (const PpIdentifier& r : pp_raw_scan(text.substr(from)).runs)
            {
                d.raw_body.push_back(r.name);
            }
            for (const PpIdentifier& id : ids)
            {
                if (params.count(id.name) == 0U)
                {
                    d.body.push_back(id.name);
                }
            }
            for (const PpIdentifier& n : nums)
            {
                d.numbers.push_back(n.name);
            }
        }
        const a_source_file_ptr f {directive_file(m)};
        d.own = f != nullptr && own_source_file(f);
        d.command_line = m->is_command_line_definition != 0;
        d.predefined = m->is_predefined != 0;
        if (f != nullptr && !d.unreadable.empty())
        {
            d.where = macro_definition_position(m);
        }
        out.push_back(std::move(d));
    }
    return out;
}

// A macro whose replacement-list text the reader cannot read exactly (a quote after a number that holds `$`, a high byte or a universal character
// name, where gcc and clang disagree; an unterminated raw string) is refused, with no position for a macro of the command line or the compiler
// and at its `#define` for one of a file (Audit A3's B1: reading it up to the failure let `-DX='DROP(0$'"'"'"'"') __OPTIMIZE__'` through).
void report_unreadable_macros(const std::vector<PpMacro>& defs)
{
    for (const PpMacro& d : defs)
    {
        if (d.unreadable.empty())
        {
            continue;
        }
        const std::string what {"the replacement list of the macro \"" + d.name + "\"" +
                                (d.command_line ? ", defined on the command line," : "") +
                                " cannot be read exactly: " + d.unreadable};
        report_at(Diag::preprocessor_scan_incomplete, d.where, {what});
    }
}

// The findings for macro texts of the command line, filled by `report_ambiguous_macros` and reported at the last gate
// (`report_command_line_ambiguities`): no file holds them
std::vector<std::string> g_command_line_ambiguities;

// Decision 0074 item 18, "The rule for them" (question 679): a macro text of the command line, a system file or the front end that the
// front end, GCC and Clang may not all read alike (pp_scan.h, `pp_macro_ambiguities`), refused once, at its `#define` or with no position.
// A macro of a verified file is read by the file's scan, in the file's own spelling.  A macro the reader cannot read is refused by
// `report_unreadable_macros`.  A macro of the command line is refused at the last gate, after the configuration macros, so that a program
// refused for another reason keeps exactly its errors (question 684).
void report_ambiguous_macros(const std::vector<PpMacro>& defs, bool cplusplus)
{
    for (const PpMacro& d : defs)
    {
        if (d.own || d.definition.empty() || !d.unreadable.empty())
        {
            continue;
        }
        const std::vector<PpAmbiguity> found {
            pp_macro_ambiguities(d.definition, cplusplus, d.command_line, d.object_like)};
        if (found.empty())
        {
            continue;
        }
        const std::string what {"the replacement list of the macro \"" + d.name + "\"" +
                                (d.command_line ? ", defined on the command line," : "") + " holds " +
                                found.front().cause};
        if (d.command_line)
        {
            g_command_line_ambiguities.push_back(what);
            continue;
        }
        report_at(Diag::ambiguous_source_text, macro_definition_position(d.il), {what});
    }
}

// The macros whose expansion reaches one of `targets` (`_Pragma` and `__COUNTER__`, record 0074 item 18; the configuration macros, decision 0011
// item 4): a closure over the names (every definition of a name counts).  `refused_at_definition`: the names all of whose reaching
// definitions are in own files, which the scan refuses there.  `reaches`, when given, maps each tainted name to the first target it was found
// to reach (through a chain of tainted names or directly).
void pp_tainted_macros(const std::vector<PpMacro>& defs, const std::set<std::string>& targets,
                       std::set<std::string>& tainted, std::set<std::string>& refused_at_definition,
                       std::map<std::string, std::string>* reaches = nullptr)
{
    std::vector<bool> reaches_target(defs.size(), false);
    for (bool changed {true}; changed;)
    {
        changed = false;
        for (size_t k {0U}; k < defs.size(); ++k)
        {
            if (reaches_target[k])
            {
                continue;
            }
            for (const std::string& b : defs[k].body)
            {
                const bool direct {targets.count(b) != 0U};
                const bool hit {direct || (tainted.count(b) != 0U && b != defs[k].name)};
                if (hit)
                {
                    reaches_target[k] = true;
                    changed = true;
                    tainted.insert(defs[k].name);
                    if (reaches != nullptr)
                    {
                        reaches->emplace(defs[k].name, direct ? b : (*reaches)[b]);
                    }
                    break;
                }
            }
        }
    }
    for (const std::string& n : tainted)
    {
        bool all_own {true};
        for (size_t k {0U}; k < defs.size(); ++k)
        {
            if (defs[k].name == n && reaches_target[k] && !defs[k].own)
            {
                all_own = false;
            }
        }
        if (all_own)
        {
            refused_at_definition.insert(n);
        }
    }
}

DiagPos config_pos(a_source_file_ptr f, unsigned long line, unsigned long col);

// The macros that `roots` reach: each root that names a macro, and every macro that a raw run of identifier characters of a
// reached macro's replacement list names (every definition of a name counts).  Over the raw runs, so that no quote hides a name.
std::set<std::string> pp_reached_macros(const std::map<std::string, std::vector<const PpMacro*>>& macros,
                                        std::vector<std::string> roots)
{
    std::set<std::string> reached;
    while (!roots.empty())
    {
        const std::string name {std::move(roots.back())};
        roots.pop_back();
        const auto it {macros.find(name)};
        if (it == macros.end() || !reached.insert(name).second)
        {
            continue;
        }
        for (const PpMacro* d : it->second)
        {
            roots.insert(roots.end(), d->raw_body.begin(), d->raw_body.end());
        }
    }
    return reached;
}

// ---- decision 0011 item 4, "No text that the front end's preprocessor evaluates otherwise than the compilers" (question 683) ----
// The front end, GCC and Clang read these texts alike and evaluate them differently; reported as `ambiguous_source_text`.

// The causes, each a noun phrase with its remedy
std::string comma_form_cause(const std::string& macro, const std::string& parameter)
{
    return "the GNU comma form `, ## " + parameter + "` of the macro \"" + macro +
           "\", used so that the front end, GCC and Clang may not all delete the comma (the front end deletes it before an empty "
           "argument; GCC and Clang keep it when the argument is there but empty, as it can be where the call comes through a "
           "macro): write `__VA_OPT__(,) " +
           parameter + "` in the macro";
}

const char* const kLineMacroCause {
    "`__LINE__` (in a macro call that spans lines and after a line splice the front end counts another line than GCC and Clang): "
    "write the number"};

std::string constant_cause(const std::string& token)
{
    if (token[0] == 'u' || token[0] == 'U')
    {
        return "the character constant `" + token +
               "` in a condition (unsigned for GCC and Clang, signed for the front end): write its value as an integer";
    }
    return "the integer constant `" + token +
           "` in a condition, which the front end takes for another value than GCC and Clang without a word (one above 2^64 - 1, "
           "or above 2^63 - 1 and signed for it): write it with a `u` suffix or use a smaller one";
}

const char* const kNonAsciiNameCause {
    "a macro's name, or a macro parameter's, that holds a character outside ASCII (the front end's `defined` is false for a "
    "macro of such a name where GCC's and Clang's is true): write the name with ASCII letters"};

const char* const kConditionStringCause {
    "a string literal in a condition (a condition can only drop it through a macro, and a quote read two ways, as in a raw "
    "string, can hide a `defined`): take it out of the condition"};

const char* const kPragmaArgumentCause {
    "a `#pragma push_macro` or `pop_macro` whose argument is not one plain string literal in parentheses (GCC and Clang take other "
    "forms than the front end): write `(\"NAME\")`"};

// GCC predefines the assertions `cpu`, `machine` and `system` (no other): after a `#` that a macro forms, which the front end
// takes for no assertion, one of them changes the value of a condition.  The first of them that `names` holds, or empty.
std::string predicate_name(const std::vector<std::string>& names)
{
    for (const std::string& n : names)
    {
        if (n == "cpu" || n == "machine" || n == "system")
        {
            return n;
        }
    }
    return std::string();
}

std::string predicate_cause(const std::string& name)
{
    return "the name `" + name +
           "` in a condition, which GCC reads as an assertion that it predefines after a `#` that a macro forms: use another name";
}

// A line of a verified file and what the reader found on it: an `#if` or `#elif` line, or a computed `#include`
struct LineSite
{
    DiagPos at;
    PpCondition line;
};

// What `check_preprocessor_operators` finds of this item in the verified files, reported at the last gate
// (`report_evaluated_otherwise`): the causes written in them, their conditions and their computed includes
std::vector<std::pair<DiagPos, std::string>> g_evaluated_places;
std::vector<LineSite> g_condition_sites;
std::vector<LineSite> g_include_sites;

// ---- the fixpoint over the identifiers the preprocessor can form ----------------------------------------------------------------
// A token is an identifier, or a run of identifier characters that starts with a digit (a pp-number's head, `1e`, `202002L`; the
// reader also reports the identifier runs inside a pp-number, `_Pragma` in `1e+_Pragma`, inside a raw string literal and inside a character literal), of the program's own files or of the
// replacement list of a macro that the preprocessor can reach.  The pool is the set of those tokens, each with its origin: the index of the first own-file place that supplies it (the
// place of the token itself, or of the token that reaches the macro whose list holds it; a smaller index is an earlier place).  A
// macro is reachable when its name is in the pool (the program or a reachable macro writes it) or is a concatenation of two or more
// tokens of the pool (a paste forms it: `CAT(__glibc_macro_, warning1)`); a reachable macro adds the tokens of its replacement
// list to the pool.  Pasting joins any two tokens, and the result is a token that pastes again, so a name is formable iff it is a
// concatenation of pool tokens, a number that starts with a digit (`__LINE__`, `__COUNTER__`, `201907L` of `__has_cpp_attribute`: a
// number the front end makes) counting as a token.  The
// targets (`__COUNTER__`, `_Pragma`) and the names of tainted macros (a replacement list that reaches a target) are what must not be
// formable; a tainted macro does not expand into the pool (reaching it is already a refusal).
constexpr size_t kNoPlace {static_cast<size_t>(-1)};

struct SvHash
{
    using is_transparent = void;

    size_t operator()(std::string_view s) const
    {
        return std::hash<std::string_view> {}(s);
    }
};

struct PpPool
{
    std::unordered_map<std::string, size_t, SvHash, std::equal_to<>> origin;
    size_t longest {0U};

    // true when the token is new or its origin is earlier than the one recorded
    bool add(const std::string& t, size_t place)
    {
        if (t.empty())
        {
            return false;
        }
        const auto [it, fresh] {origin.emplace(t, place)};
        longest = std::max(longest, t.size());
        if (fresh)
        {
            return true;
        }
        if (place < it->second)
        {
            it->second = place;
            return true;
        }
        return false;
    }
};

struct PpSpelling
{
    size_t origin {kNoPlace};
    std::vector<std::string> pieces;
};

// The best way to spell `name` as a concatenation of tokens of the pool (a number is a token too: digits and the identifier characters after them), in at least `min_pieces` (1 or
// 2) pieces: the earliest origin of a piece, then the fewest pieces.  False when there is none.
bool pp_spell(const std::string& name, const PpPool& pool, size_t min_pieces, bool fewest_first, PpSpelling& out)
{
    struct Cell
    {
        bool ok {false};
        size_t origin {kNoPlace};
        size_t count {0U};
        size_t from {0U};
        size_t from_class {0U};
    };
    // Reachability wants the earliest place (provenance); a report wants the spelling with the fewest pieces (the one a reader
    // recognises: `X` and `201907L`, not `X`, `2` and `01907L` because a `2` is written elsewhere), the earliest place breaking ties.
    const auto better = [&](const Cell& x, const Cell& y)
    {
        return fewest_first ? std::tie(x.count, x.origin) < std::tie(y.count, y.origin)
                            : std::tie(x.origin, x.count) < std::tie(y.origin, y.count);
    };
    const size_t n {name.size()};
    std::vector<std::array<Cell, 3U>> cell(n + 1U);
    cell[0][0].ok = true;
    const std::string_view sv {name};
    for (size_t i {0U}; i < n; ++i)
    {
        for (size_t c {0U}; c < 3U; ++c)
        {
            if (!cell[i][c].ok)
            {
                continue;
            }
            const Cell here {cell[i][c]};
            // A number the front end makes (`__LINE__`, `__COUNTER__`, `__INCLUDE_LEVEL__`, `__has_cpp_attribute(x)` = `201907L`, the
            // `YYYYMML` of `__has_c_attribute`, `__has_builtin`, `__has_feature`) is no token of any file or list, and a pp-number is
            // digits followed by identifier characters: a piece that starts with a digit is any run of identifier characters from there.
            size_t run_end {i};
            if (std::isdigit(static_cast<unsigned char>(name[i])) != 0)
            {
                while (run_end < n &&
                       (std::isalnum(static_cast<unsigned char>(name[run_end])) != 0 || name[run_end] == '_'))
                {
                    ++run_end;
                }
            }
            for (size_t j {i + 1U}; j <= n && j - i <= std::max(pool.longest, run_end - i); ++j)
            {
                size_t piece_origin {kNoPlace};
                bool piece {false};
                if (const auto it {pool.origin.find(sv.substr(i, j - i))}; it != pool.origin.end())
                {
                    piece = true;
                    piece_origin = it->second;
                }
                else if (j <= run_end)
                {
                    piece = true; // a number of the front end
                }
                if (!piece)
                {
                    continue;
                }
                Cell next;
                next.ok = true;
                next.origin = std::min(here.origin, piece_origin);
                next.count = here.count + 1U;
                next.from = i;
                next.from_class = c;
                Cell& dest {cell[j][std::min<size_t>(c + 1U, 2U)]};
                if (!dest.ok || better(next, dest))
                {
                    dest = next;
                }
            }
        }
    }
    size_t cls {3U};
    for (size_t c {min_pieces}; c < 3U; ++c)
    {
        if (cell[n][c].ok && (cls == 3U || better(cell[n][c], cell[n][cls])))
        {
            cls = c;
        }
    }
    if (n == 0U || cls == 3U)
    {
        return false;
    }
    out.origin = cell[n][cls].origin;
    out.pieces.clear();
    for (size_t j {n}; j != 0U;)
    {
        const Cell& c {cell[j][cls]};
        out.pieces.insert(out.pieces.begin(), name.substr(c.from, j - c.from));
        const size_t pc {c.from_class};
        j = c.from;
        cls = pc;
    }
    return true;
}

// Record 0017, the amendment "a closed list of accepted pragmas": adds to the output one entry for each `#pragma` line of the
// verified file `f` that is not on the list, rendered as its error.  `text`: what `pragmas` were scanned in.
void note_unlisted_pragmas(a_source_file_ptr f, const std::string& text, const std::vector<PpPragma>& pragmas)
{
    std::shared_ptr<const std::string> scanned; // one copy for the file's entries
    for (const PpPragma& x : pragmas)
    {
        if (pp_accepted_pragma(x.words))
        {
            continue;
        }
        DiagPos at;
        at.known = true;
        at.file = f->file_name ? f->file_name : f->full_name;
        at.full_name = f->full_name;
        at.line = x.line;
        at.col = x.col;
        // `#pragma` alone, or a blank and the words
        const std::string words {x.text.empty() ? std::string() : " " + x.text};
        if (scanned == nullptr)
        {
            scanned = std::make_shared<const std::string>(text);
        }
        verify_config().out.unlisted_pragmas.push_back(
            {f->full_name, x.line, x.last_line, x.col, rendered_error(Diag::unsupported_pragma, at, {words}), scanned});
    }
}

void check_preprocessor_operators()
{
    a_source_file_ptr primary {il_header.primary_source_file};
    if (primary == nullptr)
    {
        return;
    }
    const bool cplusplus {il_header.source_language != sl_C};
    std::vector<a_source_file_ptr> records;
    if (own_source_file(primary))
    {
        records.push_back(primary);
    }
    collect_own_files(primary->first_child_file, 0, records);
    const std::vector<PpMacro> defs {pp_macro_definitions(cplusplus)};
    report_unreadable_macros(defs);
    std::set<std::string> tainted;
    std::set<std::string> refused_at_definition;
    const std::set<std::string> pp_targets {std::begin(kPpTargets), std::end(kPpTargets)};
    pp_tainted_macros(defs, pp_targets, tainted, refused_at_definition);
    // what must not be formable: the targets and the names of tainted macros that are refused where they are written (an own-only
    // tainted macro is refused at its definition instead)
    std::set<std::string> triggers;
    for (const char* t : kPpTargets)
    {
        triggers.insert(t);
    }
    for (const std::string& t : tainted)
    {
        if (refused_at_definition.count(t) == 0U)
        {
            triggers.insert(t);
        }
    }
    std::map<std::string, std::vector<const PpMacro*>> macros; // a macro's name -> its definitions
    for (const PpMacro& d : defs)
    {
        macros[d.name].push_back(&d);
    }
    std::set<std::string> done;         // one read per file, whatever the number of inclusions
    std::set<std::string> refused_here; // the triggers the scan refused where they are written
    // Record 0075 item 10 (l): the lines (a file's full name, a line) where a written `__has_*` operator is refused below
    std::set<std::pair<std::string, unsigned long>> written_queries;
    std::vector<DiagPos> places; // the first place of each token of the program's own files
    PpPool pool;
    std::map<std::string, size_t> own_first;
    for (a_source_file_ptr f : records)
    {
        if (!done.insert(f->full_name).second)
        {
            continue;
        }
        std::ifstream in(f->full_name, std::ios::binary);
        if (!in)
        {
            report_pp_scan_incomplete(std::string("cannot read \"") + f->full_name + "\"", f);
            continue;
        }
        const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        std::vector<PpIdentifier> ids;
        std::vector<PpIdentifier> nums;
        std::vector<PpIdentifier> unchecked;
        PpHazards hazards;
        std::string why;
        const bool read {pp_identifiers(text, cplusplus, ids, why, &nums, &unchecked, std::string(), &hazards)};
        if (!read)
        {
            report_pp_scan_incomplete("\"" + std::string(f->full_name) + "\": " + why, f);
        }
        // Record 0017's closed list: the pragma lines that are not on it, refused by the driver at the last gate
        if (verify_config().on)
        {
            note_unlisted_pragmas(f, text, hazards.pragmas);
        }
        // Decision 0011 item 7: the type-transforming builtins, refused at the last gate (in C the front end refuses them)
        if (verify_config().on && cplusplus)
        {
            note_type_transform_builtins(f, ids);
        }
        // Decision 0074 item 18, "The rule for them" (question 679): a text that the front end, GCC and Clang do not all read alike
        for (const PpAmbiguity& a : pp_ambiguities(text, cplusplus))
        {
            if (a.only_if_read && (!read || !hazards.unterminated.empty()))
            {
                continue; // the file is refused already, for a reason of its own
            }
            DiagPos p;
            p.known = true;
            p.file = f->file_name ? f->file_name : f->full_name;
            p.full_name = f->full_name;
            p.line = a.line;
            p.col = 0U;
            report_at(Diag::ambiguous_source_text, p, {a.cause});
        }
        // Decision 0011 item 4 (question 683): texts read alike and evaluated differently, kept for the last gate
        {
            std::map<unsigned long, std::string> evaluated;            // line -> the first cause
            std::set<std::pair<unsigned long, unsigned long>> written; // where `#define` or `#undef` writes `__LINE__`
            for (const PpIdentifier& o : hazards.macro_operands)
            {
                written.insert({o.line, o.col});
            }
            for (const PpIdentifier& id : ids)
            {
                if (id.name == "__LINE__" && written.count({id.line, id.col}) == 0U)
                {
                    evaluated.emplace(id.line, kLineMacroCause);
                }
            }
            for (const PpIdentifier& v : hazards.pragma_arguments)
            {
                evaluated.emplace(v.line, kPragmaArgumentCause);
            }
            for (const PpIdentifier& v : hazards.non_ascii_names)
            {
                evaluated.emplace(v.line, kNonAsciiNameCause);
            }
            for (const PpCondition& c : hazards.conditions)
            {
                if (!c.constants.empty())
                {
                    evaluated.emplace(c.line, constant_cause(c.constants.front()));
                }
                if (const std::string predicate {predicate_name(c.names)}; !predicate.empty())
                {
                    evaluated.emplace(c.line, predicate_cause(predicate));
                }
                if (c.string_literal)
                {
                    evaluated.emplace(c.line, kConditionStringCause);
                }
                g_condition_sites.push_back({config_pos(f, c.line, 0U), c});
            }
            for (const PpCondition& c : hazards.computed_includes)
            {
                g_include_sites.push_back({config_pos(f, c.line, 0U), c});
            }
            for (const auto& [at_line, cause] : evaluated)
            {
                g_evaluated_places.emplace_back(config_pos(f, at_line, 0U), cause);
            }
        }
        // Round 7: a parameter between two pastes (`## p ##`) whose outer operands are not both identifiers written in the list, and
        // an unterminated character or string literal, each refused where it is written (a use or not)
        for (const PpIdentifier& v : hazards.empty_middle)
        {
            DiagPos p;
            p.known = true;
            p.file = f->file_name ? f->file_name : f->full_name;
            p.full_name = f->full_name;
            p.line = v.line;
            p.col = v.col;
            report_at(Diag::preprocessor_state_change, p, {empty_middle_what(v.name), kStateChangeExpansion});
        }
        for (const PpIdentifier& v : hazards.unterminated)
        {
            DiagPos p;
            p.known = true;
            p.file = f->file_name ? f->file_name : f->full_name;
            p.full_name = f->full_name;
            p.line = v.line;
            p.col = v.col;
            report_at(Diag::preprocessor_state_change, p, {unterminated_literal_what(v.name), kStateChangeExpansion});
        }
        // Record 0075 item 10 (h), Audit C1 B2: `#embed`, `__has_embed`, `__has_include` and `__has_include_next` (question 642) in a verified file.  The bytes are a file's of the translation
        // environment, which a proof must not state (Audit A's B1), and a braced initializer around the directive reached Viper.  Refused at the
        // directive wherever it is written (a skipped group too), every form: alone in braces, after other elements, with its parameters.
        if (verify_config().on)
        {
            for (const PpIdentifier& v : hazards.embeds)
            {
                DiagPos p;
                p.known = true;
                p.file = f->file_name ? f->file_name : f->full_name;
                p.full_name = f->full_name;
                p.line = v.line;
                p.col = v.col;
                if (v.name != "#embed")
                {
                    written_queries.insert({std::string(f->full_name), v.line});
                }
                report_at(
                    Diag::unsupported_expression, p,
                    {v.name == "#embed"
                         ? "an `#embed` directive (its bytes are those of a file of the machine that verifies, which a proof must not state: M8, record 0075 item 10 (h))"
                     : v.name == "__has_embed"
                         ? "`__has_embed` (whether a file can be embedded is a fact of the machine that verifies, which a proof must not state: M8, record 0075 item 10 (h))"
                         : "`" + v.name +
                               "` (a condition on which files exist on the verifying machine, which a proof must not state: M8, record 0075 item 10 (h), question 642)"});
            }
        }
        // `## __VA_OPT__` (or `## __VA_ARGS__`, `## args` of a named variadic parameter, but not the GNU `, ## __VA_ARGS__`), written in an
        // own file: the front end does not check that this paste forms one token (no #1665), so what it joins is lexed again unchecked
        // (Audit G5); refused wherever it is written, a use or not
        for (const PpIdentifier& v : unchecked)
        {
            DiagPos p;
            p.known = true;
            p.file = f->file_name ? f->file_name : f->full_name;
            p.full_name = f->full_name;
            p.line = v.line;
            p.col = v.col;
            report_at(Diag::preprocessor_state_change, p, {unchecked_paste_what(v.name), kStateChangeExpansion});
        }
        std::vector<std::pair<const PpIdentifier*, bool>> tokens; // in the order of the file; true: a number
        for (const PpIdentifier& id : ids)
        {
            tokens.emplace_back(&id, false);
        }
        for (const PpIdentifier& n : nums)
        {
            tokens.emplace_back(&n, true);
        }
        std::stable_sort(tokens.begin(), tokens.end(),
                         [](const auto& x, const auto& y)
                         {
                             return std::tie(x.first->line, x.first->col) < std::tie(y.first->line, y.first->col);
                         });
        for (const auto& [tok, is_number] : tokens)
        {
            const PpIdentifier& id {*tok};
            DiagPos p;
            p.known = true;
            p.file = f->file_name ? f->file_name : f->full_name;
            p.full_name = f->full_name;
            p.line = id.line;
            p.col = id.col;
            bool direct {false};
            if (!is_number)
            {
                for (const char* t : kPpTargets)
                {
                    if (id.name == t)
                    {
                        direct = true;
                        refused_here.insert(id.name);
                        report_at(Diag::preprocessor_state_change, p,
                                  {std::string("\"") + t + "\"", kStateChangeExpansion});
                    }
                }
                if (!direct && tainted.count(id.name) != 0U && refused_at_definition.count(id.name) == 0U)
                {
                    direct = true;
                    refused_here.insert(id.name);
                    report_at(Diag::preprocessor_state_change, p,
                              {"the macro \"" + id.name + "\" (its expansion uses _Pragma or __COUNTER__)",
                               kStateChangeExpansion});
                }
            }
            if (direct)
            {
                continue; // refused where it is written: a trigger is no piece of another
            }
            const auto [it, fresh] {own_first.emplace(id.name, places.size())};
            if (fresh)
            {
                places.push_back(p);
            }
            pool.add(id.name, it->second);
        }
    }
    report_ambiguous_macros(defs, cplusplus);
    // The fixpoint: a reachable macro (not a trigger) adds the tokens of its replacement lists, with its own origin.
    for (bool changed {true}; changed;)
    {
        changed = false;
        for (const auto& [name, list] : macros)
        {
            PpSpelling how;
            if (triggers.count(name) != 0U || !pp_spell(name, pool, 1U, false, how))
            {
                continue;
            }
            changed = pool.add(name, how.origin) || changed;
            for (const PpMacro* d : list)
            {
                for (const std::string& b : d->body)
                {
                    changed = pool.add(b, how.origin) || changed;
                }
                for (const std::string& b : d->numbers)
                {
                    changed = pool.add(b, how.origin) || changed;
                }
            }
        }
    }
    // a reachable macro of a system file, the command line or the compiler whose replacement list holds an unchecked paste, a parameter
    // between two pastes (`## p ##`; round 7) or an unterminated literal (a macro with a definition in an own file was refused where
    // it is written)
    for (const auto& [name, list] : macros)
    {
        PpSpelling how;
        std::string operand;
        std::string middle;
        std::string opening;
        for (const PpMacro* d : list)
        {
            if (d->own)
            {
                continue;
            }
            if (operand.empty())
            {
                operand = d->unchecked_paste;
            }
            if (middle.empty())
            {
                middle = d->empty_middle;
            }
            if (opening.empty())
            {
                opening = d->unterminated;
            }
        }
        if ((operand.empty() && middle.empty() && opening.empty()) || triggers.count(name) != 0U ||
            !pp_spell(name, pool, 1U, false, how))
        {
            continue;
        }
        DiagPos at;
        if (how.origin != kNoPlace)
        {
            at = places[how.origin];
        }
        else
        {
            const a_source_file_ptr f {records.empty() ? primary : records.front()};
            at.known = true;
            at.line = 1U;
            at.col = 0U;
            at.file = f->file_name ? f->file_name : f->full_name;
            at.full_name = f->full_name;
        }
        const std::string reached {" in the macro \"" + name + "\", which the program can reach"};
        if (!operand.empty())
        {
            report_at(Diag::preprocessor_state_change, at,
                      {unchecked_paste_what(operand) + reached, kStateChangeExpansion});
        }
        if (!middle.empty())
        {
            report_at(Diag::preprocessor_state_change, at,
                      {empty_middle_what(middle) + reached, kStateChangeExpansion});
        }
        if (!opening.empty())
        {
            report_at(Diag::preprocessor_state_change, at,
                      {unterminated_literal_what(opening) + reached, kStateChangeExpansion});
        }
    }
    for (const std::string& t : triggers)
    {
        PpSpelling how;
        if (refused_here.count(t) != 0U || !pp_spell(t, pool, 2U, true, how))
        {
            continue;
        }
        std::string spelled;
        for (const std::string& part : how.pieces)
        {
            spelled += (spelled.empty() ? "\"" : ", \"") + part + "\"";
        }
        DiagPos at;
        if (how.origin != kNoPlace)
        {
            at = places[how.origin];
        }
        else
        {
            // no piece has a place in the program (every piece a number of the front end): the first line of its first file
            const a_source_file_ptr f {records.empty() ? primary : records.front()};
            at.known = true;
            at.line = 1U;
            at.col = 0U;
            at.file = f->file_name ? f->file_name : f->full_name;
            at.full_name = f->full_name;
        }
        const bool target {std::find(std::begin(kPpTargets), std::end(kPpTargets), t) != std::end(kPpTargets)};
        report_at(Diag::preprocessor_state_change, at,
                  {(target ? "\"" + t + "\"" : "the macro \"" + t + "\" (its expansion uses _Pragma or __COUNTER__)") +
                       " (which token pasting can form from the identifiers " + spelled +
                       " of the program and of the macros it can reach)",
                   kStateChangeExpansion});
    }
    // Record 0075 item 10 (l), question 647: an evaluation of one of the three operators that the scan above cannot see (formed by
    // pasting, in a macro of the command line or of a system header, steered by a macro of the program), read from the front end's
    // macro invocation records; one on a line the scan refused is not reported again.
    if (verify_config().on)
    {
        report_file_queries_of_the_program(written_queries);
    }
}

// ---- decision 0011 item 4, "No configuration macro read in a verified file" (M4.6 session 10, questions 667 and 672) -------------------------------
// The text routes: a listed name read in a verified file (the files `check_preprocessor_operators` scans: `own_source_file`), a tainted name read
// there (a macro defined outside the verified files whose replacement lists reach a listed name), a listed or tainted name that the preprocessor
// can form by pasting (a second pool, the same fixpoint with these names as the triggers), and a macro of the command line whose replacement list
// holds a listed name.  Run at the last gate (macro_channel.cpp, `report_config_macro_reads`), never from `check_annotations`; the reads are
// returned and reported there.  Only a file or a macro that the reader cannot read is reported here (`preprocessor_scan_incomplete`), as
// `check_preprocessor_operators` reports it too.
std::string config_what_clause(const std::string& listed)
{
    const ConfigMacro* m {find_config_macro(listed)};
    if (m == nullptr)
    {
        return "";
    }
    std::string clause {config_group_clause(m->group)};
    if (m->where == ConfigWhere::beyond_presence)
    {
        clause += " (whether it is defined may be tested: write `#ifdef " + listed + "`)";
    }
    return clause;
}

DiagPos config_pos(a_source_file_ptr f, unsigned long line, unsigned long col)
{
    DiagPos p;
    p.known = true;
    p.file = f->file_name ? f->file_name : f->full_name;
    p.full_name = f->full_name;
    p.line = line;
    p.col = col;
    return p;
}

// An `#if` line and its kin
bool condition_directive(const std::string& name)
{
    return name == "if" || name == "elif" || name == "ifdef" || name == "ifndef" || name == "elifdef" ||
           name == "elifndef";
}

// The lines of the file that every reading of its text has as a condition's, or as the `#define` of a macro of `condition_only`;
// none for a file that cannot be read (the scans report it)
std::set<unsigned long> condition_lines(const std::string& file, bool cplusplus,
                                        const std::set<std::string>& condition_only)
{
    std::set<unsigned long> lines;
    std::ifstream in(file, std::ios::binary);
    const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    std::vector<std::vector<PpDirective>> readings;
    std::string why;
    if (!in || !pp_directives(text, cplusplus, readings, why))
    {
        return lines;
    }
    for (size_t k {0U}; k < readings.size(); ++k)
    {
        std::set<unsigned long> own;
        for (const PpDirective& d : readings[k])
        {
            const bool counts {condition_directive(d.name) ||
                               (d.name == "define" && !d.words.empty() && condition_only.count(d.words.front()) != 0U)};
            for (unsigned long line {d.line}; counts && line <= d.last_line; ++line)
            {
                own.insert(line);
            }
        }
        for (auto it {lines.begin()}; k != 0U && it != lines.end();)
        {
            it = own.count(*it) != 0U ? std::next(it) : lines.erase(it);
        }
        if (k == 0U)
        {
            lines = std::move(own);
        }
    }
    return lines;
}

std::vector<ConfigRead> scan_name_reads(const NameReads& target)
{
    std::vector<ConfigRead> reads;
    a_source_file_ptr primary {il_header.primary_source_file};
    if (primary == nullptr)
    {
        return reads;
    }
    const bool cplusplus {il_header.source_language != sl_C};
    std::vector<a_source_file_ptr> files;
    if (own_source_file(primary))
    {
        files.push_back(primary);
    }
    collect_own_files(primary->first_child_file, 0, files);
    if (target.skipped)
    {
        files.erase(std::remove_if(files.begin(), files.end(),
                                   [&](a_source_file_ptr f)
                                   {
                                       return target.skipped(f->full_name);
                                   }),
                    files.end());
    }
    const std::vector<PpMacro> defs {pp_macro_definitions(cplusplus)};
    report_unreadable_macros(defs);
    // The tainted names: the closure over the definitions outside the verified files (a macro of a verified file has its listed token
    // refused where it is written)
    const std::set<std::string>& targets {target.names};
    std::set<std::string> followed {targets}; // those that macros outside the program's text are followed to
    followed.erase(target.plain_outside_attributes);
    std::vector<PpMacro> outside;
    for (const PpMacro& d : defs)
    {
        if (!d.own && !(!d.command_line && target.alias && target.alias(d.name)))
        {
            outside.push_back(d);
        }
    }
    std::set<std::string> tainted;
    std::set<std::string> unused;
    std::map<std::string, std::string> reaches;
    pp_tainted_macros(outside, followed, tainted, unused, &reaches);
    for (auto it {tainted.begin()}; it != tainted.end();)
    {
        it = targets.count(*it) != 0U ? tainted.erase(it) : std::next(it); // a listed name is a direct read
    }
    // A macro of the command line whose replacement list holds a listed name or a tainted one (every tainted macro defined on the command line):
    // no position, used or not.  A system file's own `#if X` is a protected root, exempt from the expansion records and invisible to the text
    // routes, so the refusal of the definition is the only catch for a macro whose expansion reaches a listed name.
    for (const PpMacro& d : defs)
    {
        if (!d.command_line)
        {
            continue;
        }
        if (target.writes && targets.count(d.name) != 0U)
        {
            reads.push_back(
                {DiagPos(), ConfigRoute::command_line,
                 target.noun + "\"" + d.name + "\" is defined on the command line, and " + target.clause(d.name),
                 d.name});
            continue;
        }
        for (const std::string& b : d.body)
        {
            if (targets.count(b) != 0U)
            {
                reads.push_back({DiagPos(), ConfigRoute::command_line,
                                 "the macro \"" + d.name + "\", defined on the command line, holds " + target.noun +
                                     "\"" + b + "\" in its replacement list, and " + target.clause(b),
                                 b});
                break;
            }
            if (b != d.name && tainted.count(b) != 0U)
            {
                const std::string& reached {reaches[b]};
                reads.push_back({DiagPos(), ConfigRoute::command_line,
                                 "the macro \"" + d.name + "\", defined on the command line, holds the macro \"" + b +
                                     "\" in its replacement list, which reaches " + target.noun + "\"" + reached +
                                     "\" (" + target.clause(reached) + ")",
                                 reached});
                break;
            }
        }
    }
    // the names the preprocessor can form: every listed name, and the tainted names
    std::set<std::string> triggers {targets};
    triggers.insert(tainted.begin(), tainted.end());
    // Those that are judged by what was formed leave the route below, which is then what it is without them.  Each with the listed
    // name that it is or reaches
    std::map<std::string, std::string> later;
    if (target.judged_formed)
    {
        std::set<std::string> rest;
        for (const std::string& t : targets)
        {
            if (!target.judged_formed(t))
            {
                rest.insert(t);
            }
        }
        std::set<std::string> rest_followed {rest};
        rest_followed.erase(target.plain_outside_attributes);
        std::set<std::string> rest_tainted;
        std::map<std::string, std::string> rest_reaches;
        unused.clear();
        pp_tainted_macros(outside, rest_followed, rest_tainted, unused, &rest_reaches);
        for (auto it {rest_tainted.begin()}; it != rest_tainted.end();)
        {
            it = targets.count(*it) != 0U ? rest_tainted.erase(it) : std::next(it);
        }
        for (const std::string& t : triggers)
        {
            if (rest.count(t) == 0U && rest_tainted.count(t) == 0U)
            {
                later.emplace(t, targets.count(t) != 0U ? t : reaches[t]);
            }
        }
        triggers = std::move(rest);
        triggers.insert(rest_tainted.begin(), rest_tainted.end());
        for (auto& [name, reached] : rest_reaches)
        {
            reaches[name] = std::move(reached);
        }
    }
    std::map<std::string, std::vector<const PpMacro*>> macros;
    for (const PpMacro& d : defs)
    {
        macros[d.name].push_back(&d);
    }
    std::set<std::string> done;
    std::set<std::string> written; // the triggers the scan refused where they are written
    std::vector<DiagPos> places;
    PpPool pool;
    std::map<std::string, size_t> own_first;
    // Whether a paste can happen at all (decision 0011 item 4 (b)): some replacement list that feeds the pool holds the paste operator.  A new
    // identifier arises only from a paste, so with none no name is formed, whatever the program's own identifiers concatenate to
    bool paste_possible {false};
    std::set<std::string>
        raw_names; // every raw run of identifier characters of a verified file and of a command-line body (the gate only)
    for (a_source_file_ptr f : files)
    {
        if (!done.insert(f->full_name).second)
        {
            continue;
        }
        std::ifstream in(f->full_name, std::ios::binary);
        if (!in)
        {
            report_pp_scan_incomplete(std::string("cannot read \"") + f->full_name + "\"", f);
            continue;
        }
        const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        std::vector<PpIdentifier> ids;
        std::vector<PpIdentifier> nums;
        PpHazards hazards;
        std::string why;
        if (!pp_identifiers(text, cplusplus, ids, why, &nums, nullptr, std::string(), &hazards))
        {
            report_pp_scan_incomplete("\"" + std::string(f->full_name) + "\": " + why, f);
        }
        // The paste gate rests on the raw bytes of the file, line splices joined, not on the reader's tokens (Audit A2's B1: a quote the reader
        // pairs differently from the front end hid a `##`): `##` or `%:%:` anywhere (comments, literals and skipped groups included), and every raw
        // run of identifier characters, which opens the gate below when it names a macro that reaches a paste.  The pieces stay the reader's.
        const PpRawScan raw {pp_raw_scan(text)};
        paste_possible = paste_possible || raw.paste;
        for (const PpIdentifier& r : raw.runs)
        {
            raw_names.insert(r.name);
        }
        std::set<std::tuple<unsigned long, unsigned long, std::string>> operands;
        for (const PpIdentifier& o : hazards.macro_operands)
        {
            operands.insert({o.line, o.col, o.name});
        }
        std::set<std::tuple<unsigned long, unsigned long, std::string>> presence_tests;
        for (const PpIdentifier& o : hazards.presence_operands)
        {
            presence_tests.insert({o.line, o.col, o.name});
        }
        std::vector<std::pair<const PpIdentifier*, bool>> tokens; // in the order of the file; true: a number
        for (const PpIdentifier& id : ids)
        {
            tokens.emplace_back(&id, false);
        }
        for (const PpIdentifier& n : nums)
        {
            tokens.emplace_back(&n, true);
        }
        std::stable_sort(tokens.begin(), tokens.end(),
                         [](const auto& x, const auto& y)
                         {
                             return std::tie(x.first->line, x.first->col) < std::tie(y.first->line, y.first->col);
                         });
        // `#pragma push_macro("N")` and `pop_macro("N")` save and write the macro `N`; the name is in a string there
        for (const PpPragma& pragma : hazards.pragmas)
        {
            const std::vector<std::string>& w {pragma.words};
            if (!target.writes || w.size() < 3U || (w[0U] != "push_macro" && w[0U] != "pop_macro") ||
                w[2U].size() < 2U || w[2U].front() != '"' || w[2U].back() != '"')
            {
                continue;
            }
            const std::string name {w[2U].substr(1U, w[2U].size() - 2U)};
            if (targets.count(name) != 0U)
            {
                reads.push_back({config_pos(f, pragma.line, pragma.col), ConfigRoute::direct,
                                 target.noun + "\"" + name + "\" is saved or written here by the pragma, and " +
                                     target.clause(name),
                                 name});
            }
        }
        for (const auto& [tok, is_number] : tokens)
        {
            const PpIdentifier& id {*tok};
            if (id.attribute && id.name == target.plain_outside_attributes)
            {
                continue;
            }
            const DiagPos p {config_pos(f, id.line, id.col)};
            bool direct {false};
            // the macro name that a `#define` or `#undef` writes is written, not read
            if (!is_number && (target.writes || operands.count({id.line, id.col, id.name}) == 0U))
            {
                if (targets.count(id.name) != 0U)
                {
                    if ((target.excused && target.excused(id.name, p)) ||
                        (target.presence_free && target.presence_free(id.name) &&
                         presence_tests.count({id.line, id.col, id.name}) != 0U))
                    {
                        continue;
                    }
                    direct = true;
                    written.insert(id.name);
                    reads.push_back({p, ConfigRoute::direct,
                                     target.noun + "\"" + id.name + "\" is read here, and " + target.clause(id.name),
                                     id.name});
                }
                else if (tainted.count(id.name) != 0U)
                {
                    // Record 0083 item 6: the line of a build check.  Not in `written`: a paste that forms the name elsewhere
                    // is judged as before.  A trigger is no piece of another here either
                    if (target.build_check && target.build_check(id.name, p))
                    {
                        continue;
                    }
                    direct = true;
                    written.insert(id.name);
                    const std::string& reached {reaches[id.name]};
                    std::string what {"the macro \"" + id.name + "\" is read here, and its replacement list reaches " +
                                      target.noun + "\"" + reached + "\" (" + target.clause(reached) + ")"};
                    if (is_build_check_name(id.name))
                    {
                        std::string why {target.build_check_refusal ? target.build_check_refusal(id.name, p)
                                                                    : std::string()};
                        if (why.empty())
                        {
                            why = "the build's check is accepted where it is written as `" + id.name +
                                  "(N)`, N one decimal number, in the file's own text, outside another macro and "
                                  "outside a directive";
                        }
                        what += "; " + why + " (record 0083 item 6)";
                    }
                    reads.push_back({p, ConfigRoute::reached, what, reached});
                }
            }
            if (direct)
            {
                continue; // refused where it is written: a trigger is no piece of another
            }
            const auto [it, fresh] {own_first.emplace(id.name, places.size())};
            if (fresh)
            {
                places.push_back(p);
            }
            pool.add(id.name, it->second);
        }
    }
    // Every macro of the command line is a root of the pool, whether or not the program's text names it (a system header's own `#if X` can read
    // it, a program's paste can reach it): its replacement list's tokens are pieces with no place of their own, so a name formed from pieces
    // that come only from a command line is reported with no position, and one with a piece of the program's text at the earliest such piece
    for (const PpMacro& d : defs)
    {
        if (!d.command_line)
        {
            continue;
        }
        paste_possible = paste_possible || d.paste;
        raw_names.insert(d.raw_body.begin(), d.raw_body.end());
        for (const std::string& b : d.body)
        {
            pool.add(b, kNoPlace);
        }
        for (const std::string& b : d.numbers)
        {
            pool.add(b, kNoPlace);
        }
    }
    // The gate (the record's precondition, Audit A2's B1; it decides only whether the route may report, the pieces stay the reader's): it also opens
    // when a raw run of identifier characters of a verified file or of a command-line body names a macro whose replacement text reaches a paste, a
    // closure taken over the macros' bodies by their raw runs (a macro of any origin whose text holds `##` or `%:%:`, or whose raw runs name one)
    if (!paste_possible)
    {
        const std::set<std::string> reached {
            pp_reached_macros(macros, std::vector<std::string>(raw_names.begin(), raw_names.end()))};
        paste_possible = std::any_of(reached.begin(), reached.end(),
                                     [&](const std::string& name)
                                     {
                                         const std::vector<const PpMacro*>& list {macros.at(name)};
                                         return std::any_of(list.begin(), list.end(),
                                                            [](const PpMacro* d)
                                                            {
                                                                return d->paste;
                                                            });
                                     });
    }
    // The fixpoint: a reachable macro (not a trigger) adds the tokens of its replacement lists, with its own origin
    for (bool changed {true}; changed;)
    {
        changed = false;
        for (const auto& [name, list] : macros)
        {
            PpSpelling how;
            if (triggers.count(name) != 0U || !pp_spell(name, pool, 1U, false, how))
            {
                continue;
            }
            changed = pool.add(name, how.origin) || changed;
            for (const PpMacro* d : list)
            {
                for (const std::string& b : d->body)
                {
                    changed = pool.add(b, how.origin) || changed;
                }
                for (const std::string& b : d->numbers)
                {
                    changed = pool.add(b, how.origin) || changed;
                }
            }
        }
    }
    // The names the preprocessor can form from two or more pieces of the program and of the macros it reaches, at the earliest own place
    // that supplies a piece
    for (const std::string& t : triggers)
    {
        PpSpelling how;
        if (!paste_possible || (!target.every_read && written.count(t) != 0U) || !pp_spell(t, pool, 2U, true, how))
        {
            continue;
        }
        std::string spelled;
        for (const std::string& part : how.pieces)
        {
            spelled += (spelled.empty() ? "\"" : ", \"") + part + "\"";
        }
        DiagPos at;
        if (how.origin != kNoPlace)
        {
            at = places[how.origin];
        }
        // else no piece has a place in the program (every piece comes from a command-line macro or is a number of the front end): no position
        const std::string tail {std::string(at.known ? " can be formed here" : " can be formed") +
                                " by token pasting from the identifiers " + spelled +
                                " of the program and of the macros it can reach, and "};
        if (targets.count(t) != 0U)
        {
            reads.push_back({at, ConfigRoute::formed, target.noun + "\"" + t + "\"" + tail + target.clause(t), t});
        }
        else
        {
            const std::string& reached {reaches[t]};
            reads.push_back({at, ConfigRoute::formed,
                             "the macro \"" + t + "\"" + tail + "its replacement list reaches " + target.noun + "\"" +
                                 reached + "\" (" + target.clause(reached) + ")",
                             reached});
        }
    }
    for (const auto& [t, reached] : later)
    {
        PpSpelling how;
        if (!paste_possible || (!target.every_read && written.count(t) != 0U) || !pp_spell(t, pool, 2U, true, how))
        {
            continue;
        }
        target.formed_later(reached, target.noun + "\"" + reached + "\" is formed here by token pasting, and " +
                                         target.clause(reached));
        if (t != reached)
        {
            target.formed_later(t, "the macro \"" + t +
                                       "\" is formed here by token pasting, and its replacement list reaches " +
                                       target.noun + "\"" + reached + "\" (" + target.clause(reached) + ")");
        }
    }
    return reads;
}

void check_routine_level(a_routine_ptr r, const std::map<a_routine_ptr, a_template_ptr>& proto_owner)
{
    const std::string name {rname(r)};
    const std::string context {instance_context(r)};
    an_attribute_ptr predicate {nullptr};
    an_attribute_ptr pure {nullptr};
    for (an_attribute_ptr a {r->source_corresp.attributes}; a; a = a->next)
    {
        if (classify(a) == Annot::predicate && !predicate)
        {
            predicate = a;
        }
        if (classify(a) == Annot::pure && !pure)
        {
            pure = a;
        }
    }
    const bool is_pred {predicate != nullptr || marked(r, Annot::predicate)};
    const bool is_pure {pure != nullptr || marked(r, Annot::pure)};
    a_type_ptr ret {return_type_of(r)};
    const bool dependent_ret {ret != nullptr && is_template_dependent_type(ret)};

    // The marker of a specification function is a promise about the whole function: it goes on a function of
    // the user's own (not one declared in a system file, such as a library function, or built in), and never on a
    // special member function.  (Instances take the template's marks; they are not checked again.)  That the marker
    // is on the first declaration of the function is the front end's check (RAF_FIRST_DECLARATION,
    // register_attributes.cpp): the IL keeps no list of the declarations.
    if (!is_instance(r))
    {
        const SrcPos decl {resolve(r->source_corresp.decl_position)};
        const bool library {!decl.known || decl.in_system};
        for (an_attribute_ptr a {r->source_corresp.attributes}; a; a = a->next)
        {
            const Annot k {classify(a)};
            if (k != Annot::predicate && k != Annot::pure)
            {
                continue;
            }
            const char* what {a->name ? a->name : "?"};
            const bool special {
                r->special_kind == sfk_constructor || r->special_kind == sfk_destructor ||
                (r->source_corresp.name != nullptr && std::strcmp(r->source_corresp.name, "operator=") == 0)};
            if (special)
            {
                report(Diag::spec_marker_on_special_member, a->position, {what, name}, context);
            }
            const SrcPos where {resolve(a->position)};
            if (library || (where.known && where.in_system))
            {
                report(Diag::spec_marker_in_system_file, a->position, {what, name}, context);
            }
        }
    }

    // Where a diagnostic about the mark points: the attribute on this routine, or
    // the routine's declaration when the mark comes from the root template only.
    const a_source_position& mark_pos {predicate ? predicate->position
                                                 : (pure ? pure->position : r->source_corresp.decl_position)};
    if (predicate && pure)
    {
        report(Diag::predicate_and_pure, (pure->position.seq > predicate->position.seq ? pure : predicate)->position,
               {name}, context);
    }
    if (is_pred && ret != nullptr && !dependent_ret && !is_bool_type(skip_typerefs(ret)))
    {
        report(Diag::predicate_not_bool, mark_pos, {name, render_type(ret)}, context);
    }
    if (is_pure && !is_pred && ret != nullptr && is_void_type(skip_typerefs(ret)))
    {
        report(Diag::pure_returns_void, pure ? pure->position : r->source_corresp.decl_position, {name}, context);
    }
    // Self-test: pretend that the return type is void (the data, not the test).
    a_type_ptr ret_for_result_name {options().checks_selftest ? void_type() : ret};

    for (an_attribute_ptr a {r->source_corresp.attributes}; a; a = a->next)
    {
        Annot k {classify(a)};
        if (is_contract(k))
        {
            if (is_pred)
            {
                report(Diag::contract_on_predicate, a->position, {a->name, name}, context);
            }
            if (k == Annot::ensures && ret_for_result_name != nullptr &&
                is_void_type(skip_typerefs(ret_for_result_name)))
            {
                for (const AnnotArg& g : arguments_of(a))
                {
                    if (g.kind == AnnotArg::Kind::binder)
                    {
                        report(Diag::result_name_on_void, g.raw->position, {g.binder_name ? g.binder_name : "?", name},
                               context);
                    }
                }
            }
            if (has_pack_before_last(r))
            {
                report(Diag::parameter_after_pack, a->position, {name}, context);
            }
        }
    }

    // The contract of an instance, specialization or member-template prototype
    // comes from its root template (0006 item 6).
    // Only for instances and specializations: the prototype of a member template
    // of a class instance (S<long>::g) has no contract of its own when the
    // contract is written on the definition only, which is the usual case; the
    // walker shows it with `contract from root template`.
    (void)proto_owner;
    // An inheriting constructor has no contract of its own: it is the inherited
    // constructor (friends_or_originator.inherited_routine), whose contract applies.
    if (!r->is_prototype_instantiation && !r->is_inheriting_ctor)
    {
        a_routine_ptr root {root_routine(r)};
        if (root != nullptr && !contracts_agree(root, r, /*perturb=*/options().checks_selftest))
        {
            report(Diag::contract_not_propagated, r->source_corresp.decl_position,
                   {rname(root), is_instance(r) ? instance_name(r) : name}, context);
        }
    }
}

// ---- Bodies --------------------------------------------------------------------

// A call of a specification function from a routine body.  It is an error
// unless the body is that of a specification function, or of a lambda written in
// an annotation; the second is known only after every annotation is scanned.
struct SpecCall
{
    a_routine_ptr caller;
    a_source_position at;
    std::string callee;
};
std::vector<SpecCall> g_spec_calls;

struct BodyState
{
    a_source_position pos {}; // where the constants of an initializer are reported
    a_routine_ptr routine {nullptr};
    bool spec_caller {false}; // the routine is itself a specification function
    std::set<a_statement_ptr> statements;
    std::set<an_expr_node_ptr> seen;
};
BodyState* g_body {nullptr};
std::set<a_statement_ptr> g_checked_statements; // statements with annotations checked in a body

// The address of a specification function (a constant of kind ck_address on a
// routine: `&p` in an initializer, or a template argument) in ordinary code: a
// call through the pointer would go unseen.
void note_spec_address_constant(a_constant_ptr c, const a_source_position& at)
{
    a_routine_ptr r {address_constant_routine(c)};
    if (r == nullptr || !is_spec_routine(r) || at.seq == 0U)
    {
        return;
    }
    g_spec_calls.push_back({g_body ? g_body->routine : nullptr, at, rname(r)});
}

// A routine named in ordinary code whose template arguments include the address
// of a specification function (`call<&p>(x)`).
void note_spec_template_arguments(a_routine_ptr callee, const a_source_position& at)
{
    for (a_template_arg_ptr a {callee->template_arg_list}; a; a = a->next)
    {
        if (a->kind == tak_nontype && !a->is_array_bound_of_unknown_type)
        {
            note_spec_address_constant(a->variant.constant, at);
        }
    }
}

void body_on_statement(a_statement_ptr s, an_expr_or_stmt_traversal_block_ptr)
{
    if (!g_body->statements.insert(s).second)
    {
        return;
    }
    // The second route to a spec-only statement or variable (the IL entry walk is the first): the body's own statements.
    note_ghost_statement(s);
    for (an_attribute_ptr a {s->attributes}; a; a = a->next)
    {
        if (is_registered_cerastes(a))
        {
            g_checked_statements.insert(s);
            check_attribute(a, g_body->routine, s);
        }
    }
}

void body_on_expr(an_expr_node_ptr e, an_expr_or_stmt_traversal_block_ptr tb)
{
    BodyState& b {*g_body};
    if (!b.seen.insert(e).second)
    {
        tb->suppress_subtree_walk = TRUE;
        return;
    }
    if (e->kind == enk_lambda)
    {
        a_lambda_ptr l {e->variant.init.source.lambda};
        if (l)
        {
            note_lambda(l);
        }
        return;
    }
    if (g_ghost_value_nodes.count(e) != 0U)
    {
        return; // a ghost value: annotation code, the rules of the specification functions do not apply (record 0074 item 15)
    }
    if (b.spec_caller)
    {
        g_exempt_nodes.insert(e);
        check_old_in_spec_body(e);
        return;
    }
    // A reference to a specification function in ordinary code: a call, and also
    // taking its address (a call through the pointer would go unseen).  The routine
    // is found by entity, whatever its spelling (using, qualified or not).
    if (e->kind == enk_routine)
    {
        a_routine_ptr callee {e->variant.routine.ptr};
        if (callee == nullptr)
        {
            return;
        }
        if (is_spec_routine(callee))
        {
            g_spec_calls.push_back({b.routine, e->position, rname(callee)});
            g_handled_nodes.insert(e);
        }
        note_spec_template_arguments(callee, e->position);
    }
    else if (e->kind == enk_constant)
    {
        // A dependent call of a specification function in a template that may never be
        // instantiated: only its name is known.
        const char* callee {dependent_spec_callee(e->variant.constant.ptr)};
        if (callee != nullptr)
        {
            g_spec_calls.push_back({b.routine, e->position, std::string("cerastes::") + callee});
        }
        note_spec_address_constant(e->variant.constant.ptr, e->position);
    }
}

void body_on_constant(a_constant_ptr c, an_expr_or_stmt_traversal_block_ptr tb)
{
    if (g_body->spec_caller)
    {
        g_exempt_constants.insert(c);
        a_routine_ptr by_address {address_constant_routine(c)};
        if (by_address != nullptr && rname(by_address) == "cerastes::old")
        {
            report(Diag::old_outside_ensures, c->source_corresp.decl_position);
        }
    }
    else
    {
        note_spec_address_constant(c, g_body->pos);
    }
    // Only expressions of this body: a call site's copy of a callee's default
    // argument records a file-scope expression.
    if (c->expr != nullptr && c->source_corresp.name == nullptr && !in_file_scope(c->expr))
    {
        if (tb->shared_expr_budget != 0U && --tb->shared_expr_budget == 0U)
        {
            tb->terminate = TRUE;
            return;
        }
        traverse_expr(c->expr, tb);
        tb->suppress_subtree_walk = TRUE;
    }
}

void init_traversal(an_expr_or_stmt_traversal_block* tb)
{
    clear_expr_or_stmt_traversal_block(tb);
    tb->process_statement = body_on_statement;
    tb->process_expr = body_on_expr;
    tb->process_constant = body_on_constant;
    tb->process_non_dynamic_constants = TRUE;
    tb->process_template_parameter_constants_and_expressions = TRUE;
    tb->process_expressions_for_constants = FALSE;
    tb->shared_expr_budget = budget();
}

// The body of a routine and the expressions that run with it: constructor
// mem-initializers and default arguments.
void check_body(a_routine_ptr r)
{
    a_scope_ptr sp {body_scope(r)};
    BodyState b;
    b.routine = r;
    b.spec_caller = marked(r, Annot::predicate) || marked(r, Annot::pure);
    BodyState* saved {g_body};
    g_body = &b;
    an_expr_or_stmt_traversal_block tb;
    init_traversal(&tb);
    a_type_ptr rt {r->type ? skip_typerefs(r->type) : nullptr};
    if (rt && rt->kind == tk_routine && rt->variant.routine.extra_info)
    {
        for (a_param_type_ptr p {rt->variant.routine.extra_info->param_type_list}; p; p = p->next)
        {
            if (p->default_arg_expr)
            {
                traverse_expr(p->default_arg_expr, &tb);
            }
        }
    }
    if (sp != nullptr)
    {
        for (a_constructor_init_ptr ci {sp->variant.routine.constructor_inits}; ci; ci = ci->next)
        {
            if (ci->initializer)
            {
                traverse_dynamic_init(ci->initializer, &tb);
            }
            if (ci->source_expr)
            {
                traverse_expr(ci->source_expr, &tb);
            }
        }
        if (sp->assoc_block != nullptr)
        {
            traverse_statement(sp->assoc_block, &tb);
        }
    }
    if (tb.terminate && tb.shared_expr_budget == 0U)
    {
        report(Diag::analysis_limit_reached, r->source_corresp.decl_position,
               {"the budget of shared expressions in \"" + rname(r) + "\""});
    }
    g_body = saved;
}

// The initializers outside any routine: variables of namespace and class scope,
// and default member initializers.
void check_initializers()
{
    BodyState b;
    BodyState* saved {g_body};
    g_body = &b;
    an_expr_or_stmt_traversal_block tb;
    init_traversal(&tb);
    for (a_variable_ptr v : g_c.variables)
    {
        SrcPos pos {resolve(v->source_corresp.decl_position)};
        if (!pos.known || pos.in_system || v->compiler_generated)
        {
            continue;
        }
        b.pos = v->source_corresp.decl_position;
        if (v->init_kind == initk_dynamic && v->initializer.dynamic != nullptr)
        {
            traverse_dynamic_init(v->initializer.dynamic, &tb);
        }
        else if (v->init_kind == initk_static && v->initializer.constant != nullptr)
        {
            traverse_constant(v->initializer.constant, &tb);
        }
    }
    for (a_field_ptr f : g_c.fields)
    {
        SrcPos pos {resolve(f->source_corresp.decl_position)};
        if (!pos.known || pos.in_system)
        {
            continue;
        }
        b.pos = f->source_corresp.decl_position;
        if (f->initializer != nullptr)
        {
            traverse_dynamic_init(f->initializer, &tb);
        }
    }
    if (tb.terminate && tb.shared_expr_budget == 0U)
    {
        report(Diag::analysis_limit_reached, null_source_position,
               {"the budget of shared expressions in the initializers"});
    }
    g_body = saved;
}

// The nodes that lie under the arguments of a registered cerastes attribute (lambdas in them included), in the order the
// marking met them.  Decision 0069 item 11 ("The `typeof` copy"): the types of these nodes decide which `typeof`
// expressions are excused (mark_typeof_copies).
std::vector<an_expr_node_ptr> g_attribute_nodes;
bool g_marking_attribute_arguments {false};
std::set<an_expr_node_ptr> g_specification_nodes; // `stands_in_specification`

// ---- R4a/R4b: every use of a specification function outside annotations and specification bodies -----
// The walks above find the uses in bodies and initializers.  A use can also hang off a type (an array bound,
// `decltype`), a field (a bit-field width), a template parameter (a default argument), an exception
// specification, an attribute argument that is not a cerastes one (`alignas`, `explicit`), an enumerator, a
// block-scope `static_assert` or a constant variable's initializer: all of them constant-evaluated contexts, which
// are ordinary code (il-inventory, "R4a").  So one more pass looks at every expression node of the IL that names a
// routine, wherever it hangs, and every class instance whose template arguments name one by address.  A node
// is excused only if it lies under the arguments of a registered cerastes attribute (lambdas included) or in the
// body of a specification function: those nodes are marked first.  Calls the walks found were reported there.
void mark_on_expr(an_expr_node_ptr e, an_expr_or_stmt_traversal_block_ptr tb)
{
    if (!g_exempt_nodes.insert(e).second)
    {
        tb->suppress_subtree_walk = TRUE;
        return;
    }
    if (g_marking_attribute_arguments)
    {
        g_attribute_nodes.push_back(e);
    }
    if (e->kind == enk_lambda)
    {
        a_lambda_ptr l {e->variant.init.source.lambda};
        a_routine_ptr lr {l ? l->lambda_routine : nullptr};
        a_scope_ptr sp {lr ? body_scope(lr) : nullptr};
        if (sp != nullptr && sp->assoc_block != nullptr)
        {
            traverse_statement(sp->assoc_block, tb);
        }
    }
}

void mark_on_constant(a_constant_ptr c, an_expr_or_stmt_traversal_block_ptr tb)
{
    g_exempt_constants.insert(c);
    if (c->expr != nullptr && c->source_corresp.name == nullptr)
    {
        if (tb->shared_expr_budget != 0U && --tb->shared_expr_budget == 0U)
        {
            tb->terminate = TRUE;
            return;
        }
        traverse_expr(c->expr, tb);
        tb->suppress_subtree_walk = TRUE;
    }
}

void init_mark_traversal(an_expr_or_stmt_traversal_block* tb)
{
    clear_expr_or_stmt_traversal_block(tb);
    tb->process_expr = mark_on_expr;
    tb->process_constant = mark_on_constant;
    tb->process_non_dynamic_constants = TRUE;
    tb->process_template_parameter_constants_and_expressions = TRUE;
    tb->process_expressions_for_constants = FALSE;
    tb->shared_expr_budget = budget();
}

void mark_attribute_arguments(an_attribute_ptr a)
{
    if (!is_registered_cerastes(a))
    {
        return;
    }
    for (const AnnotArg& g : arguments_of(a))
    {
        if (g.kind != AnnotArg::Kind::expression || g.expr == nullptr)
        {
            continue;
        }
        an_expr_or_stmt_traversal_block tb;
        init_mark_traversal(&tb);
        g_marking_attribute_arguments = true;
        traverse_expr(g.expr, &tb);
        g_marking_attribute_arguments = false;
        if (tb.terminate && tb.shared_expr_budget == 0U)
        {
            report(Diag::analysis_limit_reached, g.expr->position,
                   {"the budget of shared expressions in an annotation"});
        }
    }
}

// Decision 0069 item 11, "The `typeof` copy" (P87's finding C1).  The macro `cerastes_old_value(e)` is `*(__typeof__(e)*)
// cerastes_old_value_(e)`, and `__typeof__(e)` keeps a copy of `e` as the expression of its type (typeref kind
// trk_is_typeof_with_expression, il_def.h:9712; the copy hangs off the type, not off the attribute's argument tree).  When `e`
// applies a getter or holds a direct form that copy names a specification function, and R4a would report it as a use in
// ordinary code.  The copy is identified by its position: for each dereference `*(T *)cerastes_old_value_(arg)` of the macro's own expansion
// under the arguments of a registered cerastes attribute (an `eok_indirect` over an `eok_cast` over a call of `cerastes_old_value_`), the
// cast's type `T *` is taken to its pointee, past only the unnamed typerefs that add cv-qualifiers (`trk_none`); the next typeref must be a
// `typeof` of an expression, and its expression is excused exactly when its position is the position of `arg` (its implicit promotion cast
// peeled): the macro writes `e` twice from the same tokens, so the two copies share a position.  A named typedef, a `decltype` (which names
// whatever its expression has, a declaration's typeof included) or any other kind of typeref stops the walk with nothing excused, so the only
// typeof that can be excused is the one written in the contract's own cast.  Nothing else is excused: not the type of any other node, nor a
// `typeof` of a call in code, in a type or a cast; and the encoder never reads a type's expression.  The excusal is the marking of the copy's nodes by the attribute arguments' own traversal and
// budget, so a node is excused at most once.
bool same_source_position(const a_source_position& a, const a_source_position& b)
{
    return a.seq != 0U && a.seq == b.seq && a.column == b.column && a.orig_seq == b.orig_seq &&
           a.orig_column == b.orig_column;
}

void note_typeof_types(a_type_ptr t, const a_source_position& arg_position, std::vector<a_type_ptr>& found)
{
    for (int guard {0}; t != nullptr && guard < 64; ++guard)
    {
        if (t->kind == tk_typeref)
        {
            if (is_typeref_kind(t, trk_is_typeof_with_expression))
            {
                // the copy of the macro's own `e`, by position (audit Br2-1, Br2-2); a typeof written at a declaration has another position
                an_expr_node_ptr copy {decltype_arg(t)};
                if (copy != nullptr && same_source_position(copy->position, arg_position))
                {
                    found.push_back(t);
                }
                return;
            }
            else if (t->source_corresp.name != nullptr || !is_typeref_kind(t, trk_none))
            {
                // A typedef the program names (`typedef __typeof__(g(c)) T;` in code), a `decltype` (which names whatever its expression has, a declaration's
                // `typeof` included), or any other kind of typeref: nothing is excused through it (audit Br3).  Only a layer that adds cv-qualifiers is passed.
                return;
            }
            t = t->variant.typeref.type;
        }
        else if (t->kind == tk_pointer)
        {
            t = t->variant.pointer.type;
        }
        else
        {
            return;
        }
    }
}

// The argument of a call of `cerastes_old_value_` with the compiler's implicit conversions peeled (the promotion of a `bool` or a C++ enumeration to `int`).
an_expr_node_ptr peel_old_value_argument(an_expr_node_ptr a)
{
    for (int guard {0}; a != nullptr && a->kind == enk_operation && guard < 8; ++guard)
    {
        const an_expr_operator_kind k {a->variant.operation.kind};
        if ((k == eok_cast && a->compiler_generated) || k == eok_lvalue_adjust)
        {
            an_expr_node_ptr o {a->variant.operation.operands};
            if (o == nullptr || o->next != nullptr)
            {
                break;
            }
            a = o;
        }
        else
        {
            break;
        }
    }
    return a;
}

// The dereference of `cerastes_old_value(e)`'s expansion `*(T *)cerastes_old_value_(e)`: an `eok_indirect` whose only operand is an `eok_cast` whose only operand is a
// call of the function `cerastes_old_value_` with one argument (P87 (c)'s shape V1).  The argument is returned.  `cerastes_whole(e)` (record 0077 item 11) is the
// same expansion over `cerastes_whole_`, and its copy is excused by the same rule.
bool is_old_value_dereference(an_expr_node_ptr e, an_expr_node_ptr* argument)
{
    if (e == nullptr || e->kind != enk_operation || e->variant.operation.kind != eok_indirect)
    {
        return false;
    }
    an_expr_node_ptr cast {e->variant.operation.operands};
    if (cast == nullptr || cast->next != nullptr || cast->kind != enk_operation ||
        cast->variant.operation.kind != eok_cast)
    {
        return false;
    }
    an_expr_node_ptr call {cast->variant.operation.operands};
    if (call == nullptr || call->next != nullptr)
    {
        return false;
    }
    a_routine_ptr callee {direct_callee(call)};
    if (callee == nullptr || callee->source_corresp.name == nullptr ||
        (std::strcmp(callee->source_corresp.name, "cerastes_old_value_") != 0 &&
         std::strcmp(callee->source_corresp.name, "cerastes_whole_") != 0))
    {
        return false;
    }
    an_expr_node_ptr callee_node {call->variant.operation.operands};
    an_expr_node_ptr arg {callee_node != nullptr ? callee_node->next : nullptr};
    if (arg == nullptr || arg->next != nullptr)
    {
        return false;
    }
    *argument = peel_old_value_argument(arg);
    return true;
}

// Decision 0074 item 2, "The `typeof` copies" (the experiment build/m4.5f3/s1/edg-backend-report-4.md).  The sequence macros keep a copy of their
// operand as the expression of a `typeof` type: `cerastes_seq_take(a, n)` and `cerastes_seq_drop(a, n)` cast to `__typeof__(a)`, `cerastes_seq_concat(a, b)` to
// `__typeof__(1 ? (a) : (b))` and `cerastes_seq_at(s, i)` dereferences a pointer to `__typeof__((s)(0))`.  Where the operand applies a `pure` function or a getter
// R4a would report the copy.  Exactly as for `cerastes_old_value` the copy is identified by its position (the macro writes the operand twice from the same
// tokens, so the two share one) and only as the cast type of the macro's own expansion under a registered attribute's arguments, in one of three shapes:
// an `eok_cast` over a call of the header's `cerastes_seq_op_` with the constant 1 or 2 as its first operand (the whole copy is excused, when its root has the
// position of the call's second operand); the same with the constant 0 (the copy is a conditional of three operands: its second and third operands are excused,
// each when it has the position of the call's second and third operands); an `eok_indirect` over an `eok_cast` over a call of the header's `cerastes_seq_at_`
// (the copy is a call whose callee operand is excused when it has the position of the call's sequence operand, its conversion to `cerastes_seq_any_` peeled).
// The excused sub-expressions are marked by the same traversal as the arguments' own and join g_attribute_nodes, so an operand that is itself such a macro or a
// `cerastes_old_value` has its own copy excused in turn (the scan repeats until nothing is added), within the number of traversals one budget allows.
// The walk through the type is note_typeof_types's: a typedef the program names, a `decltype` and every other kind of typeref excuse nothing.
an_expr_node_ptr typeof_copy_in(a_type_ptr t)
{
    for (int guard {0}; t != nullptr && guard < 64; ++guard)
    {
        if (t->kind == tk_typeref)
        {
            if (is_typeref_kind(t, trk_is_typeof_with_expression))
            {
                return decltype_arg(t);
            }
            if (t->source_corresp.name != nullptr || !is_typeref_kind(t, trk_none))
            {
                return nullptr;
            }
            t = t->variant.typeref.type;
        }
        else if (t->kind == tk_pointer)
        {
            t = t->variant.pointer.type;
        }
        else
        {
            return nullptr;
        }
    }
    return nullptr;
}

// The call `call` is of the function `name` that the real <cerastes.h> declares.
bool is_header_call_of(an_expr_node_ptr call, const char* name)
{
    a_routine_ptr callee {direct_callee(call)};
    if (callee == nullptr || callee->source_corresp.name == nullptr ||
        std::strcmp(callee->source_corresp.name, name) != 0)
    {
        return false;
    }
    a_routine_ptr root {root_routine(callee)};
    return physical_path((root != nullptr ? root : callee)->source_corresp.decl_position) == real_cerastes_header();
}

// The operands of a call, the callee's node left out.
std::vector<an_expr_node_ptr> call_arguments(an_expr_node_ptr call)
{
    std::vector<an_expr_node_ptr> out;
    an_expr_node_ptr callee_node {call->variant.operation.operands};
    for (an_expr_node_ptr a {callee_node != nullptr ? callee_node->next : nullptr}; a != nullptr; a = a->next)
    {
        out.push_back(a);
    }
    return out;
}

// The value of an integer constant node as written (the constants 0, 1, 2 that name an operation), or -1.
int small_constant_value(an_expr_node_ptr n)
{
    if (n == nullptr || n->kind != enk_constant)
    {
        return -1;
    }
    a_constant_ptr c {n->variant.constant.ptr};
    // an operation's name is a literal that the header's macro writes (record 0084 C1 (b)): anything else names none
    if (c == nullptr || c->kind != ck_integer || c->origin != cno_literal || c->expr != nullptr || c->local_expr_ref)
    {
        return -1;
    }
    a_number_buffer buf {decimal_str_for_integer_constant(c)};
    const std::string text {buf.as_temp_characters()};
    return text == "0" ? 0 : text == "1" ? 1 : text == "2" ? 2 : -1;
}

// The single operand of an operation node of kind `k`, or null.
an_expr_node_ptr only_operand_of(an_expr_node_ptr e, an_expr_operator_kind k)
{
    if (e == nullptr || e->kind != enk_operation || e->variant.operation.kind != k)
    {
        return nullptr;
    }
    an_expr_node_ptr o {e->variant.operation.operands};
    return o != nullptr && o->next == nullptr ? o : nullptr;
}

// A cast to the header's `cerastes_seq_any_` (the macros' own `(cerastes_seq_any_)(s)`): its operand, else null.
an_expr_node_ptr seq_any_operand(an_expr_node_ptr arg)
{
    an_expr_node_ptr o {only_operand_of(arg, eok_cast)};
    if (o == nullptr || arg->type == nullptr || arg->type->kind != tk_typeref ||
        arg->type->source_corresp.name == nullptr ||
        std::strcmp(arg->type->source_corresp.name, "cerastes_seq_any_") != 0)
    {
        return nullptr;
    }
    return o;
}

// Appends to `out` the sub-expressions of the `typeof` copies that the macro expansion `e` (a node under an attribute's argument, or inside an excused copy) excuses.
void excused_copies_of(an_expr_node_ptr e, std::vector<an_expr_node_ptr>& out)
{
    if (e == nullptr || e->kind != enk_operation)
    {
        return;
    }
    // record 0069 item 11: `*(T *)cerastes_old_value_(arg)`
    an_expr_node_ptr arg {nullptr};
    if (is_old_value_dereference(e, &arg))
    {
        std::vector<a_type_ptr> found;
        note_typeof_types(e->variant.operation.operands->type, arg->position, found);
        for (a_type_ptr t : found)
        {
            out.push_back(decltype_arg(t));
        }
        return;
    }
    // record 0074 item 2 (a), (b): `(__typeof__(a))cerastes_seq_op_(k, a, n)` and `(__typeof__(1 ? (a) : (b)))cerastes_seq_op_(0, a, b)`
    if (e->variant.operation.kind == eok_cast)
    {
        an_expr_node_ptr call {only_operand_of(e, eok_cast)};
        if (call == nullptr || call->kind != enk_operation || call->variant.operation.kind != eok_call ||
            !is_header_call_of(call, "cerastes_seq_op_"))
        {
            return;
        }
        const std::vector<an_expr_node_ptr> args {call_arguments(call)};
        if (args.size() != 3U)
        {
            return;
        }
        const int op {small_constant_value(args[0U])};
        an_expr_node_ptr copy {typeof_copy_in(e->type)};
        if (copy == nullptr)
        {
            return;
        }
        const an_expr_node_ptr first {peel_old_value_argument(args[1U])};
        if (op == 1 || op == 2)
        {
            if (same_source_position(copy->position, first->position))
            {
                out.push_back(copy);
            }
        }
        else if (op == 0 && copy->kind == enk_operation && copy->variant.operation.kind == eok_question)
        {
            an_expr_node_ptr c0 {copy->variant.operation.operands};
            an_expr_node_ptr x {c0 != nullptr ? c0->next : nullptr};
            an_expr_node_ptr y {x != nullptr ? x->next : nullptr};
            if (c0 == nullptr || x == nullptr || y == nullptr || y->next != nullptr)
            {
                return;
            }
            const an_expr_node_ptr second {peel_old_value_argument(args[2U])};
            if (same_source_position(peel_old_value_argument(x)->position, first->position))
            {
                out.push_back(x);
            }
            if (same_source_position(peel_old_value_argument(y)->position, second->position))
            {
                out.push_back(y);
            }
        }
        return;
    }
    // record 0074 item 2 (c): `*(__typeof__((s)(0)) const *)cerastes_seq_at_((cerastes_seq_any_)(s), i)`
    if (e->variant.operation.kind == eok_indirect)
    {
        an_expr_node_ptr cast {only_operand_of(e, eok_indirect)};
        an_expr_node_ptr call {only_operand_of(cast, eok_cast)};
        if (call == nullptr || call->kind != enk_operation || call->variant.operation.kind != eok_call ||
            !is_header_call_of(call, "cerastes_seq_at_"))
        {
            return;
        }
        const std::vector<an_expr_node_ptr> args {call_arguments(call)};
        if (args.size() != 2U)
        {
            return;
        }
        an_expr_node_ptr s {seq_any_operand(args[0U])};
        an_expr_node_ptr copy {s != nullptr ? typeof_copy_in(cast->type) : nullptr};
        if (copy == nullptr || copy->kind != enk_operation || copy->variant.operation.kind != eok_call)
        {
            return;
        }
        an_expr_node_ptr callee {copy->variant.operation.operands};
        if (callee == nullptr || callee->next == nullptr || callee->next->next != nullptr)
        {
            return;
        }
        if (same_source_position(peel_old_value_argument(callee)->position, peel_old_value_argument(s)->position))
        {
            out.push_back(callee);
        }
    }
}

void mark_typeof_copies()
{
    std::set<an_expr_node_ptr> done;
    unsigned long traversals {0U};
    // g_attribute_nodes grows while it is walked (the marking of an excused sub-expression appends its nodes): each is looked at in its turn
    for (size_t i {0U}; i < g_attribute_nodes.size(); ++i)
    {
        std::vector<an_expr_node_ptr> excused;
        excused_copies_of(g_attribute_nodes[i], excused);
        for (an_expr_node_ptr x : excused)
        {
            if (x == nullptr || !done.insert(x).second)
            {
                continue;
            }
            if (++traversals > budget())
            {
                report(Diag::analysis_limit_reached, x->position,
                       {"the budget of types' expressions in an annotation"});
                return;
            }
            an_expr_or_stmt_traversal_block tb;
            init_mark_traversal(&tb);
            g_marking_attribute_arguments = true;
            traverse_expr(x, &tb);
            g_marking_attribute_arguments = false;
            if (tb.terminate && tb.shared_expr_budget == 0U)
            {
                report(Diag::analysis_limit_reached, x->position,
                       {"the budget of shared expressions in the type of an annotation's expression"});
            }
        }
    }
}

void mark_spec_body(a_routine_ptr r)
{
    a_scope_ptr sp {body_scope(r)};
    an_expr_or_stmt_traversal_block tb;
    init_mark_traversal(&tb);
    a_type_ptr rt {r->type ? skip_typerefs(r->type) : nullptr};
    if (rt && rt->kind == tk_routine && rt->variant.routine.extra_info)
    {
        for (a_param_type_ptr p {rt->variant.routine.extra_info->param_type_list}; p; p = p->next)
        {
            if (p->default_arg_expr)
            {
                traverse_expr(p->default_arg_expr, &tb);
            }
        }
    }
    if (sp != nullptr)
    {
        for (a_constructor_init_ptr ci {sp->variant.routine.constructor_inits}; ci; ci = ci->next)
        {
            if (ci->initializer)
            {
                traverse_dynamic_init(ci->initializer, &tb);
            }
            if (ci->source_expr)
            {
                traverse_expr(ci->source_expr, &tb);
            }
        }
        if (sp->assoc_block != nullptr)
        {
            // record 0074 item 2: the body of a specification function is exempt as an attribute's arguments are, so its nodes are scanned for the `typeof`
            // copies of the sequence macros (and of `cerastes_old_value`) too, by the same rule
            g_marking_attribute_arguments = true;
            traverse_statement(sp->assoc_block, &tb);
            g_marking_attribute_arguments = false;
        }
    }
    if (tb.terminate && tb.shared_expr_budget == 0U)
    {
        report(Diag::analysis_limit_reached, r->source_corresp.decl_position,
               {"the budget of shared expressions in \"" + rname(r) + "\""});
    }
}

void mark_ghost_values();

void mark_exempt_nodes()
{
    for (an_attribute_ptr a : g_c.cerastes_attributes)
    {
        mark_attribute_arguments(a);
    }
    for (a_routine_ptr r : g_c.routines)
    {
        for (an_attribute_ptr a {r->source_corresp.attributes}; a; a = a->next)
        {
            mark_attribute_arguments(a);
        }
        if (marked(r, Annot::predicate) || marked(r, Annot::pure))
        {
            mark_spec_body(r);
        }
    }
    for (a_statement_ptr st : g_c.annotated_statements)
    {
        for (an_attribute_ptr a {st->attributes}; a; a = a->next)
        {
            mark_attribute_arguments(a);
        }
    }
    mark_ghost_values(); // before the `typeof` copies: those of a ghost value's sequence operations are excused as an attribute argument's are
    // what stands in a specification outside every type (record 0084 C7)
    g_specification_nodes = g_exempt_nodes;
    mark_typeof_copies();
}

// The class type a variable's type reaches through typedefs, arrays, pointers and references, or null.
a_type_ptr class_behind(a_type_ptr t)
{
    for (int guard {0}; t != nullptr && guard < 32; ++guard)
    {
        t = skip_typerefs(t);
        if (t->kind == tk_array)
        {
            t = t->variant.array.element_type;
        }
        else if (t->kind == tk_pointer)
        {
            t = t->variant.pointer.type;
        }
        else
        {
            return t;
        }
    }
    return nullptr;
}

// One of the four routines the sequence macros of <cerastes.h> expand to (record 0074 item 2), decided by name alone as the body walk does
// (il_query.cpp is_spec_function_name): a program that predeclares, redeclares or defines one of them does not escape the rule, and a routine of the program's
// own with one of these reserved names is refused in a type in code too (fail closed).  A sequence expression of the header's macros in a type in code
// (`__typeof__(cerastes_seq_len(s))`, a typedef, an array bound, `noexcept(...)`, an enumerator) is a use of a specification function like any other.
bool is_sequence_header_routine(a_routine_ptr r)
{
    const char* n {r->source_corresp.name};
    return n != nullptr && (std::strcmp(n, "cerastes_seq_new_") == 0 || std::strcmp(n, "cerastes_seq_op_") == 0 ||
                            std::strcmp(n, "cerastes_seq_at_") == 0 || std::strcmp(n, "cerastes_seq_len_") == 0);
}

// The routines that `cerastes_old`, `cerastes_old_value`, `cerastes_whole` and `cerastes_unfolding` of <cerastes.h> expand to, by their reserved names alone as
// above: in a type in code too they are uses of specification functions (record 0084 C7, re-read T2: under `__typeof__` in code the front end reads the macros'
// casts and comma, and the compilers only the value, whose qualifiers and array type differ).  In annotations and `pure` bodies they are exempt as all is there.
// (`cerastes_forall` in a type in code stays as it was.)
bool is_entry_value_header_routine(a_routine_ptr r)
{
    const char* n {r->source_corresp.name};
    return n != nullptr && (std::strcmp(n, "cerastes_old_") == 0 || std::strcmp(n, "cerastes_old_value_") == 0 ||
                            std::strcmp(n, "cerastes_whole_") == 0 || std::strcmp(n, "cerastes_unfolding_") == 0);
}

// is_spec_routine for a routine named by many nodes: decided once, and the (costly) qualified name is
// rendered only for a routine that has the name of a specification function.
bool is_spec_routine_cached(a_routine_ptr r)
{
    static std::map<a_routine_ptr, bool> cache;
    auto it {cache.find(r)};
    if (it != cache.end())
    {
        return it->second;
    }
    bool result {marked(r, Annot::predicate) || marked(r, Annot::pure) ||
                 (is_spec_name(r->source_corresp.name) && is_spec_routine(r)) || is_sequence_header_routine(r) ||
                 is_entry_value_header_routine(r) || seq_class_routine(r) != SeqMember::none};
    cache[r] = result;
    return result;
}

void check_all_spec_references()
{
    // What the body walks reported already, by line: a use also seen here as a node or a constant (the operand of
    // `&f` inside the constant that the walk reported at the initializer) is the same use.
    std::set<std::tuple<std::string, unsigned long, std::string>> done;
    for (const SpecCall& c : g_spec_calls)
    {
        SrcPos p {resolve(c.at)};
        if (p.known)
        {
            done.insert({p.file, p.line, c.callee});
        }
    }
    auto fresh = [&](const a_source_position& at, const std::string& callee)
    {
        SrcPos p {resolve(at)};
        return !p.known || done.insert({p.file, p.line, callee}).second;
    };
    for (an_expr_node_ptr e : g_c.routine_nodes)
    {
        check_namespaced_spec(e);
        a_routine_ptr callee {e->variant.routine.ptr};
        if (callee == nullptr || !is_spec_routine_cached(callee))
        {
            continue;
        }
        if (g_exempt_nodes.count(e) || g_handled_nodes.count(e))
        {
            continue;
        }
        // A node with no position is compiler-generated (a copy of a template argument or a default argument whose
        // original, written in the source, has its own node and position).
        if (e->position.seq == 0U)
        {
            continue;
        }
        if (fresh(e->position, rname(callee)))
        {
            report(Diag::spec_call_in_code, e->position, {rname(callee)});
        }
    }
    // `&f` and `&S::f` (R4b): constants that name a specification function, wherever they are used.
    for (a_constant_ptr c : g_c.address_constants)
    {
        a_routine_ptr r {address_constant_routine(c)};
        if (r == nullptr || !is_spec_routine_cached(r) || c->source_corresp.decl_position.seq == 0U)
        {
            continue;
        }
        if (g_exempt_constants.count(c))
        {
            continue;
        }
        if (fresh(c->source_corresp.decl_position, rname(r)))
        {
            report(Diag::spec_call_in_code, c->source_corresp.decl_position, {rname(r)});
        }
    }
    // `V<&nonneg>`, `W<&S::ok>`: the address of a specification function as a template argument of a class.  The
    // class instance has the position of its template, so the use is reported where a variable of that type is
    // declared; an instance no variable has is reported at its template.
    std::map<a_type_ptr, std::string> flagged;
    for (a_type_ptr t : g_c.class_instances)
    {
        for (a_template_arg_ptr a {t->variant.class_struct_union.extra_info->template_arg_list}; a; a = a->next)
        {
            if (a->kind != tak_nontype || a->is_array_bound_of_unknown_type)
            {
                continue;
            }
            a_routine_ptr r {address_constant_routine(a->variant.constant)};
            if (r != nullptr && is_spec_routine_cached(r))
            {
                flagged[t] = rname(r);
            }
        }
    }
    std::set<a_type_ptr> placed;
    for (a_variable_ptr v : g_c.all_variables)
    {
        a_type_ptr t {class_behind(v->type)};
        auto it {t ? flagged.find(t) : flagged.end()};
        // compiler-generated variables (the parameters of implicit members) have no position
        if (it == flagged.end() || v->source_corresp.decl_position.seq == 0U)
        {
            continue;
        }
        placed.insert(t);
        if (fresh(v->source_corresp.decl_position, it->second))
        {
            report(Diag::spec_call_in_code, v->source_corresp.decl_position, {it->second});
        }
    }
    std::set<std::string> placed_callees;
    for (a_type_ptr t : placed)
    {
        placed_callees.insert(flagged[t]);
    }
    for (const auto& f : flagged)
    {
        if (placed.count(f.first))
        {
            continue;
        }
        // Another type entry of an instance already placed (a qualified or reference variant, with no position)
        if (f.first->source_corresp.decl_position.seq == 0U && placed_callees.count(f.second))
        {
            continue;
        }
        if (fresh(f.first->source_corresp.decl_position, f.second))
        {
            report(Diag::spec_call_in_code, f.first->source_corresp.decl_position, {f.second});
        }
    }
}

// ---- R2-1: an explicit specialization of a member template written inside its class ------------------------
// (`template <> int f<int>(int)` in the class template, CWG 727).  When the class template is never instantiated
// EDG checks nothing about it, so a contract that differs from the primary's, one that is added, and one that
// is dropped would all go unseen.  Such a specialization is rejected when it, or the member template of the
// same name in its class, carries a contract (consistent with decision 0006 item 6: explicit specializations of
// member templates with a contract are not supported).  Reported at the specialization.
bool has_contract(a_routine_ptr r)
{
    return !contracts_of(r).empty();
}

void check_in_class_specialization(a_routine_ptr r)
{
    if (!r->is_in_class_specialization)
    {
        return;
    }
    bool contract {has_contract(r)};
    const char* name {r->source_corresp.name};
    a_scope_ptr cs {r->source_corresp.parent_scope};
    if (!contract && name != nullptr && cs != nullptr && cs->kind == sck_class_struct_union)
    {
        for (a_routine_ptr m {cs->routines}; m != nullptr && !contract; m = m->next)
        {
            if (m != r && !m->is_in_class_specialization && m->source_corresp.name != nullptr &&
                std::strcmp(m->source_corresp.name, name) == 0 && has_contract(m))
            {
                contract = true;
            }
        }
        if (!contract)
        {
            // the primary may be a template that is only reachable through the root template of this routine
            a_routine_ptr root {root_routine(r)};
            if (root != nullptr && root != r && has_contract(root))
            {
                contract = true;
            }
        }
    }
    if (contract)
    {
        report(Diag::in_class_specialization_contract, r->source_corresp.decl_position, {rname(r)});
    }
}

// ---- Ghost code: places, values and the sweep (decision 0074 items 13 (b), 15 and 18; M4.5f3 Parts E and G) ----------------------
//
// What the front end hands over (internal/upstream/attribute-registration.md 5.15): a spec-only variable (a ghost local's `stmk_decl` is unmarked: the variable is what
// is marked), a spec-only routine (a lemma) and a statement that carries the mark (a ghost assignment or call).  The sweep is positive identification in two steps:
//  1. before the encoder (`refuse_misplaced_ghost_code`, from check_annotations, in every mode): a spec-only variable or marked statement that does not stand as a statement
//     directly in a braced block of the body of a real function (a statement expression's block, a discarded `if constexpr` branch, a `static` initializer, a `case` value,
//     an array bound, a `pure` or `predicate` body, a `constexpr` or `consteval` function, a lambda: whatever EDG accepts) is refused; so is every spec-only variable at file
//     or namespace scope (M8), a ghost statement or local inside a lemma, and a lemma whose routine record is no lemma's (Part L, `lemma_shape_refusals`);
//  2. after the encoder (`sweep_unread_ghost_code`, from verify_encode; with nothing read in a mode that has no encoder): every placed spec-only routine, variable and marked
//     statement is one the encoder's reader read (or refused with its own report); anything else is refused here.
// The values (a ghost initializer, the value of a ghost assignment) are annotation expressions: scanned as a `check`'s argument is (a side effect, a throw, a new or delete
// are `annotation_side_effect`) and exempt from the rule of the specification functions (`pure` functions, getters and sequence operations may be applied there).  A
// reference to a spec-only routine or variable from any other node of the IL (`check_ghost_references`) is refused, whatever the front end believes.

void ghost_mark_on_expr(an_expr_node_ptr e, an_expr_or_stmt_traversal_block_ptr tb)
{
    if (!g_ghost_value_nodes.insert(e).second)
    {
        tb->suppress_subtree_walk = TRUE;
        return;
    }
    g_exempt_nodes.insert(e);
    g_attribute_nodes.push_back(
        e); // the types of its nodes decide which `typeof` copies are excused (mark_typeof_copies)
}

void mark_ghost_value(an_expr_node_ptr root, a_dynamic_init_ptr init)
{
    an_expr_or_stmt_traversal_block tb;
    init_mark_traversal(&tb);
    tb.process_expr = ghost_mark_on_expr;
    if (root != nullptr)
    {
        traverse_expr(root, &tb);
    }
    if (init != nullptr)
    {
        traverse_dynamic_init(init, &tb);
    }
}

// Every statement kind a ghost statement may be nested in below its function's body block: nothing else (a statement expression's block has no parent; a constexpr-if
// statement, a range-based for and the like are not on the list).
bool ghost_ancestor_ok(a_statement_ptr s)
{
    switch (s->kind)
    {
        case stmk_block:
        case stmk_if:
        case stmk_while:
        case stmk_end_test_while:
        case stmk_for:
        case stmk_switch:
            return true;
        default:
            return false;
    }
}

// The routine whose body block is `top`.
std::map<a_statement_ptr, a_routine_ptr> g_body_blocks;

// The real function whose body holds the statement `s` at statement level (every ancestor of `s` is a block or an `if`, loop or `switch` statement, and the top one is the
// function's body block), or null.  A `pure` or `predicate` function, a `constexpr` or `consteval` function and a lambda's call operator are no such function; a lemma is
// not either (the caller tells it by `routine_is_spec_only`).
a_routine_ptr ghost_home(a_statement_ptr s, bool* lemma)
{
    *lemma = false;
    a_statement_ptr top {nullptr};
    int guard {0};
    for (a_statement_ptr p {s != nullptr ? s->parent : nullptr}; p != nullptr && guard < 4096; p = p->parent, ++guard)
    {
        if (!ghost_ancestor_ok(p))
        {
            return nullptr;
        }
        top = p;
    }
    if (top == nullptr || top->kind != stmk_block)
    {
        return nullptr;
    }
    auto it {g_body_blocks.find(top)};
    if (it == g_body_blocks.end())
    {
        return nullptr;
    }
    a_routine_ptr r {it->second};
    if (routine_is_spec_only(r))
    {
        *lemma = true;
        return nullptr;
    }
    if (r->is_constexpr || r->is_consteval || r->is_lambda_body || g_lambda_routines.count(r) != 0U ||
        marked(r, Annot::pure) || marked(r, Annot::predicate))
    {
        return nullptr;
    }
    return r;
}

const char* const kGhostGlobalText {
    "a ghost variable at file or namespace scope (\"[[cerastes::ghost(...)]]\" outside a function) is not built (decision 0074, \"Not built\": a ghost global; M8)"};
const char* const kGhostPlaceText {
    "ghost code that does not stand as a statement directly in a braced block of the body of a function (a ghost local, a ghost assignment or a lemma call is a statement of a "
    "block: not in a statement expression, an operand of `sizeof`, `typeof`, `decltype` or `_Generic`, a `case` label, an array bound, a `static` initializer, the discarded "
    "branch of `if constexpr`, a contract, a `pure` or `predicate` function, a `constexpr` or `consteval` function or a lambda: record 0074 item 13 (b))"};
const char* const kGhostSystemText {
    "ghost code in a system header (nothing outside the program's own code may carry the mark; a `#pragma GCC system_header` header is one: record 0074 item 18)"};
const char* const kGhostInLemmaText {
    "a `CERASTES_GHOST` statement or local inside a lemma (a lemma's body is ghost already: write the statement or the local without `CERASTES_GHOST`: record 0074 item 16 (c))"};
const char* const kGhostShapeText {
    "a ghost statement that is not a simple assignment `g = e` to a ghost local (a compound assignment, `++`, `--` or another expression writes more than the ghost local: record 0074 item 15)"};
const char* const kGhostUnreadText {
    "ghost code in a function body that `cerastes verify` does not read (a function outside the verified file, a template or any body the encoder does not encode: record 0074 item 18)"};
const char* const kGhostNoVerifyText {
    "ghost code is read only by `cerastes verify` (record 0074 item 18): this run does not verify"};

// Where a refusal points: the entity's or statement's own position (the declarator's, for a variable; the first token of the expression, for a statement), else the
// position of its copy of the attribute.
a_source_position ghost_position(const a_source_position& own, an_attribute_ptr attributes)
{
    if (own.seq != 0U)
    {
        return own;
    }
    for (an_attribute_ptr a {attributes}; a; a = a->next)
    {
        if (is_spec_only_attribute(a))
        {
            return a->position;
        }
    }
    return own;
}

// The decision for one spec-only variable or marked statement.
enum class GhostFate
{
    placed,  // a statement of a real function's body: the encoder's reader reads it
    skipped, // a local or a statement of a lemma's body: refused (a lemma's body is ghost already)
    global,  // a variable at file or namespace scope
    system, // a variable or statement written in a system header (a `#pragma GCC system_header` one included): nothing outside the program's own code may carry the mark
    misplaced
};

bool ghost_in_system_file(const a_source_position& p)
{
    // EDG's own notion, in verify mode too (a `#pragma GCC system_header` file is a system header here although it is a verified file there: its pragma is refused by the encoder)
    return p.seq != 0U && seq_is_in_system_header(p.seq);
}

GhostFate ghost_fate_of_variable(a_variable_ptr v, a_routine_ptr* home)
{
    *home = nullptr;
    a_scope_ptr ps {v->source_corresp.parent_scope};
    if (ps != nullptr && (ps->kind == sck_file || ps->kind == sck_namespace || ps->kind == sck_namespace_extension ||
                          ps->kind == sck_namespace_reactivation))
    {
        return GhostFate::global;
    }
    auto ds {g_c.ghost_decl_statement.find(v)};
    if (ds == g_c.ghost_decl_statement.end())
    {
        return GhostFate::misplaced;
    }
    bool lemma {false};
    *home = ghost_home(ds->second, &lemma);
    if (lemma)
    {
        return GhostFate::skipped;
    }
    if (*home != nullptr && ghost_in_system_file(v->source_corresp.decl_position))
    {
        return GhostFate::system;
    }
    return *home != nullptr ? GhostFate::placed : GhostFate::misplaced;
}

GhostFate ghost_fate_of_statement(a_statement_ptr s, a_routine_ptr* home)
{
    bool lemma {false};
    *home = ghost_home(s, &lemma);
    if (lemma)
    {
        return GhostFate::skipped;
    }
    if (*home != nullptr && ghost_in_system_file(s->position))
    {
        return GhostFate::system;
    }
    return *home != nullptr ? GhostFate::placed : GhostFate::misplaced;
}

// `g = e`: the value `e` of a marked statement that is a simple assignment, else null.
an_expr_node_ptr ghost_assignment_value(a_statement_ptr s)
{
    if (s->kind == stmk_expr && s->expr != nullptr)
    {
        // record 0074 item 12: the class's `g = e` is `operator=` of the header's class (a compiler-generated indirection of the call): its value, as `eok_assign`'s second operand
        if (an_expr_node_ptr v {seq_class_assignment_value(s->expr)})
        {
            return v;
        }
    }
    if (s->kind != stmk_expr || s->expr == nullptr || s->expr->kind != enk_operation ||
        s->expr->variant.operation.kind != eok_assign)
    {
        return nullptr;
    }
    an_expr_node_ptr lhs {s->expr->variant.operation.operands};
    if (lhs == nullptr || lhs->next == nullptr || lhs->next->next != nullptr)
    {
        return nullptr;
    }
    return lhs->next;
}

// The value of an assignment, through the front end's own conversions.
an_expr_node_ptr ghost_peel_conversions(an_expr_node_ptr e)
{
    for (int guard {0};
         e != nullptr && e->kind == enk_operation && e->variant.operation.kind == eok_cast && e->compiler_generated &&
         e->variant.operation.operands != nullptr && e->variant.operation.operands->next == nullptr && guard < 16;
         ++guard)
    {
        e = e->variant.operation.operands;
    }
    return e;
}

bool ghost_writes_first_operand(an_expr_operator_kind k)
{
    switch (k)
    {
        case eok_assign:
        case eok_add_assign:
        case eok_subtract_assign:
        case eok_multiply_assign:
        case eok_divide_assign:
        case eok_remainder_assign:
        case eok_shiftl_assign:
        case eok_shiftr_assign:
        case eok_and_assign:
        case eok_or_assign:
        case eok_xor_assign:
        case eok_padd_assign:
        case eok_psubtract_assign:
        case eok_bassign:
        case eok_post_incr:
        case eok_post_decr:
        case eok_pre_incr:
        case eok_pre_decr:
            return true;
        default:
            return false;
    }
}

// Scans one ghost value as the argument of a `check` is scanned: a side effect, a throw or a new or delete in it is `annotation_side_effect`.
void scan_ghost_value(an_expr_node_ptr root, a_routine_ptr owner)
{
    Scan sc;
    sc.annot = Annot::check;
    sc.owner = owner;
    sc.context = instance_context(owner);
    scan_expression(root, sc);
}

// ---- Part L: a lemma's routine record, its body's roots and the nets that keep its name out of every other place (record 0074 items 16 to 18) --------------
//
// Step 1 decides here, from the IL record alone, everything about a lemma that does not need a type of the VIR (`lemma_shape_refusals`): the routine rules R1 to R9 of
// the design note, the unnamed parameter and the `extern "C"` block.  A lemma with a refusal is reported once and never read (step 2 does not ask for it); the encoder
// decides what needs the types and the body (its parameters' and locals' types, the statements, the calls).  Three nets keep a lemma's name out of every other place:
// EDG's name rule (#3628, code), `check_lemma_references` below (every other place, whatever the encoder does) and the encoder's call reader.

struct LemmaRefusal
{
    a_source_position at;
    std::string text;
};

std::map<a_routine_ptr, std::vector<LemmaRefusal>> g_lemma_refusals;

// The names of every routine of the IL (implicit declarations included) and of every variable outside a function (file, namespace and class scope): a lemma's name is
// declared once (item 16 (b)).  A local or a parameter of that name only hides the lemma in its own scope.
struct LemmaNames
{
    bool built {false};
    std::map<std::string, size_t> routines;
    std::map<std::string, size_t> variables;
};
LemmaNames g_lemma_names;

void build_lemma_names()
{
    if (g_lemma_names.built)
    {
        return;
    }
    g_lemma_names.built = true;
    for (a_routine_ptr q : g_c.routines)
    {
        if (q->source_corresp.name != nullptr)
        {
            ++g_lemma_names.routines[q->source_corresp.name];
        }
    }
    for (a_variable_ptr v : g_c.variables)
    {
        if (!v->is_parameter && v->source_corresp.name != nullptr)
        {
            ++g_lemma_names.variables[v->source_corresp.name];
        }
    }
}

// The braced linkage specifications (`extern "C" { ... }`) of the file scope, from the source sequence: the routine's own linkage reads `C++` inside one.
struct LinkageBlock
{
    a_source_position first;
    a_source_position last;
};
std::vector<LinkageBlock> g_linkage_blocks;
bool g_linkage_blocks_built {false};

bool position_not_after(const a_source_position& a, const a_source_position& b)
{
    return a.seq < b.seq || (a.seq == b.seq && a.column <= b.column);
}

void build_linkage_blocks()
{
    if (g_linkage_blocks_built)
    {
        return;
    }
    g_linkage_blocks_built = true;
    if (il_header.primary_scope == nullptr)
    {
        return;
    }
    for (a_source_sequence_entry_ptr e {il_header.primary_scope->source_sequence_list}; e != nullptr; e = e->next)
    {
        if (e->entity.kind == iek_linkage_spec_block && e->entity.ptr != nullptr)
        {
            auto b {reinterpret_cast<a_linkage_spec_block_ptr>(e->entity.ptr)};
            g_linkage_blocks.push_back({b->position, b->end_position});
        }
    }
}

bool in_linkage_block(const a_source_position& p)
{
    build_linkage_blocks();
    if (p.seq == 0U)
    {
        return false;
    }
    for (const LinkageBlock& b : g_linkage_blocks)
    {
        if (position_not_after(b.first, p) && position_not_after(p, b.last))
        {
            return true;
        }
    }
    return false;
}

const char* lemma_storage_text(a_storage_class sc)
{
    switch (sc)
    {
        case sc_unspecified:
            return nullptr;
        case sc_static:
            return "`static`";
        case sc_extern:
            return "`extern`";
        default:
            return "with a storage class";
    }
}

// R10 (record 0074 item 13, session 5): the replacement text of one of the header's own macros, from the macro list of the IL.  The record is the
// one whose directive stands in the real <cerastes.h> (a definition elsewhere is `annotation_macro_changed`); exactly one is found, else none
// (fail closed).  `replacement_text_range` is the front end's range of the text after the macro's parameter list.
struct HeaderMacroRange
{
    bool found {false};
    a_source_position first;
    a_source_position last;
};

HeaderMacroRange header_macro_range(const char* name)
{
    HeaderMacroRange out;
    size_t count {0U};
    for (a_macro_ptr m {il_header.macros}; m != nullptr; m = m->next)
    {
        if (m->is_undef || m->is_predefined || m->is_command_line_definition || macro_name(m) != name ||
            physical_path(m->source_corresp.decl_position) != real_cerastes_header())
        {
            continue;
        }
        ++count;
        out.first = m->replacement_text_range.start;
        out.last = m->replacement_text_range.end;
    }
    out.found = count == 1U && out.first.seq != 0U && out.last.seq != 0U;
    return out;
}

// Whether the ORIGINAL position of `p` (EDG's `orig_seq` and `orig_column`: where the token's text was written, a macro definition's replacement
// text for a token a macro put there) lies in the range.  A token that is not in a macro expansion has its own position as origin and is no
// token of any macro's replacement text, so it is never in the range.
bool origin_in(const a_source_position& p, const HeaderMacroRange& m)
{
    if (!m.found || p.orig_seq == 0U || (p.orig_seq == p.seq && p.orig_column == p.column))
    {
        return false;
    }
    const auto at {std::make_pair(p.orig_seq, p.orig_column)};
    return std::make_pair(m.first.seq, m.first.column) <= at && at <= std::make_pair(m.last.seq, m.last.column);
}

// The text of the R10 refusal: a lemma is the argument of the header's `CERASTES_LEMMA`.
const char* const kLemmaSpellingText {
    "a lemma that is not written `CERASTES_LEMMA(...)` (its expansion puts a static assertion, the anchor, before the lemma, so that a token written before it binds to the same declaration for every compiler: the raw `[[cerastes::ghost(...)]];`, a file-scope `CERASTES_GHOST(...);` and a hand-written anchor have no such assertion: record 0074 item 13)"};

// Whether the lemma `r` is the argument of an invocation of the header's own `CERASTES_LEMMA` macro: (i) its `cerastes::ghost` attribute token
// originates in that macro's replacement text, which is the anchor followed by the attribute with nothing between, and (ii) a static assertion of
// the file scope stands at the attribute's position (the top-level invocation: the same expansion) with its own tokens originating in the replacement
// text of `CERASTES_LEMMA_ANCHOR_` (so the anchor is a measured fact, not a property of the header's text: a program that makes `static_assert` or
// `true` a macro of its own has a static assertion whose tokens originate elsewhere).
bool lemma_written_with_macro(a_routine_ptr r)
{
    const HeaderMacroRange lemma {header_macro_range("CERASTES_LEMMA")};
    const HeaderMacroRange anchor {header_macro_range("CERASTES_LEMMA_ANCHOR_")};
    if (!lemma.found || !anchor.found)
    {
        return false;
    }
    an_attribute_ptr ghost {nullptr};
    for (an_attribute_ptr a {r->source_corresp.attributes}; a != nullptr; a = a->next)
    {
        if (is_spec_only_attribute(a))
        {
            ghost = a;
            break;
        }
    }
    if (ghost == nullptr || !origin_in(ghost->position, lemma) || il_header.primary_scope == nullptr)
    {
        return false;
    }
    for (a_source_sequence_entry_ptr e {il_header.primary_scope->source_sequence_list}; e != nullptr; e = e->next)
    {
        if (e->entity.kind != iek_static_assertion || e->entity.ptr == nullptr)
        {
            continue;
        }
        const a_source_position& p {reinterpret_cast<a_static_assertion_ptr>(e->entity.ptr)->position};
        if (p.seq == ghost->position.seq && p.column == ghost->position.column && origin_in(p, anchor))
        {
            return true;
        }
    }
    return false;
}

std::vector<LemmaRefusal> compute_lemma_refusals(a_routine_ptr r)
{
    std::vector<LemmaRefusal> out;
    const a_source_position at {ghost_position(r->source_corresp.decl_position, r->source_corresp.attributes)};
    const std::string tail {" (record 0074 item 16)"};
    auto add = [&](const a_source_position& where, const std::string& text)
    {
        out.push_back({where.seq != 0U ? where : at, text + tail});
    };
    // R2: nothing outside the program's own code carries the mark.
    if (ghost_in_system_file(r->source_corresp.decl_position))
    {
        out.push_back({at, kGhostSystemText});
        return out;
    }
    // R1: an ordinary named function at file scope, in no namespace.
    a_scope_ptr ps {r->source_corresp.parent_scope};
    if (ps == nullptr || ps->kind != sck_file || r->source_corresp.is_class_member || r->is_template_function ||
        r->assoc_template != nullptr || r->is_prototype_instantiation || r->is_specialized ||
        r->special_kind != sfk_none || r->is_lambda_body)
    {
        add(at,
            "a lemma that does not stand at file scope in no namespace, or that is a member, a template, an instance, an operator or a lambda (a lemma is an ordinary named function at file scope, in no namespace)");
        return out;
    }
    // R10 (item 13, session 5): the lemma is the argument of the header's own `CERASTES_LEMMA`, whose anchor stands before it.
    if (!lemma_written_with_macro(r))
    {
        out.push_back({at, kLemmaSpellingText});
    }
    // R-extern-C (item 16 (f)): found through the linkage-specification block around the lemma.
    if (in_linkage_block(r->source_corresp.decl_position))
    {
        add(at, "a lemma inside a linkage specification block (`extern \"C\" { }`: item 16 (f))");
    }
    const char* const name {r->source_corresp.name};
    if (name != nullptr && std::strcmp(name, "main") == 0)
    {
        // R4 (the name is `main`, whatever else declares it)
        add(at, "a lemma named \"main\"");
    }
    else if (name != nullptr)
    {
        // R3: the name is declared once, over every routine and every variable outside a function.
        build_lemma_names();
        const auto rn {g_lemma_names.routines.find(name)};
        const auto vn {g_lemma_names.variables.find(name)};
        if ((rn != g_lemma_names.routines.end() && rn->second > 1U) || vn != g_lemma_names.variables.end())
        {
            add(at,
                std::string("the name \"") + name +
                    "\" of a lemma is declared by something else in the program (another function or overload, a variable at file, namespace or class scope, or an implicit declaration: a lemma's name is declared once, item 16 (b))");
        }
    }
    // R5: external linkage, not inline, constexpr, consteval, deleted or noreturn.
    const char* storage {lemma_storage_text(r->declared_storage_class)};
    if (storage == nullptr && r->storage_class == sc_static)
    {
        storage = lemma_storage_text(sc_static);
    }
    auto flag = [&](const char* what)
    {
        add(at, std::string("a lemma declared ") + what +
                    " (a lemma has external linkage and is not inline, constexpr, consteval, deleted or noreturn)");
    };
    if (storage != nullptr)
    {
        flag(storage);
    }
    if (r->is_inline)
    {
        flag("`inline`");
    }
    if (r->is_declared_constexpr || r->is_constexpr)
    {
        flag("`constexpr`");
    }
    if (r->is_consteval)
    {
        flag("`consteval`");
    }
    if (r->is_deleted)
    {
        flag("`= delete`");
    }
    a_type_ptr rt {r->type != nullptr ? skip_typerefs(r->type) : nullptr};
    a_routine_type_supplement_ptr x {rt != nullptr && rt->kind == tk_routine ? rt->variant.routine.extra_info
                                                                             : nullptr};
    if (x == nullptr)
    {
        add(at, "a lemma whose type this version cannot read");
        return out;
    }
    if (x->does_not_return)
    {
        flag("`_Noreturn` or `[[noreturn]]`");
    }
    // R6: no exception specification, trailing return type, default argument, variable argument list or function-try-block.
    a_scope_ptr bs {body_scope(r)};
    auto with = [&](const char* what)
    {
        add(at, std::string("a lemma with ") + what);
    };
    if (x->exception_specification != nullptr || r->never_throws)
    {
        with("a `noexcept` specification");
    }
    if (x->trailing_return_type)
    {
        with("a trailing return type");
    }
    for (a_param_type_ptr p {x->param_type_list}; p != nullptr; p = p->next)
    {
        if (p->has_default_arg)
        {
            with("a default argument");
            break;
        }
    }
    if (x->has_ellipsis)
    {
        with("a variable argument list");
    }
    if (r->contains_try_block && bs != nullptr && bs->assoc_block != nullptr && bs->assoc_block->kind == stmk_try_block)
    {
        with("a function-try-block");
    }
    // R7: void.
    a_type_ptr ret {rt->variant.routine.return_type != nullptr ? skip_typerefs(rt->variant.routine.return_type)
                                                               : nullptr};
    if (ret == nullptr || ret->kind != tk_void)
    {
        add(at, "a lemma that returns a value (a lemma returns void)");
    }
    // R8: the contract clauses and the one ghost mark, on the lemma; nothing on a parameter.
    size_t ghost_marks {0U};
    for (an_attribute_ptr a {r->source_corresp.attributes}; a != nullptr; a = a->next)
    {
        if (is_spec_only_attribute(a))
        {
            if (++ghost_marks > 1U)
            {
                add(a->position,
                    "an attribute other than a contract clause on a lemma (a second ghost mark: item 16 (f))");
            }
            continue;
        }
        const Annot k {classify(a)};
        if (is_registered_cerastes(a) && (k == Annot::requires_ || k == Annot::ensures || k == Annot::decreases))
        {
            continue;
        }
        add(a->position, "an attribute other than a contract clause on a lemma (item 16 (f))");
    }
    for (a_param_type_ptr p {x->param_type_list}; p != nullptr; p = p->next)
    {
        if (p->attributes != nullptr)
        {
            add(p->attributes->position,
                "an attribute on a parameter of a lemma (a marker or any other attribute: item 16 (f))");
        }
    }
    // R9: a body in the verified file.
    if (bs == nullptr || bs->assoc_block == nullptr || !in_verified_file(bs->assoc_block->position))
    {
        add(at, "a lemma without a body in the verified file");
        return out;
    }
    // R-unnamed (item 16 (f)), and an attribute on a parameter's own variable.
    for (a_variable_ptr v {bs->variant.routine.parameters}; v != nullptr; v = v->next)
    {
        const a_source_position pat {v->source_corresp.decl_position};
        if (v->source_corresp.name == nullptr || *v->source_corresp.name == '\0')
        {
            add(pat, "a lemma parameter without a name (item 16 (f))");
        }
        if (v->source_corresp.attributes != nullptr)
        {
            add(v->source_corresp.attributes->position,
                "an attribute on a parameter of a lemma (a marker or any other attribute: item 16 (f))");
        }
    }
    return out;
}

// The refusals of a spec-only routine's record (empty: the lemma is read), decided once.
const std::vector<LemmaRefusal>& lemma_shape_refusals(a_routine_ptr r)
{
    auto it {g_lemma_refusals.find(r)};
    if (it == g_lemma_refusals.end())
    {
        it = g_lemma_refusals.emplace(r, compute_lemma_refusals(r)).first;
    }
    return it->second;
}

// The statements of a routine's body, every nesting.
std::vector<a_statement_ptr>* g_statement_sink {nullptr};

void sink_statement(a_statement_ptr s, an_expr_or_stmt_traversal_block_ptr)
{
    g_statement_sink->push_back(s);
}

std::vector<a_statement_ptr> body_statements(a_routine_ptr r)
{
    std::vector<a_statement_ptr> out;
    a_scope_ptr sp {body_scope(r)};
    if (sp == nullptr || sp->assoc_block == nullptr)
    {
        return out;
    }
    an_expr_or_stmt_traversal_block tb;
    clear_expr_or_stmt_traversal_block(&tb);
    tb.process_statement = sink_statement;
    tb.shared_expr_budget = budget();
    std::vector<a_statement_ptr>* saved {g_statement_sink};
    g_statement_sink = &out;
    traverse_statement(sp->assoc_block, &tb);
    g_statement_sink = saved;
    return out;
}

// The called-function node of `f(a, ...)` when `e` is the call and `f` a spec-only routine: the shape of a lemma call as a whole statement.  Else null.
an_expr_node_ptr lemma_callee_node(an_expr_node_ptr e)
{
    if (e == nullptr || e->kind != enk_operation || e->variant.operation.kind != eok_call)
    {
        return nullptr;
    }
    an_expr_node_ptr c {e->variant.operation.operands};
    if (c == nullptr || c->kind != enk_routine || c->variant.routine.ptr == nullptr ||
        !routine_is_spec_only(c->variant.routine.ptr))
    {
        return nullptr;
    }
    return c;
}

// The roots of the initializer `d` of a ghost local of type `type` that are annotation expressions, scanned as a `check`'s argument is: the value of `dik_expression`; for the
// header's class `cerastes::seq<T>` also the value of a call's result (`dik_class_result_via_ctor`) and the arguments of one of its constructors (record 0074 item 12).
void scan_ghost_init(a_dynamic_init_ptr d, a_type_ptr type, a_routine_ptr owner)
{
    if (d == nullptr)
    {
        return;
    }
    if (d->kind == dik_expression && d->variant.expression != nullptr)
    {
        scan_ghost_value(d->variant.expression, owner);
    }
    else if (is_seq_class(type))
    {
        if (d->kind == dik_class_result_via_ctor && d->variant.expression != nullptr)
        {
            scan_ghost_value(d->variant.expression, owner);
        }
        else if (d->kind == dik_constructor && is_seq_class_constructor(seq_class_routine(d->variant.constructor.ptr)))
        {
            for (an_expr_node_ptr a {d->variant.constructor.args}; a != nullptr; a = a->next)
            {
                scan_ghost_value(a, owner);
            }
        }
    }
}

// The roots of a lemma's body that are annotation expressions (an `if` condition, a local's initializer, an argument of a lemma call), scanned as a `check`'s argument is:
// a side effect, a throw or a new or delete is `annotation_side_effect`.  A lemma with a refusal of its record is not read, so not scanned.
void scan_lemma_roots(a_routine_ptr r)
{
    if (!lemma_shape_refusals(r).empty())
    {
        return;
    }
    for (a_statement_ptr s : body_statements(r))
    {
        if (s->kind == stmk_if && s->expr != nullptr && s->expr->kind != enk_condition)
        {
            scan_ghost_value(s->expr, r);
        }
        else if (s->kind == stmk_decl)
        {
            for (an_il_entity_list_entry_ptr en {s->variant.decl.entities}; en != nullptr; en = en->next)
            {
                if (en->entity.kind != iek_variable)
                {
                    continue;
                }
                auto v {reinterpret_cast<a_variable_ptr>(en->entity.ptr)};
                a_dynamic_init_ptr d {v->init_kind == initk_dynamic ? v->initializer.dynamic : nullptr};
                if (d != nullptr && !variable_is_spec_only(v))
                {
                    scan_ghost_init(d, v->type, r);
                }
            }
        }
        else if (s->kind == stmk_expr && lemma_callee_node(s->expr) != nullptr)
        {
            for (an_expr_node_ptr a {lemma_callee_node(s->expr)->next}; a != nullptr; a = a->next)
            {
                scan_ghost_value(a, r);
            }
        }
    }
}

// The values of every ghost local and ghost assignment: exempt from the rules of the specification functions and, where the statement is placed, scanned.  Before the
// bodies are walked.  A spec-only routine's body is exempt too (a lemma's: its roots are scanned, `scan_lemma_roots`).
void mark_ghost_values()
{
    g_ghost_value_nodes.clear();
    g_body_blocks.clear();
    for (a_routine_ptr r : g_c.routines)
    {
        if (a_scope_ptr sp {body_scope(r)}; sp != nullptr && sp->assoc_block != nullptr)
        {
            g_body_blocks[sp->assoc_block] = r;
        }
        if (routine_is_spec_only(r))
        {
            a_scope_ptr sp2 {body_scope(r)};
            an_expr_or_stmt_traversal_block tb;
            init_mark_traversal(&tb);
            tb.process_expr = ghost_mark_on_expr;
            if (sp2 != nullptr && sp2->assoc_block != nullptr)
            {
                traverse_statement(sp2->assoc_block, &tb);
            }
            scan_lemma_roots(r); // the roots of a lemma's body are annotation expressions (item 16)
        }
    }
    for (a_variable_ptr v : g_c.ghost_variables)
    {
        a_dynamic_init_ptr d {v->init_kind == initk_dynamic ? v->initializer.dynamic : nullptr};
        if (d == nullptr)
        {
            continue;
        }
        mark_ghost_value(nullptr, d);
        a_routine_ptr home {nullptr};
        if (ghost_fate_of_variable(v, &home) == GhostFate::placed)
        {
            scan_ghost_init(d, v->type, home);
        }
    }
    for (a_statement_ptr s : g_c.ghost_statements)
    {
        if (s->expr == nullptr)
        {
            continue;
        }
        mark_ghost_value(s->expr, nullptr);
        a_routine_ptr home {nullptr};
        if (ghost_fate_of_statement(s, &home) != GhostFate::placed)
        {
            continue;
        }
        an_expr_node_ptr value {ghost_assignment_value(s)};
        an_expr_node_ptr peeled {ghost_peel_conversions(value)};
        if (value == nullptr)
        {
            // not a simple assignment: the encoder's reader refuses it, or it is a lemma call whose arguments are annotation expressions
            // (scanned as a ghost initializer is, and as a lemma body's call arguments are: `CERASTES_GHOST(lem(x++))` is `annotation_side_effect`)
            if (s->kind == stmk_expr && lemma_callee_node(s->expr) != nullptr)
            {
                for (an_expr_node_ptr a {lemma_callee_node(s->expr)->next}; a != nullptr; a = a->next)
                {
                    scan_ghost_value(a, home);
                }
            }
            continue;
        }
        if (peeled != nullptr && peeled->kind == enk_operation &&
            (ghost_writes_first_operand(peeled->variant.operation.kind) || seq_class_assignment(peeled)))
        {
            // `g = h = 1`, `g = h++`: a ghost statement writes one ghost local (item 15)
            report(
                Diag::ghost, peeled->position.seq != 0U ? peeled->position : s->position,
                {"a ghost assignment whose value is itself an assignment, an increment or a decrement (a chained assignment writes more than one variable: record 0074 item 15)"},
                instance_context(home));
            continue;
        }
        scan_ghost_value(value, home);
    }
}

// The expression nodes under a ghost statement or variable that step 1 refused: the reverse sweep skips them, so one cause is one error.
std::set<an_expr_node_ptr> g_refused_nodes;

void note_refused_node(an_expr_node_ptr e, an_expr_or_stmt_traversal_block_ptr tb)
{
    if (!g_refused_nodes.insert(e).second)
    {
        tb->suppress_subtree_walk = TRUE;
    }
}

void note_refused_ghost(an_expr_node_ptr root, a_dynamic_init_ptr init)
{
    an_expr_or_stmt_traversal_block tb;
    init_mark_traversal(&tb);
    tb.process_expr = note_refused_node;
    if (root != nullptr)
    {
        traverse_expr(root, &tb);
    }
    if (init != nullptr)
    {
        traverse_dynamic_init(init, &tb);
    }
}

// Step 1 of the sweep.
void refuse_misplaced_ghost_code()
{
    g_refused_nodes.clear();
    for (a_routine_ptr r : g_c.routines)
    {
        if (routine_is_spec_only(r))
        {
            // a lemma: what its record alone shows (a refused lemma is not read: step 2 does not ask for it)
            for (const LemmaRefusal& f : lemma_shape_refusals(r))
            {
                report(Diag::ghost, f.at, {f.text});
            }
        }
    }
    for (a_variable_ptr v : g_c.ghost_variables)
    {
        a_routine_ptr home {nullptr};
        const GhostFate f {ghost_fate_of_variable(v, &home)};
        if (f == GhostFate::global || f == GhostFate::misplaced || f == GhostFate::system || f == GhostFate::skipped)
        {
            report(Diag::ghost, ghost_position(v->source_corresp.decl_position, v->source_corresp.attributes),
                   {f == GhostFate::global    ? kGhostGlobalText
                    : f == GhostFate::system  ? kGhostSystemText
                    : f == GhostFate::skipped ? kGhostInLemmaText
                                              : kGhostPlaceText});
            note_refused_ghost(nullptr, v->init_kind == initk_dynamic ? v->initializer.dynamic : nullptr);
        }
    }
    for (a_statement_ptr s : g_c.ghost_statements)
    {
        a_routine_ptr home {nullptr};
        const GhostFate f {ghost_fate_of_statement(s, &home)};
        if (f == GhostFate::misplaced || f == GhostFate::system || f == GhostFate::skipped)
        {
            report(Diag::ghost, ghost_position(s->position, s->attributes),
                   {f == GhostFate::system    ? kGhostSystemText
                    : f == GhostFate::skipped ? kGhostInLemmaText
                                              : kGhostPlaceText});
            note_refused_ghost(s->expr, nullptr);
        }
        else if (f == GhostFate::placed && ghost_assignment_value(s) == nullptr)
        {
            // a placed ghost statement that is no simple assignment `g = e`: a call is read by the encoder (a lemma call, or its refusal: item 16), anything else writes more
            // than a ghost local (item 15)
            const bool call {s->kind == stmk_expr && s->expr != nullptr && s->expr->kind == enk_operation &&
                             s->expr->variant.operation.kind == eok_call};
            if (!call)
            {
                report(Diag::ghost, ghost_position(s->position, s->attributes), {kGhostShapeText});
                note_refused_ghost(s->expr, nullptr);
            }
        }
    }
}

// The reverse direction (item 18): a reference to a spec-only routine or variable from a node that is no ghost value, no spec-only routine's body and no argument of a
// registered attribute.  The front end refuses every such name (14 (iv)): this is the backstop behind it, found by entity.
// A lemma is named in exactly one way (item 16 (a)): as the called function of a lemma call the reader reads, a ghost call statement or a statement of a lemma's body.  Every
// other node, address or template argument that names a lemma is refused, wherever it stands (a `requires`, an `ensures`, an invariant, a `decreases`, a `check`, a ghost
// initializer, a lemma's own contract, a sub-expression of a lemma body's statement): no excuse of `g_exempt_nodes` or `g_exempt_constants` reaches it.  A node under a
// statement or variable step 1 refused is skipped.
void check_lemma_references()
{
    std::set<an_expr_node_ptr> callees;
    for (a_statement_ptr s : g_c.ghost_statements)
    {
        a_routine_ptr home {nullptr};
        if (ghost_fate_of_statement(s, &home) == GhostFate::placed)
        {
            if (an_expr_node_ptr c {lemma_callee_node(s->expr)}; c != nullptr)
            {
                callees.insert(c);
            }
        }
    }
    for (a_routine_ptr r : g_c.routines)
    {
        if (!routine_is_spec_only(r))
        {
            continue;
        }
        for (a_statement_ptr s : body_statements(r))
        {
            if (s->kind == stmk_expr)
            {
                if (an_expr_node_ptr c {lemma_callee_node(s->expr)}; c != nullptr)
                {
                    callees.insert(c);
                }
            }
        }
    }
    auto refuse = [](const a_source_position& at, a_routine_ptr lemma)
    {
        report(
            Diag::ghost,
            at.seq != 0U ? at : ghost_position(lemma->source_corresp.decl_position, lemma->source_corresp.attributes),
            {"the lemma \"" + rname(lemma) +
             "\" named anywhere but as the called function of a ghost call statement or of a lemma's statement (record 0074 items 16 (a) and 18)"});
    };
    for (an_expr_node_ptr e : g_c.routine_nodes)
    {
        a_routine_ptr r {e->variant.routine.ptr};
        if (r != nullptr && routine_is_spec_only(r) && callees.count(e) == 0U && g_refused_nodes.count(e) == 0U)
        {
            refuse(e->position, r);
        }
    }
    // `V<&lem>`: the address of a lemma as a template argument of a class; the use is a variable of that type, else the template.
    std::map<a_type_ptr, a_routine_ptr> flagged;
    std::set<a_constant_ptr> claimed;
    for (a_type_ptr t : g_c.class_instances)
    {
        for (a_template_arg_ptr a {t->variant.class_struct_union.extra_info->template_arg_list}; a; a = a->next)
        {
            if (a->kind != tak_nontype || a->is_array_bound_of_unknown_type)
            {
                continue;
            }
            a_routine_ptr r {address_constant_routine(a->variant.constant)};
            if (r != nullptr && routine_is_spec_only(r))
            {
                flagged[t] = r;
                claimed.insert(a->variant.constant);
            }
        }
    }
    std::set<a_type_ptr> placed;
    for (a_variable_ptr v : g_c.all_variables)
    {
        a_type_ptr t {class_behind(v->type)};
        auto it {t != nullptr ? flagged.find(t) : flagged.end()};
        if (it != flagged.end() && v->source_corresp.decl_position.seq != 0U)
        {
            placed.insert(t);
            refuse(v->source_corresp.decl_position, it->second);
        }
    }
    for (const auto& f : flagged)
    {
        if (placed.count(f.first) == 0U)
        {
            refuse(f.first->source_corresp.decl_position, f.second);
        }
    }
    // `&lem`, and a lemma as a value: the address constants of every routine, wherever they are used.
    for (a_constant_ptr c : g_c.address_constants)
    {
        a_routine_ptr r {address_constant_routine(c)};
        if (r != nullptr && routine_is_spec_only(r) && claimed.count(c) == 0U)
        {
            refuse(c->source_corresp.decl_position, r);
        }
    }
}

void check_ghost_references()
{
    auto refuse = [](const an_expr_node_ptr e, const char* what)
    {
        report(
            Diag::ghost, e->position,
            {std::string("a reference to ") + what +
             " from code that is not ghost code (a spec-only entity is named only by ghost code and by the arguments of a contract, a `check` and a loop invariant: record 0074 item 18)"});
    };
    check_lemma_references();
    for (an_expr_node_ptr e : g_c.spec_only_nodes)
    {
        if (g_exempt_nodes.count(e) == 0U)
        {
            refuse(e, e->kind == enk_variable ? "a spec-only variable" : "a spec-only operator new or delete");
        }
    }
}

// Step 1, as check_annotations runs it (the spec-only routines are refused once, here).
void refuse_ghost_code()
{
    refuse_misplaced_ghost_code();
    check_ghost_references();
}

} // namespace

std::vector<ConfigRead> name_reads(const NameReads& target)
{
    return scan_name_reads(target);
}

namespace {

// The text of each verified file, each once; an unreadable one is reported
struct OwnText
{
    a_source_file_ptr file;
    std::string text;
};

std::vector<OwnText> own_texts()
{
    std::vector<OwnText> texts;
    a_source_file_ptr primary {il_header.primary_source_file};
    if (primary == nullptr)
    {
        return texts;
    }
    std::vector<a_source_file_ptr> files;
    if (own_source_file(primary))
    {
        files.push_back(primary);
    }
    collect_own_files(primary->first_child_file, 0, files);
    std::set<std::string> done;
    for (a_source_file_ptr f : files)
    {
        if (!done.insert(f->full_name).second)
        {
            continue;
        }
        std::ifstream in(f->full_name, std::ios::binary);
        if (!in)
        {
            report_pp_scan_incomplete(std::string("cannot read \"") + f->full_name + "\"", f);
            continue;
        }
        texts.push_back({f, std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>())});
    }
    return texts;
}

// The identifiers of the replacement list of a macro, as the raw bytes hold them
std::set<std::string> list_words(a_macro_ptr m)
{
    std::set<std::string> words;
    if (m->text == nullptr)
    {
        return words;
    }
    const std::string text {m->text};
    std::set<std::string> params;
    std::string variadic;
    for (const PpIdentifier& r :
         pp_raw_scan(text.substr(pp_macro_parameters(text, m->object_like != 0, params, variadic))).runs)
    {
        words.insert(r.name);
    }
    return words;
}

// A directive of a verified file, with every word that a reading of its lines has; of a `#define`, the macro's name apart
struct OwnDirective
{
    a_source_file_ptr file;
    unsigned long line;
    unsigned long col;
    std::string name;            // `define`, `if`
    std::string defines {};      // of a `#define`, the macro's name
    std::set<std::string> words; // the words of the line but the name that a `#define` writes
    // those of them that stand only as the operand of `defined`, `#ifdef` or `#ifndef`, which the preprocessor expands nowhere
    std::set<std::string> unexpanded {};
};

std::vector<OwnDirective> own_directives(const std::vector<OwnText>& texts, bool cplusplus)
{
    std::vector<OwnDirective> out;
    for (const OwnText& t : texts)
    {
        std::vector<std::vector<PpDirective>> readings;
        std::vector<PpIdentifier> ids; // these read a universal character name as the preprocessor spells it
        PpHazards hazards;
        std::string why;
        if (!pp_directives(t.text, cplusplus, readings, why) ||
            !pp_identifiers(t.text, cplusplus, ids, why, nullptr, nullptr, std::string(), &hazards))
        {
            report_pp_scan_incomplete("\"" + std::string(t.file->full_name) + "\": " + why, t.file);
        }
        std::set<std::tuple<unsigned long, unsigned long, std::string>> operands;
        for (const PpIdentifier& o : hazards.macro_operands)
        {
            operands.insert({o.line, o.col, o.name});
        }
        for (const std::vector<PpDirective>& reading : readings)
        {
            for (const PpDirective& d : reading)
            {
                OwnDirective own {t.file, d.line, d.col, d.name, std::string(), {}};
                const bool define {d.name == "define"};
                if (define && !d.words.empty())
                {
                    own.defines = d.words.front();
                }
                for (const std::vector<std::string>* words : {&d.words, &d.line_words})
                {
                    own.words.insert(words->begin() + (define && !words->empty() ? 1 : 0), words->end());
                }
                for (const PpIdentifier& id : ids)
                {
                    if (id.line >= d.line && id.line <= d.last_line &&
                        !(define && operands.count({id.line, id.col, id.name}) != 0U))
                    {
                        own.words.insert(id.name);
                    }
                }
                own.unexpanded = pp_unexpanded_names(d);
                out.push_back(std::move(own));
            }
        }
    }
    return out;
}

// The names of `wanted` that the program gives an entity of its own: a function that it defines, or declares in a class or a
// namespace, and any variable, parameter, field, type, enumerator or template that it declares.  A function that it declares
// without a body at file scope is the library's (record 0011 (6)): `-O`'s macro calls that function.
std::set<std::string> own_entities_named(const IlEntities& entities, const std::set<std::string>& wanted)
{
    std::set<std::string> own;
    for (const auto& [entry, kind] : entities.entities)
    {
        const a_source_correspondence* sc {source_corresp_for_il_entry(entry, kind)};
        if (sc == nullptr || sc->name == nullptr || wanted.count(sc->name) == 0U)
        {
            continue;
        }
        a_seq_number at {sc->decl_position.seq};
        if (kind == iek_routine)
        {
            const a_scope_ptr body {body_scope(reinterpret_cast<a_routine_ptr>(entry))};
            const a_scope_ptr in {sc->parent_scope};
            if (body != nullptr && body->assoc_block != nullptr)
            {
                at = body->assoc_block->position.seq;
            }
            else if (in == nullptr || (in->kind != sck_class_struct_union && in->kind != sck_namespace))
            {
                continue;
            }
        }
        else if (kind != iek_variable && kind != iek_field && kind != iek_type && kind != iek_constant &&
                 kind != iek_template)
        {
            continue;
        }
        if (seq_in_verified_file(at))
        {
            own.insert(sc->name);
        }
    }
    return own;
}

// The macros of the program that no other text than a condition's can see: every use of one is on a condition line, or in the
// replacement list of another of them.  None where the program pastes, which can form a name.
std::set<std::string> condition_only_macros(const std::vector<OwnText>& texts, bool cplusplus)
{
    struct Use
    {
        std::string name;
        std::string in; // the macro whose `#define` line holds the use, "" for any other place
    };
    std::set<std::string> macros;
    std::vector<Use> uses;
    for (a_macro_ptr m {il_header.macros}; m != nullptr; m = m->next)
    {
        if (m->is_command_line_definition && !m->is_undef && m->text != nullptr)
        {
            if (pp_raw_scan(m->text).paste)
            {
                return {};
            }
            for (const std::string& w : list_words(m))
            {
                uses.push_back({w, macro_name(m)});
            }
        }
    }
    for (const OwnText& t : texts)
    {
        const std::optional<PpTextTokens> read {pp_text_tokens(t.text, cplusplus)};
        if (!read || pp_raw_scan(t.text).paste)
        {
            return {};
        }
        for (const PpTextToken& k : read->tokens)
        {
            const PpTextTokens::Directive* d {k.directive == 0U ? nullptr : &read->directives[k.directive - 1U]};
            if (!pp_is_name(k.text))
            {
                continue;
            }
            if (d != nullptr && (d->name == "define" || d->name == "undef") && k.text == d->defines)
            {
                if (d->name == "define")
                {
                    macros.insert(k.text);
                }
                continue;
            }
            if (d == nullptr || !condition_directive(d->name))
            {
                uses.push_back({k.text, d != nullptr && d->name == "define" ? d->defines : std::string()});
            }
        }
    }
    for (bool changed {true}; changed;)
    {
        changed = false;
        for (const Use& u : uses)
        {
            if (macros.count(u.name) != 0U && macros.count(u.in) == 0U)
            {
                macros.erase(u.name);
                changed = true;
            }
        }
    }
    return macros;
}

} // namespace

NameReads config_macro_targets(bool measured)
{
    const bool cplusplus {il_header.source_language != sl_C};
    NameReads target;
    std::set<std::string> code_only;
    std::set<std::string> presence_free;
    for (const ConfigMacro& m : config_macros())
    {
        const bool from_measurement {m.group == ConfigGroup::compiler_headers ||
                                     m.group == ConfigGroup::feature_tests || m.group == ConfigGroup::optimization};
        if (!(cplusplus ? m.in_cpp : m.in_c) || m.where == ConfigWhere::in_conditions || from_measurement != measured)
        {
            continue;
        }
        target.names.insert(m.name);
        if (m.where == ConfigWhere::in_code)
        {
            code_only.insert(m.name);
        }
        if (m.where == ConfigWhere::beyond_presence)
        {
            presence_free.insert(m.name);
        }
    }
    target.clause = [](const std::string& n)
    {
        return config_what_clause(n);
    };
    // (what follows is the measured groups' alone)
    if (!measured)
    {
        return target;
    }
    target.alias = is_platform_alias_macro;
    target.presence_free = [presence_free](const std::string& n)
    {
        return presence_free.count(n) != 0U;
    };
    // Record 0011 (6): the measured groups are many, and `T##_##name` can spell `__size_t` once `size_t` is in reach.  What a
    // paste formed is seen: a macro here leaves an invocation record, any other name stays a token of the readings, and a condition
    // that reaches a paste of the program's is refused already
    target.judged_formed = [](const std::string& n)
    {
        const ConfigMacro* m {find_config_macro(n)};
        return m != nullptr && (m->group == ConfigGroup::compiler_headers || m->group == ConfigGroup::feature_tests ||
                                m->group == ConfigGroup::optimization);
    };
    target.formed_later = [](const std::string& name, const std::string& what)
    {
        verify_config().out.formed_names.emplace(name, what);
    };
    // the lines of each file that are a condition's, in every reading of the text, and those of the macros that only conditions
    // see
    const auto lines {std::make_shared<std::map<std::string, std::set<unsigned long>>>()};
    const auto only {std::make_shared<std::optional<std::set<std::string>>>()};
    target.excused = [code_only, cplusplus, lines, only](const std::string& name, const DiagPos& at)
    {
        if (!at.known || code_only.count(name) == 0U)
        {
            return false;
        }
        auto it {lines->find(at.full_name)};
        if (it == lines->end())
        {
            if (!*only)
            {
                *only = condition_only_macros(own_texts(), cplusplus);
            }
            it = lines->emplace(at.full_name, condition_lines(at.full_name, cplusplus, **only)).first;
        }
        return it->second.count(at.line) != 0U;
    };
    return target;
}

std::vector<ConfigRead> config_macro_text_reads(const NameReads& target)
{
    return scan_name_reads(target);
}

std::vector<ConfigRead> config_macro_condition_reads()
{
    std::vector<ConfigRead> reads;
    const bool cplusplus {il_header.source_language != sl_C};
    std::set<std::string> tested;
    for (const ConfigMacro& m : config_macros())
    {
        if (m.where == ConfigWhere::in_conditions && (cplusplus ? m.in_cpp : m.in_c))
        {
            tested.insert(m.name);
        }
    }
    const std::vector<OwnDirective> directives {own_directives(own_texts(), cplusplus)};
    // The macros that a condition reaches: its words, and the replacement lists of the program's and the command line's macros
    std::multimap<std::string, std::set<std::string>> lists;
    // (what a condition follows into a list: the names that the preprocessor would expand there)
    auto followed = [](const OwnDirective& d)
    {
        std::set<std::string> words {d.words};
        for (const std::string& name : d.unexpanded)
        {
            words.erase(name);
        }
        return words;
    };
    for (const OwnDirective& d : directives)
    {
        if (!d.defines.empty())
        {
            lists.emplace(d.defines, followed(d));
        }
    }
    std::vector<std::pair<a_macro_ptr, std::set<std::string>>> command_line;
    for (a_macro_ptr m {il_header.macros}; m != nullptr; m = m->next)
    {
        if (m->is_command_line_definition && !m->is_undef && m->text != nullptr)
        {
            command_line.emplace_back(m, list_words(m));
            lists.emplace(macro_name(m), command_line.back().second);
        }
    }
    std::set<std::string> reached;
    std::vector<std::string> open;
    for (const OwnDirective& d : directives)
    {
        if (condition_directive(d.name))
        {
            const std::set<std::string> words {followed(d)};
            open.insert(open.end(), words.begin(), words.end());
        }
    }
    while (!open.empty())
    {
        const std::string name {std::move(open.back())};
        open.pop_back();
        if (!reached.insert(name).second)
        {
            continue;
        }
        const auto range {lists.equal_range(name)};
        for (auto it {range.first}; it != range.second; ++it)
        {
            open.insert(open.end(), it->second.begin(), it->second.end());
        }
    }
    std::set<std::tuple<std::string, unsigned long, std::string>> found;
    for (const OwnDirective& d : directives)
    {
        const bool condition {condition_directive(d.name)};
        const bool define {d.name == "define"};
        if (!condition && !define)
        {
            continue;
        }
        // a `#define` tests a name where it holds a `defined`, or where a condition reaches its macro
        const bool tests {condition || d.words.count("defined") != 0U || reached.count(d.defines) != 0U};
        for (const std::string& w : d.words)
        {
            if (!tests || tested.count(w) == 0U || !found.insert({d.file->full_name, d.line, w}).second)
            {
                continue;
            }
            const std::string how {condition
                                       ? "\" is tested here, and "
                                       : "\" is in the replacement list here, through which a condition can test it, "
                                         "and "};
            reads.push_back({config_pos(d.file, d.line, d.col), ConfigRoute::direct,
                             "the macro \"" + w + how + config_what_clause(w), w});
        }
    }
    // the command line's (`-DHAS=defined(toupper)`): no position
    for (const auto& [m, words] : command_line)
    {
        const bool tests {words.count("defined") != 0U || reached.count(macro_name(m)) != 0U};
        for (const std::string& w : words)
        {
            if (tests && tested.count(w) != 0U)
            {
                reads.push_back({DiagPos(), ConfigRoute::command_line,
                                 "the macro \"" + macro_name(m) +
                                     "\", defined on the command line, holds the macro \"" + w +
                                     "\" in its replacement list, through which a condition can test it, and " +
                                     config_what_clause(w),
                                 w});
            }
        }
    }
    return reads;
}

namespace {

// Whether one of the files from `f` on, or one that they include, ends in `/` and `header`
bool includes_file(a_source_file_ptr f, std::string_view header, int depth)
{
    for (; f != nullptr && depth < kIncludeDepthCap; f = f->next)
    {
        const std::string_view name {f->full_name != nullptr ? f->full_name : ""};
        if (name.size() > header.size() && name.substr(name.size() - header.size()) == header &&
            name[name.size() - header.size() - 1U] == '/')
        {
            return true;
        }
        if (includes_file(f->first_child_file, header, depth + 1))
        {
            return true;
        }
    }
    return false;
}

} // namespace

std::vector<ConfigRead> config_macro_program_reads(const IlEntities& entities)
{
    std::vector<ConfigRead> reads;
    const bool cplusplus {il_header.source_language != sl_C};
    // Record 0011 (6): a name with another text in gcc that a system header of the unit defines, written by the program: the
    // headers of gcc and of clang write other macros with other names
    std::set<std::string> system_defined;
    std::vector<a_macro_ptr> written;
    for (a_macro_ptr m {il_header.macros}; m != nullptr; m = m->next)
    {
        if (m->is_predefined || m->is_command_line_definition || !headers_use_spelling(macro_name(m)))
        {
            continue;
        }
        const a_source_file_ptr f {directive_file(m)};
        if (f != nullptr && own_source_file(f))
        {
            written.push_back(m);
        }
        else if (!m->is_undef && f != nullptr)
        {
            system_defined.insert(macro_name(m));
        }
    }
    for (a_macro_ptr m : written)
    {
        const std::string name {macro_name(m)};
        if (system_defined.count(name) != 0U)
        {
            reads.push_back(
                {diag_position(m->source_corresp.decl_position), ConfigRoute::direct,
                 "the program " + std::string(m->is_undef ? "undefines" : "defines") + " \"" + name +
                     "\", which a system header of this file defines and other macros of the headers are written with: the "
                     "headers of gcc and of clang write them by different names (`UINT_MAX` is written with `INT_MAX` by gcc and with `__INT_MAX__` by clang), so "
                     "cerastes would verify another program than the one that is built (decision 0011 item 4, question 2154). "
                     "Give your own macro another name",
                 name});
        }
    }
    // Record 0011 (6): a public name of `-O`'s followed by `(` where the program has an entity of its own of that name
    std::set<std::string> called {own_entities_named(entities, optimized_public_names(cplusplus))};
    // (only where a header was read that defines the name as a macro under `-O`: the macro is what replaces the program's entity)
    for (auto it {called.begin()}; it != called.end();)
    {
        const std::string_view header {optimized_macro_header(*it)};
        it = header.empty() || includes_file(il_header.primary_source_file, header, 0) ? std::next(it)
                                                                                       : called.erase(it);
    }
    verify_config().out.optimized_own = called;
    if (called.empty())
    {
        return reads;
    }
    for (const OwnText& t : own_texts())
    {
        const std::optional<PpTextTokens> read {pp_text_tokens(t.text, cplusplus)};
        if (!read)
        {
            report_pp_scan_incomplete(
                "\"" + std::string(t.file->full_name) + "\": the text cannot be split into tokens", t.file);
            continue;
        }
        const std::vector<PpTextToken>& tokens {read->tokens};
        for (size_t k {0U}; k < tokens.size(); ++k)
        {
            // (the name that a `#define` or `#undef` writes is no call)
            if (called.count(tokens[k].text) == 0U ||
                (tokens[k].directive != 0U && read->directives[tokens[k].directive - 1U].defines == tokens[k].text))
            {
                continue;
            }
            // the next token of the directive's line, or, in code, the next that is in none
            size_t j {k + 1U};
            while (tokens[k].directive == 0U && j < tokens.size() && tokens[j].directive != 0U)
            {
                ++j;
            }
            if (j >= tokens.size() || tokens[j].directive != tokens[k].directive || tokens[j].text != "(")
            {
                continue;
            }
            const size_t offset {tokens[k].offset};
            const size_t newline {t.text.rfind('\n', offset)};
            unsigned long col {1U};
            for (size_t c {newline == std::string::npos ? 0U : newline + 1U}; c < offset; ++c)
            {
                col += (static_cast<unsigned char>(t.text[c]) & 0xC0U) != 0x80U ? 1U : 0U;
            }
            const unsigned long line {1U + static_cast<unsigned long>(std::count(
                                               t.text.begin(), t.text.begin() + static_cast<long>(offset), '\n'))};
            reads.push_back({config_pos(t.file, line, col), ConfigRoute::direct, optimized_call_what(tokens[k].text),
                             tokens[k].text});
        }
    }
    return reads;
}

bool report_command_line_ambiguities()
{
    for (const std::string& what : g_command_line_ambiguities)
    {
        report_at(Diag::ambiguous_source_text, DiagPos(), {what});
    }
    return !g_command_line_ambiguities.empty();
}

std::optional<GnuCommaForm> gnu_comma_form(a_macro_ptr m)
{
    if (m->text == nullptr)
    {
        return std::nullopt;
    }
    const std::string text {m->text};
    std::set<std::string> params;
    std::string variadic;
    const size_t from {pp_macro_parameters(text, m->object_like != 0, params, variadic)};
    std::vector<PpIdentifier> ids;
    PpHazards hazards;
    std::string why;
    // a list that cannot be read is refused by `report_unreadable_macros`
    pp_identifiers("( " + text.substr(from), il_header.source_language != sl_C, ids, why, nullptr, nullptr, variadic,
                   &hazards, &params);
    if (hazards.comma_pastes.empty())
    {
        return std::nullopt;
    }
    // the named parameters: the commas of the parameter list
    const size_t open {text.find('(')};
    const size_t close {open == std::string::npos ? std::string::npos : text.find(')', open)};
    GnuCommaForm form;
    form.parameter = hazards.comma_pastes.front().name;
    if (close != std::string::npos)
    {
        form.named = static_cast<unsigned>(std::count(text.begin() + static_cast<std::ptrdiff_t>(open),
                                                      text.begin() + static_cast<std::ptrdiff_t>(close), ','));
    }
    return form;
}

namespace {

using PpMacros = std::map<std::string, std::vector<const PpMacro*>>; // a macro's name -> its definitions

// A macro that neither a verified file nor the command line defines: a system file's or the front end's own
bool system_macro(const PpMacro& d)
{
    return !d.own && !d.command_line;
}

// Whether `name` is a macro, and every definition of it and of every macro it reaches is a system one that pastes no two of its
// parameters to each other
bool system_reach(const PpMacros& macros, const std::string& name)
{
    if (macros.count(name) == 0U)
    {
        return false;
    }
    for (const std::string& reached : pp_reached_macros(macros, {name}))
    {
        for (const PpMacro* d : macros.at(reached))
        {
            if (!system_macro(*d) || d->joins_parameters)
            {
                return false;
            }
        }
    }
    return true;
}

// (f): whether `name`, used with the one number `number`, is a known constant macro: every definition of it is a system one that
// only pastes an integer suffix onto its one parameter (`v ## UL`), and the constant that this forms passes (d)'s test
bool known_constant_macro(const PpMacros& macros, const std::string& name, const std::string& number)
{
    const auto it {macros.find(name)};
    return it != macros.end() && std::all_of(it->second.begin(), it->second.end(),
                                             [&](const PpMacro* d)
                                             {
                                                 std::string suffix;
                                                 return system_macro(*d) && !d->object_like &&
                                                        pp_suffix_paste(d->definition, d->list, suffix) &&
                                                        pp_constant_passes(number, suffix);
                                             });
}

// (f): whether every paste that `name` reaches is a checked `n ## S`, so that no paste forms a name or a number that (d) has
// not passed, and what `name` reaches by the names written is all that it reaches: every reached list with a paste is that of a
// constant macro (`p ## S`), and every place where a reached list writes the name of such a macro is a use `M(n)` of a known
// constant macro for `n` (a use that another macro passes on, `W(M(n))`, is not one)
bool checked_pastes_only(const PpMacros& macros, const std::string& name)
{
    const std::set<std::string> reached {pp_reached_macros(macros, {name})};
    std::set<std::string> pasting;
    for (const std::string& macro : reached)
    {
        for (const PpMacro* d : macros.at(macro))
        {
            if (!d->paste)
            {
                continue;
            }
            std::string suffix;
            if (d->object_like || !pp_suffix_paste(d->definition, d->list, suffix))
            {
                return false;
            }
            pasting.insert(macro);
        }
    }
    for (const std::string& macro : reached)
    {
        for (const PpMacro* d : macros.at(macro))
        {
            for (const std::string& callee : pasting)
            {
                const auto written {std::count(d->raw_body.begin(), d->raw_body.end(), callee)};
                const auto checked {std::count_if(d->number_uses.begin(), d->number_uses.end(),
                                                  [&](const PpNumberUse& use)
                                                  {
                                                      return use.name == callee &&
                                                             known_constant_macro(macros, callee, use.number);
                                                  })};
                if (written != checked)
                {
                    return false;
                }
            }
        }
    }
    return true;
}

// (f), the first accepted form: an object-like system macro in parentheses (`SIZE_MAX`, `UINT64_MAX`);
// one whose whole list is one use of a known constant macro with one number (Apple's `UINTMAX_MAX`,
// `UINTMAX_C(18446744073709551615)`), which leaves one integer constant on the line: nothing after it can become an argument and
// no name is formed; or one whose whole list is the name of an object-like macro that this form accepts (Apple's `PTRDIFF_MAX`,
// `INTMAX_MAX`).  In each of the three, what it reaches pastes only a checked number (`checked_pastes_only`).  `passed` holds the
// names of the chain that led here: a chain that comes back to one is not accepted.
bool system_constant(const PpMacros& macros, const std::string& name, std::set<std::string> passed = {})
{
    return system_reach(macros, name) && checked_pastes_only(macros, name) && passed.insert(name).second &&
           std::all_of(
               macros.at(name).begin(), macros.at(name).end(),
               [&](const PpMacro* d)
               {
                   std::string callee;
                   std::string number;
                   return d->object_like &&
                          (pp_parenthesized(d->list) ||
                           (pp_number_call(d->list, callee, number) && known_constant_macro(macros, callee, number)) ||
                           (pp_one_identifier(d->list) && system_constant(macros, d->list, passed)));
               });
}

// (f), the second: the form `NAME(number)` of a condition's line, `NAME` a known constant macro for that number (`UINT64_C`,
// `c ## UL`) that reaches no other macro that pastes, so that the one paste forms a number that (d) has passed
bool system_constant_maker(const PpMacros& macros, const std::string& name, const std::string& number)
{
    if (!system_reach(macros, name) || !known_constant_macro(macros, name, number))
    {
        return false;
    }
    for (const std::string& reached : pp_reached_macros(macros, {name}))
    {
        for (const PpMacro* d : macros.at(reached))
        {
            if (d->text_paste || (d->paste && reached != name))
            {
                return false;
            }
        }
    }
    return true;
}

// (f): the name of a pasting macro that a line reaches by another route than the two accepted forms, or empty.  The forms are
// `system_constant` (a system constant in parentheses, one use of a known constant macro, or the name of another such
// constant) and `system_constant_maker` (a constant macro with one number).  `bare` and `numbered` are the names on the line
// as `PpCondition` has them.
std::string refused_paste(const PpMacros& macros, const std::vector<std::string>& bare,
                          const std::vector<PpNumbered>& numbered)
{
    std::vector<std::string> roots;
    for (const std::string& name : bare)
    {
        if (!system_constant(macros, name))
        {
            roots.push_back(name);
        }
    }
    for (const PpNumbered& use : numbered)
    {
        if (!system_constant(macros, use.name) && !system_constant_maker(macros, use.name, use.number))
        {
            roots.push_back(use.name);
        }
    }
    for (const std::string& name : pp_reached_macros(macros, roots))
    {
        for (const PpMacro* d : macros.at(name))
        {
            if (d->paste)
            {
                return name;
            }
        }
    }
    return std::string();
}

// Audit F2's B2: whether every paste that a system file's own line reaches, by the names written on it and the lists they
// reach, is a checked `n ## S`: a known constant macro's, each occurrence of its name, on the line too, a use with a number
// that passes.  The names may be a macro's of the program (`#define P SIZE_MAX`).
bool line_pastes_checked(const PpMacros& macros, const std::vector<std::string>& bare,
                         const std::vector<PpNumbered>& numbered)
{
    const auto pastes = [&](const std::string& name)
    {
        const auto it {macros.find(name)};
        return it != macros.end() && std::any_of(it->second.begin(), it->second.end(),
                                                 [](const PpMacro* d)
                                                 {
                                                     return d->paste;
                                                 });
    };
    return std::all_of(bare.begin(), bare.end(),
                       [&](const std::string& name)
                       {
                           return !pastes(name) && checked_pastes_only(macros, name);
                       }) &&
           std::all_of(numbered.begin(), numbered.end(),
                       [&](const PpNumbered& use)
                       {
                           return (!pastes(use.name) || known_constant_macro(macros, use.name, use.number)) &&
                                  checked_pastes_only(macros, use.name);
                       });
}

std::string paste_cause(const std::string& name)
{
    return "the pasting macro \"" + name +
           "\" (the front end, GCC and Clang can evaluate what a paste forms in a condition differently; only a system header's "
           "constant, as `SIZE_MAX`, or its constant macro with one number, as `UINT64_C(5)`, is accepted): write the condition "
           "without it";
}

// Whether a macro that `name` reaches holds a `defined`, `defined` itself counted
bool reaches_defined(const PpMacros& macros, const std::string& name)
{
    if (name == "defined")
    {
        return true;
    }
    for (const std::string& reached : pp_reached_macros(macros, {name}))
    {
        for (const PpMacro* d : macros.at(reached))
        {
            if (d->defined.defined)
            {
                return true;
            }
        }
    }
    return false;
}

// (h): whether a condition reads a `defined` that the front end, GCC and Clang may not all read alike.  `line` is the line's own,
// `roots` the names on it that can be expanded.
bool refused_defined(const PpMacros& macros, const PpDefined& line, const std::vector<std::string>& roots)
{
    bool defined {line.defined};
    bool balanced {line.balanced};
    bool refused {line.refused};
    std::vector<std::string> arguments {line.in_argument};
    for (const std::string& name : pp_reached_macros(macros, roots))
    {
        for (const PpMacro* d : macros.at(name))
        {
            defined = defined || d->defined.defined;
            balanced = balanced && d->defined.balanced;
            refused = refused || d->defined.refused;
            arguments.insert(arguments.end(), d->defined.in_argument.begin(), d->defined.in_argument.end());
        }
    }
    // a list that does not close its parentheses can open a call around a `defined` of another list
    return refused || (defined && !balanced) ||
           std::any_of(arguments.begin(), arguments.end(),
                       [&](const std::string& argument)
                       {
                           return reaches_defined(macros, argument);
                       });
}

const char* const kDefinedCause {
    "a `defined` where the front end, GCC and Clang may not all read it alike (in the parentheses of what can be a macro call, "
    "directly or through a macro that holds it: GCC and Clang expand the argument before `defined` is read, the front end does "
    "not): write `defined(NAME)` outside every macro call"};

// (g): whether `name` is an object-like macro whose every definition is exactly one plain string literal, or one such macro
bool header_string_macro(const PpMacros& macros, const std::string& name, std::set<std::string>& seen)
{
    const auto it {macros.find(name)};
    if (it == macros.end() || !seen.insert(name).second)
    {
        return false;
    }
    for (const PpMacro* d : it->second)
    {
        if (!d->object_like || d->predefined)
        {
            return false;
        }
        if (!pp_plain_string(d->list))
        {
            std::set<std::string> through {seen};
            if (!pp_one_identifier(d->list) || !header_string_macro(macros, d->list, through))
            {
                return false;
            }
        }
    }
    return true;
}

// A system file of the include tree, with the `#include` line of a verified file through which it first comes in (no position
// where there is none: a preinclude)
struct SystemFile
{
    a_source_file_ptr file {nullptr};
    DiagPos at;
};

// The `#include` that reached `top`, the line before its first line, where that line lies in `anchor` (as system_read.cpp places
// it); no position otherwise
DiagPos include_position(a_source_file_ptr anchor, a_source_file_ptr top)
{
    if (anchor == nullptr || top->first_seq_number <= 1U)
    {
        return DiagPos();
    }
    a_source_file_ptr f {nullptr};
    a_line_number line {0U};
    a_boolean at_end {FALSE};
    conv_seq_to_physical_file_and_line(top->first_seq_number - 1U, &f, &line, &at_end);
    return f == anchor ? config_pos(anchor, line, 0U) : DiagPos();
}

// The files of the list `f` and below that are not verified ones, each once: `anchor` is the nearest verified file above, `at`
// the `#include` in it that led here.  `collect_own_files` has reported a tree deeper than the cap.
void collect_system_files(a_source_file_ptr f, int depth, a_source_file_ptr anchor, const DiagPos& at,
                          std::set<std::string>& seen, std::vector<SystemFile>& out)
{
    for (; f != nullptr && depth < kIncludeDepthCap; f = f->next)
    {
        const bool own {own_source_file(f)};
        // a record with no `full_name` (`#line`) is no file of its own: its text is its parent's
        DiagPos here {at};
        if (!own && f->full_name != nullptr)
        {
            if (!here.known)
            {
                here = include_position(anchor, f);
            }
            if (seen.insert(f->full_name).second)
            {
                out.push_back({f, here});
            }
        }
        collect_system_files(f->first_child_file, depth + 1, own ? f : anchor, own ? DiagPos() : here, seen, out);
    }
}

std::vector<SystemFile> system_files()
{
    std::vector<SystemFile> out;
    std::set<std::string> seen;
    a_source_file_ptr primary {il_header.primary_source_file};
    if (primary != nullptr)
    {
        const bool own {own_source_file(primary)};
        if (!own && primary->full_name != nullptr && seen.insert(primary->full_name).second)
        {
            out.push_back({primary, DiagPos()});
        }
        collect_system_files(primary->first_child_file, 0, own ? primary : nullptr, DiagPos(), seen, out);
    }
    return out;
}

} // namespace

DiagPos include_reaching_system_file(a_seq_number seq)
{
    const a_source_file_ptr f {physical_file(seq)};
    if (f == nullptr || f->full_name == nullptr)
    {
        return DiagPos();
    }
    for (const SystemFile& header : system_files())
    {
        if (std::strcmp(header.file->full_name, f->full_name) == 0)
        {
            return header.at;
        }
    }
    return DiagPos();
}

bool report_evaluated_otherwise()
{
    const size_t before {reported_count()};
    std::set<std::pair<std::string, unsigned long>> lines; // one cause for each line of a file
    const auto report_once = [&](const DiagPos& at, const std::string& cause)
    {
        if (!at.known || lines.insert({at.full_name, at.line}).second)
        {
            report_at(Diag::ambiguous_source_text, at, {cause});
        }
    };
    for (const auto& [at, cause] : g_evaluated_places)
    {
        report_once(at, cause);
    }
    const std::vector<PpMacro> defs {pp_macro_definitions(il_header.source_language != sl_C)};
    PpMacros macros;
    for (const PpMacro& d : defs)
    {
        macros[d.name].push_back(&d);
        if (system_macro(d))
        {
            continue;
        }
        const DiagPos at {d.command_line ? DiagPos() : macro_definition_position(d.il)};
        const std::string holds {"the replacement list of the macro \"" + d.name + "\"" +
                                 (d.command_line ? ", defined on the command line," : "") + " holds "};
        // `__LINE__` in a macro of the command line, used or not (one of a verified file is read by the file's scan)
        if (d.command_line && std::find(d.body.begin(), d.body.end(), "__LINE__") != d.body.end())
        {
            report_once(at, holds + kLineMacroCause);
        }
        // (c) and (d): in every macro of a verified file or the command line, used or not (a paste can form its name, and a
        // system header's condition can read it); a condition that reaches it is not reported again
        if (!d.constant.empty())
        {
            report_once(at, holds + constant_cause(d.constant));
        }
    }
    // Whether every list of `reached` closes its parentheses: a list that does not can open a call around a use `M(n)` of another
    // list
    const auto balanced_lists = [&](const std::set<std::string>& reached)
    {
        return std::all_of(reached.begin(), reached.end(),
                           [&](const std::string& name)
                           {
                               return std::all_of(macros.at(name).begin(), macros.at(name).end(),
                                                  [](const PpMacro* d)
                                                  {
                                                      return d->defined.balanced;
                                                  });
                           });
    };
    // (c) and (d) of a system list that a condition reaches, reported at `at` after `holds`; `grouped`: `balanced_lists` of what
    // the condition reaches
    const auto system_constants = [&](const DiagPos& at, const std::string& holds, const PpMacro& d, const bool grouped)
    {
        if (system_macro(d) && !d.constant.empty())
        {
            report_once(at, holds + constant_cause(d.constant));
        }
        // a number of a system list that is not the argument of a known constant macro for it
        for (const auto& [number, callee] : d.system_numbers)
        {
            if (!grouped || !known_constant_macro(macros, callee, number))
            {
                report_once(at, holds + constant_cause(number));
            }
        }
    };
    // What a condition reaches beside the constants of the program's own macros, reported at `at`.  A macro with the GNU comma
    // form is refused there whatever its uses: on an `#if` line of a verified file the per-use rule below reads them too, but not
    // those of a system file's condition.
    const auto reached_causes = [&](const DiagPos& at, const std::vector<std::string>& roots)
    {
        const auto reached {pp_reached_macros(macros, roots)};
        const bool grouped {balanced_lists(reached)};
        for (const std::string& name : reached)
        {
            for (const PpMacro* d : macros.at(name))
            {
                const std::string holds {"the replacement list of the macro \"" + name +
                                         "\", which a condition reaches, holds "};
                system_constants(at, holds, *d, grouped);
                if (const std::string predicate {predicate_name(d->body)}; !predicate.empty())
                {
                    report_once(at, holds + predicate_cause(predicate));
                }
                if (!d->comma_paste.empty())
                {
                    report_once(at, "a condition that reaches " + comma_form_cause(name, d->comma_paste));
                }
            }
        }
    };
    // (j): a string literal in a list of the program that a condition reaches, or a raw one in a system list.  The roots are the
    // names that are expanded, so that `defined(NAME)` of a macro that is a string is not refused.
    const auto reached_strings = [&](const DiagPos& at, const std::vector<std::string>& roots)
    {
        for (const std::string& name : pp_reached_macros(macros, roots))
        {
            for (const PpMacro* d : macros.at(name))
            {
                if (pp_refused_condition_strings(d->strings, system_macro(*d)))
                {
                    report_once(at, "the replacement list of the macro \"" + name +
                                        "\", which a condition reaches, holds " + kConditionStringCause);
                }
            }
        }
    };
    for (const LineSite& site : g_condition_sites)
    {
        reached_causes(site.at, site.line.names);
        std::vector<std::string> expanded {site.line.bare};
        for (const PpNumbered& use : site.line.numbered)
        {
            expanded.push_back(use.name);
        }
        reached_strings(site.at, expanded);
        if (refused_defined(macros, site.line.defined, expanded))
        {
            report_once(site.at, std::string("a condition that reads ") + kDefinedCause);
        }
        if (const std::string pasting {refused_paste(macros, site.line.bare, site.line.numbered)}; !pasting.empty())
        {
            report_once(site.at, "a condition that reaches " + paste_cause(pasting));
        }
    }
    // A macro of the program that a system file's own condition expands is read in a condition: its replacement list is read as
    // a line of a verified file is, and refused at its `#define`
    for (a_macro_ptr m : program_macros_in_protected_conditions())
    {
        const std::string name {macro_name(m)};
        const DiagPos at {m->is_command_line_definition != 0 ? DiagPos() : macro_definition_position(m)};
        reached_causes(at, {name});
        reached_strings(at, {name});
        // the system file's own line is not read, so whether the macro stands in an argument there is not known: no `defined`
        if (reaches_defined(macros, name))
        {
            report_once(
                at, "a condition of a system header expands the macro \"" + name +
                        "\", which reaches a `defined` (the front end, GCC and Clang may not all read it alike where "
                        "the macro stands in another's argument): write the macro without it");
        }
        const auto definitions {macros.find(name)};
        if (definitions == macros.end())
        {
            continue;
        }
        for (const PpMacro* d : definitions->second)
        {
            const std::string pasting {d->paste ? name : refused_paste(macros, d->raw_body, {})};
            if (!pasting.empty())
            {
                report_once(at, "a condition of a system header expands the macro \"" + name + "\", which reaches " +
                                    paste_cause(pasting));
            }
        }
    }
    // (g): a computed include is one macro that is one string
    for (const LineSite& site : g_include_sites)
    {
        std::set<std::string> seen;
        if (!site.line.one_name || site.line.names.size() != 1U ||
            !header_string_macro(macros, site.line.names.front(), seen))
        {
            report_once(
                site.at,
                "a computed `#include` whose operand is not one object-like macro that is exactly one plain string "
                "literal (the front end, GCC and Clang build a header name from other tokens each in its own way): write "
                "the name as `\"...\"` or `<...>` on the line, or `#define` the macro as `\"...\"`");
        }
    }
    report_gnu_comma_uses(
        [&](const DiagPos& at, const std::string& macro, const std::string& parameter)
        {
            report_once(at, comma_form_cause(macro, parameter));
        });
    // (i) in the system files, used or not (question 1715): the lookups miss a macro of such a name whatever file defines it.
    // (c) and (d) on the `#if` and `#elif` lines of the system files, and in what these lines reach (question 1714): a system
    // header's own condition chooses the `#define`s that the program reads.  Every line is read, a skipped group's included, as in
    // a verified file.  One cause for each file, at the `#include` of the verified file through which it comes in.  Reading a
    // file is not free, so a file is read only where its bytes may hold such a constant or name a macro that reaches one.
    std::set<std::string, std::less<>> constant_names;
    for (const PpMacro& d : defs)
    {
        if (system_macro(d) && (!d.constant.empty() || !d.system_numbers.empty()))
        {
            constant_names.insert(d.name);
        }
    }
    for (bool grown {true}; grown;)
    {
        grown = false;
        for (const PpMacro& d : defs)
        {
            if (constant_names.count(d.name) == 0U && std::any_of(d.raw_body.begin(), d.raw_body.end(),
                                                                  [&](const std::string& name)
                                                                  {
                                                                      return constant_names.count(name) != 0U;
                                                                  }))
            {
                constant_names.insert(d.name);
                grown = true;
            }
        }
    }
    for (const SystemFile& header : system_files())
    {
        std::ifstream in(header.file->full_name, std::ios::binary);
        if (!in)
        {
            report_at(Diag::preprocessor_scan_incomplete, header.at,
                      {std::string("cannot read \"") + header.file->full_name + "\""});
            continue;
        }
        const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        // a null character anywhere: GCC joins two lines over `\<NUL>` and the front end and Clang do not (Audit F3's S1)
        if (const size_t nul {text.find('\0')}; nul != std::string::npos)
        {
            const auto line {1 + std::count(text.begin(), text.begin() + static_cast<std::ptrdiff_t>(nul), '\n')};
            report_once(header.at,
                        std::string("the system header \"") + header.file->full_name +
                            "\", which holds a null character (first on line " + std::to_string(line) +
                            "; GCC joins two lines over one after a backslash and the front end and Clang do not)");
            continue;
        }
        if (!pp_may_hold_constant(text, constant_names))
        {
            continue;
        }
        std::vector<PpIdentifier> ids;
        PpHazards hazards;
        std::string why;
        if (!pp_identifiers(text, il_header.source_language != sl_C, ids, why, nullptr, nullptr, std::string(),
                            &hazards))
        {
            report_at(Diag::preprocessor_scan_incomplete, header.at,
                      {"\"" + std::string(header.file->full_name) + "\": " + why});
            continue;
        }
        // the raw reading beside the reader (Audit F2's B1): a system file may hold what the reader does not read exactly
        PpRawLines raw {pp_raw_lines(text)};
        const std::vector<PpIdentifier>& non_ascii {hazards.non_ascii_names.empty() ? raw.non_ascii_names
                                                                                    : hazards.non_ascii_names};
        if (!non_ascii.empty())
        {
            const PpIdentifier& v {non_ascii.front()};
            report_once(header.at, "the definition of the macro `" + v.name + "` on line " + std::to_string(v.line) +
                                       " of the system header \"" + header.file->full_name + "\" holds " +
                                       kNonAsciiNameCause);
            continue;
        }
        const size_t found {reported_count()};
        // the reader's lines first, so that what it finds is reported as before
        std::vector<PpCondition> conditions {std::move(hazards.conditions)};
        conditions.insert(conditions.end(), raw.conditions.begin(), raw.conditions.end());
        for (const PpCondition& c : conditions)
        {
            const std::string line {"line " + std::to_string(c.line) + " of the system header \"" +
                                    header.file->full_name + "\""};
            if (!c.constants.empty())
            {
                report_once(header.at, "the condition on " + line + " holds " + constant_cause(c.constants.front()));
            }
            const auto reached {pp_reached_macros(macros, c.names)};
            // no paste of this line is refused: a number of a list is exempt only where every paste it reaches is a checked
            // `n ## S`, else a paste could take the use apart (Audit F2's B2)
            const bool grouped {balanced_lists(reached) && line_pastes_checked(macros, c.bare, c.numbered)};
            for (const std::string& name : reached)
            {
                for (const PpMacro* d : macros.at(name))
                {
                    system_constants(header.at,
                                     "the replacement list of the macro \"" + name + "\", which the condition on " +
                                         line + " reaches, holds ",
                                     *d, grouped);
                }
            }
            if (reported_count() != found)
            {
                break;
            }
        }
        // where such a condition ends cannot be read with certainty (Audit F3's F3-2)
        if (il_header.source_language != sl_C && reported_count() == found && !raw.raw_strings.empty())
        {
            report_once(header.at,
                        "the condition on line " + std::to_string(raw.raw_strings.front()) +
                            " of the system header \"" + header.file->full_name +
                            "\", which holds a raw string's prefix before a quote: such a condition cannot be read "
                            "with certainty");
        }
    }
    return reported_count() != before;
}

// Step 2 of the sweep (called from the encoder at its end): the spec-only variables and marked statements that stand where the reader reads them and that it did not read.
void sweep_unread_ghost_code(const std::set<a_variable_ptr>& read_variables,
                             const std::set<a_statement_ptr>& read_statements,
                             const std::set<a_routine_ptr>& read_routines, bool encoded)
{
    for (a_routine_ptr r : g_c.routines)
    {
        // a lemma whose record step 1 accepted: the encoder met it (read it, or refused it with a report of its own)
        if (routine_is_spec_only(r) && lemma_shape_refusals(r).empty() && read_routines.count(r) == 0U)
        {
            report(Diag::ghost, ghost_position(r->source_corresp.decl_position, r->source_corresp.attributes),
                   {encoded ? kGhostUnreadText : kGhostNoVerifyText});
        }
    }
    for (a_variable_ptr v : g_c.ghost_variables)
    {
        a_routine_ptr home {nullptr};
        if (ghost_fate_of_variable(v, &home) == GhostFate::placed && read_variables.count(v) == 0U)
        {
            report(Diag::ghost, ghost_position(v->source_corresp.decl_position, v->source_corresp.attributes),
                   {encoded ? kGhostUnreadText : kGhostNoVerifyText});
        }
    }
    for (a_statement_ptr s : g_c.ghost_statements)
    {
        a_routine_ptr home {nullptr};
        if (ghost_fate_of_statement(s, &home) == GhostFate::placed && read_statements.count(s) == 0U)
        {
            report(Diag::ghost, ghost_position(s->position, s->attributes),
                   {encoded ? kGhostUnreadText : kGhostNoVerifyText});
        }
    }
}

bool is_annotation_lambda(a_type_ptr closure)
{
    a_scope_ptr sp {closure->variant.class_struct_union.extra_info->assoc_scope};
    for (a_routine_ptr r {sp != nullptr ? sp->routines : nullptr}; r != nullptr; r = r->next)
    {
        if (g_annotation_lambda_routines.count(r) != 0U)
        {
            return true;
        }
    }
    return false;
}

bool is_annotation_routine(a_routine_ptr r)
{
    return g_annotation_lambda_routines.count(r) != 0U;
}

bool stands_in_specification(an_expr_node_ptr e, bool in_copy)
{
    return (in_copy ? g_exempt_nodes : g_specification_nodes).count(e) != 0U;
}

bool report_type_transform_builtins()
{
    if (reported_count() != 0U)
    {
        return false;
    }
    for (const TypeTransformUse& u : g_type_transform_uses)
    {
        const std::string instead {u.builtin->trait != nullptr
                                       ? std::string("write ") + u.builtin->trait + " from <type_traits> instead"
                                       : std::string("<type_traits> has no trait for it")};
        report_at(Diag::unsupported_expression, u.at,
                  {"the type-transforming builtin \"" + std::string(u.builtin->name) + "\" (" + instead +
                   "; support for the builtins is planned for M5.0)"});
    }
    return reported_count() != 0U;
}

bool is_build_check_name(std::string_view name)
{
    return name == "CERASTES_BUILT_WITH_LIBSTDCXX" || name == "CERASTES_BUILT_WITH_LIBCXX";
}

bool is_build_check_macro(a_macro_ptr m)
{
    return !m->is_undef && !m->is_predefined && !m->is_command_line_definition && is_build_check_name(macro_name(m)) &&
           physical_path(m->source_corresp.decl_position) == real_cerastes_header();
}

std::set<std::string> build_check_names(const std::vector<a_macro_ptr>& checks)
{
    const bool cplusplus {il_header.source_language != sl_C};
    std::set<std::string> names;
    std::vector<a_macro_ptr> open {checks};
    while (!open.empty())
    {
        const a_macro_ptr m {open.back()};
        open.pop_back();
        names.insert(macro_name(m));
        const std::string text {m->text == nullptr ? "" : m->text};
        std::set<std::string> params;
        std::string variadic;
        const std::size_t from {pp_macro_parameters(text, m->object_like != 0, params, variadic)};
        // no word of a string literal is a token here; the "( " keeps a leading `#` from reading as a directive.  A text of
        // <cerastes.h> that could not be split would end the run, never pass the line
        const PpTextTokens read {pp_text_tokens("( " + text.substr(from), cplusplus).value()};
        for (const PpTextToken& t : read.tokens)
        {
            if (t.text.empty() || t.text == "(" || params.contains(t.text) || !names.insert(t.text).second)
            {
                continue;
            }
            for (a_macro_ptr h {il_header.macros}; h != nullptr; h = h->next)
            {
                if (!h->is_undef && !h->is_predefined && !h->is_command_line_definition && macro_name(h) == t.text &&
                    physical_path(h->source_corresp.decl_position) == real_cerastes_header())
                {
                    open.push_back(h);
                }
            }
        }
    }
    return names;
}

std::optional<std::string> own_macro_change(const std::set<std::string>& names)
{
    const bool cplusplus {il_header.source_language != sl_C};
    for (const OwnText& t : own_texts())
    {
        const std::string file {t.file->file_name != nullptr ? t.file->file_name : t.file->full_name};
        std::vector<std::vector<PpDirective>> readings;
        std::string why;
        if (!pp_directives(t.text, cplusplus, readings, why))
        {
            return "the file " + file + ", which cannot be read (" + why + ")";
        }
        for (const std::vector<PpDirective>& reading : readings)
        {
            for (const PpDirective& d : reading)
            {
                for (const std::vector<std::string>* words : {&d.words, &d.line_words})
                {
                    const std::vector<std::string>& w {*words};
                    std::string written;
                    if ((d.name == "define" || d.name == "undef") && !w.empty() && names.count(w[0U]) != 0U)
                    {
                        written = "#" + d.name + " " + w[0U];
                    }
                    else if (d.name == "pragma" && w.size() >= 3U && (w[0U] == "push_macro" || w[0U] == "pop_macro") &&
                             w[2U].size() > 2U && names.count(w[2U].substr(1U, w[2U].size() - 2U)) != 0U)
                    {
                        written = "#pragma " + w[0U] + "(" + w[2U] + ")";
                    }
                    if (!written.empty())
                    {
                        return "`" + written + "` (line " + std::to_string(d.line) + " of " + file + ")";
                    }
                }
            }
        }
    }
    return std::nullopt;
}

void check_annotations()
{
    g_c = Collected();
    g_type_transform_uses.clear();
    g_proto_owner.clear();
    g_annotation_lambda_routines.clear();
    g_lambdas_checked.clear();
    g_exempt_nodes.clear();
    g_handled_nodes.clear();
    g_exempt_constants.clear();
    g_attribute_nodes.clear();
    g_marking_attribute_arguments = false;
    g_lemma_refusals.clear();
    g_lemma_names = LemmaNames();
    g_linkage_blocks.clear();
    g_linkage_blocks_built = false;
    g_refused_nodes.clear();
    walk_file_scope_il(collect, nullptr, nullptr, nullptr, nullptr, /*clear_fe_pointers=*/FALSE);
    for (a_memory_region_number region {FILE_SCOPE_REGION_NUMBER + 1}; region <= highest_used_region_number; ++region)
    {
        if (mem_region_table[region] == nullptr)
        {
            continue;
        }
        walk_routine_scope_il(region, collect, nullptr, nullptr, nullptr, nullptr, /*clear_fe_pointers=*/FALSE);
    }
    for (a_template_ptr t : g_c.templates)
    {
        if (!is_function_template(t) || t->canonical_template != t)
        {
            continue;
        }
        a_template_ptr def {t->definition_template};
        if (def && def->prototype_instantiation.routine)
        {
            g_proto_owner[def->prototype_instantiation.routine] = def;
        }
    }

    // Prototypes and plain routines first, instances after: a diagnostic found in
    // both is recorded once, without the instantiation context.
    std::vector<a_routine_ptr> order;
    for (int pass {0}; pass < 2; ++pass)
    {
        for (a_routine_ptr r : g_c.routines)
        {
            if ((pass == 0) == !is_instance(r))
            {
                order.push_back(r);
            }
        }
    }

    // Every routine that carries a cerastes attribute is checked wherever it is
    // (a system header, a #pragma GCC system_header, a linemarker, a redeclaration of
    // a library function); routines without one are skipped in system files, and the
    // implicit ones.
    std::vector<a_routine_ptr> checked;
    for (a_routine_ptr r : order)
    {
        SrcPos pos {resolve(r->source_corresp.decl_position)};
        const bool attributed {has_cerastes_attribute(r)};
        if (!pos.known)
        {
            if (!attributed)
            {
                continue;
            }
            // An annotated routine that cannot be placed in the source: checked, and an
            // error (it cannot be vouched for).
            for (an_attribute_ptr a {r->source_corresp.attributes}; a; a = a->next)
            {
                if (is_registered_cerastes(a))
                {
                    report(Diag::unsupported_annotation_expression, a->position,
                           {"an annotated routine that has no source position"});
                    break;
                }
            }
        }
        else if (!attributed && (pos.in_system || r->compiler_generated))
        {
            continue;
        }
        checked.push_back(r);
    }
    // Bodies first: they hold the statement annotations, and show which routines
    // are lambdas.  Then the routines' own annotations, then the calls of
    // specification functions, which need the lambdas of annotations found by the
    // scans before.
    g_spec_calls.clear();
    g_checked_statements.clear();
    mark_exempt_nodes();
    for (a_routine_ptr r : checked)
    {
        check_body(r);
    }
    // Statements with an annotation that no body walk reached (a body in a system
    // file that is not checked).
    for (a_statement_ptr st : g_c.annotated_statements)
    {
        if (g_checked_statements.count(st))
        {
            continue;
        }
        for (an_attribute_ptr a {st->attributes}; a; a = a->next)
        {
            if (is_registered_cerastes(a))
            {
                check_attribute(a, nullptr, st);
            }
        }
    }
    check_initializers();
    for (a_routine_ptr r : checked)
    {
        // The call operator of a lambda cannot carry a contract: found from the IL (the
        // closure class), not by where the lambda is written.
        if (r->is_lambda_body || g_lambda_routines.count(r))
        {
            for (an_attribute_ptr a {r->source_corresp.attributes}; a; a = a->next)
            {
                if (is_registered_cerastes(a))
                {
                    report(Diag::annotation_on_lambda, a->position, {a->name ? a->name : "?"});
                }
            }
            continue;
        }
        check_routine_level(r, g_proto_owner);
        for (an_attribute_ptr a {r->source_corresp.attributes}; a; a = a->next)
        {
            if (is_registered_cerastes(a))
            {
                check_attribute(a, r, nullptr);
            }
        }
    }
    // A contract type's contract is checked as a routine's, with no routine to own it (record 0076 item 1); an attribute a routine also carries was checked there.
    std::set<an_attribute_ptr> routine_attributes;
    for (a_routine_ptr r : g_c.routines)
    {
        for (an_attribute_ptr a {r->source_corresp.attributes}; a; a = a->next)
        {
            routine_attributes.insert(a);
        }
    }
    for (an_attribute_ptr a : g_c.type_contracts)
    {
        if (routine_attributes.insert(a).second)
        {
            check_attribute(a, nullptr, nullptr);
        }
    }
    for (const SpecCall& c : g_spec_calls)
    {
        if (!g_annotation_lambda_routines.count(c.caller))
        {
            report(Diag::spec_call_in_code, c.at, {c.callee}, instance_context(c.caller));
        }
    }
    check_all_spec_references();
    for (a_routine_ptr r : g_c.routines)
    {
        check_in_class_specialization(r);
    }
    check_modules();
    check_macro_unchanged();
    check_macros_in_il();
    check_preprocessor_operators();
    refuse_ghost_code();
    if (!verify_config().on)
    {
        sweep_unread_ghost_code({}, {}, {},
                                /*encoded=*/false); // nothing reads ghost code in a mode that does not verify
    }
}

} // namespace cerastes
