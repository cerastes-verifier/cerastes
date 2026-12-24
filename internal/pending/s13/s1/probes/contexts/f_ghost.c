#include "common.h"

int f(struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head))
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads(*s->head))
{
  CERASTES_GHOST(int g = s->head->value);
  CERASTES_GHOST(g = s->head->value);
  CERASTES_CHECK(g == s->head->value);
  return 0;
}
