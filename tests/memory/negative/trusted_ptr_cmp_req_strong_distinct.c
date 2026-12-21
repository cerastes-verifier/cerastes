// expect: error precondition @ L19
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_req_strong.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the call passes two distinct objects: the caller cannot prove `a == b`
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: precondition at the call
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int same_ptr(char *a, char *b)
    CERASTES_REQUIRES(a == b)
    CERASTES_ENSURES(r, r == 1);

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[1] = {0};
  char y[1] = {0};
  return same_ptr(&x[0], &y[0]);  // <- here
}
