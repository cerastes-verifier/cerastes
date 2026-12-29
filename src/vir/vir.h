// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// VIR: the small, front-end-agnostic verification IR (internal/encoding.md section 2;
// decisions 0010 integer semantics, 0012 scalar encoding).
//
// The IL-to-VIR encoder (src/backend/encode.cpp) builds a `Program` with the `Builder`; `check_program`
// (check.h) type-checks it and fails closed; `lower_program` (lower.h) gives it integer semantics and
// produces the Viper-level program that src/viper prints.  Nothing here knows about EDG.
//
// Conventions
//  * Everything is owned by the `Program` (arena style): builder functions return pointers that stay valid
//    until the Program is destroyed.  Expression nodes are immutable and may be shared (a DAG is fine).
//  * Every node carries the C/C++ position it came from (`SrcLoc`).  An obligation of a node (overflow,
//    division by zero, ...) is reported at that node's `loc`: put the operator token's position on an
//    operator node, the `(` on a call, the conversion's position on a conversion (internal/encoding.md
//    section 7).  Inside a `CERASTES_*` macro argument use the original position (0006 item 10).
//  * A VIR value is a mathematical integer (`Int`) in [T_MIN, T_MAX] of its IntType, or a `Bool`.  The
//    VIR is C/C++-neutral: comparisons and logical operators yield `Bool`.  C's `int` truth values are
//    the encoder's job and are spelled with `to_bool` / `bool_to_int` (0010 item 6).
//  * VIR performs no implicit conversion.  Every operand type must be exactly what the operation requires
//    (check.h), so a conversion the IL left implicit fails closed instead of being computed in the wrong type.
#pragma once

#include <array>
#include <deque>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace cerastes::vir {

// ---- positions -----------------------------------------------------------------------------------------

// A C/C++ source position.  `line == 0` means "unknown" (check.h rejects an unknown position on any node
// that can produce an obligation).
struct SrcLoc
{
    std::string file;
    int line {0};
    int column {0};
    bool known() const
    {
        return line > 0;
    }
};

// ---- types ---------------------------------------------------------------------------------------------

// An integer type of the target, filled from EDG's configuration at run time (0010 item 2).  Two IntTypes
// are the same type for VIR iff they have the same `bits` and `is_signed` (`name` only labels messages):
// `unsigned int` and `char32_t` are one type, `char` and `signed char` are one type.  `bits` is at most 128.
// An enumeration (decision 0018 item 3) is the same type only as itself, and its values are [lo, hi], not the
// range of its bits and signedness (which are those of its underlying or compatible type).
struct FnType; // a function type K (record 0076); defined below, after Param

struct IntType
{
    std::string name; // "int", "unsigned long", "char", ... (for messages and Viper comments)
    int bits {0};
    bool is_signed {false};
    bool is_enum {false};   // an enumeration type (Program::enum_type)
    bool is_scoped {false}; // a C++ scoped enumeration
    // an enumeration's value range, decimal (dec::range_of)
    std::string lo;
    std::string hi;
    // A pointer to a function type K (record 0076 item 2; Program::add_fn_type): `fn` is K, the type is the same type only as itself, it is never an
    // enumeration, and it has NO bounds: a value is 0 (null), the number of a function (Program::fn_convert) or any other integer (a function this unit
    // did not convert).  Reading its bounds (dec::range_of) throws.  `bits` is 0 and `is_signed` false; nothing may read them.
    bool is_fn {false};
    const FnType* fn {nullptr};
};

struct StructType;

struct Type
{
    // Ptr (decisions 0032 item 2, 0037 items 2-3, 0040 item 2): a pointer to `pointee`.  Accepted by check_program for a local variable
    // (address-taken or not), for an expression, for a parameter and for a result, when the pointee is a Bool or Int (an enumeration included)
    // or itself an accepted pointer, at any depth (`int **`, `int ***`: a pointer variable whose address is taken is a cell of a pointer
    // type).  Every other pointer type (a pointee that is void, at any level) is built as is and rejected there.
    // Struct (decision 0043 item 3; appended): a C structure of the Program (Program::add_struct), the type of a struct local (always a
    // cell, address-taken) and the pointee of a pointer.  A struct VALUE (decision 0044 item 2: a tuple of the struct's leaves, in struct_value_leaves
    // order: an array member's elements are leaves of their own, decision 0063 item 13) exists only between a few producers and consumers, and check_program rejects it in every other position: producers are a `Call` of a
    // struct-returning function, an `Aggregate`, a struct-typed `Field`, and a `Formal` or the `Result` of a contract directly under a `Field`
    // (a `Formal` may also sit in an `Old` under a `Field`); consumers are a call argument matching a struct parameter, a `Return` matching a
    // struct result, a struct `Store` whose value is a `Call`, an `Aggregate` or a `Field` chain over one of them, an `ExprStmt` of a `Call`,
    // and a `Field`.  A struct local, a copy and an initializer stay expanded by the encoder into leaf stores (decision 0043).
    // Pointers to structs are accepted at any depth like the other pointers (`struct S *`, `struct S **`).
    // Array (decision 0059 item 2; appended, M4.5e1a part A): `count` elements of type `element`.  The type of an automatic local array (accepted since M4.5e1a), and,
    // from decision 0063 item 4 (M4.5e1e1 part A: representable, accepted by nothing yet), of a StructMember and of a Global.  check_program accepts it as the type
    // of an automatic local only (a parameter's, a result's, a member's, a global's or a pointee's type is rejected, as is every expression of it: an array
    // has no value); Program::array_of builds it.
    enum class Kind
    {
        Void,
        Bool,
        Int,
        Ptr,
        Struct,
        Array,
        // Seq (record 0074 items 1 and 11; appended, M4.5f3 Part A1): a finite sequence of values of the integer type `*element` (never an enumeration).  Built by
        // Program::seq_of.  In Viper every sequence is `Seq[Int]`: the element type is VIR's, the range is a fact (`sq_in`).  Accepted by check_program nowhere until Part A3.
        Seq
    };
    Kind kind {Kind::Void};
    const IntType* int_type {nullptr};       // Kind::Int only; owned by the Program
    const Type* pointee {nullptr};           // Kind::Ptr only; interned by Program::pointer_to, owned by the Program
    const StructType* struct_type {nullptr}; // Kind::Struct only; owned by the Program, compared by identity
    const Type* element {
        nullptr}; // Kind::Array and Kind::Seq only; interned by Program::array_of / seq_of, owned by the Program
    unsigned long long count {0U}; // Kind::Array only: the number of elements (at least 1 in an accepted type)

    static Type void_type()
    {
        return Type {Kind::Void, nullptr, nullptr, nullptr, nullptr, 0U};
    }
    static Type bool_type()
    {
        return Type {Kind::Bool, nullptr, nullptr, nullptr, nullptr, 0U};
    }
    static Type integer(const IntType* t)
    {
        return Type {Kind::Int, t, nullptr, nullptr, nullptr, 0U};
    }
    static Type structure(const StructType* s)
    {
        return Type {Kind::Struct, nullptr, nullptr, s, nullptr, 0U};
    }

    bool is_void() const
    {
        return kind == Kind::Void;
    }
    bool is_bool() const
    {
        return kind == Kind::Bool;
    }
    bool is_int() const
    {
        return kind == Kind::Int;
    }
    bool is_ptr() const
    {
        return kind == Kind::Ptr;
    }
    bool is_struct() const
    {
        return kind == Kind::Struct;
    }
    bool is_array() const
    {
        return kind == Kind::Array;
    }
    bool is_seq() const
    {
        return kind == Kind::Seq;
    }
    // Same VIR type (Int types: same bits and signedness; an enumeration only itself; pointers: same pointee type, so `long*` and
    // `long long*` are one type, as `long` and `long long` are; structs: the same StructType object; arrays: the same element type and count).
    bool operator==(const Type& o) const
    {
        if (kind != o.kind)
        {
            return false;
        }
        if (kind == Kind::Array)
        {
            return element != nullptr && o.element != nullptr && count == o.count && *element == *o.element;
        }
        if (kind == Kind::Ptr)
        {
            return pointee != nullptr && o.pointee != nullptr && *pointee == *o.pointee;
        }
        // record 0074 item 11 (T1): two sequences are one type iff their element types are (without this line every pair of sequences would fall to `return true` below)
        if (kind == Kind::Seq)
        {
            return element != nullptr && o.element != nullptr && *element == *o.element;
        }
        if (kind == Kind::Struct)
        {
            return struct_type == o.struct_type;
        }
        if (kind != Kind::Int)
        {
            return true;
        }
        if (int_type->is_enum || o.int_type->is_enum || int_type->is_fn || o.int_type->is_fn)
        {
            return int_type == o.int_type;
        }
        return int_type->bits == o.int_type->bits && int_type->is_signed == o.int_type->is_signed;
    }
    bool operator!=(const Type& o) const
    {
        return !(*this == o);
    }
    // "bool", "void", the int type's name, the struct's C name ("struct S"), the pointee's followed by "*" ("int*",
    // "bool**"), or the element's followed by "[count]" ("int[3]"), or `cerastes_seq(` the element's `)` for a sequence
    std::string str() const;
    // The spelling of an element type in a typed view's reason text (the lint pins it): `str()`, except that an 8-bit integer type is `signed char` or `unsigned char` whatever name its first use gave
    // the shared type (`char` and `signed char` are one type; record 0075 item 16)
    std::string view_name() const;
};

// A member of a C structure, in declaration order (decision 0043 item 2): `type` is a Bool or Int (an enumeration included), an accepted
// pointer (the innermost pointee may be a struct, also the struct itself: `struct node *next`) or a nested accepted struct.  Decision 0063 item 4 (M4.5e1e1
// part A): `type` may be an Array of scalars, which check_program refuses until part C (the layout, decision 0063 item 3: the block `member(slot, k)` of
// `count` slots).
struct StructMember
{
    std::string name;
    Type type;
    SrcLoc loc;
    // `[[cerastes::owning]]` on the field (decision 0055 item 2): a pointer to an object type that owns the block it points to.  The encoder sets it after
    // add_member; no consumer reads it before the closure (item 3).  The owning-field graph is acyclic (check_program).
    bool owning {false};
    // `[[cerastes::ref_to_uninit]]` on the field (decision 0058 item 4): a pointer to an object type whose pointee may hold no value.  The encoder sets it
    // after add_member.
    bool ref_to_uninit {false};
    // Record 0078 item 10: the member's declared type is `const` at any depth (itself, through a typedef, an array's or a row's elements, `T *const`, a nested structure declared `const`).  Every
    // cell reached through it is a `const` leaf (StructLeaf::is_const, LeafPath::is_const, ValueCell::is_const).  `const T *p` is no `const` member.  The encoder sets it after add_member;
    // check_program's const_member_rules states the member kinds.
    bool is_const {false};
};

// A C structure type (decision 0043 items 2 and 3), interned in the Program by Program::add_struct (one object per C type: two structs are
// the same VIR type iff they are the same object).  Its layout in Viper: an object is a slot, member k is the block `member(slot, k)` of
// length 1 (of length `count` for an array member, decision 0063 item 3) and a scalar or pointer member the leaf cell `loc(member(slot, k), 0)`; a nested struct member is itself a slot there.  A struct has
// no value of its own, only leaves.
struct StructType
{
    int id {0}; // the index in Program::structs(); part of the Viper name
    // the C tag (`S` of `struct S`); may be empty for an untagged struct (named by its typedef: the encoder sets `tag`
    // then)
    std::string tag;
    // the unique display and cell name, written like an enumeration's `enum_<n>_<name>`: `struct_<id>_<tag>` with every
    // character
    std::string name;
    // that is not a letter, digit or underscore of the tag written `_`.  Always a valid Viper identifier part, unique in the Program
    std::string c_name; // the C type name for messages ("struct S"; the encoder sets what the program spells)
    SrcLoc loc;         // the definition
    std::vector<StructMember> members; // in declaration order; add with Program::add_member
    // Record 0076 item 8 (C), question 736: C's compatibility across translation units (C 6.2.7p1) goes by tag and members.  The encoder sets this after add_struct where the source
    // gives no tag (`tag` may hold the typedef's name all the same).  Only rule (C)'s type test reads it; VIR identity does not.
    bool untagged {false};
};

// One step from an object to a cell of its value (a member or an element); see ValueCell and decision 0064 item 12
struct ValueStep
{
    bool index {false}; // false: member `value` of a structure; true: element `value` of an array
    unsigned long long value {0U};
    // an index step only: the array's element is itself an array (a row of a matrix, a matrix of a cube): the element's slot then holds the row as a block of its own (member 0 of the slot), so a
    // place walks `loc(member(<slot>, 0), j)` for the next step (decision 0064 items 3 and 13, slice 4)
    bool elem_array {false};
    bool operator==(const ValueStep& o) const
    {
        return index == o.index && value == o.value && elem_array == o.elem_array;
    }
};

// One leaf of a struct type: a scalar or pointer member reached through nested struct members (decision 0043 item 3).  `path` is the
// member indices from the root (the last one the leaf itself), `type` the leaf's Bool, Int or Ptr type, `text` its source spelling.
// Decision 0063 item 4 (M4.5e1e1 part A): a struct may have an array member, and a leaf then has one of three shapes, by the VIEW that built it: struct_leaves
// (the old view, below) returns the array member as ONE leaf whose `type` is the array's type, with `array` false and `elem` -1: the POISON, so that
// a consumer that still treats every leaf as a cell is stopped (lowering's guard); struct_object_leaves returns it as one ARRAY LEAF (`array` true, `type`
// the array type, `element` its element type, `count` its element count); struct_value_leaves returns every element as a leaf of its own (`elem` the
// element's index, `type` the element type).  For a struct without an array member the three views are the same list.
struct StructLeaf
{
    std::vector<int> path;
    Type type;
    std::string text;
    // the member is `[[cerastes::owning]]` (decision 0055 item 2): a store to this leaf takes item 4's value rule
    bool owning {false};
    // the member is `[[cerastes::ref_to_uninit]]` (decision 0058 item 4): with `owning`, the closure of this leaf's block is the marked mode, and a marked owner's own
    // closure closes over nothing (question 202)
    bool ref_to_uninit {false};
    // struct_object_leaves only: this leaf is an array member (decision 0063 item 4): `element` is its element type and `count` the number of elements (`type` is the array type)
    bool array {false};
    Type element;
    unsigned long long count {0U};
    // struct_value_leaves only: the index of this element in the array member at `path` (`text` is `member[elem]`); -1 for every other leaf
    int elem {-1};
    // struct_value_leaves only, decision 0064 item 12 (Part C2): an element leaf of a member that is an ARRAY OF STRUCTURES: `path` is the member path through the array member down to the
    // element's leaf (`{v, x}`, a nested structure's members after it), `elem` the element's index, `index_after` the number of members of `path` before the index step (the array member's
    // position in `path` plus one; -1 for every other leaf, whose index step, when it has one, is last); `text` is `t.v[i].x`
    int index_after {-1};
    // struct_value_leaves only, decision 0064 item 12 (Part E, slice 4): the leaf of a structure VALUE whose type has a leaf path of two or more index steps (a matrix member, an element
    // structure's array leaf in a member array of structures: type_index_depth >= 2).  Such a value's leaves are vir::value_cells, cell for cell: `steps` is the cell's way from the object
    // (members and elements, every step), the only complete description of where the cell is; `path` is its member steps in order, `elem` the value of its FIRST index step (-1 for a
    // cell with none), `index_after` -1.  Every consumer that finds a cell of an object by a leaf reads `steps` when it is not empty (lowering's leaf_place); empty for every other leaf.
    std::vector<ValueStep> steps;
    // Decision 0064 item 4 (M4.5e1e2 part A): the member is an array whose ELEMENT is a structure or an array.  None of the three views above has a leaf for it: struct_leaves and
    // struct_object_leaves return it as the one leaf of the array's type (the object view with `array` true and `element` the aggregate), struct_value_leaves as one leaf of the array's
    // type (no expansion).  Every consumer of the three views reports an internal error on such a leaf (lowering's guarded `object_leaves`, `value_leaves` and `leaves_of`) until its
    // part gives the site `object_leaf_paths`.
    bool aggregate_element {false};
    // Record 0078 item 10: some member on the way from the root object to this leaf is `const` (StructMember::is_const), derived by the view and never stored.  The one-leaf array of a member that
    // is an array of structures or arrays (`aggregate_element`) says only of the members down to the array, not of the element's own.
    bool is_const {false};
};
// The leaves of `s` in declaration order, depth first (a nested struct's leaves in place).  `text` is `root_text` followed by `.name` for each
// member on the way (`->name` for the first when `arrow`): struct_leaves(s, "t", false) gives "t.x", "t.u.y", struct_leaves(s, "p", true) "p->x", "p->u.y".
// An empty `root_text` gives "x", "u.y".  THE OLD VIEW (decision 0063 item 4): an array member is one leaf of the array's type with `array` false; every
// consumer that was written before arrays in structures keeps calling this and is stopped on such a leaf (lowering's internal-error guard).
std::vector<StructLeaf> struct_leaves(const StructType& s, const std::string& root_text = "", bool arrow = false);
// THE OBJECT VIEW (decision 0063 item 4): the same list, an array member as one array leaf (`array`, `element`, `count`), its `text` the member's spelling
// (`s.a`).  The view of the sites that lay out or give permission to the object's cells (allocation, scope exit, atoms, loops).
std::vector<StructLeaf> struct_object_leaves(const StructType& s, const std::string& root_text = "",
                                             bool arrow = false);
// THE VALUE VIEW (decision 0063 items 4 and 13): a struct VALUE is the tuple of these leaves; an array member contributes one leaf per element, in index
// order (`elem` 0, 1, ...; `type` the element type; `text` `s.a[0]`, `s.a[1]`).  The view of by-value parameters, results, aggregates and copies.
std::vector<StructLeaf> struct_value_leaves(const StructType& s, const std::string& root_text = "", bool arrow = false);
// Decision 0064 item 4 (M4.5e1e2 part A): THE LEAF PATHS of an object type, the general view the three above are special cases of.  A leaf is reached by STEPS: a member `k` of a
// structure, or an index into an array of `count` elements.  An array of structures or arrays is described by its element's paths with the index step before them, ONE PATH PER LEAF
// whatever its counts (the path stands for `product of its index counts` cells).  `type` is the leaf's cell type (a Bool, an Int or a Ptr, never an aggregate).  For a type that decision 0063
// accepted this is struct_object_leaves' list: a cell has member steps only, an array leaf member steps and then one index step, and `text` is the same spelling (the trailing index step
// is not written; an index step that is followed by more steps is written `[]`: `v[].a`).  No path is deeper than the depth the checker allows (64 nested structures at most).
struct LeafStep
{
    enum class Kind
    {
        Member,
        Index
    };
    Kind kind {Kind::Member};
    int member {0};                // Member: the index of the member
    unsigned long long count {0U}; // Index: the number of elements
    bool operator==(const LeafStep& o) const
    {
        return kind == o.kind && member == o.member && count == o.count;
    }
};
struct LeafPath
{
    std::vector<LeafStep> steps;
    Type type;
    std::string text;
    bool owning {false};
    bool ref_to_uninit {false};
    // some member step of the path names a `const` member (record 0078 item 10)
    bool is_const {false};
    // the number of cells the path stands for: the product of its index counts (1 for a cell)
    unsigned long long cells() const;
    // the number of index steps
    size_t indexes() const;
    // the member indices of its Member steps, in order (struct_object_leaves' `path` for a type that decision 0063 accepted)
    std::vector<int> members() const;
};
// The leaf paths of `t` in declaration order, depth first: a structure's (its members' in place), an array's (its element's, behind one index step), any other type's (one path, no steps).
// `root_text` and `arrow` as struct_leaves.
std::vector<LeafPath> object_leaf_paths(const Type& t, const std::string& root_text = "", bool arrow = false);
// Decision 0064 item 12 (Part E, question 353): THE ONE ENUMERATION of the cells of a structure VALUE.  A value is the tuple of its CELLS (a bool, an integer or a pointer each), in this order and no
// other: depth first, the members of a structure in declaration order, every array's elements in index order (a matrix row major).  `struct S { struct E v[2]; }` with `struct E { int a[2]; int n;
// }` lists v[0].a[0], v[0].a[1], v[0].n, v[1].a[0], v[1].a[1], v[1].n.  The encoder reads a value, an aggregate and a copy through this list and the lowering's value view (param_vars,
// result_vars, elem_value, leaf_span) reads the same list, so there is one definition of "the k-th cell of a value".  For a type of leaf-path depth 0 or 1, the types decision 0063 and Part C2
// accepted by value, the list is struct_value_leaves' list, cell for cell (a self-check pins it); for a type of depth 2 or more (Part E, slice 4) struct_value_leaves IS this list, built from it: one leaf per cell, `steps` the cell's.
struct ValueCell
{
    std::vector<ValueStep> steps; // from the object to the cell
    Type type;                    // the cell's type: a Bool, an Int or a Ptr
    std::string text;             // `s.v[1].a[0]` (root_text, `.name` for a member, `[i]` for an element)
    unsigned indexes {0U};        // the number of index steps in `steps`
    bool aggregate_below {
        false}; // some index step of `steps` is followed by another step (the cell is inside an array OF aggregates)
    bool is_const {false}; // some member step of `steps` names a `const` member (record 0078 item 10)
};
// The cells of `t` (a structure, an array or a scalar) in that order.  `root_text` and `arrow` as struct_leaves.  A type that stands for more than `max_cells` cells is cut there and `*complete`
// (when given) is false: a caller that needs the whole list refuses such a type first (kMaxByValueArrayElements is far below the default).
std::vector<ValueCell> value_cells(const Type& t, const std::string& root_text = "", bool arrow = false,
                                   bool* complete = nullptr, size_t max_cells = 4096U);
// The most index steps of any leaf path of `t` (0: no array below it; 1: arrays of scalars and arrays of structures without array members: decision 0063's and Part C2's; 2 or more: Part E's).
unsigned type_index_depth(const Type& t);
// The number of cells of a structure VALUE of type `t` that are reached through at least one index step (decision 0064 item 12, "What the limit counts, for a structure VALUE": every element of
// an array member, a matrix's cells, each leaf of each element of a member array of structures): the number kMaxByValueArrayElements limits for a by-value parameter, result, literal or read.
unsigned long long value_index_cells(const Type& t);
// The number of cells that a WHOLE-STRUCTURE COPY writes one by one ("for a whole-structure copy between two objects"): the cells reached through an index step that is followed by another
// step, i.e. the cells inside a member array of structures or arrays, at any depth below it.  An array member of scalars standing directly in the structure, or in a by-value structure member,
// is copied by `copy_arr_<t>` and does not count.  More than kMaxByValueArrayElements is rejected (array values: M8).
unsigned long long copied_index_cells(const Type& t);
// The most array elements a struct VALUE may hold when it is passed or returned by value (decision 0063 item 13, question 309): every element is a Viper formal or result and a write of the
// entry copy, and Silicon's time grows steeply with the count (the worst shape, a structure in and out by value with a caller that fills and stores it: 6 elements 19 s, 7 elements 25 s, 8
// elements 35 s, 12 elements 129 s, 16 elements past 120 s).  The one constant: check_program's backstop and the encoder's rejection both read it.  A copy between objects has no limit.
inline constexpr unsigned long long kMaxByValueArrayElements {7U};
// The member paths at which `a` holds a slot of struct type `b`: `{}` (the empty path) when `a` is `b` itself, then each nested member that is `b`
// (and `b`s nested deeper), in declaration order, depth first.  Empty vector: `a` does not contain `b` (decision 0043 item 9: two struct atoms
// overlap iff one root is a nested slot of the other).
std::vector<std::vector<int>> struct_slots_of(const StructType& a, const StructType& b);
inline bool struct_contains(const StructType& a, const StructType& b)
{
    return !struct_slots_of(a, b).empty();
}
// The type of the member reached from `s` by `path` (the empty path: `s` itself); a Void type when the path is invalid.
Type struct_member_type(const StructType& s, const std::vector<int>& path);
// Record 0078 item 10: `t` is a structure that has a `const` member at any depth, or an array of such (of such arrays): some cell of an object of `t` is a `const` leaf.  False for every
// other type: a `const` scalar or array as a whole is the object's own qualifier, not a member's.
bool has_const_leaf(const Type& t);

// ---- expressions -----------------------------------------------------------------------------------------

struct Function;
struct Var;
struct Global;
struct Literal;

// Neg, Plus: Int -> that IntType (Neg checks the result's range).  Not: Bool -> Bool.
// BitNot (decision 0023): Int -> that IntType, typed like Neg; `~a` is `-1 - a` (signed) or `MAX - a` (unsigned), always in range,
// no obligation.
enum class UnaryOp
{
    Neg,
    Plus,
    Not,
    BitNot
};
enum class BinaryOp
{
    Add,
    Sub,
    Mul,
    Div,
    Rem, // Int x Int (same IntType) -> that IntType
    Shl,
    Shr, // Int x Int (count: any IntType) -> the left operand's IntType
    Lt,
    Le,
    Gt,
    Ge, // Int x Int (same IntType) -> Bool
    Eq,
    Ne, // Int x Int (same IntType) or Bool x Bool -> Bool
    LAnd,
    LOr, // Bool x Bool -> Bool; the right operand is evaluated conditionally
    BitAnd,
    BitOr,
    BitXor // Int x Int (same IntType) -> that IntType; two's complement on the mathematical values, never leave
           // the type, no obligation (decision 0023).  The operands' type is the computation type; the front end
           // (the encoder) inserts the usual arithmetic conversions
};

// The permission an `Atom` stands for (decision 0037 item 6).  `Owns` and `Reads` take a place `*p` (p a pointer parameter) and `Live` the
// pointer `p`.  `OwnsBlock` (decision 0047 item 4; appended) takes the pointer `p` (a pointer `Formal`, or in an `ensures` the `Result`) and stands
// for the whole heap block `p` starts, with write permission: offset 0, the free token, the liveness cell, the length and every leaf cell.  It has no
// ghost amount (`amount` stays -1, requires_atom_count and contract_atoms skip it) and no partner rule: in a `requires` alone the function takes
// the block, in an `ensures` alone (on the `Result`) it hands the block to the caller, in both on one `Formal` it borrows and returns it.
// Record 0065 item 16 (M4.5e2 Part H1): an `OwnsBlock` atom whose `b` is set is COUNTED: the block has `len == b` slots (`b` an `Int` `Formal` of the view that
// allocates it).  check_program accepts it on the `Result` of a counted allocation view and nowhere else; a counted and an uncounted site never partner.
//
// Record 0060 item 3 (M4.5e1b): `OwnsRange` and `ReadsRange` take the pointer `p` in `a` (a pointer `Formal`, in an `ensures` its entry value) and the count `n`
// in `b` (an integer expression that reads no memory), and stand for the permission on the elements `p[0..n)`: write permission for `OwnsRange`, the atom's
// ghost amount for `ReadsRange`.  They carry a ghost amount like `Owns` and `Reads`, numbered with them (check_program accepts them in a contract, a loop's
// invariant and a `check`'s positions as 0060 states them).
enum class AtomKind
{
    Owns,
    Reads,
    Live,
    OwnsBlock,
    OwnsRange,
    ReadsRange
};

// Whether the kind is one of the range atoms of record 0060 (`a` the pointer, `b` the count).
constexpr bool is_range_atom(AtomKind k)
{
    return k == AtomKind::OwnsRange || k == AtomKind::ReadsRange;
}

// Record 0065 item 2 (M4.5e2, Part A): how an `ElemAddr` writes its offset.  `Subscript` is `&p[i]` (and a place `p[i]`), the form every node had before
// pointer arithmetic: `loc(block_of(a), offset_of(a) + b)`.  `Add` is `p + i` (and `i + p`: the operand order is the encoder's spelling, the node
// is always base `a` and integer `b`), the same value spelled as an addition; `Sub` is `p - i`: `loc(block_of(a), offset_of(a) - b)`, the exact
// difference of the offset and the operand (never `offset + (-b)`: a negation of the operand could overflow and is wrong for an unsigned operand).
// The form changes the sign of the offset (`Sub`) and the spelling in messages; its rows are those of `Subscript`'s, in the same order.
enum class ElemForm
{
    Subscript,
    Add,
    Sub
};

struct Expr;

// Record 0075 item 6 (M4.6 Part B): what the encoder tells the lowering of a call's string argument, one `StrArg` per parameter of the callee that holds a string atom in its `requires`.
// The encoder hands over a shape and a root, never an index, an offset or a length: the lowering binds the argument once and derives the ghost length from the bound value, the
// caller's own immutable ghost formals and the heap at the call, and checks every row of the callee's atom with it (nothing about the ghost is assumed).
//  OwnParam:   `root` is `Formal(j)` of the CALLER's own string parameter j (case (ii): `p`, `p + i`, `&p[i]`)
//  Array:      `root` is `AddrOf(var)` of an array variable, or `GlobalAddr(g)` of an array global (a `static` local's included) of a character type (case (iii))
//  RangeParam: `root` is the caller's `requires` range atom node (Kind::Atom, ReadsRange or OwnsRange, not a string atom, no offset), a range parameter (case (iii))
//  LiteralConst (record 0075 item 6 (i) over a literal, M4.6 Part C1): `root` is a `LiteralAddr`, and the argument `args[param]` is exactly that node or an `ElemAddr(root, Const c, Subscript|Add)` with
//              `0 <= c <= size() - 1` (the terminator's own index allowed: the empty string); the lowering reads `c` from the argument and computes the ghost as a constant from the literal's bytes
//              (the distance from `c` to the first zero byte at or after it, an embedded zero included): nothing about the ghost is assumed (every row of the callee's atom is exhaled with it)
//  LiteralBlock (item 6 (iv)): `root` is a `LiteralAddr`, a pointer local the encoder tied to that literal (stepped or not); `args[param]` is any pointer expression of the callee's type; the lowering uses
//              case (iii)'s form with `end = offset_of(LIT_k()) + size()`, the ghost the distance to the first zero cell
enum class StrRoot
{
    OwnParam,
    Array,
    RangeParam,
    LiteralConst,
    LiteralBlock,
    HeapBlock
};

struct StrArg
{
    int param {-1}; // the callee's parameter index (the one its string atom is on)
    StrRoot kind {StrRoot::OwnParam};
    const Expr* root {nullptr};
};

struct Expr
{
    enum class Kind
    {
        Const,  // `value`: a decimal integer (Int type; must lie in the type's range) or "true"/"false" (Bool)
        Local,  // `var`: a local, a parameter's local copy, or (read by `invariant`/`check`) the same
        Formal, // `index`: parameter `index` as passed in (its ENTRY value); contracts only, and the argument of the getter under `OldValue` in a loop invariant (record 0070 item 9)
        Result, // the function's result; `ensures` only
        Old,    // `a`: the value of `a` on entry; `ensures` only; `a` must not mention Result or Local
        Unary,  // `uop`, `a`
        Binary, // `bop`, `a`, `b`
        Cond,   // `a` ? `b` : `c` (a: Bool; b, c: same type); b and c are evaluated conditionally
        Convert,   // `a` (Int) converted to Int type `type`; `explicit_cast` says whether the program wrote it
        ToBool,    // `a` (Int) != 0, a Bool
        BoolToInt, // `a` (Bool) as 0 or 1 of Int type `type`
        Call,      // `callee`(`args`...): type = callee's return type
        ReportAt,  // `a`, but obligations inside it are reported at `loc` with a note at their own position
        // an assignment used as a value (decision 0020): `var` := `a` (already of `var`'s type); the value of the node
        // is `a` (the new value, `type` = `var`'s type), or, when `yields_old`, the old value `b` (x++, x--).  `b` is
        // null or the one `Local var` node that `a` also uses for the old value: the lowering reads it once.  Allowed
        // in code and in a loop condition, never in an annotation; reachable once per function; see
        // `sequence_problems`.  `var` may be a cell (an address-taken local; decision 0039 item 2): the write is then a
        // write effect of the full expression with the permission and flag obligations of a cell write, and a read of
        // `var` is a place read (E3 for memory).
        AssignE,
        // `a`, then `b` (decision 0020): `type` = `b`'s type, never void; `a` may be a void call; a sequence point
        // between them
        Comma,
        // ---- pointers (decision 0032; appended, so every earlier kind keeps its place) ----
        // the null pointer constant: `type` is a Ptr.  In `==`/`!=` and as an arm of `?:` it takes the other operand's
        // type: check_program accepts a Null of any pointer type there (decision 0032 item 7), and the value is `null`
        // whatever the type.
        Null,
        // `&var`: type = Ptr(var's type); `var` must be a local of this function with `address_taken` (a cell, decision
        // 0032 item 4; check_program refuses anything else).  A pointer value: no obligation of its own.
        AddrOf,
        // `*a` used as a READ (a: a Ptr; type = the pointee).  Obligations: the null check, the permission check and
        // the flag (decision 0032 item 6).  A write through a pointer is the statement Stmt::Store, never a Deref. In a
        // CONTRACT (decision 0037 item 5; Ctx::Requires/Ensures): `a` is a `Formal` of pointer type or, in an
        // `ensures`, the `Result` of a function returning a pointer (decision 0040 item 4: `*result` as a value), or a
        // GlobalAddr of a file-scope global (decision 0041 item 7: the read of `g`), or (decision 0045 item 2) a place
        // reached through loads and pointer leaves from one of those (`**pp`: Deref(Deref(Formal pp)); `*gp`:
        // Deref(GlobalAddr gp); `p->q->x`; `*s.q`: Deref(Field(Formal s, q)); `*r.q`), and nothing else (a local, `Old`
        // inside the place).  In a `requires` it reads the cell's value on entry, in an `ensures` its value on return,
        // and `Old(Deref(Formal p))` its value on entry; `Old(Deref(Result))` is a check_program error (the result has
        // no value on entry).  Lowering frames each read per path (item 7), keyed by the place `p` or `result`.  The
        // value of `*pp` of a `T **` parameter is a pointer (a Ptr-typed Deref).
        Deref,
        // ---- permissions in contracts (decision 0037 item 5; appended) ----
        // `atom` of the pointer `a` (a Ptr `Formal`: the parameter whose pointee is meant; in an `ensures` its entry
        // value), a Bool; in a contract, never inside `Old`; and, from decision 0040 item 5, in the `invariant` clauses
        // of a `While` or `DoWhile` loop, where `a` is a `Local` of pointer type (a pointer variable, read at each
        // iteration's start; see loop_atoms).  A measure, a `check`, code and the invariant of a `DoOnce` loop hold
        // none (check_program errors). Owns: `owns(*p)`, Reads: `reads(*p)` (a pointee that is a Bool, an Int or a
        // pointer), Live: `live(p)`.  `amount` names its ghost permission amount (item 6): the atoms of the `requires`,
        // in evaluation order (contract_atoms), are numbered 0, 1, ...; an atom of an `ensures` carries the number of
        // the `requires` atom it returns (the same kind and the same parameter, each partner at most once).  An
        // invariant atom's `amount` is unused (-1; lowering numbers its own). Positions (item 5): contract_atoms and
        // loop_atoms collect exactly the allowed ones; any other Atom is a check_program error. Decision 0041: in a
        // contract `a` may also be a GlobalAddr (`owns(g)`, `reads(g)`; the Owns of a `static` local's implicit atom
        // has `implicit_atom`).  An atom pairs with its `requires` partner by place (atom_place_key), not by the
        // parameter's index.  Record 0060 item 3: a range atom (OwnsRange, ReadsRange) holds its count in `b`.
        // Record 0065 item 8: a range atom's OFFSET is its third operand `c` (null = absent = zero); `a` stays the bare
        // `Formal`, so every rule keyed by the parameter holds as before.  See `range_offset`.
        Atom,
        // ---- a write through a pointer used as a value (decision 0039 item 2; appended) ----
        // `*c := a` as a value: `c` is the address (a Ptr), `a` the stored value (already of the pointee's type); the
        // value of the node is `a` (the new value, `type` = the pointee's type), or, when `yields_old`, the old value
        // `b` (`(*p)++`, `(*p)--`). `b` is null or the one `Deref` node of `c` that `a` also reads for the old value,
        // so the pointer is lowered once, as for Stmt::Store (Builder::compound_store_expr, inc_dec_store_expr share
        // the `c` node).  Allowed wherever AssignE is (code and a loop condition), never in an annotation; reachable
        // once per function; see `sequence_problems`.  A write effect of the full expression: the null, permission and
        // flag obligations of a write through `c`.  The spelling of the target for messages is "*" + c->c_text.
        StoreE,
        // ---- globals (decision 0041; appended) ----
        // `&g` of the mutable global or `static` local `global` (Program::globals()): type = Ptr(global->type); a
        // pointer value with no obligation (a global's block is allocated for the whole run: no allocation, no scope
        // exit).  A read of `g` is `Deref(GlobalAddr)`, a write `Store`/`StoreE` with a GlobalAddr address, an atom
        // `Atom(owns/reads, GlobalAddr)`; `*&g` is the same tree.  In CODE it stands where AddrOf does (a pointer
        // value, the address of a Deref/Store/StoreE); a `static` local's GlobalAddr only in its owner function.  In a
        // CONTRACT (Ctx::Requires/Ensures) it is a pointer value like any other (`p == &g`, `r == &g`, decision 0041
        // item 7), the operand of a Deref (the read of `g`) or of an Atom (`owns(g)`, `reads(g)`); a static local's
        // address stays out of contracts except as its implicit atom (Owns with `implicit_atom`).  In a loop's
        // invariant or measure and a function's `decreases` it is accepted like any pointer node (decision 0038 item 6:
        // `g >= 0`, `gp == &g` read the loop's places, framed by lowering); in a named constant, a global's initializer
        // or a case value it is a check_program error (no_ptr_). `Atom(Live, GlobalAddr)` and a GlobalAddr atom in a
        // loop's invariant are check_program errors (the encoder reports them first).
        GlobalAddr,
        // ---- structures (decision 0043; appended) ----
        // `&a->m`: `a` is a pointer to a struct, `index` the member k of that struct (Type::struct_type->members[k]);
        // type = Ptr(the member's type) (a nested struct member gives a pointer to that struct: `&p->t` is the slot of
        // `t`; `p->t.x` is MemberAddr(MemberAddr(p, t), x)). Lowering: `loc(member(a, k), 0)`.  c_text: "&" + the
        // member's place spelling (Builder::member_addr: `&p->x`, `&s.x`, `&s.t.x`); Builder::deref of it spells "p->x"
        // (without the "&").  A struct place is always reached through this node. PLACE versus VALUE (a convention, no
        // flag; lowering reads the context): a MemberAddr that is the operand `a` of a Deref, the `addr` of a
        // Stmt::Store, the `c` of a StoreE or the operand `a` of another MemberAddr that is itself in one of those
        // positions is a PLACE ACCESS (`p->x`, `s.t.x`, a read or write of a leaf): it checks `a != null`
        // (null-dereference) and the leaf's permission and flag, and nothing about the liveness of `a`'s pointer
        // variable (decision 0032 item 6: a member access is not a use of `p`'s value).  Any other MemberAddr is an
        // address used as a VALUE (`&p->x` as an argument, an initializer, a comparison operand): arithmetic on `a`
        // (decision 0028 item 3a), checking `a != null` and `a`'s liveness.  In a CONTRACT only as a place (the operand
        // of a Deref or an Atom, through further MemberAddrs) rooted at a Formal, or at the Result in an `ensures`
        // read; atoms and values of struct places are written `Atom(owns, MemberAddr(Formal p, k))` and
        // `Deref(MemberAddr(Formal p, k))`.  No obligation of its own.
        MemberAddr,
        // ---- struct values (decision 0044 item 2; appended) ----
        // member `index` of the struct VALUE `a` (`a.m`): type = the member's type (a nested struct member is a struct
        // value again: `a.t.y` is Field(Field(a, t), y)).  `a` is a struct-typed producer: a Call, an Aggregate,
        // another Field or, in a contract, a Formal or the Result (an `Old` of a Formal or of a Field chain over one,
        // in an `ensures`) directly under the Field.  c_text: `a`'s followed by `.m` when `a` has one. Lowering reads
        // the member's leaf (or leaves, for a nested struct) of the value's tuple; the node adds no obligation of its
        // own.
        Field,
        // a struct value built from its leaves: `type` is a Struct; `args` holds one expression per leaf of the struct
        // in struct_value_leaves order (depth first; an array member's elements in index order: decision 0063 items 4 and 13), each exactly the leaf's VIR type (a pointer leaf's Null has that
        // pointer type).  Allowed in code only (never in a contract). The arguments are unsequenced siblings, like the
        // arguments of a call but without a sequence point after them.
        Aggregate,
        // ---- array elements (decision 0059 item 4; appended, M4.5e1a part A) ----
        // `&a[b]`: `a` is a pointer (the address of the first element of an array, or any pointer into one), `b` an Int expression of any IntType (the
        // index, which may be negative or past the end: the bound is an obligation of the lowering, not a type rule); type = Ptr(the element type): `a`'s own type,
        // or, when `a` is a pointer to an array (`AddrOf` of an array local, the decay), a pointer to its element type.  The address of the element `b` slots after the address `a`; lowered to `loc(block_of(a), offset_of(a) + b)`.  PLACE versus
        // VALUE as for MemberAddr: the operand of a Deref, the `addr` of a Store or the `c` of a StoreE is a place access (`a[i]`), any other position
        // an address used as a value (`&a[i]`).  c_text: "&" + the place spelling (`&a[i]`, `&p[i]`); place_text gives `a[i]` / `p[i]`.  check_program
        // accepts it over `AddrOf` of an array local and over a pointer to a scalar (decision 0059).  Decision 0063 item 5 (M4.5e1e1 part A: built by
        // Builder, refused by check_program): `a` may also be `GlobalAddr` of an array global (`g[i]`) or a `MemberAddr` of an array member (`s.a[i]`, `p->a[i]`,
        // `t.s.a[i]`: a named base, whose place text is member_place's, then `[i]`); a PLACE access of such a base is not a use of the root pointer's value.
        ElemAddr,
        // ---- quantifiers (record 0061 item 5; appended, M4.5e1c part A) ----
        // `forall(f, args...)`, the quantifier of a `pure` function's body inlined at the site (question 226): for every value of the bound variable
        // (`bound_id`, of the integer type `bound_type`) the Bool `a` holds; `a` mentions the variable as `Bound` nodes with the same `bound_id`.
        // `c_text` is the site's spelling (`forall(f, a, n)`), `forall_name` is `f`'s name.  check_program admits it in contracts, loop
        // invariants and `check`s (record 0061 items 3 and 7), and refuses it elsewhere.
        Forall,
        // the bound variable `bound_id` of the enclosing `Forall`; `type` is that quantifier's `bound_type`; no obligation of its own.  Valid only
        // under its Forall (check_program).
        Bound,
        // parameter number `arg_index` (0-based, in `f`'s parameter order after the bound variable) of the Forall whose id is `bound_id` (record 0061
        // item 3, M4.5e1c part B): inside the body every parameter of `f` other than the bound variable is one, a pointer base included; `type` is
        // that argument's type.  The value is the Forall's `args[arg_index]`, evaluated once at the site, outside the binder.  Valid only under its
        // Forall (check_program).
        ForallArg,
        // ---- applications of a `pure` function (record 0062 items 4 and 5; appended, M4.5e1d part A) ----
        // `callee`(`args`...): an APPLICATION of the read `pure` function `callee` (`Function::pure`), a value of `callee->ret` computed from the
        // encoded arguments (already converted to the parameter types, each evaluated once at the site, in the site's state).  `c_text` is the site's
        // spelling (`sum_to(a, n)`) for messages.  Not `Kind::Call`: that is the code call lowering hoists as a statement; an application is an
        // expression of a contract, a loop invariant, a `check` or a `pure` body, never hoisted.  `reads_heap` is true for it, whatever its callee reads
        // (item 4): where a rule asks that an expression read no memory, an application is refused, and `old` over one is refused.  check_program
        // admits it in contracts, loop invariants, `check`s and a `pure` body (record 0062 items 5-9) and refuses it elsewhere.
        Apply,
        // ---- an element of an array member of a struct VALUE (decision 0063 items 4 and 13; appended, M4.5e1e1 part A: built by Builder, refused by check_program) ----
        // `a.m[b]`: `a` is a struct-typed producer exactly as for Field (a Call, an Aggregate, another Field, or in a contract a Formal or the Result), `index` the
        // index of its member `m`, which must be an array member of scalars, `b` an Int expression (the index, which may be outside [0, count): the bound is
        // an obligation of the lowering, `out-of-bounds`); type = the array's element type.  The value of element `b` of `a`'s tuple (the value view's leaves
        // of `m`): an `ite` chain over the elements.  c_text: `a`'s spelling, `.m[`, `b`'s spelling, `]` when `a` and `b` have one.
        ElemValue,
        // ---- a pointer difference (record 0065 item 4; appended, M4.5e2 Part A) ----
        // `a - b`: `a` and `b` are pointers of ONE accepted type (or both a row parameter's own copy of one type); `type` is the IL's result type, a signed Int.
        // The value is `offset_of(a) - offset_of(b)` when both point into one object; rows (lowering, record 0065 item 4): `lifetime` for each operand,
        // `pointer-comparison` (both non-null, one block), `overflow` for the result type.  Code only: check_program refuses it in a contract, a loop clause and a
        // `check` until Part C (item 7).  c_text: `a`'s spelling, ` - `, `b`'s (parenthesized when not a postfix expression) when they have one.
        PtrDiff,
        // ---- an instance of a read predicate (record 0069 item 2; appended, M4.5f1 Part A) ----
        // `callee`(`a`): an INSTANCE of the read predicate `callee` (`Function::predicate`), a Bool resource, never an `Atom` (an `AtomKind` would make `site_takes_cell`
        // a cell site that frames reads: traps, section 2).  `a` is the pointer argument: in a contract a bare pointer parameter (`Formal`; its entry value in an
        // `ensures`) or the `Result`; in a `Fold` or `Unfold` the pointer variable (`Local`).  `c_text` is the site's spelling (`cell(c)`) for messages.  Allowed
        // ONLY as a top-level `&&` conjunct of the `requires` or `ensures` of a function with a statement body (record 0069 item 4) and as the `expr` of a `Fold` or an
        // `Unfold`; check_program refuses it elsewhere, and every enumeration of atoms and every walker has an explicit branch for it that is an internal error
        // outside those positions (until the lowering step that gives it a meaning).  `reads_heap` is true for it (it names the heap).
        Instance,
        // ---- a value read under an instance, and an entry value of one (record 0069 items 8 to 10; appended, M4.5f1 Part B) ----
        // `unfolding a in b`: `a` is an `Instance` (over a `Formal` of the getter), `b` the value read inside it, of `type`; the value of `b` where the instance's object is unfolded.  ONLY as the
        // whole `pure_body` of a getter (a `pure` function whose `requires` holds an instance: `is_getter`); the direct form `cerastes_unfolding(P(a), E)` of a contract is an `Apply` of a
        // synthesized getter (`Function::direct_form`), never an `Unfolding` in a contract.  `c_text`: the site's spelling.  `reads_heap` is true for it.
        Unfolding,
        // `cerastes_old_value(a)`: `a` is an `Apply` of a getter whose arguments are bare `Formal`s; the value of the application in the state at entry.  `ensures` and a loop invariant (item 9) only.  A node of its own so
        // that an `Apply` under `Old` stays refused (record 0062 items 4 and 5).  `type` is `a->type`; `c_text`: the site's spelling.  `reads_heap` is true for it.
        OldValue,
        // ---- sequences (record 0074 items 2 and 11; appended, M4.5f3 Part A1: built by Builder, refused by check_program until Part A3) ----
        // Every one keeps its operands in `a` and `b` ONLY (never `c`, never `args`), so the generic walkers (reads_heap, has_effect, escapes_in_expr, ...) see them
        // with no branch: a sequence expression reads memory exactly when an operand does.  `cerastes_seq_of(T, e1, ..., en)` is `SeqCat(SeqCat(SeqOne(e1), SeqOne(e2)), ...)`,
        // `c ? s : t` is `Cond`, `s != t` is `Unary Not` over `SeqEq`; `Binary Eq` of two sequences is refused (check_program).  `c_text`: the site's spelling.
        // `cerastes_seq_empty(T)`: no operand; `type` is Seq(T).
        SeqEmpty,
        // `a`: an integer of exactly the type T (the reader converts first); `type` is Seq(T).
        SeqOne,
        // `a`: a sequence; `type` is `size_t`'s integer type.  The VALUE is the mathematical length (item 6): it carries no range fact; check_program admits it only in the positions item 6 names.
        SeqLen,
        // `a`: a sequence, `b`: an integer (the index, any IntType); `type` is the element type.  Row (lowering, A3): `0 <= b < len(a)`, `out-of-bounds`, at `loc`.
        SeqAt,
        // `a`, `b`: sequences of one type; `type` is that type.
        SeqCat,
        // `a`: a sequence, `b`: an integer (the count); `type` is a's type.  Row (A3): `0 <= b <= len(a)`.
        SeqTake,
        // as SeqTake: all but the first `b`.
        SeqDrop,
        // `a`, `b`: sequences of one type; a Bool: `a == b` as sequences.
        SeqEq,
        // Record 0075 item 4 (M4.6 Part B): `cerastes_strlen(p)`.  `a` is a `Formal` (the ENTRY value of a pointer parameter whose `requires` holds a string atom, in every position:
        // the ghost length is the entry string's and `p` is never assigned); `type` is size_t's integer type; reads no memory; carries size_t's range by the atom's bound row (no
        // `conversion` row).  c_text: "cerastes_strlen(p)" (messages).  check_program admits it only in the positions of record 0075 item 4 (rules S6 to S8).
        StrLen,
        // ---- a string literal (record 0075 items 8 to 10, "Amended before C1's code"; appended, M4.6 Part C1) ----
        // `literal`: the address of cell 0 of the string literal `literal` (Program::literals()), the value `LIT_<id>()`; type `Ptr(literal->element)` (a pointer to `char`, NOT to an
        // array: a subscript, `&"abc"[i]` and `"abc" + i` are `ElemAddr` over it, with the pointer's own rows).  A leaf: no children, reads no memory, no obligation, never null.
        // In CODE only (a statement's expression, a loop condition, C's `assert`); check_program refuses it in a contract, a loop clause, a `check`, ghost code, under `Old`, in a `pure`
        // function, a predicate, a lemma or a quantifier.  c_text: the encoder's (messages only).
        LiteralAddr,
        // ---- the string of a result (record 0078 item 12, S15 Part S) ----
        // `cerastes_string(r)`: the string of the result `a` is the rest of the string of the parameter `b`.  A Bool that claims nothing of its own and is no permission: the ordering
        // `s <= r && r <= s + cerastes_strlen(s)` in the same chain places `r`, and `s`'s atom says where the first zero stands, so the lowering writes `true`.  `a` the `Result`, `b` a
        // `Formal` of the same character pointer type.  Set by the encoder's atom reader for a result binder; check_program (`result_string_rules`) accepts it only in the positions item 12
        // names, in an `ensures`.
        StrResult,
        // `cerastes_strlen(r)` of the result `a`, `ghost(b) - (offset_of(a) - offset_of(b))`: what is left of the string of `b` from `a` on (never C's `a - b`, which has rows).  Type: size_t's.
        // `a` the `Result`, `b` a `Formal`, as StrResult's.  A node of its own, because every reader of `StrLen` takes `a->index` of a `Formal`.  Set by the encoder's `cerastes_strlen`
        // reader for a result binder; check_program accepts it only in an `ensures`, in the chain of a `StrResult` over the same `b` and behind it.
        StrRest
    };
    Kind kind {Kind::Const};
    Type type; // the type of the value (Void only for a Call of a void function)
    SrcLoc loc;
    std::string value;            // Const
    const Var* var {nullptr};     // Local
    int index {0};                // Formal
    UnaryOp uop {UnaryOp::Neg};   // Unary
    BinaryOp bop {BinaryOp::Add}; // Binary
    const Expr* a {nullptr};
    const Expr* b {nullptr};
    const Expr* c {nullptr};
    bool explicit_cast {false}; // Convert
    // How the program spells this node's type (a C/C++ type name such as "signed char" or "unsigned short"),
    // for messages only; empty means "use type.str()".  IntTypes are interned by shape, so the spelling the
    // user wrote lives here: set it on Convert nodes and on constants where it helps (Builder::spelled).
    std::string c_type_name;
    // The source spelling of this node for messages (decision 0032 item 6): `p` on a pointer Local, `&x` on an AddrOf, `*p` on a Deref
    // (Builder::deref derives it from the operand's when that has one).  Optional: empty means "unknown" and the lowering words the
    // message without the name.  It never affects the verification.  Set it with Builder::text.
    std::string c_text;
    // MemberAddr only (decision 0045 item 12): `c_text` ("&" + the place) is the user's own spelling of a place reached through a load or a pointer leaf
    // (`&p->q->x`), and `place_text`/`member_place` return it instead of rebuilding `(p->q)->x`.  Set by the encoder for the new places only: every load-free place
    // and every place of code keeps member_place's text (existing position maps must not change).
    bool user_spelling {false};
    const Function* callee {nullptr}; // Call, Apply
    std::vector<const Expr*> args;    // Call, Apply: already converted to the parameter types
    AtomKind atom {AtomKind::Owns};   // Atom
    int amount {-1};                  // Atom: the number of the atom's ghost amount (see Kind::Atom)
    bool yields_old {false};          // AssignE, StoreE: the value is the old value `b` (x++, x--), not the new one
    const Global* global {nullptr};   // GlobalAddr (decision 0041): the global; owned by the Program
    const Literal* literal {nullptr}; // LiteralAddr (record 0075 item 8): the literal; owned by the Program
    // Atom: added by the encoder for a `static` local (decision 0041 item 12), not written by the user: an Owns of a
    // GlobalAddr whose global has an `owner`; messages say "the `static` local `s` of `f`"; or (decision 0052 item 2,
    // question 159) the merged borrow of an
    // `owning` pointer parameter: an Owns of the parameter's Formal in the `requires` and the `ensures`
    bool implicit_atom {false};
    // OwnsBlock: spelled `cerastes_owns_vlibc_block` (decision 0052 item 7): the block is vlibc's (its token's value is
    // `false`, decision 0050 item 3), not the platform's.
    bool vlibc_block {false};
    // OwnsBlock with a count `b` only (record 0075 item 16, M4.6 Part H): `calloc`'s counted view.  The block's `Uninit` lines, then ONE quantified zero line over `[0, n)`: every cell's flag set and its value 0.
    bool zero_line {false};
    // Forall, Bound (record 0061 item 5): the bound variable's id (a Bound and a ForallArg name the Forall that binds them by this id; quantifiers do not nest, so two quantifiers may share an id) and,
    // for Forall, its integer type (a Bound's `type` is the same) and `f`'s name (messages only).
    int bound_id {-1};
    const IntType* bound_type {nullptr};
    std::string forall_name;
    // ForallArg: the index into its Forall's `args` (record 0061 item 3).  A Forall's own `args` are the encoded trailing arguments of `forall(f, ...)`,
    // each evaluated once at the site, outside the binder, in `f`'s parameter order after the bound variable.
    int arg_index {-1};
    // ElemAddr only (record 0065 item 2): how the offset `b` is applied to the base `a` (see ElemForm); `Subscript` for every other node
    ElemForm elem_form {ElemForm::Subscript};
    // SeqLen only (record 0074 item 6): the reader says that the length stands in an EXACT position, an operand of a comparison or a measure; the lowering then writes no `conversion` row
    // ("the length fits `size_t`") for it, and check_program verifies the position positively (an exact length anywhere else is an error).  False (every other node, and every
    // length the reader does not place): the lowering writes the row, so a wrong `false` is a false alarm, never an unsound verification.
    bool len_exact {false};
    // Atom of kind OwnsRange or ReadsRange only (record 0075 items 3 and 5): `cerastes_owns_string(p)` / `cerastes_string(p)`.  `a` the pointer `Formal`, `b` exactly
    // `Binary(Add, StrLen(a), Const "1")` of size_t's type, `c` null (Builder::string_atom).  Inside the body the atom IS the range `(p, sl + 1)` for every rule of records 0060, 0061 and 0065
    bool string_atom {false};
    // Call only (record 0075 item 6): one entry per parameter of the callee that holds a string atom in its `requires` (`string_params`), in parameter order; empty for a call of any other function
    std::vector<StrArg> str_args;
};

// ---- statements ------------------------------------------------------------------------------------------------

// A contract or invariant clause: a Bool expression and the position of the clause (the position a
// postcondition or invariant failure is reported at, and the note of a precondition failure).
struct Clause
{
    const Expr* expr {nullptr};
    SrcLoc loc;
    // The equalities the encoder spliced into this clause (decision 0058 item 2, `cerastes::not_invalidating`), as written (`p->q == old(p->q)`), joined
    // by " and "; empty for a clause that is as written.  A postcondition failure of the clause says it holds them.
    std::string added {};
    // The parameters (indexes into Function::params) whose `not_invalidating` marker the spliced equalities are for (decision 0058 item 2, audit round 2 N2); the
    // postcondition message names them.  Empty: the message falls back to the first marked parameter.
    std::vector<int> added_params {};
    // Record 0075 item 17: set by Builder::give_entry_args on the one synthetic clause `reads_range(argv, argc + 1)` of the entry `main(int argc, char **argv)`, and by nothing else.  The clause is
    // never printed as a method `requires` (the entry's rows are program_start's); every rule that reads `requires_` names it by this field, never by its shape alone.
    bool entry_args {false};
    // Record 0076 items 5 and 6: the dispatcher's one `requires` entry `fp != NULL` (`fp` its last parameter).  Its row at a call is `null-dereference`.  Only on a
    // function with `fn_dispatch` set (check_program).
    bool fn_nonnull {false};
};

// The shape of a loop statement (decision 0014 items 4 and 5).
//  While:   `while (c) { body; step }`; the invariants hold wherever C evaluates `c`.
//  DoWhile: `do { body } while (c)`; the invariants hold at the start of every iteration; `c` is evaluated after the body
//           (and after each `continue`), is encoded for its obligations and may contain no call.
//  DoOnce:  `do { body } while (c)` where `c` is a constant zero: the body runs once, no iteration follows another, and no
//           measure is required; lowered as straight-line code.
enum class LoopForm
{
    While,
    DoWhile,
    DoOnce
};

struct Stmt;

// Record 0077 item 11: a loop's `CERASTES_KEEPS(when, then)` as the encoder reads it.  `when` and `then` are Bool expressions over applications `g(v)` of getters of the walked predicate
// (`g`'s `requires` exactly one instance of it over its one parameter; `v` the walking pointer, a `Local`) and over getter-free parts.  `ghosts` lists, in the order of reading (`when`
// first), each maximal getter-free part that is no `Const`: a node of `when` or of `then`, the part `k` being `w_g<k>` (entry) and `w_n<k>` (step).  `whole`: the `Apply` nodes of `then`
// written under `cerastes_whole`.  Accepted by check_program on a kept walk over a user's predicate alone (`KeptWalk::user_predicate`, `keeps_clause`), which lowering writes as a magic wand.
struct KeepsClause
{
    const Expr* when {nullptr};
    const Expr* then {nullptr};
    std::vector<const Expr*> ghosts;
    std::vector<const Expr*> whole;
    // the attribute
    SrcLoc loc;
};

// Record 0077 items 5 and 7: one thing the lowering writes before a jump that leaves a kept walk's loop, or passes its give-back place
struct KeptAction
{
    enum class Kind
    {
        // the step of `walk`: [K1] the fold on demand over the cursor, item 5's blocks and rows, the `package`, then `w_c := v`
        Step,
        // the give-back `G` of `walk`
        GiveBack
    };
    Kind kind {Kind::Step};
    // the loop statement of the kept walk
    const Stmt* walk {nullptr};
    bool operator==(const KeptAction&) const = default;
};

struct Stmt
{
    enum class Kind
    {
        // `var` = `expr` (the type of `expr` is the type of `var`); `expr == nullptr`: declared WITHOUT an initializer,
        // so `var` holds no value until an Assign gives it one (decision 0019: reading it before is an `uninitialized`
        // error)
        Decl,
        Assign,   // `var` = `expr` (same type)
        ExprStmt, // evaluate `expr` (a call, a discarded value, a `(void)e`): only its obligations and effects count
        If,       // if (`expr`) then_body [else else_body]; either body may be null
        // a loop (see `form`): while (`expr`) invariants body [step]; `expr` may have calls and side effects (decisions
        // 0020, 0021), except a `DoOnce` condition (check.h)
        While,
        Return, // return [`expr`]: expr's type is the function's return type, absent iff the function is void
        Check,  // check(`expr`): a Bool, asserted (category `check`)
        Block,  // `stmts`
        Switch, // switch (`expr`) body; `expr` is the (promoted) controlling Int expression, `body` a Block; `jump_id`
        // a `case value:` / `default:` marker inside a Switch's own body Block: `expr` is the value (an Int Const of
        // the scrutinee's type) or null for `default`
        Case,
        Break,    // break: leaves the loop or switch whose `jump_id` is `jump_id`
        Continue, // continue: goes to the end of the iteration of the loop whose `jump_id` is `jump_id`
        Goto,     // goto: a user `goto` to the Label whose `jump_id` is `jump_id` (decision 0015 item 2; goto_problems)
        Label,    // a user label `label_name:` with id `jump_id` (a direct statement of a Block)
        // `*addr = expr` (decision 0032): a write through a pointer.  `addr` is a Ptr expression, `expr` has the
        // pointee's type.  The two are unsequenced operands (sequence_problems).  `*p op= e`, `++*p` and `(*p)--` are
        // Stores whose `expr` reads a Deref that SHARES the `addr` node (Builder::compound_store, inc_dec_store): the
        // lowering evaluates the pointer once.  The target's spelling for messages is "*" + addr->c_text.
        Store,
        // ---- arrays inside structures and in static storage (decision 0063 items 4, 6 and 13; appended, M4.5e1e1 part A: built by Builder, refused by check_program) ----
        // `addr` is the address of an array (a `MemberAddr` of an array member, a `GlobalAddr` of an array global, an `AddrOf` of an array local: a pointer to an
        // array type): every element of the array becomes zero (`false`, null), and every flag is set: C's static-storage fill of the elements an initializer does not write.
        // The written elements follow as ordinary Stores to `ElemAddr` of the same address.  (Var::zero_filled stays the declaration form of an array local.)
        ArrayZero,
        // `addr` is the DESTINATION array's address and `expr` the SOURCE array's, both pointers to the same array type (`Ptr(Array(T, N))`): every element
        // of the destination takes the source's value and its flag is set.  The whole-structure copy's array leaf (item 13); the lowering checks the source's
        // permission and flags and the destination's permission first, and does nothing when source and destination are one object.
        ArrayCopy,
        // ---- fold and unfold of a read predicate's instance (record 0069 items 2 and 6; appended, M4.5f1 Part A) ----
        // `expr` is the `Expr::Kind::Instance` (so `stmt_touches` and `writes_in`, which look at `expr`, see it) over a pointer variable (a `Local` that is not
        // address-taken, not marked, not owning).  `Fold`: the block's atom the predicate stands for becomes the instance; `Unfold`: the converse.  Allowed anywhere in a function
        // with a statement body, loops included (record 0070 item 11: a loop that holds one is a predicate loop); the rows are the lowering's (record 0069 item 6).
        Fold,
        Unfold,
        // ---- ghost code (record 0074 items 13 (b) and 15; appended, M4.5f3 Part G) ----
        // `var` (a ghost local: Var::ghost) = `expr`, an annotation expression of the type of `var` (checked as a `check`'s is, drawing its rows at its nodes' positions).  GhostDecl declares `var`,
        // always with its initializer, in scope to the end of the Block it is a direct statement of; GhostAssign assigns it.  Both write `var` and nothing else; in a loop a GhostAssign is a write of the
        // loop, like an Assign's (scan_assigned).  Both stand only as a direct statement of a Block (check_program).
        GhostDecl,
        GhostAssign,
        // ---- a lemma call (record 0074 items 16 and 18; appended, M4.5f3 Part L) ----
        // `expr` is an `Expr::Kind::Call` (type void) of a lemma (`Function::lemma`); each argument is an annotation expression of exactly the parameter's type (a pointer argument a `Null` or an unmarked pointer
        // `Local`).  It stands only as a direct statement of a Block in a verified function (an ordinary function's body or a lemma's).  Lowered as the method call of an ordinary call, with the callee's
        // `requires` as rows at the statement's line.  `var` is null.
        GhostCall,
        // ---- a kept walk's give-back (record 0077 item 7; appended, S14) ----
        // `G` of the kept walk whose loop is `walk`.  No `var`, `expr`, `addr` or child.  A direct statement of a Block, inserted by `place_give_backs` alone (check_program compares).
        GiveBack
    };
    Kind kind {Kind::Block};
    SrcLoc loc;
    const Var* var {nullptr};   // Decl, Assign
    const Expr* expr {nullptr}; // see Kind (ArrayCopy: the source array's address; Fold, Unfold: the Instance)
    const Expr* addr {
        nullptr}; // Store: the pointer written through; ArrayZero: the array's address; ArrayCopy: the destination array's address
    SrcLoc end_loc; // Block: the closing brace (decision 0032 item 8: where leaving the block's scope is reported);
                    // required (known) by check_program on a Block that declares a cell; unknown elsewhere is fine
    const Stmt* then_body {nullptr}; // If
    const Stmt* else_body {nullptr}; // If
    std::vector<Clause> invariants;  // While: the user's `invariant` clauses, in order
    std::vector<Clause> measure;     // While: the termination measure (`decreases`, decision 0013): one or more Int
                                     // expressions, compared lexicographically; required (check.h)
    const Stmt* body {nullptr};      // While
    std::vector<const Stmt*> stmts;  // Block
    LoopForm form {LoopForm::While}; // While
    // While: a `for` loop's increment (an Assign or ExprStmt, or a Block of them: a discarded comma `i++, j--`), run
    // after the body and after each `continue`; may be null
    const Stmt* step {nullptr};
    // While: the position of the loop's keyword (`while`, `do`, `for`), the same line in both modes: `loc` is the statement's own position, which C++ puts at
    // the first attribute (`CERASTES_INVARIANT(...)` on a line of its own).  Set by the encoder (Builder::with_keyword_loc); unknown (line 0) when a program is
    // built without it (the VIR self-tests): use `loc` then.  Rows that must report one line in both modes (decision 0059 item 8's array rows) use it.
    SrcLoc keyword_loc;
    int jump_id {0};          // While, Switch: this construct's id (> 0 when a Break or Continue may name it;
                              // unique within a Function, Builder::jump_id()); Break, Continue, Goto: the target's id;
                              // Label: its own id
    std::string label_name;   // Label: the user's name
    bool from_assert {false}; // Check: written as C's `assert(e)`: `expr` is typed like code (calls allowed) and a
                              // failure says `assert` (decision 0015 item 6)
    std::string folded;       // Case (not default): the front end's value of the label, a decimal Int literal of the
    // scrutinee's type; the dispatch compares with it and a prologue guard proves `expr` equals
    // it (decision 0017 item 5).  Empty for `default`.
    // Fold, Unfold: cerastes inserted the statement (record 0071 item 6: the `unfold` before a statement that dereferences a list node), the user did not write it.  Only an `unfold` of a list instance
    // over a pointer variable is admitted (check_program); it is lowered as a guarded `unfold` with no row (item 6), and every rule keyed on a `fold` or an `unfold` statement sees it as a written one.
    bool inserted {false};
    // Unfold with `inserted` only (record 0077 item 10): one of the first statements of the body Block of a kept walk, lowered at the top of each iteration BEFORE the loop's test (after `w_p := v`)
    bool at_head {false};
    // Unfold with `inserted` over a CHAIN of links only (record 0073 item 19): the condition `C` under which the source statement behind it uses the chain.  The lowering writes it, without rows, as the
    // first conjunct of item 18's guard.  Null: none, item 18's guard byte for byte.  An `Expr` of the shapes of `chain_condition`, over locals that the statements of the range below do not write.
    const Expr* when {nullptr};
    // with `when`: how many sibling statements right behind this one, in the same statement list, belong to the same source statement (the other inserted `unfold`s of the run behind it count too)
    int when_extent {0};
    // with `when`: the last of these statements (an `If`, a `Switch`) counts by its controlling expression only
    bool when_head_only {false};
    // If only, record 0076 item 5: a branch of a dispatcher (`fp == f` for the implementer `fn_impl`).  While `then_body` is lowered every map entry but an `internal` one gets
    // the category `function-type`, the position `fn_site` (the implementer's first conversion to the type) and a message that names `fn_impl` and the type.
    const Function* fn_impl {nullptr};
    SrcLoc fn_site;
    // While: the loop's `CERASTES_KEEPS` (record 0077 item 11)
    std::optional<KeepsClause> keeps;
    // GiveBack: the loop statement of its kept walk
    const Stmt* walk {nullptr};
    // Break, Continue and Return only (record 0077 items 5 and 7): what the lowering writes before the jump, in execution order (innermost first), set by `place_give_backs`
    std::vector<KeptAction> kept_actions;
    // Record 0078 item 2: the frozen local whose initialization ends with this statement: after it the variable's cells are held at the const share (Builder::with_freezes).
    // A direct statement of the Block that declares the variable: its Decl, or a Store, ArrayZero or ArrayCopy into it.  Null: none.  A parameter's copy has no such statement.
    const Var* freezes {nullptr};
};

// ---- functions and programs ----------------------------------------------------------------------------------

struct Var
{
    int id {0};       // unique within its function
    std::string name; // the C/C++ name (for messages and generated identifiers)
    // Bool, Int, a pointer or (decision 0043 item 4) a struct: a struct local is ALWAYS a cell (`address_taken`, set by
    // the
    Type type;
    // encoder; check_program refuses a struct Var without it), declared without an initializer (`Decl` with a null `expr`: its
    // leaves are written by Stores, initializers and copies being expanded by the encoder); `AddrOf` of it is the slot
    SrcLoc loc;                 // the declaration
    std::string c_type_name;    // the C/C++ spelling of the type, for messages (empty: use type.str())
    bool is_param_copy {false}; // the local copy of a parameter (0012 item 2)
    // The hidden object of a compound literal `&(T){...}` (decision 0044 item 7): a cell the encoder declares at the start of the block that holds the literal and
    // writes with a StoreE inside the expression `Comma(StoreE(&cl, value), &cl)`.  `name` is how messages spell the literal (`(struct S){...}`), never an internal
    // name.  check_program admits a struct StoreE only at such a variable, with an Aggregate, as the discarded left operand of a Comma.
    bool compound_literal {false};
    int param_index {-1}; // for a parameter copy
    // The program takes this variable's address (EDG's `address_taken`, decision 0032 item 4): the variable is a CELL, an object in a
    // one-slot block that a pointer may reach.  Set with Function::mark_address_taken.  Assign, Decl and AssignE of it keep their kinds (the
    // lowering dispatches on the flag; an AssignE of a cell is accepted from decision 0039 item 2).  A pointer variable may be a cell too
    // (decision 0040 item 2: its field is the pointer-typed `v_ptr_...`).  On a PARAMETER COPY (decision 0037 item 4) the flag is accepted
    // (a scalar or a pointer parameter): the copy is allocated as a one-slot block at entry and holds the formal's value; the body's scope exit
    // releases it; contracts keep reading the Formal.
    bool address_taken {false};
    // `[[cerastes::owning]]` on an automatic pointer local (decision 0052 item 3): the variable owns the block it
    // points to (the value rule, the scope-exit and reassignment rows, the loop place on its current value).  The
    // encoder sets it, on the Var that new_local returns, only on a pointer variable that is neither address-taken nor
    // a parameter copy nor a compound literal, of a pointer-to-object type that is not `void *` and not a pointer to a
    // `volatile` type or to a row of `const` elements (record 0078 item 3); check_program refuses any other Var with it (of what the VIR types show).
    bool owning {false};
    // `[[cerastes::ref_to_uninit]]` on this owning pointer local (decision 0058 item 4, question 202): its pointee may hold no value, so the closure over the pointee's
    // owning fields closes nothing (flags unknown); set by the encoder beside `owning`
    bool ref_to_uninit {false};
    // An array local (decision 0059 item 3, M4.5e1a part B): its braced initializer does not write all N elements, so its `Decl` fills the block with C's
    // static-storage zero first (every element zero, `false` or null, and every flag set) and the written elements follow as ordinary Stores to
    // `ElemAddr(AddrOf(a), k)`.  Only an array Var may have it; check_program refuses any other.  Without it the declaration leaves every flag unset.
    bool zero_filled {false};
    // A ghost local (record 0074 item 15, Part G): of an integer or sequence type, declared by a GhostDecl, written by GhostAssigns, named only by ghost statements and by annotation expressions (a `check`, a
    // loop invariant), never by code.  Set only by Function::new_ghost_local; check_program refuses a code use of it.
    bool ghost {false};
    // Record 0078 item 2: a `const` object held as a cell.  From the end of its initialization (Stmt::freezes; a parameter's copy: right after the copy-in) the lowering holds its
    // cells at the const share `write / 2`.  Only on a cell (`address_taken`).  Set with Function::mark_frozen; check_program's frozen_rules states the shapes.
    bool frozen {false};
    // Record 0078 item 10: the object is not `const` as a whole, but its type has a `const` leaf: the freeze gives up half of its `const` leaves only, the others stay at `write`.  Only with
    // `frozen` and has_const_leaf(type); a reader that does not look at it holds every leaf at the half, which asks for less and never more.
    bool frozen_members {false};
};

// A named constant (decision 0017): a file-scope `const` object (global), or a `const` local of a function that a case
// value names.  Its uses are literals holding `value`; `init` is the initializer as written, checked in the prologue of
// every method (obligations, then an internal guard that it equals `value`).
//
// A static assertion (decision 0024 item 2) is the same record with `kind` StaticAssertion: `type` is Bool, `init` is the
// condition as written as a closed Bool expression, `value` is "1" (EDG accepted the assertion, so its condition is true; the
// encoder's perturbation hook may set it to "0" so that the guard fails, 0017 item 9), and the
// prologue checks the condition's obligations at their own positions, then an internal guard that it holds.  Add one with
// Program::add_static_assertion / Function::add_local_static_assertion; the list order is the order of the prologue.
struct NamedConst
{
    enum class Kind
    {
        Constant,        // a `const` object (the default: every existing construction)
        StaticAssertion, // a `static_assert` / `_Static_assert` (decision 0024)
    };
    int id {0};                 // unique within its list
    std::string c_name;         // the C/C++ name (messages and the Viper comment)
    Type type;                  // Bool or Int
    SrcLoc loc;                 // the declaration (the guard's position)
    const Expr* init {nullptr}; // the initializer as written: call-free, no Local/Result/Formal/Old, exactly `type`;
                                // null for C's tentative definition (value "0"): nothing is checked
    std::string value;          // the front end's value, a decimal literal of `type` ("0"/"1" for Bool)
    Kind kind {Kind::Constant}; // appended with a default: every existing construction is unchanged
};

// A mutable global variable or a `static` local (decision 0041 items 2-5, 12): one block of the program, named by a `unique` 0-ary Viper function
// `GB_...(): Block`, its cell `loc(GB_g(), 0)`.  It is not a `Var` (a Var's id is unique per function only); it is reached through
// `Expr::Kind::GlobalAddr`.  Created with Program::add_global, in declaration order (the order of `program_start`'s rows and of the prelude); the
// initial-value fields are filled by the encoder after every global exists (an `&h` initializer may name a later global).
enum class GlobalInit
{
    Value,
    Null,
    Addr,
    Unknown
};

// The initial value of one leaf of a struct global (decision 0044 item 8): the same four kinds as a scalar global's, with the fields each names.  `kind`
// and the fields it names are read as Global's own are (Global::Init); `loc` is the leaf's position (the initializer element, or the global when
// the leaf has none), unknown means the global's.
//
// An ARRAY (decision 0063 items 4 and 9; M4.5e1e1 part A: representable, refused by check_program): the initial values of an array of scalars, of a global (Global::elems)
// or of a struct global's array leaf (GlobalLeaf::elems), are the LISTED PREFIX, one GlobalLeaf per written element in index order from 0 (each with its own kind,
// `init` and position: a constant, null, an address, or unknown), and the REST of the array: `ArrayRest::Zero` (C's static zero fill: every element past the prefix is
// 0, `false` or null; the known case) or `ArrayRest::Unknown` (no element past the prefix is known, each is initialized and in range, `WF` for a pointer; the linkage and
// escape cases of item 9).  When `rest` is Unknown the listed elements need not be known either: each says so by its own kind.
enum class ArrayRest
{
    Zero,
    Unknown
};

struct GlobalLeaf
{
    GlobalInit kind {GlobalInit::Value};
    // Value, Unknown: the element as written (closed, call-free, exactly the leaf's type), or null
    const Expr* init {nullptr};
    std::string value {"0"};        // Value: EDG's value, a decimal literal of the leaf's type ("0"/"1" for bool)
    const Global* target {nullptr}; // Addr: another Global of the program
    SrcLoc loc;
    // an array leaf of a struct global (object view; the fields above are then unused): the listed prefix, and what the rest is (see ArrayRest)
    std::vector<GlobalLeaf> elems;
    ArrayRest rest {ArrayRest::Zero};
    // decision 0064 item 9 (Part C2): an ELEMENT of an array of structures (an entry of `elems`, the fields above then unused): one entry per leaf of the element structure in
    // struct_object_leaves order (every leaf, the ones its braced list leaves out as zero; every leaf Unknown when the array's rest is unknown)
    std::vector<GlobalLeaf> leaves;
};

struct Global
{
    // The value the global has when the program starts (decision 0041 item 3), for the trusted `program_start`.
    //  Value:   a bool or an integer (also an enumeration): `value`, EDG's value (a decimal literal of `type`, "0"/"1" for bool; "0" for a tentative
    //           definition and for a definition with no initializer), and `init`, the initializer as written (checked in every method's prologue
    //           like a named constant's, 0017 item 4: closed, call-free, exactly `type`; null: nothing to check).
    //  Null:    a pointer whose value is null (no initializer, or a null constant).
    //  Addr:    a pointer whose value is `&target` (`target`: another Global of the program, `type` = Ptr(target->type)).
    //  Unknown: initialized and in range (`WF` for a pointer) but not known: external linkage in C++, the transitive escape, a C tentative definition
    //           (question 84).  `init` may still hold the initializer as written (a bool, integer or enumeration): the prologue checks its obligations
    //           like a Value global's, with no guard against a value; `program_start` states the range only.
    using Init = GlobalInit;
    int id {0};         // the index in Program::globals(); unique in the Program; part of the Viper name
    std::string c_name; // the C/C++ name as messages say it (`g`, `count`, `ns::g`)
    // Bool, Int (an enumeration included), an accepted pointer or (decision 0044 item 8) a struct of the Program; from decision 0063 item 4 also an Array of scalars
    // (representable, refused by check_program until part B)
    Type type;
    SrcLoc loc; // the defining declaration (the position of its `program_start` row)
    // a `static` local: the function whose body names it (decision 0041 item 12); null for a file/namespace-scope
    // global
    const Function* owner {nullptr};
    Init init_kind {Init::Value};
    const Expr* init {nullptr};     // Init::Value: the initializer as written, or null
    std::string value {"0"};        // Init::Value: EDG's value
    const Global* target {nullptr}; // Init::Addr
    std::string c_type_name;        // the C/C++ spelling of the type, for messages (empty: use type.str())
    // A STRUCT global (decision 0044 item 8): one entry per leaf of the struct in struct_object_leaves order (depth first; an array member one array leaf, decision 0063 item 4), each with its own initial value; the
    // scalar fields above (`init_kind`, `init`, `value`, `target`) are then unused (check_program: `init` and `target` null).  Empty for every other global.
    std::vector<GlobalLeaf> leaves;
    // An ARRAY global (decision 0063 items 4 and 9): `type` is an Array of scalars; `elems` is the listed prefix of its initial values, one entry per written
    // element in index order, and `rest` what the elements past it are (see ArrayRest); the scalar fields above (`init_kind`, `init`, `value`, `target`) and
    // `leaves` are then unused.  Empty and Zero for every other global.
    std::vector<GlobalLeaf> elems;
    ArrayRest rest {ArrayRest::Zero};
    // `[[cerastes::owning]]` and `[[cerastes::ref_to_uninit]]` on this pointer global or `static` local (decision 0054 item 5; the encoder sets them, on a
    // mutable pointer-to-object variable that is not `void *`, a pointer to a function, to a `volatile` type or to a row of `const` elements, whose every declaration carries
    // the attribute and whose initializer is absent or null).  `owning`: the variable owns the heap block it points to, so every `owns(g)` of it in a
    // contract is followed by the block site `g == NULL || owns_block(g)` (the deep atom, which the encoder adds), `main` holds it from `program_start`
    // with no block, and `main`'s leak row exempts it.  `ref_to_uninit`: the plain mode of the deep atom becomes the marked mode (flags unknown); under
    // `--strict-init` the encoder checks its stores.
    bool owning {false};
    bool ref_to_uninit {false};
    // Record 0075 item 11 (b) (M4.6 Part C2): a `const` array of integers or characters with an initializer, global or `static` local, is a READ-ONLY BLOCK: a `GB_` block like any array global's (unique,
    // its facts the global facts), whose cells, flags and liveness `program_start` hands the program at `write / 2` (never more), and which every function that names it, in its body or its annotations, or
    // calls one that does, holds as an implicit read GROUP (the rows of program_start, no ghost amount, no atom).  The encoder sets it exactly once, after the gate; plain data.  Record 0078 item 4: a
    // `const` SCALAR of static storage whose address is taken (a bool, an integer, an enumeration or a pointer to a function) is such a block of one cell, with the scalar fields above (`init_kind`
    // Value, `value`, `init`).  Record 0078 item 5: a `const` STRUCTURE of static storage is such a block, with `leaves` (one per struct_object_leaves leaf, every value known).  Record 0078 item 7: an
    // array is such a block when its element is a cell (a bool, an integer, an enumeration, a pointer), a row of cells or an element structure (cells and one-dimensional arrays of cells, no array of
    // pointers to functions), and a structure's array member may be any of the three (no pointers to functions); a pointer cell is null or the address of a global that is not read-only.  check_program
    // (K1 to K13) refuses everything else, an array of three or more dimensions included, and every use that could write the block or let its address leave the positions of K2.
    bool read_only {false};

    bool is_static_local() const
    {
        return owner != nullptr;
    }
    // The Viper name of the block constant: `GB_<name>__<id>` for a global, `GB_<function>__<name>__<id>` for a `static` local, with every character
    // that is not a letter, digit or underscore of `c_name` and the function's name written `_` (the id keeps the names distinct).  Always a valid
    // Viper identifier and unique in the Program.
    std::string viper_name() const;
};

// P4222's initialization markers on a pointer parameter (decision 0042 item 4).  `RefToUninit`: the pointee need not have a value on entry
// (`[[cerastes::ref_to_uninit]]`); `MustInit`: the same, and it has one on return (`[[cerastes::must_init]]`).  Either needs an `owns(*p)` atom
// in the `requires`, and MustInit one in the `ensures` as well (check_program repeats the rule as a backstop; the encoder reports it first).
enum class InitMarker
{
    None,
    RefToUninit,
    MustInit
};

// Which allocator a heap view belongs to (decision 0050 item 3, M4.5d2v): the platform's (`malloc`, `calloc`, `free`: the standard names) or vlibc's own
// (`vlibc_malloc` and the rest: a `vlibc_` name).  Set by the encoder from the routine's name class, on the typed views of allocations and deallocations only.
enum class Allocator
{
    Platform,
    Vlibc
};

struct Param
{
    std::string name; // may be empty (unnamed parameter)
    // Bool, Int, a pointer to one of them (decision 0037 item 2) or, by value, a struct of the Program (decision 0044
    // item 3)
    Type type;
    SrcLoc loc;
    std::string c_type_name; // the C/C++ spelling of the type, for messages (empty: use type.str())
    // `T *restrict p`: cerastes does not model `restrict` (decision 0064 item 19, question 326).  The encoder refuses a function that has such a parameter, and check_program
    // refuses any parameter that carries the flag, as a backstop.
    bool is_restrict {false};
    // `[[cerastes::ref_to_uninit]]` / `[[cerastes::must_init]]` on a pointer parameter (decision 0042 item 4).  Set by the encoder before the
    // contract is read, so a written read of the pointee is rejected there.
    InitMarker init {InitMarker::None};
    // `[[cerastes::not_invalidating]]` on a pointer parameter (decision 0058 item 2): the contract returns everything it takes through the parameter and
    // keeps every pointer on the way to it.  Not an initialization marker, so separate from `init`.  Set by the encoder before the contract is read.
    bool not_invalidating {false};
    // Record 0078 item 2: the parameter's copy is a frozen cell (equal to its Var's `frozen`; Function::mark_frozen sets both).
    bool frozen {false};
    // Record 0078 item 10: equal to its Var's `frozen_members`
    bool frozen_members {false};
};

// ---- function types (record 0076 items 1, 2 and 5) --------------------------------------------------------------

// A function type K, owned by the Program and compared by identity, never by shape: two K with one signature are two types (the encoder interns plain types by
// signature; record 0076 item 1).  A pointer to K is `Type::integer(value_type)`.
struct FnType
{
    int id {0};         // <k>: 1, 2, ... in the order of creation; the stems `fnptr_call_<k>` and `fnptr_ext_<k>`
    std::string c_name; // K as a message names it (`int (int)`; from Part B the typedef's name)
    SrcLoc loc;         // where the type is first spelled
    Type ret {Type::void_type()}; // K's signature, without the pointer
    std::vector<Param> params;
    const IntType* value_type {nullptr}; // the IntType (is_fn) of a pointer to K
    // K is a contract type (record 0076 item 1; Part B): the dispatcher and the trusted method carry its clauses, the same in both.  False for a plain type, whose contract is empty.
    bool contracted {false};
    struct Implementer
    {
        const Function* f {nullptr};
        int number {0}; // Program::fn_convert's number of `f`
        SrcLoc site;    // the first conversion to K in source order
    };
    std::vector<Implementer>
        implementers; // in the order of the first registration; the dispatcher has one branch for each, in this order
    Function* call {nullptr}; // the dispatcher `fnptr_call_<k>` (null: K has no implementer and no call)
    Function* ext {nullptr};  // the trusted method `fnptr_ext_<k>` for a function this unit did not convert
};

// Record 0070 items 1 to 3 (M4.5f2): the body of a read predicate as data (never derived from the parameter's type: trap 1).  The body's block atom stays the predicate's
// one `requires_` clause (record 0069 item 2); this holds the rest: the guard, the nested instance and the value clauses.  `plain()` is 0069's shape.  The invariants (check.cpp
// `predicate_rules` states and checks each) are in build/m4.5f2/s1/vir-predicate-body.md.
struct PredicateBody
{
    // set by the reader (the encoder's step 2) once the body has been read: an unfilled `pbody` reads as 0069's shape, so a predicate whose data was never filled would silently be taken for
    // one.  check_program and every lowering site refuse a predicate whose flag is unset (audit A1, finding 1)
    bool shaped {false};
    // the guard `p == NULL || (...)` (item 1): the predicate is NULLABLE; its body holds nothing for `p == NULL`
    bool nullable {false};
    // One nested unit `Q(p->m)` per LINK of the body, in ascending member order (record 0070 item 1; record 0073 items 1 and 2).  A user's predicate has at most one (check_program refuses more:
    // question 565); a node predicate has one per link of its node (record 0073 item 2): one for a list node, several for a tree, each callee the node predicate of the link's pointee (the predicate itself for a link to its own type; Part C: another node's).
    struct Link
    {
        const Function* callee {
            nullptr}; // Q: a read predicate of the program, `*this` predicate itself (a self-loop) included; it may stand LATER in `Program::functions()`
        int member {
            -1}; // the link `m`: the index of a member of the structure the parameter points to, of pointer type to Q's parameter's structure
        std::string member_name; // for messages
        SrcLoc loc;              // the nested call in the body
        std::string text;        // its spelling (`nodes(p->next)`) for the rows of a `fold`
    };
    std::vector<Link> links;
    // Record 0073 item 2 (Part P): one payload per owning member of a node that is not a link, its pointee one integer type or a plain structure (`vir::node_payloads`).  `member` indexes
    // `StructType::members`; `links` and `payloads` are each ascending by member and disjoint, and the body merges them by member index.  Empty for a user's predicate (question 565: M8);
    // check_program (`list_predicate_rules`) requires a node predicate's payloads to be exactly its node's.
    struct Payload
    {
        int member {-1};
        std::string member_name; // for messages
        SrcLoc loc;
        Type pointee; // the pointee type of the owning member
    };
    std::vector<Payload> payloads;
    // the value clauses, in source order (item 1): `lhs op rhs`, each operand an integer constant or an `Apply` of a getter of the one link's callee to the link read
    // `Deref(MemberAddr(Formal 0, the link's member))`, C's conversions (widening only) already applied; `check.cpp` `value_clause_rules` states each rule
    struct ValueClause
    {
        BinaryOp op {BinaryOp::Lt};
        const Expr* lhs {nullptr};
        const Expr* rhs {nullptr};
        SrcLoc loc;       // the clause (the note of its `fold` row)
        std::string text; // its spelling (`nodes_count(n->next) < INT_MAX`)
    };
    std::vector<ValueClause> clauses;
    // Record 0076 items 9 and 24 (question 722 (b), 740): the clauses `p->m != NULL`, `== NULL`, `== f` and `!= f` over the parameter's OWN members of pointer-to-function type, in source
    // order, one per member at most.  Data only: the condition is `the cell of member `m` <op> 0 or f's number`, so there is no expression to walk, and no walker of `clauses` (which hold
    // getter applications over the nested instance) changes meaning.
    // They are lowered in the Viper predicate after the getter clauses, and owed at a `fold` by a row of their own.  `plain()` does not count them: a predicate with only these is, for every
    // position that asks for a plain one, the predicate of the same structure without them
    struct MemberClause
    {
        int member {-1};         // index of the member in the parameter's structure
        std::string member_name; // for messages
        SrcLoc loc;              // the clause (the note of its `fold` row)
        std::string null_text; // the null constant as written (`NULL`, `0`), for messages only; empty for a designator
        BinaryOp op {BinaryOp::Ne}; // Ne or Eq
        // null: the other operand is a null pointer constant.  Else the constant `Builder::fn_value(K, f, ..)` gave for the designator (K the member's; its `c_text` is `f` or `&f`): never
        // a bare number, and never `fn_null`
        const Expr* designator {nullptr};
    };
    std::vector<MemberClause> member_clauses;

    bool has_nested() const
    {
        return !links.empty();
    }
    // The one link, for the readers of record 0070 (value clauses, getters: a user's predicate has at most one); null for none or for several
    const Link* only_link() const
    {
        return links.size() == 1U ? &links[0U] : nullptr;
    }
    // 0069's shape: not nullable, no nested instance, no payload, no value clause (a member clause, record 0076, is not counted: see `member_clauses`)
    bool plain() const
    {
        return !nullable && links.empty() && payloads.empty() && clauses.empty();
    }
};

struct Function
{
    int id {0};         // unique within the Program
    std::string c_name; // for messages and generated identifiers
    SrcLoc loc;         // the declaration (what a precondition note points at when a clause has no loc)
    SrcLoc end_loc;     // the closing brace of the body (missing-return, void postconditions)
    // Void, Bool, Int, a pointer to Bool/Int (decision 0037 item 3: `ensures WF(result)` from lowering) or a struct by
    // value (0044 item 4)
    Type ret {Type::void_type()};
    std::vector<Param> params;
    std::vector<Clause> requires_; // the user's `requires`, in order; mention Formal parameters only
    std::vector<Clause> ensures_;  // the user's `ensures`, in order; Formal, Result and Old
    // The termination measure (`decreases`, decision 0013): Int expressions over the formals (the entry values), compared
    // lexicographically.  Empty for a function that is not part of a recursion cycle (then lowered as an empty `decreases`);
    // ignored for a function without a body (a trusted contract is assumed to terminate, 0013 item 5).
    std::vector<Clause> decreases_;
    const Stmt* body {
        nullptr}; // null: a function used only through its contract (a trusted contract), or a `pure` function (`pure_body`)
    // Record 0062 items 2 and 5 (M4.5e1d): a `pure` function the encoder READ (a scalar result, a body of one expression): it is applied (`Expr::Kind::Apply`)
    // in contracts, loop invariants and `check`s and lowered to a Viper function with its contract, neither a verified method nor a trusted contract.  It has no
    // statement `body` and no `trusted_reason`; `pure_body` is its value `E` (encoded over `Formal`s, a pre-state contract expression), required when `pure`.
    // The `requires_`, `ensures_` and `decreases_` are its contract and measure.
    bool pure {false};
    const Expr* pure_body {nullptr};
    // Record 0069 item 2 (M4.5f1): a READ predicate (`[[cerastes::predicate]]`, named by a contract, a `fold` or an `unfold`): exactly one pointer parameter `p`, `ret` Bool, and
    // as its `requires_` ONE clause, the block atom `OwnsBlock` on `Formal` 0 (the predicate's body `return cerastes_owns_block(p);`; a predicate has no contract, 0006 item 8);
    // no `ensures_`, `decreases_`, `body`, `pure_body` or `trusted_reason`.  Neither verified, trusted nor `pure`: a third kind of function (every site that tells
    // the first two apart has a branch for it).  Instances of it are `Expr::Kind::Instance`.
    bool predicate {false};
    // Record 0074 items 16 and 18 (M4.5f3 Part L): a LEMMA, a spec-only function: void, parameters of integer, pointer and sequence types, a contract as an ordinary function's, a statement `body` that is all
    // ghost (Block, If, Decl with an initializer, Check, Fold, Unfold, Return without a value, GhostCall), verified like a function's (so `verified()` holds) and called only by `GhostCall`.  Neither
    // `pure`, a predicate, trusted, `noreturn` nor `deallocates`.
    bool lemma {false};
    // Record 0071 item 2 (M4.5f4): the LIST predicate cerastes writes itself for a list node (a structure whose one owning member points to itself): nullable, its nested instance over that member
    // (itself).  Meaningful only when `predicate`.  Its Viper name is `PL_<name>__<id>` (`name` the structure's tag); no message ever prints its `c_name`.  Every consumer that has no rule for it yet
    // refuses it loudly (step A1); the reader builds it before any routine (so no id of an existing program moves).
    bool list_predicate {false};
    // Record 0070 item 2 (M4.5f2): the rest of a read predicate's body beside its block atom (the `requires_` clause): the guard, the nested instance, the value clauses.  Defaults: 0069's shape
    // (`pbody.plain()`).  Meaningful only when `predicate`.
    PredicateBody pbody;
    // Record 0069 item 9 (M4.5f1 Part B): a getter the encoder synthesized for the direct form `cerastes_unfolding(P(a), E)` of a contract; its Viper function is `pg_unf__<id>` (a named getter
    // is `pg_<name>__<id>`: `is_getter`), `c_name` stays the spelling used in messages.  Only on a `pure` function whose `requires` holds an instance.
    bool direct_form {false};
    // For a function without a body: why its contract is trusted ("declared here, defined in another unit" or
    // "trusted, never verified" for a function of a system file).  Required then; emitted as a comment tag.
    std::string trusted_reason;
    // Declared not to return (`[[noreturn]]`, `_Noreturn`; decision 0015 item 4): with a body, every reachable `return` and the
    // closing brace are `noreturn` errors and the method ensures `false`; without one it is a trusted contract that ensures `false`
    // (`trusted_reason` required).  It has no user `ensures`.
    bool noreturn {false};
    // Decision 0047 items 2 and 5: P4222's `ref_to_uninit` on the RESULT (a pointer): the block the result owns (the `ensures` holds an `OwnsBlock` atom on
    // `Result`) has no value on return (its flags are unknown, `uninitialized` on a read before a write).  `None` (every function until M4.5d2a) or
    // `RefToUninit`; `MustInit` is refused (the encoder never sets it).  check_program: a `RefToUninit` needs a pointer result and an `ensures` `OwnsBlock`
    // on the `Result`.
    InitMarker result_init {InitMarker::None};
    // Record 0076 item 5: set on the dispatcher `fnptr_call_<k>` resp. on the trusted method `fnptr_ext_<k>` of a function type, both of them ordinary Functions whose
    // parameters are the type's, then the pointer.  check_program states their shape.
    const FnType* fn_dispatch {nullptr};
    const FnType* fn_ext {nullptr};
    // Decision 0047 item 2 (D): the function ends the allocation its one pointer parameter starts (the typed view of `free`): the `requires` holds an
    // `OwnsBlock` atom on parameter 0 (guarded `p == NULL ||`) that the `ensures` does not return, and the lowering adds the free checks (`invalid-free`).
    // check_program: a void function of exactly one pointer parameter, a `requires` `OwnsBlock` on it, no `ensures` `OwnsBlock` on it.
    bool deallocates {false};
    // Decision 0050 item 3: the allocator of a heap view (an allocation, or a deallocation with `deallocates`).  `Platform` for every other function.
    // check_program accepts `Vlibc` only on a bodiless, trusted allocation or deallocation view.
    Allocator allocator {Allocator::Platform};
    // Record 0076 item 19 (question 828): three marks that only the encoder sets, each false by default, which is the refusing side.
    // `vlibc_routine`: a routine of the library, trusted by the encoder's own test (a trusted vlibc declaration or a typed view of the heap): it keeps no pointer it is given.
    // `definition_runs`: the body (`body`, `pure_body`) converted here is the one a call runs; not so for a C `inline` function with external linkage, where another
    // file's definition may run.  check_program refuses a mark that the shape of the function contradicts.
    bool vlibc_routine {false};
    bool definition_runs {false};
    // `all_calls_here`: every call of the function is a `Call` in a body of this program (internal linkage, never converted to a function pointer), so its result is one more
    // variable of `static_address_leaks`
    bool all_calls_here {false};

    // A function with a statement body: lowered to a method and verified.  A `pure` function (record 0062) is neither verified nor trusted.
    bool verified() const
    {
        return !pure && !predicate && body != nullptr;
    }

    // The local copy of parameter `k` that the body reads and assigns (created by add_param).
    const Var* param_var(int k) const
    {
        return locals_[param_vars_[static_cast<size_t>(k)]].get();
    }

    // The `const` locals a case value of the body names (C++ only; decision 0017 item 6), checked like the program's named
    // constants, after them, in this function's method and in its `__wf` method.  Definition order = call order.
    NamedConst* add_local_const(std::string c_name, Type type, SrcLoc loc, const Expr* init, std::string value);
    // A block-scope static assertion of the body (decision 0024 item 2): `condition` is a closed Bool expression (as written),
    // `loc` the assertion.  It joins local_consts(), in call order with the local constants, and is checked the same way.
    NamedConst* add_local_static_assertion(SrcLoc loc, const Expr* condition);
    const std::deque<NamedConst>& local_consts() const
    {
        return local_consts_;
    }

    // Declare a parameter; returns its index.  Also creates its local copy (a `Var` named like the parameter).
    int add_param(std::string name, Type type, SrcLoc loc);
    // Declare a local.  The pointer stays valid for the life of the Function.
    Var* new_local(std::string name, Type type, SrcLoc loc);
    // Declare a ghost local (record 0074 item 15): new_local with Var::ghost set.
    Var* new_ghost_local(std::string name, Type type, SrcLoc loc);
    const std::vector<std::unique_ptr<Var>>& locals() const
    {
        return locals_;
    }
    // Mark `v` (a local of this function) as address-taken: a cell (decision 0032 item 4).  A foreign pointer is ignored; check_program
    // reports the unmarked `&v` of a foreign variable.
    void mark_address_taken(const Var* v);
    // Mark `v` (a local of this function) as frozen (record 0078 item 2; Var::frozen); on a parameter's copy also Param::frozen.  It does not mark `v` as address-taken: a
    // frozen variable must be a cell (check_program).  A foreign pointer is ignored.  `members_only` (record 0078 item 10; Var::frozen_members): only the `const` leaves of the object are given
    // up; a call without it freezes the whole object and stays so.
    void mark_frozen(const Var* v, bool members_only = false);

private:
    std::vector<std::unique_ptr<Var>> locals_; // all Vars (parameter copies and locals)
    std::vector<size_t> param_vars_;           // index into locals_ of each parameter's copy
    std::deque<NamedConst> local_consts_;
};

// Record 0075 items 8 to 10 (M4.6 Part C1): ONE string literal at a value site (the encoder makes one per occurrence: one node of the front end's tree, never one per byte content, which would make two
// equal literals one pointer and `p == q` provable).  The value `LIT_<id>()` is a pointer constant at an unknown offset of an unknown static block holding at least `size()` cells.  `bytes` are the
// literal's content as the front end holds it (0 .. 255 each, an embedded zero kept, NO terminator); the terminator is the cell after them.  The cell values are the signed 8-bit reading (a byte
// `b >= 128` is `b - 256`), computed in ONE place, `literal_cell`, never by the encoder.
struct Literal
{
    int id {0};             // 1-based, the Viper name `LIT_<id>`; ids are consecutive from 1 (check_program)
    std::vector<int> bytes; // 0 .. 255 each
    Type
        element; // the character type of the cells: exactly `char` (an 8-bit signed Int type): `signed char`'s and plain `char`'s `schar` cell
    SrcLoc loc;  // the first value site (the position of the literal's `program_start` rows)
    size_t size() const
    {
        return bytes.size() + 1U;
    }
};
// The value of cell `i` of `l` (`i < l.size()`): -128 .. 127; the terminator (the last cell) is 0.
int literal_cell(const Literal& l, size_t i);

class Program
{
public:
    Program() = default;
    Program(const Program&) = delete;
    Program& operator=(const Program&) = delete;

    // A fresh jump id (decision 0014): unique within the Program, so also within every Function.
    int fresh_jump_id()
    {
        return next_jump_id_++;
    }

    // Integer types are interned by (bits, is_signed); the first name given wins.
    const IntType* int_type(const std::string& name, int bits, bool is_signed);
    // The interned type of that shape; a type nobody named is created with a synthetic name ("int32", "uint64").
    const IntType* int_type_of(int bits, bool is_signed);
    // A new enumeration type (decision 0018 item 3), never interned: each call makes a distinct type.  `bits` and
    // `is_signed` are the underlying (C++) or compatible (C) type's; [lo, hi] is the value range, within that type.
    const IntType* enum_type(const std::string& name, int bits, bool is_signed, bool is_scoped, const std::string& lo,
                             const std::string& hi);

    // The pointer type to `pointee`, interned (two pointer types with equal pointees share one `Type` object for the pointee).  The pointee
    // is copied into the Program, so a temporary is fine.
    Type pointer_to(const Type& pointee);

    // The sequence type of `element` (record 0074 item 11), interned in the same deque as pointees.  `element` must be an integer type that is no enumeration
    // (std::logic_error otherwise: one constructor, positive identification).
    Type seq_of(const Type& element);

    // The array type of `count` elements of type `element` (decision 0059 item 2), the element interned as pointer_to interns a pointee (the element is
    // copied into the Program).  An array of arrays is built as is and rejected by check_program.
    Type array_of(const Type& element, unsigned long long count);

    // A new C structure type (decision 0043), never interned by shape: each call makes a distinct type.  `tag` is the C tag (may be empty),
    // `c_name` the spelling for messages ("struct S").  The members are added afterwards with add_member, so that a member may be a pointer to
    // the struct itself (`pointer_to(Type::structure(s))`).  `name` is `struct_<id>_<tag>`, sanitized (see StructType::name).
    StructType* add_struct(const std::string& tag, const std::string& c_name, SrcLoc loc);
    // Append member `name` of `type` (the next index, declaration order); returns its index.
    int add_member(StructType* s, std::string name, Type type, SrcLoc loc);
    const std::deque<StructType>& structs() const
    {
        return structs_;
    }

    // The width of C's `int` on this target (EDG's `sizeof(int) * CHAR_BIT`); integer promotion is relative to
    // it.  Set it once, before building; the default is 32.
    void set_c_int_bits(int bits)
    {
        c_int_bits_ = bits;
    }
    int c_int_bits() const
    {
        return c_int_bits_;
    }

    // New functions are appended in definition order; the order is the order of the emitted methods.  The
    // callee of a Call must be a function of this Program, added before the call is built.
    Function* add_function(std::string c_name, Type ret, SrcLoc loc, SrcLoc end_loc);

    const std::deque<Function>& functions() const
    {
        return functions_;
    }
    std::deque<Function>& functions()
    {
        return functions_;
    }

    // The unit's named constants (decision 0017), in definition order; every method with a body checks them in its prologue.
    NamedConst* add_named_const(std::string c_name, Type type, SrcLoc loc, const Expr* init, std::string value);
    // A file-scope or namespace-scope static assertion (decision 0024 item 2): `condition` is a closed Bool expression (as
    // written), `loc` the assertion.  It joins named_consts(), so the prologue checks it in call order with the named constants
    // and enumerators.
    NamedConst* add_static_assertion(SrcLoc loc, const Expr* condition);
    const std::deque<NamedConst>& named_consts() const
    {
        return named_consts_;
    }

    // The mutable globals and `static` locals (decision 0041), in declaration order; `id` is the index.  `owner` (a `static` local's function) may be
    // null; the pointer stays valid for the life of the Program.  Set the initial value (Global::init_kind and the fields it names) on the result.
    Global* add_global(std::string c_name, Type type, SrcLoc loc, const Function* owner = nullptr);
    const std::deque<Global>& globals() const
    {
        return globals_;
    }
    // The unit's string literals (record 0075 item 8), in id order (the id is the 1-based index): `add_literal` appends one block for one value-site occurrence; the pointer stays valid for the
    // life of the Program.  `bytes` as the front end holds them (0 .. 255, no terminator).
    Literal* add_literal(std::vector<int> bytes, Type element, SrcLoc loc);
    const std::deque<Literal>& literals() const
    {
        return literals_;
    }
    bool has_literals() const
    {
        return !literals_.empty();
    }
    // Record 0075 item 11 (M4.6 Part C2): whether any global is a read-only block (`Global::read_only`).
    bool has_read_only() const
    {
        for (const Global& g : globals_)
        {
            if (g.read_only)
            {
                return true;
            }
        }
        return false;
    }
    // The global-namespace `main` (decision 0041 item 4), or null: the function whose method calls `program_start()` first.  Set by the encoder; it
    // must be a function of this Program (check_program).
    void set_entry(const Function* f)
    {
        entry_ = f;
    }
    const Function* entry() const
    {
        return entry_;
    }
    // Record 0075 item 17: the entry takes `(int argc, char **argv)` (it has parameters; check_program admits exactly that form).  False for a parameterless entry or none.
    bool entry_has_args() const
    {
        return entry_ != nullptr && !entry_->params.empty();
    }

    // A new function type (record 0076), never interned: each call makes a distinct type (the encoder interns plain types by signature).  `params` are K's
    // parameters.  `value_type` is created with it.  The pointer stays valid for the life of the Program.
    FnType* add_fn_type(const std::string& c_name, Type ret, std::vector<Param> params, SrcLoc loc);
    const std::deque<FnType>& fn_types() const
    {
        return fn_types_;
    }
    std::deque<FnType>& fn_types()
    {
        return fn_types_;
    }
    // Registers `f` as an implementer of `k` (a no-op for one already registered, except that an earlier `site` in the same file replaces the kept one) and
    // returns `f`'s number: one positive number per function for the whole Program, whatever the types.
    int fn_convert(FnType* k, const Function* f, SrcLoc site);

    // Record 0076 item 24: called once, after the last reader that may convert a function (the predicates and the pending contracts of function types) and before the first
    // reader of the implementers: the dispatchers' branches are written from them.  From then on `fn_convert` throws (an internal error) for a new number, a new implementer
    // or an earlier site; a conversion that changes nothing passes.
    void seal_fn_types()
    {
        fn_types_sealed_ = true;
    }

    // Arena (used by the Builder).
    Expr* new_expr()
    {
        return &exprs_.emplace_back();
    }
    Stmt* new_stmt()
    {
        return &stmts_.emplace_back();
    }

private:
    int c_int_bits_ {32};
    int next_jump_id_ {1};
    std::deque<std::unique_ptr<IntType>> int_types_;
    std::deque<Type> pointees_;                       // the interned pointee types of pointer_to
    std::deque<std::unique_ptr<IntType>> enum_types_; // apart from int_types_, so int_type() never returns one
    std::deque<std::unique_ptr<IntType>>
        fn_int_types_; // the value types of the function types, apart for the same reason
    std::deque<FnType> fn_types_;
    std::map<const Function*, int> fn_numbers_; // the numbers fn_convert gave
    bool fn_types_sealed_ {false};              // seal_fn_types
    std::deque<Function> functions_;
    std::deque<NamedConst> named_consts_;
    std::deque<Global> globals_;
    std::deque<Literal> literals_;
    std::deque<StructType> structs_;
    const Function* entry_ {nullptr};
    std::deque<Expr> exprs_;
    std::deque<Stmt> stmts_;
};

// ---- sequencing (decision 0020) -----------------------------------------------------------------------------------

// A modification of an object that is unsequenced with another access to it in one full expression (C23 6.5.1p3, C++ before C++17;
// cerastes uses C's rules in both modes).  `at` is the AssignE or StoreE whose write conflicts (report there); `variable` is the
// object's source name: a local (a cell by name counts as its variable, and `*&x` is `x`), a global or `static` local (decision 0041 item 11: one object
// per Global, named by its `c_name`, and `*&g` is `g`) or, from decision 0039 item 3, `*v` for a
// pointer variable `v` as written (one object per `v`, written by a Store or StoreE through `v`, read by a Deref of `v`, whether or not
// the full expression also writes `v`; any other address is the path-precise check of lowering instead).  The rule
// (decision 0020 item 4), with W the objects an operand writes (AssignE and StoreE targets) and R the objects it reads:
//  * the operands of every Binary other than LAnd/LOr, and the arguments of a Call among themselves, are unsequenced: a conflict
//    if W(p) meets W(q) or R(q) (or the other way round);
//  * a Cond's condition is sequenced before its arms, a Comma's left before its right, LAnd/LOr's left before their right (no
//    check); the two arms of a Cond are not checked against each other, but the Cond as a whole counts as W/R = their union;
//  * a plain store (an AssignE, a StoreE, an Assign, a Store or a Decl) conflicts with a write of its own target inside the stored expression unless a
//    sequence point separates them: the write lies inside the left operand of a Comma, the first operand of an LAnd/LOr, the
//    condition of a Cond or an argument of a Call.  (A compound assignment needs no extra rule: its expansion reads the target as
//    an operand of a Binary.)  A read of the target is no conflict; neither is the read of an AssignE's own target in its own `a`.
//  * a Store (decision 0032 item 9) and a StoreE are two unsequenced operands, their address and their value, like the operands of a Binary:
//    the value writing a local that the address reads (`*p = (p = q, 1)`) is a conflict.
//  * a compound store's value reads a Deref that shares the store's address node (decision 0039 item 5): the address counts once, so
//    `*(q = p) += 1` is no conflict.
struct SequenceProblem
{
    const Expr* at {nullptr}; // the AssignE or StoreE whose write conflicts
    std::string variable;     // the local's source name
};
std::vector<SequenceProblem> sequence_problems(const Function& f);

// The locals a statement or an expression assigns, and the locals a statement declares (the targets of Assign statements and AssignE nodes;
// a Decl's `expr` counts for its AssignEs).  Every expression counts, a nested loop's condition and a `do` condition included (decision 0020).
// Every Stmt kind that carries an expression is scanned, a Store's `addr` and `expr` included (`*(p = q) = 1`); the loop rule of decision 0038 item 3
// and `--strict-init`'s "passed unchanged" (decision 0042 item 8) use this one function.
void scan_assigned_expr(const Expr* e, std::set<int>& assigned);
void scan_assigned(const Stmt& s, std::set<int>& assigned, std::set<int>& declared);
// The indices of `f`'s pointer parameters that the body assigns (their formal's place is not automatic in a loop, decision 0038 item 3;
// `--strict-init`'s "passed on unchanged", decision 0042 item 7).  Empty for a function without a body.
std::set<int> assigned_params(const Function& f);
// Record 0075 (M4.6 Part B): whether `e` is a string atom; the `requires` string atom on parameter `param` of `f` (null: none); the parameters of `f` that hold one, ascending (each owns a ghost
// formal `sl_<p>` in Viper); the ids of the Vars `f`'s body writes (an AssignE or an assignment statement; the set `assigned_params` filters)
inline bool is_string_atom(const Expr& e)
{
    return e.kind == Expr::Kind::Atom && e.string_atom;
}
const Expr* string_atom_of(const Function& f, int param);
std::vector<int> string_params(const Function& f);
std::set<int> assigned_vars(const Function& f);

// ---- permissions in contracts (decision 0037 items 5-7) ---------------------------------------------------------------

// One `Atom` of a contract with the conditions under which it holds.  `guards` are the conditions of the enclosing `||` and `?:` (in
// evaluation order, outermost first): the atom is asserted where every `cond == holds`: for `a || atom` the guard is (`a`, false) (lowered
// `!a ==> atom`: Viper refuses `acc` under `||`), for `c ? atom : x` it is (`c`, true), for `c ? x : atom` it is (`c`, false).  Each `cond`
// holds no Atom, no call and no side effect; from decision 0045 item 9 (owner question 109) it may read memory (`*pp == NULL`, `p->q == NULL`: Deref
// nodes over the place grammar), which the lowering frames per path like any contract read.  The atoms of an enclosing `&&` add no guard.
struct AtomGuard
{
    const Expr* cond {nullptr};
    bool holds {true};
};
// The place an atom names (decision 0043 item 9): a root plus a member path.  The root is as atom_place_key (a parameter's index, `kGlobalSiteBase
// + id` for a global, `kNoPlaceKey` for anything else, an invariant's `Local` included); the path is the member indices from the root's pointee
// (empty for `owns(*p)`; `owns(p->t)` is {t}, `owns(p->t.x)` is {t, x}).  Two atoms name one place iff their roots are equal and valid and their
// paths are equal; they OVERLAP (share cells) by slots, which the lowering decides from the struct types (struct_slots_of), never by this key.
struct AtomSite
{
    const Expr* atom {nullptr}; // the Atom node
    bool in_ensures {false};
    int clause {0}; // the index in Function::requires_ or ensures_
    std::vector<AtomGuard> guards;
    // the member path of the atom's place (decision 0043; empty for `*p`, a global, a Local): atom_place(*atom).path
    std::vector<int> path;
    // Decision 0045 item 2 (places reached through loads): `via` is the steps from the root to the BASE pointer (atom_place(*atom).via; empty for every place of
    // decisions 0037-0044), `base` the base pointer expression itself, `member_root(atom->a)`: the Formal, the GlobalAddr or the Result for a place without
    // steps, otherwise a Deref or a Field node (`**pp`: base `*pp`, via {load}; `p->q->x`: base `p->q` as a loaded pointer, via {q, load}, path {x}).  Lowering
    // lowers `base`, then applies `path`.
    std::vector<int> via;
    const Expr* base {nullptr};
};
// The atoms of `f`'s contract in allowed positions, the `requires` first and then the `ensures`, each clause in evaluation order (left
// operand first; the arms of `?:` then-arm first).  An Atom in a position the record forbids (under `!`, inside `==`, as an argument, on
// the left of `||`, under `Old`, ...) is not listed: check_program reports it.  The k-th `requires` site's `amount` is k.
std::vector<AtomSite> contract_atoms(const Function& f);
// Record 0069 item 4: the instances of read predicates that stand in `f`'s contract where an instance may stand (the clause itself, or an operand of a top-level
// `&&` chain; no guard, no `||`, no `?:`, no `!`), the `requires` first and then the `ensures`, each clause in evaluation order.  An instance in any other position is
// not listed: check_program reports it (as for `contract_atoms`).  An instance is never in `contract_atoms` (it is no atom).
struct InstanceSite
{
    const Expr* instance {nullptr}; // the Instance node
    bool in_ensures {false};
    int clause {0}; // the index in Function::requires_ or ensures_
};
std::vector<InstanceSite> contract_instances(const Function& f);
// Whether an Instance node occurs anywhere in `e` / in a clause of `f`'s contract (a position check, not an enumeration of sites).
bool contains_instance(const Expr* e);
bool holds_instance(const Function& f);
// Record 0071 item 2, record 0073 item 2: the node predicate cerastes writes (a list's or a tree's: `predicate` and `list_predicate`); whether some instance of `f`'s contract is over one; whether some `Fold` or `Unfold` in `s`
// is `inserted`.  `is_list_predicate`, `holds_list_instance`, `loop_holds_list_instance` and `list_leaf_root` ask for the predicate's FLAG (a predicate cerastes wrote for a node), per predicate, never the shape of a
// structure (record 0073 item 3; the names keep the flag's old spelling).
bool is_list_predicate(const Function& f);
bool holds_list_instance(const Function& f);
// Record 0071 item 8 (Part C): whether a loop's invariants hold a list instance (the trigger of `stmt_holds_fold` for a loop inside another)
bool loop_holds_list_instance(const Stmt& loop);
// Record 0071 item 11 (questions 555 and 561): the `requires` block site `site` of `f` that a predicate loop leaves in the frame (positive identification: the explicit, uncounted, unguarded, non-vlibc
// `owns_block(p)` of a bare, unmarked pointer PARAMETER, at no member path and through no load, whose pointee is a scalar or a structure whose every owning member is a list leaf and that holds no
// owning structure by value), and whether EVERY atom of `f`'s `requires` is such a site (the reader and the checker read the one definition)
bool requires_site_stays_in_frame(const Function& f, const AtomSite& site);
bool requires_sites_loop_ok(const Function& f);
bool stmt_holds_inserted_fold(const Stmt* s);
// Record 0073 item 17 (S13): how many nodes `f` can have open, counted over the whole body with no flow analysis.  For each pointer variable to a node that (i) an `unfold` statement of `f` names, inserted or written,
// or (ii) is a parameter on which `f`'s `requires` has a block site, or (iii) takes its value from a call whose `ensures` has a block site over the result: the number of its definitions (a parameter's
// entry, an initializer, an assignment), where a definition inside a loop whose body also calls `free(v)` counts nothing; at least 1.  Plus one per (iv) store of a call's result into a link, and one per distinct chain of an inserted `unfold` (record 0073 item 18: the root and the members).  A `do ... while (0)`
// is no loop; a function without a body has none.  IT HAS NO SOUNDNESS CONTENT: too low, a hand-over reports what a fold of fewer nodes reports; too high, a guard is evaluated for nothing.
int open_nodes(const Function& f);
// Record 0073 item 3: THE definition of a node and of what holds one.  The owning graph has an edge from a structure to the pointee structure of each of its owning pointer members (a by-value member and a non-owning
// pointer are no edge); `is_node(st)` is "`st` lies on a cycle of it" (a self-loop is a cycle: a list node, a tree; a mutual pair, a cycle of three or more; a node on a cycle of its own that another cycle's node links to), found by a
// walk that expands each structure once, so it ends on any graph.  A LINK is an owning member of a node whose pointee is a node (`is_node_link(st, m)`: its own type, another node of its cycle, a node of another cycle); `node_links(st)`
// lists them in declaration order, and `is_node(st)` holds exactly when `node_links(st)` is not empty.  A holder (a structure that is no node, with an owning member to a node) has no links, only link LEAVES: the sites that ask for
// those test "an owning pointer member whose pointee `is_node`".  check_program requires that a structure has a node predicate exactly when it is a node (`node_predicate_rule`, `list_predicate_rules`).  `is_node` reads the structures
// as they are NOW: ask it of a finished program, never of one under construction.
bool is_node_link(const StructType& st, const StructMember& m);
std::vector<const StructMember*> node_links(const StructType& st);
// Record 0073 item 18 (S13): a CHAIN of links, `r->m1`, `r->m1->m2`, ..., as the reader builds the argument of an inserted `unfold`: `Deref(MemberAddr(q, m))` with `q` a `Local` or again a chain.  The first
// step is from the variable `root`, a pointer to a node with `m1` a link (`is_node_link`), or a HOLDER (a pointer to a structure that is no node) with `m1` an owning member, not `ref_to_uninit`, whose
// pointee is a node; every later step is a link of the node before it.  `members` lists the member of each step from the root, so a chain and its prefixes are told apart.  THE one definition the checker, the
// lowering and `open_nodes` share: positive identification, any other expression is no chain.  It asks nothing of the variable (the marks are the checker's).
struct LinkChain
{
    const Var* root {nullptr};
    std::vector<int> members;
    bool holder {false}; // `root` points to a structure that is no node
};
bool link_chain(const Expr& e, LinkChain& out);

// ---- the condition in front of a chain's inserted `unfold` (record 0073 item 19) -------------------------------------------------------------------------------
// Whether `e` (a `Bool`) is a condition, or a conjunct of one, that item 19 admits, by its shape, its types and the flags of its locals; positive identification, any other expression is none.  It is
// total and reads no memory, so that the lowering writes it without rows.  The shapes: the constants `true` and `false`, a plain local of type `Bool`, `!`, `&&`, `||`; `==` and `!=` of two `Bool`
// conditions, of two `BoolToInt` of conditions, of two integer terms of one type and of a plain pointer local and `Null`; `<`, `<=`, `>`, `>=` of two integer terms of one type; `ToBool` of an
// integer term, of a `BoolToInt` of a condition or of a plain pointer local.  An INTEGER TERM is a plain integer local; an integer constant in the range of its type; the negation of one whose
// result is in the range; a `Convert` of an integer term whose target holds every value of the source (`dec::value_preserving`: no `conversion` row is written for it either); a `Convert` of an
// integer constant (negated or not) whose value the target holds.  `ReportAt` is transparent.  A PLAIN local is a `Local` of a scalar variable that is not address-taken, not `owning`, not
// `ref_to_uninit`, no compound literal, not frozen and not zero-filled (a ghost local is a Viper local like any other).  Whether a local is WRITTEN in the range is not its question.
bool chain_condition(const Expr& e);
// Whether the statement `s`, or one inside it, writes or declares the local `v`: a `Decl`, an `Assign`, a `GhostDecl`, a `GhostAssign` or an `AssignE` anywhere.  `head_only` (an `If` or a `Switch`):
// the controlling expression alone; for any other statement it is ignored.
bool stmt_writes(const Stmt& s, const Var* v, bool head_only);
// The locals that the condition `e` reads, appended to `out`, each once.
void condition_locals(const Expr& e, std::vector<const Var*>& out);
// Item 19 (question 1738): whether `body` holds, anywhere in it (branches, loop bodies and steps, blocks, `switch` bodies), a WRITTEN (not `inserted`) `fold` or `unfold` of a node predicate
// (`is_list_predicate`: `cerastes_owns_block`).  Only in such a function does a chain's step carry a condition: every other use of a list instance folds on demand, so a wrong opening can
// meet only a written step.  A user's predicate counts as none (it nests no node predicate, record 0073 item 2).  THE one definition that the encoder's pass and check_program share.
bool holds_written_fold(const Stmt* body);
// Record 0073 items 1 and 2 (Part P): a PAYLOAD is an owning member of a node that is no link (its pointee is no node: an integer type, or a structure that is no node); `node_payloads(st)` lists them in declaration
// order.  A holder has none.  check_program requires a node predicate's `PredicateBody::payloads` to be exactly these (`list_predicate_rules`)
bool is_node_payload(const StructType& st, const StructMember& m);
std::vector<const StructMember*> node_payloads(const StructType& st);
bool is_node(const StructType& st);
// Record 0071 item 4 (step A3): the root of a LIST instance over a loaded owning leaf, `Deref(MemberAddr(root, m))` with `root` a `Formal` or the `Result` and `m` an owning member of the
// structure `root` points to whose type is the instance's argument type; null for anything else (a bare `Formal` or `Result` argument included)
const Expr* list_leaf_root(const Expr& instance);
// Record 0076 item 13: the PLACE `*n` an instance may stand over, `Deref(Formal k)` with the formal a pointer whose pointee is the type of the read: the parameter's index `k`, -1 for anything else
// (`Deref(Deref(..))`, a member, an element and every other loaded pointer among them).  check_program and the lowering read this one definition
int place_param(const Expr& arg);
// Record 0076 item 23 (B2): the parameter `k` when `arg` is `*n` as a body reads it (`Deref` of the parameter's copy, its pointee the type of the read), else -1
int loop_place_param(const Function& f, const Expr& arg);
// Whether the atom `site` of `f` is item 13's `owns(*n)` of a `requires`, unguarded and at no path, beside a `requires` instance of a user predicate over `*n`: the pair that stays in a predicate
// loop's frame or is carried (record 0076 item 23)
bool requires_place_pair_atom(const Function& f, const AtomSite& site);
// Record 0071 item 3 / record 0073 item 3: whether `t` is, or points to, a structure that holds a node: a node, a structure with an owning member that points to one, or one holding such a structure by value.  A
// named object of such a type and an `owning` pointer to one are M8 (the reader refuses them; check_program backs it)
bool holds_node(const Type& t);
// Record 0070 items 10 and 11 (M4.5f2 Part D): the instances of a LOOP's invariants.  An instance conjunct is the clause itself or an operand of a top-level `&&` chain of a clause of
// `loop.invariants` (the position `contract_instances` lists for a contract), in clause order and then left to right.  `check_program` refuses an instance anywhere else in an invariant.
struct LoopInstance
{
    const Expr* instance {nullptr}; // the Instance node
    int clause {0};                 // the index in Stmt::invariants
};
std::vector<LoopInstance> loop_instances(const Stmt& loop);
// A `Fold` or an `Unfold` anywhere in `s` (then and else bodies, loop bodies and steps, blocks, a switch's body).  Null: false.
bool stmt_holds_fold(const Stmt* s);
// Record 0070 item 11: a PREDICATE LOOP is a `While` loop (not a `do ... while (0)`, which is straight-line code) whose invariants contain an instance IN ANY POSITION (a misplaced one is
// refused by check_program; the lowering never has to guess for an accepted program) or whose body or step holds a `fold` or an `unfold`.
bool is_predicate_loop(const Stmt& loop);
// The pointer variables that are the argument of an instance conjunct of `loop` (a `Local`; the HOLDERS of a predicate loop), in `loop_instances` order.  An argument that is no `Local` is skipped
// (check_program refuses it).
std::vector<const Var*> loop_holders(const Stmt& loop);
// Record 0073 item 13: the number of owning members of `st` that are links of a node (its LINK LEAVES when a function holds `st` by a `requires` block site), and whether `loop` (its condition, body, step or an inner
// loop) loads the member `member` of the pointer variable `copy` (a `Deref` of a `MemberAddr` of a `Local` that is `copy`; a store through it is no load, a read of it by address is)
int link_leaf_count(const StructType& st);
bool loop_reads_member(const Stmt& loop, const Var* copy, int member);
// Record 0073 item 14: whether the variable `v` is declared in the body or the step of `loop` (an inner loop's too): the loop's own, born and dead inside one iteration
bool loop_declares(const Stmt& loop, const Var* v);
// Whether `inst` is evaluated before `app` in `loop`'s invariants: an earlier clause, or an earlier node of the same clause in the left-to-right walk Viper inhales a conjunction in.
// False when either is not in the invariants.
bool instance_before(const Stmt& loop, const Expr* inst, const Expr* app);
// Whether the node `x` is met before the node `y` in a left-to-right walk of `root` (false when either is not in `root`).
bool met_before(const Expr* root, const Expr* x, const Expr* y);
// The two conditions of a loop's `CERASTES_KEEPS` (record 0077 item 11), each null when `s` has none (the ghosts and the `cerastes_whole` marks are nodes of them): every walk over a loop's `invariants` and
// measure that looks for variables, calls, literals or read-only globals visits them too
std::array<const Expr*, 2> keeps_conditions(const Stmt& s);
// The ids of the variables a statement or an expression names (every node with a `var`, a declaration's variable included): the set `loop_places` and check_program's backstop read, so they never disagree on
// which pointer variables a loop uses.
void collect_local_uses(const Stmt* s, std::set<int>& out);
void collect_local_uses_expr(const Expr* e, std::set<int>& out);
// Record 0076 items 17 and 23: the locals of `f` whose address is passed for a list held by reference, judged over the WHOLE body (annotations included): a pointer local that is a cell and carries no
// marker (no parameter's copy, ghost, `owning`, `ref_to_uninit`, compound literal, zero-filled), with at least one `&x`, every `&x` being the argument for a parameter whose contract holds an instance
// over its place.  The ids of the variables
std::set<int> place_argument_locals(const Function& f);
// Record 0076 item 23: what a predicate loop (`is_predicate_loop`) carries by reference, and why it is refused.  ONE definition for the reader, check_program and the lowering.  A CELL is an item-17
// local (`place_argument_locals`) declared outside the loop, or the place `*n` of a parameter `n` whose `requires` holds `owns(*n)` and an instance over `*n` (`requires_place_pair_atom`): the loop
// NAMES it (`collect_local_uses`, a place by its parameter's copy) and carries it, its invariant holding the instance `P(x)` or `owns(*n) && P(*n)` over it; or does not name it and leaves it in the
// frame.  Read it only when the whole body is built (a later `&x` changes what a local is, a later assignment what `n` is)
enum class LoopRefKind
{
    ok,
    // a cell local that is not item 17's (an address-taken variable, a structure or array local, an address-taken parameter): each side reports it with its own text
    other_cell,
    // every other kind is worded by `LoopByRef::phrase`
    refused
};
struct LoopRefCell
{
    const Var* var {nullptr};       // the local, or (B2) the copy of the parameter `n`
    const Expr* instance {nullptr}; // the Instance node of the loop's invariant over it
    int param {-1};                 // B2: the parameter whose place `*n` it is; -1: a local
    const Expr* atom {nullptr};     // B2: the written `owns(*n)` of the loop's invariant
};
struct LoopByRef
{
    LoopRefKind kind {LoopRefKind::ok};
    std::string name;               // the variable the refusal is about
    std::string phrase;             // completes "a loop ... <phrase>" (LoopRefKind::refused)
    std::vector<LoopRefCell> cells; // the cells the loop carries (kind ok)
    std::set<int> framed;           // the ids of the cells declared outside the loop that it leaves in the frame
    std::set<int> framed_params;    // B2: the parameters whose place `*n` it leaves in the frame
};
LoopByRef predicate_loop_by_ref(const Function& f, const Stmt& loop);

// ---- kept walks (record 0077 item 1) ----------------------------------------------------------------------------------------
// Why a loop is no kept walk; `kept` is the one value that goes with a walk.  Each value is one named test, listed in the order the tests run.
enum class KeptReject
{
    kept,
    // not a `While` statement of `LoopForm::While` (`do ... while`, `do ... while (0)`)
    form,
    // the invariants hold no instance conjunct
    no_instance,
    // they hold two or more
    instances,
    // the instance's argument is no `Local`, or its variable is marked (`owning`, `ref_to_uninit`, a ghost, a compound literal, zero-filled) or its address is taken
    cursor,
    // neither a node predicate whose node is the cursor's (K1) nor, on a loop with a `CERASTES_KEEPS`, a predicate over the cursor's structure that `is_walkable_user_predicate` takes (K2); a user's predicate
    // without the clause is this one (question 1408)
    predicate,
    // the node's structure lies on a cycle of the owning graph with another structure
    mutual,
    // the loop has a `CERASTES_KEEPS` and its predicate is a node predicate (a walk of a structure owned through members takes no clause)
    keeps_clause,
    // an assignment to the cursor in the condition
    assigned_in_condition,
    // an assignment to the cursor in a loop inside the loop
    assigned_in_inner_loop,
    // an assignment to the cursor that is neither `v = v->m` nor `v = x` (K2: `m` the predicate's one link)
    assignment,
    no_assignment,
    // a call of a function that frees, or whose contract holds an instance, or a block atom that may cover a node
    call,
    // a store of a value that is, or holds, a pointer to a node
    node_store,
    // K1: a `fold`, or an `unfold` that cerastes did not insert.  K2: a `fold` or `unfold` other than a written `unfold` of the walked predicate over the cursor or a local of the body, or a written `fold` of it
    // over the cursor
    written_fold,
    // a `goto` or a label in the loop, or a `goto` anywhere in the function
    jump,
    // a loop inside it that is neither an ordinary loop (`is_predicate_loop` false) nor a kept walk
    inner_loop
};
// the enumerator's name
const char* kept_reject_name(KeptReject why);

struct KeptWalk
{
    // the loop's identity
    const Stmt* loop {nullptr};
    // `v`
    const Var* cursor {nullptr};
    // the Instance node of the invariant over `v`
    const Expr* instance {nullptr};
    // its index in `loop->invariants`
    int clause {0};
    // `I`
    const Function* predicate {nullptr};
    // false: K1; true: K2 (a user's predicate with `CERASTES_KEEPS`; the clause is `loop->keeps`, `links` the predicate's one link)
    bool user_predicate {false};
    // the member indices `m` that the loop's assignments pass, ascending, each once
    std::vector<int> links;
    // the loop's keyword, or the statement's position when that is unknown
    SrcLoc loc;
    // Filled by `kept_walks` only: 0, 1, ... in pre-order of the function's body (the suffix of the walk's ghost names), and the loops (form other than DoOnce)
    // around `loop`, outermost first (empty: a walk in no loop)
    int number {0};
    std::vector<const Stmt*> enclosing;
};
// Record 0077 item 1 (K2): the predicate a walk with `CERASTES_KEEPS` may be over: a user's read predicate that is nullable and nests itself over exactly one link (record 0070), its parameter a pointer to the
// structure whose member the link is.  ONE definition for the reader and `kept_walk`
bool is_walkable_user_predicate(const Function& p);
// THE definition of a kept walk (record 0077 item 1), by positive identification.  `f` is read for a `goto` anywhere in its body (when the body is set); a caller
// that asks while the body is being built must have that test from `check_program`.  `why` gets the first failing test.
std::optional<KeptWalk> kept_walk(const Function& f, const Stmt& loop, KeptReject* why = nullptr);
// Every kept walk of `f`, in pre-order, with `number` and `enclosing`
std::vector<KeptWalk> kept_walks(const Function& f);
// Record 0077 items 5 and 7: where the give-backs of `f`'s kept walks stand and what its jumps do, computed on the body with every GiveBack statement ignored.  `place_give_backs` writes it and
// check_program compares what is there with it.
struct GiveBackPlan
{
    // for each statement a give-back stands right behind: the walk loops whose `G` stand there, in order (the later walk first)
    std::map<const Stmt*, std::vector<const Stmt*>> behind;
    // for each `break`, `continue` and `return` that does something: Stmt::kept_actions
    std::map<const Stmt*, std::vector<KeptAction>> jumps;
    // non-empty: nothing can be placed (check_program reports it)
    std::string problem;
};
GiveBackPlan plan_give_backs(const Function& f);
// The position of the rows of a give-back that stands right behind `behind`: a loop's closing brace (else its keyword), any other statement's position
SrcLoc give_back_loc(const Stmt& behind);
// Record 0077 items 5 and 7: inserts the GiveBack statements and sets `kept_actions` in every function body of `p`.  Call once, after the program is built and before
// check_program, which computes the same placement and refuses any difference.  A program without a kept walk is not touched.
void place_give_backs(Program& p);
// Whether the structure (or a structure it holds by value) has an `owning` member: a variable of it is an owner of the lowering (decision 0055).
bool struct_has_owning_member(const StructType& st);
// Record 0069 item 8 (M4.5f1 Part B): a GETTER is a `pure` function whose contract holds an instance (the encoder builds it: the `requires` are instances over distinct pointer parameters, the
// `pure_body` an `Expr::Kind::Unfolding`).  Its Viper function is `pg_<name>__<id>` (`pg_unf__<id>` when `direct_form`), not `pf_...`.
bool is_getter(const Function& f);
// Record 0070 item 2 (M4.5f2): the block atom of a read predicate's body, its one `requires_` clause: an `OwnsBlock` atom (no guard, not implicit, not a `vlibc` block) on `Formal` 0; null when the
// predicate's clauses are not that.  Every consumer takes the block the predicate stands for from it (`predicate_block_pointer`), never from the parameter's type.
const Expr* predicate_block_atom(const Function& f);
// The pointer type of the predicate's block atom (`Formal 0`'s type): the block that a `fold` writes and an `unfold` gives back.  A void pointer when `predicate_block_atom` is null.
Type predicate_block_pointer(const Function& f);
// The read predicates of `p` that lie on a cycle of the predicate graph (an edge from each predicate to the callee of each of its `pbody.links`) that is not a self-loop, in `Program::functions()` order
// (record 0070 item 1: no cycle but a self-loop; each member is refused at its own definition).
std::vector<const Function*> predicate_cycle_members(const Program& p);

// Decision 0021 item 4, record 0073 item 10: the call graph of the program's functions.  `calls_in_expr` and `calls_in_stmt` list the callee of every Call node (dead code included: Silicon's
// call graph has an edge for every MethodCall of a body); `skip_nested` is the self-test hook that forgets the calls inside an `if`, a loop or a block.  `strongly_connected` numbers the
// components of a graph (Tarjan).  `call_cycles` maps each function that lies on a cycle of calls (a self-call included) to its component: the others are absent.
void calls_in_expr(const Expr* e, std::vector<const Function*>& out);
void calls_in_stmt(const Stmt* s, std::vector<const Function*>& out, bool skip_nested, bool top = true);
// Record 0075 item 10 (b) (M4.6 Part C1): the ids of the `LiteralAddr` nodes anywhere in `s` / `e` (dead code included, as calls_in_stmt walks), ascending, each once.
void literals_in_expr(const Expr* e, std::vector<int>& out);
void literals_in_stmt(const Stmt* s, std::vector<int>& out);
// The literals each function HOLDS (ascending ids): `named(f)`, the literals its body names, with those of every function it calls (the least fixed point over the VIR's `Call` nodes: recursion and mutual
// recursion need nothing more).  A function with no body, a `pure` function, a predicate, a lemma and a function whose set is empty hold nothing (an empty entry); the ENTRY holds ALL of the Program's
// literals (program_start gives them to it), a function that names none included.  Computed once from the VIR for check_program and the lowering alike: no encoder edge can be missed.
std::map<const Function*, std::vector<int>> literal_holders(const Program& p);
// Record 0075 item 11 (M4.6 Part C2): what each function holds, by kind.  `literals`: C1's set (literal_holders' value).  `globals`: the ids (ascending) of the read-only globals (`Global::read_only`)
// that the function names anywhere in its body, in its `requires_` or in its `ensures_` (dead code included), by their own name or (record 0078 item 11 (b)) by naming a mutable pointer global whose initial
// value is their address, with those of every function it calls (the same least fixed point, one for both kinds); a
// function with no body, a `pure` function, a predicate and a lemma hold nothing; the ENTRY holds every read-only global and every literal of the Program, named or not.  A function that holds nothing
// has no entry.  `read_only_holders(p)` is the `globals` part (an empty entry omitted).
struct Held
{
    std::vector<int> literals;
    std::vector<int> globals;
    bool empty() const
    {
        return literals.empty() && globals.empty();
    }
};
std::map<const Function*, Held> held_blocks(const Program& p);
std::map<const Function*, std::vector<int>> read_only_holders(const Program& p);
// The ids of the `GlobalAddr` nodes of read-only globals anywhere in `s` / `e` (dead code included, as literals_in_stmt walks), each possibly repeated.  With `through_pointers` (held_blocks) a
// `GlobalAddr` of a mutable pointer global whose initial value is the address of a read-only block counts as that block's too; the encoder's refusals of a contract that reads a block do not ask it.
void read_only_in_expr(const Expr* e, std::vector<int>& out, bool through_pointers = false);
void read_only_in_stmt(const Stmt* s, std::vector<int>& out, bool through_pointers = false);
std::vector<int> strongly_connected(const std::vector<std::vector<int>>& adj);
std::map<const Function*, int> call_cycles(const Program& p);

// Record 0070 item 8 (M4.5f2 Part B): the nested form of a getter's value.  `inst` is the instance an `unfolding` opens (a getter's `requires` instance over a parameter `p`).
// `is_nested_link_read(x, inst)`: `x` is exactly `Deref(MemberAddr(p, m))` for the link `m` of the predicate's one nested instance (`pbody.only_link()`; the read of `p->m`, no conversion around it).
// `is_nested_application(app, inst)`: `app` is an `Apply` of a getter whose `requires` is exactly one instance (`is_single_instance_getter`), of the predicate that `inst`'s predicate nests, and whose argument for
// that instance is the link read of `inst`: the application of a getter to the nested instance, the only application a getter's value may hold (and a predicate's value clause).
bool is_nested_link_read(const Expr& x, const Expr& inst);
// A getter that a nested application or a value clause may apply (record 0070 items 1 and 8): one parameter, and a `requires` that is exactly one instance over it (no other conjunct, no other clause).
bool is_single_instance_getter(const Function& g);
bool is_nested_application(const Expr& app, const Expr& inst);
// Record 0065 item 10 (question 543, audit round C-e finding S1): the application of a `pure` function `g` to `args` that the checker refuses and the lowering backstops with the same test.  It is an
// argument that is a pointer-typed element address (an `ElemAddr`: `p + c`, `&p[c]`, `a + c`, `&a[c]`, a matrix row's decay) when a `cerastes_forall` occurs anywhere in a `requires` or an `ensures`
// of `g` AND either (i) the argument is for a parameter that an atom (a `requires` atom whose base is the formal) or a quantified clause of `g` (a pointer formal among the trailing arguments of a
// `Forall` of a `requires`) NAMES, or (ii) it is for any other pointer parameter and is not the decay of a matrix row (`matrix_row_decay`).  A matrix row's decay for a parameter the callee does not name is
// therefore accepted, as it was before this milestone, and takes the paths it took.  (ii) is NOT "what the tree before this milestone rejected": it rejects every other element address, and that includes an
// array's or an element's address under a written pointer cast (`(const int *)b`, `(const int *)&b[1]`), which the tree before this milestone verified.  A cast between pointer types of one pointee leaves no
// node in VIR, so the rule cannot tell `(const int *)b` from `&b[0]`, nor `(const int *)&b[1]` from `&b[1]` (the same nodes).  Decided by the owner, 2026-12-04 (record 0065 item 10, "Decided", option (3)): the
// code stays, the form is pinned and listed for M8.  A pointer variable (`const int *q = b; mu(a, q, 3)`) is accepted.  `arg` is the first such argument and `clause` the first quantifier of `g`'s contract (null, null: none).
// check.cpp's `apply` and lower.cpp's `apply_site_forall` both call this function: it is the one place the condition is written
struct QuantifiedCalleeOffset
{
    const Expr* arg {nullptr};
    const Expr* clause {nullptr};
};
QuantifiedCalleeOffset quantified_callee_offset(const Function& g, const std::vector<const Expr*>& args);
// Whether `a` is the DECAY of a matrix row used as a pointer value (`m[i]` of `m[i][j]`, `c[1][0]` of a three-dimensional array, a global's, a member's or a row parameter's row): an `ElemAddr` in the
// Subscript form, with the constant index `0`, over a row (`row_base`'s predicate: a pointer-to-array `ElemAddr` whose chain ends in an array local, a global matrix, a matrix member or a row parameter)
bool matrix_row_decay(const Expr* a);
// Record 0082 item 3 (M4.5e3, Part K): the ONE matcher of a read under a quantifier's binder.  Every walker of the read class, in check.cpp, in lower.cpp and in
// encode.cpp (over the VIR the encoder built), reads a class read through it and keeps no copy of the pattern.  A trigger, a ghost or a row is built from a `Class`
// answer alone: two walkers that disagree about what is one would merge two families of locations under one ghost, which lets a wrong contract verify.
struct BoundRead
{
    enum class Kind
    {
        // no read through an argument of this quantifier, and the address does not name the bound variable (a node that is no `Deref` included)
        None,
        // a class read: `arg[i].m1...mk`, `arg[i + c]...`, `arg[i - c]...` (the element address in the Subscript or the Add form), then member steps only.  With member
        // steps the value is a leaf (a bool, an integer, an enumeration or a pointer); without them it has whatever type the element has
        Class,
        // a read through an argument whose address does not name the bound variable: `*a`, `a[r]`, `a[r].m`, `a->m` (of any type: the caller's own rules stand)
        Unindexed,
        // `arg[e].m1...mk` with an `e` that names the bound variable in another form than `i`, `i + c`, `i - c`, or through an element address of the `p - i` form:
        // no class read and never an unindexed one
        BadIndex,
        // every other address that names the bound variable: a second index (`p[i].a[j]`, `m[i][j]`), a load in the chain (`p[i].q->x`, `a[i].q[0]`), a base that
        // is no argument (`g[i]`), a member chain whose value is no leaf (a structure or an array).  No class read and never an unindexed one
        Unmatched
    };
    Kind kind {Kind::None};
    // the `ForallArg` of this quantifier the address is read through, its number in `arg->arg_index` (`Class`, `Unindexed`, `BadIndex`; else null)
    const Expr* arg {nullptr};
    // the `ElemAddr` over `arg`, whose `b` is the index (`Class`, `BadIndex`, and an `Unindexed` read of an element; null for `*a`, `a->m` and otherwise)
    const Expr* elem {nullptr};
    // the constant of the index form (`Class` only)
    long long c {0};
    // the leaf path: the member steps after the element, the step applied to the element first; empty for a scalar element (`Class`, `Unindexed`, `BadIndex`)
    std::vector<int> path;
};
// `deref` is the read (a `Deref` node; any other node answers `None`); `bound_id` is the enclosing `Forall`'s.  Only the node itself is looked at: a walker still walks
// its operands (the inner `p[i].q` of `p[i].q->x` is a class read of its own).
BoundRead bound_read(const Expr& deref, int bound_id);
// The same for the address a read dereferences (the operand of the `Deref`).
BoundRead bound_read_at(const Expr& address, int bound_id);
// The index forms of a class read (record 0061 item 6): `i`, `i + c`, `i - c` of the quantifier `bound_id`; `*c` is the constant.
bool bound_index_form(const Expr* index, int bound_id, long long* c);
// The formals of the enclosing function that the trailing arguments of each `Forall` in `e` mention (record 0062 item 7)
void collect_quantified_formals(const Expr* e, std::set<int>& out);
// The `OwnsBlock` atoms of `f`'s contract (decision 0047 item 4), the `requires` first and then the `ensures`, in evaluation order, with the same guards
// and positions as contract_atoms (an OwnsBlock in a position the record forbids is not listed: check_program reports it).  contract_atoms never lists
// them, so every loop over its sites, the numbering of the ghost amounts and every `nreq` stay as they were.  `AtomSite::clause`/`in_ensures` say where
// the atom is written, `atom->a` is the pointer it names (a `Formal` or the `Result` today), `base` is `atom->a`, `path` is empty and `via` the steps of `atom->a` from its root
// (decision 0054 item 2; empty today, since only a `Formal` or the `Result` is accepted): so `atom_place(*atom)` of a block site is the place of the pointer it names.
std::vector<AtomSite> contract_block_atoms(const Function& f);
// The atoms of the `invariant` clauses of loop `s` (a `While` statement) in the positions of decision 0037 item 5 (decision 0040 item 5): in
// clause order, each clause in evaluation order, with the same guards (their `cond`s hold no atom, call or side effect, and may read memory
// like a contract's, decision 0045 item 9).  `AtomSite::clause` is the index in `s.invariants`, `in_ensures` is false, `atom->amount` is -1.  An atom of an invariant elsewhere
// (under `!`, as an argument, ...) is not listed: check_program reports it.  Empty for a loop of form DoOnce (check_program refuses its atoms).  From decision 0054 item 4
// the `OwnsBlock` atoms of the invariant are listed too (a consumer of the permission atoms skips them: loop_block_atoms is the list of those alone).
std::vector<AtomSite> loop_atoms(const Stmt& s);
// The `OwnsBlock` atoms of the `invariant` clauses of loop `s` (decision 0054 item 4), in the same positions and with the same guards as loop_atoms' sites; `atom->a` is the
// pointer the invariant reads (a `Local` pointer variable, or a place reached from one or from a global through loads and members), `atom->amount` is -1.
std::vector<AtomSite> loop_block_atoms(const Stmt& s);
// The shape of a site's guards for pointer parameter `param`: none (the atom is a top-level conjunct, or an arm of `&&`), exactly `param == NULL` being false
// (`param == NULL || atom`, with C's `bool_to_int`/`to_bool` wrapping of the comparison accepted), or anything else.  The encoder's
// merge of `[[cerastes::owning]]` with an explicit atom (decision 0040 item 3) read it.
enum class GuardShape
{
    None,
    NullCheck,
    Other
};
GuardShape atom_guard_shape(const AtomSite& s, int param);
// The number of ghost amounts of `f` (the atoms of its `requires`).
int requires_atom_count(const Function& f);
// ---- the implicit atom of a `static` local on a method without a body (record 0076 item 8): the one definition the encoder's refusal and `check_program` read ----
// Whether `s` brings a block with its implicit atom: an `owning` pointer, or a structure with an `owning` member.
bool static_brings_block(const Global& s);
// ---- handed-out `static` locals (record 0076 item 8, "Handed-out `static` locals"; record 0052 item 2a, "Covered") ----
// The type of the cells an atom names: its pointer's pointee; for an array's atom that is not on a parameter, the element
const Type& atom_pointee(const Expr& atom);
// `cov_of`'s structural test of one output atom against one implicit `ensures` atom (a `static` local's `owns(s)`, or the borrow of an `owning` parameter): how `imp` can
// cover `out`, `None` when it cannot.  `Live`: by the liveness cell, whatever the types; `Same`: by the place's own cell; `Leaf`: by a scalar leaf of the structure `imp` names.
// The lowering's `cov_of` decides by this function and by `cover_leaf`; neither has a second copy.
enum class Cover
{
    None,
    Live,
    Same,
    Leaf
};
Cover implicit_cover(const AtomSite& out, const AtomSite& imp);
bool cover_leaf(const StructLeaf& l, const Type& pointee);
// The `static` local whose implicit atom `atom` is, or null
const Global* static_of_implicit(const Expr& atom);
// THE test of "handed out": the first function with a body (a dispatcher apart) that can cover one of its output atoms with the implicit atom of `s` in its own contract, or
// null.  It reads the implicit atoms in the contracts: ask it after they are added.  On a function without a body only a handed-out local covers an output atom.
const Function* static_handed_out(const Program& p, const Global& s);
// Why a handed-out `static` local `s` is refused on a function `f` without a body that carries its atom (record 0076 item 8, (A), (B), (C)).  The caller has asked
// `static_handed_out` first and passes only a carrier.
enum class StaticRefusal
{
    None,
    Block,      // (A): the local brings a block with its atom
    HidesBlock, // (B): its atom can cover an output atom of `f` under which `f` holds a block
    Unclear, // (C): an output atom of `f` is not one the cover lists exactly, so it could be the local's address unsaid
    // Item 19 (question 824), after (A) to (C): the `ensures` of `f` holds a heap block that is tied neither to a parameter nor to a global
    ResultBlock,
    // Item 19 (question 828), a local whose address leaves only: `f` has an output atom
    Output
};
StaticRefusal static_refused_on(const Function& f, const Global& s);
// Item 19 (question 824): the first block site of the `ensures` of `f` whose root is neither a parameter nor a global (those two are the harmless roots; a root that
// cannot be read is neither), or null.
const Expr* static_unplaced_block(const Function& f);
// Item 19 (question 828): where the address of a `static` local, of a part of it or of an element of it leaves this file without a permission
struct AddressLeak
{
    const Function* in {nullptr}; // the function whose body lets it out (the local's own for an initial value)
    SrcLoc loc;
};
// Every `static` local (a read-only one apart: it has no atom, record 0075 item 11 (b)) whose address leaves, over the bodies of the whole program.  Positive
// identification: an address stays where its consumer is on the list of record 0076 item 19, and leaves at every other one.
std::map<const Global*, AddressLeak> static_address_leaks(const Program& p);
// The functions that the `Call` of some body calls, a dispatcher's body included (it calls every implementer of its type and the type's `fnptr_ext_<k>`): every way
// into a function without a body is such a `Call`, a call through a pointer by way of the dispatcher's.
std::set<const Function*> called_functions(const Program& p);
// Item 19 (question 828): why the method without a body `f` refuses a `static` local `s` that `static_address_leaks` names, or None: (1) `Block`: `s` brings a block
// and `f` carries its atom; (2) `Output`, `ResultBlock`: `f` hands back a permission or a heap block, whether or not it carries the atom, and `called` (it is in
// `called_functions`: a function that no body calls gives this program nothing).  None where `s` is handed
// out and `f` carries its atom (`static_refused_on` decides there) and for a function with a body, a `pure` function, a predicate, a lemma and a library routine.
// `atom` receives the atom of (2).
StaticRefusal static_leak_refused_on(const Function& f, const Global& s, bool carries, bool handed_out, bool called,
                                     const Expr** atom);
// (B) alone: the closure of an owning field, or a written `owns_block`, below an output `owns` atom of `f` that the implicit atom of `s` can cover.  Where the covering atom carries
// such a block the lowering does not give it (record 0055 item 3, "Amended by S16"), which is sound only for a function whose body still holds it; the refusal does not ask who carries.
bool static_can_hide_block(const Function& f, const Global& s);
// (C) alone, the allow-list (record 0076 item 19): the first output atom of `f`, OF ANY TYPE, that the implicit atom of `s` does not list exactly; null when none.  Listed exactly is: an
// `owns`, `reads` or `live` atom whose place is the result itself (no member step, no load, no array pointee; question 827: the cover never equates a member of the result with a member of
// the local), and a pointee type that is exactly the type of `s` where `s` has one address (a scalar, or a structure with one scalar leaf that is in no array; question 823: otherwise the
// address of a later member comes back under the local's own type) or exactly that of every scalar leaf of `s`, nested ones included, none of them in an array (question 821:
// otherwise the address of `s`, or of a leaf of another type, comes back under a listed type).  An output of another type refuses too: a function of another file can return the local's address through a `void *` as a pointer to any type.  The
// returned atom can be one without a pointee type: ask before `atom_pointee`
const Expr* static_unclear_output(const Function& f, const Global& s);
// Which way to word (C) for the atom `static_unclear_output` returned: true when no sub-object of `s` has the atom's pointee type (the local could come back only through a `void *`, as a pointer to
// another type), false when it may be the local or a part of it as its own type.  "The type" here reads any two integer types of one width as one type (enumerations included, `bool` not), at any
// pointer depth, and two structures that C calls compatible as one.  A message's choice only: nothing is accepted by it
bool static_output_type_differs(const Expr& atom, const Global& s);
// The third wording of (C), for the atom `static_unclear_output(f, s)` returned: true when that atom is on the result itself and the cover can list its type (the local's own, or a scalar
// leaf's) but not every address of the local that the result could be (questions 821 and 823).  False for an atom at a member place (question 827): a local with one address has no other one,
// so the wording "may be the local or a part of it" is the true one there.  A message's choice only
bool static_output_address_unlisted(const Function& f, const Global& s);
// Whether the expression reads the heap: it contains a `Deref`, an `Atom` or an `Apply` (record 0062 item 4: an application counts as a read, whatever its
// callee reads; an `Old` of one included).
bool reads_heap(const Expr& e);
// Whether the expression reads a variable's cell by name: a `Local` whose address is taken, at any depth (its value is a read of memory that is no `Deref`, so `reads_heap` does not see it).
bool reads_cell(const Expr& e);
// `e` without the `ToBool(BoolToInt(x))` round trips around it (C's `&&`, `||` and `!` are `int`; the encoder may leave the round trip): `x`, or `e` itself when it is no round trip.
const Expr* bool_core(const Expr* e);
// Record 0075 item 14 (question 597): the quantifier of a negated quantifier.  `e`, after the round trips, is `Unary(Not, y)` and `y`, after the round trips, is a `Forall`: that `Forall`;
// otherwise null.  `not_node`, when given, receives the `Unary(Not, ...)` node (the one the round trips around `e` do not hide).  The one predicate that `check_program` (the position it
// accepts) and the lowering (the form it writes and the backstop it keeps) share, so that the two cannot drift.
const Expr* negated_forall(const Expr* e, const Expr** not_node = nullptr);
// The functions whose `ensures` clause may be exactly `L || !forall(...)` (record 0075 item 14): a read `pure` function, no predicate, no lemma, no getter.  The one function-kind condition of
// `check_program` (which accepts the position) and of the lowering (which writes it, and keeps its own backstop), so that the two cannot drift.
bool negated_forall_function(const Function& f);
// Structural equality of two pure expressions (record 0060 item 3: the partner rule of range atoms compares counts with it).  The two have the same shape
// and the same leaves: kinds, types, operators, constants' values, the `Local` variable (the same `Var`), the `Formal`'s index.  Only the nodes of a pure
// integer or Bool expression are compared: Const, Local, Formal, Unary, Binary, Cond, Convert, ToBool, BoolToInt and Old; any other node (a call, a read of
// memory, an atom, an assignment) makes the answer false, as does a difference the comparison does not look through (`Old(Formal)` is not `Formal`), so the
// answer "equal" is always true and a caller that pairs by it fails closed.  Positions, spellings (`c_text`, `c_type_name`) and `explicit_cast` do not count.
bool same_pure_expr(const Expr& a, const Expr& b);
// The place a permission atom names (decision 0041 item 8: the sites of 0037 are keyed by place, not by the parameter's index): the parameter's index
// (>= 0) for an atom on a `Formal`, `kGlobalSiteBase + global->id` for an atom on a `GlobalAddr`, `kNoPlaceKey` for anything else (an invariant's
// `Local`).  Two atoms name one place iff their keys are equal and not `kNoPlaceKey`; `kResultSiteKey` is reserved for lowering's result site.
constexpr int kGlobalSiteBase {1 << 20U};
// The ranges of site keys are disjoint (decision 0045 audit S7): a Formal's index in [0, kGlobalSiteBase), a global's `kGlobalSiteBase + id` in
// [kGlobalSiteBase, kLocalSiteBase), an invariant's pointer variable or cell `kLocalSiteBase + var->id` in [kLocalSiteBase, kDerivedKeyBase), and the
// lowering's derived keys (one per distinct root and steps, decision 0045 item 2) from kDerivedKeyBase on.  `kResultSiteKey` and `kNoPlaceKey` are negative.
// Test a key with these helpers, never with a one-sided `>=`.
constexpr int kLocalSiteBase {1 << 24U};
constexpr int kDerivedKeyBase {1 << 28U};
inline bool is_global_site_key(int k)
{
    return k >= kGlobalSiteBase && k < kLocalSiteBase;
}
inline bool is_local_site_key(int k)
{
    return k >= kLocalSiteBase && k < kDerivedKeyBase;
}
inline bool is_derived_site_key(int k)
{
    return k >= kDerivedKeyBase;
}
constexpr int kResultSiteKey {-1};
constexpr int kNoPlaceKey {-2};
// The root key of an atom whose place has an EMPTY member path and no steps (`via`); `kNoPlaceKey` for any other place (use `atom_place`).  So a caller that
// predates structs never treats `owns(p->x)` as `owns(*p)`, and one that predates decision 0045 never treats `owns(**pp)` as `owns(*pp)`.
int atom_place_key(const Expr& atom);
// The steps of a place (decision 0045 item 2).  A place is a root and the steps from it to the BASE pointer (the pointer whose pointee the member tail starts
// from), then the member tail `path`.  A step is a member index k >= 0 (a MemberAddr: the address of member k of the struct the pointer so far names), kLoadStep
// (a Deref: the pointer so far is a pointer to a pointer and the step reads the pointer it holds: a LOAD) or `field_step(k)` (a Field of a by-value struct
// parameter's value or of the result's: the pointer leaf `s.q`, `r.q`).  Examples: `**pp` = (pp, {load}, {}); `p->q->x` = (p, {q, load}, {x}); `*s.q` =
// (s, {field q}, {}); `*gp` = (global gp, {load}, {}); `(*ps)->data` = (ps, {load}, {data}); `owns(*p)` and `owns(p->t.x)` have no steps.
constexpr int kLoadStep {-1};
constexpr int field_step(int member)
{
    return -2 - member;
}
constexpr bool is_field_step(int step)
{
    return step <= -2;
}
constexpr int field_of_step(int step)
{
    return -2 - step;
}
// Whether the steps contain a load (the place is reached through a heap read; a `Field` step alone reads no heap).
bool steps_have_load(const std::vector<int>& via);
// The root keys of the places an invariant reaches (a pointer variable or a cell, by the variable's id): `kLocalSiteBase + var->id`.  A plain `Local` pointer
// variable with no steps and no member path (`owns(*q)`, every invariant atom of decisions 0040-0044) keeps `kNoPlaceKey`: it is compared by variable.
// The full place of an atom (decisions 0043 item 9, 0045 item 2): the root key of atom_place_key's rule, however long the steps and the path are, the steps
// and the member path.  The root is a Formal's index, `kGlobalSiteBase + global->id`, `kResultSiteKey` for the Result (an `ensures`), or in an invariant
// `kLocalSiteBase + var->id`; the atom's `a` is the root under any number of MemberAddr, Deref and Field nodes (an `Old` of a Formal under a Field counts as
// the Formal when it stands directly under a Field: in an `ensures` a Formal is its entry value either way); `valid()` is false for anything else.  Two atoms name one place iff roots, steps and
// paths are equal; the key is SYNTACTIC (it decides duplicates and `requires`/`ensures` partners only): overlap, separation and framing are decided on
// `Ref`s in the evaluated state, never by this key.
struct PlaceKey
{
    int root {kNoPlaceKey};
    // the steps from the root to the base pointer (see above); empty for every place without a load or a pointer leaf
    std::vector<int> via;
    std::vector<int> path; // the member indices from the base pointer's pointee; >= 0 only
    bool valid() const
    {
        return root != kNoPlaceKey;
    }
    bool operator==(const PlaceKey& o) const
    {
        return root == o.root && via == o.via && path == o.path;
    }
    bool operator!=(const PlaceKey& o) const
    {
        return !(*this == o);
    }
};
PlaceKey atom_place(const Expr& atom);
// Whether the atoms `a` (an `ensures` atom) and `b` (a `requires` atom) are partners: the same kind on the same place and, for the range atoms of record 0060 item 3, counts that are
// structurally equal (`same_pure_expr`; the place of a range atom is its parameter, the count is not in it) and offsets that are equal (`same_range_offset`, record 0065 item 8).  False when either has no place.
bool atom_partners(const Expr& a, const Expr& b);
// Record 0065 item 8: the offset of a range atom (`Expr::c`, null = absent = zero) and whether it is zero (absent, or the constant `0`).
inline const Expr* range_offset(const Expr& atom)
{
    return is_range_atom(atom.atom) ? atom.c : nullptr;
}
bool range_offset_is_zero(const Expr& atom);
// Whether two range atoms have the same offset: absent equals a constant 0; two present offsets are equal by `same_pure_expr`; absent against a non-zero offset is unequal.
bool same_range_offset(const Expr& a, const Expr& b);
// The root of a place expression (decision 0045 item 2): `e` under any number of MemberAddr, Deref and Field nodes (and an `Old` of a Formal directly under a Field), the
// first node that is none of them (a Formal, Result, GlobalAddr, Local, AddrOf, or anything else, which a caller refuses).  `*steps` (if given) receives the
// steps from the root outward, members included (so the steps of `member_root`'s path come last).  A read of a cell by name, a `Local` whose variable is
// `address_taken` (the root, kept as the Local node), counts as a load from the cell's address: its steps start with kLoadStep, as those of `Deref(AddrOf v)`
// do (root AddrOf), so the two spellings of one read have one key.
const Expr* place_root(const Expr* e, std::vector<int>* steps = nullptr);
// Strips MemberAddr nodes from a place expression: the root pointer expression (a Formal, Result, GlobalAddr, Local, AddrOf, ...) and, in `*path`
// (if given), the member indices from the root outward.
const Expr* member_root(const Expr* e, std::vector<int>* path = nullptr);
// The spelling of the place a Store/StoreE/Deref through `addr` writes or reads, for messages: the global's name for a `GlobalAddr` (`g`), "*" + `c_text`
// otherwise (empty when the operand has no spelling), the member place (`p->x`, `s.t.x`; decision 0043) for a MemberAddr.
std::string place_text(const Expr& addr);
// The text of an operand of a postfix `[i]`, `.m` or `->m`, as C needs it (decision 0059 item 4; invariant 7): a name or a postfix expression (`p`, `s.q`, `p->q`,
// `a[1]`, `f()`) stays as written, anything else (`*pp`, `p + 1`, `&x`) is parenthesized, so a loaded base reads `(*pp)[1]`, not `*pp[1]`.
std::string postfix_operand_text(const std::string& text);

// ---- user gotos (decision 0015 item 2) -------------------------------------------------------------------------

// Why a Goto is not accepted.  A Goto with label id L is accepted iff the Label with that id is a direct statement of a
// Block that is an ancestor of the Goto, at an index after the one holding the Goto, with no Decl WITH an initializer of that
// Block between the two (a Decl without one may be jumped over, decision 0019 item 6).  Otherwise: `no_label` (no such Label in the function), `skips_declaration` (`variable` names the variable),
// `backward` (the Label comes before the Goto in a pre-order walk) or `enters` (anything else).
struct GotoProblem
{
    const Stmt* go {nullptr};
    enum class Kind
    {
        backward,
        enters,
        skips_declaration,
        no_label
    } kind {Kind::no_label};
    std::string label;    // the user's name of the label (empty for no_label)
    std::string variable; // skips_declaration: the variable
};
// The problems of the Gotos of `f`'s body (none for a function without a body).  check_program reports each one as an
// internal error: the encoder rejects them first, with a diagnostic at the C/C++ line.
std::vector<GotoProblem> goto_problems(const Function& f);

// ---- the standards' conversion rules (the one place they are implemented) -----------------------------------------

// Integer promotion of an integer type (C23 6.3.1.1, C++ [conv.prom]): a type with fewer bits than `int`
// becomes `int` (all its values fit); every other type is unchanged.  (`bool` is not an IntType: the encoder
// converts it with `bool_to_int` first.)
const IntType* promoted(Program& p, const IntType* t);

// The usual arithmetic conversions of two ALREADY PROMOTED integer types (C23 6.3.1.8, C++ [expr.arith.conv]),
// by (bits, signedness): equal signedness gives the wider type; otherwise the unsigned operand wins when it
// is at least as wide as the signed one, else the signed one (it can represent every value of the narrower
// unsigned type).  Types of equal width and different signedness give the unsigned type; this agrees with the
// standards' rank rule (`long long` + `unsigned long` is `unsigned long long`: same shape).
const IntType* usual_arithmetic(Program& p, const IntType* a, const IntType* b);

// ---- the builder -------------------------------------------------------------------------------------------------

// Decision 0064 items 4 and 13 (Part E): whether the NODE `e` is the address of an array object, by its kind alone (the caller tests its type): the address of an array local (`AddrOf`), of a
// global or `static` array (`GlobalAddr`), of an array member (`MemberAddr`) or of a row of an array of arrays (an `ElemAddr`).  An element of such an address is an element of the array.
// Any other node typed pointer to an array, a row parameter `T (*a)[M]` (a `Local` or a `Formal`), is a pointer VALUE: element `i` of it is the row `i` (Builder::elem_addr types it so).
bool array_object_address(const Expr& e);
// Decision 0064 items 4 and 5 (Part E, slice 1): whether `a` is the address of a ROW of an automatic array local of arrays (`m[i]` of `m[i][j]`): an `ElemAddr` typed pointer to an array whose base is
// the address of an array local (`AddrOf`) or another such row.  A row is the base of an element address and nothing else (its type, a pointer to an array, is no value's).  The rows of a global,
// of a member, of a pointer and of a parameter are later slices'.
bool named_local_row(const Expr* a);
// Decision 0064 item 13 (Part E, slice 2): THE row-base predicate.  `a` is the address of a ROW: an `ElemAddr` typed pointer to an array, whose base chain of such `ElemAddr`s (`steps` of them, one index step
// each, outermost first in `RowBase::indexes`) ends in the address of an automatic array local (`Named`: `m[i]`) or in a row PARAMETER's own copy or formal (`Param`: `a[i]` of `T (*a)[M]`, the row is a
// slot of the pointer's block).  Slice 3 adds the global, `static` and member kinds.  The node `a` itself is the base of an element address and nothing else.
struct RowBase
{
    enum class Kind
    {
        None,
        Named,
        Param,
        Global,
        Member
    };
    Kind kind {Kind::None};
    // the root: the `AddrOf` of the array local (Named), the `Local` or `Formal` row pointer (Param), the `GlobalAddr` of a global or `static` local matrix (Global), the `MemberAddr` of a matrix member (Member, slice 3b)
    const Expr* root {nullptr};
    // the ElemAddr nodes from `a` down to the one over the root: one per index step (indexes[0] is `a` itself)
    std::vector<const Expr*> indexes;
};
RowBase row_base(const Expr* a);

// Builds nodes in a Program.  It computes each node's `type` from its operands without checking them (an
// ill-typed tree is built as is, with the type of its first operand, and rejected by check_program).
class Builder
{
public:
    explicit Builder(Program& p) : p_(p) {}
    Program& program()
    {
        return p_;
    }

    // Expressions.
    const Expr* int_const(Type int_type, std::string decimal, SrcLoc loc);
    const Expr* bool_const(bool value, SrcLoc loc);
    const Expr* local(const Var* v, SrcLoc loc);                        // a local or a parameter's copy
    const Expr* formal(const Function& f, int param_index, SrcLoc loc); // the entry value (contracts only)
    const Expr* result(const Function& f, SrcLoc loc);                  // `ensures` only
    const Expr* old(const Expr* e, SrcLoc loc);                         // `ensures` only
    const Expr* unary(UnaryOp op, const Expr* a, SrcLoc loc);
    const Expr* binary(BinaryOp op, const Expr* a, const Expr* b, SrcLoc loc);
    const Expr* cond(const Expr* c, const Expr* a, const Expr* b, SrcLoc loc);
    const Expr* convert(Type to_int_type, const Expr* a, bool explicit_cast, SrcLoc loc);
    const Expr* to_bool(const Expr* a, SrcLoc loc);                       // a != 0
    const Expr* bool_to_int(Type to_int_type, const Expr* a, SrcLoc loc); // a ? 1 : 0
    const Expr* call(const Function* callee, std::vector<const Expr*> args, SrcLoc loc);
    // Record 0075 item 6: a call of a function that holds a string atom in its `requires`; `str_args` has exactly one entry per `string_params(*callee)`, in parameter order (check_program, S9).
    const Expr* call(const Function* callee, std::vector<const Expr*> args, SrcLoc loc, std::vector<StrArg> str_args);
    // An application of the read `pure` function `callee` (record 0062 item 5): type = callee->ret, `text` the site's spelling (`sum_to(a, n)`) for messages.
    const Expr* apply(const Function* callee, std::vector<const Expr*> args, std::string text, SrcLoc loc);
    // `note` says what the obligation's own position is ("in the default argument", "in the macro"); empty: the default.
    const Expr* report_at(const Expr* a, SrcLoc loc, std::string note = "");
    // Record how the program spells the node's type ("signed char"); returns `e`.  For messages only.
    const Expr* spelled(const Expr* e, std::string c_type_name);
    // Record the node's source spelling (`Expr::c_text`: "p", "*p", "&x"); returns `e`.  For messages only.
    const Expr* text(const Expr* e, std::string c_text);
    // An atom of a contract (decision 0037 item 5): `ptr` is a `Formal` of pointer type (c_text "p" when the encoder set it), `amount` the
    // number of the ghost amount (see Expr::Kind::Atom).  Type Bool.  c_text: "owns(*p)", "reads(*p)" or "live(p)" when `ptr` has a spelling.
    const Expr* atom(AtomKind kind, const Expr* ptr, int amount, SrcLoc loc);
    // A COUNTED block atom (record 0065 items 16 and 21, M4.5e2 Part H1): `owns_block(ptr, count)`, an `OwnsBlock` atom whose `b` is the count (an `Int` `Formal` of the view).
    // check_program accepts it only on the `Result` of a bodiless, trusted, platform allocation view with `result_init` `RefToUninit` (counted_block_rule in check.cpp).
    // c_text: "owns_block(p, n)" when both operands have a spelling (the plain atom's text otherwise).
    const Expr* counted_block_atom(const Expr* ptr, const Expr* count, SrcLoc loc, bool zero_line = false);
    // An atom on a global (decision 0041): `ptr` is a GlobalAddr; c_text "owns(g)" / "reads(g)".  `implicit` marks the Owns the encoder adds for a `static`
    // local (item 12).  Same as atom() otherwise (the atom's `a` is the GlobalAddr).
    const Expr* global_atom(AtomKind kind, const Expr* global_addr, int amount, SrcLoc loc, bool implicit = false);
    // A range atom (record 0060 item 3): `kind` is OwnsRange or ReadsRange, `ptr` a `Formal` of pointer type (the atom's `a`), `count` an integer expression (the
    // atom's `b`), `amount` as for atom().  Type Bool.  c_text: "owns_range(p, n)" or "reads_range(p, n)" when both operands have a spelling.
    // Record 0065 item 8: `offset` (an integer expression, null = absent = zero) is the atom's third operand `c`; a constant 0 is dropped to absent (so `p + 0` is `p`, byte for byte); with a non-zero one the encoder spells the atom's `c_text`.
    const Expr* range_atom(AtomKind kind, const Expr* ptr, const Expr* count, int amount, SrcLoc loc,
                           const Expr* offset = nullptr);
    // Record 0075 item 17: the entry `int main(int argc, char **argv)` holds `argv[0 .. argc]` as the read-range place of one synthetic `requires` clause `reads_range(argv, argc + 1)` (amount number 0,
    // `Clause::entry_args` set), which prints no `requires` row (the entry's rows are program_start's).  The encoder calls it once, after its own checks of `main`'s contract and before the body and its
    // annotations are encoded.  `entry` has exactly two parameters and no `requires` yet (std::logic_error otherwise).
    void give_entry_args(Function& entry, SrcLoc loc);
    // Record 0075 item 4: `cerastes_strlen(p)`: `formal` is a `Formal` of a pointer parameter, `size_t_type` the integer type of size_t.  Kind StrLen, type `size_t_type`; the encoder sets c_text.
    const Expr* str_len(const Expr* formal, Type size_t_type, SrcLoc loc);
    // Record 0078 item 12: `cerastes_string(r)` on a result (Kind StrResult, Bool) and `cerastes_strlen(r)` behind it (Kind StrRest, type `size_t_type`): `result` is a `Result`,
    // `formal` a `Formal`, both of one pointer type (std::logic_error otherwise).  c_text "cerastes_string(r)" / "cerastes_strlen(r)" when `result` has a spelling (give the result
    // its binder name with `text` first).
    const Expr* str_result(const Expr* result, const Expr* formal, SrcLoc loc);
    const Expr* str_rest(const Expr* result, const Expr* formal, Type size_t_type, SrcLoc loc);
    // Record 0075 item 3: the string atom `cerastes_owns_string(p)` (kind OwnsRange) or `cerastes_string(p)` (ReadsRange) on the pointer `Formal` `formal`: a range atom with `string_atom` set,
    // `b` = `Binary(Add, StrLen(formal), Const "1")` of `size_t_type`, `c` null; `amount` numbered as range_atom() (the requires atoms 0, 1, ..., an ensures atom the number of the requires
    // atom it returns).  c_text "cerastes_string(p)" / "cerastes_owns_string(p)" when `formal` has a spelling.
    const Expr* string_atom(AtomKind kind, const Expr* formal, Type size_t_type, int amount, SrcLoc loc);

    // Record 0076 items 2 and 4: the value of a designator of `f` where a pointer to `k` is expected: a `Const` of `k->value_type` whose value is `f`'s number, c_text
    // `f`'s name (override with `text` for `&f`).  Registers `f` as an implementer of `k` at `loc` (Program::fn_convert), so no value exists without its branch.
    const Expr* fn_value(FnType* k, const Function* f, SrcLoc loc);
    // The null pointer to `k`: the `Const` "0" of `k->value_type`.
    const Expr* fn_null(const FnType* k, SrcLoc loc);

    // Pointers (decision 0032).  `ptr_type` is a Ptr type from Program::pointer_to.
    const Expr* null_const(Type ptr_type, SrcLoc loc);
    // `&v`: type Ptr(v->type); c_text "&" + v->name.  `v` must be a cell (Function::mark_address_taken) for check_program to accept it.
    const Expr* addr_of(const Var* v, SrcLoc loc);
    // `&g` of a global or `static` local (decision 0041): type Ptr(g->type); c_text "&" + g->c_name.  `deref` of it has c_text `g`.
    const Expr* global_addr(const Global* g, SrcLoc loc);
    // Record 0075 item 8 (M4.6 Part C1): `LIT_<id>()`, the address of cell 0 of the string literal `l` (Program::add_literal): type `Ptr(l->element)`; c_text `"<the text>"` is the encoder's
    // (Builder::text); a subscript, `&"abc"[i]` and `"abc" + i` are `elem_addr` over it.
    const Expr* literal_addr(const Literal* l, SrcLoc loc);
    // `*addr` as a read: type = addr's pointee (an ill-typed `addr` is built with its own type and rejected by check_program); c_text
    // "*" + addr->c_text when the operand has one.
    const Expr* deref(const Expr* addr, SrcLoc loc);
    // `&a->m` (decision 0043): `a` a pointer to a struct, `index` the member's index; type Ptr(the member's type) (an ill-typed `a` or an index out of range
    // is built with `a`'s type and rejected by check_program).  c_text "&" + the place spelling (see Expr::Kind::MemberAddr); `deref` of it is `p->m`.
    const Expr* member_addr(const Expr* a, int index, SrcLoc loc);
    // `&base[index]` (decision 0059 item 4): `base` a pointer, `index` an Int; type = `base`'s type, or a pointer to the element type when `base` is
    // a pointer to an array (`addr_of` of an array local, the decay) (an ill-typed `base` or `index` is built as is and
    // rejected by check_program).  c_text "&" + the place spelling (see Expr::Kind::ElemAddr); `deref` of it is `a[i]` / `p[i]`.
    // Record 0065 item 2: `form` `Add` builds `base + index` and `Sub` builds `base - index` (the node's `elem_form`; type, rows and checks as for the subscript, the
    // `Sub` offset `offset_of(base) - index`); their c_text is the expression (`p + i`, no `&`), the place spelling of a `deref` of them `*(p + i)` and of a member
    // of one `(p + i)->m`.  `Subscript` (the default) is `&base[index]` exactly as before: every earlier caller is untouched.
    const Expr* elem_addr(const Expr* base, const Expr* index, SrcLoc loc, ElemForm form = ElemForm::Subscript);
    // `a - b` of two pointers (record 0065 item 4): a PtrDiff of type `result` (the IL's, a signed integer).  An ill-typed operand is built as is and refused by check_program.
    const Expr* ptr_diff(const Expr* a, const Expr* b, Type result, SrcLoc loc);
    // An instance of the read predicate `predicate` over the pointer expression `arg` (record 0069 item 2): an `Instance` of type Bool; `text` is the site's spelling
    // (`cell(c)`).  An ill-typed use (a callee that is no predicate, an argument that is no pointer) is built as is and refused by check_program.
    const Expr* instance(const Function* predicate, const Expr* arg, std::string text, SrcLoc loc);
    // `unfolding instance in value` (record 0069 item 8): an `Unfolding` of `value`'s type; `instance` an `Instance` over a `Formal`.  The whole `pure_body` of a getter, nowhere else.  `text` is the
    // site's spelling.  An ill-placed one is built as is and refused by check_program.
    const Expr* unfolding(const Expr* instance, const Expr* value, std::string text, SrcLoc loc);
    // `cerastes_old_value(apply)` (record 0069 item 10, record 0070 item 9): an `OldValue` of `apply`'s type; `apply` an `Apply` of a getter over bare `Formal`s.  `ensures` and a loop invariant only.  An ill-placed one is built as is.
    const Expr* old_value(const Expr* apply, std::string text, SrcLoc loc);
    // Sequences (record 0074 items 2 and 11; M4.5f3 Part A1): see Expr::Kind::SeqEmpty..SeqEq.  Like `binary` they take the type from the operands and leave the rules to
    // check_program; a null operand, or an operand that is not a sequence (an integer where one is named), is a std::logic_error.  `seq_empty`'s `seq_type` is a Seq type;
    // `seq_one`'s type is the sequence of `e->type`; `seq_len`'s `size_type` is `size_t`'s integer type; `seq_at`'s type is the element type.
    const Expr* seq_empty(Type seq_type, std::string text, SrcLoc loc);
    const Expr* seq_one(const Expr* e, std::string text, SrcLoc loc);
    // `exact` (record 0074 item 6): see Expr::len_exact; the default is the length that gets its `conversion` row.
    const Expr* seq_len(const Expr* s, Type size_type, std::string text, SrcLoc loc, bool exact = false);
    const Expr* seq_at(const Expr* s, const Expr* i, std::string text, SrcLoc loc);
    const Expr* seq_concat(const Expr* s, const Expr* t, std::string text, SrcLoc loc);
    const Expr* seq_take(const Expr* s, const Expr* n, std::string text, SrcLoc loc);
    const Expr* seq_drop(const Expr* s, const Expr* n, std::string text, SrcLoc loc);
    const Expr* seq_eq(const Expr* s, const Expr* t, std::string text, SrcLoc loc);
    // `a.m[index]` (decision 0063 items 4 and 13): element `index` of the array member `member` of the struct value `a`; type = the array member's element type (an
    // ill-typed `a`, a member that is no array or an index out of range is built with `a`'s type and rejected by check_program).  c_text: `a`'s followed by `.m[`, the
    // index's spelling (or constant value) and `]` when they have one.
    const Expr* elem_value(const Expr* a, int member, const Expr* index, SrcLoc loc);
    // `forall(f, args...)` over the bound variable `id` of integer type `t` (record 0061 item 5): `body` is a Bool that mentions the variable as
    // `bound(id, t, ...)` nodes; `text` is the site's spelling and `f_name` the function's.  A Bool.
    // `args` are the encoded trailing arguments in f's parameter order after the bound variable; the body reads them as `forall_arg(id, k, ...)`.
    const Expr* forall(int id, const IntType* t, const Expr* body, std::vector<const Expr*> args, std::string text,
                       std::string f_name, SrcLoc loc);
    // the bound variable `id` of an enclosing `forall` of integer type `t`; `text` is its spelling for messages (the parameter's name).
    const Expr* bound(int id, const IntType* t, std::string text, SrcLoc loc);
    // trailing argument `k` (0-based) of the enclosing `forall` of id `id` (record 0061 item 3): `type` is the argument's type, `text` the parameter's
    // spelling for messages.
    const Expr* forall_arg(int id, int k, Type type, std::string text, SrcLoc loc);
    // `a.m` (decision 0044 item 2): member `index` of the struct value `a`; type = the member's type (an ill-typed `a` or an index out of range is built with
    // `a`'s type and rejected by check_program).  c_text: `a`'s followed by `.m` when `a` has one.
    const Expr* field(const Expr* a, int index, SrcLoc loc);
    // A struct value of `struct_type` (a Struct type) built from one expression per leaf, in struct_value_leaves order (see Expr::Kind::Aggregate).
    const Expr* aggregate(Type struct_type, std::vector<const Expr*> args, SrcLoc loc);

    // Statements.
    // `init` null: a local declared without an initializer (decision 0019).
    const Stmt* decl(const Var* v, const Expr* init, SrcLoc loc);
    const Stmt* assign(const Var* v, const Expr* value, SrcLoc loc);
    const Stmt* expr_stmt(const Expr* e, SrcLoc loc);
    const Stmt* if_stmt(const Expr* c, const Stmt* then_body, const Stmt* else_body, SrcLoc loc);
    const Stmt* while_stmt(const Expr* c, std::vector<Clause> invariants, std::vector<Clause> measure, const Stmt* body,
                           SrcLoc loc);
    // A loop in any form (decision 0014).  `measure` is required for While and DoWhile and may be empty for DoOnce; `c` is the
    // condition (for DoOnce it is still encoded, for its obligations); `step` may be null; `jump_id` is from jump_id() (0: no
    // Break or Continue names this loop).
    const Stmt* loop(const Expr* c, std::vector<Clause> invariants, std::vector<Clause> measure, const Stmt* body,
                     const Stmt* step, LoopForm form, int jump_id, SrcLoc loc);
    // Records the position of `loop`'s keyword (Stmt::keyword_loc) and returns it; `loop` must be a node of this Builder's Program built by loop()/while_stmt().
    const Stmt* with_keyword_loc(const Stmt* loop, SrcLoc keyword);
    // Record 0077 item 10 (a kept walk's condition and `for` step dereference its cursor): the inserted `unfold`s of the condition go to the front of the loop's body (Stmt::at_head), those of the
    // step to the front of its `step`.  `loop` is a node of this Builder's Program built by loop(); a body or a step that is no Block is wrapped in one.  `unfolds` are from unfold_stmt(.., true).
    const Stmt* with_head_unfolds(const Stmt* loop, std::vector<const Stmt*> unfolds);
    const Stmt* with_step_unfolds(const Stmt* loop, std::vector<const Stmt*> unfolds);
    // Record 0078 item 2: records that the initialization of the frozen local `v` ends with `s` (Stmt::freezes) and returns `s`; `s` may already stand in a block.
    // std::logic_error when either is null or `s` freezes another variable.
    const Stmt* with_freezes(const Stmt* s, const Var* v);
    // Record 0077 item 11: the loop's `CERASTES_KEEPS`
    const Stmt* with_keeps(const Stmt* loop, KeepsClause keeps);
    const Stmt* switch_stmt(const Expr* scrutinee, const Stmt* body, int jump_id, SrcLoc loc);
    // null: `default`; a value needs the folded form below
    const Stmt* case_label(const Expr* value_or_null, SrcLoc loc);
    // `value` is the label as written (obligations checked in the prologue); `folded` is the front end's value (decision 0017 item 5).
    const Stmt* case_label(const Expr* value, std::string folded, SrcLoc loc);
    const Stmt* break_stmt(int target_jump_id, SrcLoc loc);
    const Stmt* continue_stmt(int target_jump_id, SrcLoc loc);
    int jump_id()
    {
        return p_.fresh_jump_id();
    }
    const Stmt* return_stmt(const Expr* value_or_null, SrcLoc loc);
    const Stmt* check(const Expr* e, SrcLoc loc, bool from_assert = false);
    const Stmt* goto_stmt(int label_id, SrcLoc loc);
    const Stmt* label_stmt(int label_id, std::string name, SrcLoc loc);
    const Stmt* block(std::vector<const Stmt*> stmts, SrcLoc loc);
    // A Block with the position of its closing brace, where leaving the scope of its cells is reported (decision 0032 item 8).
    const Stmt* block(std::vector<const Stmt*> stmts, SrcLoc loc, SrcLoc end_loc);
    // `*addr = value` (decision 0032): `value` has the pointee's type.
    const Stmt* store(const Expr* addr, const Expr* value, SrcLoc loc);
    // C's zero fill of the array at `addr` (decision 0063 items 4 and 6): a pointer to an array type; see Stmt::Kind::ArrayZero.
    const Stmt* array_zero(const Expr* addr, SrcLoc loc);
    // The copy of the array at `source` into the array at `dest` (decision 0063 items 4 and 13): two pointers to the same array type; see Stmt::Kind::ArrayCopy.
    const Stmt* array_copy(const Expr* dest, const Expr* source, SrcLoc loc);
    // `fold` / `unfold` of the instance `instance` (record 0069 items 2 and 6; Stmt::Kind::Fold, Unfold): `instance` is an `Expr::Kind::Instance` over a pointer variable.
    // `inserted`: record 0071 item 6, the statement is cerastes's (the reader's `unfold` before a dereference), not the user's.
    const Stmt* fold_stmt(const Expr* instance, SrcLoc loc, bool inserted = false);
    const Stmt* unfold_stmt(const Expr* instance, SrcLoc loc, bool inserted = false);
    // The reader's inserted `unfold` of a chain with its condition (record 0073 item 19; Stmt::when, when_extent, when_head_only).  `when` may be null: item 18's statement, `extent` and
    // `head_only` are then dropped.
    const Stmt* chain_unfold_stmt(const Expr* instance, SrcLoc loc, const Expr* when, int extent, bool head_only);
    // Item 19, once the body of `f` is built: unless `holds_written_fold(f->body)`, `when`, `when_extent` and `when_head_only` are taken off every inserted `Unfold` of it, so that `f` is item
    // 18's, byte for byte.  With such a step nothing changes.  A null `f` or a function without a body is left alone.
    void settle_chain_conditions(const Function* f);
    // A ghost local's declaration and assignment (record 0074 items 13 (b) and 15; Stmt::Kind::GhostDecl, GhostAssign): `v` is a Var from Function::new_ghost_local, the expression an annotation expression of its type.
    const Stmt* ghost_decl(const Var* v, const Expr* init, SrcLoc loc);
    const Stmt* ghost_assign(const Var* v, const Expr* value, SrcLoc loc);
    // A lemma call (record 0074 items 16 and 18; Stmt::Kind::GhostCall): `call` is `call(lemma, args, loc)`, the statement's `expr`.
    const Stmt* ghost_call(const Expr* call, SrcLoc loc);
    // `*addr op= rhs`, `++*addr` and `(*addr)--` as Stores, with the computation and the conversions of compound_assign (below): the
    // stored value is `(T)((C)(*addr) op (C)rhs)` where `*addr` is a Deref sharing the `addr` node.  The pointee must be an Int (anything
    // else is built ill-typed and rejected by check_program).
    const Stmt* compound_store(const Expr* addr, BinaryOp op, const Expr* rhs, SrcLoc loc);
    const Stmt* inc_dec_store(const Expr* addr, bool increment, SrcLoc loc);

    // Effects used as values (decision 0020).  The statement forms below stay as they are: a top-level assignment is an `Assign`.
    // `value` has `v`'s type (the encoder converts it as for `assign`).  The node's type is `v`'s; its value is `value`.
    const Expr* assign_expr(const Var* v, const Expr* value, SrcLoc loc);
    // `x op= rhs` as a value: the same computation type and conversions as compound_assign; the value is the new value of `x`.
    const Expr* compound_assign_expr(const Var* x, BinaryOp op, const Expr* rhs, SrcLoc loc);
    // `++x` (post false: the new value), `x++` (post true: the old value, yields_old); `--` likewise.  The old value is one shared
    // `Local x` node (`b`), also used inside the stored expression.
    const Expr* inc_dec_expr(const Var* x, bool increment, bool post, SrcLoc loc);
    // `*addr = value` as a value (decision 0039 item 2): a StoreE of type `value`'s type (the pointee's); `value` has the pointee's type.
    const Expr* store_expr(const Expr* addr, const Expr* value, SrcLoc loc);
    // `*addr op= rhs` as a value (the new value), with compound_store's computation: the stored value reads a Deref sharing `addr`.
    const Expr* compound_store_expr(const Expr* addr, BinaryOp op, const Expr* rhs, SrcLoc loc);
    // `++*addr` (post false: the new value), `(*addr)++` (post true: the old value, yields_old with `b` the shared Deref); `--` likewise.
    const Expr* inc_dec_store_expr(const Expr* addr, bool increment, bool post, SrcLoc loc);
    // `a, b`: the value of `b` after `a`.  `a` may be a void call; `b` must not be void.
    const Expr* comma(const Expr* a, const Expr* b, SrcLoc loc);

    // `x op= rhs` and `++x`, `x++`, `--x`, `x--` as statements (0010 item 6).  The IL does not give the
    // computation type (P2), so these compute it with the rules above and expand to
    //     x = (T_x)( (C)x  op  (C)rhs )                      op in Add Sub Mul Div Rem BitAnd BitOr BitXor, C = usual arithmetic
    //                                                          conversions of promoted(T_x) and promoted(type of rhs)
    //     x = (T_x)( (C)x  op  rhs )                         op in Shl Shr, C = promoted(T_x); the count keeps its type
    //     x = (T_x)( (C)x +/- (C)1 )                         C = usual arithmetic conversions of promoted(T_x) and int
    // The conversion back to T_x is a checked conversion (a narrowing to a signed type is an error, 0010 item 5).
    // `x` must be an Int variable and `rhs` an Int expression (the encoder converts a bool with bool_to_int, and
    // rejects ++/-- on bool); anything else is built as an ill-typed Assign that check_program rejects.  Every
    // generated node has position `loc`, the operator's.
    const Stmt* compound_assign(const Var* x, BinaryOp op, const Expr* rhs, SrcLoc loc);
    const Stmt* inc_dec(const Var* x, bool increment, SrcLoc loc);

private:
    // `(T_x)((C)xval op (C)rhs)`: the stored value of a compound assignment (see compound_assign); `xval` is the read of the object, of
    // type `xt`.
    const Expr* compound_value(const Type& xt, const Expr* xval, BinaryOp op, const Expr* rhs, SrcLoc loc);
    Program& p_;
};

} // namespace cerastes::vir
