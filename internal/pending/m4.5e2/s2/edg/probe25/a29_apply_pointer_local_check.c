#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_DECREASES(n)
{ return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1]; }
int f(int *p, int n) CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p, n)) { int *q = p;
 CERASTES_CHECK(sum_to(q + 1, n - 1) == sum_to(q + 1, n - 1));
 return q[0]; }
