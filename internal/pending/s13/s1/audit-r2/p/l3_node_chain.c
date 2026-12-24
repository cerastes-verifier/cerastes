#include "common.h"
CERASTES_LEMMA(void nodev(const struct node *n)
    CERASTES_REQUIRES(cerastes_reads(*n) && cerastes_reads(*n->next) && n->next->value == 1)
    CERASTES_ENSURES(cerastes_reads(*n) && cerastes_reads(*n->next))
{ CERASTES_CHECK(n->next->value == 1); })
