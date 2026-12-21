// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): an atom after the comparison in clause order: the `requires` holds the atoms, the `ensures` states the comparison first and the atoms last (`r == (a == b) && reads(*a) && reads(*b)`): stated either way (the atoms of the `requires` count, wherever the `ensures` puts its own)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: verifies in both modes
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

bool same(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_reads(*a) && cerastes_reads(*b))
    CERASTES_ENSURES(r, r == (a == b) && cerastes_reads(*a) && cerastes_reads(*b));

int distinct(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  bool s = same(&x[0], &y[0]);
  return s ? 1 : 0;
}
