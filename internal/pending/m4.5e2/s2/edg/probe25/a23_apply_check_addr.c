#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_DECREASES(n)
{ return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1]; }
int f(void) { int a[4] = {1, 2, 3, 4};
 CERASTES_CHECK(sum_to(&a[1], 3) == sum_to(&a[1], 3));
 return a[0]; }
