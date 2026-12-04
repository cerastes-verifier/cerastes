// audit C-a item 9: a row's decay as the pointer argument of a pure application and a quantifier (an OLD form: an element address at the top of the argument)
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int pick(const int *a, int i) { return i; }
CERASTES_PURE long long sum_to(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n)) CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n) CERASTES_DECREASES(n) { return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1]; }
int g[8];
int f20(void) { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(pick(m[1], 0) == 0); return m[0][0]; }
