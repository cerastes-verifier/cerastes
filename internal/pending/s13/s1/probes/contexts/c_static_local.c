#include "common.h"

int f(struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head))
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads(*s->head))
{
  static int seen = 3;
  (void)seen;
  return s->head->value;
}
