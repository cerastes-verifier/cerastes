// expect: rejected cerastes-unsupported_expression @ L15
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_standard_address.cpp
// Pins: record 0011 (8), the name in an expression used as a template argument, which the front end drops: Audit X4's d5.cpp, the library's `std::abort`; clang's binary reads outside `a`.  Native binary: g++-16 and g++ return what is claimed, clang++-21 does not.
// Written for Audit X4's finding on record 0011 (8), before instance F's fix was run on it.
#include <cerastes.h>
#include <array>
#include <cstdlib>
#include <ranges>
#include <type_traits>
#include <variant>
int pk(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pk(long) CERASTES_ENSURES(r, r == 0) { return 0; }
using V = std::variant<std::array<void (*)() noexcept, 1>, std::ranges::dangling>;
using T = std::conjunction<std::bool_constant<V(std::to_array({&std::abort})).index() == 0>, std::allocator<long>>::value_type;
int f()
    CERASTES_ENSURES(r, r == 5)
{
  char a[1] = {5};
  T t = 0;
  return a[pk(t)];
}
int main() { return f() == 5 ? 0 : 1; }
