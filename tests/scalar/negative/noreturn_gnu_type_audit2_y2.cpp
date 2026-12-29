// expect: rejected cerastes-unsupported_expression @ L14
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_standard_address.cpp
// Pins: record 0011 (8), Audit X2's y2.cpp: `std::abort` in an operand of `__is_same` on the right side of an alias, which was taken for a using-declaration.  Native binary: `main` returns 0 with g++-16 and g++ and 1 with clang++-21; the claim of `f` is the one g++ and cerastes read.
// Written from the text of record 0011 (8) as Audit X2 changes it (S/orch/x2-fix.md), before instance F's build was run on it.
#include <cerastes.h>
#include <cstdlib>
#include <memory>
#include <type_traits>
#include <utility>
void ey() noexcept;
int pk(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pk(long) CERASTES_ENSURES(r, r == 0) { return 0; }
using T = std::conjunction<std::bool_constant<__is_same(decltype(std::make_pair(std::abort, 0)), decltype(std::make_pair(ey, 0)))>, std::allocator<long>>::value_type;
int f()
    CERASTES_ENSURES(r, r == 5)
{
  char a[1] = {5};
  T t = 0;
  return a[pk(t)];
}
int main() { return f() == 5 ? 0 : 1; }
