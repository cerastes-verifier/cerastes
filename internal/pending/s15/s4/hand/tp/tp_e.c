// T-P2 counsel S1: a callee names gp and lends *gp; K is named by another function so that its group text exists
#include <cerastes.h>

static const int K[3] = {5, 6, 7};
static int g = 50;
static int x = 9;
static const int *gp = &g;

int use_K(void)
{
    return K[0];
}

int h(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && cerastes_reads(*gp))
    CERASTES_ENSURES(r, cerastes_reads(gp) && cerastes_reads(*gp))
{
    return *gp;
}

int main(void)
{
    int a = h();
    gp = &x;
    int b = h();
    CERASTES_CHECK(b == 0 || b != 0);
    return 0;
}
