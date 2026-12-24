#include "common.h"

int f(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head) && 0 <= k && k <= 10)
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads(*s->head))
{
  int v = s->head->value;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k)
  {
    ++i;
  }
  if (v == 0) {
    return s->head->value;
  }
  return i;
}
