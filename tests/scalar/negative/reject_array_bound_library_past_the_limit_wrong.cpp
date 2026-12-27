// expect: rejected cerastes-unsupported_expression @ L15
// expect: frontend-warning is_constant_evaluated_in_constant_expression @ L15
// twin: tests/scalar/array_bound_accepted_forms.cpp
// Pins: record 0020, question 1609: a `constexpr` function of the library that runs past g++'s loop limit, and `n++` in the other arm; the front end folds the bound, g++ 16 runs it in the program: `f(1)` returns 2 at -O0 and 2 at -O2 against `r == 1`; clang 21 returns 1 at both
#include <numeric>
#include <string_view>
#include <type_traits>
#include <cerastes.h>
constexpr char big[300000] {};

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]] int x = (int)sizeof(((int (*)[__builtin_is_constant_evaluated() ? std::accumulate(big, big + 300000, 3) : n++])0)[0][0]); (void)x;  // <- here
  return n;
}

int main() { return f(1) == 1 ? 0 : 1; }
