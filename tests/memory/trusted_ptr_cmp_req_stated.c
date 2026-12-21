// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the mirror's STATED form: `reads(*a) && reads(*b) && a != b` is a weak occurrence in a `requires` and accepted because both operands are stated (neither is one past the end, so the model's `!=` and C's agree); the caller passes two distinct objects
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: verifies in both modes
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
  char y[1] = {0};
  return differ(&x[0], &y[0]);
}
