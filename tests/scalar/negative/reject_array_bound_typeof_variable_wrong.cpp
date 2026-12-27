// expect: rejected cerastes-unsupported_expression @ L10
// expect: frontend-warning is_constant_evaluated_in_nonconstexpr_context @ L10
// twin: tests/scalar/array_bound_accepted_forms.cpp
// Pins: record 0020, question 1609: the bound stands in the type of a variable, under `__typeof__`; the front end folds the bound, g++ 16 runs it in the program: `f(1)` returns 2 at -O0 and 2 at -O2 against `r == 1`; clang 21 returns 1 at both
#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]] __typeof__(((int (*)[({ int q = 3; if (!__builtin_is_constant_evaluated()) n++; for (int i = 0; i < 300000; ++i) {} q; })])0)[0][0]) v = 0; (void)v;  // <- here
  return n;
}

int main() { return f(1) == 1 ? 0 : 1; }
