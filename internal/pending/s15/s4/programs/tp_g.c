// T-P2 counsel S1: a parameter stored into gp, then a callee that lends *gp
#include <cerastes.h>

static const int K[3] = {5, 6, 7};
static int g = 50;
static const int *gp = &g;

int h(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && cerastes_reads(*gp))
    CERASTES_ENSURES(r, cerastes_reads(gp) && cerastes_reads(*gp))
{
    return *gp + K[0];
}

int k(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_owns(gp))
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_owns(gp))
{
    gp = p;
    return h();
}
