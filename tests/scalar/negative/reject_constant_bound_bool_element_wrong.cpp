// expect: rejected cerastes-unsupported_expression @ L10
// twin: tests/scalar/array_bound_accepted_forms.cpp
// Pins: question 2017: the bound `a[B[0]]` over a `constexpr` bool array: refused (`bound_constexpr_array` takes one-dimensional integer arrays only)
#include <cerastes.h>

int f()
    CERASTES_ENSURES(r, r == 1)
{
  constexpr bool B[] = {true, false};
  [[maybe_unused]] int a[B[0]] = {};  // <- here
  return static_cast<int>(sizeof a / sizeof a[0]);
}
