// expect: error postcondition @ L13
// mode: c23
// c-only: the twin of a C-only test
// twin: tests/scalar/statement_expression_c.c
// Pins: record 0020, question 1611: the twin: the C function is verified, not passed over
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  (void)sizeof(({ int q = 3; q; }));
  return n;
}
