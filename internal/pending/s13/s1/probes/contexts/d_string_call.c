#include "common.h"

int len1(const char *t)
    CERASTES_REQUIRES(cerastes_reads(*t))
    CERASTES_ENSURES(r, cerastes_reads(*t) && r == 1);

int f(struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head))
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads(*s->head))
{
  int c = s->head->value;
  return len1("ab") + (c == 0);
}
