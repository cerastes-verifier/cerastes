// audit C-a item 9: pick(a + 1, 0) in a loop invariant
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int pick(const int *a, int i) { return i; }
CERASTES_PURE long long sum_to(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n)) CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n) CERASTES_DECREASES(n) { return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1]; }
int g[8];
int f14(int n) CERASTES_REQUIRES(0 <= n) { int a[3] = {1, 2, 3}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && pick(a + 1, 0) == 0)
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
  return a[0]; }
