// audit C-a item 9: item 10's argument forms: each must be a rejection or the loud internal error (never verified)
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int pick(const int *a, int i) { return i; }
CERASTES_PURE long long sum_to(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n)) CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n) CERASTES_DECREASES(n) { return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1]; }
void f01(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n && cerastes_forall(nonneg, p + 1, n - 1)) { (void)p; }   // L6
