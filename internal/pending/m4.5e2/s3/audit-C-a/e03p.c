// audit C-a item 9: an element address nested in the pointer argument (the lowering's loud site tests the top node only)
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int pick(const int *a, int i) { return i; }
CERASTES_PURE long long sum_to(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n)) CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n) CERASTES_DECREASES(n) { return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1]; }
int g[8];
void f19(int c) { int a[3] = {1, 2, 3}; int *q = a; CERASTES_CHECK(pick(c ? q + 1 : q, 0) == 0); (void)q; }
