#include <cerastes.h>
static int g1 = 1;
static int g2 = 2;
void rd2(const int *a, const int *b)
CERASTES_REQUIRES(cerastes_reads(*a) && cerastes_reads(*b))
{
}
int main(void)
{
    rd2(&g1, &g2);
    rd2(&g1, &g1);
    int v = g1 + g2;
    CERASTES_CHECK(v == 3);
    g2 = 5;
    return 0;
}
