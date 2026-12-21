// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): `r == (a == b ? p : q)`: the comparison `a == b` is the condition of a pointer `?:`, a value position (the pointer arms are inputs, so the designation form does not cover the condition): refused at the inner comparison
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>

char *pick(char *a, char *b, char *p, char *q)
    CERASTES_ENSURES(r, r == (a == b ? p : q));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[1] = {0};
  char y[1] = {0};
  char z[1] = {0};
  char w[1] = {0};
  char *s = pick(&x[1], &y[0], &z[0], &w[0]);
  return s == &w[0] ? 1 : 0;
}
