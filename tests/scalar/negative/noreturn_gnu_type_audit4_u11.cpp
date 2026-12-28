// expect: rejected cerastes-unsupported_expression @ L23
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_standard_address.cpp
// Pins: record 0011 (8), the name in an expression used as a template argument, which the front end drops: Audit X4's u11.cpp, a `>` in parentheses inside the argument before the name.  Native binary: g++-16 and g++ return what is claimed, clang++-21 does not.
// Written for Audit X4's finding on record 0011 (8), before instance F's fix was run on it.
#include <array>
#include <ranges>
#include <cerastes.h>
#include <type_traits>
#include <optional>
#include <utility>
#include <tuple>
#include <variant>
#include <any>
#include <functional>
#include <memory>
#include <cstdlib>
int pk(int) CERASTES_ENSURES(r, r == 0) { return 0; }
int pk(long) CERASTES_ENSURES(r, r == 1) { return 1; }
void ey(int); void ez();
__attribute__((noreturn)) void ex(int);

typedef std::conjunction<std::bool_constant<(1 > 2) || std::variant<std::array<void (*)(int), 1>, std::ranges::dangling>(std::to_array({&ex})).index() == 0>, std::allocator<long>>::value_type T;
int f() CERASTES_ENSURES(r, r == 1) { T t = 0; return pk(t); }
int main() { return f() == 1 ? 0 : 1; }
