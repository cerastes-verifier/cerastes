// T-P2 counsel S1 (2): a loaded gp passed to a function that holds K (and a caller with a parameter stored into gp)
#include <cerastes.h>

static const int K[3] = {5, 6, 7};
static int g = 50;
static int x = 9;
static const int *gp = &g;

int use_K(void)
{
    return K[0];
}

int rd(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
    return *p + K[0];
}

int main(void)
{
    int a = rd(gp);
    gp = &x;
    int b = rd(gp);
    return 0;
}
