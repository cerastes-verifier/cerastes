// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_req_stated.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the mirror with one operand stated only: `reads(*a) && a != b` (a weak occurrence): `b` is not shown to be inside its object, so the occurrence is not stated; refused
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>

int differ(char *a, char *b)
    CERASTES_REQUIRES(cerastes_reads(*a) && a != b)  // <- here
    CERASTES_ENSURES(r, cerastes_reads(*a) && r == 1);

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[1] = {0};
  char y[1] = {0};
  return differ(&x[0], &y[1]);
}
