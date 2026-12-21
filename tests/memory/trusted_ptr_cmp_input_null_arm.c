// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the orchestrator's item (3): a null constant as an arm of a pointer `?:` is an input of a designation: `r == (c ? a : NULL)` (the result is `a` or null); the caller reads through the result for c = 1
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: verifies in both modes
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int *opt(int *a, int c)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(r, cerastes_owns(*a) && *a == cerastes_old(*a) && r == (c ? a : NULL));

int taken(void)
    CERASTES_ENSURES(r, r == 5)
{
  int x = 5;
  int *q = opt(&x, 1);
  return *q;
}

int not_taken(void)
    CERASTES_ENSURES(r, r == 1)
{
  int x = 5;
  int *q = opt(&x, 0);
  return q == NULL ? 1 : 0;
}
