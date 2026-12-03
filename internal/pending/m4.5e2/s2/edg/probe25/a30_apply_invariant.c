#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_DECREASES(n)
{ return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1]; }
int f(int *p, int n) CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p, n)) { int i = 0;
 CERASTES_INVARIANT(0 <= i && i <= n && sum_to(p + 1, 2) == sum_to(p + 1, 2))
 CERASTES_DECREASES(n - i)
 while (i < n) { i++; }
 return 0; }
