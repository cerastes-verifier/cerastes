// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The run-time forms of <cerastes.h> (record 0008, "Amended by S17"): with `-DCERASTES_RUN_CONTRACTS=1` or `=2` a C++26
// compiler with contracts turns the contract macros into `pre`, `post` and `contract_assert` and checks them while the
// program runs.  <cerastes.h> includes this header under that opt-in; it is not for direct use, and it includes nothing.
// A clause that comes out false after it reached a value that cannot be evaluated is not reported, so a correct program is
// not stopped for a value that nobody could compute, but for the forms that record 0008, "Amended by S17", item 6 lists;
// a run that does not stop proves nothing.  `cerastes verify` never reads it.
//
// So that a program's own macro cannot change this header, every identifier here is a keyword, a name <cerastes.h> has
// too, or one that is unlikely to collide (with `cerastes` in it, ending in `_`, or reserved); `pre` and `post` are the
// point.
#ifndef CERASTES_RUN_H
#define CERASTES_RUN_H

// A system header to g++: the text of a violation is then the macro's name, not its expansion (with -I as with -isystem),
// and a compile error in a clause carries no notes about these macros.  Warnings about the user's own clause still appear,
// but for -Wnonnull-compare, which g++ places at the header's cast.
#pragma GCC system_header

// clang-format off
#if !defined(CERASTES_H)
#  error "cerastes_run.h is not a header to include: include <cerastes.h> and define CERASTES_RUN_CONTRACTS on the compiler's command line"
#elif defined(__CERASTES__)
#  error "cerastes_run.h: the cerastes front end must not read the run-time forms; include <cerastes.h> and leave CERASTES_RUN_CONTRACTS undefined"
#elif !defined(__cpp_contracts)
#  error "CERASTES_RUN_CONTRACTS needs a C++26 compiler with contracts: compile with -std=c++26 -fcontracts (g++ 16 or later), or do not define CERASTES_RUN_CONTRACTS"
#elif CERASTES_RUN_CONTRACTS != 1 && CERASTES_RUN_CONTRACTS != 2
#  error "CERASTES_RUN_CONTRACTS must be 1 (preconditions and checks) or 2 (postconditions too)"
#else
// clang-format on

struct cerastes_seq_tag_;
namespace cerastes {
template <class T>
class seq;
} // namespace cerastes

namespace cerastes {
namespace detail_ {
using size_ = decltype(sizeof 0);

// "A clause is being evaluated" and the mark (record 0008, S17 items 3 and 4), one of each for a thread.
inline constinit thread_local bool active_ {false};
inline constinit thread_local bool mark_flag_ {false};

// True in constant evaluation (the state is thread-local) and inside another clause: then nothing is judged.
constexpr bool nested_() noexcept
{
    if consteval
    {
        return true;
    }
    else
    {
        return active_;
    }
}

// Only while a clause is being evaluated, so that a specification function called from ordinary code sets no mark.
constexpr void mark_() noexcept
{
    if !consteval
    {
        if (active_)
        {
            mark_flag_ = true;
        }
    }
}

constexpr bool marked_() noexcept
{
    if consteval
    {
        return false;
    }
    else
    {
        return mark_flag_;
    }
}

// Built before the clause's argument is evaluated; it cleans up after a predicate that throws too.
class clause_
{
public:
    clause_() noexcept
    {
        active_ = true;
        mark_flag_ = false;
    }
    clause_(const clause_&) = delete;
    clause_& operator=(const clause_&) = delete;
    ~clause_()
    {
        active_ = false;
        mark_flag_ = false;
    }
    bool operator()(bool value) const noexcept
    {
        return value || mark_flag_;
    }
};

template <class cerastes_a_, class cerastes_b_>
inline constexpr bool same_ = false;
template <class cerastes_a_>
inline constexpr bool same_<cerastes_a_, cerastes_a_> = true;

// The type without reference and cv, so that the arms of a `?:` agree.
template <class T>
struct plain_
{
    using type_ = T;
};
template <class T>
struct plain_<T&>
{
    using type_ = typename plain_<T>::type_;
};
template <class T>
struct plain_<T&&>
{
    using type_ = typename plain_<T>::type_;
};
template <class T>
struct plain_<const T>
{
    using type_ = T;
};
template <class T>
struct plain_<volatile T>
{
    using type_ = T;
};
template <class T>
struct plain_<const volatile T>
{
    using type_ = T;
};
template <class T>
using plain_t_ = typename plain_<T>::type_;

// What `*` and `[]` of an unknown give.
template <class T>
struct element_
{
    using type_ = T;
};
template <class T>
struct element_<T*>
{
    using type_ = plain_t_<T>;
};
template <class T, size_ N_>
struct element_<T[N_]>
{
    using type_ = plain_t_<T>;
};
template <class T>
struct element_<T[]>
{
    using type_ = plain_t_<T>;
};
template <class T>
struct element_<::cerastes::seq<T>>
{
    using type_ = T;
};
template <class T>
using element_t_ = typename element_<T>::type_;

// An unknown of type `T` (record 0008, S17 item 4): a value that cannot be evaluated.  It is never copied (every one is
// a reference to a static object), it has no address, and the only conversion out is to `bool`, which sets the mark.
template <class T>
struct unknown_;

template <class T>
constexpr const unknown_<T>& made_() noexcept;

template <class T>
struct unknown_
{
    constexpr unknown_() noexcept = default;
    unknown_(const unknown_&) = delete;
    unknown_& operator=(const unknown_&) = delete;
    void operator&() const = delete;

    template <class U_>
        requires same_<U_, bool>
    constexpr operator U_() const noexcept
    {
        mark_();
        return true;
    }

    template <class I_>
    constexpr const unknown_<element_t_<T>>& operator[](const I_&) const noexcept
    {
        return made_<element_t_<T>>();
    }
};

template <class T>
constexpr const unknown_<T>& made_() noexcept
{
    static constexpr unknown_<T> value {};
    return value;
}

template <class T>
inline constexpr bool is_unknown_ = false;
template <class T>
inline constexpr bool is_unknown_<unknown_<T>> = true;

// The unary operators.
template <class T>
constexpr const unknown_<bool>& operator!(const unknown_<T>&) noexcept
{
    return made_<bool>();
}
template <class T>
constexpr const unknown_<T>& operator-(const unknown_<T>&) noexcept
{
    return made_<T>();
}
template <class T>
constexpr const unknown_<T>& operator+(const unknown_<T>&) noexcept
{
    return made_<T>();
}
template <class T>
constexpr const unknown_<T>& operator~(const unknown_<T>&) noexcept
{
    return made_<T>();
}
template <class T>
constexpr const unknown_<element_t_<T>>& operator*(const unknown_<T>&) noexcept
{
    return made_<element_t_<T>>();
}

// A binary operator with an unknown on either side is unknown; `R_` is the result's type (`T`, the left unknown's, for
// arithmetic).  All three forms, because C++20 also tries a comparison reversed.  The other operand is taken by
// reference.
#define CERASTES_RUN_BINARY_(op_, R_)                                                            \
    template <class T, class U_>                                                                 \
    constexpr const unknown_<R_>& operator op_(const unknown_<T>&, const U_&) noexcept           \
    {                                                                                            \
        return made_<R_>();                                                                      \
    }                                                                                            \
    template <class U_, class T>                                                                 \
    constexpr const unknown_<R_>& operator op_(const U_&, const unknown_<T>&) noexcept           \
    {                                                                                            \
        return made_<R_>();                                                                      \
    }                                                                                            \
    template <class T, class U_>                                                                 \
    constexpr const unknown_<R_>& operator op_(const unknown_<T>&, const unknown_<U_>&) noexcept \
    {                                                                                            \
        return made_<R_>();                                                                      \
    }

CERASTES_RUN_BINARY_(+, T)
CERASTES_RUN_BINARY_(-, T)
CERASTES_RUN_BINARY_(*, T)
CERASTES_RUN_BINARY_(/, T)
CERASTES_RUN_BINARY_(%, T)
CERASTES_RUN_BINARY_(&, T)
CERASTES_RUN_BINARY_(|, T)
CERASTES_RUN_BINARY_(^, T)
CERASTES_RUN_BINARY_(<<, T)
CERASTES_RUN_BINARY_(>>, T)
CERASTES_RUN_BINARY_(==, bool)
CERASTES_RUN_BINARY_(!=, bool)
CERASTES_RUN_BINARY_(<, bool)
CERASTES_RUN_BINARY_(>, bool)
CERASTES_RUN_BINARY_(<=, bool)
CERASTES_RUN_BINARY_(>=, bool)
CERASTES_RUN_BINARY_(<=>, int)
#undef CERASTES_RUN_BINARY_

// Atoms (record 0008, S17 item 5): "not contradicted", never "holds".  The address goes through an empty `asm`, because
// a compiler may assume that the address of a place, or of a reference, is not null.  `access(none)` keeps
// -Wmaybe-uninitialized quiet for a place that has no value yet.
[[__gnu__::__access__(__none__, 1)]] constexpr bool present_(const volatile void* address_) noexcept
{
    if !consteval
    {
        asm("" : "+r"(address_));
    }
    return address_ != nullptr;
}

[[__gnu__::__access__(__none__, 1)]] constexpr bool place_(const volatile void* address_) noexcept
{
    return present_(address_);
}
template <class T>
constexpr bool place_(const unknown_<T>*) noexcept
{
    mark_();
    return true;
}

// The atoms over a pointer, in the C spelling; a count or size is not looked at.
[[__gnu__::__access__(__none__, 1)]] constexpr bool pointer_(const volatile void* pointer) noexcept
{
    return present_(pointer);
}
template <class T>
constexpr bool pointer_(const unknown_<T>&) noexcept
{
    mark_();
    return true;
}
template <class N_>
[[__gnu__::__access__(__none__, 1)]] constexpr bool pointer_(const volatile void* pointer, const N_&) noexcept
{
    return present_(pointer);
}
template <class T, class N_>
constexpr bool pointer_(const unknown_<T>&, const N_&) noexcept
{
    mark_();
    return true;
}

// `cerastes_strlen` counts to the terminator, after the mark too.
template <class C_>
constexpr size_ strlen_(const C_* text_) noexcept
{
    size_ length_ {0U};
    while (text_[length_] != C_ {})
    {
        ++length_;
    }
    return length_;
}
template <class T>
constexpr const unknown_<size_>& strlen_(const unknown_<T>&) noexcept
{
    mark_();
    return made_<size_>();
}

// `cerastes_forall` sets the mark and answers true; the function is not called.
template <class... A_>
constexpr bool forall_(const A_&...) noexcept
{
    mark_();
    return true;
}

// Ghost sequences stand as the empty sequence (record 0008, S17 item 4): every operation sets the mark, the length is
// zero and an element is zero.  Arguments are taken by reference and otherwise ignored.
template <class S_, class... A_>
constexpr S_ seq_null_(const A_&...) noexcept
{
    mark_();
    return nullptr;
}
template <class E_>
constexpr size_ seq_len_(E_ (*)(cerastes_seq_tag_*)) noexcept
{
    mark_();
    return 0U;
}
template <class T>
constexpr const unknown_<size_>& seq_len_(const unknown_<T>&) noexcept
{
    mark_();
    return made_<size_>();
}
template <class E_, class I_>
constexpr E_ seq_at_(E_ (*)(cerastes_seq_tag_*), const I_&) noexcept
{
    mark_();
    return E_ {};
}
template <class E_, class I_>
constexpr const unknown_<E_>& seq_at_(const unknown_<E_ (*)(cerastes_seq_tag_*)>&, const I_&) noexcept
{
    mark_();
    return made_<E_>();
}
template <class A_, class B_>
constexpr decltype(auto) seq_concat_(const A_& a_, const B_& b_) noexcept
{
    mark_();
    if constexpr (is_unknown_<A_>)
    {
        return (a_);
    }
    else if constexpr (is_unknown_<B_>)
    {
        return (b_);
    }
    else
    {
        return plain_t_<decltype(true ? a_ : b_)> {};
    }
}
// `take` and `drop`
template <class A_, class N_>
constexpr decltype(auto) seq_part_(const A_& a_, const N_&) noexcept
{
    mark_();
    if constexpr (is_unknown_<A_>)
    {
        return (a_);
    }
    else
    {
        return plain_t_<A_> {};
    }
}

// the integer types a sequence's element constructor takes (as in <cerastes.h>)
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
// an unknown of an integer type, and either of the two
template <class T>
inline constexpr bool unknown_integer_ = false;
template <class T>
inline constexpr bool unknown_integer_<unknown_<T>> = integer_<T>;
template <class T>
inline constexpr bool index_ = integer_<T> || unknown_integer_<T>;
// the type of `cerastes_seq(T)`
template <class T>
using c_seq_t_ = T (*)(cerastes_seq_tag_*);
} // namespace detail_

// The C++ spellings of the atoms.  Here the operand is evaluated before the mark is looked at.
template <class T>
[[__gnu__::__access__(__none__, 1)]] constexpr bool owns(const T& place) noexcept
{
    return !detail_::marked_() && detail_::place_(__builtin_addressof(place));
}
template <class T>
[[__gnu__::__access__(__none__, 1)]] constexpr bool reads(const T& place) noexcept
{
    return !detail_::marked_() && detail_::place_(__builtin_addressof(place));
}
template <class T>
constexpr bool live(const T* pointer) noexcept
{
    return !detail_::marked_() && detail_::pointer_(pointer);
}
template <class T>
constexpr bool live(const detail_::unknown_<T>& pointer) noexcept
{
    return !detail_::marked_() && detail_::pointer_(pointer);
}
template <class T>
constexpr bool owns_block(const T* pointer) noexcept
{
    return !detail_::marked_() && detail_::pointer_(pointer);
}
template <class T>
constexpr bool owns_block(const T* pointer, decltype(sizeof 0)) noexcept
{
    return !detail_::marked_() && detail_::pointer_(pointer);
}
template <class T>
constexpr bool owns_block(const detail_::unknown_<T>& pointer) noexcept
{
    return !detail_::marked_() && detail_::pointer_(pointer);
}
template <class T>
const T& old(const T& value) noexcept = delete ("write cerastes_old(e)");
// The lambda form, which `cerastes verify` rejects too.
template <class F, class... Free>
bool forall(F body, const Free&... free) noexcept = delete ("write cerastes_forall(f, ...)");
template <class T>
constexpr bool owns_range(const T* first, decltype(sizeof 0)) noexcept
{
    return !detail_::marked_() && detail_::pointer_(first);
}
template <class T, class N_>
constexpr bool owns_range(const T* first, const detail_::unknown_<N_>&) noexcept
{
    return !detail_::marked_() && detail_::pointer_(first);
}
template <class T, class N_>
constexpr bool owns_range(const detail_::unknown_<T>& first, const N_&) noexcept
{
    return !detail_::marked_() && detail_::pointer_(first);
}
template <class T>
constexpr bool reads_range(const T* first, decltype(sizeof 0)) noexcept
{
    return !detail_::marked_() && detail_::pointer_(first);
}
template <class T, class N_>
constexpr bool reads_range(const T* first, const detail_::unknown_<N_>&) noexcept
{
    return !detail_::marked_() && detail_::pointer_(first);
}
template <class T, class N_>
constexpr bool reads_range(const detail_::unknown_<T>& first, const N_&) noexcept
{
    return !detail_::marked_() && detail_::pointer_(first);
}
template <class T>
constexpr bool string(const T* s) noexcept
{
    return !detail_::marked_() && detail_::pointer_(s);
}
template <class T>
constexpr bool string(const detail_::unknown_<T>& s) noexcept
{
    return !detail_::marked_() && detail_::pointer_(s);
}
template <class T>
constexpr bool owns_string(T* s) noexcept
{
    return !detail_::marked_() && detail_::pointer_(s);
}
template <class T>
constexpr bool owns_string(const detail_::unknown_<T>& s) noexcept
{
    return !detail_::marked_() && detail_::pointer_(s);
}
template <class T>
constexpr decltype(sizeof 0) strlen(const T* s) noexcept
{
    return detail_::strlen_(s);
}
template <class T>
constexpr const detail_::unknown_<decltype(sizeof 0)>& strlen(const detail_::unknown_<T>& s) noexcept
{
    return detail_::strlen_(s);
}

// The C++ spelling of a ghost sequence: the empty one.  The constructors and operators have <cerastes.h>'s constraints,
// so that a program compiles under the opt-in exactly when it does without; an unknown is also taken as an index.
template <class T>
class seq
{
public:
    constexpr seq() noexcept
    {
        detail_::mark_();
    }
    constexpr seq(const seq&) noexcept
    {
        detail_::mark_();
    }
    constexpr seq& operator=(const seq&) noexcept
    {
        detail_::mark_();
        return *this;
    }
    template <class... cerastes_u_>
        requires(sizeof...(cerastes_u_) >= 1 && (detail_::integer_<cerastes_u_> && ...))
    constexpr explicit seq(cerastes_u_...) noexcept
    {
        detail_::mark_();
    }
    template <class... cerastes_u_>
        requires((detail_::is_unknown_<cerastes_u_> || ...) && (detail_::index_<detail_::plain_t_<cerastes_u_>> && ...))
    constexpr explicit seq(const cerastes_u_&...) noexcept
    {
        detail_::mark_();
    }
    template <class cerastes_p_>
        requires(detail_::same_<cerastes_p_, detail_::c_seq_t_<T>>)
    constexpr seq(cerastes_p_) noexcept
    {
        detail_::mark_();
    }
    constexpr detail_::c_seq_t_<T> c_seq() const noexcept
    {
        detail_::mark_();
        return nullptr;
    }
    constexpr decltype(sizeof 0) size() const noexcept
    {
        detail_::mark_();
        return 0U;
    }
    constexpr bool empty() const noexcept
    {
        detail_::mark_();
        return true;
    }
    template <class cerastes_i_>
        requires(detail_::integer_<cerastes_i_>)
    constexpr T operator[](cerastes_i_) const noexcept
    {
        detail_::mark_();
        return T {};
    }
    template <class cerastes_i_>
    constexpr T operator[](const detail_::unknown_<cerastes_i_>&) const noexcept
        requires(detail_::integer_<cerastes_i_>)
    {
        detail_::mark_();
        return T {};
    }
    constexpr T front() const noexcept
    {
        detail_::mark_();
        return T {};
    }
    constexpr T back() const noexcept
    {
        detail_::mark_();
        return T {};
    }
    template <class cerastes_n_>
        requires(detail_::integer_<cerastes_n_>)
    constexpr seq first(cerastes_n_) const noexcept
    {
        return seq {};
    }
    template <class cerastes_n_>
        requires(detail_::integer_<cerastes_n_>)
    constexpr seq first(const detail_::unknown_<cerastes_n_>&) const noexcept
    {
        return seq {};
    }
    template <class cerastes_n_>
        requires(detail_::integer_<cerastes_n_>)
    constexpr seq last(cerastes_n_) const noexcept
    {
        return seq {};
    }
    template <class cerastes_n_>
        requires(detail_::integer_<cerastes_n_>)
    constexpr seq last(const detail_::unknown_<cerastes_n_>&) const noexcept
    {
        return seq {};
    }
    template <class cerastes_i_>
        requires(detail_::integer_<cerastes_i_>)
    constexpr seq subseq(cerastes_i_) const noexcept
    {
        return seq {};
    }
    template <class cerastes_i_>
        requires(detail_::integer_<cerastes_i_>)
    constexpr seq subseq(const detail_::unknown_<cerastes_i_>&) const noexcept
    {
        return seq {};
    }
    template <class cerastes_i_, class cerastes_j_>
        requires(detail_::integer_<cerastes_i_> && detail_::integer_<cerastes_j_>)
    constexpr seq subseq(cerastes_i_, cerastes_j_) const noexcept
    {
        return seq {};
    }
    template <class cerastes_i_, class cerastes_j_>
        requires((detail_::is_unknown_<cerastes_i_> || detail_::is_unknown_<cerastes_j_>) &&
                 detail_::index_<cerastes_i_> && detail_::index_<cerastes_j_>)
    constexpr seq subseq(const cerastes_i_&, const cerastes_j_&) const noexcept
    {
        return seq {};
    }
    constexpr seq operator+(seq) const noexcept
    {
        return seq {};
    }
    constexpr bool operator==(seq) const noexcept
    {
        detail_::mark_();
        return true;
    }
};
} // namespace cerastes

// A clause (record 0008, S17 item 3).  A predicate that throws is a violation.
#define CERASTES_CLAUSE_(...) \
    ::cerastes::detail_::nested_() || ::cerastes::detail_::clause_ {}(static_cast<bool>(__VA_ARGS__))

#define CERASTES_REQUIRES(...) pre(CERASTES_CLAUSE_(__VA_ARGS__))
#define CERASTES_PRE(...) pre(CERASTES_CLAUSE_(__VA_ARGS__))
#define CERASTES_CHECK(...) contract_assert(CERASTES_CLAUSE_(__VA_ARGS__))
// Level 2 only: C++26 wants every by-value parameter that a `post` names to be `const` in every declaration.
// `CERASTES_ENSURES(r, p)` names the result, `CERASTES_ENSURES(p)` does not.
#if CERASTES_RUN_CONTRACTS == 2
// clang-format off
#  define CERASTES_POST_PICK_(first, second_, ...) second_
#  define CERASTES_POST_PLAIN_(p_) CERASTES_CLAUSE_(p_)
#  define CERASTES_POST_NAMED_(r_, ...) r_ : CERASTES_CLAUSE_(__VA_ARGS__)
#  define CERASTES_POST_(a, ...) CERASTES_POST_PICK_(__VA_OPT__(, ) CERASTES_POST_NAMED_, CERASTES_POST_PLAIN_)(a __VA_OPT__(, ) __VA_ARGS__)
// clang-format on
#  define CERASTES_ENSURES(...) post(CERASTES_POST_(__VA_ARGS__))
#  define CERASTES_POST(...) post(CERASTES_POST_(__VA_ARGS__))
#else
#  define CERASTES_ENSURES(...)
#  define CERASTES_POST(...)
#endif

// What any ordinary compiler gets (record 0008, S17 item 1): nothing runs for these.
#define CERASTES_INVARIANT(...)
#define CERASTES_KEEPS(...)
#define CERASTES_DECREASES(...)
#define CERASTES_FOLD(...)
#define CERASTES_UNFOLD(...)
#define CERASTES_PREDICATE inline
#define CERASTES_PURE inline
#define CERASTES_OWNING
#define CERASTES_OWNING_N(n)
#define CERASTES_UNINIT
#define CERASTES_REF_TO_UNINIT
#define CERASTES_MUST_INIT
#define CERASTES_NOT_INVALIDATING
#define CERASTES_LEMMA_ANCHOR_ static_assert(true, "cerastes lemma");
#define CERASTES_GHOST(...)
#define CERASTES_LEMMA(...) CERASTES_LEMMA_ANCHOR_

// The atoms, the C spelling: the mark is looked at first, and only then the operand, whose address is taken and which is
// not loaded.
#define cerastes_owns(...) \
    (!::cerastes::detail_::marked_() && ::cerastes::detail_::place_(__builtin_addressof(__VA_ARGS__)))
#define cerastes_reads(...) \
    (!::cerastes::detail_::marked_() && ::cerastes::detail_::place_(__builtin_addressof(__VA_ARGS__)))
#define cerastes_live(...) (!::cerastes::detail_::marked_() && ::cerastes::detail_::pointer_(__VA_ARGS__))
#define cerastes_owns_block(...) (!::cerastes::detail_::marked_() && ::cerastes::detail_::pointer_(__VA_ARGS__))
#define cerastes_owns_vlibc_block(...) (!::cerastes::detail_::marked_() && ::cerastes::detail_::pointer_(__VA_ARGS__))
#define cerastes_zeroed(...) (!::cerastes::detail_::marked_() && ::cerastes::detail_::pointer_(__VA_ARGS__))
#define cerastes_owns_range(...) (!::cerastes::detail_::marked_() && ::cerastes::detail_::pointer_(__VA_ARGS__))
#define cerastes_reads_range(...) (!::cerastes::detail_::marked_() && ::cerastes::detail_::pointer_(__VA_ARGS__))
#define cerastes_string(...) (!::cerastes::detail_::marked_() && ::cerastes::detail_::pointer_(__VA_ARGS__))
#define cerastes_owns_string(...) (!::cerastes::detail_::marked_() && ::cerastes::detail_::pointer_(__VA_ARGS__))
#define cerastes_strlen(...) (::cerastes::detail_::strlen_(__VA_ARGS__))
#define cerastes_forall(...) (::cerastes::detail_::forall_(__VA_ARGS__))

// The entry value is not there at run time: an unknown of `e`'s type, `e` never evaluated.
#define cerastes_old(e) (::cerastes::detail_::made_<::cerastes::detail_::plain_t_<__typeof__(e)>>())
#define cerastes_old_value(e) (::cerastes::detail_::made_<::cerastes::detail_::plain_t_<__typeof__(e)>>())
#define cerastes_whole(e) (::cerastes::detail_::made_<::cerastes::detail_::plain_t_<__typeof__(e)>>())
#define cerastes_unfolding(P, e) (e)

#define cerastes_seq(T) __typeof__(T (*)(struct cerastes_seq_tag_*))
#define cerastes_seq_empty(T) (::cerastes::detail_::seq_null_<cerastes_seq(T)>())
#define cerastes_seq_of(T, ...) (::cerastes::detail_::seq_null_<cerastes_seq(T)>(__VA_ARGS__))
#define cerastes_seq_len(s) (::cerastes::detail_::seq_len_(s))
#define cerastes_seq_at(s, i) (::cerastes::detail_::seq_at_((s), (i)))
#define cerastes_seq_concat(a, b) (::cerastes::detail_::seq_concat_((a), (b)))
#define cerastes_seq_take(a, n) (::cerastes::detail_::seq_part_((a), (n)))
#define cerastes_seq_drop(a, n) (::cerastes::detail_::seq_part_((a), (n)))

#endif

#endif // CERASTES_RUN_H
