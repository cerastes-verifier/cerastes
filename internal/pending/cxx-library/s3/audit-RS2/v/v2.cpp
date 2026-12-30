#include <cerastes.h>
#include <algorithm>
#include <atomic>
#include <type_traits>
#include <limits>
#include <list>
using R1 = std::ranges::in_found_result<int>;
using R2 = std::ranges::in_found_result<R1>;
template<class T> struct Box { static constexpr unsigned long n = sizeof(T); enum { e = sizeof(T) }; };
template<unsigned long N> struct Num { static constexpr unsigned long v = N; };
template<class T> constexpr unsigned long size_v = sizeof(T);
template<class T> constexpr unsigned long size_f() { return sizeof(T); }
template<class T> unsigned long size_a() { char a[sizeof(T)]; return sizeof a; }
template<class T> concept Eight = sizeof(T) == 8;
template<class T> int pick(T*) requires (sizeof(T) == 8) { return 1; }
template<class T> int pick(T*) requires (sizeof(T) != 8) { return 2; }
struct Bf { int b : sizeof(R2); };
struct Arr { char c[sizeof(R2)]; };
union Un { char c[sizeof(R2)]; int i; };
using Ar = char[sizeof(R2)];
typedef Num<sizeof(R2)> NumR2;
constexpr unsigned long K = sizeof(R2);
unsigned long a01() { if constexpr (std::atomic<R2>::is_always_lock_free) { return 1; } else { return 2; } }
unsigned long a02() { constexpr bool b = std::atomic<R2>::is_always_lock_free; return b; }
unsigned long a03() { enum { e = std::atomic<R2>::is_always_lock_free }; return e; }
unsigned long a04() { char a[std::atomic<R2>::is_always_lock_free ? 8 : 12]; return sizeof a; }
unsigned long a05() { if constexpr (sizeof(R2) == 8) { return 1; } else { return 2; } }
unsigned long a06() { char a[sizeof(R2)]; return sizeof a; }
unsigned long a07() { return Box<R2>::n; }
unsigned long a08() { return Box<R2>::e; }
unsigned long a09() { return size_v<R2>; }
unsigned long a10() { return size_f<R2>(); }
unsigned long a11() { return size_a<R2>(); }
unsigned long a12() { return Num<sizeof(R2)>::v; }
unsigned long a13() { return NumR2::v; }
unsigned long a14() { return sizeof(Arr); }
unsigned long a15() { return sizeof(Ar); }
unsigned long a16() { return K; }
unsigned long a17() { return Eight<R2> ? 1 : 2; }
unsigned long a18(R2* p) { return pick(p); }
unsigned long a19() { return sizeof(Un); }
unsigned long a20(int x) { switch (x) { case sizeof(R2): return 1; default: return 2; } }
unsigned long a21() { static const unsigned long s = sizeof(R2); return s; }
unsigned long a22() { return alignof(R2); }
unsigned long a23(unsigned long n = sizeof(R2)) { return n; }
unsigned long a24() { return a23(); }
unsigned long a25() { alignas(sizeof(R2) == 8 ? 8 : 16) char c; return alignof(decltype(c)); }
unsigned long a26() { return requires { requires sizeof(R2) == 8; } ? 1 : 2; }
unsigned long a27() { return sizeof(char[sizeof(R2)]); }
unsigned long a28() { return noexcept(new (std::nothrow) R2) ? 1 : 2; }
unsigned long a29() { return Num<std::atomic<R2>::is_always_lock_free>::v; }
unsigned long a30() { return std::numeric_limits<std::conditional_t<sizeof(R2) == 8, char, int>>::max(); }
unsigned long a31(R2* p, R2* q) { return q - p; }
unsigned long a32() { static_assert(sizeof(R2) == 12); return 1; }
unsigned long a33() { return Num<sizeof(std::list<int>)>::v; }
