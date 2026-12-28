// T-P2: a range lent through a loaded gp to a function that holds K
#include <cerastes.h>

static const int K[3] = {5, 6, 7};
static int M[3] = {50, 60, 70};
static const int *gp = M;

int rd(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 3))
{
    return p[0] == K[0] ? 1 : 0;
}

int main(void)
{
    int a = rd(gp);
    return 0;
}
