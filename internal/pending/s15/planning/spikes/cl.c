// `const` locals that are cells today (held at write): a scalar whose address is taken, an array, both read in a loop and lent to a reader
#include <cerastes.h>
#include <stddef.h>

int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
    return *p;
}

int sum(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 0 <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n));

int f(void)
    CERASTES_ENSURES(r, r >= 7)
{
    const int k = 7;
    const int *q = &k;
    const int a[3] = {1, 2, 3};
    int s = 0;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= 3 * i)
    CERASTES_DECREASES(3 - i)
    for (; i < 3; i++)
    {
        s += a[i];
    }
    (void)sum(a, 3);
    return get(q) + s;
}
