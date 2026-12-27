// expect: rejected cerastes-unsupported_expression @ L10
// twin: tests/scalar/array_bound_accepted_forms.cpp
// Pins: question 2017: the bound `a[M[1][0]]` over a `constexpr` matrix array: refused (`bound_constexpr_array` takes one-dimensional integer arrays only)
#include <cerastes.h>

int f()
    CERASTES_ENSURES(r, r == 3)
{
  constexpr int M[2][2] = {{1, 2}, {3, 4}};
  [[maybe_unused]] int a[M[1][0]] = {};  // <- here
  return static_cast<int>(sizeof a / sizeof a[0]);
}
