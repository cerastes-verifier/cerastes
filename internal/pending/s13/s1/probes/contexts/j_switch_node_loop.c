#include "common.h"

int f(struct node *n, int k)
    CERASTES_REQUIRES(cerastes_reads(*n) && 0 <= k && k <= 10)
    CERASTES_ENSURES(r, cerastes_reads(*n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && cerastes_reads(*n))
  CERASTES_DECREASES(k - i)
  while (i < k)
  {
    switch (n->value) {
    case 0:
      break;
    default:
      break;
    }
    ++i;
  }
  return 0;
}
