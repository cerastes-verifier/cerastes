#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_DECREASES(n)
{ return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1]; }
const int *f(const int *p, int n) CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n)) CERASTES_ENSURES(r, sum_to(r + 1, 1) == 0) { return p; }
