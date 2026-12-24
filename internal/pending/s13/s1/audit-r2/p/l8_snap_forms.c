#include "common.h"
struct pair { CERASTES_OWNING struct node *a; CERASTES_OWNING struct node *b; int k; };
CERASTES_LEMMA(void maybe(const struct stack *s, int x)
    CERASTES_REQUIRES(0 <= x && cerastes_reads(*s) && (s->head == NULL || (cerastes_reads(*s->head) && s->head->value == x)))
    CERASTES_ENSURES(cerastes_reads(*s) && (s->head == NULL || cerastes_reads(*s->head)))
{ if (s->head != NULL) { int w = s->head->value; CERASTES_CHECK(w == x); } })
CERASTES_LEMMA(void many(const struct pair *p, const struct stack *s, int x)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*p->a) && cerastes_reads(*p->b) && cerastes_reads(*s) && cerastes_reads(*s->head) && cerastes_reads(*s->head->next) && p->a->value == x)
    CERASTES_ENSURES(cerastes_reads(*p) && cerastes_reads(*p->a) && cerastes_reads(*p->b) && cerastes_reads(*s) && cerastes_reads(*s->head) && cerastes_reads(*s->head->next))
{ int q = p->a->value; CERASTES_CHECK(q == x); })
