// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the negated weak form with two distinct objects: `!(a == b) || r == 0` holds with `a != b` whatever `r` is, so `r == 0` is not proved
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: postcondition at the return of `same_object_neg`
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int neg(char *a, char *b)
    CERASTES_ENSURES(r, !(a == b) || r == 0);

int same_object_neg(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  return neg(&x[0], &y[0]);  // <- here
}
