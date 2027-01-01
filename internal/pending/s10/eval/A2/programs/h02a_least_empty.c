#include <cerastes.h>
#include <stddef.h>
int peek(const int *p, int n)
CERASTES_REQUIRES(cerastes_reads_range(p, n) && n >= 0)
CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 0)
{
    return 0;
}
void keep_slot(const int *x)
CERASTES_REQUIRES(cerastes_reads(*x))
CERASTES_ENSURES(cerastes_live(x))
{
}
int pinned(const int *p, int n, int m)
CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && 0 <= m && m <= n)
CERASTES_ENSURES(r, r == 0)
{
    keep_slot(&p[1]);
    int v = peek(p, m);
    CERASTES_CHECK(v == 1);
    return v;
}
int main(void)
{
    int a[3] = {1, 2, 3};
    int v = pinned(a, 3, 0);
    CERASTES_CHECK(v == 1);
    return 0;
}
