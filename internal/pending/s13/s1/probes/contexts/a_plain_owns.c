#include "common.h"

int f(struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_owns(s->head->value))
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_owns(s->head->value) && r == 1)
{
  s->head->value = 1;
  return s->head->value;
}
