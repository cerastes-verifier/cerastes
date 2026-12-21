// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a STATED occurrence: `reads(*a)` and `reads(*b)` in the `requires` show neither operand is one past the end of its object, so C's equality is the model's identity and `r == (a == b)` stands (a VALUE occurrence at a stated position): the caller learns `same(&x[0], &y[0]) == 0` for distinct objects
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: verifies in both modes
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

bool same(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_reads(*a) && cerastes_reads(*b))
    CERASTES_ENSURES(r, cerastes_reads(*a) && cerastes_reads(*b) && r == (a == b));

int distinct(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  bool s = same(&x[0], &y[0]);
  return s ? 1 : 0;
}
