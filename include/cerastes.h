// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// <cerastes.h>: the annotation macros and the specification functions
// (decision 0008).  It includes no other header, but for the run-time opt-in below.
//
// With the cerastes front end each CERASTES_* macro expands to the attribute it
// stands for (decision 0006).  The front end is recognised by the attributes
// themselves (__has_cpp_attribute / __has_c_attribute of cerastes::requires is 1
// there and 0 in any other compiler), not by the macro __CERASTES__ that the front
// end also defines, so that undefining that macro cannot silently drop the
// contracts.  (The front end rejects a source-level #undef or #define of
// __CERASTES__.)  With any other compiler the contract and statement macros expand
// to nothing, and CERASTES_PREDICATE and CERASTES_PURE expand to `inline`.
// Tampering with the macros of this header is not supported.
//
// Write CERASTES_PREDICATE and CERASTES_PURE first in the declaration, before
// `static`, `constexpr` and the return type.  `cerastes verify` reads a CERASTES_PURE function that has a body in the file and is applied in an annotation
// or carries a contract (decision 0062): its body, contract and termination are checked, and a call of it in a contract, a loop invariant or a CERASTES_CHECK is
// an application of the function; a call in code is still an error.  CERASTES_OWNING marks a pointer parameter: the function owns its
// pointee unless the pointer is null (decision 0040 item 3).  Write it before the parameter's type or after its name.
// CERASTES_OWNING_N(n) marks a pointer parameter that owns the elements p[0..n) unless the pointer is null, `n` an earlier parameter or an expression over
// earlier parameters and constants (decision 0060 item 13).
// CERASTES_UNINIT marks an automatic local declared without an initializer (documentation, checked by --strict-init);
// CERASTES_REF_TO_UNINIT and CERASTES_MUST_INIT mark a pointer parameter whose pointee need not have a value on entry, and
// (must_init) has one on return (P4222's markers, decision 0042).  Each parameter marker needs an owns(*p) (or an owns_range(p, n)) in the contract.
// CERASTES_REF_TO_UNINIT also marks a pointer member of a structure: the object it points to may have no value (decision 0058
// item 4); beside CERASTES_OWNING the member's buffer may be allocated and not yet written.
// CERASTES_NOT_INVALIDATING marks a pointer parameter whose function leaves what the pointer reaches in place: whatever the
// contract takes through it comes back, and every pointer on the way to it is unchanged (P4418R0, decision 0058).
#ifndef CERASTES_H
#define CERASTES_H

#if defined(__cplusplus) && defined(__has_cpp_attribute)
#  if __has_cpp_attribute(cerastes::requires)
#    define CERASTES_ATTRIBUTES_ 1
#  endif
#elif !defined(__cplusplus) && defined(__has_c_attribute)
#  if __has_c_attribute(cerastes::requires)
#    define CERASTES_ATTRIBUTES_ 1
#  endif
#endif

// Fails closed (0008 item 2): without these attributes refuse the program.  Not #error: verify preprocesses so (0011).
#if defined(__CERASTES__) && !defined(CERASTES_ATTRIBUTES_)
// clang-format off
#  ifdef __cplusplus
static_assert(false, "cerastes.h: the cerastes front end is running (__CERASTES__ is defined) but the cerastes attributes are not available (check that __cplusplus, __STDC_VERSION__ and __has_cpp_attribute / __has_c_attribute were not changed); contracts would be dropped");
#  else
_Static_assert(0, "cerastes.h: the cerastes front end is running (__CERASTES__ is defined) but the cerastes attributes are not available (check that __cplusplus, __STDC_VERSION__ and __has_cpp_attribute / __has_c_attribute were not changed); contracts would be dropped");
#  endif
// clang-format on
#endif
// The opt-in (record 0008, "Amended by S17"): `-DCERASTES_RUN_CONTRACTS=1` or `=2` on the command line of an ordinary
// C++26 compiler turns the contract macros into contracts that the program checks while it runs; those forms are
// cerastes_run.h.  The front end never reads it, and in C the opt-in does nothing.  Otherwise everything is as below.
#if defined(CERASTES_RUN_CONTRACTS) && defined(__cplusplus) && !defined(CERASTES_ATTRIBUTES_) && !defined(__CERASTES__)
#  include "cerastes_run.h"
#else
#ifdef CERASTES_ATTRIBUTES_
#  define CERASTES_REQUIRES(...) [[cerastes::requires(__VA_ARGS__)]]
#  define CERASTES_PRE(...) [[cerastes::requires(__VA_ARGS__)]]
#  define CERASTES_ENSURES(...) [[cerastes::ensures(__VA_ARGS__)]]
#  define CERASTES_POST(...) [[cerastes::ensures(__VA_ARGS__)]]
#  define CERASTES_INVARIANT(...) [[cerastes::invariant(__VA_ARGS__)]]
#  define CERASTES_KEEPS(...) [[cerastes::keeps(__VA_ARGS__)]]
#  define CERASTES_DECREASES(...) [[cerastes::decreases(__VA_ARGS__)]]
#  define CERASTES_CHECK(...) [[cerastes::check(__VA_ARGS__)]]
#  define CERASTES_FOLD(...) [[cerastes::fold(__VA_ARGS__)]]
#  define CERASTES_UNFOLD(...) [[cerastes::unfold(__VA_ARGS__)]]
#  define CERASTES_PREDICATE [[cerastes::predicate]] inline
#  define CERASTES_PURE [[cerastes::pure]] inline
#  define CERASTES_OWNING [[cerastes::owning]]
#  define CERASTES_OWNING_N(n) [[cerastes::owning(n)]]
#  define CERASTES_UNINIT [[cerastes::uninit]]
#  define CERASTES_REF_TO_UNINIT [[cerastes::ref_to_uninit]]
#  define CERASTES_MUST_INIT [[cerastes::must_init]]
#  define CERASTES_NOT_INVALIDATING [[cerastes::not_invalidating]]
#else
#  define CERASTES_REQUIRES(...)
#  define CERASTES_PRE(...)
#  define CERASTES_ENSURES(...)
#  define CERASTES_POST(...)
#  define CERASTES_INVARIANT(...)
#  define CERASTES_KEEPS(...)
#  define CERASTES_DECREASES(...)
#  define CERASTES_CHECK(...)
#  define CERASTES_FOLD(...)
#  define CERASTES_UNFOLD(...)
#  define CERASTES_PREDICATE inline
#  define CERASTES_PURE inline
#  define CERASTES_OWNING
#  define CERASTES_OWNING_N(n)
#  define CERASTES_UNINIT
#  define CERASTES_REF_TO_UNINIT
#  define CERASTES_MUST_INIT
#  define CERASTES_NOT_INVALIDATING
#endif

// The C spellings of the specification functions (decisions 0029 item 3, 0037 item 5), declared in C and in C++ alike so that a header shared
// by both writes one spelling.  Declared, never defined, like the C++ forms below: a call that reaches run time is a link error naming a
// cerastes_ function.  Each takes a place (`cerastes_owns(*p)`, `cerastes_reads(*p)`) or a pointer (`cerastes_live(p)`) through C23's
// variadic declaration without a named parameter.  `cerastes_owns_block(p)` takes a pointer: the whole heap block `p` starts, with write
// permission (decision 0047 item 4).  `cerastes_owns_vlibc_block(p)` is the same for a block of vlibc's allocator
// (`vlibc_malloc` and its family; decision 0052 item 7: C programs only, the front end rejects it in C++ like vlibc's
// allocations).  `cerastes_owns_block(p, size)` and `cerastes_zeroed(p)` are vlibc's own (the allocation contracts of
// `malloc` and `calloc`; the front end rejects them in a program's contracts).  `cerastes_owns_range(p, n)` and `cerastes_reads_range(p, n)` take a
// pointer parameter and a count: the elements `p[0..n)` (decision 0060: write permission, or a read fraction; both imply `p != NULL`).
// `cerastes_forall(f, args...)` is the quantifier of C and of C++ alike (decision 0061): `f` is a `pure` function (written `f` or `&f`) that returns `bool` and whose
// body is one `return E;`; its first parameter, an integer, is the quantified variable and its other parameters, in order, take the `args` (each of the parameter's own
// type, reading no memory).  It is inlined where `cerastes_forall` stands and means that `E` holds for every value of the first parameter's type.  `E` reads the elements
// `p[i]`, `p[i + c]` or `p[i - c]` of a pointer parameter, which the matching argument gives (a pointer parameter of the function in a contract; a pointer variable or a local
// array in a loop invariant or a `check`).  In a contract, a loop invariant (that of a `do ... while (0)` too) and a `check` it stands as a `&&` conjunct, as an operand of `||` or
// as an arm of `?:` (on the left of `||` only where the right side holds no second quantifier, ownership or reading annotation or predicate instance; in the `requires` of a `pure`
// function only as a conjunct).  On the left of `||` anywhere, on either side of `||` or in an arm in a loop invariant or a `check`, and in the invariant of a `do ... while (0)`, `E`
// reads no pointer (no array of pointers, no pointer member) and uses no pointer argument's value (`q != NULL`; reading through it is accepted), and no argument compares
// or converts a pointer (`p != NULL`); in the invariant of a `do ... while (0)` it reads no member at all and no argument reads memory.
// `!cerastes_forall(...)` stands only as the right operand of `||` that is a `pure` function's whole `ensures` clause (decision 0075 item 14).
// `cerastes::forall` below is the lambda form, which verification does not read yet: write this one.
// `cerastes_old(e)` takes a place and is
// a macro over `__typeof__` (accepted by clang,
// gcc and the front end in both languages); it is only ever expanded inside a contract macro, which expands to nothing in another
// compiler.
// `cerastes_unfolding(P, e)` (decision 0069 items 9 and 11) is the value `e` read inside the instance `P` of a predicate: in the body of a
// getter (a `pure` function whose `requires` holds instances) and as a value in a contract.  With the front end it is
// `(cerastes_unfolding_(P), (e))`, a comma over a call of a specification function that the front end reads and never runs; with another
// compiler it is `(e)`, so that a getter's body compiles and runs as the plain read.  `cerastes_old_value(e)` is the entry value of a getter's
// application or of a direct `cerastes_unfolding(P, e)`, the one in an `ensures`; it is a macro over `__typeof__` like `cerastes_old`, only
// ever expanded inside a contract macro, so with another compiler it expands to nothing with its contract.
// `CERASTES_KEEPS(when, then)` (record 0077 item 11) is a loop clause beside `CERASTES_INVARIANT` on a walk over a user's predicate: under the condition `when` the loop keeps the part it has
// passed, so that the whole satisfies `then` afterwards; `CERASTES_KEEPS()` is `(true, true)`.  `cerastes_whole(g(v))`, `g` a getter and `v` the walking pointer, is the value of `g` over the
// whole; it stands in `then` only.  It may stand on a `while` or `for` loop whose invariant holds one instance `P(v)` of a list's predicate.
#ifdef __cplusplus
extern "C" {
bool cerastes_owns(...) noexcept;
bool cerastes_reads(...) noexcept;
bool cerastes_live(...) noexcept;
bool cerastes_owns_block(...) noexcept;
bool cerastes_owns_vlibc_block(...) noexcept;
bool cerastes_zeroed(...) noexcept;
bool cerastes_owns_range(...) noexcept;
bool cerastes_reads_range(...) noexcept;
// String atoms and the ghost length (record 0075 items 3 and 4): `cerastes_string(s)` and `cerastes_owns_string(s)` are atoms of a function's contract over a
// pointer parameter to a character type, `cerastes_strlen(s)` is a term of type `size_t`; the front end reads each by its routine and none is ever called.
bool cerastes_string(...) noexcept;
bool cerastes_owns_string(...) noexcept;
decltype(sizeof 0) cerastes_strlen(...) noexcept;
bool cerastes_forall(...) noexcept;
const void* cerastes_old_(const void*) noexcept;
bool cerastes_unfolding_(bool) noexcept;
const void* cerastes_old_value_(...) noexcept;
const void* cerastes_whole_(...) noexcept;
}
#else
_Bool cerastes_owns(...);
_Bool cerastes_reads(...);
_Bool cerastes_live(...);
_Bool cerastes_owns_block(...);
_Bool cerastes_owns_vlibc_block(...);
_Bool cerastes_zeroed(...);
_Bool cerastes_owns_range(...);
_Bool cerastes_reads_range(...);
_Bool cerastes_string(...);
_Bool cerastes_owns_string(...);
__typeof__(sizeof 0) cerastes_strlen(...);
_Bool cerastes_forall(...);
const void* cerastes_old_(const void*);
_Bool cerastes_unfolding_(_Bool);
const void* cerastes_old_value_(...);
const void* cerastes_whole_(...);
#endif
#define cerastes_old(e) (*(__typeof__(e)*)cerastes_old_(&(e)))
#define cerastes_old_value(e) (*(__typeof__(e)*)cerastes_old_value_((e)))
#define cerastes_whole(e) (*(__typeof__(e)*)cerastes_whole_((e)))
#ifdef CERASTES_ATTRIBUTES_
#  define cerastes_unfolding(P, e) (cerastes_unfolding_(P), (e))
#else
#  define cerastes_unfolding(P, e) (e)
#endif

#ifdef __cplusplus
// Specification functions: declared, never defined.  They may only be named in
// annotations and in the bodies of predicate and pure functions; a call that
// reaches run time is a link error naming a cerastes:: function.
namespace cerastes {
template <class T>
bool owns(const T& place) noexcept;
template <class T>
bool reads(const T& place) noexcept;
// live(p): `p` points into an object whose lifetime has not ended (decision 0028 item 3a); implies p != NULL.
template <class T>
bool live(const T* pointer) noexcept;
// owns_block(p): `p` is the start of a heap block and the function owns the whole block, with write permission (decision 0047 item 4).
// The two-argument form (a size in bytes) is vlibc's own and is rejected in a program's contracts.
template <class T>
bool owns_block(const T* pointer) noexcept;
template <class T>
bool owns_block(const T* pointer, decltype(sizeof 0) size) noexcept;
template <class T>
const T& old(const T& value) noexcept;
// forall(body, free...): body's first parameter is the quantified variable and
// its remaining parameters receive the trailing arguments, in order
// (decision 0006 item 9).
template <class F, class... Free>
bool forall(F body, const Free&... free) noexcept;
template <class T>
bool owns_range(const T* first, decltype(sizeof 0) count) noexcept;
// reads_range(p, n): the read fraction of the elements p[0..n) (decision 0060 item 2), owns_range's signature.
template <class T>
bool reads_range(const T* first, decltype(sizeof 0) count) noexcept;
// string(s), owns_string(s), strlen(s): the string atoms and the ghost length of record 0075 items 3 and 4 (`cerastes_string(s)` and its siblings, C++ spelling).
template <class T>
bool string(const T* s) noexcept;
template <class T>
bool owns_string(T* s) noexcept;
template <class T>
decltype(sizeof 0) strlen(const T* s) noexcept;
} // namespace cerastes
#endif

// Ghost sequences (decision 0074 items 1 and 2): `cerastes_seq(T)` is the type of finite sequences of values of the integer type `T` (not `bool`, not an
// enumeration), a pointer to a function type that returns `T` and takes a pointer to the incomplete structure `cerastes_seq_tag_`: a distinct, complete,
// scalar type to every compiler, never called.  The operations are macros over functions declared here and never defined; the front end reads each by its
// routine and its constant first operand and types every operand itself (the arguments pass through `...`).  No sequence is ever evaluated by a compiled
// program: it stands in annotations and in `pure` functions, which nothing compiled calls.  Written outside the attribute branch so that a `pure`
// function's body compiles natively under `-Wpedantic` in C23 and C++20.  `_at` is of type `T` and never an lvalue to the front end.
struct cerastes_seq_tag_;
typedef void (*cerastes_seq_any_)(void);
#define cerastes_seq(T) __typeof__(T (*)(struct cerastes_seq_tag_*))
#ifdef __cplusplus
extern "C" {
#endif
cerastes_seq_any_ cerastes_seq_new_(int, ...);
cerastes_seq_any_ cerastes_seq_op_(int, ...);
const void* cerastes_seq_at_(cerastes_seq_any_, ...);
__typeof__(sizeof 0) cerastes_seq_len_(cerastes_seq_any_);
#ifdef __cplusplus
}
#endif
#define cerastes_seq_empty(T) ((cerastes_seq(T))cerastes_seq_new_(0))
#define cerastes_seq_of(T, ...) ((cerastes_seq(T))cerastes_seq_new_(1, __VA_ARGS__))
#define cerastes_seq_len(s) (cerastes_seq_len_((cerastes_seq_any_)(s)))
#define cerastes_seq_at(s, i) (*(__typeof__((s)(0)) const*)cerastes_seq_at_((cerastes_seq_any_)(s), (i)))
#define cerastes_seq_concat(a, b) ((__typeof__(1 ? (a) : (b)))cerastes_seq_op_(0, (a), (b)))
#define cerastes_seq_take(a, n) ((__typeof__(a))cerastes_seq_op_(1, (a), (n)))
#define cerastes_seq_drop(a, n) ((__typeof__(a))cerastes_seq_op_(2, (a), (n)))

// The C++ spelling of a ghost sequence (decision 0074 item 12): `cerastes::seq<T>`, `T` as for `cerastes_seq(T)`.  Every member is declared and
// never defined, and means the C operation of the same name: the front end reads each by its routine and reads the class as the sequence type, so
// a function over it compiles to the same Viper as the C spelling.  No sequence is ever evaluated by a compiled program (a `pure` function's body
// is never called), so only the declarations are needed.  Every parameter and result is a sequence or an integer by value, except in the copy
// constructor and the copy assignment (they take a reference, as C++ requires): they are declared, never defaulted, so that every copy of a
// sequence is a call that names a routine of this header, and no move member is declared, so that the copy ones serve every copy.  The element
// constructor takes integers and nothing else (not a sequence of either spelling, not a pointer, not a null constant) and is `explicit`; the only
// implicit conversion is from `cerastes_seq(T)`, and the only conversion out is the member `c_seq()`.
#if defined(__cplusplus) && __cplusplus >= 202002L
namespace cerastes {
namespace detail_ {
template <class cerastes_a_, class cerastes_b_>
inline constexpr bool same_ = false;
template <class cerastes_a_>
inline constexpr bool same_<cerastes_a_, cerastes_a_> = true;
// the integer types a sequence's element constructor takes (a reserved name: no standard header may be included here)
template <class cerastes_u_>
inline constexpr bool integer_ = false;
template <>
inline constexpr bool integer_<bool> = true;
template <>
inline constexpr bool integer_<char> = true;
template <>
inline constexpr bool integer_<signed char> = true;
template <>
inline constexpr bool integer_<unsigned char> = true;
template <>
inline constexpr bool integer_<wchar_t> = true;
template <>
inline constexpr bool integer_<char8_t> = true;
template <>
inline constexpr bool integer_<char16_t> = true;
template <>
inline constexpr bool integer_<char32_t> = true;
template <>
inline constexpr bool integer_<short> = true;
template <>
inline constexpr bool integer_<unsigned short> = true;
template <>
inline constexpr bool integer_<int> = true;
template <>
inline constexpr bool integer_<unsigned> = true;
template <>
inline constexpr bool integer_<long> = true;
template <>
inline constexpr bool integer_<unsigned long> = true;
template <>
inline constexpr bool integer_<long long> = true;
template <>
inline constexpr bool integer_<unsigned long long> = true;
// the type of `cerastes_seq(T)`
template <class T>
using c_seq_t_ = T (*)(cerastes_seq_tag_*);
} // namespace detail_

template <class T>
class seq
{
public:
    seq() noexcept;
    seq(const seq&) noexcept;
    seq& operator=(const seq&) noexcept;
    template <class... cerastes_u_>
        requires(sizeof...(cerastes_u_) >= 1 && (detail_::integer_<cerastes_u_> && ...))
    explicit seq(cerastes_u_...) noexcept;
    // the one implicit conversion in: exactly `cerastes_seq(T)`, never a null constant (a template parameter deduced from the argument)
    template <class cerastes_p_>
        requires(detail_::same_<cerastes_p_, detail_::c_seq_t_<T>>)
    seq(cerastes_p_) noexcept;
    detail_::c_seq_t_<T> c_seq() const noexcept;
    decltype(sizeof 0) size() const noexcept;
    bool empty() const noexcept;
    template <class cerastes_i_>
        requires(detail_::integer_<cerastes_i_>)
    T operator[](cerastes_i_) const noexcept;
    T front() const noexcept;
    T back() const noexcept;
    template <class cerastes_n_>
        requires(detail_::integer_<cerastes_n_>)
    seq first(cerastes_n_) const noexcept;
    template <class cerastes_n_>
        requires(detail_::integer_<cerastes_n_>)
    seq last(cerastes_n_) const noexcept;
    template <class cerastes_i_>
        requires(detail_::integer_<cerastes_i_>)
    seq subseq(cerastes_i_) const noexcept;
    template <class cerastes_i_, class cerastes_j_>
        requires(detail_::integer_<cerastes_i_> && detail_::integer_<cerastes_j_>)
    seq subseq(cerastes_i_, cerastes_j_) const noexcept;
    seq operator+(seq) const noexcept;
    bool operator==(seq) const noexcept;
};
} // namespace cerastes
#endif

// Ghost code (decision 0074 items 13 to 18).  `CERASTES_LEMMA(G)` expands, under every compiler, to a file-scope static
// assertion that always holds (the anchor: a prefix written before the macro, such as `__attribute__((constructor))`,
// `alignas(8)` or `extern "C"`, binds to it in both readings, so it can never reach the next declaration of one reading and
// not the other), and, under cerastes only, the attribute declaration `[[cerastes::ghost(G)]];` that carries the lemma (the
// fork series, Part E; read by the back end for ghost locals and assignments, Part G, and for lemmas and their calls, Part
// L).  The macro carries its own `;` (a `;` left at file scope is a pedantic error to a C compiler).  The anchor is spelled
// `static_assert` in C++11 and later and in C23, `_Static_assert` in C11 and C17, `__extension__ _Static_assert` in C89 and
// C99 (gcc and clang), and a typedef of an array of one char before C++11 (a repeated identical typedef is allowed).  The C++ condition
// is the literal `true`: the verifier checks a static assertion's condition again in every function unless it is that bare literal (decision 0024).
#if defined(__cplusplus)
#  if __cplusplus >= 201103L
#    define CERASTES_LEMMA_ANCHOR_ static_assert(true, "cerastes lemma");
#  else
#    define CERASTES_LEMMA_ANCHOR_ typedef char cerastes_lemma_anchor_[1];
#  endif
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
#  define CERASTES_LEMMA_ANCHOR_ static_assert(1, "cerastes lemma");
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#  define CERASTES_LEMMA_ANCHOR_ _Static_assert(1, "cerastes lemma");
#else
#  define CERASTES_LEMMA_ANCHOR_ __extension__ _Static_assert(1, "cerastes lemma");
#endif

#ifdef CERASTES_ATTRIBUTES_
#  define CERASTES_GHOST(...) [[cerastes::ghost(__VA_ARGS__)]]
#  define CERASTES_LEMMA(...) CERASTES_LEMMA_ANCHOR_ [[cerastes::ghost(__VA_ARGS__)]];
#else
#  define CERASTES_GHOST(...)
#  define CERASTES_LEMMA(...) CERASTES_LEMMA_ANCHOR_
#endif
#endif

// The build's check (decision 0083 item 6), C++ only: `CERASTES_BUILT_WITH_LIBSTDCXX(16);` or `CERASTES_BUILT_WITH_LIBCXX(21);`, written after
// the program's includes, makes cerastes and every ordinary compiler refuse the file under another C++ library, another major version of it or
// one of the switches below, which change the library's ABI.  cerastes accepts the line as written: the macro's name in the file's own text,
// outside another macro and outside a preprocessor directive, with one decimal number.  Nor does it accept a line that could pass a build
// that it is there to stop: (i) one in a group whose condition names __CERASTES__, or in a file that such a group includes; (ii) one of a
// program whose own files define or undefine (`#define`, `#undef`, `push_macro`, `pop_macro`), in a skipped group too, a name that the line
// reads: one that it tests, `static_assert`, `__builtin_strcmp`, the check or a helper of it.  Nor a line in a group that the preprocessor
// skips: the line for another platform goes into a header that is included from that group.
#ifdef __cplusplus
#  define CERASTES_BUILD_TEXT_(x) #x
#  define CERASTES_BUILD_EXPANDED_(x) CERASTES_BUILD_TEXT_(x)
// a switch that the library always defines is tested by its value
#  define CERASTES_BUILD_VALUE_(library, name, value) \
    static_assert((name) == (value), "this program was verified with " library " with " #name "=" #value)
// a switch that is undefined by default is tested by its spelling: an undefined name stringifies to itself.  It is followed by `()`, so that a
// build that defines it as a function-like macro is seen too.  The builtin is named from the global scope, so that a name of a namespace
// around the line does not hide it
#  define CERASTES_BUILD_UNSET_(library, name)                                           \
    static_assert(::__builtin_strcmp(CERASTES_BUILD_EXPANDED_(name()), #name "()") == 0, \
                  "this program was verified with " library " without " #name)
// The closed list of switches, one line for each.
#  define CERASTES_BUILT_WITH_LIBSTDCXX(cerastes_major_)                             \
    static_assert(_GLIBCXX_RELEASE == (cerastes_major_),                             \
                  "this program was verified with libstdc++ " #cerastes_major_);     \
    CERASTES_BUILD_VALUE_("libstdc++ " #cerastes_major_, _GLIBCXX_USE_CXX11_ABI, 1); \
    CERASTES_BUILD_UNSET_("libstdc++ " #cerastes_major_, _GLIBCXX_DEBUG);            \
    CERASTES_BUILD_UNSET_("libstdc++ " #cerastes_major_, _GLIBCXX_DEBUG_PEDANTIC);   \
    CERASTES_BUILD_UNSET_("libstdc++ " #cerastes_major_, _GLIBCXX_PARALLEL);         \
    CERASTES_BUILD_UNSET_("libstdc++ " #cerastes_major_, _GLIBCXX_USE_POSIX_SEMAPHORE)
#  define CERASTES_BUILT_WITH_LIBCXX(cerastes_major_)                                                              \
    static_assert(_LIBCPP_VERSION / 10000 == (cerastes_major_),                                                    \
                  "this program was verified with libc++ " #cerastes_major_);                                      \
    CERASTES_BUILD_VALUE_("libc++ " #cerastes_major_, _LIBCPP_ABI_VERSION, 1);                                     \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_BOUNDED_ITERATORS);                              \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_BOUNDED_ITERATORS_IN_STRING);                    \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_BOUNDED_ITERATORS_IN_VECTOR);                    \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_BOUNDED_ITERATORS_IN_STD_ARRAY);                 \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_BOUNDED_UNIQUE_PTR);                             \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_OPTIMIZED_FUNCTION);                             \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_BITSET_VECTOR_BOOL_CONST_SUBSCRIPT_RETURN_BOOL); \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_ENABLE_SHARED_PTR_TRIVIAL_ABI);                  \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_ENABLE_UNIQUE_PTR_TRIVIAL_ABI);                  \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_FIX_CITYHASH_IMPLEMENTATION);                    \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_FIX_UNORDERED_CONTAINER_SIZE_TYPE);              \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_FIX_UNORDERED_NODE_POINTER_UB);                  \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_FORWARD_LIST_REMOVE_NODE_POINTER_UB);            \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_INCOMPLETE_TYPES_IN_DEQUE);                      \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_IOS_ALLOW_ARBITRARY_FILL_VALUE);                 \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_LIST_REMOVE_NODE_POINTER_UB);                    \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_NO_COMPRESSED_PAIR_PADDING);                     \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_NO_FILESYSTEM_INLINE_NAMESPACE);                 \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_NO_ITERATOR_BASES);                              \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_NO_RANDOM_DEVICE_COMPATIBILITY_LAYOUT);          \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_REGEX_CONSTANTS_NONZERO);                        \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_STRING_OPTIMIZED_EXTERNAL_INSTANTIATION);        \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_TREE_REMOVE_NODE_POINTER_UB);                    \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_USE_WRAP_ITER_IN_STD_ARRAY);                     \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_USE_WRAP_ITER_IN_STD_STRING_VIEW);               \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_ABI_VARIANT_INDEX_TYPE_OPTIMIZATION);                \
    CERASTES_BUILD_UNSET_("libc++ " #cerastes_major_, _LIBCPP_DEPRECATED_ABI_DISABLE_PAIR_TRIVIAL_COPY_CTOR)
#endif

#endif // CERASTES_H
