// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_req_strong.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the mirror, a VALUE occurrence in a `requires`: `flag == (a == b)` hands the callee the model's answer as a value: refused
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>

int differ(char *a, char *b, int flag)
    CERASTES_REQUIRES(flag == (a == b))  // <- here
    CERASTES_ENSURES(r, r == flag);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  return differ(&x[1], &y[0], 0);
}
