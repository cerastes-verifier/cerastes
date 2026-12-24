#include "common.h"

CERASTES_LEMMA(void head_one(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head) && s->head->value == 1)
    CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads(*s->head))
{ CERASTES_CHECK(s->head->value == 1); })
int behind(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != nullptr) CERASTES_ENSURES(r, cerastes_owns_block(s))
{ int v = s->head->value; return v; }

int behind2(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != nullptr) CERASTES_ENSURES(r, cerastes_owns_block(s))
{ do { if (s->head->value == 3) break; s->head->value = 3; } while (0); int v = s->head->value; return v; }
