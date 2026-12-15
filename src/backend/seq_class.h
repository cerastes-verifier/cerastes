// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The C++ spelling of a ghost sequence: the class template `cerastes::seq<T>` that <cerastes.h> declares (record 0074 item 12, M4.5f3
// Part X).  One unit decides, for every pass that asks (the encoder, the annotation checks, the expression-tree printer and the
// specification-routine list), which class types are the header's sequence and which routines are the header's members, so that the
// passes cannot disagree.  Every answer is positive identification of IL entities (no state, no names alone): anything that is not one
// of the shapes named here is `none`, or a `lookalike` (an instance of the header's template that the reader refuses, with its reason).
#pragma once

#include <string>

#include "edg_il.h"

namespace cerastes {

enum class SeqClassKind
{
    // not an instance of the header's `cerastes::seq` (a user's own class of that name, a partial specialization, any other type)
    none,
    // an implicit instantiation of the header's primary template: a sequence of `element`
    sequence,
    // an instance of the header's template that the reader refuses (`why` says what was found)
    lookalike
};

struct SeqClass
{
    SeqClassKind kind {SeqClassKind::none};
    // the template argument of a `sequence` or `lookalike` (null for none, or when the argument is not a type): whether it is an element
    // type is seq_vtype's rule, the one of `cerastes_seq(T)`
    a_type_ptr element {nullptr};
    // lookalike: what the instance is, in words for a diagnostic
    std::string why;
};

// The class `type` (typedefs and cv-qualifiers read through), or `none` for a type that is no class.
SeqClass seq_class_of(a_type_ptr type);

// `type` is an implicit instantiation of the header's template that the reader reads (kind == sequence).
bool is_seq_class(a_type_ptr type);

// Which member of the header's class a routine is.
enum class SeqMember
{
    none,
    ctor_default,    // seq()
    ctor_elements,   // explicit seq(U... elements): one or more integers
    ctor_conversion, // seq(P sequence): the one implicit conversion in, from `cerastes_seq(T)`
    ctor_copy,       // seq(const seq&)
    assign,          // seq& operator=(const seq&)
    c_seq,           // c_seq(): the one conversion out
    size,
    empty,
    subscript, // operator[](I)
    front,
    back,
    first,       // first(N)
    last,        // last(N)
    subseq,      // subseq(I, J)
    subseq_from, // subseq(I): from index I to the end
    plus,        // operator+(seq)
    eq           // operator==(seq)
};

// The member `r` is: an instance of the header's own member (its root routine is declared in the header in the primary template's
// prototype instance, `defined` false, the instance is neither specialized nor defined) of an identified `sequence` class, whose shape
// (parameters) is the one the header declares.  `none` for anything else.  `*cls`, when given, is the class (null for `none`).
SeqMember seq_class_routine(a_routine_ptr r, a_type_ptr* cls = nullptr);

// The name of a member for diagnostics ("size", "operator[]", "the copy constructor").
const char* seq_member_text(SeqMember m);

// A member that is a constructor.
bool is_seq_class_constructor(SeqMember m);

// `n` is the statement expression of a ghost assignment `g = e` of the class:
//   eok_ref_indirect (compiler generated) over eok_dot_member_call of the header's `operator=`
//   whose operands are the routine, the target object and the argument (a `const seq&`: eok_reference_to over the value).
// `*target` is the target operand and `*argument` the argument operand (the node under the reference binding, not peeled further).
bool seq_class_assignment(an_expr_node_ptr n, an_expr_node_ptr* target = nullptr, an_expr_node_ptr* argument = nullptr);

// The value of the ghost assignment `n` (seq_class_assignment): the argument under the compiler-generated `eok_reference_to` and the one optional compiler-generated
// `eok_lvalue_adjust` of the reference binding; null when `n` is no such assignment or the argument has another shape.
an_expr_node_ptr seq_class_assignment_value(an_expr_node_ptr n);

} // namespace cerastes
