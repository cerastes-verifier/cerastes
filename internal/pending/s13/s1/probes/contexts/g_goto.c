#include "common.h"

int f(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head))
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads(*s->head))
{
  int v = 0;
  if (k > 0) {
    goto out;
  }
  v = 1;
out:
  v = s->head->value;
  return v;
}
