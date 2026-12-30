#include <cerastes.h>
void f(int *p, int n, int *q, int m)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, m) && n > 0 && m > 0)
{
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_DECREASES(1 - i)
    while (i < 1) {
        p[0] = 1;
        i = i + 1;
    }
}
