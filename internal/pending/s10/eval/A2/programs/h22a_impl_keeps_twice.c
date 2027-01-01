#include <cerastes.h>
#include <stddef.h>
typedef void k_t(const int *p, const int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q))
    CERASTES_ENSURES(cerastes_reads(*p));
void keeper(const int *p, const int *q)
CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q))
CERASTES_ENSURES(cerastes_reads(*p))
{
}
int main(void)
{
    int x = 1;
    k_t *h = keeper;
    if (h != NULL)
    {
        h(&x, &x);
        h(&x, &x);
    }
    int y = x;
    CERASTES_CHECK(y == 1);
    x = 2;
    return 0;
}
