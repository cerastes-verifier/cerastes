#include "common.h"
CERASTES_LEMMA(void two(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head) && s->head->value == 1)
    CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads(*s->head))
{ int a = s->head->next->value; /*ERR: next's node is not held*/ CERASTES_CHECK(a <= 2147483647); })
int behind(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s))
{ int v = s->head->next->value; /*ERR: null*/ return v; }
