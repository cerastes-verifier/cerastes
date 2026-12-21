// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a designation of the result in two alternatives (`(c != 0 && r == a) || (c == 0 && r == b)`): two designations of one output joined by `||` at positive polarity are accepted (the chain rule), and a caller that tells the arms apart learns which pointer it got: `*q` reads `x` for c = 1 and `y` for c = 0
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: verifies in both modes (the suite's vlibc_alloc_pick.c has the same shape)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int *pick(int *a, int *b, int c)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b))
    CERASTES_ENSURES(r, cerastes_owns(*a) && cerastes_owns(*b) && *a == cerastes_old(*a) && *b == cerastes_old(*b) && ((c != 0 && r == a) || (c == 0 && r == b)));

int first(void)
    CERASTES_ENSURES(r, r == 5)
{
  int x = 5;
  int y = 7;
  int *q = pick(&x, &y, 1);
  return *q;
}

int second(void)
    CERASTES_ENSURES(r, r == 7)
{
  int x = 5;
  int y = 7;
  int *q = pick(&x, &y, 0);
  return *q;
}
