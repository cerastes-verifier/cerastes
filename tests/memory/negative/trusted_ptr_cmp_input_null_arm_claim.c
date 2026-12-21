// expect: error postcondition @ L19
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_input_null_arm.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the claim made wrong: c = 0 gives the null arm, so `q == NULL` is true and `r == 0` is false
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: postcondition at the return of `not_taken`
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int *opt(int *a, int c)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(r, cerastes_owns(*a) && *a == cerastes_old(*a) && r == (c ? a : NULL));

int not_taken(void)
    CERASTES_ENSURES(r, r == 0)
{
  int x = 5;
  int *q = opt(&x, 0);
  return q == NULL ? 1 : 0;  // <- here
}
