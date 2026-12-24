#include "common.h"

CERASTES_LEMMA(void small(int v)
    CERASTES_REQUIRES(v == 1)
    CERASTES_ENSURES(v < 2)
{
})

int f(struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head) && s->head->value == 1)
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads(*s->head))
{
  CERASTES_GHOST(small(s->head->value));
  return 0;
}
