// expect: rejected cerastes-unsupported_expression @ L17
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_standard_address.cpp
// Pins: record 0011 (8), Audit X2's w1.cpp: `&ex` on the line of another entity of the name (a namespace's variable).  Native binary: `main` returns 0 with g++-16 and g++ and 1 with clang++-21; the claim of `f` is the one g++ and cerastes read.
// Written from the text of record 0011 (8) as Audit X2 changes it (S/orch/x2-fix.md), before instance F's build was run on it.
#include <cerastes.h>
#include <type_traits>
#include <functional>
#include <utility>
#include <tuple>
#include <vector>
#include <cstdlib>
__attribute__((noreturn)) void ex(int);
void ey(int);
int pk(int) CERASTES_ENSURES(r, r == 0) { return 0; }
int pk(long) CERASTES_ENSURES(r, r == 1) { return 1; }
namespace m { int ex = 0; } typedef std::conjunction<std::bool_constant<__is_same(decltype(&ex), void (*)(int))>, std::allocator<long>>::value_type T;
int f() CERASTES_ENSURES(r, r == 1) { T t = 0; return pk(t); }
int main() { return f() == 1 ? 0 : 1; }
