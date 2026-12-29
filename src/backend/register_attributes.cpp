// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The registration table of the `cerastes` attribute namespace: decision 0007,
// "The cerastes registration table".  Signatures use EDG's argument-signature
// grammar (attribute.c, an_attr_descr) and targets its appertainment grammar:
//   (Xb)  one unevaluated expression, contextually converted to bool
//   (R,Xb) an optional result name (an identifier), then (Xb)
//   (X)   one unevaluated expression
//   (X+)  one or more unevaluated expressions
//   (D)   spec-only code: a declaration of variables, an expression or a function definition (decision 0074 item 14)
//   r     a routine (a function; for RAF_ENTITY_ATTACHED, after the parameter list)
// Flags used below: RAF_ENTITY_ATTACHED (the attribute is attached to the routine), RAF_MUST_MATCH (redeclarations
// must repeat it), RAF_NO_CONSTANT_EVALUATION (no compile-time evaluation of the routine), RAF_FIRST_DECLARATION (the mark
// stands on the function's first declaration), RAF_INCOMPLETE_PLACE_OPERANDS (in C, `*p` of a structure completed later may
// be passed to a function declared with `...`)
//   s:+i! a statement that is an iteration statement
//   s:+n! a statement that is a null statement
#include "register_attributes.h"

#include <vector>

#include "edg_il.h"
#include "attribute.h"
#include "il_query.h"
#include "error.h"
#include "macro.h"
#include "pragma.h"
#include "layout.h"
#include "decls.h"
#include "preproc.h"

extern a_function_pointer function_pointers[]; // EDG's table of handler functions (see install_diag_pragma_recorder)

#if !EDG_ATTRIBUTE_REGISTRATION
// A #error message is one line, over 120 columns here: the formatter would continue it after a backslash.
// clang-format off
#error "cerastes M2 needs EDG attribute registration: set CERASTES_EDG_SRC (decision 0005) or pin the EDG fork (decision 0009)"
// clang-format on
#endif

#if !EDG_SPEC_ONLY_ATTRIBUTES
// clang-format off
#error "cerastes M4.5f3 needs the EDG fork's spec-only attributes (signature code D): pin the fork series (decision 0074 item 14)"
// clang-format on
#endif

#if !EDG_TYPEDEF_FUNCTION_TYPE_ATTRIBUTES
// clang-format off
#error "cerastes M4.7 needs the EDG fork's attributes on a typedef of a function type (RAF_TYPEDEF_FUNCTION_TYPE): pin the fork series (decision 0076 item 12)"
// clang-format on
#endif

// Without the events the reader of record 0074's amendment to item 18 (pp_events.cpp) has nothing to read.  Version 2: the
// event of a pragma operator covers its operand (record 0084, E).
#if EDG_PREPROCESSING_EVENTS < 2
// clang-format off
#error "cerastes M5b needs the EDG fork's preprocessing events, version 2 (EDG_PREPROCESSING_EVENTS): pin the fork series (decisions 0074 item 18, 0084)"
// clang-format on
#endif

// A constant says where its value comes from (`a_constant::origin`, record 0084, M1 to M9).  A front end without the field
// cannot tell a literal from a value that it computed and whose expression it dropped.
#if !EDG_CONSTANT_ORIGIN
// clang-format off
#error "cerastes M5b needs the EDG fork's constant origins (EDG_CONSTANT_ORIGIN): pin the fork series (decision 0084)"
// clang-format on
#endif

// A `sizeof` or `alignof` of a type says that a type was written (`sizeof_info.is_written_type`, record 0084 C7).  A front
// end without the field drops the operand in a local class and leaves a node that reads like a written type.
#if !EDG_SIZEOF_WRITTEN_TYPE
// clang-format off
#error "cerastes M5b needs the EDG fork's mark of a written type under sizeof (EDG_SIZEOF_WRITTEN_TYPE): pin the fork series (decision 0084)"
// clang-format on
#endif

// A contract written again on a later declaration is kept beside the routine's (`a_routine::unattached_contract_attributes`,
// record 0084 C7, question 2039); a front end without the list drops the later text, which cerastes would then not judge.
#if !EDG_LATER_CONTRACTS_KEPT
// clang-format off
#error "cerastes M5b needs the EDG fork's kept later contracts (EDG_LATER_CONTRACTS_KEPT): pin the fork series (decision 0084)"
// clang-format on
#endif

// `RAF_FIRST_DECLARATION` (a `predicate` or `pure` mark stands on the first declaration) is set below.
#if !EDG_FIRST_DECLARATION_ATTRIBUTES
// clang-format off
#error "cerastes M5b needs the EDG fork's first-declaration attributes (EDG_FIRST_DECLARATION_ATTRIBUTES): pin the fork series (decision 0007)"
// clang-format on
#endif

// cerastes leans on the front end for question 744: a repeated typedef keeps every contract inside its type.
#if !EDG_TYPEDEF_REDECLARATION_ATTRIBUTES
// clang-format off
#error "cerastes M5b needs the EDG fork's check of attributes on a repeated typedef (EDG_TYPEDEF_REDECLARATION_ATTRIBUTES): pin the fork series (decision 0076 item 12)"
// clang-format on
#endif

// `RAF_INCOMPLETE_PLACE_OPERANDS` (a contract naming a place of a structure completed later) is set below.
#if !EDG_INCOMPLETE_PLACE_OPERAND_ATTRIBUTES
// clang-format off
#error "cerastes M5b needs the EDG fork's incomplete place operands (EDG_INCOMPLETE_PLACE_OPERAND_ATTRIBUTES): pin the fork series (decision 0076 item 12)"
// clang-format on
#endif

namespace cerastes {
namespace {

// The contracts, `requires`, `ensures` and `decreases`.  RAF_INCOMPLETE_PLACE_OPERANDS (decision 0076, behind item 12): in C,
// `cerastes_owns(*p)` and its kind may name a structure that is completed later; the front end checks at the end of the unit,
// before the back end runs, that it was completed.
constexpr an_attr_registration_flag_set kContract {RAF_ENTITY_ATTACHED | RAF_MUST_MATCH |
                                                   RAF_INCOMPLETE_PLACE_OPERANDS};
// Record 0076 item 12: `requires` and `ensures` may also stand after the parameter list of a typedef of a function type (a contract type); the other contract, `decreases`, may not.
constexpr an_attr_registration_flag_set kTypeContract {kContract | RAF_TYPEDEF_FUNCTION_TYPE};
// `predicate` and `pure`.  RAF_NO_CONSTANT_EVALUATION (fork commit P): the front end does not evaluate a call of such a routine
// at compile time (a constexpr/consteval use is refused with EDG's own diagnostic, a defaulted function cannot carry the
// marker).  It reads the attributes the routine has when it is called, so RAF_FIRST_DECLARATION (decision 0007): a mark that
// first appears on a later declaration is the front end's error.
constexpr an_attr_registration_flag_set kSpecificationMark {RAF_ENTITY_ATTACHED | RAF_NO_CONSTANT_EVALUATION |
                                                            RAF_FIRST_DECLARATION};

// The table lives for the life of the program (register_attribute_namespace
// keeps the pointer).
const an_attr_registration kAttributes[] {
    {"requires", "(Xb)", "r", kTypeContract},
    // "R": an optional first argument names the function's result (the fork's
    // result-name signature code, decision 0007 item 6); it needs RAF_ENTITY_ATTACHED.
    {"ensures", "(R,Xb)", "r", kTypeContract},
    {"invariant", "(Xb)", "s:+i!", RAF_NO_FLAGS},
    // keeps (record 0077 item 11): the clause of a walk over a user's predicate, `keeps(when, then)`; `keeps()` is `(true, true)`.  A statement annotation like `invariant`; at most one a
    // loop (the encoder refuses a second).
    {"keeps", "(?Xb,Xb)", "s:+i!", RAF_NO_FLAGS},
    // decreases (decision 0013): the termination measure, a list of integer expressions; written before a loop
    // (like `invariant`) or after the parameter list (a contract, like `requires`).  One name with two targets: the
    // flags only matter for the routine placement.
    {"decreases", "(X+)", "r|s:+i!", kContract},
    {"check", "(Xb)", "s:+n!", RAF_NO_FLAGS},
    {"fold", "(X)", "s:+n!", RAF_NO_FLAGS},
    {"unfold", "(X)", "s:+n!", RAF_NO_FLAGS},
    // owning (decisions 0029 item 1, 0040 item 3 and 0052 item 3): on a parameter, with no argument list or `owning(n)`
    // (an unevaluated expression over the earlier parameters, decision 0060 item 13: the encoder reads it on a parameter).  The attribute lands on the parameter's
    // `param_type.attributes` (P52); registration accepts a non-pointer parameter and a duplicate, and does not honour
    // RAF_MUST_MATCH there, so the encoder checks every declaration.  A
    // function (target `r`, M4.5d2a, decision 0047 item 5; RAF_ENTITY_ATTACHED, so its position is after the parameter list or in the leading
    // attribute list) is accepted.  A variable (target `v`, M4.5d2b1, decision 0052 item 3) lands on its
    // `source_corresp.attributes` in both positions (P74); registration accepts a non-pointer and a `void *` too, and
    // the encoder rejects each of them.  From M4.5d2b2a (decision 0054 items 5 and 6) the encoder also accepts it on a
    // mutable pointer global, a `static` local and an address-taken local (P75): the variable's list is the union over
    // its declarations and EDG raises no mismatch, so the encoder compares each declaration's own list.  A field (target
    // `d`, M4.5d2b2b, decision 0055 item 2; P74 (b), P76) lands on the field's own `source_corresp.attributes` in both positions and for each declarator
    // (C structures, C++ aggregates, a structure named only by a typedef); registration accepts a non-pointer field, `owning(n)`, a duplicate and a
    // pointer to `const`, and `struct_info` rejects each of them.  `ref_to_uninit` and `must_init` on a field stay EDG's refusal (#1835).
    {"owning", "?(X)", "r|v|p|d", RAF_ENTITY_ATTACHED},
    // The initialization markers (decision 0042 item 2; P4222's markers in the cerastes spelling; P54, P64).  `uninit` is a declaration
    // attribute on the definition of an automatic local (`v:+a!`, like `invariant`'s `s:+i!`: EDG itself refuses it on a global, a static
    // local (#1862), a parameter, a field and a function (#1835)).  `ref_to_uninit` is a marker on a parameter, a
    // function (target `r`, M4.5d2a: `p` alone with the flag aborts EDG at startup, `r|p` works, P52) and, from
    // M4.5d2b1 (decision 0052 item 4), a variable (target `v`: the encoder accepts an automatic pointer local and,
    // from M4.5d2b2a, decision 0054 item 5, a mutable pointer global and a `static` local, and rejects a non-pointer
    // and a `void *`).  `must_init` stays `p` (question 155: P4222
    // defines it for parameters only; EDG refuses it on a local and a field, #1835).  The attributes accumulate over
    // redeclarations and registration accepts a non-pointer parameter, a duplicate and both markers on one parameter,
    // so the encoder checks each declaration.
    {"uninit", "", "v:+a!", RAF_NO_FLAGS},
    // From M4.5d2b2d (decision 0058 item 4; P77) also a field (target `d`, as `owning`'s): it lands on the field's own `source_corresp.attributes`;
    // registration accepts a non-pointer field, a duplicate, a bit-field and a union member, and `struct_info` rejects each of them.
    {"ref_to_uninit", "", "r|v|p|d", RAF_ENTITY_ATTACHED},
    {"must_init", "", "p", RAF_NO_FLAGS},
    // not_invalidating (decision 0058 item 2; P4418R0, P77): a marker on a pointer parameter, target `p` as `must_init` is (it is no initialization
    // marker and has no argument list); EDG refuses it on a function and after the `*` (#1835).  The encoder reads it like the other parameter markers.
    {"not_invalidating", "", "p", RAF_NO_FLAGS},
    // predicate/pure have no must-match: the mark on the first declaration covers the later ones and the definition (0006
    // item 6), which may repeat it or leave it out.
    {"predicate", "", "r", kSpecificationMark},
    {"pure", "", "r", kSpecificationMark},
    // ghost (decision 0074 items 13 and 14; M4.5f3 Part E): the argument is spec-only code, a declaration of variables, an expression or a function
    // definition (the fork series, attribute-registration.md 5.15; EDG_SPEC_ONLY_ATTRIBUTES, a feature macro of EDG's own attribute.h, is defined
    // at the pin).  It stands where a declaration does at file or namespace scope (`r`, a lemma) and as a null statement in a block (`s`, a ghost
    // local, a ghost assignment or call; `v` for the variable it declares).  What it declares is the ordinary routine, variable or expression
    // statement, marked by a copy of this attribute (a ghost local's declaration statement carries none).  The back end reads a ghost local and a ghost
    // assignment (encode.cpp, M4.5f3 Part G) and refuses every other such entity and statement (the `ghost` tag; annotation_checks.cpp, the sweep of item 18).
    {"ghost", "(D)", "r|v|s", RAF_NO_FLAGS},
    {nullptr, nullptr, nullptr, RAF_NO_FLAGS},
};

an_attr_namespace_registration g_namespace {"cerastes", RANF_CLOSED, kAttributes, nullptr};

} // namespace

void register_cerastes_annotations()
{
    register_attribute_namespace(&g_namespace);
}

// EDG's handlers for the diagnostic pragmas are reached through the function_pointers table (mem_manage.h: an index in
// a_pragma_kind_description, so that PCH files survive ASLR).  The table is a plain (non-const) array, filled statically
// and read at each call (pragma.c, index_to_function_pointer), so entries replaced before edg_main() take effect;
// mem_manage.h declares it already, and the declaration above only restates it.
namespace {
std::vector<a_source_position> g_diag_pragma_sites;
std::vector<a_source_position> g_weak_pragma_sites;
std::vector<a_source_position> g_extname_pragma_sites;
std::vector<a_source_position> g_pack_pragma_sites;
std::vector<a_source_position> g_ident_sites;

void record_pragma(std::vector<a_source_position>& sites, a_pending_pragma_ptr ppp)
{
    // the start of the directive (for _Pragma, its string literal is id_position)
    a_source_position p {ppp->pragma_position};
    if (p.seq == 0U)
    {
        p = ppp->id_position;
    }
    sites.push_back(p);
}
void diag_pragma_recorder(a_pending_pragma_ptr ppp)
{
    record_pragma(g_diag_pragma_sites, ppp);
    diag_pragma(ppp); // EDG's handler, unchanged
}
void diagnostic_pragma_recorder(a_pending_pragma_ptr ppp)
{
    record_pragma(g_diag_pragma_sites, ppp);
    diagnostic_pragma(ppp);
}
void weak_pragma_recorder(a_pending_pragma_ptr ppp)
{
    record_pragma(g_weak_pragma_sites, ppp);
    weak_pragma(ppp);
}
void redefine_extname_pragma_recorder(a_pending_pragma_ptr ppp)
{
    record_pragma(g_extname_pragma_sites, ppp);
    redefine_extname_pragma(ppp);
}
void pack_pragma_recorder(a_pending_pragma_ptr ppp)
{
    record_pragma(g_pack_pragma_sites, ppp);
    pack_pragma(ppp);
}
void ident_pragma_recorder(a_pending_pragma_ptr ppp)
{
    record_pragma(g_ident_sites, ppp);
    ident_pragma(ppp);
}
void ident_directive_recorder(a_pending_pragma_ptr ppp)
{
    record_pragma(g_ident_sites, ppp);
    ident_directive(ppp);
}
} // namespace

void install_diag_pragma_recorder()
{
    function_pointers[fn_for_function(diag_pragma)] = reinterpret_cast<a_function_pointer>(&diag_pragma_recorder);
    function_pointers[fn_for_function(diagnostic_pragma)] =
        reinterpret_cast<a_function_pointer>(&diagnostic_pragma_recorder);
}

void install_refused_pragma_recorders()
{
    function_pointers[fn_for_function(weak_pragma)] = reinterpret_cast<a_function_pointer>(&weak_pragma_recorder);
    function_pointers[fn_for_function(redefine_extname_pragma)] =
        reinterpret_cast<a_function_pointer>(&redefine_extname_pragma_recorder);
    function_pointers[fn_for_function(pack_pragma)] = reinterpret_cast<a_function_pointer>(&pack_pragma_recorder);
    function_pointers[fn_for_function(ident_pragma)] = reinterpret_cast<a_function_pointer>(&ident_pragma_recorder);
    function_pointers[fn_for_function(ident_directive)] =
        reinterpret_cast<a_function_pointer>(&ident_directive_recorder);
}

const std::vector<a_source_position>& diag_pragma_sites()
{
    return g_diag_pragma_sites;
}

const std::vector<a_source_position>& weak_pragma_sites()
{
    return g_weak_pragma_sites;
}

const std::vector<a_source_position>& extname_pragma_sites()
{
    return g_extname_pragma_sites;
}

const std::vector<a_source_position>& pack_pragma_sites()
{
    return g_pack_pragma_sites;
}

const std::vector<a_source_position>& ident_sites()
{
    return g_ident_sites;
}

} // namespace cerastes
