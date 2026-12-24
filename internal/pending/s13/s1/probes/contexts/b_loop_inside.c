#include "common.h"

int f(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head) && 0 <= k && k <= 10)
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads(*s->head))
{
  int i = 0;
  int v = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && cerastes_reads(*s) && cerastes_reads(*s->head))
  CERASTES_DECREASES(k - i)
  while (i < k)
  {
    v = s->head->value;
    ++i;
  }
  return v;
}
