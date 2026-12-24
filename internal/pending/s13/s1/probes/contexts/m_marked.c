#include "common.h"

void f(struct stack *s, CERASTES_UNINIT int *out)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head) && cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads(*s->head) && cerastes_owns(*out))
{
  *out = s->head->value;
}
