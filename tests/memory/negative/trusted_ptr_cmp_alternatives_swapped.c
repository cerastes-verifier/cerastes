// expect: error postcondition @ L20
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_alternatives.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the caller takes the arms the wrong way round: c = 0 gives `b`, so the claim `r == 5` (the value of `a`) is false
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: postcondition at the return of `swapped`
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int *pick(int *a, int *b, int c)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b))
    CERASTES_ENSURES(r, cerastes_owns(*a) && cerastes_owns(*b) && *a == cerastes_old(*a) && *b == cerastes_old(*b) && ((c != 0 && r == a) || (c == 0 && r == b)));

int swapped(void)
    CERASTES_ENSURES(r, r == 5)
{
  int x = 5;
  int y = 7;
  int *q = pick(&x, &y, 0);
  return *q;  // <- here
}
