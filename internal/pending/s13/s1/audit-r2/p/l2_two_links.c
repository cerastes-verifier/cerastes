#include "common.h"
CERASTES_LEMMA(void two(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head) && cerastes_reads(*s->head->next) && s->head->next->value == 1)
    CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads(*s->head) && cerastes_reads(*s->head->next))
{ int a = s->head->next->value; CERASTES_CHECK(a == 1); CERASTES_CHECK(s->head->next->value + s->head->value - s->head->value == 1); })
int behind(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s))
{ int v = 0; if (s->head->next != NULL) v = s->head->next->value; return v; }
