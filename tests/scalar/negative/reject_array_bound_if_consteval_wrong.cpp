// expect: rejected cerastes-unsupported_expression @ L11
// expect: frontend-warning if_consteval_nonstandard @ L11
// expect: frontend-warning if_consteval_in_nonconstexpr_function @ L11
// twin: tests/scalar/array_bound_accepted_forms.cpp
// Pins: record 0020, question 1609: `if consteval` in a statement expression in the bound; the front end folds the bound, g++ 16 runs it in the program: `f(1)` returns 2 at -O0 and 2 at -O2 against `r == 1`; clang 21 returns 1 at both
#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[({ int q = 3; if consteval { q = 3; } else { n++; } for (int i = 0; i < 300000; ++i) {} q; })])0)[0][0]);  // <- here
  return n;
}

int main() { return f(1) == 1 ? 0 : 1; }
