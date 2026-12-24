#include "common.h"

CERASTES_LEMMA(void one(int v)
    CERASTES_REQUIRES(v == 1)
    CERASTES_ENSURES(v < 2)
{
})

CERASTES_LEMMA(void head_one(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head) && s->head->value == 1)
    CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads(*s->head))
{
  if (s->head->value == 1) {
    one(s->head->value);
  }
  int w = s->head->value;
  CERASTES_CHECK(w == 1);
})

int f(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head) && s->head->value == 1)
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads(*s->head))
{
  CERASTES_GHOST(head_one(s));
  return 0;
}
