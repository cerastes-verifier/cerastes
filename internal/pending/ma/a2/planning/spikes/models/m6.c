#include <cerastes.h>
// an output place that the contract also reads under another name: the call must fail (the block owns the output's place)
void blk(unsigned long *o CERASTES_MUST_INIT, const unsigned long *p)
    CERASTES_REQUIRES(cerastes_owns(*o) && cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_owns(*o) && cerastes_reads(*p) && *p == 1);

void caller(unsigned long *q)
    CERASTES_REQUIRES(cerastes_owns(*q) && *q == 0)
    CERASTES_ENSURES(cerastes_owns(*q))
{
    blk(q, q);
}
