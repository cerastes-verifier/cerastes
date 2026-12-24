#include "common.h"

int f(struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head) && s->head->value == 1)
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads(*s->head))
{
  struct stack *t = s, *u = t->head->value == 1 ? t : s;
  return u == s;
}
