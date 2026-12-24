#include "common.h"
CERASTES_LEMMA(void nodev(const struct node *n)
    CERASTES_REQUIRES(cerastes_reads(*n) && n->value == 1)
    CERASTES_ENSURES(cerastes_reads(*n))
{ CERASTES_CHECK(n->value == 1); })
