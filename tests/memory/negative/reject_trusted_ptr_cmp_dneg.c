// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): `!(!(a == b))`: the polarity flips twice, so `a == b` is STRONG between two inputs, as the top-level conjunct of e6_toplevel.c: refused
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>

void must_equal(char *a, char *b)
    CERASTES_ENSURES(!(!(a == b)));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  must_equal(&x[1], &y[0]);
  return 1;
}
