// expect: rejected cerastes-unsupported_expression @ L14
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_standard_address.cpp
// Pins: record 0011 (8), Audit X2's v1.cpp: `d * ex` in a requires-expression, where `*` follows no declarator: an overloaded operator takes the function.  Native binary: `main` returns 0 with g++-16 and g++ and 1 with clang++-21; the claim of `f` is the one g++ and cerastes read.
// Written from the text of record 0011 (8) as Audit X2 changes it (S/orch/x2-fix.md), before instance F's build was run on it.
#include <cerastes.h>
#include <type_traits>
#include <vector>
int pk(int) CERASTES_ENSURES(r, r == 0) { return 0; }
int pk(long) CERASTES_ENSURES(r, r == 1) { return 1; }
void ey(int); void ez(); void en() noexcept;
#include <chrono>
__attribute__((noreturn)) void ex(int);
typedef std::conjunction<std::bool_constant<requires (std::chrono::duration<std::nullptr_t>& d) { requires __is_same(decltype(d * ex), std::chrono::duration<void (*)(int)>); }>, std::allocator<long>>::value_type T;
int f() CERASTES_ENSURES(r, r == 1) { T t = 0; return pk(t); }
int main() { return f() == 1 ? 0 : 1; }
