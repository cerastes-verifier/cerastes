// expect: rejected cerastes-unsupported_expression @ L14
// expect: frontend-warning is_constant_evaluated_in_constant_expression @ L14
// twin: tests/scalar/array_bound_accepted_forms.cpp
// Pins: record 0020, question 1609: the bound stands under `__typeof__` in a `static_cast`; the front end folds the bound, g++ 16 runs it in the program: `f(1)` returns 2 at -O0 and 2 at -O2 against `r == 1`; clang 21 returns 1 at both
#include <numeric>
#include <type_traits>
#include <utility>
#include <cerastes.h>
constexpr char big[300000] {};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  return static_cast<__typeof__(((int (*)[std::is_constant_evaluated() ? std::accumulate(big, big + 300000, 1) : n++])0)[0][0])>(n);  // <- here
}

int main() { return f(1) == 1 ? 0 : 1; }
