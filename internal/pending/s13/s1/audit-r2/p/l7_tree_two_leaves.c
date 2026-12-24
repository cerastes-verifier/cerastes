#include "common.h"
struct pair { CERASTES_OWNING struct node *a; CERASTES_OWNING struct node *b; };
CERASTES_LEMMA(void both(const struct pair *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*p->a) && cerastes_reads(*p->b) && p->a->value == p->b->value)
    CERASTES_ENSURES(cerastes_reads(*p) && cerastes_reads(*p->a) && cerastes_reads(*p->b))
{ CERASTES_CHECK(p->a->value - p->b->value == 0); })
int use(struct pair *p) CERASTES_REQUIRES(cerastes_owns_block(p) && p->a != NULL && p->b != NULL) CERASTES_ENSURES(r, cerastes_owns_block(p))
{ p->a->value = p->b->value; CERASTES_GHOST(both(p)); return p->a->value == p->b->value; }
