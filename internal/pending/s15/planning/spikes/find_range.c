// the same over a counted range
#include <cerastes.h>
#include <stddef.h>

int *find(int *p, size_t n, int v)
    CERASTES_REQUIRES(cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && (r == NULL || (p <= r && r < p + n)))
{
    size_t i = 0;
    CERASTES_INVARIANT(i <= n)
    CERASTES_DECREASES(n - i)
    for (; i < n; i++)
    {
        if (p[i] == v)
        {
            return p + i;
        }
    }
    return NULL;
}

int value_at(int *p, size_t n, int v)
    CERASTES_REQUIRES(cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{
    int *q = find(p, n, v);
    if (q == NULL)
    {
        return 0;
    }
    return *q;
}
