// expect: rejected cerastes-unsupported_expression @ L12
// twin: tests/scalar/array_bound_accepted_forms.cpp
// Pins: question 2017: the bound `a[C[1]]` over a `constexpr` enumeration array: refused (`bound_constexpr_array` takes one-dimensional integer arrays only)
#include <cerastes.h>

enum class K { one = 1, two = 2 };

int f()
    CERASTES_ENSURES(r, r == 2)
{
  constexpr K C[] = {K::one, K::two};
  [[maybe_unused]] int a[static_cast<int>(C[1])] = {};  // <- here
  return static_cast<int>(sizeof a / sizeof a[0]);
}
