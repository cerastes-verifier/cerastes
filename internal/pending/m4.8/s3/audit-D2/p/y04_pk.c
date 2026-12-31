#include <cerastes.h>
CERASTES_PURE bool z(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == 0; }
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(1 <= n && cerastes_reads_range(a, n)) { return a[0]; }
int q2(int *p, int k) CERASTES_REQUIRES(0 <= k && k < 5 && cerastes_reads_range(p, 9) && cerastes_forall(z, p + k, 3)) CERASTES_ENSURES(r, r == 0) { return p[k + 1]; }
