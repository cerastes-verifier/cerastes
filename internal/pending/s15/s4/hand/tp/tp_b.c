// T-P2 (b): gp == &g in a contract, the stand-in for gp == K; K named so that its group is emitted
#include <cerastes.h>

static const int K[3] = {5, 6, 7};
static int g = 50;
static const int *gp = &g;

int f(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == &g)
    CERASTES_ENSURES(r, cerastes_reads(gp) && r == 6 + 5)
{
    return gp[1] + K[0];
}

int only_gp(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == &g)
    CERASTES_ENSURES(r, cerastes_reads(gp) && r == 6)
{
    return gp[1];
}

int main(void)
{
    int a = f();
    int b = only_gp();
    CERASTES_CHECK(a == 11 && b == 6);
    return 0;
}
