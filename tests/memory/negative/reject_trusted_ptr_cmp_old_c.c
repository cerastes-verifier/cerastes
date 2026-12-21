// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): `cerastes_old(a) == cerastes_old(b)`: an `old` of a parameter is an input (the pre-state value): a STRONG occurrence between two inputs, refused as the top-level `a == b` of e6_toplevel.c
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>

void must_equal(char *a, char *b)
    CERASTES_ENSURES(cerastes_old(a) == cerastes_old(b));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  must_equal(&x[1], &y[0]);
  return 1;
}
