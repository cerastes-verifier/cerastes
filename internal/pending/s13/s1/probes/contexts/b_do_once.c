#include "common.h"

int f(struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head))
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads(*s->head))
{
  int v = 0;
  do {
    v = s->head->value;
  } while (0);
  return v;
}
