// expect: rejected cerastes-unsupported_expression @ L19
// expect: frontend-warning is_constant_evaluated_in_nonconstexpr_context @ L19
// expect: rejected cerastes-unsupported_expression @ L31
// expect: frontend-warning is_constant_evaluated_in_nonconstexpr_context @ L31
// expect: rejected cerastes-unsupported_expression @ L43
// twin: tests/scalar/array_bound_accepted_forms.cpp
// Pins: record 0084, rows 2 (I/w1), 6 (I/w8) and 14 (I/w4) of the 62 wrong programs: a bound that is a statement expression which the front end folds and the
// compiler runs in the program (record 0020, question 1609): the contract claims the front end's 1
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <cerastes.h>

// row 2 (I/w1): g++ 16 returns 2 at -O0 and -O2, clang 21 returns 1
namespace row_I_w1
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[({ int q = 3; if (!__builtin_is_constant_evaluated()) n++; for (int i = 0; i < 300000; ++i) {} q; })])0)[0][0]);  // <- here
  return n;
}
}

// row 6 (I/w8): g++ 16 stops with SIGILL, clang 21 returns 1
namespace row_I_w8
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[({ int q = 3; if (!__builtin_is_constant_evaluated()) { __builtin_trap(); } for (int i = 0; i < 300000; ++i) {} q; })])0)[0][0]);  // <- here
  return n;
}
}

// row 14 (I/w4): g++ 16 returns 1 at -O0 and 2 at -O2, clang 21 returns 1
namespace row_I_w4
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[({ int q = 3; if (__builtin_constant_p(n)) n++; for (int i = 0; i < 300000; ++i) {} q; })])0)[0][0]);  // <- here
  return n;
}
}
