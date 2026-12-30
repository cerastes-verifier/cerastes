#include <algorithm>
#include <cerastes.h>
#define N [[no_unique_address]]
struct UD { union { int i = 1; long l; }; char c; };
struct AS { struct { int i = 1; char k; } s; char c; };
inline auto lam = [i = 1, c = 'a'] { return i + c; };
using LT = decltype(lam);
inline int gi; inline auto lam2 = [&r = gi, c = 'a'] { return r + c; };
using LT2 = decltype(lam2);
struct PN { private: N int i; public: int k; char c; };
struct PB { private: int a : 5; public: int k; char c; };
struct PZ { private: int : 0; public: int k; char c; };
struct PW { int k; private: int : 9; public: char c; };
template<class T> struct TC { T i; char c; TC(const TC&) requires (sizeof(T) > 100) = default; TC(const TC&) = default; };
template<class T> struct TD { T i; char c; ~TD() requires (sizeof(T) > 100) {} ~TD() requires (sizeof(T) <= 100) = default; };
template<class T> struct TE { T i; char c; ~TE() requires (sizeof(T) <= 100) {} ~TE() = default; };
template<class T> struct TF { T i; char c; TF& operator=(const TF&) requires (sizeof(T) > 100) { return *this; } };
template<class T> struct TG { TD<T> d; char k; };
struct CE { int i; char c; consteval CE(int) : i(1), c(2) {} };
struct CX { int i; char c; constexpr CX(const CX&) = default; CX(int) {} };
struct EX { int i; char c; explicit EX() = default; };
struct NE { int i; char c; ~NE() noexcept(false) = default; };
template<class T> struct FR { T i; char c; friend void sw(FR&) {} };
struct ANU { union { N struct Em {} e; char x; } u; int k; char c; };
unsigned long a0() { return sizeof(std::ranges::in_found_result<UD>); }
unsigned long a1() { return sizeof(std::ranges::in_found_result<AS>); }
unsigned long a2() { return sizeof(std::ranges::in_found_result<LT>); }
unsigned long a3() { return sizeof(std::ranges::in_found_result<LT2>); }
unsigned long a4() { return sizeof(std::ranges::in_found_result<PN>); }
unsigned long a5() { return sizeof(std::ranges::in_found_result<PB>); }
unsigned long a6() { return sizeof(std::ranges::in_found_result<PZ>); }
unsigned long a7() { return sizeof(std::ranges::in_found_result<PW>); }
unsigned long a8() { return sizeof(std::ranges::in_found_result<TC<int>>); }
unsigned long a9() { return sizeof(std::ranges::in_found_result<TD<int>>); }
unsigned long a10() { return sizeof(std::ranges::in_found_result<TE<int>>); }
unsigned long a11() { return sizeof(std::ranges::in_found_result<TF<int>>); }
unsigned long a12() { return sizeof(std::ranges::in_found_result<TG<int>>); }
unsigned long a13() { return sizeof(std::ranges::in_found_result<CE>); }
unsigned long a14() { return sizeof(std::ranges::in_found_result<CX>); }
unsigned long a15() { return sizeof(std::ranges::in_found_result<EX>); }
unsigned long a16() { return sizeof(std::ranges::in_found_result<NE>); }
unsigned long a17() { return sizeof(std::ranges::in_found_result<FR<int>>); }
