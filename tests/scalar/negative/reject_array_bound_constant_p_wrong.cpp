// expect: rejected cerastes-unsupported_expression @ L13
// twin: tests/scalar/array_bound_accepted_forms.cpp
// Pins: record 0020, question 1609: `__builtin_constant_p` chooses between `n++` and a `constexpr` call: no `is_constant_evaluated` by name; the front end folds the bound, g++ 16 runs it in the program: `f(1)` returns 1 at -O0 and 2 at -O2 against `r == 1`; clang 21 returns 1 at both
#include <numeric>
#include <type_traits>
#include <utility>
#include <cerastes.h>
constexpr char big[300000] {};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((char (*)[__builtin_constant_p(n) ? n++ : std::accumulate(big, big + 300000, 1)])0)[0][0]);  // <- here
  return n;
}

int main() { return f(1) == 1 ? 0 : 1; }
