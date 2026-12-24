#include "common.h"

void f(struct stack *s, CERASTES_OWNING int *p)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head) && cerastes_owns_block(p))
    CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads(*s->head))
{
  *p = s->head->value;
  free(p);
}
