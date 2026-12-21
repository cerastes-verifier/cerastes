// expect: error precondition @ L18
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_req_stated.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the call passes the same object twice: the caller cannot prove `a != b`
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: precondition at the call (the first run says whether the second `reads` share is the first error; question 160)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int differ(char *a, char *b)
    CERASTES_REQUIRES(cerastes_reads(*a) && cerastes_reads(*b) && a != b)
    CERASTES_ENSURES(r, cerastes_reads(*a) && cerastes_reads(*b) && r == 1);

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[1] = {0};
  return differ(&x[0], &x[0]);  // <- here
}
