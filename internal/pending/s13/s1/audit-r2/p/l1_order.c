#include "common.h"
int before(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s))
{ int v = s->head->value; return v; }
CERASTES_LEMMA(void one(int v) CERASTES_REQUIRES(v == 1) CERASTES_ENSURES(v < 2) { })
CERASTES_LEMMA(void inner(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head) && s->head->value == 1)
    CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads(*s->head))
{ if (s->head->value == 1) { one(s->head->value); } int w = s->head->value; CERASTES_CHECK(w == 1); })
CERASTES_LEMMA(void outer(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head) && s->head->value == 1)
    CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads(*s->head))
{ inner(s); one(s->head->value); CERASTES_CHECK(s->head->value == 1); })
int behind(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s))
{ int v = s->head->value; return v; }
int ghost(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL && 1 == 1) CERASTES_ENSURES(r, cerastes_owns_block(s))
{ s->head->value = 1; CERASTES_GHOST(one(s->head->value)); CERASTES_CHECK(s->head->value == 1); return 0; }
int ghost_only(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s))
{ CERASTES_GHOST(int g = s->head->value); CERASTES_CHECK(g <= 2147483647); return 0; }
CERASTES_LEMMA(void zlast(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head) && s->head->value == 1)
    CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads(*s->head))
{ CERASTES_CHECK(s->head->value == 1); })
