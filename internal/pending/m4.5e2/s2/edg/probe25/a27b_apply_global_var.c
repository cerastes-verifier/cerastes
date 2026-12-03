#include <cerastes.h>
#include <stddef.h>
int g[8];
CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_DECREASES(n)
{ return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1]; }
int f(int n) CERASTES_REQUIRES(n > 3 && n < 8) { CERASTES_CHECK(sum_to(g + n, 3) == sum_to(g + n, 3)); return 0; }
